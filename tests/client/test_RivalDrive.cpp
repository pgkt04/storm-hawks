#include "../../client/rivals.hpp"
#include "../../client/scene.hpp"
#include "../../client/triggers.hpp"
#include <algorithm>
#include <cmath>
#include <format>
#include <iostream>
#include <stdexcept>

namespace
{
  using namespace sky;

  void expect(bool ok, const std::string& what)
  {
    if (!ok)
      throw std::runtime_error(what);
  }

  constexpr const char* level_names[]{"off", "easy", "normal", "hard"};
  constexpr double beat = 1.5; // the pilot's final time starts one beat after Go!

  struct Clock
  {
    double fps; // 0 for frames of uneven length

    double step(int tick) const
    {
      if (fps > 0)
        return 1 / fps;
      return tick % 7 == 0 ? .05 : tick % 3 == 0 ? .008 : .017;
    }
  };

  struct Lapper
  {
    const Racer* racer;
    RivalDriver driver;
    std::string who;
    int passed = 0, rescues = 0, flickers = 0, leans = 0, lean = 0;
    double time = 0, still = 0, longest = 0, leaned = 1, riding = 0, touching = 0;
    Vec3 mark{};
  };

  double flat(Vec3 a, Vec3 b)
  {
    return std::hypot(a.x - b.x, a.z - b.z);
  }

  void observe(Lapper& lap, const Vec3& from, double dt)
  {
    const Rider& r = lap.driver.rider();
    const Vec3 to = r.position;
    expect(std::isfinite(to.x + to.y + to.z) && std::isfinite(r.yaw + r.pitch + r.roll + r.speed + r.steer), lap.who + "not a number");
    expect(std::abs(to.x) < 990 && std::abs(to.z) < 990 && to.y > -95 && to.y < 280, lap.who + "left the world");
    expect(r.speed <= 85.01, lap.who + "faster than a boost");
    if (std::hypot(flat(from, to), to.y - from.y) > 100 * dt + .5)
      ++lap.rescues;
    lap.still = flat(to, lap.mark) > 4 ? 0 : lap.still + dt;
    if (lap.still == 0)
      lap.mark = to;
    lap.longest = std::max(lap.longest, lap.still);
    const int lean = (r.steer > 0) - (r.steer < 0);
    lap.leaned += dt;
    if (lean != lap.lean)
    {
      ++lap.leans;
      lap.flickers += lap.leaned < .1;
      lap.lean = lean;
      lap.leaned = 0;
    }
    if (r.vehicle == "bike")
      lap.riding += dt;
  }

  std::vector<Lapper> race(const Level& world, int track, RivalLevel level, uint32_t seed, Clock clock)
  {
    constexpr double grid[][2]{{3.8, 0}, {-3.8, 0}, {3.8, 7}, {-3.8, 7}, {3.8, 14}}; // right of and behind the pilot
    const Course course = stock_course(track);
    const double sine = std::sin(course.yaw), cosine = std::cos(course.yaw);
    std::vector<Lapper> field;
    for (size_t i = 0; i < std::min(std::size(grid), racers().size()); ++i)
    {
      const auto [right, back] = grid[i];
      const Vec3 start{
        float(course.spawn.x + right * cosine - back * sine), course.spawn.y, float(course.spawn.z - right * sine - back * cosine)
      };
      const Racer& racer = racers()[(i + 5 * seed) % racers().size()];
      field.push_back({&racer, RivalDriver(racer, track, start, course.yaw, level, seed)});
      field.back().mark = start;
      field.back().who = std::format("{} on track {}, {}, seed {}, {} fps: ", racer.name, track, level_names[int(level)], seed, clock.fps);
    }
    const int needed = course.laps * int(course.gates.size()) + 1;
    double now = 100;
    std::vector<Vec3> others;
    for (int tick = 0, finished = 0; finished < int(field.size()); ++tick)
    {
      const double dt = clock.step(tick);
      now += dt;
      for (Lapper& lap : field)
      {
        others.assign(1, course.spawn); // a pilot who never left the grid
        for (const Lapper& other : field)
          if (&other != &lap)
            others.push_back(other.driver.rider().position);
        const Vec3 from = lap.driver.rider().position;
        lap.driver.update(now, dt, world.collision, others);
        observe(lap, from, dt);
        const Vec3 to = lap.driver.rider().position;
        if (std::ranges::any_of(others, [&](Vec3 p) { return flat(p, to) < 1.2 && std::abs(p.y - to.y) < 1; }))
          lap.touching += dt;
        if (lap.passed == needed)
          continue;
        expect(now < 360, lap.who + std::format("never reached gate {} from {:.0f} {:.0f} {:.0f}", lap.passed, to.x, to.y, to.z));
        const size_t gate = lap.passed % course.gates.size();
        if (!sweep_sphere(from, to, course.gates[gate], course.radii[gate], false).entered || ++lap.passed < needed)
          continue;
        lap.time = now - 100 - beat;
        ++finished;
      }
    }
    return field;
  }

