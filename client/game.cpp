#include "session.hpp"
#include "isolation.hpp"
#include "track.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iterator>

namespace sky
{
  namespace
  {
    void load_profile(Session& s, const Path& data)
    {
      s.player_snapshot = s.read("player.dat");
      if (s.player_snapshot.empty())
      {
        const auto file = data / "initial.dat";
        plainFile(file);
        std::ifstream in(file, std::ios::binary);
        std::string seed(std::istreambuf_iterator<char>(in), {});
        s.pilots = parse_pilots(seed);
        if (s.pilots.size() != 1)
          throw std::runtime_error("Invalid starter pilot");
        s.save();
      }
      else
        s.pilots = parse_pilots(s.player_snapshot);
      if (s.pilots.empty())
        throw std::runtime_error("No valid pilots in player.dat");
      s.sound = s.read("sound.dat") != "Off";
      s.audio.setVolume(s.sound ? 1.f : 0.f);
      s.rival_query({}); // picks up the saved level before any race
    }

    void reset_world(Session& s, bool menu)
    {
      s.rider = {};
      s.stance = {};
      s.mime = {};
      s.draft.reset();
      s.preview_yaw = 0;
      s.notice.clear();
      s.stock.clear();
      s.menu = menu;
      if (menu)
        s.selected = 0;
    }

    struct Request
    {
      std::string_view domain;
      Parts parts;
      explicit Request(std::string_view text)
      {
        size_t end = text.find('|');
        domain = text.substr(0, end);
        while (end != std::string_view::npos)
        {
          text.remove_prefix(end + 1);
          end = text.find('|');
          parts.emplace_back(text.substr(0, end));
        }
      }
    };

    std::string town_command(Session& s, const Parts& args)
    {
      if (s.menu || s.in_trial())
        return "Return to town first.";
      if (args.size() == 2)
      {
        const auto& value = args[1];
        if (args[0] == "talk")
        {
          const auto id = static_cast<uint32_t>(std::strtoul(value.c_str(), nullptr, 10));
          return s.town.talk(id, npc_line(id, s.chats++), s.now) ? "" : "Too far away to talk.";
        }
        if (args[0] == "gesture")
          return s.gesture(value);
        if (args[0] == "sound" && (value == "On" || value == "Off"))
        {
          s.write("sound.dat", value);
          s.sound = value == "On";
          s.audio.setVolume(s.sound ? 1.f : 0.f);
          return {};
        }
      }
      return "Unknown town action.";
    }

    void follow(Frame& f, float pitch, float tilt, const Collision& collision)
    {
      if (f.mode == "menu")
      {
        f.camera = {f.player.x - .85f, 1.35f, f.player.z - 3.1f};
        f.focus = {f.player.x - .85f, .99f, f.player.z};
        return;
      }
      const bool mounted = f.vehicle != "avatar";
      const float behind = mounted ? 8.7f : 5.1f;
      const float angle = mounted ? pitch * .6f : -tilt;
      const float distance = behind * std::cos(angle);
      f.focus = {f.player.x, f.player.y + (mounted ? 1.55f : 1.25f), f.player.z};
      Vec3 offset{-distance * std::sin(f.heading), (mounted ? 2.75f : 1.5f) - behind * std::sin(angle), -distance * std::cos(f.heading)};
      f.camera = {f.focus.x + offset.x, f.focus.y + offset.y, f.focus.z + offset.z};
      float range;
      if (collision.ray(f.focus, f.camera, range))
      {
        const float desired = std::hypot(offset.x, offset.y, offset.z);
        const float factor = std::max(.02f, (range - .18f) / desired);
        f.camera = {f.focus.x + factor * offset.x, f.focus.y + factor * offset.y, f.focus.z + factor * offset.z};
      }
    }

    // The ground under the bike's HP_dirt. Its sand falls at most half a metre, and the bike rides half a metre up.
    std::optional<Vec3> rear_contact(const std::string& vehicle, Vec3 at, double yaw, double pitch, const Collision& ground)
    {
      constexpr double behind = 1.729;
      if (vehicle != "bike")
        return {};
      const double level = behind * std::cos(pitch);
      at = {
        static_cast<float>(at.x - level * std::sin(yaw)), static_cast<float>(at.y - behind * std::sin(pitch)),
        static_cast<float>(at.z - level * std::cos(yaw))
      };
      if (!ground.floor(at, 1, 1.1f, at.y))
        return {};
      return at;
    }

    Frame snapshot(Session& s, const Input& input, float tilt)
    {
      Frame f;
      f.seconds = static_cast<float>(s.now);
      f.name = s.current().name;
      f.gold = s.current().gold;
      f.space = s.space;
      f.mode = s.menu ? "menu" : "world";
      f.player = s.menu ? Vec3{-170, 0, 354} : s.rider.position;
      f.vehicle = s.rider.vehicle;
      f.heading = static_cast<float>(s.rider.yaw);
      f.speed = static_cast<float>(std::abs(s.rider.speed));
      f.sand = rear_contact(s.rider.vehicle, s.rider.position, s.rider.yaw, s.rider.pitch, *s.ground);
      f.appearance = s.appearance();
      if (s.notice_until > s.now)
        f.notice = s.notice;
      if (!s.menu && !s.in_trial())
      {
        f.actors = town_actors(s.now);
        s.town.frame(f);
      }
      if (s.trial.custom != track::parked)
        s.animate(f, input);
      if (s.trial.stock >= 0)
        s.race_frame(f);
      else if (s.trial.custom)
        s.custom_frame(f);
      if (s.in_trial() && s.trial.custom != track::parked)
        s.pickup_frame(f);
      if (f.target >= 0 && static_cast<size_t>(f.target) < f.gates.size())
        f.next = f.gates[f.target];
      follow(f, static_cast<float>(s.rider.pitch), tilt, *s.ground);
      constexpr float dusty = 120;
      for (Actor& a : f.actors)
        if (a.id && std::hypot(a.position.x - f.camera.x, a.position.y - f.camera.y, a.position.z - f.camera.z) < dusty)
          a.sand = rear_contact(a.model, a.position, a.yaw, a.pitch, *s.ground);
      return f;
    }
  }

