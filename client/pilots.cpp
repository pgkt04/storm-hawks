#include "pilots.hpp"
#include "canvas.hpp"
#include "game.hpp"
#include "pilot_mesh.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <format>
#include <iterator>
#include <utility>

namespace sky
{
  namespace
  {
    constexpr const char* classes[] = {"Mechanic", "Sharpshooter", "Leader", "Technician", "Navigator", "Alchemist"};
    constexpr const char* species[] = {"Human", "Merb", "Wallop"};
    constexpr const char* genders[] = {"Female", "Male"};
    constexpr const char* hairs[] = {"Bald", "Normal", "Mohawk"};
    constexpr const char* outfits[] = {"Civilian", "Armour", "Flightsuit"};
    constexpr const char* classIcons[] = {"mechanic", "sharpshooter", "leader", "technician", "navigator", "alchemist"};
    constexpr const char* speciesIcons[] = {"human", "merb", "wallop"};
    // Request names in Field order, as the session reports them.
    constexpr const char* fields[] = {"class",      "species",     "gender",      "hair",           "clothes",       "eyeColour",
                                      "skinColour", "hairColour1", "hairColour2", "clothesColour1", "clothesColour2"};

    constexpr ui::Color bronze = 0xffe6dccd, outline = 0xff2e1509, alarm = 0xff8c1c10, faded = 0x70ffffff;
    // Small print on brass and wood, where an outline would close up the letters.
    constexpr ui::Color engraved = 0xff331a0b;
    constexpr size_t nameLength = 15;

    // The layers are laid out in pixels of the original artwork.
    constexpr float selectionWidth = 435, creationWidth = 519, panelHeight = 602;
    constexpr float rowHeight = 128, knobWidth = 30;
    constexpr ui::Rect pane{152, 70, 270, 384}, rail{398, 92, 24, 340};
    constexpr int visibleNames = 5;

    // A captioned button. The caption bounds are fractions of the sprite.
    struct Plate
    {
      const char* sprite;
      float width, height, size;
      ui::Rect caption;
    };

    constexpr Plate thickShort{"thick_short", 152, 51, 27, {.3f, .184f, .54f, .612f}};
    constexpr Plate thinLong{"thin_long", 163, 32, 17, {.168f, .167f, .745f, .733f}};
    constexpr Plate thinMedium{"thin_medium", 138, 32, 17, {.191f, .167f, .706f, .733f}};

    // Art is shrunk to fit small windows and grows only past the 720-line layout.
    float art_scale(float width, float height)
    {
      const float fit = std::min(height / 614, width / 760);
      return fit < 1 ? fit : std::max(1.f, std::min(width / 1280, height / 720));
    }

    // Where the menu camera puts the pilot: 1.1 m left of its axis, 3.1 m away.
    float pilot_x(float width, float height)
    {
      return width / 2 - .3226f * std::min(height, width / 1.2f);
    }

    // The painted strip runs slightly past the knob's travel at both ends.
    void skin_ramp(ui::Rect rect, int kind)
    {
      static const auto ramps = []
      {
        std::array<std::array<ui::Color, 290>, 2> colours{};
        for (int i = 0; i < 2; ++i)
        {
          for (int x = 0; x < 290; ++x)
          {
            const int value = std::clamp(((x - 9) * 255 + 138) / 277, 0, 255);
            const auto c = species_skin(i + 1, value);
            const auto channel = [](float v) { return static_cast<uint32_t>(v * 255 + .5f); };
            colours[i][x] = 0xff000000 | (channel(c.x) << 16) | (channel(c.y) << 8) | channel(c.z);
          }
        }
        return colours;
      }();
      ui::bitmap(ramps[kind - 1].data(), 290, 1, {0, 0, 290, 1}, rect, 0xffffffff);
    }

    // Matches the names the session accepts, so typing cannot build a bad request.
    bool nameable(char c)
    {
      return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == ' ' || c == '-' || c == '_' || c == '\'' ||
             c == '.';
    }

