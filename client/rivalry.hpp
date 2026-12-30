#pragma once
#include "runtime.hpp"
#include <array>
#include <string_view>

namespace sky
{
  class Game;

  class Rivalry
  {
  public:
    explicit Rivalry(bool record = true) : m_enabled(record)
    {
    }

    bool draw(Game&, const Frame&);
    void reset();
    void update(Frame&);

    // A selection queues a replay, never a race result. The host starts the
    // actual RaceInfo session after draw(), reading choice before reset().
    int choice = -1;
    bool select(int track, int row = -1);
    float personalBest(int track, std::string_view pilot);

  private:
    struct Sample
    {
      float clock;
      Vec3 position;
      float yaw, pitch, roll, scale, phase;
      uint32_t form;
      char clip[16];
    };

    struct Score
    {
      char name[64]{};
      float time = 0;
      std::array<float, 5> splits{};
      int crystals = 0, boosts = 0;
      uint32_t count = 0;
    };

    struct Run
    {
      Score score;
      std::vector<Sample> path;
      bool valid(int track) const;
      Actor pose(float clock) const;
    };

    struct Board
    {
      std::vector<Run> bests;
      bool loaded = false, damaged = false;
      std::string warning;
      bool load(int track);
      bool save(int track) const;
      void rank();
    };

    static std::string clock_text(float seconds);
    Board& board(int track);
    bool sample(const Frame&, bool gate);
    void finish(const Frame&);
    void clear_race();

    bool m_enabled;
    std::array<Board, 2> m_courses;
    int m_page = 0, m_row = 0;
    int m_challenge = -1, m_ghost = -1;
    float m_last_world_time = 0;
    bool m_ghost_done = false;
    int m_race = -1, m_passed = 0;
    Run m_current;
    std::string m_status, m_fault;
  };
}
