#pragma once

#include "vfs_gate.hpp"

#include <algorithm>
#include <span>
#include <string_view>
#include <variant>

namespace whole::vfs_assets {

// Metadata, not an approved VfsGate manifest. These keys deliberately cannot
// authorize payloads. Both resource roots remain visible for an exact name.
inline constexpr VfsKey keys[] = {
#include "vfs_asset_names.inc"
};

using Matches = std::span<const VfsKey>;
using Lookup = std::variant<VfsError, Matches>;

[[nodiscard]] constexpr Lookup lookup(std::string_view name) noexcept {
    if (!vfs_detail::valid_name(name)) return VfsError::invalid_name;
    const Matches table{keys};
    const auto first = std::lower_bound(table.begin(), table.end(), name,
        [](const VfsKey& key, std::string_view wanted) {
            return vfs_detail::compare(key.name, wanted) < 0;
        });
    if (first == table.end() || first->name != name) return VfsError::not_listed;
    auto last = first + 1;
    if (last != table.end() && last->name == name) ++last;
    return Matches{first, last};
}

}  // namespace whole::vfs_assets
