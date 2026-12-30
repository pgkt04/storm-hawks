#include "townsfolk.hpp"
#include "rivals.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <iterator>
#include <numbers>
#include <random>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

namespace sky
{
  namespace
  {
    constexpr double pi = std::numbers::pi;
    constexpr double clipRate = 30; // authored frames per second

    constexpr double strideLength = 1.4076; // walk001, metres per cycle
    constexpr double turnStride = pi / 2;   // turnleft001 and turnright001, radians per cycle
    constexpr double pace = 1.4, easing = 3.5;
    constexpr float bodyRadius = .36f, bodyHeight = 1.6f;
    constexpr float stepLimit = .6f;

    constexpr double noticeReach = 3, loseReach = 4.5, talkReach = 6.5, earshot = 12;
    constexpr double storey = 2.5;                   // further up or down is somewhere else
    constexpr double personRoom = .8, closest = .62; // between the centres of two people

    struct Stop
    {
      float x, z;
      bool rest = false;
    };

    // Routes keep half a metre clear of the tents. A loop closes from its last stop to its first.
    constexpr Stop plaza[] = {{-160, 376}, {-184, 378, true}, {-189, 367}, {-178, 356, true}, {-158, 356}, {-151, 362, true}, {-151, 375}};
    constexpr Stop street[] = {{-166, 351, true}, {-172, 342},       {-172, 331}, {-166.3f, 328.5f}, {-166.3f, 322},
                               {-171, 318},       {-172, 311, true}, {-174, 307}, {-174, 299, true}};
    constexpr Stop west[] = {{-200, 379, true}, {-200, 362}, {-198, 347}, {-195, 341, true}, {-180, 342}, {-179, 358, true}, {-191, 370}};
    constexpr Stop east[] = {{-148, 376, true}, {-147, 358}, {-148, 341, true}, {-162, 341}, {-163.5f, 355, true}};
    constexpr Stop north[] = {{-184, 384, true}, {-172, 384}, {-172, 377}, {-160, 383, true}, {-151, 380}, {-149, 366, true}};
    constexpr Stop market[] = {{-174, 310}, {-165, 310, true}, {-165, 302.5f}, {-173.5f, 302.5f, true}};

    // Behind the tents, away from anyone on foot.
    constexpr Vec3 backRoad[] = {{-188, 0, 404},    {-170, 0, 405},    {-140, 0, 404}, {-127, 0, 400},    {-121.5f, 0, 391},
                                 {-121.5f, 0, 383}, {-122, 0, 374},    {-117, 0, 363}, {-113, 0, 355},    {-118, 0, 348},
                                 {-125, 0, 353},    {-124.5f, 0, 364}, {-122, 0, 374}, {-121.5f, 0, 383}, {-121.5f, 0, 391},
                                 {-130, 0, 400},    {-150, 0, 403},    {-178, 0, 404}, {-192, 0, 405.5f}, {-206, 0, 401},
                                 {-216, 0, 397},    {-219, 0, 390},    {-212, 0, 385}, {-203, 0, 385},    {-198, 0, 392},
                                 {-194, 0, 397}};
    constexpr Vec3 flypast[] = {{-172, 30, 250}, {-172, 26, 330}, {-163, 28, 385}, {-140, 42, 408},
                                {-110, 48, 395}, {-95, 50, 340},  {-100, 48, 275}, {-130, 40, 240}};

    enum class Kind
    {
      human,
      wallop
    };

    struct Role
    {
      uint32_t racer; // who plays it when the field has that racer, 0 for townsfolk
      Kind kind;
      std::span<const Stop> route;
      bool loop;
      int start; // first stop of a route
      Stop place;
      double yaw;
      int group; // people who stand and talk together
    };

    Role stroller(uint32_t racer, std::span<const Stop> route, bool loop, int start)
    {
      return {racer, Kind::human, route, loop, start, route[start], 0, 0};
    }

    Role bystander(uint32_t racer, Stop place, Stop facing, int group = 0, Kind kind = Kind::human)
    {
      return {racer, kind, {}, false, 0, place, std::atan2(facing.x - place.x, facing.z - place.z), group};
    }

