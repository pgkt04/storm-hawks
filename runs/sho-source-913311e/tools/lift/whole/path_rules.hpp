#pragma once

#include "guest_heap.hpp"
#include "path_profile.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <span>
#include <string_view>

namespace whole::path_rules {
namespace detail {

// All offsets except `object` are relative to ESP immediately before FF 15.
// `object` names the caller's hidden result string, relative to this owner's
// entry ESP (its enclosing return slot). Neither object fields nor an allocator
// ABI are assumed. The actual c_str result must be ordinary defined guest RAM.
struct Parent { u32 owner, call, resume, object; };
inline constexpr std::array parents{
    Parent{0x403f70, 0x404085, 0x40408a, 0x50}, Parent{0x404e00, 0x404e56, 0x404e5b, 0x3c}
};
inline constexpr u32 capacity = 260, dst_offset = 0x74;
inline constexpr u32 extent = 3 * 4 + 0x164 + 4 * 4 + 2 * 4;
static_assert(extent == 0x188 && dst_offset + capacity == extent - 0x10);

inline u32 checked_source(const Frame& f, Client& m) {
    const auto p = f.stack_pointer();
    const auto depth = m.policy.depth();
    // Source is admitted only in a live heap allocation, above the guest
    // stack and command page. Include the caller word/hidden result argument.
    static_assert(command_page + GuestMemory::page_size <= GuestHeap::base);
    if (!depth || !m.policy.fits_service(p, extent) ||
        m.stack.end > command_page || std::uint64_t(m.stack.begin) + 4 > p ||
        std::uint64_t(p) + extent + 8 > m.stack.end)
        f.reject("canonical path requires the exact enclosing guest stack frame");
    const u32 entry = p + extent;
    const auto resume = f.get32(entry);
    const auto owner = m.callers[depth - 1];
    const auto parent = std::find_if(parents.begin(), parents.end(), [=](Parent it) {
        return it.owner == owner && it.resume == resume;
    });
    if (parent == parents.end() ||
        !m.policy.direct_frame(parent->call, 0x403570, resume, entry,
                               parent->object + 0x1c - sizeof(u32)) ||
        std::uint64_t(entry) + parent->object + 0x1c > m.stack.end)
        f.reject("canonical path requires a reviewed parent and its hidden result object");
    const Step regs(m, f.site.va, f.site.length); // observes guest registers; never retires
    const u32 object = entry + parent->object;
    if (f.get32(entry + 4) != object || regs.reg(24, 4) != object)
        f.reject("canonical path receiver is not the caller's result object");
    const u32 dest = f.arg(0), source = f.arg(1);
    if (!source || source != regs.reg(0, 4) || dest != p + dst_offset ||
        dest != regs.reg(4, 4) || p != regs.reg(esp, 4))
        f.reject("canonical path arguments do not match the c_str result and local output");
    return source;
}

// Only the actual composed spelling passed *after* slash replacement is in
// scope. PathCanonicalizeA is not a join-with-CWD API. In particular, folding
// a different drive/case, swapping separators or dropping a component before
// admission could turn a denied spelling into an authorized resource root.
inline std::span<const u8> collapse(std::span<u8, capacity> path, std::size_t n,
                                    const win_paths::ModulePrefix& profile) {
    const auto bytes = profile.module();
    const std::string_view module(reinterpret_cast<const char*>(bytes.data()), bytes.size() - 1);
    const auto file_sep = module.rfind('\\');
    const auto parent_sep = module.rfind('\\', file_sep - 1);
    // ModulePrefix has already proved the whole, drive-qualified module name.
    const auto base = module.substr(0, file_sep + 1);
    const std::string_view input(reinterpret_cast<const char*>(path.data()), n);
    constexpr std::string_view up = "..\\";
    if (!input.starts_with(base) || !input.substr(base.size()).starts_with(up))
        return {};
    const auto tail = base.size() + up.size();
    const auto root = input.substr(tail);
    if (root != "res" && root != "big_res_packed")
        return {};
    // Remove the final base component and the single parent component from
    // the actual guest bytes. Copy the input's own NUL; do not synthesize a
    // canned destination name or grant permission to open it.
    std::memmove(path.data() + parent_sep + 1, path.data() + tail, root.size() + 1);
    return path.first(parent_sep + 1 + root.size() + 1);
}

} // namespace detail

// One SHLWAPI!PathCanonicalizeA (stdcall two dwords). The translator must
// independently certify owner, FF15 slot, producers and branch/consumer.
inline void canonicalize(Frame& f, Client& m) {
    if (f.site.va != 0x403739 || f.site.length != 6 || f.site.op != Site::whole_instruction ||
        &f.ram != &m.ram || &f.environment != &m.environment)
        f.reject("canonical path outside the reviewed SHLWAPI guest boundary");
    const auto src = detail::checked_source(f, m);
    const auto dest = f.stack_pointer() + detail::dst_offset;
    const auto left = GuestHeap::storage_remaining(f.ram, src);
    if (!left) f.reject("canonical path source must be in a live disjoint guest allocation");
    const win_paths::ModulePrefix profile(f);
    std::array<u8, detail::capacity> path;
    const auto limit = std::min(left, detail::capacity);
    u32 n = 0;
    for (; n < limit; ++n) {
        path[n] = f.get8(src + n); // live-allocation bound precludes wrap/cross-origin reads
        if (path[n] == 0) break;
    }
    if (n == limit) f.reject("canonical path lacks a NUL within one allocation and MAX_PATH");
    const auto canonical = detail::collapse(path, n, profile);
    if (canonical.empty())
        f.reject("canonical path requires the logical module directory and an exact parent descriptor root");
    // The caller promises a complete writable MAX_PATH output, including on
    // partially mapped pages. A typed preflight changes no byte. No extra
    // writable local, cookie or parent slot is part of this probe.
    static_assert(detail::capacity % sizeof(u32) == 0);
    for (u32 i = 0; i < detail::capacity; i += sizeof(u32)) {
        const auto s = f.ram.check_word_store(f.site, dest + i);
        if (s != Status::ok) throw Fault{Stop::memory, f.site.va, s};
    }
    f.write(dest, canonical);
    f.set_result(!canonical.empty()); // BOOL from the completed transformation, never a substitute for it
}

} // namespace whole::path_rules
