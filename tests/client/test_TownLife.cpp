// Walks the real town for several minutes. argv[1] is the staged data directory.
#include "../../client/scene.hpp"
#include "../../client/rivals.hpp"
#include "../../client/session.hpp"
#include "../../client/townsfolk.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <format>
#include <map>
#include <numbers>
#include <set>
#include <stdexcept>

using namespace sky;

namespace
{
  constexpr double tick = 1 / 60.;

  void require(bool condition, const std::string& why)
  {
    if (!condition)
      throw std::runtime_error(why);
  }

  double flat(Vec3 a, Vec3 b)
  {
    return std::hypot(double(a.x) - b.x, double(a.z) - b.z);
  }

  bool rides(const Actor& a)
  {
    return a.model == "bike" || a.model == "plane";
  }

  struct Track
  {
    Actor last;
    double travelled = 0, overlap = 0, still = 0, longest = 0;
    Vec3 anchor{};
  };

  struct Town
  {
    const Collision& ground;
    Townsfolk folk;
    Rider player;
    double now = 10, slowest = 0, spent = 0;
    int updates = 0, bubbles = 0, waves = 0, resets = 0;
    std::map<uint32_t, Track> tracks;
    std::set<std::string> clips;

    explicit Town(const Collision& g) : ground(g)
    {
    }

    std::vector<Actor> actors() const
    {
      Frame f;
      folk.frame(f);
      return f.actors;
    }

    Actor actor(uint32_t id) const
    {
      for (Actor& a : actors())
        if (a.id == id)
          return a;
      throw std::runtime_error("person vanished");
    }

    void check_walker(const Actor& a, Track& t, const std::vector<Actor>& all)
    {
      float height = 0;
      const std::string who = std::format("{} at {:.1f} {:.1f} t={:.1f}", a.name, a.position.x, a.position.z, now);
      require(ground.floor(a.position, .1f, .1f, height), who + ": off the ground");
      const double moved = flat(a.position, t.last.position);
      require(moved < .5, who + ": jumped");
      if (moved > 1e-4)
      {
        Vec3 chest = t.last.position, reached = a.position;
        chest.y += 1;
        reached.y += 1;
        float distance;
        require(!ground.ray(chest, reached, distance), who + ": walked through a wall");
        if (a.clip == "walk001" && t.last.clip == "walk001")
        {
          const double stride = std::remainder(a.phase - t.last.phase, 1.);
          require(std::abs(stride - moved / 1.4076) < .01, who + ": feet slide");
        }
      }
      require(std::abs(std::remainder(a.yaw - t.last.yaw, 2 * std::numbers::pi)) < .6, who + ": snapped round");
      bool close = false;
      for (const Actor& other : all)
        close |= other.id != a.id && !rides(other) && flat(other.position, a.position) < .55;
      for (const Actor& keeper : town_actors(now))
        close |= flat(keeper.position, a.position) < .65;
      if (moved > 1e-4)
        close |= flat(player.position, a.position) < .55 && flat(player.position, a.position) < flat(player.position, t.last.position);
      t.overlap = close ? t.overlap + tick : 0;
      require(t.overlap < .3, who + ": stands inside somebody");
    }

    void step()
    {
      now += tick;
      const auto began = std::chrono::steady_clock::now();
      folk.update(now, tick, ground, player);
      const double took = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - began).count();
      if (updates++)
      {
        spent += took;
        slowest = std::max(slowest, took);
      }
      const auto all = actors();
      int speaking = 0;
      for (const Actor& a : all)
      {
        auto [found, fresh] = tracks.try_emplace(a.id);
        Track& t = found->second;
        speaking += !a.says.empty();
        bubbles += !a.says.empty() && (fresh || t.last.says != a.says);
        waves += a.clip == "wave001" && t.last.clip != "wave001";
        clips.insert(a.clip);
        if (fresh)
        {
          t.anchor = a.position;
          t.last = a;
        }
        const double moved = flat(a.position, t.last.position);
        if (!rides(a))
          check_walker(a, t, all);
        else if (moved > 1.5)
        {
          ++resets;
          std::printf(
            "%s restarted from %.0f %.0f %.0f to %.0f %.0f %.0f at %.1f\n", a.name.c_str(), t.last.position.x, t.last.position.y,
            t.last.position.z, a.position.x, a.position.y, a.position.z, now
          );
        }
        t.travelled += moved;
        t.still += tick;
        t.longest = std::max(t.longest, t.still);
        if (flat(a.position, t.anchor) > 2)
        {
          t.anchor = a.position;
          t.still = 0;
        }
        t.last = a;
      }
      require(speaking <= 1, "two people talk at once");
    }

