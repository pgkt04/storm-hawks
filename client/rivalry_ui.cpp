#include "rivalry.hpp"
#include "game.hpp"
#include "plates.hpp"
#include "route.hpp"
#include <algorithm>
#include <format>

namespace sky
{
  namespace
  {
    using ui::Color;
    using ui::Plate;
    using ui::Point;

    // The mission console and the race sheet hang side by side on an 820 x 500 stage.
    constexpr float stageWidth = 820, stageHeight = 500;
    constexpr float rowHeight = 25.4f; // Three to a printed band of the parchment.
    constexpr int rowsPerPage = 11;

    constexpr const char* places[]{"Tent City", "The Tunnels"};
    constexpr const char* names[]{"Saharr  /  Tent City", "Cave  /  The Tunnels"};
    constexpr const char* details[]{"2 laps   /   Crystals & boosts", "1 lap   /   Mine tunnels"};

    // Strict cutoffs from RaceInfo.calculateOfflineRank, not leaderboard places.
    constexpr int limits[][3]{{60, 75, 90}, {45, 60, 75}};
    constexpr const char* medals[]{"Gold", "Silver", "Bronze", "Finish"};
    constexpr Color metal[]{0xffffc93c, 0xffdfe6ea, 0xffc97a3e, 0xff7f929b};

    constexpr std::string_view levels[]{"off", "easy", "normal", "hard"};
    constexpr const char* levelNames[]{"Off", "Easy", "Normal", "Hard"};

    int rival_level(Game& game)
    {
      for (const auto& row : game.query("rivals"))
        if (row.size() > 1 && row[0] == "level")
          if (const auto found = std::ranges::find(levels, row[1]); found != std::end(levels))
            return static_cast<int>(found - levels);
      return 0;
    }

    int medal_for(int track, float time)
    {
      int medal = 0;
      while (medal < 3 && time >= limits[track][medal])
        ++medal;
      return medal;
    }

    void disc(Point at, int medal, float scale)
    {
      ui::circle(at, 6 * scale, ui::umber);
      ui::circle(at, 4.8f * scale, metal[medal]);
    }

    // The same steering line as the cockpit, with its start in gold.
    void circuit(int track, Point middle, float size)
    {
      const auto path = ridingLine(track == 1);
      const auto [west, east] = std::ranges::minmax(path, {}, &Vec3::x);
      const auto [south, north] = std::ranges::minmax(path, {}, &Vec3::z);
      const float x = (west.x + east.x) * .5f, z = (south.z + north.z) * .5f;
      const float scale = size / std::max(east.x - west.x, north.z - south.z);
      const auto project = [&](Vec3 v)
      {
        return Point{middle.x + (v.x - x) * scale, middle.y - (v.z - z) * scale};
      };
      for (size_t i = 1; i < path.size(); ++i)
        ui::line(project(path[i - 1]), project(path[i]), ui::aqua, size * .022f);
      ui::circle(project(path.front()), size * .042f, ui::gold);
    }

    // Returns the course of the tab in front.
    int tabs(const Plate& sheet, int page)
    {
      ui::sprite("lb", sheet.at(0, 0, 502, 380), page);
      for (int i = 0; i < 2; ++i)
      {
        const auto tab = sheet.at(8 + 92.f * i, 4, 80, 50);
        if (i != page && ui::hover(tab))
          ui::outline(tab, ui::gold, 2 * sheet.scale, 5 * sheet.scale);
        if (ui::clicked(tab))
          page = i;
      }
      const auto& keys = ui::input().key;
      return keys[VK_LEFT] ? 0 : keys[VK_RIGHT] ? 1 : page;
    }

    void header(const Plate& sheet)
    {
      const auto title = [&](float x, float w, const char* label, ui::Align align = ui::left)
      {
        ui::squeeze(sheet.at(x, 62, w, 24), label, 0xff6b4a1c, 14 * sheet.scale, align, true);
      };
      title(18, 26, "#");
      title(46, 142, "Pilot");
      title(190, 78, "Time", ui::right);
      title(282, 66, "Medal");
      title(344, 48, "Crystals", ui::center);
      title(396, 46, "Boosts", ui::center);
    }

