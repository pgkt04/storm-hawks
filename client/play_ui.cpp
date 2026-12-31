#include "play_ui.hpp"
#include "debug_menu.hpp"
#include "track.hpp"
#include "canvas.hpp"
#include <algorithm>
#include <cmath>
#include <format>
#include <stdexcept>

namespace sky
{
  void route(Game& game, unsigned key)
  {
    switch (key)
    {
      case VK_RETURN:
        game.action("play");
        break;
      case 'B':
        game.action("mount");
        break;
      case 'Q':
        game.action("plane");
        break;
      case 'E':
        game.action("dismount");
        break;
      case 'R':
        game.action("race");
        break;
      case 'C':
        game.action("cave");
        break;
      case 'X':
        game.action("quit_race");
        break;
      case VK_F2:
      case VK_HOME:
        game.action("home");
        break;
      case 'T':
        game.action("turbo");
        break;
      case VK_SHIFT:
        game.action("boost");
        break;
      case VK_SPACE:
        game.action("position");
        break;
    }
  }

  PlayUI::PlayUI(Game& session, Renderer& display, Controls& input)
      : m_game(session), m_renderer(display), m_keys(input), m_rivalry(true), m_artwork(m_game.data()), m_studio(m_game.data())
  {
    m_renderer.setOverlay([this](const Frame& frame, const JetSockets* jets) { draw(frame, jets); });
  }

  PlayUI::~PlayUI()
  {
    m_renderer.setOverlay({});
  }

  void PlayUI::result(std::string error)
  {
    if (error.empty())
      return;
    m_notice = std::move(error);
    m_notice_time = 3.f;
  }

  void PlayUI::dismiss()
  {
    switch (m_panel)
    {
      case Panel::pilots:
        result(m_game.command("pilots|cancel"));
        m_pilots.reset();
        break;
      case Panel::town:
        m_town.reset();
        break;
      case Panel::inventory:
      case Panel::shop:
        m_wardrobe.reset();
        break;
      case Panel::social:
        m_social.reset();
        m_entered.clear();
        break;
      case Panel::races:
        m_rivalry.reset();
        break;
      case Panel::none:
        return;
      case Panel::confirmQuit:
        break;
    }
    m_panel = Panel::none;
    m_keys.clear();
  }

  void PlayUI::select(Panel next)
  {
    dismiss();
    m_panel = next;
    m_keys.clear();
    m_notice_time = 0;
  }

  void PlayUI::town_action(int choice, const Frame& f)
  {
    switch (choice)
    {
      case 1:
        select(Panel::inventory);
        break;
      case 2:
      case 3:
        select(Panel::shop);
        m_wardrobe.openShop(choice - 2);
        break;
      case 4:
        select(Panel::social);
        break;
      case 5:
        select(Panel::races);
        break;
      case 6:
        m_keys.help = true;
        break;
      case 7:
        result(m_game.command("roster"));
        break;
      case 8:
        m_quit = true;
        break;
      default:
        if (f.mode == "world" && !f.custom)
          result("Right-click for actions, or move closer to a shopkeeper.");
        break;
    }
  }

