#include "isolation.hpp"
#include "canvas.hpp"
#include "game.hpp"
#include "route.hpp"
#include "audio.hpp"
#include "debug_menu.hpp"
#include "play_ui.hpp"
#include "track.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <fstream>
#include <numbers>
#include <utility>

namespace sky
{
  namespace
  {
    Controls controls;

#ifdef __APPLE__
    bool events()
    {
      return pump_events();
    }
#else
    LRESULT CALLBACK window_proc(HWND window, UINT msg, WPARAM key, LPARAM arg)
    {
      auto* debug = DebugMenu::current();
      if (debug && debug->message(window, msg, key, arg))
        return 1;
      if (!debug || !debug->visible())
        ui::message(window, msg, key, arg);
      switch (msg)
      {
        case WM_DESTROY:
          PostQuitMessage(0);
          return 0;
        case WM_KEYDOWN:
        case WM_KEYUP:
          controls.input(static_cast<unsigned>(key), msg == WM_KEYDOWN);
          return 0;
        case WM_MBUTTONDOWN:
          if (debug && !controls.modal && !debug->visible())
          {
            controls.looking = true;
            controls.lastX = static_cast<short>(LOWORD(arg));
            controls.lastY = static_cast<short>(HIWORD(arg));
          }
          return 0;
        case WM_MBUTTONUP:
          controls.looking = false;
          return 0;
        case WM_MOUSEMOVE:
          if (controls.looking)
          {
            const int x = static_cast<short>(LOWORD(arg)), y = static_cast<short>(HIWORD(arg));
            controls.dx += x - controls.lastX;
            controls.dy += y - controls.lastY;
            controls.lastX = x;
            controls.lastY = y;
          }
          return 0;
        case WM_RBUTTONUP:
        case WM_LBUTTONUP:
          if (controls.modal)
            return 0;
          controls.context = msg == WM_RBUTTONUP;
          controls.clicked = !controls.context;
          controls.clickX = static_cast<short>(LOWORD(arg));
          controls.clickY = static_cast<short>(HIWORD(arg));
          return 0;
        case WM_KILLFOCUS:
          controls.clear();
          controls.pause = true;
          return 0;
        case WM_SIZE:
          controls.resized = true;
          return 0;
        case WM_ERASEBKGND:
          return 1;
        case WM_GETMINMAXINFO:
          reinterpret_cast<MINMAXINFO*>(arg)->ptMinTrackSize = {720, 460};
          return 0;
        default:
          return DefWindowProcW(window, msg, key, arg);
      }
    }

    HWND make_window(HINSTANCE instance)
    {
      SetProcessDPIAware();
      WNDCLASSW wc{};
      wc.hInstance = instance;
      wc.lpszClassName = L"SkyRace.Offline";
      wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
      wc.lpfnWndProc = window_proc;
      wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
      check(RegisterClassW(&wc) != 0, "register game window");
      RECT area{};
      check(SystemParametersInfoW(SPI_GETWORKAREA, 0, &area, 0) != FALSE, "desktop bounds");
      int w = std::min({1440, static_cast<int>(area.right - area.left) - 60, static_cast<int>((area.bottom - area.top - 100) * 16 / 9)});
      RECT r{0, 0, w, w * 9 / 16};
      AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
      auto hwnd = CreateWindowExW(
        0, wc.lpszClassName, L"Storm Hawks  |  Sky Race   -   Offline", WS_OVERLAPPEDWINDOW,
        (area.left + area.right - r.right + r.left) / 2, (area.top + area.bottom - r.bottom + r.top) / 2, r.right - r.left,
        r.bottom - r.top, nullptr, nullptr, instance, nullptr
      );
      check(hwnd != nullptr, "create gameplay window");
      return hwnd;
    }

    bool events()
    {
      MSG msg;
      while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
      {
        if (msg.message == WM_QUIT)
          return false;
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
      }
      return true;
    }
#endif

    struct Extent
    {
      int right, bottom;
    };

    Extent extent(WindowHandle window)
    {
#ifdef __APPLE__
      return {window->width, window->height};
#else
      RECT area{};
      GetClientRect(window, &area);
      return {static_cast<int>(area.right), static_cast<int>(area.bottom)};
#endif
    }

    void describe(std::ostream& log, const Frame& f)
    {
      log << "t=" << f.seconds << " " << f.mode << " " << f.space << " " << f.vehicle << " pilot=" << f.name << " gold=" << f.gold
          << " position=" << f.player.x << "," << f.player.y << "," << f.player.z << " yaw=" << f.heading << " speed=" << f.speed
          << " lap=" << f.laps << "/" << f.totalLaps << " target=" << f.target << " actors=" << f.actors.size() << " " << f.message << " "
          << f.result << std::endl;
    }

