#pragma once
#include "runtime.hpp"
#include <iosfwd>

// Key bindings are indexed by the Windows virtual-key numbers on both platforms.
inline constexpr unsigned VK_LBUTTON = 1, VK_RBUTTON = 2, VK_MBUTTON = 4, VK_BACK = 8, VK_TAB = 9, VK_RETURN = 13;
inline constexpr unsigned VK_SHIFT = 16, VK_CONTROL = 17, VK_MENU = 18, VK_ESCAPE = 27, VK_SPACE = 32;
inline constexpr unsigned VK_PRIOR = 33, VK_NEXT = 34, VK_END = 35, VK_HOME = 36, VK_LEFT = 37, VK_UP = 38, VK_RIGHT = 39, VK_DOWN = 40;
inline constexpr unsigned VK_INSERT = 45, VK_DELETE = 46, VK_LWIN = 91;
inline constexpr unsigned VK_F1 = 112, VK_F2 = 113, VK_F3 = 114, VK_F4 = 115, VK_F5 = 116, VK_F6 = 117;
inline constexpr unsigned VK_F7 = 118, VK_F8 = 119, VK_F9 = 120, VK_F10 = 121, VK_F11 = 122, VK_F12 = 123;

namespace sky
{
  struct Controls;

  struct MacWindow
  {
    void* view = nullptr;
    int width = 1280, height = 720;
  };

  enum class EventKind
  {
    keyDown,
    keyUp,
    text,
    move,
    leave,
    press,
    release,
    wheel,
    blur
  };

  struct InputEvent
  {
    EventKind kind;
    unsigned code = 0;
    int x = 0, y = 0;
    float turns = 0;
    bool repeat = false, twice = false;
  };

  void run_client(const Path& data, const std::wstring& test, std::ostream& log);
  void open_window(MacWindow&, Controls&, bool hidden);
  bool pump_events();
  void close_window();
  void dispatch(const InputEvent&);
}
