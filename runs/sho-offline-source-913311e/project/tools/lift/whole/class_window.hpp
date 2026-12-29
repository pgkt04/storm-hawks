#pragma once

#include "cursor_resource.hpp"
#include "guest_memory.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <type_traits>
#include <utility>
#include <variant>

namespace pcode::integer { class Step; }
namespace whole { struct Client; class Frame; }

namespace whole::class_window {

using pcode::GuestMemory;
using pcode::Site;
using pcode::Status;
using pcode::u8;
using pcode::u16;
using pcode::u32;
using Cursors = cursor_resource::Table;

// Source identity only. No native address, guest transfer, resolver or callback.
enum class Procedure { supplied_window_procedure };
struct Definition {
    u32 style;
    Procedure procedure;
    u32 class_extra_bytes, window_extra_bytes;
    u32 module, icon;
    Cursors::Handle cursor;
    u32 background, menu;
    std::array<u8, 4> name; // Owned ANSI bytes, including the terminator; no retained guest pointer.
};

enum class Refusal {
    wrong_site, foreign_universe, wrong_frame, wrong_record, unsupported_fields,
    unproven_cursor, unsupported_name, already_registered, registration_pending, invalid_pending
};

class Registry;
class Atom {
    friend class Registry;
    const Registry* issuer_;
    u16 word_;
    Atom(const Registry& issuer, u16 word) noexcept : issuer_(&issuer), word_(word) {}
public:
    [[nodiscard]] u16 word() const noexcept { return word_; }
};
using Commit = std::variant<Refusal, Atom>;

// One nonmoving ledger per isolated Client, for its whole lifetime. Cursors is
// that Client's nonmoving cursor table; it outlives this ledger and its receipts.
// Do not restore/swap its RAM or replace the ledger. Pending tokens die first.
// Capacity one: exactly one local class key (module, ANSI "App") is admitted.
// No unregister/replacement, last-error model, host atom, HWND or dispatch API.
class Registry {
    const Cursors& cursors_;
    std::optional<Definition> slot_;
    bool reserved_ = false;
    // Private string-atom namespace. The atom is a slot index, not simulated
    // evidence about the system atom table; no receipt exists before insertion.
    static constexpr u16 slot_atom = 0xc000;
    static constexpr u32 module = 0x400000, group = 1002, procedure = 0x4012b0;
    static constexpr u32 name_va = 0x8a694c;
    static constexpr std::array<u8, 4> name_bytes{'A', 'p', 'p', 0};
    using Candidate = std::variant<Refusal, Status, Definition>;

    // A copied definition still borrows its cursor. A replacement RAM
    // snapshot invalidates that borrow even if every guest word is equal.
    [[nodiscard]] bool live(const Definition& d) const noexcept {
        return cursors_.owns(d.cursor, d.module, d.cursor.word());
    }

