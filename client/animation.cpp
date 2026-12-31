#include "animation.hpp"
#include "pilot_mesh.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string_view>

namespace sky
{
  namespace
  {
    constexpr uint32_t none = 0xffffffff;
    constexpr float framesPerSecond = 30;
    constexpr size_t limit = 64u << 20;
    constexpr size_t paletteCount = 6;

    void require(bool ok, const char* message)
    {
      if (!ok)
        throw std::runtime_error(message);
    }

    struct Track
    {
      uint32_t joint, first, count;
    };

    struct Clip
    {
      float blend = 0;
      uint32_t frames = 1;
      std::vector<Track> tracks;
      std::vector<Joint> keys;
    };

    struct Rig
    {
      std::vector<int32_t> parents;
      std::vector<Joint> rest;
      std::unordered_map<std::string, uint32_t> joints;
      std::unordered_map<std::string, Clip> clips;
      std::vector<SkinPiece> pieces;
      std::unordered_map<int, std::vector<uint32_t>> outfits; // item -> piece options
      float reach = 0;                                        // farthest vertex from a joint it follows, in bone space

      uint32_t joint(const std::string& name) const
      {
        const auto it = joints.find(name);
        if (it == joints.end())
          throw std::runtime_error("Rig has no joint " + name);
        return it->second;
      }
    };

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
        require(count <= m_data.size() - m_pos, "Truncated animation packet");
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
        require(n <= (m_data.size() - m_pos) / record, "Invalid animation count");
        return n;
      }

      std::string text()
      {
        std::string value(count(1), '\0');
        require(value.size() <= 255, "Invalid animation name");
        bytes(value.data(), value.size());
        return value;
      }

