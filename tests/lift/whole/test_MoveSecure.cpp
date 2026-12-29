// Synthetic platform frames only. No image, lifted operation or service grant.
#include "move_secure.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {
using namespace whole;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #x); std::abort(); } } while (false)
constexpr u32 page = GuestMemory::page_size, low = 0x12000, sp = low + 128;
constexpr u32 pending = 0x09182736, marker = 0x78563412;
constexpr Site setup{0x405000, 1, Site::whole_instruction};
constexpr Site forward{0x7b2822, 6, Site::whole_instruction}, backward{0x50aac3, 6, Site::whole_instruction};

struct Fixture : Client {
    explicit Fixture(u32 first = 0, u32 ceiling = low + page)
        : Client({}, 0x400000, 0x900000, low, ceiling, 20) {
        stack = {low, low + page};
        CHECK(ram.map_page(setup, low, GuestMemory::Rights::read_write, {}, first) == Status::ok);
        if (first <= sp - low - 4) put(sp - 4, pending);
        set_sp(sp);
    }
    void set_sp(u32 value) { std::memcpy(regs.gpr.data() + esp, &value, sizeof(value)); }
    u32 reserve(u32 n) {
        u32 ptr;
        CHECK(GuestHeap::reserve_new_storage(ram, setup, n, ptr) == Status::ok);
        return ptr;
    }
    void put(u32 where, u32 value) { CHECK(ram.store(setup, where, value) == Status::ok); }
    template<class T = u32> T get(u32 where) {
        T value;
        CHECK(ram.load(setup, where, value) == Status::ok);
        return value;
    }
    void unknown(u32 where) {
        u8 byte = 0xed;
        CHECK(ram.load(setup, where, byte) == GuestMemory::uninitialized && byte == 0xed);
    }
    void args(u32 dst, u32 capacity, u32 src, u32 count) {
        put(sp, dst); put(sp + 4, capacity); put(sp + 8, src); put(sp + 12, count);
    }
    void success(Site site) {
        Frame f(*this, environment, site);
        const auto before = regs.gpr;
        const auto budget = remaining;
        move_secure(*this, f);
        CHECK(f.has_result() && f.result() == 0 && !f.has_high_result());
        CHECK(regs.gpr == before && remaining == budget && get(sp - 4) == pending);
    }
    void refuse(Stop why = Stop::unsupported, Status memory = Status::ok, Site site = forward) {
        Frame f(*this, environment, site);
        try { move_secure(*this, f); std::abort(); }
        catch (const Blocked& b) { CHECK(why == Stop::unsupported && b.site == site.va); }
        catch (const Fault& e) {
            CHECK(why != Stop::unsupported && e.reason == why && e.memory == memory && e.pc == site.va);
            if (why == Stop::bad_call) CHECK(e.call == CallStatus::stack_bounds);
        }
        CHECK(!f.has_result());
    }
};

void disjoint() {
    Fixture m;
    const u32 src = m.reserve(7), dst = m.reserve(12);
    constexpr std::array<u8, 7> data{1, 2, 0, 4, 0xff, 6, 7};
    CHECK(m.ram.store_bytes(setup, src, data) == Status::ok);
    m.put(dst + 8, marker);
    m.args(dst + 1, 11, src, 7);
    m.success(forward);
    for (u32 i = 0; i < data.size(); ++i) CHECK(m.get<u8>(dst + 1 + i) == data[i]);
    CHECK(m.get(dst + 8) == marker && m.get(sp + 4) == 11);
    m.unknown(dst);
    m.args(dst + 1, 11, dst + 1, 7);
    m.success(backward);
}

void overlap(u32 from, u32 to, Site site) {
    Fixture m;
    constexpr u32 count = 517;
    std::array<u8, count + 12> data;
    for (u32 i = 0; i < data.size(); ++i) data[i] = static_cast<u8>(i * 7 + 1);
    const u32 start = m.reserve(page * 2) + page - 13;
    CHECK(m.ram.store_bytes(setup, start, data) == Status::ok);
    m.args(start + to, count + 1, start + from, count);
    m.success(site);
    for (u32 i = 0; i < data.size(); ++i) {
        const auto expected = i >= to && i < to + count ? data[from + (i - to)] : data[i];
        CHECK(m.get<u8>(start + i) == expected);
    }
}

