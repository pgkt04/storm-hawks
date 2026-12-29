#include "map_document.hpp"
#include "isolation.hpp"
#include "route.hpp"
#include "scene.hpp"
#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <compare>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <limits>
#include <map>
#include <stdexcept>
#include <string_view>
#include <unordered_set>
#include <utility>

namespace sky
{
  namespace
  {
    constexpr std::string_view mapHeader = "SKYMAP01", catalogHeader = "SKYCAT01";
    constexpr const char* spaceNames[] = {"saharr_test_2", "cave_track"};
    constexpr size_t maxText = 8u << 20, maxGeometry = 256u << 20; // bytes
    constexpr uint32_t maxModels = 65536, maxModelParts = 16384;

    // Editing limits, in metres unless noted.
    constexpr float maxPosition = 100000, maxScale = 10000;
    constexpr float maxAngle = 1000; // radians
    constexpr float minTile = .1f, maxTile = 1000;
    constexpr float minGateRadius = 2, maxGateRadius = 200;
    constexpr int maxLaps = 20;

    constexpr float degrees = 57.29577951308232f; // per radian
    constexpr uint32_t white = 0xffffffff;
    constexpr uint32_t absent = std::numeric_limits<uint32_t>::max();

    [[noreturn]] void fail(const std::string& what)
    {
      throw std::runtime_error(what);
    }

    void require(bool ok, const char* what)
    {
      if (!ok)
        fail(what);
    }

    struct Vec3d
    {
      double x, y, z;
    };

    Vec3d widen(Vec3 v)
    {
      return {v.x, v.y, v.z};
    }

    Vec3 narrow(Vec3d v)
    {
      return {static_cast<float>(v.x), static_cast<float>(v.y), static_cast<float>(v.z)};
    }

    Vec3d operator+(Vec3d a, Vec3d b)
    {
      return {a.x + b.x, a.y + b.y, a.z + b.z};
    }

    Vec3d operator-(Vec3d a, Vec3d b)
    {
      return {a.x - b.x, a.y - b.y, a.z - b.z};
    }

    Vec3d operator*(Vec3d a, double s)
    {
      return {a.x * s, a.y * s, a.z * s};
    }

    double dot(Vec3d a, Vec3d b)
    {
      return a.x * b.x + a.y * b.y + a.z * b.z;
    }

    Vec3d cross(Vec3d a, Vec3d b)
    {
      return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
    }

    double norm(Vec3d a)
    {
      return std::sqrt(dot(a, a));
    }

    Vec3d transform_vector(const Transform& t, Vec3d v)
    {
      return widen(t.x) * v.x + widen(t.y) * v.y + widen(t.z) * v.z;
    }

    Vec3d transform_point(const Transform& t, Vec3d v)
    {
      return widen(t.position) + transform_vector(t, v);
    }

    bool within(Vec3 v, float limit)
    {
      return std::abs(v.x) <= limit && std::abs(v.y) <= limit && std::abs(v.z) <= limit;
    }

    // The play area enforced by the world's own fall recovery and flight ceiling.
    bool reachable(Vec3 v)
    {
      return std::abs(v.x) < 985 && std::abs(v.z) < 985 && v.y > -90 && v.y < 280;
    }

    bool same(const Transform& a, const Transform& b)
    {
      return std::memcmp(&a, &b, sizeof(Transform)) == 0;
    }

    // Inside out, so that the first grow() sets both corners.
    void clear_bounds(MapModel& model)
    {
      constexpr float most = std::numeric_limits<float>::max();
      model.low = {most, most, most};
      model.high = {-most, -most, -most};
    }

    void grow(MapModel& model, Vec3 p)
    {
      Vec3 &low = model.low, &high = model.high;
      low = {std::min(low.x, p.x), std::min(low.y, p.y), std::min(low.z, p.z)};
      high = {std::max(high.x, p.x), std::max(high.y, p.y), std::max(high.z, p.z)};
    }

    // Enclose a transformed box; never larger than the box of its eight corners.
    void enclose(const Transform& t, Vec3 low, Vec3 high, Vec3& out_low, Vec3& out_high)
    {
      const Vec3d centre = transform_point(t, (widen(low) + widen(high)) * .5);
      const Vec3d half = (widen(high) - widen(low)) * .5;
      const Vec3d x = widen(t.x) * half.x, y = widen(t.y) * half.y, z = widen(t.z) * half.z;
      const Vec3d reach{
        std::abs(x.x) + std::abs(y.x) + std::abs(z.x), std::abs(x.y) + std::abs(y.y) + std::abs(z.y),
        std::abs(x.z) + std::abs(y.z) + std::abs(z.z)
      };
      out_low = narrow(centre - reach);
      out_high = narrow(centre + reach);
    }

    // Clip [enter, leave] to the part of the ray between two planes of an axis.
    bool clip_slab(double start, double direction, double low, double high, double& enter, double& leave)
    {
      // Flat models have no thickness; tolerate the float rounding of the box.
      const double pad = 1e-3 + 1e-6 * std::max(std::abs(low), std::abs(high));
      low -= pad;
      high += pad;
      if (direction == 0)
        return !(start < low || start > high);
      const double t0 = (low - start) / direction, t1 = (high - start) / direction;
      enter = std::max(enter, std::min(t0, t1));
      leave = std::min(leave, std::max(t0, t1));
      return enter <= leave;
    }

    bool ray_box(Vec3d start, Vec3d ray, Vec3 low, Vec3 high, double range)
    {
      double enter = 0, leave = range;
      return clip_slab(start.x, ray.x, low.x, high.x, enter, leave) && clip_slab(start.y, ray.y, low.y, high.y, enter, leave) &&
             clip_slab(start.z, ray.z, low.z, high.z, enter, leave);
    }

    // Two-sided Moller-Trumbore test for a hit nearer than distance, which it updates.
    bool ray_triangle(Vec3d start, Vec3d ray, Vec3d a, Vec3d ab, Vec3d ac, double& distance)
    {
      const Vec3d p = cross(ray, ac);
      const double det = dot(ab, p);
      if (det == 0)
        return false;
      const Vec3d from_a = start - a;
      const double u = dot(from_a, p) / det;
      if (!(u >= 0 && u <= 1))
        return false;
      const Vec3d q = cross(from_a, ab);
      const double v = dot(ray, q) / det, t = dot(ac, q) / det;
      if (!(v >= 0 && u + v <= 1 && t >= 0 && t < distance))
        return false;
      distance = t;
      return true;
    }

    bool visible(const Mesh& mesh)
    {
      return mesh.color >> 24 != 0;
    }

