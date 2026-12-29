#include "program.hpp"
#include <algorithm>
#include <iterator>
#include <utility>
#include "tls_layout.hpp"

namespace whole {

void initialize_thread(Client& machine, u32 stack_lo, u32 stack_hi, u32 entry) {
    constexpr auto page_size = GuestMemory::page_size;
    const Site init{entry, 0, Site::whole_instruction};
    machine.stack = {stack_lo, stack_hi};
    if (stack_hi <= stack_lo || stack_lo % page_size || stack_hi % page_size || stack_hi > command_page)
        throw Fault{Stop::unsupported, entry};
    for (u32 page = stack_lo; page < stack_hi; page += page_size) {
        const auto status = machine.ram.map_page(init, page, GuestMemory::Rights::read_write);
        if (status != Status::ok) throw Fault{Stop::memory, entry, status};
    }
    // NT_TIB.ExceptionList starts empty. No exception dispatch or callbacks.
    const std::array<u32, 7> tib{UINT32_MAX, stack_hi, stack_lo, 0, 0, 0, exception_list_address};
    const auto data = std::bit_cast<std::array<u8, sizeof(tib)>>(tib);
    auto status = machine.ram.map_page(init, exception_list_address, GuestMemory::Rights::read_write, data);
    if (status != Status::ok) throw Fault{Stop::memory, entry, status};
    // The loader supplies a single private thread and starts the x87 stack empty.
    // No host thread state is inherited. Later CRT precision changes are distinct.
    X87Unit::Image reset{};
    reset.cw = 0x037f;
    status = machine.x87.restore(reset);
    if (status != Status::ok) throw Fault{Stop::unsupported, entry, status};
    machine.mxcsr = 0x1f80u; // guest RNE, all SIMD exceptions masked
    // Logical user-mode profile: ID writable, interrupts enabled, IOPL zero.
    // Status flags remain unknown until an instruction defines them.
    constexpr FlagProfile profile{true, 0};
    if (!define_system_flags(machine.regs, profile, eflags::always_one | eflags::interrupt))
        throw Fault{Stop::unsupported, entry};
    machine.flag_profile = profile;
    for (unsigned i = 0; i < sizeof(stack_hi); ++i)
        machine.regs.gpr[esp + i] = u8(stack_hi >> (8 * i));
}

u32 tls_index(Step& s, u32 pc) {
    const auto index = s.load(tls32::index_binding.location.value, 4);
    if (index != tls32::module_index) throw Blocked{pc, "MOV", "foreign TLS module"};
    return u32(index);
}

u32 tls_block(Step& s, u32 pc, u32 vector, u32 index) {
    const auto slot = tls32::checked_slot({exception_list_address}, {vector}, index);
    if (!slot || tls_index(s, pc) != index || s.load(tls32::teb_vector.location.value, 4) != vector)
        throw Blocked{pc, "MOV", "unconfirmed TLS vector or index"};
    const auto block = s.load(slot->value, 4);
    if (block != tls32::block_page.base.value) throw Blocked{pc, "MOV", "unconfirmed TLS block"};
    return u32(block);
}

u32 tls_vector(Step& s, u32 pc) {
    const auto vector = tls32::vector_page.base.value;
    tls_block(s, pc, vector, tls32::module_index);
    return vector;
}

void load_command_cell(Client& machine, u32 pc) {
    Step s(machine, pc, 5);
    if (machine.environment.command_line_address != command_page + command_offset ||
        s.load(command_page, 4) != machine.environment.command_line_address)
        throw Blocked{pc, "MOV", "command-line cell unavailable"};
    s.put(0, 4, command_page);
    s.retire();
}

Transfer stop(u32 pc, const char* instruction, const char* reason) {
    throw Blocked{pc, instruction, reason};
}

Transfer dispatch(const Program& image, Client& machine, Transfer request) {
    const auto blocks = image.blocks;
    const auto after = std::upper_bound(blocks.begin(), blocks.end(), request.pc,
        [](u32 address, const Block& block) { return address < block.start; });
    if (after == blocks.begin()) return stop(request.pc, "dispatch", "unmapped address");
    const auto& block = *std::prev(after);
    if (request.pc >= block.end) return stop(request.pc, "dispatch", "unlisted bytes");
    if (!block.owner || request.owner != block.owner)
        return stop(request.pc, "dispatch", "orphan or cross-owner jump");
    if (const auto sealed = machine.opaque_owner(); sealed && block.owner != sealed)
        return stop(request.pc, "dispatch", "opaque register crossed its defining owner");
    return block.execute(machine, request.pc);
}

Transfer branch(u32 owner, u32 taken, u32 other, bool condition) {
    return {owner, condition ? taken : other};
}

Transfer call(Machine& machine, u32 owner, u32 pc, u32 target, u32 resume) {
    return Step(machine, pc, 5).call(owner, target, resume);
}

static startup_c::Registers observe(const Step& step) {
    return {u32(step.reg(12, 4)), u32(step.reg(esp, 4)),
            u32(step.reg(20, 4)), u32(step.reg(24, 4)), u32(step.reg(28, 4))};
}

static constexpr u32 c_startup_owner = 0x694ce9;

Transfer initialize_c(Client& m, u32 owner, u32 pc, u32 helper, u32 resume) {
    const startup_c::Call request{pc, helper, resume};
    if (request != startup_c::call_c || m.init || owner != c_startup_owner)
        return stop(pc, "CALL", "invalid C initializer request");
    Step step(m, pc, 5);
    // Include BOTH argument words below the enclosing shadow slot / SEH ceiling,
    // not just the architectural push slot somewhere inside global stack bounds.
    if (!m.policy.fits_service(step.reg(esp, 4), 2 * sizeof(u32)))
        throw Fault{Stop::bad_call, pc, Status::ok, CallStatus::stack_bounds};
    stage_external_clobbers(step);
    step.call(owner, helper, resume);
    m.forget_external_fp();
    auto& walk = m.init.emplace(m.ram, m.stack);
    const auto held = m.policy.hold_return();
    if (!held.depth()) return stop(pc, "CALL", "initializer requires an ordinary return frame");
    // The real CALL has retired; sampling its register snapshot is not another
    // instruction, even when that was the last unit of instruction budget.
    const auto result = walk.begin(request, observe(step), held.depth());
    if (auto* item = std::get_if<startup_c::EnterCallback>(&result)) {
        m.init_frame = held;
        return {u32(item->entry), u32(item->entry)};
    }
    return stop(pc, "CALL", "C table or entry frame mismatch");
}

Transfer ret(Client& m, u32 pc, u8 length, unsigned cleanup) {
    if (!m.init) {
        Step step(m, pc, length);
        if (!m.window || (pc != 0x401287 && pc != 0x4012a1) || cleanup || length != 1 ||
            m.policy.depth() != 2 || m.callers[1] != 0x4014b0)
            return step.ret(cleanup);
        const auto slot = u32(step.reg(esp, 4));
        if (!m.policy.direct_frame(0x4014e2, 0x401080, 0x4014e7, slot, 4)) return step.ret(cleanup);
        const auto result = u32(step.reg(0, 4));
        const auto next = step.ret(cleanup);
        // Never refresh an old cursor or field receipt. A subsequent RET
        // still retires normally, leaving the original shadow stamp stale.
        if (!m.window->command && m.window->cursors.bound_to(m.ram))
            m.window->command = WindowState::CommandReturn{slot, result, m.policy.remaining()};
        return next;
    }
    // Only a successful nested return or a checked intermediate callback returns
    // this receipt to the walk. Any fault here leaves the held frame unpoppable.
    const auto held = std::exchange(m.init_frame, {});
    if (!m.policy.holds(held) || m.callers[held.depth() - 1] != c_startup_owner)
        return stop(pc, "RET", "initializer lost its call frame or owner");
    Step step(m, pc, length);
    if (m.policy.depth() > held.depth()) {
        const auto next = step.ret(cleanup);
        m.init_frame = held;
        return next;
    }
    if (!m.policy.balanced_hold(held) || length != 1)
        return stop(pc, "RET", "initializer requires a balanced plain RET");
    const auto result = m.init->callback_return({pc, cleanup, held.depth(), observe(step), u32(step.reg(0, 4))});
    stage_external_clobbers(step);
    if (auto* item = std::get_if<startup_c::EnterCallback>(&result)) {
        step.retire(); // keep the outer return word and the same shadow frame
        m.forget_external_fp();
        m.init_frame = held;
        return {u32(item->entry), u32(item->entry)};
    }
    const auto* returned = std::get_if<startup_c::HelperReturn>(&result);
    if (!returned) return stop(pc, "RET", "initializer lost frame, table or saved register");
    step.put(0, 4, returned->eax);
    const auto next = step.ret(cleanup, held);
    m.forget_external_fp();
    m.init.reset();
    return next;
}

}  // namespace whole
