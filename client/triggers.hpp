#pragma once
#include "runtime.hpp"
#include <algorithm>
#include <cmath>

namespace sky
{
  // What one step of a moving point did to a spherical trigger. The fractions run 0..1 along the
  // step, so several triggers crossed in the same step can be served in travel order.
  struct Sweep
  {
    bool entered = false, left = false; // edges delivered during this step
    bool inside = false;                // state to hand back as was_inside next step
    float enter = 0, leave = 0;
  };

  // A fast rider crosses a whole sphere between two frames, so the segment is tested, not its end.
  // After a discontinuity (teleport, new trigger) pass from == to: the trigger then only settles.
  inline Sweep sweep_sphere(const Vec3& from, const Vec3& to, const Vec3& centre, float radius, bool was_inside)
  {
    const double x = double(from.x) - centre.x, y = double(from.y) - centre.y, z = double(from.z) - centre.z;
    const double ex = double(to.x) - centre.x, ey = double(to.y) - centre.y, ez = double(to.z) - centre.z;
    const double radius2 = double(radius) * radius;
    const bool start_inside = x * x + y * y + z * z <= radius2;
    const bool end_inside = ex * ex + ey * ey + ez * ez <= radius2;

    Sweep sweep;
    sweep.inside = end_inside;
    sweep.entered = !was_inside && start_inside;
    sweep.left = was_inside && !start_inside;
    if (start_inside && end_inside)
      return sweep;

    const double dx = ex - x, dy = ey - y, dz = ez - z;
    const double length2 = dx * dx + dy * dy + dz * dz;
    if (length2 == 0)
      return sweep;
    const double mid = -(x * dx + y * dy + z * dz) / length2; // closest approach to the centre
    const bool passing = !start_inside && !end_inside;
    if (passing && !(mid >= 0 && mid <= 1))
      return sweep;
    const double mx = x + mid * dx, my = y + mid * dy, mz = z + mid * dz;
    const double depth = radius2 - (mx * mx + my * my + mz * mz);
    if (passing && depth < 0)
      return sweep;

    const double half = std::sqrt(std::max(0., depth) / length2);
    if (!start_inside)
    {
      sweep.entered = true;
      sweep.enter = float(std::clamp(mid - half, 0., 1.));
    }
    if (!end_inside)
    {
      sweep.left = true;
      sweep.leave = float(std::clamp(mid + half, 0., 1.));
    }
    return sweep;
  }
}
