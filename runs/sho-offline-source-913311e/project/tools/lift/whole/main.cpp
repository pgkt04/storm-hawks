#include "image.hpp"
#include "guest_command.hpp"
#include "vfs_bootstrap_catalog.hpp"
#include "program.hpp"
#include <cstdio>

namespace {
// Provisional guest storage, not the host stack or a native thread context.
constexpr pcode::u32 stack_begin = 0x100000;
constexpr pcode::u32 stack_end = 0x200000;
constexpr pcode::u32 text_begin = 0x401000;
constexpr pcode::u32 text_end = 0x8a37f7;
constexpr pcode::integer::Word instruction_limit = 1'000'000;
}

int main() {
    using namespace whole;
    const auto& guest = program();
    Client machine(guest.calls, text_begin, text_end, stack_begin, stack_end, instruction_limit);
    Transfer next{guest.entry, guest.entry};
    try {
        map_image(machine.ram);
        initialize_thread(machine, stack_begin, stack_end, guest.entry);
        machine.storage = storage_rules();
        static_assert(command_guard::accepts(command_fixture::profile, command_guard::expected, command_fixture::prefix));
        initialize_loader_data(machine, guest.entry, command_fixture::profile, command_fixture::prefix);
        // Module paths are not in the resource search scope. No host file access.
        static_assert(VfsReader(vfs_bootstrap::keys, vfs_bootstrap::payloads).valid());
        machine.module_paths = vfs_bootstrap::module_paths_xml;
        machine.resources.emplace(vfs_bootstrap::keys, vfs_bootstrap::payloads);
        machine.descriptors.emplace(machine.ram, machine.module_paths, *machine.resources);
        // PE directory 2, authenticated with the immutable mapped resource pages.
        machine.window.emplace(machine.ram, cursor_resource::Directory{0x400000, 0x676000, 0x2b78});
        machine.mutexes.emplace(machine.ram);
        machine.thread_ref.emplace(machine.ram);
        for (;;) next = dispatch(guest, machine, next);
    } catch (const Blocked& blocked) {
        std::fprintf(stderr, "blocked 0x%08x: %s (%s)\n", blocked.site, blocked.instruction, blocked.reason);
    } catch (const Fault& fault) {
        std::fprintf(stderr, "guest fault 0x%08x reason=%d memory=%d call=%d\n",
                     fault.pc, int(fault.reason), int(fault.memory), int(fault.call));
    } catch (const GuestMemory::Fault& fault) {
        std::fprintf(stderr, "guest image page 0x%08x refused: %d\n", fault.address, int(fault.status));
    } catch (const std::exception& e) {
        std::fprintf(stderr, "startup failed: %s\n", e.what());
    }
    return 1;
}
