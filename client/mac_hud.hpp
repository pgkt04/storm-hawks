#pragma once
#include "canvas.hpp"
#include "mac_font.hpp"
#include <array>
#include <stdexcept>
#include <string>
#include <unordered_map>

namespace sky::mac
{
  class HudArt
  {
    friend class HudPainter;

    static std::array<CGFloat, 4> rgba(ui::Color ink)
    {
      return {(ink >> 16 & 255) / 255., (ink >> 8 & 255) / 255., (ink & 255) / 255., (ink >> 24) / 255.};
    }

    Owned<CGGradientRef> gradient(ui::Color from, ui::Color to) const
    {
      const auto a = rgba(from), b = rgba(to);
      const CGFloat stops[]{a[0], a[1], a[2], a[3], b[0], b[1], b[2], b[3]};
      return Owned<CGGradientRef>(CGGradientCreateWithColorComponents(rgb.get(), stops, nullptr, 2));
    }

    static Owned<CGPathRef> outline(CTFontRef font, std::string_view title, CGRect box)
    {
      const Owned<CGMutablePathRef> path(CGPathCreateMutable());
      auto offset = CGAffineTransformIdentity;
      for (const UniChar ch : title)
      {
        CGGlyph glyph;
        if (!CTFontGetGlyphsForCharacters(font, &ch, &glyph, 1))
          throw std::runtime_error("Could not load HUD lettering");
        const Owned<CGPathRef> letter(CTFontCreatePathForGlyph(font, glyph, nullptr));
        if (letter)
          CGPathAddPath(path.get(), &offset, letter.get());
        offset.tx += CTFontGetAdvancesForGlyphs(font, kCTFontOrientationHorizontal, &glyph, nullptr, 1);
      }
      const CGRect bounds = CGPathGetPathBoundingBox(path.get());
      const CGFloat sx = box.size.width / bounds.size.width, sy = box.size.height / bounds.size.height, tilt = .18 * sy;
      const CGFloat top = CGRectGetMaxY(bounds);
      const auto fit = CGAffineTransformMake(sx, 0, tilt, -sy, box.origin.x - bounds.origin.x * sx - top * tilt, box.origin.y + top * sy);
      return Owned<CGPathRef>(CGPathCreateCopyByTransformingPath(path.get(), &fit));
    }

    struct Label
    {
      Owned<CTLineRef> line;
      CGFloat width = 0, baseline = 0;
      uint32_t used = 0;
    };

    const Label& layout(std::string_view text, int size, float width)
    {
      key.assign(text);
      key.append(reinterpret_cast<const char*>(&size), sizeof(size));
      key.append(reinterpret_cast<const char*>(&width), sizeof(width));
      const auto [entry, fresh] = labels.try_emplace(key);
      Label& label = entry->second;
      label.used = frame;
      if (fresh)
      {
        const auto& font = fonts.try_emplace(size, size, true).first->second;
        label.line = font.line(text);
        if (!label.line)
          return label;
        CGFloat ascent, descent;
        label.width = CTLineGetTypographicBounds(label.line.get(), &ascent, &descent, nullptr);
        if (label.width > width)
        {
          const auto dots = font.line("\u2026");
          label.line.reset(CTLineCreateTruncatedLine(label.line.get(), width, kCTLineTruncationEnd, dots.get()));
          if (!label.line)
            return label;
          label.width = CTLineGetTypographicBounds(label.line.get(), &ascent, &descent, nullptr);
        }
        label.baseline = (ascent - descent) / 2;
      }
      return label;
    }

    Owned<CGColorSpaceRef> rgb{CGColorSpaceCreateDeviceRGB()};
    Owned<CGGradientRef> veil = gradient(0xbc041e33, 0x00041e33), shine = gradient(0xffffed91, 0xffffa730);
    Owned<CGPathRef> series, title;
    std::unordered_map<int, Font> fonts;
    std::unordered_map<std::string, Label> labels;
    std::string key;
    uint32_t frame = 0;

  public:
    HudArt()
    {
      const Owned<CTFontRef> heavy(CTFontCreateWithName(CFSTR("HelveticaNeue-CondensedBlack"), 100, nullptr));
      series = outline(heavy.get(), "STORM HAWKS", CGRectMake(45, 55, 346, 41));
      title = outline(heavy.get(), "SKY RACE", CGRectMake(24, 108, 391, 71));
    }
  };

  class HudPainter
  {
    HudArt& m_art;
    Owned<CGContextRef> m_context;
    CGContextRef m_g;

    void fill(ui::Color ink)
    {
      CGContextSetFillColor(m_g, HudArt::rgba(ink).data());
    }

    void stroke(ui::Color ink, float thickness)
    {
      CGContextSetStrokeColor(m_g, HudArt::rgba(ink).data());
      CGContextSetLineWidth(m_g, thickness);
    }

