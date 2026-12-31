// Software painter behind canvas.hpp. Shapes, art and meshes are rasterised
// straight into the premultiplied BGRA HUD buffer. Native glyph coverage is
// cached as an 8-bit mask per distinct string.
#include "canvas.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>

#ifdef __APPLE__
#include "mac_font.hpp"
#include <stdexcept>
#else
// gdiplus.h expects the min/max macros that NOMINMAX removes.
namespace Gdiplus
{
  using std::max;
  using std::min;
} // namespace Gdiplus
#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")
#endif

namespace sky::ui
{
  namespace
  {
    // Half-open pixel box.
    struct Bounds
    {
      int x0 = 0, y0 = 0, x1 = 0, y1 = 0;

      bool empty() const
      {
        return x0 >= x1 || y0 >= y1;
      }
    };

    Bounds intersect(Bounds a, Bounds b)
    {
      return {std::max(a.x0, b.x0), std::max(a.y0, b.y0), std::min(a.x1, b.x1), std::min(a.y1, b.y1)};
    }

    // Saturating float to int; NaN lands on the lower limit.
    int whole(float v)
    {
      return v > -1e6f ? v < 1e6f ? static_cast<int>(v) : 1000000 : -1000000;
    }

    Bounds bounds(float x0, float y0, float x1, float y1)
    {
      return {whole(std::floor(x0)), whole(std::floor(y0)), whole(std::ceil(x1)), whole(std::ceil(y1))};
    }

    struct Target
    {
      uint32_t* pixels = nullptr;
      int width = 0, height = 0;
      Bounds clip;
      std::vector<Bounds> saved;
      uint32_t frame = 0;

      uint32_t* row(int y) const
      {
        return pixels + static_cast<size_t>(y) * static_cast<size_t>(width);
      }
    };

    Target target;

    // Four channels times f / 255, f in 0..255, rounded. Exact for f = 255.
    uint32_t scale(uint32_t c, uint32_t f)
    {
      uint32_t rb = (c & 0x00ff00ffu) * f;
      uint32_t ag = ((c >> 8) & 0x00ff00ffu) * f;
      rb = (rb + 0x00800080u + ((rb >> 8) & 0x00ff00ffu)) >> 8;
      ag = ag + 0x00800080u + ((ag >> 8) & 0x00ff00ffu);
      return (rb & 0x00ff00ffu) | (ag & 0xff00ff00u);
    }

    uint32_t premultiply(Color straight)
    {
      const uint32_t a = straight >> 24;
      return a == 255 ? straight : a ? scale(straight | 0xff000000u, a) : 0;
    }

    // Source-over of a premultiplied pixel. Channels never exceed alpha, so
    // the packed add cannot carry.
    void over(uint32_t& dst, uint32_t src)
    {
      const uint32_t a = src >> 24;
      if (a == 255)
        dst = src;
      else if (a)
        dst = src + scale(dst, 255 - a);
    }

    void cover(uint32_t& dst, uint32_t paint, float coverage)
    {
      if (coverage >= 1)
        over(dst, paint);
      else if (coverage > 0)
        over(dst, scale(paint, static_cast<uint32_t>(coverage * 255 + .5f)));
    }

    void solid(Bounds area, uint32_t paint)
    {
      area = intersect(area, target.clip);
      if (area.empty())
        return;
      const size_t count = static_cast<size_t>(area.x1 - area.x0);
      for (int y = area.y0; y < area.y1; ++y)
      {
        uint32_t* dst = target.row(y) + area.x0;
        if (paint >> 24 == 255)
          std::fill_n(dst, count, paint);
        else
          for (size_t i = 0; i < count; ++i)
            over(dst[i], paint);
      }
    }

    // Paints `area` with per-pixel coverage sampled at pixel centres.
    template <typename Coverage> void shade(Bounds area, uint32_t paint, Coverage&& coverage)
    {
      area = intersect(area, target.clip);
      for (int y = area.y0; y < area.y1; ++y)
      {
        uint32_t* dst = target.row(y);
        for (int x = area.x0; x < area.x1; ++x)
          cover(dst[x], paint, coverage(x + .5f, y + .5f));
      }
    }

