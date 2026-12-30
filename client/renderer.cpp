#include "runtime.hpp"
#include "animation.hpp"
#include "debug_menu.hpp"
#include "canvas.hpp"
#include "lighting.hpp"
#include "scenery.hpp"

#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <dxgi1_2.h>
#include <DirectXMath.h>
#include <wrl/client.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <limits>
#include <memory>
#include <optional>
#include <stdexcept>
#include <iterator>
#include <unordered_map>
#include <utility>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")

namespace sky
{
  namespace
  {
    using Microsoft::WRL::ComPtr;
    using namespace DirectX;

    void check(HRESULT hr, const char* operation)
    {
      if (FAILED(hr))
      {
        char code[16]{};
        std::snprintf(code, sizeof(code), "0x%08lx", static_cast<unsigned long>(hr));
        throw std::runtime_error(std::string(operation) + ": " + code);
      }
    }

    struct Texture
    {
      ComPtr<ID3D11ShaderResourceView> srv;
      bool useAlpha = false;
    };

    uint32_t word(const uint8_t* p)
    {
      uint32_t v;
      std::memcpy(&v, p, sizeof(v)); // Windows/DDS little endian
      return v;
    }

    constexpr uint32_t fourcc(char a, char b, char c, char d)
    {
      return uint32_t(a) | (uint32_t(b) << 8) | (uint32_t(c) << 16) | (uint32_t(d) << 24);
    }

    Texture image(ID3D11Device* device, UINT w, UINT h, DXGI_FORMAT fmt, const D3D11_SUBRESOURCE_DATA* levels, UINT count, bool use_alpha)
    {
      D3D11_TEXTURE2D_DESC desc{};
      desc.Width = w;
      desc.Height = h;
      desc.MipLevels = count;
      desc.ArraySize = 1;
      desc.Format = fmt;
      desc.SampleDesc.Count = 1;
      desc.Usage = D3D11_USAGE_IMMUTABLE;
      desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
      ComPtr<ID3D11Texture2D> tex;
      check(device->CreateTexture2D(&desc, levels, tex.GetAddressOf()), "create diffuse texture");
      Texture out;
      check(device->CreateShaderResourceView(tex.Get(), nullptr, out.srv.GetAddressOf()), "create diffuse view");
      out.useAlpha = use_alpha;
      return out;
    }

