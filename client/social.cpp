#include "social.hpp"
#include "artwork.hpp"
#include "canvas.hpp"
#include <algorithm>
#include <charconv>

namespace sky
{
  namespace
  {
    using ui::Color;
    using ui::Rect;

    constexpr size_t cells = 4; // the original trade window

    constexpr Color bark = 0xff38230f, well = 0xf0182631, card = 0xff223746, cardLine = 0xff4a6779;
    constexpr Color parchment = 0xffdbb978, alert = 0xff6b2418, opaque = 0xff000000;

    // Heights and gaps in units of a 1280 x 720 screen.
    constexpr float bodySize = 16, smallSize = 14, lineHeight = 21, buttonHeight = 34, itemHeight = 42, gap = 8;
    constexpr float cardTitle = 26, cardPadding = 10;

    Rect inset(Rect r, float by)
    {
      return {r.x + by, r.y + by, std::max(0.f, r.w - 2 * by), std::max(0.f, r.h - 2 * by)};
    }

    // A part of a frame sprite, in fractions of its size.
    Rect part(Rect r, float x, float y, float w, float h)
    {
      return {r.x + x * r.w, r.y + y * r.h, w * r.w, h * r.h};
    }

    // Each of these removes a strip and the space beside it from the rest.
    Rect take_top(Rect& rest, float height, float space = 0)
    {
      const Rect strip{rest.x, rest.y, rest.w, height};
      rest.y += height + space;
      rest.h = std::max(0.f, rest.h - height - space);
      return strip;
    }

    Rect take_bottom(Rect& rest, float height, float space = 0)
    {
      const Rect strip{rest.x, rest.y + rest.h - height, rest.w, height};
      rest.h = std::max(0.f, rest.h - height - space);
      return strip;
    }

    Rect take_left(Rect& rest, float width, float space = 0)
    {
      const Rect strip{rest.x, rest.y, width, rest.h};
      rest.x += width + space;
      rest.w = std::max(0.f, rest.w - width - space);
      return strip;
    }

    Rect take_right(Rect& rest, float width, float space = 0)
    {
      const Rect strip{rest.x + rest.w - width, rest.y, width, rest.h};
      rest.w = std::max(0.f, rest.w - width - space);
      return strip;
    }

    // Views into the given text; a single word wider than the line keeps its own.
    std::vector<std::string_view> wrap(std::string_view words, float width, float size)
    {
      std::vector<std::string_view> result;
      while (!words.empty())
      {
        if (ui::measure(words, size) <= width)
        {
          result.push_back(words);
          break;
        }
        size_t end = words.find(' ');
        for (size_t next = end; next != words.npos; next = words.find(' ', next + 1))
        {
          if (ui::measure(words.substr(0, next), size) > width)
            break;
          end = next;
        }
        result.push_back(words.substr(0, end));
        words.remove_prefix(end == words.npos ? words.size() : end + 1);
      }
      return result;
    }

    Color rgb(const std::string& hex)
    {
      Color value = 0;
      std::from_chars(hex.data(), hex.data() + hex.size(), value, 16);
      return opaque | value;
    }

    std::string join(const std::set<std::string>& values)
    {
      std::string result;
      for (const auto& value : values)
        result += (result.empty() ? "" : ",") + value;
      return result;
    }

    const char* outcome(const std::string& state)
    {
      if (state == "done")
        return "Traded";
      if (state == "declined")
        return "Declined";
      if (state == "withdrawn")
        return "Withdrawn";
      if (state == "countered")
        return "Answered with new terms";
      return "Interrupted before anything moved";
    }
  }

  // A dark well whose rows scroll. The clip also hides its rows from the pointer.
  class Social::Viewport
  {
  public:
    static float inner_width(const Rect& bounds, float scale)
    {
      return bounds.w - (2 * padding + barWidth) * scale;
    }