    void present(Renderer& renderer, Audio& audio, const Frame& frame, std::ostream& log, bool screenshot)
    {
      audio.update(frame);
      renderer.draw(frame, screenshot ? L"screenshot.bmp" : L"");
      if (screenshot)
        log << "Captured screenshot.bmp" << std::endl;
    }

    // Automation uses the same action path, control axes, collision and callbacks
    // as manual play. It cannot set entity coordinates, scores, clocks or gates.
    class Driver
    {
      WindowHandle m_hwnd;
      Game& m_game;
      Renderer& m_renderer;
      Audio& m_audio;
      std::ostream& m_log;
      Frame m_f;
      PlayUI m_ui;
      int m_tick = 0;

      void step(float turn = 0, float forward = 0, float lift = 0, bool jump = false)
      {
        if (!events())
          throw std::runtime_error("Closed during check");
        m_f = m_game.update(1.f / 60.f, turn, forward, lift, jump);
        m_ui.observe(m_f);
        if (++m_tick % 60 == 0)
          describe(m_log, m_f);
      }

      void capture(const char* name)
      {
        describe(m_log, m_f);
        m_renderer.draw(m_f, Path(std::string(name) + ".bmp"));
        m_audio.update(m_f);
      }

      static void expect(bool condition, const char* message)
      {
        if (!condition)
          throw std::runtime_error(message);
      }

      static float dist(const Vec3& p, const Vec3& q)
      {
        return std::hypot(p.x - q.x, p.z - q.z);
      }

      void key(unsigned k, bool held)
      {
#ifdef __APPLE__
        dispatch({held ? EventKind::keyDown : EventKind::keyUp, k});
#else
        SendMessageW(m_hwnd, held ? WM_KEYDOWN : WM_KEYUP, k, 0);
#endif
      }

      void character(unsigned code)
      {
#ifdef __APPLE__
        dispatch({EventKind::text, code});
#else
        SendMessageW(m_hwnd, WM_CHAR, code, 0);
#endif
      }

      void blur()
      {
#ifdef __APPLE__
        dispatch({EventKind::blur});
#else
        SendMessageW(m_hwnd, WM_KILLFOCUS, 0, 0);
#endif
      }

      void move_mouse(int x, int y)
      {
#ifdef __APPLE__
        dispatch({EventKind::move, 0, x, y});
#else
        SendMessageW(m_hwnd, WM_MOUSEMOVE, controls.looking ? MK_MBUTTON : 0, MAKELPARAM(x, y));
#endif
      }

      void button(unsigned code, bool down, int x, int y)
      {
#ifdef __APPLE__
        dispatch({down ? EventKind::press : EventKind::release, code, x, y});
#else
        const UINT message = code == VK_LBUTTON ? (down ? WM_LBUTTONDOWN : WM_LBUTTONUP)
                             : code == VK_MBUTTON ? (down ? WM_MBUTTONDOWN : WM_MBUTTONUP)
                                                  : (down ? WM_RBUTTONDOWN : WM_RBUTTONUP);
        const WPARAM flag = code == VK_LBUTTON ? MK_LBUTTON : code == VK_MBUTTON ? MK_MBUTTON : MK_RBUTTON;
        SendMessageW(m_hwnd, message, down ? flag : 0, MAKELPARAM(x, y));
#endif
      }

      void client_click(int x, int y)
      {
        const auto advance = [&]
        {
          expect(m_ui.advance(m_hwnd, m_f, 1.f / 60.f) == InputResult::playing, "panel click leaked into gameplay");
          m_renderer.draw(m_f);
        };
        move_mouse(x, y);
        advance();
        button(VK_LBUTTON, true, x, y);
        advance();
        button(VK_LBUTTON, false, x, y);
        advance();
      }

      void tap(unsigned k)
      {
        key(k, true);
        key(k, false);
      }

      void click(float x, float y)
      {
        const auto r = extent(m_hwnd);
        const float scale = std::min(r.right / 1280.f, r.bottom / 720.f);
        const auto pixel = [](float p)
        {
          return static_cast<int>(std::lround(p));
        };
        button(VK_LBUTTON, false, pixel(x * scale), pixel(y * scale));
      }

      void input(int frames = 1)
      {
        for (int i = 0; i < frames; ++i)
        {
          expect(events(), "closed during window input");
          const auto result = m_ui.advance(m_hwnd, m_f, 1.f / 60.f);
          expect(result != InputResult::quit, "unexpected quit");
          if (result == InputResult::screenshot)
            present(m_renderer, m_audio, m_f, m_log, true);
        }
      }

