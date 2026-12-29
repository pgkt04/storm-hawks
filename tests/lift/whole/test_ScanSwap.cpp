// Invented register states, guest RAM, and one synthetic call edge only.
#include "scan_swap.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <utility>

namespace {
using namespace pcode;
using namespace pcode::integer;
using whole::bsr_mem32;
using whole::xchg_reg32;

constexpr unsigned eax = 0, ecx = 4, edx = 8, ebx = 12, edi = 28;
constexpr unsigned zf = 0x206, df = 0x20a, id = 0x214;
constexpr std::array undefined_after_bsr{0x200u, 0x202u, 0x204u, 0x207u, 0x20bu};
constexpr u32 pc = 0x1500, page = 0x5000;
constexpr Site setup{0, 0, Site::whole_instruction};

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "ScanSwap:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

template<unsigned a, unsigned b>
concept Exchange = requires(Step& s) { xchg_reg32<a, b>(s); };
template<unsigned d>
concept Scan = requires(Step& s) { bsr_mem32<d>(s, page); };
static_assert(!Exchange<eax + 1, esp> && !Exchange<edi, 32> && !Scan<1> && !Scan<32>);

Machine fresh(Word budget = 48) { return Machine({}, 0x1000, 0x2000, page, page + 0x2000, budget); }

bool same(const Registers& a, const Registers& b) {
    if (a.gpr != b.gpr || a.gpr_known != b.gpr_known || a.flags != b.flags) return false;
    for (unsigned f = flags_base; f < flags_end; ++f)
        if (a.known.defined(f) != b.known.defined(f)) return false;
    return true;
}

template<class F>
void refused(Machine& m, Stop reason, F action, Status status = Status::ok, CallStatus call = CallStatus::unknown) {
    const auto before = m.regs;
    const auto budget = m.remaining;
    const auto owner = m.opaque_owner();
    try { action(); }
    catch (const Fault& f) {
        CHECK(f.pc == pc && f.reason == reason && f.memory == status && f.call == call);
        CHECK(same(m.regs, before) && m.remaining == budget && m.opaque_owner() == owner);
        return;
    }
    CHECK(false);
}

template<unsigned dst>
void scan(Machine& m, Word address) {
    const auto budget = m.remaining;
    Step s(m, pc, 5);
    bsr_mem32<dst>(s, address);
    s.retire();
    CHECK(m.remaining == budget - 1);
}

template<unsigned a, unsigned b>
void exchange(Machine& m) {
    const auto budget = m.remaining;
    Step s(m, pc, 1);
    xchg_reg32<a, b>(s);
    s.retire();
    CHECK(m.remaining == budget - 1);
}

void check_scan_flags(Machine& m, bool zero) {
    const Step view(m, pc, 1);
    CHECK(view.flag(zf) == zero && view.flag(df) == 1);
    for (const auto f : undefined_after_bsr)
        refused(m, Stop::undefined_flag, [&] { (void)view.flag(f); });
    refused(m, Stop::undefined_flag, [&] { (void)view.flag(id); });
}

void nonzero_words() {
    auto m = fresh();
    constexpr u32 ea = page + GuestMemory::page_size - 1;
    for (const u32 base : {page, page + GuestMemory::page_size})
        CHECK(m.ram.map_page(setup, base, GuestMemory::Rights::read_write) == Status::ok);
    constexpr struct { u32 bits, index; } cases[] = {
        {1u, 0u}, {0x1ffu, 8u}, {0x08004001u, 27u}, {0x7fffffffu, 30u}, {0x80000001u, 31u}
    };
    for (const auto [bits, index] : cases) {
        CHECK(m.ram.store(setup, ea, bits) == Status::ok);
        Step seed(m, pc, 1);
        seed.invalidate_volatile();
        seed.put(eax + 1, 1, 0xff); // No old destination dword is available.
        seed.put(edx, 1, 0x7e);
        seed.set_flag(zf, 1);
        seed.set_flag(df, 1);
        for (const auto f : undefined_after_bsr) seed.set_flag(f, 1);
        seed.retire();
        const u32 known = m.regs.gpr_known;
        scan<eax>(m, ea);
        Step view(m, pc, 1);
        CHECK(view.reg(eax, 4) == index && view.reg(edx, 1) == 0x7e);
        CHECK(m.regs.gpr_known == (known | 0xfu) && view.load(ea, 4) == bits);
        check_scan_flags(m, false);
    }
}

void zero_invalidates_exactly_one_dword() {
    auto m = fresh();
    CHECK(m.ram.map_page(setup, page, GuestMemory::Rights::read) == Status::ok);
    Step seed(m, pc, 1);
    seed.invalidate_volatile();
    seed.put(eax + 1, 1, 0xd7);
    seed.put(edi, 4, 0xaf3c5d61);
    seed.set_flag(df, 1);
    seed.set_flag(zf, 0);
    for (const auto f : undefined_after_bsr) seed.set_flag(f, 0);
    seed.retire();
    const u32 known = m.regs.gpr_known;
    scan<edi>(m, page + 3);
    CHECK(m.regs.gpr_known == (known & ~(0xfu << edi)));
    CHECK(Step(m, pc, 1).reg(eax + 1, 1) == 0xd7);
    check_scan_flags(m, true);
    for (unsigned i = 0; i < 4; ++i)
        refused(m, Stop::undefined_gpr, [&] { (void)Step(m, pc, 1).reg(edi + i, 1); });
    Step partial(m, pc, 1);
    partial.put(edi, 2, 0xfedc);
    partial.retire();
    CHECK(Step(m, pc, 1).reg(edi, 2) == 0xfedc);
    refused(m, Stop::undefined_gpr, [&] { exchange<edi, ebx>(m); });
}

void address_register_alias() {
    auto m = fresh();
    constexpr std::array<u8, 4> source{0x08, 0, 0, 0};
    CHECK(m.ram.map_page(setup, 0, GuestMemory::Rights::read, source) == Status::ok);
    Step seed(m, pc, 1);
    seed.put(esp, 4, 0xfffffff0u);
    seed.retire();
    const auto indirect = [&] {
        Step s(m, pc, 5);
        bsr_mem32<esp>(s, static_cast<u32>(s.reg(esp, 4) + 0x10u));
        s.retire();
    };
    indirect(); // Read from the original wrapped EA before overwriting ESP.
    CHECK(Step(m, pc, 1).reg(esp, 4) == 3 && !m.ram.last_fault());
    indirect(); // The initialized zero at [3 + 16] leaves ESP undefined.
    CHECK(Step(m, pc, 1).flag(zf) == 1);
    refused(m, Stop::undefined_gpr, indirect);
    CHECK(!m.ram.last_fault() && m.policy.depth() == 0);
}

void faulting_loads_and_budget() {
    auto m = fresh();
    constexpr u32 ea = page + GuestMemory::page_size - 1;
    Step seed(m, pc, 1);
    seed.set_flag(zf, 1);
    seed.put(eax, 4, 0x2345678);
    seed.retire();
    CHECK(m.ram.map_page(setup, page, GuestMemory::Rights::read_write) == Status::ok);
    refused(m, Stop::memory, [&] { scan<eax>(m, ea); }, GuestMemory::unmapped);
    auto fault = m.ram.last_fault();
    CHECK(fault && fault->access == GuestMemory::Access::load && fault->address == ea && fault->size == 4);
    CHECK(fault->failed_at == ea + 1 && fault->site.va == pc && fault->site.length == 5);
    CHECK(m.ram.map_page(setup, ea + 1, GuestMemory::Rights::read_write) == Status::ok);
    constexpr std::array<u8, 3> prefix{0xff, 0x61, 0xb4};
    CHECK(m.ram.store_partial(setup, ea, prefix, 4) == Status::ok);
    refused(m, Stop::memory, [&] { scan<eax>(m, ea); }, GuestMemory::uninitialized);
    fault = m.ram.last_fault();
    CHECK(fault && fault->address == ea && fault->failed_at == ea + 3 && fault->size == 4);
    CHECK(m.ram.map_page(setup, 0xfffff000, GuestMemory::Rights::read) == Status::ok);
    refused(m, Stop::memory, [&] { scan<eax>(m, 0xfffffffeu); }, GuestMemory::wrap);
    fault = m.ram.last_fault();
    CHECK(fault && fault->address == 0xfffffffeu && fault->failed_at == (Word{1} << 32));

    auto last = fresh(1);
    exchange<eax, eax>(last);
    refused(last, Stop::exhausted, [&] { scan<eax>(last, page); });
    refused(last, Stop::exhausted, [&] { exchange<eax, esp>(last); });
    CHECK(!last.ram.last_fault());
}

void unknown_exchange_inputs() {
    auto m = fresh();
    Step seed(m, pc, 1);
    seed.invalidate_volatile();
    seed.put(ecx, 2, 0x2431);
    seed.put(ecx + 3, 1, 0x6d); // Missing byte is in the middle.
    seed.put(eax, 4, 0x80df3711);
    seed.set_flag(zf, 1); // XCHG neither requires nor defines any flag.
    seed.retire();
    refused(m, Stop::undefined_gpr, [&] { exchange<ecx, eax>(m); });
    refused(m, Stop::undefined_gpr, [&] { exchange<eax, ecx>(m); });
    refused(m, Stop::undefined_gpr, [&] { exchange<ecx, ecx>(m); });
    const auto before = m.regs;
    exchange<eax, eax>(m);
    CHECK(same(m.regs, before));
    Step fill(m, pc, 1);
    fill.put(ecx + 2, 1, 0xa5);
    fill.retire();
    auto expected = m.regs;
    for (unsigned i = 0; i < 4; ++i) std::swap(expected.gpr[eax + i], expected.gpr[ecx + i]);
    exchange<eax, ecx>(m);
    CHECK(same(m.regs, expected));
    CHECK(Step(m, pc, 1).reg(eax, 4) == 0x6da52431u && Step(m, pc, 1).reg(ecx, 4) == 0x80df3711u);
}

void import_boundaries() {
    auto m = fresh();
    constexpr ImportDefinition tag{0x1140, 0x1190, 0x3100, ebx};
    CHECK(m.ram.map_page(setup, page, GuestMemory::Rights::read_write) == Status::ok);
    Step(m, tag.load_pc, 6).retire_import(tag);
    refused(m, Stop::unsupported, [&] { exchange<eax, ebx>(m); });
    refused(m, Stop::unsupported, [&] { exchange<ebx, eax>(m); });
    refused(m, Stop::unsupported, [&] { exchange<ebx, ebx>(m); });
    refused(m, Stop::unsupported, [&] { scan<ebx>(m, page); }); // Undefined output is not a definition.
    scan<edi>(m, page);
    exchange<eax, ecx>(m);
    CHECK(Step(m, pc, 1).holds_import(tag));
    CHECK(m.ram.store(setup, page, u32{0x83ff}) == Status::ok);
    Step replacement(m, pc, 5);
    bsr_mem32<ebx>(replacement, page);
    CHECK(replacement.reg(ebx, 4) == 15 && !replacement.holds_import(tag));
    CHECK(Step(m, pc, 1).holds_import(tag)); // Not published until retirement.
    replacement.retire();
    CHECK(!m.opaque_owner() && Step(m, pc, 1).reg(ebx, 4) == 15);
}

void esp_is_data_not_a_shadow_transition() {
    constexpr CallEdge edge{0x1140, 0x1200, 0x1145};
    constexpr std::array edges{edge};
    constexpr u32 top = page + 0x400, other = page + 0x100, owner = 0x1100;
    Machine m(edges, 0x1000, 0x2000, page, page + 0x2000, 16);
    CHECK(m.ram.map_page(setup, page, GuestMemory::Rights::read_write) == Status::ok);
    CHECK(m.ram.store(setup, other, static_cast<u32>(edge.resume)) == Status::ok);
    Step seed(m, pc, 1);
    seed.put(esp, 4, top);
    seed.put(eax, 4, other);
    seed.retire();
    (void)Step(m, static_cast<u32>(edge.site), 5).call(owner, static_cast<u32>(edge.target), static_cast<u32>(edge.resume));
    const auto hold = m.policy.hold_return();
    const auto policy_budget = m.policy.remaining();
    CHECK(m.policy.balanced_hold(hold));
    exchange<eax, esp>(m);
    const Step displaced(m, pc, 1);
    CHECK(displaced.reg(esp, 4) == other && displaced.reg(eax, 4) == top - 4);
    CHECK(m.policy.remaining() == policy_budget && m.policy.depth() == 1 && m.callers[0] == owner);
    CHECK(m.policy.balanced_hold(hold));
    // Same return word at the wrong slot must still fail; even the valid
    // observer receipt cannot rebind that protected slot to the new ESP.
    refused(m, Stop::bad_return, [&] { (void)Step(m, pc, 1).ret(0, hold); }, Status::ok, CallStatus::return_mismatch);
    CHECK(m.policy.balanced_hold(hold) && m.policy.remaining() == policy_budget);
    exchange<eax, esp>(m);
    const auto resumed = Step(m, pc, 1).ret(0, hold);
    CHECK(resumed.owner == owner && resumed.pc == edge.resume && m.policy.depth() == 0);
    CHECK(Step(m, pc, 1).reg(esp, 4) == top);
}
} // namespace

int main() {
    nonzero_words();
    zero_invalidates_exactly_one_dword();
    address_register_alias();
    faulting_loads_and_budget();
    unknown_exchange_inputs();
    import_boundaries();
    esp_is_data_not_a_shadow_transition();
}
