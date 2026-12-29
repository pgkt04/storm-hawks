"""Bounded, read-only W38 profile evidence. No repo code imported, decoded or run."""
import argparse
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct


W36 = 'sho-sync-roots-913311e'
W37 = 'sho-thread-values-913311e'
INDEX36 = '56a1fa3836a4275a179de95297c1cb134abccd3dd10f1337778c2e5e0c9c9c70'
PE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
W22 = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
THREAD = 'e6f770e2b2bf0997e537a49cbd661f1a722f6dfa10ab1c1b899109285a925c79'
# The only changes to the bounded profile inventory: optional thread receipt,
# one constructor call, friend access to the existing single-thread binding,
# and the issuer's inaccessible final-page reservation. Not an index seal.
PROFILE37 = {
    'whole/main.cpp': '858cdaa9e80da24fa67f564c0ccfd8f8088ff57b980d57829edb0579e3030b0e',
    'whole/program.hpp': '0e8197cbd6e7a057928ab53b392b38e599b3b5f4028038eb1990e76163943746',
    'whole/mutex_guest.hpp': 'b1b74f588a33364b0107a86246326ab6e83a573b580eaa5eea5a87426fb86867',
    'whole/thread_issuer.hpp': THREAD,
}
BASE, PAGE = 0x301000, 4096
FILES = ('guest_memory.hpp', 'guest_heap.hpp', 'integer/machine.hpp',
         'whole/main.cpp', 'whole/loader.cpp', 'whole/program.cpp', 'whole/program.hpp',
         'whole/tls_layout.hpp', 'whole/command_guard.hpp', 'whole/core_crt.hpp',
         'whole/image.cpp', 'whole/image_data.py', 'whole/stream_words.hpp',
         'whole/cursor_resource.hpp', 'whole/mutex_guest.hpp',
         'whole/app_strchr.hpp', 'whole/class_window.hpp')


def sealed(path, digest):
    b = path.read_bytes()
    if hashlib.sha256(b).hexdigest() != digest:
        raise ValueError(f'wrong SHA-256: {path}')
    return b


def unique(s, expr):
    found = re.findall(expr, s)
    if len(found) != 1:
        raise ValueError(f'expected one literal declaration: {expr}')
    values = found[0] if isinstance(found[0], tuple) else (found[0],)
    return tuple(int(x, 0) for x in values)


def check_ranges(ranges, at=BASE):
    if at % PAGE or not 0 <= at <= 2**32 - PAGE:
        raise ValueError('bad page')
    for name, (lo, hi) in ranges.items():
        if not 0 <= lo < hi <= 2**32 or lo < at + PAGE and at < hi:
            raise ValueError('occupied or invalid range: ' + name)


