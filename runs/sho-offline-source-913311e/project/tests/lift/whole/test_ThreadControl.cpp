// Link whole/service.cpp only. Permit labels and required offsets are metadata;
// neither caller is run. All RAM contents, callers and observations are synthetic.
#include "thread_value.hpp"
#include "text_calls.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <optional>
#include <tuple>
#include <utility>

namespace whole {
LocalInput sample_input() { std::abort(); }
}

namespace {
using namespace whole;
using R = GuestMemory::Rights;
constexpr Site setup{0x441200, 1, Site::whole_instruction}, permit{0x626a39, 6, Site::whole_instruction};
constexpr u32 page = GuestMemory::page_size, low = 0x154000, sp = low + page, high = low + 3*page;
constexpr u32 slot = sp + 0x3c, mark = 0xc003a257, thread = 71, other = 89;
constexpr u32 global = 0xa67cb8, extra = 0xa67cc8, pseudo = 0xfffffffeu, last = 0xfffff000u;
constexpr unsigned df = 0x20a, arithmetic[]{512, 514, 516, 518, 519, 523}, saved[]{28, 24, 20, 12};
struct Parent { CallEdge edge; u32 owner, room; };
constexpr Parent first{{0x626b33, 0x626a30, 0x626b38}, 0x626b20, 0};
constexpr Parent second{{0x626b74, 0x626a30, 0x626b79}, 0x626b50, 8};
constexpr CallEdge outer_a{0x484003, first.owner, 0x484008}, outer_b{0x484014, second.owner, 0x484019};
constexpr CallEdge edges[]{outer_a, first.edge, second.edge,
    {0x626b32, 0x626a30, 0x626b38}, {0x626b33, 0x626a31, 0x626b38}, {0x626b33, 0x626a30, 0x626b39}, outer_b};
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "ThreadControl:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

bool same_fp(const X87Unit::Image& a, const X87Unit::Image& b) {
    if (a.sw != b.sw || a.cw != b.cw || a.fip != b.fip || a.occupied != b.occupied || a.known != b.known) return false;
    for (unsigned i = 0; i < a.physical.size(); ++i)
        if (a.physical[i].bytes != b.physical[i].bytes) return false;
    return true;
}

struct Probe : Client {
    void put(u32 p, u32 value) { CHECK(ram.store(setup, p, value) == Status::ok); }
    u32 get(u32 p) {
        u32 value{};
        CHECK(ram.load(setup, p, value) == Status::ok);
        return value;
    }
    void reg(unsigned offset, u32 value) { std::memcpy(regs.gpr.data() + offset, &value, 4); }
    u32 raw(unsigned offset) const {
        u32 value;
        std::memcpy(&value, regs.gpr.data() + offset, 4);
        return value;
    }
    void shadow(CallEdge e, u32 owner, u32 at) {
        CHECK(policy.call(CallKind::direct, e.site, e.target, e.resume, at + 4).status == CallStatus::ok);
        callers[policy.depth() - 1] = owner;
        put(at, u32(e.resume));
    }
    explicit Probe(Parent p = first, R below = R::read_write, bool hold_outer = false)
        : Client(edges, 0x400000, 0x700000, low, high, 24) {
        stack = {low, high};
        for (u32 base = low; base < high; base += page)
            CHECK(ram.map_page(setup, base, base < sp ? below : R::read_write) == Status::ok);
        CHECK(ram.map_page(setup, exception_list_address, R::read_write) == Status::ok);
        put(exception_list_address, UINT32_MAX);
        put(exception_list_address + tib_stack_limit, low);
        put(exception_list_address + tib_stack_base, high);
        put(exception_list_address + tib_self, exception_list_address);
        CHECK(ram.map_page(setup, global - global % page, R::read_write) == Status::ok);
        put(global, mark); put(extra, p.owner == first.owner ? 0u : ~mark | 1u);
        if (below == R::read_write) { put(sp - 8, ~mark); put(sp - 4, mark); }
        put(sp, 1);
        reg(esp, sp); reg(0, 1); reg(4, mark); reg(8, ~mark);
        for (unsigned i = 0; i < 4; ++i) {
            reg(saved[i], mark + 7*i);
            put(sp + 4 + 4*i, raw(saved[i]));
        }
        if (p.owner) shadow(p.owner == first.owner ? outer_a : outer_b, 0x484000, slot + 4 + p.room);
        if (hold_outer) CHECK(policy.hold_return().depth() == 1);
        if (p.edge.site) shadow(p.edge, p.owner, slot);
        else put(slot, u32(first.edge.resume)); // plausible guest bytes, missing protected parent
        for (unsigned f : arithmetic) { regs.known.define(f); regs.flags[f - flags_base] = 1; }
        regs.known.define(df); regs.known.define(0x209); regs.flags[9] = 1;
        xmm[6].lanes = {5, 7, 11, 13}; xmm[6].known = xmm_all_lanes;
        X87Unit::Image image{};
        image.cw = 0x037f; image.sw = 0x4020; image.known = FpStatus::conditions;
        CHECK(x87.restore(image) == Status::ok);
        mxcsr = 0x1f80;
        environment.input = {3, 5, 7, 11, 13, thread}; counter_high_water = 17;
        mutexes.emplace(ram); thread_ref.emplace(ram);
    }

