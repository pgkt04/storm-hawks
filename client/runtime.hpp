#pragma once
#include <array>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <optional>
#include <string>
#include <vector>

#ifndef __APPLE__
struct HWND__;
#endif

namespace sky
{
#ifdef __APPLE__
  struct MacWindow;
  using WindowHandle = MacWindow*;
#else
  using WindowHandle = HWND__*;
#endif
  using Path = std::filesystem::path;

  struct Vec3
  {
    float x = 0, y = 0, z = 0;
  };

  struct JetSockets
  {
    std::array<Vec3, 2> thrust, pipe;
  };

  struct Vertex
  {
    Vec3 position;
    Vec3 normal;
    float u, v;
  };

  // All transforms are row major 4x3 in metres, basis rows then translation, Y up.
  struct Transform
  {
    Vec3 x{1, 0, 0}, y{0, 1, 0}, z{0, 0, 1}, position{};
  };

  struct Mesh
  {
    std::string texture;         // relative DDS key or empty for plain color
    uint32_t color = 0xffffffff; // 0xAARRGGBB diffuse multiplier
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;
    bool additive = false;
    bool solid = true;
  };

  struct Instance
  {
    uint32_t mesh;
    Transform world;
  };

  struct Scene
  {
    std::vector<Mesh> meshes;
    std::vector<Instance> instances;
  };

  struct Appearance
  {
    int gender = 1, hair = 1, clothes = 1, skin = 255, eyes = 0, hair1 = 77, hair2 = 83, cloth1 = 67, cloth2 = 36, item = 0, species = 0;
    bool operator==(const Appearance&) const = default;
  };

  struct Actor
  {
    std::string model;
    Vec3 position;
    float yaw = 0, pitch = 0, roll = 0, scale = 1;
    std::string clip;
    float phase = 0;
    bool pilot = false, ghost = false;
    // Set for computer-controlled people only.
    uint32_t id = 0;
    std::optional<Appearance> look;
    std::string name, says;
    std::optional<Vec3> sand; // where this rider's rear wheel touches the ground
  };

  // One line of a race against rivals.
  struct Placing
  {
    std::string name;
    float time = -1;  // final time, negative while still racing
    float behind = 0; // metres of track behind the leader
    bool player = false;
  };

  struct Frame
  {
    Appearance appearance;
    int trackId = -1, custom = 0, held = 0;
    std::vector<float> gateRadii;
    std::string rivalry;
    bool raceFinished = false, mailWaiting = false;
    float raceClock = 0;
    float seconds = 0, speed = 0, heading = 0, elapsed = 0;
    Vec3 camera, focus, player, next;
    std::optional<Vec3> sand; // where the bike's rear wheel touches the ground
    std::string mode, space, vehicle, name, message, result, notice;
    int64_t gold = 0;
    int laps = 0, totalLaps = 0, crystals = 0, boosts = 0, target = -1;
    bool paused = false, help = false, panel = false, preview = false, portrait = false, editing = false, playtest = false, freeCamera = false;
    std::vector<Actor> actors;
    std::vector<Vec3> gates;
    std::vector<Placing> standings; // leader first, empty in a solo trial

    bool insidePilot() const
    {
      const float x = camera.x - player.x, y = camera.y - player.y, z = camera.z - player.z;
      const float radius = vehicle == "avatar" ? 1.7f : 2.7f;
      return y > -1 && y < 3.2f && x * x + z * z < radius * radius;
    }
  };

  bool blocks_pilot(const Frame&, const Actor&);

  class Renderer
  {
  public:
    Renderer(WindowHandle window, const Path& data, int width, int height);
    ~Renderer();
    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;
    void setScene(const Scene& scene, const std::string& space = {});
    void setModel(const std::string& key, const Scene& model);
    using Overlay = std::function<void(const Frame&, const JetSockets*)>;
    void setOverlay(Overlay overlay);
    void resize(int width, int height);
    void draw(const Frame& frame, const Path& capture = {});

  private:
    struct State;
    State* m_state;
  };

  // BGRA top-down, alpha-premultiplied. Size = width * height dwords.
  void drawHud(const Frame&, int width, int height, std::vector<uint32_t>& pixels);

  class Collision
  {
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
    State* m_state;
  };
}
