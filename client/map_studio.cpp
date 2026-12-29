#include "map_studio.hpp"
#include "map_view.hpp"
#include "game.hpp"
#include "route.hpp"
#include "track.hpp"
#include "canvas.hpp"
#include <array>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <numbers>
#include <stdexcept>
#include <utility>
#include <vector>

namespace sky
{
  using namespace view;

  namespace
  {
    using Clock = std::chrono::steady_clock;
    constexpr float pi = std::numbers::pi_v<float>;
    // AARRGGBB: cream text on dark blue panels, gold for the current choice, turquoise under the pointer.
    constexpr ui::Color gold = ui::gold, aqua = ui::aqua, muted = ui::muted, coral = ui::red;
    constexpr ui::Color cream = 0xfff4e6c4, dimInk = 0xff5f7c8a, panelInk = 0xf20b2233, fieldInk = 0xff071824, buttonInk = 0xff14384d,
                        hotInk = 0xff1c5566, activeInk = 0xff175e6b, edgeInk = 0xff2d5f73;
    constexpr ui::Color axisInk[] = {0xffff6254, 0xff78e26e, 0xff5c9cff};
    constexpr ui::Color goldInk = 0xffffcf57, aquaInk = 0xff57e8d4, paleInk = 0xdce1f0f5;
    constexpr size_t undoLimit = 32;
    constexpr const char* spaces[] = {"saharr_test_2", "cave_track"};
    constexpr const char* spaceNames[] = {"Saharr", "Cave"};

    struct ItemKind
    {
      const char* label;
      const char* model;
      float lift;
    };

    // Order of MapPickupKind. Lift puts the shipped model naturally above a clicked surface.
    constexpr ItemKind items[] = {
      {"Crystal", "crystal", 1.f},
      {"Air crystal", "crystal_air", 5.f},
      {"Boost", "boost", 0.f},
      {"Air boost", "boost_air", 3.f},
      {"Wide boost", "boost_2", 0.f}
    };
    constexpr float gateLift = 3.f;

    // The town recovers a pilot outside these limits, so nothing on a course may be there.
    void keep_in_world(Vec3& p)
    {
      p.x = std::clamp(p.x, -980.f, 980.f);
      p.y = std::clamp(p.y, -85.f, 275.f);
      p.z = std::clamp(p.z, -980.f, 980.f);
    }

    ui::Point px(Pixel p)
    {
      return {p.x, p.y};
    }

    bool within(ui::Rect r, float x, float y)
    {
      return x >= r.x && y >= r.y && x < r.x + r.w && y < r.y + r.h;
    }

    // Break text at spaces so no line is wider than width.
    std::vector<std::string> wrap(std::string_view text, float width, float size)
    {
      std::vector<std::string> lines(1);
      for (size_t at = 0; at < text.size();)
      {
        const size_t end = std::min(text.find(' ', at), text.size());
        const std::string_view word = text.substr(at, end - at);
        at = end + 1;
        auto& last = lines.back();
        if (last.empty())
          last = word;
        else if (ui::measure(last + ' ' + std::string(word), size) > width)
          lines.emplace_back(word);
        else
          last.append(1, ' ').append(word);
      }
      return lines;
    }

    bool contains(const std::string& text, const char* part)
    {
      const auto same = [](char a, char b)
      {
        return std::tolower(static_cast<unsigned char>(a)) == std::tolower(static_cast<unsigned char>(b));
      };
      const std::string_view key(part);
      return std::search(text.begin(), text.end(), key.begin(), key.end(), same) != text.end();
    }
  }

  struct MapStudio::State
  {
    enum class Kind
    {
      Object,
      Gate,
      Pickup,
      Spawn
    };

    struct Pick
    { // id is an object id, or an index into the course lists
      Kind kind;
      uint32_t id;
      bool operator==(const Pick&) const = default;
    };
    enum class Mode
    {
      Move,
      Rotate,
      Scale
    };
    enum class Brush
    {
      None,
      Model,
      Gate,
      Pickup,
      Spawn
    };
    enum class Ask
    {
      None,
      Unsaved,
      SaveAs,
      Overwrite,
      Delete
    };
    enum class Next
    {
      None,
      Close,
      Blank,
      Load,
      Original
    };

    struct Drag
    {
      int handle;
      Vec3 anchor, axis, grab;
      float start;
      Pixel mouse;
    };

    static constexpr int centre = 3;

    Path data;
    std::unique_ptr<MapLibrary> library;
    MapEdit edit;
    std::vector<MapEdit> undo, redo;
    std::optional<MapEdit> before; // document as it was when the current drag or field edit began
    bool dirty = false;
    int slot = 0; // 1-based, 0 = never saved
    std::vector<MapSlot> slots;
    std::string home; // space the pilot came from

    std::optional<MapStage::Kind> queued;
    bool stale = false, staged = false, running = false;
    Clock::time_point began{};
    std::optional<float> cost; // seconds for the last swap, once measured
    bool measuring = false;

    Camera cam, view; // view is what this frame was rendered with
    bool looking = false;
    Vec3 pilot{};
    float pilotYaw = 0;
    bool pilotSeen = false;

    std::vector<Pick> selected; // the last one is primary
    Mode mode = Mode::Move;
    Brush brush = Brush::None;
    uint32_t model = 0;
    MapPickupKind item = MapPickupKind::Crystal;
    float brushYaw = 0, gateRadius = 35;
    std::optional<Drag> drag;
    bool armed = false;
    bool snapping = true, surface = true, terrainLocked = true, local = false;
    float grid = 1;

    Ask ask = Ask::None;
    Next next = Next::None;
    int nextArg = 0, target = 0;
    bool closing = false, showSelection = false;
    int groundSize = 1;
    std::string note;
    bool noteBad = false;
    Clock::time_point noteUntil{};

    std::vector<std::string> categories;
    int category = 0;
    char filter[48]{}, imageFilter[48]{}, title[49]{};
    std::vector<uint32_t> shown;

    // Panel controls. A field is known by its id while it is pulled or typed into.
    enum : int
    {
      idTitle = 1,
      idSearch,
      idImages,
      idCategory,
      idGround,
      idKind,
      idSurface,
      idGateSize,
      idRadius,
      idTile,
      idHeading,
      idPosition = 16,
      idTurn = 20,
      idSize = 24,
      idTint = 28
    };
    struct Pen
    {
      float x = 0, y = 0, w = 0;
    } pen; // where the next row goes
    float dp = 1, barHeight = 36, panelWidth = 350;
    ui::Rect clipBox{};
    bool modal = false, wheelUsed = false;
    int tab = 0, typing = 0, grabbed = 0, unfolded = 0, hovered = -1;
    float scrolls[4]{}, modelScroll = 0, imageScroll = 0, slotScroll = 0, unfoldScroll = 0;
    float travel = 0, lookTravel = 0;
    Pixel pressedAt{};
    std::string entry, hint; // digits being typed; tip for the control under the pointer

    explicit State(const Path& root) : data(root)
    {
    }

    // ---- document ----
    void say(std::string text, bool bad = false)
    {
      note = std::move(text);
      noteBad = bad;
      noteUntil = Clock::now() + std::chrono::seconds(bad ? 8 : 4);
    }

    template <class F> bool attempt(F f)
    {
      try
      {
        f();
        return true;
      }
      catch (const std::exception& e)
      {
        say(e.what(), true);
        return false;
      }
    }

    void remember(MapEdit old)
    {
      if (undo.size() == undoLimit)
        undo.erase(undo.begin());
      undo.push_back(std::move(old));
      redo.clear();
      dirty = true;
    }

    // One undo step per call.
    template <class F> void change(bool scene, F f)
    {
      commit();
      remember(edit);
      f();
      stale |= scene;
    }

    // One undo step for the whole time a widget or gizmo is held.
    template <class F> void live(bool changed, bool scene, F f)
    {
      if (!changed)
        return;
      if (!before)
        before = edit;
      f();
      stale |= scene;
    }

    void commit()
    {
      if (!before)
        return;
      remember(std::move(*before));
      before.reset();
      drag.reset();
    }

    bool exists(const Pick& p) const
    {
      switch (p.kind)
      {
        case Kind::Object:
          return edit.find(p.id) != nullptr;
        case Kind::Gate:
          return p.id < edit.course.gates.size();
        case Kind::Pickup:
          return p.id < edit.course.pickups.size();
        default:
          return true;
      }
    }

    void step(std::vector<MapEdit>& from, std::vector<MapEdit>& to, const char* text)
    {
      commit();
      if (from.empty())
        return;
      to.push_back(std::move(edit));
      edit = std::move(from.back());
      from.pop_back();
      std::erase_if(selected, [&](const Pick& p) { return !exists(p); });
      dirty = stale = true;
      say(text);
    }

    void set_document(MapEdit doc, int from)
    {
      edit = std::move(doc);
      slot = from;
      undo.clear();
      redo.clear();
      before.reset();
      drag.reset();
      selected.clear();
      brush = Brush::None;
      dirty = false;
      stale = true;
      look_at_pilot(edit.spawn, edit.spawnYaw);
    }

    void look_at_pilot(Vec3 at, float yaw)
    {
      cam.yaw = yaw;
      cam.pitch = -.32f;
      // Centre the view ahead of the pilot, so key placement never lands on
      // them. Stay close on shipped maps, which may be underground.
      const float ahead = edit.blank ? 16.f : 9.f;
      cam.look(at + Vec3{ahead * std::sin(yaw), 1, ahead * std::cos(yaw)}, edit.blank ? 42.f : 14.f);
    }

    // ---- saving ----
    int first_free() const
    {
      for (size_t i = 0; i < slots.size(); ++i)
        if (!slots[i].used)
          return static_cast<int>(i) + 1;
      return 0;
    }

    bool store(int to)
    {
      return attempt(
        [&]
        {
          library->save(to, edit);
          slot = to;
          dirty = false;
          slots = library->slots();
          say("Saved to slot " + std::to_string(to));
        }
      );
    }

    void save()
    {
      commit();
      slots = library->slots();
      const int to = slot ? slot : first_free();
      if (!to)
      {
        target = 0;
        ask = Ask::SaveAs;
        say("Every slot is in use. Choose one to replace.", true);
        return;
      }
      if (store(to))
        resume();
      else
      {
        ask = Ask::None;
        next = Next::None;
      }
    }

    void save_as()
    {
      commit();
      slots = library->slots();
      target = first_free();
      ask = Ask::SaveAs;
    }

    void choose(int to)
    {
      if (slots.at(to - 1).used && to != slot)
      {
        target = to;
        ask = Ask::Overwrite;
      }
      else if (store(to))
        resume();
    }

    void resume()
    {
      ask = Ask::None;
      perform(std::exchange(next, Next::None), nextArg);
    }

    void request(Next what, int arg = 0)
    {
      commit();
      next = what;
      nextArg = arg;
      if (dirty)
        ask = Ask::Unsaved;
      else
        resume();
    }

    void perform(Next what, int arg)
    {
      constexpr float sizes[] = {200, 400, 800};
      switch (what)
      {
        case Next::None:
          break;
        case Next::Close:
          closing = true;
          break;
        case Next::Blank:
          attempt(
            [&]
            {
              set_document(library->blank(home, sizes[groundSize]), 0);
              say("New empty map. Insert or click a model to build.");
            }
          );
          break;
        case Next::Load:
          attempt(
            [&]
            {
              set_document(library->load(arg), arg);
              say("Opened " + edit.title);
            }
          );
          break;
        case Next::Original:
          attempt(
            [&]
            {
              set_document(library->original(spaces[arg]), 0);
              say(std::string("Editing a copy of ") + spaceNames[arg]);
            }
          );
          break;
      }
    }

