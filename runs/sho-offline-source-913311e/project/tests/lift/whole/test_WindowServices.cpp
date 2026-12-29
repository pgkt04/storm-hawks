// Synthetic platform records only: no generated code, client assets or callbacks.
#include "cursor_fixture.hpp"
#include "window_store.hpp"
#include "window_services.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>

namespace whole {
LocalInput sample_input() { std::abort(); }
}

namespace {
using namespace whole;
using Rights = GuestMemory::Rights;
constexpr Site setup{0x1400, 1, Site::whole_instruction};
constexpr u32 lo = 0x10000, hi = 0x11000, r = hi - 0x90, b = r - 4, s = b - 0x5b8;
constexpr u32 crt = hi - 4, tail = command_guard::expected.winmain_tail, record = b - 0x38;
constexpr u32 cursor = 0x4014fb, registration = 0x401531, name = 0x8a694c;
constexpr std::array<CallEdge, 3> edges{{
    {0x401010, 0x401020, 0x401015, FrameAction::open, 0x58, 0x401030, 0x401050},
    {0x4014e2, 0x401080, 0x4014e7}, {0x694e24, 0x4014b0, 0x694e29}
}};
#define CHECK(e) do { if (!(e)) { std::fprintf(stderr, "WindowServices:%d: %s\n", __LINE__, #e); std::abort(); } } while (false)

constexpr auto prefix = [] {
    constexpr char text[] = "\"C:\\Storm Hawks Sky Race\\dev\\game\\sho.exe\"\0"
                            "C:\\Storm Hawks Sky Race\\dev\\game\\sho.exe\0"
                            "C:\\Storm Hawks Sky Race\\dev\\game\\sho.exe\0C:\\runs\\offline\\cave_track";
    std::array<u8, 16 + sizeof(text)> result{0x10, 0, 0x30, 0, 0x3b, 0, 0x30};
    for (unsigned i = 0; i < sizeof(text); ++i) result[i+16] = u8(text[i]);
    return result;
}();
static_assert(command_guard::accepts(command_guard::Profile::cave_track, command_guard::expected, prefix));

struct Fixture : Client {
    void word(u32 addr, u32 value) { CHECK(ram.store(setup, addr, value) == Status::ok); }
    u32 word(u32 addr) { u32 value{}; CHECK(ram.load(setup, addr, value) == Status::ok); return value; }
    void reg(unsigned offset, u32 value) {
        for (unsigned i = 0; i < 4; ++i) regs.gpr[offset+i] = u8(value >> (i*8));
        regs.gpr_known |= u32{15} << offset;
    }
    explicit Fixture(u32 result = 1) : Client(edges, 0x400000, 0x700000, lo, hi, 100) {
        stack = {lo, hi};
        for (auto page : {lo, exception_list_address, 0xa74000u, 0xa6b000u})
            CHECK(ram.map_page(setup, page, Rights::read_write) == Status::ok);
        CHECK(ram.map_page(setup, command_page, Rights::read_write, prefix, 0, prefix.size()) == Status::ok);
        environment.command_line_address = command_guard::expected.command_line_address;
        environment.path_profile = command_guard::Profile::cave_track;
        std::array<u8, 0x950> label{};
        label[0x94c] = 'A'; label[0x94d] = label[0x94e] = 'p';
        CHECK(ram.map_page(setup, name - 0x94c, Rights::read, label, 0x94c, 0x950) == Status::ok);
        cursor_fixture::map(ram, setup);
        window.emplace(ram, cursor_fixture::directory);
        // Establish a synthetic enclosing frame, ordinary caller and a checked
        // command return. None of the addresses in this fixture are dispatched.
        CHECK(policy.call(CallKind::direct, edges[0].site, edges[0].target, edges[0].resume, hi-8).status == CallStatus::ok);
        CHECK(policy.ret(edges[0].resume, hi-0x80, 0, edges[0].return_site).status == CallStatus::ok);
        CHECK(policy.call(CallKind::direct, edges[2].site, edges[2].target, edges[2].resume, r+4).status == CallStatus::ok);
        callers[0] = 0x694ce9;
        CHECK(policy.call(CallKind::direct, edges[1].site, edges[1].target, edges[1].resume, s-4).status == CallStatus::ok);
        callers[1] = 0x4014b0;
        word(s-8, 0x4014e7); reg(esp, s-8); reg(0, result);
        CHECK(ret(*this, 0x401287, 1, 0).pc == 0x4014e7);
        word(r, 0x694e29); word(b, crt); word(b-4, UINT32_MAX); word(b-8, 0x82ae4b);
        word(b-12, crt-16); word(b-16, s); word(exception_list_address, b-12);
        word(crt-16, UINT32_MAX); word(crt-12, 0x6955d5); word(crt-24, hi-0x7c);
        word(crt-4, 1); word(crt-0x68, 0x44); word(crt-0x20, tail); word(0xa74b10, 2);
        word(s+4, 0xa74b14); word(s+8, tail); word(b+8, 0x400000); word(b+16, tail); word(b+20, 10);
        reg(20, b); reg(12, 0x400000); reg(24, tail); reg(28, 0xa74b14);
        reg(esp, s-8); word(s-8, 0x400000); word(s-4, 1002); word(s-12, 0x11223344);
        regs.known.define(518); regs.flags[518-flags_base] = 0;
    }
    void issue() {
        local_call(*this, cursor, Service::load_cursor);
        CHECK(window->cursor && word(s-12) == 0x401501 && Step(*this, cursor, 1).reg(esp, 4) == s);
        const auto handle = window->cursor->word();
        CHECK(Step(*this, cursor, 1).reg(0, 4) == handle && (regs.gpr_known & 0xfff) == 0xf);
        u32 untouched = 7;
        CHECK(ram.load(setup, handle, untouched) == GuestMemory::denied && untouched == 7);
        const std::array<u32, 10> fields{3, 0x4012b0, 0, 0, 0x400000, 0, handle, 0, 0, name};
        for (unsigned i = 0; i < fields.size(); ++i) word(record + 4*i, fields[i]);
        reg(esp, s-4); word(s-4, record); reg(4, record);
    }
    void refuse(u32 pc, Service service) {
        const auto budget = remaining, known = Word{regs.gpr_known};
        const auto gpr = regs.gpr;
        const auto slot = pc == cursor ? s-12 : s-8, before = word(slot);
        try { local_call(*this, pc, service); std::abort(); }
        catch (const Blocked& why) { CHECK(why.site == pc); }
        CHECK(!window->registered && budget == remaining && known == regs.gpr_known && gpr == regs.gpr);
        CHECK(word(slot) == before);
    }
};
} // namespace

