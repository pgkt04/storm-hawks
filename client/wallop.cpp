#include "pilot_mesh.hpp"
#include <cmath>
#include <stdexcept>

namespace sky
{
  namespace
  {
    struct UV
    {
      float u, v;
    };

    // The vendor's head is one continuous surface from the shoulder seam to the ear tips.
    // Match its mirrored landmarks by bind height/depth (mm), including duplicates at UV seams.
    struct Landmark
    {
      int height, depth;
      Vec3 target;
      int spine = 0;
      UV male{}, female{};
      UV maleEye{}, femaleEye{};
    };

    constexpr Landmark shape[] = {
      // Collar and nape. Only the neck blends into the pilot's spine; the chin turns with the head.
      {1695, -59, {0, 1618, -4}, 255},
      {1698, -49, {16, 1620, -1}, 255},
      {1757, 10, {36, 1621, 7}, 255},
      {1803, 121, {48, 1644, 39}, 255},
      {1807, 213, {31, 1650, 58}, 255},
      {1821, 268, {0, 1649, 69}, 255},
      {1742, -49, {0, 1664, -16}, 245},
      {1753, -36, {28, 1678, -6}, 200},
      {1791, 9, {47, 1690, 20}, 158},
      {1749, -67, {0, 1697, -36}, 120},
      {1768, -37, {29, 1706, -18}, 92},
      {1795, 0, {49, 1729, 8}, 28},
      {1864, 164, {49, 1735, 52}, 16},
      {1877, 207, {0, 1747, 68}},
      {1857, 81, {65, 1779, 50}},
      {1890, 168, {0, 1812, 100}},

      // Square jaw, projecting lower lip and the vendor's contrasting wedge nose.
      {1760, -55, {85, 1724, -40}},
      {1794, -8, {89, 1755, -3}},
      {1831, -114, {89, 1795, -52}},
      {1684, -155, {0, 1684, -92}, 0, {129, 188}, {128, 243}},
      {1701, -133, {52, 1698, -83}, 0, {82, 184}, {98, 243}},
      {1777, -221, {0, 1731, -121}, 0, {129, 174}, {128, 231}},
      {1789, -194, {44, 1744, -113}, 0, {93, 162}, {106, 223}},
      {1819, -152, {75, 1784, -83}, 0, {70, 146}, {90, 212}},
      {1820, -209, {30, 1788, -104}, 0, {106, 138}, {113, 207}},
      {1811, -248, {0, 1777, -119}, 0, {129, 138}, {128, 207}},
      {1845, -264, {0, 1820, -149}},
      {1839, -229, {0, 1815, -118}},
      {1825, -238, {12, 1797, -123}},
      {1849, -209, {0, 1820, -109}},

      // Pilot mood atlases are 256 square. The eye and brow islands share the same socket rim.
      {1920, -216, {0, 1889, -121}, 0, {128, 48}, {128, 125}},
      {1890, -214, {0, 1868, -121}, 0, {126, 72}, {126, 146}},
      {1872, -198, {0, 1844, -109}, 0, {122, 84}, {118, 156}},
      {1932, -195, {55, 1889, -113}, 0, {85, 48}, {85, 125}},
      {1909, -184, {55, 1872, -111}, 0, {83, 63}, {85, 143}},
      {1943, -148, {93, 1889, -79}, 0, {61, 54}, {63, 133}},
      {1929, -147, {91, 1877, -76}, 0, {61, 63}, {63, 146}},
      {1930, -102, {106, 1873, -54}, 0, {50, 69}, {50, 151}},
      {1869, -153, {16, 1832, -96}, 0, {114, 87}, {114, 162}, {96, 228}, {50, 247}},
      {1884, -171, {28, 1857, -99}, 0, {107, 80}, {102, 158}, {84, 204}, {44, 234}},
      {1889, -149, {75, 1858, -90}, 0, {68, 73}, {72, 157}, {50, 204}, {34, 204}},
      {1878, -124, {86, 1843, -70}, 0, {}, {}, {38, 223}, {14, 187}},
      {1846, -124, {78, 1799, -64}, 0, {}, {}, {43, 254}, {1, 215}},
      {1847, -140, {27, 1803, -80}, 0, {}, {}, {91, 253}, {25, 254}}
    };

    float ramp(float v)
    {
      return std::clamp(v, 0.f, 1.f);
    }

    const Landmark* landmark(Vec3 p)
    {
      const auto height = std::lround(p.y * 1000), depth = std::lround(p.z * 1000);
      for (const auto& point : shape)
        if (point.height == height && point.depth == depth)
          return &point;
      return nullptr;
    }

    Vec3 sculpt(Vec3 p, const Landmark* point, bool female)
    {
      const float x = std::abs(p.x);
      const float sweep = ramp((p.y - 2.f) / .215f) * ramp((x - .072f) / .029f);
      Vec3 q = point ? point->target : Vec3{
        x * 750 + sweep * (female ? 21 : 12), 1832 + (p.y - 1.868f) * 742 - sweep * (female ? 12 : 16),
        p.z * 680 + 21 + sweep * (female ? 51 : 29)
      };
      if (female)
      {
        const float jaw = ramp((1804 - q.y) / 130);
        q.x *= .937f - .155f * jaw;
        q.y = 1817 + (q.y - 1832) * .93f + 11 * jaw;
        q.z = q.z * .91f + 2 + (point ? point->spine * (12.f / 255) : 0.f);
      }
      return {std::copysign(q.x, p.x) * .001f, q.y * .001f, q.z * .001f};
    }

