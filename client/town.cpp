#include "town.hpp"
#include "effects.hpp"
#include "game.hpp"
#include "map_view.hpp"
#include "plates.hpp"
#include "rivals.hpp"
#include <algorithm>
#include <cmath>
#include <format>
#include <utility>

namespace sky
{
  enum class TownSpot : unsigned char
  {
    ground,
    pilot,
    endo,
    arix,
    lists,
    person
  };

  namespace
  {
    using Spot = TownSpot;
    using ui::Plate;
    using ui::Point;

    // PlayerAvatar.enterWorld sets maxDistance; User.setVehicle clears the NPC caps.
    constexpr float reach = 10.f;
    // Townsfolk::talk() turns down anyone past six and a half metres on the level.
    constexpr float earshot = 6.f;
    // Close enough to talk to someone without pointing at them.
    constexpr float beside_me = 3.f;
    constexpr float sheetWidth = 347, sheetHeight = 483;
    // Values of Town::choice.
    enum Choice
    {
      resume,
      inventory,
      endoShop,
      arixShop,
      community,
      races,
      controls,
      roster,
      exitGame
    };

    Spot identify(const Actor& actor)
    {
      if (actor.scale <= 0)
        return Spot::ground;
      if (actor.id)
        return actor.model == "avatar" || actor.model.starts_with("vendor") ? Spot::person : Spot::ground; // else riding by
      if (actor.pilot)
        return Spot::pilot;
      if (actor.model == "vendor")
        return Spot::endo;
      if (actor.model == "vendor_human")
        return Spot::arix;
      if (actor.model == "console")
        return Spot::lists;
      return Spot::ground;
    }

    const char* name(Spot spot)
    {
      switch (spot)
      {
        case Spot::pilot:
          return "Pilot";
        case Spot::endo:
          return "Endo";
        case Spot::arix:
          return "Arix";
        case Spot::lists:
          return "Lists Console";
        default:
          return "Town";
      }
    }

    bool sells(Spot spot)
    {
      return spot == Spot::endo || spot == Spot::arix;
    }

    int shop(Spot spot)
    {
      return spot == Spot::endo ? endoShop : arixShop;
    }

    std::string_view name(const Actor& person)
    {
      return person.name.empty() ? std::string_view("Townsperson") : person.name;
    }

    bool in_town(const Frame& f)
    {
      return f.mode == "world" && !f.custom;
    }

    bool on_foot(const Frame& f)
    {
      return f.vehicle == "avatar";
    }

    float distance2(Vec3 a, Vec3 b)
    {
      const float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
      return x * x + y * y + z * z;
    }

    // Two Endos share one shop. Never retain pointers into the previous snapshot.
    const Actor* nearest(const Frame& f, Spot kind)
    {
      const Actor* best = nullptr;
      for (const auto& a : f.actors)
      {
        if (identify(a) != kind)
          continue;
        if (!best || distance2(a.position, f.player) < distance2(best->position, f.player))
          best = &a;
      }
      return best;
    }

    const Actor* find_person(const Frame& f, uint32_t id)
    {
      const auto found = std::ranges::find(f.actors, id, &Actor::id);
      return found == f.actors.end() ? nullptr : &*found;
    }

    bool selectable(const Frame& f, const Actor& actor, Spot kind)
    {
      if (kind == Spot::ground)
        return false;
      if (kind == Spot::pilot)
        return !f.insidePilot();
      const float range = kind == Spot::person ? earshot : reach;
      return on_foot(f) && distance2(actor.position, f.player) <= range * range && !(kind != Spot::lists && blocks_pilot(f, actor));
    }

    Vec3 half_extents(const Frame& f, const Actor& actor, Spot kind)
    {
      switch (kind)
      {
        case Spot::person:
          return actor.model == "vendor"         ? half_extents(f, actor, Spot::endo)
                 : actor.model == "vendor_human" ? half_extents(f, actor, Spot::arix)
                                                 : Vec3{.40f, 1.f, .34f};
        case Spot::endo:
          return {.78f, 1.128f, .62f};
        case Spot::arix:
          return {.48f, 1.269f, .38f};
        case Spot::lists:
          return {1.14f, 1.532f, .60f};
        default:
          return on_foot(f) ? Vec3{.46f, 1.f, .38f} : Vec3{1.2f, 1.f, 1.7f};
      }
    }