int main() {
    { Fixture m(0); m.refuse(cursor, Service::load_cursor); }
    { Fixture m; m.window->command.reset(); m.refuse(cursor, Service::load_cursor); }
    { Fixture m; m.word(s-4, 1003); m.refuse(cursor, Service::load_cursor); }
    { Fixture m; m.word(0xa74b10, 1); m.refuse(cursor, Service::load_cursor); }
    { Fixture m; m.callers[0] ^= 1; m.refuse(cursor, Service::load_cursor); }
    {
        Fixture replay;
        const auto first = replay.window->command->stamp;
        CHECK(replay.policy.call(CallKind::direct, edges[1].site, edges[1].target,
                                 edges[1].resume, s-4).status == CallStatus::ok);
        replay.word(s-8, 0x4014e7);
        CHECK(ret(replay, 0x401287, 1, 0).pc == 0x4014e7);
        CHECK(replay.window->command->stamp == first && replay.policy.remaining() != first);
        replay.reg(esp, s-8); replay.word(s-8, 0x400000);
        replay.refuse(cursor, Service::load_cursor);
    }
    { Fixture m; m.issue(); m.ram = GuestMemory(m.ram); // identical words, different backing universe
      CHECK(!m.window->cursors.owns(*m.window->cursor, 0x400000, m.window->cursor->word())); }
    Fixture m;
    m.issue();
    m.refuse(registration, Service::register_class); // matching numeric field with no store receipt
    window_store::validate(m, Step(m, 0x401527, 3), 0x401527);
    m.window->field_stored = true; // synthetic post-store evidence; no generated code linked
    m.word(record + 24, m.window->cursor->word()+4);
    m.refuse(registration, Service::register_class);
    m.word(record + 24, m.window->cursor->word());
    const auto budget = m.remaining;
    local_call(m, registration, Service::register_class);
    CHECK(m.window->registered && m.remaining == budget-1 && m.word(s-8) == 0x401537);
    Step after(m, registration, 1);
    CHECK(after.reg(esp, 4) == s && (m.regs.gpr_known & 0xfff) == 3);
    CHECK(m.window->classes.inspect(*m.window->registered) && after.reg(0, 2) == m.window->registered->word());
    try { (void)after.reg(0, 4); std::abort(); } catch (const Fault& f) { CHECK(f.reason == Stop::undefined_gpr); }
}