    [[nodiscard]] Candidate read_definition(GuestMemory& ram, Site site, u32 address,
                                             const Cursors::Handle& load_origin) const noexcept {
        if (!cursors_.bound_to(ram)) return Refusal::foreign_universe;
        // No host structure packing or native pointer size participates.
        std::array<u32, 10> d{};
        if (!address || address > UINT32_MAX - (10u * sizeof(u32) - 1)) return Refusal::wrong_record;
        for (u32 i = 0; i != d.size(); ++i)
            if (const auto s = ram.load(site, address + 4u*i, d[i]); s != Status::ok) return s;
        if (d[0] != 3 || d[1] != procedure || d[2] || d[3] || d[4] != module ||
            d[5] || d[7] || d[8]) return Refusal::unsupported_fields;
        if (d[9] != name_va) return Refusal::unsupported_name;
        // BOTH a load-issued, host-carried receipt and the actual hCursor field
        // are necessary. A lookalike numeric word cannot discover a receipt.
        if (load_origin.group() != group || !cursors_.owns(load_origin, d[4], d[6]))
            return Refusal::unproven_cursor;
        std::array<u8, 4> owned{};
        for (u32 i = 0; i != owned.size(); ++i)
            if (const auto s = ram.load(site, d[9] + i, owned[i]); s != Status::ok) return s;
        if (owned != name_bytes || !ram.is_read_only(name_va)) return Refusal::unsupported_name;
        if (slot_) return Refusal::already_registered;
        if (reserved_) return Refusal::registration_pending;
        return Definition{d[0], Procedure::supplied_window_procedure, d[2], d[3], d[4], d[5],
                          load_origin, d[7], d[8], owned};
    }

public:
    // A reservation is not a registered class. Losing a service step simply
    // destroys this token. Only one overlapping prepare can succeed per ledger.
    class Pending {
        friend class Registry;
        Registry* issuer_;
        Definition data_;
        Pending(Registry& r, const Definition& d) noexcept : issuer_(&r), data_(d) { r.reserved_ = true; }
    public:
        Pending(const Pending&) = delete;
        Pending& operator=(const Pending&) = delete;
        Pending(Pending&& other) noexcept
            : issuer_(std::exchange(other.issuer_, nullptr)), data_(other.data_) {}
        ~Pending() { if (issuer_) issuer_->reserved_ = false; }
        [[nodiscard]] u16 word() const noexcept { return issuer_ ? slot_atom : 0; }
    };
    using Preparation = std::variant<Refusal, Status, Pending>;
    // No allocation, external callback or fallible copy during publication.
    static_assert(std::is_nothrow_copy_constructible_v<Definition>);
    explicit Registry(const Cursors& cursors) noexcept : cursors_(cursors) {}
    Registry(Cursors&&) = delete;
    Registry(const Registry&) = delete;
    Registry& operator=(const Registry&) = delete;

    [[nodiscard]] const Definition* inspect(const Atom& receipt) const noexcept {
        return slot_ && receipt.issuer_ == this && receipt.word_ == slot_atom && live(*slot_) ? &*slot_ : nullptr;
    }

    // Metadata membership only; no lookup by a numeric word can mint a handle,
    // resolve a procedure or create a window. `spelling` includes the NUL.
    [[nodiscard]] bool contains_exact(u32 instance, std::span<const u8> spelling) const noexcept {
        if (!slot_ || slot_->module != instance || spelling.size() != slot_->name.size() || !live(*slot_)) return false;
        for (std::size_t i = 0; i != spelling.size(); ++i)
            if (spelling[i] != slot_->name[i]) return false;
        return true;
    }

    // Isolated registry operation on a RAM record only. No service/site grant,
    // GPR, shadow transition, host I/O or executable reference. The caller owns
    // the guest universe, the single ledger and the receipt's producer history.
    [[nodiscard]] Preparation prepare_record(GuestMemory& ram, Site audit, u32 address,
                                             const Cursors::Handle& load_origin) noexcept {
        const auto candidate = read_definition(ram, audit, address, load_origin);
        if (const auto* failure = std::get_if<Refusal>(&candidate)) return *failure;
        if (const auto* status = std::get_if<Status>(&candidate)) return *status;
        return Pending{*this, std::get<Definition>(candidate)};
    }

    // Call on the original ledger after the common service step retires, using
    // the same noncopied reservation that supplied AX. No second lookup or read.
    [[nodiscard]] Commit commit(Pending&& token) noexcept {
        if (token.issuer_ != this) return Refusal::invalid_pending;
        if (!live(token.data_)) return Refusal::foreign_universe;
        slot_.emplace(token.data_);
        token.issuer_ = nullptr;
        reserved_ = false;
        return Atom{*this, slot_atom};
    }

    // Dormant, direct-site adapter ONLY. Its caller must be a sealed emitter for
    // this instruction, carrying the receipt from the preceding successful
    // LoadCursorA in this WinMain, never entering at a fabricated continuation.
    // Refusals do not retire the call, fill registers, or commit a class.
    [[nodiscard]] Preparation prepare(Client& m, const Frame& f, const pcode::integer::Step& step,
                                      u32 owner, const Cursors::Handle& load_origin);
};

} // namespace whole::class_window
