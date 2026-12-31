#include "../../client/rivalry.hpp"
#include "../../client/canvas.hpp"
#include "../../client/game.hpp"
#include <cmath>
#include <filesystem>
#include <stdexcept>
#include <vector>
#ifdef __APPLE__
#include <unistd.h>
#else
#include <windows.h>
#endif

namespace
{
  std::string chosen = "normal", refusal;
  std::vector<std::string> sent;
}

// The panel's side of the game: the saved level and every command it receives.
namespace sky
{
  Rows Game::query(const std::string& request)
  {
    return request == "rivals" ? Rows{{"level", chosen}} : Rows{};
  }

  std::string Game::command(const std::string& request)
  {
    sent.push_back(request);
    const std::string level = "rivals|level|";
    if (refusal.empty() && request.starts_with(level))
      chosen = request.substr(level.size());
    return refusal;
  }
}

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
#ifdef __APPLE__
    const Path path = old / ("rivalry-test-" + std::to_string(getpid()));
#else
    const Path path = old / ("rivalry-test-" + std::to_string(GetCurrentProcessId()));
#endif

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

  Actor racer(uint32_t id, float x)
  {
    Actor a;
    a.id = id;
    a.name = "Racer";
    a.model = "bike";
    a.clip = "ride";
    a.position.x = x;
    return a;
  }

  void with_rivals()
  {
    Rivalry board;
    town(board);
    require(board.personalBest(0, "Jay") == 6.f && board.select(0, 0), "no ghost to challenge");
    auto f = countdown(0, "Rae", 200);
    f.actors.insert(f.actors.begin(), racer(1, -500));
    f.actors.push_back(racer(2, -600));
    f.actors.push_back(racer(3, -700));
    f.standings.resize(4);
    // The last actor is a rival however it is drawn.
    f.actors.back().ghost = true;
    board.update(f);
    for (int tick = 0; tick < 3; ++tick)
    {
      f.target = 1;
      f.raceClock = .0625f * tick;
      board.update(f);
      require(f.actors.size() == 4 && f.actors.back().id == 3, "a rival was removed or a ghost joined a race with rivals");
    }
    town(board);

    // trial() moves the first actor, so the pilot leads the list here.
    auto race = countdown(0, "Rae", 200);
    race.actors.push_back(racer(1, -500));
    race.actors.push_back(racer(2, -600));
    race.standings.resize(3);
    require(board.select(0, 0), "lost the ghost");
    board.update(race);
    require(race.rivalry.find("Ghost") == std::string::npos, "a race with rivals named a ghost");
    town(board);
    require(board.select(0, 0), "lost the ghost");
    const auto status = trial(board, race, 56);
    require(status == "New personal best", "a race with rivals was judged against a ghost or not recorded");
    require(board.personalBest(0, "Rae") == 5.5f, "a race with rivals did not count");

    Rivalry reloaded;
    town(reloaded);
    require(reloaded.personalBest(0, "Rae") == 5.5f && reloaded.select(0, 0), "a race with rivals left no ghost");
    auto chase = countdown(0, "Jay", 10);
    reloaded.update(chase);
    chase.target = 1;
    chase.raceClock = .0625f;
    reloaded.update(chase);
    require(
      chase.actors.size() == 2 && chase.actors.back().model == "plane" && std::abs(chase.actors.back().position.x - 200.125f) < .001f,
      "the ghost was recorded from a rival"
    );
  }

  struct Panel
  {
    static constexpr int width = 1280, height = 720;
    Rivalry board;
    Frame frame;
    bool open = true;
    std::vector<uint32_t> pixels = std::vector<uint32_t>(width * height);
    // The stubs above never touch the game itself.
    alignas(Game) std::byte game[sizeof(Game)]{};

    Panel()
    {
      ui::clear_input();
      sent.clear();
      frame.mode = "world";
      frame.name = "Jay";
      tick();
    }

    void tick()
    {
      ui::begin_input(width, height);
      ui::begin_paint(pixels.data(), width, height);
      open = board.draw(reinterpret_cast<Game&>(game), frame);
      ui::end_paint();
      ui::end_input();
    }

    void press(unsigned key)
    {
#ifdef __APPLE__
      ui::message({EventKind::keyDown, key});
      ui::message({EventKind::keyUp, key});
#else
      ui::message(nullptr, WM_KEYDOWN, key, 0);
      ui::message(nullptr, WM_KEYUP, key, 0);
#endif
      tick();
    }

    // Offsets from the centre of the window, in design units.
    void click(int x, int y)
    {
#ifdef __APPLE__
      for (const auto kind : {EventKind::move, EventKind::press, EventKind::release})
      {
        ui::message({kind, kind == EventKind::move ? 0u : VK_LBUTTON, width / 2 + x, height / 2 + y});
        tick();
      }
#else
      const LPARAM at = MAKELPARAM(width / 2 + x, height / 2 + y);
      for (const UINT msg : {WM_MOUSEMOVE, WM_LBUTTONDOWN, WM_LBUTTONUP})
      {
        ui::message(nullptr, msg, msg == WM_LBUTTONDOWN ? MK_LBUTTON : 0, at);
        tick();
      }
#endif
    }
  };

  void panel()
  {
    constexpr int row = 72, start = 112, ghost = 198;
    {
      Panel p;
      const std::pair<int, const char*> buttons[]{{198, "off"}, {250, "easy"}, {302, "normal"}, {354, "hard"}};
      for (const auto& [x, level] : buttons)
      {
        p.click(x, row);
        require(p.open && chosen == level && sent.back() == std::string("rivals|level|") + level, "a click chose the wrong level");
      }
      const size_t count = sent.size();
      p.click(354, row);
      require(sent.size() == count, "the current level was saved again");
      for (const char* level : {"off", "easy", "normal", "hard"})
      {
        p.press('R');
        require(p.open && chosen == level, "the R key did not step through the levels");
      }
      p.click(240, start);
      require(!p.open && p.board.choice == 0 && sent.back() == "rivals|level|hard", "a race did not start with the chosen level");
    }
    {
      Panel p;
      p.click(240, ghost);
      require(
        !p.open && p.board.choice == 0 && sent == std::vector<std::string>{"rivals|solo"} && chosen == "hard",
        "a ghost challenge was not solo or changed the level"
      );
    }
    {
      Panel p;
      refusal = "Can't save.";
      p.click(198, row);
      require(p.open && chosen == "hard", "a refused level was accepted");
      p.click(240, ghost);
      require(p.open && p.board.choice < 0, "a ghost challenge started without a solo race");
      refusal.clear();
    }
    {
      Panel p;
      p.frame.mode = "race";
      p.click(240, ghost);
      p.click(240, start);
      require(p.open && sent.empty(), "a race started away from town");
    }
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

    panel();
    with_rivals();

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