    Viewport(const Rect& bounds, float content, Scroll& scroll, float scale)
    {
      ui::fill(bounds, well, 7 * scale);
      ui::outline(bounds, cardLine, scale, 7 * scale);
      m_area = inset(bounds, padding * scale);
      const Rect bar = take_right(m_area, barWidth * scale);
      const float hidden = std::max(0.f, content - m_area.h);
      if (ui::hover(bounds))
        scroll.offset -= ui::input().wheel * wheelStep * scale;
      if (hidden > 0)
        slide(bar, hidden, scroll, scale);
      if (scroll.toEnd)
        scroll.offset = hidden;
      scroll.toEnd = false;
      scroll.offset = std::clamp(scroll.offset, 0.f, hidden);
      m_cursor = m_area.y - scroll.offset;
      if (hidden > 0)
        draw_bar(bar, scroll.offset / hidden, scale);
      ui::clip(m_area);
    }

    ~Viewport()
    {
      ui::unclip();
    }

    Viewport(const Viewport&) = delete;
    Viewport& operator=(const Viewport&) = delete;

    Rect row(float height, float space = 0)
    {
      const Rect result{m_area.x, m_cursor, m_area.w, height};
      m_cursor += height + space;
      return result;
    }

    bool visible(const Rect& r) const
    {
      return r.y < m_area.y + m_area.h && r.y + r.h > m_area.y;
    }

  private:
    static constexpr float padding = 8, barWidth = 16, knobHeight = 22, wheelStep = 48;

    static void slide(const Rect& bar, float hidden, Scroll& scroll, float scale)
    {
      const auto& in = ui::input();
      if (in.pressed && ui::hover(bar))
        scroll.dragging = true;
      if (scroll.dragging)
      {
        const float knob = knobHeight * scale;
        scroll.offset = (in.y - bar.y - knob / 2) / std::max(1.f, bar.h - knob) * hidden;
      }
      if (!in.down)
        scroll.dragging = false;
    }

    static void draw_bar(const Rect& bar, float position, float scale)
    {
      const Rect rope = {bar.x + bar.w * .3f, bar.y, bar.w * .5f, bar.h};
      if (!ui::sprite("scrollbar", rope))
        ui::fill(rope, card, rope.w / 2);
      const float height = knobHeight * scale;
      const Rect knob{bar.x, bar.y + (bar.h - height) * position, bar.w + 4 * scale, height};
      if (!ui::sprite("endscroll_knob", knob))
        ui::fill(knob, ui::gold, 4 * scale);
    }

    Rect m_area;
    float m_cursor;
  };

  Social::Item Social::item(const std::vector<std::string>& row, size_t first)
  {
    // slot, prototype, title, text, trim, cost, sale value, style, bright, dark, metal
    return {row.at(first),          row.at(first + 2),     row.at(first + 4), row.at(first + 5), std::stoi(row.at(first + 7)),
            rgb(row.at(first + 8)), rgb(row.at(first + 9))};
  }

  bool Social::is_saved(const std::string& key) const
  {
    return std::ranges::any_of(m_pilots, [&](const Pilot& p) { return p.saved && p.key == key; });
  }

  std::string Social::name_of(const std::string& key) const
  {
    if (key == "town")
      return "Everyone in town";
    if (key == "friends")
      return "All friends";
    const auto pilot = std::ranges::find(m_pilots, key, &Pilot::key);
    return pilot == m_pilots.end() ? "Choose a pilot" : pilot->name;
  }

  void Social::show(Page target)
  {
    m_page = target;
    m_choosing = false;
  }

  void Social::refresh(Game& game)
  {
    m_error = game.query("social").at(0).at(4);
    m_pilots.clear();
    for (const auto& row : game.query("social|pilots"))
      m_pilots.push_back({row.at(0), row.at(1), row.at(2) == "1", row.at(3) == "1"});
    m_lines.clear();
    for (const auto& row : game.query("social|log"))
    {
      m_lines.push_back({row.at(0), row.at(1) + ": " + row.at(2)});
      if (!m_loaded && row.at(3) == "1")
        m_new_lines.insert(row.at(0));
    }
    read_trades(game);
    if (m_audience != "town" && m_audience != "friends" && !is_saved(m_audience))
      m_audience = "town";
    if (!is_saved(m_partner))
      m_partner.clear();
  }

  void Social::read_trades(Game& game)
  {
    m_trades.clear();
    for (const auto& row : game.query("social|trades"))
    {
      if (row.at(0) == "item")
      {
        auto& trade = m_trades.back();
        (row.at(1) == "give" ? trade.give : trade.get).push_back(item(row, 2));
        continue;
      }
      m_trades.push_back({row.at(1), row.at(3), row.at(4), row.at(5), row.at(7), row.at(2) == "in", {}, {}});
      if (!m_loaded && row.at(6) == "1")
        m_new_trades.insert(row.at(1));
    }
  }

