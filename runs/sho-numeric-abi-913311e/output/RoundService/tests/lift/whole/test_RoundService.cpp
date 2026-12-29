// Synthetic, prepublication stage only. No program table or local_call.
#include "numeric_returns.hpp"
#include "precision_fixture.hpp"

namespace {
using namespace precision_fixture;
using numeric_returns::prepare;
constexpr Site near_call{0x410100, 5, Site::whole_instruction};
constexpr Site imported{0x410200, 6, Site::whole_instruction};
constexpr auto down = Service::floor_value, up = Service::ceil_value;
constexpr auto maximum = Service::limits_max, epsilon = Service::limits_epsilon;
constexpr u32 split = boundary - 4;
constexpr Word below_minus_one = 0xbff0000000000001ull;
constexpr F80 minus_two{{0, 0, 0, 0, 0, 0, 0, 0x80, 0, 0xc0}};
constexpr F80 minus_one{{0, 0, 0, 0, 0, 0, 0, 0x80, 0xff, 0xbf}};

void initialize(Client& m, u32 pointer, Rights high_page = Rights::read_write) {
    m.stack = {base, end};
    map(m, base);
    map(m, boundary, high_page);
    seed_registers(m);
    reg(m, esp, pointer);
    put(m, pointer - 4, guard);
    auto state = image();
    state.occupied = 0;
    state.known = FpStatus::conditions;
    state.sw = 0x4f22; // nonzero TOP and conditions, DE and PE already sticky
    ok(m.x87.restore(state));
    m.mxcsr = 0x1fa2;
}

void rejected(Frame& frame, Service s, const Client& m) {
    try {
        (void)prepare(frame, s, m);
    } catch (const Blocked& b) {
        PREC_CHECK(b.site == frame.site.va);
        return;
    }
    PREC_CHECK(false);
}

void unreadable(Client& m, Status status, u32 bad_byte) {
    Frame f(m, m.environment, near_call);
    try {
        (void)prepare(f, down, m);
    } catch (const Fault& fault) {
        PREC_CHECK(fault.reason == Stop::memory && fault.memory == status && fault.pc == near_call.va);
        const auto error = m.ram.last_fault();
        PREC_CHECK(error && error->site.va == near_call.va && error->access == GuestMemory::Access::load);
        PREC_CHECK(error->address == split && error->size == 8 && error->failed_at == bad_byte);
        PREC_CHECK(!f.has_result() && get(m, split - 4) == guard);
        return;
    }
    PREC_CHECK(false);
}

void qword_access() {
    auto m = client();
    initialize(m, split);
    ok(m.ram.store(setup, split, below_minus_one));
    const auto before = m.x87.snapshot();
    const auto regs = m.regs;
    const auto budget = m.remaining;
    Frame f(m, m.environment, near_call), c(m, m.environment, imported);
    // The only nonzero payload bit is on the other page from the exponent.
    PREC_CHECK(prepare(f, down, m).bytes == minus_two.bytes);
    PREC_CHECK(prepare(c, up, m).bytes == minus_one.bytes);
    PREC_CHECK(!f.has_result() && !c.has_result() && get(m, split - 4) == guard);
    PREC_CHECK(get(m, split) == 1 && get(m, split + 4) == 0xbff00000u);
    PREC_CHECK(same_image(before, m.x87.snapshot()) && before.known == m.x87.snapshot().known);
    PREC_CHECK(same_regs(regs, m.regs) && m.remaining == budget && m.mxcsr == 0x1fa2);

    // Withdrawing even one byte must not synthesize a zero fraction or sign.
    for (u32 i = 0; i != 8; ++i) {
        ok(m.ram.store_partial(setup, split + i, {}, 1));
        unreadable(m, GuestMemory::uninitialized, split + i);
        ok(m.ram.store(setup, split, below_minus_one));
    }
    auto denied = client();
    initialize(denied, split, Rights::write);
    ok(denied.ram.store(setup, split, below_minus_one));
    unreadable(denied, GuestMemory::denied, boundary);
}

void effects() {
    auto m = client();
    initialize(m, sp);
    Frame f(m, m.environment, near_call), c(m, m.environment, imported);
    // Even DE and PE sticky in both ledgers grant no denormal path.
    for (const Word input : {Word{1}, Word{0x800fffffffffffff}, Word{0x7ff0000000000000},
                             Word{0xfff8000000000001}, Word{0x7ff0000000000001}}) {
        ok(m.ram.store(setup, sp, input));
        rejected(f, down, m);
        rejected(c, up, m);
    }
    ok(m.ram.store(setup, sp, below_minus_one));
    const auto normal = m.x87.snapshot();
    auto pending = normal;
    pending.cw = 0x035f;
    pending.sw = 0x80a0; // pending unmasked PE, not the masked sticky witness
    ok(m.x87.restore(pending));
    rejected(f, down, m);
    PREC_CHECK(same_image(pending, m.x87.snapshot()) && m.mxcsr == 0x1fa2);
    ok(m.x87.restore(normal));
    m.mxcsr = 0x1f9f; // every sticky except PE
    rejected(c, up, m);
    auto missing = normal;
    missing.sw = 0x1f;
    ok(m.x87.restore(missing));
    m.mxcsr = 0x1fbf;
    rejected(f, down, m);
    // Exact input needs neither PE, despite the same exponent and sign.
    m.mxcsr = 0x1f80;
    ok(m.ram.store(setup, sp, below_minus_one - 1));
    PREC_CHECK(prepare(f, down, m).bytes == minus_one.bytes);
    PREC_CHECK(same_image(missing, m.x87.snapshot()) && m.mxcsr == 0x1f80);
    PREC_CHECK(get(m, sp - 4) == guard && !f.has_result() && !c.has_result());
}

void zero_arguments() {
    auto m = client();
    initialize(m, end); // writable return word; [ESP] is outside the map
    Frame frame(m, m.environment, imported);
    m.mxcsr.reset();
    rejected(frame, maximum, m);
    for (unsigned bit = 6; bit != 32; ++bit) {
        m.mxcsr = 0x1fbfu ^ (u32{1} << bit);
        rejected(frame, epsilon, m);
    }
    m.mxcsr = 0x1fbf;
    constexpr F80 largest{{0, 0, 0, 0, 0, 0xff, 0xff, 0xff, 0x7e, 0x40}};
    constexpr F80 spacing{{0, 0, 0, 0, 0, 0, 0, 0x80, 0xe8, 0x3f}};
    PREC_CHECK(prepare(frame, maximum, m).bytes == largest.bytes);
    PREC_CHECK(prepare(frame, epsilon, m).bytes == spacing.bytes);
    PREC_CHECK(!m.ram.last_fault() && get(m, end - 4) == guard && !frame.has_result());
    rejected(frame, up, m); // same call shape, but the qword would exceed the ceiling
}

void invalid_frame() {
    auto m = client();
    initialize(m, sp);
    ok(m.ram.store(setup, sp, below_minus_one));
    Frame f(m, m.environment, near_call), c(m, m.environment, imported);
    rejected(f, up, m);
    rejected(f, maximum, m);
    rejected(c, down, m);
    rejected(c, Service::long_divide, m);
    for (const Site site : {Site{0, 5, Site::whole_instruction}, Site{UINT32_MAX - 4, 5, Site::whole_instruction},
                            Site{near_call.va, 5, 0}}) {
        Frame malformed(m, m.environment, site);
        rejected(malformed, down, m);
    }
    auto other = client();
    initialize(other, sp);
    Frame foreign_memory(other, m.environment, near_call), foreign_env(m, other.environment, near_call);
    rejected(foreign_memory, down, m);
    rejected(foreign_env, down, m);
    c.set_result_pair(17, 19);
    rejected(c, epsilon, m);
    PREC_CHECK(c.result() == 17 && c.high_result() == 19);
    // A completely readable high dword at a protected ancestor's return
    // slot does not extend the current argument window.
    const auto& e = edges.front();
    const auto call = m.policy.call(CallKind::direct, e.site, e.target, e.resume, sp + 8);
    PREC_CHECK(call.status == CallStatus::ok && call.esp == sp + 4);
    put(m, sp + 4, u32(e.resume));
    rejected(f, down, m);
    PREC_CHECK(get(m, sp + 4) == e.resume && get(m, sp - 4) == guard && !m.ram.last_fault());
}
} // namespace

int main() {
    qword_access();
    effects();
    zero_arguments();
    invalid_frame();
}
