#pragma once

#include "fp64_codec.hpp"
#include "fp_stack.hpp"
#include "fp_status.hpp"
#include "guest_memory.hpp"

#include <array>
#include <optional>

namespace whole {

// The six scalar forms proved by x87_shapes. No inferred reset state, host FP,
// logical-register shuffles, or owned RAM. This is not a general x87 device.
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
    [[nodiscard]] bool initialized() const noexcept { return fp_.initialized(); }
    // An uninitialized unit's storage is not an initialized guest snapshot.
    [[nodiscard]] Image snapshot() const noexcept {
        return {fp_.control(), fp_.status(), occupied_, fip_, physical_};
    }
    [[nodiscard]] std::optional<Site> fip_site() const noexcept { return fip_site_; }
    [[nodiscard]] std::optional<Site> last_fault_site() const noexcept { return fault_site_; }

    class Host {
    public:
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
        [[nodiscard]] Status fstp_m32(Insn insn, u16 fip, u16 cvt, u16 mem, u32 ea) noexcept {
            return store<pcode::F32>(insn, fip, cvt, mem, ea);
        }
        [[nodiscard]] Status fstp_m64(Insn insn, u16 fip, u16 cvt, u16 mem, u32 ea) noexcept {
            return store<pcode::F64>(insn, fip, cvt, mem, ea);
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
        [[nodiscard]] Status push(Insn insn, u16 fip, u16 cvt, Ledger& next,
                                  u8 slot, Encoding source) noexcept {
            pcode::F80 value{};
            pcode::FpCodecFacts facts{};
            if (auto s = pcode::fp_widen_observed(source, value, facts); s != Status::ok)
                return refuse(insn.at(cvt), s);
            // Both wideners are exact. Like FpStatus::qualify_widen, admit
            // signed zero and finite normal input, not a denormal response.
            if (facts.input_subnormal) return refuse(insn.at(cvt), Ledger::unsupported);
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
            return push(insn, fip, cvt, next, slot, source);
        }
        template<class Encoding>
        [[nodiscard]] Status load(Insn insn, u16 fip, u16 cvt, u16 mem, u32 ea) noexcept {
            Ledger next = unit_.fp_;
            u8 slot;
            if (auto s = begin(insn, next, true, slot); s != Status::ok) return s;
            Encoding source{};
            if (auto s = ram_.load(insn.at(mem), ea, source.bits); s != Status::ok)
                return refuse(insn.at(mem), s);
            return push(insn, fip, cvt, next, slot, source);
        }
        template<class Encoding>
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
            if (auto s = next.commit_with_top(slot, (slot + 1u) & 7u); s != Status::ok)
                return refuse(insn.at(Site::whole_instruction), s);

            // GuestMemory validates both pages for the full deduced word
            // before any write. After it succeeds nothing fallible remains.
            if (auto s = ram_.store(insn.at(mem), ea, value.bits); s != Status::ok)
                return refuse(insn.at(mem), s);
            publish(next, insn.at(fip), static_cast<u8>(unit_.occupied_ & ~bit(slot)));
            // Do not clear the old ST0: its now-empty bytes are logical ST7.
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
