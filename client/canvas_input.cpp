#include "canvas.hpp"
#include <algorithm>
#include <bitset>
#include <chrono>
#include <cmath>
#include <iterator>
#include <utility>

namespace sky::ui
{
  namespace
  {
    // Window messages queue here and begin_input() replays them. A frame admits one mouse button
    // change, or one run of typing, so a click made within a slow frame still reaches the
    // controls as a press and a release, each at the position where it happened.
    struct Event
    {
      enum class Kind
      {
        move,
        leave,
        press,
        release,
        cancel,
        wheel,
        keyDown,
        keyUp,
        text
      } kind;
      Point at;
      uint32_t code = 0; // Virtual key or Unicode code point.
      float turns = 0;
      bool again = false; // Second press of a double click.
    };
    using Kind = Event::Kind;

    constexpr size_t backlog = 512;

    State state;
    std::vector<Event> pending;
    Point pressedAt;
    bool armed = false;       // The left press belongs to the current screen and is unclaimed.
    bool present = false;     // The pointer position is known.
    bool buttonEdge = false;  // This frame already changed a mouse button.
    bool keyEdge = false;     // This frame already pressed a key.
    bool editingEdge = false; // That key also edits text, so characters must not overtake it.

    // The physical devices as of the latest message, ahead of the replayed state.
    struct Device
    {
      unsigned buttons = 0;
      std::bitset<512> keys, stale; // Stale keys were held through clear_input().
#ifdef __APPLE__
      unsigned textKey = 0;
#else
      bool tracking = false;
      wchar_t surrogate = 0;
      struct
      {
        Point at;
        DWORD time = 0;
        bool valid = false;
      } click;
#endif
    } device;

    bool contains(Rect r, Point p)
    {
      return p.x >= r.x && p.x < r.x + r.w && p.y >= r.y && p.y < r.y + r.h;
    }

    bool modifier(uint32_t key)
    {
      return key == VK_SHIFT || key == VK_CONTROL || key == VK_MENU;
    }

    // Keys that auto-repeat in key[]; every other key reports only the physical press.
    bool editing(uint32_t key)
    {
      return key == VK_BACK || key == VK_DELETE || (key >= VK_PRIOR && key <= VK_DOWN);
    }

    void append_utf8(std::string& out, uint32_t c)
    {
      const auto put = [&](uint32_t byte)
      {
        out.push_back(static_cast<char>(byte));
      };
      const auto tail = [&](int shift)
      {
        put(0x80 | (c >> shift & 0x3f));
      };
      if (c < 0x80)
        put(c);
      else if (c < 0x800)
      {
        put(0xc0 | c >> 6);
        tail(0);
      }
      else if (c < 0x10000)
      {
        put(0xe0 | c >> 12);
        tail(6);
        tail(0);
      }
      else
      {
        put(0xf0 | c >> 18);
        tail(12);
        tail(6);
        tail(0);
      }
    }

    void push(const Event& e)
    {
      if (e.kind == Kind::move && !pending.empty() && pending.back().kind == Kind::move)
      {
        pending.back() = e;
        return;
      }
      if (pending.size() == backlog) // Nothing is being drawn.
        clear_input();
      pending.push_back(e);
    }

#ifndef __APPLE__
    Point point(LPARAM arg)
    {
      return {static_cast<float>(static_cast<short>(LOWORD(arg))), static_cast<float>(static_cast<short>(HIWORD(arg)))};
    }

    size_t scan_code(LPARAM arg)
    {
      return HIWORD(arg) & 0x1ff;
    }

    bool double_click(Point at)
    {
      const DWORD now = static_cast<DWORD>(GetMessageTime());
      auto& last = device.click;
      const bool again = last.valid && now - last.time <= GetDoubleClickTime() &&
                         2 * std::abs(at.x - last.at.x) <= GetSystemMetrics(SM_CXDOUBLECLK) &&
                         2 * std::abs(at.y - last.at.y) <= GetSystemMetrics(SM_CYDOUBLECLK);
      last = {at, now, !again};
      return again;
    }