  void PlayUI::pointer(WindowHandle hwnd, const Frame& f)
  {
    if (std::exchange(m_keys.context, false) && f.mode == "world" && !f.custom && !m_keys.pause && !m_keys.help)
    {
      select(Panel::town);
      m_town.open(static_cast<float>(m_keys.clickX), static_cast<float>(m_keys.clickY));
      return;
    }
    if (!std::exchange(m_keys.clicked, false))
      return;
#ifdef __APPLE__
    const int screenWidth = hwnd->width, screenHeight = hwnd->height;
#else
    RECT r{};
    GetClientRect(hwnd, &r);
    const int screenWidth = r.right, screenHeight = r.bottom;
#endif
    const float scale = std::min(screenWidth / 1280.f, screenHeight / 720.f);
    if (scale <= 0)
      return;
    const float x = m_keys.clickX / scale, y = m_keys.clickY / scale, w = screenWidth / scale, h = screenHeight / scale;
    const auto in = [&](float l, float t, float width, float height)
    {
      return x >= l && x < l + width && y >= t && y < t + height;
    };
    if (m_keys.help)
      m_keys.pressed[VK_ESCAPE] = true;
    else if (m_keys.pause)
    {
      if (in(w / 2 + 40, h / 2 + 24, 165, 48))
        m_keys.pressed[VK_F1] = true;
      else
        m_keys.pressed[VK_ESCAPE] = true;
    }
    else if (f.mode == "menu")
    {
      if (in(56, h - 121, 425, 66))
        m_keys.pressed[VK_RETURN] = true;
      if (in(56, h - 253, 425, 118))
        m_keys.pressed['N'] = true;
      if (in(w - 327, h - 109, 149, 58))
        m_keys.pressed[VK_F1] = true;
      if (in(w - 178, h - 109, 150, 58))
        m_keys.pressed[VK_ESCAPE] = true;
    }
    else if (f.mode == "results" && in(w / 2 - 248, h / 2 + 126, 496, 66))
      m_keys.pressed[VK_RETURN] = true;
    else if (f.mode == "world" && !f.custom)
    {
      const unsigned button = Artwork::button(f, x, y);
      if (button == VK_RBUTTON)
      {
        select(Panel::town);
        m_town.open(static_cast<float>(m_keys.clickX), static_cast<float>(m_keys.clickY));
      }
      else if (button)
        m_keys.pressed[button] = true;
      else if (in(w - 330, 23, 304, 85))
        m_keys.pressed[x < w - 178 ? 'R' : 'C'] = true;
      else if (in(26, 23, 296, 85))
        m_keys.pressed['I'] = true;
      else if (in(26, 119, 296, 39))
        m_keys.pressed[x < 123 ? 'H' : x < 224 ? 'L' : VK_F7] = true;
      else if (const auto id = Town::person(m_game, f, static_cast<float>(m_keys.clickX), static_cast<float>(m_keys.clickY)))
        result(m_game.command("town|talk|" + std::to_string(id)));
      else
        town_action(m_town.use(m_game, f, static_cast<float>(m_keys.clickX), static_cast<float>(m_keys.clickY)), f);
    }
  }

  void PlayUI::hotkeys(const Frame& f)
  {
    if (f.mode == "menu" && m_keys.take('N'))
    {
      select(Panel::pilots);
      return;
    }
    if (f.mode == "menu")
      return;
    if (f.mode == "race" || f.custom == track::riding)
    {
      for (int slot = 0; slot < 3; ++slot)
        if (m_keys.take('1' + slot))
          result(m_game.command("track|crystal|" + std::to_string(slot)));
    }
    if (f.custom)
    {
      if (m_keys.take('R') && f.custom >= track::riding)
        result(track::retry(m_game));
      m_keys.take('C');
      m_keys.take('T');
      return;
    }
    if (f.mode != "world")
      return;
    if (m_keys.take('F'))
    {
      m_free_camera = !m_free_camera;
      m_eye = f.camera;
      m_yaw = std::atan2(f.focus.x - m_eye.x, f.focus.z - m_eye.z);
      m_pitch = std::atan2(f.focus.y - m_eye.y, std::hypot(f.focus.x - m_eye.x, f.focus.z - m_eye.z));
      m_keys.clear();
      return;
    }
    if (m_free_camera)
      return;
    const bool on_foot = f.vehicle == "avatar";
    if (m_keys.take(VK_F7))
    {
      if (!on_foot)
      {
        result("Dismount with E to open the map studio.");
        return;
      }
      try
      {
        m_studio.open(f);
      }
      catch (const std::exception& e)
      {
        result(e.what());
      }
      m_keys.clear();
    }
    else if (m_keys.take('N'))
    {
      m_keys.clear();
      result(m_game.command("roster"));
    }
    else if (m_keys.take('H') || m_keys.take(VK_RETURN))
      select(Panel::social);
    else if (m_keys.take('L'))
      select(Panel::races);
    else if (on_foot && m_keys.take('I'))
      select(Panel::inventory);
    else if (m_keys.take('G'))
    {
      const int vendor = Town::nearestVendor(f);
      if (vendor < 0)
        result("Approach a shopkeeper on foot to trade.");
      else
        town_action(vendor + 2, f);
    }
  }

  void PlayUI::fly(Frame& f, float dt)
  {
    const auto& d = m_keys.down;
    m_yaw += (d[VK_RIGHT] - d[VK_LEFT]) * dt * 1.8f + .005f * m_keys.dx;
    m_pitch = std::clamp(m_pitch + (d[VK_UP] - d[VK_DOWN]) * dt * 1.4f - .005f * m_keys.dy, -1.52f, 1.52f);
    const float step = dt * (d[VK_SHIFT] ? 60.f : 12.f);
    const float forward = step * (d['W'] - d['S']), side = step * (d['D'] - d['A']);
    const auto sy = std::sin(m_yaw), cy = std::cos(m_yaw), cp = std::cos(m_pitch), sp = std::sin(m_pitch);
    m_eye.x += sy * cp * forward + cy * side;
    m_eye.z += cy * cp * forward - sy * side;
    m_eye.y += sp * forward + step * (d['E'] - d['Q']);
    f.camera = m_eye;
    f.focus = {m_eye.x + sy * cp, m_eye.y + sp, m_eye.z + cy * cp};
  }