      bool done() const
      {
        return m_pos == m_data.size();
      }
    };

    bool valid(Vec3 v)
    {
      return std::abs(v.x) < 1e6f && std::abs(v.y) < 1e6f && std::abs(v.z) < 1e6f;
    }

    bool valid(const Joint& j)
    {
      float n = 0;
      for (float q : j.turn)
        n += q * q;
      return valid(j.scale) && valid(j.position) && std::abs(n - 1) < 1e-3f;
    }

    float length(Vec3 v)
    {
      return std::hypot(v.x, v.y, v.z);
    }

    Vec3 mix(Vec3 a, Vec3 b, float t)
    {
      return {a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t};
    }

    Joint mix(const Joint& a, const Joint& b, float t)
    {
      Joint out{mix(a.scale, b.scale, t), mix(a.position, b.position, t), {}};
      float dot = 0, size = 0;
      for (int i = 0; i < 4; ++i)
        dot += a.turn[i] * b.turn[i];
      const float near = 1 - t, far = dot < 0 ? -t : t; // q and -q are one rotation; take the short way
      for (int i = 0; i < 4; ++i)
      {
        out.turn[i] = near * a.turn[i] + far * b.turn[i];
        size += out.turn[i] * out.turn[i];
      }
      const float unit = 1 / std::sqrt(size);
      for (float& q : out.turn)
        q *= unit;
      return out;
    }

    // A mirror can sit on any one axis, given half a turn. Blending two such spellings squashes the
    // joint flat and turns it over, as it did to the right engine, so every key mirrors along X.
    void mirror_along_x(Joint& j)
    {
      const bool flip_y = j.scale.y < 0, flip_z = j.scale.z < 0;
      if (!flip_y && !flip_z)
        return;
      const auto [x, y, z, w] = j.turn;
      if (flip_y && flip_z)
        j.turn = {w, z, -y, -x};
      else if (flip_z)
        j.turn = {-z, w, x, -y};
      else
        j.turn = {y, -x, w, -z};
      if (flip_y != flip_z)
        j.scale.x = -j.scale.x;
      j.scale.y = std::abs(j.scale.y);
      j.scale.z = std::abs(j.scale.z);
    }

    Vec3 cross(Vec3 a, Vec3 b)
    {
      return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
    }

    float dot(Vec3 a, Vec3 b)
    {
      return a.x * b.x + a.y * b.y + a.z * b.z;
    }

    Vec3 apply(Vec3 v, const Transform& m)
    {
      const Vec3 p = rotate(v, m);
      return {p.x + m.position.x, p.y + m.position.y, p.z + m.position.z};
    }

    Transform local(const Joint& j)
    {
      const auto [x, y, z, w] = j.turn;
      const auto row = [](float s, float a, float b, float c)
      {
        return Vec3{s * a, s * b, s * c};
      };
      return {
        row(j.scale.x, 1 - 2 * (y * y + z * z), 2 * (x * y + z * w), 2 * (x * z - y * w)),
        row(j.scale.y, 2 * (x * y - z * w), 1 - 2 * (x * x + z * z), 2 * (y * z + x * w)),
        row(j.scale.z, 2 * (x * z + y * w), 2 * (y * z - x * w), 1 - 2 * (x * x + y * y)), j.position
      };
    }

    Transform inverse(const Transform& m)
    {
      const Vec3 a = cross(m.y, m.z), b = cross(m.z, m.x), c = cross(m.x, m.y);
      const float det = dot(m.x, a);
      if (!(std::abs(det) > 1e-12f))
        return {}; // a joint scaled to nothing has no seat
      Transform out{{a.x / det, b.x / det, c.x / det}, {a.y / det, b.y / det, c.y / det}, {a.z / det, b.z / det, c.z / det}, {}};
      const Vec3 p = rotate(m.position, out);
      out.position = {-p.x, -p.y, -p.z};
      return out;
    }

    void sample(const Rig& rig, const Clip& clip, float phase, std::vector<Joint>& out)
    {
      out = rig.rest;
      const float at = std::clamp(phase, 0.f, 1.f) * static_cast<float>(clip.frames - 1);
      const auto frame = std::min(static_cast<uint32_t>(at), clip.frames - 1);
      const float part = at - static_cast<float>(frame);
      for (const Track& t : clip.tracks)
      {
        const Joint* key = clip.keys.data() + t.first;
        out[t.joint] = t.count == 1 ? *key : part > 0 ? mix(key[frame], key[frame + 1], part) : key[frame];
      }
    }

    void place(const Rig& rig, const std::vector<Joint>& joints, const Transform& root, std::vector<Transform>& out)
    {
      out.resize(joints.size());
      for (size_t i = 0; i < joints.size(); ++i)
        out[i] = compose(local(joints[i]), rig.parents[i] < 0 ? root : out[static_cast<size_t>(rig.parents[i])]);
    }

    float loop(const Clip& clip, float seconds)
    {
      if (clip.frames < 2)
        return 0;
      const float turns = seconds * framesPerSecond / static_cast<float>(clip.frames - 1);
      return turns - std::floor(turns);
    }

    SkinMaterial read_material(Reader& in)
    {
      SkinMaterial m;
      m.texture = in.text();
      m.mask = in.text();
      m.color = in.read<uint32_t>();
      const auto flags = in.read<uint32_t>();
      m.additive = (flags & 1) != 0;
      m.facing = (flags & 2) != 0;
      m.dyes = in.read<std::array<uint32_t, 3>>();
      const auto known = [](uint32_t dye)
      {
        return dye < paletteCount || dye >> 24 == 255;
      };
      require(flags <= 3 && (m.mask.empty() || std::all_of(m.dyes.begin(), m.dyes.end(), known)), "Invalid actor material");
      return m;
    }

    void read_joints(Reader& in, Rig& rig)
    {
      const uint32_t count = in.count(48);
      require(count && count <= 4096, "Invalid actor rig");
      for (uint32_t i = 0; i < count; ++i)
      {
        rig.joints.emplace(in.text(), i);
        const int32_t parent = rig.parents.emplace_back(in.read<int32_t>());
        Joint& rest = rig.rest.emplace_back(in.read<Joint>());
        require(parent >= -1 && parent < static_cast<int32_t>(i) && valid(rest), "Invalid joint");
        mirror_along_x(rest);
      }
    }

    void read_clip(Reader& in, size_t joints, Clip& clip)
    {
      require(clip.tracks.empty(), "Duplicate clip");
      clip.blend = in.read<float>();
      clip.frames = in.read<uint32_t>();
      require(clip.blend >= 0 && clip.blend <= 5 && clip.frames && clip.frames <= 65536, "Invalid clip");
      clip.tracks.resize(in.count(8 + sizeof(Joint)));
      for (Track& t : clip.tracks)
      {
        t.joint = in.read<uint32_t>();
        t.count = in.count(sizeof(Joint));
        t.first = static_cast<uint32_t>(clip.keys.size());
        require(t.joint < joints && (t.count == 1 || t.count == clip.frames), "Invalid clip track");
        clip.keys.resize(clip.keys.size() + t.count);
        in.bytes(clip.keys.data() + t.first, t.count * sizeof(Joint));
      }
      require(std::all_of(clip.keys.begin(), clip.keys.end(), [](const Joint& j) { return valid(j); }), "Invalid clip key");
      for (Joint& key : clip.keys)
        mirror_along_x(key);
    }

    // Returns the farthest vertex from a joint it follows.
    float read_piece(Reader& in, size_t joints, const std::deque<SkinMaterial>& materials, SkinPiece& piece)
    {
      piece.option = in.read<uint32_t>();
      piece.selector = in.read<uint32_t>();
      piece.materials = in.read<std::array<uint32_t, 4>>();
      const auto vertices = in.read<uint32_t>(), indices = in.read<uint32_t>();
      require(
        piece.selector <= 1 && vertices && vertices <= 1000000 && indices && indices <= 3000000 && indices % 3 == 0,
        "Invalid actor geometry"
      );
      bool facing = false;
      for (uint32_t m : piece.materials)
      {
        if (m == none)
          continue;
        require(m < materials.size(), "Invalid piece material");
        facing |= materials[m].facing;
      }
      piece.vertices.resize(vertices);
      piece.indices.resize(indices);
      in.bytes(piece.vertices.data(), vertices * sizeof(SkinVertex));
      in.bytes(piece.indices.data(), indices * sizeof(uint32_t));

      float reach = 0;
      for (const SkinVertex& v : piece.vertices)
      {
        const size_t others = facing ? 3 : joints; // a facing vertex names two axes after its joint
        require(
          valid(v.position) && valid(v.normal) && std::isfinite(v.u) && std::isfinite(v.v) && v.joint[0] < joints && v.joint[1] < others &&
            v.joint[2] < others && v.weight[0] + v.weight[1] <= 255,
          "Invalid actor vertex"
        );
        reach = std::max(reach, length(v.position) + (facing ? length(v.normal) : 0));
      }
      require(*std::max_element(piece.indices.begin(), piece.indices.end()) < vertices, "Invalid actor triangle");
      return reach;
    }

    void read_rig(Reader& in, const std::deque<SkinMaterial>& materials, Rig& rig)
    {
      require(rig.rest.empty(), "Duplicate actor rig");
      read_joints(in, rig);
      const size_t joints = rig.rest.size();
      for (uint32_t n = in.count(16); n; --n)
        read_clip(in, joints, rig.clips[in.text()]);
      rig.pieces.resize(in.count(32));
      for (SkinPiece& piece : rig.pieces)
        rig.reach = std::max(rig.reach, read_piece(in, joints, materials, piece));
      for (uint32_t n = in.count(8); n; --n)
      {
        auto& options = rig.outfits[in.read<int32_t>()];
        options.resize(in.count(sizeof(uint32_t)));
        in.bytes(options.data(), options.size() * sizeof(uint32_t));
      }
    }

    struct Family
    {
      const char *rig, *idle;
      uint32_t option;
    };

    const std::unordered_map<std::string_view, Family> families = {
      {"vendor", {"vendor", "anim_wallop_m_idleaction001", 0}},
      {"vendor_human", {"human_m", "idle001", 1}}, // the shopkeeper wears hair001
      {"console", {"console", "cycle_flippers", 0}},
      {"crystal", {"crystal", "crystal_rotate", 0}},
      {"crystal_holder", {"crystal_holder", "idle", 0}},
      {"crystal_air", {"crystal_holder", "idle", 1}}, // holding its crystal
      {"boost_air", {"boost_air", "idle", 0}},
      {"fx_crystal", {"fx_crystal", "crystalpickup", 0}},
      {"fx_boost", {"fx_boost", "groundboostposts", 0}},
      {"fx_boost_air", {"fx_boost_air", "vfx", 0}},
      {"fx_boost_2", {"fx_boost_2", "vfx", 0}},
    };

    constexpr const char *jets[] = {"pipejet", "thrustjet"}, *sides[] = {"_L", "_R"};

    // The hull and each jet name their shared nozzle alike.
    std::string nozzle(const char* jet, const char* side)
    {
      return std::string("HP_") + jet + side;
    }

    bool pilot(const std::string& model)
    {
      return model == "avatar" || model == "bike" || model == "plane";
    }

    // Whether a pose is fresh enough to fade from. Time runs backwards when a new session starts.
    bool recent(float last, float seconds)
    {
      return seconds >= last && seconds - last < .5f;
    }

    size_t mood(const std::string& clip)
    {
      if (clip == "wave001" || clip == "fistpump001")
        return 2;
      return clip == "defeat001" ? 3 : 1;
    }

    // Chooses pieces by hair option or worn item, and their materials by outfit or mood.
    struct Style
    {
      uint32_t option = 0;
      size_t outfit = 0, mood = 0;
      int item = 0;

      bool shows(const Rig& rig, uint32_t piece) const
      {
        if (!piece || piece == option)
          return true;
        const auto trim = rig.outfits.find(item);
        return trim != rig.outfits.end() && std::find(trim->second.begin(), trim->second.end(), piece) != trim->second.end();
      }
    };

    Vertex facing_vertex(const SkinVertex& v, std::span<const Transform> pose)
    {
      const Transform& m = pose[v.joint[0]];
      const Vec3* rows[] = {&m.x, &m.y, &m.z};
      const float offset[] = {v.normal.x, v.normal.y, v.normal.z};
      const auto corner = [&](uint16_t axis)
      {
        return offset[axis] * length(*rows[axis]);
      };
      return {apply(v.position, m), {corner(v.joint[1]), corner(v.joint[2]), 0}, v.u, v.v};
    }

    Vertex weighted_vertex(const SkinVertex& v, std::span<const Transform> pose)
    {
      const int weights[] = {v.weight[0], v.weight[1], 255 - v.weight[0] - v.weight[1]};
      Vec3 p{}, n{};
      for (size_t i = 0; i < 3; ++i)
      {
        if (!weights[i])
          continue;
        const Transform& m = pose[v.joint[i]];
        const float w = static_cast<float>(weights[i]) / 255.f;
        const Vec3 a = apply(v.position, m), b = rotate(v.normal, m);
        p = {p.x + a.x * w, p.y + a.y * w, p.z + a.z * w};
        n = {n.x + b.x * w, n.y + b.y * w, n.z + b.z * w};
      }
      const float size = length(n);
      if (size > 1e-12f)
        n = {n.x / size, n.y / size, n.z / size};
      return {p, n, v.u, v.v};
    }
  }

  struct Animator::State
  {
    std::array<std::array<Vec3, 256>, paletteCount> palettes;
    std::deque<SkinMaterial> materials;
    std::unordered_map<std::string, Rig> rigs;
    std::array<std::array<std::optional<PilotMesh>, 2>, 2> heads;

    const PilotMesh& head(const Rig& rig, const Appearance& look)
    {
      auto& mesh = heads[look.species - 1][look.gender];
      if (!mesh)
      {
        const PilotRig source{look.gender == 0, rig.joints, rig.pieces, materials, rigs.at("vendor").pieces};
        mesh = look.species == 1 ? merb_mesh(source) : wallop_mesh(source);
      }
      return *mesh;
    }

    // One playing skeleton. A clip change fades from whatever pose was on screen.
    struct Player
    {
      const Rig* rig = nullptr;
      std::string clip;
      std::vector<Joint> now, from;
      float started = 0, last = 0, fade = 0;
    };

    using Players = std::array<Player, 2>; // vehicle or prop, then rider or walker

    struct Person
    {
      uint32_t id;
      float seen;
      Players players;
    };

    std::vector<Players> slots;
    std::vector<Person> people; // no longer than the most seen within one memory span
    std::vector<Joint> scratch;

    const Rig& rig(const std::string& name) const
    {
      const auto it = rigs.find(name);
      if (it == rigs.end())
        throw std::runtime_error("Actor rig not staged: " + name);
      return it->second;
    }

    void load(const Path& path);
    void check_staged() const;
    Players& person(uint32_t id, float seconds);
    static bool play(Player& p, const Rig& rig, const std::string& name, float phase, float seconds);
    struct Composer;
  };

  void Animator::State::load(const Path& path)
  {
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    const auto size = file.tellg();
    require(file && size >= 8 && size <= static_cast<std::streamoff>(limit), "Missing or oversized actors.anim");
    std::vector<char> bytes(static_cast<size_t>(size));
    file.seekg(0);
    require(bool(file.read(bytes.data(), size)), "Truncated actors.anim");

    Reader in(bytes);
    const auto magic = in.read<std::array<char, 8>>();
    require(std::string_view(magic.data(), 8) == "SKYANM01", "Unknown animation format");
    for (auto& table : palettes)
      for (Vec3& tint : table)
      {
        const auto rgb = in.read<std::array<uint8_t, 3>>();
        tint = {rgb[0] / 255.f, rgb[1] / 255.f, rgb[2] / 255.f};
      }
    materials.resize(in.count(28));
    for (SkinMaterial& m : materials)
      m = read_material(in);
    for (uint32_t n = in.count(20); n; --n)
      read_rig(in, materials, rigs[in.text()]);
    require(in.done(), "Trailing animation data");
    check_staged();
  }

  // Every rig, clip and joint named in this file must exist before the first frame needs it.
  void Animator::State::check_staged() const
  {
    const auto needs = [&](const char* key, const char* clip)
    {
      if (!rig(key).clips.contains(clip))
        throw std::runtime_error(std::string("Actor clip not staged: ") + clip);
    };
    for (const auto& [model, family] : families)
      needs(family.rig, family.idle);
    needs("crystal_holder", "blades");
    for (const char* key : {"human_m", "human_f"})
    {
      needs(key, "idle001");
      needs(key, "onbike_idle001");
      rig(key).joint("HP_base");
    }
    needs("skimmer", "bike");
    needs("skimmer", "fly");
    const Rig& hull = rig("skimmer");
    hull.joint("HP_base");
    for (const char* jet : jets)
    {
      needs(jet, "mediumspeed");
      for (const char* side : sides)
      {
        hull.joint(nozzle(jet, side));
        rig(jet).joint(nozzle(jet, side));
      }
    }
  }

  // A person out of sight for longer than a crossfade remembers gives up their place to the next one.
  Animator::State::Players& Animator::State::person(uint32_t id, float seconds)
  {
    auto it = std::ranges::find(people, id, &Person::id);
    if (it == people.end())
    {
      it = std::ranges::find_if(people, [&](const Person& p) { return !recent(p.seen, seconds); });
      if (it == people.end())
        it = people.emplace(it);
      it->id = id;
      for (Player& p : it->players)
        p.rig = nullptr;
    }
    it->seen = seconds;
    return it->players;
  }

  // Leaves the pose in p.now and returns whether a crossfade is still running.
  bool Animator::State::play(Player& p, const Rig& rig, const std::string& name, float phase, float seconds)
  {
    const Clip& clip = rig.clips.at(name);
    if (p.rig != &rig || !recent(p.last, seconds))
    {
      p.rig = &rig;
      p.clip = name;
      p.fade = 0;
    }
    else if (p.clip != name)
    {
      p.from.swap(p.now);
      p.clip = name;
      p.started = seconds;
      p.fade = clip.blend;
    }
    p.last = seconds;
    sample(rig, clip, phase, p.now);
    if (p.fade <= 0)
      return false;
    const float t = (seconds - p.started) / p.fade;
    if (t >= 1)
    {
      p.fade = 0;
      return false;
    }
    for (size_t i = 0; i < p.now.size(); ++i)
      p.now[i] = mix(p.from[i], p.now[i], t);
    return true;
  }

  // Builds one figure: poses its rigs in actor space, lists their visible pieces and grows the bounds.
  struct Animator::State::Composer
  {
    State& state;
    const Actor& actor;
    float seconds;
    Figure& out;
    size_t used = 0;
    Vec3 low{1e9f, 1e9f, 1e9f}, high{-1e9f, -1e9f, -1e9f};

    // The slot of the next pose, reusing last frame's storage. A new slot moves the earlier ones.
    std::vector<Transform>& next()
    {
      return used < out.poses.size() ? out.poses[used] : out.poses.emplace_back();
    }

    void enclose(const Rig& rig, const std::vector<Transform>& pose)
    {
      for (const Transform& m : pose)
      {
        const float r = rig.reach * std::sqrt(dot(m.x, m.x) + dot(m.y, m.y) + dot(m.z, m.z));
        const Vec3 p = m.position;
        low = {std::min(low.x, p.x - r), std::min(low.y, p.y - r), std::min(low.z, p.z - r)};
        high = {std::max(high.x, p.x + r), std::max(high.y, p.y + r), std::max(high.z, p.z + r)};
      }
    }

    Box box() const
    {
      return {
        {(low.x + high.x) / 2, (low.y + high.y) / 2, (low.z + high.z) / 2},
        {(high.x - low.x) / 2, (high.y - low.y) / 2, (high.z - low.z) / 2}
      };
    }

    // Returns the index of the finished pose.
    size_t draw(const Rig& rig, const std::vector<Joint>& joints, const Transform& root, const Style& style = {}, const PilotMesh* head = nullptr)
    {
      auto& pose = next();
      place(rig, joints, root, pose);
      enclose(rig, pose);
      const auto add = [&](const SkinPiece& piece)
      {
        const uint32_t material = piece.materials[piece.selector ? style.mood : style.outfit];
        if (material != none && style.shows(rig, piece.option))
          out.parts.push_back({&piece, &state.materials[material], used});
      };
      for (const SkinPiece& piece : rig.pieces)
        if (!head || (!piece.selector && piece.option != 1 && piece.option != 2))
          add(piece);
      if (head)
        for (const SkinPiece& piece : head->pieces)
          add(piece);
      return used++;
    }

    // The root which lands a rig's own hardpoint on the anchor, whatever offset it is authored with.
    Transform mount(const Rig& rig, const std::vector<Joint>& joints, const std::string& hardpoint, const Transform& anchor)
    {
      auto& pose = next(); // draw() overwrites it
      place(rig, joints, {}, pose);
      return compose(inverse(pose[rig.joint(hardpoint)]), anchor);
    }

    // An unknown clip name plays the idle loop, so a caller never freezes a figure.
    void play(Player& player, const Rig& rig, const std::string& idle)
    {
      const bool known = rig.clips.contains(actor.clip);
      const std::string& name = known ? actor.clip : idle;
      const float phase = known && std::isfinite(actor.phase) ? actor.phase : loop(rig.clips.at(name), seconds);
      out.fading |= State::play(player, rig, name, phase, seconds);
    }

    const std::vector<Joint>& loop_pose(const Rig& rig, const Clip& clip)
    {
      sample(rig, clip, loop(clip, seconds), state.scratch);
      return state.scratch;
    }

    void draw_prop(Player& player)
    {
      const Family& family = families.at(actor.model);
      const Rig& rig = state.rig(family.rig);
      play(player, rig, family.idle);
      // The rotor plays on its own authored track, under idle and hit alike.
      if (const auto blades = rig.clips.find("blades"); blades != rig.clips.end())
      {
        const auto& turning = loop_pose(rig, blades->second);
        for (const Track& t : blades->second.tracks)
          if (t.count > 1)
            player.now[t.joint] = turning[t.joint];
      }
      draw(rig, player.now, {}, {family.option});
    }

    // Returns the seat.
    Transform draw_craft(Player& player)
    {
      const Rig& craft = state.rig("skimmer");
      play(player, craft, actor.model == "bike" ? "bike" : "fly");
      const size_t hull = draw(craft, player.now, {});
      const auto anchor = [&](const std::string& name)
      {
        return out.poses[hull][craft.joint(name)];
      };
      const auto attach = [&](const char* name, std::array<Vec3, 2>& sockets)
      {
        const Rig& jet = state.rig(name);
        const auto& burning = loop_pose(jet, jet.clips.at("mediumspeed"));
        for (size_t i = 0; i < sockets.size(); ++i)
        {
          const std::string joint = nozzle(name, sides[i]);
          const Transform socket = anchor(joint);
          sockets[i] = socket.position;
          draw(jet, burning, mount(jet, burning, joint, socket));
        }
      };
      attach("pipejet", out.jets.pipe);
      attach("thrustjet", out.jets.thrust);
      return anchor("HP_base");
    }

    void draw_pilot(Player& vehicle, Player& body, const Appearance& look)
    {
      const Rig& human = state.rig(look.gender ? "human_m" : "human_f");
      const bool mounted = actor.model != "avatar";
      Transform root;
      if (look.species == 1)
        root.x.x = .94f;
      else if (look.species == 2)
      {
        root.x.x = mounted ? 1.22f : 1.33f;
        root.z.z = mounted ? 1.10f : 1.14f;
      }
      play(body, human, mounted ? "onbike_idle001" : "idle001");
      if (mounted)
        root = mount(human, body.now, "HP_base", compose(root, draw_craft(vehicle)));
      const Style style{
        static_cast<uint32_t>(std::clamp(look.hair, 0, 2)), static_cast<size_t>(std::clamp(look.clothes, 0, 2)) + 1, mood(body.clip), look.item
      };
      draw(human, body.now, root, style, look.species ? &state.head(human, look) : nullptr);
    }
  };

  Animator::Animator(const Path& file) : m_state(nullptr)
  {
    auto loaded = std::make_unique<State>();
    loaded->load(file);
    m_state = loaded.release();
  }

  Animator::~Animator()
  {
    delete m_state;
  }

  bool Animator::plays(const std::string& model) const
  {
    return pilot(model) || families.contains(model);
  }

  size_t Animator::rigs() const
  {
    return m_state->rigs.size();
  }

  // The authored clips stay within 2.1 by 2.4 metres on foot and 5 by 4.2 with the wings out.
  Box Animator::around(const std::string& model)
  {
    if (model == "avatar")
      return {{0, 1.1f, 0}, {2.3f, 2.1f, 2.3f}};
    return {{0, 1.2f, 0}, {5.8f, 4, 4}};
  }

  void Animator::pose(const Actor& actor, size_t slot, const Appearance& look, float seconds, Figure& out)
  {
    if (!actor.id && m_state->slots.size() <= slot)
      m_state->slots.resize(slot + 1);
    auto& [vehicle, body] = actor.id ? m_state->person(actor.id, seconds) : m_state->slots[slot];
    out.parts.clear();
    out.fading = false;
    State::Composer composer{*m_state, actor, seconds, out};
    if (pilot(actor.model))
      composer.draw_pilot(vehicle, body, look);
    else
      composer.draw_prop(vehicle);
    out.box = composer.box();
  }

  Vec3 Animator::tint(uint32_t dye, const Appearance& look) const
  {
    if (dye >= paletteCount)
      return {(dye >> 16 & 255) / 255.f, (dye >> 8 & 255) / 255.f, (dye & 255) / 255.f};
    const std::array<int, paletteCount> chosen{look.eyes, look.skin, look.hair1, look.hair2, look.cloth1, look.cloth2};
    const int value = std::clamp(chosen[dye], 0, 255);
    return dye == 1 && look.species ? species_skin(look.species, value) : m_state->palettes[dye][value];
  }

  std::array<Vec3, 3> Animator::dyes(const SkinMaterial& material, const Appearance& look) const
  {
    const auto& d = material.dyes;
    return {tint(d[0], look), tint(d[1], look), tint(d[2], look)};
  }

  void Animator::skin(const Part& part, std::span<const Transform> pose, Vertex* out)
  {
    if (part.material->facing)
      for (const SkinVertex& v : part.piece->vertices)
        *out++ = facing_vertex(v, pose);
    else
      for (const SkinVertex& v : part.piece->vertices)
        *out++ = weighted_vertex(v, pose);
  }
}