    void open_saved()
    {
      slots = library->slots();
      int from = slot;
      for (size_t i = 0; i < slots.size() && !from; ++i)
        if (slots[i].used && slots[i].error.empty())
          from = static_cast<int>(i) + 1;
      if (from)
        request(Next::Load, from);
      else
        say("No saved maps yet.", true);
    }

    // ---- selection geometry ----
    void extent(const Pick& p, Vec3& low, Vec3& high) const
    {
      switch (p.kind)
      {
        case Kind::Object:
          library->bounds(*edit.find(p.id), low, high);
          return;
        case Kind::Gate:
          low = high = edit.course.gates[p.id].position;
          return;
        case Kind::Pickup:
          low = high = edit.course.pickups[p.id].position;
          return;
        case Kind::Spawn:
          low = high = edit.spawn;
          return;
      }
    }

    void extent(Vec3& low, Vec3& high) const
    {
      extent(selected.front(), low, high);
      for (const auto& p : selected)
      {
        Vec3 a, b;
        extent(p, a, b);
        low = {std::min(low.x, a.x), std::min(low.y, a.y), std::min(low.z, a.z)};
        high = {std::max(high.x, b.x), std::max(high.y, b.y), std::max(high.z, b.z)};
      }
    }

    // The authored pivot, unless it lies outside the visible model.
    Vec3 anchor() const
    {
      Vec3 low, high;
      extent(selected.back(), low, high);
      if (selected.back().kind != Kind::Object)
        return low;
      const Vec3 p = edit.find(selected.back().id)->world.position;
      constexpr float slack = .5f;
      const bool inside = p.x >= low.x - slack && p.x <= high.x + slack && p.y >= low.y - slack && p.y <= high.y + slack &&
                          p.z >= low.z - slack && p.z <= high.z + slack;
      return inside ? p : (low + high) * .5f;
    }

    Vec3 axis(int i) const
    {
      constexpr Vec3 world[] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
      if ((local || mode == Mode::Scale) && selected.back().kind == Kind::Object)
      {
        const auto& t = edit.find(selected.back().id)->world;
        const Vec3 v = i == 0 ? t.x : i == 1 ? t.y : t.z;
        if (length(v) > 1e-6f)
          return unit(v);
      }
      return world[i];
    }

    bool only_markers() const
    {
      return std::none_of(selected.begin(), selected.end(), [](const Pick& p) { return p.kind == Kind::Object; });
    }

    static float lift(const MapCourse& course, const Pick& p)
    {
      if (p.kind == Kind::Gate)
        return gateLift;
      if (p.kind == Kind::Pickup)
        return items[static_cast<size_t>(course.pickups[p.id].kind)].lift;
      return 0;
    }

    // Every edit below starts from an unmodified document, so holding a
    // gizmo does not accumulate rounding.
    void move_by(const MapEdit& from, Vec3 d)
    {
      for (const auto& p : selected)
      {
        if (p.kind == Kind::Object)
          edit.find(p.id)->world.position = from.find(p.id)->world.position + d;
        else if (p.kind == Kind::Gate)
          keep_in_world(edit.course.gates[p.id].position = from.course.gates[p.id].position + d);
        else if (p.kind == Kind::Pickup)
          keep_in_world(edit.course.pickups[p.id].position = from.course.pickups[p.id].position + d);
        else
          keep_in_world(edit.spawn = from.spawn + d);
      }
    }

    void rotate_by(const MapEdit& from, Vec3 about, Vec3 normal, float angle)
    {
      const auto around = [&](Vec3 p)
      {
        return about + turn(p - about, normal, angle);
      };
      const float yaw = normal.y > .999f ? angle : 0;
      for (const auto& p : selected)
      {
        if (p.kind == Kind::Object)
          edit.find(p.id)->world = turn(from.find(p.id)->world, about, normal, angle);
        else if (p.kind == Kind::Gate)
          keep_in_world(edit.course.gates[p.id].position = around(from.course.gates[p.id].position));
        else if (p.kind == Kind::Pickup)
        {
          auto& it = edit.course.pickups[p.id];
          keep_in_world(it.position = around(from.course.pickups[p.id].position));
          it.yaw = std::remainder(from.course.pickups[p.id].yaw + yaw, 2 * pi);
        }
        else
        {
          keep_in_world(edit.spawn = around(from.spawn));
          edit.spawnYaw = std::remainder(from.spawnYaw + yaw, 2 * pi);
        }
      }
    }

    void scale_by(const MapEdit& from, Vec3 about, int handle, float s)
    {
      for (const auto& p : selected)
      {
        if (p.kind == Kind::Gate)
          edit.course.gates[p.id].radius = std::clamp(from.course.gates[p.id].radius * s, 4.f, 60.f);
        if (p.kind != Kind::Object)
          continue;
        auto& t = edit.find(p.id)->world;
        const auto& o = from.find(p.id)->world;
        if (handle == centre)
        {
          t = {o.x * s, o.y * s, o.z * s, about + (o.position - about) * s};
        }
        else if (p == selected.back())
        {
          const Vec3 row = handle == 0 ? o.x : handle == 1 ? o.y : o.z;
          const Vec3 other = handle == 0 ? cross(o.y, o.z) : handle == 1 ? cross(o.z, o.x) : cross(o.x, o.y);
          const float det = dot(row, other);
          // Keep the anchor still even when it is not the model's own pivot.
          const float along = std::abs(det) > 1e-12f ? dot(about - o.position, other) / det : 0;
          t = o;
          (handle == 0 ? t.x : handle == 1 ? t.y : t.z) = row * s;
          t.position = o.position + row * (along * (1 - s));
        }
      }
    }

    // ---- actions ----
    void place(Vec3 at)
    {
      switch (brush)
      {
        case Brush::None:
          return;
        case Brush::Model:
          place_model(at);
          return;
        case Brush::Gate:
          place_gate(at);
          return;
        case Brush::Pickup:
          place_pickup(at, item);
          return;
        case Brush::Spawn:
          place_spawn(at);
          return;
      }
    }

    Transform brush_pose(Vec3 at) const
    {
      const auto& m = library->models()[model];
      MapPose pose;
      pose.yaw = brushYaw * 180 / pi;
      pose.scale = m.size;
      pose.position = {at.x, at.y - m.low.y * pose.scale.y, at.z}; // rest the base on the surface
      return mapTransform(pose);
    }

    void place_model(Vec3 at)
    {
      if (edit.objects.size() >= MapLibrary::maxObjects)
      {
        say("This map has reached its object limit.", true);
        return;
      }
      change(
        true,
        [&]
        {
          MapObject o;
          o.model = model;
          o.solid = library->models()[model].solid;
          o.world = brush_pose(at);
          selected = {{Kind::Object, edit.add(o)}};
        }
      );
      say("Placed " + library->models()[model].label);
    }

    void place_gate(Vec3 at)
    {
      auto& gates = edit.course.gates;
      if (gates.size() >= MapLibrary::maxGates)
      {
        say("This course has reached its gate limit.", true);
        return;
      }
      change(
        false,
        [&]
        {
          at.y += gateLift;
          keep_in_world(at);
          gates.push_back({at, gateRadius});
          selected = {{Kind::Gate, static_cast<uint32_t>(gates.size() - 1)}};
        }
      );
      say("Gate " + std::to_string(gates.size()));
    }

    void place_pickup(Vec3 at, MapPickupKind kind)
    {
      auto& list = edit.course.pickups;
      if (list.size() >= MapLibrary::maxPickups)
      {
        say("This course has reached its pickup limit.", true);
        return;
      }
      const auto& info = items[static_cast<size_t>(kind)];
      change(
        false,
        [&]
        {
          at.y += info.lift;
          keep_in_world(at);
          list.push_back({kind, at, view.yaw});
          selected = {{Kind::Pickup, static_cast<uint32_t>(list.size() - 1)}};
        }
      );
      say(std::string(info.label) + " placed");
    }

    void place_spawn(Vec3 at)
    {
      change(
        false,
        [&]
        {
          keep_in_world(at);
          edit.spawn = at;
          edit.spawnYaw = std::remainder(view.yaw, 2 * pi);
          selected = {{Kind::Spawn, 0}};
        }
      );
      say("Pilot starts here");
    }

    void erase()
    {
      std::erase_if(selected, [](const Pick& p) { return p.kind == Kind::Spawn; });
      if (selected.empty())
      {
        say("Select something to delete. The spawn can only be moved.", true);
        return;
      }
      const size_t n = selected.size();
      change(
        !only_markers(),
        [&]
        {
          // Highest index first: earlier removals must not shift later ones.
          std::sort(selected.begin(), selected.end(), [](const Pick& a, const Pick& b) { return a.id > b.id; });
          for (const auto& p : selected)
          {
            if (p.kind == Kind::Object)
              edit.erase(p.id);
            else if (p.kind == Kind::Gate)
              edit.course.gates.erase(edit.course.gates.begin() + p.id);
            else
              edit.course.pickups.erase(edit.course.pickups.begin() + p.id);
          }
          selected.clear();
        }
      );
      say(n == 1 ? "Deleted" : "Deleted " + std::to_string(n) + " items");
    }

    void duplicate()
    {
      std::erase_if(selected, [](const Pick& p) { return p.kind == Kind::Spawn; });
      if (selected.empty())
        return;
      const auto count = [&](Kind k)
      {
        return static_cast<size_t>(std::count_if(selected.begin(), selected.end(), [&](const Pick& p) { return p.kind == k; }));
      };
      if (edit.objects.size() + count(Kind::Object) > MapLibrary::maxObjects ||
          edit.course.gates.size() + count(Kind::Gate) > MapLibrary::maxGates ||
          edit.course.pickups.size() + count(Kind::Pickup) > MapLibrary::maxPickups)
      {
        say("No room for that many copies.", true);
        return;
      }
      // Butt the copy against the original along the axis nearest screen right.
      Vec3 low, high;
      extent(low, high);
      const Vec3 r = view.right();
      const bool along_x = std::abs(r.x) >= std::abs(r.z);
      const float width = std::max(along_x ? high.x - low.x : high.z - low.z, only_markers() ? 10.f : .5f);
      const Vec3 d = along_x ? Vec3{std::copysign(width, r.x), 0, 0} : Vec3{0, 0, std::copysign(width, r.z)};
      change(
        !only_markers(),
        [&]
        {
          for (auto& p : selected)
          {
            if (p.kind == Kind::Object)
              p.id = edit.duplicate(p.id, d);
            else if (p.kind == Kind::Gate)
            {
              auto g = edit.course.gates[p.id];
              keep_in_world(g.position = g.position + d);
              edit.course.gates.push_back(g);
              p.id = static_cast<uint32_t>(edit.course.gates.size() - 1);
            }
            else
            {
              auto it = edit.course.pickups[p.id];
              keep_in_world(it.position = it.position + d);
              edit.course.pickups.push_back(it);
              p.id = static_cast<uint32_t>(edit.course.pickups.size() - 1);
            }
          }
        }
      );
      say("Duplicated");
    }

    void quarter()
    {
      if (brush != Brush::None)
      {
        brushYaw = std::remainder(brushYaw + pi / 12, 2 * pi);
        return;
      }
      if (selected.empty())
        return;
      const Vec3 about = anchor();
      change(
        !only_markers(),
        [&]
        {
          const MapEdit from = edit;
          rotate_by(from, about, {0, 1, 0}, pi / 12);
        }
      );
    }

