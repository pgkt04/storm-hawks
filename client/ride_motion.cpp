#include "session.hpp"
#include <algorithm>
#include <cmath>
#include <numbers>

namespace sky
{
  namespace
  {
    constexpr double pi = std::numbers::pi;

    // Limits of the playable volume; leaving it returns the pilot to the last landing.
    constexpr double ceiling = 280, abyss = -95, edge = 990;
    constexpr double terminalFall = -48;
    constexpr double transformLength = 15 / 30.0 - 0.0001; // bike_to_fly and fly_to_bike, 15 frames
    constexpr double jetLength = 1.5;

    // Custom course phases (track.py). Only a free ride and a running race leave the pilot in control.
    constexpr int ridingPhase = 2, countdownPhase = 3, racingPhase = 4;

    const std::string engineIdle = "effects/engineidle";
    const std::string engineRunning = "effects/enginerunning";
    const std::string engineSkyride = "effects/engineskyride";

    // The script settings of one controller. Hover, gravity and boost thrust are those the
    // BikePhysics and PlanePhysics classes write to the ripper body.
    struct Tuning
    {
      double steering, banking, hover, gravity, boostThrust, radius, height;
    };
    constexpr Tuning foot{2.35, 0, 0, 24, 0, 0.32, 1.6};
    constexpr Tuning bike{1.6, -0.08, 0.5, 45, 40, 0.46, 1.2};
    constexpr Tuning plane{1.8, -0.22, 9, 30, 50, 0.46, 1.2};

    constexpr double runSpeed = 9, walkSpeed = 1.8, turboFactor = 12;
    constexpr double cruiseThrust = 2.5, reverseStep = 0.625, coastStep = 0.005;
    constexpr double planeThrust = 3.5, planeIdleThrust = 2;
    constexpr double thrustToSpeed = 13.5, topSpeed = 85, brakeToSpeed = 6, topReverse = 15;

    enum class Engine
    {
      silent,
      idle,
      running,
      skyride
    };

    // What the controller asks of the ripper body for one frame.
    struct Demand
    {
      double thrust = 0, brake = 0;
      Engine engine = Engine::silent;
    };

    // What one step of a rider sounds like.
    struct Noise
    {
      Engine engine = Engine::silent;
      bool jumped = false;
    };

    bool riding(const Rider& rider)
    {
      return rider.vehicle == "bike" || rider.vehicle == "plane";
    }

    bool parked(const Session& session)
    {
      const int phase = session.trial.custom;
      return phase != 0 && phase != ridingPhase && phase != racingPhase;
    }

    // Stock races and running custom courses fix the vehicle; a free custom ride does not.
    bool course_running(const Session& session)
    {
      return session.trial.stock >= 0 || session.trial.custom >= countdownPhase;
    }

    // Every controller keeps the last direction it was given while the stick is centred.
    bool direct(Rider& rider, double lateral, double forward)
    {
      if (lateral == 0 && forward == 0)
        return false;
      const double length = std::hypot(lateral, forward);
      rider.drive_x = lateral / length;
      rider.drive_z = forward / length;
      return true;
    }

    void loop(Session& session, const std::string& key, bool on)
    {
      if (!on)
        session.audio.stop(key);
      else if (session.sound)
        session.audio.play(key);
    }

    void engines(Session& session, Engine engine)
    {
      loop(session, engineIdle, engine == Engine::idle);
      loop(session, engineRunning, engine == Engine::running);
      loop(session, engineSkyride, engine == Engine::skyride);
    }

    // A fresh controller: no remembered direction and no pending boost. The throttle is
    // shared by every bike the script ever attaches, so it survives.
    void attach(Rider& rider, std::string vehicle)
    {
      const bool keep_body = riding(rider) && vehicle != "avatar";
      rider.vehicle = std::move(vehicle);
      rider.drive_x = rider.drive_z = 0;
      rider.boosting = false;
      if (!keep_body)
        rider.steer = rider.side = 0;
      if (rider.vehicle == "avatar")
        rider.walking = rider.turbo = false;
    }

    void attach(Session& session, std::string vehicle)
    {
      attach(session.rider, std::move(vehicle));
      if (session.rider.vehicle == "avatar")
        engines(session, Engine::silent);
      else if (session.rider.vehicle == "plane")
        engines(session, Engine::skyride);
      else
        loop(session, engineSkyride, false);
    }

    // True once the fold is over and the other vehicle is due.
    bool transformed(Rider& rider, double now)
    {
      if (rider.transform_until <= 0 || now < rider.transform_until)
        return false;
      rider.transform_until = 0;
      return riding(rider);
    }

    const char* other_vehicle(const Rider& rider)
    {
      return rider.vehicle == "bike" ? "plane" : "bike";
    }

    void finish_transform(Session& session)
    {
      if (transformed(session.rider, session.now))
        attach(session, other_vehicle(session.rider));
    }

