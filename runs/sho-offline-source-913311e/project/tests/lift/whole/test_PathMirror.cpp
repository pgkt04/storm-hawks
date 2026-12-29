// Synthetic service boundaries only. No generated code, image, guest imports or callbacks.
#include "command_crt.hpp"
#include "guest_heap.hpp"
#include "tls_layout.hpp"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <span>
#include <string_view>

namespace whole {
LocalInput sample_input() { std::abort(); } // neither path operation needs the host
}

namespace {
using namespace whole;
using Rights = GuestMemory::Rights;
using Profile = command_guard::Profile;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "PathMirror line %d: %s\n", __LINE__, #x); std::abort(); } } while (false)

constexpr Site setup{0x510010, 0, Site::whole_instruction};
constexpr u32 low = 0x10000, high = 0x12000, entry = 0x110f4; // path output straddles pages
constexpr u32 key = 0x8a6cb4, out_env = 0xa6b0d8;
constexpr CallEdge fixture{0x510020, 0x511000, 0x510025};
constexpr CallEdge opening{0x511010, 0x512000, 0x511015, FrameAction::open, 16, 0x512020, 0x511040};
constexpr CallEdge closing{0x511040, 0x513000, 0x511045, FrameAction::close, 16, 0x513020, 0x511010};
struct Query {
    Service service;
    u32 pc, owner;
    CallEdge edge;
    u32 object, parent_extent;
    constexpr bool path() const { return service == Service::canonicalize_path; }
    constexpr u32 sp() const { return entry - (path() ? 0x188 : 0xd8); }
    constexpr u32 needed() const { return (path() ? object : 4) + 0x1c; }
};
constexpr Query paths{Service::canonicalize_path, 0x403739, 0x403f70, {0x404085, 0x403570, 0x40408a}, 0x50, 0x98};
constexpr Query other{Service::canonicalize_path, 0x403739, 0x404e00, {0x404e56, 0x403570, 0x404e5b}, 0x3c, 0x68};
constexpr Query env{Service::resource_environment, 0x404204, 0x4046d0, {0x404880, 0x404190, 0x404885}, 0, 0x9c};
constexpr std::array edges{paths.edge, env.edge, other.edge, fixture, opening, closing};
constexpr std::string_view small = R"(C:\Storm Hawks Sky Race\dev\game\..\res)";
constexpr std::string_view packed = R"(C:\Storm Hawks Sky Race\dev\game\..\big_res_packed)";
constexpr std::string_view small_out = R"(C:\Storm Hawks Sky Race\dev\res)";
constexpr std::string_view packed_out = R"(C:\Storm Hawks Sky Race\dev\big_res_packed)";
static_assert(small.size() + 1 < 0x30);

template<std::size_t N>
constexpr auto prefix(const char (&cwd)[N]) {
    constexpr char common[] = "\"C:\\Storm Hawks Sky Race\\dev\\game\\sho.exe\"\0"
                              "C:\\Storm Hawks Sky Race\\dev\\game\\sho.exe\0"
                              "C:\\Storm Hawks Sky Race\\dev\\game\\sho.exe";
    std::array<u8, 16 + sizeof(common) + N> bytes{0x10, 0, 0x30, 0, 0x3b, 0, 0x30};
    std::size_t i = 16;
    for (char c : common) bytes[i++] = u8(c);
    for (char c : cwd) bytes[i++] = u8(c);
    return bytes;
}
constexpr auto cave = prefix(R"(C:\runs\offline\cave_track)");
constexpr auto saharr = prefix(R"(C:\runs\offline\saharr_test_2)");
static_assert(command_guard::accepts(Profile::cave_track, command_guard::expected, cave));
static_assert(command_guard::accepts(Profile::saharr_test_2, command_guard::expected, saharr));

void word(std::span<u8> dst, u32 i, u32 value) {
    for (unsigned k = 0; k < 4; ++k) dst[i + k] = u8(value >> (8 * k));
}

enum class Outer { ordinary, held, paired };
enum class Result { success, blocked, undefined_byte, exhausted };

struct World : Client {
    Query q;
    std::span<const u8> command;
    std::string_view input, output;
    u32 origin{}, src{};
    CallPolicy<shadow_depth>::ReturnHold receipt{};

