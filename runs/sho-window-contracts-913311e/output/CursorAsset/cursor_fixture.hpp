#pragma once

#include "cursor_resource.hpp"

#include <array>
#include <span>

// Test input only. A small synthetic, two-page resource section. The DIB
// header crosses a page boundary. No image data comes from a client.
namespace cursor_fixture {
using namespace pcode;
inline constexpr u32 group = 1002, image = 17, language = 0x409;
inline constexpr u32 group_at = 0xa0, image_at = 0xff0;
inline constexpr u32 width = 8, height = 8, plane_bytes = 4 * height;
inline constexpr u32 image_size = 4 + 40 + 8 + 2 * plane_bytes;
inline constexpr whole::cursor_resource::Directory directory{0x400000, 0x50000, image_at + image_size};
inline constexpr u32 base = directory.module + directory.rva;
using Bytes = std::array<u8, directory.size>;

constexpr void put16(Bytes& bytes, u32 offset, u32 value) {
    bytes[offset] = u8(value);
    bytes[offset + 1] = u8(value >> 8);
}
constexpr void put32(Bytes& bytes, u32 offset, u32 value) {
    put16(bytes, offset, value);
    put16(bytes, offset + 2, value >> 16);
}

inline constexpr Bytes data = [] {
    Bytes b{};
    const auto entry = [&](u32 at, u32 key, u32 target) {
        put32(b, at, key);
        put32(b, at + 4, target);
    };
    put16(b, 14, 2);
    entry(0x10, 1, 0x80000020);
    entry(0x18, 12, 0x80000038);
    for (const u32 at : {0x20u, 0x38u, 0x50u, 0x68u}) put16(b, at + 14, 1);
    entry(0x30, image, 0x80000050);
    entry(0x48, group, 0x80000068);
    entry(0x60, language, 0x80);
    entry(0x78, language, 0x90);
    put32(b, 0x80, directory.rva + image_at);
    put32(b, 0x84, image_size);
    put32(b, 0x90, directory.rva + group_at);
    put32(b, 0x94, 20);

    put16(b, group_at + 2, 2);
    put16(b, group_at + 4, 1);
    put16(b, group_at + 6, width);
    put16(b, group_at + 8, 2 * height);
    put16(b, group_at + 10, 1);
    put16(b, group_at + 12, 1);
    put32(b, group_at + 14, image_size);
    put16(b, group_at + 18, image);

    put16(b, image_at, 2);
    put16(b, image_at + 2, 3);
    put32(b, image_at + 4, 40);
    put32(b, image_at + 8, width);
    put32(b, image_at + 12, 2 * height);
    put16(b, image_at + 16, 1);
    put16(b, image_at + 18, 1);
    put32(b, image_at + 24, plane_bytes);
    put32(b, image_at + 36, 2);
    put32(b, image_at + 40, 2);
    put32(b, image_at + 48, 0x00ffffff);
    return b;
}();

inline void map(GuestMemory& ram, Site site, const Bytes& bytes = data,
                GuestMemory::Rights tail = GuestMemory::Rights::read, u32 limit = GuestMemory::page_size) {
    constexpr auto page = GuestMemory::page_size;
    if (auto s = ram.map_page(site, base, GuestMemory::Rights::read, std::span{bytes}.first(page));
        s != Status::ok) throw s;
    if (auto s = ram.map_page(site, base + page, tail, std::span{bytes}.subspan(page), 0, limit);
        s != Status::ok) throw s;
}
} // namespace cursor_fixture
