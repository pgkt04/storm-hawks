#include "machine.hpp"

#include <cstdio>

using namespace pcode;
using namespace pcode::integer;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed check on line %d\n", __LINE__); return 1; } } while (0)

namespace {
constexpr u32 pc = 0x1400;
constexpr unsigned eax = 0, ecx = 4, edx = 8, ebx = 12;

Machine fresh() { return Machine({}, 0x1000, 0x2000, 0x3000, 0x5000, 20); }

template<class F>
bool refuses(F op, Stop reason, Status memory = Status::ok) {
    try { op(); }
    catch (const Fault& f) { return f.reason == reason && f.pc == pc && f.memory == memory; }
    return false;
}

bool unknown(const Step& step, unsigned off, unsigned size) {
    return refuses([&] { (void)step.reg(off, size); }, Stop::undefined_gpr);
}

int byte_ranges() {
    Machine m = fresh();
    Step seed(m, pc, 1);
    for (unsigned off = 0; off < 32; off += 4) {
        CHECK(seed.reg(off, 4) == 0); // preserve the existing initial state
        seed.put(off, 4, 0x71727374u + off);
    }
    seed.retire();

    Step clobber(m, pc, 1);
    clobber.invalidate_volatile();
    for (unsigned off = 0; off < 12; ++off) CHECK(unknown(clobber, off, 1));
    for (unsigned off = ebx; off < 32; off += 4) CHECK(clobber.reg(off, 4) == 0x71727374u + off);
    CHECK(Step(m, pc, 1).reg(edx, 4) == 0x7172737cu); // not visible until retirement
    clobber.retire();

    Step partial(m, pc, 1);
    partial.put(eax + 1, 1, 0xaf); // AH by itself does not define AX
    CHECK(partial.reg(eax + 1, 1) == 0xaf && unknown(partial, eax, 2));
    partial.put(eax, 1, 0xb2);
    CHECK(partial.reg(eax, 2) == 0xafb2 && unknown(partial, eax, 4));
    partial.put(eax + 2, 2, 0xc3d4);
    CHECK(partial.reg(eax, 4) == 0xc3d4afb2);
    partial.put(edx + 3, 1, 0x59);
    CHECK(partial.reg(11, 2) == 0x8059 && unknown(partial, 10, 3)); // range crosses into EBX
    partial.put(31, 1, 0xf7);
    CHECK(partial.reg(28, 4) == 0xf7727390);
    partial.retire();
    Step seen(m, pc, 1);
    CHECK(seen.reg(eax, 4) == 0xc3d4afb2 && seen.reg(31, 1) == 0xf7);
    CHECK(unknown(seen, ecx, 4) && unknown(seen, edx, 4) && seen.reg(11, 2) == 0x8059);
    return 0;
}

int known_results() {
    Machine m = fresh();
    Step pair(m, pc, 1);
    pair.invalidate_volatile();
    pair.put(eax, 4, 0xcccc1111);
    pair.put(edx, 4, 0x2222dddd);
    pair.retire();
    Step scalar(m, pc, 1);
    CHECK(scalar.reg(eax, 4) == 0xcccc1111 && scalar.reg(edx, 4) == 0x2222dddd && unknown(scalar, ecx, 4));
    scalar.invalidate_volatile();
    scalar.put(eax, 4, 0); // a defined zero result is not an unknown return
    scalar.retire();
    Step no_result(m, pc, 1);
    CHECK(no_result.reg(eax, 4) == 0 && unknown(no_result, edx, 4));
    no_result.invalidate_volatile();
    no_result.retire();
    Step seen(m, pc, 1);
    CHECK(unknown(seen, eax, 1) && unknown(seen, ecx + 1, 1) && unknown(seen, edx + 3, 1));
    return 0;
}

int rollback() {
    Machine m = fresh();
    Step seed(m, pc, 1);
    seed.invalidate_volatile();
    seed.put(eax, 4, 0x12345678);
    seed.put(ecx + 1, 1, 0x45);
    seed.retire();
    const auto left = m.remaining;
    Step failed(m, pc, 1);
    failed.invalidate_volatile();
    failed.put(edx, 4, 0x90abcdef);
    failed.store(0x6000, 4, 0x88); // unmapped in this fixture
    CHECK(refuses([&] { failed.retire(); }, Stop::memory, GuestMemory::unmapped));
    Step seen(m, pc, 1);
    CHECK(m.remaining == left && seen.reg(eax, 4) == 0x12345678);
    CHECK(seen.reg(ecx + 1, 1) == 0x45 && unknown(seen, ecx, 2) && unknown(seen, edx, 4));
    return 0;
}

int import_tag() {
    Machine m = fresh();
    constexpr ImportDefinition def{0x1200, pc, 0x2800, ebx};
    Step(m, pc, 6).retire_import(def);
    Step clobber(m, pc, 1);
    clobber.invalidate_volatile();
    CHECK(clobber.holds_import(def) && unknown(clobber, edx + 3, 1));
    CHECK(refuses([&] { (void)clobber.reg(ebx, 4); }, Stop::unsupported));
    clobber.retire();
    Step overwrite(m, pc, 1);
    CHECK(overwrite.holds_import(def));
    CHECK(refuses([&] { overwrite.put(ebx + 1, 1, 0x77); }, Stop::unsupported));
    CHECK(refuses([&] { (void)overwrite.reg(edx + 3, 2); }, Stop::unsupported));
    overwrite.put(ebx, 4, 0x654321de); // a full independent numeric definition supersedes the tag
    CHECK(!overwrite.holds_import(def) && overwrite.reg(ebx, 4) == 0x654321de);
    CHECK(Step(m, pc, 1).holds_import(def));
    overwrite.retire();
    Step seen(m, pc, 1);
    CHECK(!seen.holds_import(def) && seen.reg(ebx, 4) == 0x654321de && unknown(seen, edx + 3, 1));
    return 0;
}
} // namespace

int main() { return byte_ranges() || known_results() || rollback() || import_tag(); }
