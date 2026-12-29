#pragma once

#include "integer/machine.hpp"
#include "integer/xmm_ops.hpp"
#include "table_branch.hpp"
#include "x87_unit.hpp"
#include "startup_c.hpp"
#include "command_guard.hpp"
#include "flag_pair.hpp"
#include "stream_words.hpp"
#include "class_window.hpp"
#include "period_model.hpp"
#include "tick_history.hpp"
#include "scaled_move_receipt.hpp"
#include "ctor_receipt.hpp"
#include "mutex_guest.hpp"
#include "thread_issuer.hpp"
#include "npos_page.hpp"
#include <optional>

namespace whole {
using namespace pcode;
using namespace pcode::integer;

struct LocalInput {
    std::uint64_t filetime{}, ticks_ms{}, counter{}, frequency{};
    u32 process_id{}, thread_id{};
};
struct Environment {
    LocalInput input{};
    u32 command_line_address{}, token_cursor{};
    std::optional<command_guard::Profile> path_profile{};
};
enum class Service;
struct StorageRule {
    u32 pc;
    u32 size;  // literal new/new[] argument; deallocation takes a pointer instead
    Service service;
};
std::span<const StorageRule> storage_rules() noexcept;

// These receipts are not guest words. A pair of plausible stack arguments
// cannot stand in for the observed command return or the cursor field store.
struct WindowState {
    struct CommandReturn { u32 slot, result; Word stamp; };
    cursor_resource::Table cursors;
    class_window::Registry classes;
    std::optional<CommandReturn> command;
    std::optional<cursor_resource::Table::Handle> cursor;
    std::optional<class_window::Atom> registered;
    bool field_stored{};

    WindowState(GuestMemory& ram, cursor_resource::Directory directory)
        : cursors(ram, directory), classes(cursors) {}
};

struct Client : Machine {
    using Machine::Machine;
    Environment environment{};
    std::span<const StorageRule> storage;
    X87Unit x87;
    std::optional<FlagProfile> flag_profile;
    std::span<const u8> module_paths;
    std::optional<VfsReader> resources;
    std::optional<StreamWords> descriptors;
    std::optional<WindowState> window;
    std::optional<mutex_guest::State> mutexes;
    std::optional<thread_value::Issuer> thread_ref;
    std::optional<npos_guest::Page> npos;
    period_model::State period{};
    tick_source::History tick{};
    std::uint64_t counter_high_water{};
    vector_frame::ScaledReceipt scaled_move;
    ctor_pair::Receipt ctor_receipt;
    startup_c::Stack stack{};
    // Walk borrows this Client's RAM. In-place, nonmoving storage keeps the
    // borrow valid and needs no allocation on the initializer path.
    std::optional<startup_c::Walk> init;
    CallPolicy<shadow_depth>::ReturnHold init_frame{};

    void forget_external_fp() noexcept {
        xmm = {};
        x87.forget_conditions();
    }
};

// Apply before publishing declared result registers. A refused Step does not
// invalidate the original registers, flags or any nonnumeric import tag.
inline void stage_external_clobbers(Step& step) noexcept {
    step.invalidate_volatile();
    for (const unsigned off : {512u, 514u, 516u, 518u, 519u, 523u}) step.invalidate(off);
}

// Only generated functions appear in this table. A guest address is never a host address.
struct Block {
    u32 start;
    u32 end;
    u32 owner;
    Transfer (*execute)(Client&, u32);
};

struct Program {
    u32 entry;
    std::span<const Block> blocks;
    std::span<const CallEdge> calls;
};

struct Blocked {
    u32 site;
    const char* instruction;
    const char* reason;
};

// Guest NT_TIB offsets and a private read-only command line, never host pointers.
inline constexpr u32 exception_list_address = 0x7ffde000;
inline constexpr u32 tib_stack_base = 4, tib_stack_limit = 8, tib_self = 0x18;
inline constexpr u32 command_page = 0x300000;
inline constexpr u32 command_offset = 16;
void initialize_loader_data(Client& m, u32 entry, command_guard::Profile profile, std::span<const u8> prefix);
void load_command_cell(Client& m, u32 pc);
u32 tls_index(Step& step, u32 pc);
u32 tls_vector(Step& step, u32 pc);
u32 tls_block(Step& step, u32 pc, u32 vector, u32 index);
void initialize_thread(Client& machine, u32 stack_lo, u32 stack_hi, u32 entry);
const Program& program();
[[noreturn]] Transfer stop(u32 pc, const char* instruction, const char* reason);
Transfer branch(u32 owner, u32 taken, u32 other, bool condition);
Transfer call(Machine& machine, u32 owner, u32 pc, u32 target, u32 resume);
Transfer ret(Client& machine, u32 pc, u8 length, unsigned cleanup);
Transfer initialize_c(Client& machine, u32 owner, u32 pc, u32 helper, u32 resume);
Transfer dispatch(const Program& image, Client& machine, Transfer request);

}  // namespace whole

#include "npos_load.hpp"
