#pragma once
#include "runtime.hpp"
#include <array>
#include <optional>
#include <random>
#include <span>

namespace sky
{
  // Sand kicked up behind the bike, with the values of vfx/particles/skimmer_sand_kickedup.xml.
  class Dust
  {
  public:
    struct Puff
    {
      Vec3 position;
      float born = -1e9f, size = 0, turn = 0;
    };

    static constexpr size_t capacity = 300;
    static constexpr float life = 2;

    // source is where the rear wheel meets the ground, if it does.
    void update(float now, const std::optional<Vec3>& source);

    // In no order. A puff older than life is gone.
    std::span<const Puff> puffs() const
    {
      return m_puffs;
    }

  private:
    std::array<Puff, capacity> m_puffs;
    size_t m_next = 0;
    std::optional<Vec3> m_source;
    float m_seconds = 0, m_travelled = 0;
    std::minstd_rand m_random;

    void drop(Vec3 at);
    float roll(float low, float high);
  };
}
