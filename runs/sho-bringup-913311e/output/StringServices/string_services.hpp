#pragma once

#include "service.hpp"

#include <algorithm>
#include <array>
#include <bitset>
#include <cstring>
#include <limits>
#include <memory>
#include <span>

namespace whole {
namespace string_detail {

// Offline service limits, not CRT limits. Larger requests are refused.
inline constexpr u32 string_limit = 1u << 20;     // bytes before the terminator or token end
inline constexpr u32 transfer_limit = 64u << 20;  // bytes in one copy or fill
inline constexpr u32 inline_transfer = 512;       // larger staging buffers use the heap
inline constexpr u32 last_address = std::numeric_limits<u32>::max();

inline u8 string_byte(const Frame& frame, u32 start, u32 offset) {
    if (offset > string_limit) frame.reject("string exceeds service limit");
    if (offset > last_address - start) frame.reject("string wraps guest address space");
    return frame.get8(start + offset);
}

inline u32 length(const Frame& frame, u32 string) {
    u32 count = 0;
    while (string_byte(frame, string, count) != 0) ++count;
    return count;
}

// Unsigned byte order. The result is normalized to -1, 0 or 1.
inline u32 compare(const Frame& frame, u32 left, u32 right) {
    for (u32 offset = 0;; ++offset) {
        const u8 a = string_byte(frame, left, offset);
        const u8 b = string_byte(frame, right, offset);
        if (a != b) return a < b ? static_cast<u32>(-1) : 1u;
        if (a == 0) return 0;
    }
}

// Byte tokenization without locale or multibyte rules. The terminator write is
// the only RAM effect and the last operation that can refuse.
inline u32 token(Frame& frame) {
    const u32 supplied = frame.arg(0);
    const u32 delimiters = frame.arg(1);
    std::bitset<256> separators;
    for (u32 offset = 0; const u8 byte = string_byte(frame, delimiters, offset); ++offset)
        separators.set(byte);

    const u32 start = supplied != 0 ? supplied : frame.environment.token_cursor;
    if (start == 0) frame.reject("strtok continuation without a saved string");

    // NUL is never a separator, so both scans stop at the string terminator.
    u32 first = 0;
    u8 byte = string_byte(frame, start, first);
    while (separators[byte]) byte = string_byte(frame, start, ++first);
    u32 end = first;
    while (byte != 0 && !separators[byte]) byte = string_byte(frame, start, ++end);

    u32 next = start + end;
    if (byte != 0) {
        constexpr std::array<u8, 1> terminator{};
        frame.write(next, terminator);
        ++next;
    }
    frame.environment.token_cursor = next;
    return end == first ? 0 : start + first;
}

// Stage all bytes, then publish them through one atomically validated write.
template <class Fill>
void commit(const Frame& frame, u32 destination, u32 size, Fill fill) {
    if (size == 0) return;
    if (size > transfer_limit) frame.reject("memory transfer exceeds service limit");
    std::array<u8, inline_transfer> local;
    std::unique_ptr<u8[]> heap;
    u8* staging = local.data();
    if (size > inline_transfer) {
        heap = std::make_unique_for_overwrite<u8[]>(size);
        staging = heap.get();
    }
    const std::span<u8> bytes(staging, size);
    fill(bytes);
    frame.write(destination, bytes);
}

inline u32 move_bytes(const Frame& frame) {
    const u32 destination = frame.arg(0);
    const u32 source = frame.arg(1);
    const u32 size = frame.arg(2);
    commit(frame, destination, size, [&](std::span<u8> bytes) {
        if (size - 1 > last_address - source) frame.reject("memory source wraps guest address space");
        constexpr u32 word_size = sizeof(u32);
        u32 offset = 0;
        for (; size - offset >= word_size; offset += word_size) {
            const u32 word = frame.get32(source + offset);
            std::memcpy(bytes.data() + offset, &word, word_size);
        }
        for (; offset < size; ++offset) bytes[offset] = frame.get8(source + offset);
    });
    return destination;
}

// C leaves overlapping memcpy undefined. An exact self-copy has only one outcome.
inline void require_copyable(const Frame& frame) {
    const auto [low, high] = std::minmax({frame.arg(0), frame.arg(1)});
    const u32 distance = high - low;
    if (distance != 0 && distance < frame.arg(2)) frame.reject("memcpy ranges partially overlap");
}

inline u32 fill_bytes(const Frame& frame) {
    const u32 destination = frame.arg(0);
    const u8 value = static_cast<u8>(frame.arg(1));
    commit(frame, destination, frame.arg(2),
           [value](std::span<u8> bytes) { std::ranges::fill(bytes, value); });
    return destination;
}

}  // namespace string_detail

// All six services are cdecl: the guest caller removes the arguments.
inline void string_service(Frame& frame, Service service) {
    switch (service) {
    case Service::string_length:
        frame.set_result(string_detail::length(frame, frame.arg(0)));
        return;
    case Service::string_compare:
        frame.set_result(string_detail::compare(frame, frame.arg(0), frame.arg(1)));
        return;
    case Service::string_token:
        frame.set_result(string_detail::token(frame));
        return;
    case Service::memory_copy:
        string_detail::require_copyable(frame);
        frame.set_result(string_detail::move_bytes(frame));
        return;
    case Service::memory_move:
        frame.set_result(string_detail::move_bytes(frame));
        return;
    case Service::memory_set:
        frame.set_result(string_detail::fill_bytes(frame));
        return;
    default:
        frame.reject("not a string service");
    }
}

}  // namespace whole
