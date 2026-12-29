#pragma once

#include "guest_heap.hpp"
#include "path_profile.hpp"

#include <array>
#include <bit>
#include <concepts>
#include <cstdint>
#include <string_view>

namespace whole::module_attributes {
namespace detail {

// P is the pre-import ESP. The 36-byte output ends exactly at the SEH
// registration; neither that nor either return slot is available for output.
inline constexpr u32 output = 0x54, record = 9 * sizeof(u32);
inline constexpr u32 entry = 3 * 4 + 0x5c + 4 * 4 + 3 * 4;
inline constexpr u32 parent = entry + sizeof(u32);
inline constexpr u32 parent_extent = 3 * 4 + 0xb4 + 5 * 4 + 2 * 4;
static_assert(output + record == entry - 12 && entry == 0x84 && parent_extent == 0xdc);

inline void check_frame(const Frame& f, Client& m) {
    const auto p = f.stack_pointer();
    const auto depth = m.policy.depth();
    if (depth < 2 || p % 4 || m.stack.end > command_page || std::uint64_t(m.stack.begin) + 4 > p ||
        std::uint64_t(p) + parent + parent_extent + 4 + 0x1c > m.stack.end ||
        !m.policy.fits_service(p, entry) || m.callers[depth - 1] != 0x404190 ||
        m.callers[depth - 2] != 0x4046d0)
        f.reject("module probe outside the reviewed stack and owners");
    // This body is not installed in the common fused service boundary.
    // Verify its pending return slot independently, without publishing it.
    if (const auto s = f.ram.check_word_store(f.site, p - 4); s != Status::ok)
        throw Fault{Stop::memory, f.site.va, s};

    // The 404371 register call is NOT an approved edge. This observation can
    // succeed only with an independent exact shadow receipt, never from RAM
    // alone. Do not add a direct edge to stand in for a virtual call.
    const auto shadow = [&](u32 bytes) {
        return m.policy.direct_frame(0x404371, 0x419df0, 0x404373, p + entry, bytes);
    };
    const auto outer = p + parent;
    if (!shadow(parent_extent) || shadow(parent_extent + 1) ||
        f.get32(p + entry) != 0x404373 || f.get32(outer + parent_extent) != 0x404885 ||
        f.get32(exception_list_address) != p + output + record ||
        f.get32(p + output + record) != outer + parent_extent - 12 ||
        f.get32(p + entry - 4) != 2 || f.get8(outer + parent_extent - 4) != 5)
        f.reject("module probe requires the exact caller, returns and live stack locals");

    const Step regs(m, f.site.va, f.site.length);
    // PUSH EBP at 404360 is NOT an immediate zero. Check both the actual
    // optional argument and its register, as well as the adjacent &name.
    const u32 name = outer + 0x94;
    if (regs.reg(esp, 4) != p || regs.reg(20, 4) || f.get32(outer + 4) ||
        f.get32(outer) != name || regs.reg(28, 4) != name || !f.get32(name + 0x14) ||
        f.arg(0) != regs.reg(0, 4) || f.arg(1) || f.arg(2) != p + output)
        f.reject("module probe requires c_str, standard level, local output and null info");
    // With the diary off 620c10 supplies the fixed sink; 419d20 has stores
    // through it. Never assume a caller-selected sink is disjoint from P.
    if (f.get8(0xa67ba8) || regs.reg(24, 4) != 0xa67bb0)
        f.reject("module probe requires the inactive diary sink");

    // Saved EDI is the parent resource object. EBX now points four bytes
    // into its WinFileSystem. Check both live ranges before following fields.
    const u32 root = f.get32(p + 0x10);
    if (GuestHeap::storage_remaining(f.ram, root) < 0x40 || f.get32(0xa53f10) != root)
        f.reject("module probe requires the resource singleton");
    const u32 fs = f.get32(root + 0x0c);
    if (GuestHeap::storage_remaining(f.ram, fs) < 0x20 || regs.reg(12, 4) != fs + 4 ||
        f.get32(fs) != 0x8a7e74 || f.get32(0x8a7e78) != 0x419df0)
        f.reject("module probe requires the reviewed receiver and vtable slot");
}

inline void check_name(const Frame& f, const win_paths::ModulePrefix& prefix) {
    // Build the expected spelling from the validated *loader* directory.
    // Compare the guest spelling literally: no repair, basename or fallback.
    const auto bytes = prefix.module();
    const std::string_view module(reinterpret_cast<const char*>(bytes.data()), bytes.size() - 1);
    const auto dir = module.substr(0, module.rfind('\\') + 1);
    constexpr char leaf[] = "paths.xml";
    const u32 src = f.arg(0);
    static_assert(command_page + GuestMemory::page_size <= GuestHeap::base);
    if (GuestHeap::storage_remaining(f.ram, src) < dir.size() + sizeof(leaf))
        f.reject("module probe requires a single disjoint live path buffer");
    u32 cursor = src;
    for (char c : dir)
        if (f.get8(cursor++) != u8(c == '\\' ? '/' : c))
            f.reject("module probe directory mismatch");
    for (char c : leaf) // includes NUL
        if (f.get8(cursor++) != u8(c)) f.reject("module probe leaf mismatch");
}

} // namespace detail

// Dormant body only, not a service registration. Trusted build inputs are
// command_fixture::profile and the immutable array underlying the producer's
// vfs_bootstrap::module_paths_xml. Neither is a runtime guest-selected key.
template<command_guard::Profile Profile, auto& Module>
    requires std::same_as<decltype(Module), const std::array<u8, 281>&>
inline void query(Frame& f, Client& m) {
    if (f.site.va != 0x419ec4 || f.site.length != 6 || f.site.op != Site::whole_instruction ||
        &f.ram != &m.ram || &f.environment != &m.environment || f.has_result())
        f.reject("module probe outside its reviewed frame");
    if (m.environment.path_profile != Profile || m.module_paths.data() != Module.data() ||
        m.module_paths.size() != Module.size())
        f.reject("module probe requires the pinned build profile and catalog identity");
    detail::check_frame(f, m);
    detail::check_name(f, win_paths::ModulePrefix(f));

    // The immutable virtual file has READONLY alone, never NORMAL as well.
    // No disk attributes, times or size are asserted. A read anywhere in the
    // other eight dwords will fault until those exact bytes are redefined,
    // including through aliases, across nested calls and after stack reuse.
    constexpr u32 read_only = 0x01;
    constexpr auto field = std::bit_cast<std::array<u8, sizeof(u32)>>(read_only);
    const auto status = f.ram.store_partial(f.site, f.stack_pointer() + detail::output, field, detail::record);
    if (status != Status::ok) throw Fault{Stop::memory, f.site.va, status};
    f.set_result(status == Status::ok); // virtual BOOL success, no failure/last-error model
}

} // namespace whole::module_attributes
