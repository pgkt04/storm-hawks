#pragma once
#include "game.hpp"
#include "audio.hpp"
#include <map>
#include <optional>
#include <string_view>
#include <variant>
#include <utility>

namespace sky
{
  using Parts = std::vector<std::string>;
  using Row = std::vector<std::string>;
  struct Value
  {
    using List = std::vector<Value>;
    using Dict = std::map<std::string, Value>;
    std::variant<int64_t, std::string, List, Dict> data;
    Value() : data(int64_t{})
    {
    }
    Value(int64_t v) : data(v)
    {
    }
    Value(int v) : data(int64_t(v))
    {
    }
    Value(std::string v) : data(std::move(v))
    {
    }
    Value(const char* v) : data(std::string(v))
    {
    }
    Value(List v) : data(std::move(v))
    {
    }
    Value(Dict v) : data(std::move(v))
    {
    }
    int64_t number() const
    {
      return std::get<int64_t>(data);
    }
    const std::string& text() const
    {
      return std::get<std::string>(data);
    }
    const List& list() const
    {
      return std::get<List>(data);
    }
    List& list()
    {
      return std::get<List>(data);
    }
    const Dict& dict() const
    {
      return std::get<Dict>(data);
    }
    Dict& dict()
    {
      return std::get<Dict>(data);
    }
    bool operator==(const Value&) const = default;
  };
  Value parse_literal(std::string_view);
  std::string literal_text(const Value&);
  struct ItemNode
  {
    int socket = 1, prototype = 0, colour1 = 128, colour2 = 128, condition = 0;
    bool operator==(const ItemNode&) const = default;
  };
  using Item = std::vector<ItemNode>;
  Value pack_item(const Item&);
  Item unpack_item(const Value&);
  struct Pilot
  {
    std::string name;
    Appearance look;
    int job = 0, species = 0;
    int64_t gold = 0;
    std::map<int, Item> inventory;
    Value::Dict original;
  };
  std::vector<Pilot> parse_pilots(std::string_view);
  std::string encode_pilots(const std::vector<Pilot>&);
  Row item_card(int prototype, int colour1, int colour2);
  int item_price(int prototype);
  int item_style(int prototype);
  Rows phrase_tree();
  struct Rider
  {
    Vec3 position{-165, 0, 365}, safe{-165, 0, 365};
    std::string vehicle = "avatar";
    double yaw = 0, pitch = 0, roll = 0, speed = 0, vertical = 0, side = 0, steer = 0, boost_until = 0, transform_until = 0,
           mount_time = -100, gesture_time = 0;
    bool grounded = false, walking = false, turbo = false;
    std::string gesture;
    double throttle = 0, drive_x = 0, drive_z = 0;
    bool boosting = false;
  };
  struct Input
  {
    double dt, turn, forward, pitch;
    bool jump;
    double strafe, look;
  };
  struct Pickup
  {
    int kind = 0;
    Vec3 position{};
    float yaw = 0;
    double taken = -1e6;
    bool inside = false;
  };
  struct Course
  {
    std::string name, space;
    int laps = 1;
    bool circuit = true, plane = false;
    Vec3 spawn{};
    float yaw = 0;
    std::vector<Vec3> gates;
    std::vector<float> radii;
    std::vector<Pickup> pickups;
  };
  Course stock_course(int index);
  std::vector<Actor> town_actors(double time);
  struct Trial
  {
    Course course;
    int stock = -1, custom = 0, target = -1, laps = 0, crystals = 0, boosts = 0, held = 0;
    double began = 0, clock = 0, elapsed = 0, finish_time = 0;
    bool complete = false, abandoned = false, settled = false, gate_inside = false;
    std::string message, result;
    Rider home;
    std::optional<Vec3> previous;
  };
  struct DraftPilot
  {
    Pilot pilot;
    bool editing = false;
  };
  struct Stance
  {
    std::string clip = "idle001";
    double phase = 0, idle = 0, fidget = -1, yaw = 0;
    Vec3 position{};
    bool placed = false, grounded = false, leaping = false, landed = false;
  };
  struct Mime
  {
    std::string clip = "idle001";
    double began = -1, due = 0;
    uint32_t seed = 1;
  };
  struct Session
  {
    Audio& audio;
    const Collision* ground = nullptr;
    double now = 0;
    bool menu = true, sound = true;
    std::string space = "saharr_test_2", notice;
    double notice_until = 0;
    std::vector<Pilot> pilots;
    size_t selected = 0;
    std::optional<DraftPilot> draft;
    float preview_yaw = 0;
    Rider rider;
    Trial trial;
    std::string player_snapshot;
    explicit Session(Audio& sound_device) : audio(sound_device)
    {
    }
    Pilot& current()
    {
      return pilots.at(selected);
    }
    const Pilot& current() const
    {
      return pilots.at(selected);
    }
    bool in_trial() const
    {
      return trial.stock >= 0 || trial.custom != 0;
    }
    bool transforming() const
    {
      return rider.transform_until > now;
    }
    void notify(std::string text)
    {
      notice = std::move(text);
      notice_until = now + 2.2;
    }
    std::string read(std::string_view file) const;
    void write(std::string_view file, const std::string& text);
    void save();
    Rows pilot_query(const Parts&);
    std::string pilot_command(const Parts&);
    Appearance appearance() const;
    Rows outfit_query(const Parts&);
    std::string outfit_command(const Parts&);
    std::map<int, std::vector<ItemNode>> stock;
    Rows social_query(const Parts&);
    std::string social_command(const Parts&);
    void move(const Input&);
    void ride_action(std::string_view key);
    void boost();
    std::string gesture(const std::string&);
    void animate(Frame&, const Input&);
    Stance stance;
    Mime mime;
    void start_race(int track);
    void race_tick();
    void race_end(bool abandon);
    void race_frame(Frame&) const;
    bool locked() const;
    Rows track_query(const Parts&);
    std::string track_command(const Parts&);
    void custom_tick();
    void custom_end(bool abandon);
    void custom_frame(Frame&) const;
    void recover();
    void pickups_tick();
    void pickup_frame(Frame&) const;
    std::string spend(int slot);
  };
}