    std::vector<Role> cast()
    {
      constexpr Stop fire{-156, 370}, corner{-178, 362}, gate{-156, 337.5f}, console{-160, 360}, counter{-165, 365}, armoury{-178, 294};
      return {
        bystander(1, {-156.9f, 370.5f}, fire, 1),
        bystander(2, {-155.1f, 370.5f}, fire, 1),
        bystander(0, {-156, 369}, fire, 1),
        bystander(3, {-178.8f, 362.2f}, corner, 2),
        bystander(0, {-177.2f, 361.8f}, corner, 2),
        bystander(7, {-157.6f, 358.4f}, console),
        bystander(8, {-174.8f, 294.6f}, armoury),
        bystander(0, {-163, 367.2f}, counter),
        stroller(4, plaza, true, 0),
        stroller(0, street, false, 0),
        stroller(5, west, true, 1),
        stroller(6, east, false, 1),
        stroller(0, north, false, 0),
        stroller(0, market, true, 1),
        stroller(0, plaza, true, 3),
        bystander(0, {-152.5f, 384}, {-160, 372}, 0, Kind::wallop),
        bystander(0, {-164, 314.5f}, {-172, 314}, 0, Kind::wallop),
        bystander(0, {-155.2f, 337.9f}, gate, 3),
        bystander(0, {-156.8f, 337.1f}, gate, 3),
      };
    }

    struct Local
    {
      const char* name;
      Appearance look;
    };
    constexpr Local locals[] = {
      {"Hesta", {0, 1, 0, 12, 40, 21, 21, 140, 60}},     {"Tobin", {1, 1, 2, 62, 120, 38, 38, 96, 24}},
      {"Orrin", {1, 0, 0, 100, 90, 10, 10, 44, 200}},    {"Sefa", {0, 2, 1, 34, 170, 190, 190, 20, 110}},
      {"Dell", {1, 2, 0, 80, 60, 150, 150, 170, 90}},    {"Wick", {1, 1, 1, 4, 20, 60, 60, 120, 12}},
      {"Nessa", {0, 1, 2, 118, 210, 110, 110, 230, 70}}, {"Hollis", {1, 0, 1, 48, 140, 5, 5, 82, 150}},
      {"Pim", {0, 0, 2, 72, 100, 30, 30, 52, 180}},      {"Pella", {0, 2, 0, 20, 230, 225, 225, 105, 40}},
      {"Bastian", {1, 1, 0, 128, 75, 88, 88, 210, 130}}, {"Yuna", {0, 1, 1, 250, 50, 14, 14, 160, 215}},
      {"Garrick", {1, 2, 2, 56, 33, 48, 48, 30, 100}},   {"Lio", {1, 1, 2, 90, 190, 130, 130, 190, 48}},
      {"Tamsin", {0, 1, 0, 0, 15, 205, 205, 65, 235}},   {"Fenn", {1, 0, 2, 110, 155, 72, 72, 145, 5}},
      {"Isolde", {0, 2, 2, 40, 128, 170, 170, 15, 85}},  {"Brack", {1, 1, 1, 68, 200, 25, 25, 240, 160}},
      {"Merrit", {0, 1, 1, 26, 80, 99, 99, 75, 28}},     {"Joss", {1, 2, 1, 104, 240, 250, 250, 128, 190}},
    };
    constexpr const char* wallops[] = {"Grumbo", "Oolap"};
    constexpr uint32_t firstLocal = 101, firstWallop = 141, firstRider = 151;

    struct Anchor
    {
      float x, z;
      double room, core;
    };
    // The lists console and the shopkeepers of town_actors().
    constexpr Anchor fixtures[] = {{-160, 360, 1.5, 1.1}, {-165, 365, 1.4, 1}, {-178, 294, 1.4, 1}, {-179, 301, 1, .7}};

    struct Obstacle
    {
      double x, z, vx, vz;
      double room, core;
    };

    struct Person
    {
      uint32_t id = 0;
      std::string name;
      std::optional<Appearance> look;
      Role role{};
      Vec3 position{};
      double yaw = 0, heading = 0, speed = 0, spin = 0;
      std::string_view clip = "idle001";
      double phase = 0;
      std::string_view gesture;
      int stop = 0, way = 1;
      bool blocked = false, turning = false, wave = false;
      double owed = 0; // time not simulated yet
      double think_at = 0, rest_until = 0, act_at = 0;
      double nearest = 1e9, progress_at = 0; // how close to the next stop, and since when
      double near_for = 0, reaction = .5, attend_until = -1, ignore_until = -1, speak_until = -1;
    };

