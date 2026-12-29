// Synthetic Client and RAM, linked to whole/service.cpp. Only the permit labels
// come from the sealed table. No generated code, dispatch, save or host sampler.
#include "service.hpp"
#include "mutex_sites.hpp"
#include "anon_mutex.hpp"
#include "text_calls.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <optional>
#include <utility>

namespace whole {
LocalInput sample_input() { std::abort(); }
}

namespace {
using namespace whole;
using Rights = GuestMemory::Rights;
using Band = anon_mutex::WordSpace;
using mutex_guest::Rule;
constexpr Rule selected = mutex_guest::rules[0];
constexpr Rule another = mutex_guest::rules[std::size(mutex_guest::rules) - 1];
constexpr Site setup{0x1510, 1, Site::whole_instruction};
constexpr CallEdge enclosing{0x1600, 0x1700, 0x1605};
constexpr u32 page = GuestMemory::page_size, sp = 0x34000, thread = 73, mark = 0xbad0cafe;
constexpr Rights rw = Rights::read_write;
constexpr u32 base(u32 address) { return address - address % page; }
constexpr unsigned clobbered[]{512, 514, 516, 518, 519, 523};
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "CreateProof:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

struct Probe : Client {
    // The seam separates the return slot from all three argument words.
    explicit Probe(u32 seam = sp, Rights below = rw, Rights data = rw)
        : Client({&enclosing, 1}, 0x1000, 0x2000, seam - page, seam + 2*page, 24) {
        stack = {seam - page, seam + 2*page};
        for (u32 p = stack.begin; p < stack.end; p += page)
            CHECK(ram.map_page(setup, p, p < seam ? below : rw) == Status::ok);
        if (selected.cell < stack.begin || selected.cell >= stack.end)
            CHECK(ram.map_page(setup, base(selected.cell), data) == Status::ok);
        mutexes.emplace(ram);
        CHECK(mutexes->ready(ram));
        environment.input = {9, 10, 11, 12, 13, thread};
        regs.gpr.fill(0x5a);
        pointer(seam);
        for (unsigned bit : clobbered) regs.known.define(bit);
        regs.known.define(522); // DF, outside the volatile set
        xmm[4].known = xmm_all_lanes;
        xmm[4].lanes.fill(mark);
        mxcsr = 0x1f80;
        X87Unit::Image fp{};
        fp.cw = 0x037f; fp.sw = 0x4020; fp.known = FpStatus::conditions;
        CHECK(x87.restore(fp) == Status::ok);
    }
    void pointer(u32 value) { std::memcpy(regs.gpr.data() + esp, &value, sizeof(value)); }
    u32 raw(unsigned offset) const {
        u32 value;
        std::memcpy(&value, regs.gpr.data() + offset, sizeof(value));
        return value;
    }
    void put(u32 at, u32 value) { CHECK(ram.store(setup, at, value) == Status::ok); }
    u32 word(u32 at) {
        u32 value{};
        CHECK(ram.load(setup, at, value) == Status::ok);
        return value;
    }
    void check_input(const LocalInput& input) const {
        const auto& now = environment.input;
        CHECK(now.filetime == input.filetime && now.ticks_ms == input.ticks_ms && now.counter == input.counter &&
              now.frequency == input.frequency && now.process_id == input.process_id && now.thread_id == input.thread_id);
    }
    // Observe each byte separately: an unreadable final argument byte must not
    // hide a partial change elsewhere. RAM's last-fault diagnostic may change.
    auto frame_bytes(u32 cell) {
        std::array<std::pair<Status, u8>, 20> bytes{};
        const u32 pointer_value = raw(esp);
        for (u32 i = 0; i < bytes.size(); ++i) {
            const u32 where = i < 16 ? pointer_value - 4 + i : cell + (i - 16);
            bytes[i].first = ram.load(setup, where, bytes[i].second);
        }
        return bytes;
    }
    template<class Call>
    void unchanged(Call call, Rule row = selected, std::optional<Stop> fault = {}, Status memory = Status::ok) {
        const auto before = regs;
        const auto fp = x87.snapshot();
        const auto lanes = xmm;
        const auto input = environment.input;
        const auto bytes = frame_bytes(row.cell);
        const auto budget = remaining, shadow = policy.remaining();
        const auto depth = policy.depth();
        const auto owner = opaque_owner();
        const bool available = ram.can_watch_word(row.cell);
        try { call(); CHECK(false); }
        catch (const Blocked& b) { CHECK(!fault && b.site == row.pc); }
        catch (const Fault& f) {
            CHECK(fault == f.reason && f.pc == row.pc && f.memory == memory);
            if (f.reason == Stop::bad_call) CHECK(f.call == CallStatus::stack_bounds);
        }
        CHECK(remaining == budget && policy.remaining() == shadow && policy.depth() == depth);
        CHECK(regs.gpr == before.gpr && regs.gpr_known == before.gpr_known && regs.flags == before.flags);
        for (unsigned i = flags_base; i < flags_end; ++i) CHECK(regs.known.defined(i) == before.known.defined(i));
        for (unsigned i = 0; i < xmm.size(); ++i)
            CHECK(xmm[i].known == lanes[i].known && xmm[i].lanes == lanes[i].lanes);
        const auto after = x87.snapshot();
        CHECK(after.cw == fp.cw && after.sw == fp.sw && after.known == fp.known && mxcsr == 0x1f80u);
        CHECK(opaque_owner() == owner && bytes == frame_bytes(row.cell) && available == ram.can_watch_word(row.cell));
        check_input(input);
    }
    void refuse(Rule row = selected, std::optional<Stop> fault = {}, Status memory = Status::ok) {
        unchanged([&] { local_call(*this, row.pc, Service::mutex_create); }, row, fault, memory);
    }
    u32 issue(Rule row = selected) {
        CHECK(ram.can_watch_word(row.cell) && word(row.cell) == 0);
        put(sp - 8, mark); put(sp - 4, ~mark); put(sp + 12, mark);
        const auto before = regs;
        const auto input = environment.input;
        const auto budget = remaining, shadow = policy.remaining();
        local_call(*this, row.pc, Service::mutex_create);
        CHECK(remaining == budget - 1 && policy.remaining() == shadow && policy.depth() == 0);
        CHECK(raw(esp) == sp + 12 && word(sp - 4) == row.pc + 6);
        CHECK(word(sp - 8) == mark && word(sp + 12) == mark && !word(sp) && !word(sp + 4) && !word(sp + 8));
        CHECK(regs.gpr_known == ((before.gpr_known & ~0xfffu) | 0xfu));
        for (unsigned i = 12; i < regs.gpr.size(); ++i)
            if (i < esp || i >= esp + 4) CHECK(regs.gpr[i] == before.gpr[i]);
        for (unsigned bit : clobbered) CHECK(!regs.known.defined(bit));
        CHECK(regs.known.defined(522) && regs.flags[522 - flags_base] == 0);
        for (const auto& lane : xmm) CHECK(!lane.known);
        const auto fp = x87.snapshot();
        CHECK(!fp.known && fp.cw == 0x037f && fp.sw == 0x4020 && mxcsr == 0x1f80u);
        check_input(input);
        const u32 result = raw(0);
        CHECK(result > Band::band_begin && result < Band::band_end && result % 4 == 0);
        u32 untouched = mark;
        CHECK(ram.load(setup, result, untouched) == GuestMemory::denied && untouched == mark);
        CHECK(ram.store(setup, result, mark) == GuestMemory::denied);
        CHECK(ram.map_page(setup, base(result), rw) == GuestMemory::alias);
        CHECK(!ram.can_watch_word(row.cell) && word(row.cell) == 0);
        CHECK(!mutexes->witnessed(ram, input.thread_id, row.pc, row.save, row.cell));
        return result;
    }
};

void admission() {
    Probe m;
    const auto first = m.issue();
    m.pointer(sp); m.put(sp - 4, mark);
    m.refuse(); // even before any save, an issued tuple is spent
    if (base(another.cell) != base(selected.cell))
        CHECK(m.ram.map_page(setup, base(another.cell), rw) == Status::ok);
    ++m.environment.input.thread_id;
    m.refuse(another);
    m.environment.input.thread_id = thread;
    CHECK(m.issue(another) != first);

    Probe other;
    auto miss = selected; ++miss.pc;
    other.refuse(miss);
    other.environment.input.thread_id = 0;
    other.refuse();
    other.environment.input.thread_id = thread + 1;
    for (u32 i = 0; i < 3; ++i) {
        other.put(sp + 4*i, 0x80000000u);
        other.refuse();
        other.put(sp + 4*i, 0);
    }
    // No refusal may have bound a thread, consumed an issue, or armed a watch.
    other.environment.input.thread_id = thread;
    other.regs.gpr_known &= ~0xfffu;
    other.remaining = 1;
    CHECK(other.issue() == first && !other.remaining);
}

void preflight() {
    { Probe m; m.remaining = 0; m.refuse(selected, Stop::exhausted); }
    { Probe m; m.regs.gpr_known &= ~(1u << (esp + 3)); m.refuse(selected, Stop::undefined_gpr); }
    { Probe m; m.pointer(sp + 1); m.refuse(selected, Stop::bad_call); }
    { Probe m; m.stack.begin = sp; m.refuse(selected, Stop::bad_call); }
    { Probe m(sp, Rights::read); m.refuse(selected, Stop::memory, GuestMemory::denied); }
    {
        Probe m;
        CHECK(m.ram.store_partial(setup, sp + 11, {}, 1) == Status::ok);
        m.refuse(selected, Stop::memory, GuestMemory::uninitialized);
        CHECK(m.ram.store(setup, sp + 11, u8{0}) == Status::ok);
        m.issue();
    }
    for (u32 offset : {0u, 4u, 8u, 12u}) {
        Probe m(base(selected.cell));
        m.pointer(selected.cell + 4 - offset); // cell is the pending slot or an argument
        CHECK(m.policy.fits_service(m.raw(esp), 12) && m.ram.can_watch_word(selected.cell));
        m.refuse(selected, Stop::bad_call);
    }
    {
        Probe m;
        CHECK(m.policy.call(CallKind::direct, enclosing.site, enclosing.target, enclosing.resume, sp + 12).status == CallStatus::ok);
        m.refuse(selected, Stop::bad_call); // third argument crosses the shadow ceiling
    }
}

void authority() {
    { Probe m; m.mutexes.reset(); m.refuse(); }
    { Probe m; m.mutexes.emplace(m.ram); CHECK(!m.mutexes->ready(m.ram)); m.refuse(); }
    { GuestMemory foreign; Probe m; m.mutexes.emplace(foreign); m.refuse(); }
    { Probe m; m.ram = GuestMemory(m.ram); m.refuse(); }
    { Probe m(sp, rw, Rights::read); m.refuse(); }
    { Probe m; m.put(selected.cell, mark); m.refuse(); }
    {
        Probe m;
        CHECK(m.ram.can_watch_word(selected.cell));
        m.ram.watch_word(selected.cell, 0x1720, mark); // unrelated claim, still a zero dword
        m.refuse();
    }
    { Probe m; m.init.emplace(m.ram, m.stack); m.refuse(); }
    {
        Probe m;
        CHECK(m.policy.call(CallKind::direct, enclosing.site, enclosing.target, enclosing.resume, sp + 32).status == CallStatus::ok);
        m.init_frame = m.policy.hold_return();
        CHECK(m.policy.balanced_hold(m.init_frame) && m.policy.fits_service(sp, 12));
        m.refuse();
        CHECK(m.policy.balanced_hold(m.init_frame));
    }
    {
        Probe m;
        constexpr ImportDefinition seal{0x1800, 0x1808, 0x7000, 24};
        Step(m, seal.load_pc, 6).retire_import(seal); // install only synthetic opaque metadata
        m.refuse();
        CHECK(Step(m, setup.va, 1).holds_import(seal));
        // The sealed-register entry is not another selector for this service.
        const text_calls::Use use{seal, selected.pc};
        for (u32 owner : {seal.owner + 1, seal.owner})
            m.unchanged([&] { text_calls::invoke(m, owner, use.call_pc, use); });
        m.regs.gpr[seal.reg_offset + 3] = 1; // broken backing is not authority either
        m.refuse();
        m.unchanged([&] { text_calls::invoke(m, seal.owner, use.call_pc, use); });
    }
}
} // namespace

int main() {
    admission();
    preflight();
    authority();
}
