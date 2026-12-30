#include "rivals.hpp"
#include "route.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <iterator>
#include <numbers>

namespace sky
{
  namespace
  {
    constexpr double pi = std::numbers::pi;
    constexpr double spacing = 4; // metres between path nodes, about
    // What ride() makes of full stick.
    constexpr double plane_rate = 1.8, bike_rate = 1.6, plane_top = 47.25, plane_idle = 27, bike_top = 33.75;
    constexpr double full_throttle = 2.5, throttle_step = .625;
    constexpr double boost_reach = 5, crystal_reach = 4, boost_length = 1.5; // as for the player

    struct Node
    {
      double x, y, z, yaw, bend; // bend in radians per metre, positive to the right
    };

    // Smooth road a bike can hold, in metres along the lap. One may run through the lap's end.
    struct Road
    {
      double from, to;
    };
    constexpr Road saharr_roads[]{{1100, 160}};
    constexpr Road cave_roads[]{{5940, 590}, {2036, 2560}, {2700, 3356}, {4546, 5366}};

    std::span<const Road> roads(int track)
    {
      if (track == 1)
        return cave_roads;
      return saharr_roads;
    }

    // Where there is one safe line and no room for a lane beside it.
    constexpr Road cave_squeezes[]{{1545, 1690}, {5920, 6070}};

    // Low tunnels, wide enough for two.
    constexpr Road cave_tunnels[]{{1130, 1245}, {3390, 3735}, {4110, 4300}};

    // The road line with the places a plane has to thread put in: past the rockfall over the pit,
    // then under the beam and between the props of the starting straight.
    std::vector<Vec3> corners_of(int track)
    {
      const auto line = ridingLine(track == 1);
      // The first point is where the pilot starts; the lap closes on the second.
      std::vector<Vec3> corners(line.begin() + 1, line.end());
      if (track != 1)
        return corners;
      const auto pit = std::ranges::find_if(corners, [](Vec3 p) { return p.x == 102 && p.z == -56; });
      corners.insert(
        pit, {{-30, 15, -57}, {-4, 15.1f, -58.6f}, {4, 16.3f, -62.2f}, {24, 15.5f, -62.2f}, {56, 15.1f, -60}, {84, 15, -57.8f}}
      );
      corners.pop_back();
      corners.insert(corners.end(), {{-413, 16, 325}, {-416, 14.5f, 300}, {-418.3f, 14, 262}, {-418.3f, 14, 200}});
      return corners;
    }

    struct Circuit
    {
      std::vector<Node> nodes;
      double step = spacing, length = 0;

      Circuit(const std::vector<Vec3>& corners, int smoothing)
      {
        std::vector<double> along{0};
        for (size_t i = 0; i < corners.size(); ++i)
        {
          const Vec3 a = corners[i], b = corners[(i + 1) % corners.size()];
          along.push_back(along.back() + std::hypot(b.x - a.x, b.z - a.z));
        }
        length = along.back();
        const auto count = static_cast<size_t>(length / spacing);
        step = length / static_cast<double>(count);
        nodes.resize(count);
        size_t leg = 0;
        for (size_t i = 0; i < count; ++i)
        {
          const double at = static_cast<double>(i) * step;
          while (at >= along[leg + 1])
            ++leg;
          const double t = (at - along[leg]) / (along[leg + 1] - along[leg]);
          const Vec3 a = corners[leg], b = corners[(leg + 1) % corners.size()];
          nodes[i] = {std::lerp(a.x, b.x, t), std::lerp(a.y, b.y, t), std::lerp(a.z, b.z, t), 0, 0};
        }
        for (int pass = 0; pass < smoothing; ++pass)
        {
          const auto old = nodes;
          for (size_t i = 0; i < count; ++i)
          {
            const Node &a = old[(i + count - 1) % count], &b = old[i], &c = old[(i + 1) % count];
            nodes[i].x = (a.x + 2 * b.x + c.x) / 4;
            nodes[i].y = (a.y + 2 * b.y + c.y) / 4;
            nodes[i].z = (a.z + 2 * b.z + c.z) / 4;
          }
        }
        for (size_t i = 0; i < count; ++i)
        {
          const Node &a = nodes[(i + count - 1) % count], &b = nodes[(i + 1) % count];
          nodes[i].yaw = std::atan2(b.x - a.x, b.z - a.z);
        }
        for (size_t i = 0; i < count; ++i)
          nodes[i].bend = std::remainder(nodes[(i + 1) % count].yaw - nodes[(i + count - 1) % count].yaw, 2 * pi) / (2 * step);
      }

