#pragma once
#include "animation.hpp"
#include <d3d11.h>
#include <wrl/client.h>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace sky {
// Per-instance vertex stream, 16 bytes: R32G32_UINT then R32G32_FLOAT. The default is plain daylight.
struct LightRef {
    uint32_t bake = 0;  // 1 + first baked colour of this instance, or 0
    uint32_t lamps = 0; // first lamp list entry << 8 | lamps
    float sun = 1;      // share of sunlight and sky ambient
    float glow = 0;     // the material's self illumination
};

// The sun, sky, lamps, baked light, smoke and lens flares the game's spaces were authored with,
// from data/<space>.light. All light is summed in display space as the shipped shaders did.
class Lighting {
public:
    using Textures = std::function<Microsoft::WRL::ComPtr<ID3D11ShaderResourceView>(const std::string& key)>;
    Lighting(ID3D11Device* device, const Path& data, Textures textures);
    ~Lighting();
    Lighting(const Lighting&) = delete;
    Lighting& operator=(const Lighting&) = delete;

    // Light every instance of a scene and make its map current. The map is recognised by its own
    // untouched placements: those keep their baked light, moved or new ones are lit by the
    // lamps around them, and a scene with none is open daylight without lamps.
    std::vector<LightRef> place(const Scene& scene);
    // Light for something that moves. Constant time, no allocation.
    LightRef actor(const std::string& model, Vec3 position) const;
    Vec3 sun() const; // unit direction towards it

    // HLSL to put before the scene shaders: objectLight, surfaceLight, domeColour and haze.
    // It owns b2, s3, VS t3-t5 and PS t6.
    static const char* shader();
    void bind(ID3D11DeviceContext* context, Vec3 eye, float seconds);
    // Smoke, then flares. Needs the renderer's frame constants in b0 and its depth buffer bound;
    // leaves input layout, topology, shaders and blending changed.
    void effects(ID3D11DeviceContext* context, Vec3 eye, Vec3 forward, float seconds);
private:
    struct State;
    std::unique_ptr<State> state;
};
}
