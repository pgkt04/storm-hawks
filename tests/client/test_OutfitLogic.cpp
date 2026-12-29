// Links outfit_logic.cpp, catalogue.cpp and audio.cpp. Synthetic pilots; no profile is opened.
#include "../../client/outfit_logic.hpp"
#include "../../client/shop_random.hpp"
#include <iostream>
#include <stdexcept>

namespace
{
  using namespace sky;

  int saves = 0;
  bool full = false;

  void require(bool ok, const char* message)
  {
    if (!ok)
      throw std::runtime_error(message);
  }

  constexpr bool draws(uint32_t seed, std::array<size_t, 4> expected)
  {
    ShopRandom random(seed);
    for (const auto value : expected)
      if (random.below(1000000) != value)
        return false;
    return true;
  }

  // Printed by CPython: int(random.Random(seed).random() * 1000000)
  static_assert(draws(1, {134364, 847433, 763774, 255069}));
  static_assert(draws(1073741827, {672427, 612140, 219636, 839095}));
}

namespace sky
{
  void Session::save()
  {
    if (full)
      throw std::runtime_error("disk full");
    ++saves;
  }

  std::vector<Actor> town_actors(double)
  {
    return {
      {.model = "console", .position = {-160, 0, 360}},
      {.model = "vendor", .position = {-165, 0, 365}},
      {.model = "vendor", .position = {-178, 0, 294}},
      {.model = "vendor_human", .position = {-179, 0, 301}}
    };
  }
}

namespace
{
  const std::string endo = "1073741827", southern = "1073741828", arix = "1073741829";
  const Item shirt{{.prototype = 14, .colour1 = 9, .colour2 = 200, .condition = 3}};
  const Item socketed{{.prototype = 38}, {.socket = 2, .prototype = 5}};

  struct Town
  {
    Audio audio;
    Session session{audio};

    explicit Town(int64_t gold, std::map<int, Item> inventory = {})
    {
      saves = 0;
      full = false;
      session.menu = false;
      session.pilots.resize(2);
      session.pilots[0].name = "A";
      session.pilots[1].name = "B";
      session.pilots[0].gold = gold;
      session.pilots[0].inventory = std::move(inventory);
    }

    Pilot& pilot()
    {
      return session.current();
    }

    void run(const Parts& parts)
    {
      const auto before = saves;
      const auto reason = session.outfit_command(parts);
      require(reason.empty(), reason.c_str());
      require(saves == before + 1, "a transaction was not exactly one save");
    }

    std::string refuse(const Parts& parts)
    {
      const auto gold = pilot().gold;
      const auto inventory = pilot().inventory;
      const auto before = saves;
      const auto reason = session.outfit_command(parts);
      require(!reason.empty(), "an invalid transaction went through");
      require(pilot().gold == gold && pilot().inventory == inventory && saves == before, "a refusal changed the pilot");
      return reason;
    }

    Rows rows(const char* tag, const Parts& parts)
    {
      Rows result;
      for (auto& row : session.outfit_query(parts))
        if (row.at(0) == tag)
          result.push_back(std::move(row));
      return result;
    }
  };

  void wearing()
  {
    Town town(10, {{0, shirt}, {17, socketed}});
    town.run({"equip", "17"});
    require(town.pilot().inventory == std::map<int, Item>{{0, socketed}, {17, shirt}}, "equip did not swap whole items");
    town.run({"unequip"});
    require(town.pilot().inventory == std::map<int, Item>{{16, socketed}, {17, shirt}}, "unequip did not use the first free slot");
    town.run({"equip", "16"});
    require(town.pilot().inventory == std::map<int, Item>{{0, socketed}, {17, shirt}}, "equip left an empty bag slot behind");
    town.refuse({"equip", "0"});
    town.refuse({"equip", "16"});
  }

