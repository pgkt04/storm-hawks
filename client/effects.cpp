#include "effects.hpp"
#include "track.hpp"
#include <algorithm>
#include <cmath>
#include <numbers>
#include <utility>

namespace sky
{
  namespace
  {
    constexpr float pi = std::numbers::pi_v<float>;
    constexpr float nearPlane = .12f;
    constexpr float invisible = .004f;

    // Particle timings use the 30 Hz crystal pickup and boost actions.
    constexpr float crystalFlash = 32.f / 30, boostFlash = 1, shiftTime = .5f, gateFlash = .55f;
    constexpr float moteDelay = .6f, moteRate = 4, motePeriod = 1.5f, moteLife = .9f;
    constexpr float trailTime = 1.5f, trailLife = 1.5f, trailWidth = .15f;
    constexpr float dustLife = 2, bikeGravity = 45, reach = 5;
    // Neither vehicle can exceed this on ordinary thrust (3.5 * 13.5 m/s).
    constexpr float cruise = 48.5f, topSpeed = 85;

    constexpr ui::Color energy = 0xff00a6e7, jet = 0xff51bfff, white = 0xffe2f6ff, sand = 0xffde9e68, gold = 0xffffcf57;

    Vec3 operator+(Vec3 a, Vec3 b)
    {
      return {a.x + b.x, a.y + b.y, a.z + b.z};
    }

    Vec3 operator-(Vec3 a, Vec3 b)
    {
      return {a.x - b.x, a.y - b.y, a.z - b.z};
    }

    Vec3 operator*(Vec3 a, float s)
    {
      return {a.x * s, a.y * s, a.z * s};
    }

    template <class T> T mix(T a, T b, float t)
    {
      return a + (b - a) * t;
    }

    float dot(Vec3 a, Vec3 b)
    {
      return a.x * b.x + a.y * b.y + a.z * b.z;
    }

    float length(Vec3 a)
    {
      return std::sqrt(dot(a, a));
    }

    Vec3 cross(Vec3 a, Vec3 b)
    {
      return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
    }

    Vec3 unit(Vec3 a, Vec3 fallback)
    {
      const float d = dot(a, a);
      return d > 1e-12f ? a * (1 / std::sqrt(d)) : fallback;
    }

    float ramp(float low, float high, float v)
    {
      const float t = std::clamp((v - low) / (high - low), 0.f, 1.f);
      return t * t * (3 - 2 * t);
    }

    // Fast start, slow end.
    float settle(float t)
    {
      return 1 - (1 - t) * (1 - t);
    }

    ui::Color fade(ui::Color color, float alpha)
    {
      const float a = static_cast<float>(color >> 24) * std::clamp(alpha, 0.f, 1.f);
      return (color & 0xffffff) | static_cast<ui::Color>(a + .5f) << 24;
    }

    // Distance from the segment travelled this frame, so fast passes still count.
    float passed(Vec3 from, Vec3 to, Vec3 p)
    {
      const Vec3 d = to - from;
      const float d2 = dot(d, d);
      const float t = d2 > 0 ? std::clamp(dot(p - from, d) / d2, 0.f, 1.f) : 0;
      return length(from + d * t - p);
    }

    template <size_t sides> const std::array<ui::Point, sides>& circle()
    {
      static const auto points = []
      {
        std::array<ui::Point, sides> p;
        for (size_t i = 0; i < sides; ++i)
        {
          const float turn = static_cast<float>(i) * 2 * pi / static_cast<float>(sides);
          p[i] = {std::cos(turn), std::sin(turn)};
        }
        return p;
      }();
      return points;
    }
  }

  View::View(const Frame& f, float w, float h) : eye(f.camera), width(w), height(h)
  {
    const Vec3 heading{std::sin(f.heading), 0, std::cos(f.heading)};
    forward = unit(f.focus - f.camera, heading);
    right = unit(cross({0, 1, 0}, forward), {heading.z, 0, -heading.x});
    up = cross(forward, right);
    const float aspect = w / h;
    const float lens = (f.vehicle == "bike" || f.vehicle == "plane") ? .42279322f : .55f;
    tanY = std::min(1.f, lens * std::max(1.f, 1.2f / aspect));
    tanX = tanY * aspect;
  }

