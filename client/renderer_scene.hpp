#pragma once
#include "runtime.hpp"
#include "animation.hpp"
#include "debug_menu.hpp"
#include "canvas.hpp"
#include "lighting.hpp"
#include "scenery.hpp"
#ifdef __APPLE__
#include "mac_texture.hpp"
#else
#include <d3d11.h>
#include <wrl/client.h>
#endif

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <memory>
#include <optional>
#include <span>
#include <stdexcept>
#include <unordered_map>
#include <utility>

namespace sky
{
  namespace
  {
    Vec3 plus(Vec3 a, Vec3 b)
    {
      return {a.x + b.x, a.y + b.y, a.z + b.z};
    }

    Vec3 minus(Vec3 a, Vec3 b)
    {
      return {a.x - b.x, a.y - b.y, a.z - b.z};
    }

    Vec3 scale(Vec3 a, float n)
    {
      return {a.x * n, a.y * n, a.z * n};
    }

    float dot3(Vec3 a, Vec3 b)
    {
      return a.x * b.x + a.y * b.y + a.z * b.z;
    }

    Vec3 cross3(Vec3 a, Vec3 b)
    {
      return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
    }

    Vec3 unit(Vec3 a, Vec3 fallback)
    {
      const float d = dot3(a, a);
      return d > 1e-12f ? scale(a, 1.0f / std::sqrt(d)) : fallback;
    }

    struct Float4
    {
      float x, y, z, w;
    };

    struct Matrix
    {
      float m[4][4];
    };

    Matrix projection(Vec3 eye, Vec3 right, Vec3 up, Vec3 forward, float sx, float sy, float nearZ, float farZ, bool perspective)
    {
      const float sz = (perspective ? farZ : 1.f) / (farZ - nearZ);
      const Vec3 x = scale(right, sx), y = scale(up, sy), z = scale(forward, sz), w = perspective ? forward : Vec3{};
      return {{{x.x, y.x, z.x, w.x},
               {x.y, y.y, z.y, w.y},
               {x.z, y.z, z.z, w.z},
               {-dot3(x, eye), -dot3(y, eye), -dot3(z, eye) - nearZ * sz, perspective ? -dot3(w, eye) : 1.f}}};
    }

    Float4 four(Vec3 p, float w = 0)
    {
      return {p.x, p.y, p.z, w};
    }

    Transform transform_of(const Actor& a)
    {
      // Row-vector Y-up: positive heading turns right; positive pitch raises +Z.
      const float sy = std::sin(a.yaw), cy = std::cos(a.yaw), sp = std::sin(a.pitch), cp = std::cos(a.pitch);
      const float sr = a.scale * std::sin(a.roll), cr = a.scale * std::cos(a.roll);
      const Vec3 side{cy, 0, -sy}, up{-sy * sp, cp, -cy * sp}, forward{sy * cp, sp, cy * cp};
      return {minus(scale(side, cr), scale(up, sr)), plus(scale(side, sr), scale(up, cr)), scale(forward, a.scale), a.position};
    }

    Box bounds(const std::vector<Vertex>& v)
    {
      Vec3 lo = v.front().position, hi = lo;
      for (const auto& vert : v)
      {
        const Vec3 p = vert.position;
        lo = {std::min(lo.x, p.x), std::min(lo.y, p.y), std::min(lo.z, p.z)};
        hi = {std::max(hi.x, p.x), std::max(hi.y, p.y), std::max(hi.z, p.z)};
      }
      return {scale(plus(lo, hi), 0.5f), scale(minus(hi, lo), 0.5f)};
    }

    Box place_box(Box b, const Transform& t)
    {
      auto mag = [](Vec3 v)
      {
        return Vec3{std::abs(v.x), std::abs(v.y), std::abs(v.z)};
      };
      return {
        plus(rotate(b.center, t), t.position),
        plus(plus(scale(mag(t.x), b.extent.x), scale(mag(t.y), b.extent.y)), scale(mag(t.z), b.extent.z))
      };
    }

    struct Frustum
    {
      std::array<std::array<float, 4>, 6> planes;

      explicit Frustum(const Matrix& matrix)
      {
        for (size_t i = 0; i < 4; ++i)
        {
          const auto& row = matrix.m[i];
          planes[0][i] = row[3] + row[0];
          planes[1][i] = row[3] - row[0];
          planes[2][i] = row[3] + row[1];
          planes[3][i] = row[3] - row[1];
          planes[4][i] = row[2];
          planes[5][i] = row[3] - row[2];
        }
      }

