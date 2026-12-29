#include "lead_byte_ascii.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <string_view>

// Synthetic guest RAM only. No client bytes and no generated code.
namespace {
using namespace whole;
using namespace std::string_view_literals;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed on line %d\n", __LINE__); std::abort(); } } while (false)

constexpr Site site{lead_byte_site, lead_byte_length, Site::whole_instruction};
constexpr u32 stack_page = 0x3000, page = GuestMemory::page_size, argument = stack_page + 0x40;

struct Fixture {
    Machine machine{{}, 0x1000, 0x2000, stack_page, stack_page + page, 8};
    Environment environment{};

    explicit Fixture(u32 pointer = argument) {
        CHECK(machine.ram.map_page(site, stack_page, GuestMemory::Rights::read_write) == Status::ok);
        Step setup(machine, site.va, 1);
        setup.put(esp, 4, pointer);
        setup.put(0, 4, 0xa5a5a5a5);
        setup.retire();
    }
    void put(u32 value) { CHECK(machine.ram.store(site, argument, value) == Status::ok); }
    std::array<u8, page> memory() {
        std::array<u8, page> bytes;
        for (u32 i = 0; i < page; ++i) CHECK(machine.ram.load(site, stack_page + i, bytes[i]) == Status::ok);
        return bytes;
    }
};

void accepted(Fixture& fixture, u32 value) {
    fixture.put(value);
    const auto before = fixture.memory();
    const auto registers = fixture.machine.regs.gpr;
    Frame frame(fixture.machine, fixture.environment, site);
    lead_byte_service(frame);
    CHECK(frame.has_result() && frame.result() == 0);
    CHECK(fixture.memory() == before && fixture.machine.regs.gpr == registers);
}

void refused(Fixture& fixture, u32 value, Site where = site) {
    fixture.put(value);
    const auto before = fixture.memory();
    const auto registers = fixture.machine.regs.gpr;
    Frame frame(fixture.machine, fixture.environment, where);
    bool blocked = false;
    try {
        lead_byte_service(frame);
    } catch (const Blocked& stop) {
        blocked = stop.site == where.va;
    }
    CHECK(blocked && !frame.has_result());
    CHECK(fixture.memory() == before && fixture.machine.regs.gpr == registers);
}
}  // namespace

int main() {
    Fixture fixture;
    for (u32 value = 1; value < 0x80; ++value) accepted(fixture, value);
    for (const char c : R"("C:\Storm Hawks Sky Race\dev\game\sho.exe")"sv) accepted(fixture, u8(c));

    refused(fixture, 0);
    for (u32 value = 0x80; value <= 0x100; ++value) refused(fixture, value);
    // Low byte is ASCII, but the word is not a zero-extended byte.
    for (const u32 value : {0x141u, 0x10041u, 0x80000041u, 0xffffff41u, 0xffffffffu}) refused(fixture, value);

    // Neighbouring instructions, a strtok site and a wrong width get no answer.
    for (const u32 va : {0x694e50u, 0x694e57u, 0x4010c3u, 0u}) refused(fixture, 'A', {va, 6, Site::whole_instruction});
    refused(fixture, 'A', {lead_byte_site, 5, Site::whole_instruction});

    // An unreadable argument is a RAM fault, not a zero answer.
    for (const u32 pointer : {0x9000u, stack_page + page - 2}) {
        Fixture bad(pointer);
        Frame frame(bad.machine, bad.environment, site);
        bool faulted = false;
        try {
            lead_byte_service(frame);
        } catch (const Fault& fault) {
            faulted = fault.reason == Stop::memory && fault.memory == GuestMemory::unmapped;
        }
        CHECK(faulted && !frame.has_result());
    }
}