    bool printable(std::string_view s, size_t limit)
    {
      return !s.empty() && s.size() <= limit && s.front() != ' ' && s.back() != ' ' &&
             std::all_of(s.begin(), s.end(), [](char c) { return c >= 32 && c < 127; });
    }

    // One record per line, fields separated by a single space. No escapes: the
    // only free text is a trailing field and cannot contain a line break.
    class Record
    {
      std::string_view m_rest;
      bool m_more;

    public:
      explicit Record(std::string_view line) : m_rest(line), m_more(true)
      {
      }

      std::string_view word()
      {
        require(m_more, "Map data: missing field");
        const auto space = m_rest.find(' ');
        const auto field = m_rest.substr(0, space);
        m_more = space != m_rest.npos;
        m_rest = m_more ? m_rest.substr(space + 1) : std::string_view{};
        require(!field.empty(), "Map data: empty field");
        return field;
      }

      template <class T> T number(T low, T high, int base = 10)
      {
        const auto field = word();
        const char* const end = field.data() + field.size();
        T value{};
        std::from_chars_result parsed;
        if constexpr (std::is_floating_point_v<T>)
          parsed = std::from_chars(field.data(), end, value);
        else
          parsed = std::from_chars(field.data(), end, value, base);
        require(parsed.ec == std::errc{} && parsed.ptr == end && value >= low && value <= high, "Map data: number out of range");
        return value;
      }

      bool flag()
      {
        return number(0, 1) != 0;
      }

      float real(float limit)
      {
        return number(-limit, limit);
      }

      Vec3 vec(float limit)
      {
        Vec3 v;
        v.x = real(limit);
        v.y = real(limit);
        v.z = real(limit);
        return v;
      }

      Transform transform(float limit)
      {
        Transform t;
        t.x = vec(limit);
        t.y = vec(limit);
        t.z = vec(limit);
        t.position = vec(limit);
        return t;
      }

      // The rest of the line.
      std::string text()
      {
        require(m_more && printable(m_rest, 1024), "Map data: invalid text");
        m_more = false;
        return std::string(m_rest);
      }

      void end() const
      {
        require(!m_more, "Map data: unexpected field");
      }
    };

    class Lines
    {
      std::string_view m_rest;

    public:
      explicit Lines(std::string_view text) : m_rest(text)
      {
      }

      Record next()
      {
        const auto size = m_rest.find('\n');
        require(size != m_rest.npos, "Map data: incomplete file");
        auto line = m_rest.substr(0, size);
        m_rest.remove_prefix(size + 1);
        if (!line.empty() && line.back() == '\r')
          line.remove_suffix(1);
        return Record(line);
      }

      Record next(std::string_view key)
      {
        auto r = next();
        if (r.word() != key)
          fail("Map data: expected " + std::string(key));
        return r;
      }

      void end() const
      {
        require(m_rest.empty(), "Map data: content after the end");
      }
    };

    class Writer
    {
    public:
      std::string out;

      Writer& word(std::string_view s)
      {
        if (!out.empty() && out.back() != '\n')
          out += ' ';
        out += s;
        return *this;
      }

      template <class T> Writer& number(T v)
      {
        char digits[48];
        const auto r = std::to_chars(digits, digits + sizeof(digits), v);
        return word({digits, static_cast<size_t>(r.ptr - digits)});
      }

      Writer& hex(uint64_t v)
      {
        char digits[20];
        const auto r = std::to_chars(digits, digits + sizeof(digits), v, 16);
        return word({digits, static_cast<size_t>(r.ptr - digits)});
      }

      Writer& flag(bool v)
      {
        return number(v ? 1 : 0);
      }

      Writer& vec(Vec3 v)
      {
        return number(v.x).number(v.y).number(v.z);
      }

      Writer& transform(const Transform& t)
      {
        return vec(t.x).vec(t.y).vec(t.z).vec(t.position);
      }

      void line()
      {
        out += '\n';
      }
    };

    // Identifies a shipped placement by content, so saves survive a different
    // placement order. Exact duplicates are told apart by hashing again from the
    // key already taken.
    uint64_t placement_key(std::string_view model, const Transform& world, uint64_t seed = 0xcbf29ce484222325u)
    {
      uint64_t hash = seed; // FNV-1a
      const auto mix = [&](const void* data, size_t size)
      {
        for (auto* byte = static_cast<const unsigned char*>(data); size--; ++byte)
          hash = (hash ^ *byte) * 0x100000001b3u;
      };
      mix(model.data(), model.size());
      mix(&world, sizeof(world));
      return hash;
    }

    void capitalize(std::string& s)
    {
      if (!s.empty() && s[0] >= 'a' && s[0] <= 'z')
        s[0] -= 32;
    }

    // A model name is a path, then optionally '|' and a variant: "environments/shared/props/barrel.model|hull=red".
    std::string model_label(const std::string& name)
    {
      const auto dye = name.find('|');
      const auto path = name.substr(0, dye);
      const auto slash = path.rfind('/');
      const auto stem = slash == path.npos ? 0 : slash + 1;
      std::string label = path.substr(stem, path.rfind('.') - stem);
      std::replace(label.begin(), label.end(), '_', ' ');
      capitalize(label);
      if (dye != name.npos)
        label += " (" + name.substr(name.find('=', dye) + 1) + ")";
      return label;
    }

    // The first two folders that tell models apart.
    std::string model_category(const std::string& name)
    {
      const auto path = name.substr(0, name.find('|'));
      const auto slash = path.rfind('/');
      const auto stem = slash == path.npos ? 0 : slash + 1;
      std::string category;
      int used = 0;
      for (size_t start = 0, end = 0; start < stem && used < 2; start = end + 1)
      {
        end = path.find('/', start);
        auto folder = path.substr(start, end - start);
        if (folder == "environments" || folder == "shared")
          continue;
        capitalize(folder);
        if (used++)
          category += " / ";
        category += folder;
      }
      return category.empty() ? "Other" : category;
    }

    // Unit shapes stand on y=0, centred in x/z; Ground hangs below y=0. Texture
    // coordinates depend on the final size so that paint is never stretched.
    struct ShapeBuilder
    {
      Vec3 size;
      float tile;
      Mesh mesh;

      uint32_t next_vertex() const
      {
        return static_cast<uint32_t>(mesh.vertices.size());
      }

      void triangles(std::initializer_list<uint32_t> indices)
      {
        mesh.indices.insert(mesh.indices.end(), indices);
      }

      float repeats(Vec3 a, Vec3 b) const
      {
        return std::hypot((b.x - a.x) * size.x, (b.y - a.y) * size.y, (b.z - a.z) * size.z) / tile;
      }