    void drop()
    {
      if (selected.empty())
        return;
      Vec3 low, high;
      extent(low, high);
      const uint32_t self = selected.size() == 1 && selected[0].kind == Kind::Object ? selected[0].id : 0;
      const Vec3 mid{(low.x + high.x) * .5f, low.y + .5f, (low.z + high.z) * .5f};
      auto hit = library->pick(edit, mid, {0, -1, 0}, 5000, true, self);
      if (!hit)
        hit = library->pick(edit, {mid.x, mid.y + 2000, mid.z}, {0, -1, 0}, 5000, true, self);
      if (!hit)
      {
        say("Nothing underneath to rest on.", true);
        return;
      }
      const float rest = selected.size() == 1 ? lift(edit.course, selected[0]) : 0;
      change(
        !only_markers(),
        [&]
        {
          const MapEdit from = edit;
          move_by(from, {0, hit.point.y + rest - low.y, 0});
        }
      );
    }

    void focus()
    {
      Vec3 low = edit.spawn, high = edit.spawn;
      if (!selected.empty())
        extent(low, high);
      const float radius = length(high - low) * .5f;
      cam.look((low + high) * .5f, std::clamp(radius * 2.1f, 8.f, 900.f));
    }

    void play()
    {
      commit();
      if (!attempt([&] { library->validate(edit); }))
        return;
      const Vec3 from = edit.spawn + Vec3{0, 2, 0};
      if (!edit.course.plane && !library->pick(edit, from, {0, -1, 0}, 80))
      {
        say("Move the pilot spawn above ground before a test drive.", true);
        return;
      }
      brush = Brush::None;
      looking = armed = false;
      pilotSeen = false;
      queued = MapStage::Kind::Play;
    }

    // A complete course to try and then reshape: the known driving line on a
    // shipped map, an oval on an empty one.
    void example()
    {
      if (!edit.course.gates.empty() || !edit.course.pickups.empty())
      {
        say("The example only goes on a map with an empty course.", true);
        return;
      }
      MapCourse course;
      Vec3 start{};
      float heading = 0;
      if (edit.blank)
      {
        Vec3 low = edit.spawn - Vec3{100, 0, 100}, high = edit.spawn + Vec3{100, 0, 100};
        for (const auto& o : edit.objects)
        {
          if (library->models()[o.model].shape == MapShape::Ground)
          {
            library->bounds(o, low, high);
            break;
          }
        }
        const Vec3 mid{(low.x + high.x) * .5f, high.y, (low.z + high.z) * .5f};
        const float rx = std::min((high.x - low.x) * .32f, 300.f), rz = std::min((high.z - low.z) * .32f, 300.f);
        const auto oval = [&](float turn_part, float up)
        {
          const float a = turn_part * 2 * pi;
          return mid + Vec3{-rx * std::cos(a), up, rz * std::sin(a)};
        };
        constexpr int count = 6;
        const float radius = std::clamp(std::min(rx, rz) * .2f, 8.f, 20.f);
        for (int i = 0; i < count; ++i)
        {
          const float at = static_cast<float>(i) / count;
          course.gates.push_back({oval(at, gateLift), radius});
          const Vec3 a = oval(at + .07f, 0), b = oval(at + .10f, 0);
          const float yaw = std::atan2(b.x - a.x, b.z - a.z);
          const bool boost = i % 2 == 1;
          const auto kind = boost ? MapPickupKind::Boost : MapPickupKind::Crystal;
          course.pickups.push_back({kind, oval(at + .085f, items[static_cast<size_t>(kind)].lift), yaw});
        }
        start = oval(-.06f, 0);
        const Vec3 ahead = course.gates[0].position;
        heading = std::atan2(ahead.x - start.x, ahead.z - start.z);
      }
      else
      {
        const auto road = ridingLine(edit.space == "cave_track");
        const size_t last = road.size() - 1; // the line closes on itself
        constexpr size_t count = 6;
        for (size_t i = 0; i < count; ++i)
        {
          const size_t at = 1 + i * last / count;
          course.gates.push_back({road[at], 20});
          const Vec3 a = road[at], b = road[at + 1];
          const auto kind = i % 2 ? MapPickupKind::AirBoost : MapPickupKind::Crystal;
          Vec3 p = (a + b) * .5f;
          if (i % 2)
            p.y -= 1.5f;
          course.pickups.push_back({kind, p, std::atan2(b.x - a.x, b.z - a.z)});
        }
        start = road[0];
        heading = std::atan2(road[1].x - road[0].x, road[1].z - road[0].z);
        if (const auto hit = library->pick(edit, start + Vec3{0, 2, 0}, {0, -1, 0}, 80))
          start = hit.point;
      }
      for (auto& g : course.gates)
        keep_in_world(g.position);
      for (auto& p : course.pickups)
        keep_in_world(p.position);
      change(
        false,
        [&]
        {
          edit.course = std::move(course);
          edit.spawn = start;
          edit.spawnYaw = heading;
          selected.clear();
        }
      );
      look_at_pilot(start, heading);
      say("Example course added. F5 to drive it.");
    }

    // ---- viewport ----
    // The solid or visible surface under a pixel, else the spawn's level plane.
    Vec3 aim(Pixel at, uint32_t ignore = 0) const
    {
      const Ray r = view.ray(at);
      Vec3 p;
      if (const auto hit = library->pick(edit, r.origin, r.dir, 5000, true, ignore))
        p = hit.point;
      else
      {
        const auto level = hitPlane(r, {0, edit.spawn.y, 0}, {0, 1, 0});
        p = level && length(*level - r.origin) < 600 ? *level : r.origin + r.dir * 30;
      }
      if (snapping)
      {
        p.x = snap(p.x, grid);
        p.z = snap(p.z, grid);
      }
      return p;
    }

    Pixel middle() const
    {
      return {view.width * .5f, view.height * .5f};
    }

    std::optional<Pick> pick_at(Pixel mouse) const
    {
      std::optional<Pick> best;
      float nearest = 15;
      const auto marker = [&](Pick p, Vec3 at)
      {
        const auto s = view.project(at);
        if (!s)
          return;
        const float d = std::hypot(s->x - mouse.x, s->y - mouse.y);
        if (d < nearest)
        {
          nearest = d;
          best = p;
        }
      };
      for (uint32_t i = 0; i < edit.course.gates.size(); ++i)
        marker({Kind::Gate, i}, edit.course.gates[i].position);
      for (uint32_t i = 0; i < edit.course.pickups.size(); ++i)
        marker({Kind::Pickup, i}, edit.course.pickups[i].position);
      marker({Kind::Spawn, 0}, edit.spawn + Vec3{0, 1, 0});
      if (best)
        return best;
      const Ray r = view.ray(mouse);
      // Terrain still blocks the ray when locked; it just cannot be chosen.
      const auto hit = library->pick(edit, r.origin, r.dir);
      if (!hit)
        return std::nullopt;
      const auto* o = edit.find(hit.id);
      if (terrainLocked && library->models()[o->model].terrain)
        return std::nullopt;
      return Pick{Kind::Object, hit.id};
    }

    void line(Vec3 a, Vec3 b, ui::Color color, float width = 1.5f) const
    {
      Pixel p, q;
      if (view.segment(a, b, p, q))
        ui::line(px(p), px(q), color, width);
    }

    void outline(const Transform& t, Vec3 low, Vec3 high, ui::Color color) const
    {
      std::array<Vec3, 8> c;
      for (unsigned i = 0; i < 8; ++i)
        c[i] = point(t, {i & 1 ? high.x : low.x, i & 2 ? high.y : low.y, i & 4 ? high.z : low.z});
      for (unsigned i = 0; i < 8; ++i)
        for (unsigned bit = 1; bit < 8; bit <<= 1)
          if (!(i & bit))
            line(c[i], c[i | bit], color);
    }

    void ring(Vec3 at, Vec3 u, Vec3 v, float radius, ui::Color color, float width = 1.5f) const
    {
      constexpr int n = 48;
      Vec3 last = at + u * radius;
      for (int i = 1; i <= n; ++i)
      {
        const float a = 2 * pi * static_cast<float>(i) / n;
        const Vec3 p = at + u * (radius * std::cos(a)) + v * (radius * std::sin(a));
        line(last, p, color, width);
        last = p;
      }
    }

    bool chosen(Pick p) const
    {
      return std::find(selected.begin(), selected.end(), p) != selected.end();
    }

    void markers() const
    {
      const auto& gates = edit.course.gates;
      for (size_t i = 0; i < gates.size(); ++i)
      {
        const Vec3 at = gates[i].position;
        const Vec3 from = i ? gates[i - 1].position : edit.course.circuit && gates.size() > 1 ? gates.back().position : edit.spawn;
        const Vec3 d = at - from;
        const Vec3 side = std::hypot(d.x, d.z) > .01f ? unit({d.z, 0, -d.x}) : Vec3{1, 0, 0};
        const bool on = chosen({Kind::Gate, static_cast<uint32_t>(i)});
        ring(at, side, {0, 1, 0}, gates[i].radius, on ? goldInk : aquaInk, on ? 2.5f : 1.5f);
        if (i || (edit.course.circuit && gates.size() > 1))
          line(from, at, 0x5a57e8d4, 1);
        if (const auto s = view.project(at))
        {
          char text[12];
          std::snprintf(text, sizeof(text), "%zu", i + 1);
          ui::circle(px(*s), 13, 0xdc051826);
          ui::circle(px(*s), 13, on ? goldInk : aquaInk, false, 2);
          ui::text({s->x - 13, s->y - 9, 26, 18}, text, paleInk, 13, ui::center, true);
        }
      }
      for (size_t i = 0; i < edit.course.pickups.size(); ++i)
      {
        const auto s = view.project(edit.course.pickups[i].position);
        if (!s)
          continue;
        const bool on = chosen({Kind::Pickup, static_cast<uint32_t>(i)});
        ui::circle(px(*s), on ? 9.f : 6.f, on ? goldInk : paleInk, false, 2);
      }
      const bool on = chosen({Kind::Spawn, 0});
      const Vec3 nose{std::sin(edit.spawnYaw), 0, std::cos(edit.spawnYaw)};
      const Vec3 base = edit.spawn + Vec3{0, .1f, 0};
      ring(base, {1, 0, 0}, {0, 0, 1}, 1.4f, on ? goldInk : aquaInk, 2);
      line(base, base + nose * 4, on ? goldInk : aquaInk, 2);
      if (const auto s = view.project(edit.spawn + Vec3{0, 1, 0}))
        ui::circle(px(*s), on ? 9.f : 6.f, on ? goldInk : aquaInk, false, 2);
    }

    static void perpendicular(Vec3 n, Vec3& u, Vec3& v)
    {
      u = unit(cross(std::abs(n.y) < .9f ? Vec3{0, 1, 0} : Vec3{1, 0, 0}, n));
      v = cross(n, u);
    }

