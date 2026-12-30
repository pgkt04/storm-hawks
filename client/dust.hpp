#pragma once
#include "runtime.hpp"
#include <array>
#include <optional>
#include <random>
#include <span>

namespace sky
{
  // Sand kicked up behind bikes, with the values of vfx/particles/skimmer_sand_kickedup.xml.
  class Dust
  {
  public:
    struct Puff
    {
      Vec3 position;
      float born = -1e9f, size = 0, turn = 0;
    };

    static constexpr size_t pilot_capacity = 300, rival_capacity = 600, capacity = pilot_capacity + rival_capacity;
    static constexpr float life = 2;

    // source is where the pilot's rear wheel meets the ground, if it does.
    void update(float now, const std::optional<Vec3>& source);
    // The same for everybody else, by Actor::id and Actor::sand. Rivals share their own puffs, so they never thin the pilot's.
    void update(float now, std::span<const Actor> actors);

    // In no order. A puff older than life is gone.
    std::span<const Puff> puffs() const
    {
      return m_puffs;
    }

  private:
    struct Trail
    {
      std::optional<Vec3> source;
      float seconds = 0, travelled = 0;
      uint32_t id = 0;
    };

    std::array<Puff, capacity> m_puffs;
    size_t m_next = 0, m_next_rival = 0;
    Trail m_pilot;
    std::array<Trail, 8> m_rivals;
    std::minstd_rand m_random;

    void follow(Trail& trail, float now, const std::optional<Vec3>& source, std::span<Puff> ring, size_t& next);
    Puff puff(Vec3 at, float now);
    float roll(float low, float high);
  };
}
