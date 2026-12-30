#include "artwork.hpp"
#include "route.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <complex>
#include <cstring>
#include <fstream>
#include <span>
#include <stdexcept>

namespace sky
{
  namespace
  {
    using ui::Color;
    using ui::Point;
    using ui::Rect;

    constexpr Color navy = 0xee051521, opaqueNavy = 0xff051521, gold = 0xffffcb4d, aqua = 0xff55e3d1;
    constexpr Color ivory = 0xfffffae5, crystalBlue = 0xff62afff, white = 0xffffffff;

    // Seconds on the simulation clock. The original countdown starts 2.2 s after a
    // course has loaded, so the screen is gone well before "Ready".
    constexpr float fillTime = .35f, coverHold = .45f, coverTime = .8f;
    constexpr float titleHold = 1.5f, titleTime = 2.f;

    Color fade(Color color, float alpha)
    {
      const float a = static_cast<float>(color >> 24) * alpha;
      return (color & 0xffffff) | static_cast<Color>(a + .5f) << 24;
    }

    // PlayerStatus averages three landmark transforms.
    using Complex = std::complex<float>;

    struct Landmark
    {
      Complex world, pixel;
    };

    struct Chart
    {
      Complex scale, origin;

      explicit Chart(const std::array<Landmark, 3>& marks)
      {
        for (size_t i = 0; i < marks.size(); ++i)
        {
          const auto& [a, p] = marks[i];
          const auto& [b, q] = marks[(i + 1) % marks.size()];
          const Complex k = (p - q) / (a - b);
          scale += k / 3.f;
          origin += (p - k * a) / 3.f;
        }
      }

      Complex operator()(Vec3 v) const
      {
        return scale * Complex(v.x, v.z) + origin;
      }
    };

    // Landmark pixels count down the map, as authored.
    constexpr Landmark at(float x, float z, float px, float py)
    {
      return {{x, z}, {px, -py}};
    }

    enum Region
    {
      saharr,
      cave,
      town
    };

    const Chart& chart(int region)
    {
      static const Chart charts[] = {
        // The authored landmarks of this map miss its painted road by up to 40 m,
        // so these are road corners. The other two are PlayerStatus.py's own.
        Chart{{{at(-278, 447, 37.5f, 51.5f), at(185, 97, 124.5f, 117.2f), at(-149, 31, 61.8f, 130)}}},
        Chart{{{at(-417.15f, 198.83f, 36, 71), at(662.51f, 698.67f, 123, 32), at(669.43f, -633.7f, 123, 138)}}},
        Chart{{{at(-200.74f, 383.71f, 65, 50), at(-131.76f, 382.46f, 117, 52), at(-170.4f, 303.24f, 88, 110)}}}
      };
      return charts[region];
    }

    // The disc on each 173 pixel square, and the painted part inside its rim.
    constexpr float discRadius = 86.5f, paintedRadius = 69;
    constexpr Complex discCenter{discRadius, -discRadius};

    bool in_town(const Frame& f)
    {
      return f.mode == "world" && !f.custom;
    }

    struct Button
    {
      std::string_view art;
      unsigned key;
      const char *label, *tip;
    };

    // leftgui.py, with its tooltips.
    constexpr Button townButtons[] = {
      {"leftgui_main", VK_ESCAPE, "ESC", "Main menu."},
      {"leftgui_inventory", 'I', "I", "Check your inventory."},
      {"leftgui_chat", 'H', "H", "Say something."},
      {"leftgui_actions", VK_RBUTTON, "RMB", "Actions."},
      {"leftgui_help", VK_F1, "F1", "Help."}
    };
    constexpr float buttonLeft = 26, buttonTop = 172, buttonWidth = 46, buttonHeight = 50, buttonStep = 53;

    bool available(const Button& b, const Frame& f)
    {
      return b.key != 'I' || f.vehicle == "avatar";
    }

