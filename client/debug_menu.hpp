#pragma once
#include "runtime.hpp"
#include <array>
#ifdef __APPLE__
#include "mac_window.hpp"
#else
#include <windows.h>

struct ID3D11Device;
struct ID3D11DeviceContext;
#endif

namespace sky
{
  struct RenderStats
  {
    int width, height, sceneWidth, sceneHeight;
    bool software;
    unsigned samples, shadowSize;
    size_t meshes, models, visible, batches, shadowBatches;
  };

  // Window events may arrive before device creation or during teardown, when current() is null.
  class DebugMenu
  {
  public:
    DebugMenu() = default;
    DebugMenu(const DebugMenu&) = delete;
    DebugMenu& operator=(const DebugMenu&) = delete;
    ~DebugMenu();
    static DebugMenu* current();
#ifdef __APPLE__
    void init(void* device);
    bool message(const InputEvent& event);
    void render(void* commandBuffer, void* encoder);
#else
    void init(HWND window, ID3D11Device* device, ID3D11DeviceContext* context);
    bool message(HWND window, UINT msg, WPARAM key, LPARAM arg);
    void render();
#endif
    void toggle();

    bool visible() const
    {
      return m_open;
    }

    bool frozen() const
    {
      return m_open && m_freeze;
    }

    bool wireframe() const
    {
      return m_open && m_lines;
    }

    bool hideHud() const
    {
      return m_open && m_hide;
    }

    bool typing() const;
    void build(const Frame& frame, const RenderStats& stats);

  private:
    enum class Page
    {
      Pilot,
      Race,
      Actors,
      Render
    } m_page = Page::Pilot;
    bool m_open = false, m_freeze = false, m_lines = false, m_hide = false;
    bool m_mouse_held = false, m_editing = false, m_first_frame = true;
    char m_filter[64]{};
    std::array<float, 120> m_times{};
    int m_next = 0, m_samples = 0;
    float m_total = 0;
    void setup();
#ifdef __APPLE__
    void new_frame(const RenderStats& stats);
#endif
    void performance();
    void diagnostics(const Frame& f, const RenderStats& stats);
    void actors(const Frame& frame);
  };
}