      void menu()
      {
        const float start = m_f.seconds;
        blur();
        input();
        expect(m_f.paused, "menu did not pause on focus loss");
        capture("paused");
        click(730, 408);
        input();
        expect(m_f.help && m_f.paused, "controls button resumed the game");
        tap(VK_ESCAPE);
        input();
        expect(!m_f.help && m_f.paused && m_f.seconds == start, "back lost paused state");
        tap(VK_ESCAPE);
        input();
        expect(!m_f.paused && m_f.mode == "menu" && m_f.seconds > start, "menu did not resume");
        click(1030, 640);
        input();
        expect(m_f.help, "menu controls did not open");
        tap(VK_RETURN);
        input();
        tap(VK_F1);
        input();
        expect(!m_f.help && m_f.mode == "menu", "play leaked through help");
        click(1180, 640);
        input();
        expect(m_ui.current() == PlayUI::Panel::confirmQuit, "menu quit did not request confirmation");
        capture("quit");
        tap(VK_ESCAPE);
        input();
        expect(m_ui.current() == PlayUI::Panel::none && m_f.mode == "menu", "quit cancellation left the menu");
        tap(VK_ESCAPE);
        input();
        tap(VK_RETURN);
        expect(m_ui.advance(m_hwnd, m_f, .01f) == InputResult::quit, "confirmed quit ignored");
      }

      void debug_frame()
      {
        input();
        m_renderer.draw(m_f);
      }

      void debug_click(int x, int y)
      {
        expect(events(), "closed before debug gesture");
        client_click(extent(m_hwnd).right - 412 + x, 16 + y);
      }

      void diagnostics()
      {
        auto& panel = *DebugMenu::current();
        tap(VK_F3);
        debug_frame();
        expect(panel.visible(), "F3 did not open debug menu");
        click(1180, 76); // would start Cave if it reached the game HUD
        debug_frame();
        expect(m_f.mode == "world", "debug click leaked to time trials");
        tap(VK_F12);
        input();
        debug_click(36, 150);
        expect(panel.frozen(), "simulation freeze did not engage");
        const float stopped = m_f.seconds;
        key('W', true);
        input(5);
        key('W', false);
        debug_click(136, 150);
        debug_click(242, 150);
        debug_click(335, 193);
        expect(m_f.seconds == stopped && panel.hideHud() && panel.wireframe(), "render toggles changed simulation time");
        capture("debug-render");
        tap(VK_F3);
        input();
        expect(
          !panel.visible() && !panel.hideHud() && !panel.wireframe() && m_f.seconds > stopped, "debug settings persisted after closing"
        );
        tap(VK_F3);
        debug_frame();
        debug_click(245, 193);
        debug_click(115, 236);
        expect(panel.typing(), "actor filter not focused");
        for (char letter : std::string_view("vendor"))
        {
          const unsigned code = letter - 'a' + 'A';
          key(code, true);
          character(letter);
          debug_frame();
          key(code, false);
          debug_frame();
        }
        debug_frame();
        expect(m_f.mode == "world" && m_f.vehicle == "avatar" && m_f.speed == 0, "actor search triggered gameplay");
        capture("debug-actors");
        tap(VK_ESCAPE);
        input();
        expect(!panel.visible() && !m_f.paused, "Escape did not dismiss only the debug menu");
      }

