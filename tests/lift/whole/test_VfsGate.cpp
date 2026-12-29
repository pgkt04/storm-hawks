#include "vfs_gate.hpp"

#include <array>

namespace {
using namespace whole;
using namespace std::string_view_literals;
using A = VfsApproval;
using E = VfsError;
using O = VfsOrigin;
using S = VfsScope;

constexpr bool hit(const VfsResult& result, O origin, std::string_view name, A approval = A::data) {
    const auto* key = std::get_if<VfsKey>(&result);
    return key && key->origin == origin && key->name == name && key->approval == approval;
}

constexpr bool denied(const VfsResult& result, E expected) {
    const auto* error = std::get_if<E>(&result);
    return error && *error == expected;
}

// Names only, sampled from the pinned dev tree. No archive contents in this test.
constexpr VfsKey sample[] = {
    {O::res, "engine_config.xml", A::data},
    {O::big_res_packed, "particles/snow_flakes.xml", A::data},
    {O::res, "resources.xml", A::data},
    {O::big_res_packed, "resources.xml", A::data},
    {O::res, "SHOConfig.xml", A::data},
    {O::res, "spaces/cave_track/space.settings", A::data},
    {O::res, "spaces/saharr_test_2/space.settings", A::data},
    {O::big_res_packed, "version.xml", A::data},
    {O::res, "vfx/barrier cube.primitives", A::data},
};
constexpr VfsGate archive{sample};
static_assert(archive.valid());
static_assert(hit(archive.resolve(S::resources, "resources.xml"), O::res, "resources.xml"));
static_assert(hit(archive.resolve(S::resources, "particles/snow_flakes.xml"), O::big_res_packed,
                  "particles/snow_flakes.xml"));
static_assert(denied(archive.resolve(S::profile, "SHOConfig.xml"), E::not_listed));
static_assert(denied(archive.resolve(S::resources, "shoconfig.xml"), E::not_listed));
static_assert(denied(archive.resolve(S::resources, "extra.xml"), E::not_listed));
static_assert(denied(archive.resolve(static_cast<S>(99), "resources.xml"), E::invalid_scope));
static_assert(denied(VfsGate{std::span<const VfsKey>{}}.resolve(S::resources, "x.xml"), E::not_listed));

constexpr VfsKey synthetic[] = {
    {O::profile, "entities/client/particles.bpf", A::checked_literal},
    {O::profile, "gui/common.bsd", A::checked_literal},
    {O::profile, "offline.txt", A::data},
    {O::profile, "paths.xml", A::data},
    {O::profile, "player.dat", A::checked_literal},
    {O::profile, "SHOConfig.xml", A::data},
    {O::res, "SHOConfig.xml", A::data},
    {O::big_res_packed, "SHOConfig.xml", A::data},
};
constexpr VfsGate fixture{synthetic};
static_assert(fixture.valid());
static_assert(hit(fixture.resolve(S::profile, "SHOConfig.xml"), O::profile, "SHOConfig.xml"));
static_assert(hit(fixture.resolve(S::resources, "SHOConfig.xml"), O::res, "SHOConfig.xml"));
static_assert(denied(fixture.resolve(S::resources, "offline.txt"), E::not_listed));
static_assert(denied(fixture.resolve(S::resources, "player.dat"), E::not_listed));

constexpr bool invalid_pair(VfsKey first, VfsKey second) {
    const VfsKey keys[] = {first, second};
    const VfsGate gate{keys};
    return !gate.valid() && denied(gate.resolve(S::resources, first.name), E::invalid_manifest);
}

constexpr VfsKey good{O::res, "a.xml", A::data};
static_assert(invalid_pair(good, good));
static_assert(invalid_pair(good, {O::profile, "other.xml", A::data}));
static_assert(invalid_pair(good, {O::res, "b.xml", A::unchecked}));
static_assert(invalid_pair(good, {static_cast<O>(99), "b.xml", A::data}));
static_assert(invalid_pair(good, {O::res, "b.xml", static_cast<A>(99)}));
static_assert(invalid_pair(good, {O::big_res_packed, "A.xml", A::data}));
static_assert(invalid_pair({O::big_res_packed, "a.xml", A::data}, good));
static_assert(invalid_pair({O::res, "b.xml", A::data}, good));
static_assert(invalid_pair(good, {O::profile, "player.dat", A::data}));
static_assert(invalid_pair(good, {O::res, "gui/common.bsd", A::data}));
static_assert(invalid_pair(good, {O::res, "entities/client/particles.bpf", A::data}));
static_assert(invalid_pair(good, {O::res, "Player.DAT", A::data}));
static_assert(invalid_pair(good, {O::res, "other.bsd", A::checked_literal}));

constexpr std::string_view malformed[] = {
    "", ".", "..", "./paths.xml", "a/../x.xml", "a/./x.xml", "../res/x.xml", "a//x.xml",
    "a/", "/x.xml", "//node/share/x.xml", "\\\\node\\share\\x.xml", "\\\\?\\C:\\x.xml", "\\\\.\\NUL",
    "C:x.xml", "C:/x.xml", "a\\x.xml", "res/x.xml", "PROFILE/x.xml", "Big_Res_Packed/x.xml",
    "x.xml:stream", "x.xml ", "x.xml.", "x .xml", " x.xml", "a./x.xml", "a /x.xml", ".xml",
    "x..xml", "x", "x.xml\0suffix"sv, "a\nx.xml", "a\tx.xml", "a\x7f.xml", "\xc3\xa9.xml",
    "CON.xml", "cOn/a.xml", "nul.xml", "AuX.xml", "PRN.xml", "nUL .xml", "LPT0.xml", "com9/a.xml",
    "Com1.xml", "Lpt3.xml", "CONIN$.xml", "CONOUT$.xml", "clock$.xml", "COM\xc2\xb9.xml",
    "file:///x.xml", "https://example/x.xml", "server/x.xml", "network/x.xml", "dyn/x.xml",
    "updater/x.xml", "Plugins/x.xml", "a/PLUGIN/x.xml", "entities/common/DLLs/x.xml",
    "x.DlL", "x.pyd", "x.dll.xml", "x.dll/file.xml", "x.exe", "x.py", "x.pyc", "x.zip", "x.bat",
    "*.xml", "a?.xml", "a|x.xml", "a;x.xml", "x~1.xml", "%2e%2e/x.xml", "%TEMP%/x.xml", "${p}/x.xml",
    "__import__('x').xml", "$(cmd).xml", "a[0].xml", "\"x.xml\"", "x&y.xml",
};

bool lengths() {
    // 4 bytes of directory prefix, 251 stem bytes and a four-byte extension.
    std::array<char, 260> path{};
    path.fill('a');
    path[4] = '/';
    path[256] = '.';
    path[257] = 'x';
    path[258] = 'm';
    path[259] = 'l';
    const std::string_view all{path.data(), path.size()};
    {
        const auto limit = all.substr(1);
        const VfsKey keys[] = {{O::res, limit, A::data}};
        const VfsGate gate{keys};
        if (!hit(gate.resolve(S::resources, limit), O::res, limit) ||
            !denied(gate.resolve(S::resources, all), E::invalid_name)) return false;
    }
    path[4] = 'a';
    return denied(archive.resolve(S::resources, all.substr(4)), E::invalid_name);
}
}  // namespace

int main() {
    for (const auto& key : sample) {
        const auto expected = key.name == "resources.xml" ? O::res : key.origin;
        if (!hit(archive.resolve(S::resources, key.name), expected, key.name)) return 1;
    }
    for (const auto& key : synthetic) {
        if (key.origin == O::profile && !hit(fixture.resolve(S::profile, key.name), key.origin,
                                             key.name, key.approval)) return 2;
    }
    for (const auto name : malformed) {
        const VfsKey keys[] = {{O::res, name, A::data}};
        if (!denied(archive.resolve(S::resources, name), E::invalid_name) || VfsGate{keys}.valid()) return 3;
    }
    if (!lengths()) return 4;
    return 0;
}