    struct Flyer
    {
      uint32_t id = 0;
      std::string name;
      Appearance look;
      std::vector<Vec3> path;
      size_t next = 1;
      bool turning = false;
      Rider body;
      double owed = 0;
      double nearest = 1e9, stalled = 0; // how close to the next point, and for how long no closer
    };

    struct Bubble
    {
      uint32_t speaker = 0;
      std::string text;
      double until = -1;
    };

    double wrap(double angle)
    {
      return std::remainder(angle, 2 * pi);
    }

    double apart(Vec3 a, Vec3 b)
    {
      return std::hypot(double(a.x) - b.x, double(a.z) - b.z);
    }

    bool level_with(Vec3 a, Vec3 b)
    {
      return std::abs(double(a.y) - b.y) < storey;
    }

    double clip_frames(std::string_view clip)
    {
      constexpr std::pair<std::string_view, double> lengths[] = {
        {"idle001", 100},
        {"wave001", 48},
        {"bowing001", 89},
        {"fistpump001", 50},
        {"idleaction001", 927},
        {"anim_wallop_m_idleaction001", 927},
        {"anim_wallop_m_idleshop001", 420}
      };
      return std::ranges::find(lengths, clip, &std::pair<std::string_view, double>::first)->second;
    }

    void pose(Person& p, std::string_view clip, double advance)
    {
      if (p.clip != clip)
      {
        p.clip = clip;
        p.phase = 0;
      }
      p.phase = std::fmod(p.phase + advance, 1.);
    }

    double line_time(const std::string& line)
    {
      return std::clamp(2.4 + .055 * line.size(), 3.5, 8.);
    }
  }

  struct Townsfolk::State
  {
    std::minstd_rand random{70};
    std::vector<Person> people;
    std::vector<Flyer> flyers;
    std::vector<Obstacle> obstacles; // people in order, then fixtures, then the player when on the ground
    Rider player;
    double now = 0;
    Bubble bubble;
    double chat_at = 0;
    uint32_t reply = 0; // who answers the line in the air
    int turns = 0;

    double roll(double low, double high)
    {
      return low + (high - low) * ((random() - 1) / 2147483646.);
    }

    void settle(const Collision& ground)
    {
      uint32_t local = 0, wallop = 0;
      for (const Role& role : cast())
      {
        Person p;
        p.role = role;
        const Racer* racer = role.racer ? find_racer(role.racer) : nullptr;
        if (role.kind == Kind::wallop)
        {
          p.id = firstWallop + wallop;
          p.name = wallops[wallop++];
          p.clip = "anim_wallop_m_idleaction001";
        }
        else if (racer)
        {
          p.id = racer->id;
          p.name = racer->name;
          p.look = racer->look;
        }
        else
        {
          p.id = firstLocal + local;
          p.name = locals[local].name;
          p.look = locals[local++].look;
        }
        p.stop = role.start;
        p.position = {role.place.x, 0, role.place.z};
        ground.floor(p.position, 3, 2, p.position.y);
        p.yaw = p.heading = role.yaw;
        p.phase = roll(0, 1);
        p.reaction = roll(.25, 1);
        p.act_at = now + roll(3, 16);
        p.progress_at = now;
        people.push_back(std::move(p));
      }
      add_flyer(local++, "bike", {std::begin(backRoad), std::end(backRoad)}, 0, ground);
      add_flyer(local++, "plane", {std::begin(flypast), std::end(flypast)}, 4, ground);
      std::vector<Vec3> circle;
      for (int i = 0; i < 12; ++i)
        circle.push_back({static_cast<float>(-174 + 68 * std::sin(i * pi / 6)), 48, static_cast<float>(334 + 68 * std::cos(i * pi / 6))});
      add_flyer(local++, "plane", std::move(circle), 0, ground);
      chat_at = now + roll(4, 9);
    }

    void add_flyer(uint32_t local, const char* vehicle, std::vector<Vec3> path, size_t start, const Collision& ground)
    {
      Flyer f;
      f.id = firstRider + static_cast<uint32_t>(flyers.size());
      f.name = locals[local].name;
      f.look = locals[local].look;
      f.path = std::move(path);
      f.body.vehicle = vehicle;
      f.next = start;
      launch(f, ground);
      flyers.push_back(std::move(f));
    }