    std::string_view trimmed(std::string_view text)
    {
      const auto first = text.find_first_not_of(' ');
      if (first == std::string_view::npos)
        return {};
      return text.substr(first, text.find_last_not_of(' ') - first + 1);
    }

    bool same_name(std::string_view a, std::string_view b)
    {
      const auto lower = [](char c)
      {
        return c >= 'A' && c <= 'Z' ? static_cast<char>(c + 32) : c;
      };
      return std::ranges::equal(a, b, {}, lower, lower);
    }

    // Greedy word wrap. Explicit line breaks are kept.
    std::vector<std::string> wrap(std::string_view text, float size, float width)
    {
      std::vector<std::string> lines(1);
      while (!text.empty())
      {
        const auto end = text.find_first_of(" \n");
        const auto word = text.substr(0, end);
        const auto joined = lines.back().empty() ? std::string(word) : std::format("{} {}", lines.back(), word);
        if (lines.back().empty() || ui::measure(joined, size, true) <= width)
          lines.back() = joined;
        else
          lines.emplace_back(word);
        if (end == std::string_view::npos)
          break;
        if (text[end] == '\n')
          lines.emplace_back();
        text.remove_prefix(end + 1);
      }
      return lines;
    }
  }

  // One original layer on screen. Positions are in artwork pixels.
  struct Pilots::Page
  {
    float x, y, scale;
    // False beneath a dialog: drawn, but deaf.
    bool live = true;
    std::string tip;

    ui::Rect at(ui::Rect r) const
    {
      return {x + r.x * scale, y + r.y * scale, r.w * scale, r.h * scale};
    }

    void image(std::string_view sprite, ui::Rect r, int tile = 0, bool enabled = true) const
    {
      ui::sprite(sprite, at(r), tile, enabled ? ui::white : faded);
    }

    // Outlined like the Bronic font, squeezed to the available width.
    void write(ui::Rect r, std::string_view text, float size, ui::Align align = ui::left, ui::Color color = bronze) const
    {
      r = at(r);
      size *= scale;
      const float width = ui::measure(text, size, true);
      if (width > r.w)
        size *= r.w / width;
      if (color == bronze)
      {
        constexpr ui::Point corners[] = {{-1, -1}, {1, -1}, {-1, 1}, {1, 1}};
        for (const auto [dx, dy] : corners)
          ui::text({r.x + dx, r.y + dy, r.w, r.h}, text, outline, size, align, true);
      }
      ui::text(r, text, color, size, align, true);
    }

    bool over(ui::Rect r) const
    {
      return live && ui::hover(at(r));
    }

    void explain(ui::Rect r, std::string_view text)
    {
      if (over(r))
        tip = text;
    }

    // Original buttons carry normal, highlighted and pressed tiles.
    bool button(std::string_view sprite, ui::Rect r, std::string_view text, bool enabled = true)
    {
      explain(r, text);
      const int tile = !enabled || !over(r) ? 0 : ui::input().down ? 2 : 1;
      image(sprite, r, tile, enabled);
      return live && enabled && ui::clicked(at(r));
    }

    bool button(const Plate& plate, ui::Point p, std::string_view caption, std::string_view text, bool enabled = true)
    {
      const ui::Rect r{p.x, p.y, plate.width, plate.height};
      const bool pressed = button(plate.sprite, r, text, enabled);
      const auto& c = plate.caption;
      write({r.x + c.x * r.w, r.y + c.y * r.h, c.w * r.w, c.h * r.h}, caption, plate.size, ui::center, plate.size < 20 ? engraved : bronze);
      if (!enabled)
        ui::fill(at({r.x + 6, r.y + 4, r.w - 12, r.h - 8}), 0x90606b72, r.h / 2 * scale);
      return pressed;
    }

    bool enter() const
    {
      return live && ui::input().key[VK_RETURN];
    }

    void tooltip() const
    {
      if (tip.empty())
        return;
      const auto& in = ui::input();
      const float size = std::max(12.f, 15 * scale), width = ui::measure(tip, size, true) + 20, height = size + 14;
      const ui::Rect r{
        std::clamp(in.x - width / 2, 4.f, std::max(4.f, in.width - width - 4)),
        in.y + 24 + height < in.height ? in.y + 24 : in.y - height - 10, width, height
      };
      ui::fill(r, 0xf0cbcbcb, 7);
      ui::outline(r, 0xff101010, 2, 7);
      ui::text(r, tip, 0xff24170e, size, ui::center, true);
    }
  };

