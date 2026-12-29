#include "../../client/session.hpp"
#include <stdexcept>

namespace
{
  using namespace sky;

  // The private profile of this test lives in memory only.
  std::map<std::string, std::string, std::less<>> files;
  std::string refused_file;
  int writes_before_refusal = 0;

  void require(bool ok, const char* message)
  {
    if (!ok)
      throw std::runtime_error(message);
  }

  const char* ana = "0041006e0061";
  const char* bo = "0042006f";
  const char* zoe = "005a006f00eb";

  Pilot pilot(const char* name, std::initializer_list<std::pair<int, int>> bag)
  {
    Pilot p;
    p.name = name;
    for (const auto& [slot, prototype] : bag)
      p.inventory[slot] = Item{ItemNode{1, prototype, 10 + slot, 20, 0}};
    return p;
  }

  void enter(Session& s, size_t who)
  {
    s.selected = who;
    s.menu = false;
  }

  std::string run(Session& s, Parts parts)
  {
    return s.social_command(parts);
  }

  std::string leaf()
  {
    for (const Row& row : phrase_tree())
      if (row.at(2) == "1")
        return row.at(0);
    throw std::runtime_error("phrase tree has no phrase");
  }

  void chat_and_friends(Session& s)
  {
    s.menu = true;
    require(s.social_query({}).at(0).at(4) == "Enter the town as a pilot first.", "menu summary");
    require(s.social_query({"log"}).empty(), "menu lists stay empty");
    require(run(s, {"read"}) == "Choose a pilot first.", "menu command");

    enter(s, 0);
    require(run(s, {"say", "town", "99.99"}) == "Unknown phrase.", "unknown phrase");
    require(run(s, {"say", "club", leaf()}) == "Unknown chat channel.", "unknown channel");
    require(run(s, {"say", "friends", leaf()}) == "There is no saved pilot on your friends list.", "no friends");
    require(run(s, {"friend", ana}) == "Choose another saved pilot.", "self friend");
    require(run(s, {"friend", zoe}).empty() && run(s, {"say", "friends", leaf()}).empty(), "friends chat");
    require(run(s, {"say", "town", leaf()}).empty() && run(s, {"say", "to", bo, leaf()}).empty(), "chat");

    const Rows people = s.social_query({"pilots"});
    require(
      people.size() == 2 && people[0] == Row{zoe, "Zo?", "1", "1"} && people[1] == Row{bo, "Bo", "0", "1"}, "friends lead the pilot list"
    );
    require(s.social_query({"log"}).at(2).at(1) == "You (to Bo)", "own whisper");

    enter(s, 1);
    require(s.social_query({}).at(0) == Row{"Bo", "2", "0", "0", ""}, "unread counted per pilot");
    require(s.social_query({"log"}).at(1) == Row{"3", "Ana (to you)", s.social_query({"log"}).at(0).at(2), "1"}, "whisper row");
    require(run(s, {"read"}).empty() && s.social_query({}).at(0).at(1) == "0", "read");
    enter(s, 2);
    require(s.social_query({}).at(0).at(1) == "2", "other pilots keep their unread mail");
    require(s.social_query({"log"}).at(0).at(1) == "Ana (to friends)", "friends row");
  }

  void consented_trade(Session& s)
  {
    enter(s, 0);
    require(run(s, {"offer", bo, "16,16", ""}) == "Choose up to four bag items on each side.", "repeated slot");
    require(run(s, {"offer", bo, "40", ""}) == "An item you chose is no longer in the bag.", "missing item");
    require(run(s, {"offer", bo, "16", "17"}).empty(), "offer");
    const std::string id = s.social_query({"trades"}).at(0).at(1);
    require(run(s, {"accept", id}) == "Only the other pilot can answer that offer.", "proposer cannot accept");

    enter(s, 2);
    require(run(s, {"accept", id}) == "That offer no longer exists.", "strangers cannot see the offer");
    enter(s, 1);
    require(run(s, {"withdraw", id}) == "Only the pilot who made that offer can withdraw it.", "receiver cannot withdraw");
    require(s.social_query({}).at(0).at(2) == "1", "waiting offer");

    const Item sent = s.pilots[0].inventory.at(16), returned = s.pilots[1].inventory.at(17);
    require(run(s, {"accept", id}).empty(), "accept");
    // Both sides are vacated first, so each item lands in the first bag slot.
    require(s.pilots[1].inventory.at(16) == sent && s.pilots[0].inventory.at(16) == returned, "goods swapped");
    require(!s.pilots[1].inventory.contains(17), "given item left the bag");
    require(parse_pilots(files["player.dat"]).at(1).inventory.at(16) == sent, "swap saved");
    require(run(s, {"accept", id}) == "That offer has already been closed.", "no second settlement");
    enter(s, 0);
    require(s.social_query({"trades"}).at(0).at(5) == "done" && s.social_query({}).at(0).at(3) == "1", "answer");
  }