  void shelves()
  {
    struct Tag
    {
      int prototype, colour1, colour2;
    };
    // The recovered ShopMode's draw for the first and the last shopkeeper of a session.
    constexpr std::array<Tag, 15> first{
      {{2, 255, 179},
       {5, 154, 230},
       {25, 102, 179},
       {37, 51, 77},
       {45, 179, 77},
       {60, 179, 77},
       {67, 154, 230},
       {74, 77, 179},
       {75, 205, 128},
       {78, 51, 77},
       {80, 179, 77},
       {88, 205, 128},
       {89, 0, 51},
       {91, 154, 230},
       {99, 205, 128}}
    };
    constexpr std::array<Tag, 15> last{
      {{2, 255, 179},
       {18, 26, 205},
       {23, 77, 179},
       {26, 205, 128},
       {28, 154, 230},
       {35, 230, 154},
       {45, 179, 77},
       {69, 51, 77},
       {70, 255, 179},
       {78, 51, 77},
       {85, 26, 205},
       {86, 51, 77},
       {91, 154, 230},
       {92, 205, 128},
       {97, 26, 205}}
    };
    Town town(0);
    const auto check = [&](const std::string& id, const std::array<Tag, 15>& tags)
    {
      const auto keeper = town.rows("vendor", {"shop", "-1"});
      require(keeper.size() == 1 && keeper[0][1] == id, "wrong shopkeeper in reach");
      require(town.rows("stock", {"shop", "-1"}).size() == tags.size(), "shelf is not full");
      const auto& goods = town.session.stock.at(std::stoi(id));
      for (size_t i = 0; i < tags.size(); ++i)
        require(
          goods[i] == ItemNode{.prototype = tags[i].prototype, .colour1 = tags[i].colour1, .colour2 = tags[i].colour2},
          "stock differs from the recovered shop"
        );
    };
    check(endo, first);
    town.session.rider.position = {-179, 0, 301};
    check(arix, last);
    require(town.rows("vendor", {"shop", "0"}).at(0).at(1) == southern, "named shopkeeper not found");
  }

  void trading()
  {
    Town town(1200);
    town.run({"buy", endo, "0", "2"});
    require(
      town.pilot().gold == 200 && town.pilot().inventory.at(16) == Item{town.session.stock.begin()->second[0]},
      "bought item or charge is wrong"
    );
    require(town.refuse({"buy", endo, "0", "2"}) == "That costs 1000 gold and you only have 200 gold.", "missing price in refusal");
    town.refuse({"buy", endo, "1", "2"});
    town.refuse({"buy", endo, "15", "2"});
    town.run({"sell", endo, "16"});
    require(town.pilot().gold == 700 && town.pilot().inventory.empty(), "sale did not pay half price");
    town.refuse({"sell", endo, "16"});
  }

  void reach()
  {
    Town town(5000, {{0, shirt}, {16, shirt}});
    town.session.rider.position = {-159, 0, 357};
    require(town.rows("vendor", {"shop", "-1"}).size() == 1, "10 m is within reach");
    require(town.rows("vendor", {"shop", "1"}).empty(), "another shopkeeper answered");
    town.session.rider.position.z = 356.9f;
    require(town.rows("vendor", {"shop", "-1"}).empty(), "shop opened out of reach");
    require(town.refuse({"sell", endo, "16"}) == "Move closer to Endo.", "wrong reach refusal");
    town.session.rider.position = {};
    town.refuse({"sell", "7", "16"});
    town.session.rider = {};
    town.refuse({"sell", endo, "0"});
    town.session.rider.vehicle = "bike";
    town.refuse({"sell", endo, "16"});
    require(town.rows("vendor", {"shop", "-1"}).empty(), "mounted pilot can shop");
    town.run({"equip", "16"});
  }

  void limits()
  {
    Town town(5000, {{0, shirt}});
    for (int slot = 16; slot < 256; ++slot)
      town.pilot().inventory[slot] = shirt;
    town.refuse({"buy", endo, "0", "2"});
    town.refuse({"unequip"});
    town.run({"equip", "255"});
    town.pilot().gold = 2147483647;
    town.refuse({"sell", endo, "16"});
    full = true;
    town.pilot().gold = 0;
    town.refuse({"sell", endo, "16"});
    town.refuse({"equip", "16"});
  }

  void occupied()
  {
    Town town(5000, {{16, shirt}});
    town.session.trial.custom = 1;
    town.refuse({"equip", "16"});
    require(town.rows("busy", {}).size() == 1 && town.rows("item", {}).size() == 1, "blocked inventory is not readable");
    town.session.trial = {};
    town.session.trial.stock = 0;
    town.refuse({"equip", "16"});
    town.session.trial = {};
    town.session.rider.transform_until = 1;
    town.refuse({"equip", "16"});
    town.session.rider = {};
    town.session.menu = true;
    town.refuse({"equip", "16"});
    require(town.session.outfit_query({}) == Rows{{"busy", "Choose a pilot first."}}, "the menu showed a pilot's bag");
  }
}

int main()
{
  try
  {
    wearing();
    shelves();
    trading();
    reach();
    limits();
    occupied();
    return 0;
  }
  catch (const std::exception& e)
  {
    std::cerr << "OutfitLogic: " << e.what() << '\n';
    return 1;
  }
}