    struct Standing
    {
      int place;
      std::string_view pilot;
      std::string time;
      int medal, crystals, boosts;
      bool own;
    };

    bool standing(const Plate& sheet, int line, const Standing& s, bool selected)
    {
      const float y = 61 + rowHeight * (line + 1), size = 16 * sheet.scale;
      const auto band = sheet.at(13, y, 430, rowHeight);
      if (selected)
      {
        ui::fill(band, 0xb052efdd, 4 * sheet.scale);
        ui::outline(band, 0xff156a68, 1.5f * sheet.scale, 4 * sheet.scale);
      }
      else if (ui::hover(band))
        ui::fill(band, 0x60fff3d6, 4 * sheet.scale);
      const auto cell = [&](float x, float w, std::string_view label, ui::Align align = ui::left)
      {
        ui::squeeze(sheet.at(x, y, w, rowHeight), label, s.own ? 0xff0b4f5c : ui::umber, size, align, s.own);
      };
      cell(18, 26, std::to_string(s.place));
      cell(46, 142, s.pilot);
      cell(190, 78, s.time, ui::right);
      disc(sheet.point(289, y + rowHeight * .5f), s.medal, sheet.scale);
      cell(300, 48, medals[s.medal]);
      cell(350, 36, std::to_string(s.crystals), ui::center);
      cell(400, 36, std::to_string(s.boosts), ui::center);
      return ui::clicked(band);
    }

    void unclaimed(const Plate& sheet, int track)
    {
      ui::squeeze(
        sheet.at(24, 150, 400, 26), std::format("No finishes on {} yet", places[track]), ui::umber, 21 * sheet.scale, ui::left, true
      );
      ui::paragraph(
        sheet.at(24, 184, 400, 80), "Finish a time trial to record a ghost. Race your best or another local pilot's time.", ui::umber,
        17 * sheet.scale
      );
    }

    // Moves the selection with the arrows on the sheet, the wheel or the keyboard.
    int browse(const Plate& sheet, int row, int count)
    {
      const auto& in = ui::input();
      const bool up = ui::icon("lists_up", sheet.at(450, 170, 41, 35), row > 0);
      const bool down = ui::icon("lists_down", sheet.at(450, 228, 41, 35), row + 1 < count);
      row -= up || in.wheel > 0 || in.key[VK_UP];
      row += down || in.wheel < 0 || in.key[VK_DOWN];
      return std::clamp(row, 0, std::max(0, count - 1));
    }

    void briefing(const Plate& sheet, int track, const std::string& best)
    {
      const float scale = sheet.scale;
      ui::sprite("mainmenu", sheet.at(0, 0, 347, 483));
      ui::text(sheet.at(50, 33, 180, 32), "TIME TRIALS", ui::cream, 23 * scale, ui::center, true);
      ui::fill(sheet.at(20, 94, 304, 217), ui::well, 8 * scale);
      ui::squeeze(sheet.at(30, 98, 186, 24), names[track], ui::gold, 18 * scale, ui::left, true);
      ui::text(sheet.at(30, 122, 186, 18), details[track], ui::cream, 13 * scale);
      circuit(track, sheet.point(94, 192), 90 * scale);
      for (int i = 0; i < 3; ++i)
      {
        const float y = 142 + 21.f * i;
        const int time = limits[track][i];
        disc(sheet.point(186, y + 11), i, scale);
        ui::text(sheet.at(200, y, 60, 22), medals[i], ui::cream, 15 * scale);
        ui::text(sheet.at(250, y, 64, 22), std::format("< {}:{:02}", time / 60, time % 60), ui::cream, 15 * scale, ui::right);
      }
      ui::text(sheet.at(180, 206, 134, 15), "Personal best", ui::muted, 13 * scale);
      ui::text(sheet.at(180, 219, 134, 22), best, ui::aqua, 20 * scale, ui::left, true);
    }