  bool View::project(Vec3 p, float& x, float& y, float& depth) const
  {
    const Vec3 d = p - eye;
    depth = dot(d, forward);
    if (depth < nearPlane)
      return false;
    x = width * .5f * (1 + dot(d, right) / (depth * tanX));
    y = height * .5f * (1 - dot(d, up) / (depth * tanY));
    return true;
  }

  Vec3 View::ray(float x, float y) const
  {
    const float across = tanX * (2 * x / width - 1), above = tanY * (1 - 2 * y / height);
    return unit(forward + right * across + up * above, forward);
  }

  // Soft-edged world geometry. It is composited over the cockpit, so everything
  // fades out before it reaches a readout.
  struct Effects::Brush
  {
    struct Zone
    {
      float left, top, right, bottom;
    };

    // One end of a ribbon.
    struct End
    {
      Vec3 at;
      float width;
      ui::Color color;
      float alpha;
    };

    Geometry& out;
    View view;
    std::array<Zone, 5> zones;
    size_t zoneCount = 0;

    Brush(Geometry& geometry, const Frame& f, float width, float height) : out(geometry), view(f, width, height)
    {
      const float s = std::min(width / 1280, height / 720), mid = width / 2;
      // Offscreen vertices count too: their alpha interpolates onto the edge.
      constexpr float beyond = 1e6f;
      zones[zoneCount++] = {-beyond, -beyond, beyond, 112 * s};
      zones[zoneCount++] = {-beyond, height - 118 * s, beyond, beyond};
      if (f.mode == "race")
      {
        zones[zoneCount++] = {width - 226 * s, height - 228 * s, beyond, beyond};
        if (!f.message.empty())
          zones[zoneCount++] = {mid - 164 * s, .29f * height - 46 * s, mid + 164 * s, .29f * height + 50 * s};
      }
      if (!f.notice.empty())
        zones[zoneCount++] = {mid - 310 * s, height - 179 * s, mid + 310 * s, height - 125 * s};
    }

    float clearance(float x, float y) const
    {
      const float soft = view.height * .05f;
      float a = 1;
      for (size_t i = 0; i < zoneCount; ++i)
      {
        const auto& z = zones[i];
        const float dx = std::max({z.left - x, x - z.right, 0.f}), dy = std::max({z.top - y, y - z.bottom, 0.f});
        if (dx < soft && dy < soft)
          a *= ramp(0, soft, std::sqrt(dx * dx + dy * dy));
      }
      return a;
    }

    // Things reaching the lens would wash out the view without depth clipping.
    static float lens(float depth)
    {
      return ramp(.6f, 3.f, depth);
    }

    bool outside(float left, float top, float right, float bottom) const
    {
      return right < 0 || bottom < 0 || left > view.width || top > view.height;
    }

    uint32_t next() const
    {
      return static_cast<uint32_t>(out.vertices.size());
    }

    void vertex(float x, float y, ui::Color color, float alpha)
    {
      out.vertices.push_back({x, y, fade(color, alpha > 0 ? alpha * clearance(x, y) : 0)});
    }

    void triangle(uint32_t a, uint32_t b, uint32_t c)
    {
      out.indices.insert(out.indices.end(), {a, b, c});
    }

    void glow(Vec3 at, float metres, ui::Color color, float alpha)
    {
      float x, y, depth;
      if (alpha <= invisible || !view.project(at, x, y, depth))
        return;
      const float r = std::max(view.pixels(metres, depth), .75f);
      alpha *= lens(depth) * (1 - ramp(.18f, .45f, r / view.height));
      if (alpha <= invisible || outside(x - r, y - r, x + r, y + r))
        return;

      constexpr uint32_t sides = 12;
      const uint32_t middle = next(), inner = middle + 1, outer = inner + sides;
      vertex(x, y, color, alpha);
      for (const auto& p : circle<sides>())
        vertex(x + .42f * r * p.x, y + .42f * r * p.y, color, alpha * .46f);
      for (const auto& p : circle<sides>())
        vertex(x + r * p.x, y + r * p.y, color, 0);
      for (uint32_t a = 0; a < sides; ++a)
      {
        const uint32_t b = (a + 1) % sides;
        triangle(middle, inner + a, inner + b);
        triangle(inner + a, outer + a, outer + b);
        triangle(inner + a, outer + b, inner + b);
      }
    }

