"""Generate standalone C++ tests of scalar binary32 nearest-even arithmetic.

All finite binary32 inputs are integer multiples of 2**-149. All their sums,
differences and products are integer multiples of 2**-298. Locate an exact
result between adjacent positive binary32 encodings by binary search in this
common lattice; no host floating point, C++ headers, or guest inputs are used.
The C++ harness embeds scalar_shape's actual call expressions for independent
synthetic byte/IR pairs. Only the static selector is called, never its output.
"""
import argparse
from collections import Counter
from pathlib import Path
import sys

SIGN = 1 << 31
INF = 0x7f800000
MIN_NORMAL = 1 << 23
UNIT = 1 << 149
ONE = 0x3f800000
OPS = ('add', 'sub', 'mul')
PE = 0x20


def units(mag):
    """Value divided by 2**-149, with 2**128 as a virtual overflow endpoint."""
    if mag == INF:
        return 1 << 277
    exp, frac = divmod(mag, MIN_NORMAL)
    return ((MIN_NORMAL + frac) << (exp - 1)) if exp else frac


def nearest(exact, sign_at_zero):
    """Return (bits, newly raised flags) in the supported domain, otherwise None."""
    if exact == 0:
        return sign_at_zero, 0
    n = abs(exact)
    # Domain is normal after rounding to 24 significand bits with *unbounded*
    # exponent. The nearest such value below 2**-126 is (1-2**-24)*2**-126.
    # At its exact midpoint with min-normal the even endpoint is min-normal.
    # A test using binary32's coarser subnormal spacing alone is insufficient.
    if (n << 25) < ((1 << 25)-1)*units(MIN_NORMAL)*UNIT:
        return None
    low, high = 0, INF
    while low < high:
        mid = (low + high) // 2
        if units(mid) * UNIT < n:
            low = mid + 1
        else:
            high = mid
    upper = low
    lower = upper - 1
    # The upper endpoint is the least representable magnitude >= n, or the
    # overflow sentinel. Above the sentinel its signed distance is negative
    # and it still wins. Equidistance picks the even (retained LSB=0) endpoint.
    upper_gap = units(upper) * UNIT - n
    lower_gap = n - units(lower) * UNIT
    mag = upper if (upper_gap, upper & 1) < (lower_gap, lower & 1) else lower
    if mag == INF:
        return None
    return mag | (SIGN if exact < 0 else 0), PE if units(mag)*UNIT != n else 0


def calculate(op, lhs, rhs):
    a, b = lhs & ~SIGN, rhs & ~SIGN
    if op not in OPS or a >= INF or b >= INF or 0 < a < MIN_NORMAL or 0 < b < MIN_NORMAL:
        return None
    x = -units(a) if lhs & SIGN else units(a)
    y = -units(b) if rhs & SIGN else units(b)
    if op == 'mul':
        z, zero = x*y, (lhs ^ rhs) & SIGN
    else:
        z = (x-y if op == 'sub' else x+y)*UNIT
        # Exact cancellation gives +0; two negative effective zero addends give -0.
        zero = (lhs & (rhs ^ (SIGN if op == 'sub' else 0)) & SIGN) if not (a or b) else 0
    return nearest(z, zero)


