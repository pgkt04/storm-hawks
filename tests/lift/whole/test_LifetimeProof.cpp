// Synthetic addresses, shadow edges and RAM only. No program, image or dispatcher.
#include "release_storage.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <optional>

namespace {
using namespace whole;
using Heap = GuestHeap;
using Ram = GuestMemory;
using Rights = Ram::Rights;
constexpr auto ok = Status::ok;
constexpr Site site{0x1200, 5, Site::whole_instruction};
constexpr u32 page = Ram::page_size, lo = 0x10000, hi = lo + 2 * page;
constexpr u32 ret_mark = 0xad03e5d6u, data_mark = 0xb8cf749au;
constexpr std::array<CallEdge, 2> edges{{
    {0x1100, 0x1140, 0x1105},
    {0x1180, 0x11c0, 0x1185, FrameAction::open, 32, 0x11d0, 0x1240}
}};

#define REQUIRE(expr) do { if (!(expr)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #expr); \
    std::exit(EXIT_FAILURE); } } while (false)

void set_sp(Client& m, u32 sp) {
    Step s(m, site.va, site.length);
    s.put(esp, 4, sp);
    s.retire();
}

struct Fixture {
    Client m;
    explicit Fixture(u32 bottom = lo, u32 top = hi)
        : m(edges, 0x1000, 0x2000, bottom, top, 256) {
        m.stack = {bottom, top};
        Step s(m, site.va, site.length);
        for (unsigned off = 0; off < 32; off += 4) s.put(off, 4, 0x89abcdefu ^ off);
        s.put(esp, 4, top - 4);
        for (const unsigned flag : {0x200u, 0x202u, 0x204u, 0x206u, 0x207u, 0x20bu})
            s.set_flag(flag, (flag != 0x202u));
        s.retire();
        m.xmm[2] = {{1, 2, 3, 4}, xmm_all_lanes};
        m.mxcsr = 0x1f80;
        X87Unit::Image image{};
        image.cw = 0x037f;
        image.sw = 0x4000;
        image.known = FpStatus::conditions;
        REQUIRE(m.x87.restore(image) == ok);
    }
    void pages(Rights first = Rights::read_write, Rights second = Rights::read_write) {
        REQUIRE(m.ram.map_page(site, lo, first) == ok);
        REQUIRE(m.ram.map_page(site, lo + page, second) == ok);
    }
    void put(u32 addr, u32 value) { REQUIRE(m.ram.store(site, addr, value) == ok); }
    u32 get(u32 addr) {
        u32 value = 0;
        REQUIRE(m.ram.load(site, addr, value) == ok);
        return value;
    }
    void args(u32 sp, u32 ptr) {
        set_sp(m, sp);
        put(sp - 4, ret_mark);
        put(sp, ptr);
    }
    void kept(u32 sp, u32 ptr) { REQUIRE(get(sp - 4) == ret_mark && get(sp) == ptr); }
};

struct Cpu {
    std::array<Word, 8> gpr{};
    std::array<Word, 6> flags{};
    std::array<u32, 4> xmm{};
    u8 lanes{};
    std::optional<u32> mxcsr;
    u16 sw{}, conditions{};
    Word remaining{}, call_budget{};
    std::size_t depth{};
    bool operator==(const Cpu&) const = default;
};
Cpu observe(Client& m) {
    const Step s(m, site.va, site.length);
    Cpu c{};
    for (unsigned i = 0; i < c.gpr.size(); ++i) c.gpr[i] = s.reg(i * 4, 4);
    c.flags = {s.flag(0x200), s.flag(0x202), s.flag(0x204), s.flag(0x206), s.flag(0x207), s.flag(0x20b)};
    c.xmm = m.xmm[2].lanes;
    c.lanes = m.xmm[2].known;
    c.mxcsr = m.mxcsr;
    const auto x87 = m.x87.snapshot();
    c.sw = x87.sw;
    c.conditions = x87.known;
    c.remaining = m.remaining;
    c.call_budget = m.policy.remaining();
    c.depth = m.policy.depth();
    return c;
}

