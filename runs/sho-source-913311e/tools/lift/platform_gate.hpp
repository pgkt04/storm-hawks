#pragma once

#include "pcode_runtime.hpp"

#include <initializer_list>
#include <string_view>

namespace pcode {

// Views borrow already bounded, readable metadata for this call only. They are
// neither guest pointers nor names to resolve. {} means no identity is known.
struct ImportIdentity {
    std::string_view module{};
    std::string_view symbol{};
    u32 ordinal{};  // zero for a name; otherwise 1..65535 and no symbol
};

enum class PlatformDenial : u32 {
    network          = 0x301,
    download         = 0x302,
    process          = 0x303,
    plugin           = 0x304,
    unknown_target   = 0x305,
    invalid_identity = 0x306,
    invalid_exit     = 0x307,
};

// No success state, continuation, result register or callable capability.
class PlatformDecision {
public:
    [[nodiscard]] constexpr PlatformDenial reason() const noexcept { return reason_; }
    [[nodiscard]] constexpr Status status() const noexcept {
        return static_cast<Status>(static_cast<u32>(reason_));
    }

private:
    PlatformDenial reason_;
    explicit constexpr PlatformDecision(PlatformDenial why) noexcept : reason_(why) {}
    friend constexpr PlatformDecision deny_platform_call(const Exit&, ImportIdentity) noexcept;
};

namespace platform_detail {
using Name = std::string_view;
using Why = PlatformDenial;

// Only the module basename folds ASCII case. Never strip a path, trim a
// symbol, dereference a guest address, or look up an ordinal on this host.
constexpr bool module_is(Name module, Name lower) noexcept {
    if (module.size() != lower.size()) return false;
    for (std::size_t i = 0; i < module.size(); ++i) {
        const char c = module[i];
        if ((c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c) != lower[i]) return false;
    }
    return true;
}

constexpr bool named(Name symbol, std::initializer_list<Name> names) noexcept {
    for (Name name : names) if (symbol == name) return true;
    return false;
}

constexpr Why classify(ImportIdentity id) noexcept {
    Name module = id.module;
    const Name symbol = id.symbol;
    if (module.empty() && symbol.empty() && !id.ordinal) return Why::unknown_target;
    if (module.empty() || symbol.empty() != (id.ordinal != 0) || id.ordinal > 0xffff)
        return Why::invalid_identity;
    for (char c : module) {
        if (c <= ' ' || c > '~' || c == '/' || c == '\\' || c == ':')
            return Why::invalid_identity;
    }
    for (char c : symbol) if (c <= ' ' || c > '~') return Why::invalid_identity;

    // Families label the requested capability, not whether an export exists.
    // Opaque socket ordinals must not fall through to a name-only rule.
    if (module.size() > 4) {
        const Name suffix = module.substr(module.size() - 4);
        if (module_is(suffix, ".pyd")) return Why::plugin;
        if (module_is(suffix, ".dll")) module.remove_suffix(4);
    }
    if (module_is(module, "ws2_32") || module_is(module, "wsock32") ||
        module_is(module, "dnsapi") || module_is(module, "wininet") ||
        module_is(module, "winhttp")) return Why::network;
    if (module_is(module, "urlmon") &&
        named(symbol, {"URLDownloadToFileA", "URLDownloadToFileW",
                       "URLDownloadToCacheFileA", "URLDownloadToCacheFileW"}))
        return Why::download;
    if (module_is(module, "kernel32") || module_is(module, "kernelbase")) {
        if (named(symbol, {"CreateProcessA", "CreateProcessW", "WinExec"})) return Why::process;
        if (named(symbol, {"LoadLibraryA", "LoadLibraryW", "LoadLibraryExA", "LoadLibraryExW",
                           "GetProcAddress", "FreeLibrary", "GetModuleHandleA", "GetModuleHandleW",
                           "GetModuleHandleExA", "GetModuleHandleExW"})) return Why::plugin;
    }
    if (module_is(module, "shell32") &&
        named(symbol, {"ShellExecuteA", "ShellExecuteW", "ShellExecuteExA", "ShellExecuteExW"}))
        return Why::process;
    if (module_is(module, "advapi32") &&
        named(symbol, {"CreateProcessAsUserA", "CreateProcessAsUserW", "CreateProcessWithLogonW",
                       "CreateProcessWithTokenW"})) return Why::process;
    if (module_is(module, "msvcr80") || module_is(module, "msvcrt") || module_is(module, "ucrtbase")) {
        if (named(symbol, {"system", "_wsystem", "_popen", "_wpopen", "_execv", "_execve",
                           "_spawnv", "_spawnve", "_wexecv", "_wexecve", "_wspawnv", "_wspawnve"}))
            return Why::process;
    }
    if (module_is(module, "fmod_event") || module_is(module, "fmodex") ||
        module_is(module, "umbra")) return Why::plugin;
    return Why::unknown_target;
}
}  // namespace platform_detail

// Terminal policy for an already-emitted call exit. Its return-address push
// has already happened. Do not synthesize ExitKind::stopped (rollback), RET,
// or fallthrough; retain the original Exit separately for diagnostics.
[[nodiscard]] constexpr PlatformDecision deny_platform_call(
    const Exit& exit, ImportIdentity identity = {}) noexcept {
    if (exit.kind != ExitKind::call || exit.status != Status::ok)
        return PlatformDecision{PlatformDenial::invalid_exit};
    return PlatformDecision{platform_detail::classify(identity)};
}

}  // namespace pcode