    void launch(Flyer& f, const Collision& ground)
    {
      const Vec3 from = f.path[f.next];
      f.next = (f.next + 1) % f.path.size();
      const Vec3 to = f.path[f.next];
      f.body.position = from;
      float height;
      if (f.body.vehicle == "bike" && ground.floor(from, 4, 6, height))
        f.body.position.y = height + .5f;
      f.body.yaw = std::atan2(to.x - from.x, to.z - from.z);
      f.body.speed = f.body.vehicle == "bike" ? 10 : 25;
      f.body.vertical = f.body.pitch = f.body.roll = 0;
      f.nearest = 1e9;
      f.stalled = 0;
    }

    // The town floor is flat, so a player overhead is in nobody's way.
    void survey()
    {
      obstacles.clear();
      for (const Person& p : people)
      {
        const double extra = p.role.kind == Kind::wallop ? .55 : 0;
        obstacles.push_back(
          {p.position.x, p.position.z, p.speed * std::sin(p.yaw), p.speed * std::cos(p.yaw), personRoom + extra, closest + extra}
        );
      }
      for (const Anchor& a : fixtures)
        obstacles.push_back({a.x, a.z, 0, 0, a.room, a.core});
      if (std::abs(player.position.y) > storey)
        return;
      const double s = std::sin(player.yaw), c = std::cos(player.yaw), extra = player.vehicle == "avatar" ? 0 : .8;
      obstacles.push_back(
        {player.position.x, player.position.z, player.speed * s + player.side * c, player.speed * c - player.side * s,
         personRoom + .1 + extra, closest + extra}
      );
    }

    // Whether walking that way for the next two seconds keeps everybody's distance.
    bool open(const Person& p, size_t self, double yaw, const Collision& ground) const
    {
      constexpr double horizon = 1.8, probe = .7;
      const double s = std::sin(yaw), c = std::cos(yaw);
      for (size_t i = 0; i < obstacles.size(); ++i)
      {
        if (i == self)
          continue;
        const Obstacle& o = obstacles[i];
        const double x = o.x - p.position.x, z = o.z - p.position.z;
        if (x * x + z * z > 36)
          continue;
        const double vx = o.vx - pace * s, vz = o.vz - pace * c, v2 = vx * vx + vz * vz;
        const double t = v2 > 1e-6 ? std::min(horizon, -(x * vx + z * vz) / v2) : 0;
        if (t > 0 && std::hypot(x + vx * t, z + vz * t) < o.room)
          return false;
      }
      const Vec3 to{static_cast<float>(p.position.x + probe * s), p.position.y, static_cast<float>(p.position.z + probe * c)};
      const Vec3 reached = ground.move(p.position, to, bodyRadius, bodyHeight);
      return apart(reached, to) < .12;
    }

    void think(Person& p, size_t self, const Collision& ground)
    {
      const Stop& goal = p.role.route[p.stop];
      const double course = std::atan2(goal.x - p.position.x, goal.z - p.position.z);
      // Everyone gives way to the right first, so two walkers never mirror each other.
      for (const double offset : {0., .35, -.35, .7, -.7, 1.1, -1.1, 1.6, -1.6})
        if (open(p, self, course + offset, ground))
        {
          p.heading = wrap(course + offset);
          p.blocked = false;
          return;
        }
      p.blocked = true;
    }

    void next_stop(Person& p)
    {
      const int count = static_cast<int>(p.role.route.size());
      if (p.role.loop)
        p.stop = (p.stop + p.way + count) % count;
      else
      {
        if (p.stop + p.way < 0 || p.stop + p.way >= count)
          p.way = -p.way;
        p.stop += p.way;
      }
      p.nearest = 1e9;
      p.progress_at = now;
      p.think_at = now;
    }

    // Steps along the current heading. Feet are only ever as fast as the ground under them.
    void advance(Person& p, size_t self, double dt, double wanted, const Collision& ground)
    {
      p.speed += std::clamp(wanted - p.speed, -easing * dt, easing * dt);
      if (p.speed < .02)
      {
        p.speed = 0;
        return;
      }
      const double s = std::sin(p.yaw), c = std::cos(p.yaw), length = p.speed * dt;
      Vec3 to{static_cast<float>(p.position.x + length * s), p.position.y, static_cast<float>(p.position.z + length * c)};
      for (size_t i = 0; i < obstacles.size(); ++i)
      {
        const Obstacle& o = obstacles[i];
        const double before = std::hypot(o.x - p.position.x, o.z - p.position.z), after = std::hypot(o.x - to.x, o.z - to.z);
        if (i != self && after < o.core && after < before)
        {
          p.speed = 0;
          return;
        }
      }
      to = ground.move(p.position, to, bodyRadius, bodyHeight);
      float height;
      if (!ground.floor(to, stepLimit, stepLimit, height))
      {
        p.speed = 0;
        return;
      }
      to.y = height;
      const double moved = apart(p.position, to);
      p.position = to;
      p.speed = std::min(p.speed, moved / dt);
      obstacles[self].x = to.x;
      obstacles[self].z = to.z;
      obstacles[self].vx = p.speed * s;
      obstacles[self].vz = p.speed * c;
      pose(p, "walk001", moved / strideLength);
    }

