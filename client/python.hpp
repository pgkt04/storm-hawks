#pragma once
#include "isolation.hpp"
#include <cstdio>
#include <string_view>

namespace sky {
// CPython 2.5 x86 release ABI. All objects are opaque to the host. Use the
// DLL's own allocator, call conventions and reference-count operations.
struct Object;
using Function = Object* (__cdecl*)(Object*, Object*);
struct Method { const char* name; Function call; int flags; const char* doc; };
inline constexpr int positional = 1;
struct Python {
    HMODULE lib;
    template<typename T> T symbol(const char* name) {
        auto p = GetProcAddress(lib, name);
        check(p != nullptr, name);
        T address;
        static_assert(sizeof(p) == sizeof(address));
        std::memcpy(&address, &p, sizeof(p));
        return address;
    }
    using Obj = Object*;
    using Call = Obj(__cdecl*)(Obj, const char*, ...);
    using Parse = int(__cdecl*)(Obj, const char*, ...);
    using Build = Obj(__cdecl*)(const char*, ...);
    using Init = Obj(__cdecl*)(const char*, Method*, const char*, Obj, int);
    Call call = symbol<Call>("PyObject_CallFunction");
    Parse parse = symbol<Parse>("PyArg_ParseTuple");
    Build build = symbol<Build>("Py_BuildValue");
    Init module = symbol<Init>("Py_InitModule4");
    decltype(auto) version() { return symbol<const char*(*)()>("Py_GetVersion")(); }
    int (*run)(const char*) = symbol<decltype(run)>("PyRun_SimpleString");
    Obj (*get)(const char*) = symbol<decltype(get)>("PyImport_AddModule");
    Obj (*attr)(Obj, const char*) = symbol<decltype(attr)>("PyObject_GetAttrString");
    Obj (*item)(Obj, const char*) = symbol<decltype(item)>("PyDict_GetItemString");
    Obj (*asString)(Obj) = symbol<decltype(asString)>("PyObject_Str");
    Obj (*at)(Obj, int) = symbol<decltype(at)>("PyTuple_GetItem");
    Obj (*index)(Obj, int) = symbol<decltype(index)>("PyList_GetItem");
    int (*length)(Obj) = symbol<decltype(length)>("PyList_Size");
    double (*number)(Obj) = symbol<decltype(number)>("PyFloat_AsDouble");
    long (*integer)(Obj) = symbol<decltype(integer)>("PyInt_AsLong");
    const char* (*text)(Obj) = symbol<decltype(text)>("PyString_AsString");
    void (*dec)(Obj) = symbol<decltype(dec)>("Py_DecRef");
    void (*printError)() = symbol<decltype(printError)>("PyErr_Print");
    void (*setError)(Obj, const char*) = symbol<decltype(setError)>("PyErr_SetString");
    Obj (*error)() = symbol<decltype(error)>("PyErr_Occurred");
    Obj* runtimeError = symbol<Obj*>("PyExc_RuntimeError");
    Python() : lib(LoadLibraryExW((binaryDir()/"python25.dll").c_str(), nullptr,
                           LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32)) {
        static_assert(sizeof(void*) == 4);
        check(lib != nullptr, "load private CPython");
        if (!std::string_view(version()).starts_with("2.5.2 ")) throw std::runtime_error("Unexpected CPython ABI");
        *symbol<int*>("Py_IgnoreEnvironmentFlag") = 1;
        *symbol<int*>("Py_NoSiteFlag") = 1;
        symbol<void(*)(int)>("Py_InitializeEx")(0);
        symbol<void(*)(const char*)>("PySys_SetPath")("");
        if (run("import sys\nsys.path[:] = []\nsys.path_hooks[:] = []\nsys.path_importer_cache.clear()\n"
                "assert sys.version_info[:3] == (2,5,2) and sys.maxint == 2147483647 and sys.maxunicode == 65535\n"
                "assert not [m for m in sys.modules.values() if getattr(m, '__file__', None)]\n"))
            throw std::runtime_error("Unexpected Python environment");
    }
    ~Python() { symbol<void(*)()>("Py_Finalize")(); }
    Python(const Python&) = delete;
    Python& operator=(const Python&) = delete;
};
inline void isolatedSession() {
    // Check the actual, running token again before loading any script engine.
    confined(GetCurrentProcess());
    check(SetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_SYSTEM32) != FALSE, "restrict library directories");
    const auto app = binaryDir();
    auto profile = fs::current_path();
    if (profile.parent_path() != app.parent_path() ||
        (profile.filename()!="profile" && profile.filename()!="test-profile" && profile.filename()!="feature-profile"))
        throw std::runtime_error("Wrong profile directory");
    // The launcher checks the parent; it deliberately grants this token no access to it.
    for (const auto& p : {app, profile}) plainFile(p);
    // The package, including the two official runtime DLLs, must be read-only to the game.
    Handle denied(CreateFileW((app/L"python25.dll").c_str(), FILE_WRITE_DATA, FILE_SHARE_READ,
                              nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr));
    check(denied.h == INVALID_HANDLE_VALUE && GetLastError() == ERROR_ACCESS_DENIED, "runtime is writable");
    Handle save(CreateFileW(L"write.probe", GENERIC_WRITE | DELETE, 0, nullptr, CREATE_ALWAYS,
                            FILE_ATTRIBUTE_TEMPORARY | FILE_FLAG_DELETE_ON_CLOSE, nullptr));
    check(save.h != INVALID_HANDLE_VALUE, "private storage unavailable");
}
}
