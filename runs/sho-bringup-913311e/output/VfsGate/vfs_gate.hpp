#pragma once

#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <span>
#include <string_view>
#include <variant>

namespace whole {

enum class VfsOrigin { profile, res, big_res_packed };
enum class VfsScope { profile, resources };
enum class VfsError { invalid_manifest, invalid_scope, invalid_name, not_listed };

// Attested by the trusted manifest producer, never supplied by a guest request.
// Name validation cannot establish that an expression-shaped file is a literal.
enum class VfsApproval { unchecked, data, checked_literal };
struct VfsKey {
    VfsOrigin origin;
    std::string_view name;
    VfsApproval approval = VfsApproval::unchecked;
};
using VfsResult = std::variant<VfsError, VfsKey>;

namespace vfs_detail {
using Name = std::string_view;
inline constexpr std::size_t max_name_bytes = 259;
inline constexpr std::size_t max_component_bytes = 255;

constexpr char fold(char c) noexcept {
    return c >= 'A' && c <= 'Z' ? static_cast<char>(c + ('a' - 'A')) : c;
}

// Folding is for collision checks, ordering and reserved names, not aliases.
constexpr int compare(Name a, Name b) noexcept {
    const auto n = std::min(a.size(), b.size());
    for (std::size_t i = 0; i < n; ++i) {
        if (const int d = fold(a[i]) - fold(b[i]); d != 0) return d;
    }
    return (a.size() > b.size()) - (a.size() < b.size());
}

constexpr bool named(Name part, std::initializer_list<Name> names) noexcept {
    for (Name name : names)
        if (part.size() == name.size() && compare(part, name) == 0) return true;
    return false;
}

constexpr bool reserved(Name stem) noexcept {
    if (stem.size() == 4 && stem[3] >= '0' && stem[3] <= '9' &&
        named(stem.substr(0, 3), {"com", "lpt"})) return true;
    return named(stem, {"con", "nul", "prn", "aux", "plugin", "plugins", "dlls",
                        "server", "network", "dyn", "updater"});
}

// Canonical relative keys only. Directories have no dots; leaves have one
// extension. In particular there is no trimming, decoding or separator repair.
constexpr bool valid_name(Name name) noexcept {
    if (name.empty() || name.size() > max_name_bytes) return false;
    bool first = true;
    for (;;) {
        const auto slash = name.find('/');
        const auto part = name.substr(0, slash);
        if (part.empty() || part.size() > max_component_bytes) return false;
        const auto dot = part.find('.');
        const auto stem = part.substr(0, dot);
        if (stem.empty() || stem.front() == ' ' || stem.back() == ' ' || reserved(stem)) return false;
        for (char c : stem) {
            if ((c < 'A' || c > 'Z') && (c < 'a' || c > 'z') && (c < '0' || c > '9') &&
                c != ' ' && c != '_' && c != '-') return false;
        }
        if (slash == Name::npos) {
            if (dot == Name::npos) return false;
            return named(part.substr(dot + 1), {"xml", "txt", "dat", "bsd", "bpf", "def", "gui",
                         "settings", "chunk", "cdata", "dds", "png", "model", "primitives", "visual"});
        }
        if (dot != Name::npos || (first && named(part, {"profile", "res", "big_res_packed"}))) return false;
        first = false;
        name.remove_prefix(slash + 1);
    }
}

constexpr bool admitted(const VfsKey& key) noexcept {
    const Name name = key.name;
    if (!valid_name(name)) return false;
    const bool literal = name == "player.dat" || name == "gui/common.bsd" ||
                         name == "entities/client/particles.bpf";
    if (key.approval != (literal ? VfsApproval::checked_literal : VfsApproval::data)) return false;
    switch (key.origin) {
    case VfsOrigin::profile:
        return literal || name == "offline.txt" || name == "paths.xml" || name == "SHOConfig.xml";
    case VfsOrigin::res:
    case VfsOrigin::big_res_packed:
        return literal || !named(name.substr(name.find('.') + 1), {"dat", "bsd", "bpf"});
    }
    return false;
}

constexpr bool valid_manifest(std::span<const VfsKey> keys) noexcept {
    const VfsKey* last = nullptr;
    for (const auto& key : keys) {
        if (!admitted(key)) return false;
        if (last) {
            const int order = compare(last->name, key.name);
            if (order > 0 || (order == 0 && (last->name != key.name || last->origin >= key.origin)))
                return false;
        }
        last = &key;
    }
    return true;
}
}  // namespace vfs_detail

// Borrow immutable keys and name storage for the lifetime of the gate and its
// results. Sort by ASCII-folded name, then origin. Reject the whole table on
// any malformed, duplicate, case-ambiguous, unapproved or out-of-order entry.
class VfsGate {
public:
    explicit constexpr VfsGate(std::span<const VfsKey> keys) noexcept
        : keys_(keys), valid_(vfs_detail::valid_manifest(keys)) {}

    [[nodiscard]] constexpr bool valid() const noexcept { return valid_; }

    // Pass the entire bounded guest byte sequence, excluding its terminator.
    // A hit identifies only a manifest key. It has no file or loader effects.
    [[nodiscard]] constexpr VfsResult resolve(VfsScope scope, std::string_view name) const noexcept {
        if (!valid_) return VfsError::invalid_manifest;
        if (scope != VfsScope::profile && scope != VfsScope::resources) return VfsError::invalid_scope;
        if (!vfs_detail::valid_name(name)) return VfsError::invalid_name;
        auto it = std::lower_bound(keys_.begin(), keys_.end(), name,
            [](const VfsKey& key, std::string_view wanted) {
                return vfs_detail::compare(key.name, wanted) < 0;
            });
        // At most one entry per origin. Resource order is paths.xml order;
        // the working profile is never an implicit resource search root.
        for (; it != keys_.end() && it->name == name; ++it) {
            if ((it->origin == VfsOrigin::profile) == (scope == VfsScope::profile)) return *it;
        }
        return VfsError::not_listed;
    }

private:
    std::span<const VfsKey> keys_;
    bool valid_;
};

}  // namespace whole
