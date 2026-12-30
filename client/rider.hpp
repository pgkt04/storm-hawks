#pragma once
#include "runtime.hpp"
#include <string>
#include <vector>

namespace sky
{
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

  // One physics step of a bike or plane, the pilot's or a rival's. Silent. False when it left the world.
  bool ride(Rider& rider, const Collision* ground, double now, const Input& input);
  // Starts folding a bike into a plane or back. ride() completes it.
  void begin_transform(Rider& rider, double now);
  // The skimmer and its rider in the clip that suits the moment.
  Actor mounted_actor(const Rider& rider, double now);
}
