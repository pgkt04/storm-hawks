#include "audio.hpp"
#include "runtime.hpp"

#ifdef __APPLE__
#include <AudioToolbox/AudioQueue.h>
#else
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mmsystem.h>
#include <system_error>
#include <thread>
#endif

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <fstream>
#include <mutex>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

#ifdef _MSC_VER
#pragma comment(lib, "winmm.lib")
#endif

namespace sky
{
  namespace
  {
    constexpr unsigned sampleRate = 48000;
    constexpr float dt = 1.0f / sampleRate;
    constexpr size_t blockFrames = 480; // ten milliseconds, four buffers in flight at most
    constexpr unsigned releaseFrames = 240;

    enum class Cue
    {
      unknown,
      music,
      idle,
      running,
      skyride,
      walk,
      run,
      step,
      left,
      right,
      crystal,
      transform,
      boost,
      jump,
      click,
      countdown,
      go,
      chickens,
      total
    };

    Cue identify(std::string_view key)
    {
      if (key.starts_with("music/"))
        return Cue::music; // includes the result fanfare

      struct Entry
      {
        std::string_view key;
        Cue cue;
      };

      static constexpr Entry events[] = {
        {"effects/engineidle", Cue::idle},
        {"effects/enginerunning", Cue::running},
        {"effects/engineskyride", Cue::skyride},
        {"effects/walk", Cue::walk},
        {"effects/run", Cue::run},
        {"effects/step", Cue::step},
        {"effects/footstep1", Cue::left},
        {"effects/footstep2", Cue::right},
        {"effects/gotcrystal", Cue::crystal},
        {"effects/transform", Cue::transform},
        {"effects/boost", Cue::boost},
        {"effects/jump", Cue::jump},
        {"UI/clickbutton", Cue::click},
        {"effects/countdown", Cue::countdown},
        {"effects/go", Cue::go},
        {"effects/chickens", Cue::chickens}
      };
      for (const auto& entry : events)
        if (entry.key == key)
          return entry.cue;
      return Cue::unknown;
    }

    // Events which sound until they are stopped. The first three are engines, then the two gaits.
    constexpr std::array loopCues{Cue::idle, Cue::running, Cue::skyride, Cue::walk, Cue::run};
    constexpr size_t engineCount = 3, walkLoop = 3, runLoop = 4;

    int loop_index(Cue cue)
    {
      const auto it = std::find(loopCues.begin(), loopCues.end(), cue);
      return it == loopCues.end() ? -1 : static_cast<int>(it - loopCues.begin());
    }

    struct Stereo
    {
      float left, right;
    };

    // An original recording with its authored event level. Empty when the event is procedural.
    struct Clip
    {
      std::vector<int16_t> pcm;
      uint32_t rate{}, channels{}, frames{};
      float volume{}, variation{};

      // In output samples.
      unsigned length() const
      {
        return static_cast<unsigned>((uint64_t{frames} * sampleRate + rate - 1) / rate);
      }

      bool valid() const
      {
        return volume >= 0.0f && volume <= 1.0f && variation >= 0.0f && variation <= volume && rate >= 8000 && rate <= sampleRate &&
               (channels == 1 || channels == 2) && frames;
      }
    };

    // Exact rational position, so that a loop of any length never drifts.
    struct Cursor
    {
      uint32_t frame{}, phase{};

      Stereo next(const Clip& clip, bool loop)
      {
        const int16_t* a = &clip.pcm[size_t{frame} * clip.channels];
        static constexpr int16_t silence[2]{};
        const int16_t* b = frame + 1 < clip.frames ? a + clip.channels : loop ? clip.pcm.data() : silence;
        const float t = static_cast<float>(phase) * dt;
        const auto at = [&](size_t c)
        {
          return (static_cast<float>(a[c]) + t * static_cast<float>(b[c] - a[c])) * (1.0f / 32768.0f);
        };
        const Stereo out{at(0), at(clip.channels - 1)};
        phase += clip.rate; // never above the output rate
        if (phase >= sampleRate)
        {
          phase -= sampleRate;
          if (++frame == clip.frames && loop)
            frame = 0;
        }
        return out;
      }
    };

    using Bank = std::array<Clip, static_cast<size_t>(Cue::total)>;

