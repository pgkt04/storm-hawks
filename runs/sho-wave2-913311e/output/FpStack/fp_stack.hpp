#pragma once

#include "pcode_runtime.hpp"

#include <algorithm>

namespace pcode {

// Physical x87 stack state (TOP, empty/non-empty tags) for the x87_begin /
// x87_commit / x87_abort part of Host. Register bytes stay in RegisterFile at
// the Ghidra offsets: ST(i) = register:0x1100 + 0x10*i, 10 bytes, logical order.
// ST(i) is physical R((TOP + i) & 7).
//
// Only instructions that succeed without a stack fault are supported. Empty
// operands and overflow are refused before any change, masked or not; the
// architectural response (IE, SF, C1, QNaN) is not produced. Control and status
// words, FOP, FDP and selectors belong to the enclosing host.
//
// x87_commit cannot return a Status. A mismatch there sets fault(), which is
// permanent and refuses every later x87_begin. The host must check fault() after
// each commit; once set, the guest state must be discarded.
class FpStack {
public:
    static constexpr u32 st_base = 0x1100;
    static constexpr u32 st_stride = 0x10;

    static constexpr Status stack_overflow = static_cast<Status>(0x260);
    static constexpr Status stack_underflow = static_cast<Status>(0x261);
    static constexpr Status unsupported_shape = static_cast<Status>(0x262);
    static constexpr Status bad_state = static_cast<Status>(0x263);
    static constexpr Status bad_phase = static_cast<Status>(0x264);
    static constexpr Status image_mismatch = static_cast<Status>(0x265);

    // Bit p of occupied is set when physical register Rp is not empty (the
    // FXSAVE abridged tag byte). There is no default: the caller states both.
    constexpr FpStack(u8 top, u8 occupied) noexcept
        : top_(static_cast<u8>(top & 7u)), occupied_(occupied),
          fault_(top > 7 ? bad_state : Status::ok) {}

    // Stack part of FNINIT: TOP = 0, all registers empty, contents unchanged.
    [[nodiscard]] static constexpr FpStack fninit() noexcept { return FpStack(0, 0); }

    [[nodiscard]] constexpr u8 top() const noexcept { return top_; }
    [[nodiscard]] constexpr u8 occupied() const noexcept { return occupied_; }
    [[nodiscard]] constexpr bool active() const noexcept { return open_; }
    [[nodiscard]] constexpr Status fault() const noexcept { return fault_; }

    // fsw with its TOP field (bits 11..13) replaced; all other bits kept.
    [[nodiscard]] constexpr u16 status_word(u16 fsw) const noexcept {
        return static_cast<u16>((fsw & ~0x3800u) | (static_cast<u32>(top_) << 11));
    }

    // A host must call this before float_add/float_mult. FADDP/FMULP ST(0),ST(0)
    // has the same X87Shape as FSTP m32, but changes the popped register, so its
    // stale contents cannot be recovered at commit.
    [[nodiscard]] constexpr Status arithmetic_status() const noexcept {
        if (fault_ != Status::ok) return fault_;
        if (!open_) return bad_phase;
        return shape_.stack_delta < 0 && shape_.st_read == 1 ? unsupported_shape : Status::ok;
    }

    template <std::size_t Size>
    [[nodiscard]] constexpr Status x87_begin(Site site, X87Shape shape,
                                             const RegisterFile<Size>& s) noexcept {
        static_assert(Size >= st_base + image_size);
        if (fault_ != Status::ok) return fault_;
        if (open_ || site.op != Site::whole_instruction) return fail(bad_phase);
        if (aborted_) {
            // The aborted instruction must have left every ST register as it was.
            for (u32 i = 0; i < 8; ++i)
                if (!same(before_.data() + st_stride * i, st(s, i))) return fail(image_mismatch);
            aborted_ = false;
        }
        if (!representable(shape)) return unsupported_shape;
        const u8 present = std::rotr(occupied_, top_);  // bit i: ST(i) is not empty
        if (shape.st_read & ~present) return stack_underflow;
        if (shape.stack_delta > 0 && (present & 0x80u)) return stack_overflow;
        std::copy_n(s.bytes.data() + st_base, image_size, before_.data());
        site_ = site;
        shape_ = shape;
        open_ = true;
        return Status::ok;
    }

