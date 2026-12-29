// Synthetic positions only: no window, device or game resources.
#include "../../client/dust.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <stdexcept>

namespace
{
  using namespace sky;
  constexpr float tick = 1.f / 60;

  void require(bool ok, const char* why)
  {
    if (!ok)
      throw std::runtime_error(why);
  }

  struct Drive
  {
    Dust dust;
    Vec3 at{10, 2, 20};
    float now = 5;

    void step(float speed, bool contact = true)
    {
      now += tick;
      at.z += speed * tick;
      dust.update(now, contact ? std::optional(at) : std::nullopt);
    }

    auto live() const
    {
      return std::ranges::count_if(dust.puffs(), [&](const Dust::Puff& p) { return now - p.born < Dust::life; });
    }
  };

  void driving()
  {
    Drive d;
    for (int i = 0; i < 30; ++i)
      d.step(0);
    require(!d.live(), "a parked bike raised sand");
    const float start = d.at.z;
    for (int i = 0; i < 60; ++i)
      d.step(30);
    require(std::abs(d.live() - 60) <= 1, "sand is not dropped every half metre");
    for (const auto& p : d.dust.puffs())
    {
      if (d.now - p.born >= Dust::life)
        continue;
      require(p.position.y == 2, "sand left the ground");
      require(std::abs(p.position.x - 10) < .62f && p.position.z > start - .62f && p.position.z < d.at.z + .62f, "sand is off the track");
    }
    for (int i = 0; i < 121; ++i)
      d.step(0);
    require(!d.live(), "sand never settled");
  }

  void leaving_the_ground()
  {
    Drive d;
    d.step(0);
    for (int i = 0; i < 60; ++i)
      d.step(40, false);
    require(!d.live(), "an airborne bike raised sand");
    d.step(40);
    require(!d.live(), "landing filled in the jump");
    d.step(40);
    require(d.live() == 1, "landing raised no sand");
    d.at.x += 300;
    d.step(0);
    require(d.live() == 1, "a respawn drew sand across the map");
  }

  // Top speed drops more puffs than fit. The bike must keep the newest.
  void top_speed()
  {
    Drive d;
    for (int i = 0; i < 180; ++i)
      d.step(85);
    require(d.live() == static_cast<int>(Dust::capacity), "sand is not bounded");
    require(
      std::ranges::any_of(d.dust.puffs(), [&](const Dust::Puff& p) { return std::abs(p.position.z - d.at.z) < 1.2f; }),
      "sand fell behind a fast bike"
    );
  }
}

int main()
{
  try
  {
    driving();
    leaving_the_ground();
    top_speed();
    return 0;
  }
  catch (const std::exception& e)
  {
    std::fprintf(stderr, "Dust: %s\n", e.what());
    return 1;
  }
}