    // Little endian: "SKYSND01", event count, then per event its key (length, bytes), whether it
    // plays once, volume, variation, rate, channels, frames and interleaved 16 bit samples.
    Bank load_bank(const std::filesystem::path& path)
    {
      std::ifstream file(path, std::ios::binary | std::ios::ate);
      if (!file)
        throw std::runtime_error("Cannot read data/sounds.bank; prepare the private data cache");
      auto remaining = static_cast<uint64_t>(file.tellg());
      file.seekg(0);
      const auto bytes = [&](void* out, size_t size)
      {
        if (size > remaining || !file.read(static_cast<char*>(out), static_cast<std::streamsize>(size)))
          throw std::runtime_error("Truncated sound bank");
        remaining -= size;
      };
      const auto read = [&](auto&... values)
      {
        (bytes(&values, sizeof(values)), ...);
      };
      char magic[8];
      read(magic);
      if (std::string_view(magic, sizeof(magic)) != "SKYSND01")
        throw std::runtime_error("Unknown sound bank format");
      Bank bank;
      uint32_t count;
      for (read(count); count; --count)
      {
        char name[64];
        uint32_t size, once;
        read(size);
        if (size > sizeof(name))
          throw std::runtime_error("Invalid sound event name");
        bytes(name, size);
        const Cue cue = identify({name, size});
        if (cue == Cue::unknown || cue == Cue::music)
          throw std::runtime_error("Unexpected sound event");
        Clip& clip = bank[static_cast<size_t>(cue)];
        read(once);
        if (!clip.pcm.empty() || once != (loop_index(cue) < 0 ? 1u : 0u))
          throw std::runtime_error("Conflicting sound event");
        read(clip.volume, clip.variation, clip.rate, clip.channels, clip.frames);
        if (!clip.valid() || clip.frames > remaining / (sizeof(int16_t) * clip.channels))
          throw std::runtime_error("Invalid sound recording");
        clip.pcm.resize(size_t{clip.frames} * clip.channels);
        bytes(clip.pcm.data(), clip.pcm.size() * sizeof(int16_t));
      }
      if (remaining)
        throw std::runtime_error("Trailing sound bank data");
      return bank;
    }

    uint32_t bits(uint32_t& state)
    {
      state ^= state << 13;
      state ^= state >> 17;
      state ^= state << 5;
      return state;
    }

    float noise(uint32_t& state)
    {
      return static_cast<float>(bits(state) >> 8) * (1.0f / 8388608.0f) - 1.0f;
    }

    float oscillator(float& phase, float hz)
    {
      phase += hz * dt;
      if (phase >= 1.0f)
        phase -= 1.0f;
      return phase;
    }

    float sine(float phase)
    {
      return std::sin(6.28318530718f * phase);
    }

    float triangle(float phase)
    {
      return 1.0f - 4.0f * std::abs(phase - 0.5f);
    }

    float decay(float time, float seconds)
    {
      const float x = std::max(0.0f, 1.0f - time / seconds);
      return x * x;
    }

    struct Voice
    {
      Cue cue{};
      unsigned age{}, length{}, releasing{}; // in output samples
      uint32_t seed{};
      float p{}, q{}, r{}; // oscillator phases
      float low{}, tune{}, pan{};
      Cursor at; // recordings only, as is gain
      float gain{};

      void release()
      {
        if (!releasing)
          releasing = releaseFrames;
      }

      // Advance one sample and return the fade applied by an early stop.
      float advance()
      {
        float fade = 1.0f;
        if (releasing != 0)
        {
          fade = static_cast<float>(releasing) / releaseFrames;
          if (--releasing == 0)
            age = length;
        }
        ++age;
        return fade;
      }
    };

    unsigned length_of(Cue cue)
    {
      switch (cue)
      {
        case Cue::walk:
        case Cue::run:
        case Cue::left:
        case Cue::right:
        case Cue::step:
          return 8544;
        case Cue::crystal:
          return 17760;
        case Cue::transform:
          return 29280;
        case Cue::boost:
          return 36000;
        case Cue::jump:
          return 12960;
        case Cue::click:
          return 1824;
        case Cue::countdown:
          return 5040;
        case Cue::go:
          return 10320;
        default:
          return 0;
      }
    }

