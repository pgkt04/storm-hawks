#pragma once

#include "call_policy.hpp"
#include "flag_state.hpp"
#include "guest_memory.hpp"
#include "predicates.hpp"
#include "shifts.hpp"
#include "word_ops.hpp"
#include "xmm_state.hpp"

#include <array>
#include <span>
#include <optional>

namespace pcode::integer {

inline constexpr unsigned esp = 16, flags_base = 0x200, flags_end = 0x215;
inline constexpr std::size_t shadow_depth = 256;

// Metadata for a non-numeric guest value; none of these fields is a guest GPR
// value. Only nonvolatile dword GPRs can carry it across a fused local service.
struct ImportDefinition {
    u32 owner{}, load_pc{}, slot{};
    unsigned reg_offset{};

    constexpr bool valid() const noexcept {
        return owner && load_pc && load_pc <= UINT32_MAX - 6 && slot && slot % 4 == 0 &&
               (reg_offset == 12 || reg_offset == 20 || reg_offset == 24 || reg_offset == 28);
    }
    constexpr bool overlaps(unsigned off, unsigned size) const noexcept {
        return owner && off < reg_offset + 4 && reg_offset < off + size;
    }
    constexpr bool operator==(const ImportDefinition&) const noexcept = default;
};

struct Registers {
    std::array<u8, 32> gpr{};
    std::array<u8, flags_end - flags_base> flags{};
    FlagState known;
    // One bit per byte. Startup bytes are known; a separate import tag
    // forbids numeric access even to otherwise known backing storage.
    u32 gpr_known = UINT32_MAX;
};

enum class Stop { exhausted, memory, undefined_flag, unknown_pc, bad_call, bad_return, unsupported, undefined_gpr };
struct Fault {
    Stop reason;
    u32 pc;
    Status memory = Status::ok;
    CallStatus call = CallStatus::unknown;
};

struct Transfer {
    u32 owner;
    u32 pc;
};

// There is deliberately no native address, function pointer or loader in a guest transfer.
struct Machine {
    Registers regs;
    XmmFile xmm{};
    std::optional<u32> mxcsr;
    GuestMemory ram;
    CallPolicy<shadow_depth> policy;
    std::array<u32, shadow_depth> callers{};
    Word remaining;

private:
    friend class Step;
    ImportDefinition opaque{};

public:
    u32 opaque_owner() const noexcept { return opaque.owner; }

    Machine(std::span<const CallEdge> permitted, Word text_lo, Word text_hi,
            Word stack_lo, Word stack_hi, Word budget)
        : policy(text_lo, text_hi, stack_lo, stack_hi, budget, permitted), remaining(budget) {}
};

// Each instruction is isolated until retirement. At most one RAM write is admitted.
class Step {
    Machine& machine;
    Registers next;
    Site site;
    u32 address = 0;
    Word value = 0;
    unsigned width = 0;
    bool clears_opaque = false;

    static constexpr u32 gpr_mask(unsigned off, unsigned size) noexcept {
        return ((u32{1} << size) - 1u) << off;
    }

    template<class T>
    Word read(u32 where) {
        T result{};
        auto status = machine.ram.load(site, where, result);
        if (status != Status::ok) throw Fault{Stop::memory, site.va, status};
        return result;
    }

public:
    Step(Machine& m, u32 pc, u8 length)
        : machine(m), next(m.regs), site{pc, length, Site::whole_instruction} {
        if (!m.remaining) throw Fault{Stop::exhausted, pc};
    }

    Word reg(unsigned off, unsigned size) const {
        if (!size || size > 4 || off > next.gpr.size() - size) throw Fault{Stop::unsupported, site.va};
        if (!clears_opaque && machine.opaque.overlaps(off, size)) throw Fault{Stop::unsupported, site.va};
        const u32 required = gpr_mask(off, size);
        if ((next.gpr_known & required) != required) throw Fault{Stop::undefined_gpr, site.va};
        Word word = 0;
        for (unsigned i = 0; i < size; ++i) word |= Word(next.gpr[off + i]) << (8 * i);
        return word;
    }

    void put(unsigned off, unsigned size, Word word) {
        if (!size || size > 4 || off > next.gpr.size() - size) throw Fault{Stop::unsupported, site.va};
        if (!clears_opaque && machine.opaque.overlaps(off, size)) {
            // A partial overwrite cannot materialize the other bytes of a
            // function identity. A full independent definition kills it.
            if (size != 4 || off != machine.opaque.reg_offset) throw Fault{Stop::unsupported, site.va};
            clears_opaque = true;
        }
        for (unsigned i = 0; i < size; ++i) next.gpr[off + i] = u8(word >> (8 * i));
        next.gpr_known |= gpr_mask(off, size);
    }

    template<unsigned off>
        requires(off < 32 && off % 4 == 0)
    void invalidate_gpr32() {
        // Undefined numeric output cannot preserve or replace a live function identity.
        if (!clears_opaque && machine.opaque.overlaps(off, 4))
            throw Fault{Stop::unsupported, site.va};
        next.gpr_known &= ~gpr_mask(off, 4);
    }

    void invalidate_volatile() noexcept {
        // EAX, ECX and EDX occupy the first twelve register bytes.
        next.gpr_known &= ~gpr_mask(0, 12);
    }