enum class Path { success, blocked, stack_bounds, memory };
struct Outcome {
    Path path;
    Status status = ok;
    bool operator==(const Outcome&) const = default;
};
constexpr Outcome success{Path::success}, blocked{Path::blocked}, bad_stack{Path::stack_bounds};
constexpr Outcome memory(Status status) { return {Path::memory, status}; }

Outcome effect(Client& m, Frame& f, Service svc) {
    const auto cpu = observe(m);
    const auto result = [&]() -> std::optional<u32> { if (f.has_result()) return f.result(); return {}; };
    const auto high = [&]() -> std::optional<u32> { if (f.has_high_result()) return f.high_result(); return {}; };
    const auto low_before = result(), high_before = high();
    Outcome outcome = success;
    try {
        release_storage(m, f, svc);
    } catch (const Blocked& b) {
        REQUIRE(b.site == f.site.va);
        outcome = blocked;
    } catch (const Fault& fault) {
        REQUIRE(fault.pc == f.site.va);
        if (fault.reason == Stop::bad_call) {
            REQUIRE(fault.call == CallStatus::stack_bounds && fault.memory == ok);
            outcome = bad_stack;
        } else {
            REQUIRE(fault.reason == Stop::memory && fault.memory != ok);
            outcome = memory(fault.memory);
        }
    }
    REQUIRE(observe(m) == cpu && result() == low_before && high() == high_before);
    return outcome;
}
Outcome invoke(Fixture& t, Service svc, Site at = site) {
    Frame f(t.m, t.m.environment, at);
    return effect(t.m, f, svc);
}

// The two predicates are independent: a live, exact origin of the right family
// is not permission to invalidate any stack word needed to finish the call.
void matched_and_null() {
    for (const auto svc : {Service::release_new, Service::release_array}) {
        Fixture t;
        t.pages();
        auto& ram = t.m.ram;
        u32 p = 0, neighbor = 0;
        const u32 n = page + 3;
        REQUIRE((svc == Service::release_new ? Heap::reserve_new_storage(ram, site, n, p)
                 : Heap::reserve_new_array_storage(ram, site, n, p)) == ok);
        REQUIRE(Heap::allocate(ram, site, 4, neighbor) == ok);
        t.put(neighbor, data_mark);
        // Deliberately leave all target bytes undefined. Release is not a load
        // of an object, array count, destructor, or cookie from that storage.
        const u32 sp = svc == Service::release_new ? lo + 4 : hi - 4;
        t.args(sp, 0);
        REQUIRE(invoke(t, svc) == success);
        t.kept(sp, 0);
        REQUIRE(Heap::storage_remaining(ram, p) == n && t.get(neighbor) == data_mark);

        t.put(sp, p);
        Step pending(t.m, site.va, site.length);
        pending.store(sp - 4, 4, site.va + site.length);
        REQUIRE(invoke(t, svc) == success);
        t.kept(sp, p);
        REQUIRE(Heap::storage_remaining(ram, p) == 0 && t.get(neighbor) == data_mark);
        for (u32 addr : {p, p + n - 1}) {
            u8 byte = 0xa1;
            REQUIRE(ram.load(site, addr, byte) == Ram::unmapped && byte == 0xa1);
            REQUIRE(ram.store(site, addr, u8{0}) == Ram::unmapped);
        }
        pending.retire(); // checked return word can still be committed by its owner
        REQUIRE(t.get(sp - 4) == site.va + site.length && t.get(sp) == p);
        REQUIRE(invoke(t, svc) == memory(Heap::retired_origin));
        REQUIRE(t.get(sp - 4) == site.va + site.length && t.get(sp) == p && t.get(neighbor) == data_mark);
    }
}

