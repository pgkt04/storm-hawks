#pragma once

#include "integer/machine.hpp"

namespace whole {
struct Client;
class Frame;

namespace ctor_pair {
namespace detail {
using pcode::u32;
using pcode::integer::Machine;
using pcode::integer::Word;

// A host record, not a guest address or permission to transfer control.
struct Stamp {
    const Machine* issuer{};
    Word epoch{}, steps{}, calls{};
    u32 sp{}, origin{};
};

constexpr bool retained(const Stamp& issued, const Stamp& current, Word distance) noexcept {
    return issued.issuer && issued.issuer == current.issuer && issued.epoch == current.epoch &&
           issued.steps >= distance && issued.steps - distance == current.steps &&
           issued.calls == current.calls && issued.sp == current.sp &&
           issued.origin && issued.origin == current.origin;
}

inline Stamp observe(const Machine& m, u32 sp, u32 origin) noexcept {
    return {&m, m.ram.snapshot_epoch(), m.remaining, m.policy.remaining(), sp, origin};
}
} // namespace detail

class Receipt {
    detail::Stamp issued_{};
    explicit Receipt(detail::Stamp stamp) noexcept : issued_(stamp) {}
    friend Receipt retired_first(const Client&, const Frame&) noexcept;
public:
    Receipt() = default;
    [[nodiscard]] bool matches(const detail::Machine& m, pcode::u32 sp, pcode::u32 origin) const noexcept {
        // ADD, CMP, JZ, ten writes, JMP, PUSH, publication. No CALL or RET.
        return detail::retained(issued_, detail::observe(m, sp, origin), 16);
    }
};
} // namespace ctor_pair
} // namespace whole
