// Trusted synthetic metadata only. No dispatch, retired Step, generated
// operation, guest RET, external sampler, client bytes or native handles.
#include "cursor_fixture.hpp"
#include "window_services.hpp"
#include "window_store.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <utility>
#include <variant>

namespace {
using namespace whole;
using Rights = GuestMemory::Rights;
using Pending = class_window::Registry::Pending;
constexpr Site audit{0x1530, 0, Site::whole_instruction};
constexpr Site registration{0x401531, 6, Site::whole_instruction};
constexpr u32 field_site = 0x401527, module = cursor_fixture::directory.module;
constexpr u32 low = 0x21000, high = 0x22000, crt = high-4, outer = high-0x90;
constexpr u32 b = outer-4, baseline = high-0x64c, p = baseline-4, record = b-0x38;
constexpr u32 name = 0x8a694c, tail = command_guard::expected.winmain_tail;
constexpr std::array<u8, 4> spelling{'A', 'p', 'p', 0};
constexpr std::array<CallEdge, 3> edges{{
    {0x402000, 0x403000, 0x402005, FrameAction::open, 0x58, 0x403020, 0x402080},
    {0x402060, 0x403100, 0x402065}, // unrelated synthetic nested shadow edge
    {0x694e24, 0x4014b0, 0x694e29}
}};
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "ReceiptLife:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

constexpr auto prefix = [] {
    constexpr char body[] = "\"C:\\Storm Hawks Sky Race\\dev\\game\\sho.exe\"\0"
                            "C:\\Storm Hawks Sky Race\\dev\\game\\sho.exe\0"
                            "C:\\Storm Hawks Sky Race\\dev\\game\\sho.exe\0C:\\runs\\offline\\saharr_test_2";
    std::array<u8, 16 + sizeof(body)> bytes{0x10, 0, 0x30, 0, 0x3b, 0, 0x30};
    for (unsigned i = 0; i < sizeof(body); ++i) bytes[16+i] = u8(body[i]);
    return bytes;
}();
static_assert(command_guard::accepts(command_guard::Profile::saharr_test_2, command_guard::expected, prefix));

struct Envelope : Client {
    void word(u32 address, u32 value) { CHECK(ram.store(audit, address, value) == Status::ok); }
    void reg(unsigned off, u32 value) {
        for (unsigned i = 0; i < 4; ++i) regs.gpr[off+i] = u8(value >> (8*i));
        regs.gpr_known |= u32{15} << off;
    }
    void shadow(unsigned index, u32 pointer) {
        const auto& e = edges[index];
        CHECK(policy.call(CallKind::direct, e.site, e.target, e.resume, pointer).status == CallStatus::ok);
    }
    Envelope() : Client(edges, 0x400000, 0x700000, low, high, 50) {
        stack = {low, high};
        shadow(0, high-8);
        CHECK(policy.ret(edges[0].resume, high-0x80, 0, edges[0].return_site).status == CallStatus::ok);
        shadow(2, outer+4);
        callers[0] = 0x694ce9;
        for (auto page : {low, exception_list_address, 0xa74000u, 0xa6b000u})
            CHECK(ram.map_page(audit, page, Rights::read_write) == Status::ok);
        CHECK(ram.map_page(audit, command_page, Rights::read_write, prefix, 0, prefix.size()) == Status::ok);
        environment.command_line_address = command_guard::expected.command_line_address;
        environment.path_profile = command_guard::Profile::saharr_test_2;
        std::array<u8, 0x950> label{};
        for (unsigned i = 0; i < spelling.size(); ++i) label[0x94c+i] = spelling[i];
        CHECK(ram.map_page(audit, name-0x94c, Rights::read, label, 0x94c, 0x950) == Status::ok);
        cursor_fixture::map(ram, audit);
        auto& w = window.emplace(ram, cursor_fixture::directory);
        const auto issued = w.cursors.load(audit, module, cursor_fixture::group);
        w.cursor.emplace(std::get<cursor_resource::Table::Handle>(issued));
        // Independent input record, not a command invocation or arrival proof.
        w.command = WindowState::CommandReturn{p-4, 1, policy.remaining()};
        word(outer, 0x694e29); word(b, crt); word(b-4, UINT32_MAX); word(b-8, 0x82ae4b);
        word(b-12, crt-16); word(b-16, baseline); word(exception_list_address, b-12);
        word(crt-16, UINT32_MAX); word(crt-12, 0x6955d5); word(crt-24, high-0x7c);
        word(crt-4, 1); word(crt-0x68, 0x44); word(crt-0x20, tail); word(0xa74b10, 2);
        word(b+8, module); word(b+16, tail); word(b+20, 10);
        word(baseline+4, 0xa74b14); word(baseline+8, tail);
        word(p-8, 0x401501); word(p-4, module); word(p, record);
        const std::array<u32, 10> fields{3, 0x4012b0, 0, 0, module, 0, w.cursor->word(), 0, 0, name};
        for (unsigned i = 0; i < fields.size(); ++i) word(record + 4*i, fields[i]);
        regs.gpr_known = 0; // EDX deliberately undefined throughout
        reg(0, w.cursor->word()); reg(4, record); reg(12, module); reg(esp, p);
        reg(20, b); reg(24, tail); reg(28, 0xa74b14);
    }
    void check_store() {
        window_store::validate(*this, Step(*this, field_site, 3), field_site);
    }
    Pending reserve() {
        Frame frame(*this, environment, registration);
        return window_services::prepare(*this, frame, Step(*this, registration.va, registration.length));
    }
    void uncommitted() {
        CHECK(!window->registered && !window->classes.contains_exact(module, spelling));
        u32 value{};
        CHECK(ram.load(audit, p-4, value) == Status::ok && value == module);
    }
};

template<class F>
void blocked(u32 pc, F check) {
    try { check(); std::abort(); }
    catch (const Blocked& why) { CHECK(why.site == pc); }
}

template<class F>
void unknown(u32 pc, F check) {
    try { check(); std::abort(); }
    catch (const Fault& why) { CHECK(why.pc == pc && why.reason == Stop::undefined_gpr); }
}

void receipt_barriers() {
    Envelope m;
    const auto budget = m.remaining;
    const auto known = m.regs.gpr_known;
    m.check_store();
    CHECK(!m.window->field_stored);
    blocked(registration.va, [&] { m.reserve(); }); // matching number is insufficient
    for (unsigned byte : {3u, 7u}) {
        m.regs.gpr_known = known & ~(u32{1} << byte);
        unknown(field_site, [&] { m.check_store(); });
        m.window->field_stored = true;
        unknown(registration.va, [&] { m.reserve(); });
        m.window->field_stored = false;
    }
    m.regs.gpr_known = known;
    m.window->field_stored = true;
    blocked(field_site, [&] { m.check_store(); });
    {
        auto ticket = m.reserve();
        CHECK(ticket.word());
        blocked(registration.va, [&] { m.reserve(); }); // overlapping reservation
        m.uncommitted();
    }
    // One undefined byte in hCursor must not turn into a numeric match.
    CHECK(m.ram.store_partial(audit, record+27, {}, 1) == Status::ok);
    try { m.reserve(); std::abort(); }
    catch (const Fault& why) {
        CHECK(why.pc == registration.va && why.reason == Stop::memory && why.memory == GuestMemory::uninitialized);
    }
    m.uncommitted();
    m.word(record+24, m.window->cursor->word());
    CHECK(m.reserve().word()); // abandoned reservations release the slot
    // Same visible stack, caller and registers; different shadow generation.
    m.shadow(1, p);
    CHECK(m.policy.ret(edges[1].resume, p-4).status == CallStatus::ok);
    blocked(registration.va, [&] { m.reserve(); });
    m.window->field_stored = false;
    blocked(field_site, [&] { m.check_store(); });
    CHECK(m.remaining == budget && m.regs.gpr_known == known && m.policy.depth() == 1);
    m.uncommitted();
}

void snapshot_replacement() {
    Envelope m;
    auto& w = *m.window;
    w.field_stored = true;
    auto ticket = m.reserve();
    m.ram = GuestMemory(m.ram); // same address and bytes, new lifetime
    CHECK(!w.cursors.bound_to(m.ram));
    const auto refused = w.classes.commit(std::move(ticket));
    CHECK(std::get<class_window::Refusal>(refused) == class_window::Refusal::foreign_universe);
    m.uncommitted();
    blocked(registration.va, [&] { m.reserve(); });
    w.field_stored = false;
    blocked(field_site, [&] { m.check_store(); });

    Envelope registered;
    auto& ledger = registered.window->classes;
    registered.window->field_stored = true;
    const auto committed = ledger.commit(registered.reserve());
    const auto atom = std::get<class_window::Atom>(committed);
    CHECK(ledger.inspect(atom) && ledger.contains_exact(module, spelling));
    registered.ram = GuestMemory(registered.ram);
    CHECK(!ledger.inspect(atom) && !ledger.contains_exact(module, spelling));
}
} // namespace

int main() {
    receipt_barriers();
    snapshot_replacement();
}
