#include "mac_texture.hpp"
#include "dds.hpp"

#import <Foundation/Foundation.h>

namespace sky
{
  namespace
  {
    Path texture_path(const Path& root, const std::string& key)
    {
      if (key.size() > 32767)
        throw std::runtime_error("invalid DDS key length");
      if (![[NSString alloc] initWithBytesNoCopy:const_cast<char*>(key.data())
                                         length:key.size()
                                       encoding:NSUTF8StringEncoding
                                   freeWhenDone:NO])
        throw std::runtime_error("invalid UTF-8 DDS key");
      return dds::resolve(root, key, Path(key));
    }

    MTLPixelFormat diffuse_format(dds::Format format, bool mask)
    {
      switch (format)
      {
        case dds::Format::bc1:
          return mask ? MTLPixelFormatBC1_RGBA : MTLPixelFormatBC1_RGBA_sRGB;
        case dds::Format::bc2:
          return mask ? MTLPixelFormatBC2_RGBA : MTLPixelFormatBC2_RGBA_sRGB;
        case dds::Format::bc3:
          return mask ? MTLPixelFormatBC3_RGBA : MTLPixelFormatBC3_RGBA_sRGB;
        case dds::Format::bgra:
        case dds::Format::bgrx:
          return mask ? MTLPixelFormatBGRA8Unorm : MTLPixelFormatBGRA8Unorm_sRGB;
        case dds::Format::rgba:
          return mask ? MTLPixelFormatRGBA8Unorm : MTLPixelFormatRGBA8Unorm_sRGB;
      }
    }

    id<MTLTexture> make_texture(id<MTLDevice> device, dds::Format format, bool mask, const dds::Level& base, uint32_t count)
    {
      MTLTextureDescriptor* desc = [[MTLTextureDescriptor alloc] init];
      desc.pixelFormat = diffuse_format(format, mask);
      desc.width = base.width;
      desc.height = base.height;
      desc.mipmapLevelCount = count;
      desc.storageMode = MTLStorageModeShared;
      desc.usage = MTLTextureUsageShaderRead;
      if (format == dds::Format::bgrx)
        desc.swizzle = MTLTextureSwizzleChannelsMake(MTLTextureSwizzleRed, MTLTextureSwizzleGreen, MTLTextureSwizzleBlue, MTLTextureSwizzleOne);
      id<MTLTexture> texture = [device newTextureWithDescriptor:desc];
      if (!texture)
        throw std::runtime_error("cannot create diffuse texture");
      return texture;
    }
  }

  MetalTexture load_texture(id<MTLDevice> device, const Path& root, const std::string& key, bool mask)
  {
    if (key.empty())
    {
      const uint32_t white = 0xffffffffu;
      id<MTLTexture> texture = make_texture(device, dds::Format::rgba, mask, {1, 1, 4, 0}, 1);
      [texture replaceRegion:MTLRegionMake2D(0, 0, 1, 1) mipmapLevel:0 withBytes:&white bytesPerRow:4];
      return {texture, false};
    }
    const auto d = dds::load(texture_path(root, key));
    id<MTLTexture> texture = make_texture(device, d.format, mask, d.levels[0], d.count);
    for (uint32_t i = 0; i < d.count; ++i)
    {
      const auto& mip = d.levels[i];
      auto* src = d.pixels.get() + mip.offset;
      uint32_t pitch = mip.pitch;
      // Metal row strides must be whole pixels. Legacy DDS top levels may have arbitrary padding.
      if (pitch % 4 != 0 || pitch >= 32768 * 4)
      {
        pitch = mip.width * 4;
        for (uint32_t y = 1; y < mip.height; ++y)
          std::memmove(src + size_t(y) * pitch, src + size_t(y) * mip.pitch, pitch);
      }
      [texture replaceRegion:MTLRegionMake2D(0, 0, mip.width, mip.height) mipmapLevel:i withBytes:src bytesPerRow:pitch];
    }
    return {texture, d.useAlpha};
  }
}
