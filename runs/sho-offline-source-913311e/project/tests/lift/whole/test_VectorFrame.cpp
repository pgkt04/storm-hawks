// Only checked synthetic platform transitions and RAM. No generated owner,
// instruction, callback, original executable or host service runs here.
#include "vector_frame.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>

namespace whole { LocalInput sample_input() { std::abort(); } }
namespace {
using namespace whole;
constexpr u32 lo = 0x10000, hi = 0x11000, p = lo + 0x180, q = p + 8;
constexpr u32 t = p + 20, r = p + 52, g = r + 40, obj = 0x701200, marker = 0x0badcafe;
constexpr Site setup{0x450000, 1, Site::whole_instruction};
constexpr CallEdge grand{0x6237e6, 0x6234c0, 0x6237eb}, append{0x623572, 0x622070, 0x623577};
constexpr CallEdge allocator{0x622119, 0x7b2480, 0x62211e}, prefix{0x62212f, 0x7b2800, 0x622134};
constexpr CallEdge ctor{0x6231f3, 0x622070, 0x6231f8}, other_grand{0x6237f1, 0x6234c0, 0x6237f6};
constexpr CallEdge suffix{0x62214e, 0x7b2800, 0x622153}, shrt{0x6221b1, 0x7b2800, 0x6221b6};
constexpr CallEdge last{0x6221f9, 0x7b2800, 0x6221fe}, backward{0x622204, 0x50aaa0, 0x622209};
constexpr CallEdge edges[]{grand, append, allocator, prefix, ctor, other_grand, suffix, shrt, last, backward};
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "VectorFrame:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

enum class Old { scalar, array, c_family };
struct Fixture {
    Client m{edges, 0x400000, 0x900000, lo, hi, 100};
    u32 base = 0, alternate = 0, fresh = 0, pc = 0x7b2822;
    static constexpr u32 used = 16, reserved = 24;

