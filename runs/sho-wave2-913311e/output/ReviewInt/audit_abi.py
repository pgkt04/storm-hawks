"""Review fixed pilot evidence as data. No loader, disassembler, emulator or game calls."""
import argparse
import gzip
import hashlib
import json
import struct
from collections import defaultdict
from fractions import Fraction
from pathlib import Path


PINS = {
    'image': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'integer': '375b12ee2155443c03331e52261a9dd3e1dcbeadc42a7165da96a640c4b0e997',
    'x87': '5d6165061336a39a21f9cdc94fd652b8a06ac41dc5d9055811c4ae472a8b6f8c',
    'registers': 'dedcd8a3d57c1ebf113ab720e9732c030702b08ac12332d7f1d2e2e71375261c',
    'coverage': '0f0f0aaa96a558b497c1ce08bd7a9ddb60d8f0eaa28aa10f4485bde839770b2c',
    'runtime': '69f348c9b7ee475a676a09c693d3b0ededc011ea7ed8c8542a1266f5c839a040',
    'sample': '9ecaf76a1526d117ed3beef7c3fdccae47d9ebb984c94fd2f3362d27fd078ffb',
}


def digest(b):
    return hashlib.sha256(b).hexdigest()


def insist(cond, reason):
    if not cond:
        raise ValueError(reason)


def pinned(key, path):
    data = path.read_bytes()
    insist(digest(data) == PINS[key], f'{key}: unexpected input SHA-256')
    return data


def node(raw):
    if raw is None:
        return None
    return [raw[0], int(raw[1], 16), raw[2]]


def sample_form(row):
    ops = []
    for op in row['ops']:
        operands = [node(n) for n in op['inputs']]
        if op['op'] in ('LOAD', 'STORE'):
            operands[0] = ['space', op['space'], 0]
        ops.append([op['op'], node(op['out']), operands])
    return [int(row['va'], 16), row['bytes'], row['mnemonic'], ops]


def check_image(image, units):
    pe, = struct.unpack_from('<I', image, 0x3c)
    machine, num = struct.unpack_from('<HH', image, pe + 4)
    optlen, = struct.unpack_from('<H', image, pe + 20)
    opt = pe + 24
    insist(machine == 0x14c and struct.unpack_from('<H', image, opt)[0] == 0x10b, 'not i386 PE32')
    base, = struct.unpack_from('<I', image, opt + 28)
    secs = [(rva, vs, pos, size) for i in range(num)
            for name, vs, rva, size, pos in [struct.unpack_from('<8sIIII', image, opt + optlen + i*40)]
            if name.rstrip(b'\x00') == b'.text']
    insist(len(secs) == 1, '.text not unique')
    rva, vs, pos, size = secs[0]

    def span(start, length):
        d = start - (base + rva)
        insist(0 <= d and d + length <= min(vs, size), 'instruction outside file-backed .text')
        return image[pos+d:pos+d+length]

    hashes = {}
    for u in units:
        start, end = int(u['start'],16), int(u['end_exclusive'],16)
        insist(digest(span(start, end-start)) == u['sha256'], 'unit SHA mismatch')
        hashes[u['start']] = u['sha256']
        p = start
        for i in u['instructions']:
            insist(int(i['va'],16) == p and digest(span(p,i['bytes'])) == i['sha256'], 'instruction mismatch')
            p += i['bytes']
        insist(p == end, 'unit span mismatch')
    return hashes


def regs(rows):
    return {(int(addr.split(':')[-1], 16), width): name for name, addr, width in rows}