    // Shades only the `band`-wide border of `r` and returns the untouched
    // interior, so large panels pay for coverage maths on their rim alone.
    template <typename Coverage> Bounds shade_rim(Rect r, float band, uint32_t paint, Coverage&& coverage)
    {
      const Bounds outer = bounds(r.x, r.y, r.x + r.w, r.y + r.h);
      const Bounds inner{
        whole(std::ceil(r.x + band)), whole(std::ceil(r.y + band)), whole(std::floor(r.x + r.w - band)), whole(std::floor(r.y + r.h - band))
      };
      if (inner.empty())
      {
        shade(outer, paint, coverage);
        return {};
      }
      shade({outer.x0, outer.y0, outer.x1, inner.y0}, paint, coverage);
      shade({outer.x0, inner.y1, outer.x1, outer.y1}, paint, coverage);
      shade({outer.x0, inner.y0, inner.x0, inner.y1}, paint, coverage);
      shade({inner.x1, inner.y0, outer.x1, inner.y1}, paint, coverage);
      return inner;
    }

    // Signed-distance rounded rectangle.
    struct Rounded
    {
      float cx, cy, hw, hh, radius;

      Rounded(Rect r, float corner)
          : cx(r.x + r.w / 2), cy(r.y + r.h / 2), hw(r.w / 2), hh(r.h / 2), radius(std::clamp(corner, 0.f, std::min(r.w, r.h) / 2))
      {
      }

      float coverage(float x, float y) const
      {
        const float qx = std::abs(x - cx) - hw + radius, qy = std::abs(y - cy) - hh + radius;
        const float ox = std::max(qx, 0.f), oy = std::max(qy, 0.f);
        const float distance = std::sqrt(ox * ox + oy * oy) + std::min(std::max(qx, qy), 0.f) - radius;
        return std::clamp(.5f - distance, 0.f, 1.f);
      }
    };

    Rect inset(Rect r, float by)
    {
      return {r.x + by, r.y + by, r.w - 2 * by, r.h - 2 * by};
    }

    void fill_rounded(Rect r, uint32_t paint, float radius)
    {
      const Rounded shape{r, radius};
      solid(shade_rim(r, shape.radius + 1, paint, [&](float x, float y) { return shape.coverage(x, y); }), paint);
    }

    // Axis-aligned strokes snap to whole pixels so 1 px rules stay crisp
    // whether callers pass integer or half-pixel coordinates.
    void rule(float from, float to, float across, float thickness, bool horizontal, uint32_t paint)
    {
      const int a = whole(std::round(std::min(from, to))), b = whole(std::round(std::max(from, to)));
      const int c = whole(std::round(across - thickness / 2));
      const int d = c + std::max(1, whole(std::round(thickness)));
      solid(horizontal ? Bounds{a, c, b, d} : Bounds{c, a, d, b}, paint);
    }

    void stroke(Point a, Point b, float thickness, uint32_t paint)
    {
      const float dx = b.x - a.x, dy = b.y - a.y, length = std::sqrt(dx * dx + dy * dy);
      if (!(length > 0))
        return;
      const float ux = dx / length, uy = dy / length, mx = (a.x + b.x) / 2, my = (a.y + b.y) / 2;
      const float half = thickness / 2, reach = half + 1.5f;
      const auto coverage = [&](float x, float y)
      {
        const float px = x - mx, py = y - my;
        const float along = std::abs(px * ux + py * uy) - length / 2;
        const float across = std::abs(px * uy - py * ux) - half;
        return std::clamp(.5f - std::max(along, across), 0.f, 1.f);
      };
      const Bounds rows = intersect(
        target.clip, bounds(std::min(a.x, b.x) - reach, std::min(a.y, b.y) - reach, std::max(a.x, b.x) + reach, std::max(a.y, b.y) + reach)
      );
      for (int y = rows.y0; y < rows.y1; ++y)
      {
        // Only the stretch of the segment near this row can touch it.
        const float t0 = std::clamp((y + .5f - reach - a.y) / dy, 0.f, 1.f);
        const float t1 = std::clamp((y + .5f + reach - a.y) / dy, 0.f, 1.f);
        const float x0 = a.x + dx * t0, x1 = a.x + dx * t1;
        shade({whole(std::floor(std::min(x0, x1) - reach)), y, whole(std::ceil(std::max(x0, x1) + reach)), y + 1}, paint, coverage);
      }
    }

    // --- Gouraud mesh -------------------------------------------------

    // Screen position in 28.4 fixed point with a premultiplied BGRA colour.
    struct Corner
    {
      int64_t x, y;
      float c[4];
    };

    int64_t fixed(float v)
    {
      return v > -1e6f ? v < 1e6f ? std::llround(v * 16) : 16000000 : -16000000;
    }

    Corner corner(const Vertex& v)
    {
      const uint32_t p = premultiply(v.color);
      return {
        fixed(v.x),
        fixed(v.y),
        {static_cast<float>(p & 255), static_cast<float>(p >> 8 & 255), static_cast<float>(p >> 16 & 255), static_cast<float>(p >> 24)}
      };
    }

