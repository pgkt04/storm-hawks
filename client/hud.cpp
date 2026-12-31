#include "runtime.hpp"
#include "artwork.hpp"
#include "name_tags.hpp"
#include "route.hpp"

#include <algorithm>
#include <cmath>
#include <format>
#include <map>
#include <memory>
#include <numbers>
#include <stdexcept>
#include <string_view>

#ifdef __APPLE__
#include "mac_hud.hpp"
#else
#include <windows.h>
#include <objidl.h>

// Some Windows SDK versions use unqualified min/max with NOMINMAX.
namespace Gdiplus
{
  using std::max;
  using std::min;
}

#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")
#endif

namespace sky
{
  namespace
  {
#ifdef __APPLE__
    using Art = mac::HudArt;
    using Painter = mac::HudPainter;
    using PointF = CGPoint;
    constexpr auto middle = ui::center;
    constexpr auto right = ui::right;
    constexpr auto quitGame = "CMD + Q    Quit game";
#else
    using namespace Gdiplus;
    constexpr auto middle = StringAlignmentCenter;
    constexpr auto right = StringAlignmentFar;
    constexpr auto quitGame = "ALT + F4    Quit game";
#endif
    using Text = std::string_view;
    using Ink = uint32_t;
    constexpr Ink navy = 0xff092236, deep = 0xff051521, sea = 0xff10506a;
    constexpr Ink aqua = 0xff55e3d1, ice = 0xffb3dbe4, ivory = 0xfffffae5;
    constexpr Ink gold = 0xffffcb4d, orange = 0xfff17b25;
    constexpr float pi = std::numbers::pi_v<float>;
    constexpr Ink rising = aqua, falling = 0xffff7a4a;
    constexpr float listWidth = 300, listHead = 56, listRow = 25, listFoot = 7;

    ptrdiff_t player_row(const Frame& f)
    {
      return std::ranges::find(f.standings, true, &Placing::player) - f.standings.begin();
    }

    // The part of the order that fits, always with the player in it.
    std::span<const Placing> visible_rows(const Frame& f, float room, float row)
    {
      const auto total = static_cast<ptrdiff_t>(f.standings.size());
      const auto count = std::clamp<ptrdiff_t>(static_cast<ptrdiff_t>(room / row), 1, total);
      const auto first = std::clamp<ptrdiff_t>(player_row(f) - count / 2, 0, total - count);
      return std::span(f.standings).subspan(static_cast<size_t>(first), static_cast<size_t>(count));
    }

    std::span<const Placing> live_rows(const Frame& f, float height)
    {
      const float top = f.rivalry.empty() ? 118.f : 165.f;
      return visible_rows(f, height - 125 - top - listHead - listFoot, listRow);
    }

    std::string clock_text(float seconds)
    {
      // An early abandon can produce a negative script final_time during countdown.
      const auto t = std::llround(std::abs(seconds) * 100.0);
      return std::format("{}{:02}:{:02}.{:02}", seconds < 0 && t ? "-" : "", t / 6000, t / 100 % 60, t % 100);
    }

    Text area(const Frame& f)
    {
      if (f.custom)
        return "Test course";
      if (f.space == "saharr_test_2")
        return "Saharr";
      if (f.space == "cave_track")
        return "Cave";
      return f.space;
    }

    // The player's last change of place.
    struct Swing
    {
      static constexpr float length = 1.6f;
      ptrdiff_t row = -1;
      size_t field = 0;
      float seconds = 0, elapsed = 0, changed = -length;
      bool gained = false;

      void observe(const Frame& f)
      {
        if (f.mode != "race" || f.standings.empty())
        {
          row = -1;
          return;
        }
        const auto now = player_row(f);
        const bool same_race = row >= 0 && field == f.standings.size() && f.seconds >= seconds && f.elapsed >= elapsed;
        if (!same_race)
          changed = f.seconds - length;
        else if (now != row && f.elapsed > 0)
        {
          changed = f.seconds;
          gained = now < row;
        }
        row = now;
        field = f.standings.size();
        seconds = f.seconds;
        elapsed = f.elapsed;
      }

      // Falls from 1 to 0 after a change.
      float strength(float now) const
      {
        return std::clamp(1 - (now - changed) / length, 0.f, 1.f);
      }
    };

#ifndef __APPLE__
    struct Session
    {
      ULONG_PTR token{};

      Session()
      {
        GdiplusStartupInput startup;
        if (GdiplusStartup(&token, &startup, nullptr) != Ok)
          throw std::runtime_error("Could not initialize HUD graphics");
      }

      ~Session()
      {
        GdiplusShutdown(token);
      }
    };

    // Fonts and title outlines survive frame changes but are released before
    // GDI+ shutdown. The renderer always draws on its own calling thread.
    struct Art : Session
    {
      FontFamily body{L"Segoe UI"};
      FontFamily heavy{L"Arial Black"};
      const bool haveBody = body.GetLastStatus() == Ok;
      std::map<int, std::unique_ptr<Font>> fonts;
      GraphicsPath series, title;