  void check(const Level& world, int track, RivalLevel level, uint32_t seed, Clock clock)
  {
    constexpr double windows[2][4][2]{{{}, {76, 107}, {62, 88}, {59, 80}}, {{}, {150, 205}, {124, 170}, {120, 157}}};
    auto field = race(world, track, level, seed, clock);
    std::ranges::sort(field, {}, &Lapper::time);
    std::cout << std::format("track {} {:6} seed {} {:2} fps:", track, level_names[int(level)], seed, clock.fps);
    for (const Lapper& lap : field)
      std::cout << std::format(
        "  {} {:.1f} ({:.0f}s bike, {} rescued, {}/{} leans, {:.1f} touch)", lap.racer->name, lap.time, lap.riding, lap.rescues,
        lap.flickers, lap.leans, lap.touching
      );
    std::cout << std::endl;
    const auto [low, high] = windows[track][int(level)];
    for (const Lapper& lap : field)
    {
      expect(lap.time > low && lap.time < high, lap.who + std::format("finished in {:.1f} s", lap.time));
      expect(lap.rescues <= 1, lap.who + "rescued again and again");
      expect(lap.longest < 4, lap.who + "stalled");
      expect(lap.flickers <= 6, lap.who + "leans flicker");
    }
  }

  // Dropped far below the road, a rival is put back on the ground of the line once and rides on.
  void check_rescue(const Level& world, int track)
  {
    const Course course = stock_course(track);
    Vec3 pit = course.spawn;
    pit.y -= 70;
    RivalDriver driver(racers()[0], track, pit, course.yaw, RivalLevel::normal, 1);
    double now = 100;
    driver.update(now += 1. / 60, 1. / 60, world.collision, {});
    const Vec3 back = driver.rider().position;
    float floor = 0;
    expect(world.collision.floor(back, 2, 1, floor) && back.y - floor < 1, "not put back on the road");
    int jumps = 0;
    for (int i = 0; i < 300; ++i)
    {
      const Vec3 from = driver.rider().position;
      driver.update(now += 1. / 60, 1. / 60, world.collision, {});
      jumps += flat(from, driver.rider().position) > 2;
    }
    expect(jumps == 0 && flat(back, driver.rider().position) > 80, "did not ride on after the rescue");
  }
}

int main(int count, char** args)
try
{
  expect(count == 2, "Usage: check_RivalDrive <data>");
  for (int track = 0; track < 2; ++track)
  {
    const Level world(Path(args[1]), stock_course(track).space);
    check_rescue(world, track);
    // Two seeds between them put every racer on the grid.
    for (const RivalLevel level : {RivalLevel::easy, RivalLevel::normal, RivalLevel::hard})
      for (uint32_t seed = 1; seed <= 2; ++seed)
        check(world, track, level, seed, {60});
    check(world, track, RivalLevel::normal, 3, {30});
    check(world, track, RivalLevel::hard, 4, {0});
  }
  std::cout << "Rival driving checks passed" << std::endl;
}
catch (const std::exception& error)
{
  std::cerr << "FAILED: " << error.what() << std::endl;
  return 1;
}
