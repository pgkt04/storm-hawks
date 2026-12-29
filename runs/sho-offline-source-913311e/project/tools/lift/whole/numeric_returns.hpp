#pragma once

#include "service.hpp"
#include "fp64_codec.hpp"
#include "fp_round_integral.hpp"

namespace whole::numeric_returns {

// Value stage only. The bound call owns the live ESP, pending return word,
// empty/waitable x87 preflight, clobbers and retirement. Never publish a
// register result or infer permission to enter a caller from these checks.
[[nodiscard]] inline pcode::F80 prepare(Frame& frame, Service service, const Client& m) {
    const bool round = service == Service::floor_value || service == Service::ceil_value;
    if (!round && service != Service::limits_max && service != Service::limits_epsilon)
        frame.reject("not a scalar math return");
    const auto site = frame.site;
    const auto sp = frame.stack_pointer();
    if (&frame.ram != &m.ram || &frame.environment != &m.environment ||
        !site.va || site.va > UINT32_MAX - site.length || site.op != Site::whole_instruction ||
        site.length != (service == Service::floor_value ? 5 : 6) ||
        frame.has_result() || frame.has_high_result() || !m.policy.fits_service(sp, round ? 8 : 0))
        frame.reject("invalid scalar return frame");

    // Known nearest-even, all masks set, gradual underflow, no reserved bits.
    // Only the six already-sticky SIMD flags may vary, including for constants.
    if (!m.mxcsr || (*m.mxcsr & ~0x3fu) != 0x1f80u)
        frame.reject("unsupported scalar return MXCSR");

    pcode::F80 result;
    if (!round) {
        // binary32: (2 - 2^-23) * 2^127 and the spacing at one, 2^-23.
        const F32 value{service == Service::limits_max ? 0x7f7fffffu : 0x34000000u};
        if (fp_widen(value, result) != Status::ok) frame.reject("invalid binary32 limit");
        return result;
    }

    // One little-endian qword, not two separately authorized dwords. The
    // protected range [ESP, ESP+8) cannot alias the pending word at ESP-4.
    F64 input;
    if (const auto s = frame.ram.load(site, sp, input.bits); s != Status::ok)
        throw Fault{Stop::memory, site.va, s};
    pcode::F80 source;
    FpCodecFacts facts;
    if (fp_widen_observed(input, source, facts) != Status::ok || facts.input_subnormal)
        frame.reject("floor/ceil requires normal binary64 or signed zero");

    // Round exactly at unit spacing. Above the last fractional binade the
    // input already is integral; below it the rounded magnitude is <= 2^52.
    // No second rounding, signed integer range limit or host FP conversion.
    const auto direction = service == Service::floor_value ? FpStatus::Rounding::down
                                                           : FpStatus::Rounding::up;
    bool fractional, incremented;
    if (fp_round_integral(source, direction, result, fractional, incremented) != Status::ok)
        frame.reject("unsupported integral rounding");
    // Discarding a fraction does not prove whether the CRT sets PE, nor in
    // which unit. Admit it only if neither masked sticky bit could change.
    if (fractional && (!m.x87.masked_precision_sticky() || !(*m.mxcsr & 0x20u)))
        frame.reject("floor/ceil precision effects would be observable");
    return result;
}

} // namespace whole::numeric_returns