  void PlayUI::update(Frame& f, float dt)
  {
    const bool editor = m_studio.active() && !m_studio.testing();
    if (editor)
      return;
    const bool input = m_panel == Panel::none && !m_free_camera && !DebugMenu::current()->typing();
    if (input)
    {
      for (unsigned k = 0; k < m_keys.pressed.size(); ++k)
        if (m_keys.pressed[k])
          route(m_game, k);
    }
    const auto& d = m_keys.down;
    const bool walk = input && d['V'] && f.vehicle == "avatar" && f.mode == "world";
    if (walk != m_walking)
    {
      m_walking = walk;
      m_game.action(walk ? "walk" : "run");
    }
    const bool aiming = input && f.vehicle == "avatar" && f.mode == "world" && m_keys.looking;
    const float strafe = aiming ? static_cast<float>(d['D'] - d['A']) : 0;
    const float turn = input ? static_cast<float>(((!aiming && d['D']) || d[VK_RIGHT]) - ((!aiming && d['A']) || d[VK_LEFT])) : 0;
    const float look = aiming ? .005f * m_keys.dx : 0;
    if (aiming)
      m_tilt = std::clamp(m_tilt + .005f * m_keys.dy, -.65f, .95f);
    else
      m_tilt *= std::max(0.f, 1.f - 8 * dt);
    const float forward = input ? static_cast<float>((d['W'] || d[VK_UP]) - (d['S'] || d[VK_DOWN])) : 0;
    const float lift = input ? static_cast<float>(d['I'] - d['K']) : 0;
    bool jump = input && m_keys.pressed[VK_SPACE];
    float remaining = dt;
    while (remaining > 0)
    {
      const float slice = std::min(remaining, 1.f / 50.f);
      f = m_game.update(slice, turn, forward, lift, jump, strafe, look * slice / dt, m_tilt);
      jump = false;
      remaining -= slice;
    }
    if (m_studio.testing() && f.custom == track::parked)
    {
      m_studio.stopTest();
      m_keys.clear();
    }
    if (m_free_camera)
      fly(f, dt);
    if (!f.custom)
      observe(f);
    else
      m_artwork.update(f);
    if (f.mode == "world" && !f.custom && m_entered != f.name)
    {
      m_notice_time = 0;
      m_entered = f.name;
      m_mail_waiting = false;
      const auto mail = m_game.query("social");
      if (!mail.empty() && mail.front().size() >= 4)
      {
        const auto& row = mail.front();
        m_mail_waiting = row[1] != "0" || row[2] != "0" || row[3] != "0";
        if (m_mail_waiting)
          result(std::format("H  /  {} unread messages, {} offers, {} replies", row[1], row[2], row[3]));
      }
    }
    else if (f.mode == "menu")
    {
      m_entered.clear();
      m_notice_time = 0;
    }
  }

  void PlayUI::decorate(Frame& f)
  {
    f.paused = m_keys.pause;
    f.help = m_keys.help;
    f.preview = m_panel == Panel::pilots;
    f.portrait = f.preview && m_pilots.closeup();
    if (f.portrait)
    {
      f.camera.x = f.focus.x = f.player.x + .29f;
      f.camera.y = f.player.y + 1.84f;
      f.focus.y = f.player.y + 1.76f;
    }
    else if (f.preview && f.mode == "menu")
      f.camera.x = f.focus.x = f.player.x + 1.1f;
    f.panel = m_panel != Panel::none;
    f.freeCamera = m_free_camera;
    f.editing = m_studio.active() && !m_studio.testing();
    f.playtest = m_studio.testing();
    f.mailWaiting = m_mail_waiting;
    if (f.editing)
      m_studio.update(f);
    if (m_panel == Panel::inventory && f.vehicle == "avatar")
      Wardrobe::aim(f);
    if (m_notice_time > 0 && !f.editing && !f.panel)
      f.notice = m_notice;
    const bool modal = (f.panel || f.editing) && !f.paused && !f.help;
    if (modal != m_keys.modal)
    {
      ui::clear_input();
      m_keys.modal = modal;
    }
  }

