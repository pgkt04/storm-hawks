#pragma once

#include "program.hpp"
#include <bit>
#include <optional>

namespace whole {

enum class Service {
    system_filetime, process_id, thread_id, tick_count, performance_counter, performance_frequency,
    startup_info, interlocked_compare_exchange, interlocked_exchange, command_line,
    string_length, string_compare, string_token, memory_copy, memory_move, memory_set,
    lead_byte, set_app, get_fmode, get_commode, control_precision, module_file_name,
    allocate_new, allocate_array, canonicalize_path, resource_environment, long_divide,
    release_new, release_array, string_search, load_cursor, register_class,
    period_begin, period_end, time_get, move_secure,
    limits_max, limits_epsilon, floor_value, ceil_value,
    c_allocate, aligned_allocate, mutex_create,
    matrix_translation, matrix_scaling, matrix_transpose,
    matrix_product, normal_product, semaphore_create, current_thread
};

// Fused stdcall/cdecl boundary. The guest ESP has not yet been adjusted for
// the implicit return address. No host addresses or guest function pointers.
class Frame {
    u32 pointer;
    std::optional<u32> returned;
    std::optional<u32> returned_edx;

    void check(Status status) const {
        if (status != Status::ok) throw Fault{Stop::memory, site.va, status};
    }

    void non_aliasing(u32 address, std::size_t length) const {
        if (length && address < pointer && std::uint64_t(address) + length > pointer - 4)
            reject("access aliases the pending return slot");
    }

    template<class T>
    T read(u32 address) const {
        non_aliasing(address, sizeof(T));
        T value{};
        check(ram.load(site, address, value));
        return value;
    }

public:
    GuestMemory& ram;
    Site site;
    Environment& environment;

    Frame(Machine& m, Environment& env, Site instruction)
        : pointer(u32(Step(m, instruction.va, instruction.length).reg(esp, 4))),
          ram(m.ram), site(instruction), environment(env) {}

    [[noreturn]] void reject(const char* reason) const { throw Blocked{site.va, "service", reason}; }
    u32 stack_pointer() const { return pointer; }
    u32 arg(unsigned index) const {
        if (index > (UINT32_MAX - pointer) / 4) reject("argument address overflow");
        return get32(pointer + index * 4);
    }
    u8 get8(u32 address) const { return read<u8>(address); }
    u32 get32(u32 address) const { return read<u32>(address); }
    void write(u32 address, std::span<const u8> bytes) const {
        non_aliasing(address, bytes.size());
        check(ram.store_bytes(site, address, bytes));
    }
    void put32(u32 address, u32 value) const {
        non_aliasing(address, sizeof(value));
        check(ram.store(site, address, value));
    }
    void put64(u32 address, std::uint64_t value) const {
        non_aliasing(address, sizeof(value));
        check(ram.store(site, address, value));
    }
    void set_result(u32 value) { returned = value; returned_edx.reset(); }
    void set_result_pair(u32 low, u32 high) { returned = low; returned_edx = high; }
    bool has_result() const { return returned.has_value(); }
    u32 result() const { return returned.value(); }
    bool has_high_result() const { return returned_edx.has_value(); }
    u32 high_result() const { return returned_edx.value(); }
};

LocalInput sample_input();
void local_call(Client& m, u32 pc, Service service);

}  // namespace whole