  // A refused write leaves either both files old, or a journal entry that the next load closes.
  void interrupted_trade(Session& s, const char* file, int writes, const char* outcome)
  {
    enter(s, 0);
    require(run(s, {"offer", bo, "18", ""}).empty(), "offer");
    const std::string id = s.social_query({"trades"}).at(0).at(1);
    enter(s, 1);
    const auto before = s.pilots;
    refused_file = file;
    writes_before_refusal = writes;
    const std::string error = run(s, {"accept", id});
    refused_file.clear();
    require(error == "Could not update the local save: disk refused", "write failure reported");

    const bool moved = std::string_view(outcome) == "done";
    require(
      moved || (s.pilots[0].inventory == before[0].inventory && s.pilots[1].inventory == before[1].inventory), "failed exchange restored"
    );
    require(s.social_query({"trades"}).at(0).at(5) == outcome, "journal closed once");
    require(s.pilots[0].inventory.contains(18) != moved, "goods moved exactly when recorded");
    if (moved)
      s.pilots = before, s.save();
  }

  void legacy_and_damage(Session& s)
  {
    enter(s, 1);
    // Field order of the Python 2.5 writer.
    files["social.dat"] = "{'friends': [['0042006f', '0041006e0061']], 'trades': [{'news': 0, 'from': '0041006e0061', 'landing': [[], []], "
                          "'to': '0042006f', 'give': [[18, [{'colour1': 28, 'colour2': 20, 'prototype_id': 7, 'condition': 0, "
                          "'inventoryLocation': 0, 'socketCode': 1}]]], 'state': 'open', 'get': [], 'id': 2L}], 'version': 1, "
                          "'mail': [], 'seen': [['0042006f', 1]], 'next': 3}";
    const Rows rows = s.social_query({"trades"});
    require(rows.size() == 2 && rows[0].at(2) == "in" && rows[0].at(7).empty() && rows[1].at(2) == "18", "legacy offer still valid");
    require(run(s, {"reset"}) == "The social log is readable and was kept.", "readable log kept");
    require(run(s, {"decline", "2"}).empty() && parse_literal(files["social.dat"]).dict().at("next") == Value(3), "legacy log rewritten");

    const std::string broken = "{'version': 1, 'next': 1, 'friends': [], 'seen': [], 'mail': [], 'trades': [], 'extra': 0}";
    files["social.dat"] = broken;
    const std::string reason = "The local social log could not be read. It has been left unchanged.";
    require(s.social_query({}).at(0).at(4) == reason && run(s, {"read"}) == reason, "damaged log refused");
    require(files["social.dat"] == broken, "damaged log untouched");
    require(run(s, {"reset"}).empty() && s.social_query({}).at(0) == Row{"Bo", "0", "0", "0", ""}, "reset");
  }
} // namespace

std::string sky::Session::read(std::string_view file) const
{
  const auto found = files.find(file);
  return found == files.end() ? std::string{} : found->second;
}

void sky::Session::write(std::string_view file, const std::string& bytes)
{
  if (file == refused_file && !writes_before_refusal--)
    throw std::runtime_error("disk refused");
  files[std::string(file)] = bytes;
}

void sky::Session::save()
{
  write("player.dat", encode_pilots(pilots));
}

int main()
{
  Audio audio;
  Session s(audio);
  s.pilots = {pilot("Ana", {{16, 5}, {18, 7}}), pilot("Bo", {{17, 6}}), pilot("Zo\xc3\xab", {})};
  s.save();
  chat_and_friends(s);
  consented_trade(s);
  interrupted_trade(s, "player.dat", 0, "void");
  interrupted_trade(s, "social.dat", 1, "done");
  legacy_and_damage(s);
}