    // Draw the gizmo and return the handle under the mouse, or -1.
    int gizmo(Pixel mouse) const
    {
      const Vec3 at = anchor();
      const auto origin = view.project(at);
      if (!origin)
        return -1;
      const float reach = view.size(at, 86);
      int hover = -1;
      float nearest = 9;
      std::array<Vec3, 3> ends;
      for (int i = 0; i < 3; ++i)
      {
        const Vec3 a = axis(i);
        ends[i] = at + a * reach;
        if (mode == Mode::Rotate)
        {
          if (i != 1 && only_markers())
            continue;
          Vec3 u, v;
          perpendicular(a, u, v);
          constexpr int n = 40;
          for (int k = 0; k < n; ++k)
          {
            const float s = 2 * pi * k / n, t = 2 * pi * (k + 1) / n;
            Pixel p, q;
            if (!view.segment(at + (u * std::cos(s) + v * std::sin(s)) * reach, at + (u * std::cos(t) + v * std::sin(t)) * reach, p, q))
              continue;
            if (const float d = distance(mouse, p, q); d < nearest)
            {
              nearest = d;
              hover = i;
            }
          }
        }
        else
        {
          if (mode == Mode::Scale && only_markers())
            continue;
          Pixel p, q;
          if (!view.segment(at, ends[i], p, q))
            continue;
          if (const float d = distance(mouse, p, q); d < nearest)
          {
            nearest = d;
            hover = i;
          }
        }
      }
      if (mode != Mode::Rotate && std::hypot(mouse.x - origin->x, mouse.y - origin->y) < 11)
        hover = centre;
      const int lit = drag ? drag->handle : hover;
      for (int i = 0; i < 3; ++i)
      {
        const ui::Color color = lit == i ? goldInk : axisInk[i];
        if (mode == Mode::Rotate)
        {
          if (i != 1 && only_markers())
            continue;
          Vec3 u, v;
          perpendicular(axis(i), u, v);
          ring(at, u, v, reach, color, lit == i ? 3.5f : 2.2f);
        }
        else
        {
          if (mode == Mode::Scale && only_markers())
            continue;
          line(at, ends[i], color, lit == i ? 4.f : 2.6f);
          const auto e = view.project(ends[i]);
          if (!e)
            continue;
          if (mode == Mode::Move)
            ui::circle(px(*e), 6, color);
          else
            ui::fill({e->x - 5, e->y - 5, 10, 10}, color);
        }
      }
      if (mode != Mode::Rotate)
      {
        const ui::Color color = lit == centre ? goldInk : paleInk;
        ui::fill({origin->x - 6, origin->y - 6, 12, 12}, color, 2);
      }
      return hover;
    }

    void begin(int handle, Pixel mouse)
    {
      const Vec3 at = anchor();
      Drag d{handle, at, handle == centre ? Vec3{0, 1, 0} : axis(handle), at, 0, mouse};
      const Ray r = view.ray(mouse);
      if (mode == Mode::Rotate)
      {
        const auto p = hitPlane(r, at, d.axis);
        if (!p)
        {
          say("Turn the camera to see that ring from the side.", true);
          return;
        }
        d.grab = unit(*p - at);
      }
      else if (handle == centre)
      {
        if (const auto p = hitPlane(r, at, {0, 1, 0}))
          d.grab = *p;
      }
      else
      {
        const auto t = alongAxis(r, at, d.axis);
        if (!t)
          return;
        d.start = *t;
      }
      drag = d;
    }

    void pull(Pixel mouse)
    {
      const Drag d = *drag;
      if (!before && std::hypot(mouse.x - d.mouse.x, mouse.y - d.mouse.y) < 3)
        return; // a click is not an edit
      const Ray r = view.ray(mouse);
      const float step = snapping ? grid : 0;
      const bool scene = !only_markers();
      const auto apply = [&](auto f)
      {
        live(true, scene, [&] { f(*before); });
      };
      if (mode == Mode::Rotate)
      {
        const auto p = hitPlane(r, d.anchor, d.axis);
        if (!p)
          return;
        const Vec3 to = unit(*p - d.anchor);
        const float angle = snap(std::atan2(dot(d.axis, cross(d.grab, to)), dot(d.grab, to)), snapping ? pi / 12 : 0);
        apply([&](const MapEdit& from) { rotate_by(from, d.anchor, d.axis, angle); });
      }
      else if (mode == Mode::Scale)
      {
        float s;
        if (d.handle == centre)
          s = std::exp((mouse.x - d.mouse.x + d.mouse.y - mouse.y) * .006f);
        else
        {
          const auto t = alongAxis(r, d.anchor, d.axis);
          if (!t || std::abs(d.start) < 1e-4f)
            return;
          s = *t / d.start;
        }
        s = std::clamp(snap(s, snapping ? .1f : 0), .05f, 40.f);
        apply([&](const MapEdit& from) { scale_by(from, d.anchor, d.handle, s); });
      }
      else if (d.handle != centre)
      {
        const auto t = alongAxis(r, d.anchor, d.axis);
        if (t)
          apply([&](const MapEdit& from) { move_by(from, d.axis * snap(*t - d.start, step)); });
      }
      else if (surface && selected.size() == 1)
      {
        const Pick p = selected[0];
        if (!before)
          before = edit;
        Vec3 low, high;
        // Measure the unmoved original: the edited copy is already mid-drag.
        if (p.kind == Kind::Object)
          library->bounds(*before->find(p.id), low, high);
        else
          low = p.kind == Kind::Gate     ? before->course.gates[p.id].position
                : p.kind == Kind::Pickup ? before->course.pickups[p.id].position
                                         : before->spawn;
        Vec3 to = aim(mouse, p.kind == Kind::Object ? p.id : 0);
        to.y += lift(edit.course, p);
        apply([&](const MapEdit& from) { move_by(from, to - Vec3{d.anchor.x, low.y, d.anchor.z}); });
      }
      else if (const auto p = hitPlane(r, d.anchor, {0, 1, 0}); p && length(*p - r.origin) < 4000)
      {
        apply([&](const MapEdit& from) { move_by(from, {snap(p->x - d.grab.x, step), 0, snap(p->z - d.grab.z, step)}); });
      }
    }

    bool over_world(Pixel mouse) const
    {
      return ask == Ask::None && !grabbed && mouse.y >= barHeight && mouse.x < view.width - panelWidth;
    }

    void viewport()
    {
      const auto& in = ui::input();
      const Pixel mouse{in.x, in.y};
      const bool over = over_world(mouse);
      markers();
      for (const auto& p : selected)
      {
        if (p.kind != Kind::Object)
          continue;
        const auto& o = *edit.find(p.id);
        const auto& m = library->models()[o.model];
        outline(o.world, m.low, m.high, p == selected.back() ? goldInk : aquaInk);
      }
      if (brush != Brush::None)
      {
        armed = false;
        if (!over || looking)
          return;
        const Vec3 at = aim(mouse);
        if (brush == Brush::Model)
        {
          const auto& m = library->models()[model];
          outline(brush_pose(at), m.low, m.high, goldInk);
        }
        else
        {
          ring(at + Vec3{0, .1f, 0}, {1, 0, 0}, {0, 0, 1}, brush == Brush::Gate ? gateRadius : 1.5f, goldInk, 2);
        }
        if (in.pressed)
          place(at);
        return;
      }
      const int handle = selected.empty() ? -1 : gizmo(mouse);
      if (drag)
      {
        if (in.down)
          pull(mouse);
        else
        {
          drag.reset();
          if (before)
            commit();
        }
        return;
      }
      if (over && in.pressed)
      {
        if (handle >= 0)
        {
          begin(handle, mouse);
          return;
        }
        const bool adding = in.held[VK_CONTROL];
        const auto p = pick_at(mouse);
        armed = false;
        if (!p)
        {
          if (!adding)
            selected.clear();
        }
        else if (adding)
        {
          if (!std::erase(selected, *p))
            selected.push_back(*p);
        }
        else if (chosen(*p))
        {
          armed = true;
          pressedAt = mouse;
        }
        else
          selected = {*p};
        showSelection = p.has_value();
      }
      // Pressing on something already selected and pulling moves it, so an
      // ordinary click can never nudge a shipped model.
      if (armed && !in.down)
        armed = false;
      else if (armed && std::hypot(mouse.x - pressedAt.x, mouse.y - pressedAt.y) > 6 && !selected.empty())
      {
        armed = false;
        mode = Mode::Move;
        begin(centre, mouse);
      }
    }

    void flight()
    {
      const auto& in = ui::input();
      const float dt = std::min(in.dt, .1f);
      const bool over = over_world({in.x, in.y});
      const bool fast = in.held[VK_SHIFT];
      if (over && in.right_pressed)
      {
        looking = true;
        lookTravel = 0;
      }
      if (!in.right_down)
      {
        if (looking && lookTravel < 4)
          brush = Brush::None;
        looking = false;
      }
      if (looking)
      {
        lookTravel += std::abs(in.dx) + std::abs(in.dy);
        cam.yaw = std::remainder(cam.yaw + in.dx * .0045f, 2 * pi);
        cam.pitch = std::clamp(cam.pitch - in.dy * .0045f, -1.5f, 1.5f);
      }
      if (over && in.held[VK_MBUTTON])
      {
        const float metres = view.size(view.position + view.forward() * 40, 1);
        cam.position = cam.position - cam.right() * (in.dx * metres) + cam.up() * (in.dy * metres);
      }
      if (over && in.wheel != 0)
        cam.position = cam.position + cam.forward() * (in.wheel * (fast ? 24.f : 6.f));
      if (typing || in.held[VK_CONTROL] || in.held[VK_MENU] || ask != Ask::None)
        return;
      const auto held = [&](int a, int b)
      {
        return in.held[a] || in.held[b] ? 1.f : 0.f;
      };
      const float ahead = held('W', VK_UP) - held('S', VK_DOWN);
      const float across = held('D', VK_RIGHT) - held('A', VK_LEFT);
      const float rise = held('E', VK_PRIOR) - held('Q', VK_NEXT);
      const Vec3 go = cam.forward() * ahead + cam.right() * across + Vec3{0, rise, 0};
      if (const float n = length(go); n > .01f)
        cam.position = cam.position + go * (dt * (fast ? 95.f : 26.f) / std::max(1.f, n));
      cam.position = {
        std::clamp(cam.position.x, -3000.f, 3000.f), std::clamp(cam.position.y, -300.f, 1500.f), std::clamp(cam.position.z, -3000.f, 3000.f)
      };
    }

    void shortcuts()
    {
      const auto& in = ui::input();
      if (typing || ask != Ask::None || before || in.held[VK_MENU])
        return;
      const bool control = in.held[VK_CONTROL];
      const auto hit = [&](int key, bool ctrl = false)
      {
        return control == ctrl && in.key[key];
      };
      if (hit(VK_F5))
      {
        play();
        return;
      }
      if (hit(VK_F6) || hit('S', true))
      {
        save();
        return;
      }
      if (hit(VK_F11))
      {
        save_as();
        return;
      }
      if (hit(VK_F8) || hit('N', true))
      {
        request(Next::Blank);
        return;
      }
      if (hit(VK_F9) || hit('O', true))
      {
        open_saved();
        return;
      }
      if (hit('U') || hit('Z', true))
        step(undo, redo, "Undone");
      if (hit('Y') || hit('Y', true))
        step(redo, undo, "Redone");
      if (hit('K') || hit('D', true))
        duplicate();
      if (hit(VK_DELETE))
        erase();
      if (hit(VK_INSERT))
        place_model(aim(middle()));
      if (hit('G'))
        place_gate(aim(middle()));
      if (hit('C'))
        place_pickup(aim(middle()), MapPickupKind::Crystal);
      if (hit('B'))
        place_pickup(aim(middle()), MapPickupKind::Boost);
      if (hit('P'))
        place_spawn(aim(middle()));
      if (hit('O'))
        example();
      if (hit('F'))
        focus();
      if (hit('R'))
        quarter();
      if (hit('V'))
        drop();
      if (hit('X'))
        snapping = !snapping;
      if (hit('1'))
        mode = Mode::Move;
      if (hit('2'))
        mode = Mode::Rotate;
      if (hit('3'))
        mode = Mode::Scale;
    }