    void reg(unsigned off, u32 v) {
        for (unsigned i = 0; i != 4; ++i) m.regs.gpr[off + i] = static_cast<u8>(v >> (8 * i));
        m.regs.gpr_known |= u32{15} << off;
    }
    void word(u32 a, u32 v) { CHECK(m.ram.store(setup, a, v) == Status::ok); }
    u32 word(u32 a) { u32 v; CHECK(m.ram.load(setup, a, v) == Status::ok); return v; }
    u8 byte(u32 a) { u8 v; CHECK(m.ram.load(setup, a, v) == Status::ok); return v; }
    static u8 pattern(u32 i) { return static_cast<u8>(7 + 3 * i); }
    void edge(const CallEdge& e, u32 slot, u32 owner) {
        CHECK(m.policy.call(CallKind::direct, e.site, e.target, e.resume, slot + 4).status == CallStatus::ok);
        m.callers[m.policy.depth() - 1] = owner;
        word(slot, static_cast<u32>(e.resume));
    }
    void destination(u32 dst) { word(p, dst); word(t + 12, dst); reg(8, dst); reg(20, dst); reg(24, dst + used); }
    explicit Fixture(const CallEdge& child = prefix, const CallEdge& incoming = append, const CallEdge& older = grand,
                     Old family = Old::scalar, u32 grand_slot = g, u32 parent_slot = r, u32 child_slot = t) {
        m.stack = {lo, hi};
        CHECK(m.ram.map_page(setup, lo, GuestMemory::Rights::read_write) == Status::ok);
        CHECK(m.ram.map_page(setup, obj & ~u32{4095}, GuestMemory::Rights::read_write) == Status::ok);
        const auto old_status = family == Old::scalar ? GuestHeap::reserve_new_storage(m.ram, setup, used, base) :
                                family == Old::array ? GuestHeap::reserve_new_array_storage(m.ram, setup, used, base) :
                                                       GuestHeap::allocate(m.ram, setup, used, base);
        CHECK(old_status == Status::ok);
        CHECK(GuestHeap::reserve_new_storage(m.ram, setup, reserved, alternate) == Status::ok);
        for (u32 i = 0; i < used; ++i) CHECK(m.ram.store(setup, base + i, pattern(i)) == Status::ok);
        word(obj + 4, base); word(obj + 8, base + used); word(obj + 12, base + used);
        edge(older, grand_slot, 0x6236e0);
        edge(incoming, parent_slot, incoming.site == ctor.site ? 0x623130 : 0x6234c0);
        edge(allocator, q + 16, 0x622070);
        word(q, reserved); word(q + 20, 6); word(q + 24, 0);
        reg(esp, q); reg(4, 6); reg(8, reserved); reg(28, 6);
        // Genuine checked scalar service; its post-retirement code alone can
        // produce the receipt. Deliberately never run the real client prefix.
        local_call(m, 0x7b2495, Service::allocate_new);
        fresh = static_cast<u32>(Step(m, setup.va, 1).reg(0, 4));
        CHECK(fresh != alternate && GuestHeap::live_scalar_size(m.ram, fresh) == reserved);
        CHECK(m.policy.ret(0x62211e, q + 16).status == CallStatus::ok);
        edge(child, child_slot, 0x622070);
        // Synthetic budget metadata for the boundary, not a loop over client
        // operations. No parent result or guest operation is evaluated.
        m.remaining -= 25;
        for (u32 i = 0; i < reserved; ++i) {
            CHECK(m.ram.store(setup, fresh + i, u8{0xa5}) == Status::ok);
            CHECK(m.ram.store(setup, alternate + i, static_cast<u8>(0x3e + i)) == Status::ok);
        }
        pc = child.site == backward.site ? 0x50aac3 : 0x7b2822;
        word(p - 4, marker); word(p + 4, used); word(p + 8, base); word(p + 12, used);
        word(p + 16, obj); word(t + 4, base); word(t + 8, base + used);
        word(r - 8, obj); word(r + 4, base + used); word(r + 8, 1);
        word(r - 16, marker); word(r + 12, marker); word(r + 36, marker);
        reg(esp, p); reg(0, used); reg(4, base); reg(12, 1); reg(28, 6); destination(fresh);
    }
    Site site() const { return {pc, 6, Site::whole_instruction}; }
    template<class Invoke>
    void refused(Frame& f, Invoke invoke, Stop expected = Stop::unsupported, Status mem = Status::ok) {
        const auto old_regs = m.regs;
        const auto steps = m.remaining, calls = m.policy.remaining();
        const auto depth = m.policy.depth();
        try { invoke(); std::abort(); }
        catch (const Blocked& e) { CHECK(expected == Stop::unsupported && e.site == f.site.va); }
        catch (const Fault& e) { CHECK(expected != Stop::unsupported && e.reason == expected && e.pc == f.site.va && e.memory == mem); }
        CHECK(!f.has_result() && m.regs.gpr == old_regs.gpr && m.regs.gpr_known == old_regs.gpr_known);
        CHECK(m.remaining == steps && m.policy.remaining() == calls && m.policy.depth() == depth);
        CHECK(word(p - 4) == marker);
        for (u32 i = 0; i < reserved; ++i) { CHECK(byte(fresh + i) == 0xa5); CHECK(byte(alternate + i) == static_cast<u8>(0x3e + i)); }
    }
    void reject(Stop expected = Stop::unsupported, Status mem = Status::ok) {
        Frame f(m, m.environment, site());
        refused(f, [&] { vector_frame::move(m, f); }, expected, mem);
    }
};

void successful_prefix() {
    Fixture a;
    Frame f(a.m, a.m.environment, a.site());
    const auto regs = a.m.regs;
    const auto steps = a.m.remaining, calls = a.m.policy.remaining();
    vector_frame::move(a.m, f);
    CHECK(f.has_result() && !f.has_high_result() && f.result() == 0);
    for (u32 i = 0; i < a.used; ++i) { CHECK(a.byte(a.base + i) == Fixture::pattern(i)); CHECK(a.byte(a.fresh + i) == Fixture::pattern(i)); }
    for (u32 i = a.used; i < a.reserved; ++i) CHECK(a.byte(a.fresh + i) == 0xa5);
    CHECK(a.word(obj + 4) == a.base && a.word(obj + 8) == a.base + a.used && a.word(obj + 12) == a.base + a.used);
    CHECK(a.word(p - 4) == marker && a.word(t) == prefix.resume && a.word(r) == append.resume && a.word(g) == grand.resume);
    CHECK(a.m.regs.gpr == regs.gpr && a.m.policy.depth() == 3 && a.m.policy.remaining() == calls && a.m.remaining == steps);
}

void service_retirement() {
    Fixture a;
    const auto before = a.m.remaining;
    local_call(a.m, a.pc, Service::move_secure);
    CHECK(a.m.remaining == before - 1 && a.word(p - 4) == a.pc + 6);
    Step result(a.m, a.pc, 1);
    CHECK(result.reg(0, 4) == 0 && result.reg(esp, 4) == p && a.word(t) == prefix.resume);
    CHECK((a.m.regs.gpr_known & 0xfff) == 0xf);
    for (u32 i = 0; i < a.used; ++i) CHECK(a.byte(a.fresh+i) == Fixture::pattern(i));
    CHECK(!a.m.scaled_move.matches(a.m, p, a.fresh, a.reserved));
}

void refusals() {
    for (const auto& held : {suffix, shrt, last, backward}) { Fixture a(held); a.reject(); }
    {
        // A fully plausible *local* backward ABI and an initialized rightward
        // overlap are still not an admissible production append history.
        Fixture a(backward);
        const u32 b = a.alternate;
        a.word(obj + 4, b); a.word(obj + 8, b + 20); a.word(obj + 12, b + 24);
        a.word(p, b + 4); a.word(p + 4, 12); a.word(p + 8, b); a.word(p + 12, 12);
        a.word(t + 4, b); a.word(t + 8, b + 12); a.word(t + 12, b + 16); a.word(r + 4, 4);
        a.reg(0, 3); a.reg(4, 12); a.reg(8, b); a.reg(12, b + 12); a.reg(20, b + 16);
        a.reg(24, b + 4); a.reg(28, b); a.reject();
    }
    { Fixture a(prefix, ctor); a.reject(); } // constructor initializes an empty descriptor
    { Fixture a(prefix, append, other_grand); a.word(g, static_cast<u32>(grand.resume)); a.reject(); }
    { Fixture a(prefix, append, grand, Old::scalar, g + 4); a.reject(); }
    { Fixture a(prefix, append, grand, Old::scalar, g, r + 4); a.reject(); }
    { Fixture a(prefix, append, grand, Old::scalar, g, r, t + 4); a.word(t, 0x622134); a.reject(); }
    for (unsigned i = 0; i < 3; ++i) { Fixture a; a.m.callers[i] ^= 1; a.reject(); }
    for (u32 slot : {t, r, g}) { Fixture a; a.word(slot, a.word(slot) + 1); a.reject(); }
    { Fixture a; const auto h = a.m.policy.hold_return(); CHECK(a.m.policy.holds(h)); a.reject(); }
    { Fixture a; a.pc = 0x7b288a; a.reject(); }
    { Fixture a; a.m.scaled_move = {}; a.reject(); }
    { Fixture a; a.destination(a.alternate); a.reject(); } // same family/size, distinct producer
    { Fixture a, other; CHECK(a.fresh == other.fresh); a.m.scaled_move = other.m.scaled_move; a.reject(); }
    { Fixture a; const auto snap = a.m.ram; a.m.ram = snap; a.reject(); } // same machine/words, newer RAM epoch
    { Fixture a; --a.m.remaining; a.reject(); }
    { Fixture a; ++a.m.remaining; a.reject(); }
    { Fixture a;
      // Keep the same final edge/slot/depth and guest return word but use a
      // different policy stamp; no synthetic guest RET or CALL is executed.
      CHECK(a.m.policy.ret(prefix.resume, t).status == CallStatus::ok);
      a.edge(prefix, t, 0x622070); a.reject(); }
    { Fixture a; Frame f(a.m, a.m.environment, a.site()); a.reg(esp, p + 4); a.refused(f, [&] { vector_frame::move(a.m, f); }); }
    { Fixture a, other; Frame f(other.m, other.m.environment, other.site()); a.refused(f, [&] { vector_frame::move(a.m, f); }); }
    { Fixture a; Environment other{}; Frame f(a.m, other, a.site()); a.refused(f, [&] { vector_frame::move(a.m, f); }); }
    for (unsigned off : {0u, 4u, 8u, 12u, 20u, 24u, 28u}) {
        Fixture a; a.m.regs.gpr_known &= ~(u32{1} << (off + 2)); a.reject(Stop::undefined_gpr);
    }
    for (unsigned off : {0u, 4u, 8u, 12u, 20u, 24u, 28u}) { Fixture a; a.reg(off, 0); a.reject(); }
    for (u32 offset : {0u, 4u, 8u, 12u, 24u, 28u, 32u}) { Fixture a; a.word(p + offset, a.word(p + offset) ^ 4); a.reject(); }
    for (u32 slot : {r - 8, r - 16, r + 4, r + 8, r + 12, r + 36}) { Fixture a; a.word(slot, a.word(slot) ^ 4); a.reject(); }
    { Fixture a(prefix, append, grand, Old::array); a.reject(); }
    { Fixture a(prefix, append, grand, Old::c_family); a.reject(); }
    { Fixture a; a.word(obj + 12, a.base + a.used + 4); a.reject(); }
    { Fixture a; a.word(p + 16, p + 20); a.reject(); }
    { Fixture a; a.word(p + 16, UINT32_MAX - 7); a.reject(); }
    { Fixture a; a.word(p + 4, 0); a.word(p + 12, 0); a.reject(); }
    { Fixture a; a.reg(28, 0x40000006u); a.reject(); } // low dword of scaled count would match
    { Fixture a; a.destination(UINT32_MAX - 3); a.reject(); }
    { Fixture a; const u32 start = UINT32_MAX - 7; a.word(obj + 4, start); a.word(obj + 8, 8); a.word(obj + 12, 8);
      a.word(t + 4, start); a.word(t + 8, 8); a.word(p + 8, start); a.word(r + 4, 8); a.reg(4, start); a.reject(); }
    { Fixture a; const u32 start = a.base + 4; a.word(obj + 4, start); a.word(t + 4, start); a.word(p + 8, start);
      a.word(p + 4, 12); a.word(p + 12, 12); a.reg(0, 12); a.reg(4, start); a.reg(24, a.fresh + 12); a.reject(); }
    { Fixture a; a.destination(a.base); a.reject(); } // overlapping old/new not a fresh prefix
    { Fixture a; CHECK(GuestHeap::release_new_storage(a.m.ram, setup, a.base) == Status::ok); a.reject(); }
    { Fixture a; CHECK(a.m.ram.store_partial(setup, a.base + a.used - 1, {}, 1) == Status::ok);
      a.reject(Stop::memory, GuestMemory::uninitialized); }
    { Fixture a; CHECK(a.m.ram.store_partial(setup, r + 36, {}, 4) == Status::ok);
      a.reject(Stop::memory, GuestMemory::uninitialized); }
}
} // namespace

int main() { successful_prefix(); service_retirement(); refusals(); }
