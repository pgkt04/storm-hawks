"""Independent inert W6 receipt. Optionally check only this scope in a later generated ledger.
Run from repo root. Does not import the generator or execute an input.
"""
import argparse
import csv
import gzip
import hashlib
import json
from pathlib import Path
import struct
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import path_scope as scope

W6 = Path('runs/sho-init-913311e')
PE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
IR = W6 / 'export/indexed/sho.text.jsonl.gz'
FUNCS = W6 / 'export/functions.tsv'
SITES = W6 / 'generated/sites.tsv'
POLICY = Path('tools/offline/checkpoints.tsv')
PINS = {
    PE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    IR: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    FUNCS: 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3',
    SITES: 'be33506f6d394e3ffdaecf958d3ffe174bc66e99c4ae833b3432c3c345191c20',
    POLICY: '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc',
}


def require(ok, message):
    if not ok:
        raise ValueError(message)


def digest(path):
    with path.open('rb') as f:
        return hashlib.file_digest(f, 'sha256').hexdigest()


def records(path):
    with path.open(encoding='utf-8', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')


def pe_imports(img):
    def string(rva):
        return img[rva:img.index(0, rva)].decode('ascii')
    pe, = struct.unpack_from('<I', img, 60)
    require(img[pe:pe+4] == b'PE\0\0', 'PE header')
    opt = pe + 24
    base, = struct.unpack_from('<I', img, opt + 28)
    require(base == scope.BASE, 'image base')
    section = opt + struct.unpack_from('<H', img, pe + 20)[0]
    sections = {}
    for i in range(struct.unpack_from('<H', img, pe + 6)[0]):
        name, _, rva, size, raw = struct.unpack_from('<8s4I', img, section + i*40)
        if name.rstrip(b'\0') in (b'.text', b'.rdata'):
            require(rva == raw, 'non-identity .text/.rdata')
            sections[name.rstrip(b'\0')] = (raw, raw+size)
    p, = struct.unpack_from('<I', img, opt + 104)
    names = {}
    while True:
        lookup, _, _, library, iat = struct.unpack_from('<5I', img, p)
        if not iat:
            return names, sections[b'.text']
        p += 20
        i = 0
        while (sym := struct.unpack_from('<I', img, (lookup or iat) + i)[0]):
            if not sym & 0x80000000:
                names[base+iat+i] = string(library) + '!' + string(sym+2)
            i += 4


def reviewed_bodies():
    entries = {int(r['entry_va'], 16): r for r in records(FUNCS)}
    denied = {int(r['primary_va'], 16) for r in records(POLICY)
              if r['image'] == 'sho' and r['if_presented'] in ('gated', 'unsupported')}
    owners = {}
    for owner, (spans, _) in scope.BODIES.items():
        r = entries[owner]
        extents = [(int(a, 16), int(b, 16)+1) for a, b in (s.split('-') for s in r['inclusive_ranges'].split(';'))]
        require(extents == spans and r['thunk'] == '0', f'layout {owner:x}')
        for lo, hi in spans:
            for pc in range(lo, hi):
                require(pc not in denied and pc not in owners, f'overlap or checkpoint {pc:x}')
                owners[pc] = owner
    bodies = {owner: {} for owner in scope.BODIES}
    with gzip.open(IR) as src:
        end = max(owners)
        for line in src:
            pc = int(line[1:line.index(b',')])
            if pc > end:
                break
            if pc in owners:
                bodies[owners[pc]][pc] = json.loads(line)
    for owner, rows in bodies.items():
        require(scope._body_ok(owner, list(rows.values())), f'IR {owner:x}')
    return bodies


def focus(path, pcs):
    # Read only scoped rows from the tabular ledger. Look independently for
    # additional callers, even if not among the recorded PCs.
    selected = {hex(pc).encode() for pc in pcs}
    targets = tuple(b'\t' + hex(u.owner).encode() + b'\t' + end
                    for u in scope.USES.values() for end in (b'\n', b'\r\n'))
    hits = {}
    callers = set()
    with path.open('rb') as f:
        require(f.readline().split() == b'va size ops owner mnemonic kind target reason'.split(), 'sites schema')
        for line in f:
            key = line[:8]  # W6 and generated use hex(va), all in the 6-digit text range
            if key not in selected and not line.endswith(targets):
                continue
            pc, size, ops, owner, form, kind, target, why = line.rstrip(b'\r\n').decode('ascii').split('\t')
            if kind in ('call', 'branch') and target in ('0x403570', '0x404190') and owner != target:
                require(kind == 'call', 'unexpected tail entry')
                callers.add((int(owner, 16), int(pc, 16), int(target, 16)))
            if key in selected:
                require(pc not in hits, f'duplicate {pc}')
                hits[pc] = [size, ops, owner, form, kind, target, why]
    expected = {(parent, pc, u.owner) for u in scope.USES.values() for parent, pc in u.callers}
    require(callers == expected, 'changed direct callers')
    return hits


def audit(generated):
    for src, sha in PINS.items():
        require(digest(src) == sha, f'input digest: {src}')
    img = PE.read_bytes()
    imports, (lo, hi) = pe_imports(img)
    bodies = reviewed_bodies()
    approved = frozenset(u.pc for u in scope.USES.values() if scope._eligible(u, img, bodies, imports))
    require(approved == scope.USES.keys(), 'missing static proof')
    receipt = scope._Checked(img, approved)
    for pc in approved:
        u = scope.USES[pc]
        require(scope.match(receipt, tuple(bodies[u.owner][pc]), u.owner, img) == u.service, f'matcher {pc:x}')
    slots = (0x8a4838, 0x8a4100, 0x8a4688)
    raw = {}
    for slot in slots:
        pos = lo
        while (pos := img.find(struct.pack('<I', slot), pos, hi)) >= 0:
            require(img[pos-2:pos] in (b'\xff\x15', b'\x8b\x1d'), 'unexpected slot operand')
            raw[scope.BASE + pos - 2] = slot
            pos += 4
    # Extra dependent boundaries that must not be implicitly licensed by a matcher.
    pcs = set(raw) | {0x40372d, 0x40374e, 0x4037b0, 0x4037c8, 0x40423f, 0x404827, 0x723521,
                      0x79e2ae, 0x7a1cb0, 0x6e9382, 0x6e93c5, 0x6e9402}
    original = focus(SITES, pcs)
    require(set(map(hex, pcs)) - original.keys() == {'0x79f91c'}, 'unlisted slots')
    for pc, row in original.items():
        require(row[4] == 'stop', f'baseline {pc}')
    observed = []
    for pc, slot in sorted(raw.items()):
        row = original.get(hex(pc))
        item = dict(pc=hex(pc), slot=hex(slot), symbol=imports[slot], owner=row[2] if row else None,
                    form=row[3] if row else 'gap', service=scope.USES[pc].service if pc in approved else None)
        if row:
            require(row[6].split(':', 1)[1] == imports[slot], f'wrong scope {pc:x}')
        if slot == 0x8a4688 and row and row[3] == 'CALL':
            i = pc - scope.BASE
            require(img[i-5] == 0x68, 'expected direct key')
            key = int.from_bytes(img[i-4:i], 'little')
            pos = key - scope.BASE
            item['key_va'] = hex(key)
            item['key'] = img[pos:img.index(0, pos)].decode('ascii')
        observed.append(item)
    report = dict(inputs={p.as_posix(): sha for p, sha in PINS.items()},
                  bodies={hex(k): dict(instructions=len(v), rows_sha256=scope.BODIES[k][1]) for k, v in bodies.items()},
                  incoming=[dict(owner=hex(parent), call=hex(pc), target=hex(u.owner), resume=hex(pc+5))
                            for u in scope.USES.values() for parent, pc in u.callers], references=observed,
                  baseline='W6: all listed scope references are stops; service fields are conditional static results only')
    if generated:
        proposed = focus(generated / 'sites.tsv', pcs)
        for pc in approved:
            original[hex(pc)][4:] = ['service', '', '']
        require(proposed == original, 'unexpected path, environment or consumer site')
        expected = [(hex(pc), scope.USES[pc].service, imports[scope.USES[pc].slot]) for pc in sorted(approved)]
        actual = [(r['va'], r['service'], r['import']) for r in records(generated / 'services.tsv')
                  if int(r['va'], 16) in pcs or r['service'] in {u.service for u in scope.USES.values()}
                  or r['import'] in {imports[s] for s in slots}]
        require(actual == expected, 'unexpected scoped local services')
        report['checked_generated'] = {s: digest(generated / s) for s in ('sites.tsv', 'services.tsv')}
    return report


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--generated', type=Path, help='later generated directory to verify')
    print(json.dumps(audit(parser.parse_args().generated), indent=2))
