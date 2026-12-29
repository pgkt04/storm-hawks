#pragma once
#include "pcode_runtime.hpp"

namespace pcode {

// Exception/control ledger, not an x87 instruction or value implementation.
// Nothing is initialized as a guest snapshot until restore() succeeds.
class FpStatus {
public:
    enum class Rounding : u8 { nearest_even, down, up, toward_zero };
    enum class OperandException : u8 { invalid = 1, denormal = 2, zero_divide = 4 };
    // C3/C2/C0 encodings in their FSW positions; every one has C1=0.
    enum class Comparison : u16 { greater = 0, less = 0x0100, equal = 0x4000, unordered = 0x4500 };
    static constexpr u16 conditions = 0x4700;  // FSW positions of C0, C1, C2 and C3
    static constexpr Status bad_control = static_cast<Status>(0x240);
    static constexpr Status bad_status = static_cast<Status>(0x241);
    static constexpr Status bad_phase = static_cast<Status>(0x242);
    static constexpr Status pending_exception = static_cast<Status>(0x243);
    static constexpr Status result_suppressed = static_cast<Status>(0x244);
    static constexpr Status unsupported = static_cast<Status>(0x245);
    static constexpr Status unknown_condition = static_cast<Status>(0x246);

    // Canonical modern control word only: bit 6 set, bit 7 clear,
    // reserved PC=01 rejected; legacy infinity control and high bits refused.
    static constexpr bool valid_control(u16 cw) noexcept {
        return (cw & 0xf0c0u) == 0x0040u && (cw & 0x0300u) != 0x0100u;
    }
    static constexpr u8 unmasked(u16 cw, u16 sw) noexcept {
        return static_cast<u8>(sw & ~cw & 0x003fu);
    }
    static constexpr bool valid_snapshot(u16 cw, u16 sw) noexcept {
        return valid_control(cw) && (!(sw & 0x40u) || (sw & 1u)) &&
               (sw & 0x8080u) == (unmasked(cw, sw) ? 0x8080u : 0u);
    }
    // known names the condition bits whose value in sw is meaningful. The others
    // are kept as backing storage only; a caller must claim knowledge explicitly.
    [[nodiscard]] constexpr Status restore(u16 cw, u16 sw, u16 known = 0) noexcept {
        if (active()) return bad_phase;
        if (!valid_control(cw)) return bad_control;
        if (!valid_snapshot(cw, sw) || (known & ~conditions)) return bad_status;
        cw_ = cw; sw_ = sw; known_ = known; phase_ = Phase::idle;
        return Status::ok;
    }
    // Replace controls in an idle ledger; not an emulation of FLDCW's wait.
    // A control load leaves all four condition bits undefined.
    [[nodiscard]] constexpr Status set_control(u16 cw) noexcept {
        if (phase_ != Phase::idle) return bad_phase;
        if (!valid_control(cw)) return bad_control;
        cw_ = cw; sw_ = summarize(sw_); known_ = 0;
        return Status::ok;
    }
    constexpr bool initialized() const noexcept { return phase_ != Phase::empty; }
    constexpr bool active() const noexcept { return initialized() && phase_ != Phase::idle; }
    constexpr u16 control() const noexcept { return cw_; }
    // Raw backing word. Only the condition bits in known_conditions() have a value.
    constexpr u16 status() const noexcept { return sw_; }
    constexpr u16 known_conditions() const noexcept { return known_; }
    constexpr void forget_conditions() noexcept { (active() ? staged_known_ : known_) = 0; }
    // FNSTSW: the whole word or nothing. Pending exceptions do not block it.
    // The condition bits are undefined afterwards, whatever the backing holds.
    [[nodiscard]] constexpr Status transfer_status(u16& word) noexcept {
        if (phase_ != Phase::idle) return bad_phase;
        if (known_ != conditions) return unknown_condition;
        word = sw_;
        known_ = 0;
        return Status::ok;
    }
    constexpr u8 masks() const noexcept { return static_cast<u8>(cw_ & 63u); }
    constexpr u8 sticky() const noexcept { return static_cast<u8>(sw_ & 63u); }
    constexpr u8 pending() const noexcept { return unmasked(cw_, sw_); }
    constexpr unsigned precision_bits() const noexcept {
        if (!initialized()) return 0;
        return (cw_ & 0x300u) == 0x300u ? 64 : (cw_ & 0x300u) ? 53 : 24;
    }
    constexpr Rounding rounding() const noexcept { return static_cast<Rounding>((cw_ >> 10) & 3u); }
    [[nodiscard]] constexpr Status begin() noexcept {
        if (phase_ != Phase::idle) return bad_phase;
        if (pending()) return pending_exception;
        // An instruction defines only the condition bits its admission names.
        staged_ = sw_; staged_known_ = 0; result_reported_ = false; phase_ = Phase::open;
        return Status::ok;
    }
    constexpr void abort() noexcept { if (active()) phase_ = Phase::idle; }
    [[nodiscard]] constexpr Status commit() noexcept {
        if (phase_ != Phase::open) return bad_phase;
        sw_ = staged_; known_ = staged_known_; phase_ = Phase::idle;
        return Status::ok;
    }
    // The stack owns the decision; this only reflects its independently checked
    // TOP transition in the SW snapshot. Plain commit() preserves old TOP.
    [[nodiscard]] constexpr Status commit_with_top(u8 before, u8 after) noexcept {
        if (phase_ != Phase::open) return bad_phase;
        if (before != ((sw_ >> 11) & 7u) || after > 7) return qualify(false);
        staged_ = static_cast<u16>((staged_ & ~0x3800u) | (unsigned(after) << 11));
        return commit();
    }
    // Explicitly publish ONLY the staged exception ledger, never a value.
    // Ordinary Host::x87_abort instead discards all staged reports.
    [[nodiscard]] constexpr Status commit_fault() noexcept {
        if (phase_ != Phase::fault) return bad_phase;
        sw_ = staged_; known_ = staged_known_; phase_ = Phase::idle;
        return Status::ok;
    }
    // The caller has identified one priority-resolved, non-stack, pre-result
    // exception. Masking admits ledger progression, NOT a substitute result.
    [[nodiscard]] constexpr Status admit_operand(OperandException e) noexcept {
        if (phase_ != Phase::open) return bad_phase;
        if (result_reported_) return qualify(false);
        const auto bit = static_cast<u8>(e);
        if (bit != 1 && bit != 2 && bit != 4) return qualify(false);
        staged_ = summarize(static_cast<u16>(staged_ | bit));
        if (!(bit & masks())) { phase_ = Phase::fault; return result_suppressed; }
        return Status::ok;
    }
    // A value backend must provide independent proof of PE and its C1 rounding
    // indication. Unmasked post-result trap/precision response not modeled.
    [[nodiscard]] constexpr Status admit_inexact(bool c1) noexcept {
        if (phase_ != Phase::open) return bad_phase;
        if (result_reported_ || !(masks() & 32u)) return qualify(false);
        result_reported_ = true;
        staged_ = static_cast<u16>((staged_ & ~0x0200u) | 32u | (c1 ? 0x0200u : 0u));
        staged_known_ = 0x0200u;
        return Status::ok;
    }

