#pragma once
#include "runtime.hpp"

#include <algorithm>
#include <bit>
#include <cstring>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <utility>

namespace sky::dds
{
  inline Path resolve(const Path& root, const std::string& key, const Path& relative)
  {
    const auto ext = relative.extension().native();
    if (relative.empty() || relative.has_root_path() || key.find_first_of("\\:*?\"<>|") != std::string::npos ||
        key.find('\0') != std::string::npos || ext.size() != 4 || (ext[1] != 'd' && ext[1] != 'D') ||
        (ext[2] != 'd' && ext[2] != 'D') || (ext[3] != 's' && ext[3] != 'S'))
      throw std::runtime_error("invalid DDS key: " + key);
    for (const auto& part : relative)
      if (part.empty() || part == "." || part == ".." || part.native().back() == '.' || part.native().back() == ' ')
        throw std::runtime_error("invalid DDS component: " + key);
    const Path resolved = std::filesystem::canonical(root / relative);
    const Path inside = resolved.lexically_relative(root);
    if (inside.empty() || inside.has_root_path() || *inside.begin() == "..")
      throw std::runtime_error("DDS outside texture packet: " + key);
    return resolved;
  }

  enum class Format
  {
    bc1,
    bc2,
    bc3,
    rgba,
    bgra,
    bgrx
  };

  struct Level
  {
    uint32_t width, height, pitch;
    size_t offset;
  };

  constexpr uint32_t maxSize = 8192;
  constexpr size_t maxLevels = std::bit_width(maxSize);

  struct Image
  {
    Format format;
    bool useAlpha;
    uint32_t count;
    std::array<Level, maxLevels> levels;
    std::unique_ptr<uint8_t[]> pixels;
  };

  inline uint32_t word(const uint8_t* p)
  {
    uint32_t v;
    std::memcpy(&v, p, sizeof(v));
    return v;
  }

  constexpr uint32_t fourcc(char a, char b, char c, char d)
  {
    return uint32_t(a) | (uint32_t(b) << 8) | (uint32_t(c) << 16) | (uint32_t(d) << 24);
  }

  // A constant zero alpha plane on a legacy diffuse map is a spare channel, not a cutout.
  inline bool uses_alpha(Format format, const Level& level, const uint8_t* src)
  {
    bool ink = false, hole = false;
    if (format == Format::bgrx)
      return false;
    if (format == Format::rgba || format == Format::bgra)
    {
      for (uint32_t y = 0; y < level.height; ++y)
        for (uint32_t x = 0; x < level.width; ++x)
        {
          const auto a = src[size_t(y) * level.pitch + x * 4 + 3];
          ink |= a != 0;
          hole |= a != 255;
          if (ink && hole)
            return true;
        }
      return false;
    }
    const size_t length = size_t(level.pitch) * ((level.height + 3) / 4);
    if (format == Format::bc1)
    {
      for (size_t j = 0; j < length; j += 8)
      {
        const uint32_t pair = word(src + j), selectors = word(src + j + 4);
        if ((pair & 65535) <= (pair >> 16) && (selectors & (selectors >> 1) & 0x55555555u) != 0)
          return true;
      }
      return false;
    }
    for (size_t j = 0; j < length; j += 16)
    {
      if (format == Format::bc2)
      {
        const uint32_t a = word(src + j), b = word(src + j + 4);
        ink |= (a | b) != 0;
        hole |= (a & b) != 0xffffffffu;
      }
      else
      {
        const uint8_t* b = src + j;
        const uint32_t x = b[0], y = b[1];
        std::array<uint32_t, 8> a{x, y, 0, 0, 0, 0, 0, 255};
        const uint32_t div = x > y ? 7u : 5u;
        for (uint32_t k = 1; k < div; ++k)
          a[k + 1] = ((div - k) * x + k * y) / div;
        uint64_t indices = 0;
        std::memcpy(&indices, b + 2, 6);
        for (int k = 0; k < 16 && !(ink && hole); ++k, indices >>= 3)
        {
          const uint32_t value = a[indices & 7];
          ink |= value != 0;
          hole |= value != 255;
        }
      }
      if (ink && hole)
        return true;
    }
    return false;
  }