    void mouse_move(HWND window, Point at)
    {
      if (!device.tracking)
      {
        TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, window, 0};
        device.tracking = TrackMouseEvent(&track) != FALSE;
      }
      push({Kind::move, at});
    }

    void mouse_down(HWND window, uint32_t button, Point at)
    {
      if (!device.buttons)
        SetCapture(window);
      device.buttons |= 1u << button;
      const bool again = button == VK_LBUTTON && double_click(at);
      push({.kind = Kind::press, .at = at, .code = button, .again = again});
    }

    void mouse_up(HWND window, uint32_t button, Point at)
    {
      device.buttons &= ~(1u << button);
      push({Kind::release, at, button});
      if (!device.buttons && GetCapture() == window)
        ReleaseCapture();
    }

#endif

    void key_down(uint32_t key, size_t scan, bool repeat)
    {
      if (!repeat)
        device.stale.reset(scan);
      if (scan && !modifier(key))
        device.keys.set(scan);
      if (repeat && (device.stale[scan] || !(editing(key) || modifier(key))))
        return;
      push({.kind = Kind::keyDown, .code = key});
    }

    void key_up(uint32_t key, size_t scan)
    {
      device.keys.reset(scan);
      device.stale.reset(scan);
      push({.kind = Kind::keyUp, .code = key});
    }

    void character(uint32_t code)
    {
      if (code < 0x20 || (code >= 0x7f && code < 0xa0))
        return;
      push({.kind = Kind::text, .code = code});
    }

#ifndef __APPLE__
    void utf16(wchar_t unit, LPARAM arg)
    {
      if (device.stale[scan_code(arg)])
        return;
      const wchar_t high = std::exchange(device.surrogate, wchar_t{});
      uint32_t code = unit;
      if (IS_HIGH_SURROGATE(unit))
      {
        device.surrogate = unit;
        return;
      }
      if (IS_LOW_SURROGATE(unit))
      {
        if (!high)
          return;
        code = 0x10000 + ((high - 0xd800u) << 10) + (unit - 0xdc00u);
      }
      character(code);
    }
#endif

    void lose_focus()
    {
      device.buttons = 0;
      device.keys.reset();
      clear_input();
      device.stale.reset();
    }

    // Whether an event has to wait for the next frame to keep its order observable.
    bool deferred(const Event& e)
    {
      switch (e.kind)
      {
        case Kind::move:
        case Kind::leave:
          return buttonEdge || state.wheel != 0;
        case Kind::press:
        case Kind::release:
        case Kind::cancel:
          return buttonEdge || keyEdge || state.wheel != 0 || !state.chars.empty();
        case Kind::wheel:
          return buttonEdge;
        case Kind::keyDown:
          return buttonEdge || state.key[e.code] || (modifier(e.code) && keyEdge) || (editing(e.code) && !state.chars.empty());
        case Kind::keyUp:
          return modifier(e.code) && (buttonEdge || keyEdge);
        case Kind::text:
          return buttonEdge || editingEdge;
      }
      return false;
    }

    void move_to(Point at)
    {
      if (present)
      {
        state.dx += at.x - state.x;
        state.dy += at.y - state.y;
      }
      present = true;
      state.x = at.x;
      state.y = at.y;
    }

    void press(const Event& e)
    {
      move_to(e.at);
      buttonEdge = state.held[e.code] = state.key[e.code] = true;
      if (e.code == VK_LBUTTON)
      {
        state.down = state.pressed = armed = true;
        state.second = e.again;
        pressedAt = e.at;
      }
      else if (e.code == VK_RBUTTON)
        state.right_down = state.right_pressed = true;
    }

    void release(const Event& e)
    {
      move_to(e.at);
      // A press made before clear_input() belongs to the previous screen.
      if (!std::exchange(state.held[e.code], false))
        return;
      buttonEdge = true;
      if (e.code == VK_LBUTTON)
      {
        state.down = false;
        state.released = true;
      }
      else if (e.code == VK_RBUTTON)
      {
        state.right_down = false;
        state.right_released = true;
      }
    }

