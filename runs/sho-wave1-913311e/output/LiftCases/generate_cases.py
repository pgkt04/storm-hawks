"""Emit known-answer fixture data only. No CPU, guest calls or candidate implementation."""
import argparse
import hashlib
import json
from fractions import Fraction as Q
from pathlib import Path


REV = "913311e027f30ba27b887cb5a66569b8ffe7329d"
IMAGE = "Storm Hawks Sky Race/dev/game/sho.exe"
IMAGE_SHA = "9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd"
BASE = 0x400000
LEAF, TAIL, COPY = 0x6027a0, 0x6634d2, 0x41f660
WINDOWS = (
    (LEAF, 35, "1b8976a3094256813fb8510c91d651e4eef5ca93bc095c4e4210271b1dac3d1a"),
    (TAIL, 31, "189eda8bf02754e2f1dbadbee4bc381838db3965ec20f546f7b4456c902bb7fa"),
    (COPY, 60, "f860ae9c14a977a169a4aefb78a2b400cb2dcd0c94cd283c5e99908e7ef62bad"),
)
S0, A0, B0 = 0x11001020, 0x22002040, 0x33003070
STOP, INNER_RET = 0x1000f000, 0x6634de  # STOP is a nonexecuted harness boundary token
SAVED_ESI, SAVED_EDI = 0x01020408, 0x10204080
FLAGS, FSW_MASK = 0xad7, 0x38ff  # exception flags/SF/ES and TOP only
CANARIES = (Q(0), Q(-7, 2), Q(1, 8), Q(6), Q(-9), Q(27, 4), Q(33))
PCTOWORD = {24: 0x007f, 53: 0x027f, 64: 0x037f}
ONE = (1, 1, 1, 1)
DOT_LOADS = (
    (0x6027a4, 'B', 3), (0x6027a7, 'A', 3),
    (0x6027aa, 'B', 2), (0x6027ad, 'A', 2),
    (0x6027b2, 'B', 1), (0x6027b5, 'A', 1),
    (0x6027ba, 'B', 0), (0x6027bc, 'A', 0),
)


def require(condition, message):
    if not condition:
        raise ValueError(message)


def exact_binary(q, precision, exponent_bits, explicit=False):
    """Integer bit encoding, positive zero or normal dyadic only; never round."""
    q = Q(q)
    if q == 0:
        return 0
    a, b = abs(q.numerator), q.denominator
    require(b & (b - 1) == 0, f"not dyadic: {q}")
    e = a.bit_length() - b.bit_length()
    sig = abs(q) * Q(2) ** (precision - 1 - e)
    bias = (1 << (exponent_bits - 1)) - 1
    require(0 < e + bias < 2 * bias + 1 and sig.denominator == 1,
            f"not exact normal at precision {precision}: {q}")
    fracbits = precision if explicit else precision - 1
    fraction = int(sig) if explicit else int(sig) - (1 << fracbits)
    return (int(q < 0) << (exponent_bits + fracbits)) | ((e + bias) << fracbits) | fraction


def le(n, size=4):
    return n.to_bytes(size, 'little').hex()


def f32(q):
    return le(exact_binary(q, 24, 8))


def ext(q):
    return le(exact_binary(q, 64, 15, True), 10)


def xstate(top, values, pc, sticky=0, expected=False):
    values = tuple(values)
    require(0 <= top < 8 and len(values) <= 8 and sticky in (0, 32), 'x87 fixture')
    tags = [3] * 8
    for i, v in enumerate(values):
        tags[(top + i) % 8] = 1 if v == 0 else 0
    state = {'fcw': PCTOWORD[pc], 'ftw_physical': sum(t << (2*i) for i, t in enumerate(tags)),
             'st80le_live': [ext(v) for v in values]}
    if expected:
        state.update(fsw_mask=FSW_MASK, fsw_masked=(top << 11) | sticky)
    else:
        state.update(fsw=(top << 11) | sticky)
    return state


