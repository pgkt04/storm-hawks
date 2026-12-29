#pragma once

#include "fp64_codec.hpp"
#include "fp_angle.hpp"
#include "fp_arith.hpp"
#include "fp_integer_store.hpp"
#include "fp_log.hpp"
#include "fp_round_integral.hpp"
#include "fp_scale.hpp"
#include "fp_sqrt.hpp"
#include "fp_stack.hpp"
#include "fp_status.hpp"
#include "fp_trig.hpp"
#include "guest_memory.hpp"

#include <array>
#include <optional>
#include <utility>

namespace whole {

// Byte/IR-qualified x87 data operations over an explicit physical stack image.
// No inferred reset state, host floating point, or owned RAM.
class X87Unit {
    using Status = pcode::Status;
    using Site = pcode::Site;
    using Insn = pcode::Insn;
    using Ledger = pcode::FpStatus;
    using u8 = pcode::u8;
    using u16 = pcode::u16;
    using u32 = pcode::u32;

public:
    struct Image {
        u16 cw{}, sw{};       // TOP exists in exactly one place: SW[13:11].
        u8 occupied{};       // physical abridged tags; physical[(TOP+i)&7] is ST(i).
        std::optional<u32> fip{0u};  // nullopt: no guest instruction address is known.
        std::array<pcode::F80, 8> physical{};  // Includes the contents of empty lanes.
        u16 known{};         // Condition bits of sw that have a value (FSW positions).
    };

    [[nodiscard]] Status restore(const Image& image) noexcept {
        if (const auto s = fp_.restore(image.cw, image.sw, image.known); s != Status::ok) return s;
        physical_ = image.physical;
        occupied_ = image.occupied;
        fip_ = image.fip;
        fip_site_.reset();  // The restored FIP is supplied data, not an observed write.
        fault_site_.reset();
        return Status::ok;
    }

    // Precision control only; this is not FLDCW, a reset, or a snapshot
    // restore. Do not claim a waiting control operation completed with an
    // unmasked exception pending. Unchanged exception masks imply unchanged
    // summary bits in an admitted snapshot; preserve FIP/fault provenance.
    [[nodiscard]] Status select_precision53() noexcept {
        if (!fp_.initialized() || fp_.active()) return Ledger::bad_phase;
        if (fp_.pending()) return Ledger::pending_exception;
        return fp_.set_control(static_cast<u16>((fp_.control() & ~0x0300u) | 0x0200u));
    }

    [[nodiscard]] bool initialized() const noexcept { return fp_.initialized(); }
    [[nodiscard]] bool masked_precision_sticky() const noexcept {
        return fp_.initialized() && !fp_.active() && (fp_.masks() & fp_.sticky() & 0x20u);
    }
    // An uninitialized unit's storage is not an initialized guest snapshot.
    [[nodiscard]] Image snapshot() const noexcept {
        return {fp_.control(), fp_.status(), occupied_, fip_, physical_, fp_.known_conditions()};
    }
    // For effects outside this unit that do not promise to keep C0..C3.
    void forget_conditions() noexcept { fp_.forget_conditions(); }
    [[nodiscard]] std::optional<Site> fip_site() const noexcept { return fip_site_; }
    [[nodiscard]] std::optional<Site> last_fault_site() const noexcept { return fault_site_; }

