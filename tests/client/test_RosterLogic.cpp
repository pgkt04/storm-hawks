#include "../../client/session.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace
{
  using namespace sky;

  std::map<std::string, std::string, std::less<>> disk;
  bool full = false;

  void require(bool ok, const char* message)
  {
    if (!ok)
      throw std::runtime_error(message);
  }
}

// Private in-memory saves; no profile on this computer is opened.
namespace sky
{
  std::string Session::read(std::string_view file) const
  {
    const auto found = disk.find(file);
    return found == disk.end() ? std::string{} : found->second;
  }

  void Session::write(std::string_view file, const std::string& text)
  {
    if (full)
      throw std::runtime_error("disk full");
    disk[std::string(file)] = text;
  }

  void Session::save()
  {
    write("player.dat", encode_pilots(pilots));
  }

  int item_style(int prototype)
  {
    return prototype == 14 ? 2 : prototype - 1;
  }
}

namespace
{
  const ItemNode shirt{.prototype = 14, .colour1 = 9, .colour2 = 200, .condition = 3};

  Pilot pilot(std::string name, bool wearing = false)
  {
    Pilot p;
    p.name = std::move(name);
    p.look = {.gender = 1, .hair = 1, .clothes = 0, .skin = 40, .eyes = 128, .hair1 = 128, .hair2 = 128, .cloth1 = 128, .cloth2 = 128};
    p.job = 2;
    p.gold = 410;
    p.inventory[16] = {shirt};
    if (wearing)
      p.inventory[0] = {shirt};
    return p;
  }

  struct Menu
  {
    Audio audio;
    Session session{audio};

    explicit Menu(std::vector<Pilot> pilots)
    {
      full = false;
      disk = {{"player.dat", encode_pilots(pilots)}};
      session.pilots = saved();
    }

    static std::vector<Pilot> saved()
    {
      return parse_pilots(disk.at("player.dat"));
    }

    void run(const Parts& parts)
    {
      const auto error = session.pilot_command(parts);
      require(error.empty(), error.c_str());
    }

    void refuse(const Parts& parts, const char* message)
    {
      const auto before = disk;
      require(!session.pilot_command(parts).empty() && disk == before, message);
    }
  };

  void creation()
  {
    Menu menu({pilot("O'Brien", true)});
    const auto before = disk;
    menu.run({"new"});
    menu.run({"set", "gender", "0", "clothes", "2", "clothesColour1", "17"});
    require(disk == before && menu.session.appearance().clothes == 2, "draft was saved or not shown");
    for (const char* name : {"", "   ", "o'bRIEN", "xxxxxxxxxxxxxxxx", "tab\there", "a\"b"})
      menu.refuse({"save", name}, "bad pilot name accepted");
    menu.refuse({"set", "hair", "1", "species", "1"}, "unreleased species accepted");
    require(menu.session.appearance().hair == 0, "refused change was partly applied");
    menu.run({"save", " Piper "});
    const auto saved = Menu::saved();
    const auto& made = saved.at(1);
    require(made.name == "Piper" && made.look.gender == 0 && made.gold == 0, "new pilot saved incorrectly");
    const Item outfit{{.prototype = 3, .colour1 = 17, .colour2 = 128}};
    require(made.inventory == std::map<int, Item>{{0, outfit}}, "new pilot is not wearing the chosen outfit");
    require(saved[0].inventory == menu.session.pilots[0].inventory && saved[0].gold == 410, "creation changed another pilot");
    require(menu.session.current().name == "Piper" && !menu.session.draft, "new pilot was not selected");
  }

  void customizing()
  {
    Menu menu({pilot("One"), pilot("Two", true)});
    menu.run({"select", "1"});
    menu.run({"edit"});
    menu.run({"set", "eyeColour", "3"});
    menu.refuse({"set", "clothesColour1", "5"}, "worn outfit was edited");
    menu.refuse({"set", "class", "1"}, "saved class was edited");
    const Row row = menu.session.pilot_query({}).at(1);
    require(row == Row{"draft", "Two", "0", "14", "2", "0", "1", "1", "2", "3", "40", "128", "128", "9", "200"}, "draft row changed");
    menu.run({"save"});
    const auto changed = Menu::saved().at(1);
    require(changed.look.eyes == 3 && changed.look.clothes == 0 && changed.look.cloth1 == 128, "worn item replaced the base outfit");
    require(changed.inventory.at(0) == Item{shirt} && Menu::saved()[0].look.eyes == 128, "customizing changed gear or another pilot");

    menu.run({"edit"});
    menu.run({"set", "skinColour", "200"});
    menu.run({"turn", "90"});
    require(menu.session.pilot_query({}).at(0) == Row{"status", "edit", "1", "5", "90"}, "status changed");
    require(std::abs(menu.session.preview_yaw - 1.5707964f) < .0001f, "turntable is not in radians");
    menu.run({"cancel"});
    require(menu.session.appearance().skin == 40 && menu.session.preview_yaw == 0, "cancelled draft persisted");
  }

  void archive()
  {
    Menu menu({pilot("Ash", true), pilot("Sky")});
    menu.refuse({"archive", "Sky"}, "unconfirmed pilot archived");
    menu.run({"archive", "Ash"});
    require(menu.session.pilot_query({"archived"}) == Rows{{"Ash"}} && Menu::saved().size() == 1, "archived pilot is missing");
    menu.refuse({"archive", "Sky"}, "last pilot archived");
    menu.run({"new"});
    menu.refuse({"save", "ASH"}, "archived name reused");
    menu.run({"cancel"});
    menu.run({"restore", "Ash"});
    require(
      menu.session.pilot_query({"archived"}).empty() && menu.session.current().name == "Ash" &&
        Menu::saved().at(1).inventory == pilot("Ash", true).inventory,
      "restored pilot lost its gear or selection"
    );
    // The older backup is still on disk; archiving again must replace it.
    menu.session.current().gold = 7;
    menu.run({"archive", "Ash"});
    const auto stored = parse_pilots(disk.at("hangar.dat"));
    require(stored.size() == 1 && stored[0].gold == 7, "stale backup survived a second removal");
  }

  void failures()
  {
    Menu menu({pilot("Rider"), pilot("Wing")});
    full = true;
    menu.refuse({"archive", "Rider"}, "failed archive reported success");
    menu.run({"new"});
    menu.run({"set", "hair", "2"});
    menu.refuse({"save", "Nova"}, "failed save reported success");
    require(menu.session.pilots.size() == 2 && menu.session.appearance().hair == 2, "failed save lost the draft or changed the roster");
    full = false;
    menu.run({"save", "Nova"});

    disk["hangar.dat"] = "{'name': ";
    require(menu.session.pilot_query({"archived"}).empty(), "damaged archive was listed");
    menu.refuse({"archive", "Nova"}, "damaged archive was overwritten");

    menu.session.menu = false;
    require(menu.session.pilot_query({}).empty(), "roster was listed in the world");
    menu.refuse({"new"}, "pilot created in the world");
  }

  void large_roster()
  {
    std::vector<Pilot> pilots;
    for (int i = 0; i < 7; ++i)
      pilots.push_back(pilot("P" + std::to_string(i)));
    Menu menu(pilots);
    require(menu.session.pilot_query({}).size() == 8, "old oversized roster was cut");
    menu.refuse({"new"}, "full roster extended");
    menu.refuse({"select", "7"}, "missing pilot selected");
  }
}

int main()
{
  try
  {
    creation();
    customizing();
    archive();
    failures();
    large_roster();
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
