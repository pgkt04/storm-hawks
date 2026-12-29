#include "../../client/session.hpp"
#include "../../client/track.hpp"
#include "../../client/triggers.hpp"
#include <stdexcept>
#include <string>

namespace
{
  int chimes = 0, boosts = 0;
  bool halted = false;
}

// Link with triggers.cpp alone: the device, the thruster and the race lock are observed here.
namespace sky
{
  struct Audio::State
  {
  };

  Audio::Audio() = default;
  Audio::~Audio() = default;

  void Audio::play(const std::string& key)
  {
    chimes += key == "effects/gotcrystal";
  }

  void Session::boost()
  {
    ++boosts;
  }

  bool Session::locked() const
  {
    return halted;
  }
}

namespace
{
  using namespace sky;

  void require(bool ok, const char* message)
  {
    if (!ok)
      throw std::runtime_error(message);
  }

  struct Stage
  {
    Audio audio;
    Session session{audio};

    explicit Stage(std::vector<Pickup> pickups)
    {
      chimes = boosts = 0;
      halted = false;
      session.trial.stock = 0;
      session.trial.course.pickups = std::move(pickups);
      session.rider.vehicle = "bike";
      move({0, 0, 0});
    }

    // One frame of travel, in the order the race and course ticks use.
    void move(Vec3 to, double dt = .05)
    {
      session.now += dt;
      session.rider.position = to;
      session.pickups_tick();
      session.trial.previous = to;
    }

    int count(std::string_view model) const
    {
      Frame frame;
      session.pickup_frame(frame);
      int found = 0;
      for (const Actor& actor : frame.actors)
      {
        require(actor.phase >= 0 && actor.phase <= 1, "phase out of range");
        found += actor.model == model;
      }
      return found;
    }
  };

  void sweeps()
  {
    const Sweep through = sweep_sphere({0, 0, -50}, {0, 0, 50}, {}, 4, false);
    require(through.entered && through.left && !through.inside && through.enter < through.leave, "tunnelled");
    require(std::abs(through.enter - .46f) < 1e-4f && std::abs(through.leave - .54f) < 1e-4f, "crossing times");
    const Sweep miss = sweep_sphere({5, 0, -50}, {5, 0, 50}, {}, 4, false);
    require(!miss.entered && !miss.left && !miss.inside, "grazed a sphere it missed");
    const Sweep behind = sweep_sphere({0, 0, 10}, {0, 0, 20}, {}, 4, false);
    require(!behind.entered && !behind.left, "hit a sphere behind the step");
    const Sweep placed = sweep_sphere({1, 0, 0}, {1, 0, 0}, {}, 4, false);
    require(placed.entered && placed.inside && !placed.left, "a point set down inside did not enter");
    const Sweep lifted = sweep_sphere({9, 0, 0}, {9, 0, 0}, {}, 4, true);
    require(lifted.left && !lifted.inside && !lifted.entered, "a point taken away did not leave");
    const Sweep resting = sweep_sphere({1, 0, 0}, {2, 0, 0}, {}, 4, true);
    require(!resting.entered && !resting.left && resting.inside, "edge without a crossing");
  }

  void crystal()
  {
    Stage s(std::vector<Pickup>{{0, {0, 0, 50}}});
    require(s.count("crystal") == 1 && s.count("fx_crystal") == 0, "fresh crystal");
    s.move({0, 0, 100}); // straight through between two frames
    const Trial& trial = s.session.trial;
    require(trial.crystals == 1 && trial.held == 1 && chimes == 1 && boosts == 0, "crystal not collected");
    require(s.session.notice == "Blue crystal  |  +10 gold at the finish  |  1 to boost", "crystal feedback");
    require(s.count("crystal") == 0 && s.count("fx_crystal") == 1, "collection effect");

    s.move({0, 0, 0});
    require(trial.crystals == 1 && chimes == 1, "a spent crystal was taken again");
    s.move({0, 0, 0}, 2);
    require(s.count("fx_crystal") == 0 && s.count("crystal") == 0, "effect outlived its action");
    s.move({0, 0, 0}, 9);
    require(s.count("crystal") == 1, "crystal did not replenish");
    s.move({0, 0, 100});
    require(trial.crystals == 2 && trial.held == 3, "second holder");
  }

