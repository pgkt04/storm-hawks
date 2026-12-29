// Standalone C++20 controls. No guest files, generated units or external calls.
#include "checked_host.hpp"
#include "platform_gate.hpp"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <optional>

namespace {
using namespace pcode;
using Ram = GuestMemory;
using Access = Ram::Access;
using Rights = Ram::Rights;
using Page = std::optional<Rights>;  // disengaged = deliberately not mapped
using Wide = std::uint64_t;
constexpr Wide limit = Wide{1} << 32;
constexpr Site setup{0x101, 1, Site::whole_instruction};
constexpr Site read_at{0x202, 3, 7};
constexpr Site write_at{0x303, 4, 9};
constexpr Site probe_at{0x404, 5, 11};
constexpr Status ok = Status::ok;

// Neither API may grow a pointer-based shortcut around the guest checks.
template<class H>
concept ForwardsPointer = requires(H& h, u32* p, u32& word) { h.load(read_at, p, word); } ||
                          requires(H& h, u32* p) { h.load(read_at, u32{}, p); } ||
                          requires(H& h, u32* p) { h.store(write_at, p, u32{}); } ||
                          requires(H& h, u32* p) { h.store(write_at, u32{}, p); };
static_assert(!ForwardsPointer<Ram> && !ForwardsPointer<CheckedHost>);

#define REQUIRE(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "GuestBoundary:%d: %s\n", __LINE__, #expr); \
    std::exit(EXIT_FAILURE); \
} } while (false)

// Byte oracle over eight bytes either side of a boundary. Only the *start*
// is a guest u32. Subsequent byte indices must not alias low memory.
struct Expected {
    Status status;
    Wide failed_at;
};

struct Window {
    CheckedHost host{FpStack::fninit()};
    u32 start;
    std::array<Page, 2> pages;
    std::array<u8, 16> bytes{};

    Window(Wide boundary, Page left, Page right)
        : start(static_cast<u32>(boundary - 8)), pages{left, right} {
        std::array<u8, Ram::page_size> seed{};
        for (unsigned i = 0; i < bytes.size(); ++i) bytes[i] = static_cast<u8>(0x81 + 3 * i);
        if (left) {
            std::copy_n(bytes.begin(), 8, seed.end() - 8);
            REQUIRE(host.memory.map_page(setup, address(8) - Ram::page_size, *left, seed) == ok);
        }
        if (right) {
            std::copy_n(bytes.begin() + 8, 8, seed.begin());
            REQUIRE(host.memory.map_page(setup, address(8), *right, seed) == ok);
        }
        seed.fill(0);
        check_bytes();  // caller edits to the setup buffer must not forward to RAM
        REQUIRE(!host.memory.last_fault());
    }

    u32 address(unsigned i) const { return start + i; }

    Expected oracle(unsigned pos, unsigned width, Access op) const {
        for (unsigned i = 0; i < width; ++i) {
            const Wide at = Wide{address(pos)} + i;
            if (at >= limit) return {Ram::wrap, at};
            const Page page = pages[(pos + i) / 8];
            if (!page) return {Ram::unmapped, at};
            if (page == (op == Access::load ? Rights::write : Rights::read))
                return {Ram::denied, at};
        }
        return {ok, 0};
    }

    void check_bytes() {
        for (unsigned i = 0; i < bytes.size(); ++i) {
            if (!pages[i / 8] || pages[i / 8] == Rights::write) continue;
            u8 got{};
            REQUIRE(host.load(read_at, address(i), got) == ok && got == bytes[i]);
        }
    }

    void verify(Expected want, Status got, Site site, Access op, unsigned pos, unsigned width) {
        REQUIRE(got == want.status);
        check_bytes();  // includes neighbors and both sides of a rejected store
        if (got == ok) return;
        const auto f = host.memory.last_fault();  // successful reads must not erase it
        REQUIRE(f && f->status == got && f->access == op);
        REQUIRE(f->site.va == site.va && f->site.length == site.length && f->site.op == site.op);
        REQUIRE(f->address == address(pos) && f->size == width && f->failed_at == want.failed_at);
    }

    template<GuestMemoryWord T>
    void exercise() {
        constexpr unsigned width = sizeof(T);
        // Exact left end, every straddle and a fresh access at the right base.
        for (unsigned pos = 8 - width; pos <= 8; ++pos) {
            Wide original{};
            for (unsigned i = 0; i < width; ++i)
                original |= Wide{bytes[pos + i]} << (8 * i);
            const T different = static_cast<T>(~original);
            const auto read = oracle(pos, width, Access::load);
            T out = different;
            verify(read, host.load(read_at, address(pos), out), read_at, Access::load, pos, width);
            REQUIRE(out == (read.status == ok ? static_cast<T>(original) : different));

            const auto write = oracle(pos, width, Access::store);
            Status got;
            if constexpr (std::same_as<T, u32>) {
                verify(write, host.memory.check_word_store(probe_at, address(pos)),
                       probe_at, Access::store, pos, width);
                got = host.store(write_at, address(pos), different);
            } else {
                got = host.memory.store(write_at, address(pos), different);
            }
            if (write.status == ok)
                for (unsigned i = 0; i < width; ++i) bytes[pos + i] ^= 0xff;
            verify(write, got, write_at, Access::store, pos, width);
        }
    }
};

