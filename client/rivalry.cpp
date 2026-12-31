#include "rivalry.hpp"
#include "storage.hpp"
#ifdef __APPLE__
#include <CoreFoundation/CFString.h>
#endif
#include <algorithm>
#include <cmath>
#include <cstring>
#include <format>
#include <iterator>
#include <numbers>
#include <type_traits>
#include <utility>

namespace sky
{
  namespace
  {
#ifdef __APPLE__
    constexpr const char* records[]{"saharr.times", "cave.times"};
    constexpr const char* staging[]{"saharr.times.new", "cave.times.new"};
#else
    constexpr const wchar_t* records[]{L"saharr.times", L"cave.times"};
    constexpr const wchar_t* staging[]{L"saharr.times.new", L"cave.times.new"};
#endif
    constexpr std::string_view spaces[]{"saharr_test_2", "cave_track"};
    constexpr std::string_view forms[]{"avatar", "bike", "plane"};
    constexpr int laps[]{2, 1};
    constexpr uint32_t maxPilots = 32;
    constexpr float maxClock = 1800.f;
    constexpr uint32_t maxSamples = 18000 + 8; // 10 Hz plus the start, gates and finish
    constexpr uint32_t formatId = 0x01524853;  // SHR, version 1

    struct Header
    {
      uint32_t format, track, runs;
    };

    bool valid_name(std::string_view name)
    {
      if (name.empty() || name.size() > 60 || name.find_first_not_of(' ') == name.npos)
        return false;
      for (unsigned char c : name)
        if (c < 32 || c == 127)
          return false;
#ifdef __APPLE__
      const auto text = CFStringCreateWithBytesNoCopy(
        kCFAllocatorDefault, reinterpret_cast<const UInt8*>(name.data()), static_cast<CFIndex>(name.size()), kCFStringEncodingUTF8, false,
        kCFAllocatorNull
      );
      if (!text)
        return false;
      const auto length = CFStringGetLength(text);
      CFRelease(text);
#else
      const int length = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, name.data(), static_cast<int>(name.size()), nullptr, 0);
#endif
      return length > 0 && length <= 15;
    }

    bool contested(const Frame& f)
    {
      return !f.standings.empty() || std::ranges::any_of(f.actors, [](const Actor& a) { return a.id != 0; });
    }

#ifdef __APPLE__
    using storage::read_block;
    using storage::write_block;
#else
    bool plain(HANDLE file)
    {
      BY_HANDLE_FILE_INFORMATION info{};
      return GetFileType(file) == FILE_TYPE_DISK && GetFileInformationByHandle(file, &info) &&
             !(info.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) && info.nNumberOfLinks == 1;
    }

    bool read_block(HANDLE file, void* data, DWORD size)
    {
      DWORD got = 0;
      return ReadFile(file, data, size, &got, nullptr) && got == size;
    }