      void takeoff(const std::string& prefix)
      {
        const auto look = m_f.appearance;
        const auto origin = m_f.player;
        route(m_game, VK_SPACE);
        for (int i = 0; i < 56; ++i)
        {
          step(i < 12 ? .4f : i < 24 ? -.4f : 0, 1, 0, i == 10);
          expect(pilot_roll() == 0, "running turn tilted pilot");
        }
        expect(dist(origin, m_f.player) > 1.f, "player did not move");
        route(m_game, VK_SPACE);
        capture((prefix + "walk").c_str());
        route(m_game, 'B');
        for (int i = 0; i < 48; ++i)
        {
          step(.35f, 1);
          m_renderer.draw(m_f);
        }
        expect(m_f.vehicle == "bike" && std::abs(pilot_roll()) > .01f, "bike did not bank into turn");
        expect(m_f.appearance == look && !m_f.insidePilot(), "pilot lost on mounting");
        expect(m_f.sand.has_value(), "driving raises no sand");
        capture((prefix + "bike").c_str());
        route(m_game, VK_SHIFT);
        step(.35f, 1);
        expect(m_f.speed > 40.f, "free ride boost did not reach the vehicle controller");
        for (int i = 0; i < 8; ++i)
        {
          m_renderer.draw(m_f);
          step(.35f, 1);
        }
        if (prefix.empty())
          capture("boost-turn");
        route(m_game, 'Q');
        const auto start = m_f.player;
        for (int i = 0; i < 114; ++i)
        {
          const bool banking = i > 31 && i < 53;
          step(banking ? -.5f : 0, 1, i < 70 ? 1.f : 0.f);
          m_renderer.draw(m_f);
          if (i == 52)
          {
            expect(pilot().clip == "leftplane" && !m_f.insidePilot() && m_f.appearance == look, "banking pilot is not in view");
            capture((prefix + "flight-turn").c_str());
          }
          if (i == 14)
          {
            expect(pilot().clip == "bike_to_fly" && pilot().phase > .25f && pilot().phase < .75f, "wing deployment skipped its middle frames");
            if (prefix.empty())
              capture("deploy");
          }
        }
        expect(m_f.vehicle == "plane" && m_f.player.y > start.y + 3 && dist(start, m_f.player) > 3, "no lift-off");
        expect(!m_f.sand, "the plane raises sand");
        capture((prefix + "flight").c_str());
      }

      void travel()
      {
        const auto origin = m_f.player;
        const float heading = m_f.heading;
        key(VK_UP, true);
        input(20);
        expect(dist(origin, m_f.player) > 1 && m_f.speed > 0, "up arrow did not move");
        blur();
        const float clock = m_f.seconds;
        tap('R');
        input(10);
        expect(m_f.seconds == clock && m_f.paused, "pause leaked simulation time");
        tap(VK_ESCAPE);
        input(5);
        expect(m_f.mode == "world" && !m_f.paused && m_f.speed == 0, "focus lost a key release");
        diagnostics();
        key(VK_DOWN, true);
        input(12);
        key(VK_DOWN, false);
        const float back = dist(origin, m_f.player);
        key('S', true);
        input(10);
        key('S', false);
        expect(back < 3 && dist(origin, m_f.player) < back, "backwards control failed");
        key(VK_LEFT, true);
        input(8);
        key(VK_LEFT, false);
        expect(m_f.heading < heading - .1f, "left arrow ignored");
        key(VK_RIGHT, true);
        input(8);
        key(VK_RIGHT, false);
        expect(std::abs(m_f.heading - heading) < .001f, "right arrow ignored");
        key('A', true);
        input(8);
        key('A', false);
        expect(m_f.heading < heading - .1f, "A ignored");
        key('D', true);
        input(8);
        key('D', false);
        expect(std::abs(m_f.heading - heading) < .001f, "D ignored");
        tap(VK_SPACE);
        input(14);
        expect(m_f.player.y > origin.y + .5f, "jump did not leave ground");
        input(45);
        expect(std::abs(m_f.player.y - origin.y) < .2f, "jump did not land");
        tap('B');
        input();
        expect(m_f.vehicle == "bike", "B did not mount");
        input(35);
        expect(pilot().clip == "getonbike001" && pilot().phase > 0, "stationary mount pose did not advance");
        capture("mounting");
        key('B', true);
        key('B', true);
        input(5);
        key('B', false);
        expect(m_f.vehicle == "avatar", "B repeat toggled twice");
        tap('B');
        input();
        key('W', true);
        tap(VK_SHIFT);
        input();
        expect(m_f.speed > 40, "Shift did not boost");
        tap('Q');
        input();
        tap('E');
        tap('R');
        input(32);
        expect(m_f.mode == "world" && m_f.vehicle == "plane", "transform interrupted by dismount or race");
        key('I', true);
        input(42);
        key('I', false);
        const float peak = m_f.player.y;
        key('K', true);
        input(32);
        key('K', false);
        key('W', false);
        expect(peak > origin.y + 5 && m_f.player.y < peak, "flight pitch did not climb and dive");
        tap('E');
        input();
        expect(m_f.vehicle == "avatar", "E failed to dismount from flight");
        tap(VK_HOME);
        input(4);
        expect(dist(m_f.player, origin) < .01f && std::abs(m_f.player.y - origin.y) < .1f, "Home did not restore spawn");
      }