    void ribbon(const End& a, const End& b)
    {
      float x, y, end_x, end_y, depth;
      if (std::max(a.alpha, b.alpha) <= invisible || !view.project(a.at, x, y, depth) || !view.project(b.at, end_x, end_y, depth))
        return;
      // Trails cross several metres near the lens. Sample the readout and
      // lens fades along the way instead of only at both far ends.
      const float span = std::hypot(end_x - x, end_y - y);
      const int pieces = std::clamp(static_cast<int>(std::ceil(span / (view.height * .04f))), 1, 20);
      End from = a;
      for (int i = 1; i <= pieces; ++i)
      {
        const float t = static_cast<float>(i) / static_cast<float>(pieces);
        const End to{mix(a.at, b.at, t), mix(a.width, b.width, t), t < .5f ? a.color : b.color, mix(a.alpha, b.alpha, t)};
        strip(from, to);
        from = to;
      }
    }

    void strip(const End& a, const End& b)
    {
      float ax, ay, az, bx, by, bz;
      if (std::max(a.alpha, b.alpha) <= invisible || !view.project(a.at, ax, ay, az) || !view.project(b.at, bx, by, bz))
        return;
      const float dx = bx - ax, dy = by - ay, span = std::hypot(dx, dy);
      if (span < .01f)
        return;
      const float thick = view.height * .06f;
      const float half_a = std::clamp(view.pixels(a.width, az), .8f, thick), half_b = std::clamp(view.pixels(b.width, bz), .8f, thick),
                  edge = std::max(half_a, half_b);
      if (outside(std::min(ax, bx) - edge, std::min(ay, by) - edge, std::max(ax, bx) + edge, std::max(ay, by) + edge))
        return;

      // Transparent on both sides of an opaque centre line.
      const uint32_t base = next();
      const auto across = [&](float x, float y, float half, ui::Color color, float alpha)
      {
        const float nx = -dy / span * half, ny = dx / span * half;
        vertex(x - nx, y - ny, color, 0);
        vertex(x, y, color, alpha);
        vertex(x + nx, y + ny, color, 0);
      };
      across(ax, ay, half_a, a.color, a.alpha * lens(az));
      across(bx, by, half_b, b.color, b.alpha * lens(bz));
      for (const uint32_t i : {base, base + 1})
      {
        triangle(i, i + 1, i + 4);
        triangle(i, i + 4, i + 3);
      }
    }

    // Ellipse in the pose's local XY plane.
    void hoop(const Pose& pose, Vec3 middle, float rx, float ry, float width, ui::Color color, float alpha)
    {
      if (alpha <= invisible)
        return;
      const Vec3 centre = place(pose, middle);
      const Vec3 right = place(pose, middle + Vec3{rx, 0, 0}) - centre;
      const Vec3 up = place(pose, middle + Vec3{0, ry, 0}) - centre;
      const auto& points = circle<36>();
      const auto end = [&](ui::Point p)
      {
        return End{centre + right * p.x + up * p.y, width, color, alpha};
      };
      End last = end(points.back());
      for (const auto& p : points)
      {
        const End following = end(p);
        ribbon(last, following);
        last = following;
      }
    }
  };

  // Same order as the renderer's row-vector RollPitchYaw(-pitch, yaw, -roll).
  Vec3 Effects::place(const Pose& pose, Vec3 p)
  {
    const float cr = std::cos(pose.roll), sr = std::sin(pose.roll);
    const float cp = std::cos(pose.pitch), sp = std::sin(pose.pitch);
    const float cy = std::cos(pose.yaw), sy = std::sin(pose.yaw);
    p = p * pose.scale;
    const float x = p.x * cr + p.y * sr, y = p.y * cr - p.x * sr;
    const float lift = y * cp + p.z * sp, z = p.z * cp - y * sp;
    return pose.position + Vec3{x * cy + z * sy, lift, z * cy - x * sy};
  }

