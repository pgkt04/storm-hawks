#pragma once
#include "rider.hpp"
#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace sky
{
  struct Trial;

  // A computer-controlled pilot. The same people hang around town between races.
  struct Racer
  {
    uint32_t id; // Actor::id, from 1
    const char* name;
    Appearance look;
    double skill;  // 0 slow .. 1 fast
    double daring; // 0 brakes early .. 1 cuts corners
    double lane;   // metres right of the racing line
  };
  std::span<const Racer> racers();
  const Racer* find_racer(uint32_t id);

  enum class RivalLevel
  {
    off,
    easy,
    normal,
    hard
  };

  // Steers one rival around a stock course with the pilot's own physics.
  class RivalDriver
  {
  public:
    RivalDriver(const Racer& racer, int track, Vec3 start, float yaw, RivalLevel level, uint32_t seed);
    // others holds every other racer's position, the player's included.
    void update(double now, double dt, const Collision& ground, std::span<const Vec3> others);

    const Rider& rider() const
    {
      return m_rider;
    }

  private:
    // A pickup of the course near enough to the line to reach.
    struct Prize
    {
      Vec3 position;
      bool crystal;
      double place, across; // metres along the lap and right of the line
      double taken = -1e6;
    };

    bool on_road(double ahead) const;
    double corner_speed(double reach, double rate) const;
    double settle(double stick, double dt);
    const Prize* tempting(double now, double lead) const;
    void collect(double now);
    void boost(double now);
    void recover(double now, const Collision& ground);

    const Racer* m_racer;
    Rider m_rider;
    int m_track;
    uint32_t m_seed;
    std::vector<Prize> m_prizes;
    double m_pace = 0, m_nerve = 0, m_phase = 0; // cruising speed, share of the grip used, weave
    double m_flair = 0;                          // chance to fly where the road would do
    double m_place = 0, m_best = 0, m_idle = 0;  // metres along the lap, and seconds since that grew
    double m_clock = 0, m_offset = 0, m_dodge = 0, m_leaning = 1, m_folded = -100, m_rescued = -100, m_boosted = -100;
    int m_lap = 0, m_lean = 0, m_held = 0, m_rescues = 0;
    bool m_push = true;
  };

  struct Crossing
  {
    float at; // 0..1 along the step
    size_t gate;
    bool leaves;
  };
  // Edges of the gate spheres met in one step, in travel order. A fresh rider enters the gates it stands in.
  std::vector<Crossing> gates_crossed(const Course& course, const Vec3& from, const Vec3& to, bool fresh);

  // The field of a stock race: start grid, laps, places and finish times.
  class Rivals
  {
  public:
    RivalLevel level = RivalLevel::normal;
    uint32_t duel = 0;   // racer to meet alone in the next race
    bool solo = false;   // leave the next race to the pilot
    bool loaded = false; // level has been read from the profile

    void start(const Course& course, int track, uint32_t seed);
    // Called every tick from the countdown until the results are dismissed.
    void tick(double now, const Trial& trial, const Rider& player, const Collision* ground);
    void frame(Frame& f, const Trial& trial, double now) const;
    void stop();
    bool active() const;
    int place() const;    // the player's, from 1
    int entrants() const; // the player included

  private:
    struct State;
    std::shared_ptr<State> m_state; // never shared: it lets a Session link without the race
  };
}
