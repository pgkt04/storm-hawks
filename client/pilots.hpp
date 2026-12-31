#pragma once
#include "runtime.hpp"
#include <array>
#include <random>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace sky
{
  class Game;

  // The original character selection and creation screens. The session owns the
  // draft, so the 3D pilot previews it; this class mirrors what it last reported.
  class Pilots
  {
  public:
    // False once dismissed. Entering the world also dismisses.
    bool draw(Game& game, const Frame& frame);
    bool closeup() const
    {
      return m_closeup;
    }
    // Forget panel state. The caller drops the draft with "pilots|cancel".
    void reset();

  private:
    enum Field
    {
      Class,
      Species,
      Gender,
      Hair,
      Clothes,
      Eyes,
      Skin,
      Hair1,
      Hair2,
      Cloth1,
      Cloth2,
      Fields
    };

    // What the held mouse button drags: a colour field or one of these.
    enum Grip
    {
      Nothing = -1,
      Turntable = Fields,
      Scrollbar
    };

    enum class Ask
    {
      none,
      notice,
      job,
      species,
      rename,
      archive,
      restore
    };

    enum class Answer
    {
      waiting,
      accepted,
      refused
    };

    struct Pilot
    {
      std::string name, gold;
      int item = 0;
      std::array<int, Fields> look{};
    };

    struct Page;

    std::vector<Pilot> m_pilots;
    std::vector<std::string> m_archived;
    Pilot m_draft;
    std::string m_mode, m_error, m_name;
    int m_selected = -1, m_cap = 0, m_facing = 0;
    int m_grip = Nothing, m_first_archived = 0, m_chosen_archived = 0;
    float m_grab = 0, m_scroll = 0;
    bool m_stale = true, m_gear = false, m_closeup = false;
    Ask m_ask = Ask::none;
    std::mt19937 m_random{std::random_device{}()};

    // Session
    void refresh(Game& game);
    bool send(Game& game, const std::string& request);
    bool adjust(Game& game, int& mirror, int value, const std::string& request);
    void set(Game& game, Field field, int value);
    void step(Game& game, Field field, int count, int by);
    void turn(Game& game, int degrees);
    void randomize(Game& game, bool everything);
    void save(Game& game);

    // Names
    void type();
    bool listed(std::string_view candidate) const;
    bool shelved(std::string_view candidate) const;
    std::string free_name() const;

    // Character selection
    bool roster(Game& game, Page& page);
    void entries(Game& game, Page& page);
    void entry(Page& page, const Pilot& pilot, float y, bool chosen) const;
    void scrollbar(Page& page);
    void nameplate(Game& game, Page& page);

    // Character creation
    void creation(Game& game, Page& page);
    void name_field(Page& page) const;
    void kinds(Game& game, Page& page);
    void colours(Game& game, Page& page);
    void slider(Game& game, Page& page, Field field, float x, float y, float width);
    void arrows(Game& game, Page& page, Field field, std::span<const char* const> names, float y, std::string_view what);
    void preview(Game& game, Page& page);

    void turntable(Game& game, Page& page);
    void dialog(Game& game);
    Answer prompt(Page& page, std::string_view title, std::string_view text, int icon, bool refusable);
    void archived_names(Page& page);
  };
}