      const FontFamily* regular() const
      {
        return haveBody ? &body : FontFamily::GenericSansSerif();
      }

      const Font* font(int size)
      {
        auto& f = fonts[size];
        if (!f)
          f.reset(new Font(regular(), static_cast<float>(size), FontStyleBold, UnitPixel));
        return f.get();
      }

      Art()
      {
        const bool black = heavy.GetLastStatus() == Ok;
        const auto outline = [&](GraphicsPath& path, const wchar_t* text, RectF box)
        {
          path.AddString(
            text, -1, black ? &heavy : regular(), black ? FontStyleRegular : FontStyleBold, 100.f, PointF(0, 0),
            StringFormat::GenericTypographic()
          );
          RectF bounds;
          if (path.GetBounds(&bounds) != Ok || bounds.IsEmptyArea())
            throw std::runtime_error("Could not load HUD lettering");
          const float sx = box.Width / bounds.Width, sy = box.Height / bounds.Height;
          const float tilt = -.18f * sy;
          Matrix fit(sx, 0, tilt, sy, box.X - bounds.X * sx - bounds.Y * tilt, box.Y - bounds.Y * sy);
          path.Transform(&fit);
        };
        outline(series, L"STORM HAWKS", {45, 55, 346, 41});
        outline(title, L"SKY RACE", {24, 108, 391, 71});
      }
    };

    class Painter
    {
      Art& m_art;
      Bitmap m_bitmap;
      Graphics m_g;
      StringFormat m_style;

    public:
      void check()
      {
        if (m_g.GetLastStatus() != Ok)
          throw std::runtime_error("HUD drawing failed");
      }

    protected:
      Painter(Art& art, uint32_t* pixels, int width, int height, float scale)
          : m_art(art), m_bitmap(width, height, width * 4, PixelFormat32bppPARGB, reinterpret_cast<BYTE*>(pixels)), m_g(&m_bitmap)
      {
        if (m_bitmap.GetLastStatus() != Ok)
          throw std::runtime_error("Could not wrap HUD surface");
        if (m_g.Clear(Color(0u)) != Ok)
          throw std::runtime_error("Could not clear HUD surface");
        m_g.SetPageUnit(UnitPixel);
        m_g.SetSmoothingMode(SmoothingModeAntiAlias);
        m_g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
        m_g.ScaleTransform(scale, scale);
        m_style.SetFormatFlags(StringFormatFlagsNoWrap);
        m_style.SetLineAlignment(middle);
        m_style.SetTrimming(StringTrimmingEllipsisCharacter);
      }

      void label(Text text, float x, float y, float width, int size, Ink ink, StringAlignment align = StringAlignmentNear)
      {
        if (text.empty())
          return;
        const float em = static_cast<float>(size);
        m_style.SetAlignment(align);
        SolidBrush fill{Color(ink)};
        wchar_t wide[512];
        const int bytes = static_cast<int>(std::min<size_t>(512, text.size()));
        const int count = MultiByteToWideChar(CP_UTF8, 0, text.data(), bytes, wide, 512);
        m_g.DrawString(wide, count, m_art.font(size), RectF(x, y - em, width, 2 * em), &m_style, &fill);
      }

      void box(float x, float y, float width, float height, Ink ink)
      {
        SolidBrush fill{Color(ink)};
        m_g.FillRectangle(&fill, x, y, width, height);
      }

      void shape(Ink ink, std::initializer_list<PointF> points)
      {
        SolidBrush fill{Color(ink)};
        m_g.FillPolygon(&fill, points.begin(), static_cast<INT>(points.size()));
      }

      void line(float x, float y, float x2, float y2, Ink ink, float thickness = 1.5f)
      {
        Pen pen(Color(ink), thickness);
        m_g.DrawLine(&pen, x, y, x2, y2);
      }

      void disc(float x, float y, float radius, Ink ink)
      {
        SolidBrush fill{Color(ink)};
        m_g.FillEllipse(&fill, x - radius, y - radius, 2 * radius, 2 * radius);
      }

      void ring(float x, float y, float radius, Ink ink, float thickness)
      {
        Pen pen(Color(ink), thickness);
        m_g.DrawEllipse(&pen, x - radius, y - radius, 2 * radius, 2 * radius);
      }

      template <typename Draw> void transformed(float x, float y, float scale, Draw draw)
      {
        const auto state = m_g.Save();
        m_g.TranslateTransform(x, y);
        m_g.ScaleTransform(scale, scale);
        draw();
        m_g.Restore(state);
      }

      void lettering(Ink border, Ink text)
      {
        Pen outline(Color(border), 9.f);
        outline.SetLineJoin(LineJoinRound);
        SolidBrush light{Color(text)};
        m_g.DrawPath(&outline, &m_art.series);
        m_g.FillPath(&light, &m_art.series);
        m_g.DrawPath(&outline, &m_art.title);
        LinearGradientBrush shine(PointF(0, 103), PointF(0, 185), Color(0xffffed91), Color(0xffffa730));
        m_g.FillPath(&shine, &m_art.title);
      }