  struct Game::Impl
  {
    Path data;
    Renderer& renderer;
    Session session;
    std::unique_ptr<Level> level;
    Impl(const Path& root, Renderer& display, Audio& sound) : data(root), renderer(display), session(sound)
    {
      load_profile(session, data);
      load_level();
    }

    void install(std::unique_ptr<Level> next, bool shipped)
    {
      renderer.setScene(next->scene, shipped ? next->name : std::string{});
      session.space = next->name;
      session.ground = &next->collision;
      level = std::move(next);
    }

    void load_level()
    {
      if (level && session.space == level->name)
        return;
      if (session.space != "saharr_test_2" && session.space != "cave_track")
        throw std::runtime_error("Unknown space");
      install(std::make_unique<Level>(data, session.space), true);
    }
  };

  Game::Game(const Path& data, Renderer& renderer, Audio& sound) : m_impl(std::make_unique<Impl>(data, renderer, sound))
  {
  }
  Game::~Game() = default;

  void Game::action(const char* key)
  {
    auto& s = m_impl->session;
    const std::string_view name = key;
    if (name == "play")
    {
      if (s.menu)
        reset_world(s, false);
      else if (s.trial.custom)
        s.custom_end(false);
      else if (s.trial.stock >= 0)
        s.race_end(false);
      return;
    }
    if (s.menu)
      return;
    if (name == "quit_race")
    {
      if (s.trial.custom)
        s.custom_end(true);
      else if (s.trial.stock >= 0)
        s.race_end(true);
      return;
    }
    if (s.locked())
      return;
    if (name == "home")
    {
      if (s.trial.custom)
        s.recover();
      else if (!s.in_trial())
      {
        auto& rider = s.rider;
        rider.safe = rider.position = {-165, 0, 365};
        rider.yaw = rider.pitch = rider.roll = rider.speed = rider.vertical = 0;
        rider.grounded = false;
        s.stance = {};
      }
      return;
    }
    if (s.transforming())
      return;
    if (name == "race" || name == "cave")
    {
      if (!s.in_trial())
        s.start_race(name == "cave" ? 1 : 0);
      return;
    }
    s.ride_action(name);
  }

  void Game::click()
  {
    m_impl->session.audio.play("UI/clickbutton");
  }

  Rows Game::query(const std::string& request)
  {
    auto& s = m_impl->session;
    const Request r(request);
    if (r.domain == "pilots")
      return s.pilot_query(r.parts);
    if (r.domain == "wardrobe")
      return s.outfit_query(r.parts);
    if (r.domain == "social")
      return s.social_query(r.parts);
    if (r.domain == "track")
      return s.track_query(r.parts);
    if (r.domain == "rivals")
      return s.rival_query(r.parts);
    if (r.domain == "town" && r.parts.empty())
      return {{"sound", s.sound ? "On" : "Off"}};
    throw std::invalid_argument("Unknown panel query");
  }

  std::string Game::command(const std::string& request)
  {
    auto& s = m_impl->session;
    if (request == "roster")
    {
      if (s.menu || s.in_trial())
        return "Return to town first.";
      reset_world(s, true);
      return {};
    }
    const Request r(request);
    if (r.domain == "pilots")
      return s.pilot_command(r.parts);
    if (r.domain == "wardrobe")
      return s.outfit_command(r.parts);
    if (r.domain == "social")
      return s.social_command(r.parts);
    if (r.domain == "track")
      return s.track_command(r.parts);
    if (r.domain == "rivals")
      return s.rival_command(r.parts);
    if (r.domain == "town")
      return town_command(s, r.parts);
    throw std::invalid_argument("Unknown panel command");
  }

  void Game::replaceScene(Scene scene, std::string key, bool shipped)
  {
    m_impl->install(std::make_unique<Level>(std::move(scene), std::move(key)), shipped);
  }

  const Path& Game::data() const
  {
    return m_impl->data;
  }

  Frame Game::update(float dt, float turn, float forward, float pitch, bool jump, float strafe, float look, float tilt)
  {
    auto& s = m_impl->session;
    const Input input{dt, turn, forward, pitch, jump, strafe, look};
    s.now += dt;
    if (!s.menu)
    {
      m_impl->load_level();
      if (!s.locked())
        s.move(input);
      if (s.trial.custom)
        s.custom_tick();
      else if (s.trial.stock >= 0)
        s.race_tick();
      m_impl->load_level();
      if (!s.in_trial())
        s.town.update(s.now, dt, *s.ground, s.rider);
    }
    return snapshot(s, input, tilt);
  }

  const Collision& Game::collision() const
  {
    return m_impl->level->collision;
  }
}
