#include "clock_units.hpp"
#include "service.hpp"

#include <chrono>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#include <unistd.h>
#endif

namespace whole {

// Only scalar values cross the boundary. No guest arguments, addresses, API
// names, handles, command lines or host environment strings reach the OS.
LocalInput sample_input() {
    using namespace std::chrono;
    const auto now = steady_clock::now().time_since_epoch();
    LocalInput result{};
    result.filetime = clock_units::filetime(system_clock::now().time_since_epoch());
    result.counter = clock_units::counter(now);
    result.frequency = clock_units::counter_frequency;
#ifdef _WIN32
    result.ticks_ms = GetTickCount64();
    result.process_id = GetCurrentProcessId();
    result.thread_id = GetCurrentThreadId();
#else
    result.ticks_ms = static_cast<std::uint64_t>(duration_cast<milliseconds>(now).count());
    result.process_id = static_cast<u32>(getpid());
    // The target ABI here is Windows. No portable Windows thread id is implied.
#endif
    return result;
}

}  // namespace whole
