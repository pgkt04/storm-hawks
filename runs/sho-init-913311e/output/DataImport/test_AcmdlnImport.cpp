#include "acmdln_import.hpp"

#include <cstdio>

using namespace whole;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed on line %d\n", __LINE__); return 1; } } while (false)

namespace {
constexpr auto page_size = GuestMemory::page_size;
constexpr u32 pc = 0x1100, iat = 0x6000, slot = iat + 0x3c, text = 0x10000, cell = 0x20000;
constexpr Site setup{pc, 0, Site::whole_instruction};
constexpr u8 command[] = "\"C:\\demo\\app.exe\" tail";

Client machine(Word budget = 10) {
    return Client(std::span<const CallEdge>{}, 0x1000, 0x2000, 0x3000, 0x5000, budget);
}

bool map(GuestMemory& ram, u32 page, GuestMemory::Rights rights, std::span<const u8> bytes = {}) {
    return ram.map_page(setup, page, rights, bytes) == Status::ok;
}

bool map_inputs(GuestMemory& ram) {
    return map(ram, iat, GuestMemory::Rights::read) && map(ram, text, GuestMemory::Rights::read, command);
}

template<class F>
bool blocked(F&& action) {
    try { action(); } catch (const Blocked&) { return true; }
    return false;
}

template<class F>
bool refused(Status expected, F&& action) {
    try { action(); } catch (const GuestMemory::Fault& fault) { return fault.status == expected; }
    return false;
}

void bind(GuestMemory& ram, u32 iat_slot, u32 page, u32 address) {
    (void)AcmdlnImport(ram, iat_slot, page, address);
}

bool unmapped(GuestMemory& ram, u32 address) {
    u8 value{};
    return ram.load(setup, address, value) == GuestMemory::unmapped;
}
}

int main() {
    {
        auto m = machine();
        CHECK(map_inputs(m.ram));
        const AcmdlnImport binding(m.ram, slot, cell, text);
        m.regs.gpr.fill(0xa5);
        m.regs.flags.fill(1);
        auto expected = m.regs.gpr;
        for (unsigned i = 0; i < 4; ++i) expected[i] = u8(cell >> (8 * i));
        const auto flags = m.regs.flags;
        binding.load(m, pc, slot);
        CHECK(m.regs.gpr == expected && m.regs.flags == flags && m.remaining == 9);

        // The following guest instructions use ordinary RAM: char* then char.
        Step next(m, pc + 5, 2);
        const auto pointer = next.load(next.reg(0, 4), 4);
        CHECK(pointer == text && next.load(pointer, 1) == '"');
        CHECK(next.load(cell + 4, 4) == 0);

        // Binding did not change the IAT or make either page writable.
        CHECK(next.load(slot, 4) == 0);
        CHECK(m.ram.store(setup, slot, cell) == GuestMemory::denied);
        CHECK(m.ram.store(setup, cell, text) == GuestMemory::denied);
    }
    {
        // Unbound, neighboring imports, and an exhausted budget retire nothing.
        auto m = machine();
        CHECK(map_inputs(m.ram));
        const auto before = m.regs.gpr;
        CHECK(blocked([&] { AcmdlnImport{}.load(m, pc, slot); }));
        CHECK(blocked([&] { AcmdlnImport{}.load(m, pc, 0); }));
        const AcmdlnImport binding(m.ram, slot, cell, text);
        CHECK(blocked([&] { binding.load(m, pc, slot - 4); }));
        CHECK(blocked([&] { binding.load(m, pc, slot + 4); }));
        CHECK(m.regs.gpr == before && m.remaining == 10);
        m.remaining = 0;
        bool exhausted = false;
        try { binding.load(m, pc, slot); } catch (const Fault& fault) { exhausted = fault.reason == Stop::exhausted; }
        CHECK(exhausted && m.regs.gpr == before);
    }
    {
        // A slot that some other mechanism filled is never overridden.
        auto m = machine();
        CHECK(map(m.ram, iat, GuestMemory::Rights::read_write));
        CHECK(map(m.ram, text, GuestMemory::Rights::read, command));
        const AcmdlnImport binding(m.ram, slot, cell, text);
        CHECK(m.ram.store(setup, slot, u32{1}) == Status::ok);
        const auto before = m.regs.gpr;
        CHECK(blocked([&] { binding.load(m, pc, slot); }));
        CHECK(m.regs.gpr == before && m.remaining == 10);
        CHECK(blocked([&] { bind(m.ram, slot, cell + page_size, text); }));
        CHECK(unmapped(m.ram, cell + page_size));
    }
    {
        // Refused setup adds no page, and an occupied page keeps its contents.
        auto m = machine();
        CHECK(refused(GuestMemory::unmapped, [&] { bind(m.ram, slot, cell, text); }));
        CHECK(map_inputs(m.ram));
        CHECK(blocked([&] { bind(m.ram, slot, 0, text); }));
        CHECK(blocked([&] { bind(m.ram, slot, cell, 0); }));
        CHECK(refused(GuestMemory::unmapped, [&] { bind(m.ram, slot, cell, text + page_size); }));
        CHECK(refused(GuestMemory::bad_alignment, [&] { bind(m.ram, slot, cell + 4, text); }));
        CHECK(refused(GuestMemory::alias, [&] { bind(m.ram, slot, text, text); }));
        CHECK(unmapped(m.ram, cell));
        u8 first{};
        CHECK(m.ram.load(setup, text, first) == Status::ok && first == command[0]);
    }
    {
        // The NUL may be the last permitted byte, but not one byte later.
        auto m = machine();
        std::array<u8, page_size> filled;
        filled.fill('a');
        CHECK(map(m.ram, iat, GuestMemory::Rights::read));
        for (u32 page = 0; page < 8; ++page)
            CHECK(map(m.ram, text + page * page_size, GuestMemory::Rights::read_write, filled));
        CHECK(m.ram.store(setup, text + AcmdlnImport::text_limit, u8{0}) == Status::ok);
        CHECK(blocked([&] { bind(m.ram, slot, cell, text); }));
        CHECK(unmapped(m.ram, cell));
        CHECK(m.ram.store(setup, text + AcmdlnImport::text_limit - 1, u8{0}) == Status::ok);
        bind(m.ram, slot, cell, text);
        CHECK(!unmapped(m.ram, cell));
    }
    {
        // Text never wraps from the top of guest memory to address zero.
        auto m = machine();
        std::array<u8, page_size> filled;
        filled.fill('a');
        CHECK(map(m.ram, iat, GuestMemory::Rights::read) && map(m.ram, 0, GuestMemory::Rights::read));
        CHECK(map(m.ram, 0xfffff000, GuestMemory::Rights::read, filled));
        CHECK(blocked([&] { bind(m.ram, slot, cell, 0xfffffff0); }));
        CHECK(unmapped(m.ram, cell));
    }
}
