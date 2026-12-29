#include "session.hpp"
#include "track.hpp"
#include "triggers.hpp"
#include <algorithm>
#include <charconv>
#include <cmath>
#include <format>
#include <span>
#include <stdexcept>

// Authored courses from the map studio. They keep their own gate order, clock
// and result, and never pay gold or reach the pilot's save.
namespace sky
{
  namespace
  {
    constexpr int maxLaps = 20;
    constexpr size_t maxGates = 64, maxPickups = 256;
    constexpr int pickupKinds = 5;
    // Beyond these the world recovery and flight ceiling take the pilot back.
    constexpr float edge = 985, lowest = -90, ceiling = 280;
    constexpr double countStep = 1.5, resultDelay = 2;
    constexpr float consoleReach = 10;

    using Fields = std::vector<std::string_view>;

    Fields split(std::string_view text, char separator)
    {
      Fields fields;
      for (;;)
      {
        const auto end = text.find(separator);
        fields.push_back(text.substr(0, end));
        if (end == std::string_view::npos)
          return fields;
        text.remove_prefix(end + 1);
      }
    }

    // Each row ends with ';', so the last one is always blank.
    Fields rows(std::string_view text)
    {
      auto fields = split(text, ';');
      std::erase(fields, std::string_view{});
      return fields;
    }

    template <typename T> T number(std::string_view text)
    {
      T value{};
      const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);
      if (error != std::errc{} || end != text.data() + text.size())
        throw std::invalid_argument("invalid course value");
      return value;
    }

    struct Marker
    {
      Vec3 position;
      float extra; // yaw or radius
    };

    // The comparisons are phrased to refuse NaN as well.
    Marker marker(std::span<const std::string_view> fields)
    {
      if (fields.size() != 4)
        throw std::invalid_argument("invalid course value");
      const Vec3 p{number<float>(fields[0]), number<float>(fields[1]), number<float>(fields[2])};
      const float extra = number<float>(fields[3]);
      if (!(std::abs(p.x) < edge && p.y > lowest && p.y < ceiling && std::abs(p.z) < edge))
        throw std::invalid_argument("spawn, gates and pickups must be inside the playable area");
      if (!(std::abs(extra) < 1000))
        throw std::invalid_argument("invalid course value");
      return {p, extra};
    }

    // name | laps | circuit | plane | spawn | gates | pickups
    Course parse_course(std::span<const std::string> args)
    {
      Course course;
      course.name = args[0];
      course.laps = number<int>(args[1]);
      course.circuit = args[2] == "1";
      course.plane = args[3] == "1";
      const auto spawn = marker(split(args[4], ','));
      course.spawn = spawn.position;
      course.yaw = spawn.extra;

      const auto gates = rows(args[5]);
      const auto pickups = rows(args[6]);
      if (course.laps < 1 || course.laps > maxLaps)
        throw std::invalid_argument(std::format("laps must be 1 to {}", maxLaps));
      if (gates.size() > maxGates || pickups.size() > maxPickups)
        throw std::invalid_argument("too many gates or pickups");

      for (const auto row : gates)
      {
        const auto [position, radius] = marker(split(row, ','));
        if (radius < 2 || radius > 200)
          throw std::invalid_argument("gate radius must be 2 to 200 m");
        course.gates.push_back(position);
        course.radii.push_back(radius);
      }
      for (const auto row : pickups)
      {
        const auto fields = split(row, ',');
        const int kind = number<int>(fields[0]);
        if (kind < 0 || kind >= pickupKinds)
          throw std::invalid_argument("unknown pickup");
        const auto [position, yaw] = marker(std::span(fields).subspan(1));
        course.pickups.push_back({.kind = kind, .position = position, .yaw = yaw});
      }
      if (!course.circuit)
        course.laps = 1;
      return course;
    }

    // A lap needs somewhere else to go before returning to gate 1.
    bool timed(const Course& course)
    {
      return course.gates.size() > (course.circuit ? 1u : 0u);
    }

    bool live(const Trial& trial)
    {
      return trial.custom == track::riding || trial.custom == track::racing;
    }

    // Puts the pilot at rest, dropping any pending boost, transform or gesture. The
    // throttle survives, as the script shares it between every bike it creates.
    void place(Session& session, Vec3 position, double yaw, std::string vehicle)
    {
      for (const char* engine : {"effects/engineidle", "effects/enginerunning", "effects/engineskyride"})
        session.audio.stop(engine);
      Rider rider;
      rider.position = rider.safe = position;
      rider.yaw = yaw;
      rider.vehicle = std::move(vehicle);
      rider.throttle = session.rider.throttle;
      session.rider = std::move(rider);
    }