    void transform(Session& session)
    {
      if (!riding(session.rider))
        return;
      begin_transform(session.rider, session.now);
      engines(session, Engine::silent);
      if (session.sound)
        session.audio.play("effects/transform");
    }

    // BikePhysics: the throttle moves by fixed steps per frame, exactly as the script does.
    Demand drive_bike(Rider& rider, double lateral, double forward)
    {
      double& throttle = rider.throttle;
      // A released reverse throttle snaps to the body's thrust, which braking has already zeroed.
      if (forward == 0)
        throttle = std::max(0.0, throttle - coastStep);
      if (throttle >= bike.boostThrust - 1 && !rider.boosting)
        throttle = cruiseThrust;
      const bool moving = direct(rider, lateral, forward);
      if (rider.boosting)
        throttle = bike.boostThrust;
      else if (!moving)
      {
        rider.steer = 0;
        return {0, 0, Engine::idle};
      }
      if (rider.drive_z > 0)
      {
        throttle = std::max(0.0, throttle);
        if (throttle < bike.boostThrust - 1)
          throttle = std::min(cruiseThrust, throttle + (cruiseThrust - throttle) * 0.2);
      }
      else if (rider.drive_z < 0)
        throttle = std::max(-cruiseThrust, throttle - reverseStep);
      rider.boosting = false;
      const double grip = std::clamp(throttle, 0.0, cruiseThrust) / cruiseThrust;
      rider.steer = rider.drive_x * (0.6 + 3.0 * (1.0 - grip * grip));
      const Engine engine = moving ? Engine::running : Engine::idle;
      return throttle < 0 ? Demand{0, -throttle, engine} : Demand{throttle, 0, engine};
    }

    // PlanePhysics: a boost frame leaves the rudder where it was.
    Demand drive_plane(Rider& rider, double now, double lateral, double forward)
    {
      const bool moving = direct(rider, lateral, forward);
      const Engine engine = rider.transform_until > now ? Engine::silent : Engine::skyride;
      if (rider.boosting)
      {
        rider.boosting = false;
        return {plane.boostThrust, 0, engine};
      }
      rider.steer = moving ? rider.drive_x : 0;
      const double thrust = moving ? rider.drive_z * planeThrust : 0;
      return {thrust > 0 ? thrust : planeIdleThrust, 0, engine};
    }

    Engine drive_vehicle(Rider& rider, const Tuning& tuning, double now, const Input& input)
    {
      const Demand demand =
        &tuning == &plane ? drive_plane(rider, now, input.turn, input.forward) : drive_bike(rider, input.turn, input.forward);
      const double target =
        demand.brake > 0 ? -std::min(topReverse, demand.brake * brakeToSpeed) : std::min(topSpeed, demand.thrust * thrustToSpeed);
      if (demand.thrust >= tuning.boostThrust)
        rider.speed = target;
      else
      {
        const double change = target - rider.speed;
        rider.speed += change * std::min(1.0, input.dt * (change < 0 ? 2.4 : 3.4));
      }
      rider.side = 0;
      return demand.engine;
    }

    // BipedPhysics: always the full gait speed along the stick; an emote holds the pilot still.
    void drive_feet(Rider& rider, const Input& input)
    {
      const bool moving = direct(rider, input.strafe, input.forward);
      const double gait = (rider.walking || rider.drive_z < 0 ? walkSpeed : runSpeed) * (rider.turbo ? turboFactor : 1);
      const bool held = !moving || !rider.gesture.empty();
      rider.speed = held ? 0 : rider.drive_z * gait;
      rider.side = held ? 0 : rider.drive_x * gait;
      rider.steer = 0;
    }

    void turn(Rider& rider, const Tuning& tuning, const Input& input)
    {
      const bool mounted = &tuning != &foot;
      const double steer = mounted ? rider.steer * tuning.steering : input.turn * tuning.steering;
      rider.yaw = std::remainder(rider.yaw + input.dt * steer + (mounted ? 0 : input.look), 2 * pi);
      rider.roll = mounted ? rider.roll + (steer * tuning.banking - rider.roll) * std::min(1.0, input.dt * 6) : 0;
      rider.pitch = &tuning == &plane ? rider.pitch + (input.pitch * 0.92 - rider.pitch) * std::min(1.0, 7 * input.dt) : 0;
    }

    // The hover spring is not a hard floor: pitching down enters the narrow mine tunnels,
    // and only actual contact pushes the plane back up.
    void fly(Rider& rider, const Input& input, const float* ground)
    {
      rider.vertical = rider.speed * std::sin(rider.pitch);
      if (!ground)
        return;
      const double clearance = *ground + plane.hover - rider.position.y;
      if (clearance > 0 && input.pitch >= 0)
        rider.vertical = std::max(rider.vertical, std::min(16.0, clearance * 3));
      else if (*ground > rider.position.y - 1.25)
        rider.vertical = std::max(rider.vertical, (*ground + 1.25 - rider.position.y) * 3);
    }

