#pragma once
#include "runtime.hpp"

namespace sky
{
  class Game;

  namespace ui
  {
    struct Plate;
  }

  enum class TownSpot : unsigned char;

  class Town
  {
  public:
    void open(float x, float y);
    void reset();
    bool draw(Game&, const Frame&);
    void hint(Game&, const Frame&) const;
    int use(Game&, const Frame&, float x, float y) const;
    // Whoever a left click at this point talks to, 0 for nobody.
    static uint32_t person(Game&, const Frame&, float x, float y);
    static int nearestVendor(const Frame&); // -1 none, 0 Endo, 1 Arix
    int choice = 0;

  private:
    enum class Page
    {
      world,
      gestures,
      options,
      quit
    } m_page = Page::world;

    void turn(Page);
    void choose(int result);
    void command(Game&, const char* request);
    void world(Game&, const Frame&, const ui::Plate&);
    void console(Game&, const ui::Plate&, bool ready);
    void vendor(const ui::Plate&, bool ready);
    void pilot(Game&, const Frame&, const ui::Plate&);
    void resident(Game&, const Frame&, const ui::Plate&);
    void guide_me(const Frame&, const ui::Plate&);
    void shortcuts(Game&, const Frame&, const ui::Plate&);
    void gestures(Game&, const ui::Plate&);
    void options(Game&, const ui::Plate&);
    void quit(const ui::Plate&);

    float m_anchor_x = 0, m_anchor_y = 0;
    bool m_opening = false, m_closing = false, m_sound = false;
    TownSpot m_selected{}, m_guide{};
    uint32_t m_person = 0;
    std::string m_person_name, m_guide_pilot, m_error;
  };
} // namespace sky