def stimuli():
    """Named edge families first, followed by a small fixed-seed integer sample."""
    zero, tiny, large = 0, MIN_NORMAL, INF-1
    for op in OPS:
        for a,b in ((zero,zero),(ONE,zero),(zero,ONE),(ONE,ONE),(large,large),
                    (tiny,tiny),(tiny+1,tiny),(tiny,tiny+1),(large,zero),(tiny,large),
                    (1,tiny),(tiny,1),(tiny-1,ONE),(ONE,tiny-1),(1,zero)):
            for s in (0,SIGN):
                for t in (0,SIGN):
                    yield 'sign, cancellation, limit or subnormal', op, a|s, b|t
        for bad in (INF, INF|SIGN, 0x7f800001,0xffbfffff,0x7fc00001,0xffffffff):
            for a,b in ((bad,ONE),(ONE,bad),(bad,0),(0,bad)):
                yield 'special operand, including zero interaction', op, a, b

    # Adjacent lower/upper rounding candidates; select parity, sign and side
    # of the midpoint independently. The gap below a power of two is smaller.
    for op in ('add','sub'):
        for a in (ONE,ONE+1,ONE+2,ONE+MIN_NORMAL-1,large):
            shift = 103 if a == large else -24
            for a_sign in (0,SIGN):
                for b_sign in (0,SIGN):
                    for offset in (-1,0,1):
                        for power in (shift-1,shift):
                            yield 'below, at, above half-ulp', op, a|a_sign, (pow2(power)+offset)|b_sign
        for d in (1,2,3,7,22,23,24,25,26,31,32,33,63,64,65,126,127,128,149,253):
            a = (254 << 23) | 0x123455
            b = ((254-d) << 23) | 0x5a571d
            for x,y in ((a,b),(b,a),(a,b|SIGN),(b|SIGN,a)):
                yield 'alignment and operand order', op, x, y
        for e in (-124,-62,0,61,127):
            center = pow2(e)
            for step in (-2,-1,1,2):
                yield 'deep cancellation across a binade', op, center, (center+step)^(SIGN if op=='add' else 0)

    for a,b in ((tiny, pow2(-24)), (tiny+1,pow2(-24)),(tiny,pow2(-23)),
                (tiny,ONE-1), (tiny+1,ONE-3), (tiny,ONE-2), (large,ONE),
                (large,ONE+1), (large,ONE-1), (large,pow2(1)),(ONE+MIN_NORMAL-1,ONE+1)):
        for x,y in ((a,b),(a|SIGN,b),(b,a)):
            yield 'product boundary', 'mul', x, y
    # (31*2**19) * (1082401*2**3) == 2**47 - 2**22: the exact
    # unbounded-exponent min-normal midpoint. Compare with the narrower
    # subnormal-lattice midpoint and with products infinitesimally below 1.
    for step in (-1,0,1):
        for x in (0x3f780000,0xbf780000):
            yield 'min-normal tie after unbounded rounding', 'mul', x, 0x00842108+step
    for i in (1,1448,1449,2048,2049):
        yield 'min-normal neighborhood', 'mul', pow2(-1)+i, 2*MIN_NORMAL-2*i
    for a in (ONE+1, ONE+3, ONE+5):
        for b in range(0x3fbffffe,0x3fc00003):
            for x,y in ((a,b),(a|SIGN,b)):
                yield 'product tie parity and residual', 'mul', x, y

    state = 0x7a2150d
    def step():
        nonlocal state
        state = (1664525*state + 1013904223) & 0xffffffff
        return state
    for op in OPS:
        for _ in range(96):
            a, b = step(), step()
            # Force finite exponents; mix same-binade, close and distant pairs.
            ex, ey = (1 + step()%254), (1 + step()%254)
            ey = (ey,ex,min(254,ex+1),max(1,ex-24))[step() >> 30]
            yield 'mixed exact integer sample', op, (a&0x807fffff)|(ex<<23), (b&0x807fffff)|(ey<<23)


def pow2(e):
    assert -126 <= e <= 127
    return (e+127) << 23


def shape_calls(lower):
    """Construct eight synthetic byte+IR specimens per opcode, not W6 PCs."""
    def gr(reg): return ('register',4*reg,4)
    def xmm(reg): return ('register',0x1200+64*reg,4)
    def imm(n): return ('const',n&0xffffffff,4)
    def add(a,b): return ('INT_ADD',a,b)
    def mul(a,b): return ('INT_MULT',a,b)
    specimens = (
        ('registers','f3',xmm(3)),
        ('same_register','f6',xmm(6)),
        ('absolute','35 fe 2f 03 00',('ram',0x32ffe,4)),
        ('base','30',('load',gr(0))),
        ('base_disp','71 fc',('load',add(gr(1),imm(-4)))),
        ('base_index','34 da',('load',add(gr(2),mul(gr(3),imm(8))))),
        ('base_index_disp','74 b2 10',('load',add(add(imm(16),gr(2)),mul(gr(6),imm(4))))),
        ('index_disp','34 7d fe 2f 00 00',('load',add(imm(0x2ffe),mul(gr(7),imm(2))))),
    )
    calls = ['        switch (v.op) {']
    sizes = []
    for form,opcode,ircode,op in (('ADDSS',0x58,'FLOAT_ADD','add'),
                                  ('SUBSS',0x5c,'FLOAT_SUB','sub'),
                                  ('MULSS',0x59,'FLOAT_MULT','mul')):
        calls += [f'        case Op::{op}:', '            switch (f) {']
        for mode,tail,expr in specimens:
            code = bytes((0xf3,0x0f,opcode))+bytes.fromhex(tail)
            ops, widths = [], b''
            def temp(kind, args):
                out = ('unique',0x800+16*len(ops),4)
                ops.append((kind,out,args))
                return out
            def to_ir(expr):
                if expr[0] not in ('INT_ADD','INT_MULT'): return expr
                return temp(expr[0],(to_ir(expr[1]),to_ir(expr[2])))
            if expr[0]=='load':
                rhs = temp('LOAD',(('space','ram',0),to_ir(expr[1])))
                widths = b'\x04'
            else:
                rhs = expr
            ops.append((ircode,xmm(6),(xmm(6),rhs)))
            statements = lower((0x401000,len(code),form,ops),bytes(0x1000)+code,widths)
            calls.append(f'            case Form::{mode}:')
            calls += ['                '+s for s in statements]
            calls.append('                break;')
            if op=='add': sizes.append(len(code))
        calls += ['            }','            break;']
    calls.append('        }')
    return '\n'.join(calls), ','.join(map(str,sizes))