    void dismount(Session& session)
    {
      place(session, session.rider.position, session.rider.yaw, "avatar");
    }

    // Returns the reason the pilot cannot leave the world for a course, if any.
    std::string enter(Session& session)
    {
      if (session.trial.custom)
        return {};
      if (session.menu)
        return "Enter the world first.";
      if (session.trial.stock >= 0)
        return "Finish the current race first.";
      if (session.transforming())
        return "Wait for the skyride to finish transforming.";
      session.trial = {};
      session.trial.custom = track::parked;
      session.trial.home = session.rider;
      return {};
    }

    void park(Session& session)
    {
      auto& trial = session.trial;
      trial.custom = track::parked;
      trial.target = -1;
      trial.message.clear();
      trial.result.clear();
      dismount(session);
    }

    void start(Session& session, Course course)
    {
      for (auto& pickup : course.pickups)
      {
        pickup.taken = Pickup{}.taken;
        pickup.inside = false;
      }
      course.space = session.space;

      Trial next;
      next.home = std::move(session.trial.home);
      next.course = std::move(course);
      next.laps = -1; // the first pass of gate 1 only opens lap 1
      next.began = session.now;
      const auto& plan = next.course;
      if (timed(plan))
      {
        next.custom = track::countdown;
        next.target = 0;
        next.message = "Ready";
        place(session, plan.spawn, plan.yaw, "bike");
      }
      else
      {
        next.custom = track::riding;
        place(session, plan.spawn, plan.yaw, plan.plane ? "plane" : "avatar");
      }
      session.trial = std::move(next);
    }

    void stop(Session& session)
    {
      if (!session.trial.custom)
        return;
      const auto& home = session.trial.home;
      place(session, home.position, home.yaw, home.vehicle);
      session.trial = {};
    }

    void finish(Session& session, bool complete)
    {
      auto& trial = session.trial;
      trial.elapsed = std::max(0., session.now - trial.began);
      trial.finish_time = session.now;
      trial.complete = complete;
      trial.custom = track::finished;
      trial.target = -1;
      trial.message = complete ? "FINISH!" : "GAVE UP";
      session.rider.speed = 0;
    }

    void count_down(Session& session)
    {
      auto& trial = session.trial;
      const double waited = session.now - trial.began;
      if (waited < 2 * countStep)
      {
        trial.message = waited < countStep ? "Ready" : "Set";
        return;
      }
      trial.message = "Go!";
      trial.custom = track::racing;
      trial.began += 2 * countStep;
      session.rider.vehicle = trial.course.plane ? "plane" : "bike";
    }

    void pass_gate(Session& session)
    {
      auto& trial = session.trial;
      const int passed = trial.target;
      trial.target = (passed + 1) % static_cast<int>(trial.course.gates.size());
      if (!trial.course.circuit)
      {
        if (trial.target == 0)
          finish(session, true);
      }
      else if (passed == 0 && ++trial.laps == trial.course.laps)
        finish(session, true);
    }

    // The gate that Home returns to, or -1 before the first pass.
    int last_gate(const Trial& trial)
    {
      if (trial.target > 0)
        return trial.target - 1;
      return trial.laps >= 0 ? static_cast<int>(trial.course.gates.size()) - 1 : -1;
    }

    float distance(Vec3 a, Vec3 b)
    {
      return std::hypot(a.x - b.x, a.y - b.y, a.z - b.z);
    }

    Sweep sweep_target(const Trial& trial, Vec3 from, Vec3 to, bool was_inside)
    {
      const auto& course = trial.course;
      return sweep_sphere(from, to, course.gates[trial.target], course.radii[trial.target], was_inside);
    }

    // Passes every gate entered in order along this frame's travel. A gate the
    // pilot was already inside when it became the target has to be left first.
    void cross_gates(Session& session)
    {
      auto& trial = session.trial;
      const Vec3 to = session.rider.position, from = trial.previous.value_or(to);
      std::pair reached{-1.f, -1};
      while (trial.custom == track::racing)
      {
        const auto sweep = sweep_target(trial, from, to, trial.gate_inside);
        trial.gate_inside = sweep.inside;
        // Entries at the same instant count in gate order.
        const std::pair entry{sweep.enter, trial.target};
        if (!sweep.entered || entry <= reached)
          return;
        reached = entry;
        pass_gate(session);
        if (trial.custom == track::racing)
          trial.gate_inside = trial.previous && sweep_target(trial, from, from, false).inside;
      }
    }

    bool near_console(const Session& session)
    {
      const auto actors = town_actors(session.now);
      return std::ranges::any_of(
        actors,
        [&](const Actor& actor) { return actor.model == "console" && distance(actor.position, session.rider.position) <= consoleReach; }
      );
    }