    template<class T> void put(u32 va, T value) { CHECK(ram.store(setup, va, value) == Status::ok); }
    template<class T> T get(u32 va) {
        T value{};
        CHECK(ram.load(setup, va, value) == Status::ok);
        return value;
    }
    template<std::size_t N> auto snapshot(u32 va) {
        std::array<u8, N> bytes;
        for (u32 i = 0; i < N; ++i) bytes[i] = get<u8>(va + i);
        return bytes;
    }
    void push(const CallEdge& e, u32 slot, u32 owner = 0x510000) {
        const auto r = policy.call(CallKind::direct, e.site, e.target, e.resume, slot + 4);
        CHECK(r.status == CallStatus::ok && r.esp == slot);
        callers[policy.depth() - 1] = owner;
        put(slot, u32(e.resume));
    }
    explicit World(Query query, Profile profile = Profile::saharr_test_2)
        : Client(edges, 0x400000, 0x900000, low, high, 64), q(query),
          command(profile == Profile::cave_track ? std::span<const u8>(cave) : std::span<const u8>(saharr)) {
        initialize_thread(*this, low, high, setup.va);
        std::array<u8, GuestMemory::page_size> data{};
        constexpr char name[] = "BW_RES_PATH";
        std::copy_n(name, sizeof(name), data.begin() + (key - 0x8a6000));
        CHECK(ram.map_page(setup, 0x8a6000, Rights::read, data) == Status::ok);
        CHECK(ram.map_page(setup, 0x8a4000, Rights::read, {}, 0xa48) == Status::ok);
        CHECK(ram.map_page(setup, 0xa6b000, Rights::read_write) == Status::ok);
        CHECK(ram.map_page(setup, 0xa75000, Rights::read, tls32::initial_block) == Status::ok);
        initialize_loader_data(*this, setup.va, profile, command);
        CHECK(environment.path_profile == profile && get<u32>(out_env) == 0);
        environment.input = {11, 22, 33, 44, 55, 66};
        environment.token_cursor = 0x11223344;
    }

    // Exercise the separate CRT body against this loader mapping. This is not
    // an initializer walk, and creates no permission to enter the body in-game.
    void publish() {
        constexpr u32 h = 0x11800, p = h - 20;
        push(fixture, h);
        word(regs.gpr, esp, p);
        put(p, 0xa6b0d4u); put(p + 4, 0xa6b0dcu); put(p + 8, out_env);
        put(p + 12, 0u); put(p + 16, 0xa6b0e8u);
        Frame f(*this, environment, {0x694cce, 6, Site::whole_instruction});
        command_crt::getmainargs(f, *this);
        CHECK(f.has_result() && f.result() == 0 && get<u32>(out_env) == command_guard::expected.envp);
        CHECK(policy.ret(fixture.resume, h).status == CallStatus::ok);
    }

    // W10's two C++ allocation families, not hand-mapped initialized RAM.
    // The C string ends at the allocation boundary. Nothing implies that
    // either allocator site itself is a producer of an MSVCP c_str result.
    void allocate_source(bool array, bool terminate) {
        constexpr u32 h = 0x11800, p = h - 0x170;
        input = array ? packed : small;
        output = array ? packed_out : small_out;
        const u32 bytes = u32(input.size()) + 1;
        const u32 size = array ? bytes : 0x30;
        const auto text = std::span(reinterpret_cast<const u8*>(input.data()), bytes);
        push(fixture, h);
        word(regs.gpr, esp, p);
        put(p, size);
        if (array) CHECK(ram.store_bytes(setup, p + 0x68, text) == Status::ok);
        static constexpr StorageRule rules[]{{0x811b82, 0x30, Service::allocate_new}};
        storage = rules;
        local_call(*this, array ? 0x401212 : 0x811b82, array ? Service::allocate_array : Service::allocate_new);
        origin = u32(Step(*this, setup.va, 1).reg(0, 4));
        src = origin + size - bytes;
        CHECK(ram.store_bytes(setup, src, text.first(bytes - !terminate)) == Status::ok);
        CHECK(policy.ret(fixture.resume, h).status == CallStatus::ok);
    }

