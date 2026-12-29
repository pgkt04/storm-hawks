#include "vfs_assets.hpp"

namespace {
using namespace whole;
using namespace std::string_view_literals;
using namespace whole::vfs_assets;

constexpr bool denied(std::string_view name, VfsError expected) {
    const auto result = lookup(name);
    const auto* error = std::get_if<VfsError>(&result);
    return error && *error == expected;
}

constexpr bool overlap() {
    const auto result = lookup("resources.xml");
    const auto* group = std::get_if<Matches>(&result);
    return group && group->size() == 2 && (*group)[0].origin == VfsOrigin::res &&
           (*group)[1].origin == VfsOrigin::big_res_packed && !VfsGate{*group}.valid();
}

static_assert(overlap());
static_assert(denied("Resources.xml", VfsError::not_listed));
static_assert(denied("gui/common.bsd", VfsError::not_listed));
static_assert(denied("player.dat", VfsError::not_listed));
static_assert(denied("scripts_config.xml", VfsError::not_listed));
static_assert(denied("x.png", VfsError::not_listed));
static_assert(denied("../resources.xml", VfsError::invalid_name));
static_assert(denied("resources.xml\0x"sv, VfsError::invalid_name));
static_assert(denied("res/resources.xml", VfsError::invalid_name));
static_assert(denied("file:///resources.xml", VfsError::invalid_name));
static_assert(denied("x.dll", VfsError::invalid_name));
static_assert(denied("NUL.xml", VfsError::invalid_name));

bool only(std::string_view name, VfsOrigin origin) {
    const auto result = lookup(name);
    const auto* group = std::get_if<Matches>(&result);
    return group && group->size() == 1 && group->front().origin == origin;
}
}  // namespace

int main() {
    if (!only("spaces/cave_track/space.settings", VfsOrigin::res) ||
        !only("spaces/saharr_test_2/space.settings", VfsOrigin::res) ||
        !only("version.xml", VfsOrigin::big_res_packed)) return 1;
    const VfsKey* prior = nullptr;
    for (const auto& key : keys) {
        if (key.approval != VfsApproval::unchecked || key.origin == VfsOrigin::profile) return 2;
        // Test W5's *name* policy for a hypothetical data key. Do not change
        // the catalog, make any payload attestation or use an approved gate.
        if (!vfs_detail::admitted({key.origin, key.name, VfsApproval::data})) return 3;
        if (prior) {
            const int order = vfs_detail::compare(prior->name, key.name);
            if (order > 0 || (order == 0 && (prior->name != key.name || prior->origin >= key.origin)))
                return 4;
        }
        const auto result = lookup(key.name);
        const auto* group = std::get_if<Matches>(&result);
        if (!group || std::none_of(group->begin(), group->end(),
                                  [&](const VfsKey& found) { return &found == &key; })) return 5;
        prior = &key;
    }
    return 0;
}