    std::string start_stock(Session& session, int track, bool console)
    {
      if (session.menu)
        return "Enter the world first.";
      if (session.trial.custom)
        return "Leave the map kit first.";
      if (session.trial.stock >= 0)
        return "A race is already under way.";
      if (session.transforming())
        return "The pilot is not ready yet.";
      if (console && !near_console(session))
        return "Move closer to the lists console.";
      session.start_race(track);
      return {};
    }

    std::string start_custom(Session& session, std::span<const std::string> args)
    {
      Course course;
      try
      {
        course = parse_course(args);
      }
      catch (const std::invalid_argument& e)
      {
        return std::format("This course cannot be played: {}.", e.what());
      }
      auto refusal = enter(session);
      if (refusal.empty())
        start(session, std::move(course));
      return refusal;
    }

    std::string retry(Session& session)
    {
      // Only a started course names its space; a pilot parked by the editor has none.
      if (!session.trial.custom || session.trial.course.space.empty())
        return "There is no course to restart.";
      start(session, std::move(session.trial.course));
      return {};
    }
  }

  Rows Session::track_query(const Parts&)
  {
    if (!trial.custom)
      return {{"0", "0", "0", "0", "0"}};
    return {
      {std::to_string(trial.custom), trial.complete ? "1" : "0", std::format("{:.3f}", trial.elapsed), std::to_string(trial.crystals),
       std::to_string(trial.boosts)}
    };
  }

  std::string Session::track_command(const Parts& parts)
  {
    const auto is = [&](std::string_view verb, size_t arguments)
    {
      return parts.size() == arguments + 1 && parts[0] == verb;
    };
    if (is("start", 1) && (parts[1] == "0" || parts[1] == "1"))
      return start_stock(*this, parts[1] == "1", false);
    if (is("console", 1) && (parts[1] == "race_1" || parts[1] == "race_2"))
      return start_stock(*this, parts[1] == "race_2", true);
    if (is("crystal", 1) && (parts[1] == "0" || parts[1] == "1" || parts[1] == "2"))
      return spend(parts[1][0] - '0');
    if (is("custom", 7))
      return start_custom(*this, std::span(parts).subspan(1));
    if (is("retry", 0))
      return retry(*this);
    if (is("park", 0))
    {
      auto refusal = enter(*this);
      if (refusal.empty())
        park(*this);
      return refusal;
    }
    if (is("stop", 0))
    {
      stop(*this);
      return {};
    }
    throw std::invalid_argument("unknown track command");
  }

  void Session::custom_tick()
  {
    if (trial.custom == track::countdown)
      count_down(*this);
    if (trial.custom == track::racing)
    {
      trial.elapsed = now - trial.began;
      if (trial.elapsed >= countStep)
        trial.message.clear();
    }
    else if (trial.custom == track::finished && now - trial.finish_time >= resultDelay)
    {
      dismount(*this);
      trial.custom = track::results;
      trial.result = trial.complete ? "Course complete  |  no gold" : "Course not completed  |  no gold";
    }
    if (!live(trial))
      return;
    pickups_tick();
    cross_gates(*this);
    trial.previous = rider.position;
  }

  // Abandoning gives up the run; otherwise the shown result is dismissed.
  void Session::custom_end(bool abandon)
  {
    if (!abandon)
    {
      if (trial.custom == track::results)
        park(*this);
      return;
    }
    if (trial.custom == track::countdown)
      trial.began = now;
    else if (trial.custom != track::racing)
      return;
    finish(*this, false);
  }

  void Session::custom_frame(Frame& frame) const
  {
    frame.custom = trial.custom;
    frame.target = trial.target;
    frame.elapsed = static_cast<float>(trial.elapsed);
    frame.message = trial.message;
    frame.result = trial.result;
    frame.crystals = trial.crystals;
    frame.boosts = trial.boosts;
    frame.held = trial.held;
    if (trial.custom < track::countdown)
      return;
    frame.mode = trial.custom == track::results ? "results" : "race";
    frame.totalLaps = trial.course.laps;
    frame.laps = std::clamp(trial.laps + 1, 1, frame.totalLaps);
    frame.gates = trial.course.gates;
    frame.gateRadii = trial.course.radii;
  }

  // Home on a course: back to the last gate passed or the spawn, with the clock running.
  void Session::recover()
  {
    if (!live(trial) || transforming())
      return;
    const int gate = last_gate(trial);
    rider.position = rider.safe = gate < 0 ? trial.course.spawn : trial.course.gates[gate];
    if (gate < 0)
      rider.yaw = trial.course.yaw;
    rider.pitch = rider.roll = rider.speed = rider.vertical = rider.side = 0;
    rider.grounded = false;
    trial.previous.reset();
  }
}