  // The engines move down and forward as the wings unfold.
  Vec3 Effects::nozzle(const Mount& mount, float x)
  {
    return place(mount.pose, {x, 1.4f - .31f * mount.fold, -1.43f + .085f * mount.fold});
  }

  Vec3 Effects::heart(const Item& item)
  {
    if (item.boost)
      return item.air ? place(item.pose, {.43f, 3.36f, 0}) : item.pose.position;
    return place(item.pose, {0, item.air ? 1.02f : .87f, item.air ? -.13f : 0});
  }

  bool Effects::playing(const Frame& f)
  {
    return (f.mode == "world" || f.mode == "race") && !f.editing && !f.preview;
  }

  bool Effects::active(const Frame& f) const
  {
    return playing(f) ? !f.paused && !f.help : m_synced;
  }

  void Effects::reset()
  {
    m_particle_count = m_pulse_count = m_trail_count = m_trail_next = 0;
    m_items.clear();
    m_boost_until = m_climb = m_dust_left = 0;
    m_shifted_at = -1;
    m_synced = m_shifting = false;
  }

  Effects::Mount Effects::mounted(const Frame& f)
  {
    Mount m{{f.player, f.heading}};
    const Actor* pilot = nullptr;
    for (const auto& a : f.actors)
      if (a.pilot && !a.ghost && (!pilot || a.model == f.vehicle))
        pilot = &a;
    m.riding = f.vehicle == "bike" || f.vehicle == "plane";
    m.fold = f.vehicle == "plane" ? 1.f : 0.f;
    if (pilot)
    {
      m.pose = {pilot->position, pilot->yaw, pilot->pitch, pilot->roll, pilot->scale};
      const bool opens = pilot->clip.find("bike_to_fly") != std::string::npos;
      const bool closes = pilot->clip.find("fly_to_bike") != std::string::npos;
      m.shifting = m.riding && (opens || closes);
      if (m.shifting)
        m.fold = opens ? pilot->phase : 1 - pilot->phase;
    }
    return m;
  }

  float Effects::chance(float low, float high)
  {
    m_random ^= m_random << 13;
    m_random ^= m_random >> 17;
    m_random ^= m_random << 5;
    return low + (high - low) * static_cast<float>(m_random >> 8) / 16777216.f;
  }

  void Effects::add(const Particle& p)
  {
    if (m_particle_count < m_particles.size())
      m_particles[m_particle_count++] = p;
  }

  void Effects::pulse(const Pulse& p)
  {
    if (m_pulse_count == m_pulses.size())
    {
      std::move(m_pulses.begin() + 1, m_pulses.end(), m_pulses.begin());
      --m_pulse_count;
    }
    m_pulses[m_pulse_count++] = p;
  }

  const Effects::Wake& Effects::wake(size_t age) const
  {
    return m_trail[(m_trail_next + m_trail.size() - 1 - age) % m_trail.size()];
  }

  void Effects::burst(const Travel& travel, ui::Color color, int count, float force)
  {
    for (int i = 0; i < count; ++i)
    {
      const float y = chance(-.35f, 1), turn = chance(-pi, pi), flat = std::sqrt(1 - y * y);
      const Vec3 out{flat * std::cos(turn), y, flat * std::sin(turn)};
      add(
        {Particle::Kind::spark, travel.body + out * .4f, travel.drift + out * (force * chance(.5f, 1)), travel.now, chance(.35f, .65f),
         chance(.05f, .1f), color}
      );
    }
  }

  void Effects::look(const Frame& f)
  {
    m_seen.clear();
    for (const auto& a : f.actors)
    {
      const bool crystal = a.model.starts_with("crystal"), boost = a.model.starts_with("boost");
      if (!crystal && !boost)
        continue;
      // A holder is what remains of an air crystal until it is replenished.
      const bool taken = a.model == "crystal_holder";
      const bool air = taken || a.model == "crystal_air" || a.model == "boost_air";
      m_seen.push_back({{a.position, a.yaw, a.pitch, a.roll, a.scale}, boost, air, !taken});
    }
  }