    UV expression(const SkinVertex& v, const Landmark& point, bool female)
    {
      const bool eye = v.v > .54f && v.u < .4f;
      UV uv = eye ? (female ? point.femaleEye : point.maleEye) : (female ? point.female : point.male);
      // Use both painted eyes so that the glints point to the same light.
      if (eye && !female && v.position.x < 0)
        uv.u = 197.5f - uv.u;
      else if (eye && female && v.position.x < 0)
        uv.u = 256 - uv.u;
      return uv;
    }

    void head(const PilotRig& rig, SkinPiece& skin, SkinPiece& face)
    {
      const auto vendor = std::ranges::find_if(rig.vendor, [&](const SkinPiece& p)
      {
        return rig.materials.at(p.materials[0]).texture.find("/faces/") != std::string::npos;
      });
      const auto pilot = std::ranges::find_if(rig.pieces, [](const SkinPiece& p) { return p.selector == 1; });
      if (vendor == rig.vendor.end() || pilot == rig.pieces.end())
        throw std::runtime_error("Wallop pilot needs the staged vendor and pilot faces");

      // Remove the vendor's baked ochre, retaining the same skin albedo as the pilot collar.
      skin.materials.fill(rig.tint(vendor->materials[0], 1, 0xffa48b6f));
      face.selector = 1;
      face.materials = pilot->materials;
      const auto skull = static_cast<uint16_t>(rig.joints.at("JNT_head_Blend_Bone"));
      const auto spine = static_cast<uint16_t>(rig.joints.at("JNT_spine3_Blend_Bone"));

      struct Corner
      {
        const Landmark* point;
        UV uv;
        uint32_t skinIndex = 0, faceIndex = 0;
      };
      std::vector<Corner> corners;
      corners.reserve(vendor->vertices.size());
      for (const auto& v : vendor->vertices)
      {
        const auto* point = landmark(v.position);
        corners.push_back({point, point ? expression(v, *point, rig.female) : UV{}});
      }

      // Keep the authored triangles. Redirect complete expression patches, splitting only the UV seams.
      const auto& indices = vendor->indices;
      skin.vertices.reserve(corners.size());
      skin.indices.reserve(indices.size());
      for (size_t i = 0; i < indices.size(); i += 3)
      {
        const bool mood = corners[indices[i]].uv.v && corners[indices[i + 1]].uv.v && corners[indices[i + 2]].uv.v;
        auto& piece = mood ? face : skin;
        for (size_t j = i; j < i + 3; ++j)
        {
          const auto id = indices[j];
          auto& c = corners[id];
          auto& index = mood ? c.faceIndex : c.skinIndex;
          if (!index)
          {
            auto& v = piece.vertices.emplace_back(vendor->vertices[id]);
            v.position = sculpt(v.position, c.point, rig.female);
            const int blend = c.point ? c.point->spine : 0;
            v.joint = {skull, spine, skull};
            v.weight = {static_cast<uint8_t>(255 - blend), static_cast<uint8_t>(blend)};
            if (mood)
            {
              v.u = c.uv.u / 256;
              v.v = c.uv.v / 256;
            }
            index = static_cast<uint32_t>(piece.vertices.size());
          }
          piece.indices.push_back(index - 1);
        }
      }
    }

    // Hair remains local to HP_head. Pull the crown between the ear roots and fit the fringe to the brow.
    void fit_hair(SkinPiece& hair, bool female)
    {
      for (auto& v : hair.vertices)
      {
        auto& p = v.position;
        const float y = p.y + (female ? 1.88f : 1.8508f), forward = p.z + (female ? .02f : .04f);
        if (hair.option == 2)
        {
          p.x *= female ? 1.16f : 1.12f;
          p.y += .014f * ramp((y - 1.946f) / .08f);
          p.z += (female ? -.027f : .008f) * ramp((y - 1.946f) / .06f);
        }
        else if (female)
        {
          p.x *= .97f - .20f * ramp((y - 1.90f) / .08f);
          p.y += .043f * ramp((forward - .03f) / .054f) * ramp((1.95f - y) / .084f);
          p.z += .05f * std::max(forward, 0.f) - .002f;
        }
        else
        {
          p.x *= 1.09f - .38f * ramp((y - 1.875f) / .12f);
          p.y += .012f * ramp((y - 1.94f) / .13f) - .017f * ramp((forward - .04f) / .04f) * ramp((1.96f - y) / .05f);
          p.z += .17f * std::max(forward, 0.f) + .011f * ramp((y - 1.90f) / .10f);
        }
      }
    }
  }

  PilotMesh wallop_mesh(const PilotRig& rig)
  {
    PilotMesh mesh;
    mesh.pieces.reserve(4);
    mesh.pieces.resize(2);
    head(rig, mesh.pieces[0], mesh.pieces[1]);
    for (const auto& piece : rig.pieces)
      if (piece.option == 1 || piece.option == 2)
        fit_hair(mesh.pieces.emplace_back(piece), rig.female);
    return mesh;
  }
}
