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
    menu.run({"set", "class", "5", "species", "1", "gender", "0", "clothes", "2", "clothesColour1", "17"});
    const Appearance preview = menu.session.appearance();
    require(disk == before && preview.species == 1 && preview.clothes == 2 && !preview.item, "draft was saved or not shown");
    menu.refuse({"gear", "1"}, "new pilot previewed another pilot's gear");
    for (const char* name : {"", "   ", "o'bRIEN", "xxxxxxxxxxxxxxxx", "tab\there", "a\"b"})
      menu.refuse({"save", name}, "bad pilot name accepted");
    const Rows draft = menu.session.pilot_query({});
    menu.refuse({"set", "class", "1", "hair", "1", "species", "3"}, "invalid species accepted");
    menu.refuse({"set", "species", "2", "class", "6"}, "invalid class accepted");
    menu.refuse({"set", "species", "-1"}, "negative species accepted");
    menu.refuse({"set", "species", "2", "class"}, "incomplete batch accepted");
    menu.refuse({"set", "class", "1", "item", "1"}, "equipment writable through the creator");
    require(menu.session.pilot_query({}) == draft && menu.session.appearance() == preview, "refused batch partly applied");
    menu.run({"save", " Piper "});
    const auto saved = Menu::saved();
    const auto& made = saved.at(1);
    require(made.name == "Piper" && made.job == 5 && made.look == preview && made.look.gender == 0 && !made.gold, "new pilot saved incorrectly");
    const Item outfit{{.prototype = 3, .colour1 = 17, .colour2 = 128}};
    require(made.inventory == std::map<int, Item>{{0, outfit}}, "new pilot is not wearing the chosen outfit");
    require(saved[0].inventory == menu.session.pilots[0].inventory && saved[0].gold == 410, "creation changed another pilot");
    require(menu.session.current().name == "Piper" && !menu.session.draft, "new pilot was not selected");
  }

  void customizing()
  {
    Pilot two = pilot("Two", true);
    two.inventory[0].push_back({.socket = 2, .prototype = 8, .condition = 10});
    two.inventory[1] = {{.prototype = 13}};
    Menu menu({pilot("One"), two});
    const auto before = disk;
    menu.run({"select", "1"});
    const Appearance equipped = menu.session.appearance();
    menu.refuse({"gear", "1"}, "gear enabled outside a draft");
    menu.run({"edit"});
    require(menu.session.appearance() == two.look, "editor did not start on the base outfit");
    menu.run({"gear", "1"});
    require(menu.session.appearance() == equipped, "gear preview differs from selection");
    const Rows rows = menu.session.pilot_query({});
    menu.refuse({"set", "clothes", "1", "class", "5", "species", "2", "clothesColour2", "256"}, "invalid dye accepted");
    menu.refuse({"gear", "2"}, "invalid preview mode accepted");
    menu.refuse({"save", "Renamed"}, "existing pilot renamed");
    require(menu.session.pilot_query({}) == rows && menu.session.appearance() == equipped, "refusal changed preview or draft");

    menu.run({"set", "class", "1", "species", "2", "eyeColour", "3"});
    Appearance worn = equipped;
    worn.species = 2;
    worn.eyes = 3;
    require(menu.session.appearance() == worn, "gear hid the other edits");
    menu.run({"set", "clothes", "1"});
    require(!menu.session.appearance().item && menu.session.appearance().clothes == 1, "style edit did not reveal the base");
    menu.run({"gear", "1"});
    menu.run({"set", "clothesColour1", "5", "clothesColour2", "255"});
    const Appearance base = menu.session.appearance();
    require(!base.item && base.cloth1 == 5 && base.cloth2 == 255, "dye edit did not reveal the base");
    menu.run({"gear", "1"});
    const Row row = menu.session.pilot_query({}).at(1);
    require(row == Row{"draft", "Two", "0", "14", "1", "2", "1", "1", "1", "3", "40", "128", "128", "5", "255"}, "gear hid base sliders");
    menu.run({"gear", "0"});
    require(menu.session.appearance() == base && disk == before, "preview toggle changed the base outfit or wrote to disk");
    menu.run({"gear", "1"});
    menu.run({"save"});
    const auto saved = Menu::saved();
    const auto& changed = saved.at(1);
    require(changed.job == 1 && changed.look == base, "gear preview overwrote the base or lost class");
    require(changed.inventory == two.inventory && changed.gold == two.gold, "customizing changed equipment, items or gold");
    require(saved[0].look == pilot("One").look && saved[0].job == 2, "customizing changed another pilot");
    require(menu.session.appearance() == worn, "saved pilot does not match gear preview");
    menu.session.menu = false;
    require(menu.session.appearance() == worn, "gameplay does not match gear preview");
    menu.session.current().inventory.erase(0);
    require(menu.session.appearance() == base, "unequipping did not reveal the saved base");
  }

  void cancelling()
  {
    Menu menu({pilot("One"), pilot("Two", true)});
    menu.run({"edit"});
    menu.refuse({"gear", "1"}, "gear available without a worn shirt");
    menu.run({"select", "1"});
    const auto before = disk;
    const Appearance original = menu.session.appearance();
    menu.run({"edit"});
    menu.run({"set", "skinColour", "200", "class", "0", "species", "1", "clothes", "2"});
    menu.run({"gear", "1"});
    menu.run({"turn", "90"});
    require(menu.session.pilot_query({}).at(0) == Row{"status", "edit", "1", "5", "90", "1"}, "preview state not exposed");
    require(std::abs(menu.session.preview_yaw - 1.5707964f) < .0001f, "turntable is not in radians");
    menu.run({"cancel"});
    require(disk == before && menu.session.current().job == 2 && menu.session.appearance() == original, "cancelled edits persisted");
    require(!menu.session.draft && menu.session.preview_yaw == 0, "cancel left a preview active");
    menu.run({"edit"});
    require(menu.session.pilot_query({})[0][5] == "0" && menu.session.appearance() == pilot("Two").look, "cancel leaked preview or base");
  }

  void archive()
  {
    Menu menu({pilot("Ash", true), pilot("Sky")});
    menu.refuse({"archive", "Sky"}, "unconfirmed pilot archived");
    menu.run({"edit"});
    menu.run({"set", "class", "0", "species", "1", "clothes", "1", "clothesColour1", "244"});
    const Appearance base = menu.session.appearance();
    menu.run({"save"});
    menu.run({"archive", "Ash"});
    require(menu.session.pilot_query({"archived"}) == Rows{{"Ash"}} && Menu::saved().size() == 1, "archived pilot is missing");
    menu.refuse({"archive", "Sky"}, "last pilot archived");
    menu.run({"new"});
    menu.refuse({"save", "ASH"}, "archived name reused");
    menu.run({"cancel"});
    menu.run({"restore", "Ash"});
    const Pilot restored = Menu::saved().at(1);
    require(menu.session.pilot_query({"archived"}).empty() && menu.session.current().name == "Ash", "restored pilot not selected");
    require(restored.look == base && restored.job == 0 && restored.inventory == pilot("Ash", true).inventory, "restore lost edits or gear");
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
    menu.run({"edit"});
    menu.run({"set", "class", "4", "species", "2", "clothes", "1"});
    const Appearance edited = menu.session.appearance();
    full = true;
    menu.refuse({"save"}, "failed edit reported success");
    require(menu.session.current().job == 0 && menu.session.current().look.species == 0, "failed edit changed the roster");
    require(menu.session.appearance() == edited, "failed edit lost the preview");
    full = false;
    menu.run({"save"});
    require(menu.session.current().job == 4 && Menu::saved().back().look == edited, "retry lost the draft");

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
    cancelling();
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