    // Only ordinary descendants of the staged texture directory are resources.
    Path texture_path(const Path& root, const std::string& key)
    {
      if (key.empty() || key.size() > 32767)
        throw std::runtime_error("invalid DDS key length");
      const int n = static_cast<int>(key.size());
      const int units = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, key.data(), n, nullptr, 0);
      if (!units)
        throw std::runtime_error("invalid UTF-8 DDS key");
      std::wstring decoded(static_cast<size_t>(units), L'\0');
      if (!MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, key.data(), n, decoded.data(), units))
        throw std::runtime_error("invalid UTF-8 DDS key");
      const Path relative(std::move(decoded));
      if (relative.empty() || relative.has_root_path() || key.find_first_of("\\:*?\"<>|") != std::string::npos ||
          key.find('\0') != std::string::npos || _wcsicmp(relative.extension().c_str(), L".dds"))
        throw std::runtime_error("invalid DDS key: " + key);
      for (const auto& part : relative)
        if (part.empty() || part == L"." || part == L".." || part.native().back() == L'.' || part.native().back() == L' ')
          throw std::runtime_error("invalid DDS component: " + key);
      // Check after resolving junctions and links as well as checking the packet key itself.
      const Path resolved = std::filesystem::canonical(root / relative);
      const Path inside = resolved.lexically_relative(root);
      if (inside.empty() || inside.has_root_path() || *inside.begin() == L"..")
        throw std::runtime_error("DDS outside texture packet: " + key);
      return resolved;
    }

    DXGI_FORMAT linear_format(DXGI_FORMAT fmt)
    {
      switch (fmt)
      {
        case DXGI_FORMAT_BC1_UNORM_SRGB:
          return DXGI_FORMAT_BC1_UNORM;
        case DXGI_FORMAT_BC2_UNORM_SRGB:
          return DXGI_FORMAT_BC2_UNORM;
        case DXGI_FORMAT_BC3_UNORM_SRGB:
          return DXGI_FORMAT_BC3_UNORM;
        case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
          return DXGI_FORMAT_B8G8R8A8_UNORM;
        case DXGI_FORMAT_B8G8R8X8_UNORM_SRGB:
          return DXGI_FORMAT_B8G8R8X8_UNORM;
        default:
          return DXGI_FORMAT_R8G8B8A8_UNORM;
      }
    }

    // A dye mask holds blend weights, not colours, so it is sampled without sRGB decoding.
    Texture load_dds(ID3D11Device* device, const Path& path, bool weights = false)
    {
      auto bad = [&](const char* msg) -> void
      {
        throw std::runtime_error(path.string() + ": " + msg);
      };
      std::ifstream file(path, std::ios::binary | std::ios::ate);
      const auto length = file.tellg();
      if (!file || length < 128 || length > 128 * 1024 * 1024)
        bad("invalid DDS length");
      file.seekg(0);
      std::vector<uint8_t> bytes(static_cast<size_t>(length));
      if (!file.read(reinterpret_cast<char*>(bytes.data()), static_cast<std::streamsize>(bytes.size())))
        bad("short DDS");
      const auto field = [&](size_t pos)
      {
        return word(bytes.data() + pos);
      };
      if (field(0) != fourcc('D', 'D', 'S', ' ') || field(4) != 124 || field(76) != 32)
        bad("invalid DDS header");
      UINT w = field(16), h = field(12), mips = std::max(1u, field(28));
      if (!w || !h || std::max(w, h) > 8192 || mips > static_cast<UINT>(std::bit_width(std::max(w, h))) || field(24) > 1 ||
          (field(112) & 0x20fe00u))
        bad("unsupported DDS dimensions");
      const UINT flags = field(80), code = field(84);
      UINT bits = field(88), block = 0;
      std::array<UINT, 4> mask = {field(92), field(96), field(100), field(104)};
      DXGI_FORMAT fmt = DXGI_FORMAT_UNKNOWN;
      bool expand = false, alpha = false, lum = false, ink = false, hole = false;
      size_t pos = 128;
      if (flags & 4u)
      {
        switch (code)
        {
          case fourcc('D', 'X', 'T', '1'):
            fmt = DXGI_FORMAT_BC1_UNORM_SRGB;
            block = 8;
            break;
          case fourcc('D', 'X', 'T', '3'):
            fmt = DXGI_FORMAT_BC2_UNORM_SRGB;
            block = 16;
            break;
          case fourcc('D', 'X', 'T', '5'):
            fmt = DXGI_FORMAT_BC3_UNORM_SRGB;
            block = 16;
            break;
          case fourcc('D', 'X', '1', '0'):
            if (bytes.size() < 148 || field(132) != 3 || field(136) & 4 || field(140) != 1)
              bad("unsupported DDS DX10 resource");
            pos = 148;
            switch (field(128))
            {
              case DXGI_FORMAT_BC1_UNORM:
              case DXGI_FORMAT_BC1_UNORM_SRGB:
                fmt = DXGI_FORMAT_BC1_UNORM_SRGB;
                block = 8;
                break;
              case DXGI_FORMAT_BC2_UNORM:
              case DXGI_FORMAT_BC2_UNORM_SRGB:
                fmt = DXGI_FORMAT_BC2_UNORM_SRGB;
                block = 16;
                break;
              case DXGI_FORMAT_BC3_UNORM:
              case DXGI_FORMAT_BC3_UNORM_SRGB:
                fmt = DXGI_FORMAT_BC3_UNORM_SRGB;
                block = 16;
                break;
              case DXGI_FORMAT_R8G8B8A8_UNORM:
              case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:
                fmt = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
                bits = 32;
                break;
              case DXGI_FORMAT_B8G8R8A8_UNORM:
              case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
                fmt = DXGI_FORMAT_B8G8R8A8_UNORM_SRGB;
                bits = 32;
                break;
              case DXGI_FORMAT_B8G8R8X8_UNORM:
              case DXGI_FORMAT_B8G8R8X8_UNORM_SRGB:
                fmt = DXGI_FORMAT_B8G8R8X8_UNORM_SRGB;
                bits = 32;
                break;
              default:
                bad("unsupported DX10 diffuse format");
            }
            break;
          default:
            bad("unsupported DDS FOURCC");
        }
      }
      else
      {
        lum = (flags & 0x20000u) != 0;
        if (!(flags & 0x40u) && !lum)
          bad("DDS is not RGB or luminance");
        if (bits != 8 && bits != 16 && bits != 24 && bits != 32)
          bad("unsupported RGB depth");
        if (!(flags & 1u))
          mask[3] = 0;
        UINT used = 0;
        for (UINT m : mask)
          if (m)
          {
            const UINT shifted = m >> std::countr_zero(m);
            if ((used & m) || (shifted & (shifted + 1)) || (bits < 32 && (m >> bits)))
              bad("invalid DDS channel masks");
            used |= m;
          }
        if (!mask[0] || (!lum && (!mask[1] || !mask[2])))
          bad("missing DDS color mask");
        if (bits == 32 && mask[0] == 0xff0000 && mask[1] == 0xff00 && mask[2] == 0xff && (mask[3] == 0xff000000 || !mask[3]))
          fmt = mask[3] ? DXGI_FORMAT_B8G8R8A8_UNORM_SRGB : DXGI_FORMAT_B8G8R8X8_UNORM_SRGB;
        else if (bits == 32 && mask == std::array<UINT, 4>{0xff, 0xff00, 0xff0000, 0xff000000})
          fmt = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
        else
        {
          fmt = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
          expand = true;
        }
      }
      std::vector<D3D11_SUBRESOURCE_DATA> initial(mips);
      std::vector<std::vector<uint8_t>> rgba(expand ? mips : 0);
      const UINT base_w = w, base_h = h;
      bool aligned_mips = false;
      if (!block)
      {
        // Older RGB writers align each row to a DWORD; other DDS writers pack
        // lower mips tightly. Top pitch alone is ambiguous for an aligned width.
        uint64_t tight = 0, padded = 0;
        UINT mw = w, mh = h;
        for (UINT i = 0; i < mips; ++i)
        {
          const UINT raw = mw * (bits / 8), row = !i && (field(8) & 8u) ? field(20) : raw;
          if (row < raw)
            bad("invalid DDS row pitch");
          tight += uint64_t(row) * mh;
          padded += uint64_t(i ? (row + 3u) & ~3u : row) * mh;
          mw = std::max(mw / 2, 1u);
          mh = std::max(mh / 2, 1u);
        }
        const uint64_t size = bytes.size() - pos;
        if (size != tight && size != padded)
          bad("DDS pitch/mip length mismatch");
        aligned_mips = size != tight;
      }
      for (UINT i = 0; i < mips; ++i)
      {
        UINT pitch = block ? std::max(1u, (w + 3) / 4) * block : w * (bits / 8);
        const UINT rows = block ? std::max(1u, (h + 3) / 4) : h;
        if (!block && i == 0 && (field(8) & 8u))
        {
          pitch = field(20);
        }
        else if (i && aligned_mips)
          pitch = (pitch + 3u) & ~3u;
        if (pitch > (bytes.size() - pos) / rows)
          bad("truncated DDS mip chain");
        const uint8_t* src = bytes.data() + pos;
        pos += size_t(rows) * pitch;
        if (expand)
        {
          auto& dst = rgba[i];
          dst.resize(size_t(w) * h * 4);
          for (UINT y = 0; y < h; ++y)
            for (UINT x = 0; x < w; ++x)
            {
              UINT px = 0;
              std::memcpy(&px, src + size_t(y) * pitch + x * (bits / 8), bits / 8);
              auto ch = [&](UINT m) -> uint8_t
              {
                const int s = std::countr_zero(m);
                const UINT max = m >> s;
                return static_cast<uint8_t>((uint64_t((px & m) >> s) * 255 + max / 2) / max);
              };
              uint8_t* p = dst.data() + (size_t(y) * w + x) * 4;
              p[0] = ch(mask[0]);
              p[1] = lum ? p[0] : ch(mask[1]);
              p[2] = lum ? p[0] : ch(mask[2]);
              p[3] = mask[3] ? ch(mask[3]) : 255;
              if (!i)
              {
                ink |= p[3] != 0;
                hole |= p[3] != 255;
              }
            }
          initial[i] = {dst.data(), w * 4, 0};
          if (!i)
            alpha = ink && hole;
        }
        else
        {
          initial[i] = {src, pitch, 0};
          // Some original diffuse maps use constant zero in a spare alpha channel.
          // BC2 alpha is the first 8 bytes of each block; an all-zero plane is not a cutout.
          if (i == 0)
          {
            if (fmt == DXGI_FORMAT_BC2_UNORM_SRGB)
            {
              for (size_t j = 0; j < size_t(pitch) * rows && !(ink && hole); j += 16)
              {
                const UINT a = word(src + j), b = word(src + j + 4);
                ink |= (a | b) != 0;
                hole |= (a & b) != 0xffffffffu;
              }
              alpha = ink && hole;
            }
            else if (fmt == DXGI_FORMAT_BC1_UNORM_SRGB)
            {
              for (size_t j = 0; j < size_t(pitch) * rows && !alpha; j += 8)
              {
                const UINT pair = word(src + j), selectors = word(src + j + 4);
                alpha = (pair & 65535) <= (pair >> 16) && (selectors & (selectors >> 1) & 0x55555555u) != 0;
              }
            }
            else if (fmt == DXGI_FORMAT_BC3_UNORM_SRGB)
            {
              for (size_t j = 0; j < size_t(pitch) * rows && !(ink && hole); j += 16)
              {
                const uint8_t* b = src + j;
                const UINT x = b[0], y = b[1];
                std::array<UINT, 8> a{x, y, 0, 0, 0, 0, 0, 255};
                const UINT div = x > y ? 7u : 5u;
                for (UINT k = 1; k < div; ++k)
                  a[k + 1] = ((div - k) * x + k * y) / div;
                uint64_t indices = 0;
                std::memcpy(&indices, b + 2, 6);
                for (int k = 0; k < 16 && !(ink && hole); ++k, indices >>= 3)
                {
                  const UINT value = a[indices & 7];
                  ink |= value != 0;
                  hole |= value != 255;
                }
              }
              alpha = ink && hole;
            }
            else if (!block && fmt != DXGI_FORMAT_B8G8R8X8_UNORM_SRGB)
            {
              for (UINT y = 0; y < h && !(ink && hole); ++y)
                for (UINT x = 0; x < w && !(ink && hole); ++x)
                {
                  const auto a = src[size_t(y) * pitch + x * 4 + 3];
                  ink |= a != 0;
                  hole |= a != 255;
                }
              alpha = ink && hole;
            }
            else
              alpha = block != 0;
          }
        }
        w = std::max(1u, w / 2);
        h = std::max(1u, h / 2);
      }
      if (pos != bytes.size())
        bad("trailing DDS payload");
      return image(device, base_w, base_h, weights ? linear_format(fmt) : fmt, initial.data(), mips, alpha);
    }

    constexpr char shaderSource[] = R"HLSL(
cbuffer FrameConstants : register(b0) {
    row_major float4x4 viewProjection;
    row_major float4x4 lightProjection;
    float4 eyeTime;
    float4 rayRight;
    float4 rayUp;
    float4 rayForward;
    float4 toSun; // xyz unit direction, w shadow texel size
};
cbuffer DrawConstants : register(b1) {
    float4 paint;    // linear diffuse + opacity; for gate: center + radius
    float4 surface;  // x: DDS alpha in use, y: additive, z: dyed by mask, w: camera-facing quad;
                     // for gate: horizontal axis + active flag
    float4 dyes[3];  // sRGB tints of the mask's red, green and blue channels
};
Texture2D<float4> diffuseMap : register(t0);
Texture2D<float> sunDepth : register(t1);
Texture2D<float4> dyeMask : register(t2);
SamplerState wrapSampler : register(s0);
SamplerComparisonState sunSampler : register(s1);
SamplerState stretchSampler : register(s2);

