#include "lighting.hpp"

#ifdef __APPLE__
#include "mac_lighting.hpp"
#else
#include <d3dcompiler.h>
#pragma comment(lib, "d3dcompiler.lib")
#endif

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <unordered_map>

namespace sky
{
  namespace
  {
    // The shipped Cave is close to black: its baked light averages a tenth, with no ambient.
    // Lift interiors just enough to steer by. Set to {0,0,0} and 1 for the authored level.
    constexpr Vec3 interiorFill{.075f, .085f, .12f};
    constexpr float interiorGain = 1.8f;
    constexpr float doorFade = 3;      // metres over which daylight gives way to a room's lamps
    constexpr float cellSize = 32;     // outdoor lamp lookup for actors
    constexpr float actorReach = 4;    // half the widest actor
    constexpr float coronaRange = 120; // the placed coronas name no range of their own
    constexpr float sunFadeRate = 5;   // per second, as it passes behind something

#ifndef __APPLE__
    using Microsoft::WRL::ComPtr;

    constexpr char prelude[] = R"HLSL(
cbuffer Environment : register(b2) {
    float4 sunWay;     // xyz unit direction to the sun, w lamp pulse
    float4 sunColour;  // display space rgb, w 1/distance of full haze
    float4 skyShade;   // display space ambient, w share of daylight at the camera
    float4 domeShape;  // scattering amount, turbidity, power, sun height effect
    float4 interior;   // readability lift: fill rgb, w gain
    float4 domeEdge;   // x vertex height effect
};
Buffer<float4> lampData : register(t3);
Buffer<uint> lampList : register(t4);
Buffer<float4> bakedLight : register(t5);
Texture2D<float4> domeRamp : register(t6);
SamplerState clampSampler : register(s3);

float3 fromDisplay(float3 c) {
    c=saturate(c);
    return c<=0.04045?c/12.92:pow(abs(c+0.055)/1.055,2.4);
}
// Lamps and baked light of an object at a vertex, as the shipped lightonly shader sums them.
// rgb is display space, w the share of sunlight still to be added.
float4 objectLight(uint vertex,uint2 source,float2 level,float3 p,float3 n) {
    float3 sum=0;
    if(source.x)sum=bakedLight.Load(source.x-1+vertex).rgb;
    n*=rsqrt(max(dot(n,n),1e-20));
    uint first=source.y>>8,end=first+(source.y&255);
    [loop] for(uint i=first;i<end;++i) {
        uint k=lampList.Load(i)*3;
        float4 at=lampData.Load(k),colour=lampData.Load(k+1),way=lampData.Load(k+2);
        float3 to=at.xyz-p;
        float d=max(length(to),1e-4);
        to/=d;
        float reach=saturate((at.w-d)*colour.w),facing=dot(to,n);
        if(way.w>=-1) {
            reach*=saturate((dot(way.xyz,to)-way.w)/(1-way.w));
            facing=dot(way.xyz,n);
        }
        if(way.w<-2.5)reach*=sunWay.w;
        sum+=colour.rgb*(reach*saturate(facing));
    }
    sum=lerp(sum*interior.w+interior.rgb,sum,level.x);
    return float4(sum+level.y,level.x);
}
// Linear light on a surface; direct is N.L times the sun's visibility.
float3 surfaceLight(float4 light,float direct) {
    return fromDisplay(light.rgb+light.w*(skyShade.rgb+sunColour.rgb*direct));
}
// The sky gradient dome, in display space.
float3 domeColour(float3 ray) {
    float ahead=saturate(dot(ray,sunWay.xyz));
    float edge=(1-abs(ray.y))*(1-abs(sunWay.y))*domeEdge.x;
    float more=saturate(ahead*(edge+sunWay.y*ray.y*domeShape.w)+domeShape.y);
    float scatter=(pow(max(ahead,1e-4),domeShape.z)+more)*domeShape.x;
    float3 base=domeRamp.SampleLevel(clampSampler,float2(1-ray.y,0.25),0).rgb;
    return base+base*domeRamp.SampleLevel(clampSampler,float2(scatter,0.75),0).rgb;
}
// The share of a surface hidden by haze. Rooms seen from inside have none.
float hazeAt(float dist,float daylight) {return saturate(dist*sunColour.w)*max(daylight,skyShade.w);}
float3 haze(float3 rgb,float3 ray,float dist,float daylight) {
    float amount=hazeAt(dist,daylight);
    float2 level=ray.xz*rsqrt(max(dot(ray.xz,ray.xz),1e-8));
    float3 far=fromDisplay(domeColour(float3(level.x,0,level.y)));
    float3 mixed=lerp(sqrt(max(rgb,0)),sqrt(far),amount); // close to the display space blend it replaces
    return mixed*mixed;
}
)HLSL";

    constexpr char spriteSource[] = R"HLSL(
cbuffer FrameConstants : register(b0) { // the start of the renderer's
    row_major float4x4 viewProjection;
    row_major float4x4 lightProjection;
    float4 eyeTime;
    float4 rayRight;
    float4 rayUp;
};
Texture2D<float4> image : register(t0);
SamplerState clampSampler : register(s3);
struct Sprite {float4 at:AT;float4 colour:COLOUR;float4 shape:SHAPE;uint corner:SV_VertexID;};
struct Pixel {float4 clipPos:SV_Position;float2 uv:TEXCOORD0;float4 colour:TEXCOORD1;};
Pixel spriteVS(Sprite s) {
    Pixel o;
    float2 c=float2(s.corner&1,s.corner>>1)*2-1;
    o.uv=float2(s.shape.y+(c.x*0.5+0.5)*s.shape.z,0.5-c.y*0.5);
    o.colour=s.colour;
    float si,co;sincos(s.shape.x,si,co);
    c=float2(c.x*co-c.y*si,c.x*si+c.y*co)*s.at.w;
    if(s.shape.w<0.5) { // smoke: size in metres
        o.clipPos=mul(float4(s.at.xyz+normalize(rayRight.xyz)*c.x+normalize(rayUp.xyz)*c.y,1),viewProjection);
        return o;
    }
    c.x*=length(rayUp.xyz)/length(rayRight.xyz);
    if(s.shape.w<1.5) { // corona: size in half screens
        o.clipPos=mul(float4(s.at.xyz,1),viewProjection);
        o.clipPos.xy+=c*o.clipPos.w;
        return o;
    }
    // Lens reflection: at.xyz is a direction, shape.w-3 its place from the source to its mirror image.
    float4 away=mul(float4(s.at.xyz,0),viewProjection);
    o.clipPos=float4(away.xy/away.w*(s.shape.w-3)+c,1,1);
    return o;
}
float3 fromDisplay(float3 c) {
    c=saturate(c);
    return c<=0.04045?c/12.92:pow(abs(c+0.055)/1.055,2.4);
}
float4 smokePS(Pixel v):SV_Target {
    float4 t=image.Sample(clampSampler,v.uv);
    return float4(t.rgb*fromDisplay(v.colour.rgb),t.a*v.colour.a);
}
float4 flarePS(Pixel v):SV_Target { // MODULATE2X, SRCALPHA + ONE
    float3 t=sqrt(image.Sample(clampSampler,v.uv).rgb)*v.colour.rgb*(2*v.colour.a);
    return float4(t*t,0);
}
float4 probePS(Pixel v):SV_Target {return 0;}
)HLSL";

    void check(HRESULT hr, const char* what)
    {
      if (SUCCEEDED(hr))
        return;
      char code[16]{};
      std::snprintf(code, sizeof(code), "0x%08lx", static_cast<unsigned long>(hr));
      throw std::runtime_error(std::string(what) + ": " + code);
    }

