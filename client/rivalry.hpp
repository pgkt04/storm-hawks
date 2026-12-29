#pragma once
#include "runtime.hpp"
#include <array>
#include <string_view>

namespace sky {
class Game;

class Rivalry {
public:
    explicit Rivalry(bool record=true) : enabled(record) {}
    bool draw(Game&, const Frame&);
    void reset();
    void update(Frame&);

    // A selection queues a replay, never a race result. The host starts the
    // actual RaceInfo session after draw(), reading choice before reset().
    int choice = -1;
    bool select(int track, int row=-1);
    float personalBest(int track, std::string_view pilot);

private:
    struct Sample {
        float clock;
        Vec3 position;
        float yaw, pitch, roll, scale, phase;
        uint32_t form;
        char clip[16];
    };
    struct Score {
        char name[64]{};
        float time = 0;
        std::array<float,5> splits{};
        int crystals = 0, boosts = 0;
        uint32_t count = 0;
    };
    struct Run {
        Score score;
        std::vector<Sample> path;
        bool valid(int track) const;
        Actor pose(float clock) const;
    };
    struct Board {
        std::vector<Run> bests;
        bool loaded = false, damaged = false;
        std::string warning;
        bool load(int track);
        bool save(int track) const;
        void rank();
    };
    static std::string clockText(float seconds);
    Board& board(int track);
    bool sample(const Frame&, bool gate);
    void finish(const Frame&);
    void clearRace();

    bool enabled;
    std::array<Board,2> courses;
    int page = 0, row = 0;
    int challenge = -1, rival = -1;
    float lastWorldTime = 0;
    bool ghostDone = false;
    int race = -1, passed = 0;
    Run current;
    std::string status;
};
}