    // The outlying shopkeepers are rolled in the recovered placements, so the
    // whole volume turns about the feet, not just the label.
    bool hit_body(const view::Ray& ray, const Actor& actor, Vec3 half, float& first, Vec3& top)
    {
      using namespace view;
      const Camera pose{.yaw = actor.yaw, .pitch = actor.pitch};
      const Vec3 forward = pose.forward(), right = pose.right(), up = cross(forward, right);
      const float c = std::cos(actor.roll), s = std::sin(actor.roll);
      const Vec3 across = right * c - up * s, rise = right * s + up * c;
      const Vec3 origin = ray.origin - actor.position;
      float enter = 0, leave = first;
      const auto slab = [&](Vec3 axis, float low, float high)
      {
        const float start = dot(origin, axis), slope = dot(ray.dir, axis);
        if (std::abs(slope) <= 1e-20f)
          return start >= low && start <= high;
        const float a = (low - start) / slope, b = (high - start) / slope;
        enter = std::max(enter, std::min(a, b));
        leave = std::min(leave, std::max(a, b));
        return enter <= leave;
      };
      half = half * actor.scale;
      if (!slab(across, -half.x, half.x) || !slab(rise, 0, 2 * half.y) || !slab(forward, -half.z, half.z) ||
          enter < Camera::nearPlane || enter >= first)
        return false;
      first = enter;
      top = actor.position + rise * (2 * half.y);
      return true;
    }

    // People carry their name here, and the badge covers it.
    Vec3 crown(const Actor& person)
    {
      const float height = person.model == "avatar" ? 2.05f : 2.55f;
      return {person.position.x, person.position.y + height * person.scale, person.position.z};
    }

    struct Target
    {
      Spot spot = Spot::ground;
      const Actor* actor = nullptr;
      Point label;
    };

    Target pick(Game& game, const Frame& f, float x, float y)
    {
      const auto& in = ui::input();
      if (x < 0 || y < 0 || x >= in.width || y >= in.height)
        return {};
      const View view(f, in.width, in.height);
      const sky::view::Ray ray{view.eye, view.ray(x, y)};
      float first = 4800.f;
      Target hit;
      for (const auto& a : f.actors)
      {
        const Spot kind = identify(a);
        if (!selectable(f, a, kind))
          continue;
        Vec3 top;
        if (!hit_body(ray, a, half_extents(f, a, kind), first, top))
          continue;
        hit.spot = kind;
        hit.actor = &a;
        float depth;
        if (!view.project(kind == Spot::person ? crown(a) : top, hit.label.x, hit.label.y, depth))
          hit.label = {x, y};
      }
      if (hit.spot != Spot::ground && hit.spot != Spot::pilot)
      {
        using namespace sky::view;
        float wall;
        if (game.collision().ray(ray.origin, ray.origin + ray.dir * first, wall))
          return {};
      }
      return hit;
    }

    // Someone within arm's reach. A shopkeeper or the console closer by keeps the pilot's attention.
    Target neighbour(Game& game, const Frame& f)
    {
      if (!on_foot(f))
        return {};
      const Actor* best = nullptr;
      float first = beside_me * beside_me;
      Spot spot = Spot::ground;
      for (const auto& a : f.actors)
      {
        const Spot kind = identify(a);
        const float d = distance2(a.position, f.player);
        if (kind == Spot::pilot || d > first || !selectable(f, a, kind))
          continue;
        first = d;
        spot = kind;
        best = &a;
      }
      if (spot != Spot::person)
        return {};
      const auto& in = ui::input();
      const View view(f, in.width, in.height);
      Target hit{spot, best};
      float depth;
      if (!view.project(crown(*best), hit.label.x, hit.label.y, depth))
        return {};
      if (hit.label.x < 0 || hit.label.y < 0 || hit.label.x >= in.width || hit.label.y >= in.height)
        return {};
      constexpr float chest = 1.2f;
      const Vec3 from{f.player.x, f.player.y + chest, f.player.z};
      const Vec3 to{best->position.x, best->position.y + chest, best->position.z};
      float wall;
      return game.collision().ray(from, to, wall) ? Target{} : hit;
    }

    float hud_scale()
    {
      const auto& in = ui::input();
      return std::max(.8f, std::min(in.width / 1280, in.height / 720));
    }