      bool sees(Box b) const
      {
        for (const auto& [x, y, z, w] : planes)
        {
          const float d = x * b.center.x + y * b.center.y + z * b.center.z + w;
          const float r = std::abs(x) * b.extent.x + std::abs(y) * b.extent.y + std::abs(z) * b.extent.z;
          if (d < -r)
            return false;
        }
        return true;
      }
    };

    // Farther off, a person is a few pixels.
    constexpr float walker_range = 250, rider_range = 1200;

    // Someone standing on the ground can shade it only a few metres away.
    Box with_shadow(Box b, Vec3 sun)
    {
      const Vec3 half = scale(sun, -6);
      return {plus(b.center, half), plus(b.extent, {std::abs(half.x), std::abs(half.y), std::abs(half.z)})};
    }

    const Appearance& worn(const Frame& f, const Actor& a)
    {
      return a.look ? *a.look : f.appearance;
    }

    struct Columns
    {
      Float4 x, y, z;
      LightRef light;
    };

    Columns columns(const Transform& t, const LightRef& light)
    {
      return {{t.x.x, t.y.x, t.z.x, t.position.x}, {t.x.y, t.y.y, t.z.y, t.position.y}, {t.x.z, t.y.z, t.z.z, t.position.z}, light};
    }

    struct FrameCB
    {
      Matrix vp, light;
      Float4 eye, right, up, forward, sun;
    };

    struct DrawCB
    {
      Float4 paint, surface, dyes[3];
    };

    static_assert(sizeof(Vertex) == 32 && sizeof(Columns) == 64 && sizeof(FrameCB) == 208 && sizeof(DrawCB) == 80);

    struct Placement
    {
      Transform pose;
      Box box;
      LightRef light;
    };

#ifdef __APPLE__
    using Texture = MetalTexture;
    using Buffer = id<MTLBuffer>;
    using MaterialBuffer = DrawCB;

    struct VertexBuffer
    {
      Buffer data;
      size_t frameBytes;

      explicit operator bool() const
      {
        return data != nil;
      }
    };
#else
    using Microsoft::WRL::ComPtr;
    using Buffer = ComPtr<ID3D11Buffer>;
    using VertexBuffer = Buffer;
    using MaterialBuffer = Buffer;

    struct Texture
    {
      ComPtr<ID3D11ShaderResourceView> srv;
      bool useAlpha = false;
    };
#endif

    struct GeometryBatch
    {
      VertexBuffer vb{};
      Buffer ib{};
      MaterialBuffer cb{};
      std::shared_ptr<Texture> texture, mask;
      std::vector<Placement> placements;
      uint32_t indexCount = 0;
      bool blend = false, additive = false;
      Box box{};
    };

    using Packet = std::vector<GeometryBatch>;

    // One posed copy of an actor piece. Copies are pooled per piece and reused every frame.
    struct Skin
    {
      GeometryBatch batch;
      const SkinMaterial* material = nullptr;
      DrawCB constants{};
    };

    struct Cloth
    {
      std::shared_ptr<Texture> color, mask;
    };

    struct SkinPool
    {
      Buffer indices{};
      std::vector<std::unique_ptr<Skin>> copies;
      size_t used = 0;
    };

    struct Shown
    {
      const Actor* actor = nullptr;
      Animator::Figure figure;
      std::vector<const Skin*> skins;
    };

    struct Draw
    {
      const GeometryBatch* mesh;
      uint32_t start, count;
    };

    struct Pass
    {
      std::vector<Columns> transforms;
      std::vector<Draw> batches;

      void reset()
      {
        transforms.clear();
        batches.clear();
      }

      void add(const GeometryBatch& m, const Transform& t, const LightRef& light)
      {
        if (batches.empty() || batches.back().mesh != &m)
          batches.push_back({&m, static_cast<uint32_t>(transforms.size()), 0});
        ++batches.back().count;
        transforms.push_back(columns(t, light));
      }
    };

    struct SortedItem
    {
      const GeometryBatch* mesh;
      Transform pose;
      LightRef light;
      float distanceSquared;
    };

    float linear_channel(float u)
    {
      return u <= 0.04045f ? u / 12.92f : std::pow((u + 0.055f) / 1.055f, 2.4f);
    }