    void drop_buttons()
    {
      state.down = state.right_down = armed = false;
      state.held[VK_LBUTTON] = state.held[VK_RBUTTON] = state.held[VK_MBUTTON] = false;
    }

    void apply(const Event& e)
    {
      switch (e.kind)
      {
        case Kind::move:
          move_to(e.at);
          break;
        case Kind::leave:
          present = false;
          state.x = state.y = -1;
          break;
        case Kind::press:
          press(e);
          break;
        case Kind::release:
          release(e);
          break;
        case Kind::cancel:
          drop_buttons();
          buttonEdge = true;
          break;
        case Kind::wheel:
          move_to(e.at);
          state.wheel += e.turns;
          break;
        case Kind::keyDown:
          if (modifier(e.code) && state.held[e.code])
            break;
          state.held[e.code] = state.key[e.code] = keyEdge = true;
          editingEdge |= editing(e.code);
          break;
        case Kind::keyUp:
          state.held[e.code] = false;
          break;
        case Kind::text:
          append_utf8(state.chars, e.code);
          break;
      }
    }

    void clear_edges()
    {
      state.pressed = state.released = state.second = state.right_pressed = state.right_released = false;
      state.dx = state.dy = state.wheel = 0;
      std::fill(std::begin(state.key), std::end(state.key), false);
      state.chars.clear();
      buttonEdge = keyEdge = editingEdge = false;
    }
  }

  const State& input()
  {
    return state;
  }

  bool hover(Rect r)
  {
    const Point at{state.x, state.y};
    return present && contains(r, at) && visible(at);
  }

  // One press and release activates one control, even if the first replaces the page being drawn.
  bool clicked(Rect r)
  {
    if (!state.released || !armed || !contains(r, pressedAt) || !visible(pressedAt) || !hover(r))
      return false;
    armed = false;
    return true;
  }

#ifdef __APPLE__
  void message(const InputEvent& e)
  {
    const Point at{static_cast<float>(e.x), static_cast<float>(e.y)};
    switch (e.kind)
    {
      case EventKind::move:
        push({Kind::move, at});
        break;
      case EventKind::leave:
        if (!device.buttons)
          push({Kind::leave});
        break;
      case EventKind::press:
        device.buttons |= 1u << e.code;
        push({.kind = Kind::press, .at = at, .code = e.code, .again = e.twice});
        break;
      case EventKind::release:
        device.buttons &= ~(1u << e.code);
        push({Kind::release, at, e.code});
        break;
      case EventKind::wheel:
        push({.kind = Kind::wheel, .at = at, .turns = e.turns});
        break;
      case EventKind::keyDown:
        device.textKey = e.code;
        key_down(e.code, e.code, e.repeat);
        break;
      case EventKind::keyUp:
        key_up(e.code, e.code);
        break;
      case EventKind::text:
        if (!e.repeat || !device.stale[device.textKey])
          character(e.code);
        break;
      case EventKind::blur:
        lose_focus();
        break;
    }
  }