  void Social::open(Game& game)
  {
    for (const auto& row : game.query("social|phrases"))
      m_phrases.push_back({row.at(0), row.at(1), row.at(2) == "1"});
    refresh(game);
    m_loaded = true;
    if (!m_error.empty())
      return;
    const bool waiting = std::ranges::any_of(m_trades, [](const Trade& t) { return t.incoming && t.open(); });
    if (m_new_lines.empty() && (waiting || !m_new_trades.empty()))
      show(Page::Trades);
    // The panel remembers what was new; the save can count it as delivered.
    if (!m_new_lines.empty() || !m_new_trades.empty())
      m_notice = game.command("social|read");
  }

  void Social::submit(Game& game)
  {
    if (m_request.empty())
      return;
    const bool offered = m_request.starts_with("social|offer|");
    m_notice = game.command(m_request);
    m_request.clear();
    if (offered && m_notice.empty())
    {
      m_drafting = false;
      m_trade_scroll = {};
    }
    refresh(game);
    m_log_scroll.toEnd = true;
  }

  void Social::compose(Game& game, const std::string& key, const std::string& name, const Trade* basis)
  {
    m_draft = {};
    m_draft.key = key;
    m_draft.name = name;
    for (const auto& row : game.query("social|items"))
      m_draft.mine.push_back(item(row, 0));
    for (const auto& row : game.query("social|items|" + key))
      m_draft.theirs.push_back(item(row, 0));
    if (basis)
    {
      const auto carry = [](const Items& items, const Items& bag, Slots& chosen)
      {
        for (const auto& entry : items)
          if (std::ranges::find(bag, entry.slot, &Item::slot) != bag.end())
            chosen.insert(entry.slot);
      };
      m_draft.replaces = basis->id;
      carry(basis->give, m_draft.mine, m_draft.give);
      carry(basis->get, m_draft.theirs, m_draft.get);
    }
    m_drafting = true;
    m_notice.clear();
    show(Page::Trades);
  }

  void Social::paragraph(Rect& rest, std::string_view words, Color color) const
  {
    for (const auto line : wrap(words, rest.w, px(bodySize)))
      ui::text(take_top(rest, px(lineHeight)), line, color, px(bodySize));
  }

  // An empty page, explained.
  void Social::hint(Rect body, std::string_view words) const
  {
    ui::fill(body, well, px(7));
    body = inset(body, px(16));
    paragraph(body, words, ui::muted);
  }

  bool Social::drop_down(const Rect& box, const std::string& label)
  {
    const bool toggled = ui::button(box, label, true, m_choosing);
    const float width = px(18);
    ui::sprite(m_choosing ? "up" : "down", {box.x + box.w - width - px(8), box.y + (box.h - width) / 2, width, width});
    if (toggled)
    {
      m_choosing = !m_choosing;
      m_pilot_scroll = {};
    }
    return m_choosing;
  }

  void Social::choose_pilot(const Rect& body, std::string& key, bool groups)
  {
    std::vector<std::string> keys;
    if (groups)
      keys = {"town", "friends"};
    for (const auto& p : m_pilots)
      if (p.saved)
        keys.push_back(p.key);
    const float height = px(buttonHeight), space = px(4);
    Viewport view(body, static_cast<float>(keys.size()) * (height + space), m_pilot_scroll, m_scale);
    for (const auto& choice : keys)
    {
      const Rect row = view.row(height, space);
      if (!view.visible(row) || !ui::button(row, name_of(choice), true, key == choice))
        continue;
      key = choice;
      m_choosing = false;
    }
  }

  void Social::chat(Rect body)
  {
    Rect side = take_right(body, std::min(px(310), body.w * .44f), px(gap));
    log(body);
    ui::text(take_top(side, px(lineHeight)), "Speak to", bark, px(bodySize), ui::left, true);
    const bool listed = drop_down(take_top(side, px(buttonHeight), px(4)), name_of(m_audience));
    paragraph(
      side, m_pilots.empty() ? "You are the only pilot saved on this computer." : "Delivered when you next fly as that pilot.", bark
    );
    take_top(side, px(4));
    if (listed)
      choose_pilot(side, m_audience, true);
    else
      phrase_menu(side);
  }

