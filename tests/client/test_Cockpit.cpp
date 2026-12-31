#include "../../client/artwork.hpp"
#include "../../client/name_tags.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <numbers>
#include <stdexcept>
#ifdef __APPLE__
#include <unistd.h>
#endif

namespace
{
  using Surface = std::vector<uint32_t>;

  void require(bool value, const char* detail)
  {
    if (!value)
      throw std::runtime_error(detail);
  }

  void verify_surface(const Surface& pixels, int width, int height)
  {
    require(pixels.size() == static_cast<size_t>(width) * height, "incorrect HUD row count");
    bool translucent = false;
    for (const uint32_t p : pixels)
    {
      const auto a = p >> 24;
      require((p & 255) <= a && ((p >> 8) & 255) <= a && ((p >> 16) & 255) <= a, "HUD is not premultiplied");
      translucent |= a > 0 && a < 255;
    }
    require(translucent, "overlay lost fractional coverage");
    for (int y = height / 2; y < height * 13 / 20; ++y)
      for (int x = width * 9 / 20; x < width * 11 / 20; ++x)
        require(pixels[static_cast<size_t>(y) * width + x] == 0, "pilot masked by stale UI");
  }

  constexpr int width = 960, height = 540;

  // Restrict comparison to the guidance display: the radar intentionally
  // rotates the player symbol in absolute rather than relative coordinates.
  bool same_guidance(const Surface& a, const Surface& b)
  {
    for (size_t y = 0; y < height / 5; ++y)
    {
      const size_t start = y * width + width * 3 / 8;
      if (!std::equal(a.data() + start, a.data() + start + width / 4, b.data() + start))
        return false;
    }
    return true;
  }

  struct Size
  {
    int w, h;
  };

  constexpr Size sizes[] = {{1280, 720}, {1440, 810}, {720, 410}};

  float scale_of(Size s)
  {
    return std::min(static_cast<float>(s.w) / 1280, static_cast<float>(s.h) / 720);
  }

  Surface hud(const sky::Frame& f, Size s)
  {
    Surface pixels;
    sky::drawHud(f, s.w, s.h, pixels);
    return pixels;
  }

  bool overlap(const sky::ui::Rect& a, const sky::ui::Rect& b)
  {
    return a.x < b.x + b.w && b.x < a.x + a.w && a.y < b.y + b.h && b.y < a.y + a.h;
  }

  // The smallest rectangle around every difference, in HUD units.
  sky::ui::Rect changed(const Surface& a, const Surface& b, Size s)
  {
    int left = s.w, top = s.h, right = 0, bottom = 0;
    for (int y = 0; y < s.h; ++y)
      for (int x = 0; x < s.w; ++x)
        if (const size_t i = static_cast<size_t>(y) * s.w + x; a[i] != b[i])
        {
          left = std::min(left, x);
          top = std::min(top, y);
          right = std::max(right, x + 1);
          bottom = std::max(bottom, y + 1);
        }
    if (right == 0)
      return {};
    const float k = 1 / scale_of(s);
    return {left * k, top * k, (right - left) * k, (bottom - top) * k};
  }

  bool within(const sky::ui::Rect& inner, const sky::ui::Rect& outer, float slack)
  {
    return inner.x >= outer.x - slack && inner.y >= outer.y - slack && inner.x + inner.w <= outer.x + outer.w + slack &&
           inner.y + inner.h <= outer.y + outer.h + slack;
  }

  sky::Frame contest()
  {
    sky::Frame f;
    f.mode = "race";
    f.vehicle = "bike";
    f.space = "saharr_test_2";
    f.trackId = 0;
    f.laps = 1;
    f.totalLaps = 3;
    f.target = 0;
    f.gates = {{0, 0, 100}, {100, 0, 0}, {0, 0, -100}};
    f.seconds = 50;
    f.elapsed = 40;
    f.message = "Go!";
    f.notice = "A notice";
    for (int i = 0; i < 6; ++i)
      f.standings.push_back({std::string(60, static_cast<char>('A' + i)), -1, i * 1234.f, i == 3});
    return f;
  }

