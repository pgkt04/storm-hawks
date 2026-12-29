// Synthetic instruction sites, guest memory and XMM data only.
#include "packed_move.hpp"
#include "guest_heap.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>

namespace {
using namespace pcode;
using namespace pcode::integer;
namespace packed = whole::packed_move;
using Access = GuestMemory::Access;
using Rights = GuestMemory::Rights;

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "PackedMove:%d: %s\n", __LINE__, #x); std::abort(); } } while (false)

constexpr u32 pc = 0x1850, page = 0xa000, boundary = page + GuestMemory::page_size;
constexpr u8 length = 5;
constexpr Site setup{0, 0, Site::whole_instruction};
constexpr XmmRegister pattern{{0x80000000, 0x7f800001, 0xabcd1234, 0xffc56789}, xmm_all_lanes};
constexpr std::array<u8, 16> bytes{0, 0, 0, 0x80, 1, 0, 0x80, 0x7f,
                                   0x34, 0x12, 0xcd, 0xab, 0x89, 0x67, 0xc5, 0xff};
constexpr XmmRegister poison{{101, 102, 103, 104}, 0x6};

Machine fresh(Word budget = 20) {
    return Machine({}, 0x1000, 0x2000, page, boundary + GuestMemory::page_size, budget);
}

bool same(const XmmRegister& a, const XmmRegister& b) {
    return a.lanes == b.lanes && a.known == b.known;
}

void read128(Machine& m, unsigned dst, Word ea) {
    Step s(m, pc, length);
    packed::load(m, s, pc, dst, ea);
}
void write128(Machine& m, unsigned src, Word ea) {
    Step s(m, pc, length);
    packed::store(m, s, pc, src, ea);
}
void shuffle(Machine& m, unsigned dst, unsigned src, unsigned imm) {
    Step s(m, pc, length);
    packed::shuffle(m, s, pc, dst, src, imm);
}

template<GuestMemoryWord T>
T ram(Machine& m, u32 ea) {
    T value{};
    CHECK(m.ram.load(setup, ea, value) == Status::ok);
    return value;
}

template<class F>
void refused(Machine& m, Stop why, F action, Status code = Status::ok) {
    const auto xmm = m.xmm;
    const auto regs = m.regs;
    const auto csr = m.mxcsr;
    const auto tag = m.opaque_owner();
    const auto budget = m.remaining;
    try {
        action();
    } catch (const Fault& f) {
        CHECK(f.pc == pc && f.reason == why && f.memory == code);
        CHECK(m.remaining == budget && m.mxcsr == csr && m.opaque_owner() == tag);
        CHECK(m.regs.gpr == regs.gpr && m.regs.gpr_known == regs.gpr_known && m.regs.flags == regs.flags);
        for (unsigned i = flags_base; i < flags_end; ++i) CHECK(m.regs.known.defined(i) == regs.known.defined(i));
        for (unsigned i = 0; i < xmm_count; ++i) CHECK(same(m.xmm[i], xmm[i]));
        return;
    }
    CHECK(false);
}

void at(const Machine& m, Status code, Access access, u32 start, Word failed) {
    const auto f = m.ram.last_fault();
    CHECK(f && f->site.va == pc && f->site.length == length && f->site.op == Site::whole_instruction);
    CHECK(f->status == code && f->access == access && f->size == 16 && f->address == start && f->failed_at == failed);
}

void unaligned() {
    // Every possible two-page split of one m128. Compare against independent
    // bytes, not just load/store inverses. The halo must survive the store.
    for (u32 split = 1; split < bytes.size(); ++split) {
        auto m = fresh(2);
        const u32 ea = boundary - split;
        CHECK(m.ram.map_page(setup, page, Rights::read_write) == Status::ok);
        CHECK(m.ram.map_page(setup, boundary, Rights::read_write) == Status::ok);
        CHECK(m.ram.store(setup, ea - 1, u8{0x5a}) == Status::ok);
        CHECK(m.ram.store(setup, ea + 16, u8{0xa5}) == Status::ok);
        m.xmm[6] = pattern;
        m.xmm[2] = poison;
        write128(m, 6, ea);
        for (unsigned i = 0; i < bytes.size(); ++i) CHECK(ram<u8>(m, ea + i) == bytes[i]);
        CHECK(ram<u8>(m, ea - 1) == 0x5a && ram<u8>(m, ea + 16) == 0xa5 && m.remaining == 1);
        read128(m, 2, ea);
        CHECK(same(m.xmm[2], pattern) && same(m.xmm[6], pattern) && !m.mxcsr && m.remaining == 0);
    }
}

void inaccessible() {
    auto m = fresh();
    constexpr u32 ea = boundary - 8;
    constexpr Word guard = 0xff66aabb55772211ull;
    CHECK(m.ram.map_page(setup, page, Rights::read_write) == Status::ok);
    CHECK(m.ram.store(setup, ea, guard) == Status::ok);
    m.xmm[3] = pattern;
    m.xmm[2] = poison;
    const auto write = [&] { write128(m, 3, ea); };
    const auto read = [&] { read128(m, 2, ea); };
    refused(m, Stop::memory, write, GuestMemory::unmapped);
    at(m, GuestMemory::unmapped, Access::store, ea, boundary);
    refused(m, Stop::memory, read, GuestMemory::unmapped);
    at(m, GuestMemory::unmapped, Access::load, ea, boundary);
    CHECK(m.ram.map_page(setup, boundary, Rights::read) == Status::ok);
    refused(m, Stop::memory, write, GuestMemory::denied);
    at(m, GuestMemory::denied, Access::store, ea, boundary);
    CHECK(ram<Word>(m, ea) == guard && ram<Word>(m, boundary) == 0);

    // Splitting into two qwords would let two individually readable/writable
    // heap origins masquerade as one m128. Preserve both halves on refusal.
    u32 lo{}, hi{};
    CHECK(GuestHeap::allocate(m.ram, setup, GuestMemory::page_size, lo) == Status::ok);
    CHECK(GuestHeap::allocate(m.ram, setup, 32, hi) == Status::ok && hi == lo + GuestMemory::page_size);
    CHECK(m.ram.store(setup, hi - 8, guard) == Status::ok && m.ram.store(setup, hi, ~guard) == Status::ok);
    refused(m, Stop::memory, [&] { read128(m, 2, hi - 8); }, GuestMemory::denied);
    at(m, GuestMemory::denied, Access::load, hi - 8, hi);
    refused(m, Stop::memory, [&] { write128(m, 3, hi - 8); }, GuestMemory::denied);
    at(m, GuestMemory::denied, Access::store, hi - 8, hi);
    CHECK(ram<Word>(m, hi - 8) == guard && ram<Word>(m, hi) == ~guard);

    // Fifteen bytes of this heap record are defined. A refused read cannot
    // replace even lane 0. A full packed store defines the missing byte.
    CHECK(m.ram.store_bytes(setup, hi, std::span(bytes).first(15)) == Status::ok);
    refused(m, Stop::memory, [&] { read128(m, 2, hi); }, GuestMemory::uninitialized);
    at(m, GuestMemory::uninitialized, Access::load, hi, hi + 15);
    write128(m, 3, hi);
    read128(m, 2, hi);
    CHECK(same(m.xmm[2], pattern));
}

void wrapped() {
    auto m = fresh();
    constexpr u32 ea = UINT32_MAX - 7;
    constexpr Word end = Word{1} << 32;
    CHECK(m.ram.map_page(setup, 0xfffff000, Rights::read_write) == Status::ok);
    m.xmm[1] = pattern;
    refused(m, Stop::memory, [&] { read128(m, 1, ea); }, GuestMemory::wrap);
    at(m, GuestMemory::wrap, Access::load, ea, end);
    refused(m, Stop::memory, [&] { write128(m, 1, ea); }, GuestMemory::wrap);
    at(m, GuestMemory::wrap, Access::store, ea, end);
    CHECK(ram<Word>(m, ea) == 0);
    refused(m, Stop::memory, [&] { read128(m, 1, end); }, GuestMemory::wrap);
    refused(m, Stop::memory, [&] { write128(m, 1, end); }, GuestMemory::wrap);
}

void lanes() {
    auto m = fresh(5);
    Step seed(m, pc, 1);
    seed.invalidate_volatile();
    seed.set_flag(0x200, 1);
    seed.retire();
    constexpr ImportDefinition tag{0x1100, 0x1120, 0x3000, 12};
    Step(m, tag.load_pc, 6).retire_import(tag);
    const auto known = m.regs.gpr_known;
    m.mxcsr = 0x0000ffc5;  // DAZ/FTZ, rounding and sticky state are irrelevant to bit transport
    m.xmm[5] = {{11, 12, 13, 14}, 0xa};
    m.xmm[6] = {{71, 72, 73, 74}, 0x5};
    const auto before = m.xmm[6];
    shuffle(m, 5, 6, 0x1b);
    CHECK(same(m.xmm[5], {{14, 13, 72, 71}, 0x9}) && same(m.xmm[6], before));
    shuffle(m, 6, 6, 0x1b);  // in-place reversal needs all original lanes
    CHECK(same(m.xmm[6], {{74, 73, 72, 71}, 0xa}));
    shuffle(m, 5, 6, 0x5f);  // replicate old dst[3] twice and src[1] twice
    CHECK(same(m.xmm[5], {{71, 71, 73, 73}, xmm_all_lanes}));
    CHECK(m.mxcsr == 0x0000ffc5 && m.remaining == 0);
    CHECK(m.opaque_owner() == tag.owner && m.regs.gpr_known == known);
    CHECK(m.regs.known.defined(0x200) && m.regs.flags[0] == 1 && !m.regs.known.defined(0x206));
}

void rejected_inputs() {
    auto m = fresh();
    CHECK(m.ram.map_page(setup, page, Rights::read_write) == Status::ok);
    m.xmm[4] = pattern;
    for (unsigned lane = 0; lane < xmm_lanes; ++lane) {
        m.xmm[4].known = u8(xmm_all_lanes ^ (1u << lane));
        refused(m, Stop::unsupported, [&] { write128(m, 4, page); });
    }
    m.xmm[4] = pattern;
    refused(m, Stop::unsupported, [&] { write128(m, xmm_count, page); });
    refused(m, Stop::unsupported, [&] { read128(m, xmm_count, page); });
    refused(m, Stop::unsupported, [&] { shuffle(m, xmm_count, 1, 0); });
    refused(m, Stop::unsupported, [&] { shuffle(m, 1, xmm_count, 0); });
    refused(m, Stop::unsupported, [&] { shuffle(m, 1, 4, 256); });

    // An already staged write cannot publish alongside a packed access.
    for (bool writing : {false, true}) {
        refused(m, Stop::unsupported, [&] {
            Step s(m, pc, length);
            s.store(page + 20, 4, 1234);
            s.put(0, 4, 0x12345678);
            if (writing) packed::store(m, s, pc, 4, page);
            else packed::load(m, s, pc, 4, page);
        });
    }
    CHECK(ram<Word>(m, page) == 0 && ram<Word>(m, page + 8) == 0 && ram<u32>(m, page + 20) == 0);
    CHECK(!m.ram.last_fault());
    // Neither bytes nor their initialization mask may be published on failure.
    u32 heap{};
    CHECK(GuestHeap::allocate(m.ram, setup, 16, heap) == Status::ok);
    m.xmm[4].known = xmm_all_lanes ^ 0x8;
    refused(m, Stop::unsupported, [&] { write128(m, 4, heap); });
    u8 unread = 0xb5;
    CHECK(m.ram.load(setup, heap, unread) == GuestMemory::uninitialized && unread == 0xb5);
    // Last-fallible-action order: even a failed retirement cannot publish a shuffle.
    refused(m, Stop::memory, [&] {
        Step s(m, pc, length);
        s.store(boundary, 4, 1);
        packed::shuffle(m, s, pc, 4, 4, 0x1b);
    }, GuestMemory::unmapped);
}

void exhausted() {
    auto m = fresh(0);
    m.xmm[2] = pattern;
    refused(m, Stop::exhausted, [&] { read128(m, 2, page); });
    refused(m, Stop::exhausted, [&] { write128(m, 2, page); });
    refused(m, Stop::exhausted, [&] { shuffle(m, 2, 2, 0x1b); });
    CHECK(!m.ram.last_fault());
}
} // namespace

int main() {
    unaligned();
    inaccessible();
    wrapped();
    lanes();
    rejected_inputs();
    exhausted();
}
