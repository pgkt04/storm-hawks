#include "outfit_logic.hpp"
#include "shop_random.hpp"
#include <algorithm>
#include <array>
#include <charconv>
#include <iterator>
#include <limits>
#include <span>
#include <stdexcept>

namespace sky
{
  namespace
  {
    constexpr double reach = 10;      // PlayerAvatar.enterWorld: target.maxDistance
    constexpr size_t shelf_size = 15; // layers/shop.py has a 3 x 5 grid
    constexpr int prototypes = 100;
    constexpr int64_t purse = std::numeric_limits<int32_t>::max();

    // Stock is drawn from the entity id. The menu viewer, the pilot and the console
    // take the first three ids of a session, then the shopkeepers follow in spawn order.
    constexpr int first_keeper = (1 << 30) + 3;

    // A user-facing reason to leave everything as it was.
    struct Refused : std::runtime_error
    {
      using std::runtime_error::runtime_error;
    };

    struct Keeper
    {
      int id, kind; // kind: 0 Endo, 1 Arix
      double distance2;

      const char* name() const
      {
        return kind ? "Arix" : "Endo";
      }
      bool in_reach() const
      {
        return distance2 <= reach * reach;
      }
    };

    int whole(std::string_view text)
    {
      int value = 0;
      const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);
      if (error != std::errc{} || end != text.data() + text.size())
        throw std::invalid_argument("Malformed wardrobe request");
      return value;
    }

    const ItemNode& root(const Item& item)
    {
      return *std::ranges::find(item, 1, &ItemNode::socket);
    }

    // Panels draw ASCII only: every other character of a UTF-8 name becomes one '?'.
    std::string printable(std::string_view name)
    {
      std::string result;
      for (const unsigned char c : name)
        if ((c & 0xc0) != 0x80)
          result += c >= ' ' && c <= '~' ? static_cast<char>(c) : '?';
      return result;
    }

    Row tagged(const char* tag, int slot, Row card)
    {
      Row row{tag, std::to_string(slot)};
      std::ranges::move(card, std::back_inserter(row));
      return row;
    }

    std::vector<Keeper> keepers(const Session& session)
    {
      std::vector<Keeper> result;
      if (session.space != "saharr_test_2")
        return result;
      int id = first_keeper;
      for (const auto& actor : town_actors(session.now))
      {
        if (!actor.model.starts_with("vendor"))
          continue;
        const double x = double(actor.position.x) - session.rider.position.x;
        const double y = double(actor.position.y) - session.rider.position.y;
        const double z = double(actor.position.z) - session.rider.position.z;
        result.push_back({id++, actor.model == "vendor_human", x * x + y * y + z * z});
      }
      return result;
    }

    // The nearest shopkeeper of a kind (-1 any) the pilot can deal with.
    std::optional<Keeper> nearest(const Session& session, int kind)
    {
      // User.setVehicle turns targeting off for as long as a pilot is mounted.
      if (session.rider.vehicle != "avatar")
        return {};
      std::optional<Keeper> best;
      for (const auto& keeper : keepers(session))
        if ((kind == -1 || kind == keeper.kind) && keeper.in_reach() && (!best || keeper.distance2 < best->distance2))
          best = keeper;
      return best;
    }

    Keeper dealer(const Session& session, int id)
    {
      const auto all = keepers(session);
      const auto keeper = std::ranges::find(all, id, &Keeper::id);
      if (keeper == all.end())
        throw Refused("That shopkeeper is not here.");
      if (session.rider.vehicle != "avatar")
        throw Refused("Get off your skyride to shop.");
      if (!keeper->in_reach())
        throw Refused(std::string("Move closer to ") + keeper->name() + ".");
      return *keeper;
    }

    int mentions(std::string_view text, std::string_view word)
    {
      int count = 0;
      for (auto at = text.find(word); at != text.npos; at = text.find(word, at + word.size()))
        ++count;
      return count;
    }

