#pragma once
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>
#ifdef __APPLE__
#include "mac_window.hpp"
#else
#include <windows.h>
#endif
namespace sky::ui
{
  using Color = uint32_t;
  inline constexpr Color gold = 0xffffcc55, aqua = 0xff52efdd, ink = 0xf0122739, white = 0xfff7faf5, muted = 0xffb7d3dc, red = 0xffff9178;
  struct Point
  {
    float x = 0, y = 0;
  };
  struct Rect
  {
    float x = 0, y = 0, w = 0, h = 0;
  };
  enum Align
  {
    left,
    center,
    right
  };
  struct State
  {
    uint32_t frame = 0;
    float width = 1280, height = 720, x = 0, y = 0, dx = 0, dy = 0, wheel = 0, dt = 1.f / 60;
    bool down = false, pressed = false, released = false, second = false, right_down = false, right_pressed = false, right_released = false;
    bool held[256]{}, key[256]{};
    std::string chars;
  };
  const State& input();
  bool hover(Rect);
  bool clicked(Rect);
#ifdef __APPLE__
  void message(const InputEvent&);
#else
  void message(HWND, UINT, WPARAM, LPARAM);
#endif
  void clear_input();
  void begin_input(int w, int h);
  void end_input();
  void begin_paint(uint32_t* bgra, int width, int height);
  void end_paint();
  struct Vertex
  {
    float x = 0, y = 0;
    Color color = 0;
  };
  void mesh(std::span<const Vertex>, std::span<const uint32_t> indices);
  void fill(Rect, Color, float radius = 0);
  void outline(Rect, Color, float thickness = 1, float radius = 0);
  void line(Point, Point, Color, float thickness = 1);
  void triangle(Point, Point, Point, Color);
  void circle(Point, float radius, Color, bool filled = true, float thickness = 1);
  void text(Rect, std::string_view, Color color = white, float size = 16, Align align = left, bool bold = false);
  float measure(std::string_view, float size = 16, bool bold = false);
  void clip(Rect);
  void unclip();
  bool visible(Point);
  void bitmap(const uint32_t* bgra, int width, int height, Rect source, Rect dest, Color tint = white, float radians = 0);
  void panel(Rect, std::string_view title);
  bool button(Rect, std::string_view label, bool enabled = true, bool selected = false);
  bool sprite(std::string_view name, Rect dest, int tile = 0, Color tint = white, float radians = 0);
}