    // Returns whether the rider jumped.
    bool fall(Rider& rider, const Tuning& tuning, const Input& input)
    {
      const bool mounted = &tuning != &foot;
      const bool jumped = input.jump && rider.grounded && (mounted || rider.gesture.empty());
      if (jumped)
        rider.vertical = mounted ? 11 : 8.5;
      rider.vertical = std::max(terminalFall, rider.vertical - input.dt * tuning.gravity);
      return jumped;
    }

    // False when the rider left the playable volume; its position is then unchanged.
    bool step(Rider& rider, const Collision* ground, double now, const Input& input, Noise& noise)
    {
      const Tuning& tuning = rider.vehicle == "plane" ? plane : rider.vehicle == "bike" ? bike : foot;
      const bool flying = &tuning == &plane;
      if (&tuning == &foot)
        drive_feet(rider, input);
      else
        noise.engine = drive_vehicle(rider, tuning, now, input);
      turn(rider, tuning, input);

      const Vec3 from = rider.position;
      const double advance = rider.speed * input.dt * (flying ? std::cos(rider.pitch) : 1);
      const double side = rider.side * input.dt;
      const double sine = std::sin(rider.yaw), cosine = std::cos(rider.yaw);
      Vec3 to{
        static_cast<float>(from.x + advance * sine + side * cosine), from.y, static_cast<float>(from.z + advance * cosine - side * sine)
      };

      float surface = 0;
      const bool found = ground && ground->floor(to, 140.f, 1.1f, surface);
      if (flying)
        fly(rider, input, found ? &surface : nullptr);
      else
        noise.jumped = fall(rider, tuning, input);

      double height = std::min(ceiling, from.y + input.dt * rider.vertical);
      rider.grounded = false;
      if (found && !flying && height <= surface + tuning.hover && rider.vertical <= 0)
      {
        rider.grounded = true;
        height = surface + tuning.hover;
        rider.vertical = 0;
      }
      to.y = static_cast<float>(height);
      const Vec3 reached = ground ? ground->move(from, to, static_cast<float>(tuning.radius), static_cast<float>(tuning.height)) : to;
      if (reached.y < abyss || std::abs(reached.x) > edge || std::abs(reached.z) > edge)
        return false;
      rider.position = reached;
      if (rider.grounded)
        rider.safe = reached;
      return true;
    }

    void recover_to_landing(Session& session)
    {
      Rider& rider = session.rider;
      rider.position = rider.safe;
      rider.pitch = rider.roll = 0;
      rider.speed = rider.vertical = rider.side = rider.steer = 0;
      rider.grounded = false;
      session.trial.previous.reset();
      session.notify("Recovered to last landing");
    }
  }

  bool ride(Rider& rider, const Collision* ground, double now, const Input& input)
  {
    if (transformed(rider, now))
      attach(rider, other_vehicle(rider));
    Noise unheard;
    return step(rider, ground, now, input, unheard);
  }

  void begin_transform(Rider& rider, double now)
  {
    rider.transform_until = now + transformLength;
  }

  void Session::move(const Input& input)
  {
    finish_transform(*this);
    if (parked(*this) || (rider.vehicle != "avatar" && !riding(rider)))
    {
      rider.speed = 0;
      return;
    }
    Noise noise;
    const bool inside = step(rider, ground, now, input, noise);
    if (riding(rider))
      engines(*this, noise.engine);
    if (noise.jumped)
      audio.play("effects/jump");
    if (!inside)
      recover_to_landing(*this);
  }

  void Session::ride_action(std::string_view key)
  {
    if (menu || locked())
      return;
    finish_transform(*this);
    if (parked(*this) || transforming())
      return;
    const bool mounted = riding(rider), fixed = course_running(*this);
    if (key == "walk" || key == "run")
    {
      if (!mounted)
        rider.walking = key == "walk";
    }
    else if (key == "turbo")
    {
      if (mounted || in_trial())
        return;
      rider.turbo = !rider.turbo;
      notify(rider.turbo ? "Turbo on" : "Turbo off");
    }
    else if (key == "plane")
    {
      rider.mount_time = -100;
      transform(*this);
    }
    else if (key == "boost")
    {
      if (mounted && !fixed)
        boost();
    }
    else if (!fixed && (key == "mount" || (key == "dismount" && mounted)))
    {
      attach(*this, mounted ? "avatar" : "bike");
      rider.mount_time = mounted ? -100 : now;
    }
  }

  void Session::boost()
  {
    rider.boosting = riding(rider);
    rider.boost_until = now + jetLength;
    if (sound)
      audio.play("effects/boost");
  }
}