    // ShopMode dyes cloth to contrast with the trim: cool against copper and gold, warm against silver.
    ItemNode dyed(int prototype)
    {
      static constexpr std::array stops{0, 26, 51, 77, 102, 128, 154, 179, 205, 230, 255};
      static constexpr std::array complement{2, 8, 3, 7, 7, 8, 9, 3, 5, 6, 7};
      static constexpr std::array cool{6, 7, 8, 9, 2, 3};
      static constexpr std::array warm{0, 1, 4, 5, 10, 2, 3};
      static constexpr std::array any{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

      const auto trim = item_card(prototype, 0, 0).at(3);
      const int balance = mentions(trim, "copper") + mentions(trim, "gold") - mentions(trim, "silver");
      const auto choices = balance > 0 ? std::span<const int>(cool) : balance < 0 ? std::span<const int>(warm) : std::span<const int>(any);
      const auto stop = choices[ShopRandom(prototype).below(choices.size())];
      return {.prototype = prototype, .colour1 = stops[stop], .colour2 = stops[complement[stop]]};
    }

    std::vector<ItemNode> build_stock(const Keeper& keeper)
    {
      // Endo sells civilian and military dress, Arix military dress and flight suits.
      std::vector<int> range;
      for (int prototype = 1; prototype <= prototypes; ++prototype)
        if (const int style = item_style(prototype); style == keeper.kind || style == keeper.kind + 1)
          range.push_back(prototype);

      // random.sample: move each pick to the back, out of reach of later draws.
      ShopRandom random(keeper.id);
      const auto count = std::min(shelf_size, range.size());
      for (size_t i = 0; i < count; ++i)
      {
        const auto left = range.size() - i;
        std::swap(range[random.below(left)], range[left - 1]);
      }
      const auto picks = std::span(range).last(count);
      std::ranges::sort(picks);

      std::vector<ItemNode> shelf;
      shelf.reserve(count);
      for (const int prototype : picks)
        shelf.push_back(dyed(prototype));
      return shelf;
    }

    const std::vector<ItemNode>& shelf(Session& session, const Keeper& keeper)
    {
      auto& goods = session.stock[keeper.id];
      if (goods.empty())
        goods = build_stock(keeper);
      return goods;
    }

    int room(const Pilot& pilot)
    {
      if (const auto slot = outfit::free_slot(pilot.inventory))
        return *slot;
      throw Refused("Your bag is full.");
    }

    void require_bagged(const Pilot& pilot, int slot)
    {
      if (slot < outfit::bag_begin || !pilot.inventory.contains(slot))
        throw Refused("That item is no longer in your bag.");
    }

    void equip(Pilot& pilot, int slot)
    {
      require_bagged(pilot, slot);
      // Whatever was worn takes over the emptied bag slot.
      auto& bagged = pilot.inventory[slot];
      std::swap(pilot.inventory[outfit::shirt], bagged);
      if (bagged.empty())
        pilot.inventory.erase(slot);
    }

    void unequip(Pilot& pilot)
    {
      const auto worn = pilot.inventory.find(outfit::shirt);
      if (worn == pilot.inventory.end())
        throw Refused("You are already wearing your own clothes.");
      pilot.inventory[room(pilot)] = std::move(worn->second);
      pilot.inventory.erase(worn);
    }

    void buy(Session& session, Pilot& pilot, int keeper, int index, int prototype)
    {
      const auto& goods = shelf(session, dealer(session, keeper));
      // Names the item too: a panel may outlive the stock it was drawn from.
      if (index < 0 || size_t(index) >= goods.size() || goods[index].prototype != prototype)
        throw Refused("The shopkeeper no longer has that item.");
      const int cost = item_price(prototype);
      if (pilot.gold < cost)
        throw Refused("That costs " + std::to_string(cost) + " gold and you only have " + std::to_string(pilot.gold) + " gold.");
      pilot.inventory[room(pilot)] = {goods[index]};
      pilot.gold -= cost;
    }

    void sell(const Session& session, Pilot& pilot, int keeper, int slot)
    {
      dealer(session, keeper);
      require_bagged(pilot, slot);
      const int value = item_price(root(pilot.inventory[slot]).prototype) / 2;
      if (pilot.gold + value > purse)
        throw Refused("Your purse cannot hold any more gold.");
      pilot.inventory.erase(slot);
      pilot.gold += value;
    }

    void apply(Session& session, Pilot& pilot, const Parts& parts)
    {
      const std::string_view verb = parts.empty() ? std::string_view{} : parts[0];
      const auto number = [&](size_t i)
      {
        return whole(parts[i]);
      };
      if (verb == "equip" && parts.size() == 2)
        equip(pilot, number(1));
      else if (verb == "unequip" && parts.size() == 1)
        unequip(pilot);
      else if (verb == "buy" && parts.size() == 4)
        buy(session, pilot, number(1), number(2), number(3));
      else if (verb == "sell" && parts.size() == 3)
        sell(session, pilot, number(1), number(2));
      else
        throw std::invalid_argument("Malformed wardrobe request");
    }
  }