def static_report(repo, sample):
    w0 = repo / 'runs/sho-wave0-913311e/output'
    w1 = repo / 'runs/sho-wave1-913311e'
    x = json.loads(pinned('x87', w0/'x87-static-pilot.json'))
    i = json.loads(pinned('integer', w1/'shared/integer-pilot.json'))
    xr = regs(json.loads(pinned('registers', w0/'x87-registers.json')))
    ir = regs(i['registers'])
    coverage = json.loads(pinned('coverage', w1/'derived/lift/generated/coverage.json'))
    pinned('runtime', w1/'derived/lift/pcode_runtime.hpp')
    image = pinned('image', repo/'Storm Hawks Sky Race/dev/game/sho.exe')
    hashes = check_image(image, x['units'] + i['units'])
    rows = sorted(sample_form(row) for u in x['units']+i['units'] for row in u['instructions'])
    decoded = [json.loads(line) for line in gzip.decompress(pinned('sample',sample)).splitlines()]
    insist(rows == decoded, 'W2 normalized rows differ from baseline')
    metadata = {int(row['va'],16): row for u in coverage['regions'] for row in u['instructions']}
    shapes = defaultdict(list)
    reads = []
    arith = []
    for addr, length, insn, ops in rows:
        if addr in metadata:
            if not metadata[addr]['x87']:
                continue
            def st(n):
                name = xr.get((n[1], n[2])) if n and n[0]=='register' else None
                return int(name[2:]) if name in {f'ST{v}' for v in range(8)} else None
            shifts, reads_mask, arithmetic_writes = [], 0, []
            for j,(opcode,out,operands) in enumerate(ops):
                if opcode in ('FLOAT_ADD','FLOAT_MULT','FLOAT2FLOAT'):
                    for operand in operands:
                        idx = st(operand)
                        if idx is not None:
                            reads_mask |= 1 << idx
                    if st(out) is not None:
                        arithmetic_writes.append(st(out))
                    if opcode != 'FLOAT2FLOAT':
                        widths = [n[2] for n in operands+[out]]
                        insist(widths==[10,10,10], 'arithmetic narrowing')
                        arith.append(f'{addr:08x}:{j} {opcode}')
                if opcode == 'COPY' and st(out) is not None and st(operands[0]) is not None:
                    shifts.append(st(out) - st(operands[0]))
            delta = shifts[0] if shifts else 0
            insist(not shifts or shifts == [delta]*7, 'unexpected stack-copy shape')
            s = metadata[addr]['x87']
            insist((delta,reads_mask)==(s['stack_delta'],s['st_read_mask']), 'W1 shape mismatch')
            shapes[f'{delta},{reads_mask}'].append({'va':hex(addr),'insn':insn,
                'fp_op_output_st_indices':arithmetic_writes,
                'memory_effects':[f'{j}:{op}' for j,(op,_,_) in enumerate(ops) if op in ('LOAD','STORE')]})
        else:
            for j,(op,out,operands) in enumerate(ops):
                if op == 'LOAD':
                    reads.append({'va':hex(addr), 'op':j, 'source':operands[1], 'destination':out})
    # The normalized representation purposely discards space-selector width. Inspect original RET.
    selectors = [op['inputs'][0][2] for u in i['units'] for row in u['instructions']
                 for op in row['ops'] if op['op']=='LOAD']
    return {'inputs_sha256': PINS, 'region_code_sha256':hashes, 'sample_equals_pilots':True,
            'instructions':len(rows), 'ops':sum(len(r[3]) for r in rows),
            'sizeof_RegisterFile_integer':max(a+b for a,b in ir),
            'sizeof_RegisterFile_x87':max(a+b for a,b in xr),'x87_shapes_delta_mask':dict(shapes),
            'arith_op_sites':arith, 'integer_loads':reads, 'integer_space_id_widths':selectors}


# Independent exact dyadic model: no host floating point and no target data.
H = 1 << 63
BIAS = 16383


def pow2(k):
    return Fraction(1 << k, 1) if k >= 0 else Fraction(1, 1 << -k)


def value(pair):
    se, sig = pair
    return (-1 if se & 0x8000 else 1) * sig * pow2(max(1, se & 0x7fff)-BIAS-63)


def rne(x, p):
    if x == 0:
        return (0,0)
    v = abs(x)
    e = v.numerator.bit_length() - v.denominator.bit_length()
    if v < pow2(e):
        e -= 1
    insist(1-BIAS <= e <= BIAS,'controls require finite normal results')
    q = round(v / pow2(e+1-p))  # Fraction.__round__, exact rational, ties even
    if q == 1 << p:
        q >>= 1
        e += 1
    return ((0x8000 if x < 0 else 0) | (e+BIAS), q << (64-p))


def vectors():
    one = (BIAS,H)
    cases = [
        ('exact_identity','+',one,(0,0)),
        ('tie_same_result_as_identity','+',one,(BIAS-64,H)),
        ('above_tie_at_pc53','+',one,(BIAS-53,H+1)),
        ('below_one_tie','+',one,(0x8000|BIAS-65,H)),
        ('below_one_sticky','+',one,(0x8000|BIAS-65,H+1)),
        ('negative_below_binade','+',(0x8000|BIAS,H),(BIAS-65,H+1)),
        ('carry_to_next_binade','+',(BIAS,2*H-1),(BIAS-64,H)),
        ('multiply_even_tie','*',(BIAS,H+(1<<31)),(BIAS,H+(1<<31))),
        ('multiply_odd_tie','*',(BIAS,H+(1<<31)),(BIAS,H+3*(1<<31))),
        ('near_cancellation','+',(BIAS+1,H+1),(0x8000|BIAS,2*H-1)),
        ('wide_gap_exactly_normal','+',(BIAS+4500,H+3),(0x8000|BIAS-4500,2*H-1)),
    ]
    def fmt(pair):
        return f'{pair[0]:04x}:{pair[1]:016x}'
    results = []
    for name,op,a,b in cases:
        exact = value(a) + value(b) if op == '+' else value(a) * value(b)
        c = rne(exact,64)
        results.append({'case':name,'op':op,'a':fmt(a),'b':fmt(b),'RNE64':fmt(c),
                        'inexact64':value(c)!=exact, 'magnitude_increment64':abs(value(c))>abs(exact),
                        'RNE53_direct':fmt(rne(exact,53)),
                        'RNE53_after_RNE64':fmt(rne(value(c),53))})
    return results


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('repo',type=Path)
    p.add_argument('sample',type=Path)
    args = p.parse_args()
    report = static_report(args.repo,args.sample)
    report['synthetic_arithmetic_controls'] = vectors()
    print(json.dumps(report,indent=2))


if __name__ == '__main__':
    main()
