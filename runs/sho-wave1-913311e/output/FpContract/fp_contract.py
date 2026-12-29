"""Static x87 requirements and exact-rational SPEC_VECTOR data. No x86 execution."""
import argparse
from collections import Counter
from fractions import Fraction as Q
from hashlib import sha256
from itertools import combinations
import json
from pathlib import Path

REV = '913311e027f30ba27b887cb5a66569b8ffe7329d'
IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
W0 = 'runs/sho-wave0-913311e/output/'
PILOT = W0 + 'x87-static-pilot.json'
REGS = W0 + 'x87-registers.json'
HASH = {
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    PILOT: '5d6165061336a39a21f9cdc94fd652b8a06ac41dc5d9055811c4ae472a8b6f8c',
    REGS: 'dedcd8a3d57c1ebf113ab720e9732c030702b08ac12332d7f1d2e2e71375261c',
}
PC = {24: 0, 53: 2, 64: 3}
RC = ('nearest_even', 'down', 'up', 'toward_zero')
# Addresses in this table are independently decoded, not obtained from the FP expressions.
# operation, operand base, byte offset, depth before, depth after
SITES = {
    0x6027a4: ('FLD', 'EAX', 12, 0, 1), 0x6027a7: ('FMUL', 'ECX', 12, 1, 1),
    0x6027aa: ('FLD', 'EAX', 8, 1, 2),  0x6027ad: ('FMUL', 'ECX', 8, 2, 2),
    0x6027b0: ('FADDP', None, None, 2, 1),
    0x6027b2: ('FLD', 'EAX', 4, 1, 2),  0x6027b5: ('FMUL', 'ECX', 4, 2, 2),
    0x6027b8: ('FADDP', None, None, 2, 1),
    0x6027ba: ('FLD', 'EAX', 0, 1, 2),  0x6027bc: ('FMUL', 'ECX', 0, 2, 2),
    0x6027be: ('FADDP', None, None, 2, 1),
    0x6634de: ('FST', 'ESI', 0, 1, 1),   0x6634e0: ('FST', 'ESI', 4, 1, 1),
    0x6634e3: ('FST', 'ESI', 8, 1, 1),   0x6634e6: ('FSTP', 'ESI', 12, 1, 0),
}


def evidence(repo):
    def pinned(path):
        b = (repo / path).read_bytes()
        if sha256(b).hexdigest() != HASH[path]:
            raise ValueError('input identity changed: ' + path)
        return b

    image = pinned(IMAGE)
    units = json.loads(pinned(PILOT))['units']
    names = {(int(addr.split(':')[1], 16), width): name
             for name, addr, width in json.loads(pinned(REGS))}
    table, regions = [], []
    for unit in units:
        start, end = (int(unit[k], 16) for k in ('start', 'end_exclusive'))
        # Pinned .text only: RVA == file offset (W0 RuntimeG).
        offset = start - 0x400000
        digest = sha256(image[offset:end - 0x400000]).hexdigest()
        if digest != unit['sha256']:
            raise ValueError(unit['start'])
        regions.append(dict(start=hex(start), end_exclusive=hex(end), file_offset=hex(offset),
                            sha256=digest, instruction_count=len(unit['instructions'])))
        cursor = start
        for ins in unit['instructions']:
            va = int(ins['va'], 16)
            pos = va - 0x400000
            cursor += ins['bytes']
            if va + ins['bytes'] != cursor or sha256(image[pos:pos + ins['bytes']]).hexdigest() != ins['sha256']:
                raise ValueError(ins['va'])
            if not ins['mnemonic'].startswith('F'):
                continue
            op, base, disp, pre, post = SITES[va]
            if op != ins['mnemonic']:
                raise ValueError(ins['va'])
            reads, writes = set(), set()
            counts = Counter()
            for ir in ins['ops']:
                counts[ir['op']] += 1
                for arg in ir['inputs']:
                    if arg[0] == 'register':
                        reads.add(names[int(arg[1], 16), arg[2]])
                dst = ir.get('out')
                if dst and dst[0] == 'register':
                    writes.add(names[int(dst[1], 16), dst[2]])
            mem = None if base is None else dict(base=base, displacement=disp, bytes=4,
                                                    access='write' if op.startswith('FST') else 'read')
            table.append(dict(va=hex(va), file_offset=hex(pos), rule=op, operand=mem,
                              relative_depth_before=pre, relative_depth_after=post,
                              pcode=dict(ops=dict(counts), reads=sorted(reads), writes=sorted(writes))))
        if cursor != end:
            raise ValueError(unit['end_exclusive'])
    if [int(row['va'], 16) for row in table] != list(SITES):
        raise ValueError('incomplete site coverage')
    return regions, table


