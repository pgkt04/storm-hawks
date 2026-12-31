#pragma once
#include "runtime.hpp"
#include <array>
#include <span>
#include <unordered_map>
#include <utility>

namespace sky
{
  inline Vec3 rotate(Vec3 v, const Transform& t)
  {
    return {v.x * t.x.x + v.y * t.y.x + v.z * t.z.x, v.x * t.x.y + v.y * t.y.y + v.z * t.z.y, v.x * t.x.z + v.y * t.y.z + v.z * t.z.z};
  }

  inline Transform compose(const Transform& local, const Transform& parent)
  {
    const Vec3 p = rotate(local.position, parent);
    return {
      rotate(local.x, parent),
      rotate(local.y, parent),
      rotate(local.z, parent),
      {p.x + parent.position.x, p.y + parent.position.y, p.z + parent.position.z}
    };
  }

  struct Box
  {
    Vec3 center, extent;
  };

  // Joint relative to its parent: scale, then XYZW rotation, then translation. Packet layout.
  struct Joint
  {
    Vec3 scale{1, 1, 1}, position{};
    std::array<float, 4> turn{0, 0, 0, 1};
  };

  // Bone-space vertex. A facing vertex holds its quad's centre in position and its corner
  // offset in normal; joint[1] and joint[2] then name the two offset axes, not joints.
  struct SkinVertex
  {
    Vec3 position, normal;
    float u, v;
    std::array<uint16_t, 3> joint;
    std::array<uint8_t, 2> weight; // of 255; the third joint takes the remainder
  };

  struct SkinMaterial
  {
    std::string texture, mask;
    uint32_t color = 0xffffffff;
    bool additive = false, facing = false;
    std::array<uint32_t, 3> dyes{}; // mask channel tints: opaque ARGB, or an Appearance palette number
    int pigment = -1;
    uint32_t neutral = 0xffffffff;
  };

  struct SkinPiece
  {
    uint32_t option = 0, selector = 0;
    std::array<uint32_t, 4> materials{};
    std::vector<SkinVertex> vertices;
    std::vector<uint32_t> indices;
  };

  // Plays the authored clips in data/actors.anim. Actor::clip and Actor::phase choose the frame;
  // the animator only adds idle loops, seats riders and jets, and crossfades between clips.
  class Animator
  {
  public:
    struct Part
    {
      const SkinPiece* piece;
      const SkinMaterial* material;
      size_t pose;
    };

    struct Figure
    {
      std::vector<Part> parts;
      std::vector<std::vector<Transform>> poses; // joint -> actor space
      Box box;
      JetSockets jets;
      bool fading = false;
    };

    explicit Animator(const Path& file);
    ~Animator();
    Animator(const Animator&) = delete;
    Animator& operator=(const Animator&) = delete;
    bool plays(const std::string& model) const;
    size_t rigs() const;
    // Encloses a person in any clip, in actor space, without posing one.
    static Box around(const std::string& model);
    // slot keeps the crossfades of concurrent actors apart; reuse one per actor. An actor with an id
    // ignores slot and keeps its crossfade wherever it stands in the list.
    void pose(const Actor& actor, size_t slot, const Appearance& look, float seconds, Figure& out);
    // sRGB tints of the three mask channels, 0..1.
    std::array<Vec3, 3> dyes(const SkinMaterial& material, const Appearance& look) const;
    Vec3 tint(uint32_t dye, const Appearance& look) const;
    static void skin(const Part& part, std::span<const Transform> pose, Vertex* out);

  private:
    struct State;
    State* m_state;
  };
}