  void running_order()
  {
    for (const Size size : sizes)
    {
      for (const char* rivalry : {"", "Ghost: 01:20.00"})
      {
        sky::Frame f = contest();
        f.rivalry = rivalry;
        sky::Frame solo = f;
        solo.standings.clear();
        const Surface before = hud(solo, size), full = hud(f, size);
        const float tall = static_cast<float>(size.h) / scale_of(size), slack = 2 / scale_of(size);
        const auto area = sky::standings_area(f, tall);
        const auto touched = changed(before, full, size);
        require(touched.w > area.w * .9f && touched.h > area.h * .9f, "running order missing");
        require(within(touched, {area.x, area.y, area.w, area.h + 4}, slack), "running order spills over the race readouts");
        const float mid = static_cast<float>(size.w) / scale_of(size) / 2;
        for (const sky::ui::Rect& taken :
             {sky::ui::Rect{26, 23, 337, 88}, sky::ui::Rect{26, 118, *rivalry ? 383.f : 0.f, 41},
              sky::ui::Rect{mid - 164, .29f * tall - 46, 328, 96}, sky::ui::Rect{mid - 310, tall - 179, 620, 50},
              sky::ui::Rect{26, tall - 115, 264, 91}})
          require(taken.w == 0 || !overlap(area, taken), "running order covers another readout");
        require(hud(solo, size) == before, "a race against rivals changed the solo picture");

        // The end of a long name stays out of the column of gaps.
        sky::Frame other = f;
        other.standings[1].name = "Al";
        const auto name = changed(full, hud(other, size), size);
        require(name.w > 0 && name.x + name.w <= area.x + 206 + slack, "long name runs into the gaps");
        other = f;
        other.standings[5].time = 83.4f;
        require(hud(other, size) != full, "finish time missing from the running order");
      }
    }
  }

  void crowded_order()
  {
    sky::Frame f = contest();
    f.rivalry = "Ghost: 01:20.00";
    f.standings.resize(30, {"Someone", -1, 5});
    std::swap(f.standings[3], f.standings[29]);
    const auto area = sky::standings_area(f, 720);
    require(area.y + area.h < 720 - 115, "a large field covers the speed");
    sky::Frame other = f;
    other.standings[29].name = "Pilot";
    require(hud(f, sizes[0]) != hud(other, sizes[0]), "player missing from a large field");
  }

  void change_of_place()
  {
    const Size size = sizes[0];
    sky::Frame f = contest();
    hud(f, size);
    f.seconds = f.elapsed = 60;
    std::swap(f.standings[3], f.standings[2]);
    const Surface gained = hud(f, size);
    f.seconds = f.elapsed = 65;
    const Surface settled = hud(f, size);
    require(gained != settled, "no accent for a gained place");
    f.seconds = f.elapsed = 66;
    require(hud(f, size) != gained, "accent does not end");
    std::swap(f.standings[3], f.standings[2]);
    hud(f, size);
    std::swap(f.standings[3], f.standings[2]);
    // A new race starts without one.
    f.seconds = 80;
    f.elapsed = 65;
    const Surface restarted = hud(f, size);
    sky::Frame later = f;
    later.seconds = 90;
    hud(later, size);
    later.seconds = 80;
    require(restarted == hud(later, size), "new race opens with an accent");
  }

  void final_order()
  {
    for (const Size size : sizes)
    {
      sky::Frame f = contest();
      f.mode = "results";
      f.message = "Finish!";
      f.notice.clear();
      f.result = "4th place!  |  +25 gold";
      f.rivalry = "New best";
      for (int i = 0; i < 4; ++i)
        f.standings[i].time = 80.f + i;
      const Surface full = hud(f, size);
      const float left = static_cast<float>(size.w) / scale_of(size) / 2 - 310, top = static_cast<float>(size.h) / scale_of(size) / 2 - 284;
      const float slack = 2 / scale_of(size);
      float bottom = top + 146;
      for (int i = 0; i < 6; ++i)
      {
        sky::Frame other = f;
        other.standings[i].name = "Al";
        const auto name = changed(full, hud(other, size), size);
        require(name.w > 0 && name.y >= bottom - slack, "results do not list everyone in order");
        require(name.x + name.w <= left + 418 + slack, "long name runs into the times");
        bottom = name.y + name.h;
        other = f;
        other.standings[i].time = i < 4 ? -1.f : 99.f;
        const auto time = changed(full, hud(other, size), size);
        require(time.w > 0 && time.x >= left + 420 && time.x + time.w <= left + 583, "result time misplaced");
      }
      require(bottom <= top + 360, "results run into the totals");
      sky::Frame other = f;
      std::swap(other.standings[3].player, other.standings[0].player);
      require(changed(full, hud(other, size), size).w > 500, "player not highlighted in the results");
    }
  }