    float linear_color(uint32_t channel)
    {
      return linear_channel(static_cast<float>(channel & 255u) / 255.f);
    }

    struct RenderScene
    {
      Path texturesRoot;
      int width = 0, height = 0;
      unsigned shadowSize = 1536;
#ifdef __APPLE__
      id<MTLDevice> device;
      size_t frameSlot = 0;
#else
      ComPtr<ID3D11Device> device;
      ComPtr<ID3D11DeviceContext> context;
#endif
      std::shared_ptr<Texture> white;
      std::unordered_map<std::string, std::weak_ptr<Texture>> textures;
      Packet world, moving; // moving holds one batch per scenery draw
      std::unique_ptr<Scenery> animated;
      std::vector<uint8_t> streamed; // scenery skins uploaded this frame
      std::unordered_map<std::string, Packet> models;
      std::unique_ptr<Animator> animator;
      std::unique_ptr<Lighting> lighting;
      Dust dust;
      std::unordered_map<const SkinPiece*, SkinPool> skins;
      std::vector<Shown> shown; // figures posed this frame; capacity is kept between frames
      size_t shownCount = 0;
      std::unordered_map<const SkinMaterial*, Cloth> cloths; // kept, or people coming and going would reload them
      Pass visible, casters, translucent;
      std::vector<SortedItem> sorted;
      std::vector<uint32_t> pixels;
      DebugMenu debug;
      Renderer::Overlay panels;
      std::optional<JetSockets> pilot_jets;

      explicit RenderScene(Path root) : texturesRoot(std::move(root))
      {
      }

      Texture read_texture(const std::string& key, bool weights);
      VertexBuffer vertex_buffer(size_t count, const Vertex* initial = nullptr);
      Buffer index_buffer(std::span<const uint32_t> indices);
      void material_buffer(MaterialBuffer& buffer, const DrawCB& cb, bool dynamic = false);
      template<class Fill>
      void stream(const VertexBuffer& buffer, Fill fill);
      // lights: per instance of src, empty for models that move.
      Packet upload(
        const Scene& src, std::span<const LightRef> lights = {}, const Scenery* without = nullptr, std::span<const Scenery::Draw> draws = {}
      );
      void set_scene(const Scene& src, const std::string& space);
      std::shared_ptr<Texture> texture(const std::string& key, bool weights = false);
      const Skin* skin(const Animator::Part& part, const Animator::Figure& figure, const Appearance& look, bool ghost);
      Shown& figure(const Frame& f, const Actor& a, size_t slot);
      FrameCB camera(const Frame& f) const;
      void gather(const Frame& f, const FrameCB& cb);
      FrameCB prepare(const Frame& f, int sceneWidth, int sceneHeight, bool software, unsigned samples);
      void paint(const Frame& f);
    };

    template<class DrawGate>
    void gates(const Frame& f, const Frustum& frustum, DrawGate draw)
    {
      for (size_t i = 0; i < f.gates.size(); ++i)
      {
        const float radius = i < f.gateRadii.size() ? f.gateRadii[i] : 35.f;
        const Vec3 at = f.gates[i];
        if (!frustum.sees({at, {radius + 2, radius + 2, radius + 2}}))
          continue;
        const bool active = f.target >= 0 && static_cast<size_t>(f.target) == i;
        const Vec3 prev = active ? f.player : f.gates[(i + f.gates.size() - 1) % f.gates.size()];
        const Vec3 d = minus(at, prev);
        const Vec3 side = unit({d.z, 0, -d.x}, {std::cos(f.heading), 0, -std::sin(f.heading)});
        const DrawCB cb{four(at, radius), four(side, active ? 1.f : 0.f), {}};
        draw(cb);
      }
    }
  } // namespace

  std::shared_ptr<Texture> RenderScene::texture(const std::string& key, bool weights)
  {
    if (key.empty())
      return white;
    auto& cached = textures[weights ? "mask:" + key : key];
    auto held = cached.lock();
    if (!held)
      cached = held = std::make_shared<Texture>(read_texture(key, weights));
    return held;
  }

