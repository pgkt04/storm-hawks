#pragma once
#include "runtime.hpp"
#include <algorithm>
#include <cmath>
#include <optional>

namespace sky::view
{
  inline Vec3 operator+(Vec3 a, Vec3 b)
  {
    return {a.x + b.x, a.y + b.y, a.z + b.z};
  }

  inline Vec3 operator-(Vec3 a, Vec3 b)
  {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
  }

  inline Vec3 operator*(Vec3 a, float s)
  {
    return {a.x * s, a.y * s, a.z * s};
  }

  inline float dot(Vec3 a, Vec3 b)
  {
    return a.x * b.x + a.y * b.y + a.z * b.z;
  }

  inline Vec3 cross(Vec3 a, Vec3 b)
  {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
  }

  inline float length(Vec3 a)
  {
    return std::sqrt(dot(a, a));
  }

  inline Vec3 unit(Vec3 a)
  {
    const float n = length(a);
    return n > 0 ? a * (1 / n) : a;
  }

  inline Vec3 point(const Transform& t, Vec3 v)
  {
    return t.position + t.x * v.x + t.y * v.y + t.z * v.z;
  }

  struct Ray
  {
    Vec3 origin, dir;
  }; // dir is unit length

  struct Pixel
  {
    float x = 0, y = 0;
  };

  struct Camera
  {
    Vec3 position{0, 20, -40};
    float yaw = 0, pitch = -.3f;
    float width = 1280, height = 720;

    Vec3 forward() const
    {
      return {std::cos(pitch) * std::sin(yaw), std::sin(pitch), std::cos(pitch) * std::cos(yaw)};
    }

    Vec3 right() const
    {
      return {std::cos(yaw), 0, -std::sin(yaw)};
    }

    Vec3 up() const
    {
      return cross(forward(), right());
    }

    // Must agree with Renderer::State::camera, or outlines drift off the models.
    float aspect() const
    {
      return width / height;
    }

    float halfTan() const
    {
      return std::min(1.f, .55f * std::max(1.f, 1.2f / aspect()));
    }

    float depth(Vec3 p) const
    {
      return dot(p - position, forward());
    }

    std::optional<Pixel> project(Vec3 p) const
    {
      const Vec3 d = p - position;
      const float z = dot(d, forward());
      if (z < nearPlane)
        return std::nullopt;
      const float h = halfTan();
      return Pixel{(dot(d, right()) / (z * h * aspect()) + 1) * width * .5f, (1 - dot(d, up()) / (z * h)) * height * .5f};
    }

    // Clip to the near plane so an edge passing the camera is still drawn.
    bool segment(Vec3 a, Vec3 b, Pixel& p, Pixel& q) const
    {
      const float da = depth(a), db = depth(b);
      if (da < nearPlane && db < nearPlane)
        return false;
      if (da < nearPlane)
        a = a + (b - a) * ((nearPlane * 1.001f - da) / (db - da));
      else if (db < nearPlane)
        b = b + (a - b) * ((nearPlane * 1.001f - db) / (da - db));
      const auto u = project(a), v = project(b);
      if (!u || !v)
        return false;
      p = *u;
      q = *v;
      return true;
    }

    Ray ray(Pixel p) const
    {
      const float h = halfTan();
      const float x = (2 * p.x / width - 1) * h * aspect(), y = (1 - 2 * p.y / height) * h;
      return {position, unit(forward() + right() * x + up() * y)};
    }

    // World length covering the given number of pixels at p.
    float size(Vec3 p, float pixels) const
    {
      return std::max(depth(p), nearPlane) * 2 * halfTan() * pixels / height;
    }

    void look(Vec3 at, float distance)
    {
      position = at - forward() * distance;
    }

    static constexpr float nearPlane = .12f;
  };

  inline std::optional<Vec3> hitPlane(const Ray& ray, Vec3 at, Vec3 normal)
  {
    const float slope = dot(ray.dir, normal);
    if (std::abs(slope) < 1e-3f)
      return std::nullopt; // grazing: the point would jump across the map
    const float t = dot(at - ray.origin, normal) / slope;
    if (t <= 0)
      return std::nullopt;
    return ray.origin + ray.dir * t;
  }

  // Parameter on the unit axis line nearest the mouse ray, for axis drags.
  inline std::optional<float> alongAxis(const Ray& ray, Vec3 at, Vec3 axis)
  {
    const float b = dot(ray.dir, axis), denom = 1 - b * b;
    if (denom < 1e-4f)
      return std::nullopt;
    const Vec3 w = ray.origin - at;
    return (dot(w, axis) - b * dot(w, ray.dir)) / denom;
  }

  inline float distance(Pixel p, Pixel a, Pixel b)
  {
    const float dx = b.x - a.x, dy = b.y - a.y, n = dx * dx + dy * dy;
    const float t = n > 0 ? std::clamp(((p.x - a.x) * dx + (p.y - a.y) * dy) / n, 0.f, 1.f) : 0.f;
    return std::hypot(p.x - a.x - t * dx, p.y - a.y - t * dy);
  }

  // Left-handed rotation about a unit axis: +yaw turns +Z toward +X like headings.
  inline Vec3 turn(Vec3 v, Vec3 axis, float angle)
  {
    const float c = std::cos(angle), s = std::sin(angle);
    return v * c + cross(axis, v) * s + axis * (dot(axis, v) * (1 - c));
  }

  inline Transform turn(Transform t, Vec3 pivot, Vec3 axis, float angle)
  {
    return {turn(t.x, axis, angle), turn(t.y, axis, angle), turn(t.z, axis, angle), pivot + turn(t.position - pivot, axis, angle)};
  }

  inline float snap(float v, float step)
  {
    return step > 0 ? std::round(v / step) * step : v;
  }
}
