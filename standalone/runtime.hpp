#pragma once
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

struct HWND__;
namespace sky {
using Path = std::filesystem::path;
struct Vec3 { float x = 0, y = 0, z = 0; };
struct Vertex { Vec3 position; Vec3 normal; float u, v; };
// All transforms are row major 4x3 in metres, basis rows then translation, Y up.
struct Transform { Vec3 x{1,0,0}, y{0,1,0}, z{0,0,1}, position{}; };
struct Mesh {
    std::string texture; // relative DDS key or empty for plain color
    uint32_t color = 0xffffffff; // 0xAARRGGBB diffuse multiplier
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;
    bool additive = false;
    bool solid = true;
};
struct Instance { uint32_t mesh; Transform world; };
struct Scene { std::vector<Mesh> meshes; std::vector<Instance> instances; };
struct Actor { std::string model; Vec3 position; float yaw = 0, pitch = 0, roll = 0; float scale = 1; };
struct Frame {
    float seconds = 0, speed = 0, heading = 0, elapsed = 0;
    Vec3 camera, focus, player, next;
    std::string mode, space, vehicle, name, message, result, notice;
    int gold = 0, laps = 0, totalLaps = 0, crystals = 0, boosts = 0, target = -1;
    bool paused = false, help = false, debug = false;
    std::vector<Actor> actors;
    std::vector<Vec3> gates;
};
class Renderer {
public:
    Renderer(HWND__* window, const Path& data, int width, int height);
    ~Renderer();
    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;
    void setScene(const Scene& scene);
    void setModel(const std::string& key, const Scene& model);
    void resize(int width, int height);
    void draw(const Frame& frame, const Path& capture = {});
private:
    struct State;
    State* state;
};
// BGRA top-down, alpha-premultiplied. Size = width * height dwords.
void drawHud(const Frame&, int width, int height, std::vector<uint32_t>& pixels);
class Collision {
public:
    explicit Collision(const Scene& scene);
    ~Collision();
    Collision(const Collision&) = delete;
    Collision& operator=(const Collision&) = delete;
    // Return highest traversable surface within [pos.y - below, pos.y + above].
    bool floor(Vec3 pos, float below, float above, float& height) const;
    // Move body (feet position); return clipped position against world geometry.
    Vec3 move(Vec3 from, Vec3 to, float radius, float height) const;
    // Occlusion test; distance measured in metres from origin along segment.
    bool ray(Vec3 from, Vec3 to, float& distance) const;
private:
    struct State;
    State* state;
};
}
