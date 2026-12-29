#include "precision_fixture.hpp"

namespace whole {
// Link the real service dispatcher, but make any attempt to sample host time
// or identities a deterministic test failure, not an input to this service.
LocalInput sample_input() { std::fputs("unexpected host sampler\n", stderr); std::abort(); }
}

namespace {
using namespace precision_fixture;
void invoke(Client& m) { local_call(m, call_site.va, Service::control_precision); }

template<class F> void refused(Client& m, F try_call) {
    const auto fp = m.x87.snapshot(); const auto regs = m.regs; const auto xmm = m.xmm;
    const auto fip = m.x87.fip_site(), fault_site = m.x87.last_fault_site();
    const bool initialized = m.x87.initialized();
    const auto retired = m.remaining, budget = m.policy.remaining();
    const auto depth = m.policy.depth(); const auto callers = m.callers;
    PREC_CHECK(try_call());
    PREC_CHECK(same_regs(m.regs, regs) && same_xmm(m.xmm, xmm));
    PREC_CHECK(same_image(m.x87.snapshot(), fp) && m.x87.initialized() == initialized);
    PREC_CHECK(same_site(m.x87.fip_site(), fip) && same_site(m.x87.last_fault_site(), fault_site));
    PREC_CHECK(m.remaining == retired && m.policy.remaining() == budget &&
               m.policy.depth() == depth && m.callers == callers);
    // GuestMemory.last_fault is diagnostic evidence and may change on denial.
}
}

int main() {
    using namespace precision_fixture;
    {
        auto m = client(); normal(m);
        const auto& e = edges[0];
        const auto caller = m.policy.call(CallKind::direct, e.site, e.target, e.resume, sp+16);
        PREC_CHECK(caller.status == CallStatus::ok && caller.esp == sp+12);
        put(m, sp+12, u32(e.resume)); m.callers[0] = 0x401000;
        const auto regs = m.regs; const auto budget = m.policy.remaining();
        auto want = image(); want.cw = 0x027f;
        invoke(m);
        PREC_CHECK(same_image(m.x87.snapshot(), want));
        for (unsigned i = 0; i < m.regs.gpr.size(); ++i) {
            if (i < 4) PREC_CHECK(m.regs.gpr[i] == 0); // full EAX, not just AL
            if (i >= 12) PREC_CHECK(m.regs.gpr[i] == regs.gpr[i]); // saved GPRs, including ESP
        } // Do not infer a CRT value for caller-scratch ECX or EDX.
        for (unsigned i = flags_base; i < flags_end; ++i) {
            const bool clobber = i == 0x200 || i == 0x202 || i == 0x204 ||
                                 i == 0x206 || i == 0x207 || i == 0x20b;
            PREC_CHECK(m.regs.known.defined(i) == (!clobber && regs.known.defined(i)));
            if (m.regs.known.defined(i)) PREC_CHECK(m.regs.flags[i-flags_base] == regs.flags[i-flags_base]);
        }
        for (const auto& x : m.xmm) PREC_CHECK(x.known == 0); // no invented post-call lane values
        PREC_CHECK(m.remaining == 19 && m.policy.depth() == 1 && m.policy.remaining() == budget);
        PREC_CHECK(m.callers[0] == 0x401000 && get(m, sp+12) == e.resume);
        PREC_CHECK(get(m, sp-8) == ~guard && get(m, sp-4) == 0x69574d);
        PREC_CHECK(get(m, sp) == 0 && get(m, sp+4) == 0x10000 && get(m, sp+8) == 0x30000);
    }
    {
        auto m = client(); normal(m); put(m, sp, sp-4); // output would alias the pending return word
        refused(m, [&] { return blocked([&] { invoke(m); }); });
        PREC_CHECK(get(m, sp-4) == guard && get(m, sp) == sp-4);
        put(m, sp, 0); m.remaining = 0;
        refused(m, [&] { return fault(Stop::exhausted, Status::ok, [&] { invoke(m); }); });
        PREC_CHECK(get(m, sp-4) == guard);
    }
    {
        auto m = client(); normal(m);
        const auto& e = edges[0];
        const auto caller = m.policy.call(CallKind::direct, e.site, e.target, e.resume, sp+12);
        PREC_CHECK(caller.status == CallStatus::ok && caller.esp == sp+8);
        put(m, sp+8, u32(e.resume)); // mask would read the active caller's own saved return
        refused(m, [&] { return fault(Stop::bad_call, Status::ok, [&] { invoke(m); }, CallStatus::stack_bounds); });
        PREC_CHECK(get(m, sp-4) == guard && get(m, sp+8) == e.resume);
    }
    {
        // All 3 args are correct and readable. Only the last return-slot byte
        // straddles into RO RAM; the guest FP transition must not leak out.
        auto m = client(); map(m, base); seed_registers(m); ok(m.x87.restore(image()));
        const u32 pointer = boundary+1;
        reg(m, esp, pointer); put(m, boundary-4, guard);
        const std::array<u8, 13> hi{0xa5, 0,0,0,0, 0,0,1,0, 0,0,3,0};
        ok(m.ram.map_page(setup, boundary, Rights::read, hi));
        const auto old = get(m, pointer-4);
        refused(m, [&] { return fault(Stop::memory, GuestMemory::denied, [&] { invoke(m); }); });
        const auto error = m.ram.last_fault();
        PREC_CHECK(error && error->access == GuestMemory::Access::store && error->size == 4 &&
                   error->address == pointer-4 && error->failed_at == boundary);
        PREC_CHECK(get(m, pointer-4) == old && get(m, boundary-4) == guard);
    }
    {
        // Return slot writable, mask starts readable but its high half is not.
        auto m = client(); map(m, base); map(m, boundary, Rights::write); seed_registers(m);
        const u32 pointer = boundary-10;
        args(m, pointer, 0, 0x10000, 0x30000); put(m, pointer-4, guard);
        ok(m.x87.restore(image()));
        refused(m, [&] { return fault(Stop::memory, GuestMemory::denied, [&] { invoke(m); }); });
        const auto error = m.ram.last_fault();
        PREC_CHECK(error && error->access == GuestMemory::Access::load && error->address == pointer+8 &&
                   error->failed_at == boundary && error->size == 4);
        PREC_CHECK(get(m, pointer-4) == guard);
    }
    {
        auto m = client(); map(m, base); seed_registers(m); args(m, sp, 0, 0x10000, 0x30000);
        put(m, sp-4, guard);
        refused(m, [&] { return fault(Stop::unsupported, FpStatus::bad_phase, [&] { invoke(m); }); });
        PREC_CHECK(!m.x87.initialized() && get(m, sp-4) == guard);
        auto pending = image(); pending.cw = 0x027e; pending.sw = 0x8081; // even if PC already matches
        ok(m.x87.restore(pending));
        refused(m, [&] { return fault(Stop::unsupported, FpStatus::pending_exception, [&] { invoke(m); }); });
        PREC_CHECK(get(m, sp-4) == guard);
    }
    return 0;
}