    // The shape does not say which registers were written. Every register that is
    // not a declared operand must therefore hold its old value at its new index.
    template <std::size_t Size>
    constexpr void x87_commit(Site site, X87Shape shape, RegisterFile<Size>& s) noexcept {
        static_assert(Size >= st_base + image_size);
        if (fault_ != Status::ok) return;
        if (!open_ || !same_instruction(site) || site.op != Site::whole_instruction ||
            shape.stack_delta != shape_.stack_delta || shape.st_read != shape_.st_read) {
            fail(bad_phase);
            return;
        }
        const int delta = shape.stack_delta;
        for (int i = 0; i < 8; ++i) {
            const int moved = i + delta;
            if (moved < 0 || moved > 7) continue;  // popped, or overwritten by the push
            if (delta <= 0 && (shape.st_read >> i & 1)) continue;  // operand may be the result
            if (!same(before_.data() + st_stride * static_cast<u32>(i),
                      st(s, static_cast<u32>(moved)))) {
                fail(image_mismatch);
                return;
            }
        }
        if (delta < 0) {
            // P-Code leaves ST7 as a copy of the new ST6. Hardware exposes the
            // popped register there: empty, contents retained.
            if (!same(st(s, 6), st(s, 7))) {
                fail(image_mismatch);
                return;
            }
            std::copy_n(before_.data(), sizeof(F80), s.bytes.data() + st_base + st_stride * 7);
            occupied_ = static_cast<u8>(occupied_ & ~(1u << top_));
            top_ = static_cast<u8>((top_ + 1u) & 7u);
        } else if (delta > 0) {
            top_ = static_cast<u8>((top_ + 7u) & 7u);
            occupied_ = static_cast<u8>(occupied_ | 1u << top_);
        }
        open_ = false;
    }

    // Emitted code restores the registers first. This call has no access to them,
    // so the next x87_begin checks the restoration.
    constexpr void x87_abort(Site site) noexcept {
        if (fault_ != Status::ok) return;
        if (!open_ || !same_instruction(site)) {
            fail(bad_phase);
            return;
        }
        open_ = false;
        aborted_ = true;
    }

private:
    static constexpr std::size_t image_size = 7 * st_stride + sizeof(F80);

    // Data instructions that push or pop at most once. A shape without ST(0) as
    // operand on a non-push (FFREE, FINCSTP, FNINIT, FLDCW, ...) hides its tag or
    // control effect; FCOMPP pops twice.
    [[nodiscard]] static constexpr bool representable(X87Shape shape) noexcept {
        const int reads = std::popcount(shape.st_read);
        if (shape.stack_delta == 1) return reads <= 1;
        return (shape.stack_delta == 0 || shape.stack_delta == -1) &&
               (shape.st_read & 1u) && reads <= 2;
    }
    template <std::size_t Size>
    [[nodiscard]] static constexpr const u8* st(const RegisterFile<Size>& s, u32 i) noexcept {
        return s.bytes.data() + st_base + st_stride * i;
    }
    [[nodiscard]] static constexpr bool same(const u8* a, const u8* b) noexcept {
        return std::equal(a, a + sizeof(F80), b);
    }
    [[nodiscard]] constexpr bool same_instruction(Site site) const noexcept {
        return site.va == site_.va && site.length == site_.length;
    }
    constexpr Status fail(Status status) noexcept {
        open_ = false;
        return fault_ = status;
    }

    std::array<u8, image_size> before_{};  // meaningful only while open_ or aborted_
    Site site_{};
    X87Shape shape_{};
    u8 top_;
    u8 occupied_;
    bool open_ = false;
    bool aborted_ = false;
    Status fault_;
};

}  // namespace pcode
