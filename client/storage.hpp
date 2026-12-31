#pragma once
#include "isolation.hpp"
#ifdef __APPLE__
#include <cerrno>
#include <cstdio>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#else
#include <fstream>
#endif

namespace sky::storage
{
  constexpr size_t profile_limit = 262144;

#ifdef __APPLE__
  inline bool plain(const struct stat& info)
  {
    return S_ISREG(info.st_mode) && info.st_nlink == 1;
  }

  struct File
  {
    const int h;

    explicit File(const fs::path& path, int flags = O_RDONLY)
        : h(::open(path.c_str(), flags | O_NOFOLLOW | O_CLOEXEC | O_NONBLOCK, 0600))
    {
    }

    File(const File&) = delete;
    File& operator=(const File&) = delete;

    ~File()
    {
      if (h >= 0)
        ::close(h);
    }

    bool inspect(struct stat& info) const
    {
      return h >= 0 && ::fstat(h, &info) == 0 && plain(info);
    }
  };

  inline bool read_block(int file, void* data, size_t size)
  {
    auto* bytes = static_cast<char*>(data);
    while (size)
    {
      const auto n = ::read(file, bytes, size);
      if (n < 0 && errno == EINTR)
        continue;
      if (n <= 0)
        return false;
      bytes += n;
      size -= n;
    }
    return true;
  }

  inline bool write_block(int file, const void* data, size_t size)
  {
    auto* bytes = static_cast<const char*>(data);
    while (size)
    {
      const auto n = ::write(file, bytes, size);
      if (n < 0 && errno == EINTR)
        continue;
      if (n <= 0)
        return false;
      bytes += n;
      size -= n;
    }
    return true;
  }

  inline bool discard(const fs::path& path)
  {
    struct stat info;
    if (::lstat(path.c_str(), &info) != 0)
      return errno == ENOENT;
    return plain(info) && ::unlink(path.c_str()) == 0;
  }

  struct PendingSave
  {
    const fs::path& path;
    const struct stat& opened;
    bool committed = false;

    bool matches() const
    {
      struct stat current;
      return ::lstat(path.c_str(), &current) == 0 && plain(current) && current.st_dev == opened.st_dev && current.st_ino == opened.st_ino;
    }

    ~PendingSave()
    {
      if (!committed && matches())
        ::unlink(path.c_str());
    }
  };

  template <typename Write> bool replace(const fs::path& path, const fs::path& staging, Write write)
  {
    // Lock before checking a pilot snapshot or truncating a previous interrupted save.
    const File file(staging, O_WRONLY | O_CREAT | O_EXLOCK);
    struct stat opened, current;
    if (!file.inspect(opened))
      return false;
    PendingSave pending{staging, opened};
    if (::fchmod(file.h, 0600) != 0 || ::ftruncate(file.h, 0) != 0 || !write(file.h) || ::fsync(file.h) != 0)
      return false;
    if (::lstat(path.c_str(), &current) == 0 ? !plain(current) : errno != ENOENT)
      return false;
    pending.committed = pending.matches() && ::rename(staging.c_str(), path.c_str()) == 0;
    return pending.committed;
  }
#endif

  inline std::string read_text(const fs::path& path, size_t limit)
  {
#ifdef __APPLE__
    const File file(path);
    if (file.h < 0 && errno == ENOENT)
      return {};
    struct stat info;
    if (!file.inspect(info))
      throw std::runtime_error("Cannot open a private regular file: " + path.string());
    const auto size = static_cast<size_t>(info.st_size);
#else
    if (!fs::exists(path))
      return {};
    plainFile(path);
    const auto size = fs::file_size(path);
#endif
    if (!size || size > limit)
      throw std::runtime_error("Invalid file size: " + path.string());
    std::string bytes(static_cast<size_t>(size), '\0');
#ifdef __APPLE__
    if (!read_block(file.h, bytes.data(), bytes.size()))
#else
    std::ifstream in(path, std::ios::binary);
    if (!in.read(bytes.data(), bytes.size()))
#endif
      throw std::runtime_error("Could not read " + path.string());
    return bytes;
  }
}
