// Synthetic positions only: no window, device or game resources.
#include "../../client/dust.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <stdexcept>
#include <utility>
#include <vector>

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
    require(d.live() == static_cast<int>(Dust::pilot_capacity), "sand is not bounded");
    require(
      std::ranges::any_of(d.dust.puffs(), [&](const Dust::Puff& p) { return std::abs(p.position.z - d.at.z) < 1.2f; }),
      "sand fell behind a fast bike"
    );
  }

  Actor rider(uint32_t id, float x)
  {
    Actor a;
    a.model = "bike";
    a.id = id;
    a.sand = Vec3{x, 2, 0};
    return a;
  }

  void rivals()
  {
    Dust dust;
    float now = 5;
    std::vector<Actor> actors{rider(4, 0), rider(9, 50)};
    const auto near = [&](float x)
    {
      return std::ranges::count_if(
        dust.puffs(), [&](const Dust::Puff& p) { return now - p.born < Dust::life && std::abs(p.position.x - x) < .62f; }
      );
    };
    const auto step = [&](float speed)
    {
      now += tick;
      for (Actor& a : actors)
        if (a.sand)
          a.sand->z += speed * tick;
      std::ranges::reverse(actors);
      dust.update(now, std::span<const Actor>(actors));
    };
    for (int i = 0; i < 61; ++i)
      step(30);
    require(std::abs(near(0) - 60) <= 1 && std::abs(near(50) - 60) <= 1, "two rivals changing order do not each leave a trail");
    require(dust.puffs().size() == Dust::capacity && near(25) == 0, "sand was drawn from one rival to the other");

    // One leaves the ground while the other leaves the race. Coming back must not fill the gap.
    const auto before = near(0) + near(50);
    actors.resize(1);
    const auto contact = std::exchange(actors[0].sand, std::nullopt);
    step(30);
    require(near(0) + near(50) <= before, "a rival without contact raised sand");
    actors[0].sand = Vec3{contact->x, 2, contact->z + 20};
    step(0);
    require(near(0) + near(50) <= before, "a landing rival filled in the jump");
  }

  // More fast rivals than there is sand for must leave the pilot's alone.
  void crowded()
  {
    Drive d;
    std::vector<Actor> actors;
    for (uint32_t id = 1; id <= 12; ++id)
      actors.push_back(rider(id, 100.f * static_cast<float>(id)));
    for (int i = 0; i < 121; ++i)
    {
      for (Actor& a : actors)
        a.sand->z += 85 * tick;
      d.step(30);
      d.dust.update(d.now, std::span<const Actor>(actors));
    }
    const auto own = std::ranges::count_if(
      d.dust.puffs(), [&](const Dust::Puff& p) { return d.now - p.born < Dust::life && std::abs(p.position.x - 10) < .62f; }
    );
    require(std::abs(own - 120) <= 2, "rivals took the pilot's sand");
  }
}

int main()
{
  try
  {
    driving();
    leaving_the_ground();
    top_speed();
    rivals();
    crowded();
    return 0;
  }
  catch (const std::exception& e)
  {
    std::fprintf(stderr, "Dust: %s\n", e.what());
    return 1;
  }
}