    const Button* button_at(float x, float y)
    {
      if (x < buttonLeft || x >= buttonLeft + buttonWidth || y < buttonTop)
        return nullptr;
      const auto row = static_cast<size_t>((y - buttonTop) / buttonStep);
      return row < std::size(townButtons) && y < buttonTop + static_cast<float>(row) * buttonStep + buttonHeight ? &townButtons[row]
                                                                                                                 : nullptr;
    }

    Point screen()
    {
      return {ui::input().width, ui::input().height};
    }

    // SKYART02: header, records sorted by name, then every image as one run-length stream.
    struct Header
    {
      char magic[8];
      uint32_t count, words;
    };

    struct Record
    {
      char name[24];
      uint16_t w, h, columns, rows;
      // Quarter turns already applied to the sheet, for the record only.
      uint32_t offset, turns;
    };

    static_assert(sizeof(Header) == 16 && sizeof(Record) == 40);
    constexpr uint32_t maxSprites = 1024, maxWords = 1u << 24;

    [[noreturn]] void reject()
    {
      throw std::runtime_error("Invalid interface art in artwork.bin");
    }

    // A control byte below 128 copies that many words plus one; any other repeats
    // the next word 2 to 129 times.
    void expand(std::span<const uint8_t> packed, std::span<uint32_t> words)
    {
      size_t in = 0, out = 0;
      while (in < packed.size())
      {
        const size_t control = packed[in++];
        const bool run = control >= 128;
        const size_t count = run ? control - 126 : control + 1, bytes = run ? 4 : count * 4;
        if (packed.size() - in < bytes || words.size() - out < count)
          reject();
        if (run)
        {
          uint32_t word;
          std::memcpy(&word, &packed[in], sizeof(word));
          std::fill_n(&words[out], count, word);
        }
        else
          std::memcpy(&words[out], &packed[in], bytes);
        in += bytes;
        out += count;
      }
      if (out != words.size())
        reject();
    }
  }

  ui::Color person_color(uint32_t id)
  {
    // Clear of the gold and aqua gates and of the blue crystals.
    constexpr Color palette[] = {0xffff5a4f, 0xffb78bff, 0xff8fe04a, 0xffff8fd0, 0xffff9a3c, 0xffd8c9a3, 0xff7f9dff, 0xffe06bff};
    return palette[(id - 1) % std::size(palette)];
  }

  const Artwork* Artwork::live = nullptr;

  // Draws in a scaled coordinate system of its own.
  struct Artwork::Canvas
  {
    const Artwork& art;
    float scale;
    Point origin{};

    Point point(float x, float y) const
    {
      return {origin.x + x * scale, origin.y + y * scale};
    }

    static Point tile_size(const Sprite& s)
    {
      return {static_cast<float>(s.w / s.columns - 2), static_cast<float>(s.h / s.rows - 2)};
    }

    // Size of the visible part of one tile.
    Point size(std::string_view name) const
    {
      const Sprite* s = art.find(name);
      return s ? tile_size(*s) : Point{};
    }

    // A part of a tile, in fractions of its visible size, on a rectangle of physical pixels.
    void part(std::string_view name, int tile, Rect unit, Rect dest, Color tint = white, float radians = 0) const
    {
      const Sprite* s = art.find(name);
      if (!s)
        return;
      const int count = s->columns * s->rows, index = (tile % count + count) % count;
      const Point extent = tile_size(*s);
      const float left = static_cast<float>(index % s->columns * (s->w / s->columns) + 1);
      const float top = static_cast<float>(index / s->columns * (s->h / s->rows) + 1);
      ui::bitmap(
        art.m_pixels.data() + s->offset, s->w, s->h,
        {left + unit.x * extent.x, top + unit.y * extent.y, unit.w * extent.x, unit.h * extent.y}, dest, tint, radians
      );
    }

    void image(std::string_view name, int tile, float x, float y, float zoom = 1, Color tint = white) const
    {
      const Point extent = size(name), corner = point(x, y);
      part(name, tile, {0, 0, 1, 1}, {corner.x, corner.y, extent.x * zoom * scale, extent.y * zoom * scale}, tint);
    }

