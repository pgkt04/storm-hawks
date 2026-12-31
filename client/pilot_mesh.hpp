#pragma once
#include "animation.hpp"
#include <algorithm>
#include <deque>

namespace sky
{
  struct PilotMesh
  {
    std::vector<SkinPiece> pieces;
  };

  struct PilotRig
  {
    bool female;
    const std::unordered_map<std::string, uint32_t>& joints;
    std::span<const SkinPiece> pieces;
    std::deque<SkinMaterial>& materials;
    std::span<const SkinPiece> vendor;

    uint32_t tint(uint32_t sourceMaterial, int palette, uint32_t neutralArgb) const
    {
      auto paint = materials.at(sourceMaterial);
      paint.pigment = palette;
      paint.neutral = neutralArgb;
      materials.push_back(std::move(paint));
      return static_cast<uint32_t>(materials.size() - 1);
    }

    uint32_t solid(int palette, uint32_t argb = 0xffffffff) const
    {
      const auto found = std::ranges::find_if(materials, [&](const SkinMaterial& m)
      {
        return m.texture.empty() && m.mask.empty() && !m.facing && !m.additive && m.pigment == palette && m.color == argb;
      });
      if (found != materials.end())
        return static_cast<uint32_t>(found - materials.begin());
      materials.push_back({.color = argb, .pigment = palette});
      return static_cast<uint32_t>(materials.size() - 1);
    }
  };

  PilotMesh merb_mesh(const PilotRig&);
  PilotMesh wallop_mesh(const PilotRig&);

  inline Vec3 species_skin(int species, int value)
  {
    constexpr Vec3 merb[] = {{.34f, .69f, .59f}, {.57f, .77f, .50f}, {.80f, .96f, .72f}, {.82f, .89f, .52f}, {.43f, .81f, .78f}};
    constexpr Vec3 wallop[] = {{.34f, .23f, .19f}, {.50f, .33f, .23f}, {.66f, .45f, .30f}, {.77f, .59f, .40f}, {.90f, .74f, .53f}};
    const auto* stops = species == 1 ? merb : wallop;
    const float at = value * (4.f / 255.f);
    const int left = std::min(static_cast<int>(at), 3);
    const auto a = stops[left], b = stops[left + 1];
    const float t = at - left;
    return {a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t};
  }
}