#endif

    float dot(Vec3 a, Vec3 b)
    {
      return a.x * b.x + a.y * b.y + a.z * b.z;
    }

    Vec3 add(Vec3 a, Vec3 b)
    {
      return {a.x + b.x, a.y + b.y, a.z + b.z};
    }

    Vec3 sub(Vec3 a, Vec3 b)
    {
      return {a.x - b.x, a.y - b.y, a.z - b.z};
    }

    Vec3 mul(Vec3 a, float s)
    {
      return {a.x * s, a.y * s, a.z * s};
    }

    float mix(float a, float b, float t)
    {
      return a + (b - a) * t;
    }

    float clamp01(float v)
    {
      return std::clamp(v, 0.f, 1.f);
    }

    struct Rgba
    {
      float r = 0, g = 0, b = 0, a = 0;
    };

    struct Side
    {
      Vec3 normal;
      float distance;
      uint32_t outside;
    }; // inside: dot(normal,p)>=distance

    struct Room
    {
      std::vector<Side> sides;
      std::vector<uint32_t> doors;
      bool standing = false;
    };

    enum : uint32_t
    {
      Static = 1,
      Dynamic = 2,
      Pulse = 4,
      Spot = 8
    };

    struct Lamp
    {
      int32_t room;
      uint32_t flags;
      Vec3 position, colour;
      float inner, outer;
      Vec3 way;
      float cone;
    };

    enum : uint32_t
    {
      Unlit = 1,
      Ground = 2
    };

    struct Known
    {
      uint32_t hash, vertices, indices;
      float glow;
      uint32_t flags;
    };

    constexpr uint32_t unbaked = 0xffffffff;

    struct Placement
    {
      uint32_t mesh;
      int32_t room;
      uint32_t bake;
      Transform world;
    };

    struct Flare
    {
      uint32_t sun;
      Vec3 position;
      float depth, size;
      Rgba colour;
      float range;
      uint32_t texture;
    };

    struct Emitter
    {
      Transform world;
      Vec3 offset, speed;
      float slow, fast;
      Vec3 force;
      float rate, life, least, most, growth, limit, turnLow, turnHigh, frameRate;
      uint32_t frames, texture;
    };

    struct Tint
    {
      float time;
      Rgba colour;
    };

    static_assert(
      sizeof(Side) == 20 && sizeof(Lamp) == 56 && sizeof(Known) == 20 && sizeof(Placement) == 60 && sizeof(Flare) == 48 &&
      sizeof(Emitter) == 136 && sizeof(Tint) == 20 && sizeof(LightRef) == 16
    );

    // The sheet holds five frames at .3 a second, so a puff fades before it leaves the first.
    constexpr const char* dustTexture = "vfx/particles/sand_puffs01.dds";
    constexpr float dustFrame = 1.f / 5, dustGrowth = 1, dustLimit = 3;
    constexpr std::array<Tint, 3> dustTints{{{0, {1, 1, 1, .5214f}}, {.3952f, {1, 1, 1, .2824f}}, {Dust::life, {1, 1, 1, 0}}}};

    struct Smoke
    {
      Emitter shape;
      std::vector<Tint> tints;
    };

    struct Day
    {
      // Plain daylight, for a data directory without any staged map.
      Vec3 way{-.6118f, .7899f, .0417f}, colour{.6f, .55f, .45f}, ambient{.45f, .48f, .55f};
      float farPlane = 4000, scatter = 0, turbidity = 0, power = 1, sunHeight = 0, edge = 0;
    };

    static_assert(sizeof(Day) == 60);

    struct Map
    {
      Day day;
      std::vector<uint8_t> ramp; // 256x2 RGBA8: sky by height, then scattering
      float pulseScale = 0, pulseLength = 1;
      std::vector<std::array<float, 2>> pulse;
      std::vector<Room> rooms;
      std::vector<Lamp> lamps;
      std::vector<Known> meshes;
      std::vector<Placement> placements; // by mesh, then x
      std::vector<std::string> textures;
      std::vector<Flare> flares;
      std::vector<Smoke> smoke;
      std::vector<uint32_t> bake;
      std::unordered_multimap<uint32_t, uint32_t> hashes;
    };

    class Reader
    {
    public:
      explicit Reader(const Path& path) : m_name(path.string())
      {
        std::ifstream file(path, std::ios::binary | std::ios::ate);
        const auto size = file.tellg();
        if (!file || size < 8 || size > (16 << 20))
          fail();
        m_bytes.resize(static_cast<size_t>(size));
        file.seekg(0);
        if (!file.read(m_bytes.data(), size))
          fail();
        if (std::memcmp(take(8), "SKYLIT01", 8))
          fail();
      }

      [[noreturn]] void fail() const
      {
        throw std::runtime_error("Invalid light packet: " + m_name);
      }

      template <class T> T value()
      {
        static_assert(std::is_trivially_copyable_v<T>);
        T v;
        std::memcpy(&v, take(sizeof(T)), sizeof(T));
        return v;
      }

      template <class T> std::vector<T> list(size_t n)
      {
        if (n > (m_bytes.size() - m_at) / sizeof(T))
          fail();
        std::vector<T> v(n);
        if (n)
          std::memcpy(v.data(), take(n * sizeof(T)), n * sizeof(T));
        return v;
      }

      template <class T> std::vector<T> list()
      {
        return list<T>(value<uint32_t>());
      }

      uint32_t count(uint32_t most)
      {
        const auto n = value<uint32_t>();
        if (n > most)
          fail();
        return n;
      }

      void finish() const
      {
        if (m_at != m_bytes.size())
          fail();
      }

    private:
      const char* take(size_t n)
      {
        if (n > m_bytes.size() - m_at)
          fail();
        const char* p = m_bytes.data() + m_at;
        m_at += n;
        return p;
      }

      std::string m_name;
      std::vector<char> m_bytes;
      size_t m_at = 0;
    };

    Map load(const Path& path)
    {
      Reader file(path);
      Map m;
      m.day = file.value<Day>();
      if (!(m.day.farPlane > 0))
        file.fail();
      m.ramp = file.list<uint8_t>(256 * 2 * 4);
      m.pulseScale = file.value<float>();
      m.pulseLength = file.value<float>();
      m.pulse = file.list<std::array<float, 2>>();
      if (m.pulse.empty() || !(m.pulseLength > 0))
        file.fail();
      m.rooms.resize(file.count(65536));
      for (auto& room : m.rooms)
      {
        room.sides = file.list<Side>();
        room.doors = file.list<uint32_t>();
        if (room.sides.empty())
          file.fail();
        for (uint32_t d : room.doors)
          if (d >= m.rooms.size())
            file.fail();
      }
      const auto inside = [&](int32_t room)
      {
        return room >= -1 && room < static_cast<int32_t>(m.rooms.size());
      };
      m.lamps = file.list<Lamp>();
      for (const auto& l : m.lamps)
        if (!inside(l.room))
          file.fail();
      m.meshes = file.list<Known>();
      m.placements = file.list<Placement>();
      m.textures.resize(file.count(64));
      for (auto& name : m.textures)
      {
        const auto text = file.list<char>();
        name.assign(text.begin(), text.end());
      }
      m.flares = file.list<Flare>();
      for (const auto& f : m.flares)
        if (f.texture >= m.textures.size())
          file.fail();
      m.smoke.resize(file.count(4096));
      for (auto& s : m.smoke)
      {
        s.shape = file.value<Emitter>();
        s.tints = file.list<Tint>();
        const auto& e = s.shape;
        if (e.texture >= m.textures.size() || !e.frames || s.tints.empty() || !(e.rate > 0) || !(e.life > 0) || e.rate * e.life > 4096)
          file.fail();
      }
      m.bake = file.list<uint32_t>();
      file.finish();
      for (const auto& p : m.placements)
      {
        if (p.mesh >= m.meshes.size() || !inside(p.room))
          file.fail();
        if (p.bake && p.bake != unbaked && size_t(p.bake) - 1 + m.meshes[p.mesh].vertices > m.bake.size())
          file.fail();
      }
      for (uint32_t i = 0; i < m.meshes.size(); ++i)
        m.hashes.emplace(m.meshes[i].hash, i);
      return m;
    }

    uint32_t crc(uint32_t seed, const void* data, size_t size)
    { // zlib.crc32
      static const auto table = []
      {
        std::array<uint32_t, 256> t{};
        for (uint32_t i = 0; i < 256; ++i)
        {
          uint32_t c = i;
          for (int k = 0; k < 8; ++k)
            c = (c >> 1) ^ (c & 1 ? 0xedb88320u : 0);
          t[i] = c;
        }
        return t;
      }();
      uint32_t c = ~seed;
      const auto* p = static_cast<const uint8_t*>(data);
      for (size_t i = 0; i < size; ++i)
        c = table[(c ^ p[i]) & 255] ^ (c >> 8);
      return ~c;
    }

    uint32_t signature(const Mesh& mesh)
    {
      return crc(
        crc(0, mesh.texture.data(), mesh.texture.size()), mesh.vertices.data(), std::min<size_t>(mesh.vertices.size(), 64) * sizeof(Vertex)
      );
    }

    // The map kit recomposes placements, so allow for rounding.
    bool same(const Transform& a, const Transform& b)
    {
      const auto close = [](Vec3 p, Vec3 q, float e)
      {
        return std::abs(p.x - q.x) < e && std::abs(p.y - q.y) < e && std::abs(p.z - q.z) < e;
      };
      return close(a.position, b.position, .004f) && close(a.x, b.x, .0005f) && close(a.y, b.y, .0005f) && close(a.z, b.z, .0005f);
    }

    // How far inside a room, or negative.
    float depth(const Room& room, Vec3 p)
    {
      float least = 1e9f;
      for (const auto& s : room.sides)
        least = std::min(least, dot(s.normal, p) - s.distance);
      return least;
    }

    float daylight(const Room& room, Vec3 p)
    {
      float share = 0;
      for (const auto& s : room.sides)
        if (s.outside)
          share = std::max(share, 1 - (dot(s.normal, p) - s.distance) / doorFade);
      return clamp01(share);
    }

    float level(const Map& map, float seconds)
    {
      const auto& k = map.pulse;
      if (k.empty())
        return 1;
      const float t = static_cast<float>(std::fmod(double(seconds) * map.pulseScale, map.pulseLength));
      for (size_t i = 0; i < k.size(); ++i)
      {
        if (k[i][0] <= t)
          continue;
        if (!i)
          return k[0][1];
        return mix(k[i - 1][1], k[i][1], (t - k[i - 1][0]) / (k[i][0] - k[i - 1][0]));
      }
      const float gap = map.pulseLength - k.back()[0]; // the loop closes on the first frame
      return gap > 0 ? mix(k.back()[1], k[0][1], (t - k.back()[0]) / gap) : k.back()[1];
    }

    Rgba tint(std::span<const Tint> keys, float age)
    {
      if (age <= keys.front().time)
        return keys.front().colour;
      for (size_t i = 1; i < keys.size(); ++i)
      {
        if (age >= keys[i].time)
          continue;
        const Rgba a = keys[i - 1].colour, b = keys[i].colour;
        const float t = (age - keys[i - 1].time) / (keys[i].time - keys[i - 1].time);
        return {mix(a.r, b.r, t), mix(a.g, b.g, t), mix(a.b, b.b, t), mix(a.a, b.a, t)};
      }
      return keys.back().colour;
    }

    float self_light(const std::string& model)
    { // selfIllumination of each actor's own materials
      if (model.starts_with("crystal"))
        return model == "crystal" ? 1.f : .5f;
      if (model.starts_with("avatar") || model.starts_with("vendor"))
        return .7f;
      return .5f;
    }

    struct Constants
    {
      std::array<float, 4> way, colour, shade, shape, interior, edge;
    };

    struct Sprite
    {
      Vec3 at;
      float size;
      Rgba colour;
      float turn, left, width, mode;
    };

    static_assert(sizeof(Constants) == 96 && sizeof(Sprite) == 48);

    enum Layer
    {
      Haze,
      Corona,
      Lens
    };

    struct Item
    {
      float distance;
      Layer layer;
      uint32_t texture;
      Sprite sprite;
    };

    struct Random
    { // a particle keeps its values for life without being stored
      uint32_t state;

      float next()
      {
        state += 0x9e3779b9u;
        uint32_t z = state;
        z = (z ^ (z >> 16)) * 0x85ebca6bu;
        z = (z ^ (z >> 13)) * 0xc2b2ae35u;
        z ^= z >> 16;
        return static_cast<float>(z >> 8) / 16777216.f;
      }
    };

    int64_t cell(Vec3 p)
    {
      return (static_cast<int64_t>(std::floor(p.x / cellSize)) << 32) ^
             static_cast<uint32_t>(static_cast<int32_t>(std::floor(p.z / cellSize)));
    }
  }

  struct Lighting::State
  {
#ifdef __APPLE__
    MetalLighting gpu;
    std::vector<id<MTLTexture>> images;
    id<MTLCommandBuffer> asked;
    std::optional<bool> result;
#else
    ComPtr<ID3D11Device> device;
    std::vector<ComPtr<ID3D11ShaderResourceView>> images;
    bool asked = false;
    size_t capacity = 0;
#endif
    Textures textures;
    std::vector<Map> maps;
    Map* map = nullptr; // null: a scene of no shipped map
    Day day;
    std::vector<uint32_t> lists;                 // lamps of every list, back to back
    std::vector<uint32_t> roomLamps;             // packed list per room, for actors
    std::unordered_map<int64_t, uint32_t> cells; // the same, outdoors
    std::vector<Item> items;
    float visible = 0, probed = -1;

#ifndef __APPLE__
    ComPtr<ID3D11Buffer> constants, sprites;
    ComPtr<ID3D11ShaderResourceView> lampView, listView, bakeView, ramp;
    ComPtr<ID3D11SamplerState> sampler;
    ComPtr<ID3D11VertexShader> vs;
    ComPtr<ID3D11PixelShader> smokePS, flarePS, probePS;
    ComPtr<ID3D11InputLayout> layout;
    ComPtr<ID3D11BlendState> blend, additive, hidden;
    ComPtr<ID3D11DepthStencilState> tested, over;
    ComPtr<ID3D11Predicate> probe;

    void pipeline();
    ComPtr<ID3D11ShaderResourceView> buffer(const void* data, size_t bytes, DXGI_FORMAT format, UINT stride) const;
#endif
    const Room* room(Vec3 p, int32_t* index = nullptr) const;
    template <class Use> uint32_t list(Use use, std::map<std::vector<uint32_t>, uint32_t>& known);
    void emit(Vec3 eye, Vec3 forward, float seconds, const Dust& dust);
  };

