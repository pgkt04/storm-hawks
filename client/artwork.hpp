#pragma once
#include "runtime.hpp"
#include <array>
#include <memory>

struct ImDrawList;
struct ImTextureData;
namespace sky {
// The supplied interface art over the native HUD: the painted maps, crystal
// holders, town buttons, loading screen and key art. Needs a live ImGui
// context from construction to destruction. Opens no windows, takes no input.
class Artwork {
public:
    explicit Artwork(const Path& data);
    ~Artwork();
    Artwork(const Artwork&) = delete;
    Artwork& operator=(const Artwork&) = delete;
    // After every simulation step, drawn or not.
    void update(const Frame& f);
    // Inside an ImGui frame, while nothing else covers the world.
    void draw(const Frame& f) const;
    // Virtual key of the town button at a point in 1280 x 720 HUD units, or 0.
    // VK_RBUTTON stands for the actions menu.
    static unsigned button(const Frame& f, float x, float y);
    // The original clothing icon of a wardrobe style, dyed with ImGui colours.
    // False without a live Artwork.
    static bool garment(ImDrawList* list, float x, float y, float size, int style, uint32_t bright, uint32_t dark);
private:
    struct Canvas;
    struct Sprite { uint16_t x, y, w, h, columns, rows; };
    static constexpr size_t spriteCount = 22;

    void map(Canvas& c, const Frame& f) const;
    void holders(Canvas& c, const Frame& f) const;
    void buttons(Canvas& c, const Frame& f) const;
    void loading(Canvas& c, float age) const;
    void title(Canvas& c, float age) const;

    static const Artwork* live;
    std::unique_ptr<ImTextureData> atlas;
    std::array<Sprite, spriteCount> sprites{};
    std::string mode;
    int custom = 0;
    float coverStart = -1, titleStart = -1;
    bool nearTown = true;
};
}