    // Use policy records only. The prior level can have an ordinary return,
    // a held return or an active synthetic SEH pair. Its usable top is inclusive
    // for ESP but exclusive for storage. The child must not consume the pair.
    void prepare(Outer outer, u32 available) {
        const u32 limit = entry + available;
        const u32 parent = limit + (outer == Outer::paired ? 52 : 0);
        push(fixture, parent);
        if (outer == Outer::held) {
            receipt = policy.hold_return();
            CHECK(policy.balanced_hold(receipt));
        } else if (outer == Outer::paired) {
            push(opening, parent - 12);
            const auto r = policy.ret(opening.resume, parent - 56, 0, opening.return_site);
            CHECK(r.status == CallStatus::ok && r.esp == limit);
        }
        CHECK(policy.fits_service(limit, 0) && !policy.fits_service(limit, 1));
        push(q.edge, entry, q.owner);
        regs.gpr.fill(0x6a);
        regs.gpr_known = UINT32_MAX; // this fixture supplies a fresh full register file
        word(regs.gpr, esp, q.sp());
        put(q.sp() - 4, 0xbabecafeu);
        if (q.path()) {
            const u32 dest = q.sp() + 0x74;
            word(regs.gpr, 0, src); word(regs.gpr, 4, dest); word(regs.gpr, 24, entry + q.object);
            put(entry + 4, entry + q.object);
            put(q.sp(), dest); put(q.sp() + 4, src);
            for (u32 i = 0; i < 260; ++i) put(dest + i, u8(0xd9));
        } else {
            word(regs.gpr, 20, 0);
            put(q.sp(), key);
        }
        for (unsigned i = flags_base; i < flags_end; ++i) {
            regs.known.define(i);
            regs.flags[i - flags_base] = u8(i & 1);
        }
        for (auto& reg : xmm) { reg.lanes.fill(0x5a6b7c8d); reg.known = xmm_all_lanes; }
    }

