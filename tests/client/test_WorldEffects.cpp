// Synthetic frames only: no window, device, game resources or scripts.
#include "../../client/effects.hpp"
#include "../../client/track.hpp"
#ifdef __APPLE__
#include "../../client/map_view.hpp"
#else
#include <DirectXMath.h>
#endif
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <numbers>
#include <stdexcept>

namespace
{
  using namespace sky;
  constexpr float width = 1280, height = 720, tick = 1.f / 60;

  void require(bool ok, const char* why)
  {
    if (!ok)
      throw std::runtime_error(why);
  }

  int alpha(ui::Color c)
  {
    return static_cast<int>(c >> 24);
  }

  int red(ui::Color c)
  {
    return static_cast<int>(c >> 16 & 255);
  }

  int blue(ui::Color c)
  {
    return static_cast<int>(c & 255);
  }

  // What one frame submitted, in vertices. masked is the strongest alpha over a readout.
  struct Ink
  {
    int visible = 0, blue = 0, gold = 0, total = 0;
    int masked = 0;
  };

  struct Stage
  {
    Effects effects;
    Frame f;
    // Actor-space exhausts, as the bike clip poses them.
    JetSockets sockets{{{{-.58f, 1.4f, -1.43f}, {.59f, 1.4f, -1.43f}}}, {{{-.24f, 1.49f, -1.14f}, {.25f, 1.49f, -1.14f}}}};

    Stage()
    {
      f.mode = "world";
      f.space = "saharr_test_2";
      f.vehicle = "avatar";
      f.seconds = 10;
      f.actors.push_back({"avatar", {}});
      f.actors[0].pilot = true;
    }

    void vehicle(const char* name)
    {
      f.vehicle = f.actors[0].model = name;
    }

    Vec3 world(Vec3 p) const
    {
      const float c = std::cos(f.heading), s = std::sin(f.heading);
      return {f.player.x + p.x * c + p.z * s, f.player.y + p.y, f.player.z + p.z * c - p.x * s};
    }

    Ink draw()
    {
      f.actors[0].position = f.player;
      f.actors[0].yaw = f.heading;
      f.focus = {f.player.x, f.player.y + 1.55f, f.player.z};
      f.camera = {f.focus.x - 8.7f * std::sin(f.heading), f.focus.y + 2.75f, f.focus.z - 8.7f * std::cos(f.heading)};
      ui::begin_input(static_cast<int>(width), static_cast<int>(height));
      JetSockets jets;
      for (size_t i = 0; i < 2; ++i)
      {
        jets.thrust[i] = world(sockets.thrust[i]);
        jets.pipe[i] = world(sockets.pipe[i]);
      }
      effects.draw(f, f.vehicle == "avatar" ? nullptr : &jets);
      ui::end_input();
      return inspect();
    }

    Ink inspect() const
    {
      Ink ink;
      const auto& [vertices, indices] = effects.drawn();
      ink.total = static_cast<int>(vertices.size());
      for (const auto& v : vertices)
      {
        require(std::isfinite(v.x) && std::isfinite(v.y), "non-finite effect vertex");
        if (!alpha(v.color))
          continue;
        ++ink.visible;
        ink.blue += blue(v.color) > red(v.color);
        ink.gold += red(v.color) == 255;
      }
      // Rasterization interpolates alpha, so inspect edges and not only vertices.
      require(indices.size() % 3 == 0, "incomplete effect triangle");
      for (size_t i = 0; i < indices.size(); ++i)
      {
        const auto& a = vertices.at(indices[i]);
        const auto& b = vertices.at(indices[i % 3 == 2 ? i - 2 : i + 1]);
        for (int n = 0; n <= 8; ++n)
        {
          const float t = static_cast<float>(n) / 8;
          const float x = std::lerp(a.x, b.x, t), y = std::lerp(a.y, b.y, t);
          const float strength = std::lerp(static_cast<float>(alpha(a.color)), static_cast<float>(alpha(b.color)), t);
          if (strength > 24 && x >= 0 && x < width && (y < 100 || y > height - 106))
            ink.masked = std::max(ink.masked, static_cast<int>(strength));
        }
      }
      return ink;
    }

