#pragma once
#include "game.hpp"
#include "effects.hpp"
#include "artwork.hpp"
#include "map_studio.hpp"
#include "pilots.hpp"
#include "name_tags.hpp"
#include "rivalry.hpp"
#include "social.hpp"
#include "town.hpp"
#include "wardrobe.hpp"
#include <array>
#include <utility>

namespace sky
{
  struct Controls
  {
    std::array<bool, 256> down{}, pressed{};
    bool resized = false, pause = false, help = false, clicked = false, context = false;
    int clickX = 0, clickY = 0;
    bool looking = false, modal = false;
    int lastX = 0, lastY = 0, dx = 0, dy = 0;

    void input(unsigned k, bool is_down)
    {
      if (k >= down.size())
        return;
      if (is_down && !down[k])
        pressed[k] = true;
      down[k] = is_down;
    }

    bool take(unsigned key)
    {
      return std::exchange(pressed[key], false);
    }

    void clear()
    {
      down = {};
      pressed = {};
      clicked = context = looking = false;
      dx = dy = 0;
    }
  };

  enum class InputResult
  {
    playing,
    screenshot,
    quit
  };
  void route(Game& game, unsigned key);

  // Game panel events are dispatched on the window thread. Scene changes are
  // queued for advance(), never performed with a draw batch still in use.
  class PlayUI
  {
  public:
    enum class Panel
    {
      none,
      pilots,
      inventory,
      shop,
      social,
      town,
      races,
      confirmQuit
    };
    PlayUI(Game& game, Renderer& renderer, Controls& input);
    ~PlayUI();
    InputResult advance(WindowHandle hwnd, Frame& frame, float seconds);

    Panel current() const
    {
      return m_panel;
    }

    const MapStudio& editor() const
    {
      return m_studio;
    }

    void observe(Frame& f)
    {
      m_rivalry.update(f);
      m_artwork.update(f);
    }

  private:
    void draw(const Frame& frame, const JetSockets* jets);
    void dismiss();
    void select(Panel next);
    void result(std::string error);
    void town_action(int choice, const Frame& frame);
    void hotkeys(const Frame& frame);
    void pointer(WindowHandle hwnd, const Frame& frame);
    void fly(Frame& f, float dt);
    void update(Frame& f, float dt);
    void decorate(Frame& f);
    Game& m_game;
    Renderer& m_renderer;
    Controls& m_keys;
    Pilots m_pilots;
    Wardrobe m_wardrobe;
    Social m_social;
    Town m_town;
    Rivalry m_rivalry;
    NameTags m_tags;
    Effects m_effects;
    Artwork m_artwork;
    MapStudio m_studio;
    Panel m_panel = Panel::none;
    int m_pending = 0, m_launch = -1;
    bool m_closing = false, m_quit = false, m_free_camera = false, m_walking = false, m_mail_waiting = false;
    Vec3 m_eye{};
    float m_yaw = 0, m_pitch = 0, m_tilt = 0, m_notice_time = 0;
    std::string m_notice, m_entered;
  };
}