class Ram:
    """Build consistent input bytes across aliases. This does not interpret any instructions."""
    def __init__(self, regions):
        self.bytes = {a: 0xa5 for start, size in regions for a in range(start, start+size)}
        self.assigned = {}

    def set(self, address, hexle):
        for i, v in enumerate(bytes.fromhex(hexle), address):
            require(i in self.bytes and self.assigned.get(i, v) == v, f'contradictory seed at {i:x}')
            self.assigned[i] = self.bytes[i] = v


def spans(memory):
    result = []
    for addr in sorted(memory):
        if not result or addr != result[-1][0] + len(result[-1][1]):
            result.append((addr, bytearray()))
        result[-1][1].append(memory[addr])
    return [{'address': address, 'le_hex': data.hex()} for address, data in result]


def project_memory(memory, events):
    """Check expected read payloads against independently declared preceding writes; coalesce bytes."""
    out = memory.copy()
    for va, kind, addr, hexle in events:
        for i, v in enumerate(bytes.fromhex(hexle), addr):
            require(i in out, f'event outside fixture at {va:x}')
            if kind == 'W':
                out[i] = v
            else:
                require(kind == 'R' and out[i] == v, f'inconsistent declared read at {va:x}')
    return spans(out)


def gprs(esp, ecx, esi):
    return dict(EAX=0xbe123456, ECX=ecx, EDX=0x10213243, EBX=0x54657687,
                ESP=esp, EBP=0x01924680, ESI=esi, EDI=0x98765432)


def pack(case_id, region, diagnostic, ram, gin, gout, xin, xout, events, eflags=FLAGS):
    return {
        'id': case_id, 'region_va': region, 'diagnostic': diagnostic,
        'input': {'eip': region, 'gpr': gin, 'eflags': FLAGS, 'x87': xin, 'ram': spans(ram.bytes)},
        'expect': {'eip': STOP, 'gpr': gout, 'eflags': eflags, 'x87': xout,
                   'data_access': events, 'ram': project_memory(ram.bytes, events)},
    }


