#include "x87_unit.hpp"

#include <cstdio>
#include <cstdlib>

namespace {
using namespace pcode;
using Unit = whole::X87Unit;
using Image = Unit::Image;
using MemoryHost = Unit::Host;
using Rights = GuestMemory::Rights;
using U64 = std::uint64_t;
using MemoryOp = Status (MemoryHost::*)(Insn, u16, u16, u16, u32) noexcept;
constexpr Site setup{0, 0, Site::whole_instruction};
constexpr Insn load{0x1200, 4}, store{0x1300, 3};
constexpr u32 cross = 0x2fff;
constexpr U64 high = U64{1} << 63;
constexpr Status ok = Status::ok;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #expr); std::exit(EXIT_FAILURE); } } while (false)

bool at(std::optional<Site> actual, Site expected) {
    return actual && actual->va == expected.va && actual->length == expected.length && actual->op == expected.op;
}
F80 ext(u16 sign_exp, U64 sig) {
    F80 value{};
    for (unsigned i = 0; i < 8; ++i) value.bytes[i] = static_cast<u8>(sig >> (8 * i));
    value.bytes[8] = static_cast<u8>(sign_exp);
    value.bytes[9] = static_cast<u8>(sign_exp >> 8);
    return value;
}
Image initial() {
    Image x{0x037f, 0x4701, 0x29, 0xfeed1234, {}}; // TOP=0, C1 set, masked sticky IE
    for (unsigned i = 0; i < 8; ++i) x.physical[i] = ext(0x3fff, high + i);
    return x;
}
void check_image(const Image& actual, const Image& expected) {
    CHECK(actual.sw == expected.sw && actual.cw == expected.cw);
    CHECK(actual.fip == expected.fip && actual.occupied == expected.occupied);
    for (unsigned i = 0; i < 8; ++i) CHECK(actual.physical[i].bytes == expected.physical[i].bytes);
}

template<class Word>
void integer_loads(MemoryOp op) {
    constexpr unsigned bits = sizeof(Word) * 8;
    constexpr Word min = Word{1} << (bits - 1);
    constexpr Word max = min - 1;
    constexpr auto power = 0x3fffu + bits - 1;
    const struct { Word raw; F80 expected; } vectors[] = {
        {0, ext(0, 0)}, {1, ext(0x3fff, high)},
        {static_cast<Word>(-1), ext(0xbfff, high)},
        {static_cast<Word>(-3), ext(0xc000, 0xc000000000000000ull)},
        {min, ext(0x8000u | power, high)},
        {max, ext(power - 1, U64{max} << (65 - bits))},
        {static_cast<Word>(min + 1), ext(0x8000u | (power - 1), U64{max} << (65 - bits))},
    };
    GuestMemory ram;
    CHECK(ram.map_page(setup, 0x2000, Rights::read_write) == ok);
    CHECK(ram.map_page(setup, 0x3000, Rights::read_write) == ok);
    Unit unit;
    auto host = unit.with_memory(ram);
    for (const auto& v : vectors) {
        auto expected = initial();
        expected.cw = 0x0c5f; // PC=24, truncate, unmasked precision: even m64 is exact
        CHECK(unit.restore(expected) == ok);
        CHECK(ram.store(setup, cross, ~U64{0}) == ok); // poison beyond narrow sources
        CHECK(ram.store(setup, cross, v.raw) == ok);
        CHECK((host.*op)(load, 1, 12, 11, cross) == ok);
        Word raw{};
        CHECK(ram.load(setup, cross, raw) == ok && raw == v.raw);
        expected.sw = 0x7d01; // wrap to TOP=7, C1 clear, no PE
        expected.occupied = 0xa9;
        expected.fip = load.va;
        expected.physical[7] = v.expected;
        check_image(unit.snapshot(), expected);
        CHECK(at(unit.fip_site(), load.at(1)) && !unit.last_fault_site());
    }
}

template<class Word>
void real_stores(MemoryOp op) {
    constexpr unsigned frac = sizeof(Word) == 4 ? 23 : 52;
    constexpr unsigned bias = sizeof(Word) == 4 ? 127 : 1023;
    constexpr Word sign = Word{1} << (sizeof(Word) * 8 - 1);
    constexpr Word one = Word{bias} << frac;
    constexpr U64 half = high >> (frac + 1);
    constexpr Word sentinel = static_cast<Word>(0x123456789abcdef0ull);
    GuestMemory ram;
    CHECK(ram.map_page(setup, 0x2000, Rights::read_write) == ok);
    CHECK(ram.map_page(setup, 0x3000, Rights::read_write) == ok);
    Unit unit;
    auto host = unit.with_memory(ram);
    const auto check = [&](F80 value, u16 cw, Status result, Word expected_bits, u16 final_sw) {
        auto expected = initial();
        expected.sw = 0x6f01; // ST0 in physical lane 5, C1 set
        expected.physical[5] = value;
        expected.cw = cw;
        CHECK(unit.restore(expected) == ok);
        CHECK(ram.store(setup, cross, sentinel) == ok);
        CHECK(ram.store(setup, cross + sizeof(Word), u8{0x5a}) == ok);
        CHECK((host.*op)(store, 1, 2, 3, cross) == result);
        Word bits{};
        u8 guard{};
        CHECK(ram.load(setup, cross, bits) == ok && bits == expected_bits);
        CHECK(ram.load(setup, cross + sizeof(Word), guard) == ok && guard == 0x5a);
        if (result == ok) {
            CHECK(at(unit.fip_site(), store.at(1)) && !unit.last_fault_site());
            expected.sw = final_sw;
            expected.fip = store.va;
        } else {
            CHECK(!unit.fip_site() && at(unit.last_fault_site(), store.at(2)));
        }
        check_image(unit.snapshot(), expected); // no pop or replacement by the rounded value
    };
    check(ext(0x8000, 0), 0x035f, ok, sign, 0x6d01);
    check(ext(0x3fff, high + half), 0x007f, ok, one, 0x6d21);
    check(ext(0xbfff, high + 3 * half), 0x027f, ok, (sign | one) + 2, 0x6f21);
    check(ext(16383 + bias, U64{0} - 2 * half), 0x037f, ok, (Word{2 * bias + 1} << frac) - 1, 0x6d01);
    check(ext(16383 + bias, U64{0} - half), 0x037f, FpStatus::unsupported, sentinel, 0);
    check(ext(16383 - bias, ~U64{0}), 0x037f, FpStatus::unsupported, sentinel, 0);
    check(ext(0, 1), 0x037f, FpStatus::unsupported, sentinel, 0);
    check(ext(0x7fff, high), 0x037f, fp_codec_detail::nonfinite, sentinel, 0);
    check(ext(0x3fff, 1), 0x037f, fp_codec_detail::noncanonical, sentinel, 0);
    check(ext(0x3fff, high + half), 0x035f, FpStatus::unsupported, sentinel, 0);
    check(ext(0x3fff, high), 0x077f, FpStatus::unsupported, sentinel, 0);
}

void refusals() {
    GuestMemory ram;
    CHECK(ram.map_page(setup, 0x2000, Rights::read_write) == ok);
    CHECK(ram.map_page(setup, 0x3000, Rights::read) == ok);
    CHECK(ram.map_page(setup, 0x4000, Rights::write) == ok);
    CHECK(ram.map_page(setup, 0xfffff000, Rights::read_write) == ok);
    Unit unit;
    auto host = unit.with_memory(ram);
    CHECK(host.fild_m16(load, 1, 12, 11, 0x4000) == FpStatus::bad_phase);
    auto image = initial();
    image.occupied = 0x80; // only the next push slot occupied
    CHECK(unit.restore(image) == ok);
    CHECK(host.fild_m32(load, 1, 12, 11, 0x4000) == FpStack::stack_overflow);
    CHECK(at(unit.last_fault_site(), load.at(Site::whole_instruction)));
    CHECK(host.fst_m64(store, 1, 2, 3, cross) == FpStack::stack_underflow);
    CHECK(at(unit.last_fault_site(), store.at(Site::whole_instruction)));
    CHECK(!ram.last_fault());
    check_image(unit.snapshot(), image);
    image.cw = 0x037e;
    image.sw |= 0x8080;
    CHECK(unit.restore(image) == ok);
    CHECK(host.fild_m16(load, 1, 12, 11, cross) == FpStatus::pending_exception);
    CHECK(host.fst_m32(store, 1, 2, 3, cross) == FpStatus::pending_exception);
    check_image(unit.snapshot(), image);

    CHECK(unit.restore(initial()) == ok);
    CHECK(ram.store(setup, 0x2000, high - 1) == ok);
    CHECK(host.fild_m64(load, 1, 12, 11, 0x2000) == ok);
    const auto before = unit.snapshot();
    CHECK(ram.store(setup, 0x2ff9, u32{0x11223344}) == ok);
    CHECK(host.fst_m64(store, 1, 2, 3, 0x2ff9) == GuestMemory::denied);
    CHECK(at(unit.last_fault_site(), store.at(3)) && at(unit.fip_site(), load.at(1)));
    CHECK(ram.last_fault() && ram.last_fault()->failed_at == 0x3000 && ram.last_fault()->size == 8);
    U64 bytes{};
    CHECK(ram.load(setup, 0x2ff9, bytes) == ok && bytes == 0x11223344);
    check_image(unit.snapshot(), before); // no staged PE/C1 leak on split-page failure
    CHECK(host.fild_m16(load, 1, 12, 11, 0x3fff) == GuestMemory::denied);
    CHECK(at(unit.last_fault_site(), load.at(11)) && at(unit.fip_site(), load.at(1)));
    CHECK(ram.last_fault() && ram.last_fault()->failed_at == 0x4000 && ram.last_fault()->size == 2);
    check_image(unit.snapshot(), before);
    CHECK(host.fst_m32(store, 1, 2, 3, 0xffffffffu) == GuestMemory::wrap);
    check_image(unit.snapshot(), before);
    CHECK(host.fst_m64(store, 1, 2, 3, 0x2000) == ok);
    CHECK(ram.load(setup, 0x2000, bytes) == ok && bytes == 0x43e0000000000000ull);
    auto expected = before;
    expected.sw |= 0x220; // INT64_MAX rounds up to 2^63; ST0 remains exact
    expected.fip = store.va;
    check_image(unit.snapshot(), expected);
}
} // namespace

int main() {
    integer_loads<u16>(&MemoryHost::fild_m16);
    integer_loads<u32>(&MemoryHost::fild_m32);
    integer_loads<U64>(&MemoryHost::fild_m64);
    real_stores<u32>(&MemoryHost::fst_m32);
    real_stores<U64>(&MemoryHost::fst_m64);
    refusals();
}
