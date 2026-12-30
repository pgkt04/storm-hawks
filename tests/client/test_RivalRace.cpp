// The field of a stock race with scripted drivers. Link with race_flow.cpp, rivals.cpp and rival_menu.cpp.
#include "../../client/session.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <set>
#include <stdexcept>

namespace
{
  using namespace sky;

  constexpr double shadow = -1; // ride exactly where the player does

  struct Script
  {
    double pace = 0;
    int next = 0, updates = 0;
  };
  std::map<std::string, Script> scripts;
  std::map<std::string, std::string, std::less<>> disk;
  bool disk_full = false;

  Vec3 towards(const Vec3& from, const Vec3& to, double reach)
  {
    const double x = to.x - from.x, y = to.y - from.y, z = to.z - from.z, length = std::hypot(x, y, z);
    const double part = length > reach ? reach / length : 1;
    return {float(from.x + x * part), float(from.y + y * part), float(from.z + z * part)};
  }

  void follow_gates(Vec3& at, int& next, int track, double reach)
  {
    const Course course = stock_course(track);
    const Vec3 gate = course.gates[next];
    at = towards(at, gate, reach);
    if (std::hypot(at.x - gate.x, at.y - gate.y, at.z - gate.z) < .01)
      next = (next + 1) % static_cast<int>(course.gates.size());
  }
}

namespace sky
{
  RivalDriver::RivalDriver(const Racer& racer, int track, Vec3 start, float yaw, RivalLevel, uint32_t) : m_racer(&racer), m_track(track)
  {
    m_rider.position = start;
    m_rider.yaw = yaw;
    m_rider.vehicle = "bike";
    scripts[racer.name].next = 0;
  }

  void RivalDriver::update(double, double dt, const Collision&, std::span<const Vec3> others)
  {
    Script& script = scripts[m_racer->name];
    ++script.updates;
    if (script.pace == shadow)
      m_rider.position = others[0];
    else if (script.pace > 0)
      follow_gates(m_rider.position, script.next, m_track, script.pace * dt);
  }

  std::string Session::read(std::string_view file) const
  {
    const auto found = disk.find(file);
    return found == disk.end() ? std::string{} : found->second;
  }

  void Session::write(std::string_view file, const std::string& text)
  {
    if (disk_full)
      throw std::runtime_error("disk full");
    disk[std::string(file)] = text;
  }

  void Session::save()
  {
  }
}

namespace
{
  void check(bool ok, const char* why)
  {
    if (!ok)
    {
      std::fprintf(stderr, "rival race: %s\n", why);
      std::exit(1);
    }
  }

  Scene plain(float height)
  {
    Scene s;
    Mesh m;
    for (const Vec3 p : {Vec3{-900, height, -900}, {900, height, -900}, {900, height, 900}, {-900, height, 900}})
      m.vertices.push_back({p, {0, 1, 0}, 0, 0});
    m.indices = {0, 2, 1, 0, 3, 2};
    s.meshes.push_back(std::move(m));
    s.instances.push_back({0, {}});
    return s;
  }

  struct World
  {
    Audio audio;
    Session session{audio};
    Collision ground{plain(9.5f)};
    int next = 0, track = 0;

    World()
    {
      scripts.clear();
      disk.clear();
      disk_full = false;
      session.ground = &ground;
      session.menu = session.sound = false;
      session.pilots.resize(1);
      session.now = 10;
    }

    void start(int index = 0)
    {
      next = 0;
      track = index;
      session.start_race(index);
    }

    void step(double pace = 0, double dt = .05)
    {
      session.now += dt;
      if (session.trial.stock >= 0 && !session.locked())
        follow_gates(session.rider.position, next, track, pace * dt);
      session.race_tick();
    }

    void wait(double seconds, double pace = 0)
    {
      for (double t = 0; t < seconds; t += .05)
        step(pace);
    }

    void go()
    {
      for (int i = 0; session.locked(); ++i)
      {
        check(i < 200, "never unlocked");
        step();
      }
    }

    Frame frame() const
    {
      Frame f;
      f.name = "Me";
      session.race_frame(f);
      return f;
    }

    // Paces for the rivals in the order they stand on the grid.
    std::vector<std::string> pace(std::initializer_list<double> paces)
    {
      std::vector<std::string> names;
      auto pace = paces.begin();
      for (const Actor& actor : frame().actors)
      {
        names.push_back(actor.name);
        scripts[actor.name].pace = *pace++;
      }
      return names;
    }

    std::vector<std::string> order() const
    {
      std::vector<std::string> names;
      for (const Placing& line : frame().standings)
        names.push_back(line.name);
      return names;
    }
  };