    void centered(std::string_view name, float x, float y, float zoom) const
    {
      const Point extent = size(name);
      image(name, 0, x - extent.x * zoom / 2, y - extent.y * zoom / 2, zoom);
    }

    void circle(Point p, float r, Color color) const
    {
      ui::circle(point(p.x, p.y), r * scale, color);
    }

    void ring(Point p, float r, Color color, float width) const
    {
      ui::circle(point(p.x, p.y), r * scale, color, false, width * scale);
    }

    void line(Point a, Point b, Color color, float width) const
    {
      ui::line(point(a.x, a.y), point(b.x, b.y), color, width * scale);
    }

    float measure(float height, std::string_view value) const
    {
      return ui::measure(value, height * scale) / scale;
    }

    // One line starting at x, centred on the height of middle.
    void text(float x, float middle, float height, Color color, std::string_view value) const
    {
      constexpr float line_height = 1.3f;
      const Point corner = point(x, middle - height * line_height / 2);
      ui::text({corner.x, corner.y, (measure(height, value) + height) * scale, height * line_height * scale}, value, color, height * scale);
    }
  };

  Artwork::Artwork(const Path& data)
  {
    std::ifstream file(data / "artwork.bin", std::ios::binary | std::ios::ate);
    const std::streamoff length = file.tellg();
    Header header{};
    if (length < static_cast<std::streamoff>(sizeof(header)) || !file.seekg(0) ||
        !file.read(reinterpret_cast<char*>(&header), sizeof(header)))
      throw std::runtime_error("Missing or short artwork.bin");
    const size_t index = sizeof(Record) * header.count, rest = static_cast<size_t>(length) - sizeof(header);
    if (std::memcmp(header.magic, "SKYART02", 8) || header.count > maxSprites || header.words > maxWords || rest < index)
      reject();
    std::vector<uint8_t> body(rest);
    if (!file.read(reinterpret_cast<char*>(body.data()), static_cast<std::streamsize>(rest)))
      reject();

    m_sprites.reserve(header.count);
    for (uint32_t i = 0; i < header.count; ++i)
    {
      Record r;
      std::memcpy(&r, &body[i * sizeof(r)], sizeof(r));
      std::string name(r.name, strnlen(r.name, sizeof(r.name)));
      if (!r.columns || !r.rows || r.w / r.columns < 3 || r.h / r.rows < 3 || r.offset > header.words ||
          static_cast<uint32_t>(r.w) * r.h > header.words - r.offset || (!m_sprites.empty() && name <= m_sprites.back().name))
        reject();
      m_sprites.push_back({std::move(name), r.offset, r.w, r.h, r.columns, r.rows});
    }
    m_pixels.resize(header.words);
    expand(std::span(body).subspan(index), m_pixels);
    live = this;
  }

  Artwork::~Artwork()
  {
    if (live == this)
      live = nullptr;
  }

  const Artwork::Sprite* Artwork::find(std::string_view name) const
  {
    const auto found = std::ranges::lower_bound(m_sprites, name, {}, &Sprite::name);
    return found != m_sprites.end() && found->name == name ? &*found : nullptr;
  }

  void Artwork::update(const Frame& f)
  {
    if (m_mode.empty() && f.mode == "menu")
      m_title_start = f.seconds;
    if (m_mode != f.mode)
    {
      if (f.mode != "menu")
        m_title_start = -1;
      // Entering town and starting a stock race each load a space. Authored
      // courses run in the space that is already there.
      const bool loads = f.mode == "world" ? !m_mode.empty() : f.mode == "race" && m_mode == "world";
      m_cover_start = loads && !f.custom && !m_custom ? f.seconds : -1;
      m_mode = f.mode;
    }
    m_custom = f.custom;
    if (in_town(f))
    {
      // The town map covers 90 m around the tents. Riding further out needs
      // the course map; the gap keeps the border from flickering.
      const float range = std::abs(chart(town)(f.player) - discCenter);
      m_near_town = range < (m_near_town ? paintedRadius : paintedRadius * .88f);
    }
  }