def dot(case_id, region, a, b, answer, diagnostic, *, mode='disjoint', top=0,
        old=CANARIES[:2], pc=64, sticky=0, stack=S0, tie=False):
    """Independent known dot; exact products/partial sums, with one explicitly derived narrowing tie."""
    s = stack
    require(region in (LEAF, TAIL) and len(old) <= 6, 'dot domain')
    a, b = tuple(map(Q, a)), tuple(map(Q, b))
    answer = Q(answer)
    require(len(a) == len(b) == 4, 'four lanes required')
    ap = A0
    if region == LEAF:
        bp = {'disjoint': B0, 'same': A0, 'B=A+4': A0+4, 'B=A-4': A0-4}[mode]
    else:
        require(mode in ('disjoint', 'same'), 'tail overlap must avoid frame control fields')
        bp = s+8
        if mode == 'same':
            ap = bp
    products = [a[i]*b[i] for i in (3, 2, 1, 0)]
    sums = [sum(products[:i]) for i in range(1, 5)]
    for n in products + sums:
        exact_binary(n, pc, 15, True)
    require(sums[-1] == answer, f'known result disagrees: {case_id}')
    ram = Ram([(s-12, 48), (ap-4, 24), (bp-4, 24)])
    for address, values in [(ap, a), (bp, b)]:
        for lane, value in enumerate(values):
            ram.set(address+4*lane, f32(value))
    events = []
    if region == LEAF:
        ram.set(s, le(STOP)); ram.set(s+4, le(bp))
        argslot, retslot, ret = s+4, s, STOP
        gin = gprs(s, ap, 0x40506070)
        gout = dict(gin, EAX=bp, ESP=s+8)
    else:
        ram.set(s, le(SAVED_ESI)); ram.set(s+4, le(SAVED_EDI))
        ram.set(s+24, le(STOP)); ram.set(s+28, le(0x09182736))
        argslot, retslot, ret = s-4, s-8, INNER_RET
        gin = gprs(s, 0x02468ace, ap)
        gout = dict(gin, EAX=bp, ECX=ap, ESI=SAVED_ESI, EDI=SAVED_EDI, ESP=s+32)
        events += [(0x6634d6, 'W', argslot, le(bp)), (0x6634d9, 'W', retslot, le(ret))]
    events.append((0x6027a0, 'R', argslot, le(bp)))
    sides = {'A': (ap, a), 'B': (bp, b)}
    for va, side, i in DOT_LOADS:
        address, values = sides[side]
        events.append((va, 'R', address+4*i, f32(values[i])))
    events.append((0x6027c0, 'R', retslot, le(ret)))
    xin = xstate(top, old, pc, sticky)
    flags = FLAGS
    if region == LEAF:
        require(not tie, 'leaf performs no output narrowing')
        xout = xstate((top-1) % 8, (answer,) + tuple(old), pc, sticky, True)
    else:
        if tie:
            # 1+2^-24 is halfway between binary32 values 1 and 1+2^-23. Lower endpoint is even.
            require(answer == Q(1) + Q(1, 2**24), 'unexpected midpoint')
            lowered = f32(1)
        else:
            lowered = f32(answer)
        for i, va in enumerate((0x6634de, 0x6634e0, 0x6634e3, 0x6634e6)):
            events.append((va, 'W', ap+4*i, lowered))
        events += [(0x6634e9, 'R', s, le(SAVED_ESI)), (0x6634ea, 'R', s+4, le(SAVED_EDI)),
                   (0x6634ee, 'R', s+24, le(STOP))]
        # Fixtures keep S+8 + 0x10 positive, nonzero and within signed 32-bit range; no AF.
        require(0 < s < s+32 < (1 << 31), 'flags specialization')
        flags = (FLAGS & ~0x8d5) | (4 if (((s+24) & 255).bit_count() % 2 == 0) else 0)
        xout = xstate(top, old, pc, sticky | (32 if tie else 0), True)
    case = pack(case_id, region, diagnostic, ram, gin, gout, xin, xout, events, flags)
    case['constraints'] = {'addresses': {'A': ap, 'B': bp, 'S': s}, 'alias': mode,
                           'A_lanes': list(map(str, a)), 'B_lanes': list(map(str, b)),
                           'products_3_to_0': list(map(str, products)),
                           'partial_sums_3_to_0': list(map(str, sums)), 'exact_ST0_at_leaf_exit': str(answer),
                           'ext80le_at_leaf_exit': ext(answer), 'peak_additional_x87_slots': 2}
    if region == TAIL:
        case['constraints']['inner_return'] = {
            'eip': INNER_RET, 'gpr': dict(gin, EAX=bp, ECX=ap), 'eflags': FLAGS,
            'x87': xstate((top-1) % 8, (answer,)+tuple(old), pc, sticky, True),
            'data_access_prefix_count': 12,
        }
    return case


COPY_WORDS = (0x3f8000ad, 0xc04000be, 0x3e0000cf, 0x40a000d1, 0x412000e2)
COPY_SHAPES = (
    # mode, D, source-word origin indices of the five stores, origin of byte read at B+20
    ('disjoint', A0, (0, 1, 2, 3, 4), 0x79),
    ('self', B0, (0, 1, 2, 3, 4), 0x79),
    ('preceding_word', B0-4, (0, 1, 2, 3, 4), 0x79),
    ('following_word', B0+4, (0, 0, 0, 0, 0), 0xad),
    ('following_two_words', B0+8, (0, 1, 0, 1, 0), 0xbe),
)