  void Social::log(const Rect& body)
  {
    if (m_lines.empty())
    {
      hint(body, "Nobody has said anything yet. Pick a phrase to start.");
      return;
    }
    const float width = Viewport::inner_width(body, m_scale), height = px(lineHeight), space = px(3);
    std::vector<std::vector<std::string_view>> blocks;
    float content = 0;
    for (const auto& line : m_lines)
    {
      blocks.push_back(wrap(line.text, width, px(bodySize)));
      content += static_cast<float>(blocks.back().size()) * height + space;
    }
    Viewport view(body, content, m_log_scroll, m_scale);
    for (size_t i = 0; i < m_lines.size(); ++i)
    {
      const Color color = m_new_lines.contains(m_lines[i].id) ? ui::aqua : ui::white;
      Rect block = view.row(static_cast<float>(blocks[i].size()) * height, space);
      if (!view.visible(block))
        continue;
      for (const auto words : blocks[i])
        ui::text(take_top(block, height), words, color, px(bodySize));
    }
  }

  void Social::phrase_menu(const Rect& body)
  {
    const std::string prefix = m_menu.empty() ? "" : m_menu + ".";
    std::vector<const Phrase*> choices;
    for (const auto& p : m_phrases)
      if (p.path.starts_with(prefix) && p.path.find('.', prefix.size()) == std::string::npos)
        choices.push_back(&p);
    const float height = px(31), space = px(4);
    const size_t rows = choices.size() + (m_menu.empty() ? 0 : 1);
    std::string next = m_menu;
    Viewport view(body, static_cast<float>(rows) * (height + space), m_phrase_scroll, m_scale);
    if (!m_menu.empty() && ui::button(view.row(height, space), "< Back"))
    {
      const auto dot = m_menu.rfind('.');
      next = dot == std::string::npos ? "" : m_menu.substr(0, dot);
    }
    for (const auto* phrase : choices)
    {
      const Rect row = view.row(height, space);
      if (!view.visible(row) || !ui::button(row, phrase->label))
        continue;
      if (phrase->leaf)
        say(*phrase);
      else
        next = phrase->path;
    }
    if (next != m_menu)
      m_phrase_scroll = {};
    m_menu = next;
  }

  void Social::say(const Phrase& phrase)
  {
    const bool group = m_audience == "town" || m_audience == "friends";
    m_request = "social|say|" + (group ? m_audience : "to|" + m_audience) + "|" + phrase.path;
  }

  void Social::friends(Game& game, const Rect& body)
  {
    if (m_pilots.empty())
    {
      hint(
        body, "Friends are the other pilots saved on this computer. Create another pilot at the "
              "selection screen and they will appear here."
      );
      return;
    }
    const float height = px(46), space = px(6);
    Viewport view(body, static_cast<float>(m_pilots.size()) * (height + space), m_friend_scroll, m_scale);
    for (const auto& p : m_pilots)
    {
      const Rect row = view.row(height, space);
      if (view.visible(row))
        friend_row(game, row, p);
    }
  }

  void Social::friend_row(Game& game, Rect row, const Pilot& pilot)
  {
    ui::fill(row, card, px(6));
    ui::outline(row, pilot.isFriend ? ui::gold : cardLine, px(1), px(6));
    row = inset(row, px(6));
    if (ui::button(take_right(row, px(134), px(6)), pilot.isFriend ? "Remove friend" : "Add friend"))
      m_request = (pilot.isFriend ? "social|unfriend|" : "social|friend|") + pilot.key;
    if (ui::button(take_right(row, px(80), px(6)), "Trade", pilot.saved))
    {
      m_partner = pilot.key;
      compose(game, pilot.key, pilot.name);
    }
    if (ui::button(take_right(row, px(96), px(10)), "Message", pilot.saved))
    {
      m_audience = pilot.key;
      show(Page::Chat);
    }
    take_left(row, px(6));
    const char* status = !pilot.saved ? "no longer saved" : pilot.isFriend ? "friend" : "";
    ui::text(take_right(row, ui::measure(status, px(smallSize)), px(8)), status, pilot.isFriend ? ui::gold : ui::muted, px(smallSize));
    ui::text(row, pilot.name, ui::white, px(bodySize), ui::left, true);
  }