    int64_t edge(const Corner& a, const Corner& b, int64_t x, int64_t y)
    {
      return (b.x - a.x) * (y - a.y) - (b.y - a.y) * (x - a.x);
    }

    // Antisymmetric tie-break: of the two triangles sharing an edge exactly
    // one owns the pixel centres lying on it.
    bool owns(const Corner& a, const Corner& b)
    {
      return b.y > a.y || (b.y == a.y && b.x < a.x);
    }

    int64_t floor_div(int64_t n, int64_t d)
    {
      const int64_t q = n / d;
      return n % d != 0 && n < 0 ? q - 1 : q;
    }

    int channel(float v, int limit)
    {
      return std::clamp(static_cast<int>(v + .5f), 0, limit);
    }

    void gradient(uint32_t* dst, int count, float c[4], const float step[4])
    {
      for (; count > 0; --count, ++dst)
      {
        const int a = channel(c[3], 255);
        if (a > 0)
          over(
            *dst, static_cast<uint32_t>(a) << 24 | static_cast<uint32_t>(channel(c[2], a) << 16 | channel(c[1], a) << 8 | channel(c[0], a))
          );
        for (int j = 0; j < 4; ++j)
          c[j] += step[j];
      }
    }

    void gouraud(Corner v0, Corner v1, Corner v2)
    {
      int64_t area = edge(v0, v1, v2.x, v2.y);
      if (area == 0 || (v0.c[3] <= 0 && v1.c[3] <= 0 && v2.c[3] <= 0))
        return;
      if (area < 0)
      {
        std::swap(v1, v2);
        area = -area;
      }
      const int64_t min_x = std::min({v0.x, v1.x, v2.x}), max_x = std::max({v0.x, v1.x, v2.x});
      const int64_t min_y = std::min({v0.y, v1.y, v2.y}), max_y = std::max({v0.y, v1.y, v2.y});
      const Bounds box = intersect(
        target.clip,
        {static_cast<int>(min_x >> 4), static_cast<int>(min_y >> 4), static_cast<int>(max_x >> 4) + 1, static_cast<int>(max_y >> 4) + 1}
      );
      if (box.empty())
        return;

      // Edge i faces corner i, so its value over `area` is that corner's weight.
      const Corner* const corners[3] = {&v0, &v1, &v2};
      int64_t value[3], step_x[3], step_y[3], bias[3];
      float step[4] = {};
      const double scale_area = 1.0 / static_cast<double>(area);
      for (int i = 0; i < 3; ++i)
      {
        const Corner& a = *corners[(i + 1) % 3];
        const Corner& b = *corners[(i + 2) % 3];
        value[i] = edge(a, b, box.x0 * 16ll + 8, box.y0 * 16ll + 8);
        step_x[i] = (a.y - b.y) * 16;
        step_y[i] = (b.x - a.x) * 16;
        bias[i] = owns(a, b) ? 0 : -1;
        for (int j = 0; j < 4; ++j)
          step[j] += corners[i]->c[j] * static_cast<float>(static_cast<double>(step_x[i]) * scale_area);
      }

      for (int y = box.y0; y < box.y1; ++y)
      {
        int64_t first = 0, end = box.x1 - box.x0;
        for (int i = 0; i < 3; ++i)
        {
          const int64_t w = value[i] + bias[i];
          if (step_x[i] > 0)
            first = std::max(first, -floor_div(w, step_x[i]));
          else if (step_x[i] < 0)
            end = std::min(end, floor_div(w, -step_x[i]) + 1);
          else if (w < 0)
            end = 0;
        }
        if (first < end)
        {
          float c[4] = {};
          for (int i = 0; i < 3; ++i)
          {
            const float weight = static_cast<float>(static_cast<double>(value[i] + step_x[i] * first) * scale_area);
            for (int j = 0; j < 4; ++j)
              c[j] += corners[i]->c[j] * weight;
          }
          gradient(target.row(y) + box.x0 + first, static_cast<int>(end - first), c, step);
        }
        for (int i = 0; i < 3; ++i)
          value[i] += step_y[i];
      }
    }

    // --- Art ----------------------------------------------------------

    // Straight-alpha source restricted to one atlas cell: samples clamp to
    // the cell so neighbouring art never bleeds in under filtering.
    struct Texture
    {
      const uint32_t* pixels;
      int width;
      int x0, y0, x1, y1;

      uint32_t texel(int x, int y) const
      {
        return premultiply(pixels[static_cast<size_t>(y) * static_cast<size_t>(width) + static_cast<size_t>(x)]);
      }