struct Geometry {
    float3 p:POSITION; float3 n:NORMAL; float2 uv:TEXCOORD0;
    float4 cx:INSTANCE0; float4 cy:INSTANCE1; float4 cz:INSTANCE2;
    uint2 lit:INSTANCE3; float2 level:INSTANCE4;
    uint vertex:SV_VertexID;
};
float3 place(Geometry g) {
    float4 p=float4(g.p,1);
    return float3(dot(p,g.cx),dot(p,g.cy),dot(p,g.cz));
}
struct Lit {float4 clipPos:SV_Position; float3 world:TEXCOORD0; float3 normal:TEXCOORD1; float2 uv:TEXCOORD2; float4 light:TEXCOORD3;};
Lit sceneVS(Geometry g) {
    Lit v;
    v.world=place(g); v.uv=g.uv;
    float3 a=float3(g.cx.x,g.cy.x,g.cz.x);
    if(surface.w>0) { // position is the quad's centre, normal its corner in screen axes
        v.world+=(normalize(rayRight.xyz)*g.n.x+normalize(rayUp.xyz)*g.n.y)*length(a);
        v.clipPos=mul(float4(v.world,1),viewProjection); v.normal=0; v.light=float4(1,1,1,0);
        return v;
    }
    v.clipPos=mul(float4(v.world,1),viewProjection);
    float3 b=float3(g.cx.y,g.cy.y,g.cz.y), c=float3(g.cx.z,g.cy.z,g.cz.z);
    // Cofactor transform handles both non-uniform scale and mirrored placements.
    float3 bc=cross(b,c);
    v.normal=(g.n.x*bc+g.n.y*cross(c,a)+g.n.z*cross(a,b))*(dot(a,bc)<0?-1:1);
    v.light=objectLight(g.vertex,g.lit,g.level,v.world,v.normal);
    return v;
}
struct DepthVertex {float4 clipPos:SV_Position; float2 uv:TEXCOORD0;};
DepthVertex shadowVS(Geometry g) {
    DepthVertex v; v.clipPos=mul(float4(place(g),1),lightProjection); v.uv=g.uv;return v;
}
void shadowPS(DepthVertex v) {
    if(surface.x>0) clip(diffuseMap.Sample(wrapSampler,v.uv).a-0.36);
}
float shadowAt(float3 wp, float3 n) {
    float3 lp=mul(float4(wp+n*(toSun.w*56),1),lightProjection).xyz;
    float2 uv=lp.xy*float2(0.5,-0.5)+0.5;
    float edge=max(abs(lp.x),abs(lp.y));
    if(edge>=1 || lp.z<=0 || lp.z>=1) return 1;
    float t=toSun.w*0.78;
    float s=sunDepth.SampleCmpLevelZero(sunSampler,uv+float2(-t,-t),lp.z-0.000035);
    s+=sunDepth.SampleCmpLevelZero(sunSampler,uv+float2(t,-t),lp.z-0.000035);
    s+=sunDepth.SampleCmpLevelZero(sunSampler,uv+float2(-t,t),lp.z-0.000035);
    s+=sunDepth.SampleCmpLevelZero(sunSampler,uv+float2(t,t),lp.z-0.000035);
    return lerp(s*0.25,1,smoothstep(0.82,1,edge));
}
float4 scenePS(Lit v) : SV_Target {
    float4 tex=diffuseMap.Sample(wrapSampler,v.uv);
    float3 delta=v.world-eyeTime.xyz; float dist=max(length(delta),0.001);
    if(surface.y>0) {
        float intensity=(surface.x>0?tex.a:1)*paint.a*(1-hazeAt(dist,v.light.a));
        return float4(tex.rgb*paint.rgb*intensity,0); // black in an authored emission map adds no light
    }
    if(surface.x>0) clip(tex.a-0.36);
    if(surface.z>0) {
        // The colourise shaders tint by weight; black mask regions keep the authored pixels.
        float3 w=dyeMask.Sample(wrapSampler,v.uv).rgb; float total=w.r+w.g+w.b;
        float3 tint=(max(0,1-total)+w.r*dyes[0].rgb+w.g*dyes[1].rgb+w.b*dyes[2].rgb)/max(1,total);
        tex.rgb*=tint<=0.04045?tint/12.92:pow((tint+0.055)/1.055,2.4);
    }
    float3 rd=delta/dist;
    float3 n=v.normal;
    if(dot(n,n)<1e-12) n=cross(ddy(v.world),ddx(v.world));
    n*=rsqrt(max(dot(n,n),1e-12)); if(dot(n,rd)>0) n=-n;
    float direct=v.light.a>0?saturate(dot(n,toSun.xyz)):0;
    if(direct>0) direct*=shadowAt(v.world,n);
    float3 rgb=paint.rgb*tex.rgb*surfaceLight(v.light,direct);
    return float4(haze(rgb,rd,dist,v.light.a),paint.a);
}

struct Screen {float4 clipPos:SV_Position;float2 uv:TEXCOORD0;};
Screen screenVS(uint id:SV_VertexID) {
    Screen o; o.uv=float2((id<<1)&2,id&2);o.clipPos=float4(o.uv*float2(2,-2)+float2(-1,1),1,1);return o;
}
float4 skyPS(Screen v):SV_Target {
    float2 ndc=v.uv*float2(2,-2)+float2(-1,1);
    float3 rd=normalize(rayForward.xyz+rayRight.xyz*ndc.x+rayUp.xyz*ndc.y);
    return float4(fromDisplay(domeColour(rd)),1);
}
float4 stretchPS(Screen v):SV_Target {return diffuseMap.SampleLevel(stretchSampler,v.uv,0);}
float4 hudPS(Screen v):SV_Target {return diffuseMap.Load(int3(int2(v.clipPos.xy),0));}