  protected:
    HudPainter(HudArt& art, uint32_t* pixels, int width, int height, float scale)
        : m_art(art),
          m_context(CGBitmapContextCreate(
            pixels, width, height, 8, width * 4, art.rgb.get(), kCGBitmapByteOrder32Little | uint32_t(kCGImageAlphaPremultipliedFirst)
          )),
          m_g(m_context.get())
    {
      if (!m_g)
        throw std::runtime_error("Could not wrap HUD surface");
      if (art.labels.size() > 512)
        std::erase_if(art.labels, [&](const auto& item) { return item.second.used != art.frame; });
      ++art.frame;
      CGContextClearRect(m_g, CGRectMake(0, 0, width, height));
      CGContextSetShouldSmoothFonts(m_g, false);
      CGContextSetFillColorSpace(m_g, art.rgb.get());
      CGContextSetStrokeColorSpace(m_g, art.rgb.get());
      CGContextTranslateCTM(m_g, 0, height);
      CGContextScaleCTM(m_g, scale, -scale);
    }

    void label(std::string_view text, float x, float y, float width, int size, ui::Color ink, ui::Align align = ui::left)
    {
      if (text.size() > 512)
      {
        size_t end = 512;
        while (end > 0 && (text[end] & 0xc0) == 0x80)
          --end;
        text = text.substr(0, end);
      }
      if (text.empty())
        return;
      const float padding = size / 6.f;
      x += padding;
      width -= 2 * padding;
      const auto& label = m_art.layout(text, size, width);
      if (!label.line)
        return;
      const CGFloat space = width - label.width;
      CGContextSaveGState(m_g);
      CGContextClipToRect(m_g, CGRectMake(x, y - size, width, size * 2));
      CGContextTranslateCTM(m_g, x + (align == ui::center ? space / 2 : align == ui::right ? space : 0), y + label.baseline);
      CGContextScaleCTM(m_g, 1, -1);
      CGContextSetTextMatrix(m_g, CGAffineTransformIdentity);
      CGContextSetTextPosition(m_g, 0, 0);
      fill(ink);
      CTLineDraw(label.line.get(), m_g);
      CGContextRestoreGState(m_g);
    }

    void box(float x, float y, float width, float height, ui::Color ink)
    {
      fill(ink);
      CGContextFillRect(m_g, CGRectMake(x, y, width, height));
    }

    void shape(ui::Color ink, std::initializer_list<CGPoint> points)
    {
      fill(ink);
      CGContextAddLines(m_g, points.begin(), points.size());
      CGContextClosePath(m_g);
      CGContextFillPath(m_g);
    }

    void line(float x, float y, float x2, float y2, ui::Color ink, float thickness = 1.5f)
    {
      stroke(ink, thickness);
      const CGPoint points[]{{x, y}, {x2, y2}};
      CGContextStrokeLineSegments(m_g, points, 2);
    }

    void disc(float x, float y, float radius, ui::Color ink)
    {
      fill(ink);
      CGContextFillEllipseInRect(m_g, CGRectMake(x - radius, y - radius, 2 * radius, 2 * radius));
    }

    void ring(float x, float y, float radius, ui::Color ink, float thickness)
    {
      stroke(ink, thickness);
      CGContextStrokeEllipseInRect(m_g, CGRectMake(x - radius, y - radius, 2 * radius, 2 * radius));
    }

    template <typename Draw> void transformed(float x, float y, float scale, Draw draw)
    {
      CGContextSaveGState(m_g);
      CGContextTranslateCTM(m_g, x, y);
      CGContextScaleCTM(m_g, scale, scale);
      draw();
      CGContextRestoreGState(m_g);
    }

    void lettering(ui::Color navy, ui::Color ivory)
    {
      CGContextSaveGState(m_g);
      stroke(navy, 9);
      CGContextSetLineJoin(m_g, kCGLineJoinRound);
      fill(ivory);
      CGContextAddPath(m_g, m_art.series.get());
      CGContextStrokePath(m_g);
      CGContextAddPath(m_g, m_art.series.get());
      CGContextFillPath(m_g);
      CGContextAddPath(m_g, m_art.title.get());
      CGContextStrokePath(m_g);
      CGContextAddPath(m_g, m_art.title.get());
      CGContextClip(m_g);
      CGContextDrawLinearGradient(m_g, m_art.shine.get(), {0, 103}, {0, 185}, 0);
      CGContextRestoreGState(m_g);
    }

    void veil(float height)
    {
      CGContextSaveGState(m_g);
      CGContextClipToRect(m_g, CGRectMake(0, 0, 581, height));
      CGContextDrawLinearGradient(m_g, m_art.veil.get(), {0, 0}, {582, 0}, 0);
      CGContextRestoreGState(m_g);
    }
  };
} // namespace sky::mac