  void Pilots::reset()
  {
    m_pilots.clear();
    m_archived.clear();
    m_draft = {};
    m_mode.clear();
    m_error.clear();
    m_name.clear();
    m_selected = -1;
    m_grip = Nothing;
    m_scroll = 0;
    m_gear = false;
    m_closeup = false;
    m_stale = true;
    m_ask = Ask::none;
  }

  void Pilots::refresh(Game& game)
  {
    const auto rows = game.query("pilots");
    m_pilots.clear();
    m_mode.clear();
    // Selection is not ready for the first moments of the menu; ask again.
    if (rows.empty())
      return;
    const int previous = m_selected;
    for (const auto& row : rows)
    {
      if (row[0] == "status")
      {
        m_mode = row.at(1);
        m_selected = std::stoi(row.at(2));
        m_cap = std::stoi(row.at(3));
        m_facing = std::stoi(row.at(4));
        m_gear = row.at(5) == "1";
        continue;
      }
      Pilot p{row.at(1), row.at(2), std::stoi(row.at(3)), {}};
      for (size_t i = 0; i < p.look.size(); ++i)
        p.look[i] = std::stoi(row.at(i + 4));
      if (row[0] == "draft")
        m_draft = std::move(p);
      else
        m_pilots.push_back(std::move(p));
    }
    // A draft cannot change the archive.
    if (m_mode.empty())
    {
      m_closeup = false;
      m_archived.clear();
      for (const auto& row : game.query("pilots|archived"))
        m_archived.push_back(row.at(0));
    }
    if (m_selected != previous)
      m_scroll = std::clamp(m_scroll, rowHeight * (m_selected - 2), rowHeight * m_selected);
    m_stale = false;
  }

  bool Pilots::send(Game& game, const std::string& request)
  {
    m_error = game.command("pilots|" + request);
    m_stale = true;
    if (!m_error.empty())
      m_ask = Ask::notice;
    return m_error.empty();
  }

  // Drags send every step, so an accepted one only updates the mirror.
  bool Pilots::adjust(Game& game, int& mirror, int value, const std::string& request)
  {
    const bool current = !m_stale;
    if (!send(game, request))
      return false;
    mirror = value;
    m_stale = !current;
    return true;
  }

  void Pilots::set(Game& game, Field field, int value)
  {
    if (!adjust(game, m_draft.look[field], value, std::format("set|{}|{}", fields[field], value)))
      return;
    if (field == Clothes || field == Cloth1 || field == Cloth2)
    {
      m_gear = false;
      m_closeup = false;
    }
  }

  void Pilots::step(Game& game, Field field, int count, int by)
  {
    set(game, field, (m_draft.look[field] + by + count) % count);
  }

  void Pilots::turn(Game& game, int degrees)
  {
    degrees = (degrees % 360 + 360) % 360;
    if (degrees != m_facing)
      adjust(game, m_facing, degrees, std::format("turn|{}", degrees));
  }

  void Pilots::randomize(Game& game, bool everything)
  {
    std::string request = "set";
    const auto add = [&](Field field, int value)
    {
      request += std::format("|{}|{}", fields[field], value);
    };
    const auto roll = [&](int count)
    {
      return std::uniform_int_distribution<int>(0, count - 1)(m_random);
    };
    add(Eyes, roll(256));
    add(Skin, roll(256));
    // The original rolls both hair dyes as one shade.
    const int dye = roll(256);
    add(Hair1, dye);
    add(Hair2, dye);
    add(Hair, roll(std::size(hairs)));
    add(Cloth1, roll(256));
    add(Cloth2, roll(256));
    add(Clothes, roll(std::size(outfits)));
    if (everything)
    {
      add(Class, roll(std::size(classes)));
      add(Species, roll(std::size(species)));
      add(Gender, roll(std::size(genders)));
    }
    send(game, request);
  }

