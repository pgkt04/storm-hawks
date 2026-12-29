#include "core_crt.hpp"

#include <array>
#include <cstdio>

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "failed at line %d: %s\n", __LINE__, #x); return 1; } } while (false)

namespace {
using namespace whole;
using namespace whole::core_crt;
using Rights = GuestMemory::Rights;
constexpr Site fixture{0x1000, 0, Site::whole_instruction};
constexpr tls32::Range stack{0x100000, 0x103000};
constexpr u32 iat = 0x8a4000, sp = 0x101800;
constexpr u32 guard = 0xceedf00d;
constexpr std::array edges{CallEdge{0x402200, 0x403000, 0x402205}};
// Independent inputs: do not ask the implementation what import, owner,
// address, width, or instruction form the synthetic caller should present.
constexpr Use app{0x694ec8, 0x694f2f, 0x8a451c, 6, Form::cdecl_call};
constexpr Use fmode{0x694ec8, 0x694f49, 0x8a4520, 6, Form::cdecl_call};
constexpr Use commode{0x694ec8, 0x694f57, 0x8a4524, 6, Form::cdecl_call};
constexpr Use adjustment{0x694ec8, 0x694f65, 0x8a4528, 5, Form::load_eax};

Client client() { return Client(edges, 0x401000, 0x8a37f7, u32(stack.begin), u32(stack.end), 100); }
void ok(Status status) { if (status != Status::ok) throw status; }
void page(Client& m, u32 va, Rights rights, std::span<const u8> bytes = {}) {
    ok(m.ram.map_page(fixture, va, rights, bytes));
}
void image_iat(Client& m) { ok(m.ram.map_page(fixture, iat, Rights::read, {}, 0xa48)); }
void inputs(Client& m) {
    image_iat(m);
    for (u32 p = u32(stack.begin); p < stack.end; p += GuestMemory::page_size) page(m, p, Rights::read_write);
}
void put(Client& m, u32 va, u32 value) { ok(m.ram.store(fixture, va, value)); }
u32 get(Client& m, u32 va) { u32 value{}; ok(m.ram.load(fixture, va, value)); return value; }
void reg(Client& m, unsigned r, u32 value) {
    for (unsigned i = 0; i < 4; ++i) m.regs.gpr[r+i] = u8(value >> (8*i));
}
u32 reg(const Client& m, unsigned r) {
    u32 value = 0;
    for (unsigned i = 0; i < 4; ++i) value |= u32(m.regs.gpr[r+i]) << (8*i);
    return value;
}
template<class F> bool blocked(u32 site, F action) {
    try { action(); } catch (const Blocked& error) { return error.site == site; }
    return false;
}
template<class F> bool faulted(Stop reason, Status memory, F action) {
    try { action(); } catch (const Fault& error) { return error.reason == reason && error.memory == memory; }
    return false;
}
bool absent(Client& m, u32 va) { u32 value{}; return m.ram.load(fixture, va, value) == GuestMemory::unmapped; }
} // namespace

