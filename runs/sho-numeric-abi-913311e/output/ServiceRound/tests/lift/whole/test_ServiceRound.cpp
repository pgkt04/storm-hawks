// Pure numeric boundary checks. Synthetic frames only; no call table, guest
// block, x87 instruction, host math library or host floating-point values.
#include "numeric_returns.hpp"

#include <array>
#include <cinttypes>
#include <cstdio>
#include <cstdlib>
#include <optional>
#include <string_view>

namespace {
using namespace whole;
using U = std::uint64_t;
constexpr U sign = U{1} << 63, half = U{1} << 51, mask = (U{1} << 52) - 1;
constexpr u32 pc = 0x1900, low = 0x12000, sp = low + 0x400;
constexpr Site setup{pc, 1, Site::whole_instruction};
constexpr Service down = Service::floor_value, up = Service::ceil_value;

[[noreturn]] void fail(int line, U bits, const char* why) {
    std::fprintf(stderr, "ServiceRound:%d input=%016" PRIx64 " %s\n", line, bits, why);
    std::abort();
}
#define CHECK(expr, input) do { if (!(expr)) fail(__LINE__, input, #expr); } while (false)

struct Fixture : Client {
    Fixture() : Client({}, 0x1000, 0x2000, low, low + 4096, 100) {
        stack = {low, low + 4096};
        CHECK(ram.map_page(setup, low, GuestMemory::Rights::read_write) == Status::ok, 0);
        Step seed(*this, setup.va, setup.length);
        seed.put(esp, 4, sp);
        seed.retire();
    }
    void status(u16 sw, u32 csr) {
        X87Unit::Image i{};
        i.cw = 0x027f;  // double precision, nearest-even, all exceptions masked
        i.sw = sw;
        CHECK(x87.restore(i) == Status::ok, 0);
        mxcsr = csr;
    }
    void operand(U bits) { CHECK(ram.store(setup, sp, bits) == Status::ok, bits); }
    std::optional<F80> numeric(Service service, U bits) {
        const u8 length = service == down ? 5 : 6;
        Frame frame(*this, environment, {pc, length, Site::whole_instruction});
        try {
            const F80 value = numeric_returns::prepare(frame, service, *this);
            CHECK(!frame.has_result() && !frame.has_high_result(), bits);
            return value;
        } catch (const Blocked& b) {
            CHECK(b.site == pc && !frame.has_result() && !frame.has_high_result(), bits);
            return std::nullopt;
        }
    }
};

struct Ext { unsigned se; U sig; };
Ext fields(const F80& x) {
    U value = 0;
    for (unsigned i = 8; i != 0; --i) value = (value << 8) | x.bytes[i - 1];
    return {unsigned(x.bytes[8]) + 256u * x.bytes[9], value};
}

// A common, EXACT fixed-point lattice for binary64 and its integral results.
// 17 fractional limbs reach below 2^-1074; 17 integer limbs also fit
// max_binary64 + 1. Big-endian limbs make array ordering numerical. This
// checks the defining inequalities, never calls a rounding/widening helper.
constexpr int fractional_words = 17;
using Magnitude = std::array<U, 34>;
Magnitude dyadic(U coefficient, int power) {
    Magnitude v{};
    const int shift = 64 * fractional_words + power;
    CHECK(shift >= 0 && shift / 64 < int(v.size()) - 1, coefficient);
    const unsigned i = unsigned(v.size() - 1) - unsigned(shift / 64);
    const unsigned n = unsigned(shift % 64);
    v[i] = coefficient << n;
    if (n) v[i - 1] = coefficient >> (64 - n);
    return v;
}
Magnitude plus_one(Magnitude v) {
    // Increment 2^0, not the least significant fractional digit.
    for (unsigned i = unsigned(v.size()) - fractional_words; i != 0; --i)
        if (++v[i - 1] != 0) return v;
    fail(__LINE__, 0, "fixed-point test lattice overflow");
}

void certify(U input, Service direction, const F80& answer) {
    const unsigned e = unsigned((input >> 52) & 0x7ffu);
    const U payload = input & mask;
    CHECK(e < 0x7ff && (e || !payload), input);
    const bool negative = (input & sign) != 0;
    const Magnitude x = dyadic(e ? (mask + 1) | payload : 0, (e ? int(e) : 1) - 1023 - 52);
    const auto [se, sig] = fields(answer);
    CHECK((se >> 15) == unsigned(negative), input); // includes ceil(-tiny) and -0
    const unsigned biased = se & 0x7fffu;
    const int top = int(biased) - 16383;
    CHECK((!biased && !sig) || ((sig & sign) && top >= 0 && top <= 1023), input);
    const Magnitude y = dyadic(sig, sig ? top - 63 : 0);
    for (unsigned i = unsigned(y.size()) - fractional_words; i < y.size(); ++i)
        CHECK(y[i] == 0, input);  // falsely returning x itself might meet a one-sided bound
    // For negative values floor increases the magnitude and ceil decreases it.
    const bool smaller = (direction == down) != negative;
    CHECK(smaller ? y <= x && x < plus_one(y) : x <= y && y < plus_one(x), input);
}

void print_value(const std::optional<F80>& v) {
    if (!v) { std::fputs(" -", stdout); return; }
    const auto [se, sig] = fields(*v);
    std::printf(" %04x%016" PRIx64, se, sig);
}

void all_exponents(Fixture& m, bool emit) {
    constexpr U fractions[]{0, 1, half - 1, half, half + 1, 0x5a120003570afull, mask - 1, mask};
    // Even an existing denormal flag AND precision flag cannot admit a subnormal.
    m.status(0x22, 0x1fa2);
    const auto before = m.remaining;
    if (emit) std::puts("binary64 floor_ext80 ceil_ext80");
    for (unsigned exp = 0; exp <= 0x7ff; ++exp) {
        for (U fraction : fractions) {
            for (U s : {U{0}, sign}) {
                const U bits = s | (U{exp} << 52) | fraction;
                const bool allowed = exp < 0x7ff && (exp || !fraction);
                m.operand(bits);
                if (emit) std::printf("%016" PRIx64, bits);
                for (const auto direction : {down, up}) {
                    const auto value = m.numeric(direction, bits);
                    CHECK(value.has_value() == allowed, bits);
                    if (value) certify(bits, direction, *value);
                    if (emit) print_value(value);
                }
                if (emit) std::putchar('\n');
            }
        }
    }
    CHECK(m.remaining == before && m.mxcsr == 0x1fa2 && m.x87.snapshot().sw == 0x22, 0);
}

void sticky_matrix(Fixture& m) {
    for (const unsigned sw : {0u, 0x20u}) for (const u32 mxpe : {0u, 0x20u}) {
        m.status(u16(sw), 0x1f80u | mxpe);
        for (const U magnitude : {U{0}, U{0x3ff0000000000000}, U{0x7fefffffffffffff},
                                  U{0x0010000000000000}, U{0x3fefffffffffffff}, U{0x3ff0000000000001},
                                  U{0x432fffffffffffff}, U{0x4330000000000000}}) {
            const bool fractional = magnitude == 0x0010000000000000 || magnitude == 0x3fefffffffffffff ||
                                    magnitude == 0x3ff0000000000001 || magnitude == 0x432fffffffffffff;
            for (U s : {U{0}, sign}) {
                const U bits = magnitude | s;
                m.operand(bits);
                for (const auto direction : {down, up}) {
                    const auto value = m.numeric(direction, bits);
                    CHECK(value.has_value() == (!fractional || (sw && mxpe)), bits);
                    if (value) certify(bits, direction, *value);
                    CHECK(m.mxcsr == (0x1f80u | mxpe) && m.x87.snapshot().sw == sw, bits);
                }
            }
        }
    }
}

void constants(Fixture& m, bool emit) {
    m.status(0, 0x1f80);
    m.operand(0x7ff0000000000001ull); // poison value; these are zero-argument returns
    for (const auto id : {Service::limits_max, Service::limits_epsilon}) {
        const auto value = m.numeric(id, 0);
        CHECK(value.has_value(), 0);
        const auto [se, sig] = fields(*value);
        // (2^24 - 1) * 2^104 and 2^-23, respectively; not binary64 limits.
        CHECK(se == (id == Service::limits_max ? 0x407eu : 0x3fe8u), 0);
        CHECK(sig == (id == Service::limits_max ? 0xffffff0000000000ull : sign), 0);
        if (emit) {
            std::fputs(id == Service::limits_max ? "limits_max" : "limits_epsilon", stdout);
            print_value(value);
            std::putchar('\n');
        }
    }
}
} // namespace

int main(int argc, char** argv) {
    const bool emit = argc == 2 && std::string_view(argv[1]) == "--emit";
    if (!emit && argc != 1) return 2;
    Fixture m;
    all_exponents(m, emit);
    sticky_matrix(m);
    constants(m, emit);
}
