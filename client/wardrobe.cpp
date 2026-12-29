#include "wardrobe.hpp"
#include "artwork.hpp"
#include "canvas.hpp"
#include "game.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iterator>
#include <string_view>

namespace sky
{
  namespace
  {
    constexpr int pageSize = 12; // the grid painted on the inventory board
    constexpr float doubleClick = .4f, leading = 1.25f, smallest = 8;
    constexpr ui::Color bronze = 0xffe6dccd, outline = 0xff2e1509, sepia = 0xff2f1d10, shadow = 0xb00a1822, ghost = 0x80ffffff;
    // CharCreation's names for the three clothes settings.
    constexpr const char* styles[] = {"Civilian", "Armour", "Flightsuit"};

    ui::Color shade(const std::string& hex)
    {
      return hex.empty() ? 0 : 0xff000000 | static_cast<ui::Color>(std::strtoul(hex.c_str(), nullptr, 16));
    }

    int whole(const std::string& text)
    {
      return std::atoi(text.c_str());
    }

    // One line, shrunk to the width of its place.
    void label(const ui::Rect& at, std::string_view words, ui::Color color, float size, ui::Align align = ui::center)
    {
      const float width = ui::measure(words, size, true);
      ui::text(at, words, color, width > at.w ? size * at.w / width : size, align, true);
    }

    // Outlined like the Bronic font on the original boards and buttons.
    void carved(const ui::Rect& at, std::string_view words, float size)
    {
      for (const auto [dx, dy] : {ui::Point{-1, -1}, {1, -1}, {-1, 1}, {1, 1}})
        label({at.x + dx, at.y + dy, at.w, at.h}, words, outline, size);
      label(at, words, bronze, size);
    }

    std::vector<std::string_view> wrap(std::string_view words, float width, float size)
    {
      std::vector<std::string_view> lines;
      while (!words.empty())
      {
        size_t end = 0;
        while (end < words.size())
        {
          const size_t next = std::min(words.find(' ', end + 1), words.size());
          if (end && ui::measure(words.substr(0, next), size) > width)
            break;
          end = next;
        }
        lines.push_back(words.substr(0, end));
        words.remove_prefix(std::min(end + 1, words.size()));
      }
      return lines;
    }

    float stacked(const std::vector<std::string_view>& lines, float size)
    {
      return static_cast<float>(lines.size()) * size * leading;
    }

    void write(ui::Rect at, const std::vector<std::string_view>& lines, ui::Color color, float size)
    {
      at.h = size * leading;
      for (const auto line : lines)
      {
        ui::text(at, line, color, size);
        at.y += at.h;
      }
    }

    // Several lines, shrunk to the height of their place.
    void paragraph(const ui::Rect& at, std::string_view words, ui::Color color, float size)
    {
      auto lines = wrap(words, at.w, size);
      while (size > smallest && stacked(lines, size) > at.h)
        lines = wrap(words, at.w, --size);
      write(at, lines, color, size);
    }

    void frame(const ui::Rect& at, bool selected)
    {
      ui::fill(at, selected ? 0x48ffcc55 : 0x3052efdd, 5);
      ui::outline(at, selected ? ui::gold : ui::aqua, selected ? 2.5f : 1.5f, 5);
    }

    // Original three-state art: normal, highlighted, pressed.
    bool knob(const char* art, const ui::Rect& at, bool enabled = true)
    {
      const bool over = enabled && ui::hover(at);
      ui::sprite(art, at, !over ? 0 : ui::input().down ? 2 : 1, enabled ? ui::white : ghost);
      return enabled && ui::clicked(at);
    }

    // A brass plate, with the caption clear of its screw.
    bool brass(const char* art, float screw, const ui::Rect& at, const std::string& words, bool enabled = true)
    {
      const bool used = knob(art, at, enabled);
      carved({at.x + at.w * screw, at.y, at.w * (.94f - screw), at.h}, words, at.h * .5f);
      if (!enabled)
        ui::fill({at.x + at.h * .1f, at.y + at.h * .1f, at.w - at.h * .2f, at.h * .8f}, 0x90606b72, at.h * .4f);
      return used;
    }