CPP_BEGIN = '''// Generated by scalar_cases.py; expected encodings use an exact integer lattice.
// Standalone synthetic regression: no recovered program, external data, or host FP.
#include "scalar32.hpp"
#include "scalar_service.hpp"
#include <array>
#include <cstdio>
#include <optional>

namespace {
using namespace pcode;
using namespace pcode::integer;
using whole::sse32::Op;
using whole::sse32::Result;
namespace sse32 = whole::sse32;
constexpr u32 refused = ~u32{0};
struct Vector { Op op; u32 lhs, rhs, bits, flags; };
constexpr Vector vectors[] = {
'''

CPP_END = r'''};
constexpr u32 pc = 0x401000, page = 0x32000, standard = 0x1f80;
constexpr u32 first_operand = page + GuestMemory::page_size - 2, stride = 3 * GuestMemory::page_size;
constexpr u32 poison_ram = 0x7fc12345;  // a misselected readable location must not be a plausible number
constexpr Site setup{0x1000, 1, Site::whole_instruction};
constexpr unsigned dst = 6, src = 3;

enum class Form { registers, same_register, absolute, base, base_disp, base_index, base_index_disp, index_disp };
constexpr u8 lengths[]{@SIZES@};
constexpr u32 location(Form f) {
    return first_operand + stride * (static_cast<unsigned>(f) - static_cast<unsigned>(Form::absolute));
}

void seed(Machine& m, const Vector& v, Form f) {
    for (unsigned i = 0; i < m.xmm.size(); ++i) {
        auto& r = m.xmm[i];
        r.known = static_cast<u8>((2u*i + 1u) & xmm_all_lanes);
        for (unsigned j = 0; j < r.lanes.size(); ++j)
            r.lanes[j] = 0x55550700u ^ (i << 12) ^ (0x10001u * j);
    }
    m.xmm[dst].lanes[0] = v.lhs;
    // For memory forms, poison the register otherwise used as a source. The
    // low lane's unknown mask must not leak into a legitimate RAM operation.
    if (f == Form::registers) m.xmm[src].lanes[0] = v.rhs;
    if (f != Form::registers && f != Form::same_register) m.xmm[src].known &= ~xmm_low_lane;
}

bool same_regs(const Registers& a, const Registers& b) {
    if (a.gpr != b.gpr || a.flags != b.flags) return false;
    for (unsigned i = flags_base; i < flags_end; ++i)
        if (a.known.defined(i) != b.known.defined(i)) return false;
    return true;
}

bool perform(Machine& m, const Vector& v, Form f, bool rejected) {
    auto want_xmm = m.xmm;
    auto want_csr = m.mxcsr;
    const auto want_budget = m.remaining - (rejected ? 0 : 1);
    const auto regs = m.regs;
    if (!rejected) {
        if (!want_csr || v.flags == refused) return false;
        *want_csr |= v.flags;
        want_xmm[dst].lanes[0] = v.bits;
        want_xmm[dst].known |= xmm_low_lane;
    }
    std::optional<Fault> fault;
    try {
        Step s(m,pc,lengths[static_cast<unsigned>(f)]);
@SHAPE_CALLS@
    } catch (const Fault& caught) { fault = caught; }
    if (fault.has_value() != rejected || (fault && (fault->reason != Stop::unsupported || fault->pc != pc))) return false;
    if (m.remaining != want_budget || m.mxcsr != want_csr || !same_regs(regs,m.regs)) return false;
    for (unsigned i = 0; i < m.xmm.size(); ++i)
        if (m.xmm[i].lanes != want_xmm[i].lanes || m.xmm[i].known != want_xmm[i].known) return false;
    return true;
}

bool vector_case(Machine& m, const Vector& v, unsigned n) {
    constexpr u32 poison_bits = 0xdeadc0de, poison_flags = 0xa5a5a5a5;
    Result r{poison_bits,poison_flags};
    const bool ok = sse32::compute(v.op,v.lhs,v.rhs,r) == Status::ok;
    if (ok != (v.flags != refused) || r.bits != (ok ? v.bits : poison_bits) ||
        r.exceptions != (ok ? v.flags : poison_flags)) return false;
    if (v.op != Op::add && v.op != Op::sub && v.op != Op::mul) return true; // no such encoded form
    for (const auto f : {Form::registers,Form::same_register,Form::absolute,Form::base,
                         Form::base_disp,Form::base_index,Form::base_index_disp,Form::index_disp}) {
        if (f == Form::same_register && v.lhs != v.rhs) continue;
        const bool memory = f != Form::registers && f != Form::same_register;
        if (memory && m.ram.store(setup,location(f),v.rhs) != Status::ok) return false;
        for (const bool masked : {false,true}) {
            seed(m,v,f);
            // The prior stickies are independent of this operation; an old PE
            // neither suppresses a new unmasked PE nor traps an exact result.
            m.mxcsr = (masked ? standard : (standard & ~0x1000u)) | (n % 64u);
            const bool rejected = !ok || (!masked && v.flags == 0x20);
            if (!perform(m,v,f,rejected)) {
                std::fprintf(stderr,"form=%u PE_mask=%d prior_stickies=%02x\n",static_cast<unsigned>(f),masked,n%64u);
                return false;
            }
        }
        if (memory) {
            u32 preserved{};
            if (m.ram.load(setup,location(f),preserved) != Status::ok || preserved != v.rhs ||
                m.ram.store(setup,location(f),poison_ram) != Status::ok) return false;
        }
    }
    return true;
}

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr,"SseCases line %d: %s\n",__LINE__,#x); return false; } } while(false)

bool suite() {
    Machine m({},pc,pc+0x1000,0x20000,0x22000,100000);
    for (unsigned i = flags_base; i < flags_end; ++i) {
        m.regs.flags[i-flags_base] = static_cast<u8>((i >> 1) & 1u);
        if (i % 3 != 0) m.regs.known.define(i);
    }
    // Independent address fixture: six distinct unaligned dwords. Only the one
    // for the requested form contains the operand; all others are poison NaN.
    // High index bits, modular arithmetic and negative disp8 affect addressing.
    constexpr std::array<u32,8> inputs{location(Form::base),location(Form::base_disp)+4,
        location(Form::base_index)-16,0x60000002u,0x25678u,0x87654321u,0x40000c00u,0x8001f800u};
    for (unsigned i = 0; i < inputs.size(); ++i)
        for (unsigned j = 0; j < 4; ++j) m.regs.gpr[4*i+j] = static_cast<u8>(inputs[i] >> (8*j));
    constexpr auto rights = GuestMemory::Rights::read_write;
    for (u32 k = 0; k < 6; ++k) {
        const u32 base = page + k*stride;
        CHECK(m.ram.map_page(setup,base,rights,{},GuestMemory::page_size-2,GuestMemory::page_size) == Status::ok);
        CHECK(m.ram.map_page(setup,base+GuestMemory::page_size,rights,{},0,2) == Status::ok);
        CHECK(m.ram.store(setup,first_operand+k*stride,poison_ram) == Status::ok);
    }
    unsigned i = 0;
    for (const auto& v : vectors) {
        if (!vector_case(m,v,i)) {
            std::fprintf(stderr,"SseCases vector %u op=%d lhs=%08x rhs=%08x expected=%08x flags=%08x\n",
                         i,static_cast<int>(v.op),v.lhs,v.rhs,v.bits,v.flags);
            return false;
        }
        ++i;
    }
    return true;
}
} // namespace

int main() { return suite() ? 0 : 1; }
'''