      static uint32_t mix(uint32_t a, uint32_t b, uint32_t f)
      {
        const uint32_t rb = ((a & 0x00ff00ffu) * (256 - f) + (b & 0x00ff00ffu) * f) >> 8;
        const uint32_t ag = ((a >> 8) & 0x00ff00ffu) * (256 - f) + ((b >> 8) & 0x00ff00ffu) * f;
        return (rb & 0x00ff00ffu) | (ag & 0xff00ff00u);
      }

      // Bilinear, premultiplied; u and v are texel-centre coordinates.
      uint32_t sample(float u, float v) const
      {
        u = std::clamp(u, static_cast<float>(x0), static_cast<float>(x1 - 1));
        v = std::clamp(v, static_cast<float>(y0), static_cast<float>(y1 - 1));
        const int x = static_cast<int>(u), y = static_cast<int>(v);
        const int next_x = std::min(x + 1, x1 - 1), next_y = std::min(y + 1, y1 - 1);
        const uint32_t fx = static_cast<uint32_t>((u - static_cast<float>(x)) * 256);
        const uint32_t fy = static_cast<uint32_t>((v - static_cast<float>(y)) * 256);
        return mix(mix(texel(x, y), texel(next_x, y), fx), mix(texel(x, next_y), texel(next_x, next_y), fx), fy);
      }
    };

    // Per-channel multiplier applied to premultiplied pixels.
    struct Tint
    {
      uint32_t factor[4];
      bool identity;

      // The header's default tint is the off-white text colour; art drawn
      // with it must come out unchanged, like pure white.
      explicit Tint(Color color) : identity(color == 0xffffffffu || color == white)
      {
        const uint32_t a = color >> 24;
        factor[3] = (a * 256 + 127) / 255;
        for (int j = 0; j < 3; ++j)
          factor[j] = ((color >> (8 * j) & 255) * a * 256 + 32512) / 65025;
      }

      uint32_t operator()(uint32_t p) const
      {
        if (identity)
          return p;
        uint32_t out = 0;
        for (int j = 0; j < 4; ++j)
          out |= (((p >> (8 * j) & 255) * factor[j] + 128) >> 8) << (8 * j);
        return out;
      }
    };

    bool integral(float v)
    {
      return v == std::floor(v);
    }

    // Unscaled, unrotated, pixel-aligned art needs no filtering.
    void copy_art(const Texture& art, int offset_x, int offset_y, Bounds area, const Tint& tint)
    {
      area = intersect(area, {art.x0 - offset_x, art.y0 - offset_y, art.x1 - offset_x, art.y1 - offset_y});
      for (int y = area.y0; y < area.y1; ++y)
      {
        uint32_t* dst = target.row(y);
        for (int x = area.x0; x < area.x1; ++x)
          over(dst[x], tint(art.texel(x + offset_x, y + offset_y)));
      }
    }

    // --- Text ---------------------------------------------------------

    // One measured string; `mask` is its tight glyph coverage, rendered on
    // first draw, positioned at (x, y) from the layout origin.
    struct Run
    {
      float width = 0, height = 0;
      int x = 0, y = 0, w = 0, h = 0;
      std::unique_ptr<uint8_t[]> mask;
      uint32_t used = 0;
      bool drawn = false;
    };

    class Typesetter
    {
    public:
#ifdef __APPLE__
      Typesetter() = default;
#else
      Typesetter()
      {
        using namespace Gdiplus;
        const GdiplusStartupInput startup;
        if (GdiplusStartup(&m_token, &startup, nullptr) != Ok)
          return;
        m_body.reset(new FontFamily(L"Segoe UI"));
        m_family = m_body->IsAvailable() ? m_body.get() : FontFamily::GenericSansSerif();
        m_format.reset(StringFormat::GenericTypographic()->Clone());
        m_format->SetFormatFlags(m_format->GetFormatFlags() | StringFormatFlagsMeasureTrailingSpaces | StringFormatFlagsNoWrap);
        m_brush.reset(new SolidBrush(Gdiplus::Color(255, 255, 255, 255)));
        resize(512, 64);
      }

      ~Typesetter()
      {
        if (!m_format)
          return;
        m_fonts.clear();
        m_graphics.reset();
        m_surface.reset();
        m_brush.reset();
        m_format.reset();
        m_body.reset();
        Gdiplus::GdiplusShutdown(m_token);
      }
#endif

      Typesetter(const Typesetter&) = delete;
      Typesetter& operator=(const Typesetter&) = delete;