def copy_case(i, mode, dest, origins, tail_byte):
    src, s = B0, S0
    ram = Ram([(s-4, 16), (src-4, 29), (dest-4, 29)])
    ram.set(s, le(STOP)); ram.set(s+4, le(src))
    for lane, value in enumerate(COPY_WORDS):
        ram.set(src+4*lane, le(value))
    ram.set(src+20, le(0x79, 1))
    events = [(COPY, 'R', s+4, le(src))]
    for lane, (readva, storeva, orig) in enumerate(zip(
            (0x41f664, 0x41f66c, 0x41f675, 0x41f67e, 0x41f687),
            (0x41f666, 0x41f66f, 0x41f678, 0x41f681, 0x41f68a), origins, strict=True)):
        hexle = le(COPY_WORDS[orig])
        events += [(readva, 'R', src+4*lane, hexle), (storeva, 'W', dest+4*lane, hexle)]
    events += [(0x41f690, 'R', src+20, le(tail_byte, 1)), (0x41f693, 'W', dest+20, le(tail_byte, 1)),
               (0x41f699, 'R', s, le(STOP))]
    gin = gprs(s, dest-0xc4, 0x40506070)
    gout = dict(gin, ESP=s+8, EAX=(src & ~255) | tail_byte)
    top, old = i, CANARIES[:7-i]
    case = pack('copy.'+mode, COPY, 'Interleaved 5 normal m32 transfers, then late AL byte read/write.',
                ram, gin, gout, xstate(top, old, 64), xstate(top, old, 64, 0, True), events)
    case['constraints'] = {'addresses': {'S': s, 'B': src, 'D': dest}, 'initial_src_u32': COPY_WORDS,
                           'store_word_origin_indices': origins, 'late_byte_read': tail_byte,
                           'peak_additional_x87_slots': 1}
    return case


def rows():
    cases = [dot('leaf.ones', LEAF, ONE, ONE, 4, 'All four lanes required; two free slots exactly.',
                 old=CANARIES[:6], top=0, pc=24)]
    for i in range(4):
        cases.append(dot(f'leaf.basis_{i}', LEAF, (2, 4, 8, 16), tuple(int(i==j) for j in range(4)),
                         2**(i+1), 'Single-lane coordinate probe.', top=(i+5)%8, old=CANARIES[:i], pc=53))
    for pc in (24, 53, 64):
        cases.append(dot(f'leaf.order_pc{pc}', LEAF, (2**pc, 1, -(2**pc), 0), ONE, 1,
                         'Correct order has exact sums; forward order loses 1 at an RN-even tie and yields 0.', pc=pc))
    wide = Q(1) + Q(1, 2**23)
    cases += [
        dot('leaf.product_width', LEAF, (wide,0,0,0), (wide,0,0,0), 1 + Q(1,2**22) + Q(1,2**46),
            '(1+2^-23)^2 is exact at PC53; m32 product rounding loses 2^-46.', pc=53, mode='same'),
        dot('leaf.high_exponent', LEAF, (2**100,0,0,0), (2**100,0,0,0), 2**200,
            'PC24 limits precision, not the extended exponent range.', pc=24, mode='same'),
        dot('leaf.low_exponent', LEAF, (Q(1,2**126),0,0,0), (Q(1,2**126),0,0,0), Q(1,2**252),
            'Two minimum-normal binary32 factors; extended product is normal even at PC24.', pc=24, mode='same'),
        dot('leaf.negative', LEAF, (2,-3,5,-7), (1,4,-2,2), -34, 'Mixed signs; negative result.'),
        dot('leaf.dyadic', LEAF, (Q(3,8),Q(-1,4),Q(5,2),Q(1,2)), (2,Q(1,2),Q(-1,4),3),
            Q(3,2), 'Fractional products and exact noninteger result.', pc=24),
        dot('leaf.cancel', LEAF, (17,-17,9,-9), ONE, 0, 'Exact cancellation under RN gives +0 and zero tag.'),
        dot('leaf.full_alias', LEAF, (2,-3,1,4), (2,-3,1,4), 30, 'Self dot with a single input span.', mode='same'),
        dot('leaf.shift_right', LEAF, (1,2,3,4), (2,3,4,5), 40, 'Forward overlap, lane values differ.', mode='B=A+4'),
        dot('leaf.shift_left', LEAF, (2,3,4,5), (1,2,3,4), 40, 'Backward overlap.', mode='B=A-4'),
        dot('leaf.beyond_f64', LEAF, (1,Q(1,2**63),0,0), ONE, Q(1)+Q(1,2**63),
            'Exact PC64 1+2^-63; truncating to binary64 at any seam loses the low bit.'),
        dot('tail.narrow_tie', TAIL, (1,Q(1,2**24),0,0), ONE, Q(1)+Q(1,2**24),
            'Exact extended sum; four RN-even binary32 stores of 1, precision sticky set only at store.', tie=True),
        dot('tail.same_value', TAIL, ONE, (1,0,0,0), 1,
            'All four result stores leave their destination bytes unchanged; write events still mandatory.',
            top=7, old=CANARIES[:6], pc=24, stack=S0+4),
        dot('tail.self', TAIL, (2,-3,1,4), (2,-3,1,4), 30,
            'ESI points into the local input itself (S+8); all operand reads precede all result stores.', mode='same'),
        dot('tail.cancel', TAIL, (17,-17,9,-9), ONE, 0, 'Output +0, check 4 stores, restored prior live tags.', old=()),
        dot('chain.producer', TAIL, ONE, ONE, 4, 'Produces four 4s and retains prior live x87 stack.',
            top=5, sticky=32),
        dot('chain.consumer', LEAF, (4,4,4,4), (1,-2,3,4), 24, 'Uses prior producer RAM and live x87 state.',
            top=5, sticky=32),
        dot('chain.live_below', LEAF, (4,4,4,4), (2,1,-1,0), 8, 'Push result above prior live ST(0)=24.',
            top=4, old=(24,)+CANARIES[:2], sticky=32),
    ]
    return cases + [copy_case(i, *args) for i, args in enumerate(COPY_SHAPES)]