#else
  void message(HWND window, UINT msg, WPARAM key, LPARAM arg)
  {
    switch (msg)
    {
      case WM_MOUSEMOVE:
        mouse_move(window, point(arg));
        break;
      case WM_MOUSELEAVE:
        device.tracking = false;
        if (!device.buttons)
          push({Kind::leave});
        break;
      case WM_LBUTTONDOWN:
      case WM_LBUTTONDBLCLK:
        mouse_down(window, VK_LBUTTON, point(arg));
        break;
      case WM_RBUTTONDOWN:
      case WM_RBUTTONDBLCLK:
        mouse_down(window, VK_RBUTTON, point(arg));
        break;
      case WM_MBUTTONDOWN:
      case WM_MBUTTONDBLCLK:
        mouse_down(window, VK_MBUTTON, point(arg));
        break;
      case WM_LBUTTONUP:
        mouse_up(window, VK_LBUTTON, point(arg));
        break;
      case WM_RBUTTONUP:
        mouse_up(window, VK_RBUTTON, point(arg));
        break;
      case WM_MBUTTONUP:
        mouse_up(window, VK_MBUTTON, point(arg));
        break;
      case WM_CAPTURECHANGED:
        if (reinterpret_cast<HWND>(arg) != window && std::exchange(device.buttons, 0))
          push({Kind::cancel});
        break;
      case WM_MOUSEWHEEL:
      {
        // Unlike the other mouse messages, this one is in screen coordinates.
        POINT at{static_cast<short>(LOWORD(arg)), static_cast<short>(HIWORD(arg))};
        ScreenToClient(window, &at);
        push(
          {.kind = Kind::wheel,
           .at = {static_cast<float>(at.x), static_cast<float>(at.y)},
           .turns = static_cast<short>(HIWORD(key)) / static_cast<float>(WHEEL_DELTA)}
        );
        break;
      }
      case WM_KEYDOWN:
      case WM_SYSKEYDOWN:
        key_down(static_cast<uint8_t>(key), scan_code(arg), arg & 1 << 30);
        break;
      case WM_KEYUP:
      case WM_SYSKEYUP:
        key_up(static_cast<uint8_t>(key), scan_code(arg));
        break;
      case WM_CHAR:
        utf16(static_cast<wchar_t>(key), arg);
        break;
      case WM_KILLFOCUS:
        lose_focus();
        if (GetCapture() == window)
          ReleaseCapture();
        break;
    }
  }