struct Marker {float4 clipPos:SV_Position;float2 polar:TEXCOORD0;};
Marker markerVS(uint id:SV_VertexID) {
    Marker m;float turn=float(id/2)/128.0;
    float s,c; sincos(turn*6.283185307,s,c);
    float band=float(id&1);
    float thickness=clamp(length(paint.xyz-eyeTime.xyz)*0.0018,0.45,1.45)*(0.70+0.30*surface.w);
    float3 w=paint.xyz+(c*surface.xyz+float3(0,s,0))*(paint.w+(band-0.5)*thickness*2);
    m.clipPos=mul(float4(w,1),viewProjection);m.polar=float2(turn,band);return m;
}
float4 markerPS(Marker m):SV_Target {
    float tick=frac(m.polar.x*24.0);
    float core=1-smoothstep(0.23,0.32,abs(m.polar.y-0.5));
    float wide=(1-smoothstep(0.43,0.5,abs(m.polar.y-0.5)))*(1-smoothstep(0.13,0.17,tick));
    float band=max(core,wide);
    float active=surface.w;
    float pulse=smoothstep(0.89,0.99,frac(m.polar.x-eyeTime.w*0.17));
    float3 color=lerp(float3(0.13,0.71,0.77),float3(1.0,0.59,0.12),active);
    color=lerp(color,float3(1,0.93,0.69),wide*0.6+pulse*active*0.36);
    return float4(color,band*lerp(0.50,0.92,active));
}
)HLSL";

    ComPtr<ID3DBlob> compile(const char* entry, const char* profile)
    {
      static const std::string source = std::string(Lighting::shader()) + shaderSource;
      ComPtr<ID3DBlob> code, errors;
      HRESULT hr = D3DCompile(
        source.data(), source.size(), "sky-renderer", nullptr, nullptr, entry, profile,
        D3DCOMPILE_ENABLE_STRICTNESS | D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, code.GetAddressOf(), errors.GetAddressOf()
      );
      if (FAILED(hr) && errors)
        throw std::runtime_error(std::string(entry) + ": " + static_cast<const char*>(errors->GetBufferPointer()));
      check(hr, entry);
      return code;
    }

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

    XMVECTOR xm(Vec3 p)
    {
      return XMVectorSet(p.x, p.y, p.z, 0);
    }

    XMFLOAT4 four(Vec3 p, float w = 0)
    {
      return {p.x, p.y, p.z, w};
    }

    Transform transform_of(const Actor& a)
    {
      // Row-vector Y-up: positive heading turns right; positive pitch raises +Z.
      XMFLOAT4X4 m;
      XMStoreFloat4x4(&m, XMMatrixRotationRollPitchYaw(-a.pitch, a.yaw, -a.roll));
      return {
        scale({m._11, m._12, m._13}, a.scale), scale({m._21, m._22, m._23}, a.scale), scale({m._31, m._32, m._33}, a.scale), a.position
      };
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
      std::array<XMFLOAT4, 6> planes;

      explicit Frustum(const XMFLOAT4X4& m)
      {
        const auto col = [&](int c)
        {
          return XMVectorSet(m.m[0][c], m.m[1][c], m.m[2][c], m.m[3][c]);
        };
        XMVECTOR w = col(3), x = col(0), y = col(1), z = col(2);
        XMStoreFloat4(&planes[0], XMVectorAdd(w, x));
        XMStoreFloat4(&planes[1], XMVectorSubtract(w, x));
        XMStoreFloat4(&planes[2], XMVectorAdd(w, y));
        XMStoreFloat4(&planes[3], XMVectorSubtract(w, y));
        XMStoreFloat4(&planes[4], z);
        XMStoreFloat4(&planes[5], XMVectorSubtract(w, z));
      }

      bool sees(Box b) const
      {
        for (const auto& p : planes)
        {
          float d = p.x * b.center.x + p.y * b.center.y + p.z * b.center.z + p.w;
          float r = std::abs(p.x) * b.extent.x + std::abs(p.y) * b.extent.y + std::abs(p.z) * b.extent.z;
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
      XMFLOAT4 x, y, z;
      LightRef light;
    };

    Columns columns(const Transform& t, const LightRef& light)
    {
      return {{t.x.x, t.y.x, t.z.x, t.position.x}, {t.x.y, t.y.y, t.z.y, t.position.y}, {t.x.z, t.y.z, t.z.z, t.position.z}, light};
    }

    struct FrameCB
    {
      XMFLOAT4X4 vp, light;
      XMFLOAT4 eye, right, up, forward, sun;
    };

    struct DrawCB
    {
      XMFLOAT4 paint, surface, dyes[3];
    };

    static_assert(sizeof(Vertex) == 32 && sizeof(Columns) == 64 && sizeof(FrameCB) == 208 && sizeof(DrawCB) == 80);

    struct Placement
    {
      Transform pose;
      Box box;
      LightRef light;
    };

    struct GeometryBatch
    {
      ComPtr<ID3D11Buffer> vb, ib, cb;
      std::shared_ptr<Texture> texture, mask;
      std::vector<Placement> placements;
      UINT indexCount = 0;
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
      ComPtr<ID3D11Buffer> indices;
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
      UINT start, count;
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
          batches.push_back({&m, static_cast<UINT>(transforms.size()), 0});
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

    UINT byte_count(size_t n, size_t stride)
    {
      if (!n || n > std::numeric_limits<UINT>::max() / stride)
        throw std::runtime_error("D3D buffer size out of range");
      return static_cast<UINT>(n * stride);
    }

    ComPtr<ID3D11Buffer> make_buffer(ID3D11Device* d, UINT size, UINT bind, D3D11_USAGE usage, const void* src = nullptr)
    {
      D3D11_BUFFER_DESC desc{};
      desc.ByteWidth = size;
      desc.BindFlags = bind;
      desc.Usage = usage;
      if (usage == D3D11_USAGE_DYNAMIC)
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
      D3D11_SUBRESOURCE_DATA init{};
      init.pSysMem = src;
      ComPtr<ID3D11Buffer> out;
      check(d->CreateBuffer(&desc, src ? &init : nullptr, out.GetAddressOf()), "create D3D buffer");
      return out;
    }

    float linear_color(UINT channel)
    {
      const float u = static_cast<float>(channel & 255u) / 255.f;
      return u <= 0.04045f ? u / 12.92f : std::pow((u + 0.055f) / 1.055f, 2.4f);
    }

  } // namespace

  struct Renderer::State
  {
    Path texturesRoot;
    HWND window;
    int width = 0, height = 0, sceneWidth = 0, sceneHeight = 0;
    bool software = false;
    UINT shadowSize = 1536, maxSamples = 1;
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> context;
    ComPtr<IDXGISwapChain> swap;
    ComPtr<ID3D11Texture2D> back, colorMS, colorSmall, hud;
    ComPtr<ID3D11RenderTargetView> sceneTarget, hudTarget;
    ComPtr<ID3D11DepthStencilView> depth, shadowDepth;
    ComPtr<ID3D11ShaderResourceView> hudView, shadowView, smallView;
    ComPtr<ID3D11VertexShader> sceneVS, shadowVS, screenVS, markerVS;
    ComPtr<ID3D11PixelShader> scenePS, shadowPS, skyPS, hudPS, markerPS, stretchPS;
    ComPtr<ID3D11InputLayout> layout;
    ComPtr<ID3D11RasterizerState> raster, shadowRaster, wireRaster;
    ComPtr<ID3D11DepthStencilState> zWrite, zRead, zOff;
    ComPtr<ID3D11BlendState> blend, premul, additive;
    ComPtr<ID3D11SamplerState> sampler, shadowSampler, stretchSampler;
    ComPtr<ID3D11Buffer> frameBuffer, gateBuffer, instanceBuffer;
    UINT instanceCapacity = 0;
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
    Overlay panels;
    std::optional<JetSockets> pilot_jets;

    State(HWND hwnd, const Path& data, int w, int h);
    void create_pipeline();
    void resize(int w, int h);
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
    void geometry(const Pass& p, bool shadow = false, bool sorted_blend = false);
    void markers(const Frame& f, const Frustum& frustum);
    void overlay(const Frame& f);
    void capture(const Path& dest);
    void draw(const Frame& f, const Path& dest);
  };

  Renderer::State::State(HWND hwnd, const Path& data, int w, int h)
      : texturesRoot(std::filesystem::canonical(data) / L"textures"), window(hwnd)
  {
    const D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0};
    auto create = [&](D3D_DRIVER_TYPE driver)
    {
      return D3D11CreateDevice(
        nullptr, driver, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, levels, static_cast<UINT>(std::size(levels)), D3D11_SDK_VERSION,
        device.ReleaseAndGetAddressOf(), nullptr, context.ReleaseAndGetAddressOf()
      );
    };
    if (FAILED(create(D3D_DRIVER_TYPE_HARDWARE)))
    {
      check(create(D3D_DRIVER_TYPE_WARP), "create D3D11 hardware/WARP device");
      shadowSize = 768;
      software = true;
    }
    else
    {
      for (UINT n : {4u, 2u})
      {
        UINT color = 0, z = 0;
        if (SUCCEEDED(device->CheckMultisampleQualityLevels(DXGI_FORMAT_B8G8R8A8_UNORM_SRGB, n, &color)) && color &&
            SUCCEEDED(device->CheckMultisampleQualityLevels(DXGI_FORMAT_D32_FLOAT, n, &z)) && z)
        {
          maxSamples = n;
          break;
        }
      }
    }
    ComPtr<IDXGIDevice1> dxgi;
    ComPtr<IDXGIAdapter> adapter;
    ComPtr<IDXGIFactory2> factory;
    check(device.As(&dxgi), "query DXGI device");
    check(dxgi->GetAdapter(adapter.GetAddressOf()), "query DXGI adapter");
    check(adapter->GetParent(IID_PPV_ARGS(factory.GetAddressOf())), "query DXGI factory");
    DXGI_SWAP_CHAIN_DESC1 sd{};
    sd.Width = static_cast<UINT>(std::max(w, 1));
    sd.Height = static_cast<UINT>(std::max(h, 1));
    sd.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    sd.SampleDesc.Count = 1;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.BufferCount = 2;
    sd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    sd.Scaling = DXGI_SCALING_STRETCH;
    sd.AlphaMode = DXGI_ALPHA_MODE_IGNORE;
    ComPtr<IDXGISwapChain1> chain;
    check(factory->CreateSwapChainForHwnd(device.Get(), window, &sd, nullptr, nullptr, chain.GetAddressOf()), "create window swap chain");
    check(chain.As(&swap), "query swap chain");
    // AppContainer may not own fullscreen transitions. Exclusive fullscreen is not required here.
    const HRESULT association = factory->MakeWindowAssociation(window, DXGI_MWA_NO_ALT_ENTER);
    if (association != DXGI_ERROR_NOT_CURRENTLY_AVAILABLE)
      check(association, "associate render window");
    check(dxgi->SetMaximumFrameLatency(1), "set render queue length");
    create_pipeline();
    resize(w, h);
    if (const Path clips = data / L"actors.anim"; std::filesystem::exists(clips))
      animator = std::make_unique<Animator>(clips);
    lighting = std::make_unique<Lighting>(device.Get(), data, [this](const std::string& key) { return texture(key)->srv; });
    debug.init(window, device.Get(), context.Get());
  }

  void Renderer::State::create_pipeline()
  {
    auto vs = [&](const char* entry, ComPtr<ID3D11VertexShader>& shader)
    {
      auto blob = compile(entry, "vs_4_0");
      check(device->CreateVertexShader(blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, shader.GetAddressOf()), entry);
      return blob;
    };
    auto ps = [&](const char* entry, ComPtr<ID3D11PixelShader>& shader)
    {
      auto blob = compile(entry, "ps_4_0");
      check(device->CreatePixelShader(blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, shader.GetAddressOf()), entry);
    };
    auto sig = vs("sceneVS", sceneVS);
    constexpr auto v = D3D11_INPUT_PER_VERTEX_DATA, inst = D3D11_INPUT_PER_INSTANCE_DATA;
    const D3D11_INPUT_ELEMENT_DESC elements[] = {
      {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, v, 0},        {"NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, v, 0},
      {"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 24, v, 0},          {"INSTANCE", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 0, inst, 1},
      {"INSTANCE", 1, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 16, inst, 1}, {"INSTANCE", 2, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 32, inst, 1},
      {"INSTANCE", 3, DXGI_FORMAT_R32G32_UINT, 1, 48, inst, 1},        {"INSTANCE", 4, DXGI_FORMAT_R32G32_FLOAT, 1, 56, inst, 1}
    };
    check(
      device->CreateInputLayout(
        elements, static_cast<UINT>(std::size(elements)), sig->GetBufferPointer(), sig->GetBufferSize(), layout.GetAddressOf()
      ),
      "create scene vertex layout"
    );
    vs("shadowVS", shadowVS);
    vs("screenVS", screenVS);
    vs("markerVS", markerVS);
    ps("scenePS", scenePS);
    ps("shadowPS", shadowPS);
    ps("skyPS", skyPS);
    ps("markerPS", markerPS);
    ps("hudPS", hudPS);
    if (software)
      ps("stretchPS", stretchPS);
    frameBuffer = make_buffer(device.Get(), sizeof(FrameCB), D3D11_BIND_CONSTANT_BUFFER, D3D11_USAGE_DEFAULT);
    gateBuffer = make_buffer(device.Get(), sizeof(DrawCB), D3D11_BIND_CONSTANT_BUFFER, D3D11_USAGE_DEFAULT);
    D3D11_RASTERIZER_DESC rd{};
    rd.FillMode = D3D11_FILL_SOLID;
    rd.CullMode = D3D11_CULL_NONE;
    rd.DepthClipEnable = TRUE;
    rd.MultisampleEnable = TRUE;
    check(device->CreateRasterizerState(&rd, raster.GetAddressOf()), "create double-sided raster state");
    rd.FillMode = D3D11_FILL_WIREFRAME;
    check(device->CreateRasterizerState(&rd, wireRaster.GetAddressOf()), "create wireframe raster state");
    rd.FillMode = D3D11_FILL_SOLID;
    rd.DepthBias = 2;
    rd.SlopeScaledDepthBias = 1.25f;
    check(device->CreateRasterizerState(&rd, shadowRaster.GetAddressOf()), "create sunlight raster state");
    D3D11_DEPTH_STENCIL_DESC zd{};
    zd.DepthEnable = TRUE;
    zd.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    zd.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
    check(device->CreateDepthStencilState(&zd, zWrite.GetAddressOf()), "create scene depth state");
    zd.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    check(device->CreateDepthStencilState(&zd, zRead.GetAddressOf()), "create read-only depth state");
    zd.DepthEnable = FALSE;
    check(device->CreateDepthStencilState(&zd, zOff.GetAddressOf()), "create overlay depth state");
    D3D11_BLEND_DESC bd{};
    auto& rt = bd.RenderTarget[0];
    rt.BlendEnable = TRUE;
    rt.RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
    rt.BlendOp = D3D11_BLEND_OP_ADD;
    rt.SrcBlend = D3D11_BLEND_SRC_ALPHA;
    rt.DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
    rt.BlendOpAlpha = D3D11_BLEND_OP_ADD;
    rt.SrcBlendAlpha = D3D11_BLEND_ONE;
    rt.DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
    check(device->CreateBlendState(&bd, blend.GetAddressOf()), "create translucency blend state");
    rt.SrcBlend = D3D11_BLEND_ONE;
    check(device->CreateBlendState(&bd, premul.GetAddressOf()), "create premultiplied HUD blend state");
    rt.DestBlend = D3D11_BLEND_ONE;
    rt.SrcBlendAlpha = D3D11_BLEND_ZERO;
    rt.DestBlendAlpha = D3D11_BLEND_ONE;
    check(device->CreateBlendState(&bd, additive.GetAddressOf()), "create additive light blend state");
    D3D11_SAMPLER_DESC sampler_desc{};
    sampler_desc.Filter = D3D11_FILTER_ANISOTROPIC;
    sampler_desc.MaxAnisotropy = software ? 2 : 8;
    sampler_desc.AddressU = sampler_desc.AddressV = sampler_desc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
    sampler_desc.MaxLOD = D3D11_FLOAT32_MAX;
    sampler_desc.ComparisonFunc = D3D11_COMPARISON_NEVER;
    check(device->CreateSamplerState(&sampler_desc, sampler.GetAddressOf()), "create material sampler");
    sampler_desc.Filter = D3D11_FILTER_COMPARISON_MIN_MAG_LINEAR_MIP_POINT;
    sampler_desc.MaxAnisotropy = 1;
    sampler_desc.AddressU = sampler_desc.AddressV = sampler_desc.AddressW = D3D11_TEXTURE_ADDRESS_BORDER;
    std::fill(std::begin(sampler_desc.BorderColor), std::end(sampler_desc.BorderColor), 1.0f);
    sampler_desc.ComparisonFunc = D3D11_COMPARISON_LESS_EQUAL;
    check(device->CreateSamplerState(&sampler_desc, shadowSampler.GetAddressOf()), "create sun comparison sampler");
    if (software)
    {
      sampler_desc.Filter = D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT;
      sampler_desc.ComparisonFunc = D3D11_COMPARISON_NEVER;
      sampler_desc.AddressU = sampler_desc.AddressV = sampler_desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
      check(device->CreateSamplerState(&sampler_desc, stretchSampler.GetAddressOf()), "create software presentation sampler");
    }
    D3D11_TEXTURE2D_DESC td{};
    td.Width = td.Height = shadowSize;
    td.MipLevels = td.ArraySize = td.SampleDesc.Count = 1;
    td.Format = DXGI_FORMAT_R32_TYPELESS;
    td.Usage = D3D11_USAGE_DEFAULT;
    td.BindFlags = D3D11_BIND_DEPTH_STENCIL | D3D11_BIND_SHADER_RESOURCE;
    ComPtr<ID3D11Texture2D> tex;
    check(device->CreateTexture2D(&td, nullptr, tex.GetAddressOf()), "allocate sunlight depth map");
    D3D11_DEPTH_STENCIL_VIEW_DESC ds{};
    ds.Format = DXGI_FORMAT_D32_FLOAT;
    ds.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
    check(device->CreateDepthStencilView(tex.Get(), &ds, shadowDepth.GetAddressOf()), "create sunlight depth target");
    D3D11_SHADER_RESOURCE_VIEW_DESC sv{};
    sv.Format = DXGI_FORMAT_R32_FLOAT;
    sv.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    sv.Texture2D.MipLevels = 1;
    check(device->CreateShaderResourceView(tex.Get(), &sv, shadowView.GetAddressOf()), "create sunlight sample view");
    const uint32_t pixel = 0xffffffffu;
    const D3D11_SUBRESOURCE_DATA init{&pixel, 4, 0};
    white = std::make_shared<Texture>(image(device.Get(), 1, 1, DXGI_FORMAT_R8G8B8A8_UNORM_SRGB, &init, 1, false));
  }

  void Renderer::State::resize(int w, int h)
  {
    if (w == width && h == height)
      return;
    if (w <= 0 || h <= 0)
    {
      width = height = 0;
      return;
    }
    context->ClearState();
    hudView.Reset();
    hud.Reset();
    depth.Reset();
    sceneTarget.Reset();
    hudTarget.Reset();
    smallView.Reset();
    colorSmall.Reset();
    colorMS.Reset();
    back.Reset();
    DXGI_SWAP_CHAIN_DESC sd{};
    check(swap->GetDesc(&sd), "query window buffers");
    const UINT ww = static_cast<UINT>(w), hh = static_cast<UINT>(h);
    if (sd.BufferDesc.Width != ww || sd.BufferDesc.Height != hh)
      check(swap->ResizeBuffers(0, ww, hh, DXGI_FORMAT_UNKNOWN, 0), "resize window buffers");
    check(swap->GetBuffer(0, IID_PPV_ARGS(back.GetAddressOf())), "acquire window backbuffer");
    sceneWidth = w;
    sceneHeight = h;
    // WARP shades on the CPU. Bound its world pixel work, not the HUD resolution or the scene/actor set.
    constexpr double software_pixels = 1152.0 * 648.0;
    if (software && double(w) * h > software_pixels)
    {
      const double factor = std::sqrt(software_pixels / (double(w) * h));
      sceneWidth = std::max(1, static_cast<int>(std::lround(w * factor)));
      sceneHeight = std::max(1, static_cast<int>(std::lround(h * factor)));
      D3D11_TEXTURE2D_DESC reduced{};
      reduced.Width = static_cast<UINT>(sceneWidth);
      reduced.Height = static_cast<UINT>(sceneHeight);
      reduced.MipLevels = reduced.ArraySize = reduced.SampleDesc.Count = 1;
      reduced.Format = DXGI_FORMAT_B8G8R8A8_TYPELESS;
      reduced.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
      check(device->CreateTexture2D(&reduced, nullptr, colorSmall.GetAddressOf()), "allocate software scene target");
      D3D11_SHADER_RESOURCE_VIEW_DESC srv{};
      srv.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
      srv.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
      srv.Texture2D.MipLevels = 1;
      check(device->CreateShaderResourceView(colorSmall.Get(), &srv, smallView.GetAddressOf()), "create software scene view");
    }
    const UINT samples = uint64_t(ww) * hh <= 4096u * 2160u ? maxSamples : 1u;
    if (samples > 1)
    {
      D3D11_TEXTURE2D_DESC ms{};
      ms.Width = ww;
      ms.Height = hh;
      ms.MipLevels = ms.ArraySize = 1;
      ms.SampleDesc.Count = samples;
      ms.Format = DXGI_FORMAT_B8G8R8A8_TYPELESS;
      ms.BindFlags = D3D11_BIND_RENDER_TARGET;
      ms.Usage = D3D11_USAGE_DEFAULT;
      check(device->CreateTexture2D(&ms, nullptr, colorMS.GetAddressOf()), "allocate multisampled scene target");
    }
    D3D11_RENDER_TARGET_VIEW_DESC rt{};
    rt.Format = DXGI_FORMAT_B8G8R8A8_UNORM_SRGB;
    rt.ViewDimension = colorMS ? D3D11_RTV_DIMENSION_TEXTURE2DMS : D3D11_RTV_DIMENSION_TEXTURE2D;
    auto* color = colorMS ? colorMS.Get() : colorSmall ? colorSmall.Get() : back.Get();
    check(device->CreateRenderTargetView(color, &rt, sceneTarget.GetAddressOf()), "create sRGB world target");
    rt.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    rt.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
    check(device->CreateRenderTargetView(back.Get(), &rt, hudTarget.GetAddressOf()), "create display-space HUD target");
    D3D11_TEXTURE2D_DESC td{};
    td.Width = static_cast<UINT>(sceneWidth);
    td.Height = static_cast<UINT>(sceneHeight);
    td.ArraySize = td.MipLevels = 1;
    td.SampleDesc.Count = samples;
    td.Format = DXGI_FORMAT_D32_FLOAT;
    td.Usage = D3D11_USAGE_DEFAULT;
    td.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    ComPtr<ID3D11Texture2D> tex;
    check(device->CreateTexture2D(&td, nullptr, tex.GetAddressOf()), "allocate scene depth surface");
    check(device->CreateDepthStencilView(tex.Get(), nullptr, depth.GetAddressOf()), "create scene depth view");
    td.Width = ww;
    td.Height = hh;
    td.SampleDesc.Count = 1;
    td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    td.Usage = D3D11_USAGE_DYNAMIC;
    td.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    check(device->CreateTexture2D(&td, nullptr, hud.GetAddressOf()), "allocate HUD surface");
    check(device->CreateShaderResourceView(hud.Get(), nullptr, hudView.GetAddressOf()), "create HUD surface view");
    width = w;
    height = h;
  }

  std::shared_ptr<Texture> Renderer::State::texture(const std::string& key, bool weights)
  {
    if (key.empty())
      return white;
    auto& cached = textures[weights ? "mask:" + key : key];
    auto held = cached.lock();
    if (!held)
      cached = held = std::make_shared<Texture>(load_dds(device.Get(), texture_path(texturesRoot, key), weights));
    return held;
  }

  Packet
  Renderer::State::upload(const Scene& src, std::span<const LightRef> lights, const Scenery* without, std::span<const Scenery::Draw> draws)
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
      m.vb = make_buffer(
        device.Get(), byte_count(mesh.vertices.size(), sizeof(Vertex)), D3D11_BIND_VERTEX_BUFFER, D3D11_USAGE_IMMUTABLE,
        mesh.vertices.data()
      );
      m.ib = make_buffer(
        device.Get(), byte_count(mesh.indices.size(), sizeof(uint32_t)), D3D11_BIND_INDEX_BUFFER, D3D11_USAGE_IMMUTABLE, mesh.indices.data()
      );
      m.indexCount = static_cast<UINT>(mesh.indices.size());
      m.texture = texture(mesh.texture);
      const UINT c = mesh.color;
      DrawCB cb{
        {linear_color(c >> 16), linear_color(c >> 8), linear_color(c), static_cast<float>(c >> 24) / 255.0f},
        {m.texture->useAlpha ? 1.f : 0.f, mesh.additive ? 1.f : 0.f, 0, !draws.empty() && draws[i].kind == Scenery::Kind::Facing ? 1.f : 0.f
        },
        {}
      };
      m.additive = mesh.additive;
      m.blend = m.additive || (c >> 24) != 255;
      m.cb = make_buffer(device.Get(), sizeof(cb), D3D11_BIND_CONSTANT_BUFFER, D3D11_USAGE_IMMUTABLE, &cb);
    }
    std::erase_if(packet, [](const GeometryBatch& b) { return b.placements.empty(); });
    return packet;
  }

  void Renderer::State::set_scene(const Scene& src, const std::string& space)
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
    std::vector<ComPtr<ID3D11Buffer>> skin_buffers(live->skins()); // shared by every dye of a model
    for (size_t i = 0; i < draws.size(); ++i)
    {
      if (draws[i].kind != Scenery::Kind::Skin)
        continue;
      auto& vb = skin_buffers[draws[i].index];
      if (!vb)
        vb = make_buffer(
          device.Get(), byte_count(live->vertices(draws[i].index), sizeof(Vertex)), D3D11_BIND_VERTEX_BUFFER, D3D11_USAGE_DYNAMIC
        );
      moving[i].vb = vb;
    }
    animated = std::move(live);
  }

  FrameCB Renderer::State::camera(const Frame& f) const
  {
    const Vec3 y{0, 1, 0}, heading{std::sin(f.heading), 0, std::cos(f.heading)};
    const Vec3 forward = unit(minus(f.focus, f.camera), heading);
    const Vec3 right = unit(cross3(y, forward), {heading.z, 0, -heading.x});
    const Vec3 up = cross3(forward, right);
    const float aspect = static_cast<float>(width) / static_cast<float>(height);
    // Riding uses the original 0.8 radian view.
    const float base = f.vehicle == "bike" || f.vehicle == "plane" ? .42279322f : .55f;
    const float half_tan = std::min(1.0f, base * std::max(1.f, 1.2f / aspect));
    FrameCB cb{};
    const XMMATRIX view = XMMatrixLookToLH(xm(f.camera), xm(forward), xm(up));
    XMStoreFloat4x4(&cb.vp, view * XMMatrixPerspectiveFovLH(2 * std::atan(half_tan), aspect, 0.12f, 4800.0f));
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
    const auto light = XMMatrixLookToLH(xm(plus(center, scale(sun, depth_extent))), xm(light_dir), xm(light_up));
    XMStoreFloat4x4(&cb.light, light * XMMatrixOrthographicLH(span, span, 0.10f, depth_extent * 2));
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

  const Skin* Renderer::State::skin(const Animator::Part& part, const Animator::Figure& figure, const Appearance& look, bool ghost)
  {
    const SkinPiece& piece = *part.piece;
    const SkinMaterial& material = *part.material;
    auto& pool = skins[&piece];
    if (!pool.indices)
      pool.indices = make_buffer(
        device.Get(), byte_count(piece.indices.size(), sizeof(uint32_t)), D3D11_BIND_INDEX_BUFFER, D3D11_USAGE_IMMUTABLE,
        piece.indices.data()
      );
    if (pool.used == pool.copies.size())
    {
      auto fresh = std::make_unique<Skin>();
      auto& b = fresh->batch;
      b.vb = make_buffer(device.Get(), byte_count(piece.vertices.size(), sizeof(Vertex)), D3D11_BIND_VERTEX_BUFFER, D3D11_USAGE_DYNAMIC);
      b.cb = make_buffer(device.Get(), sizeof(DrawCB), D3D11_BIND_CONSTANT_BUFFER, D3D11_USAGE_DEFAULT);
      b.ib = pool.indices;
      b.indexCount = static_cast<UINT>(piece.indices.size());
      pool.copies.push_back(std::move(fresh));
    }
    Skin& s = *pool.copies[pool.used++];
    auto& b = s.batch;
    if (s.material != &material)
    {
      const auto [cloth, fresh] = cloths.try_emplace(&material);
      if (fresh)
        cloth->second = {texture(material.texture), material.mask.empty() ? nullptr : texture(material.mask, true)};
      b.texture = cloth->second.color;
      b.mask = cloth->second.mask;
      s.material = &material;
    }
    const UINT c = material.color;
    // A recorded rival is a pale cyan hologram, so it can never be taken for the pilot.
    DrawCB cb{
      {linear_color(c >> 16), linear_color(c >> 8), linear_color(c), static_cast<float>(c >> 24) / 255.f},
      {b.texture->useAlpha && !b.mask ? 1.f : 0.f, material.additive ? 1.f : 0.f, b.mask ? 1.f : 0.f, material.facing ? 1.f : 0.f},
      {}
    };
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
    if (std::memcmp(&cb, &s.constants, sizeof(cb)))
    {
      s.constants = cb;
      context->UpdateSubresource(b.cb.Get(), 0, nullptr, &cb, 0, 0);
    }
    D3D11_MAPPED_SUBRESOURCE mapped{};
    check(context->Map(b.vb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped), "stream actor pose");
    Animator::skin(part, figure.poses[part.pose], static_cast<Vertex*>(mapped.pData));
    context->Unmap(b.vb.Get(), 0);
    return &s;
  }

  // Idle scenery in one clip frame is identical, so all of its actors share one posed copy.
  // A person never shares: each keeps a crossfade of their own.
  Shown& Renderer::State::figure(const Frame& f, const Actor& a, size_t slot)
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

  void Renderer::State::gather(const Frame& f, const FrameCB& cb)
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
            D3D11_MAPPED_SUBRESOURCE mapped{};
            check(context->Map(m.vb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped), "stream scenery pose");
            animated->skin(d.index, static_cast<Vertex*>(mapped.pData));
            context->Unmap(m.vb.Get(), 0);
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

  void Renderer::State::geometry(const Pass& p, bool shadow, bool sorted_blend)
  {
    if (p.transforms.empty())
      return;
    const UINT n = static_cast<UINT>(p.transforms.size());
    if (n > instanceCapacity)
    {
      const UINT capacity = std::max(64u, std::bit_ceil(n));
      instanceBuffer = make_buffer(device.Get(), byte_count(capacity, sizeof(Columns)), D3D11_BIND_VERTEX_BUFFER, D3D11_USAGE_DYNAMIC);
      instanceCapacity = capacity;
    }
    D3D11_MAPPED_SUBRESOURCE mapped{};
    check(context->Map(instanceBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped), "stream scene transforms");
    std::memcpy(mapped.pData, p.transforms.data(), size_t(n) * sizeof(Columns));
    context->Unmap(instanceBuffer.Get(), 0);
    context->IASetInputLayout(layout.Get());
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    const UINT strides[] = {sizeof(Vertex), sizeof(Columns)}, offsets[] = {0, 0};
    for (const auto& draw : p.batches)
    {
      const auto& m = *draw.mesh;
      ID3D11Buffer* streams[] = {m.vb.Get(), instanceBuffer.Get()};
      context->IASetVertexBuffers(0, 2, streams, strides, offsets);
      context->IASetIndexBuffer(m.ib.Get(), DXGI_FORMAT_R32_UINT, 0);
      context->VSSetConstantBuffers(1, 1, m.cb.GetAddressOf());
      context->PSSetConstantBuffers(1, 1, m.cb.GetAddressOf());
      context->PSSetShaderResources(0, 1, m.texture->srv.GetAddressOf());
      if (m.mask)
        context->PSSetShaderResources(2, 1, m.mask->srv.GetAddressOf());
      if (shadow)
        context->PSSetShader(m.texture->useAlpha ? shadowPS.Get() : nullptr, nullptr, 0);
      if (sorted_blend)
        context->OMSetBlendState(m.additive ? additive.Get() : blend.Get(), nullptr, 0xffffffffu);
      context->DrawIndexedInstanced(m.indexCount, draw.count, 0, 0, draw.start);
    }
  }

  void Renderer::State::markers(const Frame& f, const Frustum& frustum)
  {
    if (f.mode != "race" || f.gates.empty())
      return;
    context->IASetInputLayout(nullptr);
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
    context->VSSetShader(markerVS.Get(), nullptr, 0);
    context->PSSetShader(markerPS.Get(), nullptr, 0);
    context->VSSetConstantBuffers(1, 1, gateBuffer.GetAddressOf());
    context->PSSetConstantBuffers(1, 1, gateBuffer.GetAddressOf());
    context->OMSetBlendState(blend.Get(), nullptr, 0xffffffffu);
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
      context->UpdateSubresource(gateBuffer.Get(), 0, nullptr, &cb, 0, 0);
      context->Draw((128 + 1) * 2, 0);
    }
  }

  void Renderer::State::overlay(const Frame& f)
  {
    drawHud(f, width, height, pixels);
    const size_t w = static_cast<size_t>(width), h = static_cast<size_t>(height), row = w * 4;
    if (pixels.size() != w * h)
      throw std::runtime_error("HUD returned wrong BGRA dimensions");
    if (panels)
    {
      ui::begin_paint(pixels.data(), width, height);
      panels(f, pilot_jets ? &*pilot_jets : nullptr);
      ui::end_paint();
    }
    D3D11_MAPPED_SUBRESOURCE mapped{};
    check(context->Map(hud.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped), "upload premultiplied HUD");
    if (mapped.RowPitch == row)
      std::memcpy(mapped.pData, pixels.data(), row * h);
    else
      for (size_t y = 0; y < h; ++y)
        std::memcpy(static_cast<uint8_t*>(mapped.pData) + y * mapped.RowPitch, pixels.data() + y * w, row);
    context->Unmap(hud.Get(), 0);
    context->OMSetRenderTargets(1, hudTarget.GetAddressOf(), nullptr);
    context->OMSetDepthStencilState(zOff.Get(), 0);
    context->OMSetBlendState(premul.Get(), nullptr, 0xffffffffu);
    context->IASetInputLayout(nullptr);
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    context->VSSetShader(screenVS.Get(), nullptr, 0);
    context->PSSetShader(hudPS.Get(), nullptr, 0);
    context->PSSetShaderResources(0, 1, hudView.GetAddressOf());
    context->Draw(3, 0);
    ID3D11ShaderResourceView* none = nullptr;
    context->PSSetShaderResources(0, 1, &none);
  }

  void Renderer::State::capture(const Path& dest)
  {
    D3D11_TEXTURE2D_DESC td{};
    back->GetDesc(&td);
    td.Usage = D3D11_USAGE_STAGING;
    td.BindFlags = td.MiscFlags = 0;
    td.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    ComPtr<ID3D11Texture2D> readback;
    check(device->CreateTexture2D(&td, nullptr, readback.GetAddressOf()), "allocate capture readback");
    context->CopyResource(readback.Get(), back.Get());
    BITMAPINFOHEADER dib{};
    dib.biSize = sizeof(dib);
    dib.biWidth = width;
    dib.biHeight = -height;
    dib.biPlanes = 1;
    dib.biBitCount = 32;
    dib.biCompression = BI_RGB;
    dib.biSizeImage = byte_count(static_cast<size_t>(width) * static_cast<size_t>(height), 4);
    BITMAPFILEHEADER header{};
    header.bfType = 0x4d42;
    header.bfOffBits = sizeof(header) + sizeof(dib);
    header.bfSize = header.bfOffBits + dib.biSizeImage;
    std::ofstream out(dest, std::ios::binary | std::ios::trunc);
    out.write(reinterpret_cast<const char*>(&header), sizeof(header));
    out.write(reinterpret_cast<const char*>(&dib), sizeof(dib));
    if (!out)
      throw std::runtime_error("cannot write capture: " + dest.string());
    D3D11_MAPPED_SUBRESOURCE mapped{};
    check(context->Map(readback.Get(), 0, D3D11_MAP_READ, 0, &mapped), "read rendered backbuffer");
    const auto* first = static_cast<const char*>(mapped.pData);
    const UINT row = td.Width * 4;
    if (row == mapped.RowPitch)
      out.write(first, dib.biSizeImage);
    else
      for (UINT y = 0; y < td.Height && out; ++y)
        out.write(first + size_t(y) * mapped.RowPitch, row);
    context->Unmap(readback.Get(), 0);
    out.close();
    if (!out)
      throw std::runtime_error("incomplete capture: " + dest.string());
  }

  void Renderer::State::draw(const Frame& f, const Path& dest)
  {
    if (width <= 0 || height <= 0)
    {
      if (!dest.empty())
        throw std::runtime_error("cannot capture a minimized viewport");
      return;
    }
    const FrameCB cb = camera(f);
    gather(f, cb);
    if (debug.visible())
    {
      debug.build(
        f, {width, height, sceneWidth, sceneHeight, software, colorMS ? maxSamples : 1u, shadowSize, world.size() + moving.size(),
            models.size() + (animator ? animator->rigs() : 0), visible.transforms.size() + translucent.transforms.size(),
            visible.batches.size() + translucent.batches.size(), casters.batches.size()}
      );
    }
    context->UpdateSubresource(frameBuffer.Get(), 0, nullptr, &cb, 0, 0);
    context->VSSetConstantBuffers(0, 1, frameBuffer.GetAddressOf());
    context->PSSetConstantBuffers(0, 1, frameBuffer.GetAddressOf());
    lighting->bind(context.Get(), f.camera, f.seconds);
    const auto viewport = [&](float w, float h)
    {
      D3D11_VIEWPORT vp{0, 0, w, h, 0, 1};
      context->RSSetViewports(1, &vp);
    };
    ID3D11SamplerState* samplers[] = {sampler.Get(), shadowSampler.Get()};
    context->PSSetSamplers(0, 2, samplers);
    ID3D11ShaderResourceView* none = nullptr;
    context->PSSetShaderResources(1, 1, &none);
    context->OMSetRenderTargets(0, nullptr, shadowDepth.Get());
    context->ClearDepthStencilView(shadowDepth.Get(), D3D11_CLEAR_DEPTH, 1, 0);
    context->OMSetDepthStencilState(zWrite.Get(), 0);
    context->OMSetBlendState(nullptr, nullptr, 0xffffffffu);
    context->RSSetState(shadowRaster.Get());
    viewport(static_cast<float>(shadowSize), static_cast<float>(shadowSize));
    context->VSSetShader(shadowVS.Get(), nullptr, 0);
    geometry(casters, true);

    context->OMSetRenderTargets(1, sceneTarget.GetAddressOf(), depth.Get());
    context->ClearDepthStencilView(depth.Get(), D3D11_CLEAR_DEPTH, 1, 0);
    auto* scene_raster = debug.wireframe() ? wireRaster.Get() : raster.Get();
    context->RSSetState(scene_raster);
    viewport(static_cast<float>(sceneWidth), static_cast<float>(sceneHeight));
    context->VSSetShader(sceneVS.Get(), nullptr, 0);
    context->PSSetShader(scenePS.Get(), nullptr, 0);
    context->PSSetShaderResources(1, 1, shadowView.GetAddressOf());
    geometry(visible);

    // Fill only uncovered samples. Sky and geometry share camera basis, so no sky seams on roll/pitch.
    if (debug.wireframe())
      context->RSSetState(raster.Get());
    context->OMSetDepthStencilState(zRead.Get(), 0);
    context->IASetInputLayout(nullptr);
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    context->VSSetShader(screenVS.Get(), nullptr, 0);
    context->PSSetShader(skyPS.Get(), nullptr, 0);
    context->Draw(3, 0);
    if (debug.wireframe())
      context->RSSetState(scene_raster);
    context->VSSetShader(sceneVS.Get(), nullptr, 0);
    context->PSSetShader(scenePS.Get(), nullptr, 0);
    geometry(translucent, false, true);
    dust.update(f.seconds, f.sand);
    dust.update(f.seconds, f.actors);
    lighting->effects(context.Get(), f.camera, {cb.forward.x, cb.forward.y, cb.forward.z}, f.seconds, dust);
    if (debug.wireframe())
      context->RSSetState(raster.Get());
    if (!debug.hideHud())
      markers(f, Frustum(cb.vp));
    context->OMSetRenderTargets(0, nullptr, nullptr);
    if (colorMS)
      context->ResolveSubresource(back.Get(), 0, colorMS.Get(), 0, DXGI_FORMAT_B8G8R8A8_UNORM);
    if (colorSmall)
    {
      viewport(static_cast<float>(width), static_cast<float>(height));
      context->OMSetDepthStencilState(zOff.Get(), 0);
      context->OMSetBlendState(nullptr, nullptr, 0xffffffffu);
      context->OMSetRenderTargets(1, hudTarget.GetAddressOf(), nullptr);
      context->IASetInputLayout(nullptr);
      context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
      context->VSSetShader(screenVS.Get(), nullptr, 0);
      context->PSSetShader(stretchPS.Get(), nullptr, 0);
      context->PSSetSamplers(2, 1, stretchSampler.GetAddressOf());
      context->PSSetShaderResources(0, 1, smallView.GetAddressOf());
      context->Draw(3, 0);
    }
    ui::begin_input(width, height);
    if (!debug.hideHud())
      overlay(f);
    ui::end_input();
    if (debug.visible())
    {
      context->OMSetRenderTargets(1, hudTarget.GetAddressOf(), nullptr);
      debug.render();
    }
    if (!dest.empty())
    {
      context->OMSetRenderTargets(0, nullptr, nullptr);
      capture(dest);
    }
    check(swap->Present(1, 0), "present scene");
  }

  Renderer::Renderer(HWND__* window, const Path& data, int width, int height) : m_state(new State(window, data, width, height))
  {
  }

  Renderer::~Renderer()
  {
    m_state->context->ClearState();
    m_state->context->Flush();
    delete m_state;
  }

  void Renderer::resize(int width, int height)
  {
    m_state->resize(width, height);
  }

  void Renderer::setScene(const Scene& scene, const std::string& space)
  {
    m_state->set_scene(scene, space);
  }

  void Renderer::setModel(const std::string& key, const Scene& model)
  {
    m_state->models.insert_or_assign(key, m_state->upload(model));
  }

  void Renderer::setOverlay(Overlay overlay)
  {
    m_state->panels = std::move(overlay);
  }

  void Renderer::draw(const Frame& frame, const Path& capture)
  {
    m_state->draw(frame, capture);
  }
} // namespace sky