    // The main action of a board, also on Enter.
    bool confirm(const ui::Rect& at, const std::string& words, bool enabled = true)
    {
      return brass("thick_long", .156f, at, words, enabled) || (enabled && ui::input().key[VK_RETURN]);
    }

    // resizable_tooltip is a nine-patch.
    void plate(const ui::Rect& at, float corner)
    {
      const float xs[] = {at.x, at.x + corner, at.x + at.w - corner, at.x + at.w};
      const float ys[] = {at.y, at.y + corner, at.y + at.h - corner, at.y + at.h};
      for (int i = 0; i < 9; ++i)
      {
        const int x = i % 3, y = i / 3;
        ui::sprite("resizable_tooltip", {xs[x], ys[y], xs[x + 1] - xs[x], ys[y + 1] - ys[y]}, i);
      }
    }
  }

  // Places a piece of the original art, measured in its own pixels, on the window.
  struct Wardrobe::Board
  {
    float x = 0, y = 0, scale = 1;

    ui::Rect at(float left, float top, float width, float height) const
    {
      return {x + left * scale, y + top * scale, width * scale, height * scale};
    }

    float size(float text) const
    {
      return std::max(11.f, text * scale);
    }

    // Native size on a 1280 x 720 window. Shrinks to fit smaller ones, grows with larger ones.
    static float fit(float width, float height)
    {
      const auto& window = ui::input();
      const float room = std::min(window.width / width, window.height / height);
      return room < 1 ? room : std::clamp(std::min(window.width / 1280, window.height / 720), 1.f, room);
    }

    static Board centered(float width, float height)
    {
      const auto& window = ui::input();
      const float scale = fit(width + 20, height + 16);
      return {(window.width - width * scale) / 2, (window.height - height * scale) / 2, scale};
    }

    // inventory_bg, 800 x 602.
    static Board inventory()
    {
      return centered(800, 602);
    }
  };

  void Wardrobe::reset()
  {
    *this = Wardrobe{};
  }

  void Wardrobe::openShop(int who)
  {
    reset();
    m_shop = true;
    m_wanted = who;
  }

  void Wardrobe::aim(Frame& f)
  {
    // Keep in step with Renderer::State::camera.
    constexpr float distance = 3.8f, window_center = 584;
    const auto& window = ui::input();
    const float aspect = window.width / window.height;
    const float half_width = distance * aspect * std::min(1.f, .55f * std::max(1.f, 1.2f / aspect));
    const float shift = half_width * (1 - 2 * Board::inventory().at(window_center, 0, 0, 0).x / window.width);
    const float x = std::sin(f.heading), z = std::cos(f.heading);
    f.focus = {f.player.x - shift * z, f.player.y + .95f, f.player.z + shift * x};
    f.camera = {f.focus.x + distance * x, f.player.y + 1.2f, f.focus.z + distance * z};
    std::erase_if(f.actors, [](const Actor& actor) { return !actor.pilot; });
  }

  Wardrobe::Item Wardrobe::parse(const std::vector<std::string>& row)
  {
    Item item;
    item.slot = whole(row.at(1));
    item.prototype = whole(row.at(2));
    item.title = row.at(3);
    item.text = row.at(4);
    item.trim = row.at(5);
    item.cost = whole(row.at(6));
    item.sale = whole(row.at(7));
    item.style = whole(row.at(8));
    item.bright = shade(row.at(9));
    item.dark = shade(row.at(10));
    item.metal = shade(row.at(11));
    return item;
  }

