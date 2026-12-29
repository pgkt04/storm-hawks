#pragma once
#include "runtime.hpp"
#include "scene.hpp"
#include <memory>

namespace sky {
class Audio;
// The only simulation thread is the window thread. Python owns entity state,
// while C++ owns the renderer, surface queries and all local file access.
class Game {
public:
    Game(const Path& data, Renderer& renderer, Audio& sound);
    ~Game();
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
    void action(const char* key);
    Frame update(float dt, float turn, float forward, float pitch, bool jump);
    const Collision& collision() const;
private:
    struct Impl;
    std::unique_ptr<Impl> impl;
};
}