      void forfeits()
      {
        const auto balance = m_f.gold;
        for (int attempt = 0; attempt < 3; ++attempt)
        {
          // One continuous session: loading, countdown, then active flight.
          if (!attempt)
            click(1180, 76);
          else if (attempt == 1)
            click(1020, 76);
          else
            tap('R');
          input();
          expect(m_f.mode == "race" && m_f.space == (attempt ? "saharr_test_2" : "cave_track"), "wrong time trial");
          if (attempt == 1)
          {
            input(233);
            expect(m_f.message == "Ready" || m_f.message == "Set", "countdown missing");
            capture("countdown");
            tap(VK_F3);
            debug_frame();
            debug_click(158, 193);
            capture("debug-race");
            tap(VK_F3);
            input();
          }
          else if (attempt == 2)
          {
            for (int i = 0; i < 480 && m_f.target != 1; ++i)
              input();
            expect(m_f.target == 1 && m_f.vehicle == "bike", "bike not unlocked at starting gate");
            tap('Q');
            key('W', true);
            input(35);
            expect(m_f.vehicle == "plane" && m_f.speed > 0, "not flying before quit");
            tap('Q');
            input(4); // An already pending transform can still finish.
          }
          tap('X');
          input();
          const auto stopped = m_f.player;
          for (int i = 0; i < 360 && m_f.mode != "results"; ++i)
          {
            if (i == 4 || i == 106 || i == 116)
            {
              tap('X');
              tap('Q');
              tap('C');
            }
            input();
          }
          expect(m_f.mode == "results" && m_f.message == "GAVE UP" && m_f.result == "No gold awarded", "bad forfeit summary");
          tap('Q');
          tap('B');
          input(45);
          key('W', false);
          expect(
            m_f.vehicle == "avatar" && m_f.gold == balance && dist(stopped, m_f.player) < .01f,
            "retired racer moved, changed vehicle or earned gold"
          );
          capture(attempt == 0 ? "loading-quit" : attempt == 1 ? "abandoned" : "flight-quit");
          if (attempt == 2)
            click(640, 516);
          else
            tap(VK_RETURN);
          input();
          tap(VK_RETURN);
          input(104);
          expect(
            m_f.mode == "world" && m_f.space == "saharr_test_2" && m_f.vehicle == "avatar" && fixtures() == 5 && m_f.gates.empty() &&
              m_f.gold == balance,
            "forfeit did not restore a clean hub"
          );
          describe(m_log, m_f);
        }
      }

      // The console, three shopkeepers and the pilot. People come and go.
      size_t fixtures() const
      {
        return std::ranges::count(m_f.actors, 0u, &Actor::id);
      }

      const Actor* person(uint32_t id) const
      {
        const auto found = std::ranges::find(m_f.actors, id, &Actor::id);
        return found == m_f.actors.end() ? nullptr : &*found;
      }

      static bool on_foot(const Actor& actor)
      {
        return actor.id && actor.model != "bike" && actor.model != "plane";
      }

      // Runs toward somebody until they are within earshot.
      bool approach(uint32_t id)
      {
        for (int i = 0; i < 60 * 8; ++i)
        {
          const Actor* who = person(id);
          if (!who)
            return false;
          if (dist(who->position, m_f.player) < 3.5f)
            return true;
          const float bearing = std::atan2(who->position.x - m_f.player.x, who->position.z - m_f.player.z);
          const float error = std::remainder(bearing - m_f.heading, 2 * std::numbers::pi_v<float>);
          step(std::clamp(error * 3.f, -1.f, 1.f), std::abs(error) < .5f ? 1.f : 0.f);
        }
        return false;
      }

      void meet_people()
      {
        std::vector<std::pair<float, uint32_t>> people;
        for (const Actor& actor : m_f.actors)
          if (on_foot(actor))
            people.emplace_back(dist(actor.position, m_f.player), actor.id);
        expect(people.size() >= 8, "town is empty");
        std::ranges::sort(people);
        capture("townsfolk");
        for (const auto& [distance, id] : people)
        {
          if (!approach(id))
            continue;
          expect(m_game.command("town|talk|" + std::to_string(id)).empty(), "nobody answered");
          for (int i = 0; i < 50; ++i)
          {
            step();
            m_renderer.draw(m_f);
          }
          const Actor* who = person(id);
          expect(who && !who->says.empty() && !who->name.empty(), "conversation has no reply");
          capture("talk");
          return;
        }
        throw std::runtime_error("Nobody in town can be reached");
      }