      double wrap(double at) const
      {
        at = std::fmod(at, length);
        return at < 0 ? at + length : at;
      }

      const Node& near(double at) const
      {
        return nodes[static_cast<size_t>(wrap(at) / step) % nodes.size()];
      }

      Node sample(double at) const
      {
        const double place = wrap(at) / step;
        const auto i = static_cast<size_t>(place) % nodes.size();
        const double t = place - std::floor(place);
        const Node &a = nodes[i], &b = nodes[(i + 1) % nodes.size()];
        return {
          std::lerp(a.x, b.x, t), std::lerp(a.y, b.y, t), std::lerp(a.z, b.z, t), a.yaw + t * std::remainder(b.yaw - a.yaw, 2 * pi),
          std::lerp(a.bend, b.bend, t)
        };
      }

      // Searches only around the last place, so a tunnel crossing above never steals a rider.
      double nearest(double from, double back, double ahead, const Vec3& p) const
      {
        double best = 1e30, found = from;
        for (double at = from - back; at <= from + ahead; at += step)
        {
          const Node& n = near(at);
          const double dx = p.x - n.x, dz = p.z - n.z, d = dx * dx + dz * dz;
          if (d < best)
          {
            best = d;
            found = std::floor(wrap(at) / step) * step + dx * std::sin(n.yaw) + dz * std::cos(n.yaw);
          }
        }
        return wrap(found);
      }
    };

    const Circuit& circuit(int track)
    {
      // The desert is wide enough for sweeping bends, the mine is not.
      static const std::array<Circuit, 2> all{Circuit(corners_of(0), 20), Circuit(corners_of(1), 12)};
      return all[track == 1];
    }

    // A repeatable number in 0..1 for one decision of one racer.
    double chance(uint32_t seed, uint32_t what)
    {
      uint32_t x = seed * 0x9e3779b9u ^ (what + 1) * 0x85ebca6bu;
      x = (x ^ x >> 15) * 0x2c1b3c6du;
      x = (x ^ x >> 12) * 0x297a2d39u;
      return (x ^ x >> 15) / 4294967296.;
    }

    double cruise(RivalLevel level, double skill)
    {
      switch (level)
      {
        case RivalLevel::easy:
          return std::lerp(30.5, 36.8, skill);
        case RivalLevel::hard:
          return std::lerp(41.5, 51., skill);
        default:
          return std::lerp(36., 46.4, skill);
      }
    }

    bool within(std::span<const Road> list, double at)
    {
      return std::ranges::any_of(list, [=](const Road& road) { return at >= road.from && at <= road.to; });
    }

    double ease(double value, double goal, double rate, double dt)
    {
      return value + (goal - value) * (1 - std::exp(-rate * dt));
    }
  }