  void Social::describe(Rect row, const Item& entry, bool enabled)
  {
    if (ui::hover(row))
      m_tip = entry.trim;
    const Rect icon = take_left(row, row.h, px(8));
    Artwork::garment(icon.x, icon.y, icon.h, entry.style, entry.bright, entry.dark);
    ui::text(take_top(row, row.h * .52f), entry.title, enabled ? ui::white : ui::muted, px(15));
    const float side = px(13), top = row.y + (row.h - side) / 2;
    for (const Color dye : {entry.bright, entry.dark})
    {
      const Rect swatch{take_left(row, side, px(3)).x, top, side, side};
      ui::fill(swatch, dye);
      ui::outline(swatch, opaque);
    }
    take_left(row, px(4));
    ui::text(row, entry.cost + " gold", enabled ? ui::gold : ui::muted, px(smallSize));
  }

  float Social::goods_height(size_t count) const
  {
    return px(lineHeight) + (count ? static_cast<float>(count) * px(itemHeight) : px(lineHeight));
  }

  void Social::goods(Rect column, std::string_view title, const Items& items)
  {
    ui::text(take_top(column, px(lineHeight)), title, ui::muted, px(smallSize), ui::left, true);
    if (items.empty())
      ui::text(take_top(column, px(lineHeight)), "Nothing", ui::muted, px(smallSize));
    for (const auto& entry : items)
      describe(take_top(column, px(itemHeight - 4), px(4)), entry);
  }

  void Social::choose(Rect column, std::string_view title, const Items& bag, Slots& chosen, Scroll& scroll)
  {
    Rect heading = take_top(column, px(lineHeight), px(4));
    const std::string count = std::to_string(chosen.size()) + " / " + std::to_string(cells);
    ui::text(heading, title, bark, px(bodySize), ui::left, true);
    ui::text(heading, count, bark, px(bodySize), ui::right, true);
    if (bag.empty())
    {
      hint(column, "This bag is empty. Worn clothes cannot be traded.");
      return;
    }
    Viewport view(column, static_cast<float>(bag.size()) * px(itemHeight), scroll, m_scale);
    for (const auto& entry : bag)
    {
      Rect row = view.row(px(itemHeight - 4), px(4));
      if (!view.visible(row))
        continue;
      const bool enabled = chosen.contains(entry.slot) || chosen.size() < cells;
      if (enabled && ui::clicked(row) && !chosen.erase(entry.slot))
        chosen.insert(entry.slot);
      const bool on = chosen.contains(entry.slot);
      if (on || (enabled && ui::hover(row)))
        ui::fill(row, card, px(5));
      if (on)
        ui::outline(row, ui::aqua, px(1), px(5));
      take_left(row, px(6));
      const Rect slot = take_left(row, px(24), px(4));
      const Rect box{slot.x, slot.y + (slot.h - px(26)) / 2, slot.w, px(26)};
      if (!ui::sprite("checkbox", box, on, enabled ? ui::white : 0x80ffffff))
      {
        ui::outline(box, enabled ? ui::gold : ui::muted, px(2));
        if (on)
          ui::fill(inset(box, px(6)), ui::aqua);
      }
      describe(row, entry, enabled);
    }
  }

  void Social::terms(Rect body)
  {
    ui::text(take_top(body, px(lineHeight), px(2)), "Trade with " + m_draft.name, bark, px(18), ui::left, true);
    Rect buttons = take_bottom(body, px(buttonHeight), px(4));
    const std::string note = "Your signature covers exactly these items. " + m_draft.name + " must sign before anything moves.";
    const auto note_lines = static_cast<float>(wrap(note, body.w, px(bodySize)).size());
    Rect words = take_bottom(body, note_lines * px(lineHeight), px(4));
    paragraph(words, note, bark);
    choose(take_left(body, (body.w - px(gap)) / 2, px(gap)), "You give", m_draft.mine, m_draft.give, m_draft.mineScroll);
    choose(body, "You receive", m_draft.theirs, m_draft.get, m_draft.theirScroll);

    const bool any = !m_draft.give.empty() || !m_draft.get.empty();
    if (ui::button(take_left(buttons, px(150), px(gap)), "Sign and send", any))
      m_request = "social|offer|" + m_draft.key + "|" + join(m_draft.give) + "|" + join(m_draft.get) +
                  (m_draft.replaces.empty() ? "" : "|" + m_draft.replaces);
    if (ui::button(take_left(buttons, px(100)), "Cancel"))
    {
      m_drafting = false;
      m_notice.clear();
    }
  }

