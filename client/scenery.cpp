#include "scenery.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <fstream>
#include <limits>
#include <span>
#include <stdexcept>
#include <string_view>

namespace sky
{
  namespace
  {
    constexpr size_t limit = 64u << 20;

    void require(bool ok, const char* message)
    {
      if (!ok)
        throw std::runtime_error(message);
    }

    class Reader
    {
      const std::vector<char>& m_data;
      size_t m_pos = 0;

    public:
      explicit Reader(const std::vector<char>& bytes) : m_data(bytes)
      {
      }

      void bytes(void* p, size_t count)
      {
        require(count <= m_data.size() - m_pos, "Truncated scenery packet");
        if (count)
          std::memcpy(p, m_data.data() + m_pos, count);
        m_pos += count;
      }

      template <class T> T read()
      {
        T value;
        bytes(&value, sizeof(value));
        return value;
      }

      // A count can never promise more records than the bytes that remain.
      uint32_t count(size_t record)
      {
        const auto n = read<uint32_t>();
        require(n <= (m_data.size() - m_pos) / record, "Invalid scenery count");
        return n;
      }

      bool done() const
      {
        return m_pos == m_data.size();
      }
    };

    uint32_t adler32(std::span<const uint8_t> bytes)
    {
      uint32_t low = 1, high = 0;
      for (uint8_t byte : bytes)
      {
        low = (low + byte) % 65521;
        high = (high + low) % 65521;
      }
      return high << 16 | low;
    }

    struct Clip
    {
      float rate = 0; // frames per second
      uint32_t frames = 0, bones = 0;
      std::vector<Transform> keys; // frame by frame, one model space transform per bone
      std::vector<Transform> now;

      const Transform& key(size_t frame, size_t bone) const
      {
        return keys[frame * bones + bone];
      }
    };

    struct Skin
    {
      uint32_t clip = 0;
      SkinPiece piece;
    };

    Vec3 plus(Vec3 a, Vec3 b)
    {
      return {a.x + b.x, a.y + b.y, a.z + b.z};
    }

    Vec3 minus(Vec3 a, Vec3 b)
    {
      return {a.x - b.x, a.y - b.y, a.z - b.z};
    }

    Vec3 mix(Vec3 a, Vec3 b, float t)
    {
      return {a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t};
    }

    Transform mix(const Transform& a, const Transform& b, float t)
    {
      return {mix(a.x, b.x, t), mix(a.y, b.y, t), mix(a.z, b.z, t), mix(a.position, b.position, t)};
    }

    float length(Vec3 v)
    {
      return std::hypot(v.x, v.y, v.z);
    }

    bool valid(Vec3 v)
    {
      return std::abs(v.x) < 1e7f && std::abs(v.y) < 1e7f && std::abs(v.z) < 1e7f;
    }

    bool valid(const Transform& t)
    {
      return valid(t.x) && valid(t.y) && valid(t.z) && valid(t.position);
    }

    struct Range
    {
      static constexpr float far = std::numeric_limits<float>::max();
      Vec3 low{far, far, far}, high{-far, -far, -far};

      void add(Vec3 p)
      {
        low = {std::min(low.x, p.x), std::min(low.y, p.y), std::min(low.z, p.z)};
        high = {std::max(high.x, p.x), std::max(high.y, p.y), std::max(high.z, p.z)};
      }

      void add(Vec3 center, Vec3 extent)
      {
        add(minus(center, extent));
        add(plus(center, extent));
      }

      void add(const Range& r, const Transform& t)
      {
        if (r.low.x > r.high.x)
          return;
        const Box b = r.box();
        const auto reach = [&](float x, float y, float z)
        {
          return std::abs(x) * b.extent.x + std::abs(y) * b.extent.y + std::abs(z) * b.extent.z;
        };
        add(plus(rotate(b.center, t), t.position), {reach(t.x.x, t.y.x, t.z.x), reach(t.x.y, t.y.y, t.z.y), reach(t.x.z, t.y.z, t.z.z)});
      }

      Box box() const
      {
        return {
          {(low.x + high.x) / 2, (low.y + high.y) / 2, (low.z + high.z) / 2},
          {(high.x - low.x) / 2, (high.y - low.y) / 2, (high.z - low.z) / 2}
        };
      }
    };

    // Blended frames and weighted vertices stay inside the union of the keyed bone boxes.
    Box sweep(const Clip& clip, const std::vector<Range>& bones, size_t first = 0)
    {
      Range all;
      for (size_t f = 0; f < clip.frames; ++f)
        for (size_t b = 0; b < bones.size(); ++b)
          all.add(bones[b], clip.key(f, first + b));
      return all.box();
    }

    Range enclose(const std::vector<Vertex>& vertices)
    {
      Range r;
      for (const Vertex& v : vertices)
        r.add(v.position);
      return r;
    }

