#pragma once
#include <cstdint>
namespace whole::npos_guest {
struct Rule { std::uint32_t pc, slot, reg; };
inline constexpr Rule rules[] = {
    {0x100u,0x8a434cu,0u}, {0x105u,0x8a4258u,4u}, {0x10bu,0x8a434cu,8u},
};
}