    // For a proven exact final result whose instruction specifies C1=0.
    [[nodiscard]] constexpr Status admit_exact_result() noexcept {
        if (phase_ != Phase::open) return bad_phase;
        if (result_reported_) return qualify(false);
        result_reported_ = true;
        staged_ = static_cast<u16>(staged_ & ~0x0200u);
        staged_known_ = 0x0200u;
        return Status::ok;
    }
    // Completed FSIN/FCOS/FPTAN: apply the usual PE/C1 gate, then clear C2.
    [[nodiscard]] constexpr Status admit_trig_result(bool inexact, bool incremented) noexcept {
        if (!inexact && incremented) return qualify(false);
        const auto s = inexact ? admit_inexact(incremented) : admit_exact_result();
        if (s != Status::ok) return s;
        staged_ = static_cast<u16>(staged_ & ~0x0400u);
        staged_known_ |= 0x0400u;
        return Status::ok;
    }
    // Out of range: no arithmetic result, hence no PE/C1 report. Only C2
    // is known; the previous values of the other bits are backing storage.
    [[nodiscard]] constexpr Status admit_trig_incomplete() noexcept {
        if (phase_ != Phase::open) return bad_phase;
        if (result_reported_) return qualify(false);
        result_reported_ = true;
        staged_ |= 0x0400u;
        staged_known_ = 0x0400u;
        return Status::ok;
    }
    // Result of a comparison that reports in C3/C2/C0 and clears C1. Operand
    // exceptions are the caller's to admit first; none is inferred from unordered.
    [[nodiscard]] constexpr Status admit_comparison(Comparison result) noexcept {
        if (phase_ != Phase::open) return bad_phase;
        const auto bits = static_cast<u16>(result);
        if (result_reported_ || (bits && bits != 0x0100u && bits != 0x4000u && bits != 0x4500u))
            return qualify(false);
        result_reported_ = true;
        staged_ = static_cast<u16>((staged_ & ~conditions) | bits);
        staged_known_ = conditions;
        return Status::ok;
    }
    // A comparison that reports in EFLAGS clears C1 and does not affect C0, C2
    // or C3: neither their backing nor whether they are known.
    [[nodiscard]] constexpr Status admit_flags_comparison() noexcept {
        if (const auto s = admit_exact_result(); s != Status::ok) return s;
        staged_known_ = static_cast<u16>(known_ | 0x0200u);
        return Status::ok;
    }
    // Bridge for fp_{add,mul}_rne(..., scratch, inexact, incremented).
    // Never publish scratch before both admission and the enclosing commit.
    [[nodiscard]] constexpr Status admit_arithmetic_rne(Status backend, bool inexact,
                                                        bool incremented) noexcept {
        if (phase_ != Phase::open) return bad_phase;
        if (backend != Status::ok) { phase_ = Phase::rejected; return backend; }
        if (precision_bits() != 64 || rounding() != Rounding::nearest_even ||
            (!inexact && incremented)) return qualify(false);
        return inexact ? admit_inexact(incremented) : admit_exact_result();
    }