    // Splits a flat quad into its centre and corner offsets, which the scene shader turns to the camera.
    // Returns the longest offset.
    float face(std::vector<Vertex>& quad, Vec3& center)
    {
      const Box b = enclose(quad).box();
      center = b.center;
      const float size[] = {b.extent.x, b.extent.y, b.extent.z};
      const auto flat = std::min_element(size, size + 3) - size;
      float reach = 0;
      for (Vertex& v : quad)
      {
        const Vec3 d = minus(v.position, center);
        v.normal = flat == 0 ? Vec3{d.y, d.z, 0} : flat == 1 ? Vec3{d.x, d.z, 0} : Vec3{d.x, d.y, 0};
        v.position = center;
        reach = std::max(reach, length(v.normal));
      }
      return reach;
    }

    // However the camera turns it, a quad stays inside the sphere of its corners.
    Box sweep_facing(const Clip& clip, size_t bone, Vec3 center, float reach)
    {
      Range all;
      for (size_t f = 0; f < clip.frames; ++f)
      {
        const Transform& t = clip.key(f, bone);
        const float size = reach * length(t.x);
        all.add(plus(rotate(center, t), t.position), {size, size, size});
      }
      return all.box();
    }

    void read_clip(Reader& in, Clip& c)
    {
      c.rate = in.read<float>();
      c.frames = in.read<uint32_t>();
      c.bones = in.read<uint32_t>();
      require(
        c.rate >= 0 && c.rate <= 1000 && c.frames && c.bones && uint64_t(c.frames) * c.bones <= limit / sizeof(Transform),
        "Invalid scenery clip"
      );
      c.keys.resize(size_t(c.frames) * c.bones);
      in.bytes(c.keys.data(), c.keys.size() * sizeof(Transform));
      require(std::all_of(c.keys.begin(), c.keys.end(), [](const Transform& t) { return valid(t); }), "Invalid scenery key");
      c.now.assign(c.keys.begin(), c.keys.begin() + c.bones);
    }

    // Returns the box of the whole clip.
    Box read_skin(Reader& in, const std::vector<Clip>& clips, Skin& s)
    {
      s.clip = in.read<uint32_t>();
      require(s.clip < clips.size(), "Invalid scenery skin");
      const Clip& clip = clips[s.clip];
      auto& vertices = s.piece.vertices;
      vertices.resize(in.count(sizeof(SkinVertex)));
      require(!vertices.empty(), "Empty scenery skin");
      in.bytes(vertices.data(), vertices.size() * sizeof(SkinVertex));
      const auto known = [&](uint16_t joint)
      {
        return joint < clip.bones;
      };
      std::vector<Range> bones(clip.bones);
      for (const SkinVertex& v : vertices)
      {
        require(
          valid(v.position) && valid(v.normal) && std::isfinite(v.u) && std::isfinite(v.v) && v.weight[0] + v.weight[1] <= 255 &&
            std::all_of(v.joint.begin(), v.joint.end(), known),
          "Invalid scenery vertex"
        );
        const int weights[] = {v.weight[0], v.weight[1], 255 - v.weight[0] - v.weight[1]};
        for (size_t i = 0; i < 3; ++i)
          if (weights[i])
            bones[v.joint[i]].add(v.position);
      }
      return sweep(clip, bones);
    }
  }

  struct Scenery::State
  {
    std::vector<Clip> clips;
    std::vector<Skin> skins;
    std::vector<Draw> draws;
    std::vector<bool> replaced;
    std::vector<uint32_t> sources;
    Scene models;
    float seconds = std::numeric_limits<float>::quiet_NaN();

    void load(const std::vector<char>& bytes, const Scene& scene);
    Box fit(const Draw& draw, const std::vector<Box>& skin_boxes, Mesh& mesh) const;
    void read_copies(Reader& in, const Scene& scene, uint32_t mesh);
  };

  void Scenery::State::load(const std::vector<char>& bytes, const Scene& scene)
  {
    static_assert(sizeof(Transform) == 48 && sizeof(SkinVertex) == 40 && sizeof(Instance) == 52);
    Reader in(bytes);
    const auto magic = in.read<std::array<char, 8>>();
    require(std::string_view(magic.data(), 8) == "SKYSCY01", "Unknown scenery format");
    // The packet names instances by number, so it only fits the exact scene it was staged with.
    const auto* raw = reinterpret_cast<const uint8_t*>(scene.instances.data());
    const std::array<uint32_t, 3> stamp{
      static_cast<uint32_t>(scene.meshes.size()), static_cast<uint32_t>(scene.instances.size()),
      adler32({raw, scene.instances.size() * sizeof(Instance)})
    };
    require(in.read<std::array<uint32_t, 3>>() == stamp, "Scenery was staged for another scene");

    clips.resize(in.count(12));
    for (Clip& c : clips)
      read_clip(in, c);
    skins.resize(in.count(8));
    std::vector<Box> skin_boxes;
    skin_boxes.reserve(skins.size());
    for (Skin& s : skins)
      skin_boxes.push_back(read_skin(in, clips, s));

    draws.resize(in.count(20));
    models.meshes.reserve(draws.size());
    replaced.resize(scene.instances.size());
    for (Draw& d : draws)
    {
      const auto source = in.read<uint32_t>();
      d.kind = in.read<Kind>();
      d.clip = in.read<uint32_t>();
      d.index = in.read<uint32_t>();
      require(source < scene.meshes.size() && d.clip < clips.size() && d.kind <= Kind::Skin, "Invalid scenery draw");
      const auto index = static_cast<uint32_t>(models.meshes.size());
      Mesh& mesh = models.meshes.emplace_back(scene.meshes[source]);
      require((mesh.color >> 24) && !mesh.vertices.empty(), "Invisible scenery draw");
      d.box = fit(d, skin_boxes, mesh);
      read_copies(in, scene, index);
    }
    require(in.done(), "Trailing scenery data");
  }

