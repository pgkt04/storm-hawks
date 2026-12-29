#pragma once
#include <filesystem>
#include <memory>
#include <string>

namespace sky
{
  struct Frame;

  // Local effects only; every music/ event is ignored. Keys are the script event paths, not filenames.
  class Audio
  {
  public:
    Audio(); // procedural effects only
    // Prefer the original recordings in data/sounds.bank; events without one stay procedural.
    // Throws std::runtime_error when that file is missing or damaged.
    explicit Audio(const std::filesystem::path& data);
    ~Audio();
    Audio(const Audio&) = delete;
    Audio& operator=(const Audio&) = delete;

    void play(const std::string& key);
    void stop(const std::string& key);
    void update(const Frame& frame);
    void setVolume(float volume); // local master gain, 0..1
    bool available() const noexcept;

  private:
    struct State;
    std::unique_ptr<State> m_state;
  };
}
