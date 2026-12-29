// Link with client/animation.cpp. Builds its own packet; no game resources, window or scripts.
#include "../../client/animation.hpp"
#include <windows.h>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <string>

namespace
{
  using namespace sky;

  void require(bool condition, const char* why)
  {
    if (!condition)
      throw std::runtime_error(why);
  }

  constexpr uint32_t absent = 0xffffffff;

  bool same(Vec3 a, Vec3 b)
  {
    return std::abs(a.x - b.x) < 1e-4f && std::abs(a.y - b.y) < 1e-4f && std::abs(a.z - b.z) < 1e-4f;
  }

  struct Packet
  {
    std::string bytes;

    template <class T> void put(const T& v)
    {
      bytes.append(reinterpret_cast<const char*>(&v), sizeof(v));
    }

    void word(uint32_t v)
    {
      put(v);
    }

    void text(const std::string& s)
    {
      word(static_cast<uint32_t>(s.size()));
      bytes += s;
    }
  };

  Joint at(float x, float y, float z)
  {
    Joint j;
    j.position = {x, y, z};
    return j;
  }

  // One mirror, spelled as level flight and as the plane's turns store it.
  Joint mirrored(bool level)
  {
    Joint j;
    j.scale = level ? Vec3{-1, 1, 1} : Vec3{1, 1, -1};
    if (!level)
      j.turn = {0, 1, 0, 0};
    return j;
  }

  // Every rig is one root and its hardpoints. Hull and rider seat HP_base at different
  // heights, and the walk clip slides the root along X from 0 to 4 over two frames.
  std::string packet(uint32_t last_joint = 0)
  {
    Packet p;
    p.bytes = "SKYANM01";
    for (int table = 0; table < 6; ++table)
      for (int i = 0; i < 256; ++i)
      {
        p.put(static_cast<uint8_t>(i));
        p.put(static_cast<uint8_t>(table));
        p.put(uint8_t{0});
      }
    p.word(3);
    for (uint32_t m = 0; m < 3; ++m)
    {
      p.text("");
      p.text("m.dds");
      p.word(0xffffffff);
      p.word(0);
      p.word(1);
      p.word(0xff000000u | m);
      p.word(5);
    }
    const char* rigs[] = {"human_m", "human_f",        "skimmer",   "pipejet",    "thrustjet", "vendor",       "console",
                          "crystal", "crystal_holder", "boost_air", "fx_crystal", "fx_boost",  "fx_boost_air", "fx_boost_2"};
    const char* joints[] = {"root", "HP_base", "HP_pipejet_L", "HP_pipejet_R", "HP_thrustjet_L", "HP_thrustjet_R"};
    const char* clips[] = {
      "idle001",        "onbike_idle001", "bike", "fly",           "blades",           "mediumspeed", "anim_wallop_m_idleaction001",
      "cycle_flippers", "crystal_rotate", "idle", "crystalpickup", "groundboostposts", "vfx",         "walk001",
      "rightplane"
    };
    p.word(static_cast<uint32_t>(std::size(rigs)));
    for (const std::string rig : rigs)
    {
      p.text(rig);
      p.word(static_cast<uint32_t>(std::size(joints)));
      for (uint32_t j = 0; j < std::size(joints); ++j)
      {
        p.text(joints[j]);
        p.word(j ? 0 : absent);
        p.put(j == 1 && rig == "skimmer" ? at(0, 2, 0) : j == 1 ? at(0, .5f, 0) : at(0, 0, 0));
      }
      p.word(static_cast<uint32_t>(std::size(clips)));
      for (const std::string clip : clips)
      {
        const bool walk = clip == "walk001";
        const bool wings = rig == "skimmer" && (clip == "fly" || clip == "rightplane");
        p.text(clip);
        p.put(.5f);
        p.word(walk ? 2 : 1);
        p.word(wings ? 2 : 1);
        p.word(0);
        p.word(walk ? 2 : 1);
        p.put(at(0, 0, 0));
        if (walk)
          p.put(at(4, 0, 0));
        if (wings)
        {
          p.word(5);
          p.word(1);
          p.put(mirrored(clip == "fly"));
        }
      }
      p.word(3); // body, second hairstyle, trim of item 7
      for (uint32_t option : {0u, 2u, 16u})
      {
        p.word(option);
        p.word(0);
        for (uint32_t m : {absent, 0u, 1u, 2u})
          p.word(m);
        p.word(1);
        p.word(3);
        SkinVertex v{};
        v.position = {1, 0, 0};
        v.normal = {0, 1, 0};
        v.weight = {255, 0};
        v.joint = {0, 0, static_cast<uint16_t>(last_joint)};
        p.put(v);
        for (int i = 0; i < 3; ++i)
          p.word(0);
      }
      p.word(1);
      p.word(7);
      p.word(1);
      p.word(16);
    }
    return p.bytes;
  }

