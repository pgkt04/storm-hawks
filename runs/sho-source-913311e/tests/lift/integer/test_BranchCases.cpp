#include "flag_state.hpp"
#include "predicates.hpp"
#include "shifts.hpp"
#include "word_ops.hpp"

#include <cstdlib>
#include <iostream>

namespace {
namespace ir = pcode::integer;
using ir::Word;

enum class Edge { fallthrough, target, undefined };
constexpr Edge edge(bool taken) { return taken ? Edge::target : Edge::fallthrough; }

// Synthetic successor labels, not guest addresses. Do not read a predicate's
// value when its inputs lack definitions; that is neither of the two edges.
constexpr unsigned cf = 0x200, zf = 0x206, sf = 0x207, of = 0x20b;
struct Flags {
    ir::FlagState known{};
    bool c{}, z{}, s{}, o{};

    void result(Word v, unsigned bits) {
        z = ir::equal(v, 0, bits);
        s = ir::shr(v, bits - 1, bits) != 0;
        known.define(zf);
        known.define(sf);
    }
    void compare(Word a, Word b, unsigned bits) {
        result(ir::sub(a, b, bits), bits);
        c = ir::less(a, b, bits);
        o = ir::sborrow(a, b, bits);
        known.define(cf);
        known.define(of);
    }
    void sum(Word a, Word b, unsigned bits) {
        result(ir::add(a, b, bits), bits);
        c = ir::carry(a, b, bits);
        o = ir::scarry(a, b, bits);
        known.define(cf);
        known.define(of);
    }
    template<class F, class... R>
    Edge select(F predicate, R... inputs) const {
        if (!(known.defined(inputs) && ...)) return Edge::undefined;
        return edge(predicate());
    }
    Edge below() const { return select([this] { return c; }, cf); }
    Edge zero() const { return select([this] { return z; }, zf); }
    Edge sign() const { return select([this] { return s; }, sf); }
    Edge overflow() const { return select([this] { return o; }, of); }
    Edge below_equal() const {
        return select([this] { return ir::bool_or(c, z); }, cf, zf);
    }
    Edge signed_less() const {
        return select([this] { return ir::bool_xor(s, o); }, sf, of);
    }
    Edge signed_less_equal() const {
        return select([this] { return ir::bool_or(z, ir::bool_xor(s, o)); }, zf, sf, of);
    }
};

constexpr const char* name(Edge e) {
    return e == Edge::target ? "target" : e == Edge::fallthrough ? "fallthrough" : "undefined";
}
struct Witness {
    unsigned bits;
    Word a, b;
    void expect(const char* test, Edge got, Edge wanted) const {
        if (got == wanted) return;
        std::cerr << test << " (" << bits << " bits; 0x" << std::hex << a << ", 0x" << b
                  << "): got " << name(got) << ", expected " << name(wanted) << '\n';
        std::exit(EXIT_FAILURE);
    }
};

void compare_cases(unsigned bits, Word top, Word all) {
    struct Row { Word a, b; bool below, signed_less, zero, overflow; };
    // all+1 deliberately contributes only bits outside the tested width
    // (wraps to zero in Word at 64 bits). Neither host signed overflow nor a
    // shift by the host width is needed for these mathematical expectations.
    const Row rows[] = {
        {top-1, all,   true,  false, false, true},  // positive max vs -1
        {top,   1,     false, true,  false, true},  // negative min vs +1
        {0,     1,     true,  true,  false, false},
        {top,   top,   false, false, true,  false},
        {1,     0,     false, false, false, false},
        {all,   top,   false, false, false, false}, // -1 vs negative min
        {1, (all+1)|1, false, false, true,  false}, // noisy narrow input
    };
    Flags f;
    for (const Row& r : rows) {
        const Witness w{bits, r.a, r.b};
        f.compare(r.a, r.b, bits);
        w.expect("CMP below", f.below(), edge(r.below));
        w.expect("CMP less", f.signed_less(), edge(r.signed_less));
        w.expect("CMP equal", f.zero(), edge(r.zero));
        w.expect("CMP overflow", f.overflow(), edge(r.overflow));
        w.expect("CMP below or equal", f.below_equal(), edge(r.below || r.zero));
        w.expect("CMP less or equal", f.signed_less_equal(), edge(r.signed_less || r.zero));
        w.expect("direct signed LT", edge(ir::sless(r.a, r.b, bits)), edge(r.signed_less));
        w.expect("direct unsigned LE", edge(ir::less_equal(r.a, r.b, bits)), edge(r.below || r.zero));
        w.expect("direct signed LE", edge(ir::sless_equal(r.a, r.b, bits)), edge(r.signed_less || r.zero));
    }
}

void chain(unsigned bits, Word top, Word all) {
    using enum Edge;
    Flags f;
    const Witness start{bits, 0, 0};
    start.expect("fresh JE", f.zero(), undefined);
    start.expect("fresh JL", f.signed_less(), undefined);

    const Witness wrap{bits, all, 1};
    f.sum(all, 1, bits); // -1 + 1 = 0; carry but no signed overflow
    wrap.expect("wrap JC", f.below(), target);
    wrap.expect("wrap JO", f.overflow(), fallthrough);
    wrap.expect("wrap JE", f.zero(), target);
    f.known.invalidate(cf);
    wrap.expect("stale true carry", f.below(), undefined);
    wrap.expect("ZF survives CF kill", f.zero(), target);
    wrap.expect("JL independent of CF", f.signed_less(), fallthrough);

    const Witness ov{bits, top-1, 1};
    f.sum(top-1, 1, bits); // signed max + 1: negative result, OF set
    ov.expect("new JC", f.below(), fallthrough);
    ov.expect("new JE", f.zero(), fallthrough);
    ov.expect("signed max + 1: JS", f.sign(), target);
    ov.expect("signed max + 1: JO", f.overflow(), target);
    ov.expect("signed max + 1: JL", f.signed_less(), fallthrough);
    f.known.invalidate(of);
    ov.expect("stale false JL is not fallthrough", f.signed_less(), undefined);
    ov.expect("unrelated unsigned LE", f.below_equal(), fallthrough);
    f.known.invalidate(zf);
    ov.expect("missing ZF for unsigned LE", f.below_equal(), undefined);
    ov.expect("CF survives ZF kill", f.below(), fallthrough);

    const Witness neg{bits, top, 1};
    f.compare(top, 1, bits); // new definitions replace the killed ones
    neg.expect("signed min - 1: JL", f.signed_less(), target);
    neg.expect("signed min - 1: unsigned LE", f.below_equal(), fallthrough);
    f.known.invalidate(sf);
    neg.expect("missing SF for less", f.signed_less(), undefined);
    neg.expect("missing SF for less or equal", f.signed_less_equal(), undefined);
    neg.expect("OF survives SF kill", f.overflow(), target);
}

void shifts(unsigned bits, Word top) {
    using enum Edge;
    Flags f;
    f.compare(0, 1, bits); // establish old carry and overflow definitions
    // Here the synthetic producer writes ONLY SF/ZF for a raw IR shift result.
    // It deliberately kills CF/OF; no architectural shift flag rule is assumed.
    f.known.invalidate(cf);
    f.known.invalidate(of);
    const Witness w{bits, top, bits};
    f.result(ir::shr(top, bits, bits), bits);
    w.expect("logical right by width: JE", f.zero(), target);
    w.expect("logical right by width: JS", f.sign(), fallthrough);
    w.expect("shift cannot reuse carry", f.below(), undefined);
    f.result(ir::sar(top, bits, bits), bits);
    w.expect("signed right by width: JE", f.zero(), fallthrough);
    w.expect("signed right by width: JS", f.sign(), target);
    w.expect("shift cannot infer OF from SF", f.signed_less(), undefined);
    const Witness left{bits, 1, bits-1};
    f.result(ir::shl(1, bits-1, bits), bits);
    left.expect("left to sign bit: JS", f.sign(), target);
    left.expect("left to sign bit: JE", f.zero(), fallthrough);
    f.result(ir::shl(1, bits, bits), bits);
    Witness{bits, 1, bits}.expect("left by width: JE", f.zero(), target);
}
} // namespace

int main() {
    for (unsigned bits = 8; bits <= 64; bits *= 2) {
        const Word top = Word{1} << (bits-1);
        const Word all = top | (top-1);
        compare_cases(bits, top, all);
        chain(bits, top, all);
        shifts(bits, top);
    }
}