    // How many pieces of a trail's halo cover a pixel.
    int layers(float x, float y) const
    {
      const auto& [vertices, indices] = effects.drawn();
      int count = 0;
      for (size_t i = 0; i + 2 < indices.size(); i += 3)
      {
        int side = 0;
        bool halo = true;
        for (size_t n = 0; n < 3; ++n)
        {
          const auto& a = vertices[indices[i + n]];
          const auto& b = vertices[indices[i + (n + 1) % 3]];
          halo = halo && (a.color & 0xffffff) == 0x00a6e7;
          side += (b.x - a.x) * (y - a.y) > (b.y - a.y) * (x - a.x) ? 1 : -1;
        }
        count += halo && std::abs(side) == 3;
      }
      return count;
    }

    Ink step(float dt = tick)
    {
      f.seconds += dt;
      return draw();
    }

    Ink ride(float speed, float rise = 0)
    {
      f.speed = speed;
      f.player.z += speed * tick;
      f.player.y += rise;
      return step();
    }

    Actor& item(const char* model, Vec3 at)
    {
      f.actors.push_back({model, at});
      return f.actors.back();
    }
  };

  void projection()
  {
    Frame f;
    f.camera = {4, 9, -3};
    f.focus = {-7, 5, 11};
    f.heading = -.7f;
    for (const auto [w, h] : {std::pair{1280.f, 720.f}, {720.f, 900.f}})
    {
      f.vehicle = w > h ? "avatar" : "plane";
      const View view(f, w, h);
      const float lens = f.vehicle == "plane" ? std::tan(.4f) : .55f;
      const float aspect = w / h, tangent = std::min(1.f, lens * std::max(1.f, 1.2f / aspect));
      const Vec3 point{-2, 8, 17};
#ifdef __APPLE__
      using namespace sky::view;
      const Vec3 forward = unit(f.focus - f.camera), right = unit(cross({0, 1, 0}, forward)), up = cross(forward, right);
      const Vec3 offset = point - f.camera;
      const float span = dot(offset, forward) * tangent;
      const ui::Point ndc{dot(offset, right) / (span * aspect), dot(offset, up) / span};
#else
      using namespace DirectX;
      const auto forward = XMVector3Normalize(XMVectorSet(-11, -4, 14, 0));
      const auto eye = XMVectorSet(4, 9, -3, 1);
      const auto matrix =
        XMMatrixLookToLH(eye, forward, XMVectorSet(0, 1, 0, 0)) * XMMatrixPerspectiveFovLH(2 * std::atan(tangent), aspect, .12f, 4800.f);
      XMFLOAT4 clip;
      XMStoreFloat4(&clip, XMVector4Transform(XMVectorSet(point.x, point.y, point.z, 1), matrix));
      const ui::Point ndc{clip.x / clip.w, clip.y / clip.w};
#endif
      float x, y, depth;
      require(view.project(point, x, y, depth), "visible point rejected");
      require(
        std::abs(x - w * .5f * (1 + ndc.x)) < .05f && std::abs(y - h * .5f * (1 - ndc.y)) < .05f,
        "overlay disagrees with the camera"
      );
      const Vec3 ray = view.ray(x, y);
      const float range = std::hypot(point.x - 4, point.y - 9, point.z + 3);
      require(
        std::hypot(4 + ray.x * range - point.x, 9 + ray.y * range - point.y, -3 + ray.z * range - point.z) < .01f,
        "picking ray misses the projected point"
      );
      require(!view.project({15, 13, -17}, x, y, depth), "point behind the camera was projected");
    }
  }