    class Host {
    public:
        // Indices name pre-instruction ST registers. Reverse computes src - dst
        // or src / dst, without changing the destination or pop order.
        [[nodiscard]] Status binary(Insn insn, u16 fip, u16 calc, pcode::FpOp op,
                                    unsigned dst, unsigned src, bool reverse, bool pop) noexcept {
            const Site where = insn.at(Site::whole_instruction);
            // No grant for a popped destination aliasing ST0: the stale
            // contents of the emptied lane would be ambiguous.
            if (!binary_form(fip, calc, op, reverse) || dst >= 8 || src >= 8 ||
                (dst && src) || (pop && (!dst || src)))
                return refuse(where, pcode::FpStack::unsupported_shape);
            Ledger next = unit_.fp_;
            u8 t;
            if (auto s = begin(insn, next, false, t); s != Status::ok) return s;
            const u8 d = static_cast<u8>((t + dst) & 7u), r = static_cast<u8>((t + src) & 7u);
            if (!(unit_.occupied_ & bit(dst ? d : r)))
                return refuse(where, pcode::FpStack::stack_underflow);
            if (next.rounding() != Ledger::Rounding::nearest_even)
                return refuse(insn.at(calc), Ledger::unsupported);
            return calculate(insn, fip, calc, next, op, d, unit_.physical_[r], reverse, pop);
        }
        [[nodiscard]] Status binary_mem(Insn insn, u16 fip, u16 calc, u16 cvt, u16 mem,
                                        u32 ea, unsigned bytes, pcode::FpOp op, bool reverse) noexcept {
            if (!binary_form(fip, calc, op, reverse) || cvt == Site::whole_instruction ||
                mem == Site::whole_instruction || (bytes != 4 && bytes != 8))
                return refuse(insn.at(Site::whole_instruction), pcode::FpStack::unsupported_shape);
            Ledger next = unit_.fp_;
            u8 t;
            if (auto s = begin(insn, next, false, t); s != Status::ok) return s;
            if (next.rounding() != Ledger::Rounding::nearest_even)
                return refuse(insn.at(calc), Ledger::unsupported);
            pcode::F80 source{};
            const auto read = bytes == 4 ? read_real<pcode::F32>(insn, cvt, mem, ea, source)
                                         : read_real<pcode::F64>(insn, cvt, mem, ea, source);
            if (read != Status::ok) return read;
            return calculate(insn, fip, calc, next, op, t, source, reverse, false);
        }
        // FI arithmetic: EA, FIP, m32int read, exact widening, ST(0) op source.
        [[nodiscard]] Status binary_int_mem(Insn insn, u16 fip, u16 calc, u16 cvt, u16 mem,
                                            u32 ea, unsigned bytes, pcode::FpOp op) noexcept {
            using pcode::FpOp;
            const bool form =
                (insn.length == 4 && (op == FpOp::add || op == FpOp::subtract)) ||
                (op == FpOp::multiply && (insn.length == 3 || insn.length == 4 || insn.length == 6)) ||
                (insn.length == 3 && op == FpOp::divide);
            if (!form || bytes != 4 || fip != 1 || calc != 4 || cvt != 3 || mem != 2)
                return refuse(insn.at(Site::whole_instruction), pcode::FpStack::unsupported_shape);
            Ledger next = unit_.fp_;
            u8 t;
            if (auto s = begin(insn, next, false, t); s != Status::ok) return s;
            if (next.rounding() != Ledger::Rounding::nearest_even)
                return refuse(insn.at(calc), Ledger::unsupported);
            pcode::F80 source;
            if (auto s = read_integer<u32>(insn, mem, ea, source); s != Status::ok) return s;
            return calculate(insn, fip, calc, next, op, t, source, false, false);
        }
        // flags == nullptr selects the status-word forms. Otherwise return the
        // three x86 result bits CF/PF/ZF; no caller-visible output on refusal.
        [[nodiscard]] Status compare(Insn insn, u16 fip, u16 calc, unsigned src, unsigned pops,
                                     bool quiet, u8* flags) noexcept {
            const Site where = insn.at(Site::whole_instruction);
            if (src >= 8 || pops > 2 || (pops == 2 && (src != 1 || flags)) ||
                calc == Site::whole_instruction ||
                (fip == Site::whole_instruction && !(quiet && !flags && !pops)))
                return refuse(where, pcode::FpStack::unsupported_shape);
            Ledger next = unit_.fp_;
            u8 t;
            if (auto s = begin(insn, next, false, t); s != Status::ok) return s;
            const u8 r = static_cast<u8>((t + src) & 7u);
            if (!(unit_.occupied_ & bit(r))) return refuse(where, pcode::FpStack::stack_underflow);
            return finish_compare(insn, fip, calc, next, t, unit_.physical_[r], pops, quiet, flags);
        }
        [[nodiscard]] Status compare_mem(Insn insn, u16 fip, u16 calc, u16 cvt, u16 mem,
                                         u32 ea, unsigned bytes, bool pop) noexcept {
            if (fip == Site::whole_instruction || calc == Site::whole_instruction ||
                cvt == Site::whole_instruction || mem == Site::whole_instruction || (bytes != 4 && bytes != 8))
                return refuse(insn.at(Site::whole_instruction), pcode::FpStack::unsupported_shape);
            Ledger next = unit_.fp_;
            u8 t;
            if (auto s = begin(insn, next, false, t); s != Status::ok) return s;
            pcode::F80 src{};
            const auto s = bytes == 4 ? read_real<pcode::F32, true>(insn, cvt, mem, ea, src)
                                      : read_real<pcode::F64, true>(insn, cvt, mem, ea, src);
            if (s != Status::ok) return s;
            return finish_compare(insn, fip, calc, next, t, src, pop, false, nullptr);
        }
        [[nodiscard]] Status fxch(Insn insn, u16 fip, unsigned i) noexcept {
            return reg_op(insn, fip, i, RegOp::exchange);
        }
        [[nodiscard]] Status fld_st(Insn insn, u16 fip, unsigned i) noexcept {
            return reg_op(insn, fip, i, RegOp::load);
        }
        [[nodiscard]] Status fst_st(Insn insn, u16 fip, unsigned i) noexcept {
            return reg_op(insn, fip, i, RegOp::store);
        }
        [[nodiscard]] Status fstp_st(Insn insn, u16 fip, unsigned i) noexcept {
            return reg_op(insn, fip, i, RegOp::store_pop);
        }
        [[nodiscard]] Status fchs(Insn insn, u16 fip) noexcept {
            return reg_op(insn, fip, 0, RegOp::negate);
        }
        [[nodiscard]] Status fabs(Insn insn, u16 fip) noexcept {
            return reg_op(insn, fip, 0, RegOp::absolute);
        }
        [[nodiscard]] Status fsqrt(Insn insn, u16 fip, u16 calc) noexcept {
            return unary_st0(insn, fip, calc, [](const Ledger& fp, const pcode::F80& x,
                                                 pcode::F80& out, bool& inexact, bool& up) {
                if (fp.rounding() != Ledger::Rounding::nearest_even) return Ledger::unsupported;
                return pcode::fp_sqrt_rne(fp.precision_bits(), x, out, inexact, up);
            });
        }
        [[nodiscard]] Status frndint(Insn insn, u16 fip, u16 calc) noexcept {
            return unary_st0(insn, fip, calc, [](const Ledger& fp, const pcode::F80& x,
                                                 pcode::F80& out, bool& inexact, bool& up) {
                return pcode::fp_round_integral(x, fp.rounding(), out, inexact, up);
            });
        }
        // Virtual mathematical binary80 profile, independent of arithmetic PC.
        [[nodiscard]] Status f2xm1(Insn insn, u16 fip, u16 calc) noexcept {
            return unary_st0(insn, fip, calc, [](const Ledger& fp, const pcode::F80& x,
                                                 pcode::F80& out, bool& inexact, bool& up) {
                if (fp.rounding() != Ledger::Rounding::nearest_even) return Ledger::unsupported;
                return pcode::fp_f2xm1_rne(x, out, inexact, up);
            });
        }
        [[nodiscard]] Status fscale(Insn insn, u16 fip, u16 calc) noexcept {
            return pair_st01(insn, fip, calc, PairOp::scale);
        }
        [[nodiscard]] Status fyl2x(Insn insn, u16 fip, u16 calc) noexcept {
            return pair_st01(insn, fip, calc, PairOp::y_log2_x);
        }
        [[nodiscard]] Status fpatan(Insn insn, u16 fip, u16 calc) noexcept {
            return pair_st01(insn, fip, calc, PairOp::atan2);
        }
        [[nodiscard]] Status fsin(Insn insn, u16 fip, u16 calc) noexcept {
            return trig_st0(insn, fip, calc, pcode::TrigOp::sine);
        }
        [[nodiscard]] Status fcos(Insn insn, u16 fip, u16 calc) noexcept {
            return trig_st0(insn, fip, calc, pcode::TrigOp::cosine);
        }
        [[nodiscard]] Status fptan(Insn insn, u16 fip, u16 calc) noexcept {
            return trig_st0(insn, fip, calc, pcode::TrigOp::tangent);
        }
        [[nodiscard]] Status fldz(Insn insn, u16 fip, u16 cvt) noexcept {
            return literal(insn, fip, cvt, pcode::F32{0});
        }
        [[nodiscard]] Status fld1(Insn insn, u16 fip, u16 cvt) noexcept {
            return literal(insn, fip, cvt, pcode::F32{0x3f800000u});
        }
        [[nodiscard]] Status fldln2(Insn insn, u16 fip, u16 cvt) noexcept {
            return log_literal(insn, fip, cvt, {0xb17217f7d1cf79acull, 0x3ffe, false});
        }
        [[nodiscard]] Status fldl2e(Insn insn, u16 fip, u16 cvt) noexcept {
            return log_literal(insn, fip, cvt, {0xb8aa3b295c17f0bcull, 0x3fff, false});
        }
        [[nodiscard]] Status fldlg2(Insn insn, u16 fip, u16 cvt) noexcept {
            return log_literal(insn, fip, cvt, {0x9a209a84fbcff799ull, 0x3ffd, false});
        }
        [[nodiscard]] Status fld_m32(Insn insn, u16 fip, u16 cvt, u16 mem, u32 ea) noexcept {
            return load<pcode::F32>(insn, fip, cvt, mem, ea);
        }
        [[nodiscard]] Status fld_m64(Insn insn, u16 fip, u16 cvt, u16 mem, u32 ea) noexcept {
            return load<pcode::F64>(insn, fip, cvt, mem, ea);
        }
        [[nodiscard]] Status fild_m16(Insn insn, u16 fip, u16 cvt, u16 mem, u32 ea) noexcept {
            return load_integer<u16>(insn, fip, cvt, mem, ea);
        }
        [[nodiscard]] Status fild_m32(Insn insn, u16 fip, u16 cvt, u16 mem, u32 ea) noexcept {
            return load_integer<u32>(insn, fip, cvt, mem, ea);
        }
        [[nodiscard]] Status fild_m64(Insn insn, u16 fip, u16 cvt, u16 mem, u32 ea) noexcept {
            return load_integer<std::uint64_t>(insn, fip, cvt, mem, ea);
        }
        [[nodiscard]] Status fistp_m32(Insn insn, u16 fip, u16 cvt, u16 mem, u32 ea) noexcept {
            return store_integer<u32>(insn, fip, cvt, mem, ea);
        }
        [[nodiscard]] Status fistp_m64(Insn insn, u16 fip, u16 cvt, u16 mem, u32 ea) noexcept {
            return store_integer<std::uint64_t>(insn, fip, cvt, mem, ea);
        }
        [[nodiscard]] Status fst_m32(Insn insn, u16 fip, u16 cvt, u16 mem, u32 ea) noexcept {
            return store<pcode::F32, false>(insn, fip, cvt, mem, ea);
        }
        [[nodiscard]] Status fst_m64(Insn insn, u16 fip, u16 cvt, u16 mem, u32 ea) noexcept {
            return store<pcode::F64, false>(insn, fip, cvt, mem, ea);
        }
        [[nodiscard]] Status fstp_m32(Insn insn, u16 fip, u16 cvt, u16 mem, u32 ea) noexcept {
            return store<pcode::F32, true>(insn, fip, cvt, mem, ea);
        }
        [[nodiscard]] Status fstp_m64(Insn insn, u16 fip, u16 cvt, u16 mem, u32 ea) noexcept {
            return store<pcode::F64, true>(insn, fip, cvt, mem, ea);
        }
        // Control transfers neither touch the stack nor advance FIP. They keep
        // the condition-code backing bits but leave all four undefined.
        [[nodiscard]] Status fldcw_m16(Insn insn, u16 mem, u32 ea) noexcept {
            auto& fp = unit_.fp_;
            const Site where = insn.at(Site::whole_instruction);
            if (!fp.initialized() || fp.active()) return refuse(where, Ledger::bad_phase);
            if (fp.pending()) return refuse(where, Ledger::pending_exception);
            u16 cw{};
            if (auto s = ram_.load(insn.at(mem), ea, cw); s != Status::ok) return refuse(insn.at(mem), s);
            // set_control validates before mutation and recomputes ES/B. Newly
            // unmasked sticky exceptions wait for the next waiting instruction.
            if (auto s = fp.set_control(cw); s != Status::ok) return refuse(insn.at(mem), s);
            return Status::ok;
        }
        [[nodiscard]] Status fnstcw_m16(Insn insn, u16 mem, u32 ea) noexcept {
            auto& fp = unit_.fp_;
            if (!fp.initialized() || fp.active())
                return refuse(insn.at(Site::whole_instruction), Ledger::bad_phase);
            // Nonwaiting: pending exceptions neither block nor clear on store.
            if (auto s = ram_.store(insn.at(mem), ea, fp.control()); s != Status::ok)
                return refuse(insn.at(mem), s);
            fp.forget_conditions();
            return Status::ok;
        }
        // Nonwaiting, no stack or FIP effect. word is untouched on refusal;
        // the caller writes AX only after Status::ok.
        [[nodiscard]] Status fnstsw(Insn insn, u16& word) noexcept {
            if (auto s = unit_.fp_.transfer_status(word); s != Status::ok)
                return refuse(insn.at(Site::whole_instruction), s);
            return Status::ok;
        }

