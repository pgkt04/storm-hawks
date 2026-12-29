#pragma once

#include "anon_mutex.hpp"
#include "guest_heap.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <variant>

namespace whole::mutex_guest {
using pcode::u32;

// One nonmoving issuer for one RAM snapshot. RAM outlives the issuer and its
// band stays reserved even after destruction. No raw-word lookup or retirement.
class State {
    using Ram = pcode::GuestMemory;
    using Table = anon_mutex::Table;
    using WordSpace = anon_mutex::WordSpace;
    static_assert(WordSpace::band_begin == Ram::mutex_band_begin && WordSpace::band_end == Ram::mutex_band_end);
    // Only GuestHeap can insert pages outside the trusted setup path.
    static_assert(pcode::GuestHeap::base + pcode::GuestHeap::arena_bytes <= WordSpace::band_begin);

public:
    explicit State(Ram& ram) noexcept
        : owner_(ram.reserve_mutex_band() ? &ram : nullptr), epoch_(ram.snapshot_epoch()) {}
    State(const State&) = delete;
    State& operator=(const State&) = delete;

    [[nodiscard]] bool ready(const Ram& ram) const noexcept {
        return owner_ == &ram && epoch_ == ram.snapshot_epoch();
    }

    // The checked service supplies the sealed site triple and the established
    // guest thread. A refusal consumes no thread binding, receipt, watch or word.
    [[nodiscard]] std::optional<u32> create(Ram& ram, u32 thread, u32 pc, u32 save, u32 cell) noexcept {
        if (!ready(ram) || !thread || (thread_ && thread_ != thread) || !pc || !save || !cell ||
            used_ == receipts_.size()) return std::nullopt;
        for (std::size_t i = 0; i < used_; ++i) {
            const auto& r = receipts_[i];
            if (r.pc == pc || r.save == save || r.cell == cell) return std::nullopt;
        }
        // The watch preflight also proves the read cannot fault on this RAM.
        if (!ram.can_watch_word(cell)) return std::nullopt;
        u32 prior;
        if (ram.load({pc, 6, pcode::Site::whole_instruction}, cell, prior) != pcode::Status::ok || prior)
            return std::nullopt;

        if (!table_) table_.emplace(words_, thread);
        const auto issued = table_->create(thread, 0, 0, 0);
        const auto* handle = std::get_if<Table::Handle>(&issued);
        if (!handle) {
            if (!used_) table_.reset();
            return std::nullopt;
        }
        thread_ = thread;
        receipts_[used_++] = {pc, save, cell, *handle};
        ram.watch_word(cell, save, handle->word());
        return handle->word();
    }

    [[nodiscard]] bool witnessed(const Ram& ram, u32 thread, u32 pc, u32 save, u32 cell) const noexcept {
        if (!ready(ram) || thread_ != thread) return false;
        for (std::size_t i = 0; i < used_; ++i) {
            const auto& r = receipts_[i];
            if (r.pc == pc && r.save == save && r.cell == cell)
                return ram.witnessed_word(cell, save, r.handle.word());
        }
        return false;
    }

private:
    struct Receipt { u32 pc, save, cell; Table::Handle handle; };
    const Ram* const owner_;
    const std::uint64_t epoch_;
    WordSpace words_;
    u32 thread_{};
    std::optional<Table> table_;
    std::array<Receipt, Table::capacity> receipts_;
    std::size_t used_{};
};
} // namespace whole::mutex_guest
