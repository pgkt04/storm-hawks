#include "triggers.hpp"
#include "session.hpp"
#include "track.hpp"
#include <bit>
#include <format>

// Race_Crystal and Race_Boost: the spherical triggers of the original pickup entities, the models
// they show and the effects they play. Stock races and authored courses share every rule but the
// prize wording.
namespace sky
{
  namespace
  {
    // Map document pickup kinds, in the order of bridge/track.py KINDS.
    enum Kind
    {
      ground_crystal,
      air_crystal,
      ground_boost,
      air_boost,
      wide_boost
    };

    constexpr int holders = 3;
    constexpr float crystal_reach = 4, boost_reach = 5; // HITSPHERE_SIZE
    constexpr double replenish_time = 10;               // Race_Crystal.REPLENISH_TIME

    // Authored action lengths, 30 frames a second.
    constexpr double crystal_spin = 30 / 30., pickup_flash = 32 / 30.;
    constexpr double holder_idle = 119 / 30., holder_hit = 59 / 30., booster_idle = 29 / 30.;

    // Model-space hardpoints, composed down the .visual hierarchies.
    constexpr Vec3 holder_crystal{.022108f, .156953f, -.013884f}; // crystalholder_air HP_crystal
    constexpr Vec3 booster_trigger{.429854f, 3.362759f, 0};       // airbooster HP_trigger

    // The model a boost shows for one play of its action, during which it cannot be taken again.
    struct Flash
    {
      const char *model, *clip;
      double length;
    };

    bool is_crystal(const Pickup& pickup)
    {
      return pickup.kind == ground_crystal || pickup.kind == air_crystal;
    }

    Flash boost_flash(const Pickup& pickup)
    {
      switch (pickup.kind)
      {
        case air_boost:
          return {"fx_boost_air", "vfx", 29 / 30.};
        case wide_boost:
          return {"fx_boost_2", "vfx", 30 / 30.};
        default:
          return {"fx_boost", "groundboostposts", 30 / 30.};
      }
    }

    // Pickups stand upright: only their yaw turns a hardpoint, from +Z towards +X.
    Vec3 hardpoint(const Pickup& pickup, const Vec3& offset)
    {
      const float s = std::sin(pickup.yaw), c = std::cos(pickup.yaw);
      return {
        pickup.position.x + offset.x * c + offset.z * s, pickup.position.y + offset.y, pickup.position.z + offset.z * c - offset.x * s
      };
    }

    Vec3 trigger_centre(const Pickup& pickup)
    {
      return pickup.kind == air_boost ? hardpoint(pickup, booster_trigger) : pickup.position;
    }

    // A taken crystal is gone until it replenishes, a boost until its effect has played out.
    bool spent(const Pickup& pickup, double now)
    {
      return now < pickup.taken + (is_crystal(pickup) ? replenish_time : boost_flash(pickup).length);
    }

    float looped(double since, double length)
    {
      const double turns = since / length;
      return float(turns - std::floor(turns));
    }

    Actor actor(const char* model, const Pickup& pickup, const Vec3& position, const char* clip, float phase)
    {
      return {model, position, pickup.yaw, 0, 0, 1, clip, phase};
    }

    void show_crystal(std::vector<Actor>& actors, const Pickup& pickup, double now)
    {
      const double age = now - pickup.taken;
      const bool held = age >= replenish_time;
      if (pickup.kind == air_crystal)
      {
        // The holder recoils once, then resumes its idle from the first frame.
        const bool hit = age < holder_hit;
        actors.push_back(actor(
          held ? "crystal_air" : "crystal_holder", pickup, pickup.position, hit ? "hit" : "idle",
          hit ? float(age / holder_hit) : looped(age - holder_hit, holder_idle)
        ));
      }
      else if (held)
        actors.push_back(actor("crystal", pickup, pickup.position, "crystal_rotate", looped(now, crystal_spin)));

      if (age < pickup_flash)
      {
        const Vec3 node = pickup.kind == air_crystal ? hardpoint(pickup, holder_crystal) : pickup.position;
        actors.push_back(actor("fx_crystal", pickup, node, "crystalpickup", float(age / pickup_flash)));
      }
    }

