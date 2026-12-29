"""Static W22 timing witnesses. No guest evaluation, profile selection or runtime grants.

Only named slices are reported. A conditional edge lists target then fallthrough;
CALLIND register literals never establish a callee. Exit 0 means evidence matched,
not that a clock is suitable. The behavioral verdict remains HOLD.
"""
import argparse
import csv
import gzip
import hashlib
import json
from pathlib import Path


LISTING = 'export/indexed/sho.text.jsonl.gz'
PINS = {
    'INDEX.json': 'b3783d063a14cda8764396fe77a2f4f6fd76f34c0c75dbd9d3ff3a0306139eef',
    'export/functions.tsv': '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    'generated/sites.tsv': 'cd7dcd927c320b75119169ad92014125dbce9c76958b2b0ac6ff131223d16426',
    'generated/services.tsv': '51e63c6f75f3d1b682541070ffeee385ed3f45eca55a18b723bc46e7d7d02f6e',
    LISTING: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    LISTING + '.tsv': '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
    LISTING + '.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
}
SOURCES = ('startup.py', 'whole/cpu_view.hpp', 'whole/clock_units.hpp',
           'whole/local_input.cpp', 'whole/clock_boundary.hpp')

# Half-open slices; gaps between them are not edges. Never take a PC from the CLI.
SLICES = {
    'winmain': (0x4014b0, [(0x4015e6, 0x401616), (0x40169e, 0x4016ad), (0x4016c2, 0x4016ca)]),
    'config': (0x42b310, [(0x42b36f, 0x42b393), (0x42b3b3, 0x42b3d7), (0x42b4c6, 0x42b4cb),
                          (0x42b4ea, 0x42b4f0), (0x42b519, 0x42b51f), (0x42b563, 0x42b604)]),
    'app': (0x42f170, [(0x42f320, 0x42f33d)]),
    'devices': (0x426650, [(0x4272d1, 0x427313)]),
    'main_loop': (0x42acf0, [(0x42ad48, 0x42ad4d), (0x42ade0, 0x42adfa), (0x42ae28, 0x42ae2d),
                             (0x42ae57, 0x42ae5c), (0x42ae6c, 0x42ae72), (0x42ae95, 0x42ae9a),
                             (0x42aeba, 0x42aec1), (0x42aed5, 0x42aeda), (0x42aefe, 0x42afa0)]),
    'frame_tick': (0x420510, [(0x420510, 0x420587), (0x4205b6, 0x4205d5)]),
    'diary': (0x620be0, [(0x620c07, 0x620c1c)]),
    'stamp_store': (0x419d20, [(0x419d20, 0x419d29)]),
    'integer_cache': (0x626b20, [(0x626b20, 0x626b50)]),
    'floating_cache': (0x626b50, [(0x626b50, 0x626bcb)]),
    'calibration': (0x626a30, [(0x626a30, 0x626b19)]),
    'cpu_speed': (0x427660, [(0x427d6f, 0x427dbb)]),
    'sse2_probe': (0x69584a, [(0x695870, 0x695897)]),
}
# Only these clock services are bound in the slices. MOVs from an IAT slot are
# not calls; later matching register numbers do not establish value provenance.
SLOTS = {
    0x8a48d8: 'WINMM.dll!timeBeginPeriod', 0x8a48dc: 'WINMM.dll!timeEndPeriod',
    0x8a48e0: 'WINMM.dll!timeGetTime', 0x8a40b8: 'KERNEL32.dll!Sleep',
    0x8a4070: 'KERNEL32.dll!QueryPerformanceCounter', 0x8a4074: 'KERNEL32.dll!QueryPerformanceFrequency',
    0x8a4078: 'KERNEL32.dll!GetCurrentThread', 0x8a407c: 'KERNEL32.dll!SetThreadAffinityMask',
    0x8a406c: 'KERNEL32.dll!CreateThread', 0x8a40f8: 'KERNEL32.dll!CloseHandle',
}
BOUND = {0x4015e8: 'period_begin', 0x4016c4: 'period_end', 0x42b3c5: 'period_begin',
         0x42b3cb: 'time_get', 0x626ad7: 'performance_frequency'}
# Literal PE32 .rdata bytes, not results of guest arithmetic.
LABELS = {0x8aa4c0: 'renderer/maxFrameRate', 0x8aa4ac: 'debug/framesCount',
          0x8a9a10: 'CPU Speed', 0x8a99fc: 'System/CPU/Speed'}
