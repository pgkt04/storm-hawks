#pragma once
#include "runtime.hpp"
#include <array>
#include <cstdint>

struct ImDrawList;
namespace sky {
// The renderer's camera in client pixels, for overlays and picking.
struct View {
    Vec3 eye, forward, right, up;
    float width, height, tanX, tanY;
    View(const Frame& f, float width, float height);
    // False when p is behind the near plane. depth is metres along forward.
    bool project(Vec3 p, float& x, float& y, float& depth) const;
    // Unit world direction through a client pixel, starting at eye.
    Vec3 ray(float x, float y) const;
    float pixels(float metres, float depth) const { return metres * height * .5f / (depth * tanY); }
};

// Native stand-ins for the original pickup, sand and jet particle systems.
// Events are inferred by comparing successive frames; the game is never
// written to. Call draw once per rendered frame, inside an ImGui frame, and
// skip it while the HUD is hidden: it resynchronizes without replaying events.
class Effects {
public:
    void draw(const Frame& f);
    // Whether draw() has work, so that the caller can open an ImGui frame.
    bool active(const Frame& f) const;
    void reset();
private:
    struct Pose { Vec3 position; float yaw = 0, pitch = 0, roll = 0, scale = 1; };
    struct Mount { Pose pose; float fold = 0; bool riding = false, shifting = false; };
    struct Particle {
        enum class Kind : uint8_t { mote, spark, dust } kind;
        Vec3 position, velocity;
        float born, life, size;
        uint32_t color;
    };
    struct Pulse {
        enum class Shape : uint8_t { crystal, posts, ring, shift, gate } shape;
        Pose pose;
        float born, life;
        int emitted = 0;
    };
    struct Item { Pose pose; bool boost, air, ready; };
    struct Point { Vec3 left, right; float born; };
    struct Canvas;

    std::array<Particle, 320> particles;
    std::array<Pulse, 12> pulses;
    std::array<Point, 96> trail;
    size_t particleCount = 0, pulseCount = 0, trailCount = 0, trailNext = 0;
    std::vector<Item> items, seen;
    std::string space, mode, vehicle;
    Vec3 player;
    float seconds = 0, speed = 0, climb = 0, dustLeft = 0, boostUntil = 0, shiftedAt = -1;
    int crystals = 0, boosts = 0, target = -1, serial = -1;
    bool synced = false, falling = false, shifting = false;
    uint32_t random = 0x9e3779b9u;

    static bool playing(const Frame& f);
    static Mount mounted(const Frame& f);
    static Vec3 place(const Pose& pose, Vec3 local);
    static Vec3 heart(const Item& item);
    bool continuous(const Frame& f) const;
    void observe(const Frame& f, const Mount& mount, float dt);
    void remember(const Frame& f, const Mount& mount);
    void advance(float now, float dt);
    void burst(Vec3 at, Vec3 drift, uint32_t color, int count, float force, float now);
    void add(const Particle& p);
    void pulse(const Pulse& p);
    float chance(float low, float high);
    void paint(Canvas& canvas, const Mount& mount) const;
};
}
