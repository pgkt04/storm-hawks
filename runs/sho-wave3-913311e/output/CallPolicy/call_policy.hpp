#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

namespace pcode::integer {

using Word = std::uint64_t;

enum class CallKind { unknown, direct, indirect, external };
enum class CallStatus {
    unknown, ok, invalid_bounds, external, stack_bounds, depth_limit,
    budget_exhausted, empty_shadow, return_mismatch
};

struct CallEdge {
    Word site;
    Word target;
    Word resume;
};

struct [[nodiscard]] CallResult {
    CallStatus status;
    Word pc;
    Word esp;
};

// A transition checker, not a dispatcher. Inputs are pre-transfer guest values.
// The trusted immutable table must outlive this object and contain only vetted
// direct internal edges (including exact fallthroughs), never import thunks.
// Guest memory access and instruction decoding are outside this policy.
template<std::size_t MaxDepth>
class CallPolicy {
    struct Frame {
        Word resume;
        Word slot;
    };

    static constexpr Word address_end = Word{1} << 32;
    static constexpr Word slot_size = 4;
    Word text_begin_, text_end_, stack_begin_, stack_end_, budget_;
    std::span<const CallEdge> edges_;
    std::array<Frame, MaxDepth> frames_{};
    std::size_t depth_ = 0;

    constexpr bool valid_bounds() const noexcept {
        return text_begin_ < text_end_ && text_end_ <= address_end &&
               stack_begin_ < stack_end_ && stack_end_ <= address_end &&
               (stack_end_ <= text_begin_ || text_end_ <= stack_begin_);
    }

    constexpr bool in_text(Word address) const noexcept {
        return text_begin_ <= address && address < text_end_;
    }

    constexpr bool permitted(Word site, Word target, Word resume) const noexcept {
        for (const auto& edge : edges_) {
            if (edge.site == site && edge.target == target && edge.resume == resume)
                return true;
        }
        return false;
    }

    static constexpr CallResult deny(CallStatus status) noexcept {
        return {status, 0, 0};
    }

public:
    // Half-open byte intervals. ESP may equal stack_end if representable.
    constexpr CallPolicy(Word text_begin, Word text_end, Word stack_begin,
                         Word stack_end, Word budget, std::span<const CallEdge> edges) noexcept
        : text_begin_(text_begin), text_end_(text_end), stack_begin_(stack_begin),
          stack_end_(stack_end), budget_(budget), edges_(edges) {}

    constexpr std::size_t depth() const noexcept { return depth_; }
    constexpr Word remaining() const noexcept { return budget_; }

    constexpr CallResult call(CallKind kind, Word site, Word target,
                              Word resume, Word esp) noexcept {
        if (!valid_bounds()) return deny(CallStatus::invalid_bounds);
        if (budget_ == 0) return deny(CallStatus::budget_exhausted);
        if (kind == CallKind::external) return deny(CallStatus::external);
        if (kind != CallKind::direct) return deny(CallStatus::unknown);
        if (!in_text(target)) return deny(CallStatus::external);
        if (!in_text(site) || !in_text(resume) || resume <= site || resume - site > 15)
            return deny(CallStatus::unknown);
        if (depth_ == MaxDepth) return deny(CallStatus::depth_limit);
        const Word ceiling = depth_ ? frames_[depth_ - 1].slot : stack_end_;
        if (esp >= address_end || esp > ceiling || esp < stack_begin_ + slot_size)
            return deny(CallStatus::stack_bounds);
        if (!permitted(site, target, resume)) return deny(CallStatus::unknown);

        const Word slot = esp - slot_size;
        frames_[depth_++] = {resume, slot};
        --budget_;
        return {CallStatus::ok, target, slot};
    }

    // observed_resume is the separately checked guest dword at pre-RET ESP.
    // cleanup is the decoded unsigned RET immediate, in bytes, not words.
    constexpr CallResult ret(Word observed_resume, Word esp, Word cleanup = 0) noexcept {
        if (!valid_bounds()) return deny(CallStatus::invalid_bounds);
        if (budget_ == 0) return deny(CallStatus::budget_exhausted);
        if (depth_ == 0) return deny(CallStatus::empty_shadow);
        const auto& frame = frames_[depth_ - 1];
        if (esp < stack_begin_ || esp >= stack_end_ || stack_end_ - esp < slot_size)
            return deny(CallStatus::stack_bounds);
        if (esp != frame.slot || observed_resume != frame.resume)
            return deny(CallStatus::return_mismatch);
        if (cleanup > 0xffff) return deny(CallStatus::stack_bounds);
        const Word next = esp + slot_size + cleanup;
        const Word ceiling = depth_ > 1 ? frames_[depth_ - 2].slot : stack_end_;
        if (next > ceiling || next >= address_end) return deny(CallStatus::stack_bounds);

        --depth_;
        --budget_;
        return {CallStatus::ok, frame.resume, next};
    }
};

} // namespace pcode::integer