  Packet
  RenderScene::upload(const Scene& src, std::span<const LightRef> lights, const Scenery* without, std::span<const Scenery::Draw> draws)
  {
    Packet packet(src.meshes.size());
    for (size_t n = 0; n < src.instances.size(); ++n)
    {
      const Instance& i = src.instances[n];
      if (i.mesh >= src.meshes.size())
        throw std::runtime_error("scene placement mesh index out of range");
      if ((src.meshes[i.mesh].color >> 24) && !(without && without->replaces(n)))
        packet[i.mesh].placements.push_back({i.world, {}, lights.empty() ? LightRef{} : lights[n]});
    }
    std::erase_if(textures, [](const auto& kv) { return kv.second.expired(); });
    for (size_t i = 0; i < packet.size(); ++i)
    {
      auto& m = packet[i];
      if (m.placements.empty())
        continue;
      const Mesh& mesh = src.meshes[i];
      if (mesh.indices.empty() || mesh.vertices.empty())
      {
        m.placements.clear();
        continue;
      }
      if (mesh.indices.size() % 3 ||
          std::any_of(mesh.indices.begin(), mesh.indices.end(), [&](uint32_t k) { return k >= mesh.vertices.size(); }))
        throw std::runtime_error("invalid scene triangle list");
      m.box = draws.empty() ? bounds(mesh.vertices) : draws[i].box;
      for (auto& p : m.placements)
        p.box = place_box(m.box, p.pose);
      if (draws.empty() || draws[i].kind != Scenery::Kind::Skin)
        m.vb = vertex_buffer(mesh.vertices.size(), mesh.vertices.data());
      m.ib = index_buffer(mesh.indices);
      m.indexCount = static_cast<uint32_t>(mesh.indices.size());
      m.texture = texture(mesh.texture);
      const uint32_t c = mesh.color;
      DrawCB cb{
        {linear_color(c >> 16), linear_color(c >> 8), linear_color(c), static_cast<float>(c >> 24) / 255.0f},
        {m.texture->useAlpha ? 1.f : 0.f, mesh.additive ? 1.f : 0.f, 0, !draws.empty() && draws[i].kind == Scenery::Kind::Facing ? 1.f : 0.f
        },
        {}
      };
      m.additive = mesh.additive;
      m.blend = m.additive || (c >> 24) != 255;
      material_buffer(m.cb, cb);
    }
    std::erase_if(packet, [](const GeometryBatch& b) { return b.placements.empty(); });
    return packet;
  }

  void RenderScene::set_scene(const Scene& src, const std::string& space)
  {
    world.clear();
    moving.clear();
    animated.reset(); // release the previous space before uploading the next on a 32-bit process
    dust = {};
    const auto lights = lighting->place(src);
    if (space.empty())
    {
      world = upload(src, lights);
      return;
    }
    auto live = std::make_unique<Scenery>(texturesRoot.parent_path() / (space + ".scenery"), src);
    world = upload(src, lights, live.get());
    const auto& draws = live->draws();
    if (!draws.empty())
    {
      std::vector<LightRef> own;
      own.reserve(live->sources().size());
      for (uint32_t n : live->sources())
        own.push_back(lights[n]);
      moving = upload(live->takeModels(), own, nullptr, draws);
    }
    if (moving.size() != draws.size())
      throw std::runtime_error("scenery draw without a mesh");
    std::vector<VertexBuffer> skin_buffers(live->skins()); // shared by every dye of a model
    for (size_t i = 0; i < draws.size(); ++i)
    {
      if (draws[i].kind != Scenery::Kind::Skin)
        continue;
      auto& vb = skin_buffers[draws[i].index];
      if (!vb)
        vb = vertex_buffer(live->vertices(draws[i].index));
      moving[i].vb = vb;
    }
    animated = std::move(live);
  }

