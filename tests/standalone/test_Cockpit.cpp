#include "../../standalone/runtime.hpp"

#include <algorithm>
#include <numbers>
#include <stdexcept>

namespace {
using Surface = std::vector<uint32_t>;

void require(bool value, const char* detail) {
    if (!value) throw std::runtime_error(detail);
}

void verifySurface(const Surface& pixels, int width, int height) {
    require(pixels.size() == static_cast<size_t>(width) * height, "incorrect HUD row count");
    bool translucent = false;
    for (const uint32_t p : pixels) {
        const auto a = p >> 24;
        require((p & 255) <= a && ((p >> 8) & 255) <= a && ((p >> 16) & 255) <= a,
                "HUD is not premultiplied");
        translucent |= a > 0 && a < 255;
    }
    require(translucent, "overlay lost fractional coverage");
    for (int y = height / 2; y < height * 13 / 20; ++y)
        for (int x = width * 9 / 20; x < width * 11 / 20; ++x)
            require(pixels[static_cast<size_t>(y) * width + x] == 0, "pilot masked by stale UI");
}

constexpr int width = 960, height = 540;

// Restrict comparison to the guidance display: the radar intentionally
// rotates the player symbol in absolute rather than relative coordinates.
bool sameGuidance(const Surface& a, const Surface& b) {
    for (size_t y = 0; y < height / 5; ++y) {
        const size_t start = y * width + width * 3 / 8;
        if (!std::equal(a.data() + start, a.data() + start + width / 4, b.data() + start)) return false;
    }
    return true;
}
} // namespace

int main() {
    sky::Frame frame;
    frame.mode = "menu";
    frame.name = "Pilot";
    frame.space = "saharr_test_2";
    Surface pixels;
    sky::drawHud(frame, width, height, pixels);
    const Surface menu = pixels;
    frame.name = "Second pilot";
    sky::drawHud(frame, width, height, pixels);
    require(menu != pixels, "selected pilot not reflected on menu");

    frame.mode = "world";
    frame.vehicle = "avatar";
    frame.help = true;
    sky::drawHud(frame, 803, 601, pixels);
    require(pixels[300 * 803 + 401] != 0, "no help overlay");
    frame.help = false;
    sky::drawHud(frame, 803, 601, pixels);
    verifySurface(pixels, 803, 601);

    frame.mode = "race";
    frame.vehicle = "bike";
    frame.laps = 1;
    frame.totalLaps = 2;
    frame.target = 0;
    frame.gates = {{0, 0, 100}, {100, 0, 0}};
    Surface ahead;
    sky::drawHud(frame, width, height, ahead);
    verifySurface(ahead, width, height);
    frame.gates[0] = {100, 0, 0};
    frame.gates[1] = {0, 0, -100};
    sky::drawHud(frame, width, height, pixels);
    require(!sameGuidance(ahead, pixels), "east gate shown straight ahead while facing north");
    frame.heading = std::numbers::pi_v<float> / 2;
    sky::drawHud(frame, width, height, pixels);
    require(sameGuidance(ahead, pixels), "turning pilot and gates together changed relative bearing");

    frame.mode = "results";
    frame.result = "3rd place!  |  +50 gold";
    sky::drawHud(frame, width, height, pixels);
    frame.result = "2nd place!  |  +75 gold";
    Surface second;
    sky::drawHud(frame, width, height, second);
    require(pixels != second, "summary did not reflect the script outcome");
}
