#pragma once

#include "fp64_codec.hpp"
#include "fp_arith.hpp"
#include "fp_stack.hpp"
#include "fp_status.hpp"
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
        u32 fip{};
        std::array<pcode::F80, 8> physical{};  // Includes the contents of empty lanes.
    };

    [[nodiscard]] Status restore(const Image& image) noexcept {
        if (const auto s = fp_.restore(image.cw, image.sw); s != Status::ok) return s;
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
    // An uninitialized unit's storage is not an initialized guest snapshot.
    [[nodiscard]] Image snapshot() const noexcept {
        return {fp_.control(), fp_.status(), occupied_, fip_, physical_};
    }
    [[nodiscard]] std::optional<Site> fip_site() const noexcept { return fip_site_; }
    [[nodiscard]] std::optional<Site> last_fault_site() const noexcept { return fault_site_; }

    class Host {
    public:
        // Indices name pre-instruction ST registers. Reverse subtraction
        // computes src - dst, without changing the destination or pop order.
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
        [[nodiscard]] Status fldz(Insn insn, u16 fip, u16 cvt) noexcept {
            return literal(insn, fip, cvt, pcode::F32{0});
        }
        [[nodiscard]] Status fld1(Insn insn, u16 fip, u16 cvt) noexcept {
            return literal(insn, fip, cvt, pcode::F32{0x3f800000u});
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
        // Control transfers neither touch the stack nor advance FIP. Preserve
        // condition-code backing bits; these forms grant no status-word read.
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
            const auto& fp = unit_.fp_;
            if (!fp.initialized() || fp.active())
                return refuse(insn.at(Site::whole_instruction), Ledger::bad_phase);
            // Nonwaiting: pending exceptions neither block nor clear on store.
            if (auto s = ram_.store(insn.at(mem), ea, fp.control()); s != Status::ok)
                return refuse(insn.at(mem), s);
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

        [[nodiscard]] static bool binary_form(u16 fip, u16 calc, pcode::FpOp op, bool reverse) noexcept {
            return fip != Site::whole_instruction && calc != Site::whole_instruction &&
                   (op == pcode::FpOp::subtract ||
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
            const auto admit = inexact ? next.admit_inexact(incremented) : next.admit_exact_result();
            if (admit != Status::ok) return refuse(insn.at(calc), admit);
            const u8 t = top();
            const auto committed = pop ? next.commit_with_top(t, (t + 1u) & 7u) : next.commit();
            if (committed != Status::ok) return refuse(insn.at(Site::whole_instruction), committed);

            // A pop clears only the old top tag; its payload stays in place.
            const auto tags = pop ? static_cast<u8>(unit_.occupied_ & ~bit(t)) : unit_.occupied_;
            lane = result;
            publish(next, insn.at(fip), tags);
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
        template<class Encoding>
        [[nodiscard]] Status read_real(Insn insn, u16 cvt, u16 mem, u32 ea, pcode::F80& value) noexcept {
            Encoding source{};
            if (auto s = ram_.load(insn.at(mem), ea, source.bits); s != Status::ok)
                return refuse(insn.at(mem), s);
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
            Word raw{};
            if (auto s = ram_.load(insn.at(mem), ea, raw); s != Status::ok)
                return refuse(insn.at(mem), s);

            // FILD is exact regardless of PC/RC. Take the magnitude modulo the
            // source width (including INT64_MIN), then normalize without loss.
            pcode::F80 value{};
            if (raw != 0) {
                const bool negative = (raw >> (8 * sizeof(Word) - 1)) != 0;
                const std::uint64_t mag = negative ? pcode::int_sub(Word{}, raw) : raw;
                const int shift = std::countl_zero(mag);
                const auto sig = mag << shift;
                const int exp = 16383 + 63 - shift;
                for (unsigned i = 0; i < 8; ++i) value.bytes[i] = static_cast<u8>(sig >> (8 * i));
                value.bytes[8] = static_cast<u8>(exp);
                value.bytes[9] = static_cast<u8>((exp >> 8) | (negative ? 0x80 : 0));
            }
            return push_exact(insn, fip, cvt, next, slot, value);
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
    Ledger fp_;
    std::array<pcode::F80, 8> physical_{};
    u8 occupied_{};
    u32 fip_{};
    std::optional<Site> fip_site_, fault_site_;
};

} // namespace whole