def generate(lower):
    seen, counts = set(), Counter()
    rows = [CPP_BEGIN]
    group = None
    for name, op, a, b in stimuli():
        key = op,a,b
        if key in seen:
            continue
        seen.add(key)
        if name != group:
            rows.append(f'    // {name}\n')
            group = name
        value = calculate(op,a,b)
        bits, flags = value or (0,0)
        counts[(op, 'refusal' if value is None else 'PE' if flags else 'exact')] += 1
        expected = 'refused' if value is None else hex(flags)+'u'
        rows.append(f'    {{Op::{op},0x{a:08x}u,0x{b:08x}u,0x{bits:08x}u,{expected}}},\n')
    rows.append('    {static_cast<Op>(3),0x3f800000u,0x3f800000u,0,refused},\n')
    calls, sizes = shape_calls(lower)
    rows.append(CPP_END.replace('@SHAPE_CALLS@',calls).replace('@SIZES@',sizes))
    return ''.join(rows), counts


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--submitted-selector', action='store_true',
                        help='use the sibling SseShapes submission instead of tools/lift/whole/scalar_shape.py')
    args = parser.parse_args()
    lift = Path('tools/lift').resolve()
    selector = Path(__file__).resolve().parents[1]/'SseShapes' if args.submitted_selector else lift/'whole'
    sys.path[:0] = [str(selector),str(lift/'whole'),str(lift/'integer')]
    from scalar_shape import lower
    text, counts = generate(lower)
    destination = Path(__file__).with_name('test_SseCases.cpp')
    destination.write_bytes(text.encode('ascii'))
    for key, n in sorted(counts.items()):
        print(*key, n)
    print('invalid op 1; total', 1 + sum(counts.values()))
