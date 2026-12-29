#pragma once

#include "integer/machine.hpp"
#include "integer/xmm_ops.hpp"
#include "x87_unit.hpp"
#include "startup_c.hpp"
#include "command_guard.hpp"
#include "flag_pair.hpp"
#include "stream_words.hpp"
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
struct Client : Machine {
    using Machine::Machine;
    Environment environment{};
    X87Unit x87;
    std::optional<FlagProfile> flag_profile;
    std::span<const u8> module_paths;
    std::optional<VfsReader> resources;
    std::optional<StreamWords> descriptors;
    startup_c::Stack stack{};
    // Walk borrows this Client's RAM. In-place, nonmoving storage keeps the
    // borrow valid and needs no allocation on the initializer path.
    std::optional<startup_c::Walk> init;
    CallPolicy<shadow_depth>::ReturnHold init_frame{};
};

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
