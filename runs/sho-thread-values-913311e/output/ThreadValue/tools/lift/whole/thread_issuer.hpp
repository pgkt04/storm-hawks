#pragma once

#include "mutex_guest.hpp"

namespace whole {
struct Client;
class Frame;
inline void current_thread(Client&, Frame&);
}

namespace whole::thread_value {

// Defined NT x86 guest profile, not a sampled API result. Unlike a thread ID
// or an issued mutex word, these bits name no object in any lookup table.
enum class NtThreadWord : pcode::u32 { current = 0xfffffffeu };

class Issuer final {
    using Ram = pcode::GuestMemory;
    static constexpr pcode::u32 page = 0xfffff000u;
    static_assert(static_cast<pcode::u32>(NtThreadWord::current) / Ram::page_size == page / Ram::page_size);
    static_assert(Ram::mutex_band_end <= page &&
                  pcode::GuestHeap::base + pcode::GuestHeap::arena_bytes <= page);

    const Ram* const owner_;
    const std::uint64_t epoch_;

    friend void whole::current_thread(Client&, Frame&);
    // The shared single-thread binding outlives each value observation. Only
    // the checked call can establish it, after all fallible frame checks.
    [[nodiscard]] std::optional<NtThreadWord> current(const Ram& ram, mutex_guest::State& shared,
                                                     pcode::u32 id) const noexcept {
        if (!ready(ram) || !shared.accepts_thread(ram, id)) return std::nullopt;
        shared.thread_ = id;
        return NtThreadWord::current;
    }

public:
    // Trusted bootstrap, once per RAM. No mapping or reclamation on reads,
    // and no substitute word if even one byte of the label page is occupied.
    explicit Issuer(Ram& ram)
        : owner_(ram.reserve_page({0, 0, pcode::Site::whole_instruction}, page) == pcode::Status::ok
                     ? &ram : nullptr), epoch_(ram.snapshot_epoch()) {}
    Issuer(const Issuer&) = delete;
    Issuer& operator=(const Issuer&) = delete;

    [[nodiscard]] bool ready(const Ram& ram) const noexcept {
        return owner_ == &ram && epoch_ == ram.snapshot_epoch();
    }
};
} // namespace whole::thread_value