def contract(repo):
    regions, sites = evidence(repo)
    return dict(
        revision=REV, sha256=HASH, authority='STATIC_INPUT + STATIC_INFERENCE',
        equivalence='BLOCKED', regions=regions, sites_in_chain_order=sites,
        entry=dict(leaf='EAX gets B from [ESP+4]; A=ECX. Valid RET 4 frame.',
                   chain='S=ESP at suffix, B=S+8, A=ESI. PUSH [S-4]=B, CALL [S-8]=0x6634de. '
                         'A writable and disjoint from [S-8,S+32); S,S+4 saved ESI/EDI, S+24 return, S+28 argument.',
                   domain='Mapped little-endian 4 x binary32 finite A,B. Normal completion. No pending exception. '
                          'FCW per vector (all exceptions masked), FSW initially TOP only. TOP=T in 0..7. '
                          'Physical slots (T-1)%8 and (T-2)%8 empty; other live values valid and preserved.'),
        indexing='depths relative to entry. Physical ST(i)=(T-relative_depth+i)%8; ST operands use pre-state. '
                 'Two-bit physical tags: 0 valid, 1 zero, 2 special, 3 empty. Compare all tags and full live 80-bit slots.',
        modes=dict(pc_bits_9_8=PC, reserved_pc=1, rc_bits_11_10_in_order=RC,
                   rounding='Round each arithmetic result once to PC significand in extended exponent range. '
                            'Memory stores round ST0 directly to binary32 under RC, independent of PC.'),
        rules={
            'FLD': dict(require_empty=[-1], read_st=[], write_st_before=-1, free_st=[],
                        value='exact widen m32 including zero sign; classify tag', possible_flags=['DE']),
            'FMUL': dict(read_st=[0], write_st_before=0, free_st=[],
                         value='PC_RC(ST0 * exact_widen(m32)); reclassify tag', possible_flags=['DE', 'PE']),
            'FADDP': dict(read_st=[1, 0], write_st_before=1, free_st=[0],
                          value='PC_RC(ST1 + ST0); reclassify result tag then pop', possible_flags=['PE']),
            'FST': dict(read_st=[0], write_st_before=None, free_st=[],
                        value='write RC_m32(ST0); keep ST0 unmodified', possible_flags=['OE', 'UE', 'PE']),
            'FSTP': dict(read_st=[0], write_st_before=None, free_st=[0],
                         value='write RC_m32(ST0) then pop', possible_flags=['OE', 'UE', 'PE']),
        },
        required_beyond_pcode={
            'control': 'Preserve FCW; consult PC and RC; no reassociation, fusion, implicit spills, FTZ or DAZ.',
            'stack': 'Negative ST index means new slot below current TOP. Check tags, update TOP and tags on each site. '
                     'Ignore contents of empty registers, not their tags. Leaf net +1, chain net 0.',
            'status': 'Accumulate masked sticky exception flags; DE on binary32 subnormal operand, PE on inexact result, '
                      'OE on store overflow, UE on tiny inexact store. Compare FSW flags/SF/ES/TOP and defined C1. '
                      'C1 cleared for successful FLD; qualify arithmetic/store rounding indicator independently. '
                      'C0/C2/C3 undefined for these operations, not equality evidence.',
            'environment': 'Qualify CPU-dependent FIP/FCS, FDP/FDS and FOP updates; not implied by P-Code FIP COPY. '
                           'Record instruction VA, memory effective address and operation separately.',
            'outside_fp': 'Compare ordered writes including same-value stores; ESP leaf +8 or suffix +32; next EIP, '
                          'live GPRs, defined EFLAGS including AF=0 at 0x6634eb, and unchanged XMM/MXCSR.',
        },
        not_covered=['runtime FCW or caller reachability', 'aliasing or mapping faults', 'unmasked or pending exceptions',
                     'invalid or full stack', 'nonfinite inputs, unsupported encodings or NaN payload propagation',
                     'CPU-specific environment and status reference', 'native or generated execution'])