      void veil(float height)
      {
        LinearGradientBrush brush(PointF(0, 0), PointF(582, 0), Color(0xbc041e33), Color(0x00041e33));
        m_g.FillRectangle(&brush, 0.f, 0.f, 581.f, height);
      }
    };
#endif

    class Hud : public Painter
    {
      const Swing& m_swing;
      const Frame& m_f;
      const float m_w, m_h;

      void plate(float x, float y, float width, float height, Ink ink, float clip = 10)
      {
        const float r = x + width, b = y + height;
        shape(ink, {{x + clip, y}, {r, y}, {r, b - clip}, {r - clip, b}, {x, b}, {x, y + clip}});
      }

      void panel(float x, float y, float width, float height, Ink trim = aqua)
      {
        plate(x, y + 4, width, height, 0x6003111c);
        plate(x, y, width, height, 0xee082436);
        line(x + 10, y, x + width, y, 0xaa77bac7);
        shape(trim, {{x, y + 10}, {x + 10, y}, {x + 66, y}, {x + 60, y + 5}, {x + 11, y + 5}, {x, y + 16}});
      }

      void key(float x, float y, Text name, float width, Ink fill = ivory, Ink ink = navy)
      {
        plate(x, y - 11, width, 27, 0x65010512, 5);
        plate(x, y - 13, width, 26, fill, 5);
        label(name, x, y - 1, width, 14, ink, middle);
      }

      void action(float x, float y, Text name, float width, Text caption, float span)
      {
        key(x, y, name, width);
        label(caption, x + width + 8, y - 1, span - width - 8, 16, ivory);
      }

      void launch(float x, float y, float width, Text command)
      {
        plate(x, y + 4, width, 62, 0xffa04418);
        plate(x, y, width, 62, gold);
        line(x + 10, y + 1, x + width, y + 1, 0xffffecaa, 2);
        key(x + 18, y + 31, "ENTER", 69, navy, ivory);
        label(command, x + 105, y + 29, width - 157, 23, navy);
        const float edge = x + width - 41 + std::sin(m_f.seconds * 4) * 3;
        for (float offset : {0.f, 12.f})
        {
          const float p = edge + offset;
          shape(navy, {{p, y + 19}, {p + 10, y + 31}, {p, y + 43}, {p + 7, y + 43}, {p + 17, y + 31}, {p + 7, y + 19}});
        }
      }

      void crest(float x, float y, float scale)
      {
        // Wing pairs converge on a split tail. Local coordinates are centred
        // on the badge so it can also be used as a compact pilot insignia.
        transformed(x, y, scale, [&]
        {
          for (int side : {-1, 1})
          {
            const float s = static_cast<float>(side);
            shape(ivory, {{s * 48, -17}, {s * 15, -11}, {0, 4}, {0, 19}, {s * 19, 0}, {s * 34, -4}});
            shape(aqua, {{s * 29, 1}, {s * 20, 4}, {s * 4, 20}, {s * 20, 12}});
          }
          shape(gold, {{-13, -6}, {0, -18}, {14, -6}, {0, 8}});
          shape(navy, {{-5, -8}, {0, -13}, {5, -8}, {0, -3}});
        });
      }

      void coin(float x, float y, float r)
      {
        disc(x, y, r, gold);
        ring(x, y, r * .72f, 0xffae521c, 1.5f);
        shape(orange, {{x - r * .36f, y}, {x, y - r * .52f}, {x + r * .36f, y}, {x, y + r * .52f}});
      }

      void pickups(float x, float y, float gap)
      {
        shape(aqua, {{x - 11, y - 4}, {x - 6, y - 11}, {x + 6, y - 11}, {x + 11, y - 4}, {x, y + 12}});
        shape(ivory, {{x - 7, y - 5}, {x, y - 10}, {x, y + 7}});
        label(std::to_string(m_f.crystals), x + 19, y - 2, gap - 38, 22, ivory);
        x += gap;
        shape(gold, {{x, y - 13}, {x + 9, y - 13}, {x + 2, y - 3}, {x + 11, y - 3}, {x - 5, y + 14}, {x - 2, y + 3}, {x - 9, y + 3}});
        label(std::to_string(m_f.boosts), x + 19, y - 2, gap - 38, 22, ivory);
      }

      void emblem(float x, float y)
      {
        transformed(x, y, 1, [&]
        {
          shape(
            0xbc031e2e, {{-15, 59}, {222, 17}, {465, 59}, {432, 114}, {405, 195}, {247, 195}, {210, 218}, {179, 195}, {-1, 195}, {26, 115}}
          );
          shape(aqua, {{-19, 42}, {135, 58}, {218, 18}, {306, 58}, {458, 42}, {412, 97}, {221, 96}, {24, 97}});
          shape(sea, {{-5, 49}, {116, 63}, {221, 28}, {341, 63}, {444, 49}, {408, 94}, {25, 94}});
          shape(navy, {{17, 46}, {219, 39}, {425, 46}, {407, 90}, {436, 90}, {402, 189}, {12, 189}, {29, 90}});
          shape(orange, {{12, 177}, {406, 177}, {401, 191}, {243, 191}, {210, 207}, {177, 191}, {6, 191}});
          crest(220, 22, 1.43f);
          lettering(navy, ivory);
        });
      }

