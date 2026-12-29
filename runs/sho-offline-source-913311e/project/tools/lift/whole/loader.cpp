#include "command_guard.hpp"
#include "core_crt.hpp"
#include "guest_heap.hpp"
#include "program.hpp"
#include "tls_layout.hpp"

namespace whole {

void initialize_loader_data(Client& m, u32 entry, command_guard::Profile profile, std::span<const u8> prefix) {
    using Rights = GuestMemory::Rights;
    namespace t = tls32;
    const Site site{entry, 0, Site::whole_instruction};
    const auto require = [entry](Status status) {
        if (status != Status::ok) throw Fault{Stop::memory, entry, status};
    };
    static_assert(t::teb.value == exception_list_address);
    static_assert(command_guard::expected.acmdln_cell == command_page);
    static_assert(command_guard::expected.command_line_address == command_page + command_offset);
    if (!command_guard::accepts(profile, command_guard::expected, prefix))
        throw Blocked{entry, "loader", "unapproved command profile"};
    // One fixed-base initial thread. Refuse a changed module index, TLS template
    // or any callback request before exposing the vector to generated code.
    u32 index{}, callback{};
    require(m.ram.load(site, t::directory.index_cell.value, index));
    require(m.ram.load(site, t::directory.callback_table.value, callback));
    if (index != t::module_index || callback != 0)
        throw Blocked{entry, "loader", "unsupported TLS index or callback"};
    std::array<u8, t::block_size> initial{};
    for (u32 i = 0; i < initial.size(); ++i)
        require(m.ram.load(site, t::directory.template_begin.value + i, initial[i]));
    if (initial != t::initial_block) throw Blocked{entry, "loader", "changed TLS data"};
    constexpr std::array reserved{t::Range{GuestHeap::base, std::uint64_t{GuestHeap::base} + GuestHeap::arena_bytes}};
    const core_crt::Bundle modes(m, {m.stack.begin, m.stack.end}, reserved);
    require(m.ram.map_page(site, command_page, Rights::read_write, prefix, 0, prefix.size()));
    require(m.ram.map_page(site, t::block_page.base.value, Rights::read_write, initial, 0, t::block_size));
    const auto slot = t::little_endian_word(t::module_slot.value.value);
    require(m.ram.map_page(site, t::vector_page.base.value, Rights::read, slot, 0, slot.size()));
    require(m.ram.store(site, t::teb_vector.location.value, t::teb_vector.value.value));
    m.npos.emplace(m.ram, site);
    m.environment.command_line_address = command_guard::expected.command_line_address;
    m.environment.path_profile = profile;
}

} // namespace whole
