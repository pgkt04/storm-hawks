#include "x87_unit.hpp"

#include <cstdio>
#include <cstdlib>

namespace {
using namespace pcode;
using Unit = whole::X87Unit;
using Image = Unit::Image;
using Word = std::uint64_t;
using RC = FpStatus::Rounding;
constexpr Word j = Word{1} << 63, all = ~Word{};
constexpr Status ok = Status::ok;
constexpr Insn round_site{0x2300u, 2}, other{0x2350u, 2};  // Synthetic sites only.
#define CHECK(e) do { if (!(e)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #e); std::abort(); } } while (false)

F80 ext(u16 se, Word sig) {
    F80 v{};
    for (unsigned i = 0; i < 8; ++i) v.bytes[i] = static_cast<u8>(sig >> (8 * i));
    v.bytes[8] = static_cast<u8>(se);
    v.bytes[9] = static_cast<u8>(se >> 8);
    return v;
}

Image image(u16 cw, unsigned top, F80 x) {
    Image img{};
    img.cw = cw;
    img.sw = static_cast<u16>((top << 11) | 0x4501u);  // Other CC backing + sticky masked IE.
    img.known = FpStatus::conditions;
    img.occupied = static_cast<u8>(0x52u | (1u << top));
    img.fip = 0x2450u;
    for (unsigned i = 0; i < 8; ++i) img.physical[i] = ext(0x3fff, j + i);
    img.physical[top] = x;
    return img;
}

void check_image(const Unit& unit, const Image& expected) {
    const auto a = unit.snapshot();
    CHECK(a.cw == expected.cw && a.sw == expected.sw && a.known == expected.known);
    CHECK(a.fip == expected.fip && a.occupied == expected.occupied);
    for (unsigned i = 0; i < 8; ++i) CHECK(a.physical[i].bytes == expected.physical[i].bytes);
}

bool at(std::optional<Site> actual, Site wanted) {
    return actual && actual->length == wanted.length && actual->op == wanted.op && actual->va == wanted.va;
}

struct Vector { RC rc; u16 se; Word sig; u16 out_se; Word out_sig; bool pe, up; };
constexpr auto rn = RC::nearest_even, rd = RC::down, ru = RC::up, rz = RC::toward_zero;
constexpr Word five_halves = 0xa000000000000000ull, seven_halves = 0xe000000000000000ull;
constexpr Vector vectors[] = {
    {rd,0,0,0,0,false,false}, {ru,0x8000,0,0x8000,0,false,false},
    {rn,0x3ffd,all,0,0,true,false}, {rn,0x3ffe,j,0,0,true,false}, // just below, at, above 1/2
    {rn,0x3ffe,j+1,0x3fff,j,true,true}, {rn,0xbffe,j,0x8000,0,true,false},
    {ru,0xbffe,j+1,0x8000,0,true,false}, {rz,0xbffe,all,0x8000,0,true,false},
    {rd,0x8001,j,0xbfff,j,true,true}, {ru,0x0001,j,0x3fff,j,true,true},
    {rn,0x8001,j,0x8000,0,true,false},
    {rn,0x4000,five_halves-1,0x4000,j,true,false},
    {rn,0x4000,five_halves,0x4000,j,true,false}, // 2.5 has even lower neighbor
    {rn,0x4000,five_halves+1,0x4000,0xc000000000000000ull,true,true},
    {rn,0xc000,seven_halves,0xc001,j,true,true}, // -3.5 carries to -4, C1 increases magnitude
    {ru,0x4000,five_halves,0x4000,0xc000000000000000ull,true,true},
    {rd,0x4000,five_halves,0x4000,j,true,false},
    {ru,0xc000,five_halves,0xc000,j,true,false},
    {rd,0xc000,five_halves,0xc000,0xc000000000000000ull,true,true},
    {rz,0xc000,five_halves,0xc000,j,true,false},
    {rn,0x403d,all-2,0x403d,all-3,true,false}, // even tie at 2^63 - 1.5
    {rn,0x403d,all,0x403e,j,true,true}, // +2^63 is a valid extended result, not a signed m64
    {rn,0xc03d,all,0xc03e,j,true,true}, {rz,0xc03d,all,0xc03d,all-1,true,false},
    {rn,0x403e,j+1,0x403e,j+1,false,false}, // integral at PC24 despite nonzero last bit
    {rd,0xc03f,j+1,0xc03f,j+1,false,false},
    {rn,0x7ffe,all,0x7ffe,all,false,false}, {ru,0xfffe,all,0xfffe,all,false,false},
    {rz,0x7fff,j,0x7fff,j,false,false}, {rn,0xffff,j,0xffff,j,false,false},
};

void successes() {
    GuestMemory ram;
    Unit unit;
    auto host = unit.with_memory(ram);
    unsigned n = 0;
    for (const auto& v : vectors) for (const u16 pc : {0u, 0x200u, 0x300u}) {
        const unsigned top = (n++) & 7u;
        const u16 cw = static_cast<u16>(0x007fu | pc | (static_cast<u16>(v.rc) << 10));
        auto expected = image(cw, top, ext(v.se, v.sig));
        if (!v.up) expected.sw |= 0x0200u;  // C1 must change even if there is no remainder.
        if (!v.pe && (n & 1)) expected.cw &= static_cast<u16>(~32u);  // exact with PE unmasked
        else if (n & 2) expected.sw |= 32u; // sticky PE must survive exact results too
        if (n % 3) expected.known = 0;
        CHECK(unit.restore(expected) == ok && host.frndint(round_site, 0, 1) == ok);
        expected.fip = round_site.va;
        expected.physical[top] = ext(v.out_se, v.out_sig);
        expected.known = 0x0200u;
        expected.sw = static_cast<u16>((expected.sw & ~0x0200u) | (v.up ? 0x0200u : 0u) | (v.pe ? 32u : 0u));
        check_image(unit, expected);
        CHECK(at(unit.fip_site(), round_site.at(0)) && !ram.last_fault());
        u16 word = 0xd00d;
        CHECK(host.fnstsw(other, word) == FpStatus::unknown_condition && word == 0xd00d);
        check_image(unit, expected);
    }
}

void refusals() {
    GuestMemory ram;
    Unit unit;
    auto host = unit.with_memory(ram);
    constexpr u16 whole_op = Site::whole_instruction;
    CHECK(host.frndint(round_site, 0, 1) == FpStatus::bad_phase && !unit.initialized());
    CHECK(at(unit.last_fault_site(), round_site.at(whole_op)) && !unit.fip_site());
    const auto refused = [&](const Image& before, Status why, u16 op,
                             Insn insn = round_site, u16 fip = 0, u16 calc = 1) {
        CHECK(unit.restore(before) == ok);
        CHECK(host.frndint(insn, fip, calc) == why && !unit.fip_site());
        CHECK(at(unit.last_fault_site(), insn.at(op)) && !ram.last_fault());
        check_image(unit, before);
    };
    for (const auto& bad : {ext(0, 1), ext(0x8000, j-1), ext(0, j), ext(1, 0),
                            ext(0x4010, 7), ext(0x7fff, j+1), ext(0xffff, j | (j >> 1)),
                            ext(0x7fff, 0), ext(0xffff, 3)}) {
        auto img = image(0x037f, 7, bad);
        refused(img, fp_arith_detail::unsupported, 1);
        img.sw &= static_cast<u16>(~1u);
        img.cw &= static_cast<u16>(~3u);  // Also refuse without inventing #D / #I delivery.
        refused(img, fp_arith_detail::unsupported, 1);
    }
    auto img = image(0x037f, 7, ext(0xc000, five_halves));
    refused(img, FpStack::unsupported_shape, whole_op, {round_site.va, 3});
    refused(img, FpStack::unsupported_shape, whole_op, round_site, 1, 0);
    refused(img, FpStack::unsupported_shape, whole_op, round_site, 0, whole_op);
    img.occupied &= 0x7fu;
    refused(img, FpStack::stack_underflow, whole_op);
    img.cw &= static_cast<u16>(~1u); // Preexisting unmasked sticky takes priority over empty stack.
    img.sw |= 0x8080u;
    refused(img, FpStatus::pending_exception, whole_op);
    img = image(0x035f, 7, ext(0xc000, five_halves));
    CHECK(unit.restore(img) == ok && host.fabs(other, 0) == ok);
    const auto before = unit.snapshot();
    CHECK(host.frndint(round_site, 0, 1) == FpStatus::unsupported); // inexact, precision unmasked
    CHECK(at(unit.last_fault_site(), round_site.at(1)) && at(unit.fip_site(), other.at(0)));
    check_image(unit, before);
    auto dst = ext(0x0042, j + 5);
    bool pe = false, up = true;
    CHECK(fp_round_integral(ext(0x7ffe, all), static_cast<RC>(4), dst, pe, up) == fp_arith_detail::unsupported);
    CHECK(dst.bytes == ext(0x0042, j+5).bytes && !pe && up);
}

void integer_store_regression() {
    // Same RC rule; distinct destination spec. Failure must not publish its scratch PE/C1.
    Word dst = 77;
    bool pe = false, up = false;
    const auto edge = ext(0x403d, all);
    CHECK(fp_integer_store(edge, rn, dst, pe, up) == fp_arith_detail::overflow && dst == 77 && !pe && !up);
    CHECK(fp_integer_store(edge, rz, dst, pe, up) == ok && dst == j-1 && pe && !up);
    u32 narrow = 77;
    const auto neg = ext(0xc000, five_halves);
    CHECK(fp_integer_store(neg, rd, narrow, pe, up) == ok && narrow == 0xfffffffdu && pe && up);
    CHECK(fp_integer_store(neg, ru, narrow, pe, up) == ok && narrow == 0xfffffffeu && pe && !up);
}
}  // namespace

int main() {
    successes();
    refusals();
    integer_store_regression();
}