    // ---- controls ----
    // Sizes are design pixels at 1280x720 times dp. Controls act on the press,
    // and only inside the region being clipped, so a scrolled-away row is inert.
    void arrange(float width, float height)
    {
      dp = std::clamp(std::min(width / 1280, height / 720), 1.f, 2.5f);
      barHeight = 36 * dp;
      panelWidth = std::clamp(width * .29f, 272 * dp, 350 * dp);
      clipBox = {0, 0, width, height};
      modal = ask != Ask::None;
      wheelUsed = false;
      hint.clear();
    }

    bool usable(ui::Rect r) const
    {
      const auto& in = ui::input();
      return !modal && !grabbed && !drag && !looking && within(clipBox, in.x, in.y) && within(r, in.x, in.y);
    }

    ui::Rect next_row(float height = 24)
    {
      const ui::Rect r{pen.x, pen.y, pen.w, height * dp};
      pen.y += r.h + 4 * dp;
      return r;
    }

    // The i-th of n equal cells sharing a row.
    ui::Rect column(ui::Rect r, int i, int n) const
    {
      const float gap = 4 * dp, w = (r.w - gap * static_cast<float>(n - 1)) / static_cast<float>(n);
      return {r.x + (w + gap) * static_cast<float>(i), r.y, w, r.h};
    }

    void caption(std::string_view text, ui::Color color = cream)
    {
      ui::text(next_row(20), text, color, 13 * dp);
    }

    void paragraph(std::string_view text, ui::Color color = cream)
    {
      for (const auto& part : wrap(text, pen.w, 13 * dp))
        caption(part, color);
    }

    void section(std::string_view text)
    {
      pen.y += 4 * dp;
      const ui::Rect r = next_row(20);
      const float used = ui::measure(text, 13 * dp, true) + 8 * dp, y = r.y + r.h / 2;
      ui::text(r, text, gold, 13 * dp, ui::left, true);
      ui::line({r.x + used, y}, {r.x + r.w, y}, edgeInk);
    }

    bool press(ui::Rect r, std::string_view label, bool enabled = true, bool on = false, const char* tip = nullptr)
    {
      const bool hot = usable(r);
      if (hot && tip)
        hint = tip;
      const bool lit = hot && enabled;
      ui::fill(r, on ? activeInk : lit ? hotInk : buttonInk, 4 * dp);
      ui::outline(r, on ? gold : lit ? aqua : edgeInk, 1, 4 * dp);
      ui::text(r, label, !enabled ? dimInk : on ? gold : cream, 13 * dp, ui::center, on);
      return lit && ui::input().pressed;
    }

    bool arrow(ui::Rect r, bool up, bool enabled)
    {
      const bool hit = press(r, "", enabled);
      const float x = r.x + r.w / 2, y = r.y + r.h / 2, s = 4 * dp, d = up ? -s : s;
      ui::triangle({x - s, y - d}, {x + s, y - d}, {x, y + d}, enabled ? cream : dimInk);
      return hit;
    }

    bool tick(const char* label, bool& value, bool enabled = true, const char* tip = nullptr)
    {
      const ui::Rect r = next_row();
      const ui::Rect box{r.x, r.y + 3 * dp, 18 * dp, 18 * dp};
      const bool hot = usable(r);
      if (hot && tip)
        hint = tip;
      ui::fill(box, fieldInk, 3 * dp);
      ui::outline(box, hot && enabled ? aqua : edgeInk, 1, 3 * dp);
      if (value)
        ui::fill({box.x + 4 * dp, box.y + 4 * dp, 10 * dp, 10 * dp}, enabled ? gold : dimInk, 2 * dp);
      ui::text({r.x + 26 * dp, r.y, r.w - 26 * dp, r.h}, label, enabled ? cream : dimInk, 13 * dp);
      if (!hot || !enabled || !ui::input().pressed)
        return false;
      value = !value;
      return true;
    }

    void well(ui::Rect r, bool lit, bool chosen_now) const
    {
      ui::fill(r, fieldInk, 4 * dp);
      ui::outline(r, chosen_now ? gold : lit ? aqua : edgeInk, 1, 4 * dp);
    }

    // Pull sideways to change the value, or click and type one; Enter applies it.
    bool number(int id, ui::Rect r, float& value, float rate, float low, float high, const char* format)
    {
      const auto& in = ui::input();
      const bool hot = usable(r);
      float to = value;
      if (hot && in.pressed)
      {
        grabbed = id;
        travel = 0;
      }
      else if (grabbed == id)
      {
        travel += std::abs(in.dx);
        if (travel > 3)
          to += in.dx * rate;
        if (!in.down)
        {
          grabbed = 0;
          if (travel <= 3)
          {
            typing = id;
            entry.clear();
          }
        }
      }
      if (typing == id)
      {
        for (const char c : in.chars)
          if (((c >= '0' && c <= '9') || c == '.' || c == '-') && entry.size() < 12)
            entry += c;
        if (in.key[VK_BACK] && !entry.empty())
          entry.pop_back();
        if (in.key[VK_RETURN])
        {
          if (!entry.empty())
            to = std::strtof(entry.c_str(), nullptr);
          typing = 0;
        }
      }
      if (low < high)
        to = std::clamp(to, low, high);
      well(r, hot || grabbed == id, typing == id);
      char display[32];
      if (typing == id)
        std::snprintf(display, sizeof(display), "%s_", entry.c_str());
      else
        std::snprintf(display, sizeof(display), format, to);
      ui::text(r, display, typing == id ? gold : cream, 13 * dp, ui::center);
      return std::exchange(value, to) != to;
    }

    // A caption and one number box per component.
    bool number_row(
      int id, const char* label, float* values, int count, float rate, float low, float high, const char* format, const char* tip = nullptr,
      float name = 74
    )
    {
      const ui::Rect r = next_row();
      const ui::Rect caption{r.x, r.y, name * dp, r.h};
      ui::text(caption, label, muted, 13 * dp);
      if (tip && usable(caption))
        hint = tip;
      const ui::Rect fields{r.x + caption.w, r.y, r.w - caption.w, r.h};
      bool changed = false;
      for (int i = 0; i < count; ++i)
        changed |= number(id + i, column(fields, i, count), values[i], rate, low, high, format);
      return changed;
    }

    bool text_field(int id, char* text, size_t capacity, const char* prompt)
    {
      const auto& in = ui::input();
      const ui::Rect r = next_row();
      const bool hot = usable(r);
      if (hot && in.pressed)
        typing = id;
      size_t n = std::strlen(text);
      bool changed = false;
      if (typing == id)
      {
        for (const char c : in.chars)
        {
          if (c < 32 || c > 126 || n + 1 >= capacity)
            continue;
          text[n++] = c;
          changed = true;
        }
        if (in.key[VK_BACK] && n)
        {
          --n;
          changed = true;
        }
        text[n] = 0;
        if (in.key[VK_RETURN])
          typing = 0;
      }
      well(r, hot, typing == id);
      const ui::Rect inner{r.x + 8 * dp, r.y, r.w - 16 * dp, r.h};
      if (typing == id)
        ui::text(inner, std::string(text) + '_', cream, 13 * dp);
      else
        ui::text(inner, n ? text : prompt, n ? cream : dimInk, 13 * dp);
      return changed;
    }

    // Equal rows in a framed box that the wheel scrolls. Returns the row pressed, or -1,
    // and leaves the row under the pointer in hovered.
    template <class Label, class On> int list_box(ui::Rect r, int count, float& offset, Label label, On on)
    {
      const auto& in = ui::input();
      const float h = 22 * dp, all = h * static_cast<float>(count);
      const bool inside = usable(r);
      if (inside && in.wheel != 0)
      {
        offset -= in.wheel * h * 3;
        wheelUsed = true;
      }
      offset = std::clamp(offset, 0.f, std::max(0.f, all - r.h));
      well(r, false, false);
      ui::clip(r);
      int hit = -1;
      hovered = -1;
      for (int i = static_cast<int>(offset / h); i < count; ++i)
      {
        const ui::Rect line{r.x + 2 * dp, r.y + h * static_cast<float>(i) - offset, r.w - 10 * dp, h};
        if (line.y >= r.y + r.h)
          break;
        const bool hot = inside && within(line, in.x, in.y);
        const bool marked = on(i);
        if (marked || hot)
          ui::fill(line, marked ? activeInk : hotInk, 3 * dp);
        ui::text({line.x + 6 * dp, line.y, line.w - 8 * dp, h}, label(i), marked ? gold : cream, 13 * dp);
        if (!hot)
          continue;
        hovered = i;
        if (in.pressed)
          hit = i;
      }
      ui::unclip();
      if (all > r.h)
        ui::fill({r.x + r.w - 6 * dp, r.y + r.h * offset / all, 4 * dp, r.h * r.h / all}, edgeInk, 2 * dp);
      return hit;
    }

    // A value button that unfolds its options underneath. Returns the option pressed, or -1.
    template <class Label> int choice(int id, ui::Rect r, int count, int current, Label label)
    {
      if (press(r, label(current), true, unfolded == id))
      {
        unfolded = unfolded == id ? 0 : id;
        unfoldScroll = 0;
      }
      const float x = r.x + r.w - 14 * dp, y = r.y + r.h / 2, s = 4 * dp;
      ui::triangle({x - s, y - s / 2}, {x + s, y - s / 2}, {x, y + s}, cream);
      if (unfolded != id)
        return -1;
      const ui::Rect options{pen.x, pen.y, pen.w, 22 * dp * static_cast<float>(std::min(count, 8))};
      pen.y += options.h + 4 * dp;
      const int hit = list_box(options, count, unfoldScroll, label, [&](int i) { return i == current; });
      if (hit >= 0)
        unfolded = 0;
      return hit;
    }

    void begin_body(ui::Rect r, float offset)
    {
      clipBox = r;
      ui::clip(r);
      pen = {r.x + 10 * dp, r.y + 8 * dp - offset, r.w - 20 * dp};
    }

    void end_body(float& offset, float width, float height)
    {
      const auto& in = ui::input();
      const ui::Rect r = clipBox;
      ui::unclip();
      const float all = pen.y + offset - r.y + 8 * dp;
      if (usable(r) && !wheelUsed && in.wheel != 0)
        offset -= in.wheel * 60 * dp;
      offset = std::clamp(offset, 0.f, std::max(0.f, all - r.h));
      if (all > r.h)
        ui::fill({r.x + r.w - 5 * dp, r.y + r.h * offset / all, 3 * dp, r.h * r.h / all}, edgeInk, 1.5f * dp);
      clipBox = {0, 0, width, height};
    }