int main() {
    using namespace whole;
    using namespace whole::core_crt;
    static_assert(placement_ok(stack));
    static_assert(!placement_ok({stack.begin, stack.end + 1}));
    static_assert(!placement_ok({0x400000, 0x401000})); // an unmapped executable/header interval is still reserved
    static_assert(!placement_ok(tls32::page_range(adjust_page)));
    static_assert(!placement_ok(tls32::page_range(modes_page)));
    static_assert(!placement_ok(tls32::page_range({command_page})));
    static_assert(placement_ok({command_page - GuestMemory::page_size, command_page}));
    {
        auto m = client(); inputs(m);
        const Bundle bundle(m, stack);
        reg(m, esp, sp); reg(m, 0, guard); put(m, sp, 2); put(m, sp-8, guard); put(m, sp+4, guard);
        put(m, app_cell, guard);
        m.regs.known.define(0x206); m.xmm[0].known = 1;
        ok(m.x87.restore({0x037f, 0x4100, 0, 0, {}, 0x4700}));
        bundle.apply(app);
        CHECK(get(m, app_cell) == 2 && reg(m, esp) == sp && get(m, sp) == 2);
        CHECK(get(m, sp-4) == 0x694f35 && get(m, sp-8) == guard && get(m, sp+4) == guard);
        CHECK(faulted(Stop::undefined_gpr, Status::ok, [&] { (void)Step(m, app.pc, 1).reg(0, 4); }));
        CHECK(m.remaining == 99 && m.policy.depth() == 0);
        CHECK(!m.regs.known.defined(0x206) && !m.xmm[0].known); // same call boundary as other imports
        CHECK(m.x87.snapshot().known == 0 && m.x87.snapshot().sw == 0x4100);

        // ESP may be the exclusive upper stack bound for *zero*-argument imports:
        // any attempt to read arg(0) would fault on the unmapped next page.
        reg(m, esp, u32(stack.end));
        bundle.apply(fmode); const u32 file = reg(m, 0);
        CHECK(file && file % 4 == 0 && get(m, u32(stack.end)-4) == 0x694f4f);
        put(m, file, 0x1234fedc);
        bundle.apply(commode); const u32 commit = reg(m, 0);
        CHECK(commit && commit % 4 == 0 && get(m, u32(stack.end)-4) == 0x694f5d);
        put(m, commit, 0xdead0042);
        CHECK(file != commit && file != app_cell && commit != app_cell);
        CHECK(get(m, app_cell) == 2 && get(m, file) == 0x1234fedc && get(m, commit) == 0xdead0042);
        bundle.apply(fmode); CHECK(reg(m, 0) == file && get(m, file) == 0x1234fedc);
        bundle.apply(commode); CHECK(reg(m, 0) == commit && get(m, commit) == 0xdead0042);
        CHECK(reg(m, esp) == stack.end && m.policy.depth() == 0);
        for (const auto use : {app, fmode, commode, adjustment}) {
            u32 unchanged = guard;
            CHECK(m.ram.load(fixture, use.slot, unchanged) == GuestMemory::denied && unchanged == guard);
            CHECK(m.ram.store(fixture, use.slot, guard) == GuestMemory::denied);
        }
        CHECK(m.ram.store(fixture, commode_cell+1, guard) == GuestMemory::denied);
        CHECK(get(m, commit) == 0xdead0042);
    }
    for (u32 external : {u32{0}, u32{0xaf034085}}) {
        auto m = client(); inputs(m);
        Bundle bundle(m, stack);
        reg(m, esp, 2); reg(m, 0, guard); m.xmm[0].known = 1; m.regs.known.define(0x206);
        const auto before = m.regs.gpr;
        CHECK(blocked(0x694f65, [&] { bundle.apply(adjustment); }));
        CHECK(m.regs.gpr == before && m.remaining == 100 && absent(m, adjust_page.value));
        bundle.supply_adjust_fdiv({external}); // synthetic provider word; never infer this from the image cache
        CHECK(blocked(0x694f65, [&] { bundle.supply_adjust_fdiv({~external}); }));
        bundle.apply(adjustment);
        const u32 address = reg(m, 0);
        CHECK(address && address != adjustment.slot && address != app_cell && get(m, address) == external);
        CHECK(m.remaining == 99 && reg(m, esp) == 2 && m.regs.known.defined(0x206) && m.xmm[0].known == 1);
        u32 untouched = guard;
        CHECK(m.ram.load(fixture, adjustment.slot, untouched) == GuestMemory::denied && untouched == guard);
        CHECK(m.ram.store(fixture, address, guard) == GuestMemory::denied);
        CHECK(m.ram.load(fixture, address+1, untouched) == GuestMemory::denied && untouched == guard);
        CHECK(get(m, address) == external);
    }
    {
        auto m = client(); inputs(m); const Bundle bundle(m, stack);
        reg(m, esp, sp); reg(m, 0, guard); put(m, sp-4, guard); put(m, app_cell, guard);
        const auto before = m.regs.gpr;
        ok(m.x87.restore({0x037f, 0x4100, 0, 0, {}, 0x4700}));
        for (u32 wrong : {0u, 1u, 3u, 0x1000002u, 0xffffffffu}) {
            put(m, sp, wrong);
            CHECK(blocked(app.pc, [&] { bundle.apply(app); }));
        }
        for (const auto use : {app, fmode, commode, adjustment}) {
            auto bad = use; ++bad.pc; CHECK(blocked(bad.pc, [&] { bundle.apply(bad); }));
            bad = use; bad.slot += 4; CHECK(blocked(bad.pc, [&] { bundle.apply(bad); }));
            bad = use; bad.owner = 0x6958aa; CHECK(blocked(bad.pc, [&] { bundle.apply(bad); }));
            bad = use; --bad.width; CHECK(blocked(bad.pc, [&] { bundle.apply(bad); }));
            bad = use; bad.form = use.form == Form::cdecl_call ? Form::load_eax : Form::cdecl_call;
            CHECK(blocked(bad.pc, [&] { bundle.apply(bad); }));
        }
        CHECK(m.regs.gpr == before && get(m, sp-4) == guard && get(m, app_cell) == guard && m.remaining == 100);
        put(m, sp, 2); m.remaining = 0;
        CHECK(faulted(Stop::exhausted, Status::ok, [&] { bundle.apply(app); }));
        CHECK(get(m, app_cell) == guard && get(m, sp-4) == guard && m.regs.gpr == before);
        CHECK(m.x87.snapshot().known == 0x4700 && m.x87.snapshot().sw == 0x4100);
    }
    {
        // Return-slot preflight: a dword split across writable/RO pages cannot
        // partially commit either the return word or the earlier app_type effect.
        auto m = client(); image_iat(m);
        constexpr u32 split = 0x101000;
        page(m, split-4096, Rights::read_write); put(m, split-4, guard);
        const std::array<u8, 6> top{0x12, 0x34, 2, 0, 0, 0};
        page(m, split, Rights::read, top);
        const Bundle bundle(m, stack); put(m, app_cell, guard); reg(m, esp, split+2);
        const auto before = m.regs.gpr; const auto residue = get(m, split-2);
        CHECK(faulted(Stop::memory, GuestMemory::denied, [&] { bundle.apply(app); }));
        CHECK(get(m, split-2) == residue && get(m, app_cell) == guard && m.regs.gpr == before && m.remaining == 100);
    }
    {
        auto m = client(); image_iat(m); page(m, 0x100000, Rights::read_write);
        page(m, 0x101000, Rights::write); const Bundle bundle(m, stack);
        reg(m, esp, 0x101000); put(m, 0x100ffc, guard); put(m, app_cell, guard);
        CHECK(faulted(Stop::memory, GuestMemory::denied, [&] { bundle.apply(app); }));
        CHECK(get(m, 0x100ffc) == guard && get(m, app_cell) == guard && m.remaining == 100);
    }
    {
        // The active caller's saved return word is outside the argument window,
        // even though it lies on writable RAM. No disturbance of the shadow frame.
        auto m = client(); inputs(m); const Bundle bundle(m, stack);
        const auto& e = edges[0];
        const auto entered = m.policy.call(CallKind::direct, e.site, e.target, e.resume, sp);
        CHECK(entered.status == CallStatus::ok);
        const auto top = u32(entered.esp); reg(m, esp, top); put(m, top, 2); put(m, top-4, guard);
        put(m, app_cell, guard);
        CHECK(faulted(Stop::bad_call, Status::ok, [&] { bundle.apply(app); }));
        CHECK(get(m, top-4) == guard && get(m, app_cell) == guard && m.remaining == 100);
        bundle.apply(fmode);
        CHECK(reg(m, esp) == top && get(m, top) == 2 && get(m, top-4) == 0x694f4f && m.policy.depth() == 1);
    }
    for (auto changed : {app, fmode, commode, adjustment}) {
        // The final slot is included in preflight; no prior page installation on refusal.
        auto m = client(); std::array<u8, GuestMemory::page_size> initialized{};
        const u32 last = changed.slot + 3;
        initialized[last-iat] = 1;
        ok(m.ram.map_page(fixture, iat, Rights::read, initialized, last-iat));
        CHECK(blocked(0x694ec8, [&] { (void)Bundle(m, stack); }));
        u8 byte{}; ok(m.ram.load(fixture, last, byte));
        CHECK(absent(m, modes_page.value) && absent(m, adjust_page.value) && byte == 1);
    }
    {
        // Neither a legacy readable zero IAT nor a writable page with an
        // inaccessible prefix meets the real loader's initial conditions.
        auto m = client(); page(m, iat, Rights::read);
        CHECK(blocked(0x694ec8, [&] { (void)Bundle(m, stack); }));
        CHECK(absent(m, modes_page.value));
        auto other = client(); ok(other.ram.map_page(fixture, iat, Rights::read_write, {}, 0xa48));
        CHECK(blocked(0x694ec8, [&] { (void)Bundle(other, stack); }));
        CHECK(absent(other, modes_page.value));
    }
    {
        auto m = client();
        CHECK(faulted(Stop::memory, GuestMemory::unmapped, [&] { (void)Bundle(m, stack); }));
        CHECK(absent(m, modes_page.value)); inputs(m);
        const std::array reservations{tls32::Range{adjust_page.value+3, adjust_page.value+4}};
        CHECK(blocked(0x694ec8, [&] { (void)Bundle(m, stack, reservations); }));
        CHECK(absent(m, modes_page.value));
        page(m, modes_page.value, Rights::read_write); put(m, app_cell, guard);
        CHECK(faulted(Stop::memory, GuestMemory::alias, [&] { (void)Bundle(m, stack); }));
        CHECK(get(m, app_cell) == guard && absent(m, adjust_page.value));
    }
    {
        // A failed optional input transaction cannot adopt a pre-existing page.
        auto m = client(); inputs(m); Bundle bundle(m, stack);
        page(m, adjust_page.value, Rights::read_write); put(m, adjust_page.value, guard);
        CHECK(faulted(Stop::memory, GuestMemory::alias, [&] { bundle.supply_adjust_fdiv({7}); }));
        CHECK(blocked(adjustment.pc, [&] { bundle.apply(adjustment); }));
        CHECK(get(m, adjust_page.value) == guard && m.remaining == 100);
    }
    return 0;
}
