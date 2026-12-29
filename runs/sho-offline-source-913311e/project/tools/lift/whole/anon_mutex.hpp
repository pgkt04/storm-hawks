#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <variant>

namespace whole::mutex_guest { class Semaphore; }

namespace whole::anon_mutex {

using Word = std::uint32_t;
namespace detail { template<std::uint8_t DepthLimit> class Ledger; }

// One nonmoving issuer per isolated guest universe, retained across table replacement.
// Single writer by construction of the caller's execution context; never a host lock.
// All tables and provenance receipts must die before their issuer.
class WordSpace {
    template<std::uint8_t> friend class detail::Ledger;
    friend class whole::mutex_guest::Semaphore;
    Word issued_{};
    [[nodiscard]] Word issue() noexcept {
        return issued_ == lifetime_limit ? 0 : band_begin + 4u * ++issued_;
    }
public:
    static constexpr Word band_begin = 0xd4000000u, band_end = 0xd5000000u; // half-open
    static constexpr Word lifetime_limit = 4096; // offline bound, not a Windows limit
    static_assert(lifetime_limit < (band_end - band_begin) / 4u);

    WordSpace() = default;
    WordSpace(const WordSpace&) = delete;
    WordSpace& operator=(const WordSpace&) = delete;
};

enum class Refusal {
    unknown_thread, unsupported_create, no_slot, word_exhausted, bad_handle,
    unsupported_timeout, depth_limit, not_owned, still_owned
};
struct Acquired { static constexpr Word wait_object_0 = 0; };
// ReleaseMutex and CloseHandle guarantee nonzero on success, not an exact EAX.
// No conversion to a guest register value or invented failure/last-error code.
struct Nonzero {};

namespace detail {

// Only the Table alias below is the evidence-backed subset. Parametric depth
// lets synthetic tests exercise recursion without granting any re-entry site.
template<std::uint8_t DepthLimit>
class Ledger {
    static_assert(DepthLimit != 0);
public:
    static constexpr std::size_t capacity = 32;
    static constexpr Word infinite = 0xffffffffu;

    // Runtime metadata, NOT a guest struct. Only word() goes to the guest.
    // Keep this receipt with a proved handle origin; never recreate it by value
    // lookup on a raw guest argument. Copies are aliases, not new handles.
    class Handle {
        friend class Ledger;
        const WordSpace* space_{};
        Word word_{};
        std::uint32_t index_{};
        Handle(const WordSpace& space, Word word, std::uint32_t index) noexcept
            : space_(&space), word_(word), index_(index) {}
    public:
        Handle() noexcept = default;
        [[nodiscard]] Word word() const noexcept { return word_; }
    };
    using Create = std::variant<Refusal, Handle>;
    using Wait = std::variant<Refusal, Acquired>;
    using Update = std::variant<Refusal, Nonzero>;

    // Exactly one proven live guest thread, unchanged for this table's lifetime.
    // Thread identity is trusted context, not one of the guest ABI arguments.
    Ledger(WordSpace& space, Word thread) noexcept : space_(space), thread_(thread) {}
    Ledger(const Ledger&) = delete;
    Ledger& operator=(const Ledger&) = delete;

    [[nodiscard]] Create create(Word thread, Word attributes, Word initial_owner, Word name) noexcept {
        if (!same_thread(thread)) return Refusal::unknown_thread;
        if (attributes || initial_owner || name) return Refusal::unsupported_create;
        for (std::uint32_t i = 0; i != slots_.size(); ++i) {
            if (slots_[i].word) continue;
            const Word word = space_.issue();
            if (!word) return Refusal::word_exhausted;
            slots_[i] = {word, 0};
            return Handle{space_, word, i};
        }
        return Refusal::no_slot;
    }

    [[nodiscard]] Wait wait(Word thread, const Handle& origin, Word arg_handle, Word milliseconds) noexcept {
        if (!same_thread(thread)) return Refusal::unknown_thread;
        if (milliseconds != infinite) return Refusal::unsupported_timeout;
        auto* slot = active(origin, arg_handle);
        if (!slot) return Refusal::bad_handle;
        if (slot->depth == DepthLimit) return Refusal::depth_limit;
        ++slot->depth;
        return Acquired{};
    }

    [[nodiscard]] Update release(Word thread, const Handle& origin, Word arg_handle) noexcept {
        if (!same_thread(thread)) return Refusal::unknown_thread;
        auto* slot = active(origin, arg_handle);
        if (!slot) return Refusal::bad_handle;
        if (!slot->depth) return Refusal::not_owned;
        --slot->depth;
        return Nonzero{};
    }

    [[nodiscard]] Update close(Word thread, const Handle& origin, Word arg_handle) noexcept {
        if (!same_thread(thread)) return Refusal::unknown_thread;
        auto* slot = active(origin, arg_handle);
        if (!slot) return Refusal::bad_handle;
        if (slot->depth) return Refusal::still_owned;
        *slot = {};
        return Nonzero{};
    }

private:
    struct Slot { Word word{}; std::uint8_t depth{}; };
    WordSpace& space_;
    const Word thread_;
    std::array<Slot, capacity> slots_{};

    [[nodiscard]] bool same_thread(Word thread) const noexcept { return thread && thread == thread_; }
    [[nodiscard]] Slot* active(const Handle& h, Word arg) noexcept {
        if (h.space_ != &space_ || h.word_ != arg) return nullptr;
        auto& slot = slots_[h.index_]; // index comes only from a successful bounded create
        return slot.word == arg ? &slot : nullptr;
    }
};
} // namespace detail

// Current evidence supports immediate acquisition of an unowned mutex only.
// A second wait refuses before changing depth, even on the bound guest thread.
using Table = detail::Ledger<1>;

} // namespace whole::anon_mutex
