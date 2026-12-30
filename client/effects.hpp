#pragma once
#include "runtime.hpp"
#include "canvas.hpp"
#include <array>
#include <cstdint>
#include <span>

namespace sky
{
  // The renderer's camera in client pixels, for overlays and picking.
  struct View
  {
    Vec3 eye, forward, right, up;
    float width, height, tanX, tanY;
    View(const Frame& f, float width, float height);
    // False when p is behind the near plane. depth is metres along forward.
    bool project(Vec3 p, float& x, float& y, float& depth) const;
    // Unit world direction through a client pixel, starting at eye.
    Vec3 ray(float x, float y) const;

    float pixels(float metres, float depth) const
    {
      return metres * height * .5f / (depth * tanY);
    }
  };

  // Pickup, boost and jet overlays. Events are inferred by comparing frames.
  class Effects
  {
  public:
    struct Geometry
    {
      std::vector<ui::Vertex> vertices;
      std::vector<uint32_t> indices;
    };

    // Call at most once per frame, between ui::begin_paint and ui::end_paint.
    void draw(const Frame& f, const JetSockets* jets);
    // Whether draw() has work.
    bool active(const Frame& f) const;
    void reset();

    // What the last draw() submitted.
    const Geometry& drawn() const
    {
      return m_geometry;
    }

  private:
    struct Pose
    {
      Vec3 position;
      float yaw = 0, pitch = 0, roll = 0, scale = 1;
    };

    // fold runs from 0 as a bike to 1 as a plane.
    struct Mount
    {
      Pose pose;
      float fold = 0;
      const JetSockets* jets = nullptr; // null while the skimmer is not drawn
      bool riding = false, shifting = false;
    };

    // The pilot's movement since the previous frame.
    struct Travel
    {
      float now, dt;
      Vec3 moved, body, drift;
    };

    struct Particle
    {
      enum class Kind : uint8_t
      {
        mote,
        spark
      } kind;
      Vec3 position, velocity;
      float born, life, size;
      ui::Color color;
    };

    struct Pulse
    {
      enum class Shape : uint8_t
      {
        crystal,
        posts,
        ring,
        shift,
        gate
      } shape;
      Pose pose;
      float born, life;
      int emitted = 0;
    };

    struct Item
    {
      Pose pose;
      bool boost, air, ready;
    };

    struct Wake
    {
      std::array<Vec3, 2> points;
      float born;
    };

    // A corner of the line being drawn, in pixels.
    struct Joint
    {
      float x, y, half;
      ui::Color color;
      float alpha;
    };
    struct Brush;

    std::array<Particle, 320> m_particles;
    std::array<Pulse, 12> m_pulses;
    std::array<Wake, 96> m_trail;
    size_t m_particle_count = 0, m_pulse_count = 0, m_trail_count = 0, m_trail_next = 0;
    std::vector<Item> m_items, m_seen;
    Geometry m_geometry;
    std::vector<Joint> m_joints;
    std::string m_space, m_mode, m_vehicle;
    Vec3 m_player;
    float m_seconds = 0, m_speed = 0, m_boost_until = 0, m_shifted_at = -1;
    int m_crystals = 0, m_boosts = 0, m_target = -1;
    bool m_synced = false, m_shifting = false;
    uint32_t m_serial = 0, m_random = 0x9e3779b9u;

    static bool playing(const Frame& f);
    static Mount mounted(const Frame& f, const JetSockets* jets);
    static Vec3 place(const Pose& pose, Vec3 local);
    static Vec3 heart(const Item& item);

    void look(const Frame& f);
    bool continuous(const Frame& f) const;
    void remember(const Frame& f, const Mount& mount);

    void observe(const Frame& f, const Mount& mount, float dt);
    void observe_crystals(const Frame& f, const Travel& travel);
    void observe_boosts(const Frame& f, const Mount& mount, const Travel& travel);
    void observe_shift(const Frame& f, const Mount& mount);
    void observe_gates(const Frame& f, const Mount& mount, const Travel& travel);
    void extend_trail(const JetSockets& jets, float now);

    void advance(float now, float dt);
    void advance_particles(float now, float dt);
    void advance_pulses(float now);
    void emit_motes(Pulse& p, float now);

    void burst(const Travel& travel, ui::Color color, int count, float force);
    void add(const Particle& p);
    void pulse(const Pulse& p);
    float chance(float low, float high);
    // Trail samples from newest (0) to oldest.
    const Wake& wake(size_t age) const;

    void paint(Brush& brush, const Mount& mount) const;
    void paint_trail(Brush& brush, const Mount& mount, size_t side) const;
    void paint_jet(Brush& brush, const Mount& mount, size_t side) const;
    void paint_pulse(Brush& brush, const Mount& mount, const Pulse& p) const;
    void paint_sparks(Brush& brush) const;
  };
}
