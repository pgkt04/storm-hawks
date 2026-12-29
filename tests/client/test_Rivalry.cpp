#include "../../client/rivalry.hpp"
#include <cmath>
#include <filesystem>
#include <stdexcept>
#include <windows.h>

namespace
{
  using namespace sky;
  namespace fs = std::filesystem;

  void require(bool ok, const char* message)
  {
    if (!ok)
      throw std::runtime_error(message);
  }

  struct Scratch
  {
    const Path old = fs::current_path();
    const Path path = old / ("rivalry-test-" + std::to_string(GetCurrentProcessId()));

    Scratch()
    {
      require(fs::create_directory(path), "private test directory unavailable");
      fs::current_path(path);
    }

    ~Scratch()
    {
      fs::current_path(old);
      fs::remove_all(path);
    }
  };

  Frame countdown(int track, const char* name, float x)
  {
    Frame f;
    f.mode = "race";
    f.name = name;
    f.space = track ? "cave_track" : "saharr_test_2";
    f.trackId = track;
    f.raceClock = -3;
    f.totalLaps = track ? 1 : 2;
    f.laps = 1;
    f.gates.resize(3);
    f.target = 0;
    Actor rider;
    rider.pilot = true;
    rider.model = "plane";
    rider.clip = "leftplane";
    rider.position.x = x;
    rider.yaw = 3.1f;
    rider.phase = .95f;
    f.actors.push_back(rider);
    return f;
  }

  void town(Rivalry& board, float seconds = 20)
  {
    Frame f;
    f.mode = "world";
    f.seconds = seconds;
    board.update(f);
  }

  // Synthetic gate observations, not a driver or a script action. The live HUD
  // and the official finish use different clock origins in RaceInfo.
  std::string trial(Rivalry& board, Frame f, int ticks, bool finish = true)
  {
    board.update(f);
    const int sectors = 3 * f.totalLaps;
    for (int i = 0; i <= ticks; ++i)
    {
      f.raceClock = i * .125f;
      const int step = i * sectors / ticks;
      f.laps = i == ticks ? f.totalLaps : 1 + step / 3;
      f.target = i == ticks ? -1 : (step + 1) % 3;
      f.raceFinished = finish && i == ticks;
      f.elapsed = i == ticks ? f.raceClock - 1.5f : std::round(f.raceClock * 10.f) * .1f;
      if (i > 0)
      {
        auto& rider = f.actors.front();
        rider.position.x += .25f;
        rider.yaw = -3.1f;
        rider.phase = .05f;
      }
      board.update(f);
    }
    f.mode = "results";
    board.update(f);
    town(board);
    return f.rivalry;
  }

  void run()
  {
    Scratch scratch;
    Rivalry automated(false);
    trial(automated, countdown(0, "Auto", 10), 72);
    require(!fs::exists("saharr.times"), "automated driver wrote a ghost");

    Rivalry board;
    auto custom = countdown(0, "Kit", 5);
    custom.trackId = -1;
    trial(board, custom, 72);
    trial(board, countdown(0, "Retired", 20), 72, false);
    require(!fs::exists("saharr.times"), "forfeit or custom course produced a record");
    trial(board, countdown(0, "Jay", 10), 96);
    trial(board, countdown(0, "Sky", 40), 72);
    trial(board, countdown(0, "Sky", 80), 120);
    trial(board, countdown(1, "Sky", -50), 144);

    Rivalry loaded;
    require(
      loaded.personalBest(0, "Sky") == 7.5f && loaded.personalBest(0, "Jay") == 10.5f && loaded.personalBest(1, "Sky") == 16.5f,
      "best times did not survive reload by pilot and course"
    );
    require(!loaded.select(0, 2) && !loaded.select(1, 1), "slower run duplicated the leaderboard entry");
    town(loaded);
    require(loaded.select(0, 0) && loaded.choice == 0, "could not challenge the fastest pilot");
    loaded.reset();
    town(loaded); // Frozen town frame between selection and the deferred race start.
    auto f = countdown(0, "Jay", 10);
    loaded.update(f);
    f.target = 1;
    f.raceClock = .0625f;
    loaded.update(f);
    loaded.update(f);
    require(
      f.actors.size() == 2 && f.actors.front().pilot && !f.actors.back().pilot && f.actors.back().ghost,
      "ghost missing, duplicated or treated as the pilot"
    );
    const auto& ghost = f.actors.back();
    require(
      std::abs(ghost.position.x - 40.125f) < .001f && ghost.model == "plane" && ghost.clip == "leftplane",
      "wrong opponent, slower run or incorrect replay interpolation"
    );
    require(std::abs(ghost.yaw) > 3.1f && (ghost.phase < .01f || ghost.phase > .99f), "ghost spun or reversed animation at a wrap");
    f.target = -1;
    loaded.update(f);
    require(
      f.actors.size() == 1 && loaded.personalBest(0, "Jay") == 10.5f, "abandoned challenge kept a ghost or replaced an existing best"
    );
    town(loaded);
    require(loaded.select(0, 0), "lost the opponent after abandoning");
    loaded.reset();
    const auto result = trial(loaded, countdown(0, "Jay", 15), 60);
    require(
      result.find("Won") != std::string::npos && loaded.personalBest(0, "Jay") == 6.f,
      "winning challenge did not compare with the selected ghost and record the faster time"
    );

    fs::resize_file("cave.times", 7);
    Rivalry damaged;
    require(
      damaged.personalBest(0, "Jay") == 6.f && !damaged.select(1, 0), "truncated archive was replayed or invalidated the other course"
    );
    trial(damaged, countdown(1, "Jay", 0), 144);
    require(
      fs::file_size("cave.times") == 7 && damaged.personalBest(1, "Jay") == 16.5f, "damaged archive overwritten or session result lost"
    );
  }
}

int main()
{
  run();
}
