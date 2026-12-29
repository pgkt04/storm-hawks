#include "machine.hpp"
#include <cstdio>

using namespace pcode;
using namespace pcode::integer;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed check on line %d\n", __LINE__); return 1; } } while (0)

int main() {
    constexpr CallEdge allow[] = {{0x1100, 0x1200, 0x1105}};
    Machine m(allow, 0x1000, 0x2000, 0x3000, 0x5000, 20);
    const Site site{0x1000, 1, Site::whole_instruction};
    Step first(m, site.va, 1);
    first.put(esp, 4, 0x4000);
    first.put(0, 4, 0x44332211);
    first.put(1, 1, 0x77);
    first.set_flag(518, 1);
    first.retire();
    CHECK(Step(m, site.va, 1).reg(0, 4) == 0x44337711);
    try {
        Step(m, 0x1100, 5).call(0x1100, 0x1200, 0x1105);
        return 1;
    } catch (Fault f) {
        CHECK(f.reason == Stop::memory && m.policy.depth() == 0 && m.remaining == 19);
    }
    CHECK(m.ram.map_page(site, 0x3000, GuestMemory::Rights::read_write) == Status::ok);
    try {
        Step(m, 0x1100, 5).call(0x1100, 0x1400, 0x1105);
        return 1;
    } catch (Fault f) {
        CHECK(f.reason == Stop::bad_call && m.policy.depth() == 0 && m.remaining == 19);
    }
    Transfer next = Step(m, 0x1100, 5).call(0x1100, 0x1200, 0x1105);
    CHECK(next.owner == 0x1200 && next.pc == next.owner && m.policy.depth() == 1);
    CHECK(Step(m, site.va, 1).reg(esp, 4) == 0x3ffc);
    CHECK(Step(m, site.va, 1).load(0x3ffc, 4) == 0x1105);
    CHECK(m.ram.store(site, 0x3ffc, u32{0x1106}) == Status::ok);
    try {
        Step(m, 0x1200, 1).ret(0);
        return 1;
    } catch (Fault f) {
        CHECK(f.reason == Stop::bad_return && m.policy.depth() == 1 && m.remaining == 18);
    }
    CHECK(m.ram.store(site, 0x3ffc, u32{0x1105}) == Status::ok);
    next = Step(m, 0x1200, 1).ret(0);
    CHECK(next.owner == 0x1100 && next.pc == 0x1105 && !m.policy.depth());
    try {
        Step fail(m, site.va, 1);
        fail.put(0, 4, 42);
        fail.invalidate(518);
        fail.store(0x3fff, 2, 41);
        fail.retire();
        return 1;
    } catch (Fault f) {
        CHECK(f.reason == Stop::memory && m.remaining == 17);
    }
    Step live(m, site.va, 1);
    CHECK(live.reg(0, 4) == 0x44337711 && live.flag(518) == 1 && live.load(0x3fff, 1) == 0);
    live.invalidate(518);
    live.retire();
    try {
        Step(m, site.va, 1).flag(518);
        return 1;
    } catch (Fault f) {
        CHECK(f.reason == Stop::undefined_flag && m.remaining == 16);
    }
    return 0;
}
