#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

namespace sky
{
  // CPython's random.Random for a 32-bit seed: MT19937 through init_by_array and 53-bit draws.
  // Shop stock depends on the exact sequence.
  class ShopRandom
  {
  public:
    constexpr explicit ShopRandom(uint32_t seed)
    {
      m_state[0] = 19650218;
      for (uint32_t i = 1; i < size; ++i)
        m_state[i] = 1812433253u * mixed(i) + i;

      uint32_t i = 1;
      const auto advance = [&]
      {
        if (++i == size)
        {
          m_state[0] = m_state[size - 1];
          i = 1;
        }
      };
      for (uint32_t round = 0; round < size; ++round, advance())
        m_state[i] = (m_state[i] ^ mixed(i) * 1664525u) + seed;
      for (uint32_t round = 1; round < size; ++round, advance())
        m_state[i] = (m_state[i] ^ mixed(i) * 1566083941u) - i;
      m_state[0] = 0x80000000u;
    }

    // int(random() * count)
    constexpr size_t below(size_t count)
    {
      const uint32_t high = word() >> 5;
      const uint32_t low = word() >> 6;
      return static_cast<size_t>((high * 67108864.0 + low) / 9007199254740992.0 * static_cast<double>(count));
    }

  private:
    static constexpr uint32_t size = 624, middle = 397;

    constexpr uint32_t mixed(uint32_t i) const
    {
      return m_state[i - 1] ^ m_state[i - 1] >> 30;
    }

    // Each word is regenerated just before it is drawn.
    constexpr uint32_t word()
    {
      const uint32_t joined = (m_state[m_next] & 0x80000000u) | (m_state[(m_next + 1) % size] & 0x7fffffffu);
      uint32_t y = m_state[(m_next + middle) % size] ^ joined >> 1 ^ (joined & 1 ? 0x9908b0dfu : 0u);
      m_state[m_next] = y;
      m_next = (m_next + 1) % size;
      y ^= y >> 11;
      y ^= y << 7 & 0x9d2c5680u;
      y ^= y << 15 & 0xefc60000u;
      return y ^ y >> 18;
    }

    std::array<uint32_t, size> m_state{};
    uint32_t m_next = 0;
  };
}
