// Synthetic independent arithmetic controls only. There is no generated client code here.
#include "fp_arith.hpp"
#include "fp_status.hpp"
#include "int_ops.hpp"
#include "flags.hpp"
#include <array>
#include <cstdint>
#include <cstdio>

namespace {
using pcode::F80;
using pcode::Status;
using Word = std::uint64_t;

// Contrasting high-word witnesses; no game register state, addresses or immediates.
constexpr bool integer_signed_fit(pcode::u32 a, pcode::u32 b, Word literal_product,
                                  bool expect_overflow) {
    using namespace pcode;
    const Word product = int_mult(int_sext<Word>(a), int_sext<Word>(b));
    const auto low = subpiece<u32,0>(product), high = subpiece<u32,4>(product);
    Flags f;
    f.add<u32>(0x0fu,1u);  // Old AF was known and set; IMUL must not preserve its definedness.
    f.imul_from_halves(low,high);
    const auto known = static_cast<u16>(Flags::cf | Flags::of);
    return product == literal_product &&
           int_notequal(int_sext<Word>(low), product) == expect_overflow &&
           f.defined_mask() == known && f.read(known) == (expect_overflow ? known : 0) &&
           !f.read(Flags::af).has_value();
}
static_assert(integer_signed_fit(0xfffffffdu,7u,0xffffffffffffffebULL,false));
static_assert(integer_signed_fit(0x40000001u,2u,0x0000000080000002ULL,true));
struct Bits { std::uint16_t se; Word sig; };
struct Case { const char* name; char op; Bits a, b, expected; bool inexact, incremented; };
constexpr Word hi = Word{1} << 63;
constexpr Word ones = ~Word{0};
constexpr Bits one{0x3fff, hi};
constexpr std::array cases{
    Case{"exact_identity", '+', one, {0,0}, one, false,false},
    Case{"tie_same_result_as_identity", '+', one, {0x3fbf,hi}, one, true,false},
    Case{"above_tie_at_pc53", '+', one, {0x3fca,hi+1}, {0x3fff,hi+0x400}, true,false},
    Case{"below_one_tie", '+', one, {0xbfbe,hi}, one, true,true},
    Case{"below_one_sticky", '+', one, {0xbfbe,hi+1}, {0x3ffe,ones}, true,false},
    Case{"negative_below_binade", '+', {0xbfff,hi}, {0x3fbe,hi+1}, {0xbffe,ones}, true,false},
    Case{"carry_to_next_binade", '+', {0x3fff,ones}, {0x3fbf,hi}, {0x4000,hi}, true,true},
    Case{"multiply_even_tie", '*', {0x3fff,hi+0x80000000ULL}, {0x3fff,hi+0x80000000ULL},
         {0x3fff,hi+0x100000000ULL}, true,false},
    Case{"multiply_odd_tie", '*', {0x3fff,hi+0x80000000ULL}, {0x3fff,hi+0x180000000ULL},
         {0x3fff,hi+0x200000002ULL}, true,true},
    Case{"near_cancellation", '+', {0x4000,hi+1}, {0xbfff,ones}, {0x3fc1,0xc000000000000000ULL}, false,false},
    Case{"wide_gap_exactly_normal", '+', {0x5193,hi+3}, {0xae6b,ones}, {0x5193,hi+3}, true,true},
};

F80 raw(Bits x) {
    F80 r{};
    for (unsigned i = 0; i != 8; ++i)
        r.bytes[i] = static_cast<std::uint8_t>(x.sig >> (8*i));
    r.bytes[8] = static_cast<std::uint8_t>(x.se);
    r.bytes[9] = static_cast<std::uint8_t>(x.se >> 8);
    return r;
}
}

int main() {
    for (const auto& c : cases) {
        F80 scratch{};
        bool ix = !c.inexact, up = !c.incremented;
        const auto backend = c.op == '+' ? pcode::fp_add_rne(raw(c.a),raw(c.b),scratch,ix,up)
                                         : pcode::fp_mul_rne(raw(c.a),raw(c.b),scratch,ix,up);
        if (backend != Status::ok || ix != c.inexact || up != c.incremented ||
            scratch.bytes != raw(c.expected).bytes) {
            std::fprintf(stderr,"%s: wrong value or arithmetic facts\n",c.name);
            return 1;
        }
        // Stage verified facts, not only the rounded value. TOP=1 and C1 initially set.
        pcode::FpStatus fp;
        if (fp.restore(0x037f,0x0a00) != Status::ok || fp.begin() != Status::ok ||
            fp.admit_arithmetic_rne(backend,ix,up) != Status::ok || fp.status() != 0x0a00 ||
            fp.commit() != Status::ok || fp.status() != (0x0800 | (up?0x0200:0) | (ix?32:0))) {
            std::fprintf(stderr,"%s: masked PC64 status bridge\n",c.name);
            return 1;
        }
        // PC53 cannot in general re-round the already-rounded value. Only the RNE64 bridge
        // is tested here; a different exact-operand proof is a separate supported route.
        if (fp.restore(0x027f,0) != Status::ok || fp.begin() != Status::ok ||
            fp.admit_arithmetic_rne(backend,ix,up) == Status::ok || fp.commit() == Status::ok ||
            fp.status() != 0) return 1;
        fp.abort();
        if (ix && (fp.restore(0x035f,0) != Status::ok || fp.begin() != Status::ok ||
                   fp.admit_arithmetic_rne(backend,ix,up) == Status::ok ||
                   fp.commit() == Status::ok || fp.status() != 0)) return 1;
        // Both arithmetic methods take inputs by value, so the destination may alias either input.
        for (int place : {0,1}) {
            F80 a = raw(c.a), b = raw(c.b);
            F80& out = place == 0 ? a : b;
            Status s = c.op == '+' ? pcode::fp_add(a,b,out) : pcode::fp_mul(a,b,out);
            if (s != Status::ok || out.bytes != raw(c.expected).bytes) {
                std::fprintf(stderr, "%s, destination=%c, status=%u\n", c.name, place?'b':'a',
                             static_cast<unsigned>(s));
                return 1;
            }
        }
    }
    return 0;
}
