#include "dust.hpp"
#include <algorithm>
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
    follow(m_pilot, now, source, std::span(m_puffs).first<pilot_capacity>(), m_next);
  }

  void Dust::update(float now, std::span<const Actor> actors)
  {
    const auto ring = std::span(m_puffs).last<rival_capacity>();
    for (Trail& trail : m_rivals)
    {
      if (!trail.id)
        continue;
      const auto actor = std::ranges::find(actors, trail.id, &Actor::id);
      if (actor == actors.end() || !actor->sand)
        trail = {};
      else
        follow(trail, now, actor->sand, ring, m_next_rival);
    }
    for (const Actor& actor : actors)
    {
      if (!actor.id || !actor.sand || std::ranges::find(m_rivals, actor.id, &Trail::id) != m_rivals.end())
        continue;
      const auto spare = std::ranges::find(m_rivals, 0u, &Trail::id);
      if (spare == m_rivals.end())
        return;
      *spare = {actor.sand, now, 0, actor.id};
    }
  }

  void Dust::follow(Trail& trail, float now, const std::optional<Vec3>& source, std::span<Puff> ring, size_t& next)
  {
    const float dt = now - std::exchange(trail.seconds, now);
    const auto from = std::exchange(trail.source, source);
    if (!source || !from)
    {
      trail.travelled = 0;
      return;
    }
    const Vec3 moved{source->x - from->x, source->y - from->y, source->z - from->z};
    const float distance = std::hypot(moved.x, moved.y, moved.z);
    // Respawns and race starts move the bike without driving it.
    if (distance > 6 + 130 * dt)
    {
      trail.travelled = 0;
      return;
    }
    trail.travelled += distance;
    while (trail.travelled >= spacing)
    {
      trail.travelled -= spacing;
      const float back = trail.travelled / distance;
      ring[next] = puff({source->x - moved.x * back, source->y - moved.y * back, source->z - moved.z * back}, now);
      next = (next + 1) % ring.size();
    }
  }

  Dust::Puff Dust::puff(Vec3 at, float now)
  {
    const float up = roll(-1, 1), heading = roll(0, 2 * pi);
    const float out = roll(.1243f, .6106f) * std::sqrt(1 - up * up);
    at.x += out * std::cos(heading);
    at.z += out * std::sin(heading);
    return {at, now, roll(.7f, 1), roll(.4f, pi)};
  }

  float Dust::roll(float low, float high)
  {
    return std::uniform_real_distribution<float>(low, high)(m_random);
  }
}