      void quad(Vec3 a, Vec3 b, Vec3 c, Vec3 d, Vec3 normal)
      {
        const auto i = next_vertex();
        const float u = repeats(a, b), v = repeats(a, d);
        mesh.vertices.insert(mesh.vertices.end(), {{a, normal, 0, 0}, {b, normal, u, 0}, {c, normal, u, v}, {d, normal, 0, v}});
        triangles({i, i + 1, i + 2, i, i + 2, i + 3});
      }

      void box(Vec3 l, Vec3 h)
      {
        quad({l.x, h.y, l.z}, {h.x, h.y, l.z}, {h.x, h.y, h.z}, {l.x, h.y, h.z}, {0, 1, 0});
        quad({l.x, l.y, h.z}, {h.x, l.y, h.z}, {h.x, l.y, l.z}, {l.x, l.y, l.z}, {0, -1, 0});
        quad({l.x, h.y, l.z}, {h.x, h.y, l.z}, {h.x, l.y, l.z}, {l.x, l.y, l.z}, {0, 0, -1});
        quad({h.x, h.y, h.z}, {l.x, h.y, h.z}, {l.x, l.y, h.z}, {h.x, l.y, h.z}, {0, 0, 1});
        quad({l.x, h.y, h.z}, {l.x, h.y, l.z}, {l.x, l.y, l.z}, {l.x, l.y, h.z}, {-1, 0, 0});
        quad({h.x, h.y, l.z}, {h.x, h.y, h.z}, {h.x, l.y, h.z}, {h.x, l.y, l.z}, {1, 0, 0});
      }

      // Rises towards +z.
      void ramp()
      {
        constexpr float r = .70710678f;
        quad({-.5f, 1, .5f}, {.5f, 1, .5f}, {.5f, 0, -.5f}, {-.5f, 0, -.5f}, {0, r, -r});
        quad({.5f, 1, .5f}, {-.5f, 1, .5f}, {-.5f, 0, .5f}, {.5f, 0, .5f}, {0, 0, 1});
        quad({-.5f, 0, .5f}, {.5f, 0, .5f}, {.5f, 0, -.5f}, {-.5f, 0, -.5f}, {0, -1, 0});
        for (float x : {-.5f, .5f})
        {
          const auto i = next_vertex();
          for (Vec3 p : {Vec3{x, 0, -.5f}, Vec3{x, 1, .5f}, Vec3{x, 0, .5f}})
            mesh.vertices.push_back({p, {2 * x, 0, 0}, p.z * size.z / tile, -p.y * size.y / tile});
          triangles({i, i + 1, i + 2});
        }
      }

      void stairs()
      {
        constexpr int steps = 10;
        for (int i = 0; i < steps; ++i)
        {
          const float back = i == steps - 1 ? .5f : -.41f + (i + 1) * .09f;
          box({-.5f, 0, -.41f + i * .09f}, {.5f, (i + 1) * .1f, back});
        }
        mesh.solid = false; // see stairSlope
      }

      void arch()
      {
        box({-.5f, 0, -.5f}, {-.4f, .86f, .5f});
        box({.4f, 0, -.5f}, {.5f, .86f, .5f});
        box({-.5f, .86f, -.5f}, {.5f, 1, .5f});
      }

      void cylinder()
      {
        constexpr int sides = 24;
        constexpr float turn = 6.2831853f;
        // A whole number of repeats, so that the seam does not show.
        const float around = std::max(1.f, std::round(1.5707963f * (size.x + size.z) / tile));
        for (int i = 0; i <= sides; ++i)
        {
          const float angle = turn * i / sides, x = std::sin(angle), z = std::cos(angle);
          const float u = around * i / sides;
          mesh.vertices.push_back({{x / 2, 1, z / 2}, {x, 0, z}, u, 0});
          mesh.vertices.push_back({{x / 2, 0, z / 2}, {x, 0, z}, u, size.y / tile});
          if (i == sides)
            break;
          const auto k = static_cast<uint32_t>(2 * i);
          triangles({k, k + 2, k + 3, k, k + 3, k + 1});
        }
        for (float y : {0.f, 1.f})
        {
          const auto first = next_vertex();
          for (int i = 0; i < sides; ++i)
          {
            const float angle = turn * i / sides, x = std::sin(angle) / 2, z = std::cos(angle) / 2;
            mesh.vertices.push_back({{x, y, z}, {0, 2 * y - 1, 0}, x * size.x / tile, z * size.z / tile});
            if (i > 1)
              triangles({first, first + i - 1, first + i});
          }
        }
      }
    };

    Mesh shape_mesh(MapShape shape, Vec3 size = {1, 1, 1}, float tile = 1)
    {
      ShapeBuilder build{size, tile, {}};
      switch (shape)
      {
        case MapShape::Box:
          build.box({-.5f, 0, -.5f}, {.5f, 1, .5f});
          break;
        case MapShape::Ground:
          build.box({-.5f, -1, -.5f}, {.5f, 0, .5f});
          break;
        case MapShape::Ramp:
          build.ramp();
          break;
        case MapShape::Stairs:
          build.stairs();
          break;
        case MapShape::Arch:
          build.arch();
          break;
        case MapShape::Cylinder:
          build.cylinder();
          break;
        case MapShape::None:
          fail("Unknown kit shape");
      }
      return std::move(build.mesh);
    }

    // Short strides cannot climb risers, so stairs collide as an invisible slope
    // through the edges of their treads.
    Mesh stair_slope()
    {
      Mesh m;
      m.color = 0; // invisible
      for (float x : {-.5f, .5f})
        for (Vec3 p : {Vec3{x, 0, -.5f}, Vec3{x, 1, .4f}, Vec3{x, 1, .5f}, Vec3{x, 0, .5f}})
          m.vertices.push_back({p, {0, 1, 0}, 0, 0});
      m.indices = {0, 1, 5, 0, 5, 4, 1, 2, 6, 1, 6, 5, 2, 3, 7, 2, 7, 6, 3, 0, 4, 3, 4, 7, 0, 2, 1, 0, 3, 2, 4, 5, 6, 4, 6, 7};
      return m;
    }

    // Multiply two colours channel by channel, rounding to nearest.
    uint32_t tint(uint32_t a, uint32_t b)
    {
      if (b == white)
        return a;
      uint32_t out = 0;
      for (int shift = 0; shift < 32; shift += 8)
        out |= (((a >> shift & 255) * (b >> shift & 255) + 127) / 255) << shift;
      return out;
    }

    size_t byte_size(const Mesh& mesh)
    {
      return mesh.vertices.size() * sizeof(Vertex) + mesh.indices.size() * sizeof(uint32_t);
    }