    private:
        friend class X87Unit;
        Host(X87Unit& unit, pcode::GuestMemory& ram) noexcept : unit_(unit), ram_(ram) {}
        X87Unit& unit_;
        pcode::GuestMemory& ram_;

        [[nodiscard]] Status refuse(Site where, Status why) noexcept {
            unit_.fault_site_ = where;
            return why;
        }
        [[nodiscard]] u8 top() const noexcept { return (unit_.fp_.status() >> 11) & 7u; }
        [[nodiscard]] static u8 bit(u8 slot) noexcept { return static_cast<u8>(1u << slot); }

        // Register graphs with COPY FIP at 0 and first numerical operation at 1.
        [[nodiscard]] Status begin_st0(Insn insn, u16 fip, u16 calc, Ledger& next, u8& t) noexcept {
            if (insn.length != 2 || fip != 0 || calc != 1)
                return refuse(insn.at(Site::whole_instruction), pcode::FpStack::unsupported_shape);
            return begin(insn, next, false, t);
        }
        template<class Numeric>
        [[nodiscard]] Status unary_st0(Insn insn, u16 fip, u16 calc, Numeric numeric) noexcept {
            Ledger next = unit_.fp_;
            u8 t;
            if (auto s = begin_st0(insn, fip, calc, next, t); s != Status::ok) return s;
            pcode::F80 result{};
            bool inexact, up;
            if (auto s = numeric(next, unit_.physical_[t], result, inexact, up); s != Status::ok)
                return refuse(insn.at(calc), s);
            return arithmetic_result(insn, fip, calc, next, t, false, result, inexact, up);
        }
        enum class PairOp { scale, y_log2_x, atan2 };
        [[nodiscard]] Status pair_st01(Insn insn, u16 fip, u16 calc, PairOp op) noexcept {
            Ledger next = unit_.fp_;
            u8 t;
            if (auto s = begin_st0(insn, fip, calc, next, t); s != Status::ok) return s;
            const auto r = static_cast<u8>((t + 1u) & 7u);
            if (!(unit_.occupied_ & bit(r)))
                return refuse(insn.at(Site::whole_instruction), pcode::FpStack::stack_underflow);
            // FSCALE truncates the power independent of RC and is exact on admission.
            const bool scale = op == PairOp::scale;
            if (!scale && next.rounding() != Ledger::Rounding::nearest_even)
                return refuse(insn.at(calc), Ledger::unsupported);
            const auto& x = unit_.physical_[t];
            const auto& y = unit_.physical_[r];
            pcode::F80 result{};
            bool inexact = false, up = false;
            const auto numeric = scale ? pcode::fp_scale(x, y, result) :
                op == PairOp::atan2 ? pcode::fp_atan2_rne(y, x, result, inexact, up) :
                                     pcode::fp_y_log2_x_rne(y, x, result, inexact, up);
            if (numeric != Status::ok) return refuse(insn.at(calc), numeric);
            return arithmetic_result(insn, fip, calc, next, scale ? t : r, !scale, result, inexact, up);
        }
        [[nodiscard]] Status trig_st0(Insn insn, u16 fip, u16 calc, pcode::TrigOp op) noexcept {
            const Site where = insn.at(Site::whole_instruction);
            Ledger next = unit_.fp_;
            u8 t;
            if (auto s = begin_st0(insn, fip, calc, next, t); s != Status::ok) return s;
            const bool push = op == pcode::TrigOp::tangent;
            const auto after = push ? static_cast<u8>((t + 7u) & 7u) : t;
            // Require room even on range failure: do not resolve competing stack faults.
            if (push && (unit_.occupied_ & bit(after))) return refuse(where, pcode::FpStack::stack_overflow);
            if (next.rounding() != Ledger::Rounding::nearest_even)
                return refuse(insn.at(calc), Ledger::unsupported);
            const auto& x = unit_.physical_[t];
            const auto v = pcode::fp_arith_detail::unpack(x);
            if (v.accepted() && v.exp >= pcode::fp_arith_detail::bias + 63) {
                // |x| >= 2^63: retire without a numerical result or FPTAN push.
                if (auto s = next.admit_trig_incomplete(); s != Status::ok) return refuse(insn.at(calc), s);
                if (auto s = next.commit(); s != Status::ok) return refuse(where, s);
                publish(next, insn.at(fip), unit_.occupied_);
                return Status::ok;
            }
            pcode::F80 result{};
            bool inexact, up;
            const auto numeric = pcode::fp_trig_rne(op, x, result, inexact, up);
            if (numeric != Status::ok) return refuse(insn.at(calc), numeric);
            if (auto s = next.admit_trig_result(inexact, up); s != Status::ok) return refuse(insn.at(calc), s);
            if (auto s = next.commit_with_top(t, after); s != Status::ok) return refuse(where, s);
            unit_.physical_[t] = result;
            auto tags = unit_.occupied_;
            if (push) {
                using namespace pcode::fp_arith_detail;
                pack({unit, bias, false}, unit_.physical_[after]);
                tags |= bit(after);
            }
            publish(next, insn.at(fip), tags);
            return Status::ok;
        }
        [[nodiscard]] static bool binary_form(u16 fip, u16 calc, pcode::FpOp op, bool reverse) noexcept {
            return fip != Site::whole_instruction && calc != Site::whole_instruction &&
                   (op == pcode::FpOp::subtract || op == pcode::FpOp::divide ||
                    (!reverse && (op == pcode::FpOp::add || op == pcode::FpOp::multiply)));
        }
        [[nodiscard]] Status calculate(Insn insn, u16 fip, u16 calc, Ledger& next, pcode::FpOp op,
                                       u8 dst, const pcode::F80& src, bool reverse, bool pop) noexcept {
            auto& lane = unit_.physical_[dst];
            pcode::F80 result{};
            bool inexact, incremented;
            // begin() requires a validated CW. The backend checks both
            // operands and rounds once at that CW's PC, not always PC=64.
            const auto numeric = pcode::fp_calculate_rne(op, next.precision_bits(),
                reverse ? src : lane, reverse ? lane : src, result, inexact, incremented);
            if (numeric != Status::ok) return refuse(insn.at(calc), numeric);
            return arithmetic_result(insn, fip, calc, next, dst, pop, result, inexact, incremented);
        }
        [[nodiscard]] Status arithmetic_result(Insn insn, u16 fip, u16 calc, Ledger& next, u8 dst,
                                               bool pop, const pcode::F80& result, bool inexact,
                                               bool incremented) noexcept {
            const auto admit = inexact ? next.admit_inexact(incremented) : next.admit_exact_result();
            if (admit != Status::ok) return refuse(insn.at(calc), admit);
            const u8 t = top();
            const auto committed = pop ? next.commit_with_top(t, (t + 1u) & 7u) : next.commit();
            if (committed != Status::ok) return refuse(insn.at(Site::whole_instruction), committed);

            // A pop clears only the old top tag; its payload stays in place.
            const auto tags = pop ? static_cast<u8>(unit_.occupied_ & ~bit(t)) : unit_.occupied_;
            unit_.physical_[dst] = result;
            publish(next, insn.at(fip), tags);
            return Status::ok;
        }