      // Prize for the player's place among the rivals.
      int place_prize() const
      {
        static constexpr int prizes[] = {100, 75, 50, 25};
        const auto player = std::ranges::find(m_f.standings, true, &Placing::player);
        expect(player != m_f.standings.end(), "player missing from the standings");
        const auto place = static_cast<size_t>(player - m_f.standings.begin());
        const auto finished = std::ranges::count_if(m_f.standings, [](const Placing& p) { return p.time >= 0; });
        m_log << "Rivals place=" << place + 1 << " of=" << m_f.standings.size() << " finished=" << finished << std::endl;
        return place + 1 == m_f.standings.size() ? 25 : prizes[std::min<size_t>(place, 3)];
      }

      const Actor& pilot() const
      {
        for (const auto& actor : m_f.actors)
          if (actor.pilot)
            return actor;
        throw std::runtime_error("Missing rendered pilot");
      }

      float pilot_roll() const
      {
        return pilot().roll;
      }

    public:
      void features(bool saved);

      Driver(WindowHandle h, Game& g, Renderer& r, Audio& a, std::ostream& l)
          : m_hwnd(h), m_game(g), m_renderer(r), m_audio(a), m_log(l), m_ui(g, r, controls)
      {
      }

      void run(const std::wstring& test)
      {
        const int wait = test == L"--reload" ? 1 : 240;
        for (int i = 0; i < wait; ++i)
        {
          step();
          if (test == L"--menu" && i == 12)
            capture("splash");
        }
        expect(m_f.mode == "menu" && !m_f.actors.empty(), "no local pilot");
        if (test == L"--menu")
        {
          menu();
          return;
        }
        if (test == L"--abandon")
          capture("menu");
        if (test == L"--reload")
          describe(m_log, m_f);
        if (test == L"--features" || test == L"--saved")
        {
          features(test == L"--saved");
          return;
        }
        const auto balance = m_f.gold;
        if (test == L"--abandon")
          click(220, 636);
        else
          tap(VK_RETURN);
        input(330 - wait);
        expect(m_f.mode == "world" && m_f.gold == balance && m_f.actors.size() >= 5, "world entry did not restore player and NPCs");
        if (test == L"--abandon")
          capture("world");
        if (test == L"--reload")
        {
          describe(m_log, m_f);
          return;
        }
        if (test == L"--abandon")
        {
          travel();
          forfeits();
          return;
        }
        if (test == L"--ghost")
        {
          tap('L');
          debug_frame();
          debug_frame();
          expect(m_ui.current() == PlayUI::Panel::races, "time trials panel failed to open");
          capture("leaderboard");
          const auto r = extent(m_hwnd);
          const auto hud = std::max(1.f, std::min(r.right / 1280.f, r.bottom / 720.f));
          const auto scale = std::min({hud, (r.right - 24) / 820.f, (r.bottom - 24) / 500.f});
          client_click(int(r.right * .5f + 240 * scale), int(r.bottom * .5f + 198 * scale));
          input(410);
          expect(
            m_f.mode == "race" && m_f.trackId == 0 && !m_f.actors.empty() && m_f.actors.back().ghost && m_f.rivalry.starts_with("Ghost:"),
            "recorded Saharr ghost did not launch"
          );
          capture("ghost");
          tap('X');
          input(180);
          tap(VK_RETURN);
          input(90);
          expect(m_f.mode == "world" && m_f.gold == balance && m_f.rivalry.empty(), "ghost quit impacted balance");
          return;
        }
        if (test == L"--smoke")
        {
          tap(VK_F1);
          input();
          expect(m_f.help, "F1 did not open the flight manual");
          capture("controls");
          tap(VK_ESCAPE);
          input();
          auto start = m_f.player;
          const float initial_heading = m_f.heading;
          for (int i = 0; i < 30; ++i)
            step(1);
          expect(
            m_f.heading > initial_heading + 1.f && dist(start, m_f.player) < .01f && pilot_roll() == 0,
            "stationary right turn changed the pilot's stance"
          );
          capture("turn");
          for (int i = 0; i < 30; ++i)
            step(-1);
          expect(std::abs(m_f.heading - initial_heading) < .001f && pilot_roll() == 0, "left turn tilted pilot");
          takeoff("");
          route(m_game, 'Q');
          for (int j = 0; j < 48; ++j)
          {
            step(.5f);
            if (j == 14)
            {
              expect(
                pilot().clip == "fly_to_bike" && pilot().phase > .25f && pilot().phase < .75f, "wing retraction interrupted by steering"
              );
              capture("retract");
            }
          }
          expect(std::abs(pilot_roll()) > .01f, "no residual vehicle lean before dismount");
          route(m_game, 'E');
          step();
          expect(m_f.vehicle == "avatar" && pilot_roll() == 0, "vehicle lean persisted after dismount");
          route(m_game, VK_HOME);
          step();
          capture("home");
          return;
        }
        const bool cave = test == L"--cave", rivals = test == L"--rivals";
        expect(cave || rivals || test == L"--race", "unknown session type");
        if (rivals)
          meet_people();
        expect(m_game.command(rivals ? "rivals|level|normal" : "rivals|solo").empty(), "rivals setting refused");
        tap(cave ? 'C' : 'R');
        input(234);
        expect(m_f.standings.size() == (rivals ? 6u : 0u), "wrong field of racers");
        expect(m_f.mode == "race" && m_f.gates.size() == 3 && m_f.totalLaps == (cave ? 1 : 2), "did not enter race");
        const auto line = ridingLine(cave);
        const float start_heading = std::atan2(line[1].x - m_f.player.x, line[1].z - m_f.player.z);
        const auto aligned = [&]
        {
          return std::cos(m_f.heading - start_heading) > .999f && std::cos(pilot().yaw - start_heading) > .999f;
        };
        expect(aligned(), "countdown bike faces away from the starting straight");
        capture(cave ? "cave-countdown" : rivals ? "grid" : "countdown");
        size_t corner = 1;
        int last = -1, stalled = 0, crossings = 0;
        // Start late, so the race has to be won by overtaking.
        int waiting = rivals ? 75 : 0;
        bool started = false, takeoff = false, got_crystal = false;
        int after_finish = 0;
        float nearest = 1e6f;
        for (int i = 0; i < 60 * 300 && m_f.mode != "results"; ++i)
        {
          if (m_f.target != last)
          {
            last = m_f.target;
            if (last >= 0)
            {
              expect(last == crossings % 3, "race skipped a gate");
              m_log << "Gate " << last << std::endl;
              ++crossings;
            }
            describe(m_log, m_f);
            if (!started && last == 1)
            {
              expect(aligned(), "launch changed the bike's heading");
              started = true;
            }
          }
          if (m_f.target < 0)
          {
            if (++after_finish == 109)
            {
              tap('Q');
              tap('X');
            }
            input();
            continue;
          }
          if (!started || waiting > 0)
          {
            waiting -= started;
            step();
            continue;
          }
          float range = dist(line[corner], m_f.player);
          const float lead = std::clamp(.48f * m_f.speed, 6.f, 21.f);
          if (range < lead)
          {
            corner = corner + 1 == line.size() ? 1 : corner + 1;
            range = dist(line[corner], m_f.player);
            nearest = 1e6f;
          }
          if (range < nearest - .15f)
          {
            nearest = range;
            stalled = 0;
          }
          if (++stalled > 60 * 4)
          {
            m_log << "Stopped making progress toward turn " << corner << std::endl;
            capture(cave ? "cave-stall" : "stall");
            throw std::runtime_error("Route blocked on the recorded driving line");
          }
          const auto goal = line[corner];
          float bearing = std::atan2(goal.x - m_f.player.x, goal.z - m_f.player.z);
          float error = std::remainder(bearing - m_f.heading, 2 * std::numbers::pi_v<float>);
          if (!takeoff && std::abs(error) < .12f)
          {
            route(m_game, 'Q');
            takeoff = true;
          }
          float lift = std::clamp((goal.y - m_f.player.y) * .085f, -1.f, 1.f);
          float throttle = takeoff && std::abs(error) < .55f ? 1.f : 0.f;
          step(std::abs(error) < .015f ? 0.f : std::clamp(error * 3.f, -1.f, 1.f), throttle, lift);
          if (rivals && i % 240 == 0 && i <= 960)
            capture(("rivals-" + std::to_string(i / 240)).c_str());
          if (i == 180 && !rivals)
            capture(cave ? "cave-race" : "race");
          if (!cave && !rivals && !got_crystal && m_f.crystals > 0)
          {
            expect(m_f.held != 0, "no spendable crystal after collection");
            capture("crystal");
            got_crystal = true;
          }
          if (cave && i == 600)
            capture("tunnel");
        }
        input(36); // keep the dialog open beyond the last transform deadline
        capture(cave ? "cave-result" : rivals ? "rivals-result" : "result");
        expect(
          m_f.mode == "results" && m_f.message == "FINISH!" && !m_f.result.empty() && m_f.gold > balance, "finish and reward not observed"
        );
        if (!cave)
          expect(m_f.boosts > 0 && m_f.crystals > 0, "course pickups not observed");
        expect(crossings == (cave ? 4 : 7) && m_f.laps == m_f.totalLaps, "wrong race distance");
        const float first = cave ? 45.f : 60.f;
        const int placement = rivals                     ? place_prize()
                              : m_f.elapsed < first      ? 100
                              : m_f.elapsed < first + 15 ? 75
                              : m_f.elapsed < first + 30 ? 50
                                                         : 25;
        expect(m_f.gold - balance == placement + 10 * m_f.crystals + 5 * m_f.boosts, "wrong trial payout");
        m_log << "Trial track=" << m_f.trackId << " laps=" << m_f.laps << " seconds=" << m_f.elapsed << " crystals=" << m_f.crystals
              << " boosts=" << m_f.boosts << " before=" << balance << " after=" << m_f.gold << std::endl;
        const auto reward = m_f.gold;
        route(m_game, VK_RETURN);
        for (int i = 0; i < 105; ++i)
          step();
        expect(m_f.mode == "world" && m_f.space == "saharr_test_2" && m_f.gold == reward, "hub balance not restored");
        expect(m_f.standings.empty(), "rivals followed the pilot home");
        if (!rivals)
          capture("returned");
      }
    };

#include "feature_checks.inc"