    // A mesh as one or more objects use it. Paint is zero except on a textured kit
    // shape, whose texture coordinates depend on its size.
    struct MeshVariant
    {
      uint32_t mesh, color;
      bool solid;
      uint32_t texture = 0;
      float tile = 0, width = 0, height = 0, depth = 0;
      auto operator<=>(const MeshVariant&) const = default;
    };

    void validate_course(const MapCourse& course)
    {
      require(course.laps >= 1 && course.laps <= maxLaps, "Laps must be 1 to 20");
      require(course.circuit || course.laps == 1, "A sprint course has one lap");
      require(course.gates.size() <= MapLibrary::maxGates, "This course has too many gates");
      require(course.pickups.size() <= MapLibrary::maxPickups, "This course has too many pickups");
      for (const auto& gate : course.gates)
      {
        require(reachable(gate.position), "A gate is outside the playable area");
        require(gate.radius >= minGateRadius && gate.radius <= maxGateRadius, "Gate radius must be 2 to 200 metres");
      }
      for (const auto& pickup : course.pickups)
      {
        require(reachable(pickup.position), "A pickup is outside the playable area");
        require(std::abs(pickup.yaw) <= maxAngle && pickup.kind <= MapPickupKind::WideBoost, "Invalid pickup");
      }
    }

    // The fields shared by "add" and "move" records, up to the end of the line.
    void write_state(Writer& out, const MapObject& object)
    {
      out.hex(object.color).flag(object.solid).number(object.tile).transform(object.world).line();
    }

    void read_state(Record& in, MapObject& object)
    {
      object.color = in.number<uint32_t>(0, white, 16);
      object.solid = in.flag();
      object.tile = in.number(minTile, maxTile);
      object.world = in.transform(maxPosition);
      in.end();
    }

    MapGate read_gate(Record& in)
    {
      MapGate gate;
      gate.position = in.vec(maxPosition);
      gate.radius = in.number(minGateRadius, maxGateRadius);
      in.end();
      return gate;
    }

    MapPickup read_pickup(Record& in)
    {
      MapPickup pickup;
      pickup.kind = static_cast<MapPickupKind>(in.number(0, static_cast<int>(MapPickupKind::WideBoost)));
      pickup.position = in.vec(maxPosition);
      pickup.yaw = in.real(maxAngle);
      in.end();
      return pickup;
    }

    Path slot_file(int slot, const char* suffix)
    {
      require(slot >= 1 && slot <= MapLibrary::slotCount, "Unknown map slot");
      char name[16];
      std::snprintf(name, sizeof(name), "kit-%02d.%s", slot, suffix);
      return name;
    }

    // The opened handle, not the name, is checked: links to other files are refused
    // before a byte is read or deleted. Returns false only for an absent file.
    bool open_slot(const Path& path, DWORD access, Handle& file, uint64_t& size)
    {
      file.h = CreateFileW(
        path.c_str(), access, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT, nullptr
      );
      if (file.h == INVALID_HANDLE_VALUE && GetLastError() == ERROR_FILE_NOT_FOUND)
        return false;
      check(file.h != INVALID_HANDLE_VALUE, "open map slot");
      BY_HANDLE_FILE_INFORMATION info{};
      check(GetFileInformationByHandle(file.h, &info) != FALSE, "inspect map slot");
      require(
        !(info.dwFileAttributes & (FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_DIRECTORY)) && info.nNumberOfLinks == 1 &&
          GetFileType(file.h) == FILE_TYPE_DISK,
        "This map slot is a link, not a saved map"
      );
      size = (static_cast<uint64_t>(info.nFileSizeHigh) << 32) | info.nFileSizeLow;
      return true;
    }

    bool read_slot(int slot, std::string& text)
    {
      Handle file;
      uint64_t size = 0;
      if (!open_slot(slot_file(slot, "map"), GENERIC_READ, file, size))
        return false;
      require(size > 0 && size <= maxText, "Saved map has an invalid size");
      text.resize(static_cast<size_t>(size));
      DWORD read = 0;
      check(ReadFile(file.h, text.data(), static_cast<DWORD>(size), &read, nullptr) && read == size, "read map slot");
      return true;
    }

    // Deletes through the checked handle; an absent file is fine.
    void discard(const Path& path)
    {
      Handle file;
      uint64_t size = 0;
      if (!open_slot(path, DELETE, file, size))
        return;
      FILE_DISPOSITION_INFO info{TRUE};
      check(SetFileInformationByHandle(file.h, FileDispositionInfo, &info, sizeof(info)) != FALSE, "delete map slot");
    }