    void badge(const Target& hit, bool menu)
    {
      if (hit.spot == Spot::ground || hit.spot == Spot::pilot)
        return;
      const bool person = hit.spot == Spot::person;
      // Their speech bubble takes this place.
      if (person && !hit.actor->says.empty())
        return;
      const auto& in = ui::input();
      const float scale = hud_scale(), size = 16 * scale, margin = 12 * scale;
      const std::string_view who = person ? name(*hit.actor) : name(hit.spot);
      const auto actions = std::format(
        "LMB  {}{}",
        person                    ? "Talk"
        : hit.spot == Spot::lists ? "Races"
                                  : "Buy & sell",
        menu ? "      RMB  Actions" : ""
      );
      const float lead = ui::measure(who, size, true) + 18 * scale;
      const float w = lead + ui::measure(actions, size) + margin * 2, h = 34 * scale;
      const float x = std::clamp(hit.label.x - w * .5f, 6.f, std::max(6.f, in.width - w - 6));
      const float y = std::clamp(hit.label.y - h - (person ? 0 : 14 * scale), 6.f, std::max(6.f, in.height - h - 6));
      ui::tag({x, y, w, h}, scale);
      ui::text({x + margin, y, lead, h}, who, ui::gold, size, ui::left, true);
      ui::text({x + margin + lead, y, w - lead - margin, h}, actions, ui::cream, size);
    }

    // The two shops in the south have overlapping 10 m ranges. G only opens the
    // nearest, so players of the other one are sent to its named tab.
    std::string_view arrival(const Frame& f, Spot kind)
    {
      if (!on_foot(f))
        return "E  Dismount";
      if (kind == Spot::lists)
        return "L  Races";
      return Town::nearestVendor(f) + endoShop == shop(kind) ? "G  Shop" : "RMB  Shops";
    }

    // Leads the way with the gold arrow of the original lists.
    void direction(const Frame& f, Spot kind, const Actor& goal)
    {
      const auto& in = ui::input();
      const float distance = std::sqrt(distance2(goal.position, f.player));
      auto label = std::format("{}    {:.1f} m", name(kind), distance);
      if (distance <= reach)
        label.append("      ").append(arrival(f, kind));
      const float scale = hud_scale(), size = 16 * scale, h = 36 * scale, arrow = 44 * scale;
      const float w = ui::measure(label, size, true) + arrow + 14 * scale;
      const float x = (in.width - w) * .5f, y = 80 * std::min(in.width / 1280, in.height / 720);
      ui::tag({x, y, w, h}, scale);
      ui::text({x + arrow, y, w - arrow, h}, label, ui::gold, size, ui::left, true);
      const Point middle{x + arrow * .5f, y + h * .5f};
      if (distance < .5f)
      {
        ui::circle(middle, 5 * scale, ui::gold);
        return;
      }
      const float angle = std::atan2(goal.position.x - f.player.x, goal.position.z - f.player.z) - f.heading;
      const float aw = 30 * scale, ah = 26 * scale;
      ui::sprite("lists_up", {middle.x - aw * .5f, middle.y - ah * .5f, aw, ah}, 1, ui::white, angle);
    }

    // Beside the pointer, on whichever side has room.
    Plate beside(float x, float y)
    {
      const auto& in = ui::input();
      const float hud = std::max(1.f, std::min(in.width / 1280, in.height / 720));
      const float scale = std::min({hud, (in.width - 16) / sheetWidth, (in.height - 16) / sheetHeight});
      const float w = sheetWidth * scale, h = sheetHeight * scale;
      const float side = x + w + 24 <= in.width ? x + 16 : x - w - 16;
      return {{std::clamp(side, 8.f, std::max(8.f, in.width - w - 8)), std::clamp(y - 40, 8.f, std::max(8.f, in.height - h - 8))}, scale};
    }

    bool wide(const Plate& sheet, float y, std::string_view label, bool enabled = true)
    {
      return ui::plaque("thick_long", sheet.at(34, y, 279, 42), label, 18 * sheet.scale, enabled);
    }

    // A captioned picture button, centred on x.
    bool picture(const Plate& sheet, float x, float y, std::string_view art, std::string_view caption, bool enabled = true)
    {
      const bool pressed = ui::icon(art, sheet.at(x - 32, y, 64, 71), enabled);
      ui::squeeze(sheet.at(x - 48, y + 71, 96, 17), caption, enabled ? ui::cream : ui::muted, 14 * sheet.scale, ui::center);
      return pressed;
    }
  } // namespace

