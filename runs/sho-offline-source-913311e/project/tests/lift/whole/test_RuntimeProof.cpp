// Synthetic addresses only. No generated sources, dispatch, input sampling or image.
#include "service.hpp"

#include <array>
#include <cstdio>

namespace {
using namespace whole;
using Rights = GuestMemory::Rights;
constexpr u32 pc = 0x1100, lo = 0x3000, hi = 0x5000, data = 0x7000;
constexpr Site site{pc, 6, Site::whole_instruction};
constexpr u32 mark = 0xc1234567;
constexpr Word budget = 9;

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "failed at line %d\n", __LINE__); return false; } } while (false)

void pointer(Client& m, u32 p) {
    for (unsigned i = 0; i < 4; ++i) m.regs.gpr[esp + i] = u8(p >> (8 * i));
}

u32 read32(Client& m, u32 a) {
    u32 n{};
    if (const auto s = m.ram.load(site, a, n); s != Status::ok) throw Fault{Stop::memory, pc, s};
    return n;
}

void write32(Client& m, u32 a, u32 n) {
    if (const auto s = m.ram.store(site, a, n); s != Status::ok) throw Fault{Stop::memory, pc, s};
}

bool split_pending_word() {
    // Argument words are readable and the destination is writable. The last two
    // bytes of the implicit CALL store are not. No service effect may escape.
    constexpr u32 p = 0x4002;
    Client m({}, 0x1000, 0x2000, lo, hi, budget);
    constexpr std::array<u8, 10> args{0xaa, 0xbb, 0, 0x70, 0, 0, 1, 0, 0, 0};
    CHECK(m.ram.map_page(site, lo, Rights::read_write) == Status::ok);
    CHECK(m.ram.map_page(site, 0x4000, Rights::read, args) == Status::ok);
    CHECK(m.ram.map_page(site, data, Rights::read_write) == Status::ok);
    pointer(m, p);
    write32(m, data, mark);
    const auto before = m.regs.gpr;
    try {
        local_call(m, pc, Service::interlocked_exchange);
        return false;
    } catch (const Fault& f) {
        CHECK(f.pc == pc && f.reason == Stop::memory && f.memory == GuestMemory::denied);
    }
    const auto fault = m.ram.last_fault();
    CHECK(fault && fault->address == p - 4 && fault->failed_at == 0x4000);
    CHECK(fault->access == GuestMemory::Access::store && fault->size == 4);
    CHECK(read32(m, p - 4) == 0xbbaa0000 && read32(m, data) == mark);
    CHECK(m.regs.gpr == before && m.remaining == budget && m.policy.depth() == 0);
    return true;
}

bool copy_boundary(bool write_below) {
    // End exactly at the pending word, then include just its first byte. Test
    // both directions: late source fault and late destination refusal.
    constexpr u32 p = 0x4200, pending = p - 4;
    const u32 dst = write_below ? pending - 4 : lo;
    const u32 src = write_below ? lo : pending - 4;
    Client m({}, 0x1000, 0x2000, lo, hi, budget);
    initialize_thread(m, lo, hi, pc);
    pointer(m, p);
    write32(m, pending, mark);
    write32(m, src, 0x01020304);
    write32(m, dst, 0x99999999);
    write32(m, p, dst);
    write32(m, p + 4, src);
    write32(m, p + 8, 5);
    const auto before = m.regs.gpr;
    try {
        local_call(m, pc, Service::memory_move);
        return false;
    } catch (const Blocked& b) {
        CHECK(b.site == pc);
    }
    CHECK(m.regs.gpr == before && m.remaining == budget && read32(m, pending) == mark);
    CHECK(read32(m, dst) == 0x99999999 && read32(m, src) == 0x01020304);
    write32(m, p + 8, 4);
    local_call(m, pc, Service::memory_move);
    CHECK(read32(m, dst) == 0x01020304 && read32(m, pending) == pc + 6);
    CHECK(Step(m, pc, 6).reg(0, 4) == dst && Step(m, pc, 6).reg(esp, 4) == p);
    CHECK(m.remaining == budget - 1 && m.policy.depth() == 0);
    return true;
}

bool thread_and_root_return() {
    Client m({}, 0x1000, 0x2000, lo, hi, budget);
    initialize_thread(m, lo, hi, pc);
    // ABI offsets are independent of the constants used by initialize_thread.
    const u32 self = read32(m, exception_list_address + 0x18);
    CHECK(self == exception_list_address && read32(m, self) == UINT32_MAX);
    CHECK(read32(m, self + 8) == lo && read32(m, self + 4) == hi);
    constexpr u32 p = hi - 12;
    pointer(m, p);
    write32(m, p, lo);
    write32(m, p + 4, read32(m, self + 4));
    write32(m, p + 8, 0);
    local_call(m, pc, Service::interlocked_compare_exchange);
    CHECK(read32(m, lo) == hi && Step(m, pc, 6).reg(0, 4) == 0);
    CHECK(read32(m, p - 4) == pc + 6 && Step(m, pc, 6).reg(esp, 4) == hi);
    CHECK(m.policy.depth() == 0 && m.remaining == budget - 1);
    // End is exclusive. The memory read can fail before policy observes the
    // absent shadow frame. Making the word readable must NOT grant a return.
    for (bool readable : {false, true}) {
        if (readable) CHECK(m.ram.map_page(site, hi, Rights::read) == Status::ok);
        try {
            (void)ret(m, pc + 6, 1, 0);
            return false;
        } catch (const Fault& f) {
            CHECK(f.pc == pc + 6);
            if (readable) CHECK(f.reason == Stop::bad_return && f.call == CallStatus::empty_shadow);
            else CHECK(f.reason == Stop::memory && f.memory == GuestMemory::unmapped);
        }
        CHECK(Step(m, pc, 6).reg(esp, 4) == hi && m.policy.depth() == 0 && m.remaining == budget - 1);
    }
    return true;
}

bool copied_return() {
    constexpr CallEdge edge[] = {{pc, 0x1200, pc + 5}};
    Client m(edge, 0x1000, 0x2000, lo, hi, budget);
    initialize_thread(m, lo, hi, pc);
    const auto target = call(m, pc, pc, 0x1200, pc + 5);
    CHECK(target.pc == 0x1200 && m.policy.depth() == 1);
    write32(m, hi - 0x40, read32(m, hi - 4));
    pointer(m, hi - 0x40);
    try {
        (void)ret(m, target.pc, 1, 0);
        return false;
    } catch (const Fault& f) {
        CHECK(f.reason == Stop::bad_return && f.call == CallStatus::return_mismatch);
    }
    CHECK(m.policy.depth() == 1 && m.remaining == budget - 1);
    pointer(m, hi - 4);
    const auto back = ret(m, target.pc, 1, 0);
    CHECK(back.owner == pc && back.pc == pc + 5 && m.policy.depth() == 0);
    CHECK(Step(m, pc, 1).reg(esp, 4) == hi && m.remaining == budget - 2);
    return true;
}
}  // namespace

int main() {
    return split_pending_word() && copy_boundary(false) && copy_boundary(true) &&
           thread_and_root_return() && copied_return() ? 0 : 1;
}
