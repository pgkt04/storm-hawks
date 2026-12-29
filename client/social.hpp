#pragma once
#include "game.hpp"
#include <set>
#include <string_view>

namespace sky::ui
{
  struct Rect;
}

namespace sky
{
  // Phrase chat, friends and signed trades between the pilots saved on this
  // computer. trade_logic.cpp owns every rule; this panel only shows its rows.
  class Social
  {
  public:
    // False once the player dismisses the panel.
    bool draw(Game& game, const Frame& f);

    void reset()
    {
      *this = {};
    }

  private:
    enum class Page
    {
      Chat,
      Friends,
      Trades
    };

    struct Phrase
    {
      std::string path, label;
      bool leaf;
    };

    struct Pilot
    {
      std::string key, name;
      bool isFriend, saved;
    };

    struct Line
    {
      std::string id, text;
    };

    struct Item
    {
      std::string slot, title, trim, cost;
      int style;
      uint32_t bright, dark;
    };

    using Items = std::vector<Item>;
    using Slots = std::set<std::string>;

    struct Trade
    {
      std::string id, key, name, state, stale;
      bool incoming;
      Items give, get; // from the current pilot's side

      bool open() const
      {
        return state == "open";
      }
    };

    struct Scroll
    {
      float offset = 0;
      bool dragging = false, toEnd = false;
    };

    struct Draft
    {
      std::string key, name, replaces;
      Items mine, theirs;
      Slots give, get;
      Scroll mineScroll, theirScroll;
    };

    class Viewport;

    bool m_loaded = false, m_drafting = false, m_choosing = false;
    float m_scale = 1;
    Page m_page = Page::Chat;
    std::string m_error, m_notice, m_request, m_menu, m_audience = "town", m_partner, m_tip;
    std::vector<Phrase> m_phrases;
    std::vector<Pilot> m_pilots;
    std::vector<Line> m_lines;
    std::vector<Trade> m_trades;
    Slots m_new_lines, m_new_trades;
    Draft m_draft;
    Scroll m_log_scroll{0, false, true}, m_phrase_scroll, m_pilot_scroll, m_friend_scroll, m_trade_scroll;

    void open(Game& game);
    void refresh(Game& game);
    void read_trades(Game& game);
    void submit(Game& game);
    void compose(Game& game, const std::string& key, const std::string& name, const Trade* basis = nullptr);
    void show(Page target);
    bool is_saved(const std::string& key) const;
    std::string name_of(const std::string& key) const;

    float px(float units) const
    {
      return units * m_scale;
    }

    bool frame(const ui::Rect& window) const;
    void tabs(ui::Rect& body, const std::string& pilot);
    void alerts(ui::Rect& body, const Frame& f);
    void tooltip() const;
    void paragraph(ui::Rect& rest, std::string_view words, uint32_t color) const;
    void hint(ui::Rect body, std::string_view words) const;
    bool drop_down(const ui::Rect& box, const std::string& label);
    void choose_pilot(const ui::Rect& body, std::string& key, bool groups);

    void chat(ui::Rect body);
    void log(const ui::Rect& body);
    void phrase_menu(const ui::Rect& body);
    void say(const Phrase& phrase);

    void friends(Game& game, const ui::Rect& body);
    void friend_row(Game& game, ui::Rect row, const Pilot& pilot);

    void offers(Game& game, ui::Rect body);
    void trade_list(Game& game, const ui::Rect& body);
    void trade_card(Game& game, ui::Rect card, const Trade& trade);
    void answers(Game& game, ui::Rect row, const Trade& trade);
    float card_height(const Trade& trade) const;
    float goods_height(size_t count) const;
    void goods(ui::Rect column, std::string_view title, const Items& items);
    void describe(ui::Rect row, const Item& entry, bool enabled = true);

    void terms(ui::Rect body);
    void choose(ui::Rect column, std::string_view title, const Items& bag, Slots& chosen, Scroll& scroll);
    static Item item(const std::vector<std::string>& row, size_t first);
  };
}
