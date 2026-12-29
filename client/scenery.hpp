#pragma once
#include "animation.hpp"
#include <memory>

namespace sky {
// Loops the animations a space gives its own placed models, from data/<space>.scenery.
// Every copy of a model shares one clock, so each clip is posed and skinned once a frame
// however many copies stand in the map. Collision keeps using the untouched scene.
class Scenery {
public:
    enum class Kind : uint32_t { Rigid, Facing, Skin };
    struct Draw {
        Kind kind;
        uint32_t clip, index; // index names a bone of the clip, or a skin
        Box box;              // covers the whole clip in model space
    };
    // The scene must be the staged one: throws if the packet was written for another.
    Scenery(const Path& file, const Scene& scene);
    ~Scenery();
    Scenery(const Scenery&) = delete;
    Scenery& operator=(const Scenery&) = delete;

    // Instance i of the scene is drawn from here instead.
    bool replaces(size_t instance) const;
    // Mesh i belongs to draw i; each instance holds the placement of one model copy.
    // Facing meshes keep the quad's centre in position and its corner offset in normal.
    Scene takeModels();
    // Instance i of takeModels() stands in for this instance of the scene, for per-instance lighting.
    // Its mesh keeps that instance's vertex count and order, whichever dye it wears.
    const std::vector<uint32_t>& sources() const;
    const std::vector<Draw>& draws() const;
    size_t skins() const;
    size_t vertices(size_t skin) const;

    void update(float seconds);
    // Model space transform for this frame; compose it with the placement.
    const Transform& pose(const Draw& draw) const;
    void skin(size_t skin, Vertex* out) const;
private:
    struct State;
    std::unique_ptr<State> state;
};
}