def controls(cases):
    """Concrete falsifiers, never an actual candidate observation. JSON pointers are relative to expect."""
    table = {c['id']: c['expect'] for c in cases}
    samples = [
        ('omit_one_product', 'leaf.ones', '/x87/st80le_live/0', ext(3)),
        ('ret_without_imm', 'leaf.ones', '/gpr/ESP', S0+4),
        ('binary64_transport', 'leaf.beyond_f64', '/x87/st80le_live/0', ext(1)),
        ('eax_not_set', 'leaf.ones', '/gpr/EAX', 0xbe123456),
        ('logical_not_physical_tags', 'leaf.ones', '/x87/ftw_physical', 0xc004),
        ('reverse_accumulation', 'leaf.order_pc64', '/x87/st80le_live/0', ext(0)),
        ('narrow_product', 'leaf.product_width', '/x87/st80le_live/0', ext(1+Q(1,2**22))),
        ('flush_normal_extended_product', 'leaf.low_exponent', '/x87/st80le_live/0', ext(0)),
        ('reverse_stack_writes', 'tail.self', '/data_access/0/2', S0-8),
        ('omit_call_write', 'tail.self', '/data_access/1/1', 'R'),
        ('store_before_operand_reads', 'tail.self', '/data_access/3/1', 'W'),
        ('nonpopping_last_store', 'tail.same_value', '/x87/fsw_masked', 6<<11),
        ('drop_same_value_stores', 'tail.same_value', '/data_access',
         [e for e in table['tail.same_value']['data_access'] if e[0] not in (0x6634de,0x6634e0,0x6634e3,0x6634e6)]),
        ('miss_store_rounding_flag', 'tail.narrow_tie', '/x87/fsw_masked', 0),
        ('round_tie_up', 'tail.narrow_tie', '/data_access/12/3', le(0x3f800001)),
        ('ignore_add_flags', 'tail.self', '/eflags', FLAGS),
        ('snapshot_all_input_words', 'copy.following_word', '/data_access/4/3', le(COPY_WORDS[1])),
        ('snapshot_tail_byte', 'copy.following_two_words', '/data_access/12/3', le(0x79,1)),
        ('replace_eax_instead_of_al', 'copy.following_word', '/gpr/EAX', 0xad),
        ('reset_stack_between_vectors', 'chain.live_below', '/x87/st80le_live/1', ext(0)),
    ]
    result = []
    for name, row, ptr, wrong in samples:
        right = table[row]
        for part in ptr[1:].split('/'):
            right = right[int(part)] if isinstance(right, (tuple, list)) else right[part]
        require(right != wrong, f'control does not discriminate: {name}')
        result.append({'id': name, 'case': row, 'pointer_in_expect': ptr, 'counterexample_value': wrong,
                       'required_verdict_for_this_field': 'MISMATCH'})
    return result


