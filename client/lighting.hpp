#pragma once
#include "animation.hpp"
#include "dust.hpp"
#ifdef __APPLE__
#import <Metal/Metal.h>
#else
#include <d3d11.h>
#include <wrl/client.h>
#endif
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace sky
{
  // Per-instance vertex stream, 16 bytes: R32G32_UINT then R32G32_FLOAT. The default is plain daylight.
  struct LightRef
  {
    uint32_t bake = 0;  // 1 + first baked colour of this instance, or 0
    uint32_t lamps = 0; // first lamp list entry << 8 | lamps
    float sun = 1;      // share of sunlight and sky ambient
    float glow = 0;     // the material's self illumination
  };

  // The sun, sky, lamps, baked light, smoke and lens flares the game's spaces were authored with,
  // from data/<space>.light. All light is summed in display space as the shipped shaders did.
  class Lighting
  {
  public:
#ifdef __APPLE__
    using Textures = std::function<id<MTLTexture>(const std::string& key)>;
    Lighting(id<MTLDevice> device, const Path& data, Textures textures);
#else
    using Textures = std::function<Microsoft::WRL::ComPtr<ID3D11ShaderResourceView>(const std::string& key)>;
    Lighting(ID3D11Device* device, const Path& data, Textures textures);
#endif
    ~Lighting();
    Lighting(const Lighting&) = delete;
    Lighting& operator=(const Lighting&) = delete;

    // Only unmodified placements retain their baked lighting.
    std::vector<LightRef> place(const Scene& scene);
    // Light for something that moves. Constant time, no allocation.
    LightRef actor(const std::string& model, Vec3 position) const;
    Vec3 sun() const; // unit direction towards it

    static const char* shader();
#ifdef __APPLE__
    // Assign to the scene pass's visibilityResultBuffer before creating the encoder.
    id<MTLBuffer> probe();
    void bind(id<MTLRenderCommandEncoder> encoder, Vec3 eye, float seconds);
    void effects(id<MTLRenderCommandEncoder> encoder, id<MTLCommandBuffer> commands, Vec3 eye, Vec3 forward, float seconds, const Dust& dust);
#else
    // Owns b2, s3, VS t3-t5 and PS t6.
    void bind(ID3D11DeviceContext* context, Vec3 eye, float seconds);
    // Smoke and dust, then flares. Needs the renderer's frame constants in b0 and its depth buffer bound;
    // leaves input layout, topology, shaders and blending changed.
    void effects(ID3D11DeviceContext* context, Vec3 eye, Vec3 forward, float seconds, const Dust& dust);
#endif

  private:
    struct State;
    std::unique_ptr<State> m_state;
  };
}