  void Pilots::save(Game& game)
  {
    const bool fresh = m_mode == "new";
    if (fresh && (listed(trimmed(m_name)) || shelved(trimmed(m_name))))
      m_ask = Ask::rename;
    else if (send(game, fresh ? "save|" + m_name : "save"))
    {
      m_name.clear();
      m_closeup = false;
    }
  }

  void Pilots::type()
  {
    const auto& in = ui::input();
    for (const char c : in.chars)
    {
      if (nameable(c) && m_name.size() < nameLength)
        m_name += c;
    }
    if (in.key[VK_BACK] && !m_name.empty())
      m_name.pop_back();
  }

  bool Pilots::listed(std::string_view candidate) const
  {
    return std::ranges::any_of(m_pilots, [&](const Pilot& p) { return same_name(p.name, candidate); });
  }

  bool Pilots::shelved(std::string_view candidate) const
  {
    return std::ranges::any_of(m_archived, [&](const std::string& n) { return same_name(n, candidate); });
  }

  std::string Pilots::free_name() const
  {
    for (int number = 2;; ++number)
    {
      const auto suffix = std::format(" {}", number);
      const auto stem = trimmed(trimmed(m_name).substr(0, nameLength - suffix.size()));
      auto candidate = std::string(stem) + suffix;
      if (!listed(candidate) && !shelved(candidate))
        return candidate;
    }
  }

  // Drag the pilot itself, or step it round with the arrows beside its name.
  void Pilots::turntable(Game& game, Page& page)
  {
    constexpr float degrees_per_pixel = .6f;
    const auto& in = ui::input();
    const ui::Rect stage{0, 0, page.x, in.height - 130 * page.scale};
    if (page.live && in.pressed && ui::hover(stage))
    {
      m_grip = Turntable;
      m_grab = static_cast<float>(m_facing) + in.x * degrees_per_pixel;
    }
    if (m_grip == Turntable)
      turn(game, static_cast<int>(std::lround(m_grab - in.x * degrees_per_pixel)));

    constexpr int notch = 15;
    const float centre = (pilot_x(in.width, in.height) - page.x) / page.scale;
    const float top = (in.height - page.y) / page.scale - 109;
    if (page.button("left", {centre - 168, top, 36, 41}, "Turn the pilot. You can also drag it."))
      turn(game, m_facing + notch);
    if (page.button("right", {centre + 132, top, 36, 41}, "Turn the pilot. You can also drag it."))
      turn(game, m_facing - notch);
  }

  void Pilots::entry(Page& page, const Pilot& pilot, float y, bool chosen) const
  {
    const auto& look = pilot.look;
    page.image("highlight", {pane.x, y, 270, 130}, chosen);
    const float left = pane.x + 11, width = 230;
    page.write({left, y + 10, width, 32}, pilot.name, 27);
    page.write({left, y + 52, width, 22}, "Level 1", 17);
    page.write({left + 90, y + 52, width - 90, 22}, pilot.gold + " gold", 17, ui::right);
    page.write({left, y + 74, width, 22}, classes[look[Class]], 17);
    page.write({left, y + 96, width, 22}, std::format("{} {}", species[look[Species]], genders[look[Gender]]), 17);
  }

  void Pilots::entries(Game& game, Page& page)
  {
    const int count = static_cast<int>(m_pilots.size());
    const float limit = rowHeight * static_cast<float>(std::max(0, count - 3));
    if (page.over(pane))
      m_scroll -= ui::input().wheel * rowHeight / 2;
    m_scroll = std::clamp(m_scroll, 0.f, limit);
    const float width = limit > 0 ? pane.w - rail.w : pane.w;

    ui::clip(page.at(pane));
    for (int i = 0; i < count; ++i)
    {
      const float y = pane.y + rowHeight * static_cast<float>(i) - m_scroll;
      if (y + rowHeight <= pane.y || y >= pane.y + pane.h)
        continue;
      entry(page, m_pilots[i], y, i == m_selected);
      // A second click on the chosen pilot must not restart anything.
      if (i != m_selected && page.over(pane) && ui::clicked(page.at({pane.x, y, width, rowHeight})))
        send(game, std::format("select|{}", i));
    }
    ui::unclip();
    if (limit > 0)
      scrollbar(page);
  }

