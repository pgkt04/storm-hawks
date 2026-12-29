#include "x87_unit.hpp"

#include <cstdio>
#include <type_traits>

namespace {
using namespace pcode;
using Unit = whole::X87Unit;
using Image = Unit::Image;
using Rights = GuestMemory::Rights;
using U64 = std::uint64_t;
constexpr auto ok = Status::ok;
constexpr Site setup{0, 0, Site::whole_instruction};
constexpr Insn literal{0x1000, 2}, load32{0x1010, 6}, load64{0x1020, 6};
constexpr Insn store32{0x1030, 3}, store64{0x1040, 4};
constexpr U64 integer_bit = U64{1} << 63;

#define REQUIRE(expr) do { if (!(expr)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #expr); return false; } } while (false)

F80 ext(u16 exponent_and_sign, U64 significand) {
    F80 v{};
    for (unsigned i = 0; i < 8; ++i) v.bytes[i] = static_cast<u8>(significand >> (8*i));
    v.bytes[8] = static_cast<u8>(exponent_and_sign);
    v.bytes[9] = static_cast<u8>(exponent_and_sign >> 8);
    return v;
}
Image initial(unsigned top, unsigned tags) {
    Image v{0x037f, static_cast<u16>(0x4701u | (top << 11)), static_cast<u8>(tags), 0x98765432u, {}};
    for (unsigned i = 0; i < 8; ++i) v.physical[i] = ext(static_cast<u16>(0x3fff + i), integer_bit);
    return v;
}
bool same(const Image& a, const Image& b) {
    if (a.cw != b.cw || a.sw != b.sw || a.occupied != b.occupied || a.fip != b.fip) return false;
    for (unsigned i = 0; i < 8; ++i) if (a.physical[i].bytes != b.physical[i].bytes) return false;
    return true;
}
bool at(std::optional<Site> actual, Site expected) {
    return actual && actual->va == expected.va && actual->length == expected.length && actual->op == expected.op;
}
u16 status_after(u16 before, unsigned top, bool inexact = false, bool magnitude_up = false) {
    return static_cast<u16>((before & ~0x3a00u) | (top << 11) | (inexact ? 32u : 0u) |
                            (magnitude_up ? 0x200u : 0u));
}

template<class T> constexpr bool wide = std::is_same_v<T, U64>;
template<class T> constexpr Insn load_insn = wide<T> ? load64 : load32;
template<class T> constexpr Insn store_insn = wide<T> ? store64 : store32;
template<class T> constexpr u16 load_cvt = wide<T> ? 12 : 10;
template<class T> constexpr u16 store_cvt = wide<T> ? 4 : 1;
template<class T> Status fld(Unit::Host& host, u32 ea) {
    if constexpr (wide<T>) return host.fld_m64(load64, 1, 12, 11, ea);
    else return host.fld_m32(load32, 0, 10, 10, ea);
}
template<class T> Status fstp(Unit::Host& host, u32 ea) {
    if constexpr (wide<T>) return host.fstp_m64(store64, 3, 4, 5, ea);
    else return host.fstp_m32(store32, 0, 1, 2, ea);
}

bool initialization() {
    Unit unit;
    GuestMemory ram;
    auto host = unit.with_memory(ram);
    REQUIRE(!unit.initialized());
    REQUIRE(host.fld1(literal, 0, 1) == FpStatus::bad_phase);
    REQUIRE(at(unit.last_fault_site(), literal.at(Site::whole_instruction)));
    auto image = initial(5, 0xa0);
    REQUIRE(unit.restore(image) == ok);
    REQUIRE(unit.initialized() && !unit.fip_site() && !unit.last_fault_site());
    auto invalid = image;
    invalid.cw = 0x017f; // reserved precision control
    REQUIRE(unit.restore(invalid) == FpStatus::bad_control && same(unit.snapshot(), image));
    invalid = image;
    invalid.sw = 0x40; // SF without IE
    REQUIRE(unit.restore(invalid) == FpStatus::bad_status && same(unit.snapshot(), image));
    // A valid ledger can still contain an unmasked pending exception.
    image.cw = 0x037e;
    image.sw |= 0x8080;
    REQUIRE(unit.restore(image) == ok);
    REQUIRE(host.fldz(literal, 0, 1) == FpStatus::pending_exception);
    REQUIRE(same(unit.snapshot(), image) && !unit.fip_site());
    return true;
}

bool stack_shapes() {
    Unit unit;
    GuestMemory ram;
    REQUIRE(ram.map_page(setup, 0x2000, Rights::read_write) == ok);
    auto host = unit.with_memory(ram);
    for (unsigned t = 0; t < 8; ++t) for (unsigned tags = 0; tags < 256; ++tags) {
        const Image before = initial(t, tags);
        REQUIRE(unit.restore(before) == ok);
        const unsigned slot = (t + 7u) & 7u;
        const bool one = (tags & 1u) != 0;
        const auto push = one ? host.fld1(literal, 0, 1) : host.fldz(literal, 0, 1);
        auto expected = before;
        if (tags & (1u << slot)) {
            REQUIRE(push == FpStack::stack_overflow && !unit.fip_site());
            REQUIRE(at(unit.last_fault_site(), literal.at(Site::whole_instruction)));
        } else {
            REQUIRE(push == ok && at(unit.fip_site(), literal.at(0)));
            expected.sw = status_after(before.sw, slot);
            expected.occupied |= static_cast<u8>(1u << slot);
            expected.fip = literal.va;
            expected.physical[slot] = one ? ext(0x3fff, integer_bit) : ext(0, 0);
        }
        REQUIRE(same(unit.snapshot(), expected));

        REQUIRE(unit.restore(before) == ok);
        constexpr u32 sentinel = 0x55aa55aa;
        REQUIRE(ram.store(setup, 0x2001, sentinel) == ok);
        const auto pop = fstp<u32>(host, 0x2001);
        u32 bits{};
        REQUIRE(ram.load(setup, 0x2001, bits) == ok);
        expected = before;
        if (!(tags & (1u << t))) {
            REQUIRE(pop == FpStack::stack_underflow && !unit.fip_site() && bits == sentinel);
            REQUIRE(at(unit.last_fault_site(), store32.at(Site::whole_instruction)));
        } else {
            REQUIRE(pop == ok && at(unit.fip_site(), store32.at(0)));
            REQUIRE(bits == ((127u + t) << 23));
            expected.sw = status_after(before.sw, (t + 1u) & 7u);
            expected.occupied &= static_cast<u8>(~(1u << t));
            expected.fip = store32.va;
        }
        REQUIRE(same(unit.snapshot(), expected)); // all eight physical lanes, including stale ST7
    }
    return true;
}

template<class T>
bool transfers() {
    constexpr unsigned frac = wide<T> ? 52 : 23;
    constexpr unsigned bias = wide<T> ? 1023 : 127;
    constexpr T sign = T{1} << (sizeof(T)*8 - 1), hidden = T{1} << frac;
    constexpr T infinity = T{2*bias + 1} << frac;
    constexpr U64 ulp = U64{1} << (63 - frac);
    struct Vector { T bits; F80 expected; };
    const Vector vectors[] = {
        {0, ext(0, 0)}, {sign, ext(0x8000, 0)},
        {sign | hidden | 1, ext(0x8000u | (16384u - bias), integer_bit | ulp)},
        {infinity - 1, ext(16383u + bias, U64{0} - ulp)},
    };
    GuestMemory ram;
    REQUIRE(ram.map_page(setup, 0x2000, Rights::read_write) == ok);
    REQUIRE(ram.map_page(setup, 0x3000, Rights::read_write) == ok);
    Unit unit;
    auto host = unit.with_memory(ram);
    auto image = initial(1, 0x08);
    image.cw = 0x007f; // even PC=24 must preserve the entire m64 load/store
    constexpr u32 address = 0x2ffe;
    for (const auto& v : vectors) {
        REQUIRE(unit.restore(image) == ok);
        REQUIRE(ram.store(setup, address, v.bits) == ok);
        REQUIRE(fld<T>(host, address) == ok);
        auto expected = image;
        expected.sw = status_after(image.sw, 0);
        expected.occupied |= 1;
        expected.physical[0] = v.expected;
        expected.fip = load_insn<T>.va;
        REQUIRE(same(unit.snapshot(), expected));
        REQUIRE(at(unit.fip_site(), load_insn<T>.at(wide<T> ? 1 : 0)));
        REQUIRE(ram.store(setup, address, static_cast<T>(~v.bits)) == ok);
        REQUIRE(fstp<T>(host, address) == ok);
        T actual{};
        REQUIRE(ram.load(setup, address, actual) == ok && actual == v.bits);
        expected.sw = status_after(expected.sw, 1);
        expected.occupied = image.occupied;
        expected.fip = store_insn<T>.va;
        REQUIRE(same(unit.snapshot(), expected));
    }
    // Directed rounding is irrelevant to an exact widening. In particular,
    // PC=24 and RC=down must not truncate a normal double's low bits.
    image.cw = 0x047f;
    REQUIRE(unit.restore(image) == ok);
    REQUIRE(ram.store(setup, address, static_cast<T>((static_cast<T>(bias) << frac) | T{1})) == ok);
    REQUIRE(fld<T>(host, address) == ok);
    REQUIRE(unit.snapshot().physical[0].bytes == ext(0x3fff, integer_bit | ulp).bytes);
    REQUIRE(unit.restore(image) == ok);
    REQUIRE(host.fld1(literal, 0, 1) == ok);
    const Image before = unit.snapshot();
    for (const T rejected : {T{1}, static_cast<T>(sign | (hidden - 1)), infinity,
                             static_cast<T>(sign | infinity), static_cast<T>(infinity | (hidden >> 1))}) {
        REQUIRE(ram.store(setup, address, rejected) == ok);
        REQUIRE(fld<T>(host, address) != ok);
        REQUIRE(same(unit.snapshot(), before) && at(unit.fip_site(), literal.at(0)));
        REQUIRE(at(unit.last_fault_site(), load_insn<T>.at(load_cvt<T>)));
    }
    return true;
}

template<class T>
bool store_policy() {
    constexpr unsigned frac = wide<T> ? 52 : 23, bias = wide<T> ? 1023 : 127;
    constexpr U64 ulp = U64{1} << (63 - frac), half = ulp >> 1;
    constexpr T one = static_cast<T>(bias) << frac, sign = T{1} << (sizeof(T)*8 - 1);
    constexpr T max_finite = (T{2*bias+1} << frac) - 1;
    constexpr u16 emin = 16384u - bias, emax = 16383u + bias;
    constexpr U64 max_sig = U64{0} - ulp;
    GuestMemory ram;
    REQUIRE(ram.map_page(setup, 0x2000, Rights::read_write) == ok);
    Unit unit;
    auto host = unit.with_memory(ram);
    const auto check = [&](F80 source, u16 cw, bool success, T bits = 0,
                           bool pe = false, bool up = false, bool sticky_pe = false) {
        auto before = initial(7, 0x85);
        before.physical[7] = source;
        before.cw = cw;
        if (sticky_pe) before.sw |= 32u;
        REQUIRE(unit.restore(before) == ok);
        constexpr T sentinel = static_cast<T>(0xabcdeffedcba0123ull);
        REQUIRE(ram.store(setup, 0x2001, sentinel) == ok);
        const auto s = fstp<T>(host, 0x2001);
        T out{};
        REQUIRE(ram.load(setup, 0x2001, out) == ok);
        if (!success) {
            REQUIRE(s != ok && out == sentinel && same(unit.snapshot(), before));
            REQUIRE(!unit.fip_site() && at(unit.last_fault_site(), store_insn<T>.at(store_cvt<T>)));
        } else {
            REQUIRE(s == ok && out == bits && at(unit.fip_site(), store_insn<T>.at(wide<T> ? 3 : 0)));
            auto expected = before;
            expected.fip = store_insn<T>.va;
            expected.occupied = 0x05;
            expected.sw = status_after(before.sw, 0, pe, up);
            REQUIRE(same(unit.snapshot(), expected));
        }
        return true;
    };
    REQUIRE(check(ext(0x3fff, integer_bit + half), 0x037f, true, one, true, false));
    REQUIRE(check(ext(0xbfff, integer_bit + ulp + half), 0x027f, true, (sign | one) + 2, true, true));
    REQUIRE(check(ext(0x3fff, ~U64{0}), 0x037f, true, static_cast<T>(bias + 1) << frac, true, true));
    REQUIRE(check(ext(emax, max_sig + half - 1), 0x037f, true, max_finite, true, false));
    REQUIRE(check(ext(emax, max_sig + half), 0x037f, false)); // tie rounds to infinity
    REQUIRE(check(ext(emin - 1, ~U64{0}), 0x037f, false));  // rounds to min normal, tiny before
    REQUIRE(check(ext(emin - 1, integer_bit), 0x037f, false)); // exact destination subnormal also outside scope
    REQUIRE(check(ext(0, 1), 0x037f, false));                  // extended denormal
    REQUIRE(check(ext(0, integer_bit), 0x037f, false));        // pseudo-denormal
    REQUIRE(check(ext(0x3fff, 1), 0x037f, false));             // unnormal
    REQUIRE(check(ext(0x7fff, integer_bit), 0x037f, false));   // infinity
    REQUIRE(check(ext(0xffff, integer_bit | 1), 0x037f, false));
    for (const auto cw : {0x077f, 0x0b7f, 0x0f7f})
        REQUIRE(check(ext(0x3fff, integer_bit), static_cast<u16>(cw), false));
    REQUIRE(check(ext(0x3fff, integer_bit + half), 0x035f, false)); // precision unmasked
    REQUIRE(check(ext(0x3fff, integer_bit), 0x035f, true, one));
    REQUIRE(check(ext(0x8000, 0), 0x037f, true, sign, false, false, true)); // sticky PE survives exact store
    return true;
}

bool memory_faults() {
    Unit unit;
    GuestMemory ram;
    REQUIRE(ram.map_page(setup, 0x2000, Rights::read_write) == ok);
    REQUIRE(ram.map_page(setup, 0x3000, Rights::read) == ok);
    REQUIRE(ram.map_page(setup, 0x5000, Rights::write) == ok);
    REQUIRE(ram.map_page(setup, 0xfffff000, Rights::read_write) == ok);
    auto host = unit.with_memory(ram);
    auto image = initial(5, 0);
    REQUIRE(unit.restore(image) == ok && host.fld1(literal, 0, 1) == ok);
    const auto before = unit.snapshot();
    for (const auto start : {0x2ff9u, 0xfffffff9u}) {
        for (unsigned i = 0; i < 7; ++i) REQUIRE(ram.store(setup, start + i, u8(0xa0 + i)) == ok);
        const auto why = start == 0x2ff9 ? GuestMemory::denied : GuestMemory::wrap;
        REQUIRE(fstp<U64>(host, start) == why && same(unit.snapshot(), before));
        REQUIRE(at(unit.fip_site(), literal.at(0)) && at(unit.last_fault_site(), store64.at(5)));
        const auto fault = ram.last_fault();
        REQUIRE(fault && fault->status == why && at(fault->site, store64.at(5)));
        REQUIRE(fault->address == start && fault->size == 8 && fault->failed_at == U64{start}+7);
        REQUIRE(fault->access == GuestMemory::Access::store);
        for (unsigned i = 0; i < 7; ++i) {
            u8 actual{};
            REQUIRE(ram.load(setup, start + i, actual) == ok && actual == 0xa0u + i);
        }
    }
    REQUIRE(fld<u32>(host, 0x5000) == GuestMemory::denied);
    REQUIRE(at(unit.last_fault_site(), load32.at(10)) && same(unit.snapshot(), before));
    REQUIRE(fld<U64>(host, 0x3ff9) == GuestMemory::unmapped);
    REQUIRE(at(unit.last_fault_site(), load64.at(11)) && same(unit.snapshot(), before));
    const auto fault = ram.last_fault();
    REQUIRE(fault && fault->size == 8 && fault->failed_at == 0x4000 && fault->access == GuestMemory::Access::load);
    REQUIRE(fstp<U64>(host, 0x2100) == ok); // retry at valid RAM; previous refusal did not poison stack or ledger
    U64 out{};
    REQUIRE(ram.load(setup, 0x2100, out) == ok && out == 0x3ff0000000000000ull);
    REQUIRE(at(unit.fip_site(), store64.at(3)) && at(unit.last_fault_site(), load64.at(11)));
    return true;
}
} // namespace

int main() {
    return initialization() && stack_shapes() && transfers<pcode::u32>() && transfers<U64>() &&
           store_policy<pcode::u32>() && store_policy<U64>() && memory_faults() ? 0 : 1;
}