  std::string outfit::busy(const Session& session)
  {
    if (session.menu)
      return "Choose a pilot first.";
    if (session.trial.stock >= 0)
      return "Finish the race first.";
    if (session.trial.custom)
      return "Leave the map kit first.";
    if (session.transforming())
      return "Wait for your skyride to finish transforming.";
    return {};
  }

  std::optional<int> outfit::free_slot(const std::map<int, Item>& inventory)
  {
    int slot = bag_begin;
    for (auto it = inventory.lower_bound(slot); it != inventory.end() && it->first == slot; ++it)
      ++slot;
    return slot < bag_end ? std::optional(slot) : std::nullopt;
  }

  Row outfit::describe(const Item& item)
  {
    const auto& node = root(item);
    return item_card(node.prototype, node.colour1, node.colour2);
  }

  Rows Session::outfit_query(const Parts& parts)
  {
    const auto reason = outfit::busy(*this);
    if (menu)
      return {{"busy", reason}};

    const auto& pilot = current();
    Rows rows{{"pilot", printable(pilot.name), std::to_string(pilot.gold), std::to_string(outfit::bag_end - outfit::bag_begin)}};
    // Any card carries the two cloth shades of its dyes.
    const auto cloth = item_card(1, pilot.look.cloth1, pilot.look.cloth2);
    rows.push_back({"base", std::to_string(pilot.look.clothes), cloth.at(7), cloth.at(8)});
    for (const auto& [slot, item] : pilot.inventory)
      rows.push_back(tagged("item", slot, outfit::describe(item)));

    if (!reason.empty())
      rows.push_back({"busy", reason});
    else if (parts.size() == 2 && parts[0] == "shop")
      if (const auto keeper = nearest(*this, whole(parts[1])))
      {
        rows.push_back({"vendor", std::to_string(keeper->id), std::to_string(keeper->kind), keeper->name()});
        int index = 0;
        for (const auto& item : shelf(*this, *keeper))
          rows.push_back(tagged("stock", index++, item_card(item.prototype, item.colour1, item.colour2)));
      }
    return rows;
  }

  std::string Session::outfit_command(const Parts& parts)
  {
    if (auto reason = outfit::busy(*this); !reason.empty())
      return reason;
    auto changed = current();
    try
    {
      apply(*this, changed, parts);
    }
    catch (const Refused& refusal)
    {
      return refusal.what();
    }
    // The pilot in the world only ever keeps what has been committed.
    std::swap(current(), changed);
    try
    {
      save();
    }
    catch (const std::exception&)
    {
      std::swap(current(), changed);
      return "That did not go through. Nothing was changed.";
    }
    return {};
  }
}
