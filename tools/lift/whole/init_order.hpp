#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace whole {

// Validates observations from ONE helper invocation. No memory reader, callback,
// transfer request, or authority to resume the guest is part of this interface.
class InitOrder {
public:
    using Word = std::uint32_t;
    enum class Kind { unknown, initterm_e, initterm };
    enum class Policy { unknown, trace_only, offline, unsupported };
    enum class Phase { slot, callback_return, helper_return, complete, rejected };
    enum class Error { none, denied, bad_profile, wrong_call, wrong_table, wrong_phase,
                       wrong_slot, wrong_resume, wrong_eax, slot_budget, callback_budget };

    struct Slot {
        Word va, entry; // entry == 0 is a real, observable table element
        constexpr bool operator==(const Slot&) const = default;
    };
    struct Call {
        Kind kind;
        Word site, begin, end, caller_resume; // x86 dword table, [begin,end)
        constexpr bool operator==(const Call&) const = default;
    };
    struct Profile {
        Call call;
        Word callback_resume; // independent trusted continuation, NOT the helper caller's resume
        Policy policy;
    };
    struct Limits {
        std::optional<std::size_t> slots;     // visits, including nulls
        std::optional<std::size_t> callbacks; // non-null visits
    };

    // Pass an independently trusted profile and ordered vector; do not derive either
    // from the observations being checked. Move the vector in to reuse its storage.
    // The table snapshot is compared in full, even if C will stop at its first slot.
    InitOrder(Profile profile, std::vector<Slot> manifest, Call observed_call,
              std::span<const Slot> snapshot, Limits limits = {}) noexcept
        : profile_(profile), slots_(std::move(manifest)), left_(limits) {
        error_ = validate(observed_call, snapshot);
        phase_ = error_ == Error::none ? next_phase() : Phase::rejected;
    }
    InitOrder(const InitOrder&) = delete;
    InitOrder& operator=(const InitOrder&) = delete;

    [[nodiscard]] Phase phase() const noexcept { return phase_; }
    [[nodiscard]] Error error() const noexcept { return error_; }

    // A null consumes just one slot. A non-null visit is not complete until resume().
    [[nodiscard]] bool visit(Slot seen) noexcept {
        if (phase_ != Phase::slot) return reject(Error::wrong_phase);
        if (seen != slots_[index_]) return reject(Error::wrong_slot);
        if (left_.slots && !*left_.slots) return reject(Error::slot_budget);
        if (seen.entry && left_.callbacks && !*left_.callbacks) return reject(Error::callback_budget);
        if (left_.slots) --*left_.slots;
        if (seen.entry) {
            if (left_.callbacks) --*left_.callbacks;
            phase_ = Phase::callback_return;
        } else {
            ++index_;
            phase_ = next_phase();
        }
        return true;
    }

    // Match the outstanding slot AND entry (targets can repeat) and its continuation.
    // EAX is an optional raw register sample: mandatory for C, unconstrained for void.
    [[nodiscard]] bool resume(Slot returned, Word at, std::optional<Word> eax) noexcept {
        if (phase_ != Phase::callback_return) return reject(Error::wrong_phase);
        if (returned != slots_[index_]) return reject(Error::wrong_slot);
        if (at != profile_.callback_resume) return reject(Error::wrong_resume);
        if (profile_.call.kind == Kind::initterm_e) {
            if (!eax) return reject(Error::wrong_eax);
            c_result_ = *eax;
        }
        ++index_;
        phase_ = c_result_ ? Phase::helper_return : next_phase();
        return true;
    }

    // Completion requires the outer resume and (for C) the exact 32-bit result,
    // not merely the zero/nonzero branch. An empty or all-successful C walk returns 0.
    [[nodiscard]] bool finish(Word at, std::optional<Word> eax) noexcept {
        if (phase_ != Phase::helper_return) return reject(Error::wrong_phase);
        if (at != profile_.call.caller_resume) return reject(Error::wrong_resume);
        if (profile_.call.kind == Kind::initterm_e && (!eax || *eax != c_result_))
            return reject(Error::wrong_eax);
        phase_ = Phase::complete;
        return true;
    }

private:
    // This pinned call is offline:crt.constructor_dispatch, even if mislabeled trace_only.
    static constexpr Word constructor_checkpoint = 0x00694da1;
    Profile profile_;
    std::vector<Slot> slots_;
    Limits left_;
    std::size_t index_ = 0;
    Word c_result_ = 0;
    Phase phase_;
    Error error_;

    Error validate(Call seen, std::span<const Slot> snapshot) const noexcept {
        const Call& call = profile_.call;
        if (profile_.policy != Policy::trace_only || call.site == constructor_checkpoint ||
            seen.site == constructor_checkpoint) return Error::denied;
        if ((call.kind != Kind::initterm_e && call.kind != Kind::initterm) || !call.site ||
            !call.caller_resume || call.begin > call.end || (call.begin | call.end) % 4 ||
            (call.end - call.begin) / 4 != slots_.size()) return Error::bad_profile;
        if (seen != call) return Error::wrong_call;
        if (snapshot.size() != slots_.size()) return Error::wrong_table;
        Word va = call.begin;
        for (std::size_t i = 0; i < slots_.size(); ++i, va += 4) {
            if (slots_[i].va != va || (slots_[i].entry && !profile_.callback_resume))
                return Error::bad_profile;
            if (slots_[i] != snapshot[i]) return Error::wrong_table;
        }
        return Error::none;
    }
    Phase next_phase() const noexcept { return index_ == slots_.size() ? Phase::helper_return : Phase::slot; }
    bool reject(Error why) noexcept {
        if (error_ == Error::none) error_ = why;
        phase_ = Phase::rejected;
        return false;
    }
};

} // namespace whole