  int Town::nearestVendor(const Frame& f)
  {
    if (!in_town(f) || !on_foot(f))
      return -1;
    float best = reach * reach;
    int vendor = -1;
    for (const auto& a : f.actors)
    {
      const auto kind = identify(a);
      if (!sells(kind))
        continue;
      const float d = distance2(a.position, f.player);
      if (d <= best)
      {
        best = d;
        vendor = shop(kind) - endoShop;
      }
    }
    return vendor;
  }

  uint32_t Town::person(Game& game, const Frame& f, float x, float y)
  {
    if (!in_town(f) || !on_foot(f))
      return 0;
    auto hit = pick(game, f, x, y);
    if (hit.spot == Spot::ground || hit.spot == Spot::pilot)
      hit = neighbour(game, f);
    return hit.spot == Spot::person ? hit.actor->id : 0;
  }

  int Town::use(Game& game, const Frame& f, float x, float y) const
  {
    if (!in_town(f) || !on_foot(f))
      return resume;
    const auto spot = pick(game, f, x, y).spot;
    return sells(spot) ? shop(spot) : spot == Spot::lists ? races : resume;
  }

  void Town::hint(Game& game, const Frame& f) const
  {
    if (!in_town(f))
      return;
    if (m_guide != Spot::ground && m_guide_pilot == f.name)
    {
      if (const auto* goal = nearest(f, m_guide))
        direction(f, m_guide, *goal);
    }
    if (!on_foot(f))
      return;
    const auto hit = pick(game, f, ui::input().x, ui::input().y);
    if (hit.spot == Spot::ground || hit.spot == Spot::pilot)
      badge(neighbour(game, f), hit.spot == Spot::ground);
    else
      badge(hit, true);
  }

  void Town::reset()
  {
    choice = resume;
    m_opening = m_closing = false;
    m_page = Page::world;
    m_selected = Spot::ground;
    m_person = 0;
    m_person_name.clear();
    m_error.clear();
  }

  void Town::open(float x, float y)
  {
    reset();
    m_anchor_x = x;
    m_anchor_y = y;
    m_opening = true;
  }

  void Town::turn(Page next)
  {
    m_page = next;
    m_error.clear();
  }

  void Town::choose(int result)
  {
    choice = result;
    m_closing = true;
  }

  void Town::command(Game& game, const char* request)
  {
    m_error = game.command(request);
    if (m_error.empty())
      choose(resume);
  }

  bool Town::draw(Game& game, const Frame& f)
  {
    if (!in_town(f))
      return false;
    const auto& in = ui::input();
    const auto sheet = beside(m_anchor_x, m_anchor_y);
    const auto frame = sheet.at(0, 0, sheetWidth, sheetHeight);
    // The click that opened the menu belongs to the world.
    if (std::exchange(m_opening, false))
    {
      auto hit = pick(game, f, m_anchor_x, m_anchor_y);
      if (hit.spot == Spot::ground)
        hit = neighbour(game, f);
      m_selected = hit.spot;
      if (hit.spot == Spot::person)
      {
        m_person = hit.actor->id;
        m_person_name = name(*hit.actor);
      }
    }
    else if (in.right_pressed || (in.pressed && !ui::hover(frame)))
      return false;

    constexpr const char* titles[]{"ACTIONS", "GESTURES", "OPTIONS", "QUIT"};
    ui::sprite("mainmenu", frame);
    ui::text(sheet.at(50, 33, 180, 32), titles[static_cast<int>(m_page)], ui::cream, 24 * sheet.scale, ui::center, true);
    ui::fill(sheet.at(20, 124, 304, 222), ui::well, 8 * sheet.scale);
    switch (m_page)
    {
      case Page::world:
        world(game, f, sheet);
        break;
      case Page::gestures:
        gestures(game, sheet);
        break;
      case Page::options:
        options(game, sheet);
        break;
      case Page::quit:
        quit(sheet);
        break;
    }
    if (!m_error.empty())
      ui::paragraph(sheet.at(30, 312, 284, 34), m_error, ui::red, 13 * sheet.scale);
    if (ui::icon("exit", sheet.at(299, 45, 32, 32)))
      choose(resume);
    return !m_closing;
  }