  RivalDriver::RivalDriver(const Racer& racer, int track, Vec3 start, float yaw, RivalLevel level, uint32_t seed)
      : m_racer(&racer), m_track(track), m_seed(seed ^ racer.id * 0x01000193u)
  {
    m_rider.position = m_rider.safe = start;
    m_rider.yaw = yaw;
    m_rider.vehicle = "bike";
    const Circuit& path = circuit(track);
    m_place = path.nearest(0, 80, 80, start);
    m_best = m_place;
    m_pace = cruise(level, racer.skill) * (1 + .03 * (chance(m_seed, 1) - .5));
    m_nerve = std::clamp(racer.daring + (level == RivalLevel::hard ? .2 : level == RivalLevel::easy ? -.2 : 0), 0., 1.);
    m_flair = (level == RivalLevel::hard ? .4 : .25) + .7 * racer.skill;
    m_phase = 2 * pi * chance(m_seed, 2);
    for (const Pickup& pickup : stock_course(track).pickups)
    {
      const Vec3 at = pickup.position;
      const double place = path.nearest(0, 0, path.length, at);
      const Node n = path.sample(place);
      const double across = (at.x - n.x) * std::cos(n.yaw) - (at.z - n.z) * std::sin(n.yaw);
      if (std::abs(across) < 14 && std::abs(at.y - n.y) < 10)
        m_prizes.push_back({at, pickup.kind == 0 || pickup.kind == 1, place, across});
    }
  }

  bool RivalDriver::on_road(double ahead) const
  {
    const Circuit& path = circuit(m_track);
    const double at = path.wrap(m_place + ahead);
    const auto all = roads(m_track);
    for (size_t i = 0; i < all.size(); ++i)
    {
      const auto [from, to] = all[i];
      const bool across = from > to;
      if (across ? at < from && at > to : at < from || at > to)
        continue;
      const int visit = m_lap + (at < m_place - path.length / 2) + (across && at >= from);
      // Quick pilots fly; the careful ones trust the road more often.
      const auto choice = static_cast<uint32_t>(16 + 8 * visit + i);
      return chance(m_seed, choice) > m_flair;
    }
    return false;
  }

  double RivalDriver::corner_speed(double reach, double rate) const
  {
    const Circuit& path = circuit(m_track);
    const double grip = rate * std::lerp(.65, 1., m_nerve), braking = std::lerp(22., 38., m_nerve);
    double limit = 1e6;
    for (double d = 0; d < reach; d += path.step)
    {
      const double bend = std::abs(path.near(m_place + d).bend);
      const double safe = grip / std::max(bend, 1e-4);
      limit = std::min(limit, std::sqrt(safe * safe + 2 * braking * d));
    }
    return limit;
  }

  // A boost or crystal close enough ahead to be worth leaving the lane for.
  const RivalDriver::Prize* RivalDriver::tempting(double now, double lead) const
  {
    const Circuit& path = circuit(m_track);
    for (const Prize& prize : m_prizes)
    {
      const double ahead = std::remainder(prize.place - m_place, path.length);
      if (ahead < 0 || ahead > lead + 45 || now < prize.taken + 10)
        continue;
      const auto choice = static_cast<uint32_t>(1000 + 8 * m_lap + (&prize - m_prizes.data()));
      if (chance(m_seed, choice) < m_flair + .1)
        return &prize;
    }
    return nullptr;
  }

  void RivalDriver::collect(double now)
  {
    for (Prize& prize : m_prizes)
    {
      const Vec3 &a = prize.position, &b = m_rider.position;
      const double distance = std::hypot(a.x - b.x, a.y - b.y, a.z - b.z);
      if (distance > (prize.crystal ? crystal_reach : boost_reach) || now < prize.taken + 10)
        continue;
      prize.taken = now;
      if (prize.crystal)
        ++m_held;
      else
        boost(now);
    }
  }

  void RivalDriver::boost(double now)
  {
    m_rider.boosting = true;
    m_rider.boost_until = now + boost_length;
    m_boosted = now;
  }

