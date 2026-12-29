// Custom course lifecycle with the real triggers. Link with course_logic.cpp, triggers.cpp and audio.cpp.
#include "../../client/session.hpp"
#include "../../client/track.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>

namespace
{
  int boosted = 0, stockTrack = -1;
}

namespace sky
{
  std::vector<Actor> town_actors(double)
  {
    return {{.model = "console", .position{100, 0, 109}}};
  }

  void Session::boost()
  {
    ++boosted;
  }

  bool Session::locked() const
  {
    return trial.custom != track::riding && trial.custom != track::racing;
  }

  void Session::start_race(int track)
  {
    stockTrack = track;
  }
}

namespace
{
  using namespace sky;

  void check(bool ok, const char* why)
  {
    if (!ok)
    {
      std::fprintf(stderr, "course logic: %s\n", why);
      std::exit(1);
    }
  }

  bool near(double a, double b)
  {
    return std::abs(a - b) < .001;
  }

  constexpr const char* square = "0,0,0,5;50,0,0,5;50,0,50,5;";

  struct World
  {
    Audio audio;
    Session session{audio};

    World()
    {
      session.menu = false;
      session.rider.position = {100, 0, 100};
      session.rider.yaw = 1;
    }

    std::string
    play(const char* gates = square, const char* laps = "1", const char* circuit = "1", const char* pickups = "", const char* plane = "0")
    {
      return session.track_command({"custom", "Loop", laps, circuit, plane, "-20,0,0,0.5", gates, pickups});
    }

    void wait(double seconds)
    {
      session.now += seconds;
      session.custom_tick();
    }

    void go()
    {
      wait(1.5);
      check(session.trial.custom == track::countdown && session.trial.message == "Set", "countdown skipped a step");
      wait(1.5);
      check(session.trial.custom == track::racing && session.trial.message == "Go!", "race did not start");
    }

    void ride(std::initializer_list<Vec3> points)
    {
      for (const auto point : points)
      {
        session.rider.position = {point.x, 0, point.y};
        wait(.5);
      }
    }

    Frame frame() const
    {
      Frame f;
      session.custom_frame(f);
      return f;
    }
  };

  void circuit()
  {
    World w;
    check(w.play(square, "2").empty(), "valid course refused");
    check(w.session.rider.position.x == -20 && w.session.rider.yaw == .5, "pilot not at the spawn");
    w.go();
    w.ride({{-20, 50}, {50, 50}, {90, 50}, {90, 0}, {50, 0}, {90, -20}, {-20, -20}});
    check(w.frame().target == 0, "skipped the start gate");
    w.ride({{0, 0}, {50, 0}, {50, 50}, {0, 50}});
    check(w.frame().laps == 1, "wrong first lap");
    w.ride({{0, 0}, {50, 0}, {50, 50}, {0, 50}});
    check(w.frame().laps == 2 && w.frame().mode == "race", "wrong second lap");
    w.ride({{0, 0}});
    check(w.session.trial.custom == track::finished && near(w.session.trial.elapsed, 8), "wrong finish");
    w.wait(2);
    check(w.frame().mode == "results" && w.frame().result.ends_with("no gold"), "missing result");
    w.session.custom_end(false);
    check(w.session.track_query({}) == Rows{{"1", "1", "8.000", "0", "0"}}, "outcome lost while parked");
    check(w.session.track_command({"stop"}).empty() && !w.session.trial.custom, "course not left");
    check(
      w.session.rider.position.x == 100 && w.session.rider.yaw == 1 && w.session.rider.vehicle == "avatar", "pilot did not return home"
    );
  }

  void sprint()
  {
    World w;
    w.play(square, "5", "0");
    w.go();
    w.ride({{0, 0}, {50, 0}});
    check(w.session.trial.custom == track::racing, "sprint ended early");
    w.ride({{50, 50}});
    check(w.frame().message == "FINISH!", "sprint did not end at its last gate");
  }

  void single_frame_crosses_gates_in_order()
  {
    World w;
    w.play("0,0,0,5;50,0,0,5;100,0,0,5;", "1", "0");
    w.go();
    w.ride({{200, 0}});
    check(w.session.trial.complete, "a fast frame lost a gate");
    World back;
    back.play("50,0,0,5;0,0,0,5;", "1", "0");
    back.go();
    back.ride({{200, 0}});
    check(back.session.trial.target == 1, "gates passed against the travel order");
  }

