#include "atomic_abi.hpp"
#include "clock_boundary.hpp"
#include "string_services.hpp"

namespace whole {
namespace {
struct Signature {
    u32 arguments;
    bool cdecl;
    bool returns;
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
    case Service::memory_move: return {3, true, true};
    default: throw Blocked{pc, "service", "not a declared direct import"};
    }
}
}

void local_call(Client& m, u32 pc, Service service) {
    constexpr u8 length = 6;
    const Site site{pc, length, Site::whole_instruction};
    Step step(m, pc, length);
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
    case Service::command_line:
        if (!m.environment.command_line_address) frame.reject("no guest command line");
        frame.set_result(m.environment.command_line_address);
        break;
    case Service::interlocked_compare_exchange:
    case Service::interlocked_exchange:
        atomic_service(frame, service);
        break;
    case Service::memory_move:
    case Service::string_token:
        string_service(frame, service);
        break;
    default:
        m.environment.input = sample_input();
        clock_service(frame, service);
    }
    if (frame.has_result() != abi.returns) frame.reject("result does not match the service signature");
    if (!abi.cdecl) step.put(esp, 4, pointer + bytes);
    if (frame.has_result()) step.put(0, 4, frame.result());
    for (const unsigned off : {512u, 514u, 516u, 518u, 519u, 523u}) step.invalidate(off);
    step.retire();
    m.xmm = {};
}

}  // namespace whole
