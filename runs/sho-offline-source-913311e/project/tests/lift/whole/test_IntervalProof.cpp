// Synthetic rational interval certificates; see tests/test_interval_proof.py.
#include "fp_bounds.hpp"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <source_location>

namespace {
using namespace pcode::fp_bound;
using pcode::F80;
using pcode::Status;
using Word = std::uint64_t;
using At = std::source_location;
constexpr Word high = Word{1} << 63;

void require(bool condition, const char* what, At where) {
    if (!condition) {
        std::fprintf(stderr, "%s:%u: %s\n", where.file_name(), unsigned(where.line()), what);
        std::abort();
    }
}

Range normal(Word sig, int exponent) {
    return from({sig, 0x3fff + exponent, false});
}

// Exact probes for arbitrary lattice points, without using private limbs,
// multiplication or division. Insert a temporary normalization bit if needed.
Range limb(Word part, int exponent) {
    if (!part) return integer(0);
    const auto tagged = normal(part | high, exponent);
    return (part & high) ? tagged : tagged - normal(high, exponent);
}
Range q(Word h, Word m = 0, Word l = 0) {
    return limb(h, 31) + limb(m, -33) + limb(l, -97);
}

struct Result {
    unsigned se;
    Word sig;
    bool pe, up;
    Status status = Status::ok;
};
constexpr Result hold{0, 0, false, false, pcode::fp_arith_detail::unsupported};

F80 bytes(unsigned se, Word sig) {
    F80 x{};
    for (unsigned i = 0; i < 8; ++i) x.bytes[i] = static_cast<std::uint8_t>(sig >> (8*i));
    x.bytes[8] = static_cast<std::uint8_t>(se);
    x.bytes[9] = static_cast<std::uint8_t>(se >> 8);
    return x;
}
void rounded(const Range& x, int shift, Result want, At at) {
    const auto guard = bytes(0xc4aa, 0xd70aa5c3af514082ull);
    for (bool flag : {false, true}) {
        F80 out = guard;
        bool pe = flag, up = !flag;
        const auto status = round(x, shift, false, out, pe, up);
        require(status == want.status, "wrong certification decision", at);
        if (status != Status::ok) {
            require(out.bytes == guard.bytes && pe == flag && up == !flag, "non-atomic refusal", at);
        } else {
            require(out.bytes == bytes(want.se, want.sig).bytes, "wrong binary80 bytes", at);
            require(pe == want.pe && up == want.up, "wrong PE or magnitude increment", at);
        }
    }
}

Range bounds(const Range& x, const Range& lo, const Range& hi, Result want,
             int shift = 0, At at = At::current()) {
    require(valid(x) && le(lo, lo) && le(hi, hi), "invalid range or non-point probe", at);
    // le tests non-strict separation; !lt then rules out any positive gap.
    require(le(lo, x) && !lt(lo, x), "incorrect lower endpoint", at);
    require(le(x, hi) && !lt(x, hi), "incorrect upper endpoint", at);
    rounded(x, shift, want, at);
    return x;
}
Range point(const Range& x, const Range& ref, Result want, int shift = 0, At at = At::current()) {
    return bounds(x, ref, ref, want, shift, at);
}
void rejected(const Range& x, At at = At::current()) {
    require(!valid(x), "accepted an undefined or unbounded operation", at);
    rounded(x, 0, hold, at);
}
}  // namespace

int main() {
#include "interval_vectors.inc"
}
