#include "mac_lighting.hpp"
#include "lighting.hpp"
#include <stdexcept>

namespace sky
{
  const char* Lighting::shader()
  {
    return R"MSL(
#include <metal_stdlib>
using namespace metal;

struct FrameConstants
{
  float4x4 viewProjection, lightProjection;
  float4 eyeTime, rayRight, rayUp, rayForward, toSun;
};

struct Environment
{
  float4 sunWay, sunColour, skyShade, domeShape, interior, domeEdge;
};

#define LIGHT_VERTEX_ARGS constant Environment& env [[buffer(10)]], device const float4* lampData [[buffer(11)]], device const uint* lampList [[buffer(12)]], device const uchar4* bakedLight [[buffer(13)]]
#define LIGHT_FRAGMENT_ARGS constant Environment& env [[buffer(10)]], texture2d<float> domeRamp [[texture(6)]]

constexpr sampler lightSampler(address::clamp_to_edge, filter::linear, mip_filter::linear);

float3 fromDisplay(float3 c)
{
  c = saturate(c);
  return select(pow((c + 0.055f) / 1.055f, float3(2.4f)), c / 12.92f, c <= 0.04045f);
}

float4 objectLight(
  uint index, uint2 source, float2 strength, float3 p, float3 n, constant Environment& env,
  device const float4* lampData, device const uint* lampList, device const uchar4* bakedLight
)
{
  float3 sum = 0;
  if (source.x)
    sum = float3(bakedLight[source.x - 1 + index].rgb) / 255.0f;
  n *= rsqrt(max(dot(n, n), 1e-20f));
  uint first = source.y >> 8, end = first + (source.y & 255u);
  for (uint i = first; i < end; ++i)
  {
    uint k = lampList[i] * 3;
    float4 at = lampData[k], colour = lampData[k + 1], way = lampData[k + 2];
    float3 to = at.xyz - p;
    float d = max(length(to), 1e-4f);
    to /= d;
    float reach = saturate((at.w - d) * colour.w), facing = dot(to, n);
    if (way.w >= -1)
    {
      reach *= saturate((dot(way.xyz, to) - way.w) / (1 - way.w));
      facing = dot(way.xyz, n);
    }
    if (way.w < -2.5f)
      reach *= env.sunWay.w;
    sum += colour.rgb * (reach * saturate(facing));
  }
  sum = mix(sum * env.interior.w + env.interior.rgb, sum, strength.x);
  return float4(sum + strength.y, strength.x);
}

float3 surfaceLight(float4 light, float direct, constant Environment& env)
{
  return fromDisplay(light.rgb + light.w * (env.skyShade.rgb + env.sunColour.rgb * direct));
}

float3 domeColour(float3 ray, constant Environment& env, texture2d<float> domeRamp)
{
  float ahead = saturate(dot(ray, env.sunWay.xyz));
  float edge = (1 - abs(ray.y)) * (1 - abs(env.sunWay.y)) * env.domeEdge.x;
  float more = saturate(ahead * (edge + env.sunWay.y * ray.y * env.domeShape.w) + env.domeShape.y);
  float scatter = (pow(max(ahead, 1e-4f), env.domeShape.z) + more) * env.domeShape.x;
  float3 base = domeRamp.sample(lightSampler, float2(1 - ray.y, 0.25f), level(0)).rgb;
  return base + base * domeRamp.sample(lightSampler, float2(scatter, 0.75f), level(0)).rgb;
}

float hazeAt(float dist, float daylight, constant Environment& env)
{
  return saturate(dist * env.sunColour.w) * max(daylight, env.skyShade.w);
}

float3 haze(float3 rgb, float3 ray, float dist, float daylight, constant Environment& env, texture2d<float> domeRamp)
{
  float amount = hazeAt(dist, daylight, env);
  float2 horizon = ray.xz * rsqrt(max(dot(ray.xz, ray.xz), 1e-8f));
  float3 distant = fromDisplay(domeColour(float3(horizon.x, 0, horizon.y), env, domeRamp));
  float3 mixed = mix(sqrt(max(rgb, 0.0f)), sqrt(distant), amount);
  return mixed * mixed;
}
)MSL";
  }

  namespace
  {
    constexpr char sprites[] = R"MSL(
struct Item
{
  packed_float3 sortKey;
  packed_float4 at, colour, shape;
};

struct Pixel
{
  float4 clipPos [[position]];
  float2 uv;
  float4 colour;
};

vertex Pixel spriteVS(
  uint corner [[vertex_id]], uint instance [[instance_id]], constant FrameConstants& frame [[buffer(2)]],
  device const Item* items [[buffer(14)]]
)
{
  float4 at = items[instance].at, shape = items[instance].shape;
  Pixel o;
  float2 c = float2(corner & 1u, corner >> 1) * 2 - 1;
  o.uv = float2(shape.y + (c.x * 0.5f + 0.5f) * shape.z, 0.5f - c.y * 0.5f);
  o.colour = items[instance].colour;
  float si = sin(shape.x), co = cos(shape.x);
  c = float2(c.x * co - c.y * si, c.x * si + c.y * co) * at.w;
  if (shape.w < 0.5f)
  {
    float3 p = at.xyz + normalize(frame.rayRight.xyz) * c.x + normalize(frame.rayUp.xyz) * c.y;
    o.clipPos = frame.viewProjection * float4(p, 1);
    return o;
  }
  c.x *= length(frame.rayUp.xyz) / length(frame.rayRight.xyz);
  if (shape.w < 1.5f)
  {
    o.clipPos = frame.viewProjection * float4(at.xyz, 1);
    o.clipPos.xy += c * o.clipPos.w;
    return o;
  }
  float4 away = frame.viewProjection * float4(at.xyz, 0);
  o.clipPos = float4(away.xy / away.w * (shape.w - 3) + c, 1, 1);
  return o;
}

fragment float4 smokePS(Pixel v [[stage_in]], texture2d<float> image [[texture(7)]])
{
  float4 t = image.sample(lightSampler, v.uv);
  return float4(t.rgb * fromDisplay(v.colour.rgb), t.a * v.colour.a);
}

fragment float4 flarePS(Pixel v [[stage_in]], texture2d<float> image [[texture(7)]])
{
  float3 t = sqrt(image.sample(lightSampler, v.uv).rgb) * v.colour.rgb * (2 * v.colour.a);
  return float4(t * t, 0);
}
)MSL";
  }

  void MetalLighting::pipeline(id<MTLDevice> device)
  {
    NSString* source = [NSString stringWithFormat:@"%s%s", Lighting::shader(), sprites];
    NSError* error = nil;
    id<MTLLibrary> library = [device newLibraryWithSource:source options:nil error:&error];
    if (!library)
      throw std::runtime_error(error.localizedDescription.UTF8String);
    MTLRenderPipelineDescriptor* desc = [MTLRenderPipelineDescriptor new];
    desc.rasterSampleCount = 4;
    desc.depthAttachmentPixelFormat = MTLPixelFormatDepth32Float;
    desc.vertexFunction = [library newFunctionWithName:@"spriteVS"];
    MTLRenderPipelineColorAttachmentDescriptor* target = desc.colorAttachments[0];
    target.pixelFormat = MTLPixelFormatBGRA8Unorm_sRGB;
    const auto build = [&]()
    {
      NSError* failure = nil;
      id<MTLRenderPipelineState> state = [device newRenderPipelineStateWithDescriptor:desc error:&failure];
      if (!state)
        throw std::runtime_error(failure.localizedDescription.UTF8String);
      return state;
    };
    target.writeMask = MTLColorWriteMaskNone;
    hidden = build();
    target.writeMask = MTLColorWriteMaskRed | MTLColorWriteMaskGreen | MTLColorWriteMaskBlue;
    target.blendingEnabled = YES;
    target.sourceRGBBlendFactor = MTLBlendFactorSourceAlpha;
    target.destinationRGBBlendFactor = MTLBlendFactorOneMinusSourceAlpha;
    desc.fragmentFunction = [library newFunctionWithName:@"smokePS"];
    smoke = build();
    target.sourceRGBBlendFactor = MTLBlendFactorOne;
    target.destinationRGBBlendFactor = MTLBlendFactorOne;
    desc.fragmentFunction = [library newFunctionWithName:@"flarePS"];
    flare = build();

    MTLDepthStencilDescriptor* depth = [MTLDepthStencilDescriptor new];
    depth.depthCompareFunction = MTLCompareFunctionLessEqual;
    tested = [device newDepthStencilStateWithDescriptor:depth];
    depth.depthCompareFunction = MTLCompareFunctionAlways;
    over = [device newDepthStencilStateWithDescriptor:depth];
    probe = [device newBufferWithLength:sizeof(uint64_t) options:MTLResourceStorageModeShared];
    if (!tested || !over || !probe)
      throw std::runtime_error("Could not create Metal lighting depth states and sun probe");
  }

  void MetalLighting::upload(
    std::span<const std::array<float, 4>> records, std::span<const uint32_t> indices, std::span<const uint32_t> colours,
    const uint8_t* gradient
  )
  {
    id<MTLDevice> device = probe.device;
    id<MTLBuffer> empty = nil;
    const auto buffer = [&](auto data)
    {
      if (!data.empty())
        return [device newBufferWithBytes:data.data() length:data.size_bytes() options:MTLResourceStorageModeShared];
      if (!empty)
        empty = [device newBufferWithLength:16 options:MTLResourceStorageModeShared];
      return empty;
    };
    lamps = buffer(records);
    lists = buffer(indices);
    bake = buffer(colours);
    MTLTextureDescriptor* desc = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
                                                                                  width:256
                                                                                 height:2
                                                                              mipmapped:NO];
    desc.storageMode = MTLStorageModeShared;
    desc.usage = MTLTextureUsageShaderRead;
    ramp = [device newTextureWithDescriptor:desc];
    if (!lamps || !lists || !bake || !ramp)
      throw std::runtime_error("Could not allocate Metal lighting data");
    [ramp replaceRegion:MTLRegionMake2D(0, 0, 256, 2) mipmapLevel:0 withBytes:gradient bytesPerRow:256 * 4];
  }
}
