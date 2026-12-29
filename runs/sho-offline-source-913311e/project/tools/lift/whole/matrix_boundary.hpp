#pragma once

#include "matrix_frame.hpp"
#include "matrix_wire.hpp"
#include "matrix_sites.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <span>

namespace whole::matrix_detail {

using matrix_frame::word;
inline constexpr u32 bytes = sizeof(matrix_wire::Matrix);
static_assert(bytes == 64);

constexpr u32 argument_bytes(Service service) noexcept {
    switch (service) {
    case Service::matrix_translation:
    case Service::matrix_scaling: return 4 * word;
    case Service::matrix_transpose: return 2 * word;
    default: return 0;
    }
}

constexpr bool partial_overlap(u32 a, u32 b) noexcept {
    return a != b && Word{a} < Word{b} + bytes && Word{b} < Word{a} + bytes;
}

constexpr bool canonical(std::span<const Rule> rows) noexcept {
    u32 previous = 0;
    for (const auto& row : rows) {
        const u32 args = argument_bytes(row.service);
        if (row.pc <= previous || row.pc > UINT32_MAX - 5 || !args ||
            (row.in_delta && row.service != Service::matrix_transpose) ||
            (row.in_delta && row.out_delta && partial_overlap(row.in_delta, row.out_delta))) return false;
        for (const auto delta : {row.out_delta, row.in_delta})
            if (delta && (delta % word || delta < args || Word{delta} + bytes > command_page)) return false;
        previous = row.pc;
    }
    return true;
}
static_assert(canonical(rules));

// Immutable canonical tables only: the frozen projection in production, or
// independent, invented metadata in direct tests. No slot or pointer grants.
inline void apply(Client& m, Frame& f, Service service, std::span<const Rule> permits) {
    const auto site = f.site;
    matrix_frame::require_issuer(m, f);
    const auto row = std::ranges::lower_bound(permits, site.va, {}, &Rule::pc);
    const u32 args = argument_bytes(service);
    if (!args || row == permits.end() || row->pc != site.va || row->service != service)
        f.reject("unapproved matrix site or service");

    // A positive delta is an independently proved local relative to the
    // original E8 ESP. Check the complete interval, not just the arguments.
    const u32 last = std::max(row->out_delta, row->in_delta);
    const Word extent = last ? Word{last} + bytes : args;
    matrix_frame::require_live(m, f, extent);
    const u32 destination = f.arg(0);
    matrix_frame::require_operand(f, destination, row->out_delta, args, bytes);
    matrix_wire::Matrix staged;
    if (service == Service::matrix_transpose) {
        const u32 source = f.arg(1);
        matrix_frame::require_operand(f, source, row->in_delta, args, bytes);
        if (partial_overlap(destination, source)) f.reject("partial matrix alias");
        for (u32 i = 0; i < staged.size(); ++i) staged[i] = f.get32(source + i * word);
        if (!matrix_wire::transpose(staged, staged)) f.reject("unsupported matrix input");
    } else {
        const u32 x = f.arg(1), y = f.arg(2), z = f.arg(3);
        if (!(service == Service::matrix_translation ? matrix_wire::translation(staged, x, y, z)
                                                    : matrix_wire::scaling(staged, x, y, z)))
            f.reject("unsupported matrix scalar");
    }

    // Last fallible action: store_bytes validates all pages before publishing.
    // No mapping or register changes. The enclosing stdcall finish has its
    // exact EAX-only result and an unchanged, preflighted pending return slot.
    f.write(destination, std::bit_cast<std::array<u8, bytes>>(staged));
    f.set_result(destination);
}
} // namespace whole::matrix_detail

namespace whole {
inline void matrix_boundary(Client& m, Frame& f, Service service) {
    matrix_detail::apply(m, f, service, matrix_detail::rules);
}
} // namespace whole
