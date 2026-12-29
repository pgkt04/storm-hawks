// Generic guest record and frame controls, with entirely invented permit
// labels. No imported member, emitted client function, or service retirement.
#include "narrow_view.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {
using namespace whole;
using narrow_detail::Rule;
using narrow_detail::view;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "CStringBody:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

constexpr Site site{0x132b, 6, Site::whole_instruction};
constexpr u32 lo = 0x24000, hi = lo + GuestMemory::page_size, sp = lo + 0x220;
constexpr u32 delta = 0x14, pending = 0x4b7189c3u;
constexpr Rule permit[]{{0x1061, 8}, {site.va, delta}, {0x1a00, 12}};

struct Model {
    Client m{{}, 0x1000, 0x2000, lo, hi, 29};
    explicit Model(u32 top = sp) {
        CHECK(m.ram.map_page(site, lo, GuestMemory::Rights::read_write) == Status::ok);
        m.stack = {lo, hi};
        // All other GPRs are undefined, including a putative result or hidden argument.
        m.regs.gpr_known = 0;
        reg(esp, top);
        reg(4, top + delta);
        put(top - 4, pending);
    }
    void reg(unsigned off, u32 value) {
        std::memcpy(m.regs.gpr.data() + off, &value, sizeof(value));
        m.regs.gpr_known |= u32{15} << off;
    }
    template<class T> void put(u32 address, T value) {
        CHECK(m.ram.store(site, address, value) == Status::ok);
    }
    u32 word(u32 address) {
        u32 value;
        CHECK(m.ram.load(site, address, value) == Status::ok);
        return value;
    }
    // Values are invented bytes, not a construction protocol. The head is
    // deliberately not a usable pointer. The payload need not be ASCII and
    // may contain NUL before the declared endpoint.
    void record(u32 at, u32 length, u32 selector) {
        put(at, 0xfedcba98u);
        for (u32 i = 0; i != 16; ++i) put(at + 4 + i, u8(i == length || i == 0 ? 0 : 128 + i));
        put(at + 20, length);
        put(at + 24, selector);
    }
    std::array<u32, 7> words(u32 at) {
        std::array<u32, 7> result;
        for (u32 i = 0; i != result.size(); ++i) result[i] = word(at + 4 * i);
        return result;
    }
};

void positive() {
    for (u32 length = 0; length != 16; ++length) {
        const u32 top = sp + 8 * length, at = top + delta;
        Model t(top);
        t.record(at, length, length % 2 ? length : 15);
        const auto before = t.words(at);
        const auto regs = t.m.regs;
        const auto budget = t.m.remaining, transfers = t.m.policy.remaining();
        Frame f(t.m, t.m.environment, site);
        view(t.m, f, permit);
        CHECK(f.has_result() && !f.has_high_result() && f.result() == at + 4);
        CHECK(t.m.regs.gpr == regs.gpr && t.m.regs.gpr_known == regs.gpr_known &&
              t.m.regs.flags == regs.flags && t.m.remaining == budget && t.m.policy.remaining() == transfers);
        CHECK(t.words(at) == before && t.word(top - 4) == pending);
    }
}

template<class Action> void blocked(Frame& f, Action attempt) {
    try { attempt(); }
    catch (const Blocked& e) { CHECK(e.site == f.site.va); return; }
    CHECK(false);
}

void selectors_and_termination() {
    Model t;
    constexpr u32 at = sp + delta;
    t.record(at, 5, 15);
    // A readable pointer to an existing NUL, in the same stack, must not
    // rescue an external selector. High-byte mutations catch narrow reads.
    t.put(at + 4, at + 4 + 5);
    Frame f(t.m, t.m.environment, site);
    for (u32 sel : {16u, 0x100fu, 0x8000000fu, UINT32_MAX}) {
        t.put(at + 24, sel);
        blocked(f, [&] { view(t.m, f, permit); });
        CHECK(!f.has_result());
    }
    for (u32 n : {6u, 16u, 0x100u, UINT32_MAX}) {
        t.put(at + 20, n);
        t.put(at + 24, 5u);
        blocked(f, [&] { view(t.m, f, permit); });
        CHECK(!f.has_result());
    }
    t.record(at, 5, 15);
    t.put(at + 4 + 5, u8{0x9e});  // byte zero still NUL
    blocked(f, [&] { view(t.m, f, permit); });
    CHECK(!f.has_result() && t.word(sp - 4) == pending);
    t.put(at + 4 + 5, u8{0});
    view(t.m, f, permit);
    CHECK(f.result() == at + 4);
}

void identity() {
    Model t, other;
    constexpr u32 at = sp + delta;
    t.record(at, 3, 11);
    t.record(at + 32, 3, 11); // readable twin with identical bytes
    Frame f(t.m, t.m.environment, site);
    t.reg(4, at + 32);
    blocked(f, [&] { view(t.m, f, permit); });
    t.reg(4, at);
    t.reg(esp, sp + 4);
    blocked(f, [&] { view(t.m, f, permit); });
    t.reg(esp, sp);
    t.m.regs.gpr_known &= ~(u32{1} << 7);  // only highest ECX byte withdrawn
    try { view(t.m, f, permit); CHECK(false); }
    catch (const Fault& e) { CHECK(e.pc == site.va && e.reason == Stop::undefined_gpr); }
    CHECK(!f.has_result());
    t.reg(4, at);
    Frame wrong_ram(other.m, t.m.environment, site), wrong_env(t.m, other.m.environment, site);
    blocked(wrong_ram, [&] { view(t.m, wrong_ram, permit); });
    blocked(wrong_env, [&] { view(t.m, wrong_env, permit); });
    f.set_result_pair(0x9072, 0x6148);
    blocked(f, [&] { view(t.m, f, permit); });
    CHECK(f.result() == 0x9072 && f.high_result() == 0x6148);
}

void deny_tables() {
    Model t;
    t.record(sp + delta, 1, 15);
    Frame f(t.m, t.m.environment, site);
    // Even the matching row in an ambiguous or malformed table must not authorize the frame.
    for (Rule bad : {Rule{site.va, delta}, {site.va + 2, delta}, {site.va - 8, delta},
                     {site.va + 8, 3}, {site.va + 8, 0xfffffff0u}, {UINT32_MAX - 3, delta}}) {
        const Rule rows[]{{site.va, delta}, bad};
        blocked(f, [&] { view(t.m, f, rows); });
    }
    blocked(f, [&] { view(t.m, f, {}); });
    const Rule adjacent[]{{site.va + 6, delta}};
    blocked(f, [&] { view(t.m, f, adjacent); });
    CHECK(!f.has_result() && t.word(sp - 4) == pending);
}
} // namespace

int main() {
    positive();
    selectors_and_termination();
    identity();
    deny_tables();
}