  void Pilots::scrollbar(Page& page)
  {
    constexpr float knob_height = 19, travel = rail.h - knob_height;
    const float limit = rowHeight * static_cast<float>(m_pilots.size() - 3);
    page.image("scrollbar", {rail.x, pane.y - 1, rail.w, 386});
    if (page.button("up", {rail.x, pane.y - 1, 23, 24}, {}))
      m_scroll -= rowHeight;
    if (page.button("down", {rail.x, pane.y + 361, 23, 24}, {}))
      m_scroll += rowHeight;
    if (ui::input().pressed && page.over(rail))
      m_grip = Scrollbar;
    if (m_grip == Scrollbar)
      m_scroll = ((ui::input().y - page.y) / page.scale - rail.y - knob_height / 2) / travel * limit;
    m_scroll = std::clamp(m_scroll, 0.f, limit);
    page.image("scroll_knob", {rail.x, rail.y + m_scroll / limit * travel, 24, knob_height});
  }

  // The chosen name stands below the pilot, with the controls added offline.
  void Pilots::nameplate(Game& game, Page& page)
  {
    const auto& in = ui::input();
    const float centre = (pilot_x(in.width, in.height) - page.x) / page.scale;
    const float bottom = (in.height - page.y) / page.scale;
    page.write({centre - 123, bottom - 104, 245, 30}, m_pilots[m_selected].name, 27, ui::center);
    const float left = m_archived.empty() ? centre - thinMedium.width / 2 : centre - thinMedium.width - 6;
    if (page.button(thinMedium, {left, bottom - 54}, "Customize", "Edit this pilot's class, species and appearance."))
      send(game, "edit");
    if (m_archived.empty())
      return;
    const bool full = static_cast<int>(m_pilots.size()) >= m_cap;
    if (page.button(
          thinMedium, {centre + 6, bottom - 54}, "Restore",
          full ? "Archive a pilot first to free a slot." : "Bring back an archived pilot.", !full
        ))
    {
      m_first_archived = m_chosen_archived = 0;
      m_ask = Ask::restore;
    }
  }

  bool Pilots::roster(Game& game, Page& page)
  {
    const bool full = static_cast<int>(m_pilots.size()) >= m_cap;
    entries(game, page);
    nameplate(game, page);
    if (page.button(
          thinLong, {132, 478}, "Archive character",
          m_pilots.size() > 1 ? "Remove the selected pilot. You can restore it later." : "Keep at least one pilot.", m_pilots.size() > 1
        ))
      m_ask = Ask::archive;
    if (page.button(
          thinMedium, {297, 478}, "New character", full ? std::format("Roster full: {} pilots at most.", m_cap) : "Create a new character.",
          !full
        ) &&
        send(game, "new"))
      m_name.clear();
    if (page.button("back", {18, 566, 98, 36}, "Back to the title screen."))
      return false;
    if (!page.button(thickShort, {207, 533}, "DONE", "Enter the world.") && !page.enter())
      return true;
    game.action("play");
    return false;
  }

  void Pilots::name_field(Page& page) const
  {
    constexpr ui::Rect field{90, 97, 192, 24};
    page.image("medium_text", {84, 92, 204, 33});
    if (m_mode != "new")
    {
      page.write(field, m_draft.name, 17, ui::left, engraved);
      return;
    }
    using namespace std::chrono;
    const bool caret = page.live && duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count() % 1000 < 500;
    page.write(field, caret ? m_name + "_" : m_name, 17, ui::left, engraved);
    constexpr ui::Rect remark{194, 70, 232, 20};
    const auto wanted = trimmed(m_name);
    if (listed(wanted))
      page.write(remark, "Already in your roster", 15, ui::left, alarm);
    else if (shelved(wanted))
      page.write(remark, "Name kept by an archived pilot", 15, ui::left, alarm);
  }

