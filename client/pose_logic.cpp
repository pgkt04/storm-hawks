#include "session.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>

namespace sky
{
  namespace
  {
    constexpr double pi = std::numbers::pi;
    constexpr double clipRate = 30; // authored frames per second
    constexpr double transformLength = 15 / clipRate;
    constexpr double mountRate = .3;   // getonbike001 per second, slower than authored
    constexpr double patience = 5;     // seconds of standing before the fidget
    constexpr double standing = .01;   // m/s
    constexpr double turnRate = .25;   // rad/s that make the feet step round
    constexpr double sprintLimit = 50; // turbo travel does not spin the legs faster
    constexpr double fallSpeed = -7;   // no walkable slope drops the pilot this fast
    constexpr double launchSpeed = 8.5;
    constexpr double terminalFall = 48;
    constexpr double stepUp = 1.5; // slightly more than the ledge a walking pilot can climb

    constexpr const char* idleClip = "idle001";
    constexpr const char* fidgetClip = "idleaction001";
    constexpr std::array<std::string_view, 4> gestures{"wave001", "bowing001", "fistpump001", "defeat001"};

    struct Footfall
    {
      double phase;
      bool left;
    };

    // Metres travelled in one cycle, or radians for the turn steps, and when each foot comes down.
    struct Gait
    {
      std::string_view clip;
      double stride;
      std::array<Footfall, 2> contacts;
    };

    constexpr Gait gaits[] = {
      {"walk001", 1.4076, {{{.2, true}, {.7, false}}}},         {"sprint001", 4, {{{.25, true}, {.65, false}}}},
      {"walkback001", 1.4, {{{.29, true}, {.79, false}}}},      {"sidestepleft001", 2.4, {{{.25, true}, {.75, false}}}},
      {"sidestepright001", 2.4, {{{.25, false}, {.75, true}}}}, {"turnleft001", pi / 2, {{{.4, true}, {.925, false}}}},
      {"turnright001", pi / 2, {{{.5, false}, {.95, true}}}},
    };
    constexpr double maleBackStride = 1.365;

    // Observed movement of one frame in the pilot's own axes. A pilot pushing a wall stands still.
    struct Travel
    {
      double forward = 0, side = 0, speed = 0, turn = 0;
    };

    struct Pose
    {
      std::string clip;
      double phase = 0;
    };

    // End minus first frame of the clips that run on time rather than on distance.
    double clip_length(std::string_view clip, bool male)
    {
      double frames = 100; // idle001
      if (clip == "wave001")
        frames = male ? 49 : 48;
      else if (clip == "bowing001")
        frames = male ? 89 : 90;
      else if (clip == "fistpump001")
        frames = 50;
      else if (clip == "defeat001")
        frames = 179;
      else if (clip == fidgetClip)
        frames = 927;
      return frames / clipRate;
    }

    void footstep(Audio& audio, bool left)
    {
      audio.play(left ? "effects/footstep1" : "effects/footstep2");
    }

    Travel observe(Stance& stance, const Rider& rider, double dt)
    {
      const double x = rider.position.x - stance.position.x, z = rider.position.z - stance.position.z;
      const double turn = std::remainder(rider.yaw - stance.yaw, 2 * pi);
      // Collision only ever shortens a step, so a longer one is a respawn or a new map.
      const double height = std::abs(rider.position.y - stance.position.y);
      const double reach = std::hypot(rider.speed, rider.side) * dt + .5;
      const bool travelled = stance.placed && std::hypot(x, z) <= reach && height <= terminalFall * dt + stepUp;
      stance.position = rider.position;
      stance.yaw = rider.yaw;
      stance.placed = true;
      if (!travelled)
      {
        stance.leaping = false;
        return {};
      }
      const double s = std::sin(rider.yaw), c = std::cos(rider.yaw);
      return {(x * s + z * c) / dt, (x * c - z * s) / dt, std::hypot(x, z) / dt, turn};
    }

