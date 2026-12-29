#pragma once

#include <cstdint>

// Address arithmetic for the two structurally verified SEH4 frame helpers. This is a checker:
// it reads no guest memory, changes no shadow state and grants no transfer. Whether a RET belongs
// to a supported helper is decided by return_frame.py from the whole P-Code body, not here.
namespace whole::return_frame {

using u32 = std::uint32_t;
using Word = std::uint64_t;

enum class Verdict {
    ok, bad_stack, misaligned, bad_frame_size, outside_stack, not_enclosed, unbalanced,
    wrong_slot, wrong_resume
};

// Half-open guest byte interval.
struct Stack {
    Word begin;
    Word end;
};

// Trusted inputs: shadow slots and the frame size decoded from the caller's constant PUSH.
// Never fill these from the guest EBP or guest stack words that are being checked.
struct Frame {
    Word enclosing;  // the caller's own shadow return slot, or its recorded entry ESP at depth one
    Word entry;      // the helper's shadow return slot
    Word size;       // constant local size
};

struct [[nodiscard]] Plan {
    Verdict verdict;
    Word return_slot;
    Word next_esp;
    Word frame_base;
};

inline constexpr Word word = 4;
inline constexpr Word address_end = Word{1} << 32;
inline constexpr Word minimum_size = 8;       // smaller locals alias the helper's saved registers
inline constexpr Word entry_to_caller = 12;   // PUSH size, PUSH table, CALL
inline constexpr Word open_shift = 28;        // seven words below the entry slot, besides the locals
inline constexpr Word base_to_close = 36;     // balanced close entry, besides the locals

constexpr Plan refuse(Verdict why) noexcept { return {why, 0, 0, 0}; }

constexpr Verdict validate(Stack stack, Frame frame) noexcept {
    if (stack.begin >= stack.end || stack.end > address_end) return Verdict::bad_stack;
    if (stack.begin % word || stack.end % word || frame.enclosing % word || frame.entry % word || frame.size % word)
        return Verdict::misaligned;
    if (frame.size < minimum_size || frame.size >= stack.end - stack.begin) return Verdict::bad_frame_size;
    if (frame.enclosing > stack.end || frame.enclosing >= address_end || frame.entry < stack.begin ||
        frame.entry >= frame.enclosing)
        return Verdict::outside_stack;
    return Verdict::ok;
}

constexpr Plan plan_open(Stack stack, Frame frame) noexcept {
    if (const auto why = validate(stack, frame); why != Verdict::ok) return refuse(why);
    if (frame.enclosing - frame.entry != entry_to_caller) return refuse(Verdict::not_enclosed);
    const Word below = open_shift + frame.size;
    if (frame.entry - stack.begin < below) return refuse(Verdict::outside_stack);
    const Word slot = frame.entry - below;
    return {Verdict::ok, slot, slot + word, frame.enclosing - word};
}

// Requires the body to have restored the stack depth left by the open helper; otherwise the
// helper would reload EBX, ESI and EDI from the wrong words even though its RET slot is right.
constexpr Plan plan_close(Stack stack, Frame frame) noexcept {
    if (const auto why = validate(stack, frame); why != Verdict::ok) return refuse(why);
    if (frame.enclosing - frame.entry != word + base_to_close + frame.size) return refuse(Verdict::unbalanced);
    return {Verdict::ok, frame.enclosing - word, frame.enclosing, frame.enclosing - word};
}

// esp and resume are the pre-RET guest ESP and the bounds-checked dword stored there.
constexpr Verdict check(const Plan& plan, Word shadow_resume, Word esp, Word resume) noexcept {
    if (plan.verdict != Verdict::ok) return plan.verdict;
    if (esp != plan.return_slot) return Verdict::wrong_slot;
    return resume == shadow_resume ? Verdict::ok : Verdict::wrong_resume;
}

}  // namespace whole::return_frame
