// Synthetic x87 state, RAM, call address and instructions. No recovered operations.
#include "service.hpp"

#include <cstdio>
#include <cstdlib>

namespace whole {
LocalInput sample_input() { std::abort(); }  // An opaque scalar return must never sample the host.
}

namespace {
using namespace whole;
constexpr Status ok = Status::ok;
constexpr Site setup{0x1000, 1, Site::whole_instruction};
constexpr Insn load_one{0x1010, 2}, compare_pop{0x1020, 2}, exchange{0x1030, 2};
constexpr Insn read_sw{0x1040, 2}, compare_return{0x1050, 2}, pop_return{0x1060, 3};
constexpr u32 lo = 0x24000, hi = lo + GuestMemory::page_size, sp = hi - 32, pc = 0x1100;

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "%d: %s\n", __LINE__, #x); std::exit(EXIT_FAILURE); } } while (false)

bool at(std::optional<Site> s, Site wanted) {
    return s && s->va == wanted.va && s->length == wanted.length && s->op == wanted.op;
}

void provenance(unsigned t, u16 cw) {
    Client m({}, 0x1000, 0x2000, lo, hi, 32);
    m.stack = {lo, hi};
    m.mxcsr = 0x1fa0;
    CHECK(m.ram.map_page(setup, lo, GuestMemory::Rights::read_write) == ok);
    Step seed(m, setup.va, setup.length);
    seed.put(esp, 4, sp);
    seed.retire();

    X87Unit::Image initial{};
    initial.cw = cw;
    constexpr u16 sticky_and_sf = 0x0061;  // masked IE and PE; SF has its required IE
    initial.sw = static_cast<u16>((t << 11) | sticky_and_sf);
    initial.fip = 0x1250;
    for (unsigned i = 0; i < initial.physical.size(); ++i)
        initial.physical[i].bytes.fill(static_cast<u8>(0x60u + i));
    CHECK(m.x87.restore(initial) == ok);
    auto host = m.x87.with_memory(m.ram);
    CHECK(host.fld1(load_one, 0, 1) == ok);
    CHECK(host.compare(compare_pop, 0, 1, 0, 1, false, nullptr) == ok);
    CHECK(host.fxch(exchange, 0, 0) == FpStack::stack_underflow);
    const auto before = m.x87.snapshot();
    CHECK(before.occupied == 0 && before.known == FpStatus::conditions && before.fip == compare_pop.va);
    CHECK(at(m.x87.fip_site(), compare_pop.at(0)));
    CHECK(at(m.x87.last_fault_site(), exchange.at(Site::whole_instruction)));

    local_call(m, pc, Service::limits_epsilon);
    const auto published = m.x87.snapshot();
    const unsigned slot = (t + 7u) & 7u;
    CHECK(published.occupied == (1u << slot) && !published.fip && !m.x87.fip_site());
    CHECK(published.sw == ((before.sw & ~0x3800u) | (slot << 11)) && published.known == 0);
    CHECK(published.cw == cw && m.x87.masked_precision_sticky() && m.mxcsr == 0x1fa0u);
    CHECK(at(m.x87.last_fault_site(), exchange.at(Site::whole_instruction)));
    for (unsigned i = 0; i < 8; ++i)
        if (i != slot) CHECK(published.physical[i].bytes == before.physical[i].bytes);

    // Unknown FIP is data, not merely absence of a last-write site. Neither
    // snapshot/restore nor a nonwaiting control-word store may invent one.
    X87Unit copy;
    CHECK(copy.restore(published) == ok);
    CHECK(!copy.snapshot().fip && !copy.fip_site());
    auto c = copy.with_memory(m.ram);
    CHECK(c.fnstcw_m16({0x1048, 3}, 1, lo) == ok);
    CHECK(!copy.snapshot().fip && !copy.fip_site());
    u16 sw = 0x5aa5;
    CHECK(c.fnstsw(read_sw, sw) == FpStatus::unknown_condition && sw == 0x5aa5);
    CHECK(c.fxch(exchange, 0, 1) == FpStack::stack_underflow);  // old payload is not ST(1)
    CHECK(!copy.snapshot().fip && !copy.fip_site());

    // A witnessed compare defines all conditions and a new FIP, without
    // retroactively granting a value to the opaque return's condition bits.
    CHECK(c.compare(compare_return, 0, 1, 0, 0, false, nullptr) == ok);
    CHECK(copy.snapshot().fip == compare_return.va && at(copy.fip_site(), compare_return.at(0)));
    CHECK(c.fnstsw(read_sw, sw) == ok);
    CHECK(sw == ((slot << 11) | sticky_and_sf | 0x4000u));
    CHECK(c.fstp_m32(pop_return, 0, 1, 2, lo) == ok);
    u32 returned{};
    CHECK(m.ram.load(setup, lo, returned) == ok && returned == 0x34000000u);
    CHECK(copy.snapshot().occupied == 0 && ((copy.snapshot().sw >> 11) & 7u) == t);
}
}  // namespace

int main() {
    for (unsigned t = 0; t < 8; ++t)
        for (const u16 cw : {u16{0x007f}, u16{0x027f}, u16{0x037f}}) provenance(t, cw);
}
