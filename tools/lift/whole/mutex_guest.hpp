#pragma once

namespace whole::thread_value { class Issuer; }

#include "anon_mutex.hpp"
#include "guest_heap.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <variant>

namespace whole::mutex_guest {
using pcode::u32;

// A creation-only capability. Its one private receipt owns the semaphore
// state directly; there is no lookup by guest word or separate slot lifetime.
class Semaphore {
    friend class State;
    u32 word_;
    explicit Semaphore(anon_mutex::WordSpace& space) noexcept : word_(space.issue()) {}
public:
    u32 count{};
    u32 maximum{0x7fff};
    [[nodiscard]] u32 word() const noexcept { return word_; }
};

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

    friend class thread_value::Issuer; // shares the single established thread ID, never a handle lookup
    [[nodiscard]] bool accepts_thread(const Ram& ram, u32 id) const noexcept {
        return ready(ram) && id && (!thread_ || thread_ == id);
    }

    // The checked service supplies the sealed site triple and the established
    // guest thread. A refusal consumes no thread binding, receipt, watch or word.
    [[nodiscard]] std::optional<u32> create(Ram& ram, u32 thread, u32 pc, u32 save, u32 cell) noexcept {
        if (!can_create(ram, thread, pc, save, cell)) return std::nullopt;
        const bool first_mutex = !table_;
        if (first_mutex) table_.emplace(words_, thread);
        const auto issued = table_->create(thread, 0, 0, 0);
        const auto* handle = std::get_if<Table::Handle>(&issued);
        if (!handle) {
            if (first_mutex) table_.reset();
            return std::nullopt;
        }
        return commit(ram, thread, pc, save, cell, *handle);
    }

    [[nodiscard]] std::optional<u32> create_semaphore(Ram& ram, u32 thread, u32 pc, u32 save, u32 cell) noexcept {
        if (!can_create(ram, thread, pc, save, cell)) return std::nullopt;
        const Semaphore handle{words_};
        if (!handle.word()) return std::nullopt;
        return commit(ram, thread, pc, save, cell, handle);
    }

    [[nodiscard]] bool witnessed(const Ram& ram, u32 thread, u32 pc, u32 save, u32 cell) const noexcept {
        return witnessed_as<Table::Handle>(ram, thread, pc, save, cell);
    }

    [[nodiscard]] bool witnessed_semaphore(const Ram& ram, u32 thread, u32 pc, u32 save, u32 cell) const noexcept {
        return witnessed_as<Semaphore>(ram, thread, pc, save, cell);
    }

private:
    struct Receipt { u32 pc, save, cell; std::variant<Table::Handle, Semaphore> handle; };

    [[nodiscard]] bool can_create(Ram& ram, u32 thread, u32 pc, u32 save, u32 cell) const noexcept {
        if (!ready(ram) || !thread || (thread_ && thread_ != thread) || !pc || !save || !cell ||
            used_ == receipts_.size()) return false;
        for (std::size_t i = 0; i < used_; ++i) {
            const auto& r = receipts_[i];
            if (r.pc == pc || r.save == save || r.cell == cell) return false;
        }
        // The watch preflight also proves the read cannot fault on this RAM.
        if (!ram.can_watch_word(cell)) return false;
        u32 prior;
        return ram.load({pc, 6, pcode::Site::whole_instruction}, cell, prior) == pcode::Status::ok && !prior;
    }

    template<class Handle>
    [[nodiscard]] u32 commit(Ram& ram, u32 thread, u32 pc, u32 save, u32 cell, const Handle& handle) noexcept {
        static_assert(noexcept(receipts_[0] = Receipt{pc, save, cell, handle}));
        thread_ = thread;
        receipts_[used_++] = {pc, save, cell, handle};
        ram.watch_word(cell, save, handle.word());
        return handle.word();
    }

    template<class Handle>
    [[nodiscard]] bool witnessed_as(const Ram& ram, u32 thread, u32 pc, u32 save, u32 cell) const noexcept {
        if (!ready(ram) || thread_ != thread) return false;
        for (std::size_t i = 0; i < used_; ++i) {
            const auto& r = receipts_[i];
            if (r.pc == pc && r.save == save && r.cell == cell) {
                const auto* handle = std::get_if<Handle>(&r.handle);
                return handle && ram.witnessed_word(cell, save, handle->word());
            }
        }
        return false;
    }

    const Ram* const owner_;
    const std::uint64_t epoch_;
    WordSpace words_;
    u32 thread_{};
    std::optional<Table> table_;
    std::array<Receipt, Table::capacity> receipts_;
    std::size_t used_{};
};
} // namespace whole::mutex_guest