void undefined_source() {
    Fixture m;
    const u32 src = m.reserve(9), dst = m.reserve(12);
    m.put(src, 1); m.put(src + 4, 2); m.put(dst, marker);
    for (u32 target : {dst, src}) {
        m.args(target, 9, src, 9);
        m.refuse(Stop::memory, GuestMemory::uninitialized);
        CHECK(m.ram.last_fault()->failed_at == src + 8);
        CHECK(m.get(dst) == marker && m.get(src) == 1 && m.get(src + 4) == 2);
        m.unknown(dst + 4); m.unknown(src + 8);
    }
    // A streaming right shift would overwrite the undefined byte before reading it.
    m.args(src + 1, 8, src, 8);
    CHECK(m.ram.store_partial(setup, src + 6, {}, 1) == Status::ok);
    m.refuse(Stop::memory, GuestMemory::uninitialized);
    CHECK(m.get(src) == 1); m.unknown(src + 6); m.unknown(src + 8);
}

void rejected_ranges() {
    Fixture m;
    const u32 src = m.reserve(page), dst = m.reserve(page);
    CHECK(dst == src + page);
    m.put(src, 23); m.put(src + page - 4, 27); m.put(dst, marker);
    m.args(dst, 3, src, 4); m.refuse();
    m.args(dst, 8, src, 0); m.refuse();
    m.args(dst, UINT32_MAX, src, 4); m.refuse();
    m.args(src + page - 4, 5, src, 4); m.refuse(); // capacity crosses into another live origin
    m.args(dst, 8, src + page - 4, 8); m.refuse(); // both words readable, distinct origins
    CHECK(m.get(src + page - 4) == 27);
    for (u32 address : {0u, UINT32_MAX - 1, sp - 4, sp, sp + 12, low + 8}) {
        m.args(address, 4, src, 4); m.refuse();
        m.args(dst, 4, address, 4); m.refuse();
    }
    CHECK(GuestHeap::release_new_storage(m.ram, setup, src) == Status::ok);
    m.args(dst, 4, src, 4); m.refuse();
    m.args(src, 4, dst, 4); m.refuse();
    CHECK(m.get(dst) == marker && m.get(sp - 4) == pending);
}

void rejected_frames() {
    Fixture m;
    const u32 ptr = m.reserve(8);
    m.put(ptr, 3); m.put(ptr + 4, marker); m.args(ptr + 4, 4, ptr, 4);
    m.refuse(Stop::unsupported, Status::ok, {0x7b288a, 6, Site::whole_instruction});
    m.refuse(Stop::unsupported, Status::ok, {forward.va, 5, Site::whole_instruction});
    m.refuse(Stop::unsupported, Status::ok, {forward.va, 6, 0});
    Frame stale(m, m.environment, forward);
    m.set_sp(sp + 4);
    try { move_secure(m, stale); std::abort(); }
    catch (const Fault& e) { CHECK(e.reason == Stop::bad_call && !stale.has_result()); }
    m.set_sp(sp);
    CHECK(m.ram.store_partial(setup, sp + 12, {}, 4) == Status::ok);
    m.refuse(Stop::memory, GuestMemory::uninitialized);
    CHECK(m.get(ptr + 4) == marker && m.get(sp - 4) == pending);
    Fixture cut(0, sp + 15);
    cut.args(ptr + 4, 4, ptr, 4);
    cut.refuse(Stop::bad_call);
    Fixture missing(sp - low);
    missing.args(ptr + 4, 4, ptr, 4);
    missing.refuse(Stop::memory, GuestMemory::denied);
}
} // namespace

int main() {
    disjoint();
    overlap(2, 7, backward);
    overlap(7, 2, forward);
    undefined_source();
    rejected_ranges();
    rejected_frames();
}
