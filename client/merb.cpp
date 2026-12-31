#include "pilot_mesh.hpp"
#include <cmath>
#include <initializer_list>
#include <numbers>

namespace sky
{
  namespace
  {
    Vec3 operator+(Vec3 a, Vec3 b)
    {
      return {a.x + b.x, a.y + b.y, a.z + b.z};
    }

    Vec3 operator-(Vec3 a, Vec3 b)
    {
      return {a.x - b.x, a.y - b.y, a.z - b.z};
    }

    Vec3 operator*(Vec3 v, float s)
    {
      return {v.x * s, v.y * s, v.z * s};
    }

    Vec3 unit(Vec3 v)
    {
      return v * (1.f / std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z));
    }

    Vec3 cross(Vec3 a, Vec3 b)
    {
      return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
    }

    float ramp(float t)
    {
      return std::clamp(t, 0.f, 1.f);
    }

    // Sections in millimetres from the eye line. +X is the viewer's left, -Z is forward.
    struct Section
    {
      Vec3 centre;
      float width, depth, tilt, v;
    };

    struct Head
    {
      bool female;
      uint16_t joint;
      Vec3 origin;

      SkinVertex vertex(Vec3 p, Vec3 normal, float u, float v) const
      {
        return {origin + p * .001f, normal, u, v, {joint, 0, 0}, {255, 0}};
      }

      Vec3 sculpt(Vec3 position) const
      {
        Vec3 p = (position - origin) * 1000.f;
        const float x = std::abs(p.x), y = p.y;
        const float front = ramp((-p.z - 20) / 30);
        const float chin = front * ramp((-y - 58) / 68);
        const float ear = ramp((x - 79) / 20) * ramp((p.z - 5) / 24) * ramp((65 - std::abs(y)) / 25);
        const float socket = front * ramp((x - 7) / 10) * ramp((67 - std::abs(y)) / 34);
        p.x *= 1 - .1f * ramp((y + 75) / 53) - .16f * chin - .11f * ear;
        p.y += socket * (y * (female ? .33f : .22f) + 8 * ramp((43 - x) / 24) - 4 * ramp((x - 50) / 20));
        p.y -= chin * (female ? 26 : 17) + .08f * std::max(0.f, y - 65);
        p.z += .48f * std::max(0.f, -p.z - 94) - 10 * socket - 9 * chin;
        return origin + p * .001f;
      }

      // The two eye islands are laid out differently on the male and female expression sheets.
      bool eyelid(const SkinVertex& v) const
      {
        return std::abs(v.position.y - origin.y) < .029f && v.position.z < -.04f && v.v > .72f &&
               (!female || std::abs(v.u - .5f) > .3f);
      }

      void eye(SkinPiece& face, std::vector<uint32_t>& lid, float side) const
      {
        const float u = female ? 128 - side * 99 : 99 - side * 31;
        const SkinVertex pupil = vertex({41 * side, -2, -101}, unit({.26f * side, 0, -1}), u / 256, (female ? 226.f : 228.f) / 256);
        std::ranges::sort(lid, {}, [&](uint32_t i)
        {
          const Vec3 d = face.vertices[i].position - pupil.position;
          return std::atan2(d.y, d.x);
        });

        // A convex cornea and a smaller iris, without moving the painted lids or changing moods.
        const auto centre = static_cast<uint32_t>(face.vertices.size());
        face.vertices.push_back(pupil);
        for (uint32_t i : lid)
        {
          auto& edge = face.vertices[i];
          const Vec3 d = edge.position - pupil.position;
          edge.normal = unit({.26f * side + 14 * d.x, 16 * d.y, -1});
          SkinVertex iris = pupil;
          iris.position = pupil.position + d * .45f;
          iris.position.z -= .004f;
          iris.normal = unit(pupil.normal + edge.normal);
          iris.u += .7f * (edge.u - pupil.u);
          iris.v += .7f * (edge.v - pupil.v);
          face.vertices.push_back(iris);
        }
        for (uint32_t i = 0; i < lid.size(); ++i)
        {
          const uint32_t j = i + 1 == lid.size() ? 0 : i + 1;
          const uint32_t a = centre + 1 + i, b = centre + 1 + j;
          face.indices.insert(face.indices.end(), {centre, a, b, a, lid[i], lid[j], a, lid[j], b});
        }
      }

