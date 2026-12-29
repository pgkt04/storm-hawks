#pragma once
#include "map_document.hpp"
#include <memory>
#include <optional>
#include <string>

namespace sky {
class Game;

struct MapStage {
    enum class Kind {
        Preview, // edited map under the studio camera, pilot parked
        Play,    // same map, pilot at spawn, course started
        Restore  // shipped map, pilot back where the studio was opened
    } kind = Kind::Preview;
    std::string space; // original space key supplying the player's world
    Scene scene;
    std::string title;
    Vec3 spawn{}; // feet
    float yaw = 0;
    MapCourse course;
};

// In-game map kit. Drawing only edits the document; scene swaps and course
// starts wait for apply(). Frame order: update(f), Renderer::draw (which calls
// draw), then apply(game) every frame, active or not.
class MapStudio {
public:
    explicit MapStudio(const Path& data); // cheap; geometry is loaded by open()
    ~MapStudio();
    MapStudio(const MapStudio&) = delete;
    MapStudio& operator=(const MapStudio&) = delete;
    void open(const Frame& f); // throws with user-readable text, leaving the studio closed
    bool active() const;  // editing or test driving
    bool testing() const; // the pilot is in the edited map; normal game input applies
    void stopTest();      // back to editing the same document
    bool escape();        // Esc: true when consumed, false when the studio has closed
    void close();         // drop the session; apply() then restores the shipped map and pilot
    void reset() { close(); }
    void update(Frame& f);
    bool draw(const Frame& f); // false once closed
    void apply(Game& game);                // never while drawing
    const MapEdit* document() const;       // null while closed

    // The two halves of apply().
    std::optional<MapStage> takeStage();
    void failed(const std::string& message);
private:
    struct State;
    std::unique_ptr<State> state;
};
}