    void invoke(Result result) {
        auto stack_bytes = snapshot<high - low>(low);
        const auto globals = snapshot<4096>(0xa6b000);
        const auto record = snapshot<12>(key);
        const auto before = regs;
        const auto budget = remaining, shadow = policy.remaining();
        const auto depth = policy.depth();
        const auto saved = environment;
        const auto simd = xmm;
        const auto control = mxcsr;
        const auto fp = x87.snapshot();
        const auto command_byte = get<u8>(command_guard::expected.argv0);
        const auto success = result == Result::success;
        try {
            local_call(*this, q.pc, q.service);
            CHECK(success);
        } catch (const Blocked& b) {
            CHECK(result == Result::blocked && b.site == q.pc);
        } catch (const Fault& f) {
            CHECK(f.pc == q.pc);
            if (result == Result::undefined_byte) {
                CHECK(f.reason == Stop::memory && f.memory == GuestMemory::uninitialized);
                auto problem = ram.last_fault();
                CHECK(problem && problem->site.va == q.pc && problem->access == GuestMemory::Access::load &&
                      problem->failed_at == src + input.size());
            } else CHECK(result == Result::exhausted && f.reason == Stop::exhausted);
        }
        auto expected = before.gpr;
        if (success) {
            word(stack_bytes, q.sp() - 4 - low, q.pc + 6);
            word(expected, 0, q.path() ? 1 : 0);
            if (q.path()) {
                word(expected, esp, q.sp() + 8);
                std::copy_n(output.data(), output.size() + 1, stack_bytes.begin() + (q.sp() + 0x74 - low));
            }
        }
        CHECK(snapshot<high - low>(low) == stack_bytes && snapshot<4096>(0xa6b000) == globals);
        CHECK(snapshot<12>(key) == record && regs.gpr == expected);
        CHECK(remaining == budget - success && policy.remaining() == shadow && policy.depth() == depth);
        CHECK(policy.direct_frame(q.edge.site, q.edge.target, q.edge.resume, entry));
        if (receipt.depth()) CHECK(policy.holds(receipt));
        constexpr std::array clobbered{512u, 514u, 516u, 518u, 519u, 523u};
        for (unsigned i = flags_base; i < flags_end; ++i) {
            const bool lost = success && std::find(clobbered.begin(), clobbered.end(), i) != clobbered.end();
            CHECK(regs.known.defined(i) == (!lost && before.known.defined(i)));
            if (regs.known.defined(i)) CHECK(regs.flags[i - flags_base] == before.flags[i - flags_base]);
        }
        for (unsigned i = 0; i < xmm.size(); ++i) {
            CHECK(xmm[i].known == (success ? 0 : simd[i].known));
            if (!success) CHECK(xmm[i].lanes == simd[i].lanes);
        }
        const auto after = x87.snapshot();
        CHECK(mxcsr == control && fp.cw == after.cw && fp.sw == after.sw && fp.occupied == after.occupied && fp.fip == after.fip);
        CHECK(environment.token_cursor == saved.token_cursor && environment.command_line_address == saved.command_line_address &&
              environment.path_profile == saved.path_profile && !descriptors && !resources && !init);
        const auto& a = environment.input;
        const auto& b = saved.input;
        CHECK(a.filetime == b.filetime && a.ticks_ms == b.ticks_ms && a.counter == b.counter &&
              a.frequency == b.frequency && a.process_id == b.process_id && a.thread_id == b.thread_id);
        for (u32 i = 0; i < command.size(); ++i) {
            const u32 va = command_page + i;
            CHECK(get<u8>(va) == (va == command_guard::expected.argv0 ? command_byte : command[i]));
        }
        if (q.path()) {
            for (u32 i = 0; i < input.size(); ++i) CHECK(get<u8>(src + i) == u8(input[i]));
            u8 terminator = 123;
            const auto s = ram.load(setup, src + u32(input.size()), terminator);
            if (result == Result::undefined_byte) CHECK(s == GuestMemory::uninitialized && terminator == 123);
            else CHECK(s == Status::ok && terminator == 0);
        }
    }
};

void boundaries() {
    for (auto q : {paths, other, env}) {
        for (auto outer : {Outer::ordinary, Outer::paired, Outer::held}) {
            for (auto room : {q.needed() - 4, q.needed(), q.parent_extent}) {
                World w(q);
                w.publish();
                if (q.path()) w.allocate_source(q.owner == other.owner, true);
                w.prepare(outer, room);
                w.invoke(room < q.needed() ? Result::blocked : Result::success);
                if (room < q.needed()) continue;
                const auto r = w.policy.ret(q.edge.resume, entry, q.path() ? 0 : 0x1c);
                CHECK(r.status == CallStatus::ok && r.esp == entry + (q.path() ? 4 : 0x20));
                CHECK(w.policy.fits_service(entry + room, 0) && !w.policy.fits_service(entry + room, 1));
                if (outer == Outer::held) CHECK(w.policy.balanced_hold(w.receipt));
                if (outer == Outer::paired) {
                    const auto ceiling = entry + room;
                    w.push(closing, ceiling - 4);
                    const auto close = w.policy.ret(closing.resume, ceiling + 48, 0, closing.return_site);
                    CHECK(close.status == CallStatus::ok && close.esp == ceiling + 52);
                }
            }
        }
    }
}

void loader_and_storage() {
    World cold(env);
    cold.prepare(Outer::ordinary, env.parent_extent);
    cold.invoke(Result::blocked); // loader selection is not publication of envp
    for (auto profile : {Profile::cave_track, Profile::saharr_test_2}) {
        for (auto q : {env, paths, other}) {
            World w(q, profile);
            w.publish();
            const bool array = q.owner == other.owner;
            if (q.path()) w.allocate_source(array, false);
            w.prepare(Outer::held, q.parent_extent);
            if (q.path()) {
                w.invoke(Result::undefined_byte);
                w.put(w.src + u32(w.input.size()), u8{0});
            }
            const auto name = command_guard::expected.argv0;
            w.put(name, u8{'X'}); w.invoke(Result::blocked); w.put(name, u8{'C'});
            w.remaining = 0; w.invoke(Result::exhausted);
            w.remaining = 1; w.invoke(Result::success);
            if (q.path()) {
                CHECK(GuestHeap::release(w.ram, setup, w.origin) ==
                      (array ? GuestHeap::cpp_array_origin : GuestHeap::cpp_scalar_origin));
            }
        }
    }
}
} // namespace

int main() {
    boundaries();
    loader_and_storage();
}