    void retire_import(ImportDefinition def) {
        if (!def.valid() || site.va != def.load_pc || site.length != 6 ||
            (machine.opaque.owner && (machine.opaque.owner != def.owner || machine.opaque.reg_offset != def.reg_offset)))
            throw Fault{Stop::unsupported, site.va};
        put(def.reg_offset, 4, 0);  // canonical storage, NOT a readable guest zero
        retire();
        machine.opaque = def;
    }

    bool holds_import(const ImportDefinition& def) const noexcept {
        if (clears_opaque || !def.valid() || machine.opaque != def) return false;
        for (unsigned i = 0; i < 4; ++i) if (next.gpr[def.reg_offset + i] != 0) return false;
        return true;
    }

    Word flag(unsigned off) const {
        if (!next.known.defined(off)) throw Fault{Stop::undefined_flag, site.va};
        return next.flags[off - flags_base];
    }

    void set_flag(unsigned off, Word bit) {
        next.known.define(off);
        if (!next.known.defined(off) || bit > 1) throw Fault{Stop::unsupported, site.va};
        next.flags[off - flags_base] = u8(bit);
    }

    void invalidate(unsigned off) { next.known.invalidate(off); }

    // Shift p-code selects an old flag only when the masked count is zero. An
    // unknown old flag is irrelevant otherwise, and stays unknown when it is not.
    Word prior_flag(unsigned off) const { return next.known.defined(off) ? next.flags[off - flags_base] : 0; }
    void keep_unknown(unsigned off, Word count) {
        if (!count && !machine.regs.known.defined(off)) next.known.invalidate(off);
    }

    Word load(Word where, unsigned size) {
        if (where > UINT32_MAX) throw Fault{Stop::memory, site.va, GuestMemory::wrap};
        if (width) {
            if (where == address && size == width) return value;
            throw Fault{Stop::unsupported, site.va};
        }
        switch (size) {
        case 1: return read<u8>(u32(where));
        case 2: return read<u16>(u32(where));
        case 4: return read<u32>(u32(where));
        case 8: return read<Word>(u32(where));
        default: throw Fault{Stop::unsupported, site.va};
        }
    }

    // A scalar pending write cannot be forwarded as a 16-byte operand.
    void load(Word where, GuestMemory::Bytes16& out) {
        if (where > UINT32_MAX) throw Fault{Stop::memory, site.va, GuestMemory::wrap};
        if (width) throw Fault{Stop::unsupported, site.va};
        const auto status = machine.ram.load(site, u32(where), out);
        if (status != Status::ok) throw Fault{Stop::memory, site.va, status};
    }

    void store(Word where, unsigned size, Word word) {
        if (width || where > UINT32_MAX) throw Fault{Stop::unsupported, site.va};
        address = u32(where);
        width = size;
        value = trunc_word(word, 8 * size);
    }

    void retire() {
        auto status = Status::ok;
        switch (width) {
        case 0: break;
        case 1: status = machine.ram.store(site, address, u8(value)); break;
        case 2: status = machine.ram.store(site, address, u16(value)); break;
        case 4: status = machine.ram.store(site, address, u32(value)); break;
        case 8: status = machine.ram.store(site, address, value); break;
        default: throw Fault{Stop::unsupported, site.va};
        }
        if (status != Status::ok) throw Fault{Stop::memory, site.va, status};
        machine.regs = next;
        if (clears_opaque) machine.opaque = {};
        --machine.remaining;
    }

    // Keep a packed write local to its instruction, not in every Step. RAM
    // checks the entire write before publishing it. With no pending scalar
    // store, the ordinary retirement below cannot fail.
    void retire(Word where, const GuestMemory::Bytes16& bytes) {
        if (width) throw Fault{Stop::unsupported, site.va};
        if (where > UINT32_MAX) throw Fault{Stop::memory, site.va, GuestMemory::wrap};
        const auto status = machine.ram.store_bytes(site, u32(where), bytes);
        if (status != Status::ok) throw Fault{Stop::memory, site.va, status};
        retire();
    }

    Transfer call(u32 owner, u32 target, u32 resume) {
        if (machine.opaque.owner) throw Fault{Stop::unsupported, site.va};
        const Word pointer = reg(esp, 4);
        if (pointer < 4) throw Fault{Stop::bad_call, site.va, Status::ok, CallStatus::stack_bounds};
        const auto status = machine.ram.check_word_store(site, u32(pointer - 4));
        if (status != Status::ok) throw Fault{Stop::memory, site.va, status};
        auto result = machine.policy.call(CallKind::direct, site.va, target, resume, pointer);
        if (result.status != CallStatus::ok) throw Fault{Stop::bad_call, site.va, Status::ok, result.status};
        machine.callers[machine.policy.depth() - 1] = owner;
        put(esp, 4, result.esp);
        store(result.esp, 4, resume);
        retire();
        return {target, target};
    }

    Transfer ret(unsigned cleanup, CallPolicy<shadow_depth>::ReturnHold release = {}) {
        if (machine.opaque.owner) throw Fault{Stop::unsupported, site.va};
        const auto pointer = reg(esp, 4);
        const auto result = machine.policy.ret(load(pointer, 4), pointer, cleanup, site.va, release);
        if (result.status != CallStatus::ok) throw Fault{Stop::bad_return, site.va, Status::ok, result.status};
        put(esp, 4, result.esp);
        retire();
        return {machine.callers[machine.policy.depth()], u32(result.pc)};
    }
};

} // namespace pcode::integer