    // Fits the two authored halves of the jump to the physical arc. jump001A leaves the ground on
    // frame 4 of 12; jump001B touches down on frame 7 of 23 and recovers for the rest.
    bool leap(Stance& stance, const Rider& rider, double speed, double dt, Audio& audio)
    {
      const bool left_ground = stance.grounded && !rider.grounded;
      stance.grounded = rider.grounded;
      if (!rider.grounded)
      {
        stance.leaping |= rider.vertical < fallSpeed || (left_ground && rider.vertical > 0);
        if (!stance.leaping)
          return false;
        const double amount = std::min(1., std::abs(rider.vertical) / launchSpeed);
        const bool rising = rider.vertical > 0;
        stance.landed = false;
        stance.clip = rising ? "jump001A" : "jump001B";
        stance.phase = rising ? (12 - 8 * amount) / 12 : 7 * amount / 23;
        return true;
      }
      if (!stance.leaping)
        return false;
      if (!stance.landed)
      {
        stance.landed = true;
        stance.clip = "jump001B";
        stance.phase = 7 / 23.;
        footstep(audio, false);
      }
      else
        stance.phase += dt * clipRate / 23;
      stance.leaping = stance.phase < 1 && speed < standing;
      return stance.leaping;
    }

    const char* choose_gait(const Travel& travel, double dt)
    {
      if (travel.speed < standing)
      {
        if (std::abs(travel.turn) <= turnRate * dt)
          return idleClip;
        return travel.turn > 0 ? "turnright001" : "turnleft001";
      }
      if (std::abs(travel.side) > .8 * travel.speed)
        return travel.side < 0 ? "sidestepleft001" : "sidestepright001";
      if (travel.forward < 0)
        return "walkback001";
      return travel.speed < 3.5 ? "walk001" : "sprint001";
    }

    void step(Stance& stance, const Travel& travel, double dt, bool male, Audio& audio)
    {
      const char* clip = choose_gait(travel, dt);
      if (stance.clip != clip)
      {
        stance.clip = clip;
        stance.phase = stance.idle = 0;
      }
      const auto gait = std::ranges::find(gaits, std::string_view(clip), &Gait::clip);
      if (gait == std::end(gaits))
      {
        stance.phase = std::fmod(stance.phase + dt / clip_length(clip, male), 1.);
        return;
      }
      const bool turning = travel.speed < standing;
      const double stride = male && gait->clip == "walkback001" ? maleBackStride : gait->stride;
      const double distance = turning ? std::abs(travel.turn) : dt * std::min(travel.speed, sprintLimit);
      const double start = stance.phase, end = start + distance / stride;
      // One slow frame can cross several footfalls.
      for (int cycle = 0; cycle <= static_cast<int>(end); ++cycle)
        for (const Footfall& foot : gait->contacts)
          if (start < cycle + foot.phase && cycle + foot.phase <= end)
            footstep(audio, foot.left);
      stance.phase = std::fmod(end, 1.);
    }

    // Only the bored fidget yields to input. An emote always plays out.
    void fidget(Stance& stance, const Rider& rider, double now, double dt, bool male)
    {
      const bool resting = stance.clip == idleClip && rider.speed == 0 && rider.side == 0;
      if (stance.fidget >= 0)
      {
        if (!resting || now - stance.fidget >= clip_length(fidgetClip, male))
          stance.fidget = -1;
        return;
      }
      stance.idle = resting ? stance.idle + dt : 0;
      if (stance.idle < patience)
        return;
      stance.idle = 0;
      stance.fidget = now;
    }

    Pose walker_pose(Session& session, double dt, bool male)
    {
      Rider& rider = session.rider;
      Stance& stance = session.stance;
      const double acted = session.now - rider.gesture_time;
      if (!rider.gesture.empty() && acted >= clip_length(rider.gesture, male))
        rider.gesture.clear();
      const bool emoting = !rider.gesture.empty();
      if (dt > 0)
      {
        Travel travel = observe(stance, rider, dt);
        if (emoting)
          travel.turn = 0;
        if (!leap(stance, rider, travel.speed, dt, session.audio))
          step(stance, travel, dt, male, session.audio);
        if (!emoting)
          fidget(stance, rider, session.now, dt, male);
      }
      if (emoting)
        return {rider.gesture, acted / clip_length(rider.gesture, male)};
      if (stance.fidget >= 0)
        return {fidgetClip, (session.now - stance.fidget) / clip_length(fidgetClip, male)};
      return {stance.clip, stance.phase};
    }

