// Synthetic value-boundary probes only. No service dispatch, borrowed permit,
// guest instruction stream or inferred lifetime for an actual string.
#include "narrow_view.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <span>
#include <utility>

namespace {
using namespace whole;
using narrow_detail::Rule;
using Rights = GuestMemory::Rights;
using Rules = std::span<const Rule>;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "ViewAudit:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

constexpr Site label{0x1631, 6, Site::whole_instruction};
constexpr Site setup{0x1270, 5, Site::whole_instruction};
constexpr CallEdge edge{0x1120, 0x1500, 0x1125};
constexpr u32 page = GuestMemory::page_size, seam = 0x35000, low = seam - page, high = seam + page;
constexpr u32 object = seam - 12, data = object + 4, top = object - 40, pending = top - 4;
constexpr Rule permits[]{{label.va, object - top}};

enum class Want { address, blocked, stack, unknown, exhausted, hole, denied };

void reg(Client& m, unsigned offset, u32 value) {
    std::memcpy(m.regs.gpr.data() + offset, &value, sizeof(value));
    m.regs.gpr_known |= u32{15} << offset;
}

// Failed reads cannot hide mutations elsewhere or an invented definition.
// Include the pending slot and the whole gap before the receiver.
auto observe(GuestMemory& ram) {
    std::array<std::pair<Status, u8>, object + 28 - pending> bytes{};
    for (u32 i = 0; i < bytes.size(); ++i)
        bytes[i].first = ram.load(setup, pending + i, bytes[i].second);
    return bytes;
}

void attempt(Client& m, Frame& f, Want want, Rules rules = permits, u32 result = data) {
    const auto bytes = observe(m.ram);
    const auto regs = m.regs;
    const auto budget = m.remaining, transfers = m.policy.remaining();
    const auto depth = m.policy.depth();
    const bool staged = f.has_result();
    const u32 previous = staged ? f.result() : 0;
    try {
        narrow_detail::view(m, f, rules);
        CHECK(want == Want::address && f.has_result() && f.result() == result);
    } catch (const Blocked& e) {
        CHECK(want == Want::blocked && e.site == f.site.va);
    } catch (const Fault& e) {
        CHECK(e.pc == f.site.va);
        if (want == Want::stack) CHECK(e.reason == Stop::bad_call && e.call == CallStatus::stack_bounds);
        else if (want == Want::unknown) CHECK(e.reason == Stop::undefined_gpr);
        else if (want == Want::exhausted) CHECK(e.reason == Stop::exhausted);
        else {
            CHECK(e.reason == Stop::memory && (want == Want::hole || want == Want::denied));
            CHECK(e.memory == (want == Want::hole ? GuestMemory::uninitialized : GuestMemory::denied));
            const auto fault = m.ram.last_fault();
            CHECK(fault && fault->site.va == f.site.va && fault->status == e.memory);
        }
    }
    if (want != Want::address) CHECK(f.has_result() == staged && (!staged || f.result() == previous));
    CHECK(!f.has_high_result());
    CHECK(bytes == observe(m.ram) && regs.gpr == m.regs.gpr && regs.gpr_known == m.regs.gpr_known);
    CHECK(regs.flags == m.regs.flags && m.remaining == budget);
    CHECK(m.policy.remaining() == transfers && m.policy.depth() == depth);
}

struct Probe : Client {
    Probe() : Client({&edge, 1}, 0x1000, 0x2000, low, high, 32) {
        stack = {low, high};
        for (u32 base : {low, seam}) CHECK(ram.map_page(setup, base, Rights::read_write) == Status::ok);
        reg(*this, esp, top);
        reg(*this, 4, object);
        put(pending, 0xadb09e75u);
        // An opaque head that *looks* like a return-slot pointer must not
        // be interpreted. Neither is the inline area a pointer argument.
        put(object, pending);
        put(data, 0xf000fffdu);
        put(data + 4, 0x00ccffffu);
        put(data + 8, 0xffffffffu);
        put(data + 12, 0x81ff0080u);
        put(object + 20, 7u);
        put(object + 24, 15u);
    }
    template<class T> void put(u32 at, T value) { CHECK(ram.store(setup, at, value) == Status::ok); }
    void expect(Want want, Rules rules = permits) {
        Frame f(*this, environment, label);
        attempt(*this, f, want, rules);
    }
    void enclose(u32 slot) {
        const auto e = policy.call(CallKind::direct, edge.site, edge.target, edge.resume, slot + 4);
        CHECK(e.status == CallStatus::ok && e.esp == slot);
    }
};

void no_transient_writes() {
    // An overlapping byte write, even of the old value, revokes a witness.
    for (bool valid : {false, true}) {
        Probe m;
        if (!valid) m.put(data + 7, u8{1}); // unrelated NULs before and after
        for (u32 at = pending; at < object + 28; at += 4) {
            u32 word{};
            CHECK(m.ram.load(setup, at, word) == Status::ok && m.ram.can_watch_word(at));
            m.ram.watch_word(at, setup.va, word);
            m.put(at, word);
        }
        m.expect(valid ? Want::address : Want::blocked);
        for (u32 at = pending; at < object + 28; at += 4) {
            u32 word{};
            CHECK(m.ram.load(setup, at, word) == Status::ok);
            CHECK(m.ram.witnessed_word(at, setup.va, word));
        }
    }
}

void exact_extent() {
    Probe m;
    // Neither the former return word nor bytes between ESP and the receiver
    // are inputs. Invalidate them all without changing their backing bytes.
    CHECK(m.ram.store_partial(setup, pending, {}, object - pending) == Status::ok);
    m.expect(Want::address);
    for (u32 at = object; at < object + 28; ++at) {
        u8 old{};
        CHECK(m.ram.load(setup, at, old) == Status::ok);
        CHECK(m.ram.store_partial(setup, at, {}, 1) == Status::ok);
        m.expect(Want::hole); // includes opaque head, terminator and unused tail
        m.put(at, old);
    }
    m.expect(Want::address);
    // A partial record crosses a page. A new terminator does not revalidate
    // the withdrawn tail even though all scalar metadata is still defined.
    constexpr std::array<u8, 8> prefix{1, 2, 0, 4, 5, 6, 7, 0};
    CHECK(m.ram.store_partial(setup, data, prefix, 16) == Status::ok);
    m.expect(Want::hole);
    m.put(data + 8, UINT32_MAX);
    m.expect(Want::hole);
    m.put(data + 12, UINT32_MAX);
    m.expect(Want::address);
}

void page_windows() {
    // ESP == receiver. Only the pending four bytes are writable, and only
    // the record is readable. No room for a hidden argument or an overread.
    constexpr Rule adjacent[]{{label.va, 0}};
    for (u8 n : {u8{0}, u8{15}}) {
        std::array<u8, 28> record{};
        record.fill(0xc3);
        record[20] = record[24] = n;
        for (unsigned i : {21u, 22u, 23u, 25u, 26u, 27u}) record[i] = 0;
        for (unsigned cut : {0u, 1u, 2u, 3u}) {
            record[4 + n] = cut == 3 ? 0xe1 : 0; // absent NUL at the exact boundary
            Client m({}, 0x1000, 0x2000, low, high, 1);
            m.stack = {low, high};
            reg(m, esp, seam);
            reg(m, 4, seam);
            CHECK(m.ram.map_page(setup, low, Rights::write, {}, page - 4 + (cut == 1), page) == Status::ok);
            CHECK(m.ram.map_page(setup, seam, Rights::read, record, 0, 28 - (cut == 2)) == Status::ok);
            Frame f(m, m.environment, label);
            const Want outcome = cut == 3 ? Want::blocked : cut ? Want::denied : Want::address;
            attempt(m, f, outcome, adjacent, seam + 4);
        }
    }
}

void protected_frames() {
    for (u32 end : {object + 24, object + 27, object + 28}) {
        Probe m;
        m.enclose(end);
        CHECK(m.policy.fits_service(top, 0));
        m.expect(end == object + 28 ? Want::address : Want::stack);
    }
    {
        Probe m;
        m.enclose(object + 28);
        const auto hold = m.policy.hold_return();
        m.expect(Want::blocked);
        CHECK(m.policy.balanced_hold(hold));
    }
    {
        Probe m;
        m.stack.end = seam; // policy allows the whole record; loader does not
        m.expect(Want::stack);
        m.stack.end = command_page + page;
        m.expect(Want::stack);
    }
    for (u32 shift : {4u, 8u, 32u}) {
        // A wrapped delta could place the head or data at ESP-4, or leave
        // the entire record below the pending word on a dead stack.
        Probe m;
        reg(m, esp, object + shift);
        const Rule wrap[]{{label.va, UINT32_MAX - shift + 1}};
        m.expect(shift == 32 ? Want::stack : Want::blocked, wrap);
    }
}

void wrong_profiles() {
    Probe m;
    for (Site bad : {Site{label.va, 5, Site::whole_instruction}, Site{label.va, 6, 1}}) {
        Frame f(m, m.environment, bad);
        attempt(m, f, Want::blocked);
    }
    Frame f(m, m.environment, label);
    m.regs.gpr_known &= ~(1u << (esp + 2));
    attempt(m, f, Want::unknown);
    reg(m, esp, top);
    m.remaining = 0;
    attempt(m, f, Want::exhausted);
    m.remaining = 1;
    m.init.emplace(m.ram, m.stack);
    attempt(m, f, Want::blocked);
    m.init.reset();
    attempt(m, f, Want::address);
    attempt(m, f, Want::blocked); // staged scalar must not be overwritten
    constexpr ImportDefinition opaque{0x1540, 0x1590, 0x8500, 24};
    m.remaining = 2;
    Step(m, opaque.load_pc, 6).retire_import(opaque);
    m.expect(Want::blocked);
    CHECK(Step(m, label.va, 6).holds_import(opaque));
}
} // namespace

int main() {
    no_transient_writes();
    exact_extent();
    page_windows();
    protected_frames();
    wrong_profiles();
}