        // Exact comparison at source precision. Do not narrow using the CW's
        // arithmetic PC/RC. Refuse exceptional inputs even if their traps are
        // masked: in particular, do not let unordered hide a second bad operand.
        using Comparison = Ledger::Comparison;
        [[nodiscard]] static std::optional<Comparison> relation(const pcode::F80& left,
                                                                 const pcode::F80& right, bool quiet) noexcept {
            using namespace pcode::fp_arith_detail;
            const auto a = unpack(left), b = unpack(right);
            const auto accepted = [quiet](Value v) {
                if (v.accepted()) return true;  // canonical normal or signed zero
                if (v.exp != special || !(v.sig & unit)) return false;
                return v.sig == unit || (quiet && (v.sig & (unit >> 1))); // infinity or quiet NaN
            };
            if (!accepted(a) || !accepted(b)) return std::nullopt;
            if ((a.exp == special && a.sig != unit) || (b.exp == special && b.sig != unit))
                return Comparison::unordered;
            if (a.exp == b.exp && a.sig == b.sig && (a.negative == b.negative || !a.sig))
                return Comparison::equal;
            // Distinct ordered encodings: exponent then full 64-bit significand
            // orders magnitude, including zero and infinity. Reverse for negatives.
            const bool smaller = a.exp != b.exp ? a.exp < b.exp : a.sig < b.sig;
            const bool less = a.negative != b.negative ? a.negative : smaller != a.negative;
            return less ? Comparison::less : Comparison::greater;
        }
        [[nodiscard]] Status finish_compare(Insn insn, u16 fip, u16 calc, Ledger& next, u8 t,
                                            const pcode::F80& src, unsigned pops, bool quiet, u8* flags) noexcept {
            const auto result = relation(unit_.physical_[t], src, quiet);
            if (!result) return refuse(insn.at(calc), Ledger::unsupported);
            const auto s = flags ? next.admit_flags_comparison() : next.admit_comparison(*result);
            if (s != Status::ok) return refuse(insn.at(calc), s);
            const auto after = static_cast<u8>((t + pops) & 7u);
            if (auto commit = next.commit_with_top(t, after); commit != Status::ok)
                return refuse(insn.at(Site::whole_instruction), commit);
            u8 tags = unit_.occupied_;
            if (pops) tags &= static_cast<u8>(~bit(t));
            if (pops == 2) tags &= static_cast<u8>(~bit((t + 1u) & 7u));
            publish(next, insn.at(fip), tags);  // retain physical payloads, including both popped lanes
            // Comparison uses FSW bit positions: C3/C2/C0 >> 8 map to ZF/PF/CF.
            if (flags) *flags = static_cast<u8>(static_cast<u16>(*result) >> 8);
            return Status::ok;
        }
        enum class RegOp { exchange, load, store, store_pop, negate, absolute };