      void menu()
      {
        veil(m_h);
        emblem(56, .10f * m_h);
        const float x = 56, y = m_h - 253;
        panel(x, y, 425, 118);
        crest(x + 54, y + 60, .83f);
        line(x + 109, y + 22, x + 109, y + 96, 0x7355e3d1);
        label("PILOT", x + 131, y + 23, 96, 14, aqua);
        label("N   /   CHANGE OR CREATE", x + 197, y + 23, 202, 14, gold, right);
        label(m_f.name, x + 129, y + 53, 280, 30, ivory);
        coin(x + 143, y + 90, 10);
        label(std::format("{} gold", m_f.gold), x + 160, y + 89, 244, 17, gold);
        launch(x, y + 132, 425, "PLAY");
        panel(m_w - 327, m_h - 109, 299, 58);
        action(m_w - 307, m_h - 80, "F1", 36, "Controls", 141);
        action(m_w - 159, m_h - 80, "ESC", 46, "Quit", 118);
      }

      void pilot()
      {
        panel(26, 23, 296, 85);
        crest(74, 64, .75f);
        label(m_f.name, 127, 47, 178, 22, ivory);
        coin(139, 82, 10);
        label(std::to_string(m_f.gold), 155, 81, 150, 17, gold);
        if (m_f.vehicle == "avatar")
          label("I   Bag", 234, 81, 67, 15, aqua, right);
        panel(26, 119, 296, 39);
        label("H   Chat", 43, 139, 84, 15, ivory);
        if (m_f.mailWaiting)
          disc(114, 139, 4.5f + 1.4f * std::sin(6 * m_f.seconds), gold);
        label("L   Races", 131, 139, 91, 15, ivory);
        label("F7   Maps", 228, 139, 88, 15, gold);
      }

      void trials()
      {
        const float x = m_w - 330;
        panel(x, 23, 304, 85, gold);
        label("TIME TRIALS", x + 18, 43, 262, 14, gold);
        action(x + 20, 78, "R", 29, "Saharr", 129);
        action(x + 165, 78, "C", 29, "Cave", 128);
      }

      void speed()
      {
        const float x = 26, y = m_h - 115;
        panel(x, y, 264, 87);
        const bool plane = m_f.vehicle == "plane", bike = m_f.vehicle == "bike";
        const auto pace = std::format("{:.0f}", std::abs(m_f.speed) * 3.6f);
        label(pace, x + 9, y + 41, 112, 45, ivory, right);
        line(x + 136, y + 19, x + 136, y + 67, 0x8855e3d1);
        label("KM/H", x + 154, y + 26, 96, 14, aqua);
        label(plane ? "FLIGHT" : bike ? "BIKE" : "ON FOOT", x + 154, y + 55, 106, 18, ivory);
      }

      void controls(bool racing)
      {
        const bool foot = m_f.vehicle != "bike" && m_f.vehicle != "plane";
        const bool plane = m_f.vehicle == "plane";
        const float span = racing ? 588.f : foot ? 544.f : 638.f;
        const float x = racing ? (m_w - span) / 2 : m_w - 26 - span;
        const float y = m_h - 59;
        panel(x, y - 31, span, 62);
        if (racing)
        {
          action(x + 18, y, "Q", 28, "Transform", 134);
          action(x + 159, y, "X", 28, "Give up", 126);
          if (plane)
            action(x + 298, y, "I / K", 49, "Pitch", 127);
          else
            action(x + 298, y, "W / S", 57, "Throttle", 151);
        }
        else if (foot)
        {
          action(x + 18, y, "WASD", 61, "Move", 133);
          action(x + 155, y, "SPACE", 66, "Jump", 139);
          action(x + 301, y, "B", 28, "Mount", 110);
        }
        else
        {
          action(x + 18, y, "Q", 28, "Transform", 137);
          action(x + 157, y, "E", 28, "Dismount", 128);
          action(x + 293, y, "SHIFT", 58, "Boost", 122);
          if (plane)
            action(x + 420, y, "I / K", 44, "Pitch", 100);
          else
            action(x + 420, y, "A / D", 51, "Steer", 108);
        }
        action(x + span - 112, y, "F1", 36, "Help", 104);
      }