  void crystals()
  {
    for (const bool air : {false, true})
    {
      Stage s;
      s.item(air ? "crystal_air" : "crystal", {0, 0, 3});
      require(!s.draw().visible && !s.step().visible, "idle pilot emitted effects");
      if (air)
        s.f.actors[1].model = "crystal_holder";
      else
        s.f.actors.pop_back();
      s.f.crystals = 1;
      require(s.step().blue > 20, "crystal pickup had no feedback");
      s.f.paused = true;
      require(!s.effects.active(s.f) && !s.draw().visible, "effects covered the pause screen");
      s.f.paused = false;
      require(s.step().visible > 0, "pausing discarded a live pickup");
      int motes = 0;
      for (int i = 0; i < 200; ++i)
      {
        const auto ink = s.step();
        if (i > 80 && i < 110)
          motes += ink.visible;
      }
      require(motes > 0, "delayed crystal motes missing");
      require(!s.step().visible, "pickup never finished");
      if (air)
        s.f.actors[1].model = "crystal_air";
      else
        s.item("crystal", {0, 0, 3});
      require(!s.step().visible, "replenished crystal played a pickup");
    }
    Stage distant;
    distant.item("crystal", {60, 0, 3});
    distant.draw();
    distant.f.actors.pop_back();
    require(!distant.step().visible, "distant crystal removal looked like a pickup");
  }

  // The submitted geometry has to reach the premultiplied HUD surface.
  void surface()
  {
    Stage s;
    s.item("crystal", {0, 0, 3});
    s.draw();
    s.f.actors.pop_back();
    s.f.crystals = 1;
    std::vector<uint32_t> pixels(static_cast<size_t>(width) * static_cast<size_t>(height));
    ui::begin_paint(pixels.data(), static_cast<int>(width), static_cast<int>(height));
    s.step();
    ui::end_paint();
    float x, y, depth;
    require(View(s.f, width, height).project({0, .85f, 3}, x, y, depth), "pickup is off screen");
    const auto glow = pixels[static_cast<size_t>(y) * static_cast<size_t>(width) + static_cast<size_t>(x)];
    require(alpha(glow) > 60 && blue(glow) > red(glow), "pickup glow was not painted");
    for (const auto p : pixels)
      require(std::max({red(p), static_cast<int>(p >> 8 & 255), blue(p)}) <= alpha(p), "effects broke premultiplied alpha");
    require(!pixels.front() && !pixels.back(), "effects covered the whole screen");
  }

  void boosts()
  {
    for (const char* model : {"boost", "boost_air", "boost_2"})
    {
      int sparks = 0;
      {
        Stage none;
        none.draw();
        none.f.boosts = 1;
        sparks = none.step().blue;
      }
      Stage s;
      s.item(model, {0, 0, 2});
      s.draw();
      s.f.boosts = 1;
      require(s.step().blue > sparks, "boost gate did not react");
      for (int i = 0; i < 70; ++i)
        s.step();
      require(!s.step().visible, "boost gate never settled");
    }
    Stage s;
    s.vehicle("bike");
    s.f.speed = 33;
    s.draw();
    int before = 0, after = 0;
    for (int i = 0; i < 60; ++i)
      before = std::max(before, s.ride(33).blue);
    for (int i = 0; i < 30; ++i)
      after = s.ride(85 - static_cast<float>(i)).blue;
    require(after > before + 4, "free ride boost left no jet trail");
    for (int i = 0; i < 60 * 3; ++i)
      s.ride(33);
    after = 0;
    for (int i = 0; i < 60; ++i)
      after = std::max(after, s.ride(33).blue);
    require(after <= before, "jet trail outlived the boost");
  }

