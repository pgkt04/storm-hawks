#include "session.hpp"
#include "storage.hpp"

namespace sky
{
  namespace
  {
    Path profile_path(std::string_view file)
    {
      for (auto name : {"player.dat", "social.dat", "sound.dat", "hangar.dat", "rivals.dat"})
        if (file == name)
          return name;
      throw std::invalid_argument("Unknown profile stream");
    }

    void replace_file(const Path& path, const std::string& bytes, auto verify)
    {
      if (bytes.empty() || bytes.size() > storage::profile_limit)
        throw std::runtime_error("Invalid save size");
      Path staging = path;
      staging.replace_extension(".new");
#ifdef __APPLE__
      const auto write = [&](int file)
      {
        verify();
        return storage::write_block(file, bytes.data(), bytes.size());
      };
      if (!storage::replace(path, staging, write))
        throw std::runtime_error("Could not save " + path.string());
#else
      verify();
      if (fs::exists(staging))
      {
        plainFile(staging);
        fs::remove(staging);
      }
      {
        Handle handle(CreateFileW(staging.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr));
        check(handle.h != INVALID_HANDLE_VALUE, "create private save");
        const auto size = static_cast<DWORD>(bytes.size());
        DWORD written = 0;
        check(
          WriteFile(handle.h, bytes.data(), size, &written, nullptr) && written == size && FlushFileBuffers(handle.h),
          "persist private save"
        );
      }
      check(MoveFileExW(staging.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != FALSE, "commit private save");
#endif
    }
  }

  std::string Session::read(std::string_view file) const
  {
    return storage::read_text(profile_path(file), storage::profile_limit);
  }

  void Session::write(std::string_view file, const std::string& bytes)
  {
    replace_file(profile_path(file), bytes, [&]
    {
      if (file == "player.dat" && read(file) != player_snapshot)
        throw std::runtime_error("The pilot file has changed. Reopen the game before saving.");
    });
    if (file == "player.dat")
      player_snapshot = bytes;
  }

  void Session::save()
  {
    write("player.dat", encode_pilots(pilots));
  }
}
