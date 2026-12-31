#include "session.hpp"
#include <algorithm>
#include <cmath>
#ifdef __APPLE__
#include <cstdio>
#else
#include <windows.h>
#endif

// Commands that touch the profile. Kept out of rivals.cpp so tests can link the race without a save.
namespace sky
{
  namespace
  {
    constexpr const char* stream = "rivals.dat";
    constexpr std::string_view levels[]{"off", "easy", "normal", "hard"}; // in the order of RivalLevel

    bool set_level(Rivals& rivals, std::string_view name)
    {
      const auto found = std::ranges::find(levels, name);
      if (found == std::end(levels))
        return false;
      rivals.level = static_cast<RivalLevel>(found - levels);
      rivals.loaded = true;
      return true;
    }

    void load_level(Session& s)
    {
      if (std::exchange(s.rivals.loaded, true))
        return;
      try
      {
        set_level(s.rivals, s.read(stream));
      }
      catch (const std::exception&)
      {
        // An unreadable choice leaves the default.
      }
    }

    std::string change_level(Session& s, const std::string& name)
    {
      if (std::ranges::find(levels, name) == std::end(levels))
        return "Unknown rival level.";
      try
      {
        s.write(stream, name);
      }
      catch (const std::exception& error)
      {
#ifdef __APPLE__
        std::fprintf(stderr, "[rivals] %s\n", error.what());
#else
        OutputDebugStringA((std::string("[rivals] ") + error.what() + "\n").c_str());
#endif
        return "The setting could not be saved.";
      }
      set_level(s.rivals, name);
      return {};
    }

    // The one-shot choices must not outlive a race that could not start.
    std::string race_refusal(const Session& s)
    {
      if (s.menu)
        return "Enter the world first.";
      if (s.trial.custom)
        return "Leave the map kit first.";
      if (s.trial.stock >= 0)
        return "A race is already under way.";
      if (s.transforming())
        return "The pilot is not ready yet.";
      return {};
    }

    std::string ride_alone(Session& s)
    {
      std::string refusal = race_refusal(s);
      if (refusal.empty())
      {
        s.rivals.solo = true;
        s.rivals.duel = 0;
      }
      return refusal;
    }

    std::string challenge(Session& s, const std::string& id, const std::string& track)
    {
      const Racer* racer = id.size() == 1 ? find_racer(static_cast<uint32_t>(id[0] - '0')) : nullptr;
      if (!racer || (track != "0" && track != "1"))
        return "Unknown race action.";
      if (std::string refusal = race_refusal(s); !refusal.empty())
        return refusal;
      if (s.rider.vehicle != "avatar" && std::abs(s.rider.speed) > 1)
        return "Stop the skyride first.";
      if (s.rivals.level == RivalLevel::off)
        return "Rivals are turned off.";
      s.rivals.solo = false;
      s.rivals.duel = racer->id;
      s.start_race(track == "1");
      return {};
    }
  }

  Rows Session::rival_query(const Parts&)
  {
    load_level(*this);
    Rows rows{{"level", std::string(levels[static_cast<size_t>(rivals.level)])}};
    for (const Racer& racer : racers())
      rows.push_back({"racer", std::to_string(racer.id), racer.name});
    return rows;
  }

  std::string Session::rival_command(const Parts& parts)
  {
    load_level(*this);
    if (parts.size() == 2 && parts[0] == "level")
      return change_level(*this, parts[1]);
    if (parts.size() == 3 && parts[0] == "duel")
      return challenge(*this, parts[1], parts[2]);
    if (parts == Parts{"solo"})
      return ride_alone(*this);
    return "Unknown race action.";
  }
}
