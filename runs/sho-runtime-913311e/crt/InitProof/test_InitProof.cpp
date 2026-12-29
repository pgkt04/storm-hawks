// Synthetic words for the read-only schedule only. No import edges, calls or guest execution.
#include "startup_c.hpp"

#include <cstdio>
#include <cstdlib>

namespace {
using namespace whole::startup_c;
using Rights = GuestMemory::Rights;
using pcode::Status;
constexpr pcode::Site setup{0, 0, pcode::Site::whole_instruction};
constexpr u32 page = GuestMemory::page_size;
constexpr u32 boundary = 0x200000;
constexpr Stack stack{boundary - page, boundary + page};
constexpr Registers regs{0xaaaaaaaau, 7, boundary - 8, boundary + 64, 0x20, 0x34};
constexpr std::size_t depth = 3;
constexpr Call request{0x694d78, 0x695734, 0x694d7d};
constexpr u32 first_ret = 0x694fa9, second_ret = 0x6958b6;
constexpr u32 begin = 0x8a68d4, end = 0x8a68e0;

#define REQUIRE(condition) do { if (!(condition)) { std::fprintf(stderr, "failure at line %d\n", __LINE__); std::abort(); } } while (false)

void put(GuestMemory& ram, u32 address, u32 value) {
    REQUIRE(ram.store(setup, address, value) == Status::ok);
}

void frame(GuestMemory& ram, u32 at) {
    put(ram, at, request.resume);
    put(ram, at + 4, begin);
    put(ram, at + 8, end);
}

void prepare(GuestMemory& ram) {
    for (u32 base : {stack.begin, boundary, begin - begin % page})
        REQUIRE(ram.map_page(setup, base, Rights::read_write) == Status::ok);
    frame(ram, regs.esp);
    put(ram, begin, 0);
    put(ram, begin + 4, 0x694ec8);
    put(ram, begin + 8, 0x6958aa);
}

Return sample(u32 site, u32 eax) {
    Return out{site, 0, depth, regs};
    out.regs.eax = eax;
    return out;
}

void rejected(Result result, Refusal why, Status status = Status::ok) {
    const auto* failure = std::get_if<Refused>(&result);
    REQUIRE(failure && failure->why == why && failure->memory == status);
}

void entered(Result result, u32 expected) {
    const auto* next = std::get_if<EnterCallback>(&result);
    REQUIRE(next && u32(next->entry) == expected);
}

// Only the end argument is on the next page. Valid bounds are not proof of access.
void inaccessible_end() {
    for (bool absent : {false, true}) {
        GuestMemory ram;
        REQUIRE(ram.map_page(setup, stack.begin, Rights::read_write) == Status::ok);
        put(ram, regs.esp, request.resume);
        put(ram, regs.esp + 4, begin);
        if (!absent) {
            REQUIRE(ram.map_page(setup, boundary, Rights::write) == Status::ok);
            put(ram, boundary, end);
        }
        Walk walk(ram, stack);
        rejected(walk.begin(request, regs, depth), Refusal::unreadable,
                 absent ? GuestMemory::unmapped : GuestMemory::denied);
        const auto fault = ram.last_fault();
        REQUIRE(fault && fault->address == boundary && fault->size == 4 && fault->access == GuestMemory::Access::load);
    }
}

void near_wrap() {
    GuestMemory ram;
    Walk walk(ram, {0xfffff000u, 0xfffffffcu});
    Registers high = regs;
    high.esp = 0xfffffff8u;
    rejected(walk.begin(request, high, depth), Refusal::bad_stack);
    REQUIRE(!ram.last_fault()); // wrapped end must not cause a load, even on an empty map
}

void early_failure_cannot_hide_edits() {
    GuestMemory ram;
    prepare(ram);
    Walk walk(ram, stack);
    entered(walk.begin(request, regs, depth), 0x694ec8);
    put(ram, begin + 8, 0x694ec8); // valid first entry, wrong unvisited suffix
    rejected(walk.callback_return(sample(first_ret, 0x80010000u)), Refusal::wrong_table);
    put(ram, begin + 8, 0x6958aa);
    rejected(walk.callback_return(sample(first_ret, 0x80010000u)), Refusal::wrong_phase);
}

void same_words_different_frame() {
    GuestMemory ram;
    prepare(ram);
    frame(ram, regs.esp + 12);
    Walk walk(ram, stack);
    entered(walk.begin(request, regs, depth), 0x694ec8);
    entered(walk.callback_return(sample(first_ret, 0)), 0x6958aa);
    Return other = sample(second_ret, 0);
    other.regs.esp += 12;
    rejected(walk.callback_return(other), Refusal::wrong_slot);
}

void not_a_callback_return() {
    // An inner helper RET, its continuation, the JMP thunk or the outer resume cannot finish C1.
    for (u32 site : {0x695762u, 0x694f95u, 0x695734u, 0x694d7du}) {
        GuestMemory ram;
        prepare(ram);
        Walk walk(ram, stack);
        entered(walk.begin(request, regs, depth), 0x694ec8);
        rejected(walk.callback_return(sample(site, 0)), Refusal::wrong_return_site);
    }
}

void full_eax_precedes_caller_conversion() {
    GuestMemory ram;
    prepare(ram);
    Walk walk(ram, stack);
    entered(walk.begin(request, regs, depth), 0x694ec8);
    const Result result = walk.callback_return(sample(first_ret, 0x80010000u));
    const auto* done = std::get_if<HelperReturn>(&result);
    REQUIRE(done && done->eax == 0x80010000u); // not low byte, BOOL, or startup's 255
    rejected(walk.callback_return(sample(second_ret, 0)), Refusal::wrong_phase);
}
} // namespace

int main() {
    inaccessible_end();
    near_wrap();
    early_failure_cannot_hide_edits();
    same_words_different_frame();
    not_a_callback_return();
    full_eax_precedes_caller_conversion();
}
