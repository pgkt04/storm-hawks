#include "x87_unit.hpp"

#include <cstdio>
#include <cstdlib>

namespace {
using namespace pcode;
using Unit = whole::X87Unit;
using Rights = GuestMemory::Rights;
constexpr Status ok = Status::ok;
constexpr Site setup{0, 0, Site::whole_instruction};
constexpr Insn load{0x1200, 7}, store{0x1300, 4};
constexpr u32 split = 0x2fff;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #expr); std::exit(EXIT_FAILURE); } } while (false)

bool at(std::optional<Site> actual, Site expected) {
    return actual && actual->va == expected.va && actual->length == expected.length && actual->op == expected.op;
}

Unit::Image initial() {
    Unit::Image x{0x037f, 0x6f00, 0, 0xfeed1234, {}}; // TOP=5, all condition-code backing bits set
    for (unsigned i = 0; i < 8; ++i) x.physical[i].bytes.fill(static_cast<u8>(0x40 + i));
    return x;
}

void check_image(const Unit& unit, const Unit::Image& expected) {
    const auto actual = unit.snapshot();
    CHECK(actual.cw == expected.cw && actual.sw == expected.sw);
    CHECK(actual.fip == expected.fip && actual.occupied == expected.occupied);
    for (unsigned i = 0; i < 8; ++i) CHECK(actual.physical[i].bytes == expected.physical[i].bytes);
}

void round_trip() {
    GuestMemory ram;
    CHECK(ram.map_page(setup, 0x2000, Rights::read_write) == ok);
    CHECK(ram.map_page(setup, 0x3000, Rights::read_write) == ok);
    Unit unit;
    auto host = unit.with_memory(ram);
    auto expected = initial();
    expected.occupied = 0xff; // full stack; even noncanonical lane bytes are opaque here
    CHECK(unit.restore(expected) == ok);
    for (unsigned pc : {0u, 2u, 3u}) {
        for (unsigned rc = 0; rc != 4; ++rc) {
            const auto cw = static_cast<u16>(0x0055u | (pc << 8) | (rc << 10));
            CHECK(ram.store(setup, split, cw) == ok);
            CHECK(host.fldcw_m16(load, 1, split) == ok);
            expected.cw = cw;
            check_image(unit, expected);
            CHECK(ram.store(setup, split - 1, u32{0xa5ffff5a}) == ok);
            CHECK(host.fnstcw_m16(store, 2, split) == ok);
            u32 guarded{};
            CHECK(ram.load(setup, split - 1, guarded) == ok);
            CHECK(guarded == (0xa500005au | (u32{cw} << 8)));
            check_image(unit, expected);
        }
    }
    CHECK(!unit.fip_site() && !unit.last_fault_site() && !ram.last_fault());
}

void pending_exception() {
    GuestMemory ram;
    CHECK(ram.map_page(setup, 0x2000, Rights::read_write) == ok);
    Unit unit;
    auto host = unit.with_memory(ram);
    auto expected = initial(); // empty stack
    expected.sw = 0x6f61; // IE, SF and PE sticky; initially masked
    CHECK(unit.restore(expected) == ok);
    CHECK(ram.store(setup, 0x2011, u16{0x0a5f}) == ok); // unmask PE, PC=53, RC=up
    CHECK(host.fldcw_m16(load, 1, 0x2011) == ok);
    expected.cw = 0x0a5f;
    expected.sw = 0xefe1; // ES and B now set, sticky bits unchanged
    check_image(unit, expected);
    CHECK(host.fldcw_m16(load, 1, 0x4000) == FpStatus::pending_exception);
    CHECK(!ram.last_fault()); // wait precedes even an inaccessible operand
    CHECK(ram.store(setup, 0x2011, u16{0x037f}) == ok);
    CHECK(host.fldcw_m16(load, 1, 0x2011) == FpStatus::pending_exception); // cannot mask it away
    CHECK(host.fnstcw_m16(store, 2, 0x2011) == ok);
    u16 word{};
    CHECK(ram.load(setup, 0x2011, word) == ok && word == expected.cw);
    CHECK(at(unit.last_fault_site(), load.at(Site::whole_instruction)));
    CHECK(!unit.fip_site() && unit.select_precision53() == FpStatus::pending_exception);
    check_image(unit, expected);
}

void refusals() {
    GuestMemory ram;
    CHECK(ram.map_page(setup, 0x2000, Rights::read_write) == ok);
    CHECK(ram.map_page(setup, 0x3000, Rights::read) == ok);
    CHECK(ram.map_page(setup, 0x4000, Rights::write) == ok);
    Unit unit;
    auto host = unit.with_memory(ram);
    CHECK(host.fldcw_m16(load, 1, 0x4000) == FpStatus::bad_phase);
    CHECK(at(unit.last_fault_site(), load.at(Site::whole_instruction)));
    CHECK(host.fnstcw_m16(store, 2, 0x3000) == FpStatus::bad_phase);
    CHECK(at(unit.last_fault_site(), store.at(Site::whole_instruction)));
    CHECK(!unit.initialized() && !ram.last_fault());

    CHECK(unit.restore(initial()) == ok);
    constexpr Insn prior{0x1000, 2};
    CHECK(host.fld1(prior, 0, 1) == ok);
    auto expected = unit.snapshot();
    for (u16 word : {0x033f, 0x03ff, 0x017f, 0x137f, 0x237f, 0x437f, 0x837f}) {
        CHECK(ram.store(setup, 0x2000, word) == ok);
        CHECK(host.fldcw_m16(load, 1, 0x2000) == FpStatus::bad_control);
        CHECK(at(unit.last_fault_site(), load.at(1)) && !ram.last_fault());
        check_image(unit, expected);
    }
    CHECK(ram.store(setup, split, u8{0xac}) == ok);
    CHECK(host.fnstcw_m16(store, 2, split) == GuestMemory::denied);
    CHECK(at(unit.last_fault_site(), store.at(2)));
    CHECK(ram.last_fault() && ram.last_fault()->failed_at == 0x3000 && ram.last_fault()->size == 2);
    u8 first{};
    CHECK(ram.load(setup, split, first) == ok && first == 0xac);
    CHECK(host.fldcw_m16(load, 1, 0x3fff) == GuestMemory::denied);
    CHECK(at(unit.last_fault_site(), load.at(1)));
    CHECK(ram.last_fault() && ram.last_fault()->failed_at == 0x4000 && ram.last_fault()->size == 2);
    check_image(unit, expected);
    CHECK(ram.store(setup, 0x2000, u16{0x0c7f}) == ok);
    CHECK(host.fldcw_m16(load, 1, 0x2000) == ok);
    expected.cw = 0x0c7f;
    CHECK(host.fnstcw_m16(store, 2, 0x4000) == ok); // no read permission needed
    CHECK(at(unit.last_fault_site(), load.at(1)) && at(unit.fip_site(), prior.at(0)));
    check_image(unit, expected);
}
} // namespace

int main() {
    round_trip();
    pending_exception();
    refusals();
}
