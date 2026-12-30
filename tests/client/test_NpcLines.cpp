#include "../../client/townsfolk.hpp"
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
  using sky::npc_line;

  void expect(bool good, const std::string& what)
  {
    if (!good)
      throw std::runtime_error(what);
  }

  std::vector<uint32_t> people()
  {
    std::vector<uint32_t> ids;
    for (uint32_t id = 1; id <= 8; ++id)
      ids.push_back(id);
    for (uint32_t id = 101; id <= 130; ++id)
      ids.push_back(id);
    return ids;
  }

  void check_text(const std::string& line, const std::string& who)
  {
    expect(!line.empty(), who + " says nothing");
    expect(line.size() <= 90, who + " talks too long: " + line);
    expect(line.front() != ' ' && line.back() != ' ', who + " has a loose space: " + line);
    for (const char c : line)
      expect(c >= ' ' && c <= '~', who + " uses a letter the fonts may lack: " + line);
  }

  void check_person(uint32_t id)
  {
    const auto who = "person " + std::to_string(id);
    std::set<std::string> heard;
    for (int turn = 0; turn < 500; ++turn)
    {
      const auto line = npc_line(id, turn);
      check_text(line, who);
      expect(line == npc_line(id, turn), who + " changes a line between calls");
      // Two talks in a row, and the next one after somebody else.
      expect(line != npc_line(id, turn + 1) && line != npc_line(id, turn + 2), who + " repeats: " + line);
      heard.insert(line);
    }
    expect(heard.size() >= 8, who + " knows too few lines");
  }

  // The turn counter is shared, so whoever is met next must not echo the last line.
  void check_echoes()
  {
    for (int turn = 0; turn < 200; ++turn)
      for (const auto first : people())
        for (const auto next : people())
          expect(npc_line(first, turn) != npc_line(next, turn + 1), "person " + std::to_string(next) + " echoes " + std::to_string(first));
  }

  void check_variety()
  {
    std::map<std::string, uint32_t> owner;
    for (uint32_t id = 1; id <= 8; ++id)
      for (int turn = 0; turn < 100; ++turn)
      {
        const auto [found, fresh] = owner.try_emplace(npc_line(id, turn), id);
        expect(fresh || found->second == id, "two racers share a line: " + found->first);
      }
    for (int turn = 0; turn < 100; ++turn)
    {
      std::set<std::string> crowd;
      for (uint32_t id = 101; id <= 130; ++id)
      {
        const auto line = npc_line(id, turn);
        expect(!owner.contains(line), "a bystander talks like a racer: " + line);
        crowd.insert(line);
      }
      expect(crowd.size() >= 12, "the crowd speaks with one voice");
    }
  }

  void check_strangers()
  {
    for (const uint32_t id : {0u, 9u, 100u, 131u, 141u, 0xffffffffu})
      for (const int turn : {0, 1, 0x7fffffff, -1})
        check_text(npc_line(id, turn), "stranger " + std::to_string(id));
  }
}

int main()
{
  try
  {
    for (const auto id : people())
      check_person(id);
    check_echoes();
    check_variety();
    check_strangers();
  }
  catch (const std::exception& e)
  {
    std::cerr << "FAILED: " << e.what() << '\n';
    return 1;
  }
  std::cout << "townsfolk lines passed\n";
  return 0;
}