    void play(WindowHandle hwnd, Game& game, Renderer& renderer, Audio& audio, std::ostream& log)
    {
      using Clock = std::chrono::steady_clock;
      PlayUI ui(game, renderer, controls);
#ifndef __APPLE__
      ShowWindow(hwnd, SW_SHOW);
#endif
      auto now = Clock::now();
      Frame frame = game.update(0.001f, 0, 0, 0, false);
      std::string mode;
      float next_log = 0;
      while (events())
      {
#ifndef __APPLE__
        if (IsIconic(hwnd))
        {
          WaitMessage();
          now = Clock::now();
          continue;
        }
#endif
        if (controls.resized)
        {
          const auto r = extent(hwnd);
          renderer.resize(r.right, r.bottom);
          controls.resized = false;
        }
        auto start = Clock::now();
        float remaining = std::clamp(std::chrono::duration<float>(start - now).count(), .0001f, .15f);
        now = start;
        const auto result = ui.advance(hwnd, frame, remaining);
        if (result == InputResult::quit)
          return;
        const bool screenshot = result == InputResult::screenshot;
        const std::string display = frame.mode + ":" + frame.vehicle;
        if (mode != display || frame.seconds >= next_log || screenshot)
        {
          describe(log, frame);
          mode = display;
          next_log = frame.seconds + 5;
        }
        present(renderer, audio, frame, log, screenshot);
      }
    }
  }

