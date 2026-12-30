#include "session.hpp"
#include "isolation.hpp"
#include <fstream>

namespace sky
{
  namespace
  {
    constexpr size_t save_limit = 262144;

    Path profile_path(std::string_view file)
    {
      for (auto name : {"player.dat", "social.dat", "sound.dat", "hangar.dat", "rivals.dat"})
        if (file == name)
          return name;
      throw std::invalid_argument("Unknown profile stream");
    }

    void replace_file(const Path& path, const std::string& bytes)
    {
      if (bytes.empty() || bytes.size() > save_limit)
        throw std::runtime_error("Invalid save size");
      Path staging = path;
      staging.replace_extension(L".new");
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
    }
  }

  std::string Session::read(std::string_view file) const
  {
    const auto path = profile_path(file);
    if (!fs::exists(path))
      return {};
    plainFile(path);
    const auto size = fs::file_size(path);
    if (!size || size > save_limit)
      throw std::runtime_error("Invalid profile size: " + path.string());
    std::string bytes(static_cast<size_t>(size), '\0');
    std::ifstream in(path, std::ios::binary);
    if (!in.read(bytes.data(), bytes.size()))
      throw std::runtime_error("Could not read " + path.string());
    return bytes;
  }

  void Session::write(std::string_view file, const std::string& bytes)
  {
    if (file == "player.dat" && read(file) != player_snapshot)
      throw std::runtime_error("The pilot file has changed. Reopen the game before saving.");
    replace_file(profile_path(file), bytes);
    if (file == "player.dat")
      player_snapshot = bytes;
  }

  void Session::save()
  {
    write("player.dat", encode_pilots(pilots));
  }
}