void wrong_family_and_origin() {
    Fixture t;
    t.pages();
    u32 c{}, one{}, many{};
    auto& ram = t.m.ram;
    REQUIRE(Heap::allocate(ram, site, 23, c) == ok);
    REQUIRE(Heap::reserve_new_storage(ram, site, 23, one) == ok);
    REQUIRE(Heap::reserve_new_array_storage(ram, site, 23, many) == ok);
    for (u32 p : {c, one, many}) { t.put(p, p ^ data_mark); t.put(p + 19, data_mark); }
    const auto check = [&](Service svc, u32 arg, Status why) {
        const u32 sp = lo + page;
        t.args(sp, arg);
        Step pending(t.m, site.va, site.length);
        pending.store(sp - 4, 4, site.va + site.length);
        REQUIRE(invoke(t, svc) == memory(why));
        const auto fault = ram.last_fault();
        REQUIRE(fault && fault->access == Ram::Access::heap && fault->status == why &&
                fault->address == arg && fault->failed_at == arg && fault->site.va == site.va);
        t.kept(sp, arg);
        for (u32 p : {c, one, many}) {
            REQUIRE(Heap::storage_remaining(ram, p) == 23 && t.get(p) == (p ^ data_mark) && t.get(p + 19) == data_mark);
            u8 byte = 0x75;
            REQUIRE(ram.load(site, p + 8, byte) == Ram::uninitialized && byte == 0x75);
        }
        // Failure abandons the staged Step without publishing a return or a clobber.
    };
    check(Service::release_new, many, Heap::cpp_array_origin);
    check(Service::release_array, one, Heap::cpp_scalar_origin);
    for (auto svc : {Service::release_new, Service::release_array}) {
        check(svc, c, Heap::c_origin);
        for (u32 arg : {one + 1, many + 23, lo + 64, u32{UINT32_MAX}}) check(svc, arg, Heap::invalid_origin);
    }
}

void checked_stack_words() {
    const u32 sp = lo + page;
    {
        Fixture t;
        t.pages(Rights::read, Rights::read_write);
        set_sp(t.m, sp);
        u32 ptr{};
        REQUIRE(Heap::reserve_new_storage(t.m.ram, site, 4, ptr) == ok);
        t.put(ptr, data_mark);
        for (u32 arg : {ptr, u32{0}}) {
            t.put(sp, arg);
            REQUIRE(invoke(t, Service::release_new) == memory(Ram::denied));
            const auto f = t.m.ram.last_fault();
            REQUIRE(f && f->access == Ram::Access::store && f->address == sp - 4);
            REQUIRE(t.get(sp - 4) == 0 && t.get(sp) == arg && t.get(ptr) == data_mark);
        }
    }
    {
        Fixture t;
        t.pages(Rights::write, Rights::read);
        set_sp(t.m, sp);
        // Only the requisite rights are needed: return does not need to be
        // readable; the legitimate null argument does not need to be writable.
        REQUIRE(invoke(t, Service::release_array) == success);
        REQUIRE(t.get(sp) == 0);
    }
    {
        Fixture t;
        t.pages();
        t.args(sp, 0);
        constexpr std::array<u8, 3> zeros{};
        REQUIRE(t.m.ram.store_partial(site, sp, zeros, 4) == ok);
        REQUIRE(invoke(t, Service::release_new) == memory(Ram::uninitialized));
        const auto f = t.m.ram.last_fault();
        REQUIRE(f && f->access == Ram::Access::load && f->address == sp && f->failed_at == sp + 3);
        REQUIRE(t.get(sp - 4) == ret_mark);
        u32 word = data_mark;
        REQUIRE(t.m.ram.load(site, sp, word) == Ram::uninitialized && word == data_mark);
    }
}