# Mathematical witnesses only. Fractions carry magnitude; a separate bit preserves -0.
def binary32(bits):
    exponent = (bits >> 23) & 255
    if exponent == 255:
        raise ValueError('nonfinite operand')
    mantissa = (bits & 0x7fffff) + (0x800000 if exponent else 0)
    return bits >> 31, mantissa * Q(2) ** (max(1, exponent) - 150)


def binade(m):
    e = m.numerator.bit_length() - m.denominator.bit_length()
    return e - (m < Q(2) ** e)


def rounded(pair, precision, rc, min_exponent=None):
    sign, m = pair
    if not m:
        return pair
    e = binade(m)
    if min_exponent is not None:
        e = max(e, min_exponent)
    unit = Q(2) ** (e + 1 - precision)
    q, rem = divmod(m, unit)
    if rc == 'nearest_even':
        inc = 2 * rem > unit or (2 * rem == unit and q % 2 == 1)
    else:
        inc = bool(rem) and rc == ('down' if sign else 'up')
    return sign, (q + inc) * unit


def encode80(pair):
    sign, m = pair
    e = binade(m) if m else -16383
    frac = m * Q(2) ** (63 - e) if m else Q(0)
    if frac.denominator != 1 or not -16383 <= e <= 16383:
        raise ValueError('not an exact normal extended value or zero')
    return f'{(sign << 15) + e + 16383:04x}{int(frac):016x}'


def store32(pair, rc):
    sign, m = rounded(pair, 24, rc, -126)
    if m >= 2**128:
        infinity = rc in ('nearest_even', 'down' if sign else 'up')
        bits = 0x7f800000 if infinity else 0x7f7fffff
    elif m < Q(2) ** -126:
        bits = int(m * 2**149)
    else:
        e = binade(m)
        bits = ((e + 126) << 23) + int(m * Q(2) ** (23 - e))
    return f'{bits | (sign << 31):08x}'


def witnesses():
    one, neg, zero = 0x3f800000, 0xbf800000, 0
    ones = (one,) * 4
    def power(k):
        return (127 + k) << 23
    for k in (24, 53, 64):
        yield f'cancel_{k}', (one, power(k) | 0x80000000, one, power(k)), ones
    # 2051 is above half a PC53 ulp and an odd midpoint at PC64 near 2**64.
    # 1.5 * 2**40 exceeds half a PC24 ulp there. Keep both residuals exact in m32.
    yield 'coarse_residue', (zero, power(64) | 0x80000000, power(40) | 0x400000, power(64)), ones
    yield 'fine_residue', (zero, power(64) | 0x80000000, power(11) | (3 << 12), power(64)), ones
    yield 'product_residue', (zero, zero, 0x3f800001, neg), (one, one, 0x3f7ffffe, one)
    for sign in (0, 0x80000000):
        direction = 'negative' if sign else 'positive'
        yield direction + '_odd_midpoint', (zero, zero, sign | 0x34400000, sign | one), ones
        yield direction + '_even_midpoint', (zero, zero, sign | power(-24), sign | one), ones
        yield direction + '_half_min_sub', (zero, zero, zero, sign | power(-75)), (one, one, one, power(-75))
        yield direction + '_overflow', (zero, zero, zero, sign | power(127)), (one, one, one, power(127))
    for k in (54, 65):
        yield f'midpoint_plus_2m{k}', (zero, power(-k), power(-24), one), ones
    yield 'wide_cancel', (zero, one, power(127) | 0x80000000, power(127)), (one, one, power(127), power(127))
    yield 'negative_zero', (0x80000000,) * 4, ones
    yield 'opposite_cancel', (zero, zero, neg, one), ones
    yield 'exact_min_sub', (zero, zero, zero, power(-74)), (one, one, one, power(-75))
    yield 'subnormal_load', ones, (zero, zero, zero, 1)
    yield 'subnormal_factor', (zero, zero, zero, 1), ones


