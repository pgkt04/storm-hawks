#include "../../client/session.hpp"
#include <stdexcept>

namespace
{
  using namespace sky;

  void require(bool ok, const char* message)
  {
    if (!ok)
      throw std::runtime_error(message);
  }

  template <typename Action> bool refused(Action action)
  {
    try
    {
      action();
    }
    catch (const std::invalid_argument&)
    {
      return true;
    }
    return false;
  }

  bool unreadable(std::string_view text)
  {
    return refused([&] { parse_literal(text); });
  }

  bool unloadable(std::string_view text)
  {
    return refused([&] { parse_pilots(text); });
  }

  std::string node(int slot, int socket = 1)
  {
    return "{'inventoryLocation': " + std::to_string(slot) + ", 'socketCode': " + std::to_string(socket) +
           ", 'prototype_id': 62, 'colour1': 0, 'colour2': 255, 'condition': 65535}";
  }

  std::string record(const std::string& name, const std::string& bag = "")
  {
    return "{'name': '" + name + "', 'class': 4, 'data': {'name': '" + name + "', 'class': 3, 'hair': 1}, " +
           "'offline': {'gold': 410, 'inventory_equipped': [" + node(0) + "], 'inventory_bag': [" + bag + "]}}";
  }

  // The same record in the order this client writes its fields.
  //
  std::string canonical(std::string_view line)
  {
    return literal_text(parse_literal(line)) + "\n";
  }