void bounds_and_ceilings() {
    Fixture t;
    t.pages();
    u32 p{};
    REQUIRE(Heap::reserve_new_storage(t.m.ram, site, 8, p) == ok);
    t.put(p, data_mark);
    const auto reject_at = [&](u32 sp) {
        set_sp(t.m, sp);
        REQUIRE(invoke(t, Service::release_new) == bad_stack);
        REQUIRE(t.get(p) == data_mark);
    };
    for (u32 sp : {lo, hi, lo + 5, u32{0}, u32{UINT32_MAX - 3}}) reject_at(sp);
    const u32 sp = lo + page;
    t.args(sp, p);
    t.m.stack.begin = sp;          // policy alone permits both words
    reject_at(sp);
    t.m.stack = {lo, sp};          // loaded stack excludes the argument
    reject_at(sp);
    t.m.stack = {lo, hi};
    t.kept(sp, p);

    // Same two valid mapped words; now the *shadow* return slot is at sp.
    const auto& edge = edges.front();
    const auto pushed = t.m.policy.call(CallKind::direct, edge.site, edge.target, edge.resume, sp + 4);
    REQUIRE(pushed.status == CallStatus::ok && pushed.esp == sp);
    reject_at(sp);
    t.kept(sp, p);
    t.args(sp - 4, 0);            // argument ends exactly at the ceiling
    REQUIRE(invoke(t, Service::release_new) == success);
    REQUIRE(t.get(sp) == p && t.get(p) == data_mark);

    // A closed helper return opens an SEH region below the ordinary ceiling.
    Fixture h;
    h.pages();
    const auto& open = edges.back();
    const auto entered = h.m.policy.call(CallKind::direct, open.site, open.target, open.resume, hi - 8);
    REQUIRE(entered.status == CallStatus::ok);
    const Word slot = entered.esp - return_frame::open_shift - open.locals;
    const auto left = h.m.policy.ret(open.resume, slot, 0, open.return_site);
    REQUIRE(left.status == CallStatus::ok && h.m.policy.depth() == 0);
    const auto ceiling = static_cast<u32>(left.esp);
    h.args(ceiling, 0);
    REQUIRE(invoke(h, Service::release_array) == bad_stack);
    h.kept(ceiling, 0);
    h.args(ceiling - 4, 0);
    REQUIRE(invoke(h, Service::release_array) == success);
}

void heap_backed_stack() {
    for (bool target_is_arg : {false, true}) {
        const u32 base = Heap::base;
        Fixture t(base - page, base + 2 * page);
        u32 ptr{};
        REQUIRE(Heap::reserve_new_storage(t.m.ram, site, page, ptr) == ok && ptr == base);
        const u32 sp = target_is_arg ? ptr : ptr + page;
        REQUIRE(t.m.ram.map_page(site, target_is_arg ? ptr - page : ptr + page, Rights::read_write) == ok);
        t.put(ptr + 16, data_mark);
        t.args(sp, ptr);
        REQUIRE(t.m.policy.fits_service(sp, 4));
        REQUIRE(t.m.ram.check_word_store(site, sp - 4) == ok && t.get(sp) == ptr);
        REQUIRE(invoke(t, Service::release_new) == bad_stack);
        t.kept(sp, ptr);
        REQUIRE(Heap::storage_remaining(t.m.ram, ptr) == page && t.get(ptr + 16) == data_mark);
    }
}

void envelope() {
    Fixture t;
    t.pages();
    const u32 sp = lo + page;
    u32 p{};
    REQUIRE(Heap::reserve_new_storage(t.m.ram, site, 4, p) == ok);
    t.put(p, data_mark);
    t.args(sp, p);
    for (const auto svc : {Service::allocate_new, Service::allocate_array, Service::memory_set})
        REQUIRE(invoke(t, svc) == blocked);
    for (Site bad : {Site{site.va, 6, site.op}, Site{site.va, 2, site.op}, Site{site.va, 5, 0},
                     Site{0, 5, site.op}, Site{UINT32_MAX - 4, 5, site.op}})
        REQUIRE(invoke(t, Service::release_new, bad) == blocked);

    Frame f(t.m, t.m.environment, site);
    f.set_result_pair(0x11552266, 0x33774488);
    REQUIRE(effect(t.m, f, Service::release_new) == blocked);
    Environment foreign{};
    Frame other_env(t.m, foreign, site);
    REQUIRE(effect(t.m, other_env, Service::release_new) == blocked);

    Fixture u;
    u.pages();
    u32 q{};
    REQUIRE(Heap::reserve_new_storage(u.m.ram, site, 4, q) == ok && q == p);
    u.put(q, data_mark + 1);
    u.args(sp, q);
    Frame other_ram(u.m, t.m.environment, site);
    REQUIRE(effect(t.m, other_ram, Service::release_new) == blocked);
    u.kept(sp, q);
    REQUIRE(u.get(q) == data_mark + 1);

    Frame stale(t.m, t.m.environment, site);
    set_sp(t.m, sp + 4);
    REQUIRE(effect(t.m, stale, Service::release_new) == bad_stack);
    t.kept(sp, p);
    REQUIRE(t.get(p) == data_mark);
}
} // namespace

int main() {
    matched_and_null();
    wrong_family_and_origin();
    checked_stack_words();
    bounds_and_ceilings();
    heap_backed_stack();
    envelope();
}