  void holders()
  {
    std::vector<Pickup> row;
    for (int i = 0; i < 4; ++i)
      row.push_back({1, {0, 0, 20.f + 20 * i}});
    Stage s(row);
    require(s.count("crystal_air") == 4, "air crystals");
    s.move({0, 0, 200});
    require(s.session.trial.crystals == 4 && s.session.trial.held == 7, "three holders for four crystals");
    require(s.session.notice == "Blue crystal  |  +10 gold at the finish", "feedback with full holders");
    require(s.count("crystal_holder") == 4 && s.count("fx_crystal") == 4, "emptied holders");

    require(s.session.spend(1).empty() && s.session.trial.held == 5 && boosts == 1, "spend");
    require(s.session.spend(1) == "Crystal holder 2 is empty.", "empty holder");
    s.session.rider.vehicle = "avatar";
    require(s.session.spend(0) == "The skyride is not ready to boost.", "boost on foot");
    s.session.rider.vehicle = "plane";
    halted = true;
    require(s.session.spend(0) == "The skyride is not ready to boost.", "boost while locked");
    halted = false;
    s.session.trial.stock = -1;
    require(s.session.spend(0) == "Crystals can be used during a race." && boosts == 1, "boost in town");
  }

  void booster()
  {
    // The ring of the air booster hangs above and beside its origin, turned with the model.
    Stage s(std::vector<Pickup>{{3, {0, 0, 40}, 1.5707963f}, {2, {0, 0, 100}}});
    s.move({0, -3, 40});
    require(boosts == 0, "air boost fired below its ring");
    s.move({0, 3.36f, 34.77f}); // within reach of the turned ring only
    require(boosts == 1 && s.session.trial.boosts == 1, "air boost ring missed");
    require(s.session.notice == "Speed boost  |  +5 gold at the finish", "boost feedback");
    require(s.count("boost_air") == 1 && s.count("fx_boost_air") == 1 && s.count("boost") == 1, "boost models");
    s.move({0, 3.36f, 35}, 2);
    require(boosts == 1 && s.count("fx_boost_air") == 0, "boost repeated without leaving");
    s.move({0, 0, 80});
    s.move({0, 0, 120});
    require(boosts == 2 && s.count("fx_boost") == 1, "ground boost");
  }

  void authored()
  {
    Stage s(std::vector<Pickup>{{0, {0, 0, 50}}, {4, {0, 0, 80}}});
    s.session.trial.stock = -1;
    s.session.trial.custom = track::riding;
    s.move({0, 0, 60});
    require(s.session.notice == "Blue crystal  |  1 to boost", "authored courses promise no gold");
    s.move({0, 0, 100});
    require(s.session.notice == "Speed boost" && s.session.trial.boosts == 1, "authored boost");
    require(s.count("boost_2") == 1 && s.count("fx_boost_2") == 1, "wide boost");

    s.session.trial.custom = track::parked;
    Frame frame;
    s.session.pickup_frame(frame);
    require(frame.actors.empty() && frame.held == 1, "parked course shows pickups");
    require(s.session.spend(0) == "The skyride is not ready to boost.", "boost while parked");

    // A recovery is not a sweep: nothing between the two places is collected.
    s.session.trial.custom = track::racing;
    s.session.now += 20;
    s.session.trial.previous.reset();
    s.move({0, 0, 0});
    require(s.session.trial.crystals == 1 && s.session.trial.boosts == 1, "teleport swept the course");
  }
}

int main()
{
  sweeps();
  crystal();
  holders();
  booster();
  authored();
}