    // Turns on the spot. True once settled on that yaw.
    bool face(Person& p, double yaw, double dt)
    {
      const double left = wrap(yaw - p.yaw);
      const bool wallop = p.role.kind == Kind::wallop;
      p.turning = std::abs(left) > (p.turning ? .02 : .3);
      if (!p.turning)
      {
        p.spin = 0;
        return true;
      }
      const double wanted = std::copysign(std::min(wallop ? 1. : 2.4, .25 + 4 * std::abs(left)), left);
      p.spin += std::clamp(wanted - p.spin, -9 * dt, 9 * dt);
      const double step = std::abs(p.spin * dt) > std::abs(left) ? left : p.spin * dt;
      p.yaw = wrap(p.yaw + step);
      if (!wallop)
        pose(p, step > 0 ? "turnright001" : "turnleft001", std::abs(step) / turnStride);
      return false;
    }

    void stand(Person& p, double dt)
    {
      if (p.role.kind == Kind::wallop)
      {
        const double next = p.phase + dt * clipRate / clip_frames(p.clip);
        if (next >= 1)
          pose(p, p.clip == "anim_wallop_m_idleaction001" ? "anim_wallop_m_idleshop001" : "anim_wallop_m_idleaction001", 0);
        else
          p.phase = next;
        return;
      }
      if (p.gesture.empty())
        return pose(p, "idle001", dt * clipRate / clip_frames("idle001"));
      if (p.clip != p.gesture)
        return pose(p, p.gesture, 0);
      p.phase += dt * clipRate / clip_frames(p.gesture);
      if (p.phase < 1)
        return;
      p.gesture = {};
      pose(p, "idle001", 0);
    }

    bool attending(const Person& p) const
    {
      return now < p.attend_until;
    }

    void notice(Person& p, double away, double dt)
    {
      if (attending(p))
      {
        if (away > loseReach && now > p.speak_until)
          p.attend_until = std::min(p.attend_until, now + .8);
        return;
      }
      const bool stopped =
        player.vehicle == "avatar" && std::abs(player.speed) + std::abs(player.side) < .3 && level_with(p.position, player.position);
      p.near_for = stopped && away < noticeReach ? p.near_for + dt : 0;
      if (p.near_for < p.reaction || now < p.ignore_until)
        return;
      p.attend_until = now + roll(6, 11);
      p.ignore_until = p.attend_until + 25;
      p.reaction = roll(.25, 1);
      p.wave = p.role.kind == Kind::human && roll(0, 1) < .4;
      if (p.gesture == "idleaction001")
        p.gesture = {};
    }

    void attend(Person& p, size_t self, double dt, const Collision& ground)
    {
      p.progress_at = p.think_at = now;
      if (p.speed > 0)
        return advance(p, self, dt, 0, ground);
      if (!p.gesture.empty())
        return stand(p, dt);
      const double x = double(player.position.x) - p.position.x, z = double(player.position.z) - p.position.z;
      const bool settled = std::hypot(x, z) < .2 || face(p, std::atan2(x, z), dt);
      if (settled && std::exchange(p.wave, false))
        p.gesture = "wave001";
      if (settled || p.role.kind == Kind::wallop)
        stand(p, dt);
    }

    void linger(Person& p, double dt)
    {
      if (!p.gesture.empty())
        return stand(p, dt);
      const bool settled = face(p, p.role.yaw, dt);
      if (settled && p.role.kind == Kind::human && now >= p.act_at)
      {
        constexpr std::string_view gestures[] = {"idleaction001", "fistpump001", "bowing001", "wave001", "idleaction001"};
        const int choices = p.role.group ? 5 : 1; // people on their own only shift about
        p.gesture = gestures[static_cast<int>(roll(0, choices - .001))];
        p.act_at = now + clip_frames(p.gesture) / clipRate + roll(5, 18);
      }
      if (settled || p.role.kind == Kind::wallop)
        stand(p, dt);
    }