    // Returns the level the player picked, or the present one.
    int rivals(const Plate& sheet, int level)
    {
      const float scale = sheet.scale;
      ui::text(sheet.at(28, 282, 66, 26), "Rivals [R]", ui::gold, 13 * scale, ui::left, true);
      int picked = ui::input().key['R'] ? (level + 1) % 4 : level;
      for (int i = 0; i < 4; ++i)
      {
        const auto cell = sheet.at(97 + 55.f * i, 282, 52, 26);
        const bool chosen = i == level;
        ui::fill(cell, chosen ? ui::gold : 0xff2c4152, 5 * scale);
        ui::outline(cell, chosen || ui::hover(cell) ? ui::cream : 0xff6f8b99, 1.5f * scale, 5 * scale);
        ui::squeeze(ui::inset(cell, 3 * scale), levelNames[i], chosen ? ui::umber : ui::cream, 14 * scale, ui::center, chosen);
        if (ui::clicked(cell))
          picked = i;
      }
      return picked;
    }
  }

  bool Rivalry::draw(Game& game, const Frame& f)
  {
    const auto& in = ui::input();
    const float hud = std::max(1.f, std::min(in.width / 1280, in.height / 720));
    const float scale = std::min({hud, (in.width - 24) / stageWidth, (in.height - 24) / stageHeight});
    const Plate stage{{(in.width - stageWidth * scale) * .5f, (in.height - stageHeight * scale) * .5f}, scale};
    const Plate console{stage.origin, scale * stageHeight / 571};
    const Plate sheet{console.point(34, 157), console.scale};
    const Plate brief{stage.point(492, 43), scale * .945f};

    ui::sprite("leaderboard", console.at(0, 0, 560, 571));
    if (const int tab = tabs(sheet, m_page); tab != m_page)
    {
      m_page = tab;
      m_row = 0;
    }
    const auto& b = board(m_page);
    const int count = static_cast<int>(b.bests.size());
    m_row = browse(sheet, m_row, count);
    if (count)
      header(sheet);
    else
      unclaimed(sheet, m_page);
    // Whole pages, so that a click never moves the list under the pointer.
    const int first = m_row / rowsPerPage * rowsPerPage;
    for (int i = first; i < std::min(count, first + rowsPerPage); ++i)
    {
      const auto& s = b.bests[i].score;
      const Standing entry{i + 1, s.name, clock_text(s.time), medal_for(m_page, s.time), s.crystals, s.boosts, f.name == s.name};
      if (standing(sheet, i - first, entry, m_row == i))
        m_row = i;
    }

    const float best = personalBest(m_page, f.name);
    briefing(brief, m_page, best ? clock_text(best) : "--:--.--");
    const bool ready = f.mode == "world" && f.trackId < 0 && f.gates.empty();
    const auto advice = [&](std::string_view words, Color color)
    {
      ui::paragraph(brief.at(30, 242, 284, 38), words, color, 14 * brief.scale);
    };
    if (!m_fault.empty())
      advice(m_fault, ui::red);
    else if (!ready)
      advice("Return to town to start a time trial.", ui::gold);
    else if (!b.warning.empty())
      advice(b.warning, ui::red);
    else if (count)
    {
      const auto& target = b.bests[m_row].score;
      ui::squeeze(
        brief.at(30, 242, 284, 18), std::format("Ghost: {}   /   {}", target.name, clock_text(target.time)), ui::aqua, 15 * brief.scale
      );
      ui::text(brief.at(30, 261, 284, 18), "Solo, no rivals. Negative split = ahead.", ui::muted, 13 * brief.scale);
    }
    else
      advice("Three gates per lap. Follow the arrows and return to the start to finish.", ui::muted);

    const int level = rival_level(game);
    if (const int picked = rivals(brief, level); picked != level)
      m_fault = game.command(std::format("rivals|level|{}", levels[picked]));
    const char* start = level ? "Race rivals" : "Start time trial";
    const bool race = ui::plaque("thick_long", brief.at(30, 314, 287, 46), start, 20 * brief.scale, ready);
    const bool ghost = ui::plaque("thick_long", brief.at(29, 406, 287, 46), "Race ghost", 20 * brief.scale, ready && count);
    const bool close = ui::icon("exit", brief.at(299, 45, 32, 32));
    if (ghost)
    {
      m_fault = game.command("rivals|solo");
      return !(m_fault.empty() && select(m_page, m_row));
    }
    return !(close || (race && select(m_page)));
  }
}