      const Run* run(std::string_view value, float size, bool bold, bool draw, uint32_t frame)
      {
#ifndef __APPLE__
        if (!m_graphics)
          return nullptr;
#endif
        const int quarter = std::clamp(whole(size * 4 + .5f), 16, 1024);
        m_key.assign(value);
        m_key.push_back('\0');
        m_key.push_back(static_cast<char>(quarter & 255));
        m_key.push_back(static_cast<char>(quarter >> 8 | (bold ? 0x40 : 0)));
        const auto [entry, fresh] = m_runs.try_emplace(m_key);
        Run& r = entry->second;
        r.used = frame;
        if (fresh || (draw && !r.drawn))
        {
#ifdef __APPLE__
          const auto& f = m_fonts.try_emplace(quarter * 2 + bold, quarter / 4., bold).first->second;
          const auto line = f.line(value);
          r.drawn = draw;
          if (line)
          {
            CGFloat ascent, descent, leading;
            r.width = static_cast<float>(CTLineGetTypographicBounds(line.get(), &ascent, &descent, &leading));
            r.height = static_cast<float>(ascent + descent + leading);
            if (draw)
              rasterise(r, line.get(), ascent + leading / 2);
          }
#else
          widen(value);
          const Gdiplus::Font& f = font(quarter, bold);
          if (fresh)
            measure(r, f);
          if (draw)
            rasterise(r, f, quarter / 32 + 2);
#endif
        }
        return &r;
      }

      // Drops strings the last frame did not use once the cache outgrows
      // its budget; steady screens therefore never re-rasterise.
      void trim(uint32_t frame)
      {
        if (m_bytes <= maskBudget && m_runs.size() <= runBudget)
          return;
        for (auto it = m_runs.begin(); it != m_runs.end();)
        {
          if (it->second.used == frame)
          {
            ++it;
            continue;
          }
          m_bytes -= static_cast<size_t>(it->second.w) * static_cast<size_t>(it->second.h);
          it = m_runs.erase(it);
        }
        if (m_fonts.size() > fontBudget)
          m_fonts.clear();
      }

    private:
      static constexpr size_t maskBudget = 4u << 20, runBudget = 4096, fontBudget = 48;
      static constexpr int maxWidth = 4096, maxHeight = 512;

#ifdef __APPLE__
      void rasterise(Run& r, CTLineRef line, CGFloat baseline)
      {
        const CGRect ink = CTLineGetImageBounds(line, nullptr);
        if (CGRectIsEmpty(ink))
          return;
        r.x = whole(std::floor(CGRectGetMinX(ink))) - 1;
        r.y = whole(std::floor(baseline - CGRectGetMaxY(ink))) - 1;
        r.w = std::min(whole(std::ceil(CGRectGetMaxX(ink))) + 1 - r.x, maxWidth);
        r.h = std::min(whole(std::ceil(baseline - CGRectGetMinY(ink))) + 1 - r.y, maxHeight);
        const size_t size = static_cast<size_t>(r.w) * static_cast<size_t>(r.h);
        r.mask = std::make_unique<uint8_t[]>(size);
        const mac::Owned<CGContextRef> context(CGBitmapContextCreate(r.mask.get(), r.w, r.h, 8, r.w, nullptr, kCGImageAlphaOnly));
        if (!context)
          throw std::runtime_error("Could not create glyph mask");
        m_bytes += size;
        CGContextSetShouldSmoothFonts(context.get(), false);
        CGContextSetGrayFillColor(context.get(), 1, 1);
        // Quartz draws upwards from the baseline; bitmap storage begins at the top.
        CGContextSetTextPosition(context.get(), -r.x, r.h + r.y - baseline);
        CTLineDraw(line, context.get());
      }

      std::unordered_map<int, mac::Font> m_fonts;
#else
      void widen(std::string_view value)
      {
        m_wide.resize(value.size());
        const int count =
          MultiByteToWideChar(CP_UTF8, 0, value.data(), static_cast<int>(value.size()), m_wide.data(), static_cast<int>(m_wide.size()));
        m_wide.resize(static_cast<size_t>(std::max(count, 0)));
      }

      const Gdiplus::Font& font(int quarter, bool bold)
      {
        auto& f = m_fonts[quarter * 2 + (bold ? 1 : 0)];
        if (!f)
          f.reset(new Gdiplus::Font(
            m_family, static_cast<float>(quarter) / 4, bold ? Gdiplus::FontStyleBold : Gdiplus::FontStyleRegular, Gdiplus::UnitPixel
          ));
        return *f;
      }

