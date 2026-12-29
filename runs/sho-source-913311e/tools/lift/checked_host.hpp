#pragma once

#include "flags.hpp"
#include "fp_arith.hpp"
#include "fp_codec.hpp"
#include "fp_stack.hpp"
#include "fp_status.hpp"
#include "guest_memory.hpp"

namespace pcode {

// RAM and the admitted floating-point forms only. No OS or library dispatch.
// A commit invariant failure invalidates the state; it is not a guest trap.
struct CommitError { Site site; Status status; };

class CheckedHost {
public:
    GuestMemory memory;
    Flags flags;
    FpStatus fp;
    FpStack stack;

    explicit CheckedHost(FpStack initial) : stack(initial) {}

    template<GuestMemoryWord T>
    [[nodiscard]] Status load(Site site, u32 address, T& value) {
        return memory.load(site, address, value);
    }

    [[nodiscard]] Status store(Site site, u32 address, u32 value) {
        if (!stack.active()) return memory.store(site, address, value);
        if (effect != Effect::narrow || value != stored_value) return FpStatus::bad_phase;
        const auto status = memory.check_word_store(site, address);
        if (status == Status::ok) {
            store_site = site;
            store_address = address;
            effect = Effect::pending_store;
        }
        return status;
    }

    void imul_flags(u8 overflow) { flags.imul_flags(overflow); }
    void add_adjust_flag(Site, u32 a, u32 b) { flags.add(a, b); }

    template<std::size_t N>
    [[nodiscard]] Status x87_begin(Site site, X87Shape shape, const RegisterFile<N>& state) {
        if (stack.status_word(fp.status()) != fp.status()) return FpStatus::bad_status;
        if (auto status = fp.begin(); status != Status::ok) return status;
        if (auto status = stack.x87_begin(site, shape, state); status != Status::ok) {
            fp.abort();
            return status;
        }
        before = get(state, top_reg);
        delta = shape.stack_delta;
        effect = Effect::none;
        return Status::ok;
    }

    [[nodiscard]] Status float2float(Site, F32 value, F80& result) {
        if (effect != Effect::none || delta < 0) return FpStatus::bad_phase;
        if (auto status = fp.qualify_widen(value); status != Status::ok) return status;
        if (delta > 0) {
            // FLD has a final result. A widening within FMUL does not.
            if (auto status = fp.admit_exact_result(); status != Status::ok) return status;
        }
        effect = Effect::widen;
        return fp_widen(value, result);
    }

    [[nodiscard]] Status float2float(Site, F80 value, F32& result) {
        if (!fp.active() || effect != Effect::none || delta > 0 || value.bytes != before.bytes)
            return FpStatus::bad_phase;
        FpCodecFacts facts{};
        F32 out{};
        if (auto status = fp_narrow_observed(value, out, facts); status != Status::ok) return status;
        if (fp.rounding() != FpStatus::Rounding::nearest_even || facts.overflow || facts.tiny_before ||
            facts.input_subnormal) return FpStatus::unsupported;
        auto status = facts.inexact ? fp.admit_inexact(facts.magnitude_up) : fp.admit_exact_result();
        if (status != Status::ok) return status;
        effect = Effect::narrow;
        stored_value = out.bits;
        result = out;
        return Status::ok;
    }

    [[nodiscard]] Status float_add(Site, F80 a, F80 b, F80& result) {
        if (delta != -1 || effect != Effect::none) return FpStatus::unsupported;
        return arithmetic(fp_add_rne, a, b, result);
    }

    [[nodiscard]] Status float_mult(Site, F80 a, F80 b, F80& result) {
        if (delta != 0 || effect != Effect::widen) return FpStatus::unsupported;
        return arithmetic(fp_mul_rne, a, b, result);
    }

    void x87_abort(Site site) {
        fp.abort();
        stack.x87_abort(site);
        effect = Effect::none;
    }

    template<std::size_t N>
    void x87_commit(Site site, X87Shape shape, RegisterFile<N>& state) {
        if (effect != Effect::arithmetic && effect != Effect::pending_store &&
            !(effect == Effect::widen && delta == 1)) throw CommitError{site, FpStatus::bad_phase};
        if (effect == Effect::pending_store && delta == 0 && get(state, top_reg).bytes != before.bytes)
            throw CommitError{site, FpStack::image_mismatch};
        const auto old_top = stack.top();
        stack.x87_commit(site, shape, state);
        if (stack.fault() != Status::ok) throw CommitError{site, stack.fault()};
        if (auto status = fp.commit_with_top(old_top, stack.top()); status != Status::ok)
            throw CommitError{site, status};
        if (effect == Effect::pending_store) {
            auto status = memory.store(store_site, store_address, stored_value);
            if (status != Status::ok) throw CommitError{store_site, status};
        }
        effect = Effect::none;
    }

private:
    static constexpr Register<F80, FpStack::st_base> top_reg{};
    enum class Effect { none, widen, arithmetic, narrow, pending_store };
    Effect effect = Effect::none;
    int delta = 0;
    F80 before{};
    Site store_site{};
    u32 store_address = 0, stored_value = 0;

    Status arithmetic(auto operation, F80 a, F80 b, F80& result) {
        if (auto status = stack.arithmetic_status(); status != Status::ok) return status;
        bool inexact = false, up = false;
        F80 out{};
        auto status = operation(a, b, out, inexact, up);
        status = fp.admit_arithmetic_rne(status, inexact, up);
        if (status == Status::ok) {
            effect = Effect::arithmetic;
            result = out;
        }
        return status;
    }
};

}  // namespace pcode