#ifndef __APPLE__
  ComPtr<ID3D11ShaderResourceView> Lighting::State::buffer(const void* data, size_t bytes, DXGI_FORMAT format, UINT stride) const
  {
    static constexpr std::array<uint8_t, 16> zero{};
    if (!bytes)
    {
      data = zero.data();
      bytes = stride;
    }
    D3D11_BUFFER_DESC desc{};
    desc.ByteWidth = static_cast<UINT>(bytes);
    desc.Usage = D3D11_USAGE_IMMUTABLE;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    D3D11_SUBRESOURCE_DATA init{};
    init.pSysMem = data;
    ComPtr<ID3D11Buffer> store;
    check(device->CreateBuffer(&desc, &init, store.GetAddressOf()), "create light buffer");
    D3D11_SHADER_RESOURCE_VIEW_DESC view{};
    view.Format = format;
    view.ViewDimension = D3D11_SRV_DIMENSION_BUFFER;
    view.Buffer.NumElements = static_cast<UINT>(bytes / stride);
    ComPtr<ID3D11ShaderResourceView> out;
    check(device->CreateShaderResourceView(store.Get(), &view, out.GetAddressOf()), "create light buffer view");
    return out;
  }

  void Lighting::State::pipeline()
  {
    const auto compile = [](const char* entry, const char* profile)
    {
      ComPtr<ID3DBlob> code, errors;
      const HRESULT hr = D3DCompile(
        spriteSource, sizeof(spriteSource) - 1, "sky-lighting", nullptr, nullptr, entry, profile,
        D3DCOMPILE_ENABLE_STRICTNESS | D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, code.GetAddressOf(), errors.GetAddressOf()
      );
      if (FAILED(hr) && errors)
        throw std::runtime_error(std::string(entry) + ": " + static_cast<const char*>(errors->GetBufferPointer()));
      check(hr, entry);
      return code;
    };
    const auto code = compile("spriteVS", "vs_4_0");
    check(device->CreateVertexShader(code->GetBufferPointer(), code->GetBufferSize(), nullptr, vs.GetAddressOf()), "create sprite shader");
    const auto pixel = [&](const char* entry, ComPtr<ID3D11PixelShader>& out)
    {
      const auto blob = compile(entry, "ps_4_0");
      check(device->CreatePixelShader(blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, out.GetAddressOf()), entry);
    };
    pixel("smokePS", smokePS);
    pixel("flarePS", flarePS);
    pixel("probePS", probePS);
    constexpr auto per = D3D11_INPUT_PER_INSTANCE_DATA;
    const D3D11_INPUT_ELEMENT_DESC elements[] = {
      {"AT", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 0, per, 1},
      {"COLOUR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 16, per, 1},
      {"SHAPE", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 32, per, 1}
    };
    check(
      device->CreateInputLayout(elements, 3, code->GetBufferPointer(), code->GetBufferSize(), layout.GetAddressOf()), "create sprite layout"
    );
    D3D11_BUFFER_DESC cb{};
    cb.ByteWidth = sizeof(Constants);
    cb.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    check(device->CreateBuffer(&cb, nullptr, constants.GetAddressOf()), "create environment constants");
    D3D11_SAMPLER_DESC sd{};
    sd.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    sd.MaxLOD = D3D11_FLOAT32_MAX;
    sd.MaxAnisotropy = 1;
    sd.ComparisonFunc = D3D11_COMPARISON_NEVER;
    check(device->CreateSamplerState(&sd, sampler.GetAddressOf()), "create clamp sampler");
    D3D11_BLEND_DESC bd{};
    auto& rt = bd.RenderTarget[0];
    rt.BlendEnable = TRUE;
    rt.SrcBlend = D3D11_BLEND_SRC_ALPHA;
    rt.DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
    rt.BlendOp = rt.BlendOpAlpha = D3D11_BLEND_OP_ADD;
    rt.SrcBlendAlpha = D3D11_BLEND_ZERO;
    rt.DestBlendAlpha = D3D11_BLEND_ONE;
    rt.RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
    check(device->CreateBlendState(&bd, blend.GetAddressOf()), "create smoke blend state");
    rt.SrcBlend = rt.DestBlend = D3D11_BLEND_ONE;
    check(device->CreateBlendState(&bd, additive.GetAddressOf()), "create flare blend state");
    rt.RenderTargetWriteMask = 0;
    check(device->CreateBlendState(&bd, hidden.GetAddressOf()), "create probe blend state");
    D3D11_DEPTH_STENCIL_DESC zd{};
    zd.DepthEnable = TRUE;
    zd.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
    check(device->CreateDepthStencilState(&zd, tested.GetAddressOf()), "create sprite depth state");
    zd.DepthEnable = FALSE;
    check(device->CreateDepthStencilState(&zd, over.GetAddressOf()), "create lens depth state");
    D3D11_QUERY_DESC qd{};
    qd.Query = D3D11_QUERY_OCCLUSION_PREDICATE;
    check(device->CreatePredicate(&qd, probe.GetAddressOf()), "create sun probe");
  }
#endif

  const Room* Lighting::State::room(Vec3 p, int32_t* index) const
  {
    if (!map)
      return nullptr;
    const Room* found = nullptr;
    float best = 0;
    for (size_t i = 0; i < map->rooms.size(); ++i)
    {
      const auto& r = map->rooms[i];
      if (!r.standing)
        continue;
      const float d = depth(r, p);
      if (d > best)
      {
        best = d;
        found = &r;
        if (index)
          *index = static_cast<int32_t>(i);
      }
    }
    return found;
  }

  template <class Use> uint32_t Lighting::State::list(Use use, std::map<std::vector<uint32_t>, uint32_t>& known)
  {
    std::vector<uint32_t> chosen;
    for (uint32_t i = 0; i < map->lamps.size() && chosen.size() < 255; ++i)
      if (use(map->lamps[i]))
        chosen.push_back(i);
    if (chosen.empty())
      return 0;
    auto [at, fresh] = known.try_emplace(std::move(chosen));
    if (fresh)
    {
      if (lists.size() >> 24)
        throw std::runtime_error("Too many lamp lists");
      at->second = static_cast<uint32_t>(lists.size() << 8 | at->first.size());
      lists.insert(lists.end(), at->first.begin(), at->first.end());
    }
    return at->second;
  }

#ifdef __APPLE__
  Lighting::Lighting(id<MTLDevice> device, const Path& data, Textures textures) : m_state(std::make_unique<State>())
#else
  Lighting::Lighting(ID3D11Device* device, const Path& data, Textures textures) : m_state(std::make_unique<State>())
#endif
  {
    auto& s = *m_state;
    s.textures = std::move(textures);
    std::vector<Path> files;
    for (const auto& entry : std::filesystem::directory_iterator(data))
      if (entry.path().extension() == ".light")
        files.push_back(entry.path());
    std::sort(files.begin(), files.end());
    for (const auto& file : files)
      s.maps.push_back(load(file));
#ifdef __APPLE__
    s.gpu.pipeline(device);
#else
    s.device = device;
    s.pipeline();
#endif
    place({});
  }

  Lighting::~Lighting() = default;

  std::vector<LightRef> Lighting::place(const Scene& scene)
  {
    auto& s = *m_state;

    struct Match
    {
      const Known* mesh = nullptr;
      const Placement* placement = nullptr;
    };

    std::vector<uint32_t> hashes(scene.meshes.size());
    for (size_t i = 0; i < hashes.size(); ++i)
      if (scene.meshes[i].color >> 24)
        hashes[i] = signature(scene.meshes[i]);
    const auto recognise = [&](const Map& m, const Instance& i)
    {
      Match out;
      const Mesh& mesh = scene.meshes[i.mesh];
      auto [first, last] = m.hashes.equal_range(hashes[i.mesh]);
      for (; first != last && !out.placement; ++first)
      {
        const Known& k = m.meshes[first->second];
        if (k.vertices != mesh.vertices.size() || k.indices != mesh.indices.size())
          continue;
        out.mesh = &k;
        const float low = i.world.position.x - .004f;
        auto p = std::lower_bound(
          m.placements.begin(), m.placements.end(), first->second,
          [low](const Placement& a, uint32_t id) { return a.mesh != id ? a.mesh < id : a.world.position.x < low; }
        );
        for (; p != m.placements.end() && p->mesh == first->second && p->world.position.x <= low + .008f; ++p)
          if (same(p->world, i.world))
          {
            out.placement = &*p;
            break;
          }
      }
      return out;
    };
    std::vector<std::vector<Match>> found;
    size_t most = 0, best = 0;
    s.map = nullptr;
    for (auto& candidate : s.maps)
    {
      auto& row = found.emplace_back(scene.instances.size());
      size_t n = 0;
      for (size_t i = 0; i < row.size(); ++i)
      {
        if (!(scene.meshes[scene.instances[i].mesh].color >> 24))
          continue;
        row[i] = recognise(candidate, scene.instances[i]);
        n += row[i].placement != nullptr;
      }
      if (n > most)
      {
        most = n;
        best = found.size() - 1;
        s.map = &candidate;
      }
    }
    std::vector<Match> matches(scene.instances.size());
    if (s.map)
      matches = std::move(found[best]);
    // A piece of the other map still brings its own material along.
    for (const auto& row : found)
      for (size_t i = 0; i < row.size(); ++i)
        if (!matches[i].mesh)
          matches[i].mesh = row[i].mesh;
    const Map* look = s.map ? s.map : s.maps.empty() ? nullptr : &s.maps.front();
    s.day = look ? look->day : Day{};
    if (s.map)
    {
      for (auto& r : s.map->rooms)
        r.standing = false;
      for (const auto& m : matches)
        if (m.placement && m.placement->room >= 0)
          s.map->rooms[m.placement->room].standing = true;
    }

    s.lists.clear();
    s.roomLamps.clear();
    s.cells.clear();
    std::map<std::vector<uint32_t>, uint32_t> known;
    const auto lights = [&](const Lamp& l, int32_t room, uint32_t kind)
    {
      if (!(l.flags & kind))
        return false;
      if (l.room == room)
        return true;
      if (l.room < 0 || room < 0 || !s.map->rooms[l.room].standing)
        return false;
      const auto& doors = s.map->rooms[room].doors; // light passes one doorway, as in the baked data
      return std::find(doors.begin(), doors.end(), static_cast<uint32_t>(l.room)) != doors.end();
    };
    std::vector<Box> boxes(s.map ? scene.meshes.size() : 0);
    for (size_t i = 0; i < boxes.size(); ++i)
    {
      const auto& v = scene.meshes[i].vertices;
      if (v.empty())
        continue;
      Vec3 lo = v[0].position, hi = lo;
      for (const auto& p : v)
      {
        lo = {std::min(lo.x, p.position.x), std::min(lo.y, p.position.y), std::min(lo.z, p.position.z)};
        hi = {std::max(hi.x, p.position.x), std::max(hi.y, p.position.y), std::max(hi.z, p.position.z)};
      }
      boxes[i] = {mul(add(lo, hi), .5f), mul(sub(hi, lo), .5f)};
    }
    std::vector<LightRef> out(scene.instances.size());
    for (size_t i = 0; i < out.size(); ++i)
    {
      const auto& at = scene.instances[i];
      const auto& m = matches[i];
      auto& ref = out[i];
      if (m.mesh)
      {
        if (m.mesh->flags & Unlit)
        {
          ref = {0, 0, 0, 1};
          continue;
        }
        ref.glow = m.mesh->glow;
      }
      if (!s.map || (m.mesh && m.mesh->flags & Ground))
        continue; // the terrain shader has no lamps
      const Transform& t = at.world;
      const Box b = boxes[at.mesh];
      const Vec3 centre = add(rotate(b.center, t), t.position);
      const auto wide = [](Vec3 v)
      {
        return Vec3{std::abs(v.x), std::abs(v.y), std::abs(v.z)};
      };
      const Vec3 half = add(add(mul(wide(t.x), b.extent.x), mul(wide(t.y), b.extent.y)), mul(wide(t.z), b.extent.z));
      int32_t room = -1;
      uint32_t kind = Dynamic;
      if (m.placement)
      {
        room = m.placement->room;
        if (m.placement->bake == unbaked)
          kind = Static | Pulse;
        else if (m.placement->bake)
        {
          ref.bake = m.placement->bake;
          kind = Pulse;
        }
      }
      else
      {
        s.room(centre, &room);
        if (room >= 0)
          kind = Static | Pulse;
      }
      ref.sun = room < 0 ? 1.f : 0.f;
      ref.lamps = s.list(
        [&](const Lamp& l)
        {
          if (!lights(l, room, kind))
            return false;
          const Vec3 d = wide(sub(l.position, centre));
          const Vec3 gap{std::max(d.x - half.x, 0.f), std::max(d.y - half.y, 0.f), std::max(d.z - half.z, 0.f)};
          return dot(gap, gap) < l.outer * l.outer;
        },
        known
      );
    }

    std::vector<std::array<float, 4>> records;
    if (s.map)
    {
      for (size_t i = 0; i < s.map->rooms.size(); ++i)
      {
        const auto r = static_cast<int32_t>(i);
        s.roomLamps.push_back(s.list([&](const Lamp& l) { return lights(l, r, Dynamic); }, known));
      }
      for (const auto& l : s.map->lamps)
      {
        const float rate = l.outer > l.inner ? 1 / (l.outer - l.inner) : 1e6f;
        records.push_back({l.position.x, l.position.y, l.position.z, l.outer});
        records.push_back({l.colour.x, l.colour.y, l.colour.z, rate});
        records.push_back({l.way.x, l.way.y, l.way.z, l.flags & Spot ? l.cone : l.flags & Pulse ? -3.f : -2.f});
        if (l.room >= 0 || !(l.flags & Dynamic))
          continue;
        const float reach = l.outer + actorReach;
        for (float x = std::floor((l.position.x - reach) / cellSize); x <= std::floor((l.position.x + reach) / cellSize); ++x)
          for (float z = std::floor((l.position.z - reach) / cellSize); z <= std::floor((l.position.z + reach) / cellSize); ++z)
          {
            const Vec3 corner{x * cellSize, 0, z * cellSize};
            auto [entry, fresh] = s.cells.try_emplace(cell({corner.x + 1, 0, corner.z + 1}));
            if (fresh)
              entry->second = s.list(
                [&](const Lamp& o)
                {
                  if (!lights(o, -1, Dynamic))
                    return false;
                  const float dx = std::max({corner.x - o.position.x, o.position.x - corner.x - cellSize, 0.f});
                  const float dz = std::max({corner.z - o.position.z, o.position.z - corner.z - cellSize, 0.f});
                  return dx * dx + dz * dz < (o.outer + actorReach) * (o.outer + actorReach);
                },
                known
              );
          }
      }
    }
    std::vector<uint8_t> plain;
    if (!look)
    {
      plain.resize(256 * 2 * 4, 0);
      for (size_t i = 0; i < 256; ++i)
      {
        const auto v = static_cast<uint8_t>(i / 2);
        plain[i * 4] = 90 + v / 2;
        plain[i * 4 + 1] = 130 + v / 2;
        plain[i * 4 + 2] = 190;
        plain[i * 4 + 3] = 255;
      }
    }
    const uint8_t* gradient = look ? look->ramp.data() : plain.data();
#ifdef __APPLE__
    s.gpu.upload(records, s.lists, s.map ? std::span<const uint32_t>(s.map->bake) : std::span<const uint32_t>{}, gradient);
#else
    s.lampView = s.buffer(records.data(), records.size() * 16, DXGI_FORMAT_R32G32B32A32_FLOAT, 16);
    s.listView = s.buffer(s.lists.data(), s.lists.size() * 4, DXGI_FORMAT_R32_UINT, 4);
    s.bakeView = s.buffer(s.map ? s.map->bake.data() : nullptr, s.map ? s.map->bake.size() * 4 : 0, DXGI_FORMAT_R8G8B8A8_UNORM, 4);
    D3D11_TEXTURE2D_DESC td{};
    td.Width = 256;
    td.Height = 2;
    td.MipLevels = td.ArraySize = td.SampleDesc.Count = 1;
    td.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    td.Usage = D3D11_USAGE_IMMUTABLE;
    td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    const D3D11_SUBRESOURCE_DATA init{gradient, 256 * 4, 0};
    ComPtr<ID3D11Texture2D> tex;
    check(s.device->CreateTexture2D(&td, &init, tex.GetAddressOf()), "create sky gradient");
    check(s.device->CreateShaderResourceView(tex.Get(), nullptr, s.ramp.ReleaseAndGetAddressOf()), "create sky gradient view");
#endif

    // The sun's flare belongs to every map; coronas and smoke only to their own.
    s.images.clear();
    size_t sprite_count = 0;
    if (look)
    {
      for (const auto& name : look->textures)
        s.images.push_back(s.textures(name));
      s.images.push_back(s.textures(dustTexture));
      sprite_count = look->flares.size() + 1 + Dust::capacity;
      if (s.map)
        for (const auto& e : s.map->smoke)
          sprite_count += static_cast<size_t>(std::ceil(e.shape.rate * e.shape.life)) + 1;
    }
    s.items.clear();
    s.items.reserve(sprite_count);
    s.visible = 0;
    s.probed = -1;
#ifdef __APPLE__
    s.asked = nil;
    s.result.reset();
#else
    if (sprite_count > s.capacity)
    {
      D3D11_BUFFER_DESC desc{};
      desc.ByteWidth = static_cast<UINT>(sprite_count * sizeof(Sprite));
      desc.Usage = D3D11_USAGE_DYNAMIC;
      desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
      desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
      check(s.device->CreateBuffer(&desc, nullptr, s.sprites.ReleaseAndGetAddressOf()), "create sprite buffer");
      s.capacity = sprite_count;
    }
#endif
    return out;
  }

  LightRef Lighting::actor(const std::string& model, Vec3 position) const
  {
    const auto& s = *m_state;
    LightRef ref;
    ref.glow = self_light(model);
    if (!s.map)
      return ref;
    position.y += 1; // a position is where the feet stand, often on a room's floor plane
    int32_t index = -1;
    if (const Room* r = s.room(position, &index))
    {
      ref.sun = daylight(*r, position);
      ref.lamps = s.roomLamps[static_cast<size_t>(index)];
    }
    else if (const auto found = s.cells.find(cell(position)); found != s.cells.end())
      ref.lamps = found->second;
    return ref;
  }

  Vec3 Lighting::sun() const
  {
    return m_state->day.way;
  }

#ifdef __APPLE__
  id<MTLBuffer> Lighting::probe()
  {
    auto& s = *m_state;
    if (s.asked)
    {
      const auto status = s.asked.status;
      if (status < MTLCommandBufferStatusCompleted)
        return nil;
      s.result = status == MTLCommandBufferStatusCompleted && *static_cast<const uint64_t*>(s.gpu.probe.contents) != 0;
      s.asked = nil;
    }
    return s.images.empty() ? nil : s.gpu.probe;
  }

  void Lighting::bind(id<MTLRenderCommandEncoder> encoder, Vec3 eye, float seconds)
#else
  const char* Lighting::shader()
  {
    return prelude;
  }

  void Lighting::bind(ID3D11DeviceContext* context, Vec3 eye, float seconds)
#endif
  {
    auto& s = *m_state;
    const Day& d = s.day;
    const Room* r = s.room(eye);
    const Constants c{
      {d.way.x, d.way.y, d.way.z, s.map ? level(*s.map, seconds) : 1},    {d.colour.x, d.colour.y, d.colour.z, 1 / d.farPlane},
      {d.ambient.x, d.ambient.y, d.ambient.z, r ? daylight(*r, eye) : 1}, {d.scatter, d.turbidity, d.power, d.sunHeight},
      {interiorFill.x, interiorFill.y, interiorFill.z, interiorGain},     {d.edge, 0, 0, 0}
    };
#ifdef __APPLE__
    [encoder setVertexBytes:&c length:sizeof(c) atIndex:10];
    [encoder setFragmentBytes:&c length:sizeof(c) atIndex:10];
    [encoder setVertexBuffer:s.gpu.lamps offset:0 atIndex:11];
    [encoder setVertexBuffer:s.gpu.lists offset:0 atIndex:12];
    [encoder setVertexBuffer:s.gpu.bake offset:0 atIndex:13];
    [encoder setFragmentTexture:s.gpu.ramp atIndex:6];
#else
    context->UpdateSubresource(s.constants.Get(), 0, nullptr, &c, 0, 0);
    context->VSSetConstantBuffers(2, 1, s.constants.GetAddressOf());
    context->PSSetConstantBuffers(2, 1, s.constants.GetAddressOf());
    ID3D11ShaderResourceView* views[] = {s.lampView.Get(), s.listView.Get(), s.bakeView.Get()};
    context->VSSetShaderResources(3, 3, views);
    context->PSSetShaderResources(6, 1, s.ramp.GetAddressOf());
    context->PSSetSamplers(3, 1, s.sampler.GetAddressOf());
#endif
  }

  void Lighting::State::emit(Vec3 eye, Vec3 forward, float seconds, const Dust& dust)
  {
    items.clear();
    const Map* look = map ? map : maps.empty() ? nullptr : &maps.front();
    if (!look)
      return;
    const float reach = day.farPlane;
    if (map)
      for (size_t n = 0; n < map->smoke.size(); ++n)
      {
        const auto& e = map->smoke[n].shape;
        const Vec3 away = sub(e.world.position, eye);
        if (dot(away, away) > reach * reach)
          continue;
        const double born = std::floor(double(seconds) * e.rate);
        const int count = static_cast<int>(std::ceil(e.rate * e.life));
        for (int k = 0; k < count; ++k)
        {
          const double id = born - k; // sources have always been burning, so ids may be negative
          const float age = static_cast<float>(seconds - id / e.rate);
          if (age >= e.life)
            continue;
          Random random{static_cast<uint32_t>(static_cast<int64_t>(id)) * 2654435761u ^ static_cast<uint32_t>(n) * 40503u};
          const float up = random.next() * 2 - 1, turn = random.next() * 6.2831853f, flat = std::sqrt(1 - up * up);
          const Vec3 speed = add(e.speed, mul({flat * std::cos(turn), up, flat * std::sin(turn)}, mix(e.slow, e.fast, random.next())));
          const Vec3 at =
            add(add(add(rotate(e.offset, e.world), e.world.position), mul(rotate(speed, e.world), age)), mul(e.force, .5f * age * age));
          const float distance = dot(sub(at, eye), forward);
          const float size = std::min(e.limit, mix(e.least, e.most, random.next()) + e.growth * age);
          Rgba colour = tint(map->smoke[n].tints, age);
          colour.a *= 1 - clamp01(distance / reach);
          const float width = 1.f / static_cast<float>(e.frames);
          const auto frame = static_cast<uint32_t>(age * e.frameRate) % e.frames;
          if (distance < -size || colour.a <= 0)
            continue;
          items.push_back(
            {distance,
             Haze,
             e.texture,
             {at, size, colour, mix(e.turnLow, e.turnHigh, random.next()), width * static_cast<float>(frame), width, 0}}
          );
        }
      }
    for (const auto& puff : dust.puffs())
    {
      const float age = seconds - puff.born;
      if (age >= Dust::life)
        continue;
      const float distance = dot(sub(puff.position, eye), forward), size = std::min(dustLimit, puff.size + dustGrowth * age);
      if (distance < -size)
        continue;
      const auto texture = static_cast<uint32_t>(images.size() - 1);
      items.push_back({distance, Haze, texture, {puff.position, size, tint(dustTints, age), puff.turn, 0, dustFrame, 0}});
    }
    for (const auto& f : look->flares)
    {
      if (f.sun)
      {
        if (visible <= 0 || dot(day.way, forward) <= .05f)
          continue;
        Rgba colour = f.colour;
        colour.a *= visible;
        items.push_back({0, Lens, f.texture, {day.way, f.size, colour, 0, 0, 1, 3 + f.depth}});
      }
      else if (map)
      {
        const Vec3 away = sub(f.position, eye);
        const float range = f.range > 0 ? f.range : coronaRange, fade = 1 - std::sqrt(dot(away, away)) / range;
        if (fade <= 0 || dot(away, forward) <= .1f)
          continue;
        Rgba colour = f.colour;
        colour.a *= fade;
        items.push_back({0, Corona, f.texture, {f.position, f.size, colour, 0, 0, 1, 1}});
      }
    }
    std::sort(
      items.begin(), items.end(),
      [](const Item& a, const Item& b)
      {
        if (a.layer != b.layer)
          return a.layer < b.layer;
        return a.layer == Haze ? a.distance > b.distance : a.texture < b.texture;
      }
    );
  }

#ifdef __APPLE__
  void Lighting::effects(
    id<MTLRenderCommandEncoder> encoder, id<MTLCommandBuffer> commands, Vec3 eye, Vec3 forward, float seconds, const Dust& dust
  )
#else
  void Lighting::effects(ID3D11DeviceContext* context, Vec3 eye, Vec3 forward, float seconds, const Dust& dust)
#endif
  {
    auto& s = *m_state;
    if (s.images.empty())
      return;
    // Read last frame's probe without waiting for it.
#ifdef __APPLE__
    if (s.result)
    {
      const bool seen = *s.result;
      s.result.reset();
#else
    BOOL seen = FALSE;
    if (s.asked && context->GetData(s.probe.Get(), &seen, sizeof(seen), D3D11_ASYNC_GETDATA_DONOTFLUSH) == S_OK)
    {
      s.asked = false;
#endif
      const float step = s.probed < 0 ? 1.f : clamp01((seconds - s.probed) * sunFadeRate);
      s.visible = clamp01(s.visible + (seen ? step : -step));
      s.probed = seconds;
    }
    s.emit(eye, forward, seconds, dust);
    const bool ahead = dot(s.day.way, forward) > .05f;
    if (!ahead)
      s.visible = 0;
    const bool ask = ahead && !s.asked;
    if (s.items.empty() && !ask)
      return;

#ifdef __APPLE__
    static_assert(sizeof(Item) == 60 && offsetof(Item, sprite) == 12);
    const auto draw = [&](const Item* items, size_t count)
    {
      while (count)
      {
        const size_t batch = std::min(count, 4096 / sizeof(Item));
        [encoder setVertexBytes:items length:batch * sizeof(Item) atIndex:14];
        [encoder drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4 instanceCount:batch];
        items += batch;
        count -= batch;
      }
    };
    [encoder setCullMode:MTLCullModeNone];
    if (ask)
    {
      const Item sun{0, Lens, 0, {s.day.way, .012f, {}, 0, 0, 1, 4}};
      [encoder setRenderPipelineState:s.gpu.hidden];
      [encoder setDepthStencilState:s.gpu.tested];
      [encoder setVisibilityResultMode:MTLVisibilityResultModeBoolean offset:0];
      draw(&sun, 1);
      [encoder setVisibilityResultMode:MTLVisibilityResultModeDisabled offset:0];
      s.asked = commands;
    }
#else
    ComPtr<ID3D11DepthStencilState> depth_before;
    UINT stencil = 0;
    context->OMGetDepthStencilState(depth_before.GetAddressOf(), &stencil);
    D3D11_MAPPED_SUBRESOURCE mapped{};
    check(context->Map(s.sprites.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped), "stream smoke and flares");
    auto* out = static_cast<Sprite*>(mapped.pData);
    for (const auto& i : s.items)
      *out++ = i.sprite;
    if (ask)
      *out = Sprite{s.day.way, .012f, {}, 0, 0, 1, 4};
    context->Unmap(s.sprites.Get(), 0);
    const UINT stride = sizeof(Sprite), offset = 0;
    context->IASetInputLayout(s.layout.Get());
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
    context->IASetVertexBuffers(0, 1, s.sprites.GetAddressOf(), &stride, &offset);
    context->VSSetShader(s.vs.Get(), nullptr, 0);
    if (ask)
    {
      context->PSSetShader(s.probePS.Get(), nullptr, 0);
      context->OMSetBlendState(s.hidden.Get(), nullptr, 0xffffffffu);
      context->OMSetDepthStencilState(s.tested.Get(), 0);
      context->Begin(s.probe.Get());
      context->DrawInstanced(4, 1, 0, static_cast<UINT>(s.items.size()));
      context->End(s.probe.Get());
      s.asked = true;
    }
#endif
    for (size_t first = 0, last; first < s.items.size(); first = last)
    {
      const Item& i = s.items[first];
      for (last = first + 1; last < s.items.size() && s.items[last].layer == i.layer && s.items[last].texture == i.texture;)
        ++last;
#ifdef __APPLE__
      [encoder setRenderPipelineState:i.layer == Haze ? s.gpu.smoke : s.gpu.flare];
      [encoder setDepthStencilState:i.layer == Lens ? s.gpu.over : s.gpu.tested];
      [encoder setFragmentTexture:s.images[i.texture] atIndex:7];
      draw(&i, last - first);
#else
      context->PSSetShader(i.layer == Haze ? s.smokePS.Get() : s.flarePS.Get(), nullptr, 0);
      context->OMSetBlendState(i.layer == Haze ? s.blend.Get() : s.additive.Get(), nullptr, 0xffffffffu);
      context->OMSetDepthStencilState(i.layer == Lens ? s.over.Get() : s.tested.Get(), 0);
      context->PSSetShaderResources(0, 1, s.images[i.texture].GetAddressOf());
      context->DrawInstanced(4, static_cast<UINT>(last - first), 0, static_cast<UINT>(first));
#endif
    }
#ifndef __APPLE__
    context->OMSetDepthStencilState(depth_before.Get(), stencil);
#endif
  }
}