  void Wardrobe::refresh(Game& game)
  {
    const auto rows = game.query(m_shop ? "wardrobe|shop|" + std::to_string(m_wanted) : std::string("wardrobe"));
    m_bag.clear();
    m_stock.clear();
    m_keeper.clear();
    m_blocked.clear();
    m_dressed = false;
    for (const auto& row : rows)
    {
      const auto& tag = row.at(0);
      if (tag == "pilot")
      {
        m_pilot = row.at(1);
        m_gold = std::strtoll(row.at(2).c_str(), nullptr, 10);
        m_capacity = whole(row.at(3));
      }
      else if (tag == "base")
      {
        m_base.style = whole(row.at(1));
        m_base.bright = shade(row.at(2));
        m_base.dark = shade(row.at(3));
      }
      else if (tag == "item")
      {
        auto item = parse(row);
        if (item.slot >= 16)
          m_bag.push_back(std::move(item));
        else if (!item.slot)
        {
          m_worn = std::move(item);
          m_dressed = true;
        }
      }
      else if (tag == "stock")
        m_stock.push_back(parse(row));
      else if (tag == "vendor")
      {
        m_vendor = whole(row.at(1));
        m_keeper = row.at(3);
      }
      else if (tag == "busy")
        m_blocked = row.at(1);
    }
    m_stale = false;
  }

  // Only marks the lists stale, so items outlive the control that sent the request.
  void Wardrobe::send(Game& game, const std::string& request, const std::string& done, Pick next)
  {
    const auto error = game.command("wardrobe|" + request);
    m_failed = !error.empty();
    m_notice = m_failed ? error : done;
    if (!m_failed)
      m_pick = next;
    m_stale = true;
  }

  void Wardrobe::wear(Game& game, const Item& item)
  {
    send(game, "equip|" + std::to_string(item.slot), "Now wearing " + item.title + ".", m_shop ? Pick::None : Pick::Worn);
  }

  void Wardrobe::choose(Game& game, Pick side, const Item& item)
  {
    const bool again = m_pick == side && m_slot == item.slot && m_since_click < doubleClick;
    m_pick = side;
    m_slot = item.slot;
    m_since_click = 0;
    m_notice.clear();
    if (again && !m_shop && side == Pick::Bag && m_blocked.empty())
      wear(game, item);
  }

  const Wardrobe::Item* Wardrobe::chosen() const
  {
    if (m_pick == Pick::None)
      return nullptr;
    if (m_pick == Pick::Worn)
      return m_dressed ? &m_worn : nullptr;
    const auto& items = m_pick == Pick::Bag ? m_bag : m_stock;
    const auto it = std::find_if(items.begin(), items.end(), [&](const Item& item) { return item.slot == m_slot; });
    return it == items.end() ? nullptr : &*it;
  }

  void Wardrobe::garment(float x, float y, float size, const Item& item)
  {
    Artwork::garment(x, y, size, item.style, item.bright, item.dark);
    if (!item.metal)
      return;
    const ui::Point stud{x + size * .9f, y + size * .16f};
    ui::circle(stud, size * .08f + 1.5f, shadow);
    ui::circle(stud, size * .08f, item.metal);
  }

  void Wardrobe::cell(Game& game, const Board& b, Pick side, const Item& item, float x, float y)
  {
    const auto at = b.at(x, y, 86, 83);
    const bool selected = m_pick == side && m_slot == item.slot, over = ui::hover(at);
    if (selected || over)
      frame(at, selected);
    if (over)
      m_hovered = &item;
    const auto art = b.at(x + 12, y - 1, 62, 62);
    garment(art.x, art.y, art.w, item);

    const bool sold = side == Pick::Stock;
    const auto words = !m_shop ? "No. " + std::to_string(item.prototype) : std::to_string(sold ? item.cost : item.sale);
    label(b.at(x + 3, y + 60, 80, 21), words, !sold ? sepia : item.cost > m_gold ? ui::red : ui::gold, b.size(16));
    if (ui::clicked(at))
      choose(game, side, item);
  }

