#pragma once
#include <memory>
#include <string>

namespace sky {
struct Frame;

// Local procedural effects only. Keys are the script event paths, not filenames.
class Audio {
public:
    Audio();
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
    std::unique_ptr<State> state;
};
}