        // Do not assume what an x87 implementation does with pseudo/unnormal
        // encodings. Nor synthesize an invalid-operand response for an SNaN
        // stored into an empty register. No conversions or host FP comparisons.
        [[nodiscard]] static bool movable(const pcode::F80& v, bool into_hole) noexcept {
            const unsigned exp = ((v.bytes[9] & 0x7fu) << 8) | v.bytes[8];
            if ((exp != 0) != ((v.bytes[7] & 0x80u) != 0)) return false;
            if (!into_hole || exp != 0x7fffu || (v.bytes[7] & 0x40u)) return true;
            if (v.bytes[7] & 0x3fu) return false;
            for (unsigned j = 0; j < 7; ++j) if (v.bytes[j]) return false;
            return true;  // infinity, not a signaling NaN
        }

        [[nodiscard]] Status reg_op(Insn insn, u16 fip, unsigned i, RegOp op) noexcept {
            const Site where = insn.at(Site::whole_instruction);
            // Only the proved FLD ST(i) shape can lack an explicit FIP COPY.
            if (i >= 8 || (fip == Site::whole_instruction && op != RegOp::load))
                return refuse(where, pcode::FpStack::unsupported_shape);
            const bool push = op == RegOp::load, pop = op == RegOp::store_pop;
            Ledger next = unit_.fp_;
            u8 slot;
            if (auto s = begin(insn, next, push, slot); s != Status::ok) return s;
            const u8 t = top(), arg = static_cast<u8>((t + i) & 7u);  // pre-TOP
            auto tags = unit_.occupied_;
            if ((push || op == RegOp::exchange) && !(tags & bit(arg)))
                return refuse(where, pcode::FpStack::stack_underflow);
            auto& lanes = unit_.physical_;
            const bool into_hole = (op == RegOp::store || pop) && !(tags & bit(arg));
            if (!movable(lanes[push ? arg : t], into_hole) ||
                (op == RegOp::exchange && i != 0 && !movable(lanes[arg], false)))
                return refuse(where, Ledger::unsupported);
            const u8 after = pop ? static_cast<u8>((t + 1u) & 7u) : slot;
            // No rounding in any admitted register form. C1=0 on success;
            // leave the other condition-code backing bits and sticky flags alone.
            if (auto s = next.admit_exact_result(); s != Status::ok) return refuse(where, s);
            // The C1 value after a successful FXCH is not relied upon.
            if (op == RegOp::exchange) next.forget_conditions();
            if (auto s = next.commit_with_top(t, after); s != Status::ok) return refuse(where, s);

            switch (op) {
            case RegOp::load:
                lanes[slot] = lanes[arg];
                tags |= bit(slot);
                break;
            case RegOp::store:
            case RegOp::store_pop:
                lanes[arg] = lanes[t];
                tags |= bit(arg);
                if (pop) tags &= static_cast<u8>(~bit(t));  // retain popped bytes, even for i=0
                break;
            case RegOp::exchange:
                if (i != 0) std::swap(lanes[t], lanes[arg]);
                break;
            case RegOp::negate:   lanes[t].bytes[9] ^= 0x80u; break;
            case RegOp::absolute: lanes[t].bytes[9] &= 0x7fu; break;
            }
            publish(next, insn.at(fip), tags);
            return Status::ok;
        }