  void run_client(const Path& data, const std::wstring& test, std::ostream& log)
  {
#ifdef __APPLE__
    MacWindow window;
    struct CloseWindow
    {
      ~CloseWindow()
      {
        close_window();
      }
    } close;
    open_window(window, controls, !test.empty());
    auto* hwnd = &window;
#else
    HWND hwnd = make_window(GetModuleHandleW(nullptr));
#endif
    const auto rect = extent(hwnd);
    log << "window " << rect.right << 'x' << rect.bottom << std::endl;
    Renderer renderer(hwnd, data, rect.right, rect.bottom);
    std::ifstream keys(data / "actors.txt");
    if (!keys)
      throw std::runtime_error("Cannot read data/actors.txt; prepare the private data cache");
    std::string key;
    size_t count = 0;
    while (keys >> key)
    {
      if (key.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_") != std::string::npos || key.size() > 64)
        throw std::runtime_error("Invalid actor key");
      renderer.setModel(key, loadScene(data / (key + ".scene")));
      ++count;
    }
    if (!count)
      throw std::runtime_error("No actors prepared");
    Audio audio(data);
    log << count << " native models; local audio=" << audio.available() << std::endl;
    Game session(data, renderer, audio);
    if (!test.empty())
      Driver(hwnd, session, renderer, audio, log).run(test);
    else
      play(hwnd, session, renderer, audio, log);
    log << "Session complete" << std::endl;
#ifndef __APPLE__
    DestroyWindow(hwnd);
#endif
  }
}

#ifndef __APPLE__
int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR args, int)
{
  using namespace sky;
  try
  {
    isolatedSession();
  }
  catch (...)
  {
    return 4;
  }
  std::ofstream log("client.log");
  try
  {
    log << "Private AppContainer; network capabilities 0; children denied; checked profile" << std::endl;
    run_client(binaryDir() / "data", args, log);
    return 0;
  }
  catch (const std::exception& e)
  {
    log << "Stopped: " << e.what() << std::endl;
    if (!*args)
      MessageBoxA(nullptr, e.what(), "Sky Race - Offline", MB_ICONERROR);
    return 1;
  }
}
#endif