FP = {0x8a9a20: ('8dedb5a0f7c6b03e', 'binary64 1e-6'), 0x8a8950: ('fca9f1d24d62503f', 'binary64 0.001'),
      0x8a8958: ('8988083d', 'binary32 0x3d088889'), 0x8a894c: ('bd378635', 'binary32 0x358637bd')}
GLOBALS = {0xa0d154, 0xa555d4, 0xa555d8, 0xa67ca0, 0xa67cb0, 0xa67cb4, 0xa67cb8, 0xa67cc0, 0xa67cc8}


def require(ok, message):
    if not ok:
        raise ValueError(message)


def check_file(path, digest):
    with path.open('rb') as f:
        require(hashlib.file_digest(f, 'sha256').hexdigest() == digest, f'wrong seal: {path.name}')


def tables(path):
    with path.open(encoding='utf-8-sig', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')


def selected(root):
    """Only decompress sealed members covering the listed instruction starts."""
    bands = {int(b['band_va'], 16): b for b in tables(root / (LISTING + '.tsv'))}
    spans = sorted((lo, end, topic, owner) for topic, (owner, ranges) in SLICES.items() for lo, end in ranges)
    current = None
    with (root / LISTING).open('rb') as stream:
        for lo, end, topic, owner in spans:
            band = lo & ~0xffff
            if current != band:
                meta = bands[band]
                stream.seek(int(meta['file_offset']))
                block = gzip.decompress(stream.read(int(meta['compressed_bytes'])))
                current = band
            start = block.index(f'\n[{lo},'.encode()) + 1
            pc = lo
            while pc < end:
                last = block.index(b'\n', start)
                row = json.loads(block[start:last])
                require(row[0] == pc and 1 <= row[1] <= 15, f'noncontiguous {topic} at {pc:#x}')
                yield topic, owner, row
                pc += row[1]
                start = last + 1
            require(pc == end, f'split site at {end:#x}')


def transfer(pc, size, form, ops, kind, target):
    edge = 'CALL' if kind == 'call' else 'BRANCH' if form == 'JMP' else 'CBRANCH'
    op, out, args = ops[-1]
    require(op == edge and out is None and len(args) == (2 if edge == 'CBRANCH' else 1)
            and args[0] == ['ram', int(target, 16), 4], f'edge at {pc:#x}')
    return f'{form} {target}' + (f' | {pc+size:#x}' if edge == 'CBRANCH' else '')


def slot_use(pc, form, slot, kind, reason, binding):
    name = SLOTS[slot]
    if pc in BOUND:
        require(form == 'CALL' and kind == 'service' and not reason and binding == (BOUND[pc], name),
                f'wrong service at {pc:#x}')
    else:
        prefix = 'import-value:' if form == 'MOV' else 'import:'
        require(form in ('MOV', 'CALL') and kind == 'stop' and binding is None and reason == prefix + name,
                f'wrong import stop at {pc:#x}')
    return f'{form} [{slot:#x}] {name} ({kind})'


def describe(row, owner, site, service):
    pc, size, form, ops = row
    require(site[:5] == [hex(pc), str(size), str(len(ops)), hex(owner), form], f'site identity at {pc:#x}')
    kind, target, reason = site[5:]
    if kind in ('branch', 'call'):
        return transfer(pc, size, form, ops, kind, target)
    if form in ('RDTSC', 'CPUID'):
        return f'{form} ({kind})'
    # Select literal nodes only. Do not reduce arithmetic, propagate assigned
    # values, decide branch outcomes or assume any result from a helper.
    for op, out, args in ops:
        if op == 'INT_ADD' and args[1][0] == 'const' and args[1][2] == 4:
            offset = args[1][1]
            if args[0] == ['register', 24, 4] and offset in (0x4f0, 0x4f8, 0x4fc, 0x500, 0x504, 0x508, 0x50c, 0x510):
                base = 'ESI'
            elif args[0] == ['register', 4, 4] and offset in (8, 12):
                base = 'ECX'
            else:
                continue
            for effect, _, operands in ops:
                if effect in ('LOAD', 'STORE') and operands[1] == out:
                    return f'{form} {effect} [{base}+{offset:#x}]'
        if op == 'COPY' and args[0][0] == 'ram' and args[0][1] in SLOTS:
            require(args[0][2] == 4 and not target, f'slot width/target at {pc:#x}')
            receipt = slot_use(pc, form, args[0][1], kind, reason, service)
            return receipt + (f' -> register[{out[1]}]' if form == 'MOV' else '')
        if form == 'CALL' and op == 'COPY' and args[0][0] == 'register':
            require(kind == 'stop' and reason == 'not-near-direct-call', f'indirect call at {pc:#x}')
            return f'CALL register[{args[0][1]}] (stop; unresolved)'
        for space, value, width in args:
            if space == 'ram' and value in FP:
                require(2 * width == len(FP[value][0]), f'float width at {pc:#x}')
                return f'{form} [{value:#x}] {FP[value][1]}'
            if space == 'const' and value in LABELS:
                return f'{form} {value:#x} {LABELS[value]}'
            if space == 'const' and form == 'PUSH' and value in (1, 100, 500, 1000):
                return f'PUSH {value}'
            if space == 'const' and form == 'TEST' and value == 0x04000000:
                return 'TEST 0x04000000 (SSE2 mask)'
            if space in ('ram', 'const') and value in GLOBALS:
                return f'{form} {space}:{value:#x}:{width}'
        if out and out[0] == 'ram' and out[1] in GLOBALS:
            return f'{form} -> ram:{out[1]:#x}:{out[2]}'
    if form in ('SUB', 'SBB', 'ADD', 'ADC', 'SHRD', 'SHR', 'CMP', 'TEST', 'XOR', 'FCOMP'):
        return form
    return None


def audit(root, pe):
    for rel, pin in PINS.items():
        check_file(root / rel, pin)
    index = json.loads((root / 'INDEX.json').read_bytes())
    for src in SOURCES:
        rel = 'tools/lift/' + src
        check_file(root / 'source' / rel, index['source_snapshot'][rel])
    check_file(pe, index['input_sha256'])
    literals = {a: s.encode('ascii') + b'\0' for a, s in LABELS.items()}
    literals.update({a: bytes.fromhex(blob) for a, (blob, _) in FP.items()})
    # This exact PE has .rdata RVA == raw offset and image base 00400000.
    with pe.open('rb') as stream:
        for va, data in literals.items():
            stream.seek(va - 0x400000)
            require(stream.read(len(data)) == data, f'data at {va:#x}')
    helpers = {0x694fe0: '__allmul', 0x6951b0: '__aulldiv', 0x69584a: '__get_sse2_info'}
    names = {int(r['entry_va'], 16): r['name'] for r in tables(root / 'export/functions.tsv')
             if int(r['entry_va'], 16) in helpers}
    require(names == helpers, 'unexpected helper labels')
    services = {int(r['va'], 16): (r['service'], r['import']) for r in tables(root / 'generated/services.tsv')}
    wanted = {hex(row[0]).encode(): (topic, owner, row) for topic, owner, row in selected(root)}
    receipts = {topic: {} for topic in SLICES}
    with (root / 'generated/sites.tsv').open('rb') as stream:
        for line in stream:
            entry = wanted.pop(line.partition(b'\t')[0], None)
            if entry is None:
                continue
            topic, owner, row = entry
            site = line.decode().rstrip('\r\n').split('\t')
            text = describe(row, owner, site, services.get(row[0]))
            if text:
                receipts[topic][site[0]] = text
            if not wanted:
                break
    require(not wanted, 'sites missing from W22')
    return {
        'scope': 'pinned W22 literal slices only; conditional target | fallthrough, register byte offsets',
        'evidence': 'matched', 'timing_verdict': 'HOLD', 'runtime_clearance': False,
        'contradictions': [
            'W22 CPUID leaf 1 EDX advertises x87/SSE/SSE2, not TSC. The SSE2 probe is not TSC discovery.',
            'The 10 MHz unit belongs to the steady performance counter, not a measured guest CPU frequency.',
            'QPF service does not imply a working calibration: QPC import-value, waits and thread calls stop.',
        ],
        'holds': [
            '0x626b20 and 0x626b50 share cache references and call 0x626a30; neither cache state nor '
            'positive deltas, rate, divisors or arithmetic range are established.',
            'The System/CPU/Speed label and scaled-value address are PUSH literals by an opaque call. '
            'No minimum CPU speed, unit contract '
            'or acceptance of a virtual rate follows from the literal 1e-6.',
            'Config and loop share field offsets, not proven object identity or frame-cap settings. '
            'Late timeGetTime and Sleep are stops. QPC snapshots do not prove live clock coherence.',
            'Device back-edge, plateaus, granularity, long gaps, refresh order and other consumers remain unproved.',
        ],
        'helpers': {hex(a): s for a, s in helpers.items()}, 'slices': receipts,
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('w22', type=Path)
    parser.add_argument('pe', type=Path, help='sealed sho.exe, read as inert bytes')
    args = parser.parse_args()
    try:
        print(json.dumps(audit(args.w22, args.pe), indent=2))
    except (OSError, ValueError) as e:
        parser.error(str(e))


if __name__ == '__main__':
    main()
