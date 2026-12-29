#include "session.hpp"
#include "route.hpp"
#include <algorithm>
#include <cmath>
#include <iterator>

namespace sky
{
  namespace
  {
    // RaceInfo.countdown registers every waypoint as a 35 unit proximity pot.
    constexpr float gate_radius = 35.f;

    // Map document pickup kinds, in the order of the track panel's KINDS table.
    enum Kind : int
    {
      ground_crystal,
      air_crystal,
      ground_boost,
      air_boost,
      ground_boost_2
    };

    struct Townsperson
    {
      const char* model;
      Vec3 position;
      float yaw;
      const char* clip;
      double frames;  // authored at 30 frames a second, looping
      double spawned; // callback delay after EnterOfflineWorld
    };

    // BigWorld.createEntity reads its direction as (roll, pitch, yaw), so the
    // value spawn_vendor passes under the name "roll" is the heading.
    constexpr Townsperson townspeople[]{
      {"console", {-160, 0, 360}, 0.f, "cycle_flippers", 269, .1},
      {"vendor", {-165, 0, 365}, 0.f, "anim_wallop_m_idleaction001", 927, .2},
      {"vendor", {-178, 0, 294}, 1.51f, "anim_wallop_m_idleaction001", 927, .3},
      {"vendor_human", {-179, 0, 301}, .76f, "idle001", 100, .3},
    };

    float loop_phase(const Townsperson& person, double time)
    {
      const double cycles = std::max(0., time - person.spawned) * 30. / person.frames;
      return static_cast<float>(cycles - std::floor(cycles));
    }

    Course circuit(const char* name, const char* space, int laps, Vec3 spawn, Vec3 first_turn, std::vector<Vec3> gates)
    {
      Course course;
      course.name = name;
      course.space = space;
      course.laps = laps;
      course.spawn = spawn;
      // The gate centre can be beside the road. Face down the opening straight, like the HUD arrow.
      course.yaw = std::atan2(first_turn.x - spawn.x, first_turn.z - spawn.z);
      course.radii.assign(gates.size(), gate_radius);
      course.gates = std::move(gates);
      return course;
    }
  } // namespace

  // RaceInfo._setup and spawncollectables. The first gate is the line: crossing
  // it opens lap one, and crossing it again after the others closes a lap.
  Course stock_course(int index)
  {
    if (index == 0)
    {
      Course course = circuit(
        "Tent City", "saharr_test_2", 2, {-185.164f, 10.043f, 443.093f}, saharrLine[1],
        {{-172.994f, 10.043f, 443.093f}, {-30.88f, 26.83f, 78.83f}, {-238.6f, 18.83f, 159.4f}}
      );
      // The script passes 90 radians as the first booster's heading.
      course.pickups = {
        {air_boost, {-100.66f, 14.09f, 448.30f}, 90.f},
        {ground_crystal, {183.80f, -16.16f, 257.47f}},
        {air_crystal, {-158.27f, 28.83f, 35.82f}},
        {air_boost, {-267.63f, 20.84f, 245.84f}}
      };
      return course;
    }
    if (index == 1)
      return circuit(
        "The Tunnels", "cave_track", 1, {-416, 5, 300}, caveLine[1],
        {{-428, 5, 300}, {447.441f, .797f, -75.214f}, {124.205f, 29.59f, 369.138f}}
      );
    return {};
  }

  // The lists console and the three shopkeepers, in script spawn order. Each
  // plays its idle loop from the moment it spawned.
  std::vector<Actor> town_actors(double time)
  {
    std::vector<Actor> actors;
    actors.reserve(std::size(townspeople));
    for (const auto& person : townspeople)
    {
      Actor actor;
      actor.model = person.model;
      actor.position = person.position;
      actor.yaw = person.yaw;
      actor.clip = person.clip;
      actor.phase = loop_phase(person, time);
      actors.push_back(std::move(actor));
    }
    return actors;
  }
} // namespace sky
