// Synthetic only. Needs shift_flags.patch: Step::prior_flag and Step::keep_unknown.
#include "integer/machine.hpp"
#include <cstdio>

using namespace pcode::integer;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "failed on line %d\n", __LINE__); return 1; } } while (false)

namespace {
constexpr unsigned zero_flag = 518;

// The retirement tail the emitter produces: flag = count ? fresh : old.
void shift(Machine& m, Word count, Word fresh) {
    Step s(m, 0x1100, 2);
    const Word old = s.prior_flag(zero_flag);
    s.set_flag(zero_flag, count ? fresh : old);
    s.keep_unknown(zero_flag, count);
    s.retire();
}

bool unknown(Machine& m) {
    try {
        Step(m, 0x1100, 2).flag(zero_flag);
    } catch (const Fault& f) {
        return f.reason == Stop::undefined_flag;
    }
    return false;
}
}

int main() {
    Machine m({}, 0x1000, 0x2000, 0x3000, 0x5000, 20);
    CHECK(unknown(m));
    shift(m, 0, 1);
    CHECK(unknown(m));
    shift(m, 3, 1);
    CHECK(!unknown(m) && Step(m, 0x1100, 2).flag(zero_flag) == 1);
    shift(m, 0, 0);
    CHECK(!unknown(m) && Step(m, 0x1100, 2).flag(zero_flag) == 1);
    shift(m, 1, 0);
    CHECK(!unknown(m) && Step(m, 0x1100, 2).flag(zero_flag) == 0);
    Step s(m, 0x1100, 2);
    s.invalidate(zero_flag);
    s.retire();
    shift(m, 0, 1);
    CHECK(unknown(m));
    return 0;
}
