#include "rivals.hpp"
#include "route.hpp"
#include "session.hpp"
#include "triggers.hpp"
#include <algorithm>
#include <cmath>
#include <numeric>
#include <random>
#include <tuple>

namespace sky
{
  namespace
  {
    constexpr size_t crowd = 5;
    constexpr double go = 3;       // Trial::clock to "Go!", when the player is unlocked
    constexpr double timing = 4.5; // Trial::clock to the zero of every final time

    constexpr Racer field[]{
      {1, "Rook", {1, 0, 1, 30, 105, 60, 60, 75, 90}, .8, .7, -3},      {2, "Juniper", {0, 1, 2, 0, 165, 80, 80, 30, 140}, .7, .4, 3},
      {3, "Dunstan", {1, 2, 0, 15, 120, 0, 0, 195, 45}, .35, .2, -1},   {4, "Nyla", {0, 0, 1, 85, 230, 55, 55, 120, 210}, .9, .55, 1.5},
      {5, "Tolly", {1, 1, 2, 0, 150, 100, 100, 180, 105}, .25, .9, -2}, {6, "Ember", {0, 2, 0, 60, 135, 218, 218, 48, 225}, .6, .8, 2.25},
      {7, "Corwin", {1, 2, 1, 95, 240, 45, 45, 108, 75}, .5, .1, .5},   {8, "Zuri", {0, 1, 1, 240, 90, 170, 170, 210, 60}, .95, .65, -3.5},
    };

    // Metres right of and behind the player. The cave is nine metres wide, and the camera needs the middle.
    struct Slot
    {
      float right, back;
    };
    constexpr Slot grid[crowd]{{3.8f, 0}, {-3.8f, 0}, {3.8f, 7}, {-3.8f, 7}, {3.8f, 14}};

    double wrapped(double value, double length)
    {
      const double rest = std::fmod(value, length);
      return rest < 0 ? rest + length : rest;
    }

    // Distances along the road, since the gates of the mine are far shorter apart through rock.
    class Route
    {
    public:
      Route(const Course& course, int track) : m_line(ridingLine(track == 1))
      {
        // The last point overlaps the first; the loop closes from the one before.
        m_line = m_line.first(m_line.size() - 1);
        for (size_t i = 0; i < m_line.size(); ++i)
        {
          m_along.push_back(m_length);
          m_length += flat(m_line[i], m_line[(i + 1) % m_line.size()]);
        }
        for (const Vec3& gate : course.gates)
          m_gates.push_back(locate(gate));
      }

      double length() const
      {
        return m_length;
      }

      // From the line to the gate that follows this many passed ones.
      double reach(int passed) const
      {
        const int count = static_cast<int>(m_gates.size());
        return passed / count * m_length + wrapped(m_gates[passed % count] - m_gates[0], m_length);
      }

      double remaining(const Vec3& at, int target) const
      {
        constexpr double slack = 60; // a gate counts from its rim, before its centre
        const size_t count = m_gates.size();
        const double ahead = wrapped(m_gates[target] - locate(at), m_length);
        const double leg = count > 1 ? wrapped(m_gates[target] - m_gates[(target + count - 1) % count], m_length) : m_length;
        return ahead > leg + slack ? std::min(ahead, m_length - ahead) : ahead;
      }

    private:
      static double flat(const Vec3& a, const Vec3& b)
      {
        return std::hypot(b.x - a.x, b.z - a.z);
      }

      double locate(const Vec3& at) const
      {
        double best = std::numeric_limits<double>::max(), along = 0;
        for (size_t i = 0; i < m_line.size(); ++i)
        {
          const Vec3 &a = m_line[i], &b = m_line[(i + 1) % m_line.size()];
          const double x = b.x - a.x, z = b.z - a.z, length = flat(a, b);
          if (length == 0)
            continue;
          const double part = std::clamp(((at.x - a.x) * x + (at.z - a.z) * z) / (length * length), 0., 1.);
          const double off = std::hypot(at.x - a.x - part * x, at.z - a.z - part * z);
          if (off < best)
          {
            best = off;
            along = m_along[i] + part * length;
          }
        }
        return along;
      }

      std::span<const Vec3> m_line;
      std::vector<double> m_along, m_gates;
      double m_length = 0;
    };

