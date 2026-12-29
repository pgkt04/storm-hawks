// Standalone native control: compile this translation unit alone. The sample mixer
// is exercised directly; no game scripts, device, callbacks or assets are needed.
#include "../../standalone/audio.cpp"
#include <stdexcept>

namespace {
using Block = std::array<int16_t, 2 * sky::blockFrames>;

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}
long long energy(const Block& b, size_t channel) {
    long long sum = 0;
    for (size_t i = channel; i < b.size(); i += 2) sum += static_cast<long long>(b[i]) * b[i];
    return sum;
}
void drains(sky::Mixer& mixer) {
    Block b;
    for (size_t i = 0; i < 150; ++i) if (!mixer.render(b.data())) return;
    throw std::runtime_error("audio continued after release");
}
void play(sky::Mixer& mixer, std::string_view event) { mixer.play(sky::identify(event)); }

void footsteps() {
    for (const char* event : {"effects/footstep1", "effects/footstep2"}) {
        sky::Mixer m;
        Block b;
        play(m, event);
        check(m.render(b.data()), "missing step");
        const auto left = energy(b, 0), right = energy(b, 1);
        check(left > 0 && right > 0, "silent step");
        check((left > right) == (std::string_view(event) == "effects/footstep1"), "wrong foot position");
        drains(m);
    }
}

void engine() {
    sky::Frame f;
    f.mode = "world";
    f.speed = 35.0f;
    sky::Mixer a, b;
    a.update(f); b.update(f);
    play(a, "effects/enginerunning");
    for (unsigned i = 0; i < 80; ++i) {
        play(b, "effects/enginerunning"); // repeated script requests must not restart a loop
        Block l, r;
        check(a.render(l.data()) && b.render(r.data()), "engine dropped out");
        check(energy(l, 0) > 0 && l == r, "duplicate engine play changed the sound");
    }
    f.paused = true;
    a.update(f); b.update(f);
    drains(a); drains(b);
    b.stop(sky::identify("effects/enginerunning"));
    f.paused = false;
    a.update(f); b.update(f);
    Block out;
    check(a.render(out.data()) && energy(out, 0) > 0, "active engine lost on resume");
    check(!b.render(out.data()), "stopped engine restarted on resume");
}

void overlappingPickup() {
    sky::Mixer boost, both;
    Block a, b;
    play(boost, "effects/boost");
    play(both, "effects/boost");
    play(both, "effects/gotcrystal");
    check(boost.render(a.data()) && both.render(b.data()) && a != b, "crystal suppressed during boost");
    both.stop(sky::identify("effects/gotcrystal"));
    check(boost.render(a.data()) && both.render(b.data()), "stop cut unrelated boost");
    check(boost.render(a.data()) && both.render(b.data()) && a == b, "released pickup still in mix");
    drains(both);
}

void raceSignals() {
    sky::Mixer m;
    sky::Frame f;
    Block b;
    f.message = "Ready";
    f.mode = "menu";
    m.update(f);
    check(!m.render(b.data()), "menu triggered a countdown");
    f.mode = "race";
    for (const char* message : {"Ready", "Set", "Go!"}) {
        f.message = message;
        m.update(f);
        check(m.render(b.data()) && energy(b, 0) > 0, "missing countdown signal");
        drains(m);
        m.update(f);
        check(!m.render(b.data()), "timer-free frame repeated a countdown signal");
    }
    play(m, "music/fanfare");
    check(!m.render(b.data()), "unsupported music produced output");
}
}

int main() {
    footsteps();
    engine();
    overlappingPickup();
    raceSignals();
}