    float sample_voice(Voice& v)
    {
      const float t = static_cast<float>(v.age) * dt;
      const float u = static_cast<float>(v.age) / static_cast<float>(v.length);
      const float tail = 1.0f - u;
      float signal = 0.0f;
      switch (v.cue)
      {
        case Cue::walk:
        case Cue::run:
        case Cue::step:
        case Cue::left:
        case Cue::right:
        {
          const float grain = noise(v.seed);
          v.low += 0.12f * (grain - v.low);
          const float heel = sine(oscillator(v.p, (62.0f + 76.0f * decay(t, 0.085f)) * v.tune));
          signal = heel * 0.30f * decay(t, 0.105f) + (0.60f * v.low + 0.095f * grain * decay(t, 0.040f)) * tail * tail;
          break;
        }
        case Cue::crystal:
        {
          // A small struck object: inharmonic resonances damp at different rates.
          const float a = sine(oscillator(v.p, 1260.0f * v.tune));
          const float b = sine(oscillator(v.q, 2137.0f * v.tune));
          const float c = sine(oscillator(v.r, 3409.0f * v.tune));
          signal = 0.20f * a * tail * tail + 0.13f * b * decay(t, 0.194f) + 0.077f * c * decay(t, 0.088f);
          break;
        }
        case Cue::transform:
        {
          const float grain = noise(v.seed);
          v.low += 0.24f * (grain - v.low);
          const float teeth = triangle(oscillator(v.p, (187.0f + 640.0f * tail) * v.tune));
          const float wheel = triangle(oscillator(v.q, 26.0f + 16.0f * tail));
          const float latch = std::max(0.0f, 1.0f - std::abs(t - 0.435f) * 21.0f);
          signal = (0.12f * teeth + 0.22f * v.low) * (0.7f + 0.3f * wheel) * tail +
                   latch * latch * (0.32f * v.low + 0.19f * sine(oscillator(v.r, 123.0f)));
          break;
        }
        case Cue::boost:
        {
          const float grain = noise(v.seed);
          const float swell = std::min(1.0f, t * 20.0f) * tail;
          v.low += (0.06f + 0.20f * swell) * (grain - v.low);
          const float jet = sine(oscillator(v.p, 136.0f + 890.0f * swell));
          signal = swell * (0.67f * v.low + 0.105f * grain + 0.12f * jet);
          break;
        }
        case Cue::jump:
        {
          const float grain = noise(v.seed);
          v.low += (0.05f + 0.16f * tail) * (grain - v.low);
          const float push = sine(oscillator(v.p, (104.0f - 49.0f * u) * v.tune));
          signal = 0.24f * push * decay(t, 0.115f) + 0.55f * v.low * tail * tail;
          break;
        }
        case Cue::click:
        {
          const float grain = noise(v.seed);
          v.low += 0.40f * (grain - v.low);
          signal = (0.23f * (grain - v.low) + 0.18f * triangle(oscillator(v.p, 1100.0f))) * tail * tail;
          break;
        }
        case Cue::countdown:
        case Cue::go:
        {
          const float hz = v.cue == Cue::go ? 1040.0f : 740.0f;
          const float phase = oscillator(v.p, hz);
          signal = (0.20f * sine(phase) + 0.065f * triangle(phase)) * std::min(1.0f, tail * 4.0f);
          break;
        }
        default:
          break;
      }
      signal *= std::min(1.0f, static_cast<float>(v.age) / 60.0f);
      return signal * v.advance();
    }

    struct Loop
    {
      bool requested{};
      float gain{};
      Cursor at; // recordings only

      // Fade towards the requested state. False once silent.
      bool advance(bool allowed)
      {
        const bool on = requested && allowed;
        if (!on && gain == 0.0f)
          return false;
        gain += 0.0014f * ((on ? 1.0f : 0.0f) - gain);
        if (on || gain >= 0.00015f)
          return true;
        gain = 0.0f;
        at = {};
        return false;
      }
    };

    struct Engine
    {
      float crank{}, turbine{}, low{};
      uint32_t seed{};