  void Wardrobe::turn_page(const Board& b)
  {
    const auto& in = ui::input();
    const int last = std::max(0, (static_cast<int>(m_bag.size()) - 1) / pageSize);
    if (in.wheel && ui::hover(b.at(45, 95, 335, 470)))
      m_page += in.wheel < 0 ? 1 : -1;
    m_page += in.key[VK_NEXT] - in.key[VK_PRIOR];
    m_page = std::clamp(m_page, 0, last);
    if (!last)
      return;
    const int turn = knob("right", b.at(312, 518, 32, 36), m_page < last) - knob("left", b.at(232, 518, 32, 36), m_page > 0);
    m_page += turn;
    label(b.at(265, 524, 46, 24), std::to_string(m_page + 1) + " / " + std::to_string(last + 1), sepia, b.size(16));
  }

  // The left half of the inventory board. False once its exit is used.
  bool Wardrobe::satchel(Game& game, const Board& b)
  {
    ui::sprite("inventory_bg", b.at(0, 0, 800, 602));
    label(b.at(76, 104, 200, 22), "Bag " + std::to_string(m_bag.size()) + " / " + std::to_string(m_capacity), sepia, b.size(17), ui::left);
    ui::sprite("amount", b.at(89, 490, 136, 60));
    label(b.at(134, 503, 85, 31), std::to_string(m_gold), sepia, b.size(24), ui::right);
    turn_page(b);

    const int first = m_page * pageSize, count = std::min(pageSize, static_cast<int>(m_bag.size()) - first);
    for (int i = 0; i < count; ++i)
      cell(
        game, b, Pick::Bag, m_bag[static_cast<size_t>(first + i)], 76 + static_cast<float>(i % 3) * 91.7f,
        135 + static_cast<float>(i / 3) * 88.75f
      );
    if (m_bag.empty())
      paragraph(
        b.at(86, 145, 245, 160),
        m_shop ? "Your bag is empty. Only items in your bag can be sold." : "Your bag is empty. Endo and Arix sell clothing in Tent City.",
        sepia, b.size(18)
      );
    return !knob("exit", b.at(25, 27, 32, 32));
  }

  // The right half of the inventory board, around the window on the pilot.
  void Wardrobe::outfit(const Board& b)
  {
    const auto look = m_dressed ? m_worn.title : std::string("Own clothes (") + styles[std::clamp(m_base.style, 0, 2)] + ")";
    carved(b.at(428, 28, 310, 30), m_pilot, b.size(24));
    label(b.at(428, 62, 310, 24), look, ui::white, b.size(17));

    // inventory.py's placeholders for everything the game never let a pilot wear.
    constexpr int unused[] = {8, 0, 4, 24, 28, 26};
    for (int i = 0; i < 6; ++i)
    {
      const bool left_side = i < 3;
      const float row = static_cast<float>(left_side ? i + 1 : i - 3);
      ui::sprite("object", b.at(left_side ? 398.f : 683.f, 122 + row * 90, 90, 77), unused[i], ghost);
    }

    const auto at = b.at(394, 119, 96, 82);
    const bool over = m_dressed && ui::hover(at);
    if (over || (m_dressed && m_pick == Pick::Worn))
      frame(at, m_pick == Pick::Worn);
    if (over)
      m_hovered = &m_worn;
    const auto art = b.at(402, 119, 80, 80);
    garment(art.x, art.y, art.w, m_dressed ? m_worn : m_base);
    if (m_dressed && ui::clicked(at))
    {
      m_pick = Pick::Worn;
      m_notice.clear();
    }
  }