        // Stage only a small status ledger. Never speculatively change lanes,
        // tags, FIP or RAM. No failed instruction can leave a ledger phase open.
        [[nodiscard]] Status begin(Insn insn, Ledger& next, bool push, u8& slot) noexcept {
            const Site where = insn.at(Site::whole_instruction);
            if (auto s = next.begin(); s != Status::ok) return refuse(where, s);
            slot = push ? static_cast<u8>((top() + 7u) & 7u) : top();
            const bool present = (unit_.occupied_ & bit(slot)) != 0;
            if (push && present) return refuse(where, pcode::FpStack::stack_overflow);
            if (!push && !present) return refuse(where, pcode::FpStack::stack_underflow);
            return Status::ok;
        }
        void publish(const Ledger& next, Site fip, u8 tags) noexcept {
            unit_.fp_ = next;
            unit_.occupied_ = tags;
            unit_.fip_ = fip.va;
            unit_.fip_site_ = fip;
        }

        template<class Encoding>
        [[nodiscard]] Status widen(Insn insn, u16 cvt, Encoding source, pcode::F80& value) noexcept {
            pcode::FpCodecFacts facts{};
            if (auto s = pcode::fp_widen_observed(source, value, facts); s != Status::ok)
                return refuse(insn.at(cvt), s);
            // Both wideners are exact. Like FpStatus::qualify_widen, admit
            // signed zero and finite normal input, not a denormal response.
            if (facts.input_subnormal) return refuse(insn.at(cvt), Ledger::unsupported);
            return Status::ok;
        }
        template<class Encoding, bool AllowInfinity = false>
        [[nodiscard]] Status read_real(Insn insn, u16 cvt, u16 mem, u32 ea, pcode::F80& value) noexcept {
            Encoding source{};
            if (auto s = ram_.load(insn.at(mem), ea, source.bits); s != Status::ok)
                return refuse(insn.at(mem), s);
            if constexpr (AllowInfinity) { // compares only; do not loosen FLD/arithmetic
                using namespace pcode::fp_arith_detail;
                using Bits = decltype(source.bits);
                constexpr Bits sign = Bits{1} << (8 * sizeof(Bits) - 1);
                constexpr Bits infinity = static_cast<Bits>(sizeof(Bits) == 4 ? 0x7f800000u : 0x7ff0000000000000ull);
                if ((source.bits & ~sign) == infinity) {
                    pack({unit, special, (source.bits & sign) != 0}, value);
                    return Status::ok;
                }
            }
            return widen(insn, cvt, source, value);
        }
        [[nodiscard]] Status push_exact(Insn insn, u16 fip, u16 cvt, Ledger& next,
                                        u8 slot, const pcode::F80& value) noexcept {
            if (auto s = next.admit_exact_result(); s != Status::ok) return refuse(insn.at(cvt), s);
            if (auto s = next.commit_with_top(top(), slot); s != Status::ok)
                return refuse(insn.at(Site::whole_instruction), s);
            unit_.physical_[slot] = value;
            publish(next, insn.at(fip), static_cast<u8>(unit_.occupied_ | bit(slot)));
            return Status::ok;
        }
        [[nodiscard]] Status literal(Insn insn, u16 fip, u16 cvt, pcode::F32 source) noexcept {
            Ledger next = unit_.fp_;
            u8 slot;
            if (auto s = begin(insn, next, true, slot); s != Status::ok) return s;
            pcode::F80 value{};
            if (auto s = widen(insn, cvt, source, value); s != Status::ok) return s;
            return push_exact(insn, fip, cvt, next, slot, value);
        }
        // Intel x87 load constants, not widenings of the IR's binary64 tokens.
        // All three are positive with RN = RU; RD and RZ select the predecessor.
        // Load at full extended precision regardless of PC, with no #P and C1=0.
        [[nodiscard]] Status log_literal(Insn insn, u16 fip, u16 cvt,
                                         pcode::fp_arith_detail::Value rn) noexcept {
            if (insn.length != 2 || fip != 0 || cvt != 1)
                return refuse(insn.at(Site::whole_instruction), pcode::FpStack::unsupported_shape);
            Ledger next = unit_.fp_;
            u8 slot;
            if (auto s = begin(insn, next, true, slot); s != Status::ok) return s;
            const auto rc = next.rounding();
            if (rc == Ledger::Rounding::down || rc == Ledger::Rounding::toward_zero) --rn.sig;
            pcode::F80 value;
            pcode::fp_arith_detail::pack(rn, value);
            return push_exact(insn, fip, cvt, next, slot, value);
        }
        template<class Encoding>
        [[nodiscard]] Status load(Insn insn, u16 fip, u16 cvt, u16 mem, u32 ea) noexcept {
            Ledger next = unit_.fp_;
            u8 slot;
            if (auto s = begin(insn, next, true, slot); s != Status::ok) return s;
            pcode::F80 value{};
            if (auto s = read_real<Encoding>(insn, cvt, mem, ea, value); s != Status::ok) return s;
            return push_exact(insn, fip, cvt, next, slot, value);
        }
        template<pcode::GuestMemoryWord Word>
        [[nodiscard]] Status load_integer(Insn insn, u16 fip, u16 cvt, u16 mem, u32 ea) noexcept {
            Ledger next = unit_.fp_;
            u8 slot;
            if (auto s = begin(insn, next, true, slot); s != Status::ok) return s;
            pcode::F80 value;
            if (auto s = read_integer<Word>(insn, mem, ea, value); s != Status::ok) return s;
            return push_exact(insn, fip, cvt, next, slot, value);
        }
        template<pcode::GuestMemoryWord Word>
        [[nodiscard]] Status read_integer(Insn insn, u16 mem, u32 ea, pcode::F80& value) noexcept {
            Word raw{};
            if (auto s = ram_.load(insn.at(mem), ea, raw); s != Status::ok)
                return refuse(insn.at(mem), s);

            // Exact regardless of PC/RC. Take the magnitude modulo the
            // source width (including INT64_MIN), then normalize without loss.
            if (raw != 0) {
                const bool negative = (raw >> (8 * sizeof(Word) - 1)) != 0;
                const std::uint64_t mag = negative ? pcode::int_sub(Word{}, raw) : raw;
                const int shift = std::countl_zero(mag);
                const int exp = pcode::fp_arith_detail::bias + 63 - shift;
                pcode::fp_arith_detail::pack({mag << shift, exp, negative}, value);
            } else {
                value = {};
            }
            return Status::ok;
        }
        template<class Word>
        [[nodiscard]] Status store_integer(Insn insn, u16 fip, u16 cvt, u16 mem, u32 ea) noexcept {
            const Site where = insn.at(Site::whole_instruction);
            // Optional ESP displacement, FIP, ROUND, seven copies, TRUNC, STORE.
            if ((insn.length != 4 && !(sizeof(Word) == 8 && (insn.length == 3 || insn.length == 7))) ||
                fip != (insn.length == 3 ? 0 : 1) || cvt != fip + 1u || mem != fip + 10u)
                return refuse(where, pcode::FpStack::unsupported_shape);
            Ledger next = unit_.fp_;
            u8 slot;
            if (auto s = begin(insn, next, false, slot); s != Status::ok) return s;
            Word bits;
            bool inexact, incremented;
            const auto numeric = pcode::fp_integer_store(unit_.physical_[slot], next.rounding(),
                                                          bits, inexact, incremented);
            if (numeric != Status::ok)
                return refuse(insn.at(numeric == pcode::fp_arith_detail::overflow ? mem - 1 : cvt),
                              Ledger::unsupported);
            const auto admit = inexact ? next.admit_inexact(incremented) : next.admit_exact_result();
            if (admit != Status::ok) return refuse(insn.at(cvt), admit);
            if (auto s = next.commit_with_top(slot, (slot + 1u) & 7u); s != Status::ok) return refuse(where, s);
            // The checked full-width RAM store is the last fallible action.
            if (auto s = ram_.store(insn.at(mem), ea, bits); s != Status::ok)
                return refuse(insn.at(mem), s);
            publish(next, insn.at(fip), static_cast<u8>(unit_.occupied_ & ~bit(slot)));
            return Status::ok;
        }
        template<class Encoding, bool Pop>
        [[nodiscard]] Status store(Insn insn, u16 fip, u16 cvt, u16 mem, u32 ea) noexcept {
            Ledger next = unit_.fp_;
            u8 slot;
            if (auto s = begin(insn, next, false, slot); s != Status::ok) return s;
            if (next.rounding() != Ledger::Rounding::nearest_even)
                return refuse(insn.at(cvt), Ledger::unsupported);
            Encoding value{};
            pcode::FpCodecFacts facts{};
            if (auto s = pcode::fp_narrow_observed(unit_.physical_[slot], value, facts); s != Status::ok)
                return refuse(insn.at(cvt), s);
            // Reject tininess BEFORE rounding, even when the delivered bits
            // would be min-normal. Do not synthesize underflow/overflow or #P.
            if (facts.input_subnormal || facts.tiny_before || facts.overflow)
                return refuse(insn.at(cvt), Ledger::unsupported);
            if (auto s = facts.inexact ? next.admit_inexact(facts.magnitude_up) : next.admit_exact_result();
                s != Status::ok) return refuse(insn.at(cvt), s);
            const auto committed = Pop ? next.commit_with_top(slot, (slot + 1u) & 7u) : next.commit();
            if (committed != Status::ok) return refuse(insn.at(Site::whole_instruction), committed);

            // GuestMemory validates both pages for the full deduced word
            // before any write. After it succeeds nothing fallible remains.
            if (auto s = ram_.store(insn.at(mem), ea, value.bits); s != Status::ok)
                return refuse(insn.at(mem), s);
            // FST retains every lane and tag. On FSTP the old ST0 bytes remain
            // in the now-empty physical lane (logical ST7).
            const auto tags = Pop ? static_cast<u8>(unit_.occupied_ & ~bit(slot)) : unit_.occupied_;
            publish(next, insn.at(fip), tags);
            return Status::ok;
        }
    };