    Pose skimmer_pose(const Rider& rider, double now)
    {
      const bool plane = rider.vehicle == "plane";
      if (rider.transform_until > now)
      {
        const double left = (rider.transform_until - now) / transformLength;
        return {plane ? "fly_to_bike" : "bike_to_fly", std::clamp(1 - left, 0., 1.)};
      }
      if (rider.steer < 0)
        return {plane ? "leftplane" : "left"};
      if (rider.steer > 0)
        return {plane ? "rightplane" : "right"};
      return {plane ? "fly" : "bike"};
    }

    Pose rider_pose(Session& session)
    {
      Rider& rider = session.rider;
      rider.gesture.clear();
      session.stance = {};
      if (!session.transforming())
      {
        const double mounted = (session.now - rider.mount_time) * mountRate;
        if (mounted < 1 && rider.vehicle != "plane" && !session.in_trial() && std::abs(rider.speed) < 1)
          return {"getonbike001", mounted};
        rider.mount_time = -100; // riding off ends the climb for good
      }
      return skimmer_pose(rider, session.now);
    }

    void place(Actor& actor, const Rider& rider)
    {
      actor.model = rider.vehicle;
      actor.position = rider.position;
      actor.yaw = static_cast<float>(rider.yaw);
      actor.pitch = static_cast<float>(rider.pitch);
      actor.roll = static_cast<float>(rider.roll);
    }

    void strike(Actor& actor, Pose pose)
    {
      actor.clip = std::move(pose.clip);
      actor.phase = static_cast<float>(pose.phase);
    }

    double random(Mime& mime)
    {
      mime.seed = (mime.seed * 1103515245u + 12345u) & 0x7fffffffu;
      return mime.seed / 2147483648.;
    }

    // The menu pilot stands for five seconds on average, then plays one of the gestures.
    Pose menu_pose(Mime& mime, double now, bool male)
    {
      const bool resting = mime.clip == idleClip;
      if (mime.began < 0 || (!resting && now - mime.began >= clip_length(mime.clip, male)))
      {
        mime.clip = idleClip;
        mime.began = now;
        mime.due = now - 5 * std::log(1 - random(mime));
      }
      else if (resting && now >= mime.due)
      {
        mime.clip = gestures[static_cast<size_t>(random(mime) * gestures.size())];
        mime.began = now;
      }
      return {mime.clip, std::fmod((now - mime.began) / clip_length(mime.clip, male), 1.)};
    }
  }

  Actor mounted_actor(const Rider& rider, double now)
  {
    Actor actor;
    place(actor, rider);
    strike(actor, skimmer_pose(rider, now));
    return actor;
  }

  std::string Session::gesture(const std::string& name)
  {
    if (menu || in_trial())
      return "Return to town first.";
    if (std::ranges::find(gestures, name) == gestures.end())
      return "Unknown town action.";
    if (rider.vehicle != "avatar")
      return "Get off the skimmer first.";
    if (!rider.grounded)
      return "Wait until you land.";
    if (!rider.gesture.empty())
      return "Finish the current action first.";
    rider.gesture = name;
    rider.gesture_time = now;
    stance.leaping = false;
    stance.fidget = -1;
    return {};
  }

  void Session::animate(Frame& frame, const Input& input)
  {
    const bool male = frame.appearance.gender != 0;
    Actor actor{.model = "avatar", .position = frame.player, .pilot = true};
    Pose pose;
    if (menu)
    {
      stance = {};
      actor.yaw = static_cast<float>(pi + preview_yaw);
      pose = menu_pose(mime, now, male);
    }
    else
    {
      place(actor, rider);
      pose = rider.vehicle == "avatar" ? walker_pose(*this, input.dt, male) : rider_pose(*this);
    }
    strike(actor, std::move(pose));
    frame.actors.push_back(std::move(actor));
  }
}