  void Wardrobe::status(const Board& b, float x, float y, float width, float height, const std::string& otherwise) const
  {
    const auto& words = !m_blocked.empty() ? m_blocked : !m_notice.empty() ? m_notice : otherwise;
    if (words.empty())
      return;
    // The counter is bare metal; the inventory board has its own dark plate.
    if (m_shop)
      ui::fill(b.at(x - 6, y - 1, width + 12, height + 2), shadow, 5 * b.scale);
    const bool alarm = !m_blocked.empty() || (m_failed && !m_notice.empty());
    const auto color = alarm ? ui::red : m_notice.empty() ? ui::white : ui::aqua;
    paragraph(b.at(x, y, width, height), words, color, b.size(14));
  }

  void Wardrobe::wearing(Game& game, const Board& b)
  {
    const auto* item = chosen();
    ui::fill(b.at(392, 479, 294, item ? 61.f : 90.f), shadow, 5 * b.scale);
    if (!item)
    {
      status(b, 402, 486, 274, 76, "Pick an item to look at it. Double-click to wear it.");
      return;
    }
    label(b.at(402, 481, 274, 22), item->title + "  /  No. " + std::to_string(item->prototype), ui::gold, b.size(17), ui::left);
    status(b, 402, 503, 274, 36, item->text);
    const bool on = m_pick == Pick::Worn;
    if (!confirm(b.at(392, 542, 230, 40), on ? "Take off" : "Wear", m_blocked.empty()))
      return;
    if (on)
      send(game, "unequip", "Back in your own clothes.", Pick::None);
    else
      wear(game, *item);
  }

  void Wardrobe::shelves(Game& game, const Board& b)
  {
    ui::sprite("shop", b.at(0, 0, 408, 597));
    carved(b.at(85, 18, 187, 32), "Clothing Shop", b.size(25));
    label(b.at(132, 66, 140, 28), m_keeper, ui::white, b.size(22));
    for (const auto& item : m_stock)
      cell(game, b, Pick::Stock, item, 60 + static_cast<float>(item.slot % 3) * 91.7f, 113 + static_cast<float>(item.slot / 3) * 90.8f);
    if (m_stock.empty())
      paragraph(b.at(68, 120, 250, 80), "Nothing on the shelves.", ui::white, b.size(18));
  }

  void Wardrobe::describe(const Item& item, const Board& b)
  {
    const auto art = b.at(29, 131, 84, 84);
    garment(art.x, art.y, art.w, item);
    label(b.at(122, 133, 194, 24), item.title, ui::gold, b.size(20), ui::left);
    label(b.at(122, 156, 194, 18), "No. " + std::to_string(item.prototype), ui::muted, b.size(14), ui::left);
    paragraph(b.at(122, 175, 194, 54), item.text, ui::white, b.size(14));
    paragraph(b.at(32, 230, 282, 99), item.trim, ui::muted, b.size(13));
  }

  void Wardrobe::deal(Game& game, const Board& b, const Item& item)
  {
    const auto id = std::to_string(item.slot), at = std::to_string(m_vendor) + "|" + id;
    if (m_pick == Pick::Stock)
    {
      const auto missing = item.cost - m_gold;
      if (confirm(b.at(26, 395, 290, 44), "Buy for " + std::to_string(item.cost) + " gold", missing <= 0))
        send(game, "buy|" + at + "|" + std::to_string(item.prototype), "Bought. It is in your bag.", Pick::Stock);
      if (missing > 0)
        return status(b, 30, 441, 282, 22, "You need " + std::to_string(missing) + " more gold.");
    }
    else
    {
      const auto price = std::to_string(item.sale) + " gold";
      if (confirm(b.at(22, 397, 188, 40), "Sell for " + price))
        send(game, "sell|" + at, "Sold for " + price + ".", Pick::None);
      else if (brass("thick_short", .3f, b.at(212, 397, 108, 40), "Wear"))
        wear(game, item);
    }
    status(b, 30, 441, 282, 22, "");
  }