  // Loading, respawns, Home and track changes move the pilot without travelling.
  // The hub and the first course share a map, so the name alone is not enough.
  bool Effects::continuous(const Frame& f) const
  {
    const float dt = f.seconds - m_seconds;
    return m_synced && f.space == m_space && f.mode == m_mode && dt >= 0 && dt < 1 && length(f.player - m_player) <= 6 + 130 * dt;
  }

  void Effects::remember(const Frame& f, const Mount& mount)
  {
    m_items.swap(m_seen);
    m_space = f.space;
    m_mode = f.mode;
    m_vehicle = f.vehicle;
    m_player = f.player;
    m_seconds = f.seconds;
    m_speed = f.speed;
    m_crystals = f.crystals;
    m_boosts = f.boosts;
    m_target = f.target;
    m_shifting = mount.shifting;
    m_synced = true;
  }

  void Effects::observe(const Frame& f, const Mount& mount, float dt)
  {
    const Vec3 moved = f.player - m_player;
    // Sparks keep most of the pilot's velocity, or a rider never sees them.
    const Vec3 drift = dt > 0 ? moved * (.8f / dt) : Vec3{};
    const Travel travel{f.seconds, dt, moved, place(mount.pose, {0, 1, 0}), drift};
    observe_crystals(f, travel);
    observe_boosts(f, mount, travel);
    observe_shift(f, mount);
    observe_gates(f, mount, travel);
    if (dt <= 0)
      return;
    raise_dust(f, mount, travel);
    if (f.seconds < m_boost_until)
      extend_trail(mount, f.seconds);
  }

  void Effects::observe_crystals(const Frame& f, const Travel& travel)
  {
    const auto remains = [&](const Item& item)
    {
      for (const Item& other : m_seen)
        if (!other.boost && other.ready && length(other.pose.position - item.pose.position) < .5f)
          return true;
      return false;
    };
    bool collected = f.crystals > m_crystals;
    for (const Item& item : m_items)
    {
      if (item.boost || !item.ready || passed(m_player, f.player, heart(item)) > reach + 1 || remains(item))
        continue;
      Pose pose = item.pose;
      if (item.air)
        pose.position = place(pose, {.02f, .16f, -.13f});
      pulse({Pulse::Shape::crystal, pose, travel.now, moteDelay + motePeriod});
      collected = true;
    }
    if (collected)
      burst(travel, energy, 14, 4.5f);
  }

  void Effects::observe_boosts(const Frame& f, const Mount& mount, const Travel& travel)
  {
    const bool charged = f.boosts > m_boosts;
    if (charged)
    {
      const Item* used = nullptr;
      float nearest = reach + 2;
      for (const Item& item : m_seen)
      {
        if (!item.boost)
          continue;
        const float d = passed(m_player, f.player, heart(item));
        if (d < nearest)
        {
          nearest = d;
          used = &item;
        }
      }
      if (used)
        pulse({used->air ? Pulse::Shape::ring : Pulse::Shape::posts, used->pose, travel.now, boostFlash});
      burst(travel, jet, 10, 3.5f);
    }
    if (!mount.riding)
      m_boost_until = 0;
    else if (charged || (f.speed > cruise && f.speed > m_speed + .25f))
      m_boost_until = travel.now + trailTime;
  }

  void Effects::observe_shift(const Frame& f, const Mount& mount)
  {
    // The mode only swaps when the fold ends. Without a clip, use the swap.
    const bool began = mount.shifting && !m_shifting;
    const bool swapped = mount.riding && f.vehicle != m_vehicle && (m_vehicle == "bike" || m_vehicle == "plane");
    if (!began && !(swapped && (m_shifted_at < 0 || f.seconds - m_shifted_at > 1)))
      return;
    pulse({Pulse::Shape::shift, mount.pose, f.seconds, shiftTime});
    m_shifted_at = f.seconds;
  }

