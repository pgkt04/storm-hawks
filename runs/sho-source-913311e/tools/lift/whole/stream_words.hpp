#pragma once

#include "bootstrap_files.hpp"

#include <array>
#include <atomic>
#include <variant>

namespace whole {

// Guest words for the immutable module paths.xml stream. Not a service, an import
// contract or a FILE layout: a caller must prove the call frame and ABI first, and
// every arm other than a number, word or monostate is a stop, never a guest result.
//
// Each table permanently reserves one page of its client's RAM. A word lies in that
// page, where every access is denied and no later mapping can be placed. Pages are
// not shared by tables, nor words by streams, so a retired word stays dead after
// close, table reconstruction or restoring a RAM snapshot.
class StreamWords {
    using u32 = pcode::u32;
    using Status = pcode::Status;
    using Site = pcode::Site;
    using Ram = pcode::GuestMemory;
    using Handle = BootstrapFiles::Handle;

public:
    using Refusal = BootstrapFiles::Refusal;
    using Open = std::variant<Refusal, VfsError, Status, u32>;
    using Number = BootstrapFiles::Number;
    using Update = BootstrapFiles::Update;

    // Above the 2 GiB user space of the pinned image (no LARGE_ADDRESS_AWARE).
    static constexpr u32 window_begin = 0x90000000, window_pages = 4096;
    // A FILE-sized span at any word stays inside the reserved page.
    static constexpr u32 stride = 4, file_bytes = 32;
    static constexpr u32 word_budget = (Ram::page_size - file_bytes) / stride + 1;
    // fopen passes no length. The backend compares every byte and the NUL.
    static constexpr u32 name_bytes = sizeof("C:/Storm Hawks Sky Race/dev/game/paths.xml") - 1;

    // Trusted setup, once per client. The RAM, payload and catalog must outlive the
    // table. RAM must not be replaced by a snapshot older than this reservation.
    StreamWords(Ram& ram, VfsReader::Payload module_paths, const VfsReader& resources)
        : files_(ram, module_paths, resources) {
        const auto page = issue_page();
        if (!page) return;
        constexpr Site setup{0, 0, Site::whole_instruction};
        if (const auto status = ram.reserve_page(setup, page); status != Status::ok) {
            unavailable_ = status;
            return;
        }
        next_ = page;
        end_ = page + word_budget * stride;
    }
    StreamWords(Ram&, VfsReader::Payload, const VfsReader&&) = delete;
    StreamWords(const StreamWords&) = delete;
    StreamWords& operator=(const StreamWords&) = delete;

    // A refused open consumes neither a word nor a slot.
    [[nodiscard]] Open open(Site site, u32 name, u32 mode) noexcept {
        if (next_ == end_) return unavailable_;
        auto* slot = find(0);
        if (!slot) return Refusal::full;
        const auto result = files_.open(site, BootstrapFiles::Scope::module, name, name_bytes, mode);
        if (const auto* refusal = std::get_if<Refusal>(&result)) return *refusal;
        if (const auto* error = std::get_if<VfsError>(&result)) return *error;
        if (const auto* fault = std::get_if<Status>(&result)) return *fault;
        *slot = {next_, std::get<Handle>(result)};
        next_ += stride;
        return slot->word;
    }

    [[nodiscard]] Update seek(u32 word, u32 offset, u32 whence) noexcept {
        const auto* slot = active(word);
        if (!slot) return Refusal::bad_handle;
        return files_.seek(slot->handle, offset, whence);
    }

    [[nodiscard]] Number tell(u32 word) noexcept {
        const auto* slot = active(word);
        if (!slot) return Refusal::bad_handle;
        return files_.tell(slot->handle);
    }

    // One whole-file element from position zero, or no guest store and no advance.
    [[nodiscard]] Number read(Site site, u32 destination, u32 width, u32 count, u32 word) noexcept {
        const auto* slot = active(word);
        if (!slot) return Refusal::bad_handle;
        return files_.read(site, destination, width, count, slot->handle);
    }

    [[nodiscard]] Update close(u32 word) noexcept {
        auto* slot = active(word);
        if (!slot) return Refusal::bad_handle;
        const auto handle = slot->handle;
        *slot = {};
        return files_.close(handle);
    }

private:
    struct Slot {
        u32 word{};
        Handle handle{};
    };

    BootstrapFiles files_;
    Open unavailable_{Refusal::exhausted};
    u32 next_{}, end_{};
    std::array<Slot, BootstrapFiles::capacity> slots_{};

    // Zero after the last page. A failed reservation still uses up its page.
    static u32 issue_page() noexcept {
        static std::atomic<u32> used{0};
        auto index = used.load(std::memory_order_relaxed);
        while (index != window_pages) {
            if (used.compare_exchange_weak(index, index + 1, std::memory_order_relaxed))
                return window_begin + index * Ram::page_size;
        }
        return 0;
    }

    Slot* find(u32 word) noexcept {
        for (auto& slot : slots_) if (slot.word == word) return &slot;
        return nullptr;
    }
    Slot* active(u32 word) noexcept { return word ? find(word) : nullptr; }
};

}  // namespace whole
