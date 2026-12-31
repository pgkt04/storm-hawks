#pragma once
#import <Metal/Metal.h>
#include <array>
#include <cstdint>
#include <span>

namespace sky
{
  struct MetalLighting
  {
    id<MTLBuffer> lamps, lists, bake, probe;
    id<MTLTexture> ramp;
    id<MTLRenderPipelineState> smoke, flare, hidden;
    id<MTLDepthStencilState> tested, over;

    void pipeline(id<MTLDevice> device);
    void upload(
      std::span<const std::array<float, 4>> records, std::span<const uint32_t> indices, std::span<const uint32_t> colours,
      const uint8_t* gradient
    );
  };
}