    bool write_block(HANDLE file, const void* data, DWORD size)
    {
      DWORD put = 0;
      return WriteFile(file, data, size, &put, nullptr) && put == size;
    }
#endif
  }

  bool Rivalry::Run::valid(int track) const
  {
    if (score.name[sizeof(score.name) - 1] || !valid_name(score.name) || !(score.time > 0 && score.time < maxClock) || score.crystals < 0 ||
        score.crystals > 65535 || score.boosts < 0 || score.boosts > 65535 || path.size() != score.count || path.size() < 2 ||
        path.size() > maxSamples || path.front().clock != 0 || !(std::abs(path.back().clock - score.time - 1.5f) < .001f))
      return false;
    const int sectors = 3 * laps[track] - 1;
    int split = 0;
    float last = -1;
    for (const auto& s : path)
    {
      if (!(s.clock > last && s.clock <= maxClock) || (last >= 0 && s.clock - last > .3f) ||
          !(std::abs(s.position.x) <= 1100 && std::abs(s.position.y) <= 1100 && std::abs(s.position.z) <= 1100 && std::abs(s.yaw) <= 7 &&
            std::abs(s.pitch) <= 7 && std::abs(s.roll) <= 7 && s.scale > 0 && s.scale <= 10 && s.phase >= 0 && s.phase <= 1) ||
          s.form >= std::size(forms) || s.clip[sizeof(s.clip) - 1])
        return false;
      for (char c : s.clip)
      {
        if (!c)
          break;
        if (c != '_' && !(c >= 'a' && c <= 'z') && !(c >= 'A' && c <= 'Z') && !(c >= '0' && c <= '9'))
          return false;
      }
      if (split < sectors && s.clock > 0 && s.clock < path.back().clock && s.clock == score.splits[split])
        ++split;
      last = s.clock;
    }
    return split == sectors;
  }

  bool Rivalry::Board::load(int track)
  {
    // The archive contains fixed-width, pointer-free records. Never follow a
    // link, derive a path from a pilot name or deserialize an object graph.
    static_assert(sizeof(Header) == 12 && sizeof(Score) == 100 && sizeof(Sample) == 56);
    static_assert(std::is_trivially_copyable_v<Score> && std::is_trivially_copyable_v<Sample>);
#ifdef __APPLE__
    const storage::File file(records[track]);
    if (file.h < 0)
      return errno == ENOENT;
    struct stat info;
    if (!file.inspect(info))
      return false;
    const auto size = info.st_size;
#else
    Handle file(CreateFileW(records[track], GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
    if (file.h == INVALID_HANDLE_VALUE)
      return GetLastError() == ERROR_FILE_NOT_FOUND;
    LARGE_INTEGER length{};
    if (!plain(file.h) || !GetFileSizeEx(file.h, &length))
      return false;
    const auto size = length.QuadPart;
#endif
    constexpr int64_t maxSize = sizeof(Header) + maxPilots * (sizeof(Score) + maxSamples * sizeof(Sample));
    if (size > maxSize)
      return false;
    Header header{};
    if (!read_block(file.h, &header, sizeof(header)) || header.format != formatId || header.track != static_cast<uint32_t>(track) ||
        !header.runs || header.runs > maxPilots)
      return false;
    auto remaining = size - static_cast<int64_t>(sizeof(header));
    bests.reserve(header.runs);
    for (uint32_t n = 0; n < header.runs; ++n)
    {
      Run run;
      auto& score = run.score;
      if (!read_block(file.h, &score, sizeof(score)) || score.count < 2 || score.count > maxSamples)
        return false;
      const auto bytes = static_cast<uint32_t>(score.count * sizeof(Sample));
      remaining -= static_cast<int64_t>(sizeof(score)) + bytes;
      if (remaining < 0)
        return false;
      run.path.resize(score.count);
      if (!read_block(file.h, run.path.data(), bytes) || !run.valid(track))
        return false;
      for (const auto& old : bests)
        if (!std::strcmp(old.score.name, score.name))
          return false;
      bests.push_back(std::move(run));
    }
    if (remaining != 0)
      return false;
    rank();
    return true;
  }

  bool Rivalry::Board::save(int track) const
  {
    const auto write = [&](auto file)
    {
      const Header header{formatId, static_cast<uint32_t>(track), static_cast<uint32_t>(bests.size())};
      if (!write_block(file, &header, sizeof(header)))
        return false;
      for (const auto& run : bests)
      {
        if (!write_block(file, &run.score, sizeof(run.score)) ||
            !write_block(file, run.path.data(), static_cast<uint32_t>(run.path.size() * sizeof(Sample))))
          return false;
      }
      return true;
    };
#ifdef __APPLE__
    return storage::replace(records[track], staging[track], write);
#else
    {
      Handle file(CreateFileW(staging[track], GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_ALWAYS, FILE_FLAG_OPEN_REPARSE_POINT, nullptr)
      );
      if (file.h == INVALID_HANDLE_VALUE || !plain(file.h) || !SetEndOfFile(file.h) || !write(file.h) || !FlushFileBuffers(file.h))
        return false;
    }
    {
      Handle old(CreateFileW(records[track], GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT, nullptr));
      if (old.h == INVALID_HANDLE_VALUE ? GetLastError() != ERROR_FILE_NOT_FOUND : !plain(old.h))
        return false;
    }
    return MoveFileExW(staging[track], records[track], MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != FALSE;
#endif
  }

  void Rivalry::Board::rank()
  {
    std::sort(
      bests.begin(), bests.end(), [](const Run& a, const Run& b)
      { return a.score.time == b.score.time ? std::strcmp(a.score.name, b.score.name) < 0 : a.score.time < b.score.time; }
    );
  }

  Rivalry::Board& Rivalry::board(int track)
  {
    auto& b = m_courses[track];
    if (!b.loaded)
    {
      b.loaded = true;
      if (m_enabled && !b.load(track))
      {
        b.bests.clear();
        b.damaged = true;
        b.warning = "Can't read local records. New bests last this session only.";
      }
    }
    return b;
  }

  float Rivalry::personalBest(int track, std::string_view pilot)
  {
    if (track == 0 || track == 1)
    {
      for (const auto& run : board(track).bests)
        if (pilot == run.score.name)
          return run.score.time;
    }
    return 0;
  }

  std::string Rivalry::clock_text(float seconds)
  {
    const auto t = std::lround(seconds * 100.0);
    return std::format("{:02}:{:02}.{:02}", t / 6000, (t / 100) % 60, t % 100);
  }

  bool Rivalry::select(int track, int index)
  {
    if ((track != 0 && track != 1) || index < -1 || index >= static_cast<int>(board(track).bests.size()))
      return false;
    choice = track;
    m_challenge = track;
    m_ghost = index;
    return true;
  }

  void Rivalry::reset()
  {
    choice = -1;
    m_row = 0;
    m_fault.clear();
  }

  Actor Rivalry::Run::pose(float clock) const
  {
    const auto next = std::upper_bound(path.begin(), path.end(), clock, [](float time, const Sample& s) { return time < s.clock; });
    const auto& a = *(next - 1);
    const auto& b = *next;
    const Vec3 d{b.position.x - a.position.x, b.position.y - a.position.y, b.position.z - a.position.z};
    const float dt = b.clock - a.clock;
    // A recovery teleport is not a straight flight through the intervening scenery.
    const float limit = 1.f + 140.f * dt;
    const float t = d.x * d.x + d.y * d.y + d.z * d.z > limit * limit ? 0 : (clock - a.clock) / dt;
    Actor actor;
    actor.model = forms[a.form];
    actor.position = {a.position.x + t * d.x, a.position.y + t * d.y, a.position.z + t * d.z};
    actor.yaw = a.yaw + t * std::remainder(b.yaw - a.yaw, 2.f * std::numbers::pi_v<float>);
    actor.pitch = std::lerp(a.pitch, b.pitch, t);
    actor.roll = std::lerp(a.roll, b.roll, t);
    actor.scale = std::lerp(a.scale, b.scale, t);
    actor.clip = a.clip;
    actor.phase = a.phase;
    if (a.form == b.form && !std::strcmp(a.clip, b.clip))
    {
      actor.phase += t * std::remainder(b.phase - a.phase, 1.f);
      if (actor.phase < 0)
        actor.phase += 1;
      if (actor.phase > 1)
        actor.phase -= 1;
    }
    actor.ghost = true;
    return actor;
  }

  bool Rivalry::sample(const Frame& f, bool gate)
  {
    auto& path = m_current.path;
    const float clock = std::max(0.f, f.raceClock);
    if (!path.empty())
    {
      if (clock < path.back().clock)
        return false;
      if (clock == path.back().clock || (!gate && clock - path.back().clock < .1f))
        return true;
    }
    const auto pilot = std::find_if(f.actors.begin(), f.actors.end(), [](const Actor& a) { return a.pilot && !a.id; });
    if (pilot == f.actors.end() || path.size() == maxSamples)
      return false;
    const auto model = std::find(std::begin(forms), std::end(forms), pilot->model);
    if (model == std::end(forms) || pilot->clip.size() >= sizeof(Sample::clip))
      return false;
    Sample s{
      path.empty() ? 0.f : clock,
      pilot->position,
      pilot->yaw,
      pilot->pitch,
      pilot->roll,
      pilot->scale,
      pilot->phase,
      static_cast<uint32_t>(model - std::begin(forms)),
      {}
    };
    std::copy(pilot->clip.begin(), pilot->clip.end(), s.clip);
    path.push_back(s);
    return true;
  }

  void Rivalry::finish(const Frame& f)
  {
    // Use RaceInfo's final time, not the rounded race HUD or time since Go!
    // The recovered script deliberately subtracts another 1.5 seconds here.
    auto& score = m_current.score;
    score.time = f.elapsed;
    score.boosts = f.boosts;
    score.crystals = f.crystals;
    score.count = static_cast<uint32_t>(m_current.path.size());
    if (!m_current.valid(m_race))
    {
      m_status = "Incomplete replay - not ranked";
      return;
    }
    auto& b = m_courses[m_race];
    auto old = std::find_if(b.bests.begin(), b.bests.end(), [&](const Run& r) { return f.name == r.score.name; });
    if (m_ghost >= 0)
    {
      const float delta = score.time - b.bests[m_ghost].score.time;
      m_status = delta == 0 ? "Ghost tied" : std::format("{} by {:.2f}s", delta < 0 ? "Won" : "Lost", std::abs(delta));
    }
    else
      m_status.clear();
    if (old != b.bests.end() && score.time >= old->score.time)
    {
      if (m_status.empty())
        m_status = "Personal best  " + clock_text(old->score.time);
      return;
    }
    if (old != b.bests.end())
      *old = std::move(m_current);
    else if (b.bests.size() < maxPilots)
      b.bests.push_back(std::move(m_current));
    else
    {
      m_status = "Local standings full - not saved";
      return;
    }
    b.rank();
    if (!b.damaged)
      b.warning = b.save(m_race) ? "" : "Can't save local records. New bests last this session only.";
    if (!m_status.empty())
      m_status += "  /  ";
    m_status += b.warning.empty() ? "New personal best" : "Session best only";
  }

  void Rivalry::clear_race()
  {
    m_race = m_challenge = m_ghost = -1;
    m_ghost_done = false;
    m_passed = 0;
    m_current = {};
    m_status.clear();
  }

  void Rivalry::update(Frame& f)
  {
    if (!m_enabled)
      return;
    // Frozen frames can be presented again without a fresh Game::update.
    if (!f.actors.empty() && f.actors.back().ghost && !f.actors.back().id)
      f.actors.pop_back();
    f.rivalry.clear();
    const int id = f.trackId;
    if ((id != 0 && id != 1) || (f.mode != "race" && f.mode != "results") || f.space != spaces[id] || f.totalLaps != laps[id] ||
        f.gates.size() != 3)
    {
      // A queued start is consumed on the next simulation tick, not on a
      // repeat presentation of the town frame (e.g. a focus-loss pause).
      if (m_race >= 0 || (m_challenge >= 0 && (f.mode != "world" || f.seconds != m_last_world_time)))
        clear_race();
      m_last_world_time = f.seconds;
      return;
    }
    if (m_race != id)
    {
      if (m_race >= 0)
        clear_race();
      if (f.target != 0 || f.raceClock >= 0 || !valid_name(f.name))
        return;
      m_page = m_race = id;
      if (m_challenge != m_race)
        m_ghost = -1;
      m_challenge = -1;
      std::copy(f.name.begin(), f.name.end(), m_current.score.name);
      const auto pb = personalBest(id, f.name);
      if (m_ghost >= 0)
      {
        const auto& opponent = m_courses[id].bests[m_ghost].score;
        m_status = std::format("Ghost: {}  {}", opponent.name, clock_text(opponent.time));
      }
      else if (pb > 0)
        m_status = "Personal best  " + clock_text(pb);
    }
    if (m_ghost >= 0 && contested(f))
    {
      m_ghost = -1;
      m_status.clear();
    }
    if (m_passed >= 0)
    {
      if (f.target < 0)
      {
        if (!f.raceFinished)
          m_status = m_ghost >= 0 ? "Challenge forfeited" : "";
        else if (m_passed == laps[id] * 3 && f.name == m_current.score.name && sample(f, true))
          finish(f);
        else
          m_status = "Incomplete replay - not ranked";
        m_passed = -1;
        m_current = {};
      }
      else if (f.raceClock > maxClock)
      {
        m_passed = -1;
        m_status = "Over 30 min - not ranked";
      }
      else if (f.raceClock < 0)
      {
        if (m_current.path.empty())
          sample(f, false);
      }
      else
      {
        const bool gate = f.target != m_passed % 3;
        if (f.name != m_current.score.name || !sample(f, gate) || (gate && (f.target != (m_passed + 1) % 3 || m_passed >= laps[id] * 3)))
        {
          m_passed = -1;
          m_status = "Incomplete replay - not ranked";
        }
        else
        {
          if (gate)
          {
            if (m_passed)
              m_current.score.splits[m_passed - 1] = f.raceClock;
            ++m_passed;
          }
          if (m_ghost >= 0 && !m_ghost_done)
          {
            const auto& ghost = m_courses[id].bests[m_ghost];
            if (f.raceClock < ghost.path.back().clock)
            {
              f.actors.push_back(ghost.pose(f.raceClock));
              if (gate && m_passed >= 2)
              {
                const float delta = f.raceClock - ghost.score.splits[m_passed - 2];
                m_status = std::format("{}  /  Split {:+.2f}s", ghost.score.name, delta);
              }
            }
            else
            {
              m_ghost_done = true;
              m_status = "Ghost finished  " + clock_text(ghost.score.time);
            }
          }
        }
      }
    }
    f.rivalry = m_status;
  }
}