  void Artwork::map(Canvas& c, const Frame& f) const
  {
    const bool racing = f.mode == "race";
    const int region = f.space == "cave_track" ? cave : racing || !m_near_town ? saharr : town;
    const float width = screen().x / c.scale, height = screen().y / c.scale;
    // In a race the disc takes the place of the radar; in town it sits above the control strip.
    const float radius = racing ? 98.f : 94.5f, zoom = radius / discRadius;
    const float cx = width - (racing ? 124.f : 120.5f), cy = height - (racing ? 126.f : 193.f);
    c.image("map", region, cx - radius, cy - radius, zoom);

    // Positions beyond the paint stay on the rim, as in the original.
    const auto locate = [&](Vec3 p)
    {
      Complex d = chart(region)(p) - discCenter;
      const float range = std::abs(d), rim = discRadius * .9f;
      if (range > rim)
        d *= rim / range;
      return Point{cx + d.real() * zoom, cy - d.imag() * zoom};
    };
    const auto marker = [&](Vec3 p, float size, Color color)
    {
      const Point m = locate(p);
      c.circle(m, size + 1.5f, navy);
      c.circle(m, size, color);
    };
    const Point me = locate(f.player);
    if (racing)
    {
      const bool guided = f.target >= 0 && static_cast<size_t>(f.target) < f.gates.size();
      if (guided)
      {
        const Point goal = locate(guidance(f));
        c.line(me, goal, navy, 4.5f);
        c.line(me, goal, gold, 2.5f);
      }
      for (size_t i = 0; i < f.gates.size(); ++i)
      {
        const bool next = guided && i == static_cast<size_t>(f.target);
        marker(f.gates[i], next ? 5.f : 4.f, next ? gold : aqua);
        if (next)
          c.ring(locate(f.gates[i]), 10 + 1.5f * std::sin(f.seconds * 5), gold, 2);
      }
    }
    for (const auto& actor : f.actors)
    {
      if (actor.pilot || actor.ghost || actor.id)
        continue;
      if (racing)
      {
        if (actor.model == "crystal_holder")
          continue;
        if (actor.model.starts_with("crystal"))
          marker(actor.position, 2.5f, crystalBlue);
        else if (actor.model.starts_with("boost"))
          marker(actor.position, 2.5f, gold);
      }
      else if (region == town && (actor.model.starts_with("vendor") || actor.model == "console"))
        marker(actor.position, 3, actor.model == "console" ? aqua : gold);
    }
    for (const auto& actor : f.actors)
    {
      if (!actor.ghost)
        continue;
      const Point m = locate(actor.position);
      c.centered("dot2", m.x, m.y, 1.25f);
    }
    for (const auto& actor : f.actors)
    {
      if (!actor.id)
        continue;
      if (racing)
        marker(actor.position, 4.5f, person_color(actor.id));
      else if (region == town && std::abs(chart(region)(actor.position) - discCenter) < paintedRadius)
        marker(actor.position, 2, ivory);
    }
    // The original dot does not show a direction, so a pointer goes with it.
    const float s = std::sin(f.heading), k = std::cos(f.heading);
    const auto nose = [&](float across, float ahead)
    {
      return c.point(me.x + across * k + ahead * s, me.y + across * s - ahead * k);
    };
    ui::triangle(nose(-7, 6), nose(0, 21), nose(7, 6), navy);
    ui::triangle(nose(-4.5f, 7.5f), nose(0, 17.5f), nose(4.5f, 7.5f), ivory);
    c.centered("dot", me.x, me.y, 1.25f);
  }

