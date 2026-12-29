#include "control_precision.hpp"
#include "precision_fixture.hpp"

int main() {
    using namespace precision_fixture;
    {
        auto m = client(); normal(m);
        const auto regs = m.regs; const auto xmm = m.xmm;
        // Admit each valid initial PC, including an idempotent write. Keep a
        // non-default TOP, status conditions, empty lane bytes and FIP intact.
        for (u16 pc : {0u, 0x200u, 0x300u}) {
            for (u16 rc : {0u, 0x400u, 0x800u, 0xc00u}) {
                for (u16 masks : {0u, 0x21u, 0x3fu}) {
                    auto want = image();
                    want.cw = u16(0x40 | rc | pc | masks);
                    want.sw = u16(0x5f00 | (masks & 0x21u) | ((masks & 1u) ? 0x40u : 0));
                    ok(m.x87.restore(want));
                    Frame f(m, m.environment, call_site);
                    control_precision(m, f);
                    want.cw = u16(0x0240 | rc | masks); // architectural 10b, not the CRT selector
                    PREC_CHECK(f.has_result() && f.result() == 0 && same_image(m.x87.snapshot(), want));
                    PREC_CHECK(!m.x87.fip_site() && !m.x87.last_fault_site());
                }
            }
        }
        PREC_CHECK(same_regs(m.regs, regs) && same_xmm(m.xmm, xmm));
        PREC_CHECK(m.remaining == 20 && get(m, sp-4) == guard && get(m, sp+12) == guard);
        PREC_CHECK(get(m, sp) == 0 && get(m, sp+4) == 0x10000 && get(m, sp+8) == 0x30000);
    }
    {
        auto m = client(); normal(m);
        // Give both diagnostics meaningful independent values. Snapshot +
        // restore would accidentally erase both, even with an identical FIP.
        const Insn push{0x403350, 2}, miss{0x40337b, 6};
        auto host = m.x87.with_memory(m.ram);
        ok(host.fld1(push, 0, 2));
        PREC_CHECK(host.fld_m32(miss, 0, 4, 3, 0x900010) == GuestMemory::unmapped);
        PREC_CHECK(same_site(m.x87.fip_site(), push.at(0)));
        PREC_CHECK(same_site(m.x87.last_fault_site(), miss.at(3)));
        auto want = m.x87.snapshot(); want.cw = 0x027f;
        Frame f(m, m.environment, call_site);
        control_precision(m, f);
        PREC_CHECK(f.has_result() && f.result() == 0 && same_image(m.x87.snapshot(), want));
        PREC_CHECK(same_site(m.x87.fip_site(), push.at(0)));
        PREC_CHECK(same_site(m.x87.last_fault_site(), miss.at(3)));
    }
    {
        auto m = client(); normal(m);
        const auto before = m.x87.snapshot();
        constexpr u32 output = sp + 0x50;
        put(m, output, guard);
        constexpr std::array<std::array<u32, 3>, 11> unsupported{{
            {output, 0x10000, 0x30000}, {0xfffffffdu, 0x10000, 0x30000}, // never write a currentControl
            {0, 0, 0}, {0, 0, 0x30000}, {0, 0x20000, 0x30000}, {0, 0x30000, 0x30000},
            {0, 0x200, 0x300}, {0, 0x30000, 0x10000}, {0, 0x10000, 0x30001},
            {0, 0x10001, 0x30000}, {0, 0x80010000u, 0x30000}
        }};
        for (auto words : unsupported) {
            args(m, sp, words[0], words[1], words[2]);
            Frame f(m, m.environment, call_site);
            PREC_CHECK(blocked([&] { control_precision(m, f); }));
            PREC_CHECK(!f.has_result() && same_image(m.x87.snapshot(), before));
            PREC_CHECK(get(m, output) == guard && get(m, sp-4) == guard && !m.ram.last_fault());
        }
        args(m, sp, 0, 0x10000, 0x30000);
        for (auto site : {Site{call_site.va, 6, Site::whole_instruction}, Site{call_site.va, 5, 0}}) {
            Frame f(m, m.environment, site);
            PREC_CHECK(blocked([&] { control_precision(m, f); }));
            PREC_CHECK(!f.has_result() && same_image(m.x87.snapshot(), before));
        }
        auto other = client(); normal(other);
        Frame foreign(other, other.environment, call_site);
        PREC_CHECK(blocked([&] { control_precision(m, foreign); }));
        PREC_CHECK(!foreign.has_result() && same_image(m.x87.snapshot(), before));
        PREC_CHECK(same_image(other.x87.snapshot(), before));
    }
    {
        auto m = client(); map(m, base); args(m, sp, 0, 0x10000, 0x30000);
        Frame f(m, m.environment, call_site);
        PREC_CHECK(fault(Stop::unsupported, FpStatus::bad_phase, [&] { control_precision(m, f); }));
        PREC_CHECK(!m.x87.initialized() && !f.has_result()); // storage zeros are not a known FP snapshot
        auto pending = image(); pending.cw = 0x037e; pending.sw = 0xdf81;
        ok(m.x87.restore(pending)); // IE unmasked; ES and B set
        PREC_CHECK(fault(Stop::unsupported, FpStatus::pending_exception, [&] { control_precision(m, f); }));
        PREC_CHECK(!f.has_result() && same_image(m.x87.snapshot(), pending));
    }
    {
        auto m = client(); map(m, base); map(m, boundary, Rights::write);
        const u32 pointer = boundary-10; args(m, pointer, 0, 0x10000, 0x30000);
        const auto before = image(); ok(m.x87.restore(before));
        Frame f(m, m.environment, call_site);
        PREC_CHECK(fault(Stop::memory, GuestMemory::denied, [&] { control_precision(m, f); }));
        const auto error = m.ram.last_fault();
        PREC_CHECK(error && error->access == GuestMemory::Access::load && error->size == 4 &&
                   error->address == pointer+8 && error->failed_at == boundary);
        PREC_CHECK(!f.has_result() && same_image(m.x87.snapshot(), before));
    }
    return 0;
}
