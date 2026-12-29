#include "bounded_strchr.hpp"

#include <array>
#include <cstdlib>
#include <cstring>

namespace {
using namespace whole;
constexpr Site here{0x1030, 2, Site::whole_instruction};
constexpr u32 sp = 0x3800;

void check(bool ok) {
    if (!ok) std::abort();
}

struct Fixture {
    Machine state{{}, 0x1000, 0x2000, 0x3000, 0x4000, 10};
    Environment environment{};

    Fixture() {
        std::memcpy(state.regs.gpr.data() + esp, &sp, sizeof(sp));
        check(state.ram.map_page(here, 0x3000, GuestMemory::Rights::read_write) == Status::ok);
    }
    void args(u32 ptr, u32 needle) {
        check(state.ram.store(here, sp, ptr) == Status::ok);
        check(state.ram.store(here, sp + 4, needle) == Status::ok);
    }
    void expect(StringExtent extent, u32 needle, u32 result) {
        args(extent.start, needle);
        Frame f(state, environment, here);
        bounded_strchr(f, extent);
        check(f.has_result() && !f.has_high_result() && f.result() == result);
        check(f.arg(0) == extent.start && f.arg(1) == needle && f.stack_pointer() == sp);
    }
    void refuse(u32 ptr, StringExtent extent, Status expected = Status::ok) {
        args(ptr, 'q');
        Frame f(state, environment, here);
        try {
            bounded_strchr(f, extent);
            std::abort();
        } catch (const Blocked& b) {
            check(expected == Status::ok && b.site == here.va);
        } catch (const Fault& fault) {
            check(expected != Status::ok && fault.reason == Stop::memory &&
                  fault.memory == expected && fault.pc == here.va);
        }
        check(!f.has_result() && !f.has_high_result());
    }
};
} // namespace

int main() {
    Fixture t;
    using Rights = GuestMemory::Rights;
    auto& ram = t.state.ram;
    constexpr std::array<u8, 5> text{'q', 0xff, 'q', 'x', 0};
    check(ram.map_page(here, 0x5000, Rights::read, text, 0, text.size()) == Status::ok);
    constexpr StringExtent literal{0x5000, 5};
    t.expect(literal, 'q', 0x5000);
    t.expect(literal, 0xffffffff, 0x5001);
    t.expect(literal, 0x12340078, 0x5003);
    t.expect(literal, 0x100, 0x5004);
    t.expect(literal, 'z', 0);
    t.expect({0x5004, 1}, 0, 0x5004);
    t.expect({0x5004, 1}, 'q', 0);
    t.refuse(0, {0, 1});
    t.refuse(0x5001, literal);
    t.refuse(0x5000, {0x5000, 0});
    t.refuse(0x5000, {0x5000, 4}); // matched before missing NUL
    t.refuse(0x5000, {0x5000, 6}); // early NUL, not the attested object
    t.refuse(0x5000, {0x5000, string_detail::string_limit + 2});
    t.refuse(UINT32_MAX, {UINT32_MAX, 2});
    t.refuse(sp - 4, {sp - 4, 1});
    t.refuse(0x6000, {0x6000, 1}, GuestMemory::unmapped);
    check(ram.map_page(here, 0x7000, Rights::read, text, 0, 1) == Status::ok);
    t.refuse(0x7000, {0x7000, 2}, GuestMemory::denied);
    check(ram.map_page(here, 0x8000, Rights::write) == Status::ok);
    t.refuse(0x8000, {0x8000, 1}, GuestMemory::denied);
    check(ram.map_page(here, 0xfffff000, Rights::read) == Status::ok);
    t.expect({UINT32_MAX, 1}, 0, UINT32_MAX);

    u32 a{}, b{};
    check(GuestHeap::allocate(ram, here, GuestMemory::page_size, a) == Status::ok);
    check(GuestHeap::allocate(ram, here, 2, b) == Status::ok);
    check(b == a + GuestMemory::page_size);
    check(ram.store(here, b - 1, u8{'q'}) == Status::ok);
    check(ram.store(here, b, u8{0}) == Status::ok);
    t.refuse(b - 1, {b - 1, 2}); // adjacent live origin cannot supply the NUL
    check(ram.store(here, b, u8{'q'}) == Status::ok);
    t.refuse(b, {b, 2}, GuestMemory::uninitialized);
    check(ram.store(here, b + 1, u8{0}) == Status::ok);
    t.expect({b, 2}, 'q', b);
    check(GuestHeap::release(ram, here, b) == Status::ok);
    t.refuse(b, {b, 2});
}