  void Effects::observe_gates(const Frame& f, const Mount& mount, const Travel& travel)
  {
    if (f.gates.empty() || m_target < 0 || f.target == m_target)
      return;
    // A forfeit clears the target as well, and ends a custom course in the same phase.
    const bool finished = f.raceFinished || (f.custom == track::finished && f.message != "GAVE UP");
    if (f.target < 0 && !finished)
      return;
    pulse({Pulse::Shape::gate, mount.pose, travel.now, gateFlash});
    burst(travel, gold, 12, 5);
  }

  void Effects::raise_dust(const Frame& f, const Mount& mount, const Travel& travel)
  {
    // Sand needs contact. An unsupported bike accelerates at exactly gravity;
    // slopes change its height too, but not at that constant rate.
    const float previous = std::exchange(m_climb, travel.moved.y / travel.dt);
    const bool falling = std::abs((m_climb - previous) / travel.dt + bikeGravity) < 12;
    if (f.vehicle != "bike" || mount.shifting || falling || f.speed <= .5f)
    {
      m_dust_left = 0;
      return;
    }
    const float distance = length(travel.moved), step = std::max(.5f, f.speed * .022f);
    const Vec3 tail = place(mount.pose, {0, .12f, -1.73f});
    m_dust_left += distance;
    for (int i = 0; m_dust_left >= step && i < 8; ++i)
    {
      m_dust_left -= step;
      const float back = distance > 0 ? std::min(1.f, m_dust_left / distance) : 0;
      const Vec3 offset{chance(-.45f, .45f), chance(0, .2f), chance(-.45f, .45f)};
      const Vec3 velocity{chance(-.3f, .3f), chance(.1f, .4f), chance(-.3f, .3f)};
      add({Particle::Kind::dust, tail - travel.moved * back + offset, velocity, travel.now, dustLife, chance(.35f, .5f), sand});
    }
    m_dust_left = std::min(m_dust_left, step);
  }

  void Effects::extend_trail(const Mount& mount, float now)
  {
    if (m_trail_count && now - wake(0).born < trailLife / static_cast<float>(m_trail.size()))
      return;
    m_trail[m_trail_next] = {nozzle(mount, -.58f), nozzle(mount, .59f), now};
    m_trail_next = (m_trail_next + 1) % m_trail.size();
    m_trail_count = std::min(m_trail_count + 1, m_trail.size());
  }

  void Effects::advance(float now, float dt)
  {
    advance_particles(now, dt);
    advance_pulses(now);
    while (m_trail_count && now - wake(m_trail_count - 1).born >= trailLife)
      --m_trail_count;
  }

  void Effects::advance_particles(float now, float dt)
  {
    for (size_t i = 0; i < m_particle_count;)
    {
      auto& p = m_particles[i];
      if (now - p.born >= p.life)
      {
        p = m_particles[--m_particle_count];
        continue;
      }
      if (p.kind == Particle::Kind::mote)
        p.velocity.y += (.2f - p.velocity.y) * (1 - std::exp2(-dt / .5f));
      else
        p.velocity = p.velocity * std::exp2(-dt / (p.kind == Particle::Kind::spark ? .3f : 1.f));
      p.position = p.position + p.velocity * dt;
      ++i;
    }
  }

  void Effects::advance_pulses(float now)
  {
    for (size_t i = 0; i < m_pulse_count;)
    {
      auto& p = m_pulses[i];
      if (p.shape == Pulse::Shape::crystal)
        emit_motes(p, now);
      if (now - p.born < p.life)
      {
        ++i;
        continue;
      }
      std::move(m_pulses.begin() + i + 1, m_pulses.begin() + m_pulse_count, m_pulses.begin() + i);
      --m_pulse_count;
    }
  }

  void Effects::emit_motes(Pulse& p, float now)
  {
    const float age = now - p.born - moteDelay;
    if (age < 0)
      return;
    constexpr int most = static_cast<int>(moteRate * motePeriod);
    const int due = std::min(static_cast<int>(std::min(age, motePeriod) * moteRate) + 1, most);
    for (; p.emitted < due; ++p.emitted)
    {
      const float turn = chance(-pi, pi), r = .69f * std::sqrt(chance(0, 1));
      add(
        {Particle::Kind::mote,
         p.pose.position + Vec3{r * std::cos(turn), 0, r * std::sin(turn)},
         {0, 6.654f, 0},
         now,
         moteLife,
         chance(.1f, .2f),
         energy}
      );
    }
  }

