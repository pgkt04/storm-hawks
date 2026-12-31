// Standalone native control: compile this translation unit alone. The sample mixer
// is exercised directly; no game scripts, device, callbacks or assets are needed.
#include "../../client/audio.cpp"
#ifdef __APPLE__
#include <unistd.h>
#endif

namespace
{
  using Block = std::array<int16_t, 2 * sky::blockFrames>;

  void check(bool condition, const char* message)
  {
    if (!condition)
      throw std::runtime_error(message);
  }

  long long energy(const Block& b, size_t channel)
  {
    long long sum = 0;
    for (size_t i = channel; i < b.size(); i += 2)
      sum += static_cast<long long>(b[i]) * b[i];
    return sum;
  }

  void drains(sky::Mixer& mixer)
  {
    Block b;
    for (size_t i = 0; i < 150; ++i)
      if (!mixer.render(b.data()))
        return;
    throw std::runtime_error("audio continued after release");
  }

  void play(sky::Mixer& mixer, std::string_view event)
  {
    mixer.play(sky::identify(event));
  }

  void footsteps()
  {
    for (const char* event : {"effects/footstep1", "effects/footstep2"})
    {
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

  void engine()
  {
    sky::Frame f;
    f.mode = "world";
    f.speed = 35.0f;
    sky::Mixer a, b;
    a.update(f);
    b.update(f);
    play(a, "effects/enginerunning");
    for (unsigned i = 0; i < 80; ++i)
    {
      play(b, "effects/enginerunning"); // repeated script requests must not restart a loop
      Block l, r;
      check(a.render(l.data()) && b.render(r.data()), "engine dropped out");
      check(energy(l, 0) > 0 && l == r, "duplicate engine play changed the sound");
    }
    f.paused = true;
    a.update(f);
    b.update(f);
    drains(a);
    drains(b);
    b.stop(sky::identify("effects/enginerunning"));
    f.paused = false;
    a.update(f);
    b.update(f);
    Block out;
    check(a.render(out.data()) && energy(out, 0) > 0, "active engine lost on resume");
    check(!b.render(out.data()), "stopped engine restarted on resume");
  }

  void overlapping_pickup()
  {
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

  void race_signals()
  {
    sky::Mixer m;
    sky::Frame f;
    Block b;
    f.message = "Ready";
    f.mode = "menu";
    m.update(f);
    check(!m.render(b.data()), "menu triggered a countdown");
    f.mode = "race";
    for (const char* message : {"Ready", "Set", "Go!"})
    {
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

  // A synthetic sounds.bank beside the other temporary files of this process.
  class BankFile
  {
    static std::filesystem::path temp_path()
    {
#ifdef __APPLE__
      const auto pid = getpid();
#else
      const auto pid = GetCurrentProcessId();
#endif
      return std::filesystem::temp_directory_path() / ("sky-sounds-" + std::to_string(pid) + ".bank");
    }

    std::filesystem::path m_path = temp_path();
    std::string m_body;
    uint32_t m_count{};

    template <class T> void add(T value)
    {
      m_body.append(reinterpret_cast<const char*>(&value), sizeof(value));
    }

  public:
    ~BankFile()
    {
      std::error_code ignored;
      std::filesystem::remove(m_path, ignored);
    }

    void event(
      std::string_view key, bool once, uint32_t rate, uint32_t channels, const std::vector<int16_t>& pcm, float volume = 1.0f,
      float variation = 0.0f
    )
    {
      ++m_count;
      add(static_cast<uint32_t>(key.size()));
      m_body += key;
      add(uint32_t{once});
      add(volume);
      add(variation);
      add(rate);
      add(channels);
      add(static_cast<uint32_t>(pcm.size() / channels));
      for (int16_t value : pcm)
        add(value);
    }

    sky::Bank load(size_t cut = 0)
    {
      std::string file = "SKYSND01";
      file.append(reinterpret_cast<const char*>(&m_count), sizeof(m_count));
      file += m_body;
      file.resize(file.size() - cut);
      std::ofstream(m_path, std::ios::binary | std::ios::trunc).write(file.data(), static_cast<std::streamsize>(file.size()));
      return sky::load_bank(m_path);
    }
  };

  bool close_to(int value, float expected)
  {
    return std::abs(static_cast<float>(value) - expected) <= 1.5f;
  }

  void recorded_effect()
  {
    BankFile file;
    std::vector<int16_t> pcm;
    for (unsigned i = 0; i < 300; ++i)
    {
      pcm.push_back(8000);
      pcm.push_back(-4000);
    }
    file.event("effects/gotcrystal", true, 24000, 2, pcm, 0.5f);
    file.event("effects/footstep1", true, 48000, 1, std::vector<int16_t>(600, 8000), 0.8f, 0.4f);
    sky::Mixer m(file.load());
    Block a, b;
    play(m, "effects/gotcrystal");
    check(m.render(a.data()) && m.render(b.data()), "recording missing");
    const float level = 0.5f * sky::recordingLevel;
    for (size_t i = 0; i < 599; ++i)
    {
      const int16_t* out = i < sky::blockFrames ? &a[2 * i] : &b[2 * (i - sky::blockFrames)];
      check(close_to(out[0], 8000 * level) && close_to(out[1], -4000 * level), "recording altered or resampled wrongly");
    }
    for (size_t i = 2 * (600 - sky::blockFrames); i < b.size(); ++i)
      check(b[i] == 0, "recording ran past its end");
    check(!m.render(a.data()), "finished recording kept the mixer busy");

    // Single playback: restarting replaces the first copy instead of doubling it.
    play(m, "effects/gotcrystal");
    check(m.render(a.data()), "recording missing");
    play(m, "effects/gotcrystal");
    check(m.render(b.data()) && close_to(b[2 * 300], 8000 * level), "restarted recording doubled");
    drains(m);

    bool varied = false;
    int first = 0;
    for (unsigned i = 0; i < 12; ++i)
    {
      play(m, "effects/footstep1");
      check(m.render(a.data()), "recorded step missing");
      const float gain = static_cast<float>(a[200]) / (8000 * sky::recordingLevel);
      check(gain > 0.399f && gain < 0.801f && a[200] == a[201], "step outside its authored volume range");
      if (!i)
        first = a[200];
      varied |= a[200] != first;
      drains(m);
    }
    check(varied, "authored volume variation ignored");
    play(m, "effects/jump"); // no original recording exists
    check(m.render(a.data()) && energy(a, 0) > 0, "procedural effect lost beside recordings");
  }

  void recorded_loop()
  {
    BankFile file;
    std::vector<int16_t> pcm;
    for (int i = 0; i < 147; ++i)
      pcm.push_back(static_cast<int16_t>(i * 100 - 7300));
    file.event("effects/enginerunning", false, 44100, 1, pcm); // exactly 160 output samples
    sky::Mixer m(file.load());
    sky::Frame f;
    f.mode = "world";
    m.update(f);
    play(m, "effects/enginerunning");
    Block a, b;
    for (unsigned i = 0; i < 40; ++i)
      check(m.render(a.data()), "recorded engine dropped out");
    check(m.render(b.data()) && energy(b, 0) > 0, "recorded engine silent");
    for (size_t i = 0; i < b.size(); ++i)
    {
      check(std::abs(b[i] - a[i]) <= 1, "recorded engine drifted");
      if (i >= 320)
        check(std::abs(b[i] - b[i - 320]) <= 1, "recorded engine loop has the wrong period");
    }
    check(close_to(b[0], -7300 * sky::recordingLevel), "recorded engine did not wrap to its first sample");
    f.paused = true;
    m.update(f);
    drains(m);
    f.paused = false;
    m.update(f);
    check(m.render(a.data()) && energy(a, 0) > 0, "recorded engine lost on resume");
    m.stop(sky::identify("effects/enginerunning"));
    drains(m);
  }

  template <class Action> void rejects(Action action, const char* message)
  {
    try
    {
      action();
    }
    catch (const std::runtime_error&)
    {
      return;
    }
    throw std::logic_error(message);
  }

  void damaged_banks()
  {
    const std::vector<int16_t> pcm(50, 100);
    rejects([] { sky::load_bank("no such sounds.bank"); }, "missing bank accepted");
    rejects(
      [&]
      {
        BankFile f;
        f.event("effects/boost", true, 22050, 1, pcm);
        f.load(1);
      },
      "truncated bank accepted"
    );
    rejects(
      [&]
      {
        BankFile f;
        f.event("music/fanfare", true, 22050, 1, pcm);
        f.load();
      },
      "music accepted"
    );
    rejects(
      [&]
      {
        BankFile f;
        f.event("effects/boost", false, 22050, 1, pcm);
        f.load();
      },
      "endless boost accepted"
    );
    rejects(
      [&]
      {
        BankFile f;
        f.event("effects/boost", true, 22050, 3, pcm);
        f.load();
      },
      "bad channel count accepted"
    );
    rejects(
      [&]
      {
        BankFile f;
        f.event("effects/boost", true, 22050, 1, {});
        f.load();
      },
      "empty recording accepted"
    );
  }
}

int main()
{
  recorded_effect();
  recorded_loop();
  damaged_banks();
  footsteps();
  engine();
  overlapping_pickup();
  race_signals();
}