  FrameCB RenderScene::camera(const Frame& f) const
  {
    const Vec3 y{0, 1, 0}, heading{std::sin(f.heading), 0, std::cos(f.heading)};
    const Vec3 forward = unit(minus(f.focus, f.camera), heading);
    const Vec3 right = unit(cross3(y, forward), {heading.z, 0, -heading.x});
    const Vec3 up = cross3(forward, right);
    const float aspect = static_cast<float>(width) / static_cast<float>(height);
    // Riding uses the original 0.8 radian view.
    const float base = f.portrait ? .145f : f.vehicle == "bike" || f.vehicle == "plane" ? .42279322f : .55f;
    const float half_tan = std::min(1.0f, base * std::max(1.f, 1.2f / aspect));
    FrameCB cb{};
    cb.vp = projection(f.camera, right, up, forward, 1.f / (half_tan * aspect), 1.f / half_tan, 0.12f, 4800.f, true);
    cb.eye = four(f.camera, f.seconds);
    cb.right = four(scale(right, half_tan * aspect));
    cb.up = four(scale(up, half_tan));
    cb.forward = four(forward);
    const Vec3 sun = lighting->sun(), light_dir = scale(sun, -1);
    const Vec3 light_right = unit(cross3(y, light_dir), {1, 0, 0}), light_up = cross3(light_dir, light_right);
    // Fixed footprint, quantized in light space: stationary edges don't crawl as the chase camera eases.
    constexpr float span = 174.0f, depth_extent = 800.f;
    const float texel = span / static_cast<float>(shadowSize);
    Vec3 center = plus(f.focus, scale(Vec3{forward.x, 0, forward.z}, 17));
    const auto snap = [&](Vec3 ax)
    {
      float p = dot3(center, ax);
      center = plus(center, scale(ax, std::round(p / texel) * texel - p));
    };
    snap(light_right);
    snap(light_up);
    cb.light = projection(
      plus(center, scale(sun, depth_extent)), light_right, light_up, light_dir, 2 / span, 2 / span, 0.10f, depth_extent * 2, false
    );
    cb.sun = four(sun, 1.f / static_cast<float>(shadowSize));
    return cb;
  }

  namespace
  {
    // Whether someone on foot covers any of the pilot, from the ground to the top of the head.
    bool stands_before_pilot(const Frame& f, const Actor& actor)
    {
      constexpr float pilot_tall = 2.1f, overlap = .3f;
      const bool wallop = actor.model != "avatar";
      const float tall = (wallop ? 3.07f : 2.1f) * actor.scale;
      const float width = (wallop ? .8f : .4f) * actor.scale + (f.vehicle == "avatar" ? .35f : 1);
      const Vec3 ray = minus(f.camera, f.focus), offset = minus(actor.position, f.focus);
      const float length = std::hypot(ray.x, ray.z);
      const float along = length > 0 ? (offset.x * ray.x + offset.z * ray.z) / length : 0;
      if (along < overlap)
        return false;
      const float part = std::min(along / length, 1.f);
      const float side = std::hypot(offset.x - ray.x * part, offset.z - ray.z * part);
      const float feet = std::lerp(f.player.y, f.camera.y, part), head = std::lerp(f.player.y + pilot_tall, f.camera.y, part);
      return side < width && actor.position.y + tall > feet && actor.position.y < head;
    }

    bool holds_camera(const Frame& f, const Actor& rider)
    {
      const Vec3 d = minus(f.camera, rider.position);
      return d.y > -1 && d.y < 3.2f && d.x * d.x + d.z * d.z < 2.7f * 2.7f;
    }
  }

  // The spawn vendor shares the player's position. As the player walks away,
  // keep the vendor out of the chase view until the camera has passed it.
  bool blocks_pilot(const Frame& f, const Actor& actor)
  {
    if (actor.id || actor.look)
    {
      const bool rides = actor.model == "bike" || actor.model == "plane";
      return !f.freeCamera && (rides ? holds_camera(f, actor) : stands_before_pilot(f, actor));
    }
    const auto ray = minus(f.camera, f.focus);
    const auto offset = minus(actor.position, f.focus);
    const float length2 = ray.x * ray.x + ray.z * ray.z;
    const float along = length2 > 0 ? std::clamp((offset.x * ray.x + offset.z * ray.z) / length2, 0.f, 1.f) : 0.f;
    const auto gap = minus(offset, scale(ray, along));
    const float radius = 1.15f * actor.scale;
    return gap.y <= 0 && gap.y >= -3.07f * actor.scale && gap.x * gap.x + gap.z * gap.z < radius * radius;
  }

