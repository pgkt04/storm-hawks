#pragma once
#include "service.hpp"

// Pre-E8 ESP-relative operand placements from the independently reviewed
// caller list. No heap-origin or vector-normal caller is authorized.
namespace whole::product_detail {
struct Rule { u32 pc; Service service; u32 out_delta, left_delta, right_delta; };
inline constexpr Rule rules[] = {
    {0x50cd7fu, Service::matrix_product, 0x60u, 0x60u, 0xa0u},
    {0x50cd94u, Service::matrix_product, 0x60u, 0x60u, 0x120u},
    {0x5693a1u, Service::matrix_product, 0x50u, 0x50u, 0x90u},
};
} // namespace whole::product_detail
