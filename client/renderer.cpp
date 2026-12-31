#include "renderer_scene.hpp"

#include "dds.hpp"
#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <dxgi1_2.h>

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
    void check(HRESULT hr, const char* operation)
    {
      if (FAILED(hr))
      {
        char code[16]{};
        std::snprintf(code, sizeof(code), "0x%08lx", static_cast<unsigned long>(hr));
        throw std::runtime_error(std::string(operation) + ": " + code);
      }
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
      return dds::resolve(root, key, Path(std::move(decoded)));
    }

    DXGI_FORMAT diffuse_format(dds::Format format, bool weights)
    {
      switch (format)
      {
        case dds::Format::bc1:
          return weights ? DXGI_FORMAT_BC1_UNORM : DXGI_FORMAT_BC1_UNORM_SRGB;
        case dds::Format::bc2:
          return weights ? DXGI_FORMAT_BC2_UNORM : DXGI_FORMAT_BC2_UNORM_SRGB;
        case dds::Format::bc3:
          return weights ? DXGI_FORMAT_BC3_UNORM : DXGI_FORMAT_BC3_UNORM_SRGB;
        case dds::Format::bgra:
          return weights ? DXGI_FORMAT_B8G8R8A8_UNORM : DXGI_FORMAT_B8G8R8A8_UNORM_SRGB;
        case dds::Format::bgrx:
          return weights ? DXGI_FORMAT_B8G8R8X8_UNORM : DXGI_FORMAT_B8G8R8X8_UNORM_SRGB;
        case dds::Format::rgba:
          return weights ? DXGI_FORMAT_R8G8B8A8_UNORM : DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
      }
      return DXGI_FORMAT_UNKNOWN;
    }

    Texture load_dds(ID3D11Device* device, const Path& path, bool weights)
    {
      const auto d = dds::load(path);
      std::array<D3D11_SUBRESOURCE_DATA, dds::maxLevels> initial;
      for (UINT i = 0; i < d.count; ++i)
      {
        const auto& mip = d.levels[i];
        initial[i] = {d.pixels.get() + mip.offset, mip.pitch, 0};
      }
      return image(device, d.levels[0].width, d.levels[0].height, diffuse_format(d.format, weights), initial.data(), d.count, d.useAlpha);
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
  } // namespace

  struct Renderer::State : RenderScene
  {
    HWND window;
    int sceneWidth = 0, sceneHeight = 0;
    bool software = false;
    UINT maxSamples = 1;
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

    State(HWND hwnd, const Path& data, int w, int h);
    void create_pipeline();
    void resize(int w, int h);
    void geometry(const Pass& p, bool shadow = false, bool sorted_blend = false);
    void markers(const Frame& f, const Frustum& frustum);
    void overlay(const Frame& f);
    void capture(const Path& dest);
    void draw(const Frame& f, const Path& dest);
  };

  Renderer::State::State(HWND hwnd, const Path& data, int w, int h)
      : RenderScene(std::filesystem::canonical(data) / L"textures"), window(hwnd)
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

  Texture RenderScene::read_texture(const std::string& key, bool weights)
  {
    return load_dds(device.Get(), texture_path(texturesRoot, key), weights);
  }

  VertexBuffer RenderScene::vertex_buffer(size_t count, const Vertex* initial)
  {
    return make_buffer(
      device.Get(), byte_count(count, sizeof(Vertex)), D3D11_BIND_VERTEX_BUFFER, initial ? D3D11_USAGE_IMMUTABLE : D3D11_USAGE_DYNAMIC, initial
    );
  }

  Buffer RenderScene::index_buffer(std::span<const uint32_t> indices)
  {
    return make_buffer(
      device.Get(), byte_count(indices.size(), sizeof(uint32_t)), D3D11_BIND_INDEX_BUFFER, D3D11_USAGE_IMMUTABLE, indices.data()
    );
  }

  void RenderScene::material_buffer(MaterialBuffer& buffer, const DrawCB& cb, bool dynamic)
  {
    if (!buffer)
      buffer = make_buffer(device.Get(), sizeof(cb), D3D11_BIND_CONSTANT_BUFFER, dynamic ? D3D11_USAGE_DEFAULT : D3D11_USAGE_IMMUTABLE, &cb);
    else
      context->UpdateSubresource(buffer.Get(), 0, nullptr, &cb, 0, 0);
  }

  template<class Fill>
  void RenderScene::stream(const VertexBuffer& buffer, Fill fill)
  {
    D3D11_MAPPED_SUBRESOURCE mapped{};
    check(context->Map(buffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped), "stream animated pose");
    fill(static_cast<Vertex*>(mapped.pData));
    context->Unmap(buffer.Get(), 0);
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
    gates(f, frustum, [&](const DrawCB& cb)
    {
      context->UpdateSubresource(gateBuffer.Get(), 0, nullptr, &cb, 0, 0);
      context->Draw((128 + 1) * 2, 0);
    });
  }

  void Renderer::State::overlay(const Frame& f)
  {
    paint(f);
    const size_t w = static_cast<size_t>(width), h = static_cast<size_t>(height), row = w * 4;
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
    const FrameCB cb = prepare(f, sceneWidth, sceneHeight, software, colorMS ? maxSamples : 1u);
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