      void shape(SkinPiece& face, const SkinPiece& source) const
      {
        face.selector = source.selector;
        face.materials = source.materials;
        face.vertices.reserve(source.vertices.size() + 120);
        face.indices.reserve(source.indices.size() + 220);
        std::array<std::vector<uint32_t>, 2> lids;
        for (auto& lid : lids)
          lid.reserve(9);
        for (const auto& v : source.vertices)
        {
          if (eyelid(v))
            lids[v.position.x > 0].push_back(static_cast<uint32_t>(face.vertices.size()));
          face.vertices.emplace_back(v).position = sculpt(v.position);
        }
        for (size_t i = 0; i < source.indices.size(); i += 3)
        {
          const auto* t = source.indices.data() + i;
          if (!eyelid(source.vertices[*t]))
            face.indices.insert(face.indices.end(), t, t + 3);
        }
        eye(face, lids[0], -1);
        eye(face, lids[1], 1);
      }

      void facet(SkinPiece& piece, Vec3 a, Vec3 b, Vec3 c) const
      {
        const auto first = static_cast<uint32_t>(piece.vertices.size());
        const Vec3 normal = unit(cross(c - a, b - a)); // the blend bone mirrors the bind mesh
        for (Vec3 p : {a, b, c})
          piece.vertices.push_back(vertex(p, normal, .5f, .125f));
        piece.indices.insert(piece.indices.end(), {first, first + 1, first + 2});
      }

      void fins(SkinPiece& face, SkinPiece& rim, SkinPiece& web) const
      {
        constexpr Vec3 outline[] = {
          {58, -49, 4}, {94, -21, 40}, {117, 9, 87}, {103, 27, 53}, {126, 81, 115},
          {105, 68, 68}, {111, 184, 82}, {86, 122, 36}, {72, 88, 7}, {62, 31, -18}
        };
        rim.vertices.reserve(240);
        rim.indices.reserve(240);
        web.vertices.reserve(30);
        web.indices.reserve(30);
        for (float side : {-1.f, 1.f})
          for (bool back : {false, true})
          {
            const Vec3 hub = back ? Vec3{74 * side, 31, 45} : Vec3{99 * side, 31, 14};
            for (size_t i = 0; i < std::size(outline); ++i)
            {
              Vec3 a = outline[i], b = outline[(i + 1) % std::size(outline)];
              a.x *= side;
              b.x *= side;
              if (back != (side < 0))
                std::swap(a, b);
              const Vec3 l = hub + (a - hub) * .83f, r = hub + (b - hub) * .83f;
              facet(rim, a, b, r);
              facet(rim, a, r, l);
              if (back || i % 2 == 0)
                facet(face, hub, l, r);
              else
                facet(web, hub, l, r);
            }
          }
      }

      // Loft the locks from nape to crown. Each one samples a stripe of the original two-dye hair art.
      void lock(SkinPiece& hair, uint32_t sides, float u, float spread, std::initializer_list<Section> sections) const
      {
        const auto first = static_cast<uint32_t>(hair.vertices.size());
        const auto count = static_cast<uint32_t>(sections.size());
        const auto* path = sections.begin();
        for (uint32_t i = 0; i < sides; ++i)
        {
          const float angle = 2 * std::numbers::pi_v<float> * static_cast<float>(i) / static_cast<float>(sides);
          const float s = std::sin(angle), c = std::cos(angle);
          const auto point = [&](const Section& ring)
          {
            return ring.centre + Vec3{ring.width * s, ring.tilt * c, ring.depth * c};
          };
          for (uint32_t j = 0; j < count; ++j)
          {
            const Section& ring = path[j];
            const Section& lower = j ? path[j - 1] : ring;
            const Section& upper = j + 1 < count ? path[j + 1] : ring;
            const Section& arc = ring.width > 0 ? ring : j ? lower : upper;
            const Vec3 tangent{arc.width * c, -arc.tilt * s, -arc.depth * s};
            const Vec3 normal = unit(cross(tangent, point(upper) - point(lower)));
            const float strip = ring.width > 0 ? u + spread * s : u;
            hair.vertices.push_back(vertex(point(ring), normal, strip / 128, ring.v / 128));
            if (j + 1 == count)
              continue;
            const uint32_t a = first + i * count + j, b = first + (i + 1) % sides * count + j;
            if (ring.width > 0)
              hair.indices.insert(hair.indices.end(), {a, a + 1, b});
            if (upper.width > 0)
              hair.indices.insert(hair.indices.end(), {b, a + 1, b + 1});
          }
        }
      }

