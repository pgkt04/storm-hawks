#pragma once
#ifdef __APPLE__
#include <filesystem>
#include <stdexcept>
#include <string>

namespace sky
{
  namespace fs = std::filesystem;

  inline void plainFile(const fs::path& file)
  {
    const auto status = fs::symlink_status(file);
    if (!fs::is_regular_file(status) && !fs::is_directory(status))
      throw std::runtime_error("Rejecting link or missing file: " + file.string());
  }
}
#else
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <appmodel.h>
#include <sddl.h>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>

namespace sky
{
  namespace fs = std::filesystem;

  inline void check(bool ok, const char* operation)
  {
    if (!ok)
      throw std::runtime_error(std::string(operation) + " (Win32 " + std::to_string(GetLastError()) + ")");
  }

  struct Handle
  {
    HANDLE h = nullptr;
    Handle() = default;

    explicit Handle(HANDLE h) : h(h)
    {
    }

    Handle(const Handle&) = delete;
    Handle& operator=(const Handle&) = delete;

    ~Handle()
    {
      if (h && h != INVALID_HANDLE_VALUE)
        CloseHandle(h);
    }
  };

  inline fs::path binaryDir()
  {
    wchar_t file[32768];
    DWORD len = GetModuleFileNameW(nullptr, file, _countof(file));
    check(len && len < _countof(file), "locate application");
    return fs::path(file).parent_path();
  }

  inline std::vector<BYTE> tokenInfo(HANDLE token, TOKEN_INFORMATION_CLASS field)
  {
    DWORD size = 0;
    GetTokenInformation(token, field, nullptr, 0, &size);
    check(size > 0 && size < 65536, "measure token");
    std::vector<BYTE> bytes(size);
    check(GetTokenInformation(token, field, bytes.data(), size, &size) != FALSE, "read token");
    return bytes;
  }

  inline void confined(HANDLE process, PSID expected = nullptr)
  {
    Handle token;
    check(OpenProcessToken(process, TOKEN_QUERY, &token.h) != FALSE, "query game token");
    auto app = tokenInfo(token.h, TokenIsAppContainer);
    auto caps = tokenInfo(token.h, TokenCapabilities);
    auto id = tokenInfo(token.h, TokenAppContainerSid);
    auto sid = reinterpret_cast<TOKEN_APPCONTAINER_INFORMATION*>(id.data())->TokenAppContainer;
    if (!*reinterpret_cast<DWORD*>(app.data()) || !sid || (expected && !EqualSid(expected, sid)) ||
        reinterpret_cast<TOKEN_GROUPS*>(caps.data())->GroupCount != 0)
      throw std::runtime_error("Refusing startup outside the zero-capability AppContainer");
    PROCESS_MITIGATION_CHILD_PROCESS_POLICY children{};
    check(
      GetProcessMitigationPolicy(process, ProcessChildProcessPolicy, &children, sizeof(children)) != FALSE,
      "query child process restriction"
    );
    if (!children.NoChildProcessCreation || children.AllowSecureProcessCreation)
      throw std::runtime_error("Child process creation must be disabled");
    BOOL in_job = FALSE;
    check(IsProcessInJob(process, nullptr, &in_job) && in_job, "require process job");
  }

  inline void plainFile(const fs::path& file)
  {
    const DWORD attrib = GetFileAttributesW(file.c_str());
    check(attrib != INVALID_FILE_ATTRIBUTES && !(attrib & FILE_ATTRIBUTE_REPARSE_POINT), "reject link or missing file");
  }

  inline void isolatedSession()
  {
    confined(GetCurrentProcess());
    check(SetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_SYSTEM32) != FALSE, "restrict library directories");
    const auto app = binaryDir();
    const auto profile = fs::current_path();
    if (profile.parent_path() != app.parent_path() ||
        (profile.filename() != "profile" && profile.filename() != "test-profile" && profile.filename() != "feature-profile"))
      throw std::runtime_error("Wrong profile directory");
    plainFile(app);
    plainFile(profile);
    // A sharing violation would not prove that the ACL denied write access.
    Handle denied(CreateFileW(
      (app / L"SkyClient.exe").c_str(), FILE_WRITE_DATA, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr
    ));
    check(denied.h == INVALID_HANDLE_VALUE && GetLastError() == ERROR_ACCESS_DENIED, "runtime is writable");
    Handle save(CreateFileW(
      L"write.probe", GENERIC_WRITE | DELETE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY | FILE_FLAG_DELETE_ON_CLOSE, nullptr
    ));
    check(save.h != INVALID_HANDLE_VALUE, "private storage unavailable");
  }
}
#endif
