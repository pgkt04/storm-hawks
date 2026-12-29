#include "../../client/session.hpp"
#include <cmath>
#include <numbers>
#include <set>
#include <stdexcept>
#include <string>

namespace
{
  std::string steps; // L and R in the order they were heard
}

// Link with pose_logic.cpp alone: this device records footsteps instead of playing them.
namespace sky
{
  struct Audio::State
  {
  };

  Audio::Audio() = default;
  Audio::~Audio() = default;

  void Audio::play(const std::string& key)
  {
    if (key == "effects/footstep1")
      steps += 'L';
    else if (key == "effects/footstep2")
      steps += 'R';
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
    Rider& rider = session.rider;
    int gender = 1;

    Stage()
    {
      steps.clear();
      session.now = 100;
      session.menu = false;
      rider.grounded = true;
    }

    Actor advance(double dt)
    {
      session.now += dt;
      Frame frame;
      frame.appearance.gender = gender;
      session.animate(frame, {.dt = dt});
      require(frame.actors.size() == 1 && frame.actors[0].pilot, "one pilot per frame");
      return frame.actors[0];
    }

    void expect(double dt, const char* clip, double phase, const char* message)
    {
      const Actor actor = advance(dt);
      require(actor.clip == clip && std::abs(actor.phase - phase) < 1e-4, message);
    }
  };

  void footsteps()
  {
    Stage s;
    s.rider.position = {};
    s.advance(.02);
    s.rider.speed = 9;
    require(s.advance(.5).clip == "idle001" && steps.empty(), "a blocked pilot walked on the spot");
    s.rider.position.z = 4.5f;
    s.expect(.5, "sprint001", .125, "sprint stride");
    require(steps == "LR", "a slow frame lost a footfall");

    s.rider.position = {90, 2, 8};
    s.rider.yaw = 1.5;
    require(s.advance(.02).clip == "idle001" && steps == "LR", "a teleport was walked");

    s.rider.yaw = 0;
    s.rider.speed = -1.8;
    s.advance(.02);
    s.rider.position.z -= .18f;
    s.expect(.1, "walkback001", .18 / 1.365, "male backward stride");
    s.rider.speed = 0;
    s.rider.side = 9;
    s.rider.position.x += .24f;
    s.expect(.1, "sidestepright001", .1, "strafe stride");
  }

  void turns()
  {
    constexpr double pi = std::numbers::pi;
    Stage s;
    s.rider.yaw = 3;
    s.advance(.1);
    s.rider.yaw = 3 + pi / 8 - 2 * pi;
    s.expect(.1, "turnright001", .25, "right turn across the seam");
    s.rider.yaw -= pi / 8;
    s.expect(.1, "turnleft001", .25, "left turn");
    require(s.advance(.1).clip == "idle001", "turn step did not end");
  }

  void emotes()
  {
    Stage s;
    s.advance(.1);
    require(!s.session.gesture("throw001").empty(), "unlisted gesture accepted");
    require(s.session.gesture("wave001").empty(), "wave refused");
    s.expect(49 / 60., "wave001", .5, "wave timing");
    require(!s.session.gesture("bowing001").empty(), "second gesture accepted");
    require(s.advance(1).clip == "idle001" && s.rider.gesture.empty(), "wave did not end");

    s.rider.grounded = false;
    require(!s.session.gesture("wave001").empty(), "gesture in the air");
    s.rider.grounded = true;
    s.rider.vehicle = "bike";
    require(!s.session.gesture("wave001").empty(), "gesture in the saddle");
  }

  void boredom()
  {
    Stage s;
    for (int i = 0; i < 48; ++i)
      require(s.advance(.1).clip == "idle001", "fidget came early");
    for (int i = 0; i < 5; ++i)
      s.advance(.1);
    require(s.advance(.1).clip == "idleaction001", "no fidget");
    require(s.rider.gesture.empty(), "fidget would hold the pilot");
    s.rider.speed = 9; // against a wall
    require(s.advance(.1).clip == "idle001", "fidget ignored input");
  }

  void leaps()
  {
    Stage s;
    s.advance(.02);
    s.rider.grounded = false;
    s.rider.vertical = 4.25;
    s.expect(.02, "jump001A", 8 / 12., "rise");
    s.rider.vertical = -8.5;
    s.expect(.02, "jump001B", 7 / 23., "fall");
    s.rider.grounded = true;
    s.rider.vertical = 0;
    s.advance(.02);
    require(steps == "R", "silent landing");
    s.expect(.1, "jump001B", 10 / 23., "recovery");
    require(s.advance(1).clip == "idle001" && steps == "R", "recovery did not end once");

    s.rider.grounded = false;
    s.rider.vertical = -3;
    require(s.advance(.02).clip == "idle001", "a small drop looked like a fall");
    s.rider.vertical = -7.5;
    require(s.advance(.02).clip == "jump001B", "long fall kept the ground gait");
  }

  void riding()
  {
    Stage s;
    s.rider.vehicle = "bike";
    s.rider.mount_time = s.session.now;
    s.expect(1, "getonbike001", .3, "mount timing");
    s.rider.speed = 5;
    s.expect(.1, "bike", 0, "riding off");
    s.rider.speed = 0;
    s.expect(.1, "bike", 0, "mount clip resumed");
    s.rider.steer = -1;
    s.expect(.1, "left", 0, "left lean");
    s.rider.transform_until = s.session.now + .5;
    s.expect(.25, "bike_to_fly", .5, "steering cut the unfolding");
    s.rider.vehicle = "plane";
    s.rider.steer = 1;
    s.expect(.3, "rightplane", 0, "right bank");
    s.rider.transform_until = s.session.now + .5;
    s.expect(.25, "fly_to_bike", .5, "steering cut the folding");
    s.rider.vehicle = "avatar";
    s.rider.transform_until = 0;
    s.expect(.1, "idle001", .03, "dismount");
  }

  void menu()
  {
    Stage s;
    s.session.menu = true;
    std::set<std::string> seen;
    for (int i = 0; i < 3000; ++i)
    {
      s.gender = i % 2;
      const Actor actor = s.advance(.1);
      require(actor.model == "avatar" && actor.phase >= 0 && actor.phase <= 1, "menu phase");
      seen.insert(actor.clip);
    }
    require(
      seen == std::set<std::string>{"idle001", "wave001", "bowing001", "fistpump001", "defeat001"},
      "menu pilot does not perform every gesture"
    );
  }
}

int main()
{
  footsteps();
  turns();
  emotes();
  boredom();
  leaps();
  riding();
  menu();
}