    enum class Status
    {
      finished,
      racing,
      out
    };

    struct Entrant
    {
      const Racer* racer = nullptr; // none for the player
      std::optional<RivalDriver> driver;
      Status status = Status::racing;
      int target = 0, laps = -1; // counted as in Trial
      double time = -1;
      float instant = -1; // when within its step a rival crossed the line; the player wins a tie
      double remaining = 0;

      int passed(int gates) const
      {
        return laps < 0 ? 0 : laps * gates + (target ? target : gates);
      }
    };
  }

  std::span<const Racer> racers()
  {
    return field;
  }

  const Racer* find_racer(uint32_t id)
  {
    const auto found = std::ranges::find(field, id, &Racer::id);
    return found == std::end(field) ? nullptr : &*found;
  }

  std::vector<Crossing> gates_crossed(const Course& course, const Vec3& from, const Vec3& to, bool fresh)
  {
    std::vector<Crossing> edges;
    const Vec3 start = fresh ? to : from;
    for (size_t i = 0; i < course.gates.size(); ++i)
    {
      const Vec3& centre = course.gates[i];
      const float radius = course.radii[i];
      const bool was_inside = !fresh && sweep_sphere(start, start, centre, radius, false).inside;
      const Sweep sweep = sweep_sphere(start, to, centre, radius, was_inside);
      if (sweep.entered)
        edges.push_back({sweep.enter, i, false});
      if (sweep.left)
        edges.push_back({sweep.leave, i, true});
    }
    std::ranges::sort(edges, {}, [](const Crossing& edge) { return std::tie(edge.at, edge.gate, edge.leaves); });
    return edges;
  }

  struct Rivals::State
  {
    Course course;
    Route route;
    int track;
    RivalLevel level;
    uint32_t seed;
    std::vector<Entrant> entrants; // the player first
    std::vector<size_t> order;     // of entrants, leader first
    std::vector<Vec3> positions, others;
    double last = 0;
    bool placed = false, released = false;

    State(const Course& plan, int index, RivalLevel strength, uint32_t number)
        : course(plan), route(plan, index), track(index), level(strength), seed(number)
    {
    }

    int gates() const
    {
      return static_cast<int>(course.gates.size());
    }

    void seat(Entrant& e, const Vec3& at)
    {
      e.driver.emplace(*e.racer, track, at, course.yaw, level, seed * 31 + e.racer->id);
    }

    void line_up(std::span<const Racer* const> chosen)
    {
      const float sine = std::sin(course.yaw), cosine = std::cos(course.yaw);
      entrants.resize(chosen.size() + 1);
      for (size_t i = 0; i < chosen.size(); ++i)
      {
        const auto [right, back] = grid[i];
        Entrant& e = entrants[i + 1];
        e.racer = chosen[i];
        seat(e, {course.spawn.x + right * cosine - back * sine, course.spawn.y, course.spawn.z - right * sine - back * cosine});
      }
      order.resize(entrants.size());
      std::iota(order.begin(), order.end(), size_t{});
      rank(course.spawn);
    }

    // The level of the course only arrives after the start, so the grid meets the ground on the first tick.
    void land(const Collision& ground)
    {
      constexpr float hover = .5f;
      for (Entrant& e : entrants)
      {
        if (!e.driver)
          continue;
        Vec3 at = e.driver->rider().position;
        float surface;
        if (!ground.floor(at, 20, 1.1f, surface))
          continue;
        at.y = surface + hover;
        seat(e, at);
      }
    }

    void cross(Entrant& e, const Vec3& from, const Vec3& to, bool fresh, double time)
    {
      if (e.status != Status::racing)
        return;
      for (const Crossing& edge : gates_crossed(course, from, to, fresh))
      {
        if (static_cast<int>(edge.gate) != e.target)
          continue;
        e.target = (e.target + 1) % gates();
        if (edge.gate == 0 && ++e.laps == course.laps)
        {
          e.status = Status::finished;
          e.time = time;
          e.instant = edge.at;
          return;
        }
      }
    }