    void stroll(Person& p, size_t self, double dt, const Collision& ground)
    {
      if (!p.gesture.empty())
        return stand(p, dt);
      const Stop& goal = p.role.route[p.stop];
      const double left = std::hypot(goal.x - p.position.x, goal.z - p.position.z);
      if (now < p.rest_until)
      {
        p.progress_at = now;
        if (p.speed > 0)
          return advance(p, self, dt, 0, ground);
        return stand(p, dt);
      }
      if (left < .6)
      {
        if (goal.rest)
          p.rest_until = now + roll(3, 9);
        next_stop(p);
        return p.speed > 0 ? advance(p, self, dt, goal.rest ? 0 : pace, ground) : stand(p, dt);
      }
      if (left < p.nearest - .3)
      {
        p.nearest = left;
        p.progress_at = now;
      }
      else if (now - p.progress_at > 7)
      {
        p.way = -p.way;
        next_stop(p);
      }
      if (now >= p.think_at)
      {
        think(p, self, ground);
        p.think_at = now + .18;
      }
      const double off = wrap(p.heading - p.yaw);
      if (p.speed == 0 && (p.turning || std::abs(off) > .5))
      {
        if (!face(p, p.heading, dt))
          return;
      }
      p.turning = false;
      const double wanted = p.blocked || std::abs(off) > 1.2 ? 0 : pace * std::max(.45, std::cos(off));
      const double bend = std::clamp(off * 4, -2., 2.);
      p.spin += std::clamp(bend - p.spin, -9 * dt, 9 * dt);
      if (p.speed > 0)
        p.yaw = wrap(p.yaw + p.spin * dt);
      advance(p, self, dt, wanted, ground);
      if (p.speed == 0)
        stand(p, dt);
    }

    void live(Person& p, size_t self, double dt, const Collision& ground)
    {
      notice(p, apart(p.position, player.position), dt);
      if (attending(p))
        attend(p, self, dt, ground);
      else if (p.role.route.empty())
        linger(p, dt);
      else
        stroll(p, self, dt, ground);
    }

    void fly(Flyer& f, double dt, const Collision& ground)
    {
      Rider& body = f.body;
      const bool plane = body.vehicle == "plane";
      const double left = apart(body.position, f.path[f.next]);
      f.stalled += dt;
      if (left < f.nearest - .5)
      {
        f.nearest = left;
        f.stalled = 0;
      }
      if (left < (plane ? 22 : 6))
      {
        f.next = (f.next + 1) % f.path.size();
        f.nearest = 1e9;
      }
      const Vec3 goal = f.path[f.next];
      const double off = wrap(std::atan2(goal.x - body.position.x, goal.z - body.position.z) - body.yaw);
      const double agility = plane ? .8 : 1.6;
      f.turning = std::abs(off) > (f.turning ? .015 : .07); // a lean that flickers looks broken
      double rate = !f.turning ? 0 : std::clamp(off * (plane ? 1.6 : 2.5), -agility, agility);
      const double x = double(player.position.x) - body.position.x, z = double(player.position.z) - body.position.z;
      const double s = std::sin(body.yaw), c = std::cos(body.yaw), ahead = x * s + z * c, side = x * c - z * s;
      if (ahead > 0 && ahead < (plane ? 30 : 13) && std::abs(side) < 2.5 && std::abs(player.position.y - body.position.y) < 6)
        rate = side > 0 ? -agility / 2 : agility / 2;
      // The controllers normalise the stick, and a plane idles along when it is pulled back. A bike has
      // no slow gear: feathering its throttle keeps it near twelve metres a second, half that in bends.
      const double stick = plane || body.throttle > (std::abs(off) > .4 ? .4 : 1.1) ? -1 : 1;
      double bite = 1.8;
      if (!plane)
      {
        const double throttle = stick > 0 ? body.throttle + (2.5 - body.throttle) * .2 : body.throttle - .625;
        bite = 1.6 * (3.6 - 3 * throttle * throttle / 6.25);
      }
      const double rudder = std::clamp(rate / bite, -.85, .85);
      const double climb = plane ? std::clamp((goal.y - body.position.y) * .04, -.3, .3) : 0;
      const Input input{dt, rudder / std::sqrt(1 - rudder * rudder), stick, climb, false, 0, 0};
      if (!ride(body, &ground, now, input) || f.stalled > 5)
        launch(f, ground);
    }