  // The turn clips swing both exhausts to one side of the entity.
  void leaning_trail()
  {
    Stage s;
    s.vehicle("bike");
    s.f.speed = 33;
    s.draw();
    s.ride(33);
    s.sockets.thrust = {{{-1.388f, .609f, -1.426f}, {-.544f, 1.418f, -1.426f}}};
    for (int i = 0; i < 6; ++i)
    {
      s.f.heading -= .02f;
      s.ride(85 - static_cast<float>(i));
    }
    const View view(s.f, width, height);
    for (const Vec3 socket : s.sockets.thrust)
    {
      float x, y, depth;
      require(view.project(s.world(socket), x, y, depth), "exhaust is off screen");
      const auto& drawn = s.effects.drawn().vertices;
      const bool attached = std::any_of(
        drawn.begin(), drawn.end(), [&](const ui::Vertex& v) { return red(v.color) == 226 && std::hypot(v.x - x, v.y - y) < 1; }
      );
      require(attached, "boost trail left its exhaust in a turn");
    }
  }

  // Loose pieces leave a notch outside a bend and paint a spike inside it.
  void bending_trail()
  {
    for (const Vec3 turn : {Vec3{.7f, 0, 0}, Vec3{.4f, 0, .5f}, Vec3{.2f, .3f, 0}})
    {
      Stage s;
      s.vehicle("bike");
      s.sockets.thrust[1].x = 30; // out of view
      s.f.speed = 33;
      s.draw();
      s.ride(33);
      // Outlast the sparks of the boost itself.
      for (int i = 0; i < 45; ++i)
        s.ride(85);
      const Vec3 corner = s.world(s.sockets.thrust[0]);
      for (int i = 0; i < 4; ++i)
      {
        s.f.player = {s.f.player.x + turn.x, s.f.player.y + turn.y, s.f.player.z + turn.z};
        s.step();
      }
      const View view(s.f, width, height);
      float x, y, depth;
      require(view.project(corner, x, y, depth), "trail corner is off screen");
      const float radius = .5f * view.pixels(.24f, depth);
      for (int i = 0; i < 64; ++i)
      {
        const float angle = (static_cast<float>(i) + .37f) * std::numbers::pi_v<float> / 32;
        const int pieces = s.layers(x + radius * std::cos(angle), y + radius * std::sin(angle));
        require(pieces > 0, "boost trail tears open in a bend");
        require(pieces == 1, "boost trail doubles up in a bend");
      }
      // Stopping stacks the samples, and backing up folds the trail onto itself.
      s.step();
      s.step();
      for (int i = 0; i < 4; ++i)
      {
        s.f.player.z -= .5f;
        s.step();
      }
    }
  }

  void jets()
  {
    Stage s;
    s.vehicle("bike");
    s.draw();
    require(s.step().blue > 0, "idling bike has no jets");
    int most = 0;
    for (int i = 0; i < 120; ++i)
      most = std::max(most, s.ride(30).total);
    s.vehicle("plane");
    for (int i = 0; i < 60; ++i)
      most = std::max(most, s.ride(45).total);
    require(most < 20000, "effects geometry is not bounded");
    s.vehicle("avatar");
    s.step();
    for (int i = 0; i < 150; ++i)
      s.step();
    require(!s.step().visible, "dismounted pilot kept engine effects");
  }

  void transformation()
  {
    Stage s;
    s.vehicle("bike");
    s.draw();
    const int idle = s.step().visible;
    s.f.actors[0].clip = "bike_to_fly";
    int most = 0;
    for (int i = 0; i < 30; ++i)
    {
      s.f.actors[0].phase = static_cast<float>(i) / 30;
      most = std::max(most, s.step().visible);
    }
    require(most > idle + 30, "transformation had no effect");
    s.f.actors[0].clip.clear();
    s.vehicle("plane");
    for (int i = 0; i < 3; ++i)
      require(s.step().visible <= idle + 5, "mode swap repeated the transformation");
  }

  void race_events()
  {
    for (const bool custom : {false, true})
      for (const bool complete : {false, true})
      {
        Stage s;
        s.vehicle("bike");
        s.f.mode = "race";
        s.f.gates = {{0, 0, 100}, {100, 0, 0}};
        s.f.target = 0;
        s.draw();
        s.f.target = 1;
        require(s.step().gold > 0, "checkpoint had no feedback");
        for (int i = 0; i < 60; ++i)
          s.step();
        s.f.target = -1;
        s.f.message = complete ? "FINISH!" : "GAVE UP";
        if (custom)
          s.f.custom = track::finished;
        else
          s.f.raceFinished = complete;
        require((s.step().gold > 0) == complete, "final gate and forfeit feedback are mixed up");
      }
  }