      void fringe(SkinPiece& hair) const
      {
        hair.vertices.reserve(340);
        hair.indices.reserve(1500);
        lock(hair, 16, 109, 18, {
          {{0, 34, 0}, 55, 50, -47, 118}, {{0, 35, 3}, 98, 117, -66, 106}, {{0, 82, 6}, 100, 135, -33, 85},
          {{-10, 135, 6}, 82, 105, -15, 61}, {{-27, 173, 7}, 50, 63, -10, 37}, {{-58, 220, 21}, 0, 0, 0, 5}
        });
        lock(hair, 8, 28, 21, {
          {{94, female ? -194.f : -173.f, -64}, 0, 0, 0, 4}, {{91, -122, -78}, 15, 12, 0, 16},
          {{84, -29, -88}, 21, 18, 0, 43}, {{75, 27, -94}, 29, 23, 0, 57}, {{54, 87, -97}, 34, 31, 0, 79},
          {{15, 132, -72}, 33, 29, 0, 102}, {{-5, 146, -45}, 19, 20, 0, 118}
        });
        lock(hair, 8, 109, 17, {
          {{32, -77, -136}, 0, 0, 0, 4}, {{13, -29, -131}, 10, 9, 0, 31}, {{-5, 16, -129}, 17, 13, 0, 55},
          {{-19, 79, -116}, 23, 23, 0, 77}, {{-26, 128, -87}, 29, 27, 0, 102}, {{-23, 149, -40}, 15, 14, 0, 118}
        });
        lock(hair, 6, 108, 17, {
          {{-104, -82, -36}, 0, 0, 0, 4}, {{-91, -32, -55}, 7, 7, 0, 33}, {{-82, 12, -70}, 12, 13, 0, 56},
          {{-74, 77, -79}, 18, 20, 0, 88}, {{-51, 125, -42}, 19, 16, 0, 116}
        });
        for (float side : {-1.f, 1.f})
          lock(hair, 6, 109, 18, {
            {{75 * side, -94, 99}, 0, 0, 0, 6}, {{67 * side, -36, 104}, 20, 22, 0, 39},
            {{62 * side, 26, 98}, 28, 29, 0, 80}, {{53 * side, 80, 54}, 17, 18, 0, 116}
          });
        lock(hair, 8, 68, 26, {
          {{-14, -101, 109}, 0, 0, 0, 7}, {{-8, -48, 116}, 32, 15, 0, 45},
          {{0, 14, 120}, 52, 23, 0, 76}, {{0, 82, 78}, 43, 22, 0, 124}
        });
      }

      void crest(SkinPiece& hair) const
      {
        hair.vertices.reserve(140);
        hair.indices.reserve(600);
        lock(hair, 10, 61, 53, {
          {{0, 49, -62}, 17, 30, 14, 119}, {{0, 85, -78}, 26, 44, 31, 102}, {{-1, 144, -42}, 37, 81, 24, 82},
          {{-3, 191, 4}, 27, 62, 11, 61}, {{-11, 226, 59}, 14, 29, 0, 41}, {{-19, 244, 115}, 0, 0, 0, 22}
        });
        lock(hair, 10, 86, 37, {
          {{0, 72, 44}, 21, 42, 0, 121}, {{0, 132, 88}, 32, 60, 0, 93},
          {{4, 171, 124}, 22, 47, 0, 68}, {{8, 200, 197}, 0, 0, 0, 30}
        });
        lock(hair, 10, 30, 26, {
          {{0, 6, 54}, 15, 32, 0, 121}, {{0, 52, 109}, 30, 44, 0, 96},
          {{0, 86, 145}, 20, 40, 0, 66}, {{0, 112, 210}, 0, 0, 0, 32}
        });
      }
    };
  }

  PilotMesh merb_mesh(const PilotRig& rig)
  {
    const Head head{rig.female, static_cast<uint16_t>(rig.joints.at("JNT_head_Blend_Bone")), {0, rig.female ? 1.798f : 1.813f, 0}};
    PilotMesh mesh;
    mesh.pieces.reserve(5);
    for (const auto& source : rig.pieces)
    {
      if (source.selector == 1)
      {
        auto& face = mesh.pieces.emplace_back();
        auto& rim = mesh.pieces.emplace_back();
        auto& web = mesh.pieces.emplace_back();
        rim.materials.fill(rig.solid(1, 0xff73967e));
        web.materials.fill(rig.solid(1, 0xffffebb0));
        head.shape(face, source);
        head.fins(face, rim, web);
      }
      else if (source.option == 1 || source.option == 2)
      {
        auto& hair = mesh.pieces.emplace_back();
        hair.option = source.option;
        hair.materials = source.materials;
        if (source.option == 1)
          head.fringe(hair);
        else
          head.crest(hair);
      }
    }
    return mesh;
  }
}