      void resize(int width, int height)
      {
        m_graphics.reset();
        m_surface.reset();
        m_surface_width = width;
        m_surface_height = height;
        m_scratch.assign(static_cast<size_t>(width) * static_cast<size_t>(height), 0);
        m_surface.reset(new Gdiplus::Bitmap(width, height, width * 4, PixelFormat32bppPARGB, reinterpret_cast<BYTE*>(m_scratch.data())));
        m_graphics.reset(new Gdiplus::Graphics(m_surface.get()));
        // ClearType cannot write alpha; grey antialiasing can.
        m_graphics->SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
      }

      void measure(Run& r, const Gdiplus::Font& f)
      {
        Gdiplus::RectF box;
        m_graphics->MeasureString(m_wide.c_str(), static_cast<int>(m_wide.size()), &f, Gdiplus::PointF(0, 0), m_format.get(), &box);
        r.width = box.Width;
        r.height = box.Height;
      }

      void rasterise(Run& r, const Gdiplus::Font& f, int pad)
      {
        r.drawn = true;
        const int w = std::min(whole(std::ceil(r.width)) + 2 * pad, maxWidth);
        const int h = std::min(whole(std::ceil(r.height)) + 2 * pad, maxHeight);
        if (w > m_surface_width || h > m_surface_height)
          resize(std::max(m_surface_width, (w + 255) & ~255), std::max(m_surface_height, (h + 31) & ~31));
        for (int y = 0; y < h; ++y)
          std::memset(line(y), 0, static_cast<size_t>(w) * 4);
        m_graphics->DrawString(
          m_wide.c_str(), static_cast<int>(m_wide.size()), &f, Gdiplus::PointF(static_cast<float>(pad), static_cast<float>(pad)),
          m_format.get(), m_brush.get()
        );
        m_graphics->Flush(Gdiplus::FlushIntentionSync);
        store(r, inked(w, h), pad);
      }

      uint32_t* line(int y)
      {
        return m_scratch.data() + static_cast<size_t>(y) * static_cast<size_t>(m_surface_width);
      }

      Bounds inked(int w, int h)
      {
        Bounds box{w, h, 0, 0};
        for (int y = 0; y < h; ++y)
        {
          const uint32_t* src = line(y);
          for (int x = 0; x < w; ++x)
          {
            if (!(src[x] >> 24))
              continue;
            box.x0 = std::min(box.x0, x);
            box.x1 = std::max(box.x1, x + 1);
            box.y0 = std::min(box.y0, y);
            box.y1 = y + 1;
          }
        }
        return box;
      }

      void store(Run& r, Bounds box, int pad)
      {
        if (box.empty())
          return;
        r.x = box.x0 - pad;
        r.y = box.y0 - pad;
        r.w = box.x1 - box.x0;
        r.h = box.y1 - box.y0;
        const size_t size = static_cast<size_t>(r.w) * static_cast<size_t>(r.h);
        r.mask = std::make_unique_for_overwrite<uint8_t[]>(size);
        m_bytes += size;
        uint8_t* out = r.mask.get();
        for (int y = box.y0; y < box.y1; ++y)
        {
          const uint32_t* src = line(y);
          for (int x = box.x0; x < box.x1; ++x)
            *out++ = static_cast<uint8_t>(src[x] >> 24);
        }
      }

      ULONG_PTR m_token = 0;
      std::unique_ptr<Gdiplus::FontFamily> m_body;
      const Gdiplus::FontFamily* m_family = nullptr;
      std::unique_ptr<Gdiplus::StringFormat> m_format;
      std::unique_ptr<Gdiplus::SolidBrush> m_brush;
      std::vector<uint32_t> m_scratch;
      int m_surface_width = 0, m_surface_height = 0;
      std::unique_ptr<Gdiplus::Bitmap> m_surface;
      std::unique_ptr<Gdiplus::Graphics> m_graphics;
      std::unordered_map<int, std::unique_ptr<Gdiplus::Font>> m_fonts;
      std::wstring m_wide;
#endif
      std::unordered_map<std::string, Run> m_runs;
      size_t m_bytes = 0;
      std::string m_key;
    };

    Typesetter& typesetter()
    {
      static Typesetter instance;
      return instance;
    }

    void stamp(const Run& run, int x, int y, Bounds area, uint32_t paint)
    {
      area = intersect(area, {x, y, x + run.w, y + run.h});
      if (area.empty())
        return;
      for (int row = area.y0; row < area.y1; ++row)
      {
        const uint8_t* mask = run.mask.get() + static_cast<size_t>(row - y) * static_cast<size_t>(run.w) + static_cast<size_t>(area.x0 - x);
        uint32_t* dst = target.row(row) + area.x0;
        for (int i = 0, count = area.x1 - area.x0; i < count; ++i)
        {
          if (mask[i] == 255)
            over(dst[i], paint);
          else if (mask[i])
            over(dst[i], scale(paint, mask[i]));
        }
      }
    }
  } // namespace