def reduction(a, b, pc, rc):
    # Four independently rounded products followed by three rounded binary sums.
    exact = [(sa ^ sb, ma * mb) for (sa, ma), (sb, mb) in zip(a, b, strict=True)]
    p = [rounded(x, pc, rc) for x in exact]
    def add(x, y):
        sx, mx = x
        sy, my = y
        v = (-mx if sx else mx) + (-my if sy else my)
        zero_sign = sx if sx == sy else int(rc == 'down')
        return (int(v < 0) if v else zero_sign, abs(v))
    sums, exact_sums = [], []
    r = p[3]
    for i in (2, 1, 0):
        raw = add(r, p[i])
        r = rounded(raw, pc, rc)
        exact_sums.append(raw)
        sums.append(r)
    labels = ('p0', 'p1', 'p2', 'p3', 's32', 's321', 'total')
    inexact = [key for key, raw, result in zip(labels, exact + exact_sums, p + sums, strict=True) if raw != result]
    return dict(leaf_st0=encode80(r), store_each=store32(r, rc), inexact_arithmetic=inexact,
                partial_sums=[encode80(x) for x in sums[:2]])


def discriminators():
    modes = {f'{0x007f | (code << 8) | (j << 10):04x}': (pc, rc)
             for pc, code in PC.items() for j, rc in enumerate(RC)}
    cases = {}
    for name, a, b in witnesses():
        A, B = [binary32(x) for x in a], [binary32(x) for x in b]
        cases[name] = dict(A=[f'{x:08x}' for x in a], B=[f'{x:08x}' for x in b],
                           by_fcw={cw: reduction(A, B, *mode) for cw, mode in modes.items()})
    coverage = {}
    for field in ('leaf_st0', 'store_each'):
        def signature(cw, keys):
            return tuple(cases[key]['by_fcw'][cw][field] for key in keys)
        if len({signature(cw, cases) for cw in modes}) != len(modes):
            raise ValueError('indistinguishable modes: ' + field)
        for n in range(1, len(cases) + 1):
            basis = next((keys for keys in combinations(cases, n)
                          if len({signature(cw, keys) for cw in modes}) == len(modes)), None)
            if basis:
                coverage[field] = basis
                break
    return dict(authority='SPEC_VECTOR', modes_by_fcw=modes,
                encoding='Hex words MSB first, lanes in increasing address order. leaf_st0/partial_sums: 16-bit sign/exponent '
                         'then explicit 64-bit significand. store_each: binary32 at all four offsets. Reverse bytes per word for memory.',
                scope='Numeric only. p_i = R_PC_RC(A_i * B_i); s32 = R(p3 + p2); s321 = R(s32 + p1); total = R(s321 + p0). '
                      'Round total independently to m32 under RC for each store. No exception/status, ABI or execution oracle.',
                minimal_separating_subsets=coverage, cases=cases)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('repo', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    model, data = contract(args.repo), discriminators()
    args.output.mkdir(parents=True, exist_ok=True)
    for name, obj in (('requirements.json', model), ('vectors.json', data)):
        (args.output / name).write_text(json.dumps(obj, indent=2) + '\n', encoding='utf-8', newline='\n')
    print(len(model['sites_in_chain_order']), 'sites;', len(data['cases']), 'cases x',
          len(data['modes_by_fcw']), 'modes;', data['minimal_separating_subsets'])


if __name__ == '__main__':
    main()
