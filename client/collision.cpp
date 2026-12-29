#include "runtime.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>

namespace sky
{
  namespace
  {
    constexpr double inf = std::numeric_limits<double>::infinity();
    constexpr double walkableY = 0.65;  // least upward normal of a floor, about 49 degrees
    constexpr double skin = 0.00025;    // metres, well below a visible gap
    constexpr double supportGap = 0.02; // metres below the feet that still count as standing

    // Meshes stay in compact float model space. Predicates run in double, after the
    // instance transform, which need not be orthogonal or invertible.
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

    Vec3d operator*(Vec3d v, double s)
    {
      return {v.x * s, v.y * s, v.z * s};
    }

    double dot(Vec3d a, Vec3d b)
    {
      return a.x * b.x + a.y * b.y + a.z * b.z;
    }

    Vec3d cross(Vec3d a, Vec3d b)
    {
      return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
    }

    double length(Vec3d v)
    {
      return std::sqrt(dot(v, v));
    }

    bool finite(Vec3d v)
    {
      return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
    }

    bool finite(Vec3 v)
    {
      return finite(widen(v));
    }

    bool finite(const Transform& t)
    {
      return finite(t.position) && finite(t.x) && finite(t.y) && finite(t.z);
    }

    Vec3d minimum(Vec3d a, Vec3d b)
    {
      return {std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z)};
    }