    void run(double seconds)
    {
      for (const double end = now + seconds; now < end;)
        step();
    }
  };

  void life_goes_on(const Collision& ground)
  {
    Town town(ground);
    town.player.position = {-165, 0, 362};
    town.step();
    const auto all = town.actors();
    std::set<uint32_t> ids;
    int humans = 0, wallops = 0, riders = 0;
    for (const Actor& a : all)
    {
      require(a.id && ids.insert(a.id).second, "ids clash");
      require(!a.name.empty(), "nameless person");
      const Racer* racer = find_racer(a.id);
      require(racer ? a.name == racer->name && a.look == racer->look : a.id > 100, "wrong identity");
      humans += a.model == "avatar";
      riders += rides(a);
      wallops += a.model == "vendor";
      if (rides(a))
        continue;
      for (int i = 0; i < 8; ++i)
      {
        const double way = i * std::numbers::pi / 4;
        const Vec3 to{
          static_cast<float>(a.position.x + .2 * std::sin(way)), a.position.y, static_cast<float>(a.position.z + .2 * std::cos(way))
        };
        require(flat(ground.move(a.position, to, .3f, 1.6f), to) < .05, a.name + " stands in a wall");
      }
    }
    for (const Racer& racer : racers())
      require(ids.contains(racer.id), std::string("racer missing from town: ") + racer.name);
    require(humans >= 12 && wallops == 2 && riders >= 2, "too few people");

    std::set<uint32_t> walkers;
    town.run(100);
    for (auto& [id, t] : town.tracks)
      if (t.travelled > 5)
        walkers.insert(id);
    // The player wanders between spots, resting at each of them in the middle of the traffic.
    constexpr Vec3 spots[] = {{-154, 0, 367.5f}, {-160, 0, 376}, {-178, 0, 356}, {-172, 0, 336},
                              {-174, 0, 305},    {-190, 0, 368}, {-148, 0, 350}};
    for (const Vec3 spot : spots)
    {
      town.player.position = spot;
      town.run(35);
    }
    // Then it runs back and forth through the crowd.
    for (int lap = 0; lap < 12; ++lap)
    {
      const double yaw = lap * 2.4;
      town.player.position = {static_cast<float>(-164 - 20 * std::sin(yaw)), 0, static_cast<float>(366 - 20 * std::cos(yaw))};
      town.player.yaw = yaw;
      town.player.speed = 9;
      for (int i = 0; i < 270; ++i)
      {
        town.player.position.x += static_cast<float>(9 * tick * std::sin(yaw));
        town.player.position.z += static_cast<float>(9 * tick * std::cos(yaw));
        town.step();
      }
    }
    town.player.speed = 0;
    town.run(300);
    int strollers = 0;
    for (const auto& [id, t] : town.tracks)
    {
      std::printf(
        "  %3u %-9s %-7s %7.1f m, still %5.1f s, at %.1f %.1f\n", id, t.last.name.c_str(), t.last.model.c_str(), t.travelled, t.longest,
        t.last.position.x, t.last.position.z
      );
      if (!walkers.contains(id))
        continue;
      ++strollers;
      require(t.longest < 60, t.last.name + " is stuck");
      require(t.travelled > 60, t.last.name + " hardly moves");
    }
    require(strollers >= 5 + riders, "too few strollers");
    require(town.resets == 0, std::format("a rider crashed {} times", town.resets));
    require(town.bubbles >= 4, "nobody talks among themselves");
    require(town.waves >= 1, "nobody waves");
    for (const char* clip : {"walk001", "idle001", "turnleft001", "turnright001", "bowing001", "fistpump001", "idleaction001"})
      require(town.clips.contains(clip), std::string("never plays ") + clip);
    std::printf("update: %.4f ms mean, %.3f ms worst over %d ticks\n", town.spent / town.updates, town.slowest, town.updates);
  }

  void talking(const Collision& ground)
  {
    Town town(ground);
    require(!town.folk.talk(1, "Early", town.now), "spoke before the town exists");
    town.player.position = {-165, 0, 340};
    town.run(12);
    for (const Actor& a : town.actors())
      if (!rides(a))
      {
        Actor who = town.actor(a.id);
        const double s = std::sin(who.yaw + 2.5), c = std::cos(who.yaw + 2.5);
        town.player.position = {static_cast<float>(who.position.x + 3.5 * s), who.position.y, static_cast<float>(who.position.z + 3.5 * c)};
        town.step();
        const std::string line = "Hello from " + who.name;
        require(town.folk.talk(a.id, line, town.now), who.name + " does not answer");
        town.step();
        require(town.actor(a.id).says == line, who.name + " says nothing");
        town.run(3);
        const Actor first = town.actor(a.id);
        require(first.says == line, who.name + " stops talking at once");
        const double bearing = std::atan2(town.player.position.x - first.position.x, town.player.position.z - first.position.z);
        require(std::abs(std::remainder(bearing - first.yaw, 2 * std::numbers::pi)) < .4, who.name + " looks away");
        town.step();
        require(flat(town.actor(a.id).position, first.position) < 1e-4, who.name + " walks off mid-sentence");
        town.run(6);
        require(town.actor(a.id).says != line, who.name + " never finishes");
      }
    town.player.position = {-60, 0, 340};
    town.step();
    require(!town.folk.talk(1, "Far", town.now) && !town.folk.talk(9999, "Nobody", town.now), "talks across the map");
    // A race leaves the town as it was, however long it takes.
    const Vec3 before = town.actor(4 <= racers().size() ? 4 : 101).position;
    town.now += 400;
    town.step();
    require(flat(before, town.actor(4 <= racers().size() ? 4 : 101).position) < .5, "town restarted after a race");
  }

  void repeatable(const Collision& ground)
  {
    Town a(ground), b(ground);
    a.run(40);
    b.run(40);
    const auto left = a.actors(), right = b.actors();
    for (size_t i = 0; i < left.size(); ++i)
      require(flat(left[i].position, right[i].position) == 0 && left[i].phase == right[i].phase, "not deterministic");
    a.folk.reset();
    require(a.actors().empty(), "reset keeps people");
  }
}

int main(int count, char** args)
{
  try
  {
    require(count == 2, "usage: check_TownLife <data>");
    const Level level(args[1], "saharr_test_2");
    life_goes_on(level.collision);
    talking(level.collision);
    repeatable(level.collision);
    std::puts("town life ok");
    return 0;
  }
  catch (const std::exception& e)
  {
    std::printf("FAILED: %s\n", e.what());
    return 1;
  }
}
