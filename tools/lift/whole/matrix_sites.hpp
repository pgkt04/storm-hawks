#pragma once

#include "service.hpp"

// Exact pre-E8 ESP displacements, joined with the approved call identities.
// 77979a6cfa862ec8c6a88ece727e24ae5cec34678508c8e29980dd7871096230
namespace whole::matrix_detail {
struct Rule { u32 pc; Service service; u32 out_delta = 0, in_delta = 0; };
inline constexpr Rule rules[] = {
    {0x49facbu, Service::matrix_translation, 0x20u, 0x0u},
    {0x502cb1u, Service::matrix_translation, 0x20u, 0x0u},
    {0x528771u, Service::matrix_translation, 0x20u, 0x0u},
    {0x528f2bu, Service::matrix_scaling, 0xa0u, 0x0u},
    {0x528fbeu, Service::matrix_translation, 0x60u, 0x0u},
    {0x5b42e6u, Service::matrix_scaling, 0x60u, 0x0u},
    {0x5e89e8u, Service::matrix_transpose, 0x58u, 0x58u},
    {0x60dd8bu, Service::matrix_transpose, 0x18u, 0x18u},
};
} // namespace whole::matrix_detail
