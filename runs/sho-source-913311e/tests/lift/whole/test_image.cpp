// Link with image.cpp only; this fixture replaces the private data translation unit.
#include "image.hpp"

#include <array>

using namespace pcode;
using Ram = GuestMemory;
using Rights = Ram::Rights;

namespace whole::image_detail {
namespace {
constexpr auto constants = [] {
    std::array<u8, Ram::page_size> page{};
    page[4] = 0x81;
    page.back() = 0xfe;
    return page;
}();
constexpr u8 variables[]{0x23, 0, 0xc4};
constexpr Page fixture[]{
    {0x11000, Rights::read, constants},
    {0x12000, Rights::read_write, variables},
    {0x13000, Rights::read_write, {}},
    {0x8a4000, Rights::read, {}},
};
}  // namespace

std::span<const Page> pages() noexcept { return fixture; }
}  // namespace whole::image_detail

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (false)

int main() {
    constexpr Site site{0x50, 1, Site::whole_instruction};
    constexpr auto ok = Status::ok;
    Ram ram;
    CHECK(ram.map_page(site, 0x20000, Rights::read_write) == ok);
    CHECK(ram.store(site, 0x20000, u32{123}) == ok);
    whole::map_image(ram);
    u32 value = 0;
    CHECK(ram.load(site, 0x20000, value) == ok && value == 123);
    CHECK(ram.load(site, 0x10ffc, value) == Ram::unmapped);
    CHECK(ram.load(site, 0x14000, value) == Ram::unmapped);
    CHECK(ram.load(site, 0x11000, value) == ok && value == 0);
    CHECK(ram.load(site, 0x8a4000, value) == Ram::denied);
    CHECK(ram.load(site, 0x8a4a47, value) == Ram::denied);
    CHECK(ram.load(site, 0x8a4a48, value) == ok && value == 0);
    CHECK(ram.store(site, 0x11000, u32{1}) == Ram::denied);
    CHECK(ram.load(site, 0x11004, value) == ok && value == 0x81);
    CHECK(ram.load(site, 0x11fff, value) == ok && value == 0xc40023fe);
    CHECK(ram.load(site, 0x12002, value) == ok && value == 0xc4);
    CHECK(ram.load(site, 0x12ffe, value) == ok && value == 0);
    CHECK(ram.store(site, 0x12ffe, u32{0xdeadbeef}) == ok);
    CHECK(ram.load(site, 0x12ffe, value) == ok && value == 0xdeadbeef);

    Ram conflict;
    CHECK(conflict.map_page(site, 0x13000, Rights::read_write) == ok);
    CHECK(conflict.store(site, 0x13000, u32{42}) == ok);
    try {
        whole::map_image(conflict);
        return __LINE__;
    } catch (const Ram::Fault& fault) {
        CHECK(fault.status == Ram::alias && fault.address == 0x13000);
    }
    CHECK(conflict.load(site, 0x11000, value) == Ram::unmapped);
    CHECK(conflict.load(site, 0x12000, value) == Ram::unmapped);
    CHECK(conflict.load(site, 0x13000, value) == ok && value == 42);
    return 0;
}