  void Effects::paint(Brush& brush, const Mount& mount) const
  {
    paint_dust(brush);
    for (const float side : {-1.f, 1.f})
    {
      paint_trail(brush, mount, side);
      if (mount.riding)
        paint_jet(brush, mount, side);
    }
    for (size_t i = 0; i < m_pulse_count; ++i)
      paint_pulse(brush, mount, m_pulses[i]);
    paint_sparks(brush);
  }

  void Effects::paint_dust(Brush& brush) const
  {
    constexpr float dense = .521f, thin = .282f, thinned = .395f;
    for (size_t i = 0; i < m_particle_count; ++i)
    {
      const auto& p = m_particles[i];
      if (p.kind != Particle::Kind::dust)
        continue;
      const float age = m_seconds - p.born;
      const float tint = age < thinned ? mix(dense, thin, age / thinned) : thin * (1 - (age - thinned) / (dustLife - thinned));
      brush.glow(p.position, std::min(1.5f, p.size + age * .5f), p.color, tint * .55f);
    }
  }

  void Effects::paint_trail(Brush& brush, const Mount& mount, float side) const
  {
    const bool boosting = m_seconds < m_boost_until;
    const auto left = [&](float born)
    {
      return 1 - (m_seconds - born) / trailLife;
    };
    Vec3 newer = nozzle(mount, .585f * side);
    float born = m_seconds;
    for (size_t age = 0; age < m_trail_count; ++age)
    {
      const auto& t = wake(age);
      const Vec3 at = side < 0 ? t.left : t.right;
      // A gap in time separates two boosts; it is not a segment to fill.
      if (born - t.born < .2f && (age || boosting))
      {
        const float a = left(born), b = left(t.born);
        constexpr float halo = trailWidth * 1.6f, core = trailWidth * .5f;
        brush.ribbon({newer, halo, energy, a * .5f}, {at, halo, energy, b * .5f});
        brush.ribbon({newer, core, white, a * .75f}, {at, core, white, b * .75f});
      }
      newer = at;
      born = t.born;
    }
  }

  void Effects::paint_jet(Brush& brush, const Mount& mount, float side) const
  {
    const Vec3 from = nozzle(mount, .585f * side);
    const Vec3 tail = unit(place(mount.pose, {0, 0, -1}) - mount.pose.position, {0, 0, -1});
    // No depth test here: hide the plume once the body is in front of it.
    const float facing = ramp(-.05f, .3f, dot(unit(brush.view.eye - from, tail), tail));
    const float power = std::min(1.f, m_speed / topSpeed);
    const float flicker = .88f + .12f * std::sin(m_seconds * 2 * pi * 7.5f + side);
    const float plume = (.3f + 1.5f * power) * flicker * mount.pose.scale;
    brush.ribbon({from, .15f, jet, facing * (.3f + .4f * power)}, {from + tail * plume, .03f, energy, 0});
    brush.glow(from, .2f + .2f * power, jet, facing * flicker * (.22f + .38f * power));
    if (m_speed > 1)
      brush.glow(place(mount.pose, {.245f * side, 1.49f, -1.3f}), .1f, jet, facing * flicker * (.15f + .25f * power));
  }

