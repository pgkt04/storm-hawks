// This launcher never imports CPython, interprets a script, or opens an installation DLL.
#include "isolation.hpp"
#include "runtime_file.hpp"
#include <userenv.h>
#include <aclapi.h>
#include <netfw.h>
#include <netlistmgr.h>
#include <networkisolation.h>
#include <cstdio>

using namespace sky;
namespace {
struct Container {
    PSID sid = nullptr;
    explicit Container(bool test) {
        const wchar_t* name = test ? L"StormHawksRecovery.Test.v1" : L"StormHawksRecovery.LocalPlay.v1";
        HRESULT hr = CreateAppContainerProfile(name, L"Storm Hawks Offline", L"Local game with no capabilities", nullptr, 0, &sid);
        if (hr == HRESULT_FROM_WIN32(ERROR_ALREADY_EXISTS)) hr = DeriveAppContainerSidFromAppContainerName(name, &sid);
        if (FAILED(hr) || !sid) throw std::runtime_error("Cannot provision isolated application: " + std::to_string(hr));
        DWORD count = 0;
        PSID_AND_ATTRIBUTES exemptions = nullptr;
        HMODULE fw = LoadLibraryExW(L"FirewallAPI.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        check(fw != nullptr, "load Windows network isolation API");
        auto entry = GetProcAddress(fw, "NetworkIsolationGetAppContainerConfig");
        check(entry != nullptr, "network isolation query unavailable");
        decltype(&NetworkIsolationGetAppContainerConfig) query;
        std::memcpy(&query, &entry, sizeof(query));
        DWORD rc = query(&count, &exemptions);
        FreeLibrary(fw);
        if (rc != ERROR_SUCCESS) throw std::runtime_error("Cannot inspect network isolation: " + std::to_string(rc));
        bool exempt = false;
        for (DWORD i = 0; i < count; ++i) exempt |= EqualSid(sid, exemptions[i].Sid) != FALSE;
        if (exemptions) LocalFree(exemptions);
        if (exempt) throw std::runtime_error("The local profile has a network isolation exemption");
    }
    ~Container() { if (sid) FreeSid(sid); }
};

void grant(const fs::path& directory, PSID sid, bool writable) {
    plainFile(directory);
    for (auto& entry : fs::recursive_directory_iterator(directory)) {
        plainFile(entry.path());
        if (entry.is_regular_file() && fs::hard_link_count(entry.path()) != 1)
            throw std::runtime_error("Refusing linked game data");
    }
    PACL old = nullptr;
    PSECURITY_DESCRIPTOR descriptor = nullptr;
    auto name = directory.wstring();
    DWORD err = GetNamedSecurityInfoW(name.data(), SE_FILE_OBJECT, DACL_SECURITY_INFORMATION,
                                      nullptr, nullptr, &old, nullptr, &descriptor);
    if (err || !old) throw std::runtime_error("Cannot inspect private directory ACL");
    EXPLICIT_ACCESSW access{};
    access.grfAccessPermissions = FILE_GENERIC_READ | FILE_GENERIC_EXECUTE;
    if (writable) access.grfAccessPermissions |= FILE_GENERIC_WRITE | FILE_DELETE_CHILD;
    access.grfAccessMode = SET_ACCESS;
    access.grfInheritance = SUB_CONTAINERS_AND_OBJECTS_INHERIT;
    BuildTrusteeWithSidW(&access.Trustee, sid);
    PACL acl = nullptr;
    err = SetEntriesInAclW(1, &access, old, &acl);
    if (!err) err = SetNamedSecurityInfoW(name.data(), SE_FILE_OBJECT, DACL_SECURITY_INFORMATION,
                                         nullptr, nullptr, acl, nullptr);
    LocalFree(descriptor);
    if (acl) LocalFree(acl);
    if (err) throw std::runtime_error("Could not set private file access: " + std::to_string(err));
    if (writable) {
        PSECURITY_DESCRIPTOR label = nullptr;
        check(ConvertStringSecurityDescriptorToSecurityDescriptorW(L"S:(ML;OICI;NW;;;LW)",
              SDDL_REVISION_1, &label, nullptr) != FALSE, "create private save label");
        BOOL present = FALSE, def = FALSE;
        PACL sacl = nullptr;
        check(GetSecurityDescriptorSacl(label, &present, &sacl, &def) && present, "read private save label");
        err = SetNamedSecurityInfoW(name.data(), SE_FILE_OBJECT, LABEL_SECURITY_INFORMATION,
                                    nullptr, nullptr, nullptr, sacl);
        LocalFree(label);
        if (err) throw std::runtime_error("Could not label private saves: " + std::to_string(err));
    }
}

int launch(const std::wstring& option) {
    bool test = !option.empty();
    const auto root = binaryDir();
    const auto app = root / "app";
    const bool workshop = option==L"--features" || option==L"--saved";
    auto saves = root / (workshop ? "feature-profile" : test ? "test-profile" : "profile");
    Handle exclusive(CreateMutexW(nullptr, FALSE, test ? L"Local\\StormHawksOffline.Check" : L"Local\\StormHawksOffline.Play"));
    const auto busy = GetLastError();
    check(exclusive.h != nullptr, "create session lock");
    if (busy == ERROR_ALREADY_EXISTS) throw std::runtime_error("This pilot already has an active session");
    const auto client = app / (option == L"--probe" ? "SkyGuard.exe" : "SkyClient.exe");
    plainFile(root);
    plainFile(client);
    fs::create_directory(saves);
    Container box(test);
    grant(app, box.sid, false);
    grant(saves, box.sid, true);
    const RuntimeFile py(app/L"python25.dll", "4058f7961fbc90d5dfc81c0f9b9e9248f73d619a828383f1cd63897530cfd526");
    const RuntimeFile crt(app/L"msvcr71.dll", "8094af5ee310714caebccaeee7769ffb08048503ba478b879edfef5f1a24fefe");
    Handle job(CreateJobObjectW(nullptr, nullptr));
    check(job.h != nullptr, "create job");
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION limit{};
    limit.BasicLimitInformation.ActiveProcessLimit = 1;
    limit.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_ACTIVE_PROCESS | JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE |
        JOB_OBJECT_LIMIT_DIE_ON_UNHANDLED_EXCEPTION | JOB_OBJECT_LIMIT_PROCESS_MEMORY;
    limit.ProcessMemoryLimit = 2500u * 1024 * 1024;
    check(SetInformationJobObject(job.h, JobObjectExtendedLimitInformation, &limit, sizeof(limit)) != FALSE, "restrict job");
    SECURITY_CAPABILITIES capabilities{};
    capabilities.AppContainerSid = box.sid;
    DWORD children = PROCESS_CREATION_CHILD_PROCESS_RESTRICTED;
    SIZE_T bytes = 0;
    InitializeProcThreadAttributeList(nullptr, 2, 0, &bytes);
    std::vector<BYTE> data(bytes);
    auto list = reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(data.data());
    check(InitializeProcThreadAttributeList(list, 2, 0, &bytes) != FALSE, "initialize isolated launch");
    check(UpdateProcThreadAttribute(list, 0, PROC_THREAD_ATTRIBUTE_SECURITY_CAPABILITIES, &capabilities,
                                   sizeof(capabilities), nullptr, nullptr) != FALSE, "remove network grants");
    check(UpdateProcThreadAttribute(list, 0, PROC_THREAD_ATTRIBUTE_CHILD_PROCESS_POLICY, &children,
                                   sizeof(children), nullptr, nullptr) != FALSE, "deny child processes");
    std::wstring command = L"\"" + client.wstring() + L"\" " + option;
    wchar_t system[MAX_PATH];
    check(GetWindowsDirectoryW(system, MAX_PATH) > 0, "Windows directory");
    std::wstring env;
    for (const auto& pair : {L"LOCALAPPDATA="+saves.wstring(), std::wstring(L"PATH=")+system+L"\\System32",
                             std::wstring(L"SystemRoot=")+system,
                             L"TEMP="+saves.wstring(),L"TMP="+saves.wstring()}) {
        env += pair;
        env += L'\0';
    }
    env += L'\0';
    STARTUPINFOEXW start{};
    start.StartupInfo.cb = sizeof(start);
    start.lpAttributeList = list;
    PROCESS_INFORMATION pi{};
    const bool created = CreateProcessW(client.c_str(), command.data(), nullptr, nullptr, FALSE,
        EXTENDED_STARTUPINFO_PRESENT | CREATE_SUSPENDED | CREATE_UNICODE_ENVIRONMENT,
        env.data(), saves.c_str(), &start.StartupInfo, &pi) != FALSE;
    const DWORD code = GetLastError();
    DeleteProcThreadAttributeList(list);
    if (!created) throw std::runtime_error("AppContainer startup failed: " + std::to_string(code));
    Handle process(pi.hProcess), thread(pi.hThread);
    if (!AssignProcessToJobObject(job.h, process.h)) {
        TerminateProcess(process.h, 1);
        throw std::runtime_error("Unable to assign game to a private job");
    }
    confined(process.h, box.sid);
    BOOL member = FALSE;
    check(IsProcessInJob(process.h, job.h, &member) && member, "verify private job");
    std::puts("Restricted: AppContainer, zero network capabilities, no loopback exemption, one-process job, children blocked.");
    std::fflush(stdout);
    check(ResumeThread(thread.h) == 1, "resume isolated client");
    DWORD wait = WaitForSingleObject(process.h, test ? 180000 : INFINITE);
    if (wait != WAIT_OBJECT_0) throw std::runtime_error("Client did not finish within its test deadline");
    DWORD rc = 0;
    check(GetExitCodeProcess(process.h, &rc) != FALSE, "read client result");
    if (rc) std::fprintf(stderr, "Client exit 0x%08lx. See %ls\\%s\n", rc, saves.c_str(),
                         option == L"--probe" ? "guard-error.txt" : "client.log");
    return rc ? 1 : 0;
}
}
int wmain(int argc, wchar_t** argv) {
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    const std::wstring arg = argc == 2 ? argv[1] : L"";
    if (argc > 2 || (!arg.empty() && arg != L"--probe" && arg != L"--smoke" && arg != L"--race" &&
                     arg != L"--cave" && arg != L"--reload" && arg != L"--menu" && arg != L"--abandon" &&
                     arg != L"--features" && arg != L"--saved" && arg != L"--ghost")) {
        std::fputs("Use SkyRace.exe [--probe|--menu|--smoke|--race|--cave|--reload|--abandon|--features|--saved|--ghost]\n", stderr);
        return 2;
    }
    DWORD processes[2];
    if (arg.empty() && GetConsoleProcessList(processes,2)==1) FreeConsole();
    try { return launch(arg); }
    catch (const std::exception& e) {
        if (arg.empty()) MessageBoxA(nullptr,e.what(),"Sky Race - Offline launcher",MB_ICONERROR);
        std::fprintf(stderr, "%s\n", e.what());
        return 1;
    }
}
