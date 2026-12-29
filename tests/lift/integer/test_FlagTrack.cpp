#include "flag_state.hpp"

namespace {
using pcode::integer::FlagState;

constexpr unsigned cf = 0x200, pf = 0x202, af = 0x204, zf = 0x206;
constexpr unsigned sf = 0x207, df = 0x20a, of = 0x20b;
constexpr unsigned flags[] = {cf, pf, af, zf, sf, 0x208, 0x209, df, of,
                              0x20d, 0x211, 0x212, 0x213, 0x214};
constexpr unsigned unsupported[] = {0, 0x1ff, 0x201, 0x203, 0x205, 0x20c,
                                    0x20e, 0x20f, 0x210, 0x215, 0x220,
                                    0x280, 0x284, 0x10206, ~0u};

constexpr bool isolated_flags() {
    FlagState all;
    for (unsigned flag : flags) {
        FlagState one;
        if (one.defined(flag)) return false;
        one.define(flag);
        one.define(flag);
        for (unsigned other : flags) {
            if (one.defined(other) != (flag == other)) return false;
        }
        all.define(flag);
    }
    for (unsigned flag : flags) {
        auto path = all;
        path.invalidate(flag);
        path.invalidate(flag);
        for (unsigned other : flags) {
            if (!all.defined(other) || path.defined(other) != (flag != other)) return false;
        }
    }
    FlagState none;
    for (unsigned offset : unsupported) {
        none.define(offset);
        if (none.defined(offset) || all.defined(offset)) return false;
        all.invalidate(offset);
    }
    for (unsigned flag : flags) {
        if (none.defined(flag) || !all.defined(flag)) return false;
    }
    return true;
}

// Synthetic condition consumers: validate every source before Boolean
// evaluation. An unknown condition is neither taken nor fallthrough.
enum class Edge { unknown, taken, fallthrough };
struct Inputs {
    FlagState known;
    bool carry = false, zero = false, sign = false, overflow = false;

    constexpr Edge unsigned_le() const {
        if (!known.defined(cf) || !known.defined(zf)) return Edge::unknown;
        return (carry || zero) ? Edge::taken : Edge::fallthrough;
    }
    constexpr Edge signed_le() const {
        if (!known.defined(zf) || !known.defined(sf) || !known.defined(of)) return Edge::unknown;
        return (zero || sign != overflow) ? Edge::taken : Edge::fallthrough;
    }
};

constexpr bool conditional_chain() {
    Inputs in;
    if (in.unsigned_le() != Edge::unknown || in.signed_le() != Edge::unknown) return false;
    in.carry = true;
    in.known.define(cf);
    if (in.unsigned_le() != Edge::unknown) return false; // still missing ZF
    in.known.define(zf); // a defined false is not unknown
    if (in.unsigned_le() != Edge::taken || in.signed_le() != Edge::unknown) return false;
    in.sign = true;
    in.known.define(sf);
    in.known.define(of);
    if (in.signed_le() != Edge::taken) return false;
    in.overflow = true;
    if (in.signed_le() != Edge::fallthrough) return false;

    // Only OF becomes undefined. A true ZF must not hide that missing input.
    in.zero = true;
    in.known.invalidate(of);
    if (in.signed_le() != Edge::unknown || in.unsigned_le() != Edge::taken) return false;
    in.known.define(of);
    in.known.invalidate(cf);
    if (in.signed_le() != Edge::taken || in.unsigned_le() != Edge::unknown) return false;

    // Replace CF and OF; discard stale results left in unrelated bytes.
    in.carry = false;
    in.known.define(cf);
    in.known.define(of);
    in.known.invalidate(zf);
    in.known.invalidate(sf);
    if (in.unsigned_le() != Edge::unknown || in.signed_le() != Edge::unknown) return false;
    in.zero = false;
    in.known.define(zf);
    if (in.unsigned_le() != Edge::fallthrough || in.signed_le() != Edge::unknown) return false;
    in.known.define(sf);
    return in.signed_le() == Edge::fallthrough;
}
} // namespace

int main() {
    if (!isolated_flags()) return 1;
    return conditional_chain() ? 0 : 2;
}