  const Skin* RenderScene::skin(const Animator::Part& part, const Animator::Figure& figure, const Appearance& look, bool ghost)
  {
    const SkinPiece& piece = *part.piece;
    const SkinMaterial& material = *part.material;
    auto& pool = skins[&piece];
    if (!pool.indices)
      pool.indices = index_buffer(piece.indices);
    if (pool.used == pool.copies.size())
    {
      auto fresh = std::make_unique<Skin>();
      auto& b = fresh->batch;
      b.vb = vertex_buffer(piece.vertices.size());
      b.ib = pool.indices;
      b.indexCount = static_cast<uint32_t>(piece.indices.size());
      pool.copies.push_back(std::move(fresh));
    }
    Skin& s = *pool.copies[pool.used++];
    auto& b = s.batch;
    const bool first = !s.material;
    if (s.material != &material)
    {
      const auto [cloth, fresh] = cloths.try_emplace(&material);
      if (fresh)
        cloth->second = {texture(material.texture), material.mask.empty() ? nullptr : texture(material.mask, true)};
      b.texture = cloth->second.color;
      b.mask = cloth->second.mask;
      s.material = &material;
    }
    const uint32_t c = material.color;
    // A recorded rival is a pale cyan hologram, so it can never be taken for the pilot.
    DrawCB cb{
      {linear_color(c >> 16), linear_color(c >> 8), linear_color(c), static_cast<float>(c >> 24) / 255.f},
      {b.texture->useAlpha && !b.mask ? 1.f : 0.f, material.additive ? 1.f : 0.f, b.mask ? 1.f : 0.f, material.facing ? 1.f : 0.f},
      {}
    };
    if (material.pigment >= 0)
    {
      const auto dye = animator->tint(material.pigment, look);
      cb.paint.x *= linear_channel(dye.x);
      cb.paint.y *= linear_channel(dye.y);
      cb.paint.z *= linear_channel(dye.z);
      if (material.neutral != 0xffffffff)
      {
        cb.paint.x /= linear_color(material.neutral >> 16);
        cb.paint.y /= linear_color(material.neutral >> 8);
        cb.paint.z /= linear_color(material.neutral);
      }
    }
    if (ghost)
    {
      cb.paint.x *= 0.32f;
      cb.paint.y *= 1.25f;
      cb.paint.z *= 1.45f;
      cb.paint.w *= 0.46f;
    }
    if (b.mask)
    {
      const auto tints = animator->dyes(material, look);
      for (size_t i = 0; i < 3; ++i)
        cb.dyes[i] = four(tints[i]);
    }
    b.additive = material.additive;
    b.blend = b.additive || cb.paint.w < 1;
    if (first || std::memcmp(&cb, &s.constants, sizeof(cb)))
    {
      s.constants = cb;
      material_buffer(b.cb, cb, true);
    }
    stream(b.vb, [&](Vertex* out) { Animator::skin(part, figure.poses[part.pose], out); });
    return &s;
  }

  // Idle scenery in one clip frame is identical, so all of its actors share one posed copy.
  // A person never shares: each keeps a crossfade of their own.
  Shown& RenderScene::figure(const Frame& f, const Actor& a, size_t slot)
  {
    const bool scenery = !a.pilot && !a.ghost && !a.id;
    if (scenery)
      for (size_t i = 0; i < shownCount; ++i)
      {
        const Actor& other = *shown[i].actor;
        if (!shown[i].figure.fading && !other.pilot && !other.ghost && !other.id && other.model == a.model && other.clip == a.clip &&
            other.phase == a.phase && other.look == a.look)
          return shown[i];
      }
    if (shownCount == shown.size())
      shown.emplace_back();
    Shown& s = shown[shownCount++];
    s.actor = &a;
    s.skins.clear();
    animator->pose(a, slot, worn(f, a), f.seconds, s.figure);
    return s;
  }

