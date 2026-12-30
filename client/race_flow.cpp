#include "session.hpp"
#include "track.hpp"
#include <algorithm>
#include <array>
#include <cmath>

// Stock time trials, following the supplied RaceInfo script step by step.
namespace sky
{
  namespace
  {
    constexpr double countdown_delay = .2 + 2; // showRace, then startCountdown
    constexpr double beat = 1.5;
    constexpr double results_delay = 2;
    constexpr double exit_delay = .5;
    constexpr std::array<const char*, 4> beats{"Ready", "Set", "Go!", ""};
    constexpr const char* hub = "saharr_test_2";
    constexpr const char* engines[] = {"effects/engineidle", "effects/enginerunning", "effects/engineskyride"};

    // Trial::gate_inside marks the gates as armed, which is also what unlocks the bike.
    bool armed(const Trial& t)
    {
      return t.gate_inside;
    }

    // Trial::clock is the countdown origin, negative while the track is still loading.
    bool counting(const Trial& t)
    {
      return t.clock >= 0;
    }

    // RaceInfo.msgCount, recovered from what the display shows.
    int beat_shown(const Trial& t)
    {
      for (int i = 0; i < 3; ++i)
        if (t.message == beats[i])
          return i;
      return armed(t) ? 3 : -1;
    }

    // doneRace: the target is invalidated two seconds before the results appear.
    void finish(Session& s, bool crossed)
    {
      Trial& t = s.trial;
      t.target = -1;
      t.complete = crossed;
      t.finish_time = s.now - t.clock - 3 * beat;
      t.message = crossed ? "FINISH!" : "GAVE UP";
      t.began = s.now + results_delay;
    }

    // hitPot: the script counts either edge of the target gate. Laps start at -1.
    void hit_gate(Session& s, size_t gate)
    {
      Trial& t = s.trial;
      if (static_cast<int>(gate) != t.target)
        return;
      t.target = static_cast<int>((gate + 1) % t.course.gates.size());
      if (gate == 0 && ++t.laps == t.course.laps)
        finish(s, true);
    }

    void cross_gates(Session& s, bool fresh)
    {
      const Vec3 to = s.rider.position;
      for (const Crossing& edge : gates_crossed(s.trial.course, s.trial.previous.value_or(to), to, fresh))
        hit_gate(s, edge.gate);
    }

    // Returns true on the tick that arms the gates.
    bool count_down(Session& s)
    {
      Trial& t = s.trial;
      const double run = s.now - t.clock;
      const int step = static_cast<int>(run / beat);
      if (step != beat_shown(t) && step < static_cast<int>(beats.size()))
        t.message = beats[step];
      else if (step >= 2)
        t.elapsed = std::round((run - 2 * beat) * 10) / 10;
      if (step < 2 || armed(t))
        return false;
      t.gate_inside = true;
      return true;
    }

    int medal(double time, int track)
    {
      static constexpr double targets[2][3] = {{60, 75, 90}, {45, 60, 75}};
      const auto& row = targets[track];
      return static_cast<int>(std::find_if(row, row + 3, [=](double limit) { return time < limit; }) - row);
    }

    void dismount(Session& s)
    {
      Rider& r = s.rider;
      r.vehicle = "avatar";
      r.speed = r.vertical = r.side = r.steer = r.pitch = r.roll = 0;
      r.drive_x = r.drive_z = 0;
      r.transform_until = 0;
      r.boosting = false;
      for (const char* loop : engines)
        s.audio.stop(loop);
    }

    struct Prize
    {
      int gold;
      std::string title;
    };

    // Rivals decide the place; a solo trial is measured against the medal times.
    Prize prize(const Session& s)
    {
      static constexpr int gold[] = {100, 75, 50, 25};
      static constexpr const char* titles[] = {"1st place!", "2nd place!", "3rd place!"};
      const bool contested = s.rivals.active();
      const int rank = contested ? s.rivals.place() - 1 : medal(s.trial.finish_time, s.trial.stock);
      const bool last = contested && rank + 1 == s.rivals.entrants();
      return {
        last ? gold[3] : gold[std::min(rank, 3)], rank < 3    ? titles[rank]
                                                  : contested ? std::to_string(rank + 1) + "th place!"
                                                              : "Finished!"
      };
    }

