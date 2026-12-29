// Synthetic only. Link with whole/service.cpp and whole/program.cpp, not local_input.cpp.
#include "service.hpp"

#include <array>
#include <cstdio>
#include <optional>

using namespace whole;

namespace {
constexpr LocalInput sample{0x0123456789abcdef, 77, 0x1122334455667788, 1000, 21, 22};
}

namespace whole {
LocalInput sample_input() { return sample; }
}

namespace {
constexpr u32 entry = 0x1100, callee = 0x1200, resume = 0x1105;
constexpr u32 stack_lo = 0x3000, stack_hi = 0x5000, top = 0x4000, slot = top - 4;
constexpr u32 data = 0x8000, sealed = 0x9000, hole = 0xa000;
constexpr u32 delimiter = sealed + 4;
constexpr u32 stale = 0x11111111, sentinel = 0x5a5a5a5a;
constexpr Word budget = 100;
constexpr CallEdge edges[] = {{entry, callee, resume}};
constexpr std::array<unsigned, 6> status_flags{512, 514, 516, 518, 519, 523};
constexpr Site setup{entry, 1, Site::whole_instruction};

struct View {
    std::array<u8, 32> gpr;
    std::array<bool, status_flags.size()> known;
    Word remaining;
    std::size_t depth;
    u32 cursor, below;
    bool operator==(const View&) const = default;
};

struct Refusal {
    bool blocked;
    Stop stop;
    Status memory;
    CallStatus call;
};

u32 peek(Client& m, u32 address) {
    u32 value{};
    if (m.ram.load(setup, address, value) != Status::ok) throw Fault{Stop::memory, address};
    return value;
}

void poke(Client& m, u32 address, u32 value) {
    if (m.ram.store(setup, address, value) != Status::ok) throw Fault{Stop::memory, address};
}

u32 reg(Client& m, unsigned offset) {
    u32 value = 0;
    for (unsigned i = 0; i < 4; ++i) value |= u32(m.regs.gpr[offset + i]) << (8 * i);
    return value;
}

View view(Client& m) {
    View result{m.regs.gpr, {}, m.remaining, m.policy.depth(), m.environment.token_cursor, peek(m, slot)};
    for (std::size_t i = 0; i < status_flags.size(); ++i) result.known[i] = m.regs.known.defined(status_flags[i]);
    return result;
}

void enter(Client& m, u32 pointer) {
    Step s(m, entry, 1);
    s.put(esp, 4, pointer);
    s.put(0, 4, stale);
    for (const auto flag : status_flags) s.set_flag(flag, 1);
    s.retire();
}

struct Fixture : Client {
    explicit Fixture(u32 pointer) : Client(edges, 0x1000, 0x2000, stack_lo, stack_hi, budget) {
        initialize_thread(*this, stack_lo, stack_hi, entry);
        constexpr std::array<u8, 6> text{'a', ' ', 'b', 0, ' ', 0};
        if (ram.map_page(setup, data, GuestMemory::Rights::read_write) != Status::ok ||
            ram.map_page(setup, sealed, GuestMemory::Rights::read, text) != Status::ok)
            throw Fault{Stop::memory, entry};
        poke(*this, slot, sentinel);
        enter(*this, pointer);
    }
};

template<class F>
std::optional<Refusal> refusal(F action) {
    try {
        action();
    } catch (const Blocked&) {
        return Refusal{true, Stop::unsupported, Status::ok, CallStatus::ok};
    } catch (const Fault& f) {
        return Refusal{false, f.reason, f.memory, f.call};
    }
    return std::nullopt;
}

std::optional<Refusal> attempt(Client& m, Service service, u32 pc = entry) {
    return refusal([&] { local_call(m, pc, service); });
}
}

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed on line %d\n", __LINE__); return 1; } } while (false)