  void RivalDriver::recover(double now, const Collision& ground)
  {
    const Circuit& path = circuit(m_track);
    // Each further rescue in a row starts beyond the spot that held the last one.
    m_rescues = now - m_rescued < 12 ? m_rescues + 1 : 0;
    m_rescued = now;
    for (double ahead = 6. * m_rescues; ahead < 400; ahead += path.step)
    {
      const Node n = path.sample(m_place + ahead);
      Vec3 at{static_cast<float>(n.x), static_cast<float>(n.y), static_cast<float>(n.z)};
      float floor = 0;
      if (!ground.floor(at, 45, 1, floor))
        continue;
      at.y = floor + .5f;
      m_rider.position = m_rider.safe = at;
      m_rider.yaw = n.yaw;
      m_place = path.wrap(m_place + ahead);
      break;
    }
    m_rider.vehicle = "bike";
    m_rider.speed = m_rider.vertical = m_rider.side = m_rider.steer = m_rider.pitch = m_rider.roll = 0;
    m_rider.throttle = m_rider.drive_x = m_rider.drive_z = 0;
    m_rider.transform_until = m_rider.boost_until = 0;
    m_rider.boosting = false;
    m_rider.grounded = true;
    m_offset = m_dodge = 0;
    m_lean = 0;
    m_best = m_place;
    m_idle = 0;
  }

  // The lean clip follows the sign of the stick, so a side is kept for a moment once taken.
  double RivalDriver::settle(double stick, double dt)
  {
    m_leaning += dt;
    const double size = std::abs(stick);
    const int side = size < (m_lean ? .02 : .09) ? 0 : stick < 0 ? -1 : 1;
    if (side != m_lean && (m_leaning > .35 || size > .4))
    {
      m_lean = m_lean && side ? 0 : side;
      m_leaning = 0;
    }
    if (!m_lean)
      return 0;
    return m_lean * std::max(.01, m_lean * stick);
  }