    // ---- windows ----
    void toolbar(float width)
    {
      ui::fill({0, 0, width, barHeight}, panelInk);
      ui::line({0, barHeight}, {width, barHeight}, edgeInk);
      float x = 8 * dp;
      const auto cell = [&](float w, float gap = 4)
      {
        const ui::Rect r{x, 6 * dp, w * dp, barHeight - 12 * dp};
        x += (w + gap) * dp;
        return r;
      };
      if (press(cell(52), "Undo", !undo.empty(), false, "U or Ctrl+Z"))
        step(undo, redo, "Undone");
      if (press(cell(52, 14), "Redo", !redo.empty(), false, "Y or Ctrl+Y"))
        step(redo, undo, "Redone");
      constexpr const char* modes[] = {"Move", "Turn", "Size"};
      constexpr const char* keys[] = {"1. Pull the centre square to slide over surfaces.", "2", "3. The centre square scales every axis."};
      for (int i = 0; i < 3; ++i)
        if (press(cell(52, i == 2 ? 14.f : 4.f), modes[i], true, mode == static_cast<Mode>(i), keys[i]))
          mode = static_cast<Mode>(i);
      if (press(cell(52), "Snap", true, snapping, "X. Grid for moving, 15 degrees for turning."))
        snapping = !snapping;
      constexpr float steps[] = {.25f, .5f, 1, 2, 5, 10};
      char size[16];
      std::snprintf(size, sizeof(size), "%g m", grid);
      if (press(cell(60, 14), size, snapping, false, "Grid size. Click for the next one."))
      {
        const auto at = std::find(std::begin(steps), std::end(steps), grid);
        grid = at == std::end(steps) || at + 1 == std::end(steps) ? steps[0] : at[1];
      }
      if (press(cell(88), "Test drive", true, true, "F5"))
        play();
      if (press(cell(60), dirty ? "Save *" : "Save", true, false, "F6. F11 saves to another slot."))
        save();
      if (press(cell(48), "Exit", true, false, "F7 or Esc. Returns to town."))
        request(Next::Close);
    }

    void refilter()
    {
      shown.clear();
      const auto& list = library->models();
      for (uint32_t i = 0; i < list.size(); ++i)
      {
        if (category && list[i].category != categories[category])
          continue;
        if (*filter && !contains(list[i].label, filter) && !contains(list[i].name, filter))
          continue;
        shown.push_back(i);
      }
    }

    void models_tab()
    {
      bool changed = false;
      const int picked = choice(
        idCategory, next_row(), static_cast<int>(categories.size()), category, [&](int i) -> std::string_view { return categories[i]; }
      );
      if (picked >= 0)
      {
        category = picked;
        changed = true;
      }
      changed |= text_field(idSearch, filter, sizeof(filter), "Search models...");
      if (changed)
      {
        refilter();
        modelScroll = 0;
      }
      if (brush == Brush::Model)
        caption("Click in the world to place. R turns it.", gold);
      else
        caption(std::to_string(shown.size()) + " models. Pick one, then click.", muted);
      const ui::Rect models{pen.x, pen.y, pen.w, std::max(120 * dp, clipBox.y + clipBox.h - pen.y - 8 * dp)};
      pen.y += models.h;
      const int hit = list_box(
        models, static_cast<int>(shown.size()), modelScroll, [&](int i) -> std::string_view { return library->models()[shown[i]].label; },
        [&](int i) { return shown[i] == model; }
      );
      if (hit >= 0)
      {
        model = shown[hit];
        brush = Brush::Model;
      }
      if (hovered < 0)
        return;
      const auto& m = library->models()[shown[hovered]];
      const Vec3 d = m.high - m.low;
      char text[160];
      std::snprintf(text, sizeof(text), "%s\n%.1f x %.1f x %.1f m%s", m.name.c_str(), d.x, d.y, d.z, m.solid ? "" : "\nNo collision");
      hint = text;
    }

    void surface_field(uint32_t id, const MapObject& o)
    {
      const auto& images = library->textures();
      const auto name = [&](uint32_t i) -> std::string_view
      {
        const std::string_view key = images[i];
        return key.empty() ? "Plain" : key.substr(key.rfind('/') + 1);
      };
      const ui::Rect r = next_row();
      ui::text({r.x, r.y, 74 * dp, r.h}, "Surface", muted, 13 * dp);
      if (press({r.x + 74 * dp, r.y, r.w - 74 * dp, r.h}, name(o.texture), true, unfolded == idSurface))
        unfolded = unfolded == idSurface ? 0 : idSurface;
      if (unfolded != idSurface)
        return;
      if (text_field(idImages, imageFilter, sizeof(imageFilter), "Search..."))
        imageScroll = 0;
      std::vector<uint32_t> found;
      for (uint32_t i = 0; i < images.size(); ++i)
        if (!*imageFilter || contains(images[i], imageFilter))
          found.push_back(i);
      const ui::Rect options{pen.x, pen.y, pen.w, 176 * dp};
      pen.y += options.h + 4 * dp;
      const int hit = list_box(
        options, static_cast<int>(found.size()), imageScroll, [&](int i) { return name(found[i]); },
        [&](int i) { return found[i] == o.texture; }
      );
      if (hit >= 0)
        change(true, [&] { edit.find(id)->texture = found[hit]; });
    }

    void object_fields(uint32_t id)
    {
      MapObject o = *edit.find(id);
      const auto& m = library->models()[o.model];
      caption(m.label, gold);
      caption(o.original() ? "Shipped placement" : "Added by you", muted);
      MapPose pose = mapPose(o.world);
      const auto repose = [&]
      {
        edit.find(id)->world = mapRepose(o.world, pose);
      };
      live(number_row(idPosition, "Position", &pose.position.x, 3, .1f, -5000, 5000, "%.2f"), true, repose);
      float turns[] = {pose.yaw, pose.pitch, pose.roll};
      live(
        number_row(idTurn, "Turn", turns, 3, .5f, -360, 360, "%.1f", "Yaw, pitch and roll in degrees"), true,
        [&]
        {
          pose.yaw = turns[0];
          pose.pitch = turns[1];
          pose.roll = turns[2];
          repose();
        }
      );
      live(number_row(idSize, "Size", &pose.scale.x, 3, .02f, .01f, 1000, "%.2f"), true, repose);
      float tint[4];
      for (int i = 0; i < 4; ++i) // red, green, blue, opacity
        tint[i] = static_cast<float>(o.color >> (i == 3 ? 24 : 16 - 8 * i) & 0xff);
      const float swatch = pen.y + 5 * dp;
      live(
        number_row(idTint, "Tint", tint, 4, 1, 0, 255, "%.0f", "Red, green, blue and opacity, 0 to 255"), true,
        [&]
        {
          uint32_t color = 0;
          for (int i = 0; i < 4; ++i)
            color |= static_cast<uint32_t>(std::lround(tint[i])) << (i == 3 ? 24 : 16 - 8 * i);
          edit.find(id)->color = color;
        }
      );
      ui::fill({pen.x + 44 * dp, swatch, 14 * dp, 14 * dp}, o.color | 0xff000000, 3 * dp);
      if (m.shape != MapShape::None)
      {
        surface_field(id, o);
        live(number_row(idTile, "Tile", &o.tile, 1, .1f, .1f, 200, "%.1f m"), true, [&] { edit.find(id)->tile = o.tile; });
      }
      if (tick("Solid", o.solid, m.solid))
        change(true, [&] { edit.find(id)->solid = o.solid; });
      if (!o.original() || !press(next_row(), "Reset to shipped"))
        return;
      const MapEdit shipped = library->original(edit.space);
      const auto it =
        std::find_if(shipped.objects.begin(), shipped.objects.end(), [&](const MapObject& a) { return a.source == o.source; });
      if (it != shipped.objects.end())
        change(
          true,
          [&]
          {
            MapObject fresh = *it;
            fresh.id = id;
            *edit.find(id) = fresh;
          }
        );
    }

    bool heading_row(float& yaw)
    {
      float degrees = yaw * 180 / pi;
      if (!number_row(idHeading, "Heading", &degrees, 1, 1, -180, 180, "%.0f deg"))
        return false;
      yaw = degrees * pi / 180;
      return true;
    }

    void marker_fields(Pick p)
    {
      if (p.kind == Kind::Gate)
      {
        auto g = edit.course.gates[p.id];
        caption("Gate " + std::to_string(p.id + 1), gold);
        live(
          number_row(idPosition, "Position", &g.position.x, 3, .1f, 0, 0, "%.2f"), false,
          [&]
          {
            keep_in_world(g.position);
            edit.course.gates[p.id] = g;
          }
        );
        live(number_row(idRadius, "Radius", &g.radius, 1, .2f, 4, 60, "%.1f m"), false, [&] { edit.course.gates[p.id] = g; });
      }
      else if (p.kind == Kind::Pickup)
      {
        auto it = edit.course.pickups[p.id];
        caption(items[static_cast<size_t>(it.kind)].label, gold);
        live(
          number_row(idPosition, "Position", &it.position.x, 3, .1f, 0, 0, "%.2f"), false,
          [&]
          {
            keep_in_world(it.position);
            edit.course.pickups[p.id] = it;
          }
        );
        live(heading_row(it.yaw), false, [&] { edit.course.pickups[p.id] = it; });
        const ui::Rect r = next_row();
        ui::text({r.x, r.y, 74 * dp, r.h}, "Kind", muted, 13 * dp);
        const int kind = choice(
          idKind, {r.x + 74 * dp, r.y, r.w - 74 * dp, r.h}, static_cast<int>(std::size(items)), static_cast<int>(it.kind),
          [&](int i) -> std::string_view { return items[i].label; }
        );
        if (kind >= 0)
          change(false, [&] { edit.course.pickups[p.id].kind = static_cast<MapPickupKind>(kind); });
      }
      else
      {
        caption("Pilot spawn", gold);
        Vec3 at = edit.spawn;
        live(
          number_row(idPosition, "Position", &at.x, 3, .1f, 0, 0, "%.2f"), false,
          [&]
          {
            keep_in_world(at);
            edit.spawn = at;
          }
        );
        float yaw = edit.spawnYaw;
        live(heading_row(yaw), false, [&] { edit.spawnYaw = yaw; });
      }
    }

    void selection_tab()
    {
      if (selected.empty())
        paragraph("Click something in the world. Ctrl+click adds to the selection.");
      else if (selected.size() > 1)
        caption(std::to_string(selected.size()) + " items selected", gold);
      else if (selected[0].kind == Kind::Object)
        object_fields(selected[0].id);
      else
        marker_fields(selected[0]);
      if (!selected.empty())
      {
        pen.y += 4 * dp;
        const ui::Rect r = next_row();
        if (press(column(r, 0, 4), "Copy", true, false, "K or Ctrl+D"))
          duplicate();
        if (press(column(r, 1, 4), "Delete", true, false, "Delete"))
          erase();
        if (press(column(r, 2, 4), "Drop", true, false, "V. Rest on the surface underneath."))
          drop();
        if (press(column(r, 3, 4), "View", true, false, "F"))
          focus();
      }
      section("Tools");
      tick("Follow surfaces when dragging", surface);
      tick("Use the model's own axes", local);
      tick("Lock landscape", terrainLocked, true, "Untick to move or delete pieces of the shipped terrain.");
    }

    void tool_button(ui::Rect r, const char* label, Brush kind, MapPickupKind pickup = MapPickupKind::Crystal)
    {
      const bool on = brush == kind && (kind != Brush::Pickup || item == pickup);
      if (!press(r, label, true, on))
        return;
      brush = on ? Brush::None : kind;
      item = pickup;
    }

