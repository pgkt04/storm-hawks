#pragma once
#include "rider.hpp"
#include <cstdint>
#include <memory>
#include <string>

namespace sky
{
  // People who live in the hub: walkers, bystanders, passing riders and the racers between races.
  class Townsfolk
  {
  public:
    void update(double now, double dt, const Collision& ground, const Rider& player);
    void frame(Frame& f) const;
    // Stops, turns to the player and speaks. False when that person cannot be reached.
    bool talk(uint32_t id, std::string line, double now);
    void reset();

  private:
    struct State;
    std::shared_ptr<State> m_state; // never shared: it lets a Session link without the town
  };

  // Something this person would say. turn counts conversations, so lines vary.
  std::string npc_line(uint32_t id, int turn);
}