  void RivalDriver::update(double now, double dt, const Collision& ground, std::span<const Vec3> others)
  {
    if (!(dt > 0))
      return;
    const Circuit& path = circuit(m_track);
    Rider& r = m_rider;
    const double before = m_place;
    m_place = path.nearest(m_place, 12, 12 + 2 * r.speed * dt, r.position);
    if (m_place < before - path.length / 2)
      ++m_lap;
    m_clock += dt;

    const double gained = std::remainder(m_place - m_best, path.length);
    m_idle += dt;
    if (gained > 3)
    {
      m_best = m_place;
      m_idle = 0;
    }
    const Node here = path.sample(m_place);
    const double astray = std::hypot(r.position.x - here.x, r.position.z - here.z);
    if (m_idle > 2.5 || astray > 45 || r.position.y < here.y - 50)
      recover(now, ground);

    const bool flying = r.vehicle == "plane", folding = r.transform_until > 0;
    const double sine = std::sin(r.yaw), cosine = std::cos(r.yaw);

    // Everyone near enough to touch pushes the line sideways.
    double dodge = 0, queue = 1e6;
    for (const Vec3& other : others)
    {
      const double dx = other.x - r.position.x, dz = other.z - r.position.z;
      const double along = dx * sine + dz * cosine, across = dx * cosine - dz * sine;
      if (along < -4 || along > 18 || std::abs(across) > 4 || std::abs(other.y - r.position.y) > 5)
        continue;
      const double away = std::abs(across) < .2 ? (m_racer->lane < 0 ? -1 : 1) : across > 0 ? -1 : 1;
      dodge += away * (4.5 - std::abs(across)) * std::min(1., 1.3 - along / 18);
      if (along > .2 && along < 7 && std::abs(across) < 1.4)
        queue = std::max(plane_idle, r.speed - 4);
    }
    m_dodge = ease(m_dodge, std::clamp(dodge, -5., 5.), 4, dt);

    const double lead = std::clamp(.42 * r.speed, 8., 24.);
    const Node goal = path.sample(m_place + lead);
    const double right_x = std::cos(goal.yaw), right_z = -std::sin(goal.yaw);
    const double inside = std::clamp(goal.bend * 40, -1., 1.) * (m_track == 1 ? 4 : 7) * m_nerve;
    const double weave = (1.1 - .6 * m_racer->skill) * std::sin(m_clock * .7 + m_phase);
    double offset = m_racer->lane + inside + weave + m_dodge;
    const Prize* prize = tempting(now, lead);
    if (prize)
      offset = prize->across;
    const bool squeeze = m_track == 1 && within(cave_squeezes, path.wrap(m_place + .5 * lead));
    if (squeeze)
      offset = 0;
    else if (m_track == 1 && within(cave_tunnels, path.wrap(m_place + lead)))
      offset = std::clamp(offset, -1.2, 1.2);
    if (std::abs(offset) > .1)
    {
      constexpr double shoulder = 1.6;
      const double side = offset < 0 ? -1 : 1, reach = std::abs(offset) + shoulder;
      const Vec3 from{static_cast<float>(goal.x), static_cast<float>(flying ? goal.y + .6 : r.position.y + .8), static_cast<float>(goal.z)};
      const Vec3 to{static_cast<float>(goal.x + side * reach * right_x), from.y, static_cast<float>(goal.z + side * reach * right_z)};
      float room = 0;
      if (ground.ray(from, to, room))
        offset = side * std::max(0., room - shoulder);
    }
    m_offset = ease(m_offset, offset, squeeze ? 6 : 3, dt);

    const double aim_x = goal.x + m_offset * right_x - r.position.x, aim_z = goal.z + m_offset * right_z - r.position.z;
    const double error = std::remainder(std::atan2(aim_x, aim_z) - r.yaw, 2 * pi);
    const double swing = std::abs(error) > pi / 2 ? std::copysign(1., error) : std::sin(error);
    const double rate = 2 * std::max(r.speed, 8.) * swing / std::max(4., std::hypot(aim_x, aim_z));

    const double corner = corner_speed(110, flying ? plane_rate : .96);
    const double wanted = std::min({m_pace * (1 + .02 * std::sin(m_clock * .23 + 2 * m_phase)), corner, queue});
    if (r.speed < wanted - .4)
      m_push = true;
    else if (r.speed > wanted + .4)
      m_push = false;
    if (wanted >= (flying ? plane_top : bike_top))
      m_push = true;

    Input input{dt, 0, 0, 0, false, 0, 0};
    double stick = rate / plane_rate;
    if (!flying)
    {
      const double throttle =
        m_push ? r.throttle + (full_throttle - std::max(0., r.throttle)) * .2 : std::max(0., r.throttle - throttle_step);
      const double grip = std::clamp(throttle, 0., full_throttle) / full_throttle;
      stick = rate / (bike_rate * (.6 + 3 * (1 - grip * grip)));
    }
    input.turn = settle(std::clamp(stick, -1., 1.), dt);
    // The controllers normalise the stick, so the forward part completes the circle.
    const double forward = std::sqrt(std::max(0., 1 - input.turn * input.turn));
    if (m_push)
      input.forward = forward;
    else if (input.turn != 0)
      input.forward = -std::max(.01, forward);

    const double sight = std::clamp(.3 * r.speed, 6., 14.);
    const Node rise = path.sample(m_place + sight);
    double height = prize ? std::max(rise.y - 6, prize->position.y + 1.) : rise.y;
    const bool road = on_road(20) && on_road(.6 * r.speed + 45);
    float floor = 0;
    const bool land = flying && road && ground.floor(r.position, 60, 1, floor);
    if (land)
      height = floor + 1.5;
    if (flying)
      input.pitch = std::clamp((height - r.position.y) / (sight + 6) * 1.1, -.75, .75);

    if (!folding && std::abs(error) < .5)
    {
      if (land && r.position.y - floor < 5 && now - m_folded > 2)
      {
        begin_transform(r, now);
        m_folded = now;
      }
      else if (!flying && !(on_road(5) && on_road(.6 * r.speed + 5)) && m_clock > .6 + 1.4 * chance(m_seed, 3))
      {
        begin_transform(r, now);
        m_folded = now;
      }
    }
    if (!folding)
    {
      collect(now);
      if (m_held && now - m_boosted > 6 && !m_lean && std::abs(error) < .1 && corner > 60)
      {
        --m_held;
        boost(now);
      }
    }
    if (!ride(r, &ground, now, input))
      recover(now, ground);
  }
}
