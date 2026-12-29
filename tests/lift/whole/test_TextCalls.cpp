// Synthetic instruction sites and RAM only; link the real whole/service.cpp
// and whole/program.cpp. No PE, generated block, loader or host input provider.
#include "text_calls.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>

namespace whole {
LocalInput sample_input() { std::abort(); }  // A string call must never sample the host.
}

namespace {
using namespace whole;
namespace tc = whole::text_calls;
#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "failed on line %d\n", __LINE__); std::abort(); } } while (false)

constexpr u32 owner = 0x1000, callee = 0x2000, load_pc = 0x1080, call1 = 0x1090, call2 = 0x109a;
constexpr u32 stack_lo = 0x3000, top = 0x3080, stack_hi = 0x4000, text = 0x5000, delim = text + 5;
constexpr u32 sentinel = 0xccaa2266u;
constexpr tc::Definition token{owner, load_pc, 0x8a46bc, 28};
constexpr tc::Definition move{owner, load_pc, 0x8a4590, 12};
constexpr tc::Use first{token, call1}, second{token, call2};
constexpr Site setup{owner, 1, Site::whole_instruction};
constexpr CallEdge edge{call2, callee, call2 + 5};
constexpr std::array<unsigned, 6> volatile_flags{512, 514, 516, 518, 519, 523};

struct Fixture : Client {
    Fixture() : Client({&edge, 1}, owner, 0x3000, stack_lo, stack_hi, 200) {
        using Rights = GuestMemory::Rights;
        CHECK(ram.map_page(setup, stack_lo, Rights::read_write) == Status::ok);
        constexpr std::array<u8, 7> bytes{'a','b',',','c',0,',',0};
        CHECK(ram.map_page(setup, text, Rights::read_write, bytes) == Status::ok);
        word(top - 4, sentinel);
        word(top, text);
        word(top + 4, delim);
        Step s(*this, owner, 1);
        s.put(esp, 4, top);
        s.put(0, 4, sentinel);
        s.put(token.reg_offset, 4, 0xda7ab11du);
        s.set_flag(522, 1); // DF must remain known across both forms of local call
        for (auto flag : volatile_flags) s.set_flag(flag, 1);
        s.retire();
        xmm[2] = xmm_load_scalar(0x12345678);
    }
    void word(u32 at, u32 value) { CHECK(ram.store(setup, at, value) == Status::ok); }
    template<class T> T peek(u32 at) {
        T result{};
        CHECK(ram.load(setup, at, result) == Status::ok);
        return result;
    }
    void bind(const tc::Definition& d = token) { tc::bind(*this, d.owner, d.load_pc, d); }
    void invoke(const tc::Use& use) { tc::invoke(*this, use.definition.owner, use.call_pc, use); }
    Word reg(unsigned off) { return Step(*this, owner, 1).reg(off, 4); }
};

template<class F> bool blocked(u32 site, F body) {
    try { body(); } catch (const Blocked& b) { return b.site == site; }
    return false;
}
template<class F> bool faulted(u32 pc, Stop reason, F body) {
    try { body(); } catch (const Fault& f) { return f.pc == pc && f.reason == reason; }
    return false;
}

void tokens_and_real_abi() {
    Fixture f;
    const auto budget = f.remaining;
    f.bind();
    CHECK(f.remaining == budget - 1 && f.xmm[2].known == xmm_all_lanes);
    for (auto off : volatile_flags) CHECK(Step(f, owner, 1).flag(off) == 1);
    f.invoke(first);
    CHECK(f.remaining == budget - 2 && f.reg(0) == text && f.reg(esp) == top);
    CHECK(f.policy.depth() == 0 && f.peek<u32>(top - 4) == call1 + 2);
    CHECK(f.peek<u8>(text + 2) == 0 && f.environment.token_cursor == text + 3);
    CHECK(f.peek<u32>(top) == text && f.peek<u32>(top + 4) == delim);
    CHECK(f.xmm[2].known == 0 && Step(f, owner, 1).flag(522) == 1);
    for (auto off : volatile_flags) CHECK(!f.regs.known.defined(off));

    f.word(top, 0); // actual strtok continuation on the same guest environment
    f.invoke(second);
    CHECK(f.remaining == budget - 3 && f.reg(0) == text + 3 && f.peek<u32>(top - 4) == call2 + 2);
    CHECK(f.environment.token_cursor == text + 4 && !f.ram.last_fault());  // IAT was never mapped or read
}

void second_approved_slot() {
    Fixture f;
    f.word(top, text + 1);
    f.word(top + 4, text);
    f.word(top + 8, 4);
    f.bind(move);
    f.invoke({move, call2});
    CHECK(f.reg(0) == text + 1 && f.peek<u32>(text + 1) == 0x632c6261u); // overlapping memmove
    CHECK(f.reg(esp) == top && f.peek<u32>(top - 4) == call2 + 2);
}

void mismatches_and_missing_definitions() {
    Fixture f;
    CHECK(blocked(call1, [&]{ f.invoke(first); })); // direct entry at use, no load
    auto d = token;
    ++d.slot;
    CHECK(blocked(load_pc, [&]{ f.bind(d); }));
    d = token;
    d.reg_offset = esp;
    CHECK(faulted(load_pc, Stop::unsupported, [&]{ f.bind(d); }));
    CHECK(blocked(load_pc + 1, [&]{ tc::bind(f, owner, load_pc + 1, token); }));
    f.bind();
    const auto budget = f.remaining;
    for (unsigned mutation = 0; mutation < 4; ++mutation) {
        auto u = first;
        if (mutation == 0) u.definition.reg_offset = 24;
        if (mutation == 1) u.definition.slot = move.slot;   // a different *approved* service
        if (mutation == 2) ++u.definition.load_pc;
        if (mutation == 3) ++u.definition.owner;
        CHECK(blocked(call1, [&]{ f.invoke(u); }));
    }
    CHECK(blocked(call1 + 1, [&]{ tc::invoke(f, owner, call1 + 1, first); }));
    CHECK(blocked(call1, [&]{ tc::invoke(f, callee, call1, first); }));
    f.regs.gpr[31] = 1; // corrupt one byte out of band; metadata alone may not dispatch it
    CHECK(blocked(call1, [&]{ f.invoke(first); }));
    CHECK(f.remaining == budget && f.reg(0) == sentinel && f.peek<u32>(top - 4) == sentinel);
    CHECK(f.peek<u8>(text + 2) == ',' && f.environment.token_cursor == 0);
}

void no_numeric_alias_or_forgery() {
    Fixture f;
    f.bind();
    const auto budget = f.remaining;
    for (unsigned i = 0; i < 4; ++i)
        CHECK(faulted(call1, Stop::unsupported, [&]{ (void)Step(f, call1, 1).reg(token.reg_offset + i, 1); }));
    CHECK(faulted(call1, Stop::unsupported, [&]{ (void)Step(f, call1, 1).reg(token.reg_offset, 4); }));
    CHECK(faulted(call1, Stop::unsupported, [&]{ Step(f, call1, 1).put(token.reg_offset, 2, 0); }));
    CHECK(faulted(call1, Stop::unsupported, [&]{ Step(f, call1, 1).put(token.reg_offset - 1, 2, 0); }));
    CHECK(faulted(load_pc, Stop::unsupported, [&]{ f.bind(move); }));  // cannot forget a different sealed GPR
    CHECK(f.remaining == budget);

    // A fault after a staged full overwrite does NOT kill a still-reaching def.
    CHECK(faulted(call1, Stop::memory, [&]{
        Step s(f, call1, 1);
        s.put(token.reg_offset, 4, 42);
        s.store(0x7000, 4, 1);
        s.retire();
    }));
    f.invoke(first);
    CHECK(f.reg(0) == text);
    for (u32 forged : {0u, token.slot, token.load_pc}) {
        f.bind();
        Step s(f, call1, 1);
        s.put(token.reg_offset, 4, forged);
        s.retire();
        CHECK(f.reg(token.reg_offset) == forged);   // overwrote all four bytes
        CHECK(blocked(call2, [&]{ f.invoke(second); })); // even an identical zero backing is not the type
    }
}

void enclosing_frame_and_owner() {
    Fixture f;
    const auto entered = Step(f, call2, 5).call(owner, callee, call2 + 5);
    CHECK(entered.owner == callee && f.reg(esp) == top - 4);
    const tc::Definition nested{callee, callee + 4, token.slot, token.reg_offset};
    f.bind(nested);
    const u32 pc = callee + 16;
    CHECK(faulted(pc, Stop::unsupported, [&]{ (void)Step(f, pc, 1).ret(0); }));
    CHECK(f.policy.depth() == 1 && f.peek<u32>(top - 4) == call2 + 5);

    // Stack memory is mapped and the argument area ends inside stack_hi, but
    // the second word is the enclosing ordinary return. It must not be read.
    Step s(f, callee, 1);
    s.put(esp, 4, top - 8);
    s.retire();
    CHECK(faulted(pc, Stop::bad_call, [&]{ f.invoke({nested, pc}); }));
    CHECK(f.policy.depth() == 1 && f.peek<u32>(top - 4) == call2 + 5 && f.reg(0) == sentinel);

    // A cross-owner tail transfer must stop before entering the other block.
    const Block b{owner, owner + 1, owner, +[](Client&, u32 at) -> Transfer { return {owner, at}; }};
    const Program image{owner, {&b, 1}, {}};
    CHECK(blocked(owner, [&]{ (void)dispatch(image, f, {owner, owner}); }));
}

void refused_frames_and_calls() {
    Fixture f;
    f.bind();
    f.word(top + 4, top - 4); // return with pc+2 would alias a byte read by strtok
    const auto before = f.remaining;
    CHECK(blocked(call1, [&]{ f.invoke(first); }));
    CHECK(f.remaining == before && f.environment.token_cursor == 0 && f.peek<u32>(top - 4) == sentinel);
    CHECK(f.xmm[2].known == xmm_all_lanes && f.reg(0) == sentinel);
    for (auto off : volatile_flags) CHECK(Step(f, owner, 1).flag(off) == 1);
    CHECK(faulted(call2, Stop::unsupported, [&]{ (void)Step(f, call2, 5).call(owner, callee, call2 + 5); }));
    CHECK(f.remaining == before && f.policy.depth() == 0 && f.reg(esp) == top);

    Step s(f, owner, 1);
    s.put(esp, 4, stack_hi - 4); // two cdecl arguments won't fit
    s.retire();
    CHECK(faulted(call1, Stop::bad_call, [&]{ f.invoke(first); }));
    CHECK(f.remaining == before - 1 && f.peek<u32>(stack_hi - 8) == 0);
}
}

int main() {
    tokens_and_real_abi();
    second_approved_slot();
    mismatches_and_missing_definitions();
    no_numeric_alias_or_forgery();
    refused_frames_and_calls();
    enclosing_frame_and_owner();
}
