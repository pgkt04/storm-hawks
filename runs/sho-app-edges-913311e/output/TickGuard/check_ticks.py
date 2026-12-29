"""Static W6/W17/W20 timer readback and negative controls. No input code is run."""
import argparse
import csv
import gzip
from hashlib import sha256
import json
from pathlib import Path
import re
import struct
import sys

# Only our own static predicate, never modules from the inspected tree.
sys.path.insert(0, str(Path(__file__).resolve().parent))
import tick_calls as tick


CLIENT = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUNCTIONS = '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc'
SITES = '6a1b64dd4dd371c00408546589f69f739f7b305e42ba81b0273b09a074e1a8c7'
INDEX = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
# pc: owner, slot, global selector position, candidate (None = still forbidden)
USES = {
    0x4015e8: (0x4014b0, 0x8a48d8, 295, 'period_begin'),
    0x4016c4: (0x4014b0, 0x8a48dc, 333, 'period_end'),
    0x420518: (0x420510, 0x8a48e0, 26368, None),
    0x42b3c5: (0x42b310, 0x8a48d8, 35573, 'period_begin'),
    0x42b3cb: (0x42b310, 0x8a48e0, 35574, 'time_get'),
    0x42f327: (0x42f170, 0x8a48e0, 38785, None),
}
SYMBOLS = {0x8a48d8: 'WINMM.dll!timeBeginPeriod', 0x8a48dc: 'WINMM.dll!timeEndPeriod',
           0x8a48e0: 'WINMM.dll!timeGetTime'}


def need(ok, detail):
    if not ok:
        raise ValueError(detail)


def pinned(path, digest):
    data = path.read_bytes()
    need(sha256(data).hexdigest() == digest, str(path))
    return data


def imports(image):
    # The relevant sections of this pinned PE32 image have equal RVA and file offsets.
    opt = struct.unpack_from('<I', image, 60)[0] + 24
    need(struct.unpack_from('<H', image, opt)[0] == 0x10b and
         struct.unpack_from('<I', image, opt + 28)[0] == 0x400000, 'PE32 base')
    root, size = struct.unpack_from('<II', image, opt + 104)
    found = {}
    for at in range(root, root + size, 20):
        lookup, stamp, _, mod, table = struct.unpack_from('<5I', image, at)
        if not lookup:
            break
        if image[mod:image.index(0, mod)] != b'WINMM.dll':
            continue
        need(not found and not stamp, 'duplicate or bound WINMM')
        for i in range(0, 16, 4):
            name, = struct.unpack_from('<I', image, lookup + i)
            need(struct.unpack_from('<I', image, table + i) == (name,), 'IAT mismatch')
            if i == 12:
                need(name == 0, 'extra WINMM import')
                break
            slot = table + i + 0x400000
            found[slot] = 'WINMM.dll!' + image[name + 2:image.index(0, name + 2)].decode('ascii')
            raw = struct.pack('<I', slot)
            hits = {m.start() + 0x400000 - 2 for m in re.finditer(re.escape(raw), image)}
            need(hits == {pc for pc, item in USES.items() if item[1] == slot} and all(
                image.startswith(b'\xff\x15' + raw, pc - 0x400000) for pc in hits), 'operand census')
    need(found == SYMBOLS, 'wrong WINMM descriptor')
    return found


class Layout:
    def __init__(self, data):
        self.spans = []
        self.thunks = set()
        owners = {w.owner for w in tick.WINDOWS}
        for r in csv.DictReader(data.decode('utf-8').splitlines(), delimiter='\t'):
            owner = int(r['entry_va'], 16)
            if owner not in owners:
                continue
            if r['thunk'] != '0':
                self.thunks.add(owner)
            for span in r['inclusive_ranges'].split(';'):
                start, last = span.split('-')
                self.spans.append((int(start, 16), int(last, 16), owner))

    def owner(self, pc):
        return next((o for first, last, o in self.spans if first <= pc <= last), 0)


def window(w, data, widths, origin):
    begin = data.index(f'\n[{w.first},'.encode()) + 1
    end = data.index(b'\n', data.index(f'\n[{w.last},'.encode(), begin - 1) + 1) + 1
    need(sha256(memoryview(data)[begin:end]).hexdigest() == w.graph and data.count(b'\n', begin, end) == w.count,
         f'IR at {w.first:#x}')
    start = origin + data.count(b'["space",', 0, begin)
    need(widths[start:start + data.count(b'["space",', begin, end)] == bytes.fromhex(w.selectors),
         f'selectors at {w.first:#x}')


def listing(export):
    path = export / 'indexed/sho.text.jsonl.gz'
    index = pinned(path.with_suffix('.gz.tsv'), INDEX)
    widths = pinned(path.with_suffix('.gz.widths'), WIDTHS)
    rows, checked = {}, set()
    with path.open('rb') as src:
        for r in csv.DictReader(index.decode('ascii').splitlines(), delimiter='\t'):
            band = int(r['band_va'], 16)
            if band not in tick.BANDS:
                continue
            src.seek(int(r['file_offset']))
            packed = src.read(int(r['compressed_bytes']))
            need(sha256(packed).hexdigest() == tick.BANDS[band], f'band {band:#x}')
            data = gzip.decompress(packed)
            origin = int(r['widths_offset'])
            for w in tick.WINDOWS:
                if w.first & ~65535 == band:
                    window(w, data, widths, origin)
                    checked.add(w)
            for pc, (_, slot, selector, _) in USES.items():
                if pc & ~65535 != band:
                    continue
                begin = data.index(f'\n[{pc},'.encode()) + 1
                line = data[begin:data.index(b'\n', begin)]
                need(origin + data.count(b'["space",', 0, begin) == selector and widths[selector] == 8 and
                     line.count(b'["space",') == 1, f'CALL selector {pc:#x}')
                tmp, sp = ['unique', 388864, 4], ['register', 16, 4]
                rows[pc] = json.loads(line)
                need(rows[pc] == [pc, 6, 'CALL', [
                    ['COPY', tmp, [['ram', slot, 4]]], ['INT_SUB', sp, [sp, ['const', 4, 4]]],
                    ['STORE', None, [['space', 'ram', 0], sp, ['const', pc + 6, 4]]],
                    ['CALLIND', None, [tmp]]]], f'CALL IR {pc:#x}')
    need(checked == set(tick.WINDOWS) and rows.keys() == USES.keys(), 'incomplete typed readback')
    return rows