  void Town::world(Game& game, const Frame& f, const Plate& sheet)
  {
    const Actor* target = nullptr;
    float x = 26;
    for (Spot kind : {Spot::pilot, Spot::endo, Spot::arix, Spot::lists})
    {
      const auto* site = nearest(f, kind);
      const auto tab = sheet.at(x, 128, 71, 28);
      if (ui::plaque("thin_short", tab, kind == Spot::lists ? "Lists" : name(kind), 14 * sheet.scale, site != nullptr, m_selected == kind))
      {
        m_selected = kind;
        m_error.clear();
      }
      if (m_selected == kind)
      {
        target = site;
        ui::outline(tab, ui::aqua, 2 * sheet.scale, 12 * sheet.scale);
      }
      x += 74.5f;
    }
    if (m_selected == Spot::person)
      resident(game, f, sheet);
    else if (target && m_selected != Spot::pilot)
    {
      const float distance = std::sqrt(distance2(target->position, f.player));
      const bool ready = on_foot(f) && distance <= reach;
      ui::squeeze(
        sheet.at(30, 160, 284, 22),
        std::format("{}{}    /    {:.1f} m", name(m_selected), sells(m_selected) ? "  (Shopkeeper)" : "", distance), ui::gold,
        16 * sheet.scale, ui::left, true
      );
      if (sells(m_selected))
        vendor(sheet, ready);
      else
        console(game, sheet, ready);
      guide_me(f, sheet);
      const char* advice = !on_foot(f)         ? "Dismount to interact."
                           : !ready            ? "Approach within 10 m to interact."
                           : sells(m_selected) ? "Trade clothes and gear for gold."
                                               : "";
      if (m_error.empty())
        ui::text(sheet.at(30, 316, 284, 20), advice, ui::muted, 14 * sheet.scale, ui::center);
    }
    else
      pilot(game, f, sheet);
    shortcuts(game, f, sheet);
  }

  void Town::console(Game& game, const Plate& sheet, bool ready)
  {
    if (picture(sheet, 74, 184, "race_1", "Tent City solo", ready))
      command(game, "track|console|race_1");
    if (picture(sheet, 173, 184, "race_2", "The Tunnels solo", ready))
      command(game, "track|console|race_2");
    if (picture(sheet, 272, 184, "check_lb", "Scores & ghosts", ready))
      choose(races);
  }

  void Town::vendor(const Plate& sheet, bool ready)
  {
    if (picture(sheet, 173, 184, "trade", "Buy & sell", ready))
      choose(shop(m_selected));
  }

  void Town::guide_me(const Frame& f, const Plate& sheet)
  {
    const bool guiding = m_guide == m_selected && m_guide_pilot == f.name;
    if (!ui::plaque("thin_long", sheet.at(93, 279, 161, 32), guiding ? "Stop guiding" : "Guide me", 16 * sheet.scale, true, guiding))
      return;
    m_guide = guiding ? Spot::ground : m_selected;
    m_guide_pilot = f.name;
    choose(resume);
  }

  void Town::pilot(Game& game, const Frame& f, const Plate& sheet)
  {
    const bool foot = on_foot(f);
    ui::squeeze(
      sheet.at(30, 160, 284, 22),
      std::format("{}    /    {}    /    {} gold", m_selected == Spot::pilot ? "Pilot" : "Town", f.name, f.gold), ui::gold,
      16 * sheet.scale, ui::left, true
    );
    if (wide(sheet, 184, foot ? "Ride bike    B" : "Dismount    E"))
    {
      game.action(foot ? "mount" : "dismount");
      choose(resume);
    }
    if (wide(sheet, 227, foot ? "Return home" : "Transform    Q"))
    {
      game.action(foot ? "home" : "plane");
      choose(resume);
    }
    const int seller = nearestVendor(f);
    const char* label = seller < 0 ? "No shop in reach" : seller == 0 ? "Shop at Endo's    G" : "Shop at Arix's    G";
    if (wide(sheet, 270, label, seller >= 0))
      choose(seller + endoShop);
  }