      float sample(size_t model, float speed)
      {
        const float air = noise(seed);
        low += (model == 2 ? 0.11f : 0.055f) * (air - low);
        if (model == 2)
        {
          const float speed_hz = 67.0f + 1.02f * speed;
          const float blade = sine(oscillator(crank, speed_hz));
          const float whine = sine(oscillator(turbine, 3.0f * speed_hz + 152.0f));
          return 0.094f * blade + 0.039f * whine + (0.17f + 0.0017f * speed) * low * (0.78f + 0.22f * blade);
        }
        const bool idle = model == 0;
        const float hz = idle ? 16.8f + 0.08f * speed : 31.0f + 0.96f * speed;
        const float cycle = oscillator(crank, hz * (1.0f + low * 0.035f));
        const float x = std::max(0.0f, 1.0f - 4.0f * cycle);
        const float pulse = x * x;
        const float bore = triangle(oscillator(turbine, 2.01f * hz));
        return (idle ? 0.76f : 1.0f) *
               (0.31f * (pulse - 1.0f / 12.0f) + 0.082f * sine(cycle) + 0.046f * bore + (0.12f + 0.46f * pulse) * low);
      }
    };

    // Keep one full scale recording below the knee in pcm(), so it plays undistorted.
    constexpr float recordingLevel = 0.75f;

    int16_t pcm(float signal)
    {
      const float a = std::abs(signal);
      // Unity slope at the knee. Preserve quiet effects when several overlap.
      if (a > 0.78f)
        signal = std::copysign(1.0f - 0.22f / (1.0f + (a - 0.78f) / 0.22f), signal);
      return static_cast<int16_t>(signal * 32767.0f);
    }

    struct Mixer
    {
      Bank bank;
      std::array<Voice, 16> voices{};
      std::array<Loop, loopCues.size()> loops{};
      std::array<Engine, engineCount> engines{};
      size_t used{};
      uint32_t seed = 0x83b291c7u;
      float speed{}, targetSpeed{}, master = 1.0f, volume = 1.0f;
      bool paused{}, inWorld{}, odd{};
      unsigned strideWait{};
      int raceMessage{};

      explicit Mixer(Bank recordings = {}) : bank(std::move(recordings))
      {
        for (auto& engine : engines)
          engine.seed = bits(seed);
      }

      const Clip& clip(Cue cue) const
      {
        return bank[static_cast<size_t>(cue)];
      }

      bool recorded(Cue cue) const
      {
        return !clip(cue).pcm.empty();
      }

      bool procedural(size_t gait) const
      {
        return loops[gait].requested && !recorded(loopCues[gait]);
      }

      Loop* loop_of(Cue cue)
      {
        const int i = loop_index(cue);
        return i < 0 ? nullptr : &loops[static_cast<size_t>(i)];
      }

      // Bounded polyphony: when full, replace the transient nearest completion.
      Voice& claim_voice()
      {
        if (used < voices.size())
          return voices[used++];
        return *std::min_element(
          voices.begin(), voices.end(), [](const Voice& a, const Voice& b) { return a.length - a.age < b.length - b.age; }
        );
      }

      // The left foot sounds slightly left. A step which names no foot alternates.
      float pan_of(Cue cue)
      {
        constexpr float side = 0.16f;
        switch (cue)
        {
          case Cue::left:
            return -side;
          case Cue::right:
            return side;
          case Cue::step:
          case Cue::run:
          case Cue::walk:
            odd = !odd;
            return odd ? side : -side;
          default:
            return 0.0f;
        }
      }

      void strike(Cue cue)
      {
        const bool original = recorded(cue);
        const unsigned length = original ? clip(cue).length() : length_of(cue);
        if (!length)
          return;
        // The original events allow a single playback each: a new one takes over.
        if (original)
          release_voices(cue);
        Voice& v = claim_voice();
        v = {};
        v.cue = cue;
        v.length = length;
        v.seed = bits(seed);
        if (original)
        {
          const Clip& c = clip(cue);
          v.gain = recordingLevel * (c.volume - c.variation * (0.5f + 0.5f * noise(seed)));
          return;
        }
        v.tune = 1.0f + 0.064f * noise(seed);
        v.pan = pan_of(cue);
      }

      void play(Cue cue)
      {
        if (Loop* loop = loop_of(cue))
          loop->requested = true;
        else if (!paused && volume > 0.0f)
          strike(cue);
      }

