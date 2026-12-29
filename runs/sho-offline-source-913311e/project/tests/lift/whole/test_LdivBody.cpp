#include "long_divide.hpp"

#include <cstdio>
#include <cstdlib>

namespace whole {
// Link the real dispatcher. This integer-only service must never sample the host.
LocalInput sample_input() { std::abort(); }
}

namespace {
using namespace whole;
using I = std::int32_t;
using Wide = std::int64_t;
using Rights = GuestMemory::Rights;
constexpr u32 lo = 0x6000, boundary = lo + GuestMemory::page_size, sp = boundary - 8;
constexpr u32 guard = 0xbada55e5;
constexpr Site site{0x2110, 6, Site::whole_instruction};
constexpr CallEdge edges[]{{0x1080, 0x2000, 0x1085}};

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failure %d: %s\n", __LINE__, #expr); std::abort(); } } while (false)

struct Fixture : Client {
    explicit Fixture(u32 pointer = sp, Rights rights = Rights::read_write)
        : Client(edges, 0x1000, 0x3000, lo, boundary + GuestMemory::page_size, 20) {
        CHECK(ram.map_page(site, lo, rights) == Status::ok);
        regs.gpr.fill(0xa5);
        Step setup(*this, site.va, 1);
        setup.put(esp, 4, pointer);
        for (auto flag : {512u, 514u, 516u, 518u, 519u, 522u, 523u}) setup.set_flag(flag, 1);
        setup.retire();
        xmm[3] = {{1, 2, 3, 4}, xmm_all_lanes};
        mxcsr = 0x1f80;
    }
    void put(u32 address, u32 value) { CHECK(ram.store(site, address, value) == Status::ok); }
    u32 read(u32 address) {
        u32 value;
        CHECK(ram.load(site, address, value) == Status::ok);
        return value;
    }
    void args(I n, I d) {
        put(sp - 4, guard);
        put(sp, u32(n));
        put(sp + 4, u32(d));
    }
    void invoke() { local_call(*this, site.va, Service::long_divide); }