  // Class and species: the chosen icon is lit between its neighbours.
  void Pilots::kinds(Game& game, Page& page)
  {
    constexpr float cell = 55, icon = 51;
    const auto ribbon = [&](ui::Rect window, std::span<const char* const> icons, int value)
    {
      const int count = static_cast<int>(icons.size());
      ui::clip(page.at(window));
      for (int i = -1; i <= 1; ++i)
      {
        const float x = window.x + (window.w - icon) / 2 + cell * static_cast<float>(i);
        page.image(icons[(value + i + count) % count], {x, window.y + 2, icon, icon}, i == 0);
      }
      ui::unclip();
    };
    const auto caption = [&](float x, float y, const char* text)
    {
      page.image("small_text", {x, y, 140, 28});
      page.write({x + 6, y + 4, 128, 19}, text, 14, ui::center, engraved);
    };
    const auto help = [&](ui::Rect r, Ask topic, std::string_view tip)
    {
      if (!page.over(r))
        return;
      page.tip = tip;
      ui::outline(page.at(r), ui::gold, 2 * page.scale, 5 * page.scale);
      if (ui::clicked(page.at(r)))
        m_ask = topic;
    };
    if (page.button("left", {85, 179, 36, 41}, "Previous class."))
      step(game, Class, std::size(classes), -1);
    if (page.button("right", {251, 180, 36, 41}, "Next class."))
      step(game, Class, std::size(classes), 1);
    ribbon({126, 173, 119, 55}, classIcons, m_draft.look[Class]);
    caption(118, 239, classes[m_draft.look[Class]]);
    help({258, 243, 21, 21}, Ask::job, "You can change your class later with Customize.");

    if (page.button("left", {300, 180, 36, 41}, "Previous species."))
      step(game, Species, std::size(species), -1);
    if (page.button("right", {465, 180, 36, 41}, "Next species."))
      step(game, Species, std::size(species), 1);
    ribbon({341, 173, 119, 55}, speciesIcons, m_draft.look[Species]);
    caption(326, 240, species[m_draft.look[Species]]);
    help({472, 243, 21, 21}, Ask::species, "Choose Human, Merb or Wallop. You can change later.");
  }

  void Pilots::slider(Game& game, Page& page, Field field, float x, float y, float width)
  {
    const auto& in = ui::input();
    // The knob's outer edges overlap the neighbouring arrows and sliders.
    const ui::Rect bar{x + 6, y, width - 12, 47};
    const float travel = width - knobWidth;
    if (in.pressed && page.over(bar))
      m_grip = field;
    if (m_grip == field)
    {
      const float along = ((in.x - page.x) / page.scale - x - knobWidth / 2) / travel;
      const int value = static_cast<int>(std::lround(std::clamp(along, 0.f, 1.f) * 255));
      if (value != m_draft.look[field])
        set(game, field, value);
    }
    const float knob = x + travel * static_cast<float>(m_draft.look[field]) / 255;
    page.image("slider_knob", {knob, y - 1, knobWidth, 49});
  }

  void Pilots::arrows(Game& game, Page& page, Field field, std::span<const char* const> names, float y, std::string_view what)
  {
    const int count = static_cast<int>(names.size());
    const auto tip = std::format("{}: {}", what, names[m_draft.look[field]]);
    page.explain({91, y - 2, 41, 41}, tip);
    if (page.button("left", {135, y, 36, 41}, tip))
      step(game, field, count, -1);
    if (page.button("right", {177, y, 36, 41}, tip))
      step(game, field, count, 1);
  }

  void Pilots::colours(Game& game, Page& page)
  {
    slider(game, page, Eyes, 138, 288, 249);
    if (m_draft.look[Species] != 0)
      skin_ramp(page.at({218, 361, 290, 13}), m_draft.look[Species]);
    slider(game, page, Skin, 212, 345, 307);
    arrows(game, page, Hair, hairs, 404, "Hairstyle");
    slider(game, page, Hair1, 208, 401, 157);
    slider(game, page, Hair2, 362, 401, 157);
    arrows(game, page, Clothes, outfits, 463, "Base outfit");
    slider(game, page, Cloth1, 208, 461, 157);
    slider(game, page, Cloth2, 362, 461, 157);
    if (m_draft.item)
      page.explain({214, 461, 305, 47}, "Dye the base outfit. Your gear stays equipped.");
  }

