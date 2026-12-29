#pragma once
#include "runtime.hpp"
#include <string>
#include <vector>

namespace sky {
class Game;

// Inventory (the default) and clothing shop panels. The bridge owns gold,
// items and saving; this only shows its last answer and sends one request
// per confirmed click.
class Wardrobe {
public:
    void openShop(int vendor); // -1 nearest, 0 Endo, 1 Arix
    bool draw(Game& game, const Frame& f); // false once dismissed
    void reset();
private:
    struct Item {
        int slot = 0, prototype = 0, cost = 0, sale = 0, style = 0;
        uint32_t bright = 0, dark = 0, metal = 0; // ImU32, metal 0 when there is no trim
        std::string title, text, trim;
    };
    enum class Pick { None, Worn, Bag, Stock };
    static Item parse(const std::vector<std::string>& row);
    void refresh(Game& game);
    void send(Game& game, const std::string& request, const std::string& done, Pick next);
    const Item* chosen() const;
    void grid(Game& game, Pick side);
    void outfit();
    void details(Game& game);

    bool shop = false, stale = true, failed = false, dressed = false;
    int wanted = -1, vendor = 0, capacity = 0, slot = 0;
    long long gold = 0;
    std::string pilot, keeper, blocked, notice;
    std::vector<Item> bag, stock;
    Item worn, base;
    Pick pick = Pick::None;
};
}
