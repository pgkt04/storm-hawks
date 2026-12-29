#pragma once

#include "integer/machine.hpp"

namespace whole {
struct Client;
class Frame;

namespace vector_frame {

// Host bookkeeping only, never a guest pointer or a return permission. Only
// the retired, checked scalar-extent producer may mint a nonempty receipt.
class ScaledReceipt {
    using Machine = pcode::integer::Machine;
    using Word = pcode::integer::Word;
    using u32 = pcode::u32;
    const Machine* issuer_{};
    Word epoch_{}, steps_{}, calls_{};
    std::size_t depth_{};
    u32 q_{}, origin_{}, bytes_{};

    friend ScaledReceipt retired_allocation(const Client&, const Frame&) noexcept;
    ScaledReceipt(const Machine& m, u32 q, u32 origin, u32 bytes) noexcept
        : issuer_(&m), epoch_(m.ram.snapshot_epoch()), steps_(m.remaining), calls_(m.policy.remaining()),
          depth_(m.policy.depth()), q_(q), origin_(origin), bytes_(bytes) {}

public:
    ScaledReceipt() = default;
    [[nodiscard]] bool matches(const Machine& m, u32 p, u32 origin, u32 bytes) const noexcept {
        // Sealed normal path: three allocator epilogue rows, nine parent
        // rows through its next direct CALL, thirteen forward-wrapper rows
        // through the last PUSH. The RET and CALL are the only policy debits.
        return issuer_ == &m && m.ram.snapshot_epoch() == epoch_ &&
               steps_ >= 25 && m.remaining == steps_ - 25 &&
               calls_ >= 2 && m.policy.remaining() == calls_ - 2 && m.policy.depth() == depth_ &&
               Word{p} + 8 == q_ && origin_ == origin && bytes_ == bytes;
    }
};

} // namespace vector_frame
} // namespace whole
