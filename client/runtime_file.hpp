#pragma once
#include "isolation.hpp"
#include <bcrypt.h>
#include <array>
#include <string_view>

namespace sky {
// Keep read handles without share-write/share-delete until the worker exits.
// The DLLs are the two PSF MSI payloads; no installation path is consulted.
class RuntimeFile {
    Handle lock;
public:
    RuntimeFile(const fs::path& file, std::string_view expected) {
        plainFile(file);
        lock.h=CreateFileW(file.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,
                           FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
        check(lock.h!=INVALID_HANDLE_VALUE,"lock Python dependency");
        LARGE_INTEGER bytes{};
        check(GetFileSizeEx(lock.h,&bytes) && bytes.QuadPart>0 && bytes.QuadPart<4*1024*1024,
              "Python runtime size");
        std::vector<BYTE> data(static_cast<size_t>(bytes.QuadPart));
        DWORD n = 0;
        check(ReadFile(lock.h,data.data(),static_cast<DWORD>(data.size()),&n,nullptr) && n==data.size(),
              "read Python dependency");
        std::array<BYTE,32> digest{};
        if (BCryptHash(BCRYPT_SHA256_ALG_HANDLE,nullptr,0,data.data(),n,digest.data(),32) != 0)
            throw std::runtime_error("SHA-256 unavailable");
        constexpr std::string_view hex="0123456789abcdef";
        std::string key;
        key.reserve(64);
        for (BYTE b:digest) {
            key+=hex[b >> 4];
            key+=hex[b & 15];
        }
        if (key!=expected) throw std::runtime_error("Incorrect PSF file: "+file.filename().string());
    }
};
}
