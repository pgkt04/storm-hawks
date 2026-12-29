#include "dust.hpp"
#include <cmath>
#include <numbers>
#include <utility>

namespace sky
{
  namespace
  {
    constexpr float spacing = .5f; // metres driven per puff
    constexpr float pi = std::numbers::pi_v<float>;
  }

  void Dust::update(float now, const std::optional<Vec3>& source)
  {
    const float dt = now - std::exchange(m_seconds, now);
    const auto from = std::exchange(m_source, source);
    if (!source || !from)
    {
      m_travelled = 0;
      return;
    }
    const Vec3 moved{source->x - from->x, source->y - from->y, source->z - from->z};
    const float distance = std::hypot(moved.x, moved.y, moved.z);
    // Respawns and race starts move the bike without driving it.
    if (distance > 6 + 130 * dt)
    {
      m_travelled = 0;
      return;
    }
    m_travelled += distance;
    while (m_travelled >= spacing)
    {
      m_travelled -= spacing;
      const float back = m_travelled / distance;
      drop({source->x - moved.x * back, source->y - moved.y * back, source->z - moved.z * back});
    }
  }

  void Dust::drop(Vec3 at)
  {
    const float up = roll(-1, 1), heading = roll(0, 2 * pi);
    const float out = roll(.1243f, .6106f) * std::sqrt(1 - up * up);
    at.x += out * std::cos(heading);
    at.z += out * std::sin(heading);
    m_puffs[m_next] = {at, m_seconds, roll(.7f, 1), roll(.4f, pi)};
    m_next = (m_next + 1) % capacity;
  }

  float Dust::roll(float low, float high)
  {
    return std::uniform_real_distribution<float>(low, high)(m_random);
  }
}
