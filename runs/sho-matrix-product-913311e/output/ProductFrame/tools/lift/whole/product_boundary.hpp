#pragma once

#include "matrix_frame.hpp"
#include "matrix_product.hpp"
#include "product_sites.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <span>

namespace whole::product_detail {

using matrix_frame::word;
inline constexpr u32 args = 3 * word, matrix_bytes = sizeof(matrix_wire::Matrix), vector_bytes = sizeof(matrix_wire::Vector);
static_assert(matrix_bytes == 64 && vector_bytes == 12);

constexpr u32 value_bytes(Service service) noexcept {
    switch (service) {
    case Service::matrix_product: return matrix_bytes;
    case Service::normal_product: return vector_bytes;
    default: return 0;
    }
}

constexpr Word local_end(u32 delta, u32 n) noexcept { return delta ? Word{delta} + n : 0; }

// In metadata, a zero delta leaves its heap address unknown. At run time
// require_operand has proved every address nonzero. Upper bounds never wrap.
constexpr bool compatible(u32 out, u32 left, u32 right, u32 n) noexcept {
    const auto overlap = [](u32 a, u32 na, u32 b, u32 nb) {
        return a && b && Word{a} < Word{b} + nb && Word{b} < Word{a} + na;
    };
    return !overlap(left, n, right, matrix_bytes) &&
           (out == left || !overlap(out, n, left, n)) &&
           ((n == matrix_bytes && out == right) || !overlap(out, n, right, matrix_bytes));
}

constexpr bool canonical(std::span<const Rule> rows) noexcept {
    u32 previous = 0;
    for (const auto& row : rows) {
        const u32 n = value_bytes(row.service);
        const auto valid = [](u32 d, u32 width) {
            return !d || (!(d % word) && d >= args && local_end(d, width) <= command_page);
        };
        if (row.pc <= previous || row.pc > UINT32_MAX - 5 || !n || !valid(row.out_delta, n) ||
            !valid(row.left_delta, n) || !valid(row.right_delta, matrix_bytes) ||
            !compatible(row.out_delta, row.left_delta, row.right_delta, n)) return false;
        previous = row.pc;
    }
    return true;
}
static_assert(canonical(rules));

// As in W32, permits is an immutable canonical table: frozen in production,
// invented in direct tests. A slot, service name or guest pointer alone is not a permit.
inline void apply(Client& m, Frame& f, Service service, std::span<const Rule> permits) {
    matrix_frame::require_issuer(m, f);
    const auto row = std::ranges::lower_bound(permits, f.site.va, {}, &Rule::pc);
    const u32 n = value_bytes(service);
    if (!n || row == permits.end() || row->pc != f.site.va || row->service != service)
        f.reject("unapproved product site or service");
    matrix_frame::require_live(m, f, std::max({Word{args}, local_end(row->out_delta, n),
        local_end(row->left_delta, n), local_end(row->right_delta, matrix_bytes)}));

    const u32 out = f.arg(0), left = f.arg(1), right = f.arg(2);
    matrix_frame::require_operand(f, out, row->out_delta, args, n);
    matrix_frame::require_operand(f, left, row->left_delta, args, n);
    matrix_frame::require_operand(f, right, row->right_delta, args, matrix_bytes);
    if (!compatible(out, left, right, n)) f.reject("unapproved product operand overlap");

    const auto load = [&](u32 address, auto& words) {
        for (u32 i = 0; i < words.size(); ++i) words[i] = f.get32(address + i * word);
    };
    matrix_wire::Matrix rhs;
    load(right, rhs);
    const auto finish = [&]<class Value>(const Value& staged, bool exact) {
        if (!exact) f.reject("unsupported product input");
        // store_bytes validates all pages before publishing. No fallible work
        // follows this store, including for either permitted in-place shape.
        f.write(out, std::bit_cast<std::array<u8, sizeof(Value)>>(staged));
    };
    if (service == Service::matrix_product) {
        matrix_wire::Matrix staged;
        load(left, staged);
        finish(staged, matrix_wire::multiply(staged, staged, rhs));
    } else {
        matrix_wire::Vector staged;
        load(left, staged);
        finish(staged, matrix_wire::transform_normal(staged, staged, rhs));
    }
    f.set_result(out);
}

} // namespace whole::product_detail

namespace whole {
inline void product_boundary(Client& m, Frame& f, Service service) {
    product_detail::apply(m, f, service, product_detail::rules);
}
} // namespace whole