  void forfeit()
  {
    World w;
    w.play();
    w.session.custom_end(true);
    check(w.frame().message == "GAVE UP" && w.session.trial.elapsed == 0, "countdown forfeit has a time");
    w.wait(2);
    check(w.session.track_query({})[0][1] == "0", "forfeit counted as complete");
  }

  void pickups()
  {
    World w;
    w.play("", "1", "1", "0,30,0,0,0;4,60,0,0,0;");
    check(w.session.rider.vehicle == "avatar" && w.session.trial.custom == track::riding, "free ride not on foot");
    w.ride({{30, 0}, {60, 0}});
    const auto f = w.frame();
    check(f.crystals == 1 && f.boosts == 1 && f.held == 1 && f.gates.empty(), "wrong pickup count");
    check(!w.session.track_command({"crystal", "0"}).empty(), "spent a crystal on foot");
    w.session.rider.vehicle = "bike";
    boosted = 0;
    check(w.session.track_command({"crystal", "0"}).empty() && boosted == 1, "crystal did not boost");
    check(!w.session.track_command({"crystal", "0"}).empty() && w.frame().crystals == 1, "crystal spent twice");
  }

  void retry()
  {
    World w;
    check(!w.session.track_command({"retry"}).empty(), "retried nothing");
    w.session.track_command({"park"});
    check(!w.session.track_command({"retry"}).empty(), "retried an editor stay");
    w.play(square, "1", "1", "0,30,0,0,0;");
    w.go();
    w.ride({{0, 0}, {30, 0}});
    check(w.session.track_command({"retry"}).empty(), "retry refused");
    const auto f = w.frame();
    check(f.target == 0 && !f.crystals && !f.held && f.custom == track::countdown, "retry kept progress");
    w.go();
    w.ride({{0, 0}, {30, 0}});
    check(w.frame().crystals == 1, "retry did not refill the crystal");
  }

  void home()
  {
    World w;
    w.play();
    w.go();
    w.ride({{0, 0}, {20, 0}});
    w.session.recover();
    check(w.session.rider.position.x == 0, "not at the last gate");
    w.wait(.1);
    check(w.frame().target == 1, "Home repeated a gate");

    World inside;
    inside.play("0,0,0,5;0,0,0,60;", "1", "0");
    inside.go();
    inside.ride({{0, 0}});
    check(inside.frame().target == 1, "passed a gate without entering it");
    inside.session.recover();
    inside.wait(.1);
    check(inside.frame().target == 1, "Home entered a gate from the inside");
  }

  void refusals()
  {
    World w;
    std::string crowd;
    for (int i = 0; i < 65; ++i)
      crowd += "0,0,0,9;";
    for (const char* gates :
         {"0,0,0,1;5,0,0,9;", "0,nan,0,9;5,0,0,9;", "986,0,0,9;5,0,0,9;", "0,0,9;5,0,0,9;", "0,,0,0,9;", ",;", crowd.c_str()})
      check(w.play(gates).starts_with("This course cannot be played"), "bad gates accepted");
    check(w.play(square, "21").starts_with("This course cannot be played"), "too many laps accepted");
    check(w.play(square, "1", "1", "5,0,0,0,0;").starts_with("This course cannot be played"), "unknown pickup accepted");
    check(!w.session.trial.custom && w.session.rider.position.x == 100, "a refusal moved the pilot");
  }

  void stock()
  {
    World w;
    check(w.session.track_command({"console", "race_2"}).empty() && stockTrack == 1, "console refused in reach");
    stockTrack = -1;
    w.session.rider.position.x = 120;
    check(!w.session.track_command({"console", "race_1"}).empty() && stockTrack == -1, "console used from afar");
    w.session.track_command({"park"});
    check(!w.session.track_command({"start", "0"}).empty() && stockTrack == -1, "stock race inside the kit");
  }
}

int main()
{
  circuit();
  sprint();
  single_frame_crosses_gates_in_order();
  forfeit();
  pickups();
  retry();
  home();
  refusals();
  stock();
}