      void release_voices(Cue cue)
      {
        for (size_t i = 0; i < used; ++i)
          if (voices[i].cue == cue)
            voices[i].release();
      }

      void release_all()
      {
        for (size_t i = 0; i < used; ++i)
          voices[i].release();
      }

      void stop(Cue cue)
      {
        if (Loop* loop = loop_of(cue))
          loop->requested = false;
        if (!loops[walkLoop].requested && !loops[runLoop].requested)
          strideWait = 0;
        release_voices(cue);
      }

      // Returns whether the feeder has something new to render.
      bool update(const Frame& f)
      {
        const bool was_allowed = inWorld && !paused;
        if (f.paused && !paused)
          release_all();
        paused = f.paused;
        inWorld = f.mode == "world" || f.mode == "race";
        targetSpeed = std::isfinite(f.speed) ? std::min(120.0f, std::abs(f.speed)) : 0.0f;
        // The race countdown's own messages, not a second clock.
        const int message = f.mode != "race" ? 0 : f.message == "Ready" ? 1 : f.message == "Set" ? 2 : f.message == "Go!" ? 3 : 0;
        const bool cue = message && message != raceMessage;
        if (cue)
          play(message == 3 ? Cue::go : Cue::countdown);
        raceMessage = message;
        return cue || was_allowed != (inWorld && !paused);
      }

      void mix_loops(bool allowed, Stereo& out)
      {
        speed += 0.00045f * (targetSpeed - speed);
        for (size_t i = 0; i < loops.size(); ++i)
        {
          Loop& loop = loops[i];
          const bool original = recorded(loopCues[i]);
          if ((!original && i >= engineCount) || !loop.advance(allowed))
            continue; // procedural gaits are strides, not loops
          if (original)
          {
            const Clip& c = clip(loopCues[i]);
            const Stereo s = loop.at.next(c, true);
            out.left += s.left * loop.gain * c.volume * recordingLevel;
            out.right += s.right * loop.gain * c.volume * recordingLevel;
          }
          else
          {
            const float s = loop.gain * engines[i].sample(i, speed);
            out.left += s;
            out.right += s;
          }
        }
      }

      void stride(Cue gait)
      {
        if (!strideWait)
        {
          strike(gait);
          const float rate = (gait == Cue::run ? 2.8f : 1.65f) + std::min(0.85f, speed * 0.055f);
          strideWait = static_cast<unsigned>(static_cast<float>(sampleRate) / rate);
        }
        --strideWait;
      }

      void mix_voices(Stereo& out)
      {
        for (size_t i = 0; i < used;)
        {
          Voice& v = voices[i];
          if (recorded(v.cue))
          {
            const Stereo s = v.at.next(clip(v.cue), false);
            const float gain = v.gain * v.advance();
            out.left += s.left * gain;
            out.right += s.right * gain;
          }
          else
          {
            const float s = sample_voice(v);
            out.left += s * (1.0f - v.pan);
            out.right += s * (1.0f + v.pan);
          }
          if (v.age < v.length)
            ++i;
          else if (i != --used)
            v = voices[used];
        }
      }

      // Fills one stereo block. False when there is nothing to hear.
      bool render(int16_t* dest)
      {
        const bool loops_allowed = inWorld && !paused && volume > 0.0f;
        const bool looping = std::any_of(
          loops.begin(), loops.end(), [loops_allowed](const Loop& loop) { return (loops_allowed && loop.requested) || loop.gain != 0.0f; }
        );
        if (!used && !looping)
        {
          master = volume;
          return false;
        }
        const bool run = procedural(runLoop);
        const bool striding = loops_allowed && (run || procedural(walkLoop));
        for (size_t n = 0; n < blockFrames; ++n)
        {
          Stereo out{};
          if (looping)
            mix_loops(loops_allowed, out);
          if (striding)
            stride(run ? Cue::run : Cue::walk);
          mix_voices(out);
          master += (volume - master) * 0.004f;
          dest[n * 2] = pcm(out.left * master);
          dest[n * 2 + 1] = pcm(out.right * master);
        }
        return true;
      }
    };

#ifdef __APPLE__
    bool succeeded(const char* operation, OSStatus result)
    {
      if (result != noErr)
        std::fprintf(stderr, "Sky Race audio: %s failed (code %d)\n", operation, static_cast<int>(result));
      return result == noErr;
    }
#else
    void audio_error(const char* operation, unsigned long code)
    {
      char text[160]{};
      std::snprintf(text, sizeof(text), "Sky Race audio: %s failed (code %lu)\n", operation, code);
      OutputDebugStringA(text);
      std::fputs(text, stderr);
    }