    void drive(double now, double dt, const Vec3& player, const Collision& ground, double time)
    {
      // Faster than any skimmer: a rival put back on the road has not ridden through what lies between.
      const double leap = 120 * dt + 1;
      positions.assign(1, player);
      for (size_t i = 1; i < entrants.size(); ++i)
        positions.push_back(entrants[i].driver->rider().position);
      for (size_t i = 1; i < entrants.size(); ++i)
      {
        others = positions;
        others.erase(others.begin() + i);
        RivalDriver& driver = *entrants[i].driver;
        driver.update(now, dt, ground, others);
        const Vec3 from = positions[i], to = driver.rider().position;
        const bool ridden = std::hypot(to.x - from.x, to.y - from.y, to.z - from.z) <= leap;
        cross(entrants[i], ridden ? from : to, to, false, time);
      }
    }

    void follow(const Trial& trial)
    {
      Entrant& e = entrants[0];
      e.laps = trial.laps;
      if (trial.target >= 0)
        e.target = trial.target;
      else if (trial.complete)
      {
        e.status = Status::finished;
        e.time = trial.finish_time;
      }
      else
        e.status = Status::out;
    }

    double covered(const Entrant& e) const
    {
      return e.status == Status::finished ? course.laps * route.length() : route.reach(e.passed(gates())) - e.remaining;
    }

    void rank(const Vec3& player)
    {
      for (Entrant& e : entrants)
        e.remaining = e.status == Status::finished ? 0 : route.remaining(e.driver ? e.driver->rider().position : player, e.target);
      const auto standing = [&](size_t i)
      {
        const Entrant& e = entrants[i];
        return std::tuple(e.status, e.time, e.instant, -e.passed(gates()), e.remaining);
      };
      std::ranges::stable_sort(order, {}, standing);
    }
  };

  void Rivals::start(const Course& course, int track, uint32_t seed)
  {
    stop();
    const Racer* opponent = find_racer(std::exchange(duel, 0));
    if (std::exchange(solo, false) || level == RivalLevel::off)
      return;
    std::vector<const Racer*> chosen;
    if (opponent)
      chosen.push_back(opponent);
    else
    {
      for (const Racer& racer : field)
        chosen.push_back(&racer);
      std::ranges::shuffle(chosen, std::mt19937(seed));
      chosen.resize(crowd);
    }
    m_state = std::make_shared<State>(course, track, level, seed);
    m_state->line_up(chosen);
  }

  void Rivals::tick(double now, const Trial& trial, const Rider& player, const Collision* ground)
  {
    if (!m_state)
      return;
    State& s = *m_state;
    if (ground && !std::exchange(s.placed, true))
      s.land(*ground);
    const double run = trial.clock < 0 ? 0 : now - trial.clock;
    if (s.released)
    {
      if (ground)
        s.drive(now, now - s.last, player.position, *ground, run - timing);
    }
    else if (trial.gate_inside || run >= go)
    {
      s.released = true;
      for (Entrant& e : s.entrants)
        if (e.driver)
          s.cross(e, {}, e.driver->rider().position, true, run - timing);
    }
    s.last = now;
    s.follow(trial);
    s.rank(player.position);
  }

  void Rivals::frame(Frame& f, const Trial&, double now) const
  {
    if (!m_state)
      return;
    const State& s = *m_state;
    for (const Entrant& e : s.entrants)
    {
      if (!e.driver)
        continue;
      Actor& actor = f.actors.emplace_back(mounted_actor(e.driver->rider(), now));
      actor.id = e.racer->id;
      actor.look = e.racer->look;
      actor.name = e.racer->name;
    }
    f.standings.clear();
    const double lead = s.covered(s.entrants[s.order[0]]);
    for (const size_t i : s.order)
    {
      const Entrant& e = s.entrants[i];
      f.standings.push_back({
        .name = e.racer ? e.racer->name : f.name,
        .time = static_cast<float>(e.time),
        .behind = static_cast<float>(std::max(0., lead - s.covered(e))),
        .player = !e.racer,
      });
    }
  }

  void Rivals::stop()
  {
    m_state.reset();
  }

  bool Rivals::active() const
  {
    return m_state != nullptr;
  }

  int Rivals::place() const
  {
    return m_state ? static_cast<int>(std::ranges::find(m_state->order, size_t{}) - m_state->order.begin()) + 1 : 1;
  }

  int Rivals::entrants() const
  {
    return m_state ? static_cast<int>(m_state->entrants.size()) : 1;
  }
}