int main() {
    {   // One retirement: output, stdcall cleanup, saved resume, no surviving flags.
        Fixture m(top);
        const auto before = m.remaining;
        poke(m, top, data);
        CHECK(!attempt(m, Service::system_filetime));
        CHECK(peek(m, data) == u32(sample.filetime) && peek(m, data + 4) == u32(sample.filetime >> 32));
        CHECK(reg(m, esp) == top + 4 && peek(m, slot) == entry + 6 && m.remaining == before - 1);
        for (const auto flag : status_flags) {
            const auto stop = refusal([&] { Step(m, entry, 1).flag(flag); });
            CHECK(stop && !stop->blocked && stop->stop == Stop::undefined_flag);
        }
    }
    {   // cdecl keeps the arguments; the result is the value, not a success bit.
        Fixture m(top);
        poke(m, data, 0x00622061);  // "a b"
        poke(m, top, data);
        poke(m, top + 4, delimiter);
        CHECK(!attempt(m, Service::string_token));
        CHECK(reg(m, esp) == top && reg(m, 0) == data && m.environment.token_cursor == data + 2);
        CHECK(peek(m, data) == 0x00620061);
    }
    {   // Arguments may not extend over the live return slot, and RET still works.
        Fixture m(top);
        const auto to = call(m, entry, entry, callee, resume);
        CHECK(to.owner == callee && to.pc == callee && reg(m, esp) == slot);
        CHECK(!attempt(m, Service::thread_id, callee));
        CHECK(reg(m, 0) == sample.thread_id && reg(m, esp) == slot && peek(m, slot) == resume);
        const auto before = view(m);
        const auto stop = attempt(m, Service::system_filetime, callee + 6);
        CHECK(stop && !stop->blocked && stop->stop == Stop::bad_call && stop->call == CallStatus::stack_bounds);
        CHECK(view(m) == before);
        const auto back = ret(m, callee + 6, 1, 0);
        CHECK(back.owner == entry && back.pc == resume && m.policy.depth() == 0 && reg(m, esp) == top);
    }
    // A refused output leaves registers, flags, budget, stack and RAM alone.
    for (const Service service : {Service::system_filetime, Service::performance_counter, Service::startup_info}) {
        for (const u32 output : {slot, slot - 4, slot - 7, slot + 3, sealed, hole, sealed - 4, UINT32_MAX - 3, 0u}) {
            Fixture m(top);
            poke(m, top, output);
            poke(m, sealed - 4, sentinel);
            const auto before = view(m);
            CHECK(attempt(m, service).has_value());
            CHECK(view(m) == before && peek(m, sealed - 4) == sentinel && peek(m, slot - 4) == 0);
        }
    }
    for (const u32 pointer : {stack_lo, stack_lo + 3, stack_hi, stack_hi + 4, 0u, 2u, UINT32_MAX}) {
        Fixture m(top);
        enter(m, pointer);
        const auto before = view(m);
        const auto stop = attempt(m, Service::system_filetime);
        CHECK(stop && !stop->blocked && stop->stop == Stop::bad_call && view(m) == before);
    }
    {
        Fixture m(top);
        poke(m, top, data);
        m.remaining = 0;
        const auto before = view(m);
        const auto stop = attempt(m, Service::system_filetime);
        CHECK(stop && !stop->blocked && stop->stop == Stop::exhausted && view(m) == before && peek(m, data) == 0);
    }
    for (const Service service : {Service::memory_copy, Service::memory_set}) {
        Fixture m(top);
        poke(m, top, data);
        poke(m, top + 4, service == Service::memory_copy ? data + 8 : 0x11223344u);
        poke(m, top + 8, 4);
        poke(m, data + 8, 0x0badf00du);
        CHECK(!attempt(m, service));
        CHECK(peek(m, slot) == entry + 5 && Step(m, entry, 5).reg(esp, 4) == top);
        CHECK(peek(m, data) == (service == Service::memory_copy ? 0x0badf00du : 0x44444444u));
    }
    for (const Service service : {Service::string_length, Service::string_compare}) {
        Fixture m(top);
        const auto before = view(m);
        const auto stop = attempt(m, service);
        CHECK(stop && stop->blocked && view(m) == before);
    }
    {   // No cursor, then a read-only token: neither may invent or advance one.
        Fixture m(top);
        poke(m, top, 0);
        poke(m, top + 4, delimiter);
        auto before = view(m);
        auto stop = attempt(m, Service::string_token);
        CHECK(stop && stop->blocked && view(m) == before);
        poke(m, top, sealed);
        before = view(m);
        stop = attempt(m, Service::string_token);
        CHECK(stop && !stop->blocked && stop->memory == GuestMemory::denied && view(m) == before);
    }
    return 0;
}