  InputResult PlayUI::advance(WindowHandle hwnd, Frame& f, float dt)
  {
    auto& debug = *DebugMenu::current();
    const bool screenshot = m_keys.take(VK_F12);
    m_notice_time -= dt;
    if (m_closing)
    {
      dismiss();
      m_closing = false;
      if (m_pending)
        town_action(std::exchange(m_pending, 0), f);
      if (m_launch >= 0)
        result(m_game.command("track|start|" + std::to_string(std::exchange(m_launch, -1))));
    }
    if (m_keys.take(VK_F3) && !m_studio.active() && m_panel == Panel::none)
      debug.toggle();
    if (!debug.visible() && m_panel == Panel::none && !m_studio.active() && !m_free_camera)
      pointer(hwnd, f);
    if (m_keys.take(VK_ESCAPE))
    {
      if (debug.visible())
        debug.toggle();
      else if (m_keys.help)
        m_keys.help = false;
      else if (m_keys.pause)
        m_keys.pause = false;
      else if (m_studio.active())
        m_studio.escape();
      else if (m_panel != Panel::none)
        dismiss();
      else if (m_free_camera)
        m_free_camera = false;
      else if (f.mode == "menu")
        select(Panel::confirmQuit);
      else
        m_keys.pause = true;
      m_keys.clear();
    }
    if (m_panel == Panel::confirmQuit && m_keys.take(VK_RETURN))
      return InputResult::quit;
    if (m_panel == Panel::none && !m_studio.active() && m_keys.take(VK_F1))
      m_keys.help = !m_keys.help;
    if (debug.typing())
      m_keys.clear();
    if (!m_keys.pause && !m_keys.help && !debug.frozen())
    {
      if (m_studio.active() && m_keys.take(VK_F7))
      {
        if (m_studio.testing())
          m_studio.stopTest();
        else
          m_studio.escape();
        m_keys.clear();
      }
      else if (m_panel == Panel::none && (!m_studio.active() || m_studio.testing()))
      {
        if (!debug.visible())
          hotkeys(f);
      }
      m_studio.apply(m_game);
      update(f, dt);
    }
    m_keys.pressed = {};
    m_keys.clicked = m_keys.context = false;
    m_keys.dx = m_keys.dy = 0;
    decorate(f);
    if (m_quit)
      return InputResult::quit;
    return screenshot ? InputResult::screenshot : InputResult::playing;
  }

  void PlayUI::draw(const Frame& f, const JetSockets* jets)
  {
    auto& debug = *DebugMenu::current();
    if (f.paused || f.help)
      return;
    if (ui::input().released && (f.panel || f.editing || f.mode == "menu"))
      m_game.click();
    if (m_studio.active())
      m_studio.draw(f);
    if (f.editing || debug.hideHud())
      return;
    if (!f.panel && !m_free_camera)
    {
      if (m_effects.active(f))
        m_effects.draw(f, jets);
      m_tags.draw(
        f,
        [this](Vec3 from, Vec3 to)
        {
          float distance;
          return m_game.collision().ray(from, to, distance);
        }
      );
      m_artwork.draw(f);
    }
    if (debug.visible() || m_studio.active() || m_free_camera)
      return;
    bool keep = true;
    switch (m_panel)
    {
      case Panel::pilots:
        keep = m_pilots.draw(m_game, f);
        break;
      case Panel::inventory:
      case Panel::shop:
        keep = m_wardrobe.draw(m_game, f);
        break;
      case Panel::social:
        keep = m_social.draw(m_game, f);
        break;
      case Panel::races:
        keep = m_rivalry.draw(m_game, f);
        if (!keep)
          m_launch = m_rivalry.choice;
        break;
      case Panel::town:
        keep = m_town.draw(m_game, f);
        if (!keep)
          m_pending = m_town.choice;
        break;
      case Panel::confirmQuit:
      {
        const auto& screen = ui::input();
        const float x = screen.width * .5f - 172, y = screen.height * .5f - 70;
        ui::panel({x, y, 344, 140}, "Leave Sky Race?");
        ui::text({x + 16, y + 43, 312, 30}, "Exit to the desktop?", ui::white, 18, ui::center);
        if (ui::button({x + 16, y + 86, 150, 36}, "Quit   [Enter]"))
          m_quit = true;
        if (ui::button({x + 178, y + 86, 150, 36}, "Stay   [Esc]"))
          keep = false;
        break;
      }
      case Panel::none:
        if (f.mode == "world" && !f.custom)
          m_town.hint(m_game, f);
        break;
    }
    m_closing = !keep;
  }
}
