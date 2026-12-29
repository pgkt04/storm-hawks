#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include "whole/return_frame.hpp"

namespace pcode::integer {

using Word = std::uint64_t;

enum class CallKind { unknown, direct, indirect, external };
enum class CallStatus {
    unknown, ok, invalid_bounds, external, stack_bounds, depth_limit,
    budget_exhausted, empty_shadow, return_mismatch
};

enum class FrameAction { ordinary, open, close };
struct CallEdge {
    Word site;
    Word target;
    Word resume;
    FrameAction action = FrameAction::ordinary;
    Word locals = 0;
    Word return_site = 0;
    Word partner = 0;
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
public:
    // One observer may retain one ordinary return across nested direct calls. This
    // receipt is host bookkeeping, never a guest word or a control-flow address.
    class ReturnHold {
        friend class CallPolicy;
        const CallPolicy* policy_ = nullptr;
        std::size_t depth_ = 0;
        Word stamp_ = 0;
        constexpr ReturnHold(const CallPolicy* policy, std::size_t depth, Word stamp) noexcept
            : policy_(policy), depth_(depth), stamp_(stamp) {}
    public:
        constexpr ReturnHold() noexcept = default;
        constexpr std::size_t depth() const noexcept { return depth_; }
    };

private:
    struct Frame {
        Word resume;
        Word slot;
        const CallEdge* edge;
    };

    static constexpr Word address_end = Word{1} << 32;
    static constexpr Word slot_size = 4;
    Word text_begin_, text_end_, stack_begin_, stack_end_, budget_;
    std::span<const CallEdge> edges_;
    bool ordered_;
    std::array<Frame, MaxDepth> frames_{};
    std::array<const CallEdge*, MaxDepth + 1> paired_{};
    std::size_t depth_ = 0, held_depth_ = 0;
    Word held_stamp_ = 0;

    constexpr bool valid_bounds() const noexcept {
        return text_begin_ < text_end_ && text_end_ <= address_end &&
               stack_begin_ < stack_end_ && stack_end_ <= address_end &&
               (stack_end_ <= text_begin_ || text_end_ <= stack_begin_);
    }

    constexpr bool in_text(Word address) const noexcept {
        return text_begin_ <= address && address < text_end_;
    }

    constexpr const CallEdge* permitted(Word site, Word target, Word resume) const noexcept {
        auto it = edges_.begin();
        if (ordered_)
            it = std::lower_bound(it, edges_.end(), site, [](const CallEdge& edge, Word va) {
                return edge.site < va;
            });
        for (; it != edges_.end(); ++it) {
            if (ordered_ && it->site != site) break;
            if (it->site == site && it->target == target && it->resume == resume) return &*it;
        }
        return nullptr;
    }

    // The caller's own return slot, or the stack end at depth zero.
    constexpr Word enclosing(std::size_t level) const noexcept {
        return level ? frames_[level - 1].slot : stack_end_;
    }

    // Highest ESP admitted at a level. While a frame is open, everything above the depth its open
    // helper left holds saved registers, the exception record and locals, not free stack.
    constexpr Word ceiling(std::size_t level) const noexcept {
        const auto* open = paired_[level];
        return open ? enclosing(level) - whole::return_frame::base_to_close - open->locals : enclosing(level);
    }

    static constexpr CallResult deny(CallStatus status) noexcept {
        return {status, 0, 0};
    }

public:
    // Half-open byte intervals. ESP may equal stack_end if representable.
    constexpr CallPolicy(Word text_begin, Word text_end, Word stack_begin,
                         Word stack_end, Word budget, std::span<const CallEdge> edges) noexcept
        : text_begin_(text_begin), text_end_(text_end), stack_begin_(stack_begin),
          stack_end_(stack_end), budget_(budget), edges_(edges),
          ordered_(std::is_sorted(edges.begin(), edges.end(), [](const CallEdge& a, const CallEdge& b) {
              return a.site < b.site;
          })) {}

    constexpr std::size_t depth() const noexcept { return depth_; }
    [[nodiscard]] constexpr bool has_return_hold() const noexcept { return held_depth_ != 0; }

    // Level 1 is the oldest live frame. Observe only the protected record,
    // never a guest-supplied return word. Helper and held frames are not callers.
    [[nodiscard]] constexpr bool ancestor_frame(std::size_t level, Word site, Word target, Word resume,
                                                Word slot, Word caller_bytes = 0) const noexcept {
        if (!level || level > depth_ || paired_[level] || held_depth_ == level) return false;
        const auto& frame = frames_[level - 1];
        const auto& edge = *frame.edge;
        // An ordinary CALL admits the complete return slot below its parent's
        // ceiling. Arguments cannot cross that ceiling into saved SEH data.
        return edge.action == FrameAction::ordinary && edge.site == site && edge.target == target &&
               edge.resume == resume && frame.resume == resume && frame.slot == slot &&
               caller_bytes <= ceiling(level - 1) - frame.slot - slot_size;
    }