    void gate_rows()
    {
      auto& course = edit.course;
      section("Gates in order");
      int remove = -1, swap = -1;
      const int count = static_cast<int>(course.gates.size());
      for (int i = 0; i < count; ++i)
      {
        char label[32];
        std::snprintf(label, sizeof(label), "Gate %d   %.0f m", i + 1, course.gates[i].radius);
        const Pick p{Kind::Gate, static_cast<uint32_t>(i)};
        const ui::Rect r = next_row();
        const float w = 26 * dp, x = r.x + r.w - 3 * w - 8 * dp;
        if (press({r.x, r.y, x - r.x - 4 * dp, r.h}, label, true, chosen(p)))
          selected = {p};
        if (arrow({x, r.y, w, r.h}, true, i > 0))
          swap = i - 1;
        if (arrow({x + w + 4 * dp, r.y, w, r.h}, false, i + 1 < count))
          swap = i;
        if (press({x + 2 * w + 8 * dp, r.y, w, r.h}, "x", true, false, "Remove this gate"))
          remove = i;
      }
      if (swap >= 0)
        change(
          false,
          [&]
          {
            std::swap(course.gates[swap], course.gates[swap + 1]);
            selected.clear();
          }
        );
      if (remove >= 0)
      {
        selected = {{Kind::Gate, static_cast<uint32_t>(remove)}};
        erase();
      }
    }

    void course_tab()
    {
      caption("Choose a tool, then click in the world.", muted);
      ui::Rect r = next_row();
      tool_button(column(r, 0, 2), "Gate", Brush::Gate);
      tool_button(column(r, 1, 2), "Pilot spawn", Brush::Spawn);
      r = next_row();
      tool_button(column(r, 0, 2), "Crystal", Brush::Pickup, MapPickupKind::Crystal);
      tool_button(column(r, 1, 2), "Air crystal", Brush::Pickup, MapPickupKind::AirCrystal);
      r = next_row();
      tool_button(column(r, 0, 2), "Boost", Brush::Pickup, MapPickupKind::Boost);
      tool_button(column(r, 1, 2), "Air boost", Brush::Pickup, MapPickupKind::AirBoost);
      tool_button(column(next_row(), 0, 2), "Wide boost", Brush::Pickup, MapPickupKind::WideBoost);
      number_row(idGateSize, "New gate size", &gateRadius, 1, .2f, 4, 60, "%.0f m", nullptr, 110);
      auto& course = edit.course;
      r = next_row();
      ui::text({r.x, r.y, 110 * dp, r.h}, "Laps", course.circuit ? muted : dimInk, 13 * dp);
      const ui::Rect laps = column({r.x + 110 * dp, r.y, r.w - 110 * dp, r.h}, 1, 3);
      if (press(column({r.x + 110 * dp, r.y, r.w - 110 * dp, r.h}, 0, 3), "-", course.circuit && course.laps > 1))
        change(false, [&] { --course.laps; });
      ui::text(laps, std::to_string(course.laps), course.circuit ? cream : dimInk, 13 * dp, ui::center);
      if (press(column({r.x + 110 * dp, r.y, r.w - 110 * dp, r.h}, 2, 3), "+", course.circuit && course.laps < 20))
        change(false, [&] { ++course.laps; });
      bool circuit = course.circuit, plane = course.plane;
      if (tick("Finish back at gate 1", circuit, true, "Off: a single run that ends at the last gate."))
        change(
          false,
          [&]
          {
            course.circuit = circuit;
            if (!circuit)
              course.laps = 1; // a sprint is one run by definition
          }
        );
      if (tick("Start in the plane", plane))
        change(false, [&] { course.plane = plane; });
      if (course.gates.size() < 2)
        caption("Fewer than two gates: a free drive.", muted);
      if (course.gates.empty() && course.pickups.empty())
      {
        if (press(next_row(), "Add example course", true, true, "O"))
          example();
        return;
      }
      gate_rows();
      std::array<int, std::size(items)> count{};
      for (const auto& p : course.pickups)
        ++count[static_cast<size_t>(p.kind)];
      section("Pickups");
      for (size_t i = 0; i < count.size(); ++i)
        if (count[i])
          caption(std::to_string(count[i]) + " x " + items[i].label);
      if (press(column(next_row(), 0, 2), "Clear course"))
        change(
          false,
          [&]
          {
            course = MapCourse{};
            selected.clear();
          }
        );
    }

    void saved_rows()
    {
      section("Saved maps");
      bool any = false;
      for (int i = 0; i < static_cast<int>(slots.size()); ++i)
      {
        const auto& s = slots[i];
        if (!s.used)
          continue;
        any = true;
        const ui::Rect r = next_row();
        const float w = 52 * dp, x = 26 * dp;
        if (press({r.x, r.y, w, r.h}, "Open", s.error.empty()))
          request(Next::Load, i + 1);
        if (press({r.x + w + 4 * dp, r.y, x, r.h}, "x", true, false, "Delete this saved map"))
        {
          target = i + 1;
          ask = Ask::Delete;
        }
        const ui::Rect name{r.x + w + x + 12 * dp, r.y, r.w - w - x - 12 * dp, r.h};
        const std::string number = std::to_string(i + 1) + "  ";
        if (s.error.empty())
          ui::text(name, number + s.title, i + 1 == slot ? gold : aqua, 13 * dp);
        else
        {
          ui::text(name, number + "Unreadable", coral, 13 * dp);
          if (usable(name))
            hint = s.error;
        }
      }
      if (!any)
        caption("None yet.", muted);
    }

    void map_tab()
    {
      if (typing != idTitle)
        std::snprintf(title, sizeof(title), "%s", edit.title.c_str());
      if (text_field(idTitle, title, sizeof(title), "Map name"))
        live(true, false, [&] { edit.title = title; });
      const char* base = edit.space == spaces[1] ? spaceNames[1] : spaceNames[0];
      caption(std::string(edit.blank ? "Empty level" : base) + (dirty ? "   /   unsaved" : ""), muted);
      caption(std::to_string(edit.objects.size()) + " objects   /   " + std::to_string(edit.course.gates.size()) + " gates");
      ui::Rect r = next_row();
      if (press(column(r, 0, 2), "Save", true, true, "F6"))
        save();
      if (press(column(r, 1, 2), "Save as...", true, false, "F11"))
        save_as();
      section("New");
      constexpr const char* sizes[] = {"200 m ground", "400 m ground", "800 m ground"};
      r = next_row();
      const ui::Rect blank = column(r, 1, 2);
      const int size = choice(idGround, column(r, 0, 2), 3, groundSize, [&](int i) -> std::string_view { return sizes[i]; });
      if (size >= 0)
        groundSize = size;
      if (press(blank, "Empty map", true, false, "F8 or Ctrl+N"))
        request(Next::Blank);
      r = next_row();
      for (int i = 0; i < 2; ++i)
        if (press(column(r, i, 2), i ? "Copy of Cave" : "Copy of Saharr"))
          request(Next::Original, i);
      saved_rows();
    }

    void panel(float width, float height)
    {
      const ui::Rect r{width - panelWidth, barHeight, panelWidth, height - barHeight};
      ui::fill(r, panelInk);
      ui::line({r.x, r.y}, {r.x, height}, edgeInk);
      constexpr const char* names[] = {"Map", "Models", "Item", "Course"};
      if (std::exchange(showSelection, false))
        tab = 2;
      const ui::Rect tabs{r.x + 10 * dp, r.y + 8 * dp, r.w - 20 * dp, 26 * dp};
      for (int i = 0; i < 4; ++i)
      {
        if (!press(column(tabs, i, 4), names[i], true, tab == i))
          continue;
        tab = i;
        unfolded = 0;
      }
      const float head = 40 * dp;
      begin_body({r.x, r.y + head, r.w, r.h - head}, scrolls[tab]);
      if (tab == 0)
        map_tab();
      else if (tab == 1)
        models_tab();
      else if (tab == 2)
        selection_tab();
      else
        course_tab();
      end_body(scrolls[tab], width, height);
    }

    // Sits clear of the panel and never takes the mouse.
    void status(float width, float height) const
    {
      const float size = 13 * dp, room = width - panelWidth - 44 * dp;
      std::vector<std::string> lines;
      size_t noted = 0;
      if (!note.empty() && Clock::now() < noteUntil)
      {
        lines = wrap(note, room, size);
        noted = lines.size();
      }
      for (auto& part : wrap(
             brush == Brush::None ? "Right-drag look   WASD fly   Q/E down/up   Shift fast   Wheel zoom"
                                  : "Click to place   R turn   Right-click or Esc to stop",
             room, size
           ))
        lines.push_back(std::move(part));
      float widest = 0;
      for (const auto& part : lines)
        widest = std::max(widest, ui::measure(part, size));
      const float h = 20 * dp;
      const ui::Rect r{
        10 * dp, height - 8 * dp - h * static_cast<float>(lines.size()) - 12 * dp, widest + 24 * dp,
        h * static_cast<float>(lines.size()) + 12 * dp
      };
      ui::fill(r, 0xcc0b2233, 6 * dp);
      for (size_t i = 0; i < lines.size(); ++i)
        ui::text(
          {r.x + 12 * dp, r.y + 6 * dp + h * static_cast<float>(i), r.w - 24 * dp, h}, lines[i],
          i >= noted ? muted
          : noteBad  ? coral
                     : gold,
          size
        );
    }

    void tooltip(float width, float height) const
    {
      if (hint.empty())
        return;
      const auto& in = ui::input();
      const float size = 12 * dp, h = 18 * dp;
      std::vector<std::string_view> lines;
      float widest = 0;
      for (std::string_view rest = hint; !rest.empty();)
      {
        const size_t cut = std::min(rest.find('\n'), rest.size());
        lines.push_back(rest.substr(0, cut));
        widest = std::max(widest, ui::measure(lines.back(), size));
        rest.remove_prefix(std::min(cut + 1, rest.size()));
      }
      ui::Rect r{in.x + 14 * dp, in.y + 20 * dp, widest + 16 * dp, h * static_cast<float>(lines.size()) + 8 * dp};
      r.x = std::max(0.f, std::min(r.x, width - r.w));
      if (r.y + r.h > height)
        r.y = in.y - r.h - 8 * dp;
      ui::fill(r, 0xfa061a28, 4 * dp);
      ui::outline(r, gold, 1, 4 * dp);
      for (size_t i = 0; i < lines.size(); ++i)
        ui::text({r.x + 8 * dp, r.y + 4 * dp + h * static_cast<float>(i), widest + 4 * dp, h}, lines[i], cream, size);
    }

    void remove_target()
    {
      attempt(
        [&]
        {
          library->remove(target);
          if (slot == target)
          {
            slot = 0;
            dirty = true;
          } // the open copy is now the only one
          slots = library->slots();
        }
      );
    }

