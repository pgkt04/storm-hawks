#include "startup_c.hpp"
#include "integer/call_policy.hpp"

#include <cstdio>
#include <cstdlib>

// Synthetic guest words only; no client bytes are loaded or run.
namespace {
using namespace whole::startup_c;
using pcode::Status;
using Rights = GuestMemory::Rights;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #expr); std::abort(); } } while (false)

constexpr pcode::Site setup{0, 0, pcode::Site::whole_instruction};
constexpr u32 page = GuestMemory::page_size;
constexpr Stack stack{0x00100000, 0x00101000};
constexpr u32 slot = 0x00100f00;
constexpr std::size_t depth = 2;
constexpr Registers entry{0xaaaaaaaa, 0x11, slot, 0x00100fc0, 0x22, 0x33};
constexpr u32 rdata = table_begin / page * page;

void put(GuestMemory& ram, u32 address, u32 value) {
    CHECK(ram.store(setup, address, value) == Status::ok);
}

struct Guest {
    GuestMemory ram;
    Walk walk{ram, stack};

    explicit Guest(u32 esp = slot) {
        CHECK(ram.map_page(setup, stack.begin, Rights::read_write) == Status::ok);
        CHECK(ram.map_page(setup, rdata, Rights::read_write) == Status::ok);
        put(ram, esp, call_c.resume);
        put(ram, esp + 4, table_begin);
        put(ram, esp + 8, table_end);
        for (u32 i = 0; i < table.size(); ++i) put(ram, table_begin + 4 * i, table[i].word);
    }
};

Return returned(std::size_t index, u32 eax) {
    Return r{table[index].return_site, 0, depth, entry};
    r.regs.eax = eax;
    return r;
}
bool enters(const Result& r, Callback which) {
    const auto* e = std::get_if<EnterCallback>(&r);
    return e && e->entry == which;
}
bool finishes(const Result& r, u32 eax) {
    const auto* f = std::get_if<HelperReturn>(&r);
    return f && f->eax == eax;
}
bool refuses(const Result& r, Refusal why, Status memory = Status::ok) {
    const auto* f = std::get_if<Refused>(&r);
    return f && f->why == why && f->memory == memory;
}
void start(Guest& g) { CHECK(enters(g.walk.begin(call_c, entry, depth), Callback::runtime_setup)); }

void ordered_success() {
    Guest g;
    start(g);
    CHECK(enters(g.walk.callback_return(returned(1, 0)), Callback::sse2_probe));
    CHECK(finishes(g.walk.callback_return(returned(2, 0)), 0));
    CHECK(refuses(g.walk.callback_return(returned(2, 0)), Refusal::wrong_phase));
}

void first_failure_keeps_exact_eax() {
    for (u32 eax : {1u, 0x100u, 0x80000000u, 0xffffffffu}) {
        Guest first;
        start(first);
        CHECK(finishes(first.walk.callback_return(returned(1, eax)), eax));
        CHECK(refuses(first.walk.callback_return(returned(2, 0)), Refusal::wrong_phase));
        Guest second;
        start(second);
        CHECK(enters(second.walk.callback_return(returned(1, 0)), Callback::sse2_probe));
        CHECK(finishes(second.walk.callback_return(returned(2, eax)), eax));
    }
}

void constructors_are_always_denied() {
    for (const Call& call : {call_cpp, Call{call_cpp.site, call_c.target, call_c.resume},
                             Call{call_c.site, call_cpp.target, call_c.resume},
                             Call{call_c.site, call_c.target, call_cpp.resume}}) {
        Guest g; // otherwise a perfectly valid C frame and table
        CHECK(refuses(g.walk.begin(call, entry, depth), Refusal::constructor_dispatch));
        CHECK(refuses(g.walk.begin(call_c, entry, depth), Refusal::wrong_phase));
    }
    Guest midway;
    start(midway);
    CHECK(refuses(midway.walk.begin(call_cpp, entry, depth), Refusal::constructor_dispatch));
    CHECK(refuses(midway.walk.callback_return(returned(1, 0)), Refusal::wrong_phase));
    Guest swapped; // the C site handed the constructor table
    put(swapped.ram, slot + 4, 0x008a4a48);
    put(swapped.ram, slot + 8, 0x008a68d0);
    CHECK(refuses(swapped.walk.begin(call_c, entry, depth), Refusal::wrong_arguments));
}

void calls_and_phases() {
    for (const Call& call : {Call{call_c.site + 1, call_c.target, call_c.resume},
                             Call{call_c.site, u32(Callback::runtime_setup), call_c.resume},
                             Call{call_c.site, call_c.target, call_c.resume + 1}, Call{0, 0, 0}}) {
        Guest g;
        CHECK(refuses(g.walk.begin(call, entry, depth), Refusal::wrong_call));
    }
    Guest early;
    CHECK(refuses(early.walk.callback_return(returned(1, 0)), Refusal::wrong_phase));
    Guest twice;
    start(twice);
    CHECK(refuses(twice.walk.begin(call_c, entry, depth), Refusal::wrong_phase));
    Guest shallow;
    CHECK(refuses(shallow.walk.begin(call_c, entry, 0), Refusal::bad_depth));
}

// One flipped bit in any checked word is caught on entry and after either callback.
void every_guest_word_is_bound() {
    struct Word { u32 address; Refusal why; };
    constexpr std::array<Word, 6> words{{
        {slot, Refusal::wrong_resume}, {slot + 4, Refusal::wrong_arguments}, {slot + 8, Refusal::wrong_arguments},
        {table_begin, Refusal::wrong_table}, {table_begin + 4, Refusal::wrong_table},
        {table_begin + 8, Refusal::wrong_table}}};
    for (const auto& word : words) {
        for (unsigned bit = 0; bit < 32; ++bit) {
            for (std::size_t when = 0; when < 3; ++when) {
                Guest g;
                if (when) start(g);
                if (when == 2) CHECK(enters(g.walk.callback_return(returned(1, 0)), Callback::sse2_probe));
                u32 value = 0;
                CHECK(g.ram.load(setup, word.address, value) == Status::ok);
                put(g.ram, word.address, value ^ (1u << bit));
                CHECK(refuses(when ? g.walk.callback_return(returned(when, 0))
                                   : g.walk.begin(call_c, entry, depth), word.why));
                put(g.ram, word.address, value); // restoring the word does not revive the walk
                CHECK(refuses(g.walk.callback_return(returned(1, 0)), Refusal::wrong_phase));
            }
        }
    }
}

void callback_return_state() {
    const auto rejects = [](auto change, Refusal why) {
        for (std::size_t index : {std::size_t{1}, std::size_t{2}}) {
            Guest g;
            start(g);
            if (index == 2) CHECK(enters(g.walk.callback_return(returned(1, 0)), Callback::sse2_probe));
            Return r = returned(index, 0);
            change(r);
            CHECK(refuses(g.walk.callback_return(r), why));
        }
    };
    rejects([](Return& r) { r.site = r.site == table[1].return_site ? table[2].return_site : table[1].return_site; },
            Refusal::wrong_return_site);
    rejects([](Return& r) { r.cleanup = 8; }, Refusal::wrong_return_site);
    rejects([](Return& r) { ++r.depth; }, Refusal::bad_depth); // a nested RET is not the callback's
    rejects([](Return& r) { --r.depth; }, Refusal::bad_depth);
    rejects([](Return& r) { r.regs.esp -= 4; }, Refusal::wrong_slot);
    rejects([](Return& r) { r.regs.esp += 4; }, Refusal::wrong_slot);
    rejects([](Return& r) { ++r.regs.ebx; }, Refusal::lost_register);
    rejects([](Return& r) { ++r.regs.ebp; }, Refusal::lost_register);
    rejects([](Return& r) { ++r.regs.esi; }, Refusal::lost_register);
    rejects([](Return& r) { ++r.regs.edi; }, Refusal::lost_register);
}

void stack_window() {
    for (u32 esp : {stack.begin, stack.end - 12}) {
        Guest g(esp);
        Registers regs = entry;
        regs.esp = esp;
        CHECK(enters(g.walk.begin(call_c, regs, depth), Callback::runtime_setup));
    }
    for (u32 esp : {0u, stack.begin - 4, slot + 1, slot + 2, stack.end - 8, stack.end, 0xfffffffcu}) {
        Guest g;
        Registers regs = entry;
        regs.esp = esp;
        CHECK(refuses(g.walk.begin(call_c, regs, depth), Refusal::bad_stack));
    }
    for (Stack bad : {Stack{stack.end, stack.begin}, Stack{slot, slot}}) {
        Guest g;
        Walk walk(g.ram, bad);
        CHECK(refuses(walk.begin(call_c, entry, depth), Refusal::bad_stack));
    }
}

void memory_rights() {
    GuestMemory none;
    Walk unmapped(none, stack);
    CHECK(refuses(unmapped.begin(call_c, entry, depth), Refusal::unreadable, GuestMemory::unmapped));

    // Whole pages supplied up front, so the walk can be given no write access at all.
    std::array<pcode::u8, page> frame{}, data{};
    const auto fill = [](std::array<pcode::u8, page>& bytes, u32 at, u32 value) {
        std::memcpy(bytes.data() + at % page, &value, sizeof(value));
    };
    fill(frame, slot, call_c.resume);
    fill(frame, slot + 4, table_begin);
    fill(frame, slot + 8, table_end);
    for (u32 i = 0; i < table.size(); ++i) fill(data, table_begin + 4 * i, table[i].word);
    GuestMemory ro;
    CHECK(ro.map_page(setup, stack.begin, Rights::read, frame) == Status::ok);
    CHECK(ro.map_page(setup, rdata, Rights::read, data) == Status::ok);
    Walk walk(ro, stack);
    CHECK(enters(walk.begin(call_c, entry, depth), Callback::runtime_setup));
    CHECK(enters(walk.callback_return(returned(1, 0)), Callback::sse2_probe));
    CHECK(finishes(walk.callback_return(returned(2, 0)), 0));
    CHECK(!ro.last_fault()); // not even a refused store was attempted

    GuestMemory hidden;
    CHECK(hidden.map_page(setup, stack.begin, Rights::read, frame) == Status::ok);
    CHECK(hidden.map_page(setup, rdata, Rights::write, data) == Status::ok);
    Walk denied(hidden, stack);
    CHECK(refuses(denied.begin(call_c, entry, depth), Refusal::unreadable, GuestMemory::denied));
}

// The unmodified shadow policy keeps one helper frame across both callbacks. The edge exists in
// this test only; without it the policy refuses the call and there is no walk to begin.
void shadow_frame_composition() {
    using namespace pcode::integer;
    using Policy = CallPolicy<8>;
    constexpr u32 text_lo = 0x00401000, text_hi = 0x008a3000, before = slot + 4;
    Policy closed(text_lo, text_hi, stack.begin, stack.end, 16, {});
    CHECK(closed.call(CallKind::direct, call_c.site, call_c.target, call_c.resume, before).status ==
          CallStatus::unknown);

    constexpr std::array<CallEdge, 2> edges{{
        {call_c.site, call_c.target, call_c.resume}, {0x006958aa, 0x0069584a, 0x006958af}}};
    Policy policy(text_lo, text_hi, stack.begin, stack.end, 16, edges);
    const auto called = policy.call(CallKind::direct, call_c.site, call_c.target, call_c.resume, before);
    CHECK(called.status == CallStatus::ok && called.esp == slot);
    Guest g;
    CHECK(enters(g.walk.begin(call_c, entry, policy.depth()), Callback::runtime_setup));
    Return r = returned(1, 0);
    r.depth = policy.depth();
    CHECK(enters(g.walk.callback_return(r), Callback::sse2_probe));
    // The second callback's own nested call still fits below the shared slot.
    CHECK(policy.call(CallKind::direct, 0x006958aa, 0x0069584a, 0x006958af, slot).status == CallStatus::ok);
    CHECK(policy.ret(0x006958af, slot - 4).status == CallStatus::ok);
    r = returned(2, 0);
    r.depth = policy.depth();
    CHECK(finishes(g.walk.callback_return(r), 0));
    u32 resume = 0;
    CHECK(g.ram.load(setup, slot, resume) == Status::ok);
    const auto left = policy.ret(resume, slot);
    CHECK(left.status == CallStatus::ok && left.pc == call_c.resume && left.esp == before && !policy.depth());
}
} // namespace

int main() {
    ordered_success();
    first_failure_keeps_exact_eax();
    constructors_are_always_denied();
    calls_and_phases();
    every_guest_word_is_bound();
    callback_return_state();
    stack_window();
    memory_rights();
    shadow_frame_composition();
}
