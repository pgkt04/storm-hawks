// Synthetic physical-ring and status transitions for the mathematical binary80 profile.
#include "x87_unit.hpp"

#include <cstdio>
#include <cstdlib>

namespace {
using namespace pcode;
using Unit = whole::X87Unit;
using Host = Unit::Host;
using Image = Unit::Image;
using Method = Status (Host::*)(Insn, u16, u16) noexcept;
using Word = std::uint64_t;
constexpr Word j = Word{1} << 63;
constexpr Insn here{0x1420, 2}, other{0x1450, 2};
constexpr auto ok = Status::ok;
constexpr u16 all = Site::whole_instruction;
#define CHECK(e) do { if (!(e)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #e); std::abort(); } } while (false)

F80 ext(u16 se, Word sig = j) {
    F80 v{};
    for (unsigned i = 0; i < 8; ++i) v.bytes[i] = static_cast<u8>(sig >> (8 * i));
    v.bytes[8] = static_cast<u8>(se);
    v.bytes[9] = static_cast<u8>(se >> 8);
    return v;
}

bool at(std::optional<Site> actual, Site wanted) {
    return actual && actual->va == wanted.va && actual->length == wanted.length && actual->op == wanted.op;
}

void check_image(const Unit& unit, const Image& expected) {
    const auto a = unit.snapshot();
    CHECK(a.cw == expected.cw && a.sw == expected.sw && a.known == expected.known);
    CHECK(a.fip == expected.fip && a.occupied == expected.occupied);
    for (unsigned i = 0; i < 8; ++i) CHECK(a.physical[i].bytes == expected.physical[i].bytes);
}

Image seed(unsigned t, F80 x, F80 y) {
    Image img{};
    img.cw = 0x037f;
    img.sw = static_cast<u16>((t << 11) | 0x4701u); // all CCs and masked sticky IE
    img.known = FpStatus::conditions;
    img.occupied = static_cast<u8>((0x55u | (1u << t) | (1u << ((t+1)&7))) & ~(1u << ((t+7)&7)));
    img.fip = 0x1310;
    for (unsigned i = 0; i < 8; ++i) img.physical[i].bytes.fill(static_cast<u8>(0xd0 + i));
    img.physical[t] = x;
    img.physical[(t + 1) & 7] = y;
    return img;
}

struct Fixture {
    GuestMemory ram;
    Unit unit;
    Host host = unit.with_memory(ram);

