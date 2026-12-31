#pragma once

namespace sky
{
  constexpr char scene_shader[] = R"MSL(
struct MeshVertex
{
  packed_float3 position, normal;
  float2 uv;
};

struct Placement
{
  float4 x, y, z;
  uint2 source;
  float2 level;
};

struct Material
{
  float4 paint, surface, dyes[3];
};

float3 place(float3 position, Placement t)
{
  float4 p = float4(position, 1);
  return float3(dot(p, t.x), dot(p, t.y), dot(p, t.z));
}

struct Lit
{
  float4 position [[position]];
  float3 world, normal;
  float2 uv;
  float4 light;
};

vertex Lit sceneVS(
  uint vid [[vertex_id]], uint iid [[instance_id]],
  device const MeshVertex* vertices [[buffer(0)]], device const Placement* placements [[buffer(1)]],
  constant FrameConstants& frame [[buffer(2)]], constant Material& mat [[buffer(3)]], LIGHT_VERTEX_ARGS)
{
  MeshVertex v = vertices[vid];
  Placement t = placements[iid];
  Lit out;
  out.world = place(v.position, t);
  out.uv = v.uv;
  float3 a = float3(t.x.x, t.y.x, t.z.x);
  if (mat.surface.w > 0)
  {
    out.world += (normalize(frame.rayRight.xyz) * v.normal.x + normalize(frame.rayUp.xyz) * v.normal.y) * length(a);
    out.normal = float3(0);
    out.light = float4(1, 1, 1, 0);
  }
  else
  {
    float3 b = float3(t.x.y, t.y.y, t.z.y), c = float3(t.x.z, t.y.z, t.z.z);
    float3 bc = cross(b, c);
    out.normal = (v.normal.x * bc + v.normal.y * cross(c, a) + v.normal.z * cross(a, b)) * (dot(a, bc) < 0 ? -1.f : 1.f);
    out.light = objectLight(vid, t.source, t.level, out.world, out.normal, env, lampData, lampList, bakedLight);
  }
  out.position = frame.viewProjection * float4(out.world, 1);
  return out;
}

struct DepthVertex
{
  float4 position [[position]];
  float2 uv;
};

vertex DepthVertex shadowVS(
  uint vid [[vertex_id]], uint iid [[instance_id]], device const MeshVertex* vertices [[buffer(0)]],
  device const Placement* placements [[buffer(1)]], constant FrameConstants& frame [[buffer(2)]])
{
  MeshVertex v = vertices[vid];
  return {frame.lightProjection * float4(place(v.position, placements[iid]), 1), v.uv};
}

fragment void shadowPS(DepthVertex v [[stage_in]], texture2d<float> diffuse [[texture(0)]], sampler wrap [[sampler(0)]])
{
  if (diffuse.sample(wrap, v.uv).a < 0.36f)
    discard_fragment();
}

float shadowAt(float3 world, float3 n, constant FrameConstants& frame, depth2d<float> sunDepth)
{
  float3 lp = (frame.lightProjection * float4(world + n * (frame.toSun.w * 56), 1)).xyz;
  float edge = max(abs(lp.x), abs(lp.y));
  if (edge >= 1 || lp.z <= 0 || lp.z >= 1)
    return 1;
  constexpr sampler compare(address::clamp_to_edge, filter::linear, compare_func::less_equal);
  float2 uv = lp.xy * float2(0.5f, -0.5f) + 0.5f;
  float t = frame.toSun.w * 0.78f, z = lp.z - 0.000035f;
  float s = sunDepth.sample_compare(compare, uv + float2(-t, -t), z);
  s += sunDepth.sample_compare(compare, uv + float2(t, -t), z);
  s += sunDepth.sample_compare(compare, uv + float2(-t, t), z);
  s += sunDepth.sample_compare(compare, uv + float2(t, t), z);
  return mix(s * 0.25f, 1.f, smoothstep(0.82f, 1.f, edge));
}

fragment float4 scenePS(
  Lit v [[stage_in]], constant FrameConstants& frame [[buffer(2)]], constant Material& mat [[buffer(3)]],
  texture2d<float> diffuse [[texture(0)]], depth2d<float> sunDepth [[texture(1)]], texture2d<float> mask [[texture(2)]],
  sampler wrap [[sampler(0)]], LIGHT_FRAGMENT_ARGS)
{
  float4 tex = diffuse.sample(wrap, v.uv);
  float3 delta = v.world - frame.eyeTime.xyz;
  float dist = max(length(delta), 0.001f);
  if (mat.surface.y > 0)
  {
    float intensity = (mat.surface.x > 0 ? tex.a : 1.f) * mat.paint.a * (1 - hazeAt(dist, v.light.a, env));
    return float4(tex.rgb * mat.paint.rgb * intensity, 0);
  }
  if (mat.surface.x > 0 && tex.a < 0.36f)
    discard_fragment();
  if (mat.surface.z > 0)
  {
    float3 w = mask.sample(wrap, v.uv).rgb;
    float total = w.r + w.g + w.b;
    float3 tint = (max(0.f, 1 - total) + w.r * mat.dyes[0].rgb + w.g * mat.dyes[1].rgb + w.b * mat.dyes[2].rgb) / max(1.f, total);
    tex.rgb *= select(pow((tint + 0.055f) / 1.055f, float3(2.4f)), tint / 12.92f, tint <= 0.04045f);
  }
  float3 rd = delta / dist;
  float3 n = v.normal;
  if (dot(n, n) < 1e-12f)
    n = cross(dfdy(v.world), dfdx(v.world));
  n *= rsqrt(max(dot(n, n), 1e-12f));
  if (dot(n, rd) > 0)
    n = -n;
  float direct = v.light.a > 0 ? saturate(dot(n, frame.toSun.xyz)) : 0.f;
  if (direct > 0)
    direct *= shadowAt(v.world, n, frame, sunDepth);
  float3 rgb = mat.paint.rgb * tex.rgb * surfaceLight(v.light, direct, env);
  return float4(haze(rgb, rd, dist, v.light.a, env, domeRamp), mat.paint.a);
}

struct Screen
{
  float4 position [[position]];
  float2 ndc;
};

vertex Screen screenVS(uint vid [[vertex_id]])
{
  float2 uv = float2((vid << 1) & 2, vid & 2);
  float2 ndc = uv * float2(2, -2) + float2(-1, 1);
  return {float4(ndc, 1, 1), ndc};
}

fragment float4 skyPS(Screen v [[stage_in]], constant FrameConstants& frame [[buffer(2)]], LIGHT_FRAGMENT_ARGS)
{
  float3 rd = normalize(frame.rayForward.xyz + frame.rayRight.xyz * v.ndc.x + frame.rayUp.xyz * v.ndc.y);
  return float4(fromDisplay(domeColour(rd, env, domeRamp)), 1);
}

fragment float4 hudPS(Screen v [[stage_in]], texture2d<float, access::read> hud [[texture(0)]])
{
  return hud.read(uint2(v.position.xy));
}

struct Marker
{
  float4 position [[position]];
  float2 polar;
};

vertex Marker markerVS(uint vid [[vertex_id]], constant FrameConstants& frame [[buffer(2)]], constant Material& mat [[buffer(3)]])
{
  float turn = float(vid / 2) / 128.f, angle = turn * 6.283185307f;
  float band = float(vid & 1);
  float thickness = clamp(length(mat.paint.xyz - frame.eyeTime.xyz) * 0.0018f, 0.45f, 1.45f) * (0.70f + 0.30f * mat.surface.w);
  float3 axis = cos(angle) * mat.surface.xyz + float3(0, sin(angle), 0);
  float3 world = mat.paint.xyz + axis * (mat.paint.w + (band - 0.5f) * thickness * 2);
  return {frame.viewProjection * float4(world, 1), float2(turn, band)};
}

fragment float4 markerPS(Marker v [[stage_in]], constant FrameConstants& frame [[buffer(2)]], constant Material& mat [[buffer(3)]])
{
  float tick = fract(v.polar.x * 24.f);
  float core = 1 - smoothstep(0.23f, 0.32f, abs(v.polar.y - 0.5f));
  float wide = (1 - smoothstep(0.43f, 0.5f, abs(v.polar.y - 0.5f))) * (1 - smoothstep(0.13f, 0.17f, tick));
  float active = mat.surface.w;
  float pulse = smoothstep(0.89f, 0.99f, fract(v.polar.x - frame.eyeTime.w * 0.17f));
  float3 color = mix(float3(0.13f, 0.71f, 0.77f), float3(1, 0.59f, 0.12f), active);
  color = mix(color, float3(1, 0.93f, 0.69f), wide * 0.6f + pulse * active * 0.36f);
  return float4(color, max(core, wide) * mix(0.50f, 0.92f, active));
}
)MSL";
}
