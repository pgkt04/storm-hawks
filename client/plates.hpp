#pragma once
#include "canvas.hpp"
#include <algorithm>

// The brass buttons and steel plates of the original interface.
namespace sky::ui
{
  inline constexpr Color cream = 0xfffff3d6, umber = 0xff2b1d0c, well = 0xb8101f2c;

  // Places the pixels of a sprite on the client area.
  struct Plate
  {
    Point origin;
    float scale = 1;

    Point point(float x, float y) const
    {
      return {origin.x + x * scale, origin.y + y * scale};
    }
    Rect at(float x, float y, float w, float h) const
    {
      return {origin.x + x * scale, origin.y + y * scale, w * scale, h * scale};
    }
  };

  inline Rect inset(Rect r, float edge)
  {
    return {r.x + edge, r.y + edge, r.w - edge * 2, r.h - edge * 2};
  }

  // One line of text, shrunk to the width of its box.
  inline void squeeze(Rect r, std::string_view label, Color color, float size, Align align = left, bool bold = false)
  {
    const float width = measure(label, size, bold);
    text(r, label, color, width > r.w ? size * r.w / width : size, align, bold);
  }

  // Wraps at spaces, for as many lines as the box holds.
  inline void paragraph(Rect r, std::string_view words, Color color, float size)
  {
    const float step = size * 1.25f;
    for (float y = 0; !words.empty() && y + step <= r.h + 1; y += step)
    {
      size_t end = words.size();
      while (measure(words.substr(0, end), size) > r.w)
      {
        const auto space = words.rfind(' ', end - 1);
        if (space == std::string_view::npos || !space)
          break;
        end = space;
      }
      squeeze({r.x, r.y + y, r.w, step}, words.substr(0, end), color, size);
      words.remove_prefix(std::min(end + 1, words.size()));
    }
  }

  // A button sprite holds its idle, lit and pressed faces, in that order.
  inline bool icon(std::string_view art, Rect r, bool enabled = true, bool lit = false)
  {
    const bool over = enabled && hover(r);
    const int face = over && input().down ? 2 : over || lit ? 1 : enabled ? 0 : 2;
    sprite(art, r, face, enabled ? white : 0x80ffffff);
    return enabled && clicked(r);
  }

  // A brass button. The label starts right of its screw.
  inline bool plaque(std::string_view art, Rect r, std::string_view label, float size, bool enabled = true, bool lit = false)
  {
    const bool pressed = icon(art, r, enabled, lit);
    const float screw = std::min(r.h * .85f, r.w * .34f), margin = r.h * .25f;
    squeeze({r.x + screw, r.y, r.w - screw - margin, r.h}, label, enabled ? umber : 0xb02b1d0c, size, center, true);
    return pressed;
  }

  // The dark label the original game floats over the world.
  inline void tag(Rect r, float scale)
  {
    fill(r, 0xf0000000, 7 * scale);
    fill(inset(r, 1.5f * scale), 0xffa8bcc4, 6 * scale);
    fill(inset(r, 3 * scale), 0xff2c4152, 5 * scale);
  }
}