      void compass()
      {
        const float cx = m_w / 2;
        plate(cx - 135, 23, 270, 50, 0xdf072537);
        constexpr Text names[]{"N", "NE", "E", "SE", "S", "SW", "W", "NW"};
        // The tape moves left when turning right. Keep bearings positive
        // through a full turn so a north crossing has no visible seam.
        const float bearing = std::fmod(m_f.heading, 2 * pi) * (180 / pi) + 360;
        const int near_tick = static_cast<int>(std::round(bearing / 15));
        for (int tick = near_tick - 5; tick <= near_tick + 5; ++tick)
        {
          const float offset = (static_cast<float>(tick) * 15 - bearing) * 1.65f;
          if (std::abs(offset) > 115)
            continue;
          const float x = cx + offset;
          const bool major = tick % 3 == 0;
          line(x, major ? 47.f : 51.f, x, 57, major ? ivory : ice);
          if (major)
            label(names[(tick / 3 + 8) % 8], x - 23, 34, 46, 13, ivory, middle);
        }
        shape(gold, {{cx - 7, 73}, {cx, 61}, {cx + 7, 73}});
      }

      void arrow(float x, float y, float angle, float size, Ink ink)
      {
        const float s = std::sin(angle) * size, c = std::cos(angle) * size;
        const auto point = [&](float across, float ahead)
        {
          return PointF{x + across * c + ahead * s, y + across * s - ahead * c};
        };
        shape(ink, {point(0, 1), point(.73f, -.78f), point(0, -.40f), point(-.73f, -.78f)});
      }

      bool active_gate() const
      {
        return m_f.target >= 0 && static_cast<size_t>(m_f.target) < m_f.gates.size();
      }

      void direction()
      {
        const Vec3 goal = guidance(m_f);
        const float dx = goal.x - m_f.player.x, dz = goal.z - m_f.player.z, dy = goal.y - m_f.player.y;
        const auto gate = m_f.gates[m_f.target];
        const float distance = std::hypot(gate.x - m_f.player.x, gate.y - m_f.player.y, gate.z - m_f.player.z);
        const float x = m_w / 2 - 135;
        panel(x, 23, 270, 84, gold);
        disc(x + 45, 65, 31, deep);
        ring(x + 45, 65, 30, sea, 2);
        for (float a : {0.f, pi / 2, pi, -pi / 2})
          disc(x + 45 + 27 * std::sin(a), 65 - 27 * std::cos(a), 1.6f, ice);
        if (dx != 0 || dz != 0)
          arrow(x + 45, 65, std::atan2(dx, dz) - m_f.heading, 21, gold);
        else
          disc(x + 45, 65, 5, gold);
        label(std::format("GATE {} / {}", m_f.target + 1, m_f.gates.size()), x + 90, 44, 167, 15, gold);
        label(std::format("{:.0f} m", distance), x + 89, 75, 104, 24, ivory);
        const float delta = std::round(dy);
        if (delta != 0)
        {
          const float s = delta > 0 ? 1.f : -1.f;
          shape(aqua, {{x + 192, 75 - s * 5}, {x + 197, 75 + s * 4}, {x + 187, 75 + s * 4}});
          label(std::format("{:.0f} m", std::abs(delta)), x + 201, 75, 66, 14, aqua);
        }
      }

      void radar()
      {
        // North-up, with the suggested road line and actual script gates separate.
        const float cx = m_w - 124, cy = m_h - 126;
        disc(cx, cy + 3, 98, 0x80021a28);
        disc(cx, cy, 96, 0xec082436);
        ring(cx, cy, 94, aqua, 2);
        ring(cx, cy, 79, 0x9068b4c0, 1);
        ring(cx, cy, 40, 0x6055b4c0, 1);
        line(cx - 88, cy, cx + 88, cy, 0x7055b4c0, 1);
        line(cx, cy - 78, cx, cy + 88, 0x7055b4c0, 1);
        label("N", cx - 15, cy - 86, 30, 12, ivory, middle);
        float left = m_f.player.x, east = left, south = m_f.player.z, north = south;
        const auto road = m_f.trackId >= 0 && m_f.gates.size() == 3 ? ridingLine(m_f.space == "cave_track") : std::span<const Vec3>{};
        const auto fit = [&](Vec3 p)
        {
          left = std::min(left, p.x);
          east = std::max(east, p.x);
          south = std::min(south, p.z);
          north = std::max(north, p.z);
        };
        for (const Vec3 p : m_f.gates)
          fit(p);
        for (const Vec3 p : road)
          fit(p);
        const float factor = 136 / std::max(1.f, std::hypot(east - left, north - south));
        const auto locate = [&](Vec3 p)
        {
          return ui::Point{cx + (p.x - (east + left) / 2) * factor, cy - (p.z - (north + south) / 2) * factor};
        };
        const auto me = locate(m_f.player);
        for (size_t i = 1; i < road.size(); ++i)
        {
          const auto a = locate(road[i - 1]), b = locate(road[i]);
          line(a.x, a.y, b.x, b.y, aqua, 2.2f);
        }
        if (active_gate())
        {
          const auto goal = locate(guidance(m_f));
          line(me.x, me.y, goal.x, goal.y, gold, 2.5f);
        }
        for (size_t i = 0; i < m_f.gates.size(); ++i)
        {
          const auto p = locate(m_f.gates[i]);
          const bool next = i == static_cast<size_t>(m_f.target);
          disc(p.x, p.y, 6, next ? gold : aqua);
          disc(p.x, p.y, 3, navy);
          if (next)
            ring(p.x, p.y, 11 + 1.5f * std::sin(m_f.seconds * 5), gold, 2);
        }
        for (const auto& actor : m_f.actors)
        {
          if (!actor.ghost && !actor.model.starts_with("crystal") && !actor.model.starts_with("boost"))
            continue;
          if (actor.model == "crystal_holder")
            continue;
          auto point = locate(actor.position);
          if (std::hypot(point.x - cx, point.y - cy) > 88)
            continue;
          if (actor.ghost)
            arrow(point.x, point.y, actor.yaw, 10, aqua);
          else
            disc(point.x, point.y, 3, actor.model.starts_with("boost") ? gold : 0xff62afff);
        }
        for (const auto& actor : m_f.actors)
        {
          if (!actor.id)
            continue;
          const auto point = locate(actor.position);
          if (std::hypot(point.x - cx, point.y - cy) > 88)
            continue;
          disc(point.x, point.y, 6, deep);
          disc(point.x, point.y, 4.5f, person_color(actor.id));
        }
        arrow(me.x, me.y, m_f.heading, 13, deep);
        arrow(me.x, me.y, m_f.heading, 10, ivory);
      }

