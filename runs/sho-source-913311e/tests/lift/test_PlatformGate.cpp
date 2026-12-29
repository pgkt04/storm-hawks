#include "platform_gate.hpp"

#include <type_traits>

namespace {
using namespace pcode;
using Why = PlatformDenial;
using namespace std::string_view_literals;

constexpr Exit call{ExitKind::call, {0x1010, 5, 2}, 0x2200, 0x1015, Status::ok};
static_assert(noexcept(deny_platform_call(call)));
static_assert(!std::is_default_constructible_v<PlatformDecision>);
static_assert(!std::is_convertible_v<PlatformDecision, bool>);
static_assert(deny_platform_call(call).reason() == Why::unknown_target);

struct Case { ImportIdentity id; Why expected; };
constexpr Case cases[] = {
    {{"wS2_32.DlL", "", 65535}, Why::network},
    {{"WSOCK32", "", 1}, Why::network},
    {{"ws2_32.dll", "connect"}, Why::network},
    {{"DNSAPI.dll", "DnsQuery_W"}, Why::network},
    {{"WINHTTP.dll", "WinHttpOpen"}, Why::network},
    {{"WININET.dll", "InternetOpenUrlW"}, Why::network},
    {{"URLMON.DLL", "URLDownloadToFileW"}, Why::download},
    {{"urlmon", "URLDownloadToCacheFileA"}, Why::download},
    {{"kernel32.dll", "CreateProcessA"}, Why::process},
    {{"KernelBase", "CreateProcessW"}, Why::process},
    {{"shell32.dll", "ShellExecuteExW"}, Why::process},
    {{"advapi32.dll", "CreateProcessAsUserW"}, Why::process},
    {{"msvcr80.dll", "_execve"}, Why::process},
    {{"msvcrt.dll", "system"}, Why::process},
    {{"ucrtbase.dll", "_spawnv"}, Why::process},
    {{"kernel32.dll", "LoadLibraryExA"}, Why::plugin},
    {{"kernel32.dll", "GetProcAddress"}, Why::plugin},
    {{"example.PyD", "init"}, Why::plugin},
    {{"fmod_event.dll", "SyntheticExport"}, Why::plugin},
    {{"umbra.dll", "", 9}, Why::plugin},
    {{}, Why::unknown_target},
    {{"unknown.dll", "", 1}, Why::unknown_target},
    {{"unknown.dll", "CreateProcessA"}, Why::unknown_target},
    {{"WS2_32.dll.extra", "connect"}, Why::unknown_target},
    {{"notws2_32.dll", "connect"}, Why::unknown_target},
    {{"kernel32.dll", "createprocessa"}, Why::unknown_target},
    {{"kernel32.dll", "CreateProcessA_extra"}, Why::unknown_target},
    {{"kernel32.dll", "GetTickCount"}, Why::unknown_target},
    {{"kernel32.dll", "", 1}, Why::unknown_target},
    {{"urlmon.dll", "URLDownloadToFile"}, Why::unknown_target},
    {{"ws2_32.dll", "", 65536}, Why::invalid_identity},
    {{"ws2_32.dll", "", 0}, Why::invalid_identity},
    {{"ws2_32.dll", "connect", 1}, Why::invalid_identity},
    {{"", "connect"}, Why::invalid_identity},
    {{"", "", 5}, Why::invalid_identity},
    {{"a/ws2_32.dll", "connect"}, Why::invalid_identity},
    {{"a\\ws2_32.dll", "connect"}, Why::invalid_identity},
    {{"C:ws2_32.dll", "connect"}, Why::invalid_identity},
    {{"ws2_32.dll\0suffix"sv, "connect"}, Why::invalid_identity},
    {{"kernel32.dll", "CreateProcessA\0suffix"sv}, Why::invalid_identity},
    {{"ws2_32.dll", "bad\nname"}, Why::invalid_identity},
};

constexpr bool terminal(const Exit& e, ImportIdentity id, Why expected) {
    const auto d = deny_platform_call(e, id);
    return d.reason() == expected && d.status() != Status::ok &&
           static_cast<u32>(d.status()) == static_cast<u32>(expected);
}

constexpr bool controls() {
    for (const Case& c : cases) if (!terminal(call, c.id, c.expected)) return false;
    Exit other = call;
    for (auto k : {ExitKind::ret, ExitKind::fallthrough, ExitKind::stopped,
                   ExitKind::not_entry, static_cast<ExitKind>(255)}) {
        other.kind = k;
        if (!terminal(other, cases[0].id, Why::invalid_exit)) return false;
    }
    other = call;
    other.status = static_cast<Status>(1);
    if (!terminal(other, {}, Why::invalid_exit)) return false;
    // Never treat an address (including the continuation) as a grant.
    other = call;
    other.target = other.continuation;
    return terminal(other, {}, Why::unknown_target);
}
static_assert(controls());
}  // namespace

int main() { return controls() ? 0 : 1; }
