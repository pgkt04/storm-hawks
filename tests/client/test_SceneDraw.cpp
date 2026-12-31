#include "../../client/runtime.hpp"
#ifdef __APPLE__
#include "../../client/mac_window.hpp"
#include <chrono>
#include <unistd.h>
#else
#include <windows.h>
#endif
#include <array>
#include <cstdio>
#include <cstring>
#include <utility>
#include <fstream>
#include <numbers>
#include <stdexcept>

namespace
{
  using namespace sky;

  void require(bool condition, const char* why)
  {
    if (!condition)
      throw std::runtime_error(why);
  }

  struct Scratch
  {
#ifdef __APPLE__
    Path path = std::filesystem::temp_directory_path() /
                ("sky-render-control-" + std::to_string(getpid()) + "-" +
                 std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
#else
    Path path = std::filesystem::temp_directory_path() /
                (L"sky-render-control-" + std::to_wstring(GetCurrentProcessId()) + L"-" + std::to_wstring(GetTickCount64()));
#endif

    Scratch()
    {
      require(std::filesystem::create_directory(path), "temporary directory collision");
      std::filesystem::create_directory(path / L"textures");
    }

    ~Scratch()
    {
      std::error_code ec;
      std::filesystem::remove_all(path, ec);
    }
  };

  struct Window
  {
#ifdef __APPLE__
    MacWindow offscreen;
    WindowHandle hwnd = &offscreen;
#else
    HWND hwnd;

    Window()
        : hwnd(CreateWindowExW(
            0, L"STATIC", L"Sky renderer control", WS_OVERLAPPEDWINDOW, 0, 0, 640, 400, nullptr, nullptr, GetModuleHandleW(nullptr), nullptr
          ))
    {
      require(hwnd != nullptr, "cannot create test HWND");
    }

    ~Window()
    {
      DestroyWindow(hwnd);
    }
#endif
  };

  // One opaque-colored DXT3 diffuse block with a zero-filled legacy spare alpha plane.
  void write_red(const Path& p)
  {
    std::array<uint32_t, 36> bytes{};
    bytes[0] = 0x20534444u;
    bytes[1] = 124;
    bytes[2] = 0x81007;
    bytes[3] = bytes[4] = 4;
    bytes[5] = 16;
    bytes[19] = 32;
    bytes[20] = 4;
    bytes[21] = 0x33545844;
    bytes[27] = 0x1000;
    bytes[34] = 0x0000f800; // red 565 endpoint, every index selects endpoint zero
    std::ofstream out(p, std::ios::binary);
    out.write(reinterpret_cast<const char*>(bytes.data()), sizeof(bytes));
    require(static_cast<bool>(out), "failed to create control texture");
  }

  std::array<int, 3> center(const Path& bmp, int w, int h)
  {
    std::array<char, 54> header{};
    std::ifstream in(bmp, std::ios::binary);
    in.read(header.data(), header.size());
    const auto field = [&](size_t offset)
    {
      int32_t value;
      std::memcpy(&value, header.data() + offset, sizeof(value));
      return value;
    };
    require(
      in && header[0] == 'B' && header[1] == 'M' && field(18) == w && field(22) == -h && header[28] == 32 && !header[29],
      "capture is not a correctly sized top-down bitmap"
    );
    in.seekg(field(10) + 4 * (w * (h / 2) + w / 2));
    std::array<uint8_t, 4> bgra{};
    require(static_cast<bool>(in.read(reinterpret_cast<char*>(bgra.data()), 4)), "short bitmap");
    return {bgra[2], bgra[1], bgra[0]};
  }

  Mesh square(uint32_t argb)
  {
    Mesh m;
    m.color = argb;
    m.vertices = {
      {{-0.7f, -0.7f, 0}, {0, 0, -1}, 0, 1},
      {{-0.7f, 0.7f, 0}, {0, 0, -1}, 0, 0},
      {{0.7f, 0.7f, 0}, {0, 0, -1}, 1, 0},
      {{0.7f, -0.7f, 0}, {0, 0, -1}, 1, 1}
    };
    m.indices = {0, 1, 2, 0, 2, 3};
    return m;
  }

  Transform at(float x, float y, float z)
  {
    Transform t;
    t.position = {x, y, z};
    return t;
  }

  void control()
  {
    Scratch files;
    Window window;
    write_red(files.path / L"textures" / L"swatch.dds");
    Renderer r(window.hwnd, files.path, 640, 400);
    Frame f;
    f.focus = {0, 0, 4};
    f.mode = "world";
    f.space = "saharr_test_2";
    f.vehicle = "avatar";
    f.name = "Test";
    Scene actor;
    Mesh red = square(0xffffffff);
    red.texture = "swatch.dds";
    for (auto& v : red.vertices)
    {
      v.position = {0, v.position.y, v.position.x};
      v.normal = {1, 0, 0};
    }
    actor.meshes.push_back(std::move(red));
    actor.instances.push_back({0, at(0, 0, 2)});
    r.setModel("swatch", actor);
    // Local +2 Z becomes +2 X, so the red model is centered despite the actor's -2 X offset.
    f.actors.push_back({"swatch", {-2, 0, 4}, std::numbers::pi_v<float> / 2, 0, 0, 1});
    Scene scene;
    scene.meshes.push_back(square(0));
    scene.instances.push_back({0, at(0, 0, 1)}); // invisible collision geometry
    Mesh dark = square(0xff000000);
    dark.additive = true;
    scene.meshes.push_back(std::move(dark));
    scene.instances.push_back({1, at(0, 0, 2)});
    const auto bmp = files.path / L"capture.bmp";
    r.setScene(scene);
    r.draw(f, bmp);
    auto rgb = center(bmp, 640, 400);
    require(
      rgb[0] > rgb[1] + 60 && rgb[0] > rgb[2] + 60, "legacy diffuse alpha, actor transform, or additive black occluded the red actor"
    );
    // The world occluder is submitted before the actor. Painter's order in place of depth would show red.
    scene.meshes.push_back(square(0xff0040ff));
    scene.instances.push_back({2, at(0, 0, 3)});
    r.resize(0, 0);
    r.resize(384, 512);
    r.setScene(scene);
    r.draw(f, bmp);
    rgb = center(bmp, 384, 512);
    require(rgb[2] > rgb[0] + 60 && rgb[2] > rgb[1] + 40, "resized depth buffer did not occlude the actor with the blue surface");

    Scene vendor;
    vendor.meshes.push_back(square(0xff00ff00));
    vendor.instances.push_back({0, at(0, 1, 0)});
    r.setModel("vendor", vendor);
    f.player = {0, -1, 4};
    f.actors.push_back({"vendor", {0, -1, 2}});
    r.draw(f, bmp);
    rgb = center(bmp, 384, 512);
    require(rgb[2] > rgb[1] + 40, "vendor between camera and pilot obscured the chase view");
    // Walk past the vendor and turn to look back: it must still render in front of the wall.
    f.player.z = 0.5f;
    f.focus.z = f.player.z;
    r.draw(f, bmp);
    rgb = center(bmp, 384, 512);
    require(rgb[1] > rgb[2] + 40 && rgb[1] > rgb[0] + 40, "vendor beyond the pilot disappeared");
  }
}

int main()
{
  try
  {
    control();
    return 0;
  }
  catch (const std::exception& e)
  {
    std::fprintf(stderr, "SceneDraw: %s\n", e.what());
    return 1;
  }
}
