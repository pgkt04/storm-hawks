"""Independent data-only readback of TickGuard's selector constants and frozen timer observations."""
import argparse
import ast
import csv
import gzip
import hashlib
import io
import json
import struct
from pathlib import Path


def need(ok, what):
    if not ok:
        raise ValueError(what)


def digest(data):
    return hashlib.sha256(data).hexdigest()


TICK, CONFIG, SLOT = 0x42b3cb, 0x42b310, 0x8a48e0
WATCH = {0x420518: 0x420510, TICK: CONFIG, 0x42f327: 0x42f170}
# Endpoints here are instruction starts, not byte limits.
RANGES = {(0x4015e6, 0x401600), (CONFIG, 0x42b3ed), (0x42b68d, 0x42b6a2),
          (0x811b80, 0x811bb6), (0x420510, 0x420522), (0x42f31e, 0x42f341)}


def check(root, selector):
    # Parse constant declarations as data, without importing or executing the peer selector.
    tree = ast.parse(selector.read_bytes())
    by_name = {n.targets[0].id: n.value for n in tree.body if isinstance(n, ast.Assign) and
               len(n.targets) == 1 and isinstance(n.targets[0], ast.Name)}

    def scalar(node):
        if isinstance(node, ast.Constant) and type(node.value) in (int, str):
            return node.value
        if isinstance(node, ast.Name) and node.id in ('CONFIG', 'TICK'):
            return {'CONFIG': CONFIG, 'TICK': TICK}[node.id]
        raise ValueError('not a literal selector field')

    def mapping(node):
        need(isinstance(node, ast.Dict), 'not a selector map')
        return {scalar(k): scalar(v) for k, v in zip(node.keys, node.values, strict=True)}

    need(mapping(by_name['WATCH']) == WATCH, 'watch sites')
    calls = by_name['CALLS']
    need(isinstance(calls, ast.Dict) and [scalar(k) for k in calls.keys] == [TICK] and
         ast.unparse(calls.values[0]) == 'Use(CONFIG, SLOT, IMPORT, SERVICE)', 'selector candidate')
    expected_bands = mapping(by_name['BANDS'])
    windows = {}
    for node in by_name['WINDOWS'].elts:
        need(isinstance(node, ast.Call) and ast.unparse(node.func) == 'Window' and not node.keywords, 'window record')
        owner, first, last, limit, count, raw, graph, widths = map(scalar, node.args)
        need((first, last) not in windows, 'duplicate window')
        windows[first, last] = owner, limit, count, raw, graph, bytes.fromhex(widths)
    need(set(windows) == RANGES and set(expected_bands) == {v[0] & ~65535 for v in windows}, 'window scope')

    image = (root / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    need(digest(image) == '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd', 'image identity')
    pe = struct.unpack_from('<I', image, 60)[0]
    count_sections = struct.unpack_from('<H', image, pe + 6)[0]
    opt = struct.unpack_from('<H', image, pe + 20)[0]
    headers = pe + 24 + opt
    text, = [p for p in range(headers, headers + 40 * count_sections, 40) if image[p:p+8] == b'.text\0\0\0']
    virtual_size, rva, raw_size, offset = struct.unpack_from('<IIII', image, text + 8)
    base = struct.unpack_from('<I', image, pe + 24 + 28)[0] + rva

    def raw_at(start, end):
        need(base <= start < end <= base + min(virtual_size, raw_size), 'not a backed text span')
        return image[offset + start - base:offset + end - base]

    operand = SLOT.to_bytes(4, 'little')
    need(image.count(operand) == 3 and all(raw_at(pc, pc+6) == b'\xff\x15' + operand for pc in WATCH), 'slot census')
    indexed = root / 'runs/sho-init-913311e/export/indexed'
    listing = indexed / 'sho.text.jsonl.gz'
    index = listing.with_suffix('.gz.tsv').read_bytes()
    need(digest(index) == '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665', 'listing index')
    selectors = listing.with_suffix('.gz.widths').read_bytes()
    total_rows = 0
    expected_sites = {}
    tick_graphs = set()
    wanted = set(windows)
    with listing.open('rb') as f:
        for b in csv.DictReader(io.StringIO(index.decode('ascii')), delimiter='\t'):
            band = int(b['band_va'], 16)
            if band not in expected_bands:
                continue
            f.seek(int(b['file_offset']))
            packed = f.read(int(b['compressed_bytes']))
            need(digest(packed) == expected_bands[band], 'compressed band')
            cursor = int(b['widths_offset'])
            rows = {}
            for line in gzip.decompress(packed).splitlines(keepends=True):
                pc, size, _, ops = json.loads(line)
                n = sum(1 for _, _, inputs in ops for op in inputs if op[0] == 'space')
                rows[pc] = (line, selectors[cursor:cursor+n], size)
                if pc in WATCH:
                    tmp, sp = ['unique', 388864, 4], ['register', 16, 4]
                    need(size == 6 and selectors[cursor:cursor+n] == b'\x08' and ops == [
                        ['COPY', tmp, [['ram', SLOT, 4]]], ['INT_SUB', sp, [sp, ['const', 4, 4]]],
                        ['STORE', None, [['space', 'ram', 0], sp, ['const', pc+6, 4]]], ['CALLIND', None, [tmp]]
                    ], 'timer indirect call graph')
                    tick_graphs.add(pc)
                cursor += n
            for first, last in sorted(w for w in windows if (w[0] & ~65535) == band):
                owner, limit, count, raw, graph, widths = windows[first, last]
                sub = [(pc, *row) for pc, row in rows.items() if first <= pc <= last]
                need(len(sub) == count and sub[0][0] == first and sub[-1][0]+sub[-1][3] == limit and
                     all(pc+size == nxt[0] for (pc, _, _, size), nxt in zip(sub, sub[1:])), 'window bounds')
                need(digest(raw_at(first, limit)) == raw and digest(b''.join(r[1] for r in sub)) == graph and
                     b''.join(r[2] for r in sub) == widths, 'window raw / typed graph / selectors')
                total_rows += len(sub)
                for pc, _, _, size in sub:
                    expected_sites[hex(pc).encode()] = (hex(owner).encode(), str(size).encode())
                wanted.remove((first, last))
    need(not wanted and tick_graphs == WATCH.keys(), 'missing band or tick graph')
    sites = root / 'runs/sho-window-contracts-913311e/generated/sites.tsv'
    site_hash = hashlib.sha256()
    found_ticks = set()
    with sites.open('rb') as f:
        for row in f:
            site_hash.update(row)
            pc = row.partition(b'\t')[0]
            expected = expected_sites.pop(pc, None)
            is_tick = b'import:WINMM.dll!timeGetTime' in row
            if expected is not None or is_tick:
                address, size, ops, owner, mnemonic, kind, target, reason = row.rstrip(b'\r\n').split(b'\t')
                need(expected == (owner, size), 'owner or size mismatch in W20')
                if is_tick:
                    need((size, ops, mnemonic, kind, target, reason) ==
                         (b'6', b'4', b'CALL', b'stop', b'', b'import:WINMM.dll!timeGetTime'), 'frozen tick stop')
                    found_ticks.add(int(address, 16))
    need(site_hash.hexdigest() == '6a1b64dd4dd371c00408546589f69f739f7b305e42ba81b0273b09a074e1a8c7' and
         not expected_sites and found_ticks == WATCH.keys(), 'incomplete frozen sites')
    return {'watch': [hex(p) for p in WATCH], 'candidate': hex(TICK), 'windows': len(windows),
            'typed_rows': total_rows, 'selector_sha256': digest(selector.read_bytes())}


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('root', type=Path)
    cli.add_argument('selector', type=Path)
    args = cli.parse_args()
    print(json.dumps(check(args.root, args.selector), sort_keys=True))