    [[nodiscard]] Host with_memory(pcode::GuestMemory& ram) & noexcept { return Host(*this, ram); }

private:
    friend struct ScalarReturnBoundary;

    // Only the fused service boundary supplies these two synchronous operations:
    // compute an invariant result without mutating guest state, then retire its
    // already-staged call. No pending token can escape or be replayed.
    template<class Prepare, class Retire>
    [[nodiscard]] Status with_external_return(const Prepare& prepare, const Retire& retire) {
        Ledger next = fp_;
        if (const auto s = next.begin(); s != Status::ok) return s;
        if (next.masks() != 0x3fu || next.rounding() != Ledger::Rounding::nearest_even)
            return Ledger::unsupported;
        if (occupied_) return pcode::FpStack::unsupported_shape;  // every physical tag, not just ST(0)

        const auto value = prepare();
        if (!pcode::fp_arith_detail::unpack(value).accepted()) return Ledger::unsupported;
        const auto top = static_cast<u8>((next.status() >> 11) & 7u);
        const auto slot = static_cast<u8>((top + 7u) & 7u);
        // begin() staged unknown C0..C3; no rounding report, no guessed C1,
        // and no sticky change. Only reflect the virtual one-value stack push.
        if (const auto s = next.commit_with_top(top, slot); s != Status::ok) return s;

        retire();  // last fallible operation, including the architectural return-word store
        physical_[slot] = value;
        occupied_ = static_cast<u8>(1u << slot);
        fp_ = next;
        fip_.reset();
        fip_site_.reset();  // neither an import CALL nor its thunk is an x87 instruction
        return Status::ok;
    }

    Ledger fp_;
    std::array<pcode::F80, 8> physical_{};
    u8 occupied_{};
    std::optional<u32> fip_;
    std::optional<Site> fip_site_, fault_site_;
};

} // namespace whole