    // showResultsScreen. Gold is credited here, once, and only for a finished run.
    void show_results(Session& s)
    {
      Trial& t = s.trial;
      dismount(s);
      if (!t.complete)
      {
        t.result = "No gold awarded";
        return;
      }
      const auto [gold, title] = prize(s);
      const int earned = gold + 10 * t.crystals + 5 * t.boosts;
      t.result = title + "  |  +" + std::to_string(earned) + " gold";
      s.current().gold += earned;
      s.save();
    }

    // restorePlayerAndExit: the pilot enters the hub afresh, as after a login.
    void leave(Session& s)
    {
      s.rider = {};
      s.stance = {};
      s.mime = {};
      s.space = hub;
      s.trial = {};
      s.rivals.stop();
    }

    // Runs the scripted step that Trial::began says is due. False once the trial is over.
    bool advance(Session& s)
    {
      Trial& t = s.trial;
      if (s.now < t.began)
        return true;
      if (!counting(t))
        t.clock = s.now;
      else if (t.settled)
      {
        leave(s);
        return false;
      }
      else if (t.target < 0 && t.result.empty())
        show_results(s);
      return true;
    }

    void run(Session& s)
    {
      Trial& t = s.trial;
      const bool fresh = counting(t) && t.target >= 0 && count_down(s);
      // A forfeit asked for while loading lands once the display can report it.
      if (t.abandoned && t.target >= 0 && counting(t))
        finish(s, false);
      if (t.abandoned || t.target < 0)
        return;
      s.pickups_tick();
      if (armed(t))
        cross_gates(s, fresh);
      t.previous = s.rider.position;
    }
  }

  void Session::start_race(int track)
  {
    Course course = menu || in_trial() || transforming() ? Course{} : stock_course(track);
    if (course.gates.empty())
    {
      notify("The race could not start. Try again.");
      return;
    }
    trial = {};
    trial.home = rider;
    trial.stock = track;
    trial.target = 0;
    trial.laps = -1;
    trial.clock = -1;
    trial.began = now + countdown_delay;
    // Mounted, but held still until Go!
    rider = {};
    stance = {};
    mime = {};
    rider.position = rider.safe = course.spawn;
    rider.yaw = course.yaw;
    rider.vehicle = "bike";
    space = course.space;
    trial.course = std::move(course);
    rivals.start(trial.course, track, static_cast<uint32_t>(now * 1000));
    if (sound)
      audio.play(engines[0]);
  }

  void Session::race_tick()
  {
    if (trial.stock < 0 || !advance(*this))
      return;
    run(*this);
    rivals.tick(now, trial, rider, ground);
  }

  void Session::race_end(bool abandon)
  {
    Trial& t = trial;
    if (t.stock < 0)
      return;
    if (!abandon)
    {
      // Trial::settled: the summary was dismissed and the hub entry is pending.
      if (t.result.empty() || t.settled)
        return;
      t.settled = true;
      t.began = now + exit_delay;
    }
    else if (!t.abandoned && t.target >= 0)
    {
      t.abandoned = true;
      if (counting(t))
        finish(*this, false);
    }
  }

  void Session::race_frame(Frame& f) const
  {
    const Trial& t = trial;
    if (t.stock < 0)
      return;
    const bool done = t.target < 0;
    f.mode = t.result.empty() ? "race" : "results";
    f.trackId = t.stock;
    f.custom = 0;
    f.target = t.target;
    f.totalLaps = t.course.laps;
    f.laps = std::min(std::max(1, t.laps + 1), t.course.laps);
    f.gates = t.course.gates;
    f.gateRadii.clear();
    // The live timer starts at Go!, the final time a further beat later.
    f.elapsed = static_cast<float>(done ? t.finish_time : t.elapsed);
    f.raceClock = static_cast<float>(done ? t.finish_time + beat : counting(t) ? now - t.clock - 2 * beat : -2 * beat);
    f.raceFinished = t.complete;
    f.message = t.message;
    f.result = t.result;
    f.crystals = t.crystals;
    f.boosts = t.boosts;
    rivals.frame(f, t, now);
  }

  bool Session::locked() const
  {
    const Trial& t = trial;
    if (t.stock >= 0)
      return !armed(t) || t.abandoned || t.target < 0;
    switch (t.custom)
    {
      case track::parked:
      case track::countdown:
      case track::finished:
      case track::results:
        return true;
      default:
        return false;
    }
  }
}