    void refuse(Method op, const Image& before, Status reason, u16 fault,
                Insn insn = here, u16 fip = 0, u16 calc = 1) {
        CHECK(unit.restore(before) == ok);
        CHECK((host.*op)(insn, fip, calc) == reason);
        CHECK(!unit.fip_site() && at(unit.last_fault_site(), insn.at(fault)) && !ram.last_fault());
        check_image(unit, before);
    }
    void success(Method op, const Image& before, Image expected) {
        CHECK(unit.restore(before) == ok && (host.*op)(here, 0, 1) == ok);
        CHECK(at(unit.fip_site(), here.at(0)) && !unit.last_fault_site() && !ram.last_fault());
        expected.fip = here.va;
        check_image(unit, expected);
        u16 word = 0xbeef;
        CHECK(host.fnstsw(other, word) == FpStatus::unknown_condition && word == 0xbeef);
        check_image(unit, expected);
    }
};

void completed() {
    Fixture f;
    const F80 one = ext(0x3fff), neg = ext(0xbfff), nz = ext(0x8000, 0);
    struct Vector { Method op; F80 x, y, result; bool pe, up; };
    const Vector cases[] = {
        // Truncate -1.5 even under directed RC. Retain the lowest significand bit at PC=24.
        {&Host::fscale, ext(0xbfff,j+1), ext(0xbfff,j+j/2), ext(0xbffe,j+1), false,false},
        {&Host::f2xm1, neg, {}, ext(0xbffe), false,false},
        {&Host::f2xm1, ext(0x3ffe), {}, ext(0x3ffd,0xd413cccfe7799211ull), true,false},
        {&Host::fyl2x, ext(0x4001), ext(0xbfff,j+3), ext(0xc000,j+3), false,false},
        // 3*(1+k*2^-63) is 1.5 or 4.5 ulps above 3. Ties go to even, including negative y.
        {&Host::fyl2x, ext(0x4002), ext(0xbfff,j+1), ext(0xc000,0xc000000000000002ull), true,true},
        {&Host::fyl2x, ext(0x4002), ext(0x3fff,j+3), ext(0x4000,0xc000000000000004ull), true,false},
        {&Host::fpatan, one, nz, nz, false,false},
        {&Host::fpatan, one, neg, ext(0xbffe,0xc90fdaa22168c235ull), true,true},
        {&Host::fsin, nz, {}, nz, false,false},
        {&Host::fsin, neg, {}, ext(0xbffe,0xd76aa47848677021ull), true,true},
        {&Host::fcos, nz, {}, one, false,false},
        {&Host::fcos, neg, {}, ext(0x3ffe,0x8a51407da8345c92ull), true,true},
        {&Host::fptan, nz, {}, nz, false,false},
        {&Host::fptan, neg, {}, ext(0xbfff,0xc75922e5f71d2dc5ull), true,false},
    };
    for (const auto& v : cases) for (unsigned t = 0; t < 8; ++t) for (unsigned pc : {0u, 0x200u, 0x300u}) {
        const bool pop = v.op == &Host::fyl2x || v.op == &Host::fpatan;
        const bool push = v.op == &Host::fptan;
        const bool trig = push || v.op == &Host::fsin || v.op == &Host::fcos;
        auto img = seed(t, v.x, v.y);
        const auto rc = v.op == &Host::fscale ? (t & 3u) << 10 : 0u;
        img.cw = static_cast<u16>(0x007fu | pc | rc);
        if (v.up) img.sw &= static_cast<u16>(~0x0200u);
        if (!pop && v.op != &Host::fscale) img.occupied &= static_cast<u8>(~(1u << ((t+1)&7)));
        if (v.pe) {
            auto unmasked = img;
            unmasked.cw &= static_cast<u16>(~32u);
            f.refuse(v.op, unmasked, FpStatus::unsupported, 1);
        } else if (t & 1u) img.cw &= static_cast<u16>(~32u);
        else img.sw |= 32u; // exact operations must not erase sticky PE
        auto want = img;
        const unsigned after = push ? ((t+7)&7) : pop ? ((t+1)&7) : t;
        want.known = static_cast<u16>(trig ? 0x0600 : 0x0200);
        want.sw = static_cast<u16>((img.sw & ~(0x3800u | want.known)) | (after << 11) |
                                   (v.pe ? 32u : 0u) | (v.up ? 0x0200u : 0u));
        want.physical[pop ? after : t] = v.result;
        if (pop) want.occupied &= static_cast<u8>(~(1u << t));
        if (push) {
            want.physical[after] = one;
            want.occupied |= static_cast<u8>(1u << after);
        }
        f.success(v.op, img, want);
    }
}

void incomplete() {
    Fixture f;
    for (auto op : {&Host::fsin, &Host::fcos, &Host::fptan}) {
        for (auto x : {ext(0x403e), ext(0xc03e), ext(0xfffe,~Word{})}) {
            auto img = seed(0, x, {});
            img.cw = 0x005f; // PM clear, PC=24
            img.sw &= static_cast<u16>(~0x0400u);
            auto want = img;
            want.sw |= 0x0400u;
            want.known = 0x0400;
            f.success(op, img, want); // no push and no guessed C1
        }
        // An unsupported numerical reduction below the architectural cutoff is NOT C2=1.
        f.refuse(op, seed(0, ext(0x403d,~Word{}), {}), fp_arith_detail::unsupported, 1);
        f.refuse(op, seed(0, ext(0x403e,j-1), {}), fp_arith_detail::unsupported, 1);
    }
}

void conflicting_reports() {
    // A second, contradictory range/result report must poison the transaction.
    FpStatus fp;
    CHECK(fp.restore(0x037f, 0x4701, FpStatus::conditions) == ok);
    CHECK(fp.begin() == ok && fp.admit_trig_result(true, false) == ok);
    CHECK(fp.admit_trig_incomplete() == FpStatus::unsupported);
    CHECK(fp.commit() == FpStatus::bad_phase && fp.status() == 0x4701);
    fp.abort();
    CHECK(fp.begin() == ok && fp.admit_trig_incomplete() == ok);
    CHECK(fp.admit_trig_result(false, false) == FpStatus::unsupported);
    CHECK(fp.commit() == FpStatus::bad_phase && fp.known_conditions() == FpStatus::conditions);
    fp.abort();
    CHECK(fp.begin() == ok && fp.admit_trig_result(false, true) == FpStatus::unsupported);
    CHECK(fp.commit() == FpStatus::bad_phase && fp.status() == 0x4701);
}

void refusals() {
    Fixture f;
    const auto one = ext(0x3fff), invalid = ext(0x7fff);
    const auto initial = seed(7, one, one);
    for (auto op : {&Host::fscale, &Host::f2xm1, &Host::fyl2x, &Host::fpatan,
                    &Host::fsin, &Host::fcos, &Host::fptan}) {
        f.refuse(op, initial, FpStack::unsupported_shape, all, {here.va, 3});
        f.refuse(op, initial, FpStack::unsupported_shape, all, here, 1, 1);
        f.refuse(op, initial, FpStack::unsupported_shape, all, here, 0, 2);
        f.refuse(op, seed(7, invalid, one), fp_arith_detail::unsupported, 1);
        auto img = initial;
        img.occupied &= 0x7f;
        f.refuse(op, img, FpStack::stack_underflow, all);
        img.cw = 0x037e;
        img.sw |= 0x8080;
        f.refuse(op, img, FpStatus::pending_exception, all);
        if (op != &Host::fscale) for (unsigned rc = 1; rc <= 3; ++rc) {
            img = initial;
            img.cw |= static_cast<u16>(rc << 10);
            f.refuse(op, img, FpStatus::unsupported, 1);
        }
    }
    for (auto op : {&Host::fscale, &Host::fyl2x, &Host::fpatan}) {
        auto img = initial;
        img.occupied &= 0xfe;
        f.refuse(op, img, FpStack::stack_underflow, all);
        f.refuse(op, seed(7, one, invalid), fp_arith_detail::unsupported, 1);
    }
    for (auto x : {one, ext(0x403e)}) {
        auto img = seed(0, x, {});
        img.occupied |= 0x80;
        f.refuse(&Host::fptan, img, FpStack::stack_overflow, all);
    }
    f.refuse(&Host::fscale, seed(7, ext(0x7ffe), one), fp_arith_detail::overflow, 1);
    f.refuse(&Host::fscale, seed(7, ext(1), ext(0xbfff)), fp_arith_detail::tiny, 1);
    f.refuse(&Host::f2xm1, seed(7, ext(0x3fff,j+1), {}), fp_arith_detail::unsupported, 1);
    f.refuse(&Host::fyl2x, seed(7, {}, one), fp_arith_detail::unsupported, 1);
}
} // namespace

int main() {
    completed();
    incomplete();
    conflicting_reports();
    refusals();
}