    // These gates certify equality with an RNE, full-precision value backend
    // for these operands only. They don't calculate results or commit status.
    [[nodiscard]] constexpr Status qualify_widen(F32 v) noexcept {
        const auto abs = v.bits & 0x7fffffffu;
        const auto exp = abs >> 23;
        return qualify(!abs || (exp && exp != 255));
    }
    [[nodiscard]] constexpr Status qualify_narrow(F80 v) noexcept {
        const auto a = decode(v);
        return qualify(a.zero || (a.normal && a.top >= -126 && a.top <= 127 &&
                                  a.width() <= 24));
    }
    [[nodiscard]] constexpr Status qualify_mul(F80 lhs, F80 rhs) noexcept {
        const auto a = decode(lhs), b = decode(rhs);
        if (!(a.usable() && b.usable())) return qualify(false);
        if (a.zero || b.zero) return qualify(true);
        const auto top = a.top + b.top;
        // Normalized product is in [1,4). Multiplying by a power of two cannot carry.
        const auto max_top = top + (a.width() != 1 && b.width() != 1);
        return qualify(top >= -16382 && max_top <= 16383 &&
                       max_top - (a.low + b.low) + 1 <= int(precision_bits()));
    }
    [[nodiscard]] constexpr Status qualify_add(F80 lhs, F80 rhs) noexcept {
        const auto a = decode(lhs), b = decode(rhs);
        if (!(a.usable() && b.usable())) return qualify(false);
        const bool opposite = a.negative != b.negative;
        if ((a.zero && b.zero) || (a.sig == b.sig && a.top == b.top && opposite))
            return qualify(!opposite || rounding() != Rounding::down);
        if (a.zero || b.zero) return qualify((a.zero ? b : a).width() <= int(precision_bits()));
        if (a.top == b.top && a.sig == b.sig) // equal magnitudes, same sign
            return qualify(a.top < 16383 && a.width() <= int(precision_bits()));
        const auto low = a.low < b.low ? a.low : b.low;
        const auto top = a.top > b.top ? a.top : b.top;
        // Disjoint occupied bit intervals cannot carry into the next binade.
        const auto max_top = top + (!opposite && a.low <= b.top && b.low <= a.top);
        // Any nonzero difference is >= 2^low; refuse potential subnormal results.
        return qualify((!opposite || low >= -16382) && max_top <= 16383 &&
                       max_top - low + 1 <= int(precision_bits()));
    }

private:
    enum class Phase { empty, idle, open, fault, rejected };
    Phase phase_ = Phase::empty;
    bool result_reported_ = false;
    u16 cw_ = 0, sw_ = 0, staged_ = 0;
    u16 known_ = 0, staged_known_ = 0;  // subsets of conditions
    constexpr u16 summarize(u16 sw) const noexcept {
        return static_cast<u16>((sw & ~0x8080u) | (unmasked(cw_, sw) ? 0x8080u : 0u));
    }
    constexpr Status qualify(bool proven) noexcept {
        if (phase_ != Phase::open) return bad_phase;
        if (!proven) { phase_ = Phase::rejected; return unsupported; }
        return Status::ok;
    }
    struct Number {
        std::uint64_t sig;
        int top, low;
        bool negative, zero, normal;
        constexpr bool usable() const noexcept { return zero || normal; }
        constexpr int width() const noexcept { return top - low + 1; }
    };
    static constexpr Number decode(F80 v) noexcept {
        std::uint64_t sig = 0;
        for (unsigned i = 0; i < 8; ++i) sig |= std::uint64_t(v.bytes[i]) << (8*i);
        const int exp = int(v.bytes[9] & 127u) * 256 + v.bytes[8];
        const int top = exp - 16383;
        return {sig, top, top - 63 + std::countr_zero(sig), v.bytes[9] >= 128,
                !exp && !sig, exp > 0 && exp < 32767 && (sig >> 63) != 0};
    }
};

} // namespace pcode
