#pragma once

#include "service.hpp"
#include "tls_layout.hpp"

#include <array>
#include <bit>
#include <cstddef>
#include <span>

namespace whole::core_crt {

// A guest call through an import slot and a data load from one are distinct operations.
enum class Form { cdecl_call, load_eax };
struct Use {
    u32 owner, pc, slot;
    u8 width;
    Form form;
    constexpr bool operator==(const Use&) const = default;
};
inline constexpr u32 initializer = 0x694ec8;
inline constexpr Use set_app{initializer, 0x694f2f, 0x8a451c, 6, Form::cdecl_call};
inline constexpr Use get_fmode{initializer, 0x694f49, 0x8a4520, 6, Form::cdecl_call};
inline constexpr Use get_commode{initializer, 0x694f57, 0x8a4524, 6, Form::cdecl_call};
inline constexpr Use load_adjust{initializer, 0x694f65, 0x8a4528, 5, Form::load_eax};
inline constexpr std::array uses{set_app, get_fmode, get_commode, load_adjust};

// Guest-private placement, not the addresses of any Windows CRT objects. Each
// getter names a separate writable dword. Initial mode contents are not a CRT
// default: the verified caller overwrites each dword before it reads either.
struct MutableWords { u32 app_type, fmode, commode; };
struct AdjustFdivWord { u32 value; }; // opaque data bits; not a function, flag policy, or host pointer
static_assert(sizeof(MutableWords) == 12 && offsetof(MutableWords, app_type) == 0 &&
              offsetof(MutableWords, fmode) == 4 && offsetof(MutableWords, commode) == 8);
static_assert(sizeof(AdjustFdivWord) == 4);
inline constexpr tls32::GuestVa modes_page{0x7ffd9000}, adjust_page{0x7ffd8000};
inline constexpr u32 app_cell = modes_page.value + offsetof(MutableWords, app_type);
inline constexpr u32 fmode_cell = modes_page.value + offsetof(MutableWords, fmode);
inline constexpr u32 commode_cell = modes_page.value + offsetof(MutableWords, commode);

// Check reservations even when a page has not yet been mapped. Actual maps
// still use map_page's no-replacement check. _acmdln shares command_page.
constexpr bool placement_ok(tls32::Range stack, std::span<const tls32::Range> extra = {}) {
    constexpr std::array ranges{tls32::page_range(modes_page), tls32::page_range(adjust_page)};
    static_assert(!tls32::overlaps(ranges[0], ranges[1]));
    if (!tls32::placement_ok(stack, {command_page}, ranges)) return false;
    for (const auto reserved : extra)
        if (!tls32::valid(reserved) || tls32::overlaps(ranges[0], reserved) ||
            tls32::overlaps(ranges[1], reserved)) return false;
    return true;
}

inline void mode_service(Frame& frame, Service service) {
    const auto use = service == Service::set_app ? set_app :
                     service == Service::get_fmode ? get_fmode : get_commode;
    if (frame.site.va != use.pc || frame.site.length != use.width)
        frame.reject("unreviewed CRT mode site");
    if (use == set_app) {
        const u32 type = frame.arg(0);
        if (type != 2) frame.reject("only the observed GUI app-type argument is supported");
        frame.put32(app_cell, type);
    } else {
        const auto address = use == get_fmode ? fmode_cell : commode_cell;
        if (frame.ram.check_word_store(frame.site, address) != Status::ok)
            frame.reject("CRT mode cell unavailable");
        frame.set_result(address);
    }
}

// Lifetime: one nonmoving Client, after map_image and stack initialization. No
// binding can be copied to another machine. No changes to the guest's real IAT.
class Bundle {
    Client& m;
    bool adjustment_bound = false;

    [[noreturn]] static void reject(u32 pc, const char* why) { throw Blocked{pc, "core CRT", why}; }
    static void memory(Site site, Status status) {
        if (status != Status::ok) throw Fault{Stop::memory, site.va, status};
    }
    // The pinned map_image keeps the IAT prefix inaccessible, not readable
    // zeroes. Check the loader's boundary once, before installing anything.
    // Rights are per page. A readable, nonwritable suffix proves this is a
    // real RO page rather than absent RAM or a write-only mapping. GuestMemory
    // admits one contiguous subrange per page: denial of the byte immediately
    // before that suffix proves the entire prefix is inaccessible.
    void check_iat(Site site) const {
        constexpr u32 suffix = 0x8a4a48; // independently pinned PE IAT end
        static_assert([] {
            for (auto use : uses) if (use.slot < 0x8a4000 || use.slot > suffix - 4) return false;
            return true;
        }());
        const auto require_denied = [&](Status status) {
            if (status == Status::ok) reject(site.va, "IAT is not a protected prefix of a read-only page");
            if (status != GuestMemory::denied) memory(site, status);
        };
        u32 suffix_word{};
        memory(site, m.ram.load(site, suffix, suffix_word)); // its value is immaterial
        require_denied(m.ram.check_word_store(site, suffix));
        u8 last{};
        require_denied(m.ram.load(site, suffix - 1, last));
    }

public:
    Bundle(Client& machine, tls32::Range stack, std::span<const tls32::Range> reserved = {}) : m(machine) {
        constexpr Site setup{initializer, 0, Site::whole_instruction};
        if (!placement_ok(stack, reserved)) reject(initializer, "guest CRT reservation collision");
        check_iat(setup);
        memory(setup, m.ram.map_page(setup, modes_page.value, GuestMemory::Rights::read_write,
                                     {}, 0, sizeof(MutableWords)));
    }
    Bundle(const Bundle&) = delete;
    Bundle& operator=(const Bundle&) = delete;

    // Separate one-shot input transaction, NOT part of cold setup. The client
    // provides no initial _adjust_fdiv value. Leave unbound for that image. A
    // trusted fixture with an independently supplied word can exercise the exact
    // ABI; mapped even when that word is zero. No arbitrary address parameter.
    void supply_adjust_fdiv(AdjustFdivWord input) {
        constexpr Site setup{load_adjust.pc, 0, Site::whole_instruction};
        if (adjustment_bound) reject(setup.va, "adjustment cell already supplied");
        const auto bytes = std::bit_cast<std::array<u8, sizeof(input)>>(input);
        memory(setup, m.ram.map_page(setup, adjust_page.value, GuestMemory::Rights::read, bytes, 0, sizeof(input)));
        adjustment_bound = true;
    }

    // Use is emitted only after the static owner/bytes/import/consumer checks.
    // This operation does not dispatch a callback or replay any adjacent code.
    void apply(Use use) const {
        if (use != set_app && use != get_fmode && use != get_commode && use != load_adjust)
            reject(use.pc, "unreviewed CRT site, owner, slot, width or operation");
        if (use.form == Form::load_eax) {
            Step step(m, use.pc, use.width);
            if (!adjustment_bound) reject(use.pc, "_adjust_fdiv value is not established by the client");
            step.put(0, 4, adjust_page.value); // data address, NOT its contents
            step.retire();
            return;
        }

        local_call(m, use.pc, use == set_app ? Service::set_app :
                             use == get_fmode ? Service::get_fmode : Service::get_commode);
    }
};
} // namespace whole::core_crt