  void literals()
  {
    require(parse_literal("{'name': 'P',}") == Value(Value::Dict{{"name", "P"}}), "trailing comma refused");
    require(parse_literal(R"(u'\u00e9\x21')") == Value("\xc3\xa9!"), "unicode escapes are not UTF-8");
    require(parse_literal(R"('caf\xc3\xa9')") == parse_literal(R"('caf\xe9')"), "legacy byte names differ");
    require(parse_literal("0xF0").number() == 240 && parse_literal(" -12L ").number() == -12, "integer forms");
    require(parse_literal("4294967295L").number() == 4294967295, "long gold truncated");
    require(parse_literal("[[[[[[[[[]]]]]]]]]").list().size() == 1, "deepest legal nesting refused");

    for (const char* text :
         {"",
          "{'gold': 1, 'gold': 0}",
          "'P' + 'Q'",
          "'P'.upper()",
          "{'name': name}",
          "[x for x in []]",
          "r'path'",
          R"('\x4')",
          R"(u'\ud800')",
          R"('\u00e9')",
          "1e9",
          "010",
          "0x",
          "None",
          "True",
          "(1, 2)",
          "1.5",
          "[1 2]",
          "{'a' 1}",
          "{1: 2}",
          "[[[[[[[[[0]]]]]]]]]",
          "99999999999999999999",
          "'caf\xc3\xa9'",
          "'open",
          "'tab\there'"})
      require(unreadable(text), text);
    require(unreadable("'" + std::string(65, 'a') + "'") && !unreadable("'" + std::string(64, 'a') + "'"), "string bound moved");
    require(unreadable("1" + std::string(262144, ' ')), "oversized text accepted");

    const Value::Dict fields{{"a", 1}, {"b", Value::List{1, 2}}, {"gold", int64_t(4294967295)}};
    require(literal_text(fields) == "{'a': 1, 'b': [1, 2], 'gold': 4294967295L}", "not the saved spelling");
    require(literal_text(Value("A'B\\C")) == R"("A'B\\C")" && literal_text(Value("A'\"")) == R"('A\'"')", "quote choice differs from repr");
    require(literal_text(Value("caf\xc3\xa9\n")) == R"(u'caf\xe9\n')", "UTF-8 text not written as unicode");
    for (const Value& value : {Value("A'B\\C\t\x7f"), Value("\xe2\x82\xac \xf0\x9f\x9a\x80"), Value(fields)})
      require(parse_literal(literal_text(value)) == value, "value changed in a round trip");
    require(refused([] { literal_text(Value(std::string(65, 'a'))); }), "wrote a string it cannot read");
  }

  void legacy_roster()
  {
    const std::string one = record("A\\'B\\\\C", node(16) + ", " + node(255));
    std::string two = record("Rider");
    two.replace(two.find("410"), 3, "4294967295L");
    const auto pilots = parse_pilots(one + "\r\n\r\n \t\n" + two);
    require(pilots.size() == 2 && pilots[0].name == "A'B\\C", "escaped name or blank lines mishandled");
    const Pilot& first = pilots[0];
    require(
      first.job == 4 && first.look.hair == 1 && first.look.gender == 0 && first.look.species == 0,
      "outer field must override nested data, absent styles are 0"
    );
    require(first.look.skin == 128 && first.look.cloth2 == 128 && first.look.item == 0, "absent colours are 128");
    require(first.gold == 410 && first.inventory.size() == 3 && first.inventory.contains(255), "inventory lost");
    require(first.inventory.at(0) == Item{ItemNode{1, 62, 0, 255, 65535}}, "node fields misread");
    require(pilots[1].gold == 4294967295, "long gold truncated");

    // Untouched pilots keep every field they were read with.
    require(encode_pilots(pilots) == canonical(one) + canonical(two), "unchanged roster was rewritten");
    require(parse_pilots("").empty() && parse_pilots("\n \r\n").empty() && encode_pilots({}).empty(), "empty archive is not an empty list");

    const std::string flat = "{'name': 'Flat', 'hair': 2, 'eyeColour': 7, 'species': 1}";
    const auto loose = parse_pilots(flat);
    const auto& look = loose[0].look;
    require(look.species == 1 && look.hair == 2 && look.eyes == 7 && loose[0].inventory.empty(), "flat record misread");
    require(encode_pilots(loose) == canonical(flat), "flat record gained fields");
  }

  void identity_edits()
  {
    const std::string original = "{'name': 'Pilot', 'class': 4, 'species': 2, 'data': {'class': 3, 'species': 1}, "
                                 "'offline': {'gold': 7, 'inventory_equipped': [" + node(0) + "]}}";
    auto pilots = parse_pilots(original);
    require(pilots[0].look.species == 2 && encode_pilots(pilots) == canonical(original), "legacy species override disturbed");
    pilots[0].job = 5;
    pilots[0].look.species = 0;
    pilots[0].look.cloth1 = 21;
    const std::string text = encode_pilots(pilots);
    const auto fields = parse_literal(text).dict();
    const auto& data = fields.at("data").dict();
    require(fields.at("class").number() == 5 && data.at("class").number() == 5, "class override stale");
    require(fields.at("species").number() == 0 && data.at("species").number() == 0, "species override stale");
    require(fields.at("offline") == parse_literal(original).dict().at("offline"), "identity edit rewrote the inventory");
    const auto loaded = parse_pilots(text);
    require(loaded[0].job == 5 && loaded[0].look == pilots[0].look, "legacy identity edit failed to round trip");
  }

  void edits()
  {
    auto pilots = parse_pilots(record("Rider") + "\n{'name': 'Flat', 'hair': 2}\n");
    pilots[0].look.hair = 2;
    pilots[0].look.skin = 9;
    pilots[0].gold = 5;
    pilots[0].inventory.erase(0);
    pilots[0].inventory[20] = {ItemNode{3, 7, 1, 2, 3}, ItemNode{1, 8, 4, 5, 6}};
    pilots[1].look.hair = 0;

    const std::string text = encode_pilots(pilots);
    const size_t split = text.find('\n') + 1;
    const auto rider = parse_literal(text.substr(0, split)).dict(), flat = parse_literal(text.substr(split)).dict();
    const auto& data = rider.at("data").dict();
    require(
      data.at("hair").number() == 2 && data.at("skinColour").number() == 9 && !rider.contains("hair"), "edit must land in nested data only"
    );
    require(rider.at("class").number() == 4 && data.at("class").number() == 3, "unchanged override disturbed");
    require(
      flat.at("hair").number() == 0 && flat.at("data").dict().at("hair").number() == 0 && !flat.contains("offline"),
      "existing outer field must follow the edit"
    );
    const auto& offline = rider.at("offline").dict();
    require(offline.at("gold").number() == 5 && offline.at("inventory_equipped").list().empty(), "purse or worn list stale");
    const auto& bag = offline.at("inventory_bag").list();
    require(
      bag.size() == 2 && bag[0].dict().at("socketCode").number() == 1 && bag[1].dict().at("inventoryLocation").number() == 20,
      "bag not written root first"
    );

    const auto again = parse_pilots(text);
    require(
      again[0].look == pilots[0].look && again[0].gold == 5 && again[0].inventory.at(20).size() == 2 && again[1].look.hair == 0 &&
        again[0].job == 4,
      "saved edit did not load back"
    );
  }

  void new_pilot()
  {
    Pilot pilot;
    pilot.name = "Zo\xc3\xab";
    pilot.job = 5;
    pilot.look = {1, 2, 0, 128, 128, 128, 128, 128, 128, 0};
    pilot.look.species = 2;
    pilot.inventory[0] = {ItemNode{1, 1, 128, 128, 0}};
    const std::string text = encode_pilots({pilot});
    require(text.find(R"('name': u'Zo\xeb')") != text.npos && text.back() == '\n', "name not saved as escaped unicode");

    const auto loaded = parse_pilots(text);
    const auto& saved = loaded.at(0).original;
    require(
      loaded[0].name == pilot.name && loaded[0].look == pilot.look && loaded[0].job == 5 && saved.at("data").dict().at("species").number() == 2,
      "new pilot changed on reload"
    );
    require(
      saved.size() == 4 && saved.at("class").number() == 5 && saved.at("data").dict().size() == 12 &&
        saved.at("offline").dict().at("inventory_bag").list().empty() && loaded[0].inventory == pilot.inventory,
      "new record is not the creation layout"
    );

    Pilot twin = pilot;
    require(refused([&] { encode_pilots({pilot, twin}); }), "duplicate name written");
    for (const char* name : {"", "   ", "sixteen letters!", "tab\there", "bad\xff"})
    {
      twin.name = name;
      require(refused([&] { encode_pilots({twin}); }), "unreadable name written");
    }
    twin = pilot;
    twin.look.hair = 3;
    require(refused([&] { encode_pilots({twin}); }), "out of range style written");
    twin = pilot;
    twin.look.species = 3;
    require(refused([&] { encode_pilots({twin}); }), "out of range species written");
    twin = pilot;
    twin.job = -1;
    require(refused([&] { encode_pilots({twin}); }), "out of range class written");
    twin = pilot;
    twin.inventory[16] = {ItemNode{2, 1, 0, 0, 0}};
    require(refused([&] { encode_pilots({twin}); }), "rootless item written");
  }

  void sockets()
  {
    // InventoryItem.insert descends socket bits from the low end: 5 hangs
    // under 3, never under 2. Codes survive a save unchanged.
    const std::string good = record("V", node(16, 5) + ", " + node(16, 3) + ", " + node(16) + ", " + node(16, 2));
    auto pilots = parse_pilots(good);
    const Item& tree = pilots[0].inventory.at(16);
    require(
      tree.size() == 4 && tree[0].socket == 1 && tree[1].socket == 2 && tree[2].socket == 3 && tree[3].socket == 5,
      "socket tree not in root-first order"
    );
    pilots[0].gold++;
    require(parse_pilots(encode_pilots(pilots))[0].inventory == pilots[0].inventory, "socket codes renumbered");

    for (const std::string& bag : std::initializer_list<std::string>{
           node(16, 5) + ", " + node(16, 2) + ", " + node(16), node(16) + ", " + node(16), node(16) + ", " + node(17, 2), node(15),
           node(256), node(16, 0), node(16, 256),
           "{'inventoryLocation': 16, 'socketCode': 1, 'prototype_id': 101, 'colour1': 0, 'colour2': 0, 'condition': 0}",
           "{'inventoryLocation': 16, 'socketCode': 1, 'prototype_id': 1, 'colour1': 256, 'colour2': 0, 'condition': 0}",
           "{'inventoryLocation': 16, 'socketCode': 1, 'prototype_id': 1, 'colour1': 0, 'colour2': 0, 'condition': -1}",
           "{'inventoryLocation': 16, 'socketCode': 1, 'prototype_id': 1, 'colour1': 0, 'colour2': 0}", "7"
         })
      require(unloadable(record("V", bag)), "invalid bag accepted");

    const Item item{ItemNode{3, 9, 1, 2, 3}, ItemNode{1, 62, 0, 255, 65535}, ItemNode{7, 4, 5, 6, 7}};
    const Value packed = pack_item(item);
    require(
      literal_text(packed.list().at(0)) ==
        "{'colour1': 0, 'colour2': 255, 'condition': 65535, 'inventoryLocation': 0, 'prototype_id': 62, 'socketCode': 1}",
      "packed root is not the six-field node at location 0"
    );
    const Item unpacked = unpack_item(packed);
    require(
      unpacked.size() == 3 && unpacked[0] == item[1] && unpacked[1] == item[0] && unpacked[2] == item[2], "packed item lost its sockets"
    );
    require(pack_item(unpacked) == packed && parse_literal(literal_text(packed)) == packed, "packing is not stable");
    require(
      refused([] { unpack_item(Value::List{}); }) && refused([] { unpack_item(7); }) &&
        refused([] { unpack_item(parse_literal("[" + node(16) + "]")); }) &&
        refused([] { unpack_item(parse_literal("[" + node(0, 2) + "]")); }),
      "invalid packed item accepted"
    );
  }

  void damaged_rosters()
  {
    const std::string good = record("A");
    for (const std::string& text : std::initializer_list<std::string>{
           good + "\n" + good, "{'name': 'B', 'offline': {'gold': -1}}", "{'name': 'B', 'offline': {'gold': 4294967296}}",
           "{'name': 'B', 'data': {'name': 'A'}}", "{'name': 'B', 'gender': 2}", "{'name': 'B', 'data': {'id': 17}}", "{'name':\r'B'}",
           "{'name': 'B'", "{'name': 'B', 'data': 3}", "{'name': 'B', 'offline': {'gold': '5'}}", "{'name': '  '}",
           "{'name': 'sixteen letters!'}", "{'name': 7}", "{'class': 1}", "['B']", "{'name': 'B', 'class': 6}", "{'name': 'B', 'pet': 1}",
           "{'name': 'B', 'species': 3}", "{'name': 'B', 'species': 0, 'data': {'species': -1}}", "{'name': 'B', 'data': {'class': 6}}",
           R"({'name': 'B\x07'})", good + std::string(262144, '\n')
         })
      require(unloadable(text), "damaged roster accepted");
    require(parse_pilots(good + "\r\n").size() == 1, "CRLF line refused");
  }

  void run()
  {
    literals();
    legacy_roster();
    identity_edits();
    edits();
    new_pilot();
    sockets();
    damaged_rosters();
  }
}

int main()
{
  run();
}