  void Artwork::holders(Canvas& c, const Frame& f) const
  {
    // RaceStatus.py's row: 77 pixels apart, each joined to the next by a clip.
    constexpr float zoom = .86f, step = 77 * zoom;
    const float left = screen().x / c.scale - 219, top = screen().y / c.scale - 312;
    for (int i = 0; i < 2; ++i)
      c.image("cc_connector", 0, left + static_cast<float>(i) * step + 49 * zoom, top + 33 * zoom, zoom);
    const Point tile = c.size("cc_holder");
    for (int i = 0; i < 3; ++i)
    {
      const float x = left + static_cast<float>(i) * step;
      c.image("cc_holder", f.held & 1 << i ? 0 : 2, x, top, zoom);
      const char digit[] = {static_cast<char>('1' + i), 0};
      c.text(x + .4335f * tile.x * zoom - c.measure(15, digit) / 2, top + .158f * tile.y * zoom, 15, opaqueNavy, digit);
    }
  }

  void Artwork::buttons(Canvas& c, const Frame& f) const
  {
    const Button* hovered = button_at(ui::input().x / c.scale, ui::input().y / c.scale);
    float y = buttonTop;
    for (const auto& b : townButtons)
    {
      const bool on = available(b, f), lit = on && hovered == &b;
      c.image(b.art, lit ? 1 : 0, buttonLeft, y, 1, on ? white : fade(white, .4f));
      const char* text = hovered == &b ? b.tip : b.label;
      const float x = buttonLeft + buttonWidth + 5, middle = y + buttonHeight / 2;
      const Point corner = c.point(x, middle - 11);
      ui::fill({corner.x, corner.y, (c.measure(14, text) + 12) * c.scale, 22 * c.scale}, navy, 5 * c.scale);
      c.text(x + 6, middle, 14, on ? lit ? gold : ivory : fade(ivory, .5f), text);
      y += buttonStep;
    }
  }

  void Artwork::loading(Canvas& c, float age) const
  {
    const Point window = screen();
    const float alpha = 1 - std::clamp((age - coverHold) / (coverTime - coverHold), 0.f, 1.f);
    const Color tint = fade(white, alpha);
    // Fill the window and keep the proportions of the art.
    const Point extent = c.size("loading");
    const float fit = std::max(window.x / extent.x, window.y / extent.y);
    const float u = window.x / (extent.x * fit) / 2, v = window.y / (extent.y * fit) / 2;
    c.part("loading", 0, {.5f - u, .5f - v, 2 * u, 2 * v}, {0, 0, window.x, window.y}, tint);

    // Loading.py and branding.py lay out an 800 x 600 screen: a child sits at
    // its align fraction of the room left over in the parent.
    const auto place = [&](std::string_view name, Point corner, Point room, float x, float y)
    {
      const Point s = c.size(name);
      return Point{corner.x + (room.x - s.x) * x, corner.y + (room.y - s.y) * y};
    };
    c.origin = {(window.x - 800 * c.scale) / 2, (window.y - 600 * c.scale) / 2};
    const Point frame = place("window", {}, {800, 600}, .5f, .5f);
    c.image("window", 0, frame.x, frame.y, 1, tint);
    const Point bar = place("progress", frame, c.size("window"), .449f, .676f);
    c.image("progress", 0, bar.x, bar.y, 1, tint);

    // Gauge.py clips the filled tile along a line slanted by a tenth. Whole pixel
    // rows, so that neighbouring strips do not blend into a seam.
    const Point gauge = c.size("progress");
    const float value = std::min(1.f, age / fillTime), slant = .1f * gauge.y / gauge.x;
    const float upper = std::clamp(value * (1 + slant), 0.f, 1.f);
    const float lower = std::clamp(value * (1 + slant) - slant, 0.f, 1.f);
    const Point corner = c.point(bar.x, bar.y);
    const float top = std::round(corner.y), bottom = std::round(corner.y + gauge.y * c.scale);
    for (float y = top; y < bottom; ++y)
    {
      const float v0 = (y - top) / (bottom - top), v1 = (y + 1 - top) / (bottom - top);
      const float filled = upper + (lower - upper) * (v0 + v1) / 2;
      if (filled > 0)
        c.part("progress", 1, {0, v0, filled, v1 - v0}, {corner.x, y, filled * gauge.x * c.scale, 1}, tint);
    }

    c.origin.y = window.y - 600 * c.scale;
    const Point strip = place("banner", {}, {800, 600}, .492f, 1);
    c.image("banner", 0, strip.x, strip.y, 1, tint);

    struct Logo
    {
      std::string_view art;
      float x, y;
    };

    constexpr Logo logos[] = {{"logos_abc", .288f, .661f},        {"logos_bell", .652f, .711f},      {"logos_bigworld", .47f, .667f},
                              {"logos_bitcasters", .073f, .558f}, {"logos_nerdcorps", .936f, .923f}, {"logos_telefilm", .795f, .635f}};
    for (const auto& logo : logos)
    {
      const Point p = place(logo.art, strip, c.size("banner"), logo.x, logo.y);
      c.image(logo.art, 0, p.x, p.y, 1, tint);
    }
  }

