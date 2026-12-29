// Synthetic RAM, an ordinary policy frame, and a detached service body only.
// No loader, generated client, constructor table, host CRT or clock input.
#include "command_crt.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <string_view>

namespace {
using namespace whole;
using Rights = GuestMemory::Rights;
using Profile = command_guard::Profile;
#define CK(e) do { if (!(e)) { std::fprintf(stderr, "CommandCrt line %d: %s\n", __LINE__, #e); std::abort(); } } while (false)
constexpr Site site{0x694cce, 6, Site::whole_instruction};
constexpr u32 page = 0x300000, globals = 0xa6b000;
constexpr u32 argc = globals+0xd4, envp = globals+0xd8, argv = globals+0xdc;
constexpr u32 info = globals+0xe8, wild = globals+0x424, mode = globals+0x428;
constexpr u32 count_mark = 0x85ac1342, env_mark = 0x501c94e2, argv_mark = 0xca1068b3;
constexpr std::array edges{CallEdge{0x601230, 0x603200, 0x601235}};
constexpr char module[] = R"(C:\Storm Hawks Sky Race\dev\game\sho.exe)";

template<std::size_t N>
constexpr auto fixture(const char (&cwd)[N]) {
    std::array<u8, 16 + sizeof(module)*3 + 2 + N> a{};
    a[0] = 0x10; a[2] = 0x30; a[4] = 0x3b; a[6] = 0x30;
    std::size_t n = 16; a[n++] = '"';
    for (auto ch : std::string_view(module)) a[n++] = u8(ch);
    a[n++] = '"'; a[n++] = 0;
    for (auto ch : module) a[n++] = u8(ch);
    for (auto ch : module) a[n++] = u8(ch);
    for (auto ch : cwd) a[n++] = u8(ch);
    return a;
}
constexpr auto cave = fixture(R"(C:\runs\offline\cave_track)");
constexpr auto saharr = fixture(R"(C:\runs\offline\saharr_test_2)");
static_assert(cave.size() == 168 && saharr.size() == 171);

struct Config {
    Profile profile = Profile::saharr_test_2;
    Rights command_rights = Rights::read_write, image_rights = Rights::read_write;
    u32 image_first = 0, stack_limit = 4096, stack_base = 0x18000;
    u32 extent = 20, prefix_trim = 0;
    bool caller = true;
};

void word(std::span<u8> buf, u32 off, u32 value) {
    for (u32 i = 0; i < 4; ++i) buf[off+i] = u8(value >> (i*8));
}
struct World {
    Client m;
    u32 sp;
    explicit World(Config c = {}) : m(edges, 0x600000, 0x700000, c.stack_base, c.stack_base+4096, 100),
                                    sp(c.stack_base+0x200) {
        auto prefix = c.profile == Profile::saharr_test_2 ? std::span<const u8>(saharr) : std::span<const u8>(cave);
        CK(m.ram.map_page(site, page, c.command_rights, prefix, 0, u32(prefix.size()) - c.prefix_trim) == Status::ok);
        std::array<u8, 4096> img{}; img.fill(0xad);
        word(img, 0xd4, count_mark); word(img, 0xd8, env_mark); word(img, 0xdc, argv_mark);
        word(img, 0xe8, 0); word(img, 0x424, 0); word(img, 0x428, 0);
        CK(m.ram.map_page(site, globals, c.image_rights, img, c.image_first) == Status::ok);
        std::array<u8, 4096> stack{}; stack.fill(0x9c);
        word(stack, 0x200, argc); word(stack, 0x204, argv); word(stack, 0x208, envp);
        word(stack, 0x20c, 0); word(stack, 0x210, info);
        CK(m.ram.map_page(site, c.stack_base, Rights::read_write, stack, 0, c.stack_limit) == Status::ok);
        m.stack = {c.stack_base, c.stack_base+4096};
        const auto& e = edges[0];
        if (c.caller) CK(m.policy.call(CallKind::direct, e.site, e.target, e.resume, sp+c.extent+4).status == CallStatus::ok);
        for (unsigned i = 0; i < 4; ++i) m.regs.gpr[esp+i] = u8(sp >> (8*i));
        m.environment.command_line_address = page+16;
        m.environment.path_profile = c.profile;
    }
    template<class T> void store(u32 va, T value) { CK(m.ram.store(site, va, value) == Status::ok); }
    template<class T> T load(u32 va) { T value{}; CK(m.ram.load(site, va, value) == Status::ok); return value; }

