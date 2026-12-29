#pragma once
#include "map_studio.hpp"

namespace sky {
// Authored trials run in the pilot's current space on the original pickup
// entities. They never reach the original RaceInfo, its payouts or the save.
namespace track {
// Published every frame as Frame::custom. parked: the pilot is held still
// outside a run, e.g. while the map is being edited or after a test is over.
enum Phase { idle, parked, riding, countdown, racing, finished, results };
struct Status {
    Phase phase = idle;
    // Outcome of the latest run, kept while parked.
    bool complete = false;
    float elapsed = 0;
    int crystals = 0, boosts = 0;
};

// These return an empty string or a player-facing error and must be called
// between frames, right after the scene of the same stage has been swapped in.
// Preview parks, Play starts, Restore returns the pilot to the pose they had
// before the first Preview or Play.
std::string apply(Game& game, const MapStage& stage);
std::string retry(Game& game); // the same course again from its spawn
Status status(Game& game);
}
}
