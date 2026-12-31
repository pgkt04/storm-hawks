#include "../../client/lighting.hpp"

#ifdef __APPLE__
#include <unistd.h>
#else
#include <windows.h>
#pragma comment(lib, "d3d11.lib")
#endif
#include <array>
#include <cmath>
#include <fstream>
#include <iostream>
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
    Path path = std::filesystem::temp_directory_path() / ("sky-lighting-" + std::to_string(getpid()));
#else
    Path path = std::filesystem::temp_directory_path() / (L"sky-lighting-" + std::to_wstring(GetCurrentProcessId()));
#endif

    Scratch()
    {
      require(std::filesystem::create_directory(path), "temporary directory collision");
    }

    ~Scratch()
    {
      std::error_code ignored;
      std::filesystem::remove_all(path, ignored);
    }
  };

  uint32_t crc32(const void* data, size_t size)
  {
    uint32_t c = ~0u;
    for (size_t i = 0; i < size; ++i)
    {
      c ^= static_cast<const uint8_t*>(data)[i];
      for (int k = 0; k < 8; ++k)
        c = (c >> 1) ^ (c & 1 ? 0xedb88320u : 0);
    }
    return ~c;
  }

  struct Packet
  {
    std::ofstream file;

    explicit Packet(const Path& path) : file(path, std::ios::binary)
    {
      file.write("SKYLIT01", 8);
    }

    template <class... T> void put(T... v)
    {
      (file.write(reinterpret_cast<const char*>(&v), sizeof(v)), ...);
    }
  };

  Transform at(float x, float y, float z)
  {
    Transform t;
    t.position = {x, y, z};
    return t;
  }

  // One 20 m room with a door to the open at x=0, one static and one dynamic lamp in it,
  // a pulse lamp outdoors at (100,0,100), and a three-vertex prop placed inside and outside.
  void write(const Path& path, const Mesh& prop)
  {
    Packet p(path);
    p.put(0.f, 1.f, 0.f, .5f, .5f, .5f, .4f, .4f, .4f, 1000.f, .1f, .1f, 2.f, 1.f, 0.f);
    for (int i = 0; i < 256 * 2; ++i)
      p.put(0xff808080u);
    p.put(1.f, 2.f, 2u, 0.f, .5f, 1.f, 1.f);
    p.put(1u, 6u);
    p.put(
      1.f, 0.f, 0.f, 0.f, 1u, -1.f, 0.f, 0.f, -20.f, 0u, 0.f, 1.f, 0.f, 0.f, 0u, 0.f, -1.f, 0.f, -20.f, 0u, 0.f, 0.f, 1.f, 0.f, 0u, 0.f,
      0.f, -1.f, -20.f, 0u
    );
    p.put(0u, 3u);
    const auto lamp = [&](int32_t room, uint32_t flags, float x, float y, float z)
    {
      p.put(room, flags, x, y, z, 1.f, 1.f, 1.f, 1.f, 9.f, 0.f, 0.f, 0.f, 0.f);
    };
    lamp(0, 1, 10, 5, 10);
    lamp(0, 2, 10, 6, 10);
    lamp(-1, 6, 100, 0, 100);
    p.put(1u, crc32(prop.vertices.data(), prop.vertices.size() * sizeof(Vertex)), 3u, 3u, .25f, 0u);
    p.put(2u, 0u, 0, 1u, at(10, 1, 10), 0u, -1, 0u, at(50, 0, 50));
    p.put(0u, 0u, 0u);
    p.put(3u, 0xff112233u, 0xff112233u, 0xff112233u);
  }

  void run()
  {
    Scratch scratch;
    Mesh prop;
    prop.vertices = {{{0, 0, 0}, {0, 1, 0}, 0, 0}, {{1, 0, 0}, {0, 1, 0}, 1, 0}, {{0, 0, 1}, {0, 1, 0}, 0, 1}};
    prop.indices = {0, 1, 2};
    write(scratch.path / "fixture.light", prop);
#ifdef __APPLE__
    id<MTLDevice> device = MTLCreateSystemDefaultDevice();
    require(device != nil, "no Metal device");
#else
    Microsoft::WRL::ComPtr<ID3D11Device> warp;
    require(
      SUCCEEDED(
        D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, warp.GetAddressOf(), nullptr, nullptr)
      ),
      "no software device"
    );
    auto* device = warp.Get();
#endif
    Lighting lighting(device, scratch.path, [](const std::string&) { return nullptr; });

    Scene map;
    map.meshes = {prop};
    map.instances = {{0, at(10.001f, 1, 10)}, {0, at(50, 0, 50)}, {0, at(8, 2, 12)}, {0, at(103, 0, 100)}, {0, at(-30, 0, 0)}};
    auto light = lighting.place(map);
    require(light.size() == 5, "an instance was left out");
    require(light[0].bake == 1 && light[0].sun == 0 && light[0].glow == .25f, "an untouched piece lost its baked light");
    require(!light[1].bake && light[1].sun == 1 && !light[1].lamps, "an outdoor piece is not in plain daylight");
    require(!light[2].bake && light[2].sun == 0 && (light[2].lamps & 255) == 1, "a moved piece is not lit by its room's static lamp");
    require(light[2].glow == .25f, "a moved piece lost its self illumination");
    require(light[3].sun == 1 && (light[3].lamps & 255) == 1, "an outdoor lamp does not reach the piece beside it");
    require(!light[4].lamps, "a lamp reaches beyond its range");

    const auto inside = lighting.actor("bike", {10, 0, 10}), door = lighting.actor("bike", {1.5f, 0, 10}),
               outside = lighting.actor("bike", {-5, 0, 10});
    require(
      inside.sun == 0 && (inside.lamps & 255) == 1 && inside.lamps != light[2].lamps, "a rider indoors is not lit by the dynamic lamp alone"
    );
    require(door.sun > .2f && door.sun < .8f, "daylight does not fade through a doorway");
    require(outside.sun == 1 && !outside.lamps, "a rider outdoors is lit by an indoor lamp");
    require((lighting.actor("bike", {98, 0, 101}).lamps & 255) == 1, "a rider is missed by an outdoor lamp");

    map.instances = {{0, at(10, 1, 14)}};
    light = lighting.place(map);
    require(light[0].sun == 1 && !light[0].lamps && !light[0].bake, "a kit map without shipped pieces inherited a room");
    require(lighting.actor("bike", {10, 0, 10}).sun == 1, "a rider on a kit map is in a room that is not there");

    std::ofstream(scratch.path / "fixture.light", std::ios::binary | std::ios::app) << 'x';
    bool refused = false;
    try
    {
      Lighting broken(device, scratch.path, [](const std::string&) { return nullptr; });
    }
    catch (const std::runtime_error&)
    {
      refused = true;
    }
    require(refused, "a damaged light packet was accepted");
  }
}

int main()
{
  try
  {
#ifdef __APPLE__
    @autoreleasepool
    {
      run();
    }
#else
    run();
#endif
    std::cout << "lighting controls passed\n";
    return 0;
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }
}