  void RenderScene::gather(const Frame& f, const FrameCB& cb)
  {
    visible.reset();
    casters.reset();
    translucent.reset();
    sorted.clear();
    const Frustum eye(cb.vp), sun(cb.light);
    auto queue = [&](const GeometryBatch& m, const Transform& t, Box b, const LightRef& light, bool shades = true)
    {
      if (!m.blend && shades && sun.sees(b))
        casters.add(m, t, light);
      if (!eye.sees(b))
        return;
      if (m.blend)
      {
        Vec3 d = minus(b.center, f.camera);
        sorted.push_back({&m, t, light, dot3(d, d)});
      }
      else
        visible.add(m, t, light);
    };
    for (const auto& m : world)
      for (const auto& p : m.placements)
        queue(m, p.pose, p.box, p.light);
    if (animated)
    {
      animated->update(f.seconds);
      streamed.assign(animated->skins(), 0);
      for (size_t i = 0; i < moving.size(); ++i)
      {
        const auto& m = moving[i];
        const auto& d = animated->draws()[i];
        for (const auto& p : m.placements)
        {
          if (!eye.sees(p.box) && (m.blend || !sun.sees(p.box)))
            continue;
          if (d.kind == Scenery::Kind::Skin && !streamed[d.index])
          {
            streamed[d.index] = 1;
            stream(m.vb, [&](Vertex* out) { animated->skin(d.index, out); });
          }
          queue(m, compose(animated->pose(d), p.pose), p.box, p.light);
        }
      }
    }
    for (auto& [piece, pool] : skins)
      pool.used = 0;
    shownCount = 0;
    pilot_jets.reset();
    size_t slot = 1;
    for (const Actor& a : f.actors)
    {
      slot += !a.id; // people come and go without moving the scenery's crossfades
      if (a.model.empty() || a.scale == 0 || (a.pilot && f.insidePilot()))
        continue;
      if ((a.look || a.model.starts_with("vendor")) && !a.pilot && !a.ghost && blocks_pilot(f, a))
        continue;
      const Transform parent = transform_of(a);
      const bool person = a.look && !a.pilot && !a.ghost;
      bool shades = true;
      if (person)
      {
        const Box box = place_box(Animator::around(a.model), parent);
        const bool walks = a.model == "avatar";
        const Vec3 away = minus(box.center, f.camera);
        const float range = walks ? walker_range : rider_range;
        if (dot3(away, away) > range * range)
          continue;
        shades = sun.sees(box) && (!walks || eye.sees(with_shadow(box, lighting->sun())));
        if (!shades && !eye.sees(box))
          continue;
      }
      const LightRef light = lighting->actor(a.model, a.position);
      if (animator && animator->plays(a.model))
      {
        // Rows come and go with pickups; the pilot and the rival keep their own crossfade.
        Shown& s = figure(f, a, a.pilot ? 0 : a.ghost ? 1 : slot);
        if (a.pilot && !a.ghost && (a.model == "bike" || a.model == "plane"))
        {
          auto& jets = pilot_jets.emplace();
          for (size_t i = 0; i < jets.thrust.size(); ++i)
          {
            jets.thrust[i] = plus(rotate(s.figure.jets.thrust[i], parent), parent.position);
            jets.pipe[i] = plus(rotate(s.figure.jets.pipe[i], parent), parent.position);
          }
        }
        const Box box = place_box(s.figure.box, parent);
        if (!eye.sees(box) && !sun.sees(box))
          continue;
        if (s.skins.empty())
          for (const auto& part : s.figure.parts)
            s.skins.push_back(skin(part, s.figure, worn(f, a), a.ghost && !a.pilot));
        for (const Skin* piece : s.skins)
          queue(piece->batch, parent, box, light, shades);
        continue;
      }
      auto found = models.find(a.model);
      if (found == models.end())
        throw std::runtime_error("actor model not staged: " + a.model);
      for (const auto& m : found->second)
        for (const auto& p : m.placements)
        {
          const Transform pose = compose(p.pose, parent);
          queue(m, pose, place_box(m.box, pose), light);
        }
    }
    std::sort(sorted.begin(), sorted.end(), [](const SortedItem& a, const SortedItem& b) { return a.distanceSquared > b.distanceSquared; });
    for (const auto& i : sorted)
      translucent.add(*i.mesh, i.pose, i.light);
  }

  FrameCB RenderScene::prepare(const Frame& f, int sceneWidth, int sceneHeight, bool software, unsigned samples)
  {
    const FrameCB cb = camera(f);
    gather(f, cb);
    if (debug.visible())
    {
      debug.build(
        f, {width, height, sceneWidth, sceneHeight, software, samples, shadowSize, world.size() + moving.size(),
            models.size() + (animator ? animator->rigs() : 0), visible.transforms.size() + translucent.transforms.size(),
            visible.batches.size() + translucent.batches.size(), casters.batches.size()}
      );
    }
    dust.update(f.seconds, f.sand);
    dust.update(f.seconds, f.actors);
    return cb;
  }

  void RenderScene::paint(const Frame& f)
  {
    drawHud(f, width, height, pixels);
    const size_t w = static_cast<size_t>(width), h = static_cast<size_t>(height);
    if (pixels.size() != w * h)
      throw std::runtime_error("HUD returned wrong BGRA dimensions");
    if (panels)
    {
      ui::begin_paint(pixels.data(), width, height);
      panels(f, pilot_jets ? &*pilot_jets : nullptr);
      ui::end_paint();
    }
  }
} // namespace sky