  void Artwork::title(Canvas& c, float age) const
  {
    const Point window = screen();
    const float alpha = 1 - std::clamp((age - titleHold) / (titleTime - titleHold), 0.f, 1.f);
    ui::fill({0, 0, window.x, window.y}, fade(opaqueNavy, alpha));
    const Point extent = c.size("splash");
    c.origin = {(window.x - extent.x * c.scale) / 2, (window.y - extent.y * c.scale) / 2};
    c.image("splash", 0, 0, 0, 1, fade(white, alpha));
  }

  void Artwork::hud(const Frame& f) const
  {
    const Point window = screen();
    if (window.x <= 0 || window.y <= 0)
      return;
    Canvas c{*this, std::min(window.x / 1280, window.y / 720)};
    if (in_town(f))
    {
      map(c, f);
      buttons(c, f);
    }
    else if (f.mode == "race")
    {
      // Authored courses keep the radar: they need not follow the painted roads.
      if (!f.custom)
        map(c, f);
      holders(c, f);
    }
  }

  void Artwork::cover(const Frame& f) const
  {
    const Point window = screen();
    if (window.x <= 0 || window.y <= 0)
      return;
    Canvas c{*this, std::min(window.x / 800, window.y / 600)};
    const float load_age = f.seconds - m_cover_start, title_age = f.seconds - m_title_start;
    if (m_cover_start >= 0 && load_age >= 0 && load_age < coverTime)
      loading(c, load_age);
    else if (m_title_start >= 0 && title_age >= 0 && title_age < titleTime)
      title(c, title_age);
  }

  void Artwork::draw(const Frame& f) const
  {
    hud(f);
    cover(f);
  }

  unsigned Artwork::button(const Frame& f, float x, float y)
  {
    if (!in_town(f))
      return 0;
    const Button* b = button_at(x, y);
    return b && available(*b, f) ? b->key : 0;
  }

  bool Artwork::garment(float x, float y, float size, int style, ui::Color bright, ui::Color dark)
  {
    if (!live || !live->find("object"))
      return false;
    const Canvas c{*live, 1};
    const Point extent = c.size("object");
    const float zoom = size / std::max(extent.x, extent.y);
    const float left = x + (size - extent.x * zoom) / 2, top = y + (size - extent.y * zoom) / 2;
    // Inventorybutton.setItem: outline, second dye, first dye, from tile 13 on.
    const int tile = 13 + std::clamp(style, 0, 2) * 4;
    c.image("object", tile, left, top, zoom);
    c.image("object", tile + 1, left, top, zoom, dark);
    c.image("object", tile + 2, left, top, zoom, bright);
    return true;
  }

  ui::Point Artwork::extent(std::string_view name)
  {
    return live ? Canvas{*live, 1}.size(name) : Point{};
  }

  bool Artwork::sprite(std::string_view name, ui::Rect dest, int tile, ui::Color tint, float radians)
  {
    if (!live || !live->find(name))
      return false;
    Canvas{*live, 1}.part(name, tile, {0, 0, 1, 1}, dest, tint, radians);
    return true;
  }

  bool ui::sprite(std::string_view name, Rect dest, int tile, Color tint, float radians)
  {
    return Artwork::sprite(name, dest, tile, tint, radians);
  }
}
