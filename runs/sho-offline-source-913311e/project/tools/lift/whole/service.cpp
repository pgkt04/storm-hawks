#include "allocation.hpp"
#include "scale_storage.hpp"
#include "window_services.hpp"
#include "tick_service.hpp"
#include "vector_frame.hpp"
#include "release_storage.hpp"
#include "atomic_abi.hpp"
#include "clock_boundary.hpp"
#include "time_stamp.hpp"
#include "core_crt.hpp"
#include "control_precision.hpp"
#include "lead_byte_ascii.hpp"
#include "long_divide.hpp"
#include "string_services.hpp"
#include "text_calls.hpp"
#include "win_paths.hpp"
#include "path_rules.hpp"
#include "getenv_res_path.hpp"
#include "crt_reserve.hpp"
#include "mutex_create.hpp"
#include "semaphore_create.hpp"
#include "thread_value.hpp"
#include "matrix_boundary.hpp"
#include "product_boundary.hpp"
#include "numeric_returns.hpp"

namespace whole {
// An effect of an already-qualified call, never a selector for an import or a
// site. The only caller owns the live Step, protected frame and retire closure.
struct ScalarReturnBoundary {
    template<class Retire>
    static void invoke(Client& m, Frame& frame, Service service, u32 arg_bytes, const Retire& retire) {
        if (m.init || m.init_frame.depth()) frame.reject("scalar return during initializer walk");
        const u32 sp = frame.stack_pointer();
        if (sp % 4 || std::uint64_t{m.stack.begin} + 4 > sp || std::uint64_t{sp} + arg_bytes > m.stack.end)
            throw Fault{Stop::bad_call, frame.site.va, Status::ok, CallStatus::stack_bounds};
        const auto s = m.x87.with_external_return([&] { return numeric_returns::prepare(frame, service, m); }, retire);
        if (s != Status::ok) throw Fault{Stop::unsupported, frame.site.va, s};
    }
};

namespace {
struct Signature {
    u32 arguments;
    bool cdecl;
    bool returns;
    bool returns_edx = false;
    unsigned result_width = 4;
};

Signature signature(u32 pc, Service service) {
    switch (service) {
    case Service::command_line:
    case Service::time_get:
    case Service::tick_count:
    case Service::process_id:
    case Service::current_thread:
    case Service::thread_id: return {0, false, true};
    case Service::system_filetime:
    case Service::startup_info: return {1, false, false};
    case Service::period_begin:
    case Service::period_end:
    case Service::performance_counter:
    case Service::performance_frequency: return {1, false, true};
    case Service::interlocked_compare_exchange: return {3, false, true};
    case Service::mutex_create: return {3, false, true};
    case Service::semaphore_create: return {4, false, true};
    case Service::matrix_translation:
    case Service::matrix_scaling: return {4, false, true};
    case Service::matrix_transpose: return {2, false, true};
    case Service::matrix_product:
    case Service::normal_product: return {3, false, true};
    case Service::register_class: return {1, false, true, false, 2}; // ATOM defines AX only
    case Service::load_cursor:
    case Service::interlocked_exchange: return {2, false, true};
    case Service::aligned_allocate:
    case Service::string_search:
    case Service::string_token: return {2, true, true};
    case Service::long_divide: return {2, true, true, true};
    case Service::move_secure: return {4, true, true};
    // The two result fields describe GPRs. These calls return on the x87 stack.
    case Service::limits_max:
    case Service::limits_epsilon: return {0, true, false};
    case Service::floor_value:
    case Service::ceil_value: return {2, true, false};
    case Service::lead_byte: return {1, true, true};
    case Service::set_app: return {1, true, false};
    case Service::module_file_name: return {3, false, true};
    case Service::canonicalize_path: return {2, false, true};
    case Service::resource_environment: return {1, true, true};
    case Service::c_allocate:
    case Service::allocate_new:
    case Service::allocate_array: return {1, true, true};
    case Service::release_new:
    case Service::release_array: return {1, true, false};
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
    const bool counts = service == Service::performance_counter || service == Service::period_begin ||
                        service == Service::time_get;
    const bool fixed = (counts || service == Service::performance_frequency) && m.flag_profile &&
                       m.flag_profile->counter != CounterProfile::absent && cpu_view::timestamp_feature(m.flag_profile, pc);
    // This is only a pending store. The frame forbids aliasing it and
    // retirement publishes it only after the sample and result checks.
    step.store(pointer - 4, 4, pc + length);
    Frame frame(m, m.environment, site);
    const auto finish = [&] {
        if (frame.has_result() != abi.returns || frame.has_high_result() != abi.returns_edx)
            frame.reject("result does not match the service signature");
        stage_external_clobbers(step);
        if (!abi.cdecl) step.put(esp, 4, pointer + bytes);
        if (frame.has_result()) step.put(0, abi.result_width, frame.result());
        if (frame.has_high_result()) step.put(8, 4, frame.high_result());
        step.retire();
        m.forget_external_fp();
    };
    const auto read_sample = [&] {
        const auto sample = sample_input();
        if (fixed && (counts ? !valid_counter(m, sample) : sample.frequency != clock_units::counter_frequency))
            frame.reject("invalid virtual counter sample");
        return sample;
    };
    const auto finish_sampled = [&](const LocalInput& sample) {
        finish();
        m.environment.input = sample;
        if (fixed && counts) m.counter_high_water = sample.counter;
    };
    switch (service) {
    case Service::limits_max:
    case Service::limits_epsilon:
    case Service::floor_value:
    case Service::ceil_value:
        ScalarReturnBoundary::invoke(m, frame, service, bytes, finish);
        return;
    case Service::load_cursor: {
        auto cursor = window_services::load(m, frame, step);
        frame.set_result(cursor.word());
        finish();
        m.window->cursor.emplace(cursor);
        return;
    }
    case Service::register_class: {
        auto pending = window_services::prepare(m, frame, step);
        frame.set_result(pending.word());
        finish();
        auto committed = m.window->classes.commit(std::move(pending));
        m.window->registered.emplace(std::get<class_window::Atom>(committed));
        return;
    }
    case Service::period_begin: {
        const auto request = period_services::Boundary::require_begin(m, frame, m.period);
        const auto sample = read_sample();
        const auto next = request.prepare(sample);
        finish_sampled(sample);
        m.period = next;
        return;
    }
    case Service::period_end: {
        const auto next = period_services::Boundary::end(m, frame, m.period);
        finish();
        m.period = next;
        return;
    }
    case Service::time_get: {
        tick_source::require_call(m, frame);
        const auto sample = read_sample();
        const auto next = tick_source::prepare(frame, m.period, m.tick, sample);
        finish_sampled(sample);
        m.tick = next;
        return;
    }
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
    case Service::string_search:
        app_strchr(m, frame);
        break;
    case Service::memory_copy:
    case Service::memory_set:
    case Service::memory_move:
    case Service::string_token:
        string_service(frame, service);
        break;
    case Service::allocate_new:
    case Service::allocate_array:
        if (pc == scale_storage::call_site) {
            scale_storage::reserve(m, frame, step, service);
            finish();
            m.scaled_move = vector_frame::retired_allocation(m, frame);
            return;
        }
        reserve_storage(m, frame, service);
        if (pc == ctor_pair::first && service == Service::allocate_new) {
            finish();
            m.ctor_receipt = ctor_pair::retired_first(m, frame);
            return;
        }
        break;
    case Service::c_allocate:
    case Service::aligned_allocate:
        crt_reserve(m, frame, service);
        break;
    case Service::mutex_create:
        mutex_create(m, frame);
        break;
    case Service::semaphore_create:
        semaphore_create(m, frame);
        break;
    case Service::current_thread:
        current_thread(m, frame);
        break;
    case Service::matrix_translation:
    case Service::matrix_scaling:
    case Service::matrix_transpose:
        matrix_boundary(m, frame, service);
        break;
    case Service::matrix_product:
    case Service::normal_product:
        product_boundary(m, frame, service);
        break;
    case Service::move_secure:
        vector_frame::move(m, frame);
        break;
    case Service::release_new:
    case Service::release_array:
        if (!storage_permitted(m, pc, service, 0)) frame.reject("unconfirmed storage release");
        release_storage(m, frame, service);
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
        clock_service(frame, service, m.environment.input);
        break;
    default: {
        const auto sample = read_sample();
        clock_service(frame, service, sample);
        finish_sampled(sample);
        return;
    }
    }
    finish();
}
}  // namespace

void local_call(Client& m, u32 pc, Service service) {
    const u8 length = (service == Service::memory_copy || service == Service::memory_set ||
                       service == Service::allocate_new || service == Service::allocate_array ||
                       service == Service::release_new || service == Service::release_array ||
                       service == Service::control_precision || service == Service::floor_value ||
                       service == Service::matrix_translation || service == Service::matrix_scaling ||
                       service == Service::matrix_transpose || service == Service::matrix_product ||
                       service == Service::normal_product) ? 5 : 6;
    Step step(m, pc, length);
    local_call_body(m, step, {pc, length, Site::whole_instruction}, service);
}

void text_calls::invoke(Client& m, u32 owner, u32 pc, const Use& use) {
    constexpr u8 length = 2;  // FF /2, mod=11, no prefix
    const auto& def = use.definition;
    Step step(m, pc, length);
    if (!pc || pc > UINT32_MAX - length || pc != use.call_pc || owner != def.owner ||
        (pc >= 0x623e00 && pc < 0x624125 && !(def == slash && pc == 0x623e4f)) ||
        !step.holds_import(def))
        throw Blocked{pc, "CALL", "missing or mismatched string import definition"};
    const auto service = def == slash && pc == 0x623e4f ? Service::string_search : approved_service(def.slot, pc);
    local_call_body(m, step, {pc, length, Site::whole_instruction}, service);
}

}  // namespace whole
