#include "string_step.hpp"
#include "guest_heap.hpp"

#include <array>
#include <cstdio>
#include <optional>
#include <span>
#include <string>
#include <string_view>

using namespace pcode;
using namespace pcode::integer;
using whole::move_string;
using whole::store_string;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed check on line %d\n", __LINE__); return 1; } } while (0)

namespace {

using Op = bool (*)(Machine&, u32);
using Rights = GuestMemory::Rights;
using Access = GuestMemory::Access;

constexpr u32 pc = 0x1000, left_page = 0x10000, right_page = 0x20000;
constexpr unsigned eax = 0, ecx = 4, esi = 24, edi = 28;
constexpr unsigned cf = 0x200, zf = 0x206, df = 0x20a;
constexpr Site setup{pc, 2, Site::whole_instruction};
constexpr std::array<Op, 4> every{move_string<1>, move_string<4>, store_string<2>, store_string<4>};

struct Fixture {
    Machine m{std::span<const CallEdge>{}, 0x1000, 0x2000, 0x3000, 0x5000, 100};

    void put(unsigned reg, u32 value) {
        for (unsigned i = 0; i < 4; ++i) m.regs.gpr[reg + i] = u8(value >> (8 * i));
    }
    u32 get(unsigned reg) const {
        u32 value = 0;
        for (unsigned i = 0; i < 4; ++i) value |= u32{m.regs.gpr[reg + i]} << (8 * i);
        return value;
    }
    void flag(unsigned off, u8 value) {
        m.regs.known.define(off);
        m.regs.flags[off - flags_base] = value;
    }
    void start(u32 count, u32 from, u32 to, u8 direction = 0) {
        put(ecx, count);
        put(esi, from);
        put(edi, to);
        flag(df, direction);
        flag(cf, 1);
        flag(zf, 0);  // the other status flags stay unknown
    }
    bool at(u32 count, u32 from, u32 to) const {
        return get(ecx) == count && get(esi) == from && get(edi) == to;
    }
    bool map(u32 page, Rights rights = Rights::read_write) {
        return m.ram.map_page(setup, page, rights) == Status::ok;
    }
    bool bytes(u32 where, std::string_view text) {
        for (char c : text)
            if (m.ram.store(setup, where++, static_cast<u8>(c)) != Status::ok) return false;
        return true;
    }
    std::string text(u32 where, unsigned count) {
        std::string out;
        for (; count != 0; --count) {
            u8 byte = 0;
            if (m.ram.load(setup, where++, byte) != Status::ok) return "unreadable";
            out.push_back(static_cast<char>(byte));
        }
        return out;
    }
    bool same_flags(const Registers& before) const {
        for (unsigned off = flags_base; off < flags_end; ++off)
            if (before.known.defined(off) != m.regs.known.defined(off)) return false;
        return before.flags == m.regs.flags;
    }
    // One committed step: one budget unit, no flag, no register outside ECX, ESI and EDI.
    bool step(Op op, bool repeats) {
        const auto before = m.regs;
        const auto budget = m.remaining;
        if (op(m, pc) != repeats || m.remaining + 1 != budget || !same_flags(before)) return false;
        for (unsigned i = 0; i < before.gpr.size(); ++i) {
            const unsigned reg = i & ~3u;
            if (reg != ecx && reg != esi && reg != edi && before.gpr[i] != m.regs.gpr[i]) return false;
        }
        return true;
    }
    // The expected refusal must leave registers, flags, validity and budget alone.
    std::optional<Fault> refused(Op op) {
        const auto before = m.regs;
        const auto budget = m.remaining;
        try {
            (void)op(m, pc);
        } catch (const Fault& fault) {
            if (before.gpr != m.regs.gpr || !same_flags(before) || budget != m.remaining || fault.pc != pc) return {};
            return fault;
        }
        return {};
    }
    bool memory_refused(Op op, Status status, Access access, u32 address, std::uint64_t failed_at) {
        const auto fault = refused(op);
        const auto seen = m.ram.last_fault();
        return fault && fault->reason == Stop::memory && fault->memory == status && seen && seen->status == status &&
               seen->access == access && seen->address == address && seen->failed_at == failed_at;
    }
};

int zero_count() {
    for (const Op op : every) {
        Fixture f;  // no RAM mapped, every flag including DF unknown
        f.put(esi, 0xffffffff);
        f.put(edi, 0xfffffffe);
        CHECK(f.step(op, false) && f.at(0, 0xffffffff, 0xfffffffe) && !f.m.ram.last_fault());
        f.m.remaining = 0;
        const auto fault = f.refused(op);
        CHECK(fault && fault->reason == Stop::exhausted);
    }
    return 0;
}

int unknown_direction() {
    for (const Op op : every) {
        Fixture f;  // DF is refused before either address is looked at
        f.put(ecx, 1);
        const auto fault = f.refused(op);
        CHECK(fault && fault->reason == Stop::undefined_flag && !f.m.ram.last_fault());
    }
    return 0;
}

// The pair at 4011f3/4011fa: length / 4 dwords, then length % 4 bytes, unaligned.
int block_then_tail() {
    Fixture f;
    CHECK(f.map(left_page) && f.map(right_page));
    const u32 from = left_page + 1, to = right_page + 3;
    const std::string dots(13, '.');
    CHECK(f.bytes(from, "hello world") && f.bytes(to - 1, dots));
    f.start(11 / 4, from, to);
    CHECK(f.step(move_string<4>, true) && f.at(1, from + 4, to + 4) && f.text(to - 1, 13) == ".hell........");
    CHECK(f.step(move_string<4>, false) && f.at(0, from + 8, to + 8) && f.text(to - 1, 13) == ".hello wo....");
    f.put(ecx, 11 % 4);
    CHECK(f.step(move_string<1>, true) && f.step(move_string<1>, true));
    CHECK(f.at(1, from + 10, to + 10) && f.text(to - 1, 13) == ".hello worl..");
    CHECK(f.step(move_string<1>, false) && f.at(0, from + 11, to + 11));
    CHECK(f.text(to - 1, 13) == ".hello world." && f.text(from, 11) == "hello world" && f.m.remaining == 95);
    return 0;
}

// Expected bytes worked out by hand; a memmove would give a different answer in each case.
int overlap() {
    struct Case { Op op; std::string_view before; u32 from, to, count; u8 direction; std::string_view after; };
    constexpr std::array<Case, 5> cases{{
        {move_string<1>, "abcdefgh", 0, 1, 7, 0, "aaaaaaaa"},
        {move_string<4>, "abcdefghi", 0, 1, 2, 0, "aabcddfgh"},
        {move_string<4>, "abcdefghijkl", 0, 4, 2, 0, "abcdabcdabcd"},
        {move_string<1>, "abcdefgh", 7, 6, 7, 1, "hhhhhhhh"},
        {move_string<4>, "abcdefghi", 5, 4, 2, 1, "bcdffghii"},
    }};
    for (const auto& c : cases) {
        Fixture f;
        CHECK(f.map(left_page) && f.bytes(left_page, c.before));
        f.start(c.count, left_page + c.from, left_page + c.to, c.direction);
        for (u32 left = c.count; left != 0; --left) CHECK(f.step(c.op, left != 1));
        CHECK(f.text(left_page, unsigned(c.before.size())) == c.after);
    }
    return 0;
}

// Every distance around an element, both directions, over a page boundary, checked after each element.
int overlap_model() {
    constexpr u32 base = left_page + 4096 - 32;
    constexpr int count = 5, middle = 28;
    for (const int size : {1, 4})
        for (const int direction : {0, 1})
            for (int gap = -9; gap <= 9; ++gap) {
                Fixture f;
                CHECK(f.map(left_page) && f.map(left_page + 4096));
                std::string model;
                for (int i = 0; i < 64; ++i) model.push_back(static_cast<char>('0' + i));
                CHECK(f.bytes(base, model));
                int from = middle, to = middle + gap;
                f.start(count, base + u32(from), base + u32(to), u8(direction));
                for (int left = count; left != 0; --left) {
                    const auto element = model.substr(std::size_t(from), std::size_t(size));
                    model.replace(std::size_t(to), std::size_t(size), element);
                    from += direction ? -size : size;
                    to += direction ? -size : size;
                    CHECK(f.step(size == 1 ? every[0] : every[1], left != 1));
                    CHECK(f.at(u32(left - 1), base + u32(from), base + u32(to)) && f.text(base, 64) == model);
                }
            }
    return 0;
}

int stores() {
    Fixture f;
    CHECK(f.map(left_page));
    f.put(eax, 0x64636261);  // "abcd"; ESI takes no part
    CHECK(f.bytes(left_page, ".........."));
    f.start(2, 0xdeadbeef, left_page + 1);
    CHECK(f.step(store_string<4>, true) && f.at(1, 0xdeadbeef, left_page + 5));
    CHECK(f.text(left_page, 10) == ".abcd.....");
    CHECK(f.step(store_string<4>, false) && f.at(0, 0xdeadbeef, left_page + 9));
    CHECK(f.text(left_page, 10) == ".abcdabcd.");

    CHECK(f.bytes(left_page, ".........."));
    f.start(1, 0xdeadbeef, left_page + 1);
    CHECK(f.step(store_string<2>, false) && f.at(0, 0xdeadbeef, left_page + 3));
    CHECK(f.text(left_page, 10) == ".ab.......");

    CHECK(f.bytes(left_page, ".........."));
    f.start(2, 0xdeadbeef, left_page + 6, 1);
    CHECK(f.step(store_string<2>, true) && f.step(store_string<2>, false));
    CHECK(f.at(0, 0xdeadbeef, left_page + 2) && f.text(left_page, 10) == "....abab..");

    CHECK(f.bytes(left_page, ".........."));
    f.start(2, 0xdeadbeef, left_page + 5, 1);
    CHECK(f.step(store_string<4>, true) && f.step(store_string<4>, false));
    CHECK(f.at(0, 0xdeadbeef, left_page - 3) && f.text(left_page, 10) == ".abcdabcd.");
    return 0;
}

int faults() {
    constexpr u32 sealed_page = 0x30000, blind_page = 0x40000, next = left_page + 4096;
    constexpr std::array<u8, 4> keep{'k', 'e', 'e', 'p'};
    Fixture f;
    f.start(1, left_page, right_page);  // both sides missing: the source is read first
    CHECK(f.memory_refused(move_string<4>, GuestMemory::unmapped, Access::load, left_page, left_page));
    CHECK(f.map(left_page) && f.bytes(left_page, "abcdefgh"));
    CHECK(f.memory_refused(move_string<4>, GuestMemory::unmapped, Access::store, right_page, right_page));
    CHECK(f.memory_refused(store_string<2>, GuestMemory::unmapped, Access::store, right_page, right_page));

    CHECK(f.m.ram.map_page(setup, sealed_page, Rights::read, keep) == Status::ok && f.map(blind_page, Rights::write));
    f.start(1, left_page, sealed_page);
    for (const Op op : every) CHECK(f.memory_refused(op, GuestMemory::denied, Access::store, sealed_page, sealed_page));
    CHECK(f.text(sealed_page, 4) == "keep");
    f.start(1, blind_page, left_page);
    CHECK(f.memory_refused(move_string<1>, GuestMemory::denied, Access::load, blind_page, blind_page));
    CHECK(f.text(left_page, 8) == "abcdefgh");

    // Only the second half of the element is missing: the first half must not be written.
    CHECK(f.bytes(next - 6, "uvwxyz"));
    f.start(1, left_page, next - 2);
    CHECK(f.memory_refused(move_string<4>, GuestMemory::unmapped, Access::store, next - 2, next));
    CHECK(f.memory_refused(store_string<4>, GuestMemory::unmapped, Access::store, next - 2, next));
    f.start(1, left_page, next - 1);
    CHECK(f.memory_refused(store_string<2>, GuestMemory::unmapped, Access::store, next - 1, next));
    f.start(1, next - 2, left_page);
    CHECK(f.memory_refused(move_string<4>, GuestMemory::unmapped, Access::load, next - 2, next));
    CHECK(f.text(next - 6, 6) == "uvwxyz" && f.text(left_page, 8) == "abcdefgh");

    // One element completes, the next faults, then the same instruction resumes.
    f.start(2, left_page, next - 6);
    CHECK(f.step(move_string<4>, true) && f.at(1, left_page + 4, next - 2));
    CHECK(f.memory_refused(move_string<4>, GuestMemory::unmapped, Access::store, next - 2, next));
    CHECK(f.text(next - 6, 6) == "abcdyz" && f.map(next));
    CHECK(f.step(move_string<4>, false) && f.at(0, left_page + 8, next + 2) && f.text(next - 6, 8) == "abcdefgh");
    return 0;
}

// Unwritten heap bytes are refused; written ones spread forward because each element is
// committed before the next is read.
int uninitialized() {
    Fixture f;
    u32 block = 0;
    CHECK(f.map(left_page) && GuestHeap::allocate(f.m.ram, setup, 12, block) == Status::ok);
    CHECK(f.bytes(left_page, "keep") && f.bytes(block, "ab"));
    f.start(1, block, left_page);
    CHECK(f.memory_refused(move_string<4>, GuestMemory::uninitialized, Access::load, block, block + 2));
    CHECK(f.text(left_page, 4) == "keep");
    f.start(10, block, block + 2);
    for (u32 left = 10; left != 0; --left) CHECK(f.step(move_string<1>, left != 1));
    CHECK(f.text(block, 12) == "abababababab");
    return 0;
}

// ESI holding an imported function's identity has no number. Only a real source read needs one.
int opaque_source() {
    constexpr ImportDefinition grant{0x1000, 0x1100, 0x2000, esi};
    for (const unsigned size : {1u, 4u}) {
        const Op move = size == 1 ? every[0] : every[1];
        Fixture f;
        CHECK(f.map(left_page) && f.bytes(left_page, "keep"));
        Step(f.m, grant.load_pc, 6).retire_import(grant);
        f.flag(df, 0);
        f.put(edi, left_page);
        CHECK(f.step(move, false));
        f.put(ecx, 1);
        const auto fault = f.refused(move);
        CHECK(fault && fault->reason == Stop::unsupported && !f.m.ram.last_fault());
        CHECK(f.text(left_page, 4) == "keep");
        f.put(eax, 0x64636261);
        CHECK(f.step(store_string<4>, false) && f.text(left_page, 4) == "abcd");
    }
    return 0;
}

int budget() {
    for (const Op op : every) {
        Fixture f;
        CHECK(f.map(left_page) && f.map(right_page));
        f.start(3, left_page, right_page);
        f.m.remaining = 2;
        CHECK(f.step(op, true) && f.step(op, true) && f.get(ecx) == 1);
        const auto fault = f.refused(op);  // refused before any access
        CHECK(fault && fault->reason == Stop::exhausted && !f.m.ram.last_fault());
        f.m.remaining = 1;
        CHECK(f.step(op, false) && f.get(ecx) == 0 && f.m.remaining == 0);

        f.start(UINT32_MAX, left_page, right_page);  // the count is unsigned
        f.m.remaining = 1;
        CHECK(f.step(op, true) && f.get(ecx) == UINT32_MAX - 1);
    }
    return 0;
}

int pointer_wrap() {
    Fixture f;
    CHECK(f.map(0xfffff000) && f.map(0) && f.map(left_page));
    CHECK(f.bytes(0xfffffffc, "wxyz") && f.bytes(0, "0123") && f.bytes(left_page, "abcdefgh"));
    f.start(2, 0xfffffffc, left_page);
    CHECK(f.step(move_string<4>, true) && f.at(1, 0, left_page + 4));
    CHECK(f.step(move_string<4>, false) && f.text(left_page, 8) == "wxyz0123");
    f.start(2, 0, left_page + 4, 1);
    CHECK(f.step(move_string<4>, true) && f.at(1, 0xfffffffc, left_page));
    f.start(2, 0xffffffff, 0);
    CHECK(f.step(move_string<1>, true) && f.at(1, 0, 1) && f.text(0, 4) == "z123");
    f.start(2, left_page, 0, 1);
    CHECK(f.step(move_string<1>, true) && f.at(1, left_page - 1, 0xffffffff) && f.text(0, 4) == "w123");
    f.put(eax, 0x64636261);
    f.start(2, 7, 0xfffffffe);
    CHECK(f.step(store_string<2>, true) && f.at(1, 7, 0) && f.text(0xfffffffc, 4) == "wxab");
    f.start(2, 7, 0xfffffffc);
    CHECK(f.step(store_string<4>, true) && f.at(1, 7, 0) && f.text(0xfffffffc, 4) == "abcd");

    // A single element may not cross 2^32, even with both pages mapped.
    constexpr std::uint64_t top = std::uint64_t{1} << 32;
    f.start(1, 0xfffffffe, left_page);
    CHECK(f.memory_refused(move_string<4>, GuestMemory::wrap, Access::load, 0xfffffffe, top));
    f.start(1, left_page, 0xfffffffd);
    CHECK(f.memory_refused(move_string<4>, GuestMemory::wrap, Access::store, 0xfffffffd, top));
    CHECK(f.memory_refused(store_string<4>, GuestMemory::wrap, Access::store, 0xfffffffd, top));
    f.start(1, left_page, 0xffffffff);
    CHECK(f.memory_refused(store_string<2>, GuestMemory::wrap, Access::store, 0xffffffff, top));
    CHECK(f.text(0xfffffffc, 4) == "abcd" && f.text(0, 4) == "w123" && f.text(left_page, 8) == "wxyz0123");
    return 0;
}

}  // namespace

int main() {
    for (auto test : {zero_count, unknown_direction, block_then_tail, overlap, overlap_model, stores, faults,
                      uninitialized, opaque_source, budget, pointer_wrap})
        if (test()) return 1;
    return 0;
}