  void roster()
  {
    std::set<std::string> names;
    std::set<double> skills, lanes;
    uint32_t id = 0;
    for (const Racer& racer : racers())
    {
      const Appearance& look = racer.look;
      check(racer.id == ++id && find_racer(id) == &racer, "ids do not run from 1");
      check(look.gender >= 0 && look.gender < 2 && look.hair >= 0 && look.hair < 3 && look.clothes >= 0 && look.clothes < 3, "bad look");
      for (const int dye : {look.skin, look.eyes, look.hair1, look.hair2, look.cloth1, look.cloth2})
        check(dye >= 0 && dye < 256, "bad dye");
      check(racer.skill >= 0 && racer.skill <= 1 && racer.daring >= 0 && racer.daring <= 1, "bad temper");
      names.insert(racer.name);
      skills.insert(racer.skill);
      lanes.insert(racer.lane);
    }
    check(id == 8 && names.size() == 8 && skills.size() == 8 && lanes.size() == 8 && !find_racer(0) && !find_racer(9), "wrong roster");
  }

  void grid()
  {
    std::set<std::string> seen;
    for (int run = 0; run < 24; ++run)
    {
      World w;
      Collision mine(plain(4));
      const int track = run % 2;
      if (track)
        w.session.ground = &mine;
      w.session.now += run * 3.7;
      w.start(track);
      w.step();
      const Course course = stock_course(track);
      std::vector<Vec3> places{course.spawn};
      std::set<uint32_t> ids;
      for (const Actor& actor : w.frame().actors)
      {
        const double x = actor.position.x - course.spawn.x, z = actor.position.z - course.spawn.z;
        const double ahead = x * std::sin(course.yaw) + z * std::cos(course.yaw);
        const double right = x * std::cos(course.yaw) - z * std::sin(course.yaw);
        check(ahead < .01 && ahead > -20 && std::abs(right) < 4.1, "off the start straight");
        check(std::abs(actor.position.y - (track ? 4.5 : 10)) < .01, "not on the ground");
        check(actor.look == find_racer(actor.id)->look && actor.name == find_racer(actor.id)->name, "nobody in the saddle");
        for (const Vec3& other : places)
          check(std::hypot(other.x - actor.position.x, other.z - actor.position.z) > 3.5, "skimmers overlap");
        places.push_back(actor.position);
        ids.insert(actor.id);
        seen.insert(actor.name);
      }
      check(ids.size() == 5 && w.frame().standings.size() == 6, "wrong field");
    }
    check(seen.size() == 8, "some pilots never race");
  }

  void release()
  {
    World w;
    w.start();
    w.step();
    const auto names = w.pace({50, 50, 50, 50, 50});
    const float x = w.frame().actors[0].position.x;
    w.go();
    check(scripts[names[0]].updates == 0 && w.frame().actors[0].position.x == x, "left before the player");
    w.step();
    check(scripts[names[0]].updates == 1 && w.frame().actors[0].position.x != x, "left after the player");
  }

  void places()
  {
    World w;
    w.start();
    w.step();
    const auto n = w.pace({90, 40, 80, 0, 70});
    w.go();
    w.wait(3, 60);
    check(w.order() == std::vector<std::string>{n[0], n[2], n[4], "Me", n[1], n[3]}, "wrong live order");
    const auto live = w.frame().standings;
    check(live[0].behind == 0 && live[0].time < 0 && live[3].player && w.session.rivals.place() == 4, "wrong live lines");
    for (size_t i = 1; i < live.size(); ++i)
      check(live[i].behind > live[i - 1].behind, "gaps do not grow down the field");
    w.session.trial.crystals = 2;
    w.session.trial.boosts = 1;
    w.wait(35, 60);
    auto f = w.frame();
    check(f.result == "4th place!  |  +50 gold" && w.session.current().gold == 50, "wrong pay for fourth");
    check(f.standings[3].player && std::abs(f.standings[3].time - f.elapsed) < .001, "wrong player time");
    check(f.standings[0].time > 0 && f.standings[0].time < f.standings[1].time && f.standings[2].time < f.elapsed, "wrong times");
    check(f.standings[4].name == n[1] && f.standings[4].time < 0 && f.actors.size() == 5, "a late rival left the results");
    w.wait(20);
    f = w.frame();
    check(f.standings[4].time > f.elapsed && f.standings[5].time < 0 && f.standings[5].behind > 0, "a late rival did not finish");
    check(w.session.rivals.place() == 4 && w.session.current().gold == 50, "a late rival changed the result");

    w.session.race_end(false);
    w.wait(.7);
    check(!w.session.rivals.active() && w.session.trial.stock < 0 && w.frame().standings.empty(), "rivals outlived the results");
  }

  void last()
  {
    World w;
    w.start();
    w.step();
    w.pace({90, 90, 80, 80, 70});
    w.go();
    w.wait(35, 60);
    check(w.frame().result == "6th place!  |  +25 gold", "wrong pay for last");
  }

  void tie()
  {
    World w;
    w.start();
    w.step();
    const auto n = w.pace({shadow, 0, 0, 0, 0});
    w.go();
    w.wait(35, 60);
    const auto f = w.frame();
    check(f.standings[1].name == n[0] && f.standings[1].time == f.standings[0].time, "not a tie");
    check(f.standings[0].player && f.result == "1st place!  |  +100 gold", "the player lost a tie");
  }