  void Pilots::preview(Game& game, Page& page)
  {
    const auto& in = ui::input();
    const float centre = (pilot_x(in.width, in.height) - page.x) / page.scale;
    const float bottom = (in.height - page.y) / page.scale;
    if (page.live && in.wheel != 0 && ui::hover({0, 0, page.x, in.height - 130 * page.scale}))
      m_closeup = in.wheel > 0;
    const float left = m_draft.item ? centre - thinMedium.width - 6 : centre - thinMedium.width / 2;
    if (page.button(thinMedium, {left, bottom - 54}, m_closeup ? "Full body" : "Face", "Zoom in or out. You can also scroll over the pilot."))
      m_closeup = !m_closeup;
    if (!m_draft.item)
      return;
    page.write({centre - 123, bottom - 104, 245, 30}, m_gear ? "Equipped gear" : "Base outfit", 24, ui::center);
    if (page.button(
          thinMedium, {centre + 6, bottom - 54}, m_gear ? "Show base" : "Show gear",
          "Switch previews. Your gear stays equipped either way."
        ) &&
        send(game, m_gear ? "gear|0" : "gear|1"))
      m_closeup = false;
  }

  void Pilots::creation(Game& game, Page& page)
  {
    const bool fresh = m_mode == "new";
    if (fresh && page.live)
      type();
    name_field(page);
    const int gender = m_draft.look[Gender];
    if (page.button(gender ? "male" : "female", {432, 72, 70, 61}, "Change the character's gender."))
      step(game, Gender, 2, 1);
    kinds(game, page);
    colours(game, page);
    preview(game, page);
    if (page.button(thinLong, {354, 5}, "Random Everything", "Randomize class, species, gender and look."))
      randomize(game, true);
    if (page.button(thinMedium, {381, 296}, "Random Look", "Randomize colours, outfit and hairstyle."))
      randomize(game, false);
    if (page.button(thickShort, {139, 537}, "DONE", fresh ? "Create this character." : "Save changes and keep gear equipped.") || page.enter())
      save(game);
    if (page.button(thickShort, {328, 537}, "CANCEL", "Discard changes and return to the roster.") && send(game, "cancel"))
      m_closeup = false;
  }

  // The original dialog, positioned as on its 1024 x 768 screen.
  Pilots::Answer Pilots::prompt(Page& page, std::string_view title, std::string_view text, int icon, bool refusable)
  {
    page.image("dialog_bg", {211, 220, 560, 327});
    page.image("dialog_pipe", {90, 314, 43, 106});
    page.image("dialog_icons", {41, 125, 186, 179}, icon);
    page.write({443, 241, 224, 32}, title, 27, ui::center);
    constexpr float size = 22, line = 29, left = 248, width = 480;
    float y = 304;
    for (const auto& words : wrap(text, size * page.scale, width * page.scale))
    {
      page.write({left, y, width, line}, words, size, ui::left, engraved);
      y += line;
    }
    page.image("dialog_panel", {699, 547, 174, 96}, refusable ? 0 : 1);
    if (refusable && page.button("refuse", {713, 563, 59, 63}, "Cancel"))
      return Answer::refused;
    return page.button("accept", {800, 563, 59, 63}, "OK") || page.enter() ? Answer::accepted : Answer::waiting;
  }