    // Status + byte, including deliberately inaccessible bytes in negative cases.
    template<std::size_t N> auto observe(u32 va) {
        std::array<u32,N> out{};
        for (u32 i = 0; i < N; ++i) {
            u8 value{}; auto s = m.ram.load(site, va+i, value);
            out[i] = (static_cast<u32>(s) << 8) | value;
        }
        return out;
    }
};

void reject(World& w, Status memory = Status::ok, Site s = site, const Client* foreign = nullptr) {
    const auto before_page = w.observe<172>(page);
    const auto before_globals = w.observe<32>(argc-4);
    const auto before_mode = w.observe<8>(wild);
    const auto before_stack = w.observe<36>(w.sp-8);
    const auto before_regs = w.m.regs.gpr;
    const auto depth = w.m.policy.depth(); const auto budget = w.m.remaining;
    Frame f(w.m, w.m.environment, s);
    try { command_crt::getmainargs(f, foreign ? *foreign : w.m); CK(false); }
    catch (const Blocked& e) { CK(memory == Status::ok && e.site == s.va); }
    catch (const Fault& e) { CK(memory != Status::ok && e.reason == Stop::memory && e.pc == s.va && e.memory == memory); }
    CK(!f.has_result() && w.m.regs.gpr == before_regs && w.m.policy.depth() == depth && w.m.remaining == budget);
    CK(w.observe<172>(page) == before_page && w.observe<32>(argc-4) == before_globals);
    CK(w.observe<8>(wild) == before_mode && w.observe<36>(w.sp-8) == before_stack);
}

void success(Profile profile) {
    World w({.profile = profile});
    const auto stack = w.observe<36>(w.sp-8); const auto regs = w.m.regs.gpr;
    const auto before_page = w.observe<171>(page);
    Frame f(w.m, w.m.environment, site);
    command_crt::getmainargs(f, w.m);
    CK(f.has_result() && f.result() == 0 && w.load<u32>(argc) == 1);
    const u32 av = w.load<u32>(argv), ep = w.load<u32>(envp), name = w.load<u32>(av);
    CK(av == page+4 && ep == page+12 && name == page+0x3b && w.load<u32>(av+4) == 0 && w.load<u32>(ep) == 0);
    for (u32 i = 0; i < sizeof(module); ++i) CK(w.load<u8>(name+i) == u8(module[i]));
    CK(w.load<u32>(argc-4) == 0xadadadad && w.load<u32>(argv+4) == 0xadadadad);
    CK(w.load<u32>(0xa6b0e4) == 0xadadadad); // result cache belongs to the caller's later MOV
    CK(w.m.regs.gpr == regs && w.observe<36>(w.sp-8) == stack && w.m.policy.depth() == 1 && w.m.remaining == 100);
    CK(w.observe<171>(page) == before_page);

    // Returned storage remains guest-writable, but does not alias command or
    // module; a later call must not overwrite modified data with cached success.
    w.store(name, u8('X')); CK(w.load<u8>(page+17) == 'C' && w.load<u8>(page+0x64) == 'C');
    reject(w); CK(w.load<u8>(name) == 'X');
}

void hostile() {
    World w, other;
    reject(w, Status::ok, site, &other.m);
    const auto reservation = w.m.stack;
    w.m.stack.end = page+4096; reject(w); // saved outer frames cannot occupy the command map
    w.m.stack = {w.sp-3, reservation.end}; reject(w); // partial pending return word
    w.m.stack = {reservation.begin, w.sp+23}; reject(w); // partial enclosing return word
    w.m.stack = reservation;
    for (Site s : {Site{0x694cd4, 6, Site::whole_instruction}, Site{site.va, 5, Site::whole_instruction}, Site{site.va, 6, 0}})
        reject(w, Status::ok, s);
    for (u32 index : {0u, 1u, 2u, 4u}) {
        const auto at = w.sp+4*index; const auto old = w.load<u32>(at);
        for (u32 forged : {0u, ~0u, argc, argv, envp, info, wild, mode, page+4, page+0x3b,
                           w.sp-4, w.sp, w.sp+20, old-1, old+1}) {
            if (forged == old) continue;
            w.store(at, forged); reject(w);
        }
        w.store(at, old);
    }
    for (u32 wrong : {1u, 0x80000000u, ~0u}) {
        w.store(w.sp+12, wrong); reject(w); w.store(wild, wrong); reject(w);
        w.store(w.sp+12, 0u); reject(w); w.store(wild, 0u);
        w.store(info, wrong); reject(w); w.store(mode, wrong); reject(w);
        w.store(info, 0u); reject(w); w.store(mode, 0u);
    }
    w.m.environment.path_profile.reset(); reject(w);
    w.m.environment.path_profile = static_cast<Profile>(255); reject(w);
    w.m.environment.path_profile = Profile::cave_track; reject(w);
    w.m.environment.path_profile = Profile::saharr_test_2;
    ++w.m.environment.command_line_address; reject(w); --w.m.environment.command_line_address;
    for (u32 i = 0; i < saharr.size(); ++i) {
        w.store(page+i, u8(saharr[i]^1)); reject(w); w.store(page+i, saharr[i]);
    }
    for (auto cfg : {Config{.command_rights=Rights::read}, Config{.image_rights=Rights::read},
                     Config{.image_first=0xd5}, Config{.image_first=0xe9}, Config{.stack_limit=0x213},
                     Config{.prefix_trim=1}}) { World v(cfg); reject(v, GuestMemory::denied); }
    for (auto cfg : {Config{.stack_base=0x400000}, Config{.extent=16}, Config{.extent=24}, Config{.caller=false}}) {
        World v(cfg); reject(v);
    }
}

template<std::size_t N> auto chars(const char (&s)[N]) {
    std::array<u8,N> b{}; for (std::size_t i=0; i<N; ++i) b[i]=u8(s[i]); return b;
}
void parser() {
    std::array<std::size_t, 2> starts;
    std::array<u8,41> strings;
    const auto parse = [&](std::span<const u8> line) {
        return command_crt::detail::parse(line, std::span(starts).first<1>(), strings);
    };
    // Not the profile's literal or length: rules must yield the bytes actually
    // present, not copy a module field, return the fixture argc on a bad parse,
    // or stop at the first space inside the executable name.
    constexpr char wanted[] = R"(Q:\x y\Z.bin)";
    const auto a = parse(chars("\"Q:\\x y\\Z.bin\""));
    CK(a && a->count == 1 && a->bytes == sizeof(wanted) && starts[0] == 0);
    for (u32 i=0; i<sizeof(wanted); ++i) CK(strings[i] == u8(wanted[i]));
    // A larger synthetic scratch vector demonstrates actual token counting and
    // offset derivation. No such capacity or command is granted by the service.
    const auto two = command_crt::detail::parse(chars("\"first name\" \t\"z\""), starts, strings);
    CK(two && two->count == 2 && starts[0] == 0 && starts[1] == 11 && two->bytes == 13);
    CK(strings[5] == ' ' && strings[10] == 0 && strings[11] == 'z' && strings[12] == 0);
    CK(!parse(chars("")) && !parse(chars("\"\"")) && !parse(chars("name.exe")) && !parse(chars("\"open")));
    CK(!parse(chars("\"a\" b")) && !parse(chars("\"a\" \"b\"")) && !parse(chars("\"a\" ")) && !parse(chars("\"a\"\0b")));
    CK(!parse(chars("\"a?b\"")) && !parse(chars("\"*.exe\"")) && !parse(chars("\"a\tb\"")) && !parse(chars("\"\x80\"")));
    auto bound = chars("\"0123456789012345678901234567890123456789\"");
    CK(parse(bound) && !parse(std::span(bound).first(bound.size()-1)));
    CK(!parse(chars("\"01234567890123456789012345678901234567890\"")));
}
} // namespace

int main() {
    parser(); success(Profile::cave_track); success(Profile::saharr_test_2); hostile();
}
