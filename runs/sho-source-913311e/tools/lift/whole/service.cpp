#include "allocation.hpp"
#include "atomic_abi.hpp"
#include "clock_boundary.hpp"
#include "core_crt.hpp"
#include "control_precision.hpp"
#include "lead_byte_ascii.hpp"
#include "long_divide.hpp"
#include "string_services.hpp"
#include "text_calls.hpp"
#include "win_paths.hpp"
#include "path_rules.hpp"
#include "getenv_res_path.hpp"

namespace whole {
namespace {
struct Signature {
    u32 arguments;
    bool cdecl;
    bool returns;
    bool returns_edx = false;
};

Signature signature(u32 pc, Service service) {
    switch (service) {
    case Service::command_line:
    case Service::tick_count:
    case Service::process_id:
    case Service::thread_id: return {0, false, true};
    case Service::system_filetime:
    case Service::startup_info: return {1, false, false};
    case Service::performance_counter:
    case Service::performance_frequency: return {1, false, true};
    case Service::interlocked_compare_exchange: return {3, false, true};
    case Service::interlocked_exchange: return {2, false, true};
    case Service::string_token: return {2, true, true};
    case Service::long_divide: return {2, true, true, true};
    case Service::lead_byte: return {1, true, true};
    case Service::set_app: return {1, true, false};
    case Service::module_file_name: return {3, false, true};
    case Service::canonicalize_path: return {2, false, true};
    case Service::resource_environment: return {1, true, true};
    case Service::allocate_new:
    case Service::allocate_array: return {1, true, true};
    case Service::get_fmode:
    case Service::get_commode: return {0, true, true};
    case Service::control_precision:
    case Service::memory_copy:
    case Service::memory_set:
    case Service::memory_move: return {3, true, true};
    default: throw Blocked{pc, "service", "not a declared direct import"};
    }
}

// Only the checked direct and sealed-register entry points select the encoding
// length. Both execute exactly the same guest stack, result and clobber rules.
void local_call_body(Client& m, Step& step, Site site, Service service) {
    const auto pc = site.va;
    const auto length = site.length;
    const auto abi = signature(pc, service);
    const auto pointer = u32(step.reg(esp, 4));
    const u32 bytes = abi.arguments * 4;
    if (!m.policy.fits_service(pointer, bytes))
        throw Fault{Stop::bad_call, pc, Status::ok, CallStatus::stack_bounds};
    const auto status = m.ram.check_word_store(site, pointer - 4);
    if (status != Status::ok) throw Fault{Stop::memory, pc, status};
    // Save the guest return word only after validation. The service frame cannot
    // alias its slot, so no read can observe the store in the wrong order.
    step.store(pointer - 4, 4, pc + length);
    Frame frame(m, m.environment, site);
    switch (service) {
    case Service::set_app:
    case Service::get_fmode:
    case Service::get_commode:
        core_crt::mode_service(frame, service);
        break;
    case Service::command_line:
        if (!m.environment.command_line_address) frame.reject("no guest command line");
        frame.set_result(m.environment.command_line_address);
        break;
    case Service::interlocked_compare_exchange:
    case Service::interlocked_exchange:
        atomic_service(frame, service);
        break;
    case Service::memory_copy:
    case Service::memory_set:
    case Service::memory_move:
    case Service::string_token:
        string_service(frame, service);
        break;
    case Service::allocate_new:
    case Service::allocate_array:
        reserve_storage(m, frame, service);
        break;
    case Service::module_file_name:
        win_paths::module_file_name(frame, m);
        break;
    case Service::resource_environment:
        getenv_res_path(frame, m);
        break;
    case Service::canonicalize_path:
        path_rules::canonicalize(frame, m);
        break;
    case Service::control_precision:
        control_precision(m, frame);
        break;
    case Service::lead_byte:
        lead_byte_service(frame);
        break;
    case Service::long_divide:
        long_divide(frame);
        break;
    case Service::startup_info:  // A constant record; no host state is involved.
        clock_service(frame, service);
        break;
    default:
        m.environment.input = sample_input();
        clock_service(frame, service);
    }
    if (frame.has_result() != abi.returns || frame.has_high_result() != abi.returns_edx)
        frame.reject("result does not match the service signature");
    if (!abi.cdecl) step.put(esp, 4, pointer + bytes);
    if (frame.has_result()) step.put(0, 4, frame.result());
    if (frame.has_high_result()) step.put(8, 4, frame.high_result());
    for (const unsigned off : {512u, 514u, 516u, 518u, 519u, 523u}) step.invalidate(off);
    step.retire();
    m.xmm = {};
}
}  // namespace

void local_call(Client& m, u32 pc, Service service) {
    const u8 length = (service == Service::memory_copy || service == Service::memory_set ||
                       service == Service::allocate_new || service == Service::allocate_array ||
                       service == Service::control_precision) ? 5 : 6;
    Step step(m, pc, length);
    local_call_body(m, step, {pc, length, Site::whole_instruction}, service);
}

void text_calls::invoke(Client& m, u32 owner, u32 pc, const Use& use) {
    constexpr u8 length = 2;  // FF /2, mod=11, no prefix
    const auto& def = use.definition;
    Step step(m, pc, length);
    if (!pc || pc > UINT32_MAX - length || pc != use.call_pc || owner != def.owner ||
        !step.holds_import(def))
        throw Blocked{pc, "CALL", "missing or mismatched string import definition"};
    local_call_body(m, step, {pc, length, Site::whole_instruction}, approved_service(def.slot, pc));
}

}  // namespace whole