    // Keep byte visibility even when the last byte of a dword was withdrawn.
    // The last-fault diagnostic is not guest data.
    template<std::size_t N>
    auto bytes(u32 at) {
        std::array<std::pair<Status, u8>, N> out{};
        for (unsigned i = 0; i < N; ++i) out[i].first = ram.load(setup, at+i, out[i].second);
        return out;
    }
    auto conserved() {
        const auto& i = environment.input;
        return std::tuple{policy.depth(), policy.remaining(), policy.has_return_hold(), callers[0], callers[1],
            init_frame.depth(), init.has_value(), opaque_owner(), ram.snapshot_epoch(), mxcsr,
            i.filetime, i.ticks_ms, i.counter, i.frequency, i.process_id, i.thread_id, counter_high_water,
            bytes<4>(sp - 8), bytes<80>(sp), bytes<28>(exception_list_address), bytes<4>(global), bytes<4>(extra)};
    }
    bool accepts(u32 id) const { return mutexes && mutexes->accepts_thread(ram, id); }
    template<class F>
    void unchanged(Site at, F run, std::optional<Stop> fault = {}, Status memory = Status::ok) {
        const auto cpu = regs; const auto fp = x87.snapshot(); const auto lanes = xmm;
        const auto fixed = conserved(); const auto before = remaining;
        const auto pending = bytes<4>(sp - 4), live = bytes<4>(raw(esp) - 4);
        const auto ids = std::pair{accepts(thread), accepts(other)};
        try { run(); CHECK(false); }
        catch (const Blocked& e) { CHECK(!fault && e.site == at.va); }
        catch (const Fault& e) {
            CHECK(fault == e.reason && e.pc == at.va && e.memory == memory);
            if (e.reason == Stop::bad_call) CHECK(e.call == CallStatus::stack_bounds);
        }
        CHECK(remaining == before && conserved() == fixed && same_fp(fp, x87.snapshot()));
        CHECK(regs.gpr == cpu.gpr && regs.flags == cpu.flags && regs.gpr_known == cpu.gpr_known);
        for (unsigned f = flags_base; f < flags_end; ++f) CHECK(regs.known.defined(f) == cpu.known.defined(f));
        for (unsigned i = 0; i < xmm.size(); ++i) CHECK(xmm[i].lanes == lanes[i].lanes && xmm[i].known == lanes[i].known);
        CHECK(pending == bytes<4>(sp - 4) && live == bytes<4>(raw(esp) - 4));
        CHECK(ids.first == accepts(thread) && ids.second == accepts(other));
    }
    void refuse(std::optional<Stop> why = {}, Status memory = Status::ok, u32 label = permit.va) {
        unchanged({label, 6, Site::whole_instruction}, [&] { local_call(*this, label, Service::current_thread); }, why, memory);
    }
    void success() {
        const auto fixed = conserved(); const auto cpu = regs; auto image = x87.snapshot();
        const auto budget = remaining;
        local_call(*this, permit.va, Service::current_thread);
        CHECK(budget == remaining + 1 && conserved() == fixed);
        CHECK(raw(0) == pseudo && raw(0) != environment.input.thread_id && raw(esp) == sp);
        CHECK(get(sp - 4) == 0x626a3f && get(sp) == 1 && accepts(environment.input.thread_id));
        CHECK(regs.gpr_known == ((cpu.gpr_known & ~0xfffu) | 0xfu));
        for (unsigned i = 12; i < regs.gpr.size(); ++i) CHECK(regs.gpr[i] == cpu.gpr[i]);
        for (unsigned f : arithmetic) CHECK(!regs.known.defined(f));
        CHECK(regs.known.defined(df) && !regs.flags[df - flags_base] && regs.known.defined(0x209) && regs.flags[9]);
        image.known = 0;
        CHECK(same_fp(image, x87.snapshot()));
        for (const auto& x : xmm) CHECK(!x.known);
    }
};

void values() {
    for (Parent p : {first, second}) {
        Probe m(p);
        CHECK(m.policy.direct_frame(p.edge.site, p.edge.target, p.edge.resume, slot, p.room));
        m.put(exception_list_address, sp + 128); m.put(sp + 128, UINT32_MAX);
        if (p.owner == second.owner) m.regs.gpr_known &= ~0xff0u; // no ECX/EDX inputs
        m.success();
        CHECK(m.policy.direct_frame(p.edge.site, p.edge.target, p.edge.resume, slot, p.room));
        CHECK(!m.accepts(other));
        m.reg(0, 1); m.put(sp - 4, ~mark); m.environment.input.thread_id = other;
        m.refuse();
        m.environment.input.thread_id = thread; m.remaining = 1;
        m.success(); CHECK(!m.remaining);
    }
}

void history() {
    { Probe m; m.refuse({}, Status::ok, permit.va + 1); }
    { Probe m(Parent{}); m.refuse(); }
    { Probe m({{}, first.owner, 0}); m.refuse(); }
    for (auto i : {3u, 4u, 5u}) { Probe m({edges[i], first.owner, 0}); m.refuse(); }
    { Probe m; m.callers[1] = second.owner; m.refuse(); }
    { Probe m; m.put(slot, u32(second.edge.resume)); m.refuse(); }
    { Probe m; m.put(slot, 1); m.reg(esp, slot); m.refuse(Stop::bad_call); }
    { Probe m; m.reg(esp, sp - 4); m.put(sp - 4, 1); m.refuse(); }
    for (u32 gap : {4u, 12u}) { Probe m({second.edge, second.owner, gap}); m.refuse(); }
    { Probe m; m.put(sp, 0x80000001); m.refuse(); }
    { Probe m; m.reg(0, 0x101); m.refuse(); }
    { Probe m; m.regs.gpr_known &= ~8u; m.refuse(Stop::undefined_gpr); }
    { Probe m; m.put(global, mark - 1); m.refuse(); }
    { Probe m(second); m.put(extra, 0xfffffffeu); m.refuse(); }
    for (unsigned i = 0; i < 4; ++i) {
        Probe m;
        m.put(sp + 4 + 4*i, m.raw(saved[i]) ^ 0x80000000u); m.refuse();
        m.put(sp + 4 + 4*i, m.raw(saved[i]));
        m.regs.gpr_known &= ~(1u << saved[i]); m.refuse(Stop::undefined_gpr);
    }
    { Probe m; m.regs.known.invalidate(df); m.refuse(Stop::undefined_flag); }
    { Probe m; m.regs.flags[df - flags_base] = 1; m.refuse(); }
    { Probe m; m.init.emplace(m.ram, m.stack); m.refuse(); }
    { Probe m; m.init_frame = m.policy.hold_return(); m.refuse(); CHECK(m.policy.balanced_hold(m.init_frame)); }
    { Probe m(first, R::read_write, true); m.refuse(); }
    { Probe m, foreign; m.init_frame = foreign.policy.hold_return(); m.refuse(); }
    {
        Probe m;
        constexpr ImportDefinition tag{0x443000, 0x443008, 0x8a4078, 24};
        Step(m, tag.load_pc, 6).retire_import(tag);
        m.put(sp + 8, 0); // even matching opaque backing bytes are not proof
        m.refuse();
        m.unchanged(permit, [&] { text_calls::invoke(m, tag.owner, permit.va, {tag, permit.va}); });
        CHECK(Step(m, setup.va, 1).holds_import(tag));
    }
}

void pending() {
    { Probe m; m.remaining = 0; m.refuse(Stop::exhausted); }
    { Probe m; m.regs.gpr_known &= ~(1u << (esp + 2)); m.refuse(Stop::undefined_gpr); }
    { Probe m; m.reg(esp, sp + 1); m.refuse(Stop::bad_call); }
    { Probe m; m.reg(esp, low); m.refuse(Stop::bad_call); }
    { Probe m; m.stack.begin = sp; m.refuse(Stop::bad_call); }
    { Probe m(first, R::read); m.refuse(Stop::memory, GuestMemory::denied); }
    for (u32 address : {sp, sp + 4, slot, global, extra}) {
        Probe m(second);
        CHECK(m.ram.store_partial(setup, address + 3, {}, 1) == Status::ok);
        m.refuse(Stop::memory, GuestMemory::uninitialized);
    }
    for (auto offset : {tib_stack_limit, tib_stack_base, tib_self}) {
        Probe m; m.put(exception_list_address + offset, sp); m.refuse();
    }
    for (u32 link : {sp - 8, sp - 4, sp, slot, slot + 4, high - 4}) {
        Probe m(second);
        m.put(exception_list_address, link);
        if (link < sp || link > slot) m.put(link, UINT32_MAX);
        m.refuse(); // includes a registration whose second dword is the pending slot
    }
    {
        Probe m;
        m.put(exception_list_address, sp + 160); m.put(sp + 160, sp - 4); m.put(sp - 4, UINT32_MAX);
        m.refuse(); // valid first link cannot launder a later alias
    }
    {
        Probe m; Frame f(m, m.environment, permit);
        m.unchanged(permit, [&] { (void)f.get32(sp - 7); });
        m.unchanged(permit, [&] { (void)f.get8(sp - 1); });
        m.unchanged(permit, [&] { f.put64(sp - 8, 0); });
        m.unchanged(permit, [&] { f.put32(sp - 1, 0); });
        m.reg(esp, sp - 4);
        m.unchanged(permit, [&] { current_thread(m, f); }, Stop::bad_call);
    }
}

void provenance() {
    { Probe m; m.environment.input.thread_id = 0; m.refuse(); }
    { Probe m; m.thread_ref.reset(); m.refuse(); }
    { Probe m; m.mutexes.reset(); m.refuse(); }
    { GuestMemory foreign; Probe m; m.thread_ref.emplace(foreign); m.refuse(); }
    { GuestMemory foreign; Probe m; m.mutexes.emplace(foreign); m.refuse(); }
    { Probe m; m.ram = GuestMemory(m.ram); m.refuse(); }
    { Probe m; m.thread_ref.emplace(m.ram); m.refuse(); }
    {
        Probe m, foreign;
        Frame borrowed(foreign, m.environment, permit);
        m.unchanged(permit, [&] { current_thread(m, borrowed); });
        Environment unrelated = m.environment;
        Frame f(m, unrelated, permit); m.unchanged(permit, [&] { current_thread(m, f); });
        Frame prior(m, m.environment, permit); prior.set_result_pair(mark, ~mark);
        m.unchanged(permit, [&] { current_thread(m, prior); });
        CHECK(prior.result() == mark && prior.high_result() == ~mark);
        Frame short_call(m, m.environment, {permit.va, 2, Site::whole_instruction});
        m.unchanged(permit, [&] { current_thread(m, short_call); });
        Frame partial(m, m.environment, {permit.va, 6, 0});
        m.unchanged(permit, [&] { current_thread(m, partial); });
    }
    {
        Probe m;
        CHECK(m.ram.map_page(setup, last - page, R::read_write) == Status::ok);
        m.put(last - 4, mark);
        m.success();
        CHECK(m.get(last - 4) == mark && m.ram.map_page(setup, last, R::read_write) == GuestMemory::alias);
        for (u32 at : {last, pseudo, UINT32_MAX}) {
            u8 value = 37;
            CHECK(m.ram.load(setup, at, value) == GuestMemory::denied && value == 37);
            CHECK(m.ram.store(setup, at, u8{9}) == GuestMemory::denied);
        }
    }
    constexpr u32 cell = 0x1294000;
    for (bool existing : {true, false}) {
        Probe m;
        CHECK(m.ram.map_page(setup, cell, R::read_write) == Status::ok);
        const auto create = [&](u32 id) { return m.mutexes->create(m.ram, id, 0x481201, 0x481208, cell); };
        if (existing) {
            CHECK(create(other)); m.refuse();
            m.environment.input.thread_id = other; m.success();
        } else {
            // A late failure must not claim the shared binding for the wrong ID.
            m.put(sp, 0); m.refuse(); m.put(sp, 1);
            m.environment.input.thread_id = other; m.success();
            CHECK(!create(thread) && m.ram.can_watch_word(cell));
            CHECK(create(other));
        }
        CHECK(!m.ram.can_watch_word(cell) && m.get(cell) == 0);
    }
}
} // namespace

int main() {
    values();
    history();
    pending();
    provenance();
}