  struct File
  {
    Path path = std::filesystem::temp_directory_path() / (L"sky-clips-" + std::to_wstring(GetCurrentProcessId()) + L".anim");

    explicit File(const std::string& bytes)
    {
      std::ofstream out(path, std::ios::binary);
      out.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
    }

    ~File()
    {
      std::error_code ec;
      std::filesystem::remove(path, ec);
    }
  };

  Vec3 vertex(const Animator::Figure& f, size_t part)
  {
    Vertex v;
    Animator::skin(f.parts.at(part), f.poses.at(f.parts[part].pose), &v);
    return v.position;
  }

  void rejects(const std::string& bytes, const char* why)
  {
    File file(bytes);
    try
    {
      Animator bad(file.path);
    }
    catch (const std::runtime_error&)
    {
      return;
    }
    throw std::runtime_error(why);
  }

  void control()
  {
    File file(packet());
    Animator play(file.path);
    Animator::Figure f;
    Actor pilot;
    pilot.model = "avatar";
    pilot.clip = "walk001";
    pilot.phase = .25f;
    pilot.pilot = true;
    Appearance look;
    look.hair = 0;
    look.clothes = 0;
    look.skin = 200;
    look.cloth2 = 90;
    play.pose(pilot, 0, look, 10, f);
    require(!f.fading && f.parts.size() == 1 && same(vertex(f, 0), {2, 0, 0}), "phase does not interpolate authored keys");

    // Switching clips keeps the visible pose, then reaches the new one after its authored blend.
    pilot.clip = "idle001";
    pilot.phase = 0;
    play.pose(pilot, 0, look, 10.1f, f);
    require(f.fading && same(vertex(f, 0), {2, 0, 0}), "clip change popped");
    play.pose(pilot, 0, look, 10.35f, f);
    require(same(vertex(f, 0), {1.5f, 0, 0}), "crossfade is not halfway at half its time");
    // Interrupting a fade continues from the blended pose.
    pilot.clip = "walk001";
    pilot.phase = 1;
    play.pose(pilot, 0, look, 10.35f, f);
    require(same(vertex(f, 0), {1.5f, 0, 0}), "interrupted crossfade popped");
    play.pose(pilot, 0, look, 10.8f, f);
    play.pose(pilot, 0, look, 10.86f, f);
    require(!f.fading && same(vertex(f, 0), {5, 0, 0}), "crossfade never finished");
    pilot.clip = "not_authored";
    play.pose(pilot, 0, look, 11.5f, f);
    require(same(vertex(f, 0), {1, 0, 0}), "unknown clip did not fall back to idle");

    // Outfit, hair and trim change which pieces draw; palettes colour them.
    const auto tints = play.dyes(*f.parts[0].material, look);
    require(
      same(tints[0], {200 / 255.f, 1 / 255.f, 0}) && same(tints[1], {0, 0, 0}) && same(tints[2], {90 / 255.f, 5 / 255.f, 0}),
      "mask channels take the wrong colours"
    );
    look.clothes = 2;
    look.hair = 2;
    look.item = 7;
    play.pose(pilot, 0, look, 11.6f, f);
    require(
      f.parts.size() == 3 && play.dyes(*f.parts[0].material, look)[1].z > 0, "appearance change did not swap materials, hair and trim"
    );
    Actor vendor;
    vendor.model = "vendor_human";
    play.pose(vendor, 1, look, 11.6f, f);
    require(f.parts.empty(), "shopkeeper wears the pilot's clothes");

    // The rider's own seat joint lands on the hull's.
    pilot.model = "bike";
    pilot.clip = "bike";
    play.pose(pilot, 0, look, 12, f);
    require(
      same(f.poses.at(0).at(1).position, {0, 2, 0}) && same(f.poses.at(f.parts.back().pose).at(1).position, {0, 2, 0}),
      "rider is not seated on the hull"
    );

    // Banking blends between both spellings of the right engine's mirror. It must not flatten or turn.
    pilot.model = "plane";
    pilot.clip = "fly";
    play.pose(pilot, 0, look, 20, f);
    pilot.clip = "rightplane";
    for (const float seconds : {20.1f, 20.2f, 20.35f, 20.5f, 20.7f})
    {
      play.pose(pilot, 0, look, seconds, f);
      const Transform& engine = f.poses.at(0).at(5);
      require(same(engine.x, {-1, 0, 0}) && same(engine.y, {0, 1, 0}) && same(engine.z, {0, 0, 1}), "right engine twisted while banking");
    }

    const std::string whole = packet();
    rejects(whole.substr(0, whole.size() - 1), "accepted a truncated packet");
    rejects(whole + '\0', "accepted trailing bytes");
    rejects(packet(6), "accepted a vertex bound to a missing joint");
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
    std::fprintf(stderr, "ActorClips: %s\n", e.what());
    return 1;
  }
}
