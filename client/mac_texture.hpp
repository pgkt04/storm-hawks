#pragma once
#include "runtime.hpp"
#import <Metal/Metal.h>

namespace sky
{
  struct MetalTexture
  {
    id<MTLTexture> texture;
    bool useAlpha;
  };

  MetalTexture load_texture(id<MTLDevice> device, const Path& root, const std::string& key, bool mask = false);
}