  // Checks the draw against its mesh and returns the box of the whole clip. Rewrites a facing mesh.
  Box Scenery::State::fit(const Draw& draw, const std::vector<Box>& skin_boxes, Mesh& mesh) const
  {
    const Clip& clip = clips[draw.clip];
    if (draw.kind == Kind::Skin)
    {
      require(
        draw.index < skins.size() && skins[draw.index].clip == draw.clip && skins[draw.index].piece.vertices.size() == mesh.vertices.size(),
        "Scenery skin does not fit its mesh"
      );
      return skin_boxes[draw.index];
    }
    require(draw.index < clip.bones, "Invalid scenery bone");
    if (draw.kind == Kind::Rigid)
      return sweep(clip, {enclose(mesh.vertices)}, draw.index);
    Vec3 center;
    const float reach = face(mesh.vertices, center);
    return sweep_facing(clip, draw.index, center, reach);
  }

  void Scenery::State::read_copies(Reader& in, const Scene& scene, uint32_t mesh)
  {
    const size_t vertices = models.meshes[mesh].vertices.size();
    const auto copies = in.count(sizeof(uint32_t) + sizeof(Transform));
    require(copies != 0, "Unplaced scenery draw");
    for (uint32_t i = 0; i < copies; ++i)
    {
      const auto instance = in.read<uint32_t>();
      const auto world = in.read<Transform>();
      require(
        instance < replaced.size() && !replaced[instance] && valid(world) &&
          scene.meshes[scene.instances[instance].mesh].vertices.size() == vertices,
        "Invalid scenery placement"
      );
      replaced[instance] = true;
      models.instances.push_back({mesh, world});
      sources.push_back(instance);
    }
  }

  Scenery::Scenery(const Path& path, const Scene& scene) : m_state(std::make_unique<State>())
  {
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    const auto size = file.tellg();
    require(file && size >= 8 && size <= static_cast<std::streamoff>(limit), "Missing or oversized scenery");
    std::vector<char> bytes(static_cast<size_t>(size));
    file.seekg(0);
    require(bool(file.read(bytes.data(), size)), "Truncated scenery file");
    m_state->load(bytes, scene);
  }

  Scenery::~Scenery() = default;

  bool Scenery::replaces(size_t instance) const
  {
    return m_state->replaced[instance];
  }

  Scene Scenery::takeModels()
  {
    return std::move(m_state->models);
  }

  const std::vector<uint32_t>& Scenery::sources() const
  {
    return m_state->sources;
  }

  const std::vector<Scenery::Draw>& Scenery::draws() const
  {
    return m_state->draws;
  }

  size_t Scenery::skins() const
  {
    return m_state->skins.size();
  }

  size_t Scenery::vertices(size_t skin) const
  {
    return m_state->skins[skin].piece.vertices.size();
  }

  void Scenery::update(float seconds)
  {
    if (seconds == m_state->seconds)
      return; // paused
    m_state->seconds = seconds;
    for (Clip& c : m_state->clips)
    {
      if (c.frames < 2)
        continue;
      // The last key closes the loop and is the first one again.
      const float span = static_cast<float>(c.frames - 1);
      const float at = std::clamp(std::fmod(seconds * c.rate, span), 0.f, span);
      const auto frame = std::min(static_cast<uint32_t>(at), c.frames - 2);
      const Transform* key = c.keys.data() + size_t(frame) * c.bones;
      for (uint32_t b = 0; b < c.bones; ++b)
        c.now[b] = mix(key[b], key[b + c.bones], at - static_cast<float>(frame));
    }
  }

  const Transform& Scenery::pose(const Draw& d) const
  {
    // Skinned vertices already leave skin() in model space.
    static const Transform still;
    return d.kind == Kind::Skin ? still : m_state->clips[d.clip].now[d.index];
  }

  void Scenery::skin(size_t index, Vertex* out) const
  {
    static const SkinMaterial plain;
    const Skin& s = m_state->skins[index];
    Animator::skin({&s.piece, &plain, 0}, m_state->clips[s.clip].now, out);
  }
}