  void Pilots::archived_names(Page& page)
  {
    constexpr float line = 40, left = 240, top = 304, width = 460;
    const int count = static_cast<int>(m_archived.size()), last = std::max(0, count - visibleNames);
    if (page.over({234, 276, 508, 242}))
      m_first_archived -= static_cast<int>(std::lround(ui::input().wheel));
    if (last > 0)
    {
      if (page.button("up", {714, top, 23, 24}, {}))
        --m_first_archived;
      if (page.button("down", {714, top + 176, 23, 24}, {}))
        ++m_first_archived;
    }
    m_first_archived = std::clamp(m_first_archived, 0, last);
    for (int i = m_first_archived; i < std::min(count, m_first_archived + visibleNames); ++i)
    {
      const ui::Rect row{left, top + line * static_cast<float>(i - m_first_archived), width, line - 3};
      if (i == m_chosen_archived || page.over(row))
        ui::fill(page.at(row), i == m_chosen_archived ? 0xb0805018 : 0x50805018, 6 * page.scale);
      page.write({row.x + 10, row.y, row.w - 20, row.h}, m_archived[i], 24);
      if (ui::clicked(page.at(row)))
        m_chosen_archived = i;
    }
  }

  void Pilots::dialog(Game& game)
  {
    enum Icon
    {
      question,
      failure,
      warning
    };
    const auto& in = ui::input();
    const float scale = art_scale(in.width, in.height);
    Page page{std::round(in.width / 2 - 457 * scale), std::round(in.height / 2 - 384 * scale), scale};
    ui::fill({0, 0, in.width, in.height}, 0x90000000);

    const Ask asked = m_ask;
    const auto current = [&]() -> const std::string&
    {
      return m_pilots.at(m_selected).name;
    };
    Answer answer = Answer::waiting;
    std::string alternative;
    switch (asked)
    {
      case Ask::none:
        return;
      case Ask::notice:
        answer = prompt(page, "SORRY...", m_error, failure, false);
        break;
      case Ask::job:
        answer = prompt(
          page, "CLASS", "Use the arrows to choose a class for your pilot. Every class is available to every species.\n\n"
                         "You can change your class later with Customize on the roster.",
          question, false
        );
        break;
      case Ask::species:
        answer = prompt(
          page, "SPECIES", "Use the arrows to try Human, Merb and Wallop. Each has a different build and skin colours.\n\n"
                           "You can switch species later with Customize and keep your gear.",
          question, false
        );
        break;
      case Ask::rename:
        alternative = free_name();
        answer = prompt(
          page, "NAME TAKEN",
          std::format(
            "{} '{}'.\n\nCreate this pilot as '{}' instead?",
            listed(trimmed(m_name)) ? "You already have a character named" : "You have an archived pilot named", trimmed(m_name),
            alternative
          ),
          question, true
        );
        break;
      case Ask::archive:
        answer = prompt(
          page, "ARCHIVE PILOT?",
          std::format(
            "Remove {} from the roster?\n\nTheir bag, gold and name are kept for "
            "Restore.",
            current()
          ),
          warning, true
        );
        break;
      case Ask::restore:
        answer = prompt(page, "RESTORE PILOT", {}, question, true);
        archived_names(page);
        break;
    }
    page.tooltip();
    if (answer == Answer::waiting)
      return;
    m_ask = Ask::none;
    if (answer == Answer::refused)
      return;
    if (asked == Ask::archive)
      send(game, "archive|" + current());
    else if (asked == Ask::restore)
      send(game, "restore|" + m_archived.at(m_chosen_archived));
    else if (asked == Ask::rename)
    {
      m_name = std::move(alternative);
      save(game);
    }
  }

  bool Pilots::draw(Game& game, const Frame& frame)
  {
    if (frame.mode != "menu")
      return false;
    if (m_stale)
      refresh(game);
    if (m_stale)
      return true;
    const auto& in = ui::input();
    const bool creating = !m_mode.empty();
    const float scale = art_scale(in.width, in.height), width = creating ? creationWidth : selectionWidth;
    // The click that raises a dialog must not also answer it.
    const bool asking = m_ask != Ask::none;
    // Whole pixels keep unscaled art sharp.
    Page page{std::round(in.width - width * scale), std::round((in.height - panelHeight * scale) / 2), scale, !asking};
    page.image(creating ? "char_creation" : "char_selection", {0, 0, width, panelHeight});
    turntable(game, page);
    bool open = true;
    if (creating)
      creation(game, page);
    else
      open = roster(game, page);
    if (asking)
      dialog(game);
    else
      page.tooltip();
    if (!in.down)
      m_grip = Nothing;
    return open;
  }
}
