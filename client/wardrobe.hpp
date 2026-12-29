#pragma once
#include "runtime.hpp"
#include <cstdint>
#include <string>
#include <vector>

namespace sky
{
  class Game;

  class Wardrobe
  {
  public:
    void openShop(int vendor);             // -1 nearest, 0 Endo, 1 Arix
    bool draw(Game& game, const Frame& f); // false once dismissed
    void reset();
    static void aim(Frame& f); // shows the pilot through the window of the inventory board

  private:
    struct Item
    {
      int slot = 0, prototype = 0, cost = 0, sale = 0, style = 0;
      uint32_t bright = 0, dark = 0, metal = 0; // ui::Color, metal 0 when there is no trim
      std::string title, text, trim;
    };
    enum class Pick
    {
      None,
      Worn,
      Bag,
      Stock
    };
    struct Board;

    static Item parse(const std::vector<std::string>& row);
    static void garment(float x, float y, float size, const Item& item);
    static void describe(const Item& item, const Board& b);
    static void tooltip(const Item& item);
    void refresh(Game& game);
    void send(Game& game, const std::string& request, const std::string& done, Pick next);
    void wear(Game& game, const Item& item);
    void choose(Game& game, Pick side, const Item& item);
    const Item* chosen() const;

    bool dressing(Game& game);
    bool trading(Game& game);
    bool closed() const;
    bool satchel(Game& game, const Board& b);
    void turn_page(const Board& b);
    void outfit(const Board& b);
    void wearing(Game& game, const Board& b);
    void shelves(Game& game, const Board& b);
    void counter(Game& game, const Board& b);
    void deal(Game& game, const Board& b, const Item& item);
    void cell(Game& game, const Board& b, Pick side, const Item& item, float x, float y);
    void status(const Board& b, float x, float y, float width, float height, const std::string& otherwise) const;

    bool m_shop = false, m_stale = true, m_failed = false, m_dressed = false;
    int m_wanted = -1, m_vendor = 0, m_capacity = 0, m_slot = 0, m_page = 0;
    float m_since_click = 1;
    long long m_gold = 0;
    std::string m_pilot, m_keeper, m_blocked, m_notice;
    std::vector<Item> m_bag, m_stock;
    Item m_worn, m_base;
    Pick m_pick = Pick::None;
    const Item* m_hovered = nullptr; // this frame only
  };
}