    [[nodiscard]] constexpr bool direct_frame(Word site, Word target, Word resume, Word slot,
                                              Word caller_bytes = 0) const noexcept {
        return ancestor_frame(depth_, site, target, resume, slot, caller_bytes);
    }

    [[nodiscard]] constexpr ReturnHold hold_return() noexcept {
        if (!depth_ || held_depth_ || paired_[depth_] || frames_[depth_ - 1].edge->action != FrameAction::ordinary)
            return {};
        // Budget strictly decreases on every successful call and return. Reusing a
        // depth, edge, slot and resume therefore cannot revive an old receipt.
        held_depth_ = depth_;
        held_stamp_ = budget_;
        return {this, held_depth_, held_stamp_};
    }
    constexpr bool holds(ReturnHold h) const noexcept {
        return h.policy_ == this && held_depth_ && held_depth_ == h.depth_ && held_stamp_ == h.stamp_;
    }
    constexpr bool balanced_hold(ReturnHold h) const noexcept {
        return holds(h) && depth_ == held_depth_ && !paired_[depth_];
    }

    constexpr bool fits_service(Word pointer, Word args) const noexcept {
        const Word top = ceiling(depth_);
        return valid_bounds() && pointer >= stack_begin_ + slot_size && pointer < address_end &&
               pointer <= top && args <= top - pointer && args < address_end - pointer;
    }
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
        if (esp >= address_end || esp > ceiling(depth_) || esp < stack_begin_ + slot_size)
            return deny(CallStatus::stack_bounds);
        const auto* edge = permitted(site, target, resume);
        if (!edge) return deny(CallStatus::unknown);
        const Word slot = esp - slot_size;
        Word expected = slot;
        if (edge->action != FrameAction::ordinary) {
            namespace frame = whole::return_frame;
            if (!in_text(edge->return_site) || !in_text(edge->partner)) return deny(CallStatus::unknown);
            const frame::Stack stack{stack_begin_, stack_end_};
            const frame::Frame data{enclosing(depth_), slot, edge->locals};
            const auto* open = paired_[depth_];
            const bool opening = edge->action == FrameAction::open;
            if (opening ? open != nullptr : (!open || open->partner != site || open->site != edge->partner ||
                                             open->locals != edge->locals || edge->action != FrameAction::close))
                return deny(CallStatus::return_mismatch);
            const auto plan = opening ? frame::plan_open(stack, data) : frame::plan_close(stack, data);
            if (plan.verdict != frame::Verdict::ok) return deny(CallStatus::stack_bounds);
            expected = plan.return_slot;
        }
        // The CALL always pushes at the architectural slot. For the two proven
        // frame helpers the RET must use the separately predicted slot, not either.
        frames_[depth_++] = {resume, expected, edge};
        paired_[depth_] = nullptr;
        --budget_;
        return {CallStatus::ok, target, slot};
    }

    // observed_resume is the separately checked guest dword at pre-RET ESP.
    // cleanup is the decoded unsigned RET immediate, in bytes, not words.
    constexpr CallResult ret(Word observed_resume, Word esp, Word cleanup = 0, Word site = 0,
                             ReturnHold release = {}) noexcept {
        if (!valid_bounds()) return deny(CallStatus::invalid_bounds);
        if (budget_ == 0) return deny(CallStatus::budget_exhausted);
        if (depth_ == 0) return deny(CallStatus::empty_shadow);
        if (depth_ == held_depth_ ? !holds(release) : release.depth() != 0)
            return deny(CallStatus::return_mismatch);
        const auto& frame = frames_[depth_ - 1];
        if (esp < stack_begin_ || esp >= stack_end_ || stack_end_ - esp < slot_size)
            return deny(CallStatus::stack_bounds);
        if (esp != frame.slot || observed_resume != frame.resume || paired_[depth_])
            return deny(CallStatus::return_mismatch);
        if (frame.edge->action != FrameAction::ordinary && (site != frame.edge->return_site || cleanup != 0))
            return deny(CallStatus::return_mismatch);
        if (cleanup > 0xffff) return deny(CallStatus::stack_bounds);
        const Word next = esp + slot_size + cleanup;
        // Only the close helper may release the open region.
        const Word top = frame.edge->action == FrameAction::close ? enclosing(depth_ - 1) : ceiling(depth_ - 1);
        if (next > top || next >= address_end) return deny(CallStatus::stack_bounds);

        if (release.depth()) held_depth_ = 0;
        --depth_;
        if (frame.edge->action == FrameAction::open) paired_[depth_] = frame.edge;
        if (frame.edge->action == FrameAction::close) paired_[depth_] = nullptr;
        --budget_;
        return {CallStatus::ok, frame.resume, next};
    }
};

} // namespace pcode::integer