  inline Image load(const Path& path)
  {
    auto bad = [&](const char* msg)
    {
      throw std::runtime_error(path.string() + ": " + msg);
    };
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    const auto length = file.tellg();
    if (!file || length < 128 || length > 128 * 1024 * 1024)
      bad("invalid DDS length");
    file.seekg(0);
    const size_t size = static_cast<size_t>(length);
    auto bytes = std::make_unique_for_overwrite<uint8_t[]>(size);
    if (!file.read(reinterpret_cast<char*>(bytes.get()), static_cast<std::streamsize>(size)))
      bad("short DDS");
    const auto field = [&](size_t pos)
    {
      return word(bytes.get() + pos);
    };
    if (field(0) != fourcc('D', 'D', 'S', ' ') || field(4) != 124 || field(76) != 32)
      bad("invalid DDS header");
    Image image{};
    uint32_t w = field(16), h = field(12);
    image.count = std::max(1u, field(28));
    if (!w || !h || std::max(w, h) > maxSize || image.count > static_cast<uint32_t>(std::bit_width(std::max(w, h))) ||
        field(24) > 1 || (field(112) & 0x20fe00u))
      bad("unsupported DDS dimensions");
    const uint32_t flags = field(80), code = field(84);
    uint32_t bits = field(88);
    std::array<uint32_t, 4> mask = {field(92), field(96), field(100), field(104)};
    bool expand = false, lum = false;
    size_t pos = 128;
    if (flags & 4u)
    {
      switch (code)
      {
        case fourcc('D', 'X', 'T', '1'):
          image.format = Format::bc1;
          break;
        case fourcc('D', 'X', 'T', '3'):
          image.format = Format::bc2;
          break;
        case fourcc('D', 'X', 'T', '5'):
          image.format = Format::bc3;
          break;
        case fourcc('D', 'X', '1', '0'):
          if (size < 148 || field(132) != 3 || field(136) & 4 || field(140) != 1)
            bad("unsupported DDS DX10 resource");
          pos = 148;
          bits = 32;
          // DXGI unorm and sRGB pairs; the material decides the sampling colour space.
          switch (field(128))
          {
            case 71:
            case 72:
              image.format = Format::bc1;
              break;
            case 74:
            case 75:
              image.format = Format::bc2;
              break;
            case 77:
            case 78:
              image.format = Format::bc3;
              break;
            case 28:
            case 29:
              image.format = Format::rgba;
              break;
            case 87:
            case 91:
              image.format = Format::bgra;
              break;
            case 88:
            case 93:
              image.format = Format::bgrx;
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
      uint32_t used = 0;
      for (uint32_t m : mask)
        if (m)
        {
          const uint32_t shifted = m >> std::countr_zero(m);
          if ((used & m) || (shifted & (shifted + 1)) || (bits < 32 && (m >> bits)))
            bad("invalid DDS channel masks");
          used |= m;
        }
      if (!mask[0] || (!lum && (!mask[1] || !mask[2])))
        bad("missing DDS color mask");
      if (bits == 32 && mask[0] == 0xff0000 && mask[1] == 0xff00 && mask[2] == 0xff && (mask[3] == 0xff000000 || !mask[3]))
        image.format = mask[3] ? Format::bgra : Format::bgrx;
      else
      {
        image.format = Format::rgba;
        expand = bits != 32 || mask != std::array<uint32_t, 4>{0xff, 0xff00, 0xff0000, 0xff000000};
      }
    }

    const uint32_t block = image.format == Format::bc1 ? 8u : (image.format == Format::bc2 || image.format == Format::bc3) ? 16u : 0u;
    bool aligned = false;
    if (!block)
    {
      // Legacy writers DWORD-align lower mips. An aligned top pitch alone cannot distinguish them.
      uint64_t tight = 0, padded = 0;
      size_t expanded = 0;
      uint32_t mw = w, mh = h;
      for (uint32_t i = 0; i < image.count; ++i)
      {
        const uint32_t raw = mw * (bits / 8), row = !i && (field(8) & 8u) ? field(20) : raw;
        if (row < raw)
          bad("invalid DDS row pitch");
        tight += uint64_t(row) * mh;
        padded += uint64_t(i ? (row + 3u) & ~3u : row) * mh;
        expanded += size_t(mw) * mh * 4;
        mw = std::max(mw / 2, 1u);
        mh = std::max(mh / 2, 1u);
      }
      if (size - pos != tight && size - pos != padded)
        bad("DDS pitch/mip length mismatch");
      aligned = size - pos != tight;
      if (expand)
        image.pixels = std::make_unique_for_overwrite<uint8_t[]>(expanded);
    }
    size_t dest = 0;
    for (uint32_t i = 0; i < image.count; ++i)
    {
      uint32_t pitch = block ? ((w + 3) / 4) * block : w * (bits / 8);
      const uint32_t rows = block ? (h + 3) / 4 : h;
      if (!block && !i && (field(8) & 8u))
        pitch = field(20);
      else if (i && aligned)
        pitch = (pitch + 3u) & ~3u;
      if (pitch > (size - pos) / rows)
        bad("truncated DDS mip chain");
      const uint8_t* src = bytes.get() + pos;
      if (expand)
      {
        image.levels[i] = {w, h, w * 4, dest};
        bool ink = false, hole = false;
        for (uint32_t y = 0; y < h; ++y)
          for (uint32_t x = 0; x < w; ++x)
          {
            uint32_t px = 0;
            std::memcpy(&px, src + size_t(y) * pitch + x * (bits / 8), bits / 8);
            auto ch = [&](uint32_t m) -> uint8_t
            {
              const int s = std::countr_zero(m);
              const uint32_t max = m >> s;
              return static_cast<uint8_t>((uint64_t((px & m) >> s) * 255 + max / 2) / max);
            };
            uint8_t* p = image.pixels.get() + dest;
            p[0] = ch(mask[0]);
            p[1] = lum ? p[0] : ch(mask[1]);
            p[2] = lum ? p[0] : ch(mask[2]);
            p[3] = mask[3] ? ch(mask[3]) : 255;
            ink |= p[3] != 0;
            hole |= p[3] != 255;
            dest += 4;
          }
        if (!i)
          image.useAlpha = ink && hole;
      }
      else
      {
        image.levels[i] = {w, h, pitch, pos};
        if (!i)
          image.useAlpha = uses_alpha(image.format, image.levels[i], src);
      }
      pos += size_t(rows) * pitch;
      w = std::max(1u, w / 2);
      h = std::max(1u, h / 2);
    }
    if (pos != size)
      bad("trailing DDS payload");
    if (!expand)
      image.pixels = std::move(bytes);
    return image;
  }
}