  // They walk on while the sheet is open, so every frame looks for them again.
  void Town::resident(Game& game, const Frame& f, const Plate& sheet)
  {
    const auto* person = find_person(f, m_person);
    const bool racer = find_racer(m_person) != nullptr;
    const float distance = person ? std::sqrt(distance2(person->position, f.player)) : 0;
    const bool riding = person && identify(*person) != Spot::person;
    const bool ready = person && !riding && on_foot(f) && distance <= earshot;
    ui::squeeze(
      sheet.at(30, 160, 284, 22),
      std::format("{}{}    /    {}", m_person_name, racer ? "  (Racer)" : "", person ? std::format("{:.1f} m", distance) : "gone"),
      ui::gold, 16 * sheet.scale, ui::left, true
    );
    if (wide(sheet, 184, "Talk", ready))
      command(game, std::format("town|talk|{}", m_person).c_str());
    if (racer)
    {
      if (wide(sheet, 227, "Challenge on Saharr", ready))
        command(game, std::format("rivals|duel|{}|0", m_person).c_str());
      if (wide(sheet, 270, "Challenge on Cave", ready))
        command(game, std::format("rivals|duel|{}|1", m_person).c_str());
    }
    const char* advice = !person       ? "They have gone. Look around town."
                         : riding      ? "They are riding. Wait until they stop."
                         : !on_foot(f) ? "Dismount to talk."
                         : !ready      ? "Approach within 6 m to talk."
                         : racer       ? "A duel is just the two of you."
                                       : "";
    if (m_error.empty())
      ui::text(sheet.at(30, 316, 284, 20), advice, ui::muted, 14 * sheet.scale, ui::center);
  }

  void Town::shortcuts(Game& game, const Frame& f, const Plate& sheet)
  {
    float x = 29;
    // The lower plate, with each hotkey in the corner of its picture.
    const auto shortcut = [&](const char* art, const char* caption, const char* key, bool enabled = true)
    {
      const auto cell = sheet.at(x + 6, 392, 46, 50);
      const bool pressed = ui::icon(art, cell, enabled);
      if (*key)
      {
        const auto corner = sheet.point(x + 49, 398);
        ui::circle(corner, 8 * sheet.scale, 0xf0122739);
        ui::text(
          {corner.x - 8 * sheet.scale, corner.y - 8 * sheet.scale, 16 * sheet.scale, 16 * sheet.scale}, key, ui::gold, 11 * sheet.scale,
          ui::center, true
        );
      }
      ui::squeeze(sheet.at(x, 443, 57, 16), caption, enabled ? ui::cream : ui::muted, 12 * sheet.scale, ui::center, true);
      x += 58;
      return pressed;
    };
    ui::fill(sheet.at(27, 443, 293, 17), ui::well, 5 * sheet.scale);
    if (shortcut("leftgui_inventory", "Inventory", "I", on_foot(f)))
      choose(inventory);
    if (shortcut("leftgui_chat", "Community", "H"))
      choose(community);
    if (shortcut("leftgui_actions", "Gestures", "", on_foot(f)))
      turn(Page::gestures);
    if (shortcut("check_lb", "Races", "L"))
      choose(races);
    if (shortcut("leftgui_main", "Options", ""))
    {
      m_sound = game.query("town").front()[1] == "On";
      turn(Page::options);
    }
  }

  void Town::gestures(Game& game, const Plate& sheet)
  {
    struct Gesture
    {
      const char *art, *caption, *request;
    };
    constexpr Gesture moves[]{
      {"bow", "Take a bow", "town|gesture|bowing001"},
      {"wave", "Wave hello", "town|gesture|wave001"},
      {"fistpump", "Fist pump", "town|gesture|fistpump001"},
      {"defeat", "Defeat", "town|gesture|defeat001"}
    };
    for (int i = 0; i < 4; ++i)
    {
      const auto& m = moves[i];
      if (picture(sheet, i % 2 ? 236.f : 110.f, i / 2 ? 221.f : 130.f, m.art, m.caption))
        command(game, m.request);
    }
    if (ui::icon("back", sheet.at(124, 410, 98, 36)))
      turn(Page::world);
  }

  void Town::options(Game& game, const Plate& sheet)
  {
    if (wide(sheet, 130, m_sound ? "Turn sound off" : "Turn sound on"))
    {
      m_error = game.command(m_sound ? "town|sound|Off" : "town|sound|On");
      if (m_error.empty())
        m_sound = !m_sound;
    }
    if (wide(sheet, 175, "Controls    F1"))
      choose(controls);
    if (wide(sheet, 220, "Change pilot"))
      choose(roster);
    if (wide(sheet, 265, "Quit game"))
      turn(Page::quit);
    if (ui::icon("back", sheet.at(124, 410, 98, 36)))
      turn(Page::world);
  }

  void Town::quit(const Plate& sheet)
  {
    ui::text(sheet.at(30, 146, 284, 30), "Quit the game?", ui::gold, 21 * sheet.scale, ui::center, true);
    if (wide(sheet, 194, "Keep playing"))
      turn(Page::options);
    if (wide(sheet, 244, "Quit"))
      choose(exitGame);
  }
} // namespace sky