void pending_output() {
    // A staged F32 store must not forward to an overlapping or exact load.
    constexpr u32 seam = 0xfffff000u;
    constexpr Wide before = 0x8877665544332211ULL;
    constexpr Site whole{write_at.va, write_at.length, Site::whole_instruction};
    constexpr X87Shape shape{0, 1};
    constexpr F80 input{{0, 0, 0, 0, 0, 0, 0, 0xc0, 0xff, 0xbf}};  // -1.5
    RegisterFile<FpStack::st_base + 8 * FpStack::st_stride> state{};
    set(state, Register<F80, FpStack::st_base>{}, input);
    CheckedHost host{FpStack{0, 1}};
    REQUIRE(host.fp.restore(0x037f, 0x0200) == ok);
    for (u32 base : {0u, seam - Ram::page_size, seam})
        REQUIRE(host.memory.map_page(setup, base, Rights::read_write) == ok);
    REQUIRE(host.memory.store(setup, seam - 4, before) == ok);
    REQUIRE(host.store(setup, 0, 0xaabbccddu) == ok);
    REQUIRE(host.store(setup, 0xfffffffcu, 0x11223344u) == ok);

    const auto begin = [&] {
        REQUIRE(host.x87_begin(whole, shape, state) == ok);
        F32 result{};
        REQUIRE(host.float2float(write_at, input, result) == ok && result.bits == 0xbfc00000u);
        return result.bits;
    };
    const auto expect = [&](u32 at, auto word) {
        decltype(word) out{};
        REQUIRE(host.load(read_at, at, out) == ok && out == word);
    };
    const auto abort = [&] {
        host.x87_abort(write_at);
        REQUIRE(!host.stack.active() && !host.fp.active());
        REQUIRE(host.fp.status() == 0x0200 && host.stack.top() == 0 && host.stack.occupied() == 1);
        expect(seam - 4, before);
    };

    REQUIRE(host.store(write_at, 0xfffffffeu, begin()) == Ram::wrap);
    abort();
    expect(0, 0xaabbccddu);
    expect(0xfffffffcu, 0x11223344u);
    REQUIRE(host.store(write_at, seam - 2, begin()) == ok);
    expect(seam - 2, 0x66554433u);
    expect(seam - 4, before);
    // A second request cannot replace the pending store or write through it.
    REQUIRE(host.store(write_at, 0, 0xbfc00000u) == FpStatus::bad_phase);
    abort();
    expect(0, 0xaabbccddu);

    REQUIRE(host.store(write_at, seam - 2, begin()) == ok);
    expect(seam - 4, before);
    host.x87_commit(whole, shape, state);
    expect(seam - 4, Wide{0x8877bfc000002211ULL});
    REQUIRE(!host.stack.active() && !host.fp.active() && host.fp.status() == 0);
    const auto f = host.memory.last_fault();
    REQUIRE(f && f->status == Ram::wrap && f->address == 0xfffffffeu && f->failed_at == limit);

    // An old RAM refusal cannot become dispatchable by attaching import metadata.
    constexpr ImportIdentity id{"WS2_32", {}, 1};
    for (auto kind : {ExitKind::stopped, ExitKind::call}) {
        const Exit refused{kind, f->site, 0, 0, f->status};
        const auto decision = deny_platform_call(refused, id);
        REQUIRE(decision.status() != ok && decision.reason() == PlatformDenial::invalid_exit);
    }
    const Exit call{ExitKind::call, read_at, seam, read_at.va + read_at.length, ok};
    const auto denied = deny_platform_call(call, id);
    REQUIRE(denied.reason() == PlatformDenial::network && denied.status() != ok);
    expect(seam - 4, Wide{0x8877bfc000002211ULL});
}
}  // namespace

int main() {
    using namespace pcode;
    constexpr Page choices[]{std::nullopt, Rights::read, Rights::write, Rights::read_write};
    for (Wide boundary : {limit / 2, limit}) {
        for (Page left : choices) {
            for (Page right : choices) {
                Window w{boundary, left, right};
                w.exercise<u8>();
                w.exercise<u16>();
                w.exercise<u32>();
                w.exercise<Wide>();
            }
        }
    }
    pending_output();
    return 0;
}