  void Effects::paint_pulse(Brush& brush, const Mount& mount, const Pulse& p) const
  {
    const float age = m_seconds - p.born, t = age / p.life;
    switch (p.shape)
    {
      case Pulse::Shape::crystal:
      {
        // The flash ends before the pulse, which lives on to emit motes.
        const float flash = age / crystalFlash, left = 1 - flash, grown = settle(flash);
        if (flash >= 1)
          break;
        const Vec3 middle = p.pose.position + Vec3{0, .85f, 0};
        brush.glow(middle, .7f + 1.1f * grown, energy, .7f * left);
        brush.glow(middle, .5f * left, white, .9f * left);
        Pose flat = p.pose;
        flat.pitch = pi / 2;
        flat.position = middle;
        const float r = .4f + 1.8f * grown;
        brush.hoop(flat, {}, r, r, .09f, energy, .8f * left);
        break;
      }
      case Pulse::Shape::posts:
      {
        const float rise = 2.12f * ramp(0, .35f, t), a = 1 - t * t;
        for (const float x : {-2.25f, 2.25f})
        {
          const Vec3 foot = place(p.pose, {x, 0, -.17f}), top = place(p.pose, {x, rise, -.17f});
          brush.ribbon({foot, .22f, energy, a * .7f}, {top, .1f, white, a * .8f});
          brush.glow(top, .5f, energy, a * .7f);
        }
        break;
      }
      case Pulse::Shape::ring:
      {
        const float grow = .75f + .25f * ramp(0, .5f, t);
        const Vec3 middle{.43f, 3.1f, 0};
        brush.hoop(p.pose, middle, 7 * grow, 3 * grow, .16f, energy, .75f * (1 - t));
        brush.hoop(p.pose, middle, 6.4f * grow, 2.7f * grow, .06f, white, .6f * (1 - t));
        break;
      }
      // These two belong to the pilot and travel along.
      case Pulse::Shape::shift:
      {
        const float a = std::sin(pi * t);
        brush.hoop(mount.pose, {0, .95f, -1.5f + 3 * t}, .9f + .35f * mount.fold, .8f, .07f, energy, .7f * a);
        brush.glow(place(mount.pose, {0, .95f, 0}), 1.3f, energy, .2f * a);
        break;
      }
      case Pulse::Shape::gate:
      {
        const float r = 1.2f + 2.6f * settle(t);
        brush.hoop(mount.pose, {0, 1, 0}, r, r, .07f, gold, .65f * (1 - t));
        break;
      }
    }
  }

  void Effects::paint_sparks(Brush& brush) const
  {
    for (size_t i = 0; i < m_particle_count; ++i)
    {
      const auto& p = m_particles[i];
      const float age = m_seconds - p.born, left = 1 - age / p.life;
      if (p.kind == Particle::Kind::spark)
      {
        brush.glow(p.position, p.size * 2.2f, p.color, left * .6f);
        brush.glow(p.position, p.size * .8f, white, left);
      }
      else if (p.kind == Particle::Kind::mote)
      {
        // Authored tint: blue, cyan at .65 s, then black on an additive pass.
        const float t = std::min(1.f, age / .65f);
        const auto channel = [&](float from, float to)
        {
          return static_cast<ui::Color>(mix(from, to, t));
        };
        const ui::Color tint = 0xff000000 | channel(15, 37) << 16 | channel(106, 255) << 8 | channel(255, 251);
        brush.glow(p.position, std::max(.03f, p.size - .1f * age) * 1.6f, tint, 1 - ramp(.744f, moteLife, age));
      }
    }
  }

  void Effects::draw(const Frame& f)
  {
    m_geometry.vertices.clear();
    m_geometry.indices.clear();
    if (!playing(f))
    {
      reset();
      return;
    }
    // The clock is held here, so live effects simply resume afterwards.
    if (f.paused || f.help)
      return;
    // Whatever changed while a panel, editor or hidden HUD suppressed the
    // effects is no event: a deleted crystal was not collected.
    const auto& screen = ui::input();
    const bool skipped = screen.frame != m_serial + 1;
    m_serial = screen.frame;

    const Mount mount = mounted(f);
    look(f);
    if (continuous(f))
    {
      const float dt = f.seconds - m_seconds;
      advance(f.seconds, dt);
      if (!skipped)
        observe(f, mount, dt);
    }
    else
      reset();
    remember(f, mount);
    if (!m_particle_count && !m_pulse_count && !m_trail_count && !mount.riding)
      return;
    Brush brush(m_geometry, f, screen.width, screen.height);
    paint(brush, mount);
    ui::mesh(m_geometry.vertices, m_geometry.indices);
  }
}