  void begin_paint(uint32_t* bgra, int width, int height)
  {
    const bool usable = bgra && width > 0 && height > 0;
    target.pixels = usable ? bgra : nullptr;
    target.width = usable ? width : 0;
    target.height = usable ? height : 0;
    target.clip = {0, 0, target.width, target.height};
    target.saved.clear();
    ++target.frame;
  }

  void end_paint()
  {
    if (!target.pixels)
      return;
    target.pixels = nullptr;
    target.clip = {};
    target.saved.clear();
    typesetter().trim(target.frame);
  }

  void clip(Rect r)
  {
    target.saved.push_back(target.clip);
    target.clip = intersect(target.clip, bounds(r.x, r.y, r.x + r.w, r.y + r.h));
  }

  void unclip()
  {
    if (target.saved.empty())
      return;
    target.clip = target.saved.back();
    target.saved.pop_back();
  }

  // Hit tests use this so rows scrolled out of a clipped list stay inert.
  bool visible(Point p)
  {
    const Bounds& c = target.clip;
    return target.saved.empty() || (p.x >= static_cast<float>(c.x0) && p.x < static_cast<float>(c.x1) && p.y >= static_cast<float>(c.y0) &&
                                    p.y < static_cast<float>(c.y1));
  }

  void fill(Rect r, Color color, float radius)
  {
    const uint32_t paint = premultiply(color);
    if (!target.pixels || !paint || !(r.w > 0 && r.h > 0))
      return;
    fill_rounded(r, paint, radius);
  }

  // The stroke lies inside `r`, so an outline never spills past its panel.
  void outline(Rect r, Color color, float thickness, float radius)
  {
    const uint32_t paint = premultiply(color);
    if (!target.pixels || !paint || !(r.w > 0 && r.h > 0 && thickness > 0))
      return;
    if (2 * thickness >= std::min(r.w, r.h))
      return fill_rounded(r, paint, radius);
    const Rounded outer{r, radius};
    const Rounded inner{inset(r, thickness), outer.radius - thickness};
    shade_rim(
      r, std::max(thickness, outer.radius) + 1, paint, [&](float x, float y) { return outer.coverage(x, y) - inner.coverage(x, y); }
    );
  }

  void line(Point a, Point b, Color color, float thickness)
  {
    const uint32_t paint = premultiply(color);
    if (!target.pixels || !paint || !(thickness > 0))
      return;
    if (a.y == b.y)
      rule(a.x, b.x, a.y, thickness, true, paint);
    else if (a.x == b.x)
      rule(a.y, b.y, a.x, thickness, false, paint);
    else
      stroke(a, b, thickness, paint);
  }

  void triangle(Point a, Point b, Point c, Color color)
  {
    const uint32_t paint = premultiply(color);
    const float area = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    if (!target.pixels || !paint || !(area != 0))
      return;
    struct Side
    {
      float a, b, c;
    };
    // Signed distance to each side, positive inside for either winding.
    const auto side = [area](Point p, Point q)
    {
      const float dx = q.x - p.x, dy = q.y - p.y;
      const float k = (area > 0 ? 1.f : -1.f) / std::max(std::sqrt(dx * dx + dy * dy), 1e-6f);
      return Side{-dy * k, dx * k, (dy * p.x - dx * p.y) * k};
    };
    const Side sides[3] = {side(a, b), side(b, c), side(c, a)};
    shade(
      bounds(std::min({a.x, b.x, c.x}) - 1, std::min({a.y, b.y, c.y}) - 1, std::max({a.x, b.x, c.x}) + 1, std::max({a.y, b.y, c.y}) + 1),
      paint,
      [&](float x, float y)
      {
        float nearest = 1;
        for (const Side& s : sides)
          nearest = std::min(nearest, s.a * x + s.b * y + s.c);
        return std::clamp(nearest + .5f, 0.f, 1.f);
      }
    );
  }

  void circle(Point centre, float radius, Color color, bool filled, float thickness)
  {
    const uint32_t paint = premultiply(color);
    if (!target.pixels || !paint || !(radius > 0) || !(filled || thickness > 0))
      return;
    const float half = filled ? 0 : thickness / 2, reach = radius + half + 1;
    shade(
      bounds(centre.x - reach, centre.y - reach, centre.x + reach, centre.y + reach), paint,
      [&](float x, float y)
      {
        const float dx = x - centre.x, dy = y - centre.y, distance = std::sqrt(dx * dx + dy * dy);
        const float inside = filled ? radius - distance : half - std::abs(distance - radius);
        return std::clamp(inside + .5f, 0.f, 1.f);
      }
    );
  }