    bool succeeded(const char* operation, MMRESULT result)
    {
      if (result != MMSYSERR_NOERROR)
        audio_error(operation, result);
      return result == MMSYSERR_NOERROR;
    }
#endif
  }

  struct Audio::State
  {
    std::mutex lock;
    Mixer mixer;
    std::atomic<bool> ready{false};
    bool unknownReported{};

#ifdef __APPLE__
    AudioQueueRef device{};
#else
    struct Block
    {
      WAVEHDR header{};
      std::array<int16_t, blockFrames * 2> samples{};
    };

    std::array<Block, 4> blocks{};
    size_t prepared{};
    HANDLE wake{};
    HWAVEOUT device{};
    std::thread feeder;
    std::atomic<bool> closing{false};
#endif

    explicit State(Bank bank) : mixer(std::move(bank))
    {
    }

    // Null without a usable device.
    static std::unique_ptr<State> start(Bank bank)
    {
      auto state = std::make_unique<State>(std::move(bank));
      if (!state->open())
        state.reset();
      return state;
    }

    bool mix(int16_t* samples)
    {
      const std::lock_guard guard(lock);
      return mixer.render(samples);
    }

    void change(auto action)
    {
      {
        const std::lock_guard guard(lock);
        if (!action(mixer))
          return;
      }
#ifndef __APPLE__
      SetEvent(wake);
#endif
    }

#ifdef __APPLE__
    static constexpr UInt32 blockBytes = blockFrames * 2 * sizeof(int16_t);

    OSStatus enqueue(AudioQueueBufferRef buffer)
    {
      auto* samples = static_cast<int16_t*>(buffer->mAudioData);
      if (!mix(samples))
        std::fill_n(samples, blockFrames * 2, 0);
      buffer->mAudioDataByteSize = blockBytes;
      return AudioQueueEnqueueBuffer(device, buffer, 0, nullptr);
    }

    static void refill(void* context, AudioQueueRef, AudioQueueBufferRef buffer)
    {
      auto& state = *static_cast<State*>(context);
      if (state.ready && state.enqueue(buffer) != noErr)
        state.ready = false;
    }

    bool open()
    {
      AudioStreamBasicDescription format{};
      format.mSampleRate = sampleRate;
      format.mFormatID = kAudioFormatLinearPCM;
      format.mFormatFlags = kLinearPCMFormatFlagIsSignedInteger | kLinearPCMFormatFlagIsPacked;
      format.mBytesPerPacket = format.mBytesPerFrame = 4;
      format.mFramesPerPacket = 1;
      format.mChannelsPerFrame = 2;
      format.mBitsPerChannel = 16;
      if (!succeeded("AudioQueueNewOutput", AudioQueueNewOutput(&format, refill, this, nullptr, nullptr, 0, &device)))
        return false;
      for (int i = 0; i < 3; ++i)
      {
        AudioQueueBufferRef buffer;
        if (!succeeded("AudioQueueAllocateBuffer", AudioQueueAllocateBuffer(device, blockBytes, &buffer)) ||
            !succeeded("AudioQueueEnqueueBuffer", enqueue(buffer)))
          return false;
      }
      ready = true;
      return succeeded("AudioQueueStart", AudioQueueStart(device, nullptr));
    }