#endif

  // Forgets everything held or queued. The pointer stays where it is, so hover works at once.
  void clear_input()
  {
    clear_edges();
    drop_buttons();
    std::fill(std::begin(state.held), std::end(state.held), false);
    pending.clear();
    device.stale |= device.keys;
#ifdef __APPLE__
    device.buttons = 0;
#else
    device.surrogate = 0;
    device.click.valid = false;
#endif
  }

  void begin_input(int w, int h)
  {
    using Clock = std::chrono::steady_clock;
    static Clock::time_point last;
    const auto now = Clock::now();
    if (state.frame++)
      state.dt = std::min(std::chrono::duration<float>(now - last).count(), .1f);
    last = now;
    state.width = static_cast<float>(w);
    state.height = static_cast<float>(h);
    clear_edges();
    auto next = pending.begin();
    for (; next != pending.end() && !deferred(*next); ++next)
      apply(*next);
    pending.erase(pending.begin(), next);
  }

  void end_input()
  {
    clear_edges();
  }

  namespace
  {
    constexpr Color shade = 0x78010b14, rim = 0xff13232e, steel = 0xff55788c, steelLight = 0xff9dbccb, steelDark = 0xff2f4a5a;
    constexpr Color wood = 0xff70401f, woodDark = 0xff2d180d, woodLight = 0xffa3683a, rope = 0xffd2ad70, cream = 0xfffff0cf;

    Rect inset(Rect r, float by)
    {
      return {r.x + by, r.y + by, std::max(0.f, r.w - 2 * by), std::max(0.f, r.h - 2 * by)};
    }

    Rect moved(Rect r, float x, float y)
    {
      return {r.x + x, r.y + y, r.w, r.h};
    }

    void rivet(float x, float y)
    {
      circle({x, y + 1}, 2.2f, steelDark);
      circle({x, y}, 1.7f, steelLight);
    }

    // Largest size up to the wanted one at which the label fits its width.
    float fit(std::string_view label, float width, float size)
    {
      const float full = measure(label, size, true);
      return full > width ? std::max(9.f, size * width / full) : size;
    }

    // The lashed wooden name board of the original dialogs, hung over the frame's top edge.
    void board(Rect frame, std::string_view title)
    {
      const float room = std::max(0.f, frame.w - 96), size = fit(title, room, 18);
      const float width = std::min(room, measure(title, size, true)) + 60;
      const Rect r{std::round(frame.x + 18), std::round(frame.y - 7), std::round(width), 34};
      fill(moved(r, 2, 4), shade, 4);
      fill(r, woodDark, 4);
      fill(inset(r, 2), wood, 3);
      line({r.x + 5, r.y + 3.5f}, {r.x + r.w - 5, r.y + 3.5f}, woodLight);
      line({r.x + 8, r.y + 11.5f}, {r.x + r.w * .6f, r.y + 10.5f}, 0x502d180d);
      line({r.x + r.w * .3f, r.y + 26.5f}, {r.x + r.w - 26, r.y + 27.5f}, 0x502d180d);
      for (int i = 0; i < 3; ++i)
      {
        const float x = r.x + r.w - 21 + 5.f * i;
        line({x + 1, r.y + 35}, {x + 4, r.y}, woodDark, 5);
        line({x, r.y + 35}, {x + 3, r.y - 1}, rope, 3);
      }
      text({r.x + 14, r.y, r.w - 42, r.h}, title, cream, size, left, true);
    }

    struct Face
    {
      Color fill, edge, light, label;
    };

    Face face(bool enabled, bool selected, bool lit, bool sunk)
    {
      if (!enabled)
        return {0xff33454f, rim, 0xff465b66, 0xff93a5ae};
      if (selected)
      {
        const Color fill = sunk ? 0xff125f63 : lit ? 0xff25989a : 0xff1b8083;
        return {fill, lit ? gold : aqua, 0xff66d9d0, white};
      }
      if (sunk)
        return {0xff29414f, gold, steelDark, white};
      if (lit)
        return {0xff527a8f, gold, 0xffb9d6e2, white};
      return {0xff3e6073, rim, 0xff7899aa, white};
    }
  }

  // A riveted steel frame around a dark field, after the original interface sheets.
  void panel(Rect r, std::string_view title)
  {
    fill(moved(r, 4, 6), shade, 15);
    fill(r, rim, 14);
    fill(inset(r, 2), steel, 12);
    line({r.x + 14, r.y + 2.5f}, {r.x + r.w - 14, r.y + 2.5f}, steelLight);
    line({r.x + 14, r.y + r.h - 3}, {r.x + r.w - 14, r.y + r.h - 3}, steelDark, 2);
    fill(inset(r, 9), rim, 8);
    fill(inset(r, 11), ink | 0xff000000, 7);
    for (const float x : {r.x + 22, r.x + r.w - 22})
      for (const float y : {r.y + 5.5f, r.y + r.h - 6.5f})
        rivet(x, y);
    if (!title.empty())
      board(r, title);
  }

  bool button(Rect r, std::string_view label, bool enabled, bool selected)
  {
    const bool over = enabled && hover(r), mine = armed && contains(r, pressedAt);
    const bool sunk = over && state.down && mine, lit = over && (!state.down || mine);
    const Face f = face(enabled, selected, lit, sunk);
    const float radius = std::min(7.f, r.h / 4);
    const Rect plate = moved(r, 0, sunk ? 1.f : 0.f);
    if (enabled && !sunk)
      fill(moved(r, 1, 3), shade, radius);
    fill(plate, f.edge, radius);
    fill(inset(plate, 2), f.fill, std::max(0.f, radius - 2));
    line({plate.x + radius, plate.y + 2.5f}, {plate.x + plate.w - radius, plate.y + 2.5f}, f.light);
    const bool riveted = r.w >= 110 && r.h >= 30;
    if (riveted)
      for (const float x : {plate.x + 9, plate.x + plate.w - 9})
        rivet(x, plate.y + plate.h / 2);
    if (!label.empty())
    {
      const float margin = riveted ? 16.f : 5.f;
      const Rect area{plate.x + margin, plate.y, plate.w - 2 * margin, plate.h};
      text(area, label, f.label, fit(label, area.w, std::clamp(r.h * .45f, 11.f, 18.f)), center, true);
    }
    return clicked(r) && enabled;
  }
}