      void holders()
      {
        const float x = m_w - 255;
        panel(x, 119, 229, 44);
        for (int i = 0; i < 3; ++i)
        {
          const float at = x + 15 + 71 * i;
          const bool full = (m_f.held & (1 << i)) != 0;
          label(std::to_string(i + 1), at, 141, 21, 18, full ? ivory : ice);
          shape(full ? 0xff57dfff : sea, {{at + 32, 128}, {at + 42, 140}, {at + 32, 153}, {at + 22, 140}});
        }
      }

      static Ink blend(Ink from, Ink to, float amount)
      {
        Ink result = 0;
        for (int shift = 0; shift < 32; shift += 8)
        {
          const float a = static_cast<float>(from >> shift & 255), b = static_cast<float>(to >> shift & 255);
          result |= static_cast<Ink>(a + (b - a) * amount + .5f) << shift;
        }
        return result;
      }

      Ink swatch(const Placing& p) const
      {
        if (p.player)
          return ivory;
        const auto found = std::ranges::find_if(m_f.actors, [&](const Actor& a) { return a.id && a.name == p.name; });
        return found == m_f.actors.end() ? ice : person_color(found->id);
      }

      static ptrdiff_t place(const Frame& f, const Placing& p)
      {
        return &p - f.standings.data() + 1;
      }

      void order()
      {
        const ui::Rect area = standings_area(m_f, m_h);
        const float x = area.x, y = area.y, r = x + area.w;
        const float accent = m_swing.strength(m_f.seconds);
        const Ink tone = m_swing.gained ? rising : falling;
        panel(x, y, area.w, area.h, blend(gold, tone, accent > 0 ? 1.f : 0.f));
        label("POSITION", x + 17, y + 30, 100, 14, aqua);
        const Ink ink = blend(ivory, tone, accent);
        const auto total = std::format("/ {}", m_f.standings.size());
        label(std::to_string(player_row(m_f) + 1), x + 128, y + 30, 76, 38, ink, right);
        label(total, x + 205, y + 32, 80, 24, ivory);
        if (accent > 0)
        {
          const float s = m_swing.gained ? 1.f : -1.f, cy = y + 30 - s * 3 * std::sin(m_f.seconds * 12);
          const float cx = x + 128;
          shape(blend(tone & 0xffffff, tone, std::min(1.f, accent * 2)), {{cx, cy - s * 10}, {cx + 11, cy + s * 8}, {cx - 11, cy + s * 8}});
        }
        line(x + 14, y + listHead - 3, r - 14, y + listHead - 3, 0x7355e3d1);
        float cy = y + listHead + listRow / 2;
        for (const Placing& p : live_rows(m_f, m_h))
        {
          if (p.player)
            box(x + 6, cy - listRow / 2 + 1, area.w - 12, listRow - 2, blend(0x3cffcb4d, (tone & 0xffffff) | 0xa0000000, accent));
          const Ink text = p.player && accent == 0 ? gold : ivory;
          label(std::to_string(place(m_f, p)), x + 8, cy - 1, 32, 17, text, right);
          disc(x + 53, cy, 5, swatch(p));
          label(p.name, x + 63, cy - 1, 146, 17, text);
          if (p.time >= 0)
            label(clock_text(p.time), x + 205, cy - 1, r - x - 216, 16, aqua, right);
          else if (p.behind >= .5f)
            label(std::format("+{:.0f} m", p.behind), x + 205, cy - 1, r - x - 216, 16, ice, right);
          cy += listRow;
        }
      }