    void write_new(const Path& path, std::string_view text)
    {
      const Handle file(CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr));
      check(file.h != INVALID_HANDLE_VALUE, "create map save");
      DWORD written = 0;
      check(
        WriteFile(file.h, text.data(), static_cast<DWORD>(text.size()), &written, nullptr) && written == text.size() &&
          FlushFileBuffers(file.h),
        "write map save"
      );
    }
  }

  uint32_t MapEdit::add(MapObject object)
  {
    object.id = nextId++;
    object.source = 0;
    objects.push_back(object);
    return object.id;
  }

  MapObject* MapEdit::find(uint32_t id)
  {
    return const_cast<MapObject*>(std::as_const(*this).find(id));
  }

  const MapObject* MapEdit::find(uint32_t id) const
  {
    const auto it = std::find_if(objects.begin(), objects.end(), [=](const MapObject& o) { return o.id == id; });
    return it == objects.end() ? nullptr : &*it;
  }

  bool MapEdit::erase(uint32_t id)
  {
    return std::erase_if(objects, [=](const MapObject& o) { return o.id == id; }) != 0;
  }

  uint32_t MapEdit::duplicate(uint32_t id, Vec3 offset)
  {
    const auto* from = find(id);
    if (!from)
      return 0;
    auto copy = *from;
    copy.world.position = narrow(widen(copy.world.position) + widen(offset));
    return add(copy);
  }

  Transform mapCompose(const Transform& local, const Transform& parent)
  {
    return {
      narrow(transform_vector(parent, widen(local.x))), narrow(transform_vector(parent, widen(local.y))),
      narrow(transform_vector(parent, widen(local.z))), narrow(transform_point(parent, widen(local.position)))
    };
  }

  MapPose mapPose(const Transform& t)
  {
    MapPose pose;
    pose.position = t.position;
    Vec3d x = widen(t.x), y = widen(t.y), z = widen(t.z);
    const double sx = norm(x), sy = norm(y), sz = norm(z);
    const bool mirrored = dot(cross(x, y), z) < 0;
    pose.scale = narrow({mirrored ? -sx : sx, sy, sz});

    // Orthonormalize from z then y; authored shear stays in the matrix.
    constexpr double flat = 1e-12;
    if (sz < flat || sy < flat)
      return pose;
    z = z * (1 / sz);
    y = y - z * dot(y, z);
    const double upright = norm(y);
    if (upright < flat)
      return pose;
    y = y * (1 / upright);
    x = cross(y, z);

    const double sin_pitch = std::clamp(z.y, -1., 1.);
    pose.pitch = static_cast<float>(std::asin(sin_pitch) * degrees);
    if (std::abs(sin_pitch) < 0.999999)
    {
      pose.yaw = static_cast<float>(std::atan2(z.x, z.z) * degrees);
      pose.roll = static_cast<float>(std::atan2(-x.y, y.y) * degrees);
    }
    else // yaw and roll turn about the same axis; call it all yaw
      pose.yaw = static_cast<float>(std::atan2(-x.z, x.x) * degrees);
    return pose;
  }

  Transform mapTransform(const MapPose& pose)
  {
    const double yaw = pose.yaw / degrees, pitch = pose.pitch / degrees, roll = pose.roll / degrees;
    const double cy = std::cos(yaw), sy = std::sin(yaw);
    const double cp = std::cos(pitch), sp = std::sin(pitch);
    const double cr = std::cos(roll), sr = std::sin(roll);
    // Row vectors: roll about z, pitch about x (nose up), then heading.
    const Vec3d x{cr * cy + sr * sp * sy, -sr * cp, -cr * sy + sr * sp * cy};
    const Vec3d y{sr * cy - cr * sp * sy, cr * cp, -sr * sy - cr * sp * cy};
    const Vec3d z{cp * sy, sp, cp * cy};
    return {narrow(x * pose.scale.x), narrow(y * pose.scale.y), narrow(z * pose.scale.z), pose.position};
  }

  Transform mapRepose(const Transform& before, const MapPose& to)
  {
    const auto from = mapPose(before);
    if (from.scale.x == 0 || from.scale.y == 0 || from.scale.z == 0)
      return mapTransform(to);

    // Leave every row whose part of the pose is unchanged bit for bit.
    const auto resize = [](Vec3 row, float was, float now)
    {
      return was == now ? row : narrow(widen(row) * (static_cast<double>(now) / was));
    };
    Transform out{
      resize(before.x, from.scale.x, to.scale.x), resize(before.y, from.scale.y, to.scale.y), resize(before.z, from.scale.z, to.scale.z),
      to.position
    };
    if (from.yaw == to.yaw && from.pitch == to.pitch && from.roll == to.roll)
      return out;

    // Express each row in the old orientation, then replay it in the new one.
    const auto old_axes = mapTransform({{}, from.yaw, from.pitch, from.roll});
    const auto new_axes = mapTransform({{}, to.yaw, to.pitch, to.roll});
    const auto rotate = [&](Vec3 row)
    {
      const Vec3d v = widen(row);
      const Vec3d local{dot(v, widen(old_axes.x)), dot(v, widen(old_axes.y)), dot(v, widen(old_axes.z))};
      return narrow(transform_vector(new_axes, local));
    };
    out.x = rotate(out.x);
    out.y = rotate(out.y);
    out.z = rotate(out.z);
    return out;
  }

  // Reads one catalog, which groups the instances of its scene into objects.
  class MapLibrary::Importer
  {
    struct CatalogModel
    {
      uint32_t index = 0;           // in the palette
      std::vector<uint32_t> meshes; // of its parts, in the scene
    };

    MapLibrary& m_library;
    const std::string& m_name;
    Lines m_lines;
    Scene m_scene;
    std::vector<uint32_t> m_moved; // library mesh for each scene mesh, or absent
    std::vector<CatalogModel> m_models;

    void read_header()
    {
      m_lines.next(catalogHeader).end();
      auto r = m_lines.next("space");
      if (r.text() != m_name)
        fail("Map catalog belongs to another space");
      r = m_lines.next("scene");
      const auto mesh_count = r.number<size_t>(1, maxSceneMeshes);
      const auto instance_count = r.number<size_t>(1, maxSceneInstances);
      r.end();
      if (mesh_count != m_scene.meshes.size() || instance_count != m_scene.instances.size())
        fail("Map catalog does not match " + m_name + ".scene; prepare the map data again");
    }

    void read_models()
    {
      auto r = m_lines.next("models");
      const auto count = r.number<uint32_t>(1, maxModels);
      r.end();
      m_models.reserve(count);
      for (uint32_t i = 0; i < count; ++i)
        m_models.push_back(read_model());
    }

    // Both spaces share many props. A model already loaded keeps its first
    // geometry, and the second copy is released with the scene.
    CatalogModel read_model()
    {
      auto r = m_lines.next("model");
      const auto part_count = r.number<uint32_t>(1, maxModelParts);
      MapModel model;
      model.terrain = r.flag();
      model.name = r.text();
      model.solid = false;
      clear_bounds(model);

      const auto known = m_library.m_names.find(model.name);
      const bool fresh = known == m_library.m_names.end();
      CatalogModel out;
      for (uint32_t i = 0; i < part_count; ++i)
      {
        r = m_lines.next("part");
        const auto mesh = r.number<uint32_t>(0, static_cast<uint32_t>(m_scene.meshes.size() - 1));
        const auto pose = r.transform(sceneExtent);
        r.end();
        out.meshes.push_back(mesh);
        if (fresh)
          add_part(model, mesh, pose);
      }
      if (!fresh)
      {
        out.index = known->second;
        require(m_library.m_palette[out.index].parts.size() == part_count, "Map catalogs disagree about a shared model");
        return out;
      }
      model.label = model.terrain ? "Terrain " + model.name.substr(model.name.rfind('/') + 1) : model_label(model.name);
      model.category = model.terrain ? "Terrain" : model_category(model.name);
      out.index = m_library.add_model(std::move(model));
      return out;
    }

    void add_part(MapModel& model, uint32_t scene_mesh, const Transform& pose)
    {
      uint32_t& index = m_moved[scene_mesh];
      if (index == absent)
        index = m_library.add_mesh(std::move(m_scene.meshes[scene_mesh]));
      const Mesh& mesh = m_library.m_geometry[index];
      model.solid |= mesh.solid;
      for (const auto& v : mesh.vertices)
        grow(model, narrow(transform_point(pose, widen(v.position))));
      model.parts.push_back({index, pose});
    }

    // The placements cover the scene's instances exactly once and in order.
    Space read_placements()
    {
      Space space;
      space.name = m_name;
      auto r = m_lines.next("placements");
      const auto count = r.number<uint32_t>(1, static_cast<uint32_t>(maxObjects));
      r.end();
      space.placements.reserve(count);
      space.instances.reserve(m_scene.instances.size());
      for (const auto& instance : m_scene.instances)
        space.instances.push_back(instance.world);

      std::unordered_set<uint64_t> keys;
      uint32_t first = 0;
      for (uint32_t i = 0; i < count; ++i)
      {
        r = m_lines.next("place");
        const auto& model = m_models[r.number<uint32_t>(0, static_cast<uint32_t>(m_models.size() - 1))];
        const auto world = r.transform(sceneExtent);
        r.end();
        require(model.meshes.size() <= m_scene.instances.size() - first, "Map catalog has too many placements");
        for (size_t k = 0; k < model.meshes.size(); ++k)
          require(m_scene.instances[first + k].mesh == model.meshes[k], "Map catalog does not match its scene");

        const auto& model_name = m_library.m_palette[model.index].name;
        auto key = placement_key(model_name, world);
        while (!keys.insert(key).second)
          key = placement_key(model_name, world, key);
        space.placements.push_back({model.index, first, key, world});
        first += static_cast<uint32_t>(model.meshes.size());
      }
      require(first == m_scene.instances.size(), "Map catalog does not cover its scene");
      return space;
    }

  public:
    Importer(MapLibrary& library, const std::string& name, std::string_view catalog, Scene scene)
        : m_library(library), m_name(name), m_lines(catalog), m_scene(std::move(scene)), m_moved(m_scene.meshes.size(), absent)
    {
    }

    Space run()
    {
      read_header();
      read_models();
      auto space = read_placements();
      m_lines.next("end").end();
      m_lines.end();
      return space;
    }
  };

  MapLibrary::MapLibrary(const Path& data)
  {
    add_shapes();
    for (const char* name : spaceNames)
      add_space(data, name);
    m_images.emplace_back();
    for (const Mesh& mesh : m_geometry)
      if (!mesh.texture.empty() && !mesh.texture.starts_with("generated/"))
        m_images.push_back(mesh.texture);
    std::sort(m_images.begin(), m_images.end());
    m_images.erase(std::unique(m_images.begin(), m_images.end()), m_images.end());
  }

  uint32_t MapLibrary::add_mesh(Mesh mesh)
  {
    m_geometry.push_back(std::move(mesh));
    return static_cast<uint32_t>(m_geometry.size() - 1);
  }

  uint32_t MapLibrary::add_model(MapModel model)
  {
    const auto index = static_cast<uint32_t>(m_palette.size());
    m_names.emplace(model.name, index);
    m_palette.push_back(std::move(model));
    return index;
  }

  void MapLibrary::add_shapes()
  {
    // First in the palette and in MapShape order: model( MapShape ) relies on it.
    constexpr struct
    {
      MapShape shape;
      const char* name;
      const char* label;
      Vec3 size;
    } kit[] = {
      {MapShape::Box, "kit/box", "Box", {4, 4, 4}},
      {MapShape::Ramp, "kit/ramp", "Ramp", {8, 3, 14}},
      {MapShape::Cylinder, "kit/cylinder", "Cylinder", {4, 6, 4}},
      {MapShape::Stairs, "kit/stairs", "Stairs", {6, 2, 5}},
      {MapShape::Arch, "kit/arch", "Gate arch", {24, 12, 2}},
      {MapShape::Ground, "kit/ground", "Ground slab", {40, 1, 40}}
    };

    for (const auto& entry : kit)
    {
      MapModel model;
      model.name = entry.name;
      model.label = entry.label;
      model.category = "Kit shapes";
      model.shape = entry.shape;
      model.size = entry.size;
      model.parts.push_back({add_mesh(shape_mesh(entry.shape)), {}});
      if (entry.shape == MapShape::Stairs)
        model.parts.push_back({add_mesh(stair_slope()), {}});
      clear_bounds(model);
      for (const auto& v : m_geometry.back().vertices) // the slope encloses the stairs
        grow(model, v.position);
      add_model(std::move(model));
    }
  }

  void MapLibrary::add_space(const Path& data, const std::string& name)
  {
    const auto file = data / (name + ".catalog");
    plainFile(file);
    const auto size = std::filesystem::file_size(file);
    require(size > 0 && size <= maxText, "Map catalog has an invalid size");
    std::string text(static_cast<size_t>(size), '\0');
    std::ifstream in(file, std::ios::binary);
    require(static_cast<bool>(in.read(text.data(), static_cast<std::streamsize>(size))), "Could not read the map catalog");
    m_spaces.push_back(Importer(*this, name, text, loadScene(data / (name + ".scene"))).run());
  }

  const MapLibrary::Space& MapLibrary::space(const std::string& name) const
  {
    for (const auto& s : m_spaces)
      if (s.name == name)
        return s;
    fail("Unknown map space");
  }

  uint32_t MapLibrary::texture(const std::string& key) const
  {
    const auto it = std::lower_bound(m_images.begin(), m_images.end(), key);
    return it == m_images.end() || *it != key ? 0 : static_cast<uint32_t>(it - m_images.begin());
  }

  uint32_t MapLibrary::model(const std::string& name) const
  {
    const auto it = m_names.find(name);
    if (it == m_names.end())
      fail("Model is not part of the installed game: " + name);
    return it->second;
  }

  uint32_t MapLibrary::model(MapShape shape) const
  {
    require(shape > MapShape::None && shape <= MapShape::Ground, "Unknown kit shape");
    return static_cast<uint32_t>(shape) - 1;
  }

  MapEdit MapLibrary::original(const std::string& name) const
  {
    const auto& shipped = space(name);
    const bool cave = name == "cave_track";
    MapEdit edit;
    edit.space = name;
    edit.title = cave ? "Cave Track" : "Saharr";
    edit.objects.reserve(shipped.placements.size());
    for (const auto& placement : shipped.placements)
    {
      MapObject object;
      object.id = object.source = edit.nextId++;
      object.model = placement.model;
      object.world = placement.world;
      edit.objects.push_back(object);
    }

    const auto line = ridingLine(cave);
    const Vec3 start = line[0], ahead = line[1];
    edit.spawn = start;
    edit.spawnYaw = std::atan2(ahead.x - start.x, ahead.z - start.z);
    // The riding line floats above the road. Put the feet on the surface below it.
    if (const auto road = pick(edit, {start.x, start.y + 2, start.z}, {0, -1, 0}, 40))
      edit.spawn = road.point;
    return edit;
  }

  MapEdit MapLibrary::blank(const std::string& name, float ground_size) const
  {
    require(ground_size >= 10 && ground_size <= 4000, "Ground must be 10 to 4000 metres wide");
    space(name); // throws if unknown
    MapEdit edit;
    edit.space = name;
    edit.title = "New map";
    edit.blank = true;

    MapObject ground;
    ground.model = model(MapShape::Ground);
    ground.world = mapTransform({{}, 0, 0, 0, {ground_size, 2, ground_size}});
    ground.color = 0xffc9a878; // sand, unless some terrain has a texture to borrow
    for (const auto& m : m_palette)
    {
      const auto image = m.terrain ? texture(m_geometry[m.parts[0].mesh].texture) : 0;
      if (!image)
        continue;
      ground.texture = image;
      ground.color = white;
      ground.tile = 10;
      break;
    }
    edit.add(ground);
    return edit;
  }

  void MapLibrary::validate(const MapEdit& edit) const
  {
    const auto& placements = space(edit.space).placements;
    require(printable(edit.title, 48), "Map title must be 1 to 48 plain characters");
    require(edit.objects.size() <= maxObjects, "This map has too many objects");
    std::unordered_set<uint32_t> ids;
    ids.reserve(edit.objects.size());
    std::vector<bool> used(placements.size());
    for (const auto& object : edit.objects)
    {
      require(object.id && object.id < edit.nextId && ids.insert(object.id).second, "Map object identifiers are inconsistent");
      require(object.model < m_palette.size() && object.texture < m_images.size(), "Map object uses an unknown model or texture");
      require(object.tile >= minTile && object.tile <= maxTile, "Texture repeat must be 0.1 to 1000 metres");
      if (object.original())
      {
        const size_t i = object.source - 1;
        require(
          !edit.blank && i < placements.size() && !used[i] && placements[i].model == object.model,
          "Map object does not match the original map"
        );
        used[i] = true;
        // Shipped transforms are trusted, even beyond the limits for edits.
        if (same(object.world, placements[i].world))
          continue;
      }
      const auto& world = object.world;
      const double volume = dot(cross(widen(world.x), widen(world.y)), widen(world.z));
      require(within(world.position, maxPosition), "An object is too far from the map centre");
      require(
        within(world.x, maxScale) && within(world.y, maxScale) && within(world.z, maxScale) && std::abs(volume) > 1e-9,
        "An object has an invalid size"
      );
    }
    require(reachable(edit.spawn), "The spawn point is outside the playable area (985 m from the centre, height -90 to 280 m)");
    require(std::abs(edit.spawnYaw) <= maxAngle, "Invalid spawn direction");
    validate_course(edit.course);
  }

  Scene MapLibrary::compose(const MapEdit& edit) const
  {
    validate(edit);
    const auto& shipped = space(edit.space);
    std::map<MeshVariant, uint32_t> variants; // to index in out.meshes
    Scene out;
    size_t total = 0;
    for (const auto& object : edit.objects)
    {
      const auto& model = m_palette[object.model];
      // Untouched objects keep the exact staged instance matrices.
      const Transform* staged = nullptr;
      if (object.original())
      {
        const auto& placement = shipped.placements[object.source - 1];
        if (same(placement.world, object.world))
          staged = &shipped.instances[placement.first];
      }
      for (size_t k = 0; k < model.parts.size(); ++k)
      {
        const auto& part = model.parts[k];
        const Mesh& source = m_geometry[part.mesh];
        MeshVariant variant{part.mesh, tint(source.color, object.color), source.solid && object.solid};
        if (!variant.solid && !(variant.color >> 24))
          continue;
        const bool textured = model.shape != MapShape::None && object.texture && source.color;
        if (textured)
        {
          variant.texture = object.texture;
          variant.tile = object.tile;
          variant.width = static_cast<float>(norm(widen(object.world.x)));
          variant.height = static_cast<float>(norm(widen(object.world.y)));
          variant.depth = static_cast<float>(norm(widen(object.world.z)));
        }
        const auto [it, fresh] = variants.try_emplace(variant, static_cast<uint32_t>(out.meshes.size()));
        if (fresh)
        {
          total += byte_size(source);
          require(out.meshes.size() < maxSceneMeshes && total <= maxGeometry, "This map needs too much memory");
          if (textured)
          {
            out.meshes.push_back(shape_mesh(model.shape, {variant.width, variant.height, variant.depth}, variant.tile));
            out.meshes.back().texture = m_images[variant.texture];
          }
          else
            out.meshes.push_back(source);
          out.meshes.back().color = variant.color;
          out.meshes.back().solid = variant.solid;
        }
        require(out.instances.size() < maxSceneInstances, "This map has too many model parts");
        out.instances.push_back({it->second, staged ? staged[k] : mapCompose(part.world, object.world)});
      }
    }
    require(!out.instances.empty(), "Place at least one object first");
    return out;
  }

  void MapLibrary::bounds(const MapObject& object, Vec3& low, Vec3& high) const
  {
    const auto& model = m_palette.at(object.model);
    enclose(object.world, model.low, model.high, low, high);
  }

  MapHit MapLibrary::pick(const MapEdit& edit, Vec3 origin, Vec3 direction, float range, bool terrain, uint32_t ignore) const
  {
    MapHit best;
    const Vec3d start = widen(origin);
    const double size = norm(widen(direction));
    if (!(size > 0) || !std::isfinite(size) || !(range > 0))
      return best;
    const Vec3d ray = widen(direction) * (1 / size);
    double nearest = range;
    for (const auto& object : edit.objects)
    {
      const auto& model = m_palette.at(object.model);
      if (object.id == ignore || (model.terrain && !terrain))
        continue;
      Vec3 low, high;
      enclose(object.world, model.low, model.high, low, high);
      if (!ray_box(start, ray, low, high, nearest))
        continue;
      // A bare collider can only be picked by its invisible faces.
      const bool any_visible =
        std::any_of(model.parts.begin(), model.parts.end(), [&](const Instance& p) { return visible(m_geometry[p.mesh]); });
      for (const auto& part : model.parts)
      {
        const Mesh& mesh = m_geometry[part.mesh];
        if (any_visible && !visible(mesh))
          continue;
        const auto world = mapCompose(part.world, object.world);
        for (size_t i = 0; i < mesh.indices.size(); i += 3)
        {
          const Vec3d a = widen(mesh.vertices[mesh.indices[i]].position);
          const Vec3d b = widen(mesh.vertices[mesh.indices[i + 1]].position);
          const Vec3d c = widen(mesh.vertices[mesh.indices[i + 2]].position);
          if (ray_triangle(start, ray, transform_point(world, a), transform_vector(world, b - a), transform_vector(world, c - a), nearest))
            best = {object.id, static_cast<float>(nearest), narrow(start + ray * nearest)};
        }
      }
    }
    return best;
  }

  std::string MapLibrary::encode(const MapEdit& edit) const
  {
    validate(edit);
    const auto& placements = space(edit.space).placements;
    const auto& course = edit.course;
    Writer w;
    w.word(mapHeader).line();
    w.word("title").word(edit.title).line();
    w.word("space").word(edit.space).flag(edit.blank).line();
    w.word("spawn").vec(edit.spawn).number(edit.spawnYaw).line();
    w.word("course").number(course.laps).flag(course.circuit).flag(course.plane).line();
    for (const auto& gate : course.gates)
      w.word("gate").vec(gate.position).number(gate.radius).line();
    for (const auto& pickup : course.pickups)
      w.word("pickup").number(static_cast<int>(pickup.kind)).vec(pickup.position).number(pickup.yaw).line();

    // Added objects name models and textures by their order of first use in the
    // file. Texture 0 is plain.
    std::map<uint32_t, uint32_t> models, textures;
    std::vector<bool> kept(placements.size());
    for (const auto& object : edit.objects)
    {
      if (object.original())
      {
        const auto& placement = placements[object.source - 1];
        kept[object.source - 1] = true;
        if (same(placement.world, object.world) && object.color == white && object.solid)
          continue;
        w.word("move").hex(placement.key);
        write_state(w, object);
        continue;
      }
      const auto& model = m_palette[object.model];
      const uint32_t texture = model.shape == MapShape::None ? 0 : object.texture;
      if (models.try_emplace(object.model, static_cast<uint32_t>(models.size())).second)
        w.word("model").word(model.name).line();
      if (texture && textures.try_emplace(texture, static_cast<uint32_t>(textures.size() + 1)).second)
        w.word("texture").word(m_images[texture]).line();
      w.word("add").number(models[object.model]).number(texture ? textures[texture] : 0u);
      write_state(w, object);
    }
    if (!edit.blank)
      for (size_t i = 0; i < kept.size(); ++i)
        if (!kept[i])
          w.word("hide").hex(placements[i].key).line();
    w.word("end").line();
    require(w.out.size() <= maxText, "This map is too large to save");
    return std::move(w.out);
  }

  MapEdit MapLibrary::decode(const std::string& text) const
  {
    require(text.size() <= maxText, "Saved map has an invalid size");
    Lines lines(text);
    lines.next(mapHeader).end();
    const auto title = lines.next("title").text();
    auto r = lines.next("space");
    const std::string name(r.word());
    const bool is_blank = r.flag();
    r.end();

    MapEdit edit;
    if (is_blank)
    {
      edit.space = name;
      edit.blank = true;
    }
    else
      edit = original(name);
    edit.title = title;
    const auto& placements = space(name).placements;
    auto& course = edit.course;
    r = lines.next("spawn");
    edit.spawn = r.vec(maxPosition);
    edit.spawnYaw = r.real(maxAngle);
    r.end();
    r = lines.next("course");
    course.laps = r.number(1, maxLaps);
    course.circuit = r.flag();
    course.plane = r.flag();
    r.end();

    std::unordered_map<uint64_t, uint32_t> by_key;
    if (!is_blank)
      for (uint32_t i = 0; i < placements.size(); ++i)
        by_key.emplace(placements[i].key, i);
    std::vector<bool> hidden(placements.size()), changed(placements.size());
    const auto read_placement = [&]
    {
      const auto it = by_key.find(r.number<uint64_t>(0, std::numeric_limits<uint64_t>::max(), 16));
      require(it != by_key.end(), "This map changes an original object that is not in the installed game");
      require(!hidden[it->second] && !changed[it->second], "Map data: object changed twice");
      return it->second;
    };

    std::vector<uint32_t> models, textures{0};
    for (;;)
    {
      r = lines.next();
      const auto kind = r.word();
      if (kind == "end")
        break;
      if (kind == "gate")
      {
        require(course.gates.size() < maxGates, "This course has too many gates");
        course.gates.push_back(read_gate(r));
      }
      else if (kind == "pickup")
      {
        require(course.pickups.size() < maxPickups, "This course has too many pickups");
        course.pickups.push_back(read_pickup(r));
      }
      else if (kind == "model")
      {
        require(models.size() < m_palette.size(), "Map data: too many models");
        models.push_back(model(r.text()));
      }
      else if (kind == "texture")
      {
        require(textures.size() <= m_images.size(), "Map data: too many textures");
        const auto key = r.text();
        const auto index = texture(key);
        if (!index)
          fail("Texture is not part of the installed game: " + key);
        textures.push_back(index);
      }
      else if (kind == "add")
      {
        require(edit.objects.size() < maxObjects, "This map has too many objects");
        require(!models.empty(), "Map data: object without a model");
        MapObject object;
        object.model = models[r.number<size_t>(0, models.size() - 1)];
        object.texture = textures[r.number<size_t>(0, textures.size() - 1)];
        read_state(r, object);
        edit.add(object);
      }
      else if (kind == "move")
      {
        // Originals keep their placement order until the hidden ones are erased.
        const auto i = read_placement();
        changed[i] = true;
        read_state(r, edit.objects[i]);
      }
      else if (kind == "hide")
      {
        hidden[read_placement()] = true;
        r.end();
      }
      else
        fail("Map data: unknown record");
    }
    r.end();
    lines.end();
    std::erase_if(edit.objects, [&](const MapObject& o) { return o.source && hidden[o.source - 1]; });
    validate(edit);
    return edit;
  }

  void MapLibrary::save(int slot, const MapEdit& edit) const
  {
    const auto text = encode(edit);
    const auto file = slot_file(slot, "map"), staged = slot_file(slot, "new");
    {
      Handle current;
      uint64_t size = 0;
      open_slot(file, GENERIC_READ, current, size); // refuse to replace a link
    }
    discard(staged);
    write_new(staged, text);
    check(MoveFileExW(staged.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != FALSE, "commit map save");
  }

  MapEdit MapLibrary::load(int slot) const
  {
    std::string text;
    require(read_slot(slot, text), "This map slot is empty");
    return decode(text);
  }

  void MapLibrary::remove(int slot) const
  {
    discard(slot_file(slot, "map"));
  }

  std::vector<MapSlot> MapLibrary::slots() const
  {
    std::vector<MapSlot> out(slotCount);
    for (int i = 0; i < slotCount; ++i)
    {
      auto& slot = out[i];
      try
      {
        std::string text;
        if (!read_slot(i + 1, text))
          continue;
        slot.used = true;
        auto edit = decode(text);
        slot.title = std::move(edit.title);
        slot.space = std::move(edit.space);
        slot.blank = edit.blank;
      }
      catch (const std::exception& error)
      {
        slot.used = true;
        slot.error = error.what();
      }
    }
    return out;
  }
}