  void forfeit()
  {
    for (const bool early : {false, true})
    {
      World w;
      w.start();
      w.wait(2.5);
      w.pace({90, 80, 70, 60, 0});
      if (!early)
        w.go();
      w.wait(early ? .5 : 5, 95);
      check(w.session.locked() == early, "wrong moment to give up");
      w.session.race_end(true);
      w.wait(40);
      const auto f = w.frame();
      check(f.result == "No gold awarded" && w.session.current().gold == 0, "a forfeit paid");
      check(f.standings[5].player && f.standings[5].time < 0 && f.standings[3].time > 0 && f.standings[4].time < 0, "wrong forfeit order");
    }
  }

  void solo()
  {
    for (const bool off : {false, true})
    {
      World w;
      if (off)
        w.session.rivals.level = RivalLevel::off;
      else
        check(w.session.rival_command({"solo"}).empty(), "solo refused");
      w.start();
      w.go();
      check(w.frame().standings.empty() && w.frame().actors.empty() && !w.session.rivals.active(), "company in a solo trial");
      w.wait(35, 60);
      check(w.frame().result == "1st place!  |  +100 gold", "medal times changed");
      w.session.race_end(false);
      w.wait(.7);
      w.start();
      check(w.session.rivals.active() != off, "solo lasted more than one race");
    }
    World slow;
    slow.session.rivals.solo = true;
    slow.start();
    slow.go();
    slow.wait(110, 18);
    check(slow.frame().result == "Finished!  |  +25 gold", "slow solo wording changed");
  }

  void duel()
  {
    for (const bool win : {false, true})
    {
      World w;
      w.session.rivals.solo = true;
      scripts["Nyla"].pace = win ? 50 : 80;
      check(w.session.rival_command({"duel", "4", "0"}).empty() && w.session.trial.stock == 0, "duel refused");
      check(w.session.rival_command({"duel", "4", "0"}) == "A race is already under way.", "two duels at once");
      w.go();
      check(w.order().size() == 2 && w.frame().actors[0].name == "Nyla", "wrong opponent");
      w.wait(35, 60);
      check(w.frame().result == (win ? "1st place!  |  +100 gold" : "2nd place!  |  +25 gold"), "wrong duel pay");
      w.session.race_end(false);
      w.wait(.7);
      w.start();
      check(w.order().size() == 6, "the duel lasted more than one race");
    }
  }

  void no_ground()
  {
    World w;
    w.session.ground = nullptr;
    w.start();
    w.go();
    w.wait(35, 60);
    check(w.frame().result == "1st place!  |  +100 gold" && w.order().size() == 6, "race failed without a level");
  }

  void menu()
  {
    World w;
    Session& s = w.session;
    disk["rivals.dat"] = "hard";
    auto rows = s.rival_query({});
    check(rows.size() == 9 && rows[0] == Row{"level", "hard"} && rows[1] == Row{"racer", "1", racers()[0].name}, "wrong rows");
    check(s.rival_command({"level", "easy"}).empty() && disk["rivals.dat"] == "easy" && s.rivals.level == RivalLevel::easy, "not kept");
    check(!s.rival_command({"level", "brutal"}).empty() && disk["rivals.dat"] == "easy", "unknown level kept");
    disk_full = true;
    check(!s.rival_command({"level", "off"}).empty() && s.rivals.level == RivalLevel::easy, "unsaved level used");
    disk_full = false;

    for (const Parts& bad : {Parts{}, {"duel"}, {"duel", "0", "0"}, {"duel", "9", "0"}, {"duel", "12", "0"}, {"duel", "1", "2"}, {"x"}})
      check(!s.rival_command(bad).empty(), "nonsense accepted");
    s.menu = true;
    check(!s.rival_command({"duel", "1", "1"}).empty(), "duel from the roster");
    check(!s.rival_command({"solo"}).empty() && !s.rivals.solo, "solo from the roster");
    s.menu = false;
    s.rider.transform_until = s.now + 1;
    check(!s.rival_command({"solo"}).empty() && !s.rivals.solo, "a refused race left solo behind");
    s.rider.transform_until = 0;
    s.rider.vehicle = "bike";
    s.rider.speed = 20;
    check(!s.rival_command({"duel", "1", "1"}).empty(), "duel at full speed");
    s.rider.speed = 0;
    s.rival_command({"level", "off"});
    check(!s.rival_command({"duel", "1", "1"}).empty() && s.trial.stock < 0 && !s.rivals.duel, "duel without rivals");
    s.rival_command({"level", "normal"});
    check(s.rival_command({"duel", "1", "1"}).empty() && s.trial.stock == 1, "parked duel refused");

    World damaged;
    disk["rivals.dat"] = "??";
    check(damaged.session.rival_query({})[0][1] == "normal", "damaged choice used");
  }
}

int main()
{
  roster();
  grid();
  release();
  places();
  last();
  tie();
  forfeit();
  solo();
  duel();
  no_ground();
  menu();
}