      void race()
      {
        panel(26, 23, 337, 84);
        label(area(m_f), 43, 44, 183, 16, aqua);
        label(clock_text(m_f.elapsed), 41, 74, 191, 28, ivory);
        line(235, 41, 235, 91, 0x8855e3d1);
        label("LAP", 244, 44, 109, 14, aqua, middle);
        label(std::format("{} / {}", m_f.laps, m_f.totalLaps), 244, 74, 109, 24, ivory, middle);
        panel(m_w - 255, 23, 229, 84, gold);
        label("CRYSTALS", m_w - 238, 44, 106, 14, aqua);
        label("BOOSTS", m_w - 133, 44, 99, 14, gold);
        pickups(m_w - 225, 77, 105);
        if (!m_f.rivalry.empty())
        {
          panel(26, 118, 383, 37);
          label(m_f.rivalry, 40, 136, 355, 16, ivory);
        }
        if (!m_f.standings.empty())
          order();
        if (active_gate())
          direction();
        if (!m_f.gates.empty() && m_f.trackId < 0)
          radar();
        if (!m_f.message.empty())
        {
          const float cy = .29f * m_h;
          panel(m_w / 2 - 164, cy - 46, 328, 92, gold);
          label(m_f.message, m_w / 2 - 153, cy - 4, 306, 50, gold, middle);
        }
      }

      void ranking()
      {
        box(0, 0, m_w, m_h, 0x78021425);
        const float x = m_w / 2 - 310, y = m_h / 2 - 284;
        panel(x, y, 620, 502, gold);
        crest(x + 64, y + 48, .8f);
        const bool quit = m_f.message == "GAVE UP";
        label(quit ? "RACE ABANDONED" : "RACE RESULTS", x + 122, y + 38, 380, 30, ivory);
        label(area(m_f), x + 123, y + 69, 376, 17, aqua);
        line(x + 35, y + 94, x + 585, y + 94, 0x8055e3d1);
        label(m_f.result, x + 20, y + 119, 580, 25, gold, middle);
        if (!m_f.rivalry.empty())
          label(m_f.rivalry, x + 20, y + 146, 580, 16, aqua, middle);
        const float top = y + 163, room = 194;
        const float row = std::clamp(room / static_cast<float>(m_f.standings.size()), 24.f, 32.f);
        const int size = row < 28 ? 17 : 19;
        float cy = top + row / 2;
        for (const Placing& p : visible_rows(m_f, room, row))
        {
          plate(x + 37, cy - row / 2 + 1, 546, row - 2, p.player ? 0xffffcb4d : 0x5010506a, 5);
          const Ink text = p.player ? navy : ivory;
          label(std::to_string(place(m_f, p)), x + 44, cy - 1, 36, size, text, right);
          disc(x + 98, cy, 6, p.player ? navy : swatch(p));
          label(p.name, x + 113, cy - 1, 304, size, text);
          const bool done = p.time >= 0, out = quit && p.player && !done;
          const auto time = done ? clock_text(p.time) : std::string(out ? "gave up" : "still racing");
          label(time, x + 421, cy - 1, 150, done ? size : 16, p.player ? navy : done ? ivory : ice, right);
          cy += row;
        }
        label("TIME", x + 46, y + 384, 60, 14, aqua);
        label(quit ? "--:--" : clock_text(m_f.elapsed), x + 98, y + 383, 150, 22, ivory);
        label("CRYSTALS", x + 262, y + 384, 100, 14, aqua);
        label("BOOSTS", x + 441, y + 384, 80, 14, gold);
        pickups(x + 368, y + 385, 160);
        launch(x + 62, y + 410, 496, "RETURN");
      }

      void results()
      {
        if (!m_f.standings.empty())
        {
          ranking();
          return;
        }
        box(0, 0, m_w, m_h, 0x78021425);
        const float x = m_w / 2 - 285, y = m_h / 2 - 218;
        panel(x, y, 570, 436, gold);
        crest(x + 285, y + 47, 1.08f);
        const bool quit = m_f.message == "GAVE UP";
        label(quit ? "RACE ABANDONED" : "RACE RESULTS", x + 20, y + 94, 530, 32, ivory, middle);
        label(area(m_f), x + 20, y + 130, 530, 18, aqua, middle);
        line(x + 35, y + 161, x + 535, y + 161, 0x8055e3d1);
        label(m_f.result, x + 20, y + 199, 530, 29, gold, middle);
        if (!m_f.rivalry.empty())
          label(m_f.rivalry, x + 20, y + 232, 530, 16, aqua, middle);
        label("TIME", x + 46, y + 260, 175, 14, aqua);
        label(quit ? "--:--" : clock_text(m_f.elapsed), x + 44, y + 297, 179, 26, ivory);
        label("CRYSTALS", x + 243, y + 260, 120, 14, aqua);
        label("BOOSTS", x + 398, y + 260, 120, 14, gold);
        pickups(x + 257, y + 297, 155);
        launch(x + 37, y + 344, 496, "RETURN");
      }