def readback(generated, candidate):
    data = (generated / 'sites.tsv').read_bytes() if candidate else pinned(generated / 'sites.tsv', SITES)
    claims = []
    for pc, (owner, slot, _, service) in USES.items():
        if not candidate:
            service = None
        if service:
            claims.append(f'{pc:#x}\t{service}\t{SYMBOLS[slot]}')
        state = 'service\t\t' if service else 'stop\t\timport:' + SYMBOLS[slot]
        token = f'\n{pc:#x}\t6\t4\t{owner:#x}\tCALL\t{state}\n{pc+6:#x}\t'.encode()
        need(data.count(token) == 1, f'site {pc:#x}')
    listed = (generated / 'services.tsv').read_text('ascii').splitlines()
    need([r for r in listed if 'WINMM.dll!' in r or r.split('\t')[1] in ('time_get', 'period_begin', 'period_end')]
         == claims, 'service ledger')
    return claims


def controls(rows, image, layout):
    from copy import deepcopy
    failures = []

    def refuse(label, row=rows[tick.TICK], owner=tick.CONFIG, widths=b'\x08', grants=tick.CALLS, raw=image):
        need(tick.match(grants, row, owner, raw, layout, widths) is None, 'accepted ' + label)
        failures.append(label)

    for pc in USES.keys() - {tick.TICK}:
        owner, slot, _, _ = USES[pc]
        fake = tick.Use(owner, slot, SYMBOLS[slot], tick.SERVICE)
        refuse(f'forged grant {pc:#x}', rows[pc], owner, grants={pc: fake})
    for bits in (b'', b'\x04', b'\x08\x08'):
        refuse('selector ' + bits.hex(), widths=bits)
    refuse('owner', owner=0x42f170)
    refuse('absent grant', grants={})
    for label, path, change in (
        ('length', (1,), 5), ('form', (2,), 'JMP'), ('slot', (3, 0, 2, 0, 1), 0x8a48d8),
        ('return width', (3, 2, 2, 2, 2), 2), ('return PC', (3, 2, 2, 2, 1), tick.TICK + 5),
        ('store destination', (3, 2, 2, 1, 1), 20), ('stack adjustment', (3, 1, 2, 1, 1), 8),
        ('selector name', (3, 2, 2, 0, 1), 'register'), ('target tag', (3, 3, 2, 0, 1), 388865),
    ):
        row = deepcopy(rows[tick.TICK])
        dest = row
        for key in path[:-1]:
            dest = dest[key]
        dest[path[-1]] = change
        refuse(label, row)
    altered = bytearray(image)
    altered[tick.TICK - tick.BASE + 1] = 0x25
    refuse('not FF15', raw=altered)
    for label, raw, symbols, denied in (
        ('raw mismatch', altered, SYMBOLS, {}), ('duplicate import', image, SYMBOLS | {0: tick.IMPORT}, {}),
        ('policy at predecessor', image, SYMBOLS, {0x42b3c5}), ('policy at resume', image, SYMBOLS, {0x42b3d1}),
    ):
        try:
            tick.validate(raw, layout, symbols, denied)
        except ValueError:
            failures.append(label)
        else:
            raise ValueError('accepted ' + label)
    return failures


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--root', type=Path, required=True)
    cli.add_argument('--generated', type=Path, help='also check a W21 candidate sites and services ledger')
    cli.add_argument('--controls', action='store_true')
    args = cli.parse_args()
    runs = args.root / 'runs'
    image = pinned(args.root / 'Storm Hawks Sky Race/dev/game/sho.exe', CLIENT)
    symbols = imports(image)
    layout = Layout(pinned(runs / 'sho-shutdown-913311e/export/functions.tsv', FUNCTIONS))
    rows = listing(runs / 'sho-init-913311e/export')
    tick.validate(image, layout, symbols, {})
    granted = {hex(pc): name for pc, row in rows.items()
               if (name := tick.match(tick.CALLS, row, layout.owner(pc), image, layout, b'\x08'))}
    need(granted == {'0x42b3cb': 'time_get'}, 'admission differs')
    readback(runs / 'sho-window-contracts-913311e/generated', False)
    report = {'w20_timer_stops': list(map(hex, USES)), 'candidate_ticks': granted,
              'scope': 'Static bytes, typed graphs, selectors and ledgers only; no runtime admission.'}
    if args.generated:
        report['candidate_bindings'] = readback(args.generated, True)
    if args.controls:
        report['rejected'] = controls(rows, image, layout)
    print(json.dumps(report, indent=2))


if __name__ == '__main__':
    main()
