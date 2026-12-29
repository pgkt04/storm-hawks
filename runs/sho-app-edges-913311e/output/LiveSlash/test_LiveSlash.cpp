// Synthetic platform metadata and guest RAM only. No recovered body, callback or dispatcher.
#include "text_calls.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>

namespace whole {
LocalInput sample_input() { std::abort(); }
}

namespace {
using namespace whole;
namespace tc = whole::text_calls;
using Rights = GuestMemory::Rights;
constexpr Site setup{0x1400, 1, Site::whole_instruction};
constexpr u32 lo = 0x10000, hi = 0x11000, b = hi - 0x94, s = b - 0x5b8;
constexpr u32 outer = s - 12, r = outer - 28, bind_sp = r - 0x64, p = bind_sp - 8;
constexpr u32 lit = 0x8ab010, result = 0xa67c08, prior = 0x9dc73045, window_word = 0x720008;
constexpr u32 bind_pc = 0x623e3e, use_pc = 0x623e4f;
constexpr CallEdge edges[]{
    {0x694e24, 0x4014b0, 0x694e29}, {0x401611, 0x42f170, 0x401616},
    {0x42f1a3, 0x623e00, 0x42f1a8}, {0x42f1bf, 0x623e00, 0x42f1c4},
    {0x88f112, 0x623e00, 0x88f117},
    {0x401010, 0x401020, 0x401015, FrameAction::open, 0x58, 0x401030, 0x401050},
    {0x694e23, 0x4014b0, 0x694e29}, {0x401610, 0x42f170, 0x401616}
};
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "LiveSlash:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

constexpr auto prefix = [] {
    constexpr char text[] = "\"C:\\Storm Hawks Sky Race\\dev\\game\\sho.exe\"\0"
                            "C:\\Storm Hawks Sky Race\\dev\\game\\sho.exe\0"
                            "C:\\Storm Hawks Sky Race\\dev\\game\\sho.exe\0C:\\runs\\offline\\saharr_test_2";
    std::array<u8, 16 + sizeof(text)> data{0x10, 0, 0x30, 0, 0x3b, 0, 0x30};
    for (unsigned i = 0; i < sizeof(text); ++i) data[16+i] = u8(text[i]);
    return data;
}();
constexpr auto profile = command_guard::Profile::saharr_test_2;
static_assert(command_guard::accepts(profile, command_guard::expected, prefix));

enum class Source { exact, writable, short_read, early_nul, slash, bad_nul };
struct Fixture : Client {
    void word(u32 addr, u32 value) { CHECK(ram.store(setup, addr, value) == Status::ok); }
    u32 word(u32 addr) { u32 value{}; CHECK(ram.load(setup, addr, value) == Status::ok); return value; }
    void reg(unsigned offset, u32 value) {
        for (unsigned i = 0; i != 4; ++i) regs.gpr[offset+i] = u8(value >> (8*i));
    }
    void shadow(unsigned index, u32 owner, u32 slot) {
        const auto& e = edges[index];
        CHECK(policy.call(CallKind::direct, e.site, e.target, e.resume, slot + 4).status == CallStatus::ok);
        callers[policy.depth() - 1] = owner;
    }
    explicit Fixture(Source source = Source::exact, u32 room = 24, unsigned edge = 2, unsigned bad_level = 0)
        : Client(edges, 0x400000, 0x900000, lo, hi, 60) {
        stack = {lo, hi};
        for (auto addr : {lo, exception_list_address})
            CHECK(ram.map_page(setup, addr, Rights::read_write) == Status::ok);
        CHECK(ram.map_page(setup, command_page, Rights::read_write, prefix, 0, prefix.size()) == Status::ok);
        environment.command_line_address = command_guard::expected.command_line_address;
        environment.path_profile = profile;
        std::array<u8, 0x17> bytes{};
        constexpr char text[] = "Device";
        for (unsigned i = 0; i != sizeof(text); ++i) bytes[0x10+i] = u8(text[i]);
        if (source == Source::early_nul) bytes[0x13] = 0;
        if (source == Source::slash) bytes[0x15] = '/';
        if (source == Source::bad_nul) bytes[0x16] = 'e';
        CHECK(ram.map_page(setup, lit - 0x10, source == Source::writable ? Rights::read_write : Rights::read,
                           bytes, 0x10, bytes.size() - (source == Source::short_read)) == Status::ok);
        // A synthetic open establishes the displaced CRT ceiling. In the
        // negative control the same guest words exist without this reservation.
        if (bad_level != 3) {
            shadow(5, 0x694ce9, hi - 12);
            CHECK(policy.ret(edges[5].resume, hi - 0x80, 0, edges[5].return_site).status == CallStatus::ok);
        }
        shadow(bad_level == 1 ? 6 : 0, 0x694ce9, b + 4);
        shadow(bad_level == 2 ? 7 : 1, 0x4014b0, r + 4 + room);
        shadow(edge, 0x42f170, r);
        word(b + 4, 0x694e29); word(b + 8, 0x400000); word(b - 16, s);
        word(outer, 0x401616); word(outer + 4, 0x400000); word(outer + 8, window_word);
        word(r + 0x18, 0x400000); word(r + 0x14, window_word);
        word(r, 0x42f1a8); word(r + 4, result); word(r + 8, 0); word(r + 12, lit); word(r + 16, 0);
        word(exception_list_address, r - 12); word(r - 12, b - 12);
        word(r - 0x58, b); word(r - 0x5c, b - 0x5a8); word(p - 4, prior);
        reg(esp, bind_sp); reg(20, lit); reg(24, b - 0x5a8); reg(28, result); reg(0, 0);
    }
    void bind() { tc::bind(*this, tc::slash.owner, bind_pc, tc::slash); }
    void prepare() {
        bind(); reg(esp, p); word(p, lit); word(p + 4, '/'); word(p + 0x2c, result); word(p + 0x20, 0);
    }
    void invoke(u32 pc = use_pc) { tc::invoke(*this, tc::slash.owner, pc, {tc::slash, pc}); }
    void refused(u32 pc = bind_pc) {
        const auto bytes = regs.gpr;
        const auto known = regs.gpr_known, seal = opaque_owner();
        const auto n = remaining, budget = policy.remaining();
        try {
            if (pc == bind_pc) bind(); else invoke(pc);
            std::abort();
        } catch (const Blocked& why) { CHECK(why.site == pc); }
        catch (const Fault& why) {
            CHECK(why.pc == pc && (why.reason == Stop::undefined_gpr || why.reason == Stop::memory));
        }
        CHECK(regs.gpr == bytes && regs.gpr_known == known && seal == opaque_owner());
        CHECK(remaining == n && budget == policy.remaining() && word(p - 4) == prior);
    }
};

void checked_device() {
    Fixture f;
    f.prepare();
    const auto n = f.remaining, budget = f.policy.remaining();
    f.invoke();
    Step out(f, setup.va, 1);
    CHECK(out.reg(0, 4) == 0 && out.reg(esp, 4) == p && out.reg(20, 4) == lit);
    CHECK(out.reg(24, 4) == b - 0x5a8 && out.reg(28, 4) == result && out.holds_import(tc::slash));
    CHECK((f.regs.gpr_known & 0xfff) == 0xf && f.word(p - 4) == use_pc + 2);
    CHECK(f.word(r) == 0x42f1a8 && f.word(r + 4) == result && f.word(p) == lit && f.word(p + 4) == '/');
    CHECK(f.remaining == n - 1 && f.policy.remaining() == budget && f.policy.depth() == 3);
}

void bind_failures() {
    for (auto source : {Source::writable, Source::short_read, Source::early_nul, Source::slash, Source::bad_nul})
        Fixture(source).refused();
    for (u32 room : {16u, 20u, 28u}) Fixture(Source::exact, room).refused();
    for (unsigned edge : {3u, 4u}) Fixture(Source::exact, 24, edge).refused();
    for (unsigned level : {1u, 2u, 3u}) Fixture(Source::exact, 24, 2, level).refused();
    for (u32 addr : {r, r + 8, r + 12, r + 16, r + 0x14, r + 0x18, outer, outer + 4, outer + 8,
                     r - 12, r - 0x58, r - 0x5c, b + 4, b - 16, exception_list_address}) {
        Fixture f; f.word(addr, f.word(addr) ^ 4); f.refused();
    }
    for (unsigned i = 0; i < 3; ++i) { Fixture f; f.callers[i] ^= 1; f.refused(); }
    { Fixture f; f.environment.path_profile.reset(); f.refused(); }
    { Fixture f; f.environment.path_profile = command_guard::Profile::cave_track; f.refused(); }
    { Fixture f; f.word(r + 4, 0x42f1a2); f.reg(28, 0x42f1a2); f.refused(); }
    { Fixture f; f.word(r + 8, 0xa0d160); f.reg(0, 0xa0d160); f.refused(); }
    { Fixture f; f.regs.gpr_known &= ~(u32{1} << 24); f.refused(); }
}

void use_failures() {
    for (u32 addr : {p, p + 4, p + 0x20, p + 0x2c, r + 12, outer, command_page}) {
        Fixture f; f.prepare(); f.word(addr, f.word(addr) ^ 4); f.refused(use_pc);
    }
    { Fixture f; f.prepare(); f.word(r + 4, 1); f.word(p + 0x2c, 1); f.reg(28, 1); f.refused(use_pc); }
    { Fixture f; f.prepare(); f.refused(0x623f00); }
}
} // namespace

int main() { checked_device(); bind_failures(); use_failures(); }