  struct Scratch
  {
#ifdef __APPLE__
    std::filesystem::path path = std::filesystem::temp_directory_path() / ("sky-cockpit-" + std::to_string(getpid()));
#else
    std::filesystem::path path = std::filesystem::temp_directory_path() / (L"sky-cockpit-" + std::to_wstring(GetCurrentProcessId()));
#endif

    // An artwork.bin without images leaves only the drawn part of the map.
    Scratch()
    {
      require(std::filesystem::create_directory(path), "temporary directory collision");
      const char header[16] = {'S', 'K', 'Y', 'A', 'R', 'T', '0', '2'};
      std::ofstream(path / "artwork.bin", std::ios::binary).write(header, sizeof(header));
    }

    ~Scratch()
    {
      std::error_code ignored;
      std::filesystem::remove(path / "artwork.bin", ignored);
      std::filesystem::remove(path, ignored);
    }
  };

  template <class Draw> Surface paint(Size s, Draw draw)
  {
    Surface pixels(static_cast<size_t>(s.w) * s.h);
    sky::ui::begin_input(s.w, s.h);
    sky::ui::begin_paint(pixels.data(), s.w, s.h);
    draw();
    sky::ui::end_paint();
    sky::ui::end_input();
    return pixels;
  }

  sky::Actor someone(uint32_t id, std::string name, sky::Vec3 position)
  {
    sky::Actor actor;
    actor.model = "avatar";
    actor.position = position;
    actor.id = id;
    actor.name = std::move(name);
    return actor;
  }

  void map_dots()
  {
    const Scratch scratch;
    sky::Artwork art(scratch.path);
    const Size size = sizes[0];
    for (const char* mode : {"race", "world"})
    {
      sky::Frame f = contest();
      f.mode = mode;
      f.player = {-165, 0, 365};
      art.update(f);
      const Surface alone = paint(size, [&] { art.hud(f); });
      f.actors.push_back(someone(1, "Rook", {-150, 0, 330}));
      const auto dot = changed(alone, paint(size, [&] { art.hud(f); }), size);
      require(dot.w >= 3 && dot.w <= 14 && dot.h >= 3 && dot.h <= 14, "person missing from the map");
      require(dot.x > 1280 - 222 && dot.y > 720 - 292, "person drawn off the map");
      const Surface person = paint(size, [&] { art.hud(f); });
      f.actors[0].model = "vendor";
      require(paint(size, [&] { art.hud(f); }) == person, "townsperson marked as a shopkeeper");
      f.actors[0].model = "avatar";
      f.actors[0].id = 0;
      require(paint(size, [&] { art.hud(f); }) == alone, "someone without an id on the map");
    }
  }

  // Everyone walks in the view of a camera at the origin that looks north.
  sky::Frame street()
  {
    sky::Frame f;
    f.mode = "world";
    f.vehicle = "avatar";
    f.camera = {0, 2, 0};
    f.focus = {0, 2, 5};
    f.player = {0, 0, 5};
    f.seconds = 10;
    return f;
  }

  using Labels = std::vector<sky::NameTags::Label>;

  // Long enough for everything to fade in.
  Labels tags(sky::Frame f, Size size, const sky::NameTags::Blocked& blocked = {}, Surface* pixels = nullptr)
  {
    sky::NameTags tags;
    for (int i = 0; i < 10; ++i)
    {
      f.seconds += .05f;
      Surface drawn = paint(size, [&] { tags.draw(f, blocked); });
      if (pixels)
        *pixels = std::move(drawn);
    }
    return Labels(tags.drawn().begin(), tags.drawn().end());
  }

  void name_tags()
  {
    for (const Size size : sizes)
    {
      sky::Frame f = street();
      f.actors = {someone(1, "Rook", {-2, 0, 9}), someone(2, "Behind", {0, 0, -9}), someone(0, "Nobody", {2, 0, 9})};
      const auto near_tag = tags(f, size);
      require(near_tag.size() == 1 && near_tag[0].id == 1 && !near_tag[0].speech, "wrong people named");
      require(near_tag[0].box.h >= 14, "name too small to read");
      require(tags(f, size, [](sky::Vec3, sky::Vec3) { return true; }).empty(), "name shows through a wall");
      f.actors[0].position = {-6, 0, 27};
      const auto far_tag = tags(f, size);
      require(far_tag.size() == 1 && far_tag[0].alpha < near_tag[0].alpha, "name does not fade with distance");
      f.actors[0].position.z = 60;
      require(tags(f, size).empty(), "distant name in town");
      f.actors[0].position.z = 9;
      f.panel = true;
      require(tags(f, size).empty(), "name over a panel");
      f.panel = false;
      f.mode = "results";
      require(tags(f, size).empty(), "name over the results");
    }
  }