    void show_boost(std::vector<Actor>& actors, const Pickup& pickup, double now)
    {
      if (pickup.kind == air_boost)
        actors.push_back(actor("boost_air", pickup, pickup.position, "idle", looped(now, booster_idle)));
      else
        actors.push_back(actor(pickup.kind == wide_boost ? "boost_2" : "boost", pickup, pickup.position, "", 0));

      const Flash flash = boost_flash(pickup);
      if (const double age = now - pickup.taken; age < flash.length)
        actors.push_back(actor(flash.model, pickup, pickup.position, flash.clip, float(age / flash.length)));
    }

    // A run counts pickups only while its clock can still be beaten.
    bool counting(const Trial& trial)
    {
      return trial.stock >= 0 || trial.custom == track::riding || trial.custom == track::racing;
    }

    // Fills a holder for each crystal gained this step and words the feedback. A boost taken in
    // the same step has the last word, as on the original display.
    std::string report(Trial& trial, int crystals, int boosts)
    {
      const bool prizes = trial.stock >= 0; // an authored course never pays
      std::string text;
      for (; crystals < trial.crystals; ++crystals)
      {
        text = prizes ? "Blue crystal  |  +10 gold at the finish" : "Blue crystal";
        if (const int slot = std::countr_one(unsigned(trial.held)); slot < holders)
        {
          trial.held |= 1 << slot;
          text += std::format("  |  {} to boost", slot + 1);
        }
      }
      if (boosts < trial.boosts)
        text = prizes ? "Speed boost  |  +5 gold at the finish" : "Speed boost";
      return text;
    }
  }

  // Called after movement, before the caller stores the new Trial::previous. An empty previous
  // marks a discontinuity (start, recovery): triggers then settle on the spot and nothing is swept.
  void Session::pickups_tick()
  {
    struct Hit
    {
      float at;
      Pickup* pickup;
    };
    std::vector<Hit> hits;
    const Vec3 to = rider.position, from = trial.previous.value_or(to);
    for (Pickup& pickup : trial.course.pickups)
    {
      const float reach = is_crystal(pickup) ? crystal_reach : boost_reach;
      const Sweep sweep = sweep_sphere(from, to, trigger_centre(pickup), reach, pickup.inside);
      pickup.inside = sweep.inside;
      if (sweep.entered && !spent(pickup, now))
        hits.push_back({sweep.enter, &pickup});
    }
    if (hits.empty())
      return;

    std::ranges::stable_sort(hits, {}, &Hit::at);
    const int crystals = trial.crystals, boosts = trial.boosts;
    const bool counted = counting(trial);
    for (const Hit& hit : hits)
    {
      hit.pickup->taken = now;
      if (is_crystal(*hit.pickup))
      {
        trial.crystals += counted;
        if (sound)
          audio.play("effects/gotcrystal");
      }
      else
      {
        trial.boosts += counted;
        boost();
      }
    }
    if (std::string text = report(trial, crystals, boosts); !text.empty())
      notify(std::move(text));
  }

  void Session::pickup_frame(Frame& frame) const
  {
    if (!in_trial())
      return;
    frame.held = trial.held;
    // An authored course keeps its plan while parked, but its pickups leave the world.
    if (trial.custom == track::parked || trial.custom == track::results)
      return;
    for (const Pickup& pickup : trial.course.pickups)
      is_crystal(pickup) ? show_crystal(frame.actors, pickup, now) : show_boost(frame.actors, pickup, now);
  }

  // The original crystalhandler: spend a held crystal for a boost.
  std::string Session::spend(int slot)
  {
    if (!in_trial())
      return "Crystals can be used during a race.";
    // An authored course holds its pilot outside a run; a stock race answers for its own lock.
    const bool halted = trial.custom ? trial.custom == track::parked || trial.custom >= track::finished : locked();
    if (halted || transforming() || (rider.vehicle != "bike" && rider.vehicle != "plane"))
      return "The skyride is not ready to boost.";
    if (slot < 0 || slot >= holders || !(trial.held >> slot & 1))
      return std::format("Crystal holder {} is empty.", slot + 1);
    trial.held &= ~(1 << slot);
    boost();
    return {};
  }
}