  void lifecycle()
  {
    Stage s;
    require(s.effects.active(s.f), "gameplay is not observed");
    s.item("crystal", {0, 0, 3});
    s.draw();
    s.f.actors.pop_back();
    s.f.crystals = 1;
    require(s.step().visible > 0, "control pickup missing");
    s.f.player.x += 300;
    require(!s.step().visible, "teleport carried effects along");
    s.item("crystal", {300, 0, 3});
    s.step();
    s.f.editing = true;
    require(s.effects.active(s.f) && !s.step().visible, "editor shows gameplay effects");
    require(!s.effects.active(s.f), "effects never go idle");
    s.f.editing = false;
    s.f.actors.pop_back();
    require(!s.step().visible, "deleting a pickup in the editor collected it");
    s.item("crystal", {300, 0, 3});
    s.step();
    s.step();
    ui::begin_input(static_cast<int>(width), static_cast<int>(height));
    ui::end_input(); // the host hid the HUD for one frame
    s.f.actors.pop_back();
    require(!s.step().visible, "change during a hidden frame was replayed");
    s.f.mode = "results";
    require(!s.step().visible, "effects covered the results");
  }

  // Rivals and townspeople passing by must not trigger, move or tint any of the pilot's own effects.
  void bystanders()
  {
    Stage alone, crowded;
    for (auto* s : {&alone, &crowded})
      s->vehicle("bike");
    for (uint32_t id = 1; id <= 5; ++id)
    {
      Actor a;
      a.id = id;
      a.look.emplace().gender = static_cast<int>(id % 2);
      a.sand = Vec3{};
      crowded.f.actors.push_back(a);
    }
    size_t drawn = 0;
    for (int i = 0; i < 40; ++i)
    {
      for (size_t n = 1; n < crowded.f.actors.size(); ++n)
      {
        Actor& a = crowded.f.actors[n];
        a.model = (i + static_cast<int>(n)) % 3 ? "bike" : "plane";
        a.clip = a.model == "bike" ? "bike_to_fly" : "fly_to_bike";
        a.position = {static_cast<float>(i), 1, static_cast<float>(n)};
      }
      std::rotate(crowded.f.actors.begin() + 1, crowded.f.actors.begin() + 2, crowded.f.actors.end());
      for (auto* s : {&alone, &crowded})
      {
        s->f.boosts = i > 10;
        s->f.speed = 40;
        s->f.seconds += tick;
        s->f.player.z += 40 * tick;
        s->draw();
      }
      const auto &a = alone.effects.drawn().vertices, &b = crowded.effects.drawn().vertices;
      drawn += a.size();
      require(
        std::ranges::equal(a, b, [](const auto& l, const auto& r) { return l.x == r.x && l.y == r.y && l.color == r.color; }),
        "people around the pilot changed the pilot's effects"
      );
    }
    require(drawn > 0, "the pilot has no effects to compare");
  }

  void readouts()
  {
    Stage s;
    s.vehicle("bike");
    s.f.mode = "race";
    s.f.message = "Go!";
    for (int i = 0; i < 120; ++i)
    {
      const auto ink = s.ride(i < 60 ? 33.f : 85.f - static_cast<float>(i - 60));
      require(!ink.masked, "effects masked the cockpit");
    }
  }
}

int main()
{
  try
  {
    projection();
    crystals();
    surface();
    boosts();
    leaning_trail();
    bending_trail();
    jets();
    transformation();
    race_events();
    lifecycle();
    bystanders();
    readouts();
    return 0;
  }
  catch (const std::exception& e)
  {
    std::fprintf(stderr, "WorldEffects: %s\n", e.what());
    return 1;
  }
}