def emit(repo):
    b = (repo / IMAGE).read_bytes()
    require(hashlib.sha256(b).hexdigest() == IMAGE_SHA, 'unrecognized input file')
    extents = []
    for va, size, digest in WINDOWS:
        off = va - BASE  # previously established file mapping for these three pinned windows only
        require(hashlib.sha256(b[off:off+size]).hexdigest() == digest, f'extent mismatch at {va:x}')
        extents.append({'start_va': va, 'end_va_exclusive': va+size, 'rva': off, 'file_offset': off, 'sha256': digest})
    cases = rows()
    indexed = {c['id']: c for c in cases}
    require(len(indexed) == len(cases), 'duplicate case id')
    for earlier, later in [('chain.producer', 'chain.consumer'), ('chain.consumer', 'chain.live_below')]:
        e, n = indexed[earlier]['expect'], indexed[later]['input']
        for key in ('fcw', 'ftw_physical', 'st80le_live'):
            require(e['x87'][key] == n['x87'][key], 'inconsistent x87 dependency: '+key)
        require(e['x87']['fsw_masked'] == n['x87']['fsw'] & FSW_MASK, 'inconsistent masked FSW dependency')
        def carried(ram):
            span, = (r for r in ram if r['address'] <= A0 and r['address']+len(r['le_hex'])//2 >= A0+16)
            start = (A0-span['address'])*2
            return span['le_hex'][start:start+32]
        require(carried(e['ram']) == carried(n['ram']), 'inconsistent RAM dependency')
    return {
        'schema': 'sho.pilot.known-answer/1', 'reference': 'SPEC_VECTOR + STATIC_INPUT; never original observation',
        'revision': REV, 'image': IMAGE, 'image_sha256': IMAGE_SHA, 'image_base': BASE, 'extents': extents,
        'format': {
            'data_access': '[instruction preferred VA, R|W, guest address, little-endian hex bytes]. Explicit architectural data/stack accesses in program order. Excludes instruction fetch, speculative/bus events, alignment splitting and environment saves. RET imm pops only the return address, not an argument read.',
            'ram': 'Sorted nonoverlapping finite spans; entry and expected-exit bytes, including guards. All addresses and flags unsigned integers. Require exact ordered data events, including same-value writes; no other architectural data writes allowed.',
            'st80le_live': 'ST(0) first, 10 bytes per live entry, explicit integer significand, sign/exponent in last two bytes. ftw_physical is the classic full 16-bit tag word indexed by physical R0..7, not FXSAVE abridged tags.',
            'comparison': 'Require all listed observables; input FSW exact, output FSW compare (actual & fsw_mask) to fsw_masked. Compare all declared live slots, full physical tags, FCW, GPRs, EIP, EFLAGS, trace and RAM exactly. For tail also compare inner_return immediately after inner RET (12 memory events, before first FST). No acceptance for missing fields/events/cases.',
            'negative_controls': 'Counterfactual observations at JSON pointers relative to the named expect object. Each must fail that field; no harness executed. These are not perturbed binaries.',
            'not_admitted': 'Each item starts from the complete input of its base case. Apply input_edits in order: replace uses a JSON pointer relative to input; ram_write overlays little-endian bytes within an existing RAM span. OUT_OF_DOMAIN is a specification decision: do not execute or compare a machine result.',
        },
        'shared_inputs': {
            'mode': '32-bit x86 little endian, flat ordinary mapped RAM; valid stack/access rights, no faults, interrupts, asynchronous changes, MMIO or callbacks; no execution at STOP.',
            'float_domain': 'Only normal finite binary32 operands and positive zero. All exception masks set, RC nearest-even. Precisely representable stated products/accumulators at specified PC. All m32 stores exact except the named midpoint. Contiguous logical live stack with no holes; empty tags above it.',
            'xmm_u128_le_hex': [('0%X' % i)*16 for i in range(8)], 'mxcsr': 0x1f80,
            'sse_expect': 'XMM0..7 and MXCSR preserved for all cases.',
            'excluded_fields': ['empty physical x87 register bytes', 'x87 C0/C1/C2/C3 and busy bit', 'FIP/FDP/FOP/segment selectors and reserved environment fields'],
        },
        'cases': cases,
        'dependencies': [
            {'from': 'chain.producer', 'to': 'chain.consumer', 'carry': {'ram_spans': [[A0,16]], 'live_x87': True},
             'constraint': 'Consumer A is four binary32 4s from producer stores, not its original four 1s.'},
            {'from': 'chain.consumer', 'to': 'chain.live_below', 'carry': {'ram_spans': [[A0,16]], 'live_x87': True},
             'constraint': 'Consumer result 24 survives as ST(1) below new 8. Carry live values, FCW/FTW and masked FSW, not excluded status fields.'},
        ],
        'dependency_boundary': 'Deliberate synthetic re-entry, not a code path. Supply each next input as specified, except declared carry facets must come from prior exit and equal next input. No execution at boundary or implied naturally successive calls.',
        'negative_controls': controls(cases),
        'not_admitted': [
            {'id': 'two_free_required', 'base': 'leaf.ones', 'input_edits': [
                {'op': 'replace', 'path': '/x87', 'value': xstate(0, CANARIES, 24)}],
             'expected': 'OUT_OF_DOMAIN', 'reason': 'Seven live entries; second simultaneously live product cannot be admitted.'},
            {'id': 'copy_one_free_required', 'base': 'copy.self', 'input_edits': [
                {'op': 'replace', 'path': '/x87', 'value': xstate(1, CANARIES+(-11,), 64)}],
             'expected': 'OUT_OF_DOMAIN', 'reason': 'Eight live entries; temporary FLD has no empty slot.'},
            {'id': 'special_input', 'base': 'leaf.ones', 'input_edits': [
                {'op': 'ram_write', 'address': A0, 'le_hex': le(0x7fc01234)}],
             'expected': 'OUT_OF_DOMAIN', 'reason': 'Unqualified NaN handling, payload and exceptions.'},
            {'id': 'unmasked_midpoint', 'base': 'tail.narrow_tie', 'input_edits': [
                {'op': 'replace', 'path': '/x87/fcw', 'value': 0x035f}],
             'expected': 'OUT_OF_DOMAIN', 'reason': 'Unmasked precision exception is outside masked completion.'},
            {'id': 'normal_function_frame', 'base': 'tail.self', 'input_edits': [
                {'op': 'replace', 'path': '/ram', 'value': [{'address': S0-8, 'le_hex': 'a5'*8+le(STOP)+le(B0)}]}],
             'expected': 'OUT_OF_DOMAIN', 'reason': 'Ordinary return/arg-only frame; tail requires saved regs, mapped local at S+8 and outer return at S+24.'},
        ],
        'reference_limits': 'No executable oracle, interpreter, emulator, FP implementation, candidate observation, full x87 state proof, hardware timing, exception/fault coverage, runtime reachability, game mechanic or fidelity claim. SPEC_VECTOR describes the required projection only. Exclude alternative modes except listed PC/RC; signed-zero subtleties, subnormals, infinities, NaNs, unmasked exceptions, alias into control fields or code, unmapped/wrapping accesses and the containing dispatcher. Original parity NOT_RUN/BLOCKED without authorized independent reference.',
    }


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('repo', type=Path)
    p.add_argument('output_dir', type=Path)
    args = p.parse_args()
    obj = emit(args.repo)
    out = args.output_dir / 'cases.json'
    out.parent.mkdir(parents=True, exist_ok=True)
    data = (json.dumps(obj, ensure_ascii=True, indent=2) + '\n').encode('ascii')
    out.write_bytes(data)
    print(f'{len(obj["cases"])} fixtures, {len(obj["negative_controls"])} falsifiers, '
          f'{len(obj["not_admitted"])} excluded domains, {len(data)} bytes, sha256={hashlib.sha256(data).hexdigest()}')


if __name__ == '__main__':
    main()