      void pause()
      {
        box(0, 0, m_w, m_h, 0x96051628);
        const float x = m_w / 2 - 254, y = m_h / 2 - 135;
        panel(x, y, 508, 270, gold);
        crest(x + 254, y + 46, 1.18f);
        label("PAUSED", x + 20, y + 101, 468, 36, ivory, middle);
        line(x + 41, y + 145, x + 467, y + 145, 0x8055e3d1);
        action(x + 65, y + 183, "ESC", 53, "Resume", 186);
        action(x + 294, y + 183, "F1", 41, "Controls", 165);
        label(quitGame, x + 20, y + 231, 468, 16, ice, middle);
      }

      void help()
      {
        box(0, 0, m_w, m_h, 0xa0051628);
        const float x = m_w / 2 - 440, y = m_h / 2 - 289;
        panel(x, y, 880, 578, gold);
        crest(x + 66, y + 49, .8f);
        label("FLIGHT MANUAL", x + 127, y + 46, 472, 32, ivory);
        action(x + 726, y + 49, "ESC", 48, "Back", 135);
        line(x + 35, y + 91, x + 845, y + 91, 0x8055e3d1);
        line(x + 440, y + 127, x + 440, y + 538, 0x6055e3d1);
        label("MOVEMENT", x + 43, y + 126, 360, 18, aqua);
        label("TRIALS  /  SYSTEM", x + 478, y + 126, 360, 18, gold);
        const auto row = [&](int n, Text a, Text b, Text c, Text d)
        {
          const float cy = y + 176 + static_cast<float>(n) * 44;
          action(x + 43, cy, a, 103, b, 387);
          action(x + 478, cy, c, 94, d, 387);
        };
        row(0, "WASD", "Move  /  steer", "N", "Choose or create a pilot");
        row(1, "V / T", "Hold to walk  /  turbo", "I / G", "Bag  /  nearby shop");
        row(2, "SPACE", "Jump", "RMB", "Town actions and emotes");
        row(3, "B / E", "Mount  /  dismount", "H / L", "Community  /  race times");
        row(4, "Q", "Transform bike  /  plane", "R / C", "Saharr  /  Cave race");
        row(5, "I / K", "Flight pitch up  /  down", "1 2 3", "Spend a crystal to boost");
        row(6, "SHIFT", "Free ride boost", "X", "Abandon race");
        row(7, "F / F2", "Free camera  /  recover", "F7", "Map studio  /  exit test");
        row(8, "ENTER", "Play  /  accept results", "F3 / F12", "Debug  /  screenshot");
        label(
          "Hold middle mouse to look and sidestep. In a race, follow the gates back to the start.", x + 28, y + 548, 824, 16, ice, middle
        );
      }

    public:
      Hud(Art& art, const Swing& swing, const Frame& frame, uint32_t* pixels, int width, int height, float scale)
          : Painter(art, pixels, width, height, scale), m_swing(swing), m_f(frame), m_w(width / scale), m_h(height / scale)
      {
      }

      void draw()
      {
        if (m_f.paused || m_f.help)
        {
          if (m_f.help)
            help();
          else
            pause();
          return;
        }
        if (m_f.panel || m_f.editing)
          return;
        if (m_f.freeCamera)
        {
          plate(m_w / 2 - 312, m_h - 76, 624, 44, deep);
          label(
            "FREE CAMERA    WASD  Move     Arrows  Look     Q / E  Height     F  Exit", m_w / 2 - 302, m_h - 54, 604, 16, aqua, middle
          );
          return;
        }
        if (m_f.mode == "menu")
          menu();
        else if (m_f.mode == "results")
          results();
        else if (m_f.mode == "world" || m_f.mode == "race")
        {
          const bool racing = m_f.mode == "race";
          if (racing)
            race();
          else if (m_f.playtest)
            holders();
          else
          {
            pilot();
            compass();
            trials();
          }
          speed();
          controls(racing);
        }
        if (!m_f.notice.empty())
        {
          const float y = m_f.mode == "menu" || m_f.mode == "results" ? 42.f : m_h - 154;
          plate(m_w / 2 - 310, y - 25, 620, 50, 0xef051a2c);
          label(m_f.notice, m_w / 2 - 292, y - 1, 584, 18, ivory, middle);
        }
      }
    };
  } // namespace

  ui::Rect standings_area(const Frame& f, float height)
  {
    if (f.standings.empty())
      return {};
    const float rows = static_cast<float>(live_rows(f, height).size());
    return {26, f.rivalry.empty() ? 118.f : 165.f, listWidth, listHead + rows * listRow + listFoot};
  }

  void drawHud(const Frame& frame, int width, int height, std::vector<uint32_t>& pixels)
  {
    if (width <= 0 || height <= 0)
    {
      pixels.clear();
      return;
    }
    static Art art;
    static Swing swing;
    swing.observe(frame);
    pixels.resize(static_cast<size_t>(width) * static_cast<size_t>(height));
    const float scale = std::min(width / 1280.f, height / 720.f);
    Hud hud(art, swing, frame, pixels.data(), width, height, scale);
    hud.draw();
#ifndef __APPLE__
    hud.check();
#endif
  }
} // namespace sky