  void Social::offers(Game& game, Rect body)
  {
    if (m_drafting)
    {
      terms(body);
      return;
    }
    if (m_pilots.empty())
    {
      hint(body, "Trading needs a second pilot saved on this computer.");
      return;
    }
    Rect row = take_top(body, px(buttonHeight), px(gap));
    const bool listed = drop_down(take_left(row, std::min(px(260), row.w * .5f), px(gap)), name_of(m_partner));
    if (ui::button(take_left(row, px(120)), "New offer", !m_partner.empty()))
      compose(game, m_partner, name_of(m_partner));
    else if (listed)
      choose_pilot(body, m_partner, false);
    else if (m_trades.empty())
      hint(body, "No offers yet.");
    else
      trade_list(game, body);
  }

  void Social::trade_list(Game& game, const Rect& body)
  {
    float content = 0;
    for (const auto& t : m_trades)
      content += card_height(t) + px(gap);
    Viewport view(body, content, m_trade_scroll, m_scale);
    for (const auto& t : m_trades)
    {
      const Rect row = view.row(card_height(t), px(gap));
      if (view.visible(row))
        trade_card(game, row, t);
    }
  }

  float Social::card_height(const Trade& t) const
  {
    return px(2 * cardPadding + cardTitle) + goods_height(std::max(t.give.size(), t.get.size())) + (t.stale.empty() ? 0 : px(lineHeight)) +
           (t.open() ? px(gap + buttonHeight) : 0);
  }

  void Social::trade_card(Game& game, Rect body, const Trade& t)
  {
    const bool waiting = t.open(), done = t.state == "done";
    const Color color = m_new_trades.contains(t.id) ? ui::aqua : waiting ? ui::gold : ui::muted;
    ui::fill(body, card, px(6));
    ui::outline(body, waiting ? ui::gold : cardLine, px(1), px(6));
    body = inset(body, px(cardPadding));

    Rect heading = take_top(body, px(cardTitle));
    const std::string title = (t.incoming ? "From " : "To ") + t.name;
    const std::string state = !waiting     ? outcome(t.state)
                              : t.incoming ? "signed by " + t.name + ", waiting for you"
                                           : "signed by you, waiting for " + t.name;
    ui::text(take_right(heading, ui::measure(state, px(smallSize)), px(gap)), state, color, px(smallSize));
    ui::text(heading, title, color, px(bodySize), ui::left, true);

    Rect lists = take_top(body, goods_height(std::max(t.give.size(), t.get.size())));
    goods(take_left(lists, (lists.w - px(gap)) / 2, px(gap)), waiting ? "You give" : done ? "You gave" : "You would have given", t.give);
    goods(lists, waiting ? "You receive" : done ? "You received" : "You would have received", t.get);
    if (!t.stale.empty())
      ui::text(take_top(body, px(lineHeight)), t.stale, ui::red, px(smallSize));
    if (waiting)
      answers(game, take_bottom(body, px(buttonHeight)), t);
  }

  void Social::answers(Game& game, Rect row, const Trade& t)
  {
    if (t.incoming)
    {
      if (ui::button(take_left(row, px(150), px(gap)), "Sign and trade", t.stale.empty()))
        m_request = "social|accept|" + t.id;
      if (ui::button(take_left(row, px(100), px(gap)), "Decline"))
        m_request = "social|decline|" + t.id;
    }
    else if (ui::button(take_left(row, px(110), px(gap)), "Withdraw"))
      m_request = "social|withdraw|" + t.id;
    if (ui::button(take_left(row, px(140)), "Change terms", is_saved(t.key)))
      compose(game, t.key, t.name, &t);
  }