    ~State()
    {
      ready = false;
      if (device)
        succeeded("AudioQueueDispose", AudioQueueDispose(device, true));
    }
#else
    bool open()
    {
      wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
      if (!wake)
      {
        audio_error("CreateEvent", GetLastError());
        return false;
      }
      WAVEFORMATEX format{};
      format.wFormatTag = WAVE_FORMAT_PCM;
      format.nChannels = 2;
      format.nSamplesPerSec = sampleRate;
      format.wBitsPerSample = 16;
      format.nBlockAlign = 4;
      format.nAvgBytesPerSec = sampleRate * format.nBlockAlign;
      if (!succeeded("waveOutOpen", waveOutOpen(&device, WAVE_MAPPER, &format, reinterpret_cast<DWORD_PTR>(wake), 0, CALLBACK_EVENT)))
      {
        device = nullptr;
        return false;
      }
      for (auto& block : blocks)
      {
        block.header.lpData = reinterpret_cast<LPSTR>(block.samples.data());
        block.header.dwBufferLength = static_cast<DWORD>(sizeof(block.samples));
        if (!succeeded("waveOutPrepareHeader", waveOutPrepareHeader(device, &block.header, sizeof(WAVEHDR))))
          return false;
        ++prepared;
      }
      ready = true;
      try
      {
        feeder = std::thread(&State::feed, this);
      }
      catch (const std::system_error& error)
      {
        ready = false;
        audio_error("audio feeder thread", static_cast<unsigned long>(error.code().value()));
        return false;
      }
      return true;
    }

    ~State()
    {
      closing = true;
      if (feeder.joinable())
      {
        SetEvent(wake);
        feeder.join();
      }
      if (device)
      {
        succeeded("waveOutReset", waveOutReset(device));
        for (size_t i = 0; i < prepared; ++i)
          succeeded("waveOutUnprepareHeader", waveOutUnprepareHeader(device, &blocks[i].header, sizeof(WAVEHDR)));
        succeeded("waveOutClose", waveOutClose(device));
      }
      if (wake)
        CloseHandle(wake);
    }

    // Queues every block the driver has returned. False if the device failed.
    bool refill(size_t& next)
    {
      for (size_t i = 0; i < blocks.size(); ++i)
      {
        Block& block = blocks[next];
        if (block.header.dwFlags & WHDR_INQUEUE)
          return true;
        if (!mix(block.samples.data()))
          return true;
        if (!succeeded("waveOutWrite", waveOutWrite(device, &block.header, sizeof(WAVEHDR))))
          return false;
        next = (next + 1) % blocks.size();
      }
      return true;
    }

    void feed()
    {
      size_t next = 0;
      for (;;)
      {
        if (WaitForSingleObject(wake, INFINITE) != WAIT_OBJECT_0)
        {
          ready = false;
          audio_error("audio wait", GetLastError());
          return;
        }
        if (closing)
          return;
        if (!refill(next))
        {
          ready = false;
          return;
        }
      }
    }
#endif
  };

  Audio::Audio() : m_state(State::start({}))
  {
  }

  Audio::Audio(const std::filesystem::path& data) : m_state(State::start(load_bank(data / "sounds.bank")))
  {
  }

  Audio::~Audio() = default;

  bool Audio::available() const noexcept
  {
    return m_state && m_state->ready.load();
  }

  void Audio::play(const std::string& key)
  {
    if (!available())
      return;
    const Cue cue = identify(key);
    if (cue == Cue::music)
      return;
    m_state->change([&](Mixer& mixer)
    {
      if (cue == Cue::unknown)
      {
        if (!m_state->unknownReported)
        {
          m_state->unknownReported = true;
          constexpr auto message = "Sky Race audio: unsupported event (not a file path)\n";
#ifdef __APPLE__
          std::fputs(message, stderr);
#else
          OutputDebugStringA(message);
#endif
        }
        return false;
      }
      mixer.play(cue);
      return true;
    });
  }

  void Audio::stop(const std::string& key)
  {
    if (!available())
      return;
    const Cue cue = identify(key);
    if (cue == Cue::music || cue == Cue::unknown)
      return;
    const std::lock_guard guard(m_state->lock);
    m_state->mixer.stop(cue);
  }

  void Audio::update(const Frame& frame)
  {
    if (!available())
      return;
    m_state->change([&](Mixer& mixer) { return mixer.update(frame); });
  }

  void Audio::setVolume(float volume)
  {
    if (!available() || !std::isfinite(volume))
      return;
    m_state->change([&](Mixer& mixer)
    {
      volume = std::clamp(volume, 0.0f, 1.0f);
      if (mixer.volume == volume)
        return false;
      mixer.volume = volume;
      if (!volume)
        mixer.release_all();
      return true;
    });
  }
}
