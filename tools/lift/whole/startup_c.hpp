#pragma once

#include "guest_memory.hpp"

#include <array>
#include <cstddef>
#include <optional>
#include <variant>

// Guest-side schedule of the one MSVCR80 _initterm_e call in the client, for its two C callbacks.
// It only reads guest words and checks them. It writes nothing, holds no function pointer and
// cannot transfer control: an EnterCallback still has to pass the caller's own dispatch checks.
//
// Both callbacks share the helper's own return slot. The CALL at call_c.site already put the
// genuine resume there, so no return address inside MSVCR80 is invented and no word is pushed.
// Before a callback executes its RET the owner calls callback_return() instead:
//   EnterCallback  leave ESP, the guest stack and the shadow frame alone; continue at the entry
//   HelperReturn   execute that same RET through the ordinary shadow policy, EAX untouched
//   Refused        stop; the walk stays refused
namespace whole::startup_c {

using pcode::GuestMemory;
using pcode::u32;

struct Call {
    u32 site, target, resume;
    constexpr bool operator==(const Call&) const = default;
};

// Facts of the pinned image; there is deliberately no way to supply another profile.
inline constexpr Call call_c{0x00694d78, 0x00695734, 0x00694d7d};    // _initterm_e
inline constexpr Call call_cpp{0x00694da1, 0x0069572e, 0x00694da6};  // _initterm: never modelled
inline constexpr u32 table_begin = 0x008a68d4, table_end = 0x008a68e0;

enum class Callback : u32 { runtime_setup = 0x00694ec8, sse2_probe = 0x006958aa };

struct Slot {
    u32 word;         // zero is a real slot that is skipped, not a terminator
    u32 return_site;  // the only RET in the callback body
};
inline constexpr std::array<Slot, 3> table{{
    {0, 0},
    {u32(Callback::runtime_setup), 0x00694fa9},
    {u32(Callback::sse2_probe), 0x006958b6},
}};
static_assert(table_end - table_begin == table.size() * sizeof(u32));

struct Stack { u32 begin, end; };  // trusted half-open bounds, never taken from guest words
// EAX is an output of the callback, not part of the saved entry contract.
struct Registers { u32 ebx, esp, ebp, esi, edi; };

// State just before a callback RET. depth counts shadow frames, including the helper's.
struct Return {
    u32 site;
    u32 cleanup;
    std::size_t depth;
    Registers regs;
    u32 eax;
};

enum class Refusal {
    constructor_dispatch, wrong_phase, wrong_call, bad_depth, bad_stack, unreadable,
    wrong_resume, wrong_arguments, wrong_table, wrong_return_site, wrong_slot, lost_register
};

struct Refused {
    Refusal why;
    pcode::Status memory = pcode::Status::ok;  // set for unreadable only
};
struct EnterCallback { Callback entry; };
struct HelperReturn { u32 eax; };  // the last callback's observed result, zero or not
using Result = std::variant<Refused, EnterCallback, HelperReturn>;

class Walk {
public:
    Walk(GuestMemory& ram, Stack stack) noexcept : ram_(ram), stack_(stack) {}
    Walk(const Walk&) = delete;
    Walk& operator=(const Walk&) = delete;

    // State just after the CALL: regs.esp addresses the pushed resume, depth includes its frame.
    [[nodiscard]] Result begin(const Call& seen, const Registers& regs, std::size_t depth) noexcept {
        // Any part of the constructor call is enough, before phase or guest memory matters.
        if (seen.site == call_cpp.site || seen.target == call_cpp.target || seen.resume == call_cpp.resume)
            return refuse(Refusal::constructor_dispatch);
        if (phase_ != Phase::fresh) return refuse(Refusal::wrong_phase);
        if (seen != call_c) return refuse(Refusal::wrong_call);
        if (!depth) return refuse(Refusal::bad_depth);
        if (stack_.begin >= stack_.end || regs.esp % sizeof(u32) || regs.esp < stack_.begin ||
            regs.esp >= stack_.end || stack_.end - regs.esp < frame_size)
            return refuse(Refusal::bad_stack);
        entry_ = regs;
        depth_ = depth;
        if (const auto bad = check_guest()) return refuse(*bad);
        return next(0);
    }

    [[nodiscard]] Result callback_return(const Return& seen) noexcept {
        if (phase_ != Phase::in_callback) return refuse(Refusal::wrong_phase);
        if (seen.site != table[index_].return_site || seen.cleanup)
            return refuse(Refusal::wrong_return_site);
        if (seen.depth != depth_) return refuse(Refusal::bad_depth);
        if (seen.regs.esp != entry_.esp) return refuse(Refusal::wrong_slot);
        if (seen.regs.ebx != entry_.ebx || seen.regs.ebp != entry_.ebp ||
            seen.regs.esi != entry_.esi || seen.regs.edi != entry_.edi)
            return refuse(Refusal::lost_register);
        if (const auto bad = check_guest()) return refuse(*bad);
        if (!seen.eax && index_ + 1 < table.size()) return next(index_ + 1);
        phase_ = Phase::finished;
        return HelperReturn{seen.eax};
    }

private:
    enum class Phase { fresh, in_callback, finished, refused };
    static constexpr u32 frame_size = 3 * sizeof(u32);  // resume, begin, end
    static_assert(table.back().word != 0);              // so a finished walk always has a real EAX

    GuestMemory& ram_;
    Stack stack_;
    Registers entry_{};
    std::size_t depth_ = 0, index_ = 0;
    Phase phase_ = Phase::fresh;

    Result refuse(Refused why) noexcept {
        phase_ = Phase::refused;
        return why;
    }
    Result refuse(Refusal why) noexcept { return refuse(Refused{why}); }

    Result next(std::size_t index) noexcept {
        while (!table[index].word) ++index;  // bounded: the last slot is nonzero
        index_ = index;
        phase_ = Phase::in_callback;
        return EnterCallback{Callback(table[index].word)};
    }

    std::optional<Refused> expect(u32 address, u32 wanted, Refusal why) noexcept {
        u32 word = 0;
        const pcode::Site site{call_c.site, 5, pcode::Site::whole_instruction};
        if (const auto status = ram_.load(site, address, word); status != pcode::Status::ok)
            return Refused{Refusal::unreadable, status};
        if (word != wanted) return Refused{why};
        return std::nullopt;
    }

    // The whole frame and table, on entry and again at each callback return.
    std::optional<Refused> check_guest() noexcept {
        if (auto bad = expect(entry_.esp, call_c.resume, Refusal::wrong_resume)) return bad;
        if (auto bad = expect(entry_.esp + 4, table_begin, Refusal::wrong_arguments)) return bad;
        if (auto bad = expect(entry_.esp + 8, table_end, Refusal::wrong_arguments)) return bad;
        u32 address = table_begin;
        for (const auto& slot : table) {
            if (auto bad = expect(address, slot.word, Refusal::wrong_table)) return bad;
            address += sizeof(u32);
        }
        return std::nullopt;
    }
};

}  // namespace whole::startup_c