  void separate(const Labels& labels, Size size)
  {
    for (size_t i = 0; i < labels.size(); ++i)
    {
      const auto& a = labels[i].box;
      require(a.x >= 0 && a.y >= 0 && a.x + a.w <= size.w && a.y + a.h <= size.h, "label leaves the screen");
      for (size_t j = 0; j < i; ++j)
        require(!overlap(a, labels[j].box), "labels overlap");
    }
  }

  void crowd()
  {
    for (const Size size : sizes)
    {
      sky::Frame f = street();
      for (uint32_t i = 0; i < 12; ++i)
        f.actors.push_back(
          someone(i + 1, "Bartholomew the " + std::to_string(i), {.3f * static_cast<float>(i % 3), 0, 9 + .4f * static_cast<float>(i)})
        );
      auto labels = tags(f, size);
      separate(labels, size);
      require(labels.size() >= 3 && labels.size() < 12 && labels[0].id == 1, "crowd not thinned out from the front");

      f.actors[7].says = "Wind is up on the ridge today. Keep the nose low and brake before the second gate, or the sand will have you.";
      f.actors[3].says = std::string(300, 'w');
      Surface pixels;
      labels = tags(f, size, {}, &pixels);
      separate(labels, size);
      require(std::ranges::count(labels, true, &sky::NameTags::Label::speech) == 2, "speech hidden by the crowd");
      for (const auto& label : labels)
        require(label.speech != (label.id != 4 && label.id != 8), "speech given to the wrong person");

      // Turning on the spot carries everyone through every readout.
      for (const char* mode : {"world", "race"})
      {
        f.mode = mode;
        f.standings = contest().standings;
        f.message = "Ready";
        f.notice = "A notice";
        for (int turn = -8; turn <= 8; ++turn)
        {
          f.focus = {static_cast<float>(turn) * .55f, 2 + .5f * static_cast<float>(turn % 4), 5};
          tags(f, size, {}, &pixels);
          const Surface below = hud(f, size);
          for (size_t i = 0; i < pixels.size(); ++i)
            require(!pixels[i] || !below[i], "label covers a readout");
        }
      }
    }
  }

  void original_panels()
  {
    sky::Frame frame;
    frame.mode = "menu";
    frame.name = "Pilot";
    frame.space = "saharr_test_2";
    Surface pixels;
    sky::drawHud(frame, width, height, pixels);
    const Surface menu = pixels;
    frame.name = "Second pilot";
    sky::drawHud(frame, width, height, pixels);
    require(menu != pixels, "selected pilot not reflected on menu");

    frame.mode = "world";
    frame.vehicle = "avatar";
    frame.help = true;
    sky::drawHud(frame, 803, 601, pixels);
    require(pixels[300 * 803 + 401] != 0, "no help overlay");
    frame.help = false;
    sky::drawHud(frame, 803, 601, pixels);
    verify_surface(pixels, 803, 601);

    frame.mode = "race";
    frame.vehicle = "bike";
    frame.laps = 1;
    frame.totalLaps = 2;
    frame.target = 0;
    frame.gates = {{0, 0, 100}, {100, 0, 0}};
    Surface ahead;
    sky::drawHud(frame, width, height, ahead);
    verify_surface(ahead, width, height);
    frame.gates[0] = {100, 0, 0};
    frame.gates[1] = {0, 0, -100};
    sky::drawHud(frame, width, height, pixels);
    require(!same_guidance(ahead, pixels), "east gate shown straight ahead while facing north");
    frame.heading = std::numbers::pi_v<float> / 2;
    sky::drawHud(frame, width, height, pixels);
    require(same_guidance(ahead, pixels), "turning pilot and gates together changed relative bearing");

    frame.mode = "results";
    frame.result = "3rd place!  |  +50 gold";
    sky::drawHud(frame, width, height, pixels);
    frame.result = "2nd place!  |  +75 gold";
    Surface second;
    sky::drawHud(frame, width, height, second);
    require(pixels != second, "summary did not reflect the script outcome");
  }
} // namespace

int main()
{
  try
  {
    original_panels();
    running_order();
    crowded_order();
    change_of_place();
    final_order();
    map_dots();
    name_tags();
    crowd();
    return 0;
  }
  catch (const std::exception& e)
  {
    std::fprintf(stderr, "Cockpit: %s\n", e.what());
    return 1;
  }
}