    void dialogs(float width, float height)
    {
      if (ask == Ask::None)
        return;
      const auto& in = ui::input();
      // A question raised by this frame's press must not also be answered by it.
      const bool ready = std::exchange(modal, false);
      modal = !ready;
      const bool enter = ready && in.key[VK_RETURN];
      const auto cancel = [&]
      {
        ask = Ask::None;
        next = Next::None;
      };
      const float w = std::min(400 * dp, width - 40), inner = w - 32 * dp, line = 24 * dp;
      const float rows = std::min(250 * dp, height - 190 * dp);
      std::vector<std::string> words;
      if (ask == Ask::Overwrite)
        words = wrap("Slot " + std::to_string(target) + " holds \"" + slots.at(target - 1).title + "\". Replace it?", inner, 13 * dp);
      else if (ask == Ask::Delete)
        words = wrap(
          "Delete \"" + slots.at(target - 1).title + "\" from slot " + std::to_string(target) + "? This cannot be undone.", inner, 13 * dp
        );
      const float h = 28 * dp + (ask == Ask::Unsaved  ? line + 32 * dp
                                 : ask == Ask::SaveAs ? 2 * line + rows + 36 * dp
                                                      : line * static_cast<float>(words.size()) + 32 * dp);
      const ui::Rect r{(width - w) / 2, (height - h) / 2, w, h};
      ui::fill({0, 0, width, height}, 0x7303101c);
      ui::fill(r, 0xfa061a28, 8 * dp);
      ui::outline(r, gold, 1.5f * dp, 8 * dp);
      pen = {r.x + 16 * dp, r.y + 14 * dp, inner};
      for (const auto& part : words)
        caption(part);
      const auto buttons = [&]
      {
        pen.y += 4 * dp;
        return next_row();
      };
      switch (ask)
      {
        case Ask::None:
          break;
        case Ask::Unsaved:
        {
          caption("Save changes to " + edit.title + "?", gold);
          const ui::Rect b = buttons();
          if (press(column(b, 0, 3), "Save", true, true) || enter)
            save();
          else if (press(column(b, 1, 3), "Discard"))
          {
            dirty = false;
            resume();
          }
          else if (press(column(b, 2, 3), "Cancel"))
            cancel();
          break;
        }
        case Ask::SaveAs:
        {
          caption("Save as", gold);
          caption("Press 1-9 or click a slot. Enter uses the marked one.", muted);
          const int count = static_cast<int>(slots.size());
          const ui::Rect options{pen.x, pen.y, pen.w, rows};
          pen.y += rows + 4 * dp;
          const int hit = list_box(
            options, count, slotScroll,
            [&](int i)
            {
              const auto& s = slots[i];
              return std::to_string(i + 1) + "   " + (!s.used ? "Empty" : s.error.empty() ? s.title : "Unreadable file");
            },
            [&](int i) { return i + 1 == target; }
          );
          int to = hit >= 0 ? hit + 1 : enter ? target : 0;
          for (int i = 1; ready && i < 10 && i <= count; ++i)
            if (in.key['0' + i])
              to = i;
          if (press(column(buttons(), 0, 3), "Cancel"))
            cancel();
          else if (to)
            choose(to);
          break;
        }
        case Ask::Overwrite:
        {
          const ui::Rect b = buttons();
          if (press(column(b, 0, 2), "Replace"))
          {
            if (store(target))
              resume();
            else
              cancel();
          }
          else if (press(column(b, 1, 2), "Choose another", true, true))
            save_as();
          break;
        }
        case Ask::Delete:
        {
          const ui::Rect b = buttons();
          if (press(column(b, 0, 2), "Delete"))
          {
            remove_target();
            cancel();
          }
          else if (press(column(b, 1, 2), "Keep", true, true))
            cancel();
          break;
        }
      }
      modal = false;
    }

    void test_strip(float width, float height)
    {
      const float size = 14 * dp, name = ui::measure(edit.title, size, true), button = 160 * dp;
      const ui::Rect r{(width - name - button - 40 * dp) / 2, height * .16f, name + button + 40 * dp, 38 * dp};
      ui::fill(r, 0xdb0b2233, 6 * dp);
      ui::outline(r, edgeInk, 1, 6 * dp);
      ui::text({r.x + 14 * dp, r.y, name + 8 * dp, r.h}, edit.title, gold, size, ui::left, true);
      if (press({r.x + name + 28 * dp, r.y + 6 * dp, button, r.h - 12 * dp}, "Back to editor   F7", true, true))
        stop();
    }

    void stop()
    {
      running = false;
      queued = MapStage::Kind::Preview;
      if (pilotSeen)
        look_at_pilot(pilot, pilotYaw); // carry on editing where the drive ended
    }
  };

  MapStudio::MapStudio(const Path& data) : m_state(std::make_unique<State>(data))
  {
  }

  MapStudio::~MapStudio() = default;

  bool MapStudio::active() const
  {
    return m_state->library != nullptr;
  }

  bool MapStudio::testing() const
  {
    return m_state->running;
  }

  const MapEdit* MapStudio::document() const
  {
    return m_state->library ? &m_state->edit : nullptr;
  }

  void MapStudio::open(const Frame& f)
  {
    auto& s = *m_state;
    if (s.library)
      return;
    if (std::find(std::begin(spaces), std::end(spaces), f.space) == std::end(spaces))
      throw std::runtime_error("The map kit opens from Saharr or Cave.");
    auto library = std::make_unique<MapLibrary>(s.data);
    auto edit = library->original(f.space);
    auto slots = library->slots();
    s.library = std::move(library);
    s.slots = std::move(slots);
    s.home = f.space;
    s.set_document(std::move(edit), 0);
    // The unedited shipped map is already on screen, unless a restore is still due.
    const bool pending = s.queued == MapStage::Kind::Restore;
    s.queued.reset();
    s.stale = s.staged = pending;
    s.categories = {"All models"};
    for (const auto& m : s.library->models())
      if (std::find(s.categories.begin(), s.categories.end(), m.category) == s.categories.end())
        s.categories.push_back(m.category);
    std::sort(s.categories.begin() + 1, s.categories.end());
    s.category = 0;
    s.filter[0] = s.imageFilter[0] = 0;
    s.model = s.library->model(MapShape::Box);
    s.refilter();
    s.look_at_pilot(f.player, f.heading);
    s.view = s.cam;
    s.ask = State::Ask::None;
    s.next = State::Next::None;
    s.closing = s.looking = s.armed = false;
    s.typing = s.grabbed = s.unfolded = 0;
    s.say("Map kit. The town stays untouched; edits live in your own saves.");
  }

  void MapStudio::close()
  {
    auto& s = *m_state;
    if (!s.library)
      return;
    State fresh(s.data);
    if (s.staged)
    {
      fresh.queued = MapStage::Kind::Restore;
      fresh.home = std::move(s.home);
    }
    s = std::move(fresh);
  }

  void MapStudio::stopTest()
  {
    if (m_state->running)
      m_state->stop();
  }

  bool MapStudio::escape()
  {
    auto& s = *m_state;
    if (!s.library)
      return false;
    if (s.running)
    {
      s.stop();
      return true;
    }
    if (s.ask != State::Ask::None)
    {
      s.ask = State::Ask::None;
      s.next = State::Next::None;
      return true;
    }
    if (s.typing)
    { // leave the field; what was typed into the map name stays
      s.typing = 0;
      return true;
    }
    if (s.drag && s.before)
    { // abandon the pull, keeping no undo step
      s.edit = std::move(*s.before);
      s.before.reset();
      s.drag.reset();
      s.stale = true;
      return true;
    }
    if (s.brush != State::Brush::None)
    {
      s.brush = State::Brush::None;
      return true;
    }
    if (!s.selected.empty())
    {
      s.selected.clear();
      return true;
    }
    s.request(State::Next::Close);
    if (!s.closing)
      return true;
    close();
    return false;
  }

  void MapStudio::update(Frame& f)
  {
    auto& s = *m_state;
    if (!s.library || s.running)
      return;
    if (std::exchange(s.measuring, false))
      s.cost = std::chrono::duration<float>(Clock::now() - s.began).count();
    s.view = s.cam;
    f.mode = "editor";
    f.vehicle = "avatar";
    f.editing = true;
    f.space = s.edit.space;
    f.camera = s.cam.position;
    f.focus = s.cam.position + s.cam.forward();
    f.heading = s.cam.yaw;
    f.speed = 0;
    f.target = -1;
    f.gates.clear();
    f.message.clear();
    f.result.clear();
    f.notice.clear();
    f.actors.clear();
    const auto show = [&](const char* model, Vec3 at, float yaw)
    {
      Actor a;
      a.model = model;
      a.position = at;
      a.yaw = yaw;
      f.actors.push_back(std::move(a));
    };
    show("avatar", s.edit.spawn, s.edit.spawnYaw);
    for (const auto& p : s.edit.course.pickups)
      show(items[static_cast<size_t>(p.kind)].model, p.position, p.yaw);
  }

  bool MapStudio::draw(const Frame& f)
  {
    auto& s = *m_state;
    if (!s.library)
      return false;
    const auto& in = ui::input();
    if (in.width <= 0 || in.height <= 0)
      return true;
    s.arrange(in.width, in.height);
    if (s.running)
    {
      s.pilot = f.player;
      s.pilotYaw = f.heading;
      s.pilotSeen = true;
      s.modal = false;
      s.typing = s.grabbed = 0;
      s.test_strip(in.width, in.height);
      return true;
    }
    s.view.width = s.cam.width = in.width;
    s.view.height = s.cam.height = in.height;
    if (in.pressed && s.typing)
    { // a press ends typing; a field under it takes the keys back below
      s.typing = 0;
      if (s.before && !s.drag)
        s.commit();
    }
    s.shortcuts();
    s.flight();
    s.viewport();
    s.toolbar(in.width);
    s.panel(in.width, in.height);
    s.status(in.width, in.height);
    s.dialogs(in.width, in.height);
    s.tooltip(in.width, in.height);
    if (!in.down)
      s.grabbed = 0; // also frees a pull whose field has gone
    if (s.before && !s.drag && !s.grabbed && !s.typing)
      s.commit();
    if (s.closing)
      close();
    return active();
  }

  std::optional<MapStage> MapStudio::takeStage()
  {
    auto& s = *m_state;
    if (s.queued == MapStage::Kind::Restore)
    {
      s.queued.reset();
      MapStage stage;
      stage.kind = MapStage::Kind::Restore;
      stage.space = s.home;
      stage.scene = loadScene(s.data / (s.home + ".scene"));
      return stage;
    }
    if (!s.library)
      return std::nullopt;
    if (!s.queued)
    {
      if (!s.stale)
        return std::nullopt;
      // While something is held, only small maps rebuild; big ones wait for
      // release and show the outline meanwhile.
      if (s.before && (!s.cost || *s.cost > .05f || Clock::now() - s.began < std::chrono::milliseconds(80)))
        return std::nullopt;
    }
    const auto kind = s.queued.value_or(MapStage::Kind::Preview);
    s.queued.reset();
    s.stale = false;
    s.began = Clock::now();
    MapStage stage;
    try
    {
      stage.scene = s.library->compose(s.edit);
    }
    catch (const std::exception& e)
    {
      s.say(e.what(), true);
      return std::nullopt;
    }
    stage.kind = kind;
    stage.space = s.edit.space;
    stage.title = s.edit.title;
    stage.spawn = s.edit.spawn;
    stage.yaw = s.edit.spawnYaw;
    stage.course = s.edit.course;
    s.staged = s.measuring = true;
    s.running = kind == MapStage::Kind::Play;
    return stage;
  }

  void MapStudio::failed(const std::string& message)
  {
    auto& s = *m_state;
    s.say(message, true);
    // Park the pilot again after a refused start. A refused preview is not
    // retried until the next edit, or it would fail every frame.
    if (std::exchange(s.running, false))
      s.queued = MapStage::Kind::Preview;
  }

  void MapStudio::apply(Game& game)
  {
    auto stage = takeStage();
    if (!stage)
      return;
    std::string error;
    try
    {
      game.replaceScene(std::move(stage->scene), stage->space, stage->kind == MapStage::Kind::Restore);
      error = track::apply(game, *stage);
    }
    catch (const std::exception& e)
    {
      if (stage->kind == MapStage::Kind::Restore)
        throw;
      error = e.what();
    }
    if (error.empty())
      return;
    if (stage->kind == MapStage::Kind::Restore)
      throw std::runtime_error(error);
    failed(error);
  }
}