  // The original help board: a wooden title, parchment and a steel plate for the button.
  bool Social::frame(const Rect& window) const
  {
    if (ui::sprite("help", window))
      ui::text(part(window, .35f, .015f, .24f, .1f), "Community", ui::white, px(24), ui::center, true);
    else
    {
      ui::panel(window, "Community");
      ui::fill(part(window, .058f, .113f, .882f, .741f), parchment, px(7));
    }

    const float side = px(34);
    const Rect cross{window.x + (window.w - side) * .967f, window.y + (window.h - side) * .037f, side, side};
    const int tile = !ui::hover(cross) ? 0 : ui::input().down ? 2 : 1;
    if (!ui::sprite("exit", cross, tile))
      ui::text(cross, "X", ui::white, px(20), ui::center, true);
    const bool closed = ui::button(part(window, .41f, .865f, .175f, .08f), "Close");
    return !closed && !ui::clicked(cross);
  }

  void Social::tabs(Rect& body, const std::string& pilot)
  {
    struct Tab
    {
      Page page;
      const char* icon;
      std::string label;
      float width;
    };

    const auto waiting = std::ranges::count_if(m_trades, [](const Trade& t) { return t.incoming && t.open(); });
    const Tab all[] = {
      {Page::Chat, "console_chat", "Chat", 74},
      {Page::Friends, "console_fl", "Friends", 88},
      {Page::Trades, "trade", waiting ? "Trades (" + std::to_string(waiting) + ")" : "Trades", 108}
    };
    Rect row = take_top(body, px(buttonHeight), px(gap));
    for (const auto& tab : all)
    {
      ui::sprite(tab.icon, take_left(row, px(buttonHeight), px(3)));
      if (ui::button(take_left(row, px(tab.width), px(gap)), tab.label, true, m_page == tab.page))
        show(tab.page);
    }
    const std::string full = pilot + "  /  pilots on this computer";
    const bool fits = ui::measure(full, px(bodySize), true) <= row.w;
    ui::text(row, fits ? full : pilot, bark, px(bodySize), ui::right, true);
  }

  void Social::alerts(Rect& body, const Frame& f)
  {
    for (const auto* message : {&m_notice, &m_error})
    {
      if (message->empty())
        continue;
      const float margin = px(8);
      const auto rows = static_cast<float>(wrap(*message, body.w - 2 * margin, px(bodySize)).size());
      Rect plate = take_top(body, rows * px(lineHeight) + margin, px(gap));
      ui::fill(plate, alert, px(5));
      plate = {plate.x + margin, plate.y + margin / 2, plate.w - 2 * margin, plate.h - margin};
      paragraph(plate, *message, ui::white);
    }
    if (m_error.empty() || f.mode != "world")
      return;
    Rect row = take_top(body, px(buttonHeight));
    if (ui::button(take_left(row, px(230)), "Start a new social log"))
      m_request = "social|reset";
  }

  void Social::tooltip() const
  {
    if (m_tip.empty())
      return;
    const auto& in = ui::input();
    const float margin = px(8), width = std::min(px(320), in.width - 2 * margin);
    const auto words = wrap(m_tip, width - 2 * margin, px(bodySize));
    const float height = static_cast<float>(words.size()) * px(lineHeight) + 2 * margin;
    const Rect box{
      std::clamp(in.x + px(14), 0.f, std::max(0.f, in.width - width)), std::clamp(in.y + px(18), 0.f, std::max(0.f, in.height - height)),
      width, height
    };
    ui::fill(box, ui::ink, px(5));
    ui::outline(box, ui::gold, px(1), px(5));
    Rect rest = inset(box, margin);
    paragraph(rest, m_tip, ui::white);
  }

  bool Social::draw(Game& game, const Frame& f)
  {
    if (!m_loaded)
      open(game);
    const float width = ui::input().width, height = ui::input().height;
    m_scale = std::clamp(std::min(width / 1280, height / 720) * 1.1f, .8f, 3.f);
    const float w = std::min(px(880), width - 16), h = std::min(px(600), height - 16);
    const Rect window{(width - w) / 2, (height - h) / 2, w, h};
    m_tip.clear();

    const bool keep = frame(window);
    Rect body = part(window, .075f, .145f, .85f, .69f);
    if (m_error.empty())
      tabs(body, f.name);
    alerts(body, f);
    if (m_error.empty())
    {
      switch (m_page)
      {
        case Page::Chat:
          chat(body);
          break;
        case Page::Friends:
          friends(game, body);
          break;
        case Page::Trades:
          offers(game, body);
          break;
      }
    }
    tooltip();
    submit(game);
    return keep;
  }
}
