#pragma once
#include "session.hpp"

namespace sky::outfit
{
  // Slots below the bag are worn. Only the shirt slot is ever used.
  inline constexpr int shirt = 0, bag_begin = 16, bag_end = 256;

  std::string busy(const Session& session); // why gear cannot change hands now, or empty
  std::optional<int> free_slot(const std::map<int, Item>& inventory);
  Row describe(const Item& item);
}
