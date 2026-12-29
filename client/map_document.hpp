#pragma once
#include "runtime.hpp"
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace sky
{
  // Every function here throws std::runtime_error with text fit for the player.

  enum class MapShape : uint8_t
  {
    None,
    Box,
    Ramp,
    Cylinder,
    Stairs,
    Arch,
    Ground
  };

  // A palette entry: one authored compound model (all material groups and its
  // collision shell), one terrain tile, or one unit-sized kit shape.
  struct MapModel
  {
    std::string name;            // stable save key, e.g. "environments/shared/props/barrel.model"
    std::string label;           // short display name
    std::string category;        // palette folder
    std::vector<Instance> parts; // mesh in MapLibrary::meshes(), transform relative to the pivot
    Vec3 low, high;              // model-space bounds
    Vec3 size{1, 1, 1};          // suggested initial scale; kit shapes are unit-sized
    MapShape shape = MapShape::None;
    bool terrain = false; // a piece of the shipped landscape; suggest locking it
    bool solid = true;    // has any collision
  };

  // World is scale*rotation basis rows plus translation, same as Instance.
  struct MapObject
  {
    uint32_t id = 0;             // unique within one MapEdit, use MapEdit::add for new ones
    uint32_t model = 0;          // index into MapLibrary::models()
    uint32_t source = 0;         // 1+shipped placement, 0 when user-made (also for duplicates)
    uint32_t color = 0xffffffff; // 0xAARRGGBB multiplier
    uint32_t texture = 0;        // shapes only: index into MapLibrary::textures(), 0 = plain
    float tile = 4;              // shapes only: metres per texture repeat
    bool solid = true;           // false removes the object's collision
    Transform world;

    bool original() const
    {
      return source != 0;
    }
  };

  enum class MapPickupKind : uint8_t
  {
    Crystal,
    AirCrystal,
    Boost,
    AirBoost,
    WideBoost
  };

  struct MapPickup
  {
    MapPickupKind kind = MapPickupKind::Crystal;
    Vec3 position;
    float yaw = 0;
  };

  struct MapGate
  {
    Vec3 position;
    float radius = 35; // the original pot
  };

  struct MapCourse
  {
    int laps = 1;        // always 1 for a sprint
    bool circuit = true; // false: a sprint that ends at the last gate
    bool plane = false;  // suggested mount for a playtest
    std::vector<MapGate> gates;
    std::vector<MapPickup> pickups;
  };

  // A plain value: copy it for undo snapshots and assign it to restore one.
  struct MapEdit
  {
    std::string title = "Untitled";
    std::string space;  // original space key, for replaceScene
    bool blank = false; // new level: no shipped placements at all
    std::vector<MapObject> objects;
    MapCourse course;
    Vec3 spawn;         // feet
    float spawnYaw = 0; // radians, Actor convention
    uint32_t nextId = 1;
    uint32_t add(MapObject object); // assigns and returns the id, clears source
    MapObject* find(uint32_t id);
    const MapObject* find(uint32_t id) const;
    bool erase(uint32_t id);
    uint32_t duplicate(uint32_t id, Vec3 offset); // 0 if absent
  };

  // Euler editing view, degrees. Rotation order and signs match Actor.
  struct MapPose
  {
    Vec3 position;
    float yaw = 0, pitch = 0, roll = 0;
    Vec3 scale{1, 1, 1};
  };

  MapPose mapPose(const Transform&);
  Transform mapTransform(const MapPose&);
  // Move an existing object to a pose without discarding authored shear/mirror.
  Transform mapRepose(const Transform& before, const MapPose& pose);
  Transform mapCompose(const Transform& local, const Transform& parent);

  struct MapHit
  {
    uint32_t id = 0;
    float distance = 0;
    Vec3 point;

    explicit operator bool() const
    {
      return id != 0;
    }
  };

  struct MapSlot
  {
    bool used = false;
    std::string title, space, error;
    bool blank = false;
  };

  // Owns the geometry of both shipped spaces while the editor is open, so any
  // original model can be placed in any map. Reads only data/<space>.scene and .catalog.
  class MapLibrary
  {
  public:
    static constexpr int slotCount = 12;
    static constexpr size_t maxObjects = 20000, maxGates = 64, maxPickups = 256;
    explicit MapLibrary(const Path& data);
    MapLibrary(const MapLibrary&) = delete;
    MapLibrary& operator=(const MapLibrary&) = delete;

    const std::vector<MapModel>& models() const
    {
      return m_palette;
    }

    const std::vector<Mesh>& meshes() const
    {
      return m_geometry;
    }

    // Sorted; element 0 is "", meaning plain colour.
    const std::vector<std::string>& textures() const
    {
      return m_images;
    }

    uint32_t model(const std::string& name) const; // index, throws if absent
    uint32_t model(MapShape shape) const;

    MapEdit original(const std::string& space) const;                       // complete shipped map
    MapEdit blank(const std::string& space, float ground_size = 400) const; // one ground slab, spawn on it
    // Drops the meshes nobody uses; output satisfies the same rules as loadScene.
    Scene compose(const MapEdit& edit) const;
    void validate(const MapEdit& edit) const;

    // World axis-aligned bounds, for selection boxes.
    void bounds(const MapObject& object, Vec3& low, Vec3& high) const;
    // Exact visible-triangle pick. direction need not be normalized; distance is in metres.
    MapHit pick(const MapEdit& edit, Vec3 origin, Vec3 direction, float range = 5000, bool terrain = true, uint32_t ignore = 0) const;

    // Slots 1..slotCount in the working directory (kit-01.map ...). Saves hold
    // only differences from the shipped map. Stored text is never executed.
    void save(int slot, const MapEdit& edit) const;
    MapEdit load(int slot) const;
    void remove(int slot) const;
    std::vector<MapSlot> slots() const; // element 0 is slot 1; never throws for a bad file

    std::string encode(const MapEdit& edit) const;
    MapEdit decode(const std::string& text) const;

  private:
    // One object of a shipped map.
    struct Placement
    {
      uint32_t model;
      uint32_t first; // its first part in Space::instances
      uint64_t key;   // names it in saves, see placementKey
      Transform world;
    };

    struct Space
    {
      std::string name;
      std::vector<Placement> placements;
      std::vector<Transform> instances; // exact matrices of the staged scene
    };

    class Importer;

    std::vector<Mesh> m_geometry;
    std::vector<MapModel> m_palette;
    std::vector<std::string> m_images;
    std::vector<Space> m_spaces;
    std::unordered_map<std::string, uint32_t> m_names; // model name to palette index

    void add_shapes();
    void add_space(const Path& data, const std::string& name);
    uint32_t add_mesh(Mesh mesh);
    uint32_t add_model(MapModel model);
    const Space& space(const std::string& name) const;
    uint32_t texture(const std::string& key) const; // 0 if absent
  };
}