def profile(root, name, expected):
    run = root / 'runs' / name
    index = json.loads(sealed(run / 'INDEX.json', expected))
    if index['input_sha256'] != PE:
        raise ValueError('wrong indexed image')
    src = {}
    shas = {}
    prior = (json.loads(sealed(root / 'runs' / W36 / 'INDEX.json', INDEX36)) if name == W37 else index)['source_snapshot']
    files = FILES + (('whole/thread_issuer.hpp',) if name == W37 else ())
    for rel in files:
        k = 'tools/lift/' + rel
        shas[rel] = index['source_snapshot'][k]
        if shas[rel] != (PROFILE37[rel] if name == W37 and rel in PROFILE37 else prior[k]):
            raise ValueError(f'changed reservation or guard source requires fresh review: {rel}')
        src[Path(rel).name] = sealed(run / 'source' / k, shas[rel]).decode()
    image = sealed(root / 'Storm Hawks Sky Race/dev/game/sho.exe', PE)
    pe, = struct.unpack_from('<I', image, 60)
    opt = pe + 24
    image_base, = struct.unpack_from('<I', image, opt + 28)
    image_bytes, = struct.unpack_from('<I', image, opt + 56)
    iat, size = struct.unpack_from('<II', image, opt + 96 + 8 * 12)
    if (image[pe:pe+4], struct.unpack_from('<H', image, pe+4)[0], struct.unpack_from('<H', image, opt)[0],
        image_base + iat, size) != (b'PE\0\0', 0x14c, 0x10b, 0x8a4000, 0xa48):
        raise ValueError('unexpected PE32 profile')
    if 'stack_hi > command_page' not in src['program.cpp'] or 'const auto first = page.va == iat_base ? iat_size : 0u;' not in src['image.cpp']:
        raise ValueError('stack or IAT prefix precondition changed')
    command, = unique(src['program.hpp'], r'command_page = (0x[0-9a-f]+);')
    stack = unique(src['main.cpp'], r'stack_begin = (0x[0-9a-f]+);\s*constexpr pcode::u32 stack_end = (0x[0-9a-f]+);')
    if not stack[1] <= command or command+PAGE != BASE:
        raise ValueError('bad stack/command profile')
    heap, = unique(src['guest_memory.hpp'], r'heap_base = (0x[0-9a-f]+);')
    n, k = unique(src['guest_heap.hpp'], r'arena_bytes = (\d+)u << (\d+);')
    ranges = {'stack': stack, 'all_accepted_stacks_envelope': (0, command), 'command': (command, command+PAGE),
              'fixed_image_including_text_and_padding': (image_base, image_base + image_bytes), 'heap': (heap, heap+(n<<k))}
    def page(file, expr, label):
        addr, = unique(src[file], expr)
        ranges[label] = (addr, addr + PAGE)
    for label in ('modes_page', 'adjust_page'):
        page('core_crt.hpp', label + r'\{(0x[0-9a-f]+)\}', label)
    page('tls_layout.hpp', r'GuestVa teb\{(0x[0-9a-f]+)\}', 'teb')
    for label in ('block_page', 'vector_page'):
        page('tls_layout.hpp', label + r'\{\{(0x[0-9a-f]+)\}', label)
    for file, label in [('stream_words.hpp', 'stream_window'), ('cursor_resource.hpp', 'cursor_window')]:
        start, pages = unique(src[file], r'window_begin = (0x[0-9a-f]+), window_pages = (\d+);')
        ranges[label] = (start, start+pages*PAGE)
    ranges['mutex_band'] = unique(src['guest_memory.hpp'], r'mutex_band_begin = (0x[0-9a-f]+)u, mutex_band_end = (0x[0-9a-f]+)u;')
    if name == W37:
        page('thread_issuer.hpp', r'page = (0x[0-9a-f]+)u;', 'current_thread_reservation')
    check_ranges(ranges)
    # Fail-closed controls: overlap on either side, occupied address, invalid alignment.
    for guard, at in [({'left': (BASE-1, BASE+1)}, BASE), ({'right': (BASE+PAGE-1, BASE+PAGE+1)}, BASE),
                      (ranges, command), ({}, BASE+1)]:
        try:
            check_ranges(guard, at)
        except ValueError:
            continue
        raise ValueError('collision detector accepted a negative control')
    addr = range(BASE-15, BASE+8)
    if any(struct.pack('<I', a) in image for a in addr):
        raise ValueError('PE contains a candidate or <=16-byte crossing start literal')
    listing = sealed(root / 'runs/sho-script-owners-913311e/export/indexed/sho.text.jsonl.gz', W22)
    # Canonical W22 JSONL only. Test encoded varnode offsets, not concatenated
    # decimal substrings, and do not evaluate operands, addresses, or control flow.
    key = re.compile(rb'\["(?:ram|const)",(?:' + b'|'.join(str(a).encode() for a in addr) + rb'),')
    if not key.search(b'["const",3149824,4]') or key.search(b'["const",31498240,4]'):
        raise ValueError('typed-literal selector failed its controls')
    with gzip.GzipFile(fileobj=io.BytesIO(listing)) as f:
        for line in f:
            if key.search(line):
                raise ValueError('typed literal near the proposed data')
    return {'run': name, 'index': expected, 'pe': PE, 'listing': W22, 'audited_source': shas,
            'reservations_half_open': {k: [hex(n) for n in pair] for k, pair in ranges.items()},
            'candidate_page': [hex(BASE), hex(BASE+PAGE)], 'literal_scan_inclusive': [hex(addr.start), hex(addr.stop-1)],
            'pe_le32_hits': 0, 'w22_canonical_const_or_ram_hits': 0,
            'limit': 'Fixed placement and direct literal evidence only; no absence claim for computed addresses.'}


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root', type=Path, default=Path('.'))
    p.add_argument('--baseline', choices=(W36, W37), default=W36)
    p.add_argument('--baseline-index-sha')
    a = p.parse_args()
    digest = a.baseline_index_sha or (INDEX36 if a.baseline == W36 else None)
    if not digest or not re.fullmatch('[0-9a-f]{64}', digest) or a.baseline == W36 and digest != INDEX36:
        p.error('an externally supplied index SHA for W37, or the fixed W36 seal, is required')
    print(json.dumps(profile(a.root, a.baseline, digest), indent=2, sort_keys=True))