    Vec3d maximum(Vec3d a, Vec3d b)
    {
      return {std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z)};
    }

    double component(Vec3d v, int axis)
    {
      return axis == 0 ? v.x : axis == 1 ? v.y : v.z;
    }

    int longest_axis(Vec3d span)
    {
      if (span.x >= span.y && span.x >= span.z)
        return 0;
      return span.y >= span.z ? 1 : 2;
    }

    Vec3d transformed(const Transform& t, Vec3d v)
    {
      return widen(t.position) + widen(t.x) * v.x + widen(t.y) * v.y + widen(t.z) * v.z;
    }

    struct Box
    {
      Vec3d min{inf, inf, inf}, max{-inf, -inf, -inf};

      void add(const Box& other)
      {
        min = minimum(min, other.min);
        max = maximum(max, other.max);
      }
    };

    Box transformed(const Transform& t, const Box& box)
    {
      const Vec3d x0 = widen(t.x) * box.min.x, x1 = widen(t.x) * box.max.x;
      const Vec3d y0 = widen(t.y) * box.min.y, y1 = widen(t.y) * box.max.y;
      const Vec3d z0 = widen(t.z) * box.min.z, z1 = widen(t.z) * box.max.z;
      return {
        widen(t.position) + minimum(x0, x1) + minimum(y0, y1) + minimum(z0, z1),
        widen(t.position) + maximum(x0, x1) + maximum(y0, y1) + maximum(z0, z1)
      };
    }

    // A point or a body moving along start + motion * t for t in [0, end]. Queries
    // lower end to the nearest contact found so far.
    struct Cast
    {
      Vec3d start, motion;
      Vec3d extent; // half size of the body around start, zero for a point
      double end;

      bool reaches(const Box& box, double& entry) const
      {
        entry = 0;
        double exit = end;
        const Vec3d low = (box.min - extent) - start, high = (box.max + extent) - start;
        for (int axis = 0; axis < 3; ++axis)
        {
          const double speed = component(motion, axis);
          const double l = component(low, axis), h = component(high, axis);
          if (speed == 0)
          {
            if (l > 0 || h < 0)
              return false;
            continue;
          }
          const double t0 = l / speed, t1 = h / speed;
          entry = std::max(entry, std::min(t0, t1));
          exit = std::min(exit, std::max(t0, t1));
          if (entry > exit)
            return false;
        }
        return true;
      }
    };

    // Balanced box hierarchy: one over the placed instances and one per mesh, shared
    // by its instances. Leaves are ranges of ids, so no transformed face is stored.
    struct Index
    {
      static constexpr uint32_t leafSize = 8;

      // The left child of a branch directly follows it.
      struct Node
      {
        Box box;
        uint32_t begin; // leaf: first position in ids, branch: right child
        uint32_t count; // leaf: number of ids, branch: 0
      };

      std::vector<Node> nodes;
      std::vector<uint32_t> ids;

      void build(const std::vector<Box>& boxes)
      {
        if (boxes.empty())
          return;
        if (boxes.size() > std::numeric_limits<uint32_t>::max())
          throw std::length_error("collision index too large");
        ids.resize(boxes.size());
        std::iota(ids.begin(), ids.end(), uint32_t(0));
        split(boxes, 0, static_cast<uint32_t>(boxes.size()));
      }

      uint32_t split(const std::vector<Box>& boxes, uint32_t start, uint32_t count)
      {
        // Centres are kept doubled; only their order and spread matter.
        Box box, centres;
        for (uint32_t k = start; k < start + count; ++k)
        {
          const Box& item = boxes[ids[k]];
          const Vec3d centre = item.min + item.max;
          box.add(item);
          centres.add({centre, centre});
        }
        const auto node = static_cast<uint32_t>(nodes.size());
        nodes.push_back({box, start, count});
        if (count <= leafSize)
          return node;

        const int axis = longest_axis(centres.max - centres.min);
        const auto centre = [&](uint32_t id)
        {
          return component(boxes[id].min, axis) + component(boxes[id].max, axis);
        };
        const uint32_t half = count / 2;
        const auto begin = ids.begin() + start;
        std::nth_element(begin, begin + half, begin + count, [&](uint32_t a, uint32_t b) { return centre(a) < centre(b); });
        split(boxes, start, half);
        const uint32_t right = split(boxes, start + half, count - half);
        nodes[node].begin = right;
        nodes[node].count = 0;
        return node;
      }

      // Calls visitId for every id in a leaf the cast reaches, nearer branch first.
      // The caller has already tested the box of this node.
      template <class WorldBox, class Visit>
      void visit(uint32_t n, const Cast& cast, const WorldBox& world_box, const Visit& visit_id) const
      {
        const Node& node = nodes[n];
        if (node.count != 0)
        {
          for (uint32_t k = node.begin; k < node.begin + node.count; ++k)
            visit_id(ids[k]);
          return;
        }

        struct Branch
        {
          uint32_t node;
          bool reached;
          double entry;
        };
        const auto branch = [&](uint32_t child)
        {
          double entry;
          const bool reached = cast.reaches(world_box(nodes[child].box), entry);
          return Branch{child, reached, entry};
        };
        Branch first = branch(n + 1), second = branch(node.begin);
        if (second.reached && (!first.reached || second.entry < first.entry))
          std::swap(first, second);
        if (first.reached)
          visit(first.node, cast, world_box, visit_id);
        if (second.reached && second.entry <= cast.end) // the first may have shortened the cast
          visit(second.node, cast, world_box, visit_id);
      }
    };

    // The collidable part of one mesh, in model space.
    struct Geometry
    {
      struct Face
      {
        uint32_t a, b, c;
      };

      std::vector<Vec3> positions;
      std::vector<Face> faces;
      Index index;

      void build(const Mesh& mesh)
      {
        if (mesh.indices.size() % 3 != 0)
          throw std::invalid_argument("incomplete collision triangle");
        if (mesh.indices.empty())
          return;
        positions.reserve(mesh.vertices.size());
        for (const Vertex& v : mesh.vertices)
        {
          if (!finite(v.position))
            throw std::invalid_argument("non-finite collision vertex");
          positions.push_back(v.position);
        }

        const size_t count = mesh.indices.size() / 3;
        faces.reserve(count);
        std::vector<Box> boxes;
        boxes.reserve(count);
        for (size_t i = 0; i < mesh.indices.size(); i += 3)
        {
          const Face face{mesh.indices[i], mesh.indices[i + 1], mesh.indices[i + 2]};
          if (std::max({face.a, face.b, face.c}) >= positions.size())
            throw std::invalid_argument("collision vertex index out of range");
          const Vec3d a = widen(positions[face.a]);
          const Vec3d b = widen(positions[face.b]);
          const Vec3d c = widen(positions[face.c]);
          const Vec3d normal = cross(b - a, c - a);
          if (dot(normal, normal) == 0)
            continue;
          faces.push_back(face);
          boxes.push_back({minimum(minimum(a, b), c), maximum(maximum(a, b), c)});
        }
        index.build(boxes);
      }
    };

    // Uses the triangle itself, never the visual normals or the winding. The end of
    // the cast is inclusive, so a floor query may have a window of zero height.
    bool ray_face(const Cast& cast, Vec3d a, Vec3d b, Vec3d c, bool floor_only, double& time)
    {
      const Vec3d ab = b - a, ac = c - a, normal = cross(ab, ac);
      const double area2 = dot(normal, normal), speed = dot(normal, cast.motion);
      if (speed == 0 || (floor_only && normal.y * normal.y < walkableY * walkableY * area2))
        return false;
      time = dot(normal, a - cast.start) / speed;
      if (time < 0 || time > cast.end)
        return false;
      // Barycentric coordinates, scaled by area2.
      const Vec3d p = (cast.start - a) + cast.motion * time;
      const double u = dot(cross(p, ac), normal), v = dot(cross(ab, p), normal);
      const double tolerance = 1e-12 * area2;
      return u >= -tolerance && v >= -tolerance && u + v <= area2 + tolerance;
    }

    // An upright octagonal prism with a pyramid at each end. The tapered sole keeps
    // the feet on a slope without intersecting it.
    struct Body
    {
      static constexpr double diagonal = 0.7071067811865475244;
      static constexpr double sin8 = 0.3826834323650897717, cos8 = 0.9238795325112867561; // pi / 8
      double radius, halfHeight, bevel;
      // Separating axis candidates, one per pair of opposite faces or parallel edges.
      std::array<Vec3d, 12> normals{};
      std::array<Vec3d, 13> edges{};

      Body(double r, double height) : radius(r), halfHeight(height / 2), bevel(std::min(height / 2, 1.25 * r))
      {
        static constexpr Vec3d sides[4] = {{cos8, 0, sin8}, {sin8, 0, cos8}, {-sin8, 0, cos8}, {-cos8, 0, sin8}};
        static constexpr Vec3d corners[8] = {{1, 0, 0},  {diagonal, 0, diagonal},   {0, 0, 1},  {-diagonal, 0, diagonal},
                                             {-1, 0, 0}, {-diagonal, 0, -diagonal}, {0, 0, -1}, {diagonal, 0, -diagonal}};
        for (size_t i = 0; i < 4; ++i)
        {
          const Vec3d side = sides[i];
          normals[i] = side;
          normals[4 + i] = {side.x * bevel, r * cos8, side.z * bevel};
          normals[8 + i] = {side.x * bevel, -r * cos8, side.z * bevel};
          edges[i] = {-side.z, 0, side.x};
        }
        for (size_t i = 0; i < 8; ++i)
          edges[4 + i] = {r * corners[i].x, bevel, r * corners[i].z};
        edges[12] = {0, 1, 0};
      }

      // Distance from the centre to the furthest point of the body along n.
      double support(Vec3d n) const
      {
        const double x = std::abs(n.x), y = std::abs(n.y), z = std::abs(n.z);
        const double ring = radius * std::max(std::max(x, z), (x + z) * diagonal);
        return std::max(y * halfHeight, y * (halfHeight - bevel) + ring);
      }
    };

    struct Contact
    {
      bool found = false;
      double time = 1; // fraction of the motion that is free
      Vec3d normal{};  // away from the surface
      double penetration = 0;

      bool walkable() const
      {
        return found && normal.y >= walkableY;
      }
    };

    // Separating axis test over a whole motion: translation preserves the axes, so
    // each one yields the interval of time in which the projections overlap.
    struct SweptTriangle
    {
      const Body& body;
      Vec3d a, b, c; // relative to the centre of the body
      Vec3d motion;
      double exit;
      double enter = -inf;
      Vec3d entryNormal{};
      double depth = inf; // least overlap at the start
      Vec3d overlapNormal{};

      // False once the axis proves that the body never touches the triangle.
      bool overlaps(Vec3d axis)
      {
        const double size = length(axis);
        if (size == 0)
          return true; // parallel edges
        const Vec3d n = axis * (1 / size);
        const double pa = dot(a, n), pb = dot(b, n), pc = dot(c, n), reach = body.support(n);
        const double low = std::min({pa, pb, pc}) - reach, high = std::max({pa, pb, pc}) + reach;
        const double overlap = std::min(-low, high);
        if (overlap < depth)
        {
          depth = overlap;
          overlapNormal = -low < high ? n * (-1) : n;
        }

        // A body that only grazes the triangle along a static axis cannot enter it.
        // Without the skin, coplanar mesh seams would catch it.
        const double speed = dot(motion, n);
        if (std::abs(speed) < 1e-12)
          return low < -skin && high > skin;

        const bool positive = speed > 0;
        const double first = (positive ? low : high) / speed;
        const double last = (positive ? high : low) / speed;
        if (first > enter)
        {
          enter = first;
          entryNormal = positive ? n * (-1) : n;
        }
        exit = std::min(exit, last);
        return exit >= 0 && enter <= exit;
      }
    };

    Contact sweep_face(const Cast& cast, const Body& body, Vec3d a, Vec3d b, Vec3d c)
    {
      SweptTriangle sweep{body, a - cast.start, b - cast.start, c - cast.start, cast.motion, cast.end};
      const Vec3d edges[3] = {sweep.b - sweep.a, sweep.c - sweep.b, sweep.a - sweep.c};
      const Vec3d face = cross(edges[0], sweep.c - sweep.a);
      if (dot(face, face) == 0 || !sweep.overlaps(face))
        return {};
      for (const Vec3d& normal : body.normals)
        if (!sweep.overlaps(normal))
          return {};
      for (const Vec3d& edge : edges)
        for (const Vec3d& body_edge : body.edges)
          if (!sweep.overlaps(cross(edge, body_edge)))
            return {};

      if (sweep.enter >= 0)
        return {true, sweep.enter, sweep.entryNormal, 0};
      // Already touching. Permit any motion out of the contact; never eject or
      // teleport the player across an adjoining face.
      if (dot(cast.motion, sweep.overlapNormal) >= -1e-12)
        return {};
      return {true, 0, sweep.overlapNormal, sweep.depth};
    }

    // Stop just short of a contact. The clearance is measured along the path and
    // survives the conversion back to floats at world scale.
    Vec3d advance(Vec3d feet, Vec3d motion, double time)
    {
      const double distance = length(motion);
      return distance == 0 ? feet : feet + motion * std::max(0.0, time - skin / distance);
    }

    // Turn motion along the crease between the plane just hit and any earlier plane
    // it still enters. False if the planes leave no way out.
    bool follow_crease(Vec3d& motion, Vec3d incoming, Vec3d normal, std::span<const Vec3d> earlier)
    {
      const auto enters = [&](Vec3d plane)
      {
        return dot(motion, plane) < -1e-10;
      };
      for (const Vec3d& plane : earlier)
      {
        if (!enters(plane))
          continue;
        const Vec3d crease = cross(normal, plane);
        const double size2 = dot(crease, crease);
        if (size2 < 1e-12)
          return false;
        motion = crease * (dot(incoming, crease) / size2);
        if (std::ranges::any_of(earlier, enters))
          return false;
      }
      return true;
    }
  }

  // Copies what it needs, so the source scene may be released.
  struct Collision::State
  {
    std::vector<Geometry> geometry; // by mesh, empty unless a solid instance uses it
    std::vector<Instance> instances;
    Index space;

    explicit State(const Scene& scene) : geometry(scene.meshes.size())
    {
      std::vector<bool> built(geometry.size());
      std::vector<Box> boxes;
      instances.reserve(scene.instances.size());
      boxes.reserve(scene.instances.size());
      for (const Instance& item : scene.instances)
      {
        if (item.mesh >= geometry.size())
          throw std::invalid_argument("collision mesh index out of range");
        const Mesh& mesh = scene.meshes[item.mesh];
        if (!mesh.solid)
          continue;
        if (!finite(item.world))
          throw std::invalid_argument("non-finite collision instance");
        Geometry& shape = geometry[item.mesh];
        if (!built[item.mesh])
        {
          shape.build(mesh);
          built[item.mesh] = true;
        }
        if (shape.index.nodes.empty())
          continue;
        boxes.push_back(transformed(item.world, shape.index.nodes.front().box));
        instances.push_back(item);
      }
      space.build(boxes);
    }

    // Calls visitFace with the world corners of every triangle near the cast, which
    // visitFace may shorten.
    template <class Visit> void query(const Cast& cast, const Visit& visit_face) const
    {
      double entry;
      if (space.nodes.empty() || !cast.reaches(space.nodes.front().box, entry))
        return;
      const auto visit_instance = [&](uint32_t id)
      {
        const Instance& item = instances[id];
        const Geometry& shape = geometry[item.mesh];
        const auto world_box = [&](const Box& box)
        {
          return transformed(item.world, box);
        };
        if (!cast.reaches(world_box(shape.index.nodes.front().box), entry))
          return;
        const auto corner = [&](uint32_t vertex)
        {
          return transformed(item.world, widen(shape.positions[vertex]));
        };
        shape.index.visit(
          0, cast, world_box,
          [&](uint32_t face)
          {
            const auto [a, b, c] = shape.faces[face];
            visit_face(corner(a), corner(b), corner(c));
          }
        );
      };
      space.visit(0, cast, [](const Box& box) -> const Box& { return box; }, visit_instance);
    }

    // Shortens the cast to the nearest triangle.
    bool line(Cast& cast, bool floor_only) const
    {
      bool found = false;
      query(
        cast,
        [&](Vec3d a, Vec3d b, Vec3d c)
        {
          double time;
          if (ray_face(cast, a, b, c, floor_only, time))
          {
            cast.end = time;
            found = true;
          }
        }
      );
      return found;
    }

    // First contact of a body standing at feet. Of simultaneous contacts, the one
    // that opposes the motion most.
    Contact sweep(Vec3d feet, Vec3d motion, const Body& body) const
    {
      Cast cast{feet + Vec3d{0, body.halfHeight, 0}, motion, {body.radius, body.halfHeight, body.radius}, 1};
      Contact nearest;
      query(
        cast,
        [&](Vec3d a, Vec3d b, Vec3d c)
        {
          const Contact contact = sweep_face(cast, body, a, b, c);
          if (!contact.found)
            return;
          if (!nearest.found || contact.time < nearest.time || dot(motion, contact.normal) < dot(motion, nearest.normal))
          {
            nearest = contact;
            cast.end = contact.time;
          }
        }
      );
      return nearest;
    }

    struct Slide
    {
      Vec3d feet;
      bool hitWall = false;
    };

    Slide slide(Vec3d feet, Vec3d motion, const Body& body, bool grounded) const
    {
      Slide result{feet};
      std::array<Vec3d, 5> planes{};
      for (size_t i = 0; i < planes.size() && dot(motion, motion) > 1e-16; ++i)
      {
        const Contact contact = sweep(result.feet, motion, body);
        if (!contact.found)
        {
          result.feet = result.feet + motion;
          return result;
        }
        result.feet = advance(result.feet, motion, contact.time);
        motion = motion * (1 - contact.time);

        Vec3d normal = contact.normal;
        if (std::abs(normal.y) < walkableY)
          result.hitWall = true;
        const bool too_steep = normal.y > 0 && normal.y < walkableY;
        const bool pushing_in = motion.y <= 0 && motion.x * normal.x + motion.z * normal.z < 0;
        if (grounded && too_steep && pushing_in)
        {
          // Don't climb steep walls by pushing horizontally.
          normal.y = 0;
          normal = normal * (1 / length(normal));
        }
        planes[i] = normal;

        const Vec3d incoming = motion;
        const double inward = dot(motion, normal);
        if (inward < 0)
        {
          if (grounded && normal.y >= walkableY)
            motion.y -= inward / normal.y; // keep the requested ground-plane speed
          else
            motion = motion - normal * inward;
        }
        if (!follow_crease(motion, incoming, normal, std::span(planes).first(i)))
          return result;
      }
      return result;
    }

    // Some spawn points round a few millimetres into the road.
    Vec3d lift_out(Vec3d feet, const Contact& ground, const Body& body) const
    {
      if (ground.penetration <= 0 || ground.penetration > supportGap * ground.normal.y)
        return feet;
      const Vec3d lift{0, ground.penetration / ground.normal.y + skin, 0};
      return sweep(feet, lift, body).found ? feet : feet + lift;
    }

    // Lower the feet onto a walkable surface at most drop metres below.
    bool land(Vec3d& feet, double drop, const Body& body) const
    {
      const Vec3d down{0, -drop, 0};
      const Contact ground = sweep(feet, down, body);
      if (!ground.walkable())
        return false;
      feet = advance(feet, down, ground.time);
      return true;
    }

    // Retry a blocked walk from step height. Returns blocked, where the plain slide
    // ended, unless the raised path lands further along.
    Vec3d step_over(Vec3d feet, Vec3d motion, Vec3d blocked, double step, const Body& body) const
    {
      const Vec3d lift{0, step, 0};
      const Contact ceiling = sweep(feet, lift, body);
      const Vec3d raised = ceiling.found ? advance(feet, lift, ceiling.time) : feet + lift;
      Vec3d over = slide(raised, {motion.x, 0, motion.z}, body, true).feet;
      if (!land(over, std::max(0.0, over.y - feet.y) + step, body))
        return blocked;
      const bool within_step = over.y <= feet.y + step + skin;
      const double gain = (over.x - blocked.x) * motion.x + (over.z - blocked.z) * motion.z;
      return within_step && gain > skin * std::hypot(motion.x, motion.z) ? over : blocked;
    }
  };

  Collision::Collision(const Scene& scene) : m_state(new State(scene))
  {
  }

  Collision::~Collision()
  {
    delete m_state;
  }

  bool Collision::floor(Vec3 pos, float below, float above, float& height) const
  {
    if (!finite(pos) || !std::isfinite(below) || !std::isfinite(above) || below < 0 || above < 0)
      return false;
    Cast cast{widen(pos) + Vec3d{0, above, 0}, {0, -1, 0}, {}, static_cast<double>(above) + below};
    if (!m_state->line(cast, true))
      return false;
    height = static_cast<float>(cast.start.y - cast.end);
    return true;
  }

  bool Collision::ray(Vec3 from, Vec3 to, float& distance) const
  {
    if (!finite(from) || !finite(to))
      return false;
    const Vec3d segment = widen(to) - widen(from);
    const double size = length(segment);
    if (size == 0)
      return false;
    Cast cast{widen(from), segment, {}, 1};
    if (!m_state->line(cast, false))
      return false;
    distance = static_cast<float>(cast.end * size);
    return true;
  }

  Vec3 Collision::move(Vec3 from, Vec3 to, float radius, float height) const
  {
    if (!finite(from) || !finite(to) || !std::isfinite(radius) || !std::isfinite(height) || radius < 0 || height < 0)
      throw std::invalid_argument("invalid collision movement");
    Vec3d feet = widen(from);
    const Vec3d motion = widen(to) - feet;
    if (dot(motion, motion) == 0 || m_state->space.nodes.empty())
      return to;

    const Body body(radius, height);
    const Contact ground = motion.y <= 0 ? m_state->sweep(feet, {0, -supportGap, 0}, body) : Contact{};
    if (ground.walkable())
      feet = m_state->lift_out(feet, ground, body);
    const bool lateral = motion.x != 0 || motion.z != 0;
    if (!lateral || !ground.walkable())
      return narrow(m_state->slide(feet, motion, body, false).feet);

    // Keep downhill motion tangent to the actual support, even for a long stride.
    // At a convex edge the next query simply loses support.
    const Vec3d& n = ground.normal;
    const double tangent_y = -(motion.x * n.x + motion.z * n.z) / n.y;
    const auto walk = m_state->slide(feet, {motion.x, std::min(motion.y, tangent_y), motion.z}, body, true);
    const double step = std::min(0.35, 0.24 * height);
    if (step == 0)
      return narrow(walk.feet);
    Vec3d dest = walk.hitWall ? m_state->step_over(feet, motion, walk.feet, step, body) : walk.feet;

    // Follow a descending tread or ramp. This is reached only with support at the
    // start, so walking off a cliff or flying never manufactures a floor.
    m_state->land(dest, step, body);
    return narrow(dest);
  }
}