  void mesh(std::span<const Vertex> vertices, std::span<const uint32_t> indices)
  {
    if (!target.pixels || target.clip.empty())
      return;
    for (size_t i = 0; i + 2 < indices.size(); i += 3)
    {
      const uint32_t a = indices[i], b = indices[i + 1], c = indices[i + 2];
      if (a < vertices.size() && b < vertices.size() && c < vertices.size())
        gouraud(corner(vertices[a]), corner(vertices[b]), corner(vertices[c]));
    }
  }

  float measure(std::string_view value, float size, bool bold)
  {
    if (value.empty())
      return 0;
    const Run* run = typesetter().run(value, size, bold, false, target.frame);
    return run ? run->width : 0;
  }

  // Single line: aligned across r.w, centred over r.h (top at r.y when r.h is
  // 0) and cut at the rect's left and right edges when r.w is positive.
  void text(Rect r, std::string_view value, Color color, float size, Align align, bool bold)
  {
    const uint32_t paint = premultiply(color);
    if (!target.pixels || !paint || value.empty())
      return;
    const Run* run = typesetter().run(value, size, bold, true, target.frame);
    if (!run || !run->mask)
      return;
    const float x = r.x + (align == center ? (r.w - run->width) / 2 : align == right ? r.w - run->width : 0);
    const float y = r.h > 0 ? r.y + (r.h - run->height) / 2 : r.y;
    Bounds area = target.clip;
    if (r.w > 0)
    {
      area.x0 = std::max(area.x0, whole(std::floor(r.x)));
      area.x1 = std::min(area.x1, whole(std::ceil(r.x + r.w)));
    }
    stamp(*run, whole(std::round(x)) + run->x, whole(std::round(y)) + run->y, area, paint);
  }

  // `source` is in bitmap pixels (negative extents mirror); `radians` turns
  // the art clockwise about the centre of `dest`.
  void bitmap(const uint32_t* bgra, int width, int height, Rect source, Rect dest, Color tint, float radians)
  {
    if (!target.pixels || !bgra || !(dest.w > 0 && dest.h > 0) || source.w == 0 || source.h == 0 || !(tint >> 24))
      return;
    const Texture art{
      bgra,
      width,
      std::max(0, whole(std::floor(std::min(source.x, source.x + source.w)))),
      std::max(0, whole(std::floor(std::min(source.y, source.y + source.h)))),
      std::min(width, whole(std::ceil(std::max(source.x, source.x + source.w)))),
      std::min(height, whole(std::ceil(std::max(source.y, source.y + source.h))))
    };
    if (art.x0 >= art.x1 || art.y0 >= art.y1)
      return;
    const Tint tinted{tint};
    const float c = radians == 0 ? 1 : std::cos(radians), s = radians == 0 ? 0 : std::sin(radians);
    const float cx = dest.x + dest.w / 2, cy = dest.y + dest.h / 2;
    const float ex = (std::abs(c) * dest.w + std::abs(s) * dest.h) / 2;
    const float ey = (std::abs(s) * dest.w + std::abs(c) * dest.h) / 2;
    const Bounds area = intersect(target.clip, bounds(cx - ex, cy - ey, cx + ex, cy + ey));
    if (area.empty())
      return;
    if (radians == 0 && source.w == dest.w && source.h == dest.h && integral(dest.x) && integral(dest.y) && integral(dest.w) &&
        integral(dest.h) && integral(source.x) && integral(source.y))
      return copy_art(art, whole(source.x - dest.x), whole(source.y - dest.y), area, tinted);

    const float kx = source.w / dest.w, ky = source.h / dest.h;
    for (int y = area.y0; y < area.y1; ++y)
    {
      const float px = static_cast<float>(area.x0) + .5f - cx, py = static_cast<float>(y) + .5f - cy;
      float lx = px * c + py * s + dest.w / 2, ly = py * c - px * s + dest.h / 2;
      uint32_t* dst = target.row(y);
      for (int x = area.x0; x < area.x1; ++x, lx += c, ly -= s)
      {
        const float coverage = std::min(std::min(lx, dest.w - lx), std::min(ly, dest.h - ly)) + .5f;
        if (coverage > 0)
          cover(dst[x], tinted(art.sample(source.x + lx * kx - .5f, source.y + ly * ky - .5f)), coverage);
      }
    }
  }
} // namespace sky::ui