  // The selected item and its price, between the shelves and the bag.
  void Wardrobe::counter(Game& game, const Board& b)
  {
    const auto* item = chosen();
    ui::sprite("mainmenu", b.at(0, 0, 347, 483));
    carved(b.at(58, 30, 165, 36), !item ? "Welcome" : m_pick == Pick::Stock ? "Buy" : "Sell", b.size(26));
    ui::fill(b.at(22, 126, 300, 206), shadow, 6 * b.scale);
    if (item)
    {
      describe(*item, b);
      deal(game, b, *item);
      return;
    }
    paragraph(
      b.at(34, 138, 276, 180), "Pick something to buy, or an item from your bag to sell. Shopkeepers pay half price.", ui::white, b.size(18)
    );
    status(b, 30, 402, 282, 56, "");
  }

  bool Wardrobe::dressing(Game& game)
  {
    const auto board = Board::inventory();
    const bool keep = satchel(game, board);
    outfit(board);
    wearing(game, board);
    return keep;
  }

  bool Wardrobe::trading(Game& game)
  {
    // As in the original shop, only the bag half of the inventory board is on screen.
    constexpr float shelf_width = 408, card_width = 347, bag_width = 392, margin = 8;
    const auto& window = ui::input();
    const float scale = Board::fit(shelf_width + card_width + bag_width + 2 * margin, 618);
    const auto place = [&](float x, float height)
    {
      return Board{x, (window.height - height * scale) / 2, scale};
    };
    const float left = margin * scale, right = window.width - bag_width * scale;
    const float middle = (left + shelf_width * scale + right - card_width * scale) / 2;
    shelves(game, place(left, 597));
    const bool keep = satchel(game, place(right, 602));
    counter(game, place(middle, 483));
    return keep;
  }

  bool Wardrobe::closed() const
  {
    auto b = Board::centered(347, 602);
    b.y += 60 * b.scale;
    ui::sprite("mainmenu", b.at(0, 0, 347, 483));
    carved(b.at(58, 30, 165, 36), "Clothing Shop", b.size(24));
    ui::fill(b.at(22, 126, 300, 206), shadow, 6 * b.scale);
    paragraph(
      b.at(34, 138, 276, 180),
      m_blocked.empty() ? "No shopkeeper is within reach. Walk up to Endo or Arix in Tent City on foot." : std::string_view(m_blocked),
      ui::white, b.size(18)
    );
    return !confirm(b.at(44, 405, 252, 44), "Close");
  }

  void Wardrobe::tooltip(const Item& item)
  {
    const auto& window = ui::input();
    const float scale = std::max(.8f, std::min(window.width / 1280, window.height / 720));
    const float pad = 12 * scale, width = 280 * scale, heading = 17 * scale, size = 14 * scale;
    const auto text = wrap(item.text, width, size), trim = wrap(item.trim, width, size);
    const float title = heading * 1.5f, body = stacked(text, size), foot = stacked(trim, size);

    const float w = std::round(width + 2 * pad), h = std::round(title + body + foot + 2.5f * pad);
    const float x = std::round(std::clamp(window.x + 18, 0.f, std::max(0.f, window.width - w)));
    const float below = window.y + 22, y = std::round(below + h > window.height ? window.y - h - 8 : below);
    plate({x, std::max(0.f, y), w, h}, pad);

    ui::Rect at{x + pad, std::max(0.f, y) + pad, width, title};
    label(at, item.title, ui::gold, heading, ui::left);
    at.y += title;
    write(at, text, ui::white, size);
    at.y += body + pad / 2;
    write(at, trim, ui::muted, size);
  }

  bool Wardrobe::draw(Game& game, const Frame& f)
  {
    if (f.mode != "world")
      return false;
    if (m_stale)
      refresh(game);
    m_since_click += ui::input().dt;
    m_hovered = nullptr;
    const bool keep = !m_shop ? dressing(game) : m_keeper.empty() ? closed() : trading(game);
    if (m_hovered)
      tooltip(*m_hovered);
    return keep;
  }
}