    Person* find(uint32_t id)
    {
      const auto found = std::ranges::find(people, id, &Person::id);
      return found == people.end() ? nullptr : &*found;
    }

    bool can_chat(const Person& p) const
    {
      return p.role.group && !attending(p) && p.speed == 0 && apart(p.position, player.position) < earshot;
    }

    void say(Person& p, std::string line)
    {
      bubble = {p.id, std::move(line), 0};
      bubble.until = now + line_time(bubble.text);
    }

    void chat()
    {
      if (now < bubble.until || now < chat_at)
        return;
      if (reply)
      {
        Person* p = find(std::exchange(reply, 0));
        chat_at = now + roll(12, 26);
        if (can_chat(*p))
          say(*p, npc_line(p->id, ++turns));
        return;
      }
      chat_at = now + roll(1, 3);
      const size_t first = static_cast<size_t>(roll(0, double(people.size()) - .001));
      if (!can_chat(people[first]))
        return;
      for (size_t i = 1; i < people.size(); ++i)
      {
        const Person& other = people[(first + i) % people.size()];
        if (other.role.group != people[first].role.group || !can_chat(other))
          continue;
        reply = other.id;
        say(people[first], npc_line(people[first].id, ++turns));
        chat_at = bubble.until + .6;
        return;
      }
    }
  };

  void Townsfolk::update(double now, double dt, const Collision& ground, const Rider& player)
  {
    if (dt <= 0)
      return;
    const bool fresh = !m_state;
    if (fresh)
      m_state = std::make_shared<State>();
    State& s = *m_state;
    s.now = now;
    s.player = player;
    if (fresh)
      s.settle(ground);
    s.survey();
    for (size_t i = 0; i < s.people.size(); ++i)
    {
      Person& p = s.people[i];
      const double away = apart(p.position, player.position);
      p.owed += dt;
      if (p.owed < (away < 45 ? 0 : away < 100 ? .05 : .2))
        continue;
      s.live(p, i, std::min(std::exchange(p.owed, 0), .25), ground);
    }
    for (Flyer& f : s.flyers)
    {
      f.owed += dt;
      if (f.owed >= (apart(f.body.position, player.position) < 200 ? 0 : .03))
        s.fly(f, std::min(std::exchange(f.owed, 0), .1), ground);
    }
    s.chat();
  }

  void Townsfolk::frame(Frame& f) const
  {
    if (!m_state)
      return;
    const State& s = *m_state;
    f.actors.reserve(f.actors.size() + s.people.size() + s.flyers.size() + 1);
    for (const Person& p : s.people)
    {
      Actor actor;
      actor.model = p.role.kind == Kind::wallop ? "vendor" : "avatar";
      actor.position = p.position;
      actor.yaw = static_cast<float>(p.yaw);
      actor.clip = p.clip;
      actor.phase = static_cast<float>(p.phase);
      actor.id = p.id;
      actor.look = p.look;
      actor.name = p.name;
      if (s.bubble.speaker == p.id && s.now < s.bubble.until)
        actor.says = s.bubble.text;
      f.actors.push_back(std::move(actor));
    }
    for (const Flyer& flyer : s.flyers)
    {
      Actor actor = mounted_actor(flyer.body, s.now);
      actor.id = flyer.id;
      actor.look = flyer.look;
      actor.name = flyer.name;
      f.actors.push_back(std::move(actor));
    }
  }

  bool Townsfolk::talk(uint32_t id, std::string line, double now)
  {
    if (!m_state)
      return false;
    State& s = *m_state;
    Person* p = s.find(id);
    if (!p || apart(p->position, s.player.position) > talkReach || !level_with(p->position, s.player.position))
      return false;
    s.now = now;
    s.reply = 0;
    s.say(*p, std::move(line));
    s.chat_at = s.bubble.until + s.roll(8, 16);
    p->gesture = {};
    p->wave = false;
    p->speak_until = s.bubble.until;
    p->attend_until = s.bubble.until + 2;
    p->ignore_until = p->attend_until + 20;
    return true;
  }

  void Townsfolk::reset()
  {
    m_state.reset();
  }
}
