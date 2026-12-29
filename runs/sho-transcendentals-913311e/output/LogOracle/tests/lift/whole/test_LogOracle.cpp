#include "fp_log.hpp"

#include <cstdint>
#include <cstdio>
#include <initializer_list>

namespace {
using pcode::F80;
using pcode::Status;
enum class Op { exp2m1, ylog2x };
struct Bits { std::uint16_t se; std::uint64_t sig; };
struct Case { Op op; const char* name; Bits y, x, result; bool pe, inc; };
constexpr Case cases[] = {
#include "log_oracle_vectors.inc"
};

// Specify the external 10-byte encoding; do not use production packing/rounding.
F80 encode(Bits v) {
    F80 r{};
    for (unsigned i = 0; i < 8; ++i)
        r.bytes[i] = static_cast<std::uint8_t>(v.sig >> (8*i));
    r.bytes[8] = static_cast<std::uint8_t>(v.se);
    r.bytes[9] = static_cast<std::uint8_t>(v.se >> 8);
    return r;
}

Status invoke(Op op, Bits y, Bits x, F80& out, bool& pe, bool& inc) {
    if (op == Op::exp2m1) return pcode::fp_f2xm1_rne(encode(x), out, pe, inc);
    return pcode::fp_y_log2_x_rne(encode(y), encode(x), out, pe, inc);
}

bool accepts(const Case& c) {
    F80 out{};
    out.bytes.fill(0x5a);
    bool pe = !c.pe, inc = !c.inc;
    if (invoke(c.op, c.y, c.x, out, pe, inc) == Status::ok &&
        out.bytes == encode(c.result).bytes && pe == c.pe && inc == c.inc) return true;
    std::fprintf(stderr, "%s %s: wrong status, binary80 encoding, PE or magnitude increment\n",
                 c.op == Op::exp2m1 ? "F2XM1" : "FYL2X", c.name);
    return false;
}

constexpr std::uint64_t unit = std::uint64_t{1} << 63;
constexpr Bits zero{0,0}, one{0x3fff,unit}, four{0x4001,unit}, least{1,unit};
struct Reject { Op op; const char* name; Bits y, x; };
constexpr Reject rejects[] = {
    {Op::exp2m1, "outside positive endpoint", zero, {0x3fff,unit+1}},
    {Op::exp2m1, "outside negative endpoint", zero, {0xbfff,unit+1}},
    {Op::exp2m1, "outcome smaller than least normal", zero, least},
    {Op::exp2m1, "subnormal", zero, {0x0000,1}},
    {Op::exp2m1, "pseudo-denormal", zero, {0x8000,unit}},
    {Op::exp2m1, "unnormal", zero, {0x3fff,0}},
    {Op::exp2m1, "negative infinity", zero, {0xffff,unit}},
    {Op::ylog2x, "positive zero x", one, zero},
    {Op::ylog2x, "negative zero x and zero y", zero, {0x8000,0}},
    {Op::ylog2x, "negative normal x and zero y", zero, {0xbfff,unit}},
    {Op::ylog2x, "unnormal x and zero y", zero, {0x3fff,unit-1}},
    {Op::ylog2x, "infinite x and zero y", zero, {0x7fff,unit}},
    {Op::ylog2x, "NaN y and x exactly one", {0x7fff,unit+1}, one},
    {Op::ylog2x, "pseudo-denormal y and x exactly one", {0x0000,unit}, one},
    {Op::ylog2x, "subnormal y and unit log", {0x0000,1}, {0x4000,unit}},
    {Op::ylog2x, "overflow after scaling", {0x7ffe,~std::uint64_t{0}}, four},
    {Op::ylog2x, "tiny after scaling", least, {0x3fff,unit+1}},
    // Would round into the normal range: profile rejects tininess before rounding.
    {Op::ylog2x, "tiny neighbor of least normal", {1,0xdad144183fa5193dULL}, {0x3fff,0xc000000000000000ULL}},
};

bool refuses(const Reject& c) {
    for (bool seed : {false, true}) {
        F80 sentinel{};
        sentinel.bytes.fill(seed ? 0x96 : 0x69);
        F80 out = sentinel;
        bool pe = seed, inc = !seed;
        if (invoke(c.op, c.y, c.x, out, pe, inc) == Status::ok ||
            out.bytes != sentinel.bytes || pe != seed || inc == seed) {
            std::fprintf(stderr, "%s: expected refusal with all outputs unchanged\n", c.name);
            return false;
        }
    }
    return true;
}
} // namespace

int main() {
    for (const auto& c : cases) if (!accepts(c)) return 1;
    for (const auto& c : rejects) if (!refuses(c)) return 1;
    return 0;
}