    template<class Attempt> void refused(Attempt attempt) {
        const auto original = regs;
        const auto before = remaining, budget = policy.remaining();
        const auto depth = policy.depth();
        const auto callers_before = callers;
        CHECK(attempt());
        CHECK(regs.gpr == original.gpr && regs.flags == original.flags);
        for (unsigned f = flags_base; f < flags_end; ++f)
            CHECK(regs.known.defined(f) == original.known.defined(f));
        CHECK(remaining == before && policy.remaining() == budget && policy.depth() == depth);
        CHECK(callers == callers_before && xmm[3].known == xmm_all_lanes && xmm[3].lanes[3] == 4);
        CHECK(mxcsr == 0x1f80);
    }
    void fault(Stop reason, Status status = Status::ok, CallStatus call = CallStatus::unknown) {
        refused([&] {
            try { invoke(); }
            catch (const Fault& f) {
                return f.pc == site.va && f.reason == reason && f.memory == status && f.call == call;
            }
            return false;
        });
    }
};

// The signed quotient and remainder are uniquely determined by these three
// relations. No division/modulo in the oracle. All products fit in 64 bits.
void arithmetic() {
    constexpr I numbers[]{INT32_MIN, INT32_MIN + 1, -29989, -23, -7, -3, -2, -1,
                          0, 1, 2, 3, 7, 23, 65537, INT32_MAX - 1, INT32_MAX};
    Fixture f;
    for (I n : numbers) for (I d : numbers) {
        f.args(n, d);
        Frame frame(f, f.environment, site);
        if (d == 0 || (n == INT32_MIN && d == -1)) {
            try { long_divide(frame); CHECK(false); }
            catch (const Blocked& b) { CHECK(b.site == site.va); }
            CHECK(!frame.has_result() && !frame.has_high_result());
        } else {
            long_divide(frame);
            CHECK(frame.has_result() && frame.has_high_result());
            const Wide q = std::bit_cast<I>(frame.result());
            const Wide r = std::bit_cast<I>(frame.high_result());
            const Wide limit = d < 0 ? -Wide(d) : Wide(d);
            CHECK(q * d + r == n);
            CHECK(-limit < r && r < limit);
            CHECK(r == 0 || (r < 0) == (n < 0));
        }
        CHECK(f.read(sp - 4) == guard && f.read(sp) == u32(n) && f.read(sp + 4) == u32(d));
    }
}

void dispatch() {
    struct Case { I n, d, q, r; };
    for (auto [n, d, q, r] : {Case{23, -7, -3, 2}, Case{-23, 7, -3, -2}, Case{-23, -7, 3, -2},
                              Case{INT32_MIN, 1, INT32_MIN, 0}, Case{INT32_MAX, INT32_MIN, 0, INT32_MAX}}) {
        Fixture f;
        // Exactly two readable words above ESP. A hidden third argument faults.
        f.args(n, d);
        f.put(sp - 8, ~guard);
        const auto regs = f.regs.gpr;
        const auto before = f.remaining, budget = f.policy.remaining();
        f.invoke();
        Step state(f, site.va, 1);
        CHECK(state.reg(0, 4) == u32(q) && state.reg(8, 4) == u32(r));
        CHECK(state.reg(esp, 4) == sp && f.read(sp - 4) == site.va + 6);
        CHECK(f.read(sp - 8) == ~guard && f.read(sp) == u32(n) && f.read(sp + 4) == u32(d));
        for (unsigned i = 12; i < regs.size(); ++i) CHECK(f.regs.gpr[i] == regs[i]);
        CHECK(f.remaining == before - 1 && !f.policy.depth() && f.policy.remaining() == budget);
        for (auto flag : {512u, 514u, 516u, 518u, 519u, 523u}) CHECK(!f.regs.known.defined(flag));
        CHECK(state.flag(522) == 1 && f.mxcsr == 0x1f80);
        for (const auto& x : f.xmm) CHECK(!x.known);
    }
}

void failures() {
    for (I n : {0, 17, INT32_MIN}) {
        Fixture f;
        const I d = n == INT32_MIN ? -1 : 0;
        f.args(n, d);
        f.refused([&] {
            try { f.invoke(); }
            catch (const Blocked& b) { return b.site == site.va; }
            return false;
        });
        CHECK(f.read(sp - 4) == guard && f.read(sp) == u32(n) && f.read(sp + 4) == u32(d));
    }
    {
        Fixture f(sp + 4);
        f.put(sp, guard);
        f.put(sp + 4, 23);
        f.fault(Stop::memory, GuestMemory::unmapped);
        const auto fault = f.ram.last_fault();
        CHECK(fault && fault->access == GuestMemory::Access::load && fault->address == boundary);
        CHECK(f.read(sp) == guard && f.read(sp + 4) == 23);
    }
    {
        Fixture f(sp, Rights::read);
        f.fault(Stop::memory, GuestMemory::denied);
        const auto fault = f.ram.last_fault();
        CHECK(fault && fault->access == GuestMemory::Access::store && fault->address == sp - 4);
    }
    {
        Fixture f;
        const auto& e = edges[0];
        const auto caller = f.policy.call(CallKind::direct, e.site, e.target, e.resume, boundary);
        CHECK(caller.status == CallStatus::ok && caller.esp == sp + 4);
        f.args(-19, I(e.resume)); // The second argument would alias a shadow return slot.
        f.fault(Stop::bad_call, Status::ok, CallStatus::stack_bounds);
        CHECK(f.read(sp - 4) == guard && f.read(sp + 4) == e.resume);
    }
    {
        Fixture f;
        f.args(19, 3);
        f.remaining = 0;
        f.fault(Stop::exhausted);
        CHECK(f.read(sp - 4) == guard);
    }
}
}  // namespace

int main() {
    arithmetic();
    dispatch();
    failures();
}
