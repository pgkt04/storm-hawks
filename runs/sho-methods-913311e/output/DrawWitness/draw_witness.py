"""Data-only method-table witnesses for task/app, root render group, script-job and
WinFileSystem families. Reads PE bytes and P-Code records as literals; evaluates nothing.
python -I -B draw_witness.py [--check proposed.tsv] [--self-test]   (cwd = repository root)"""
import bisect, csv, gzip, hashlib, io, json, struct, sys
from pathlib import Path

W6 = Path('runs/sho-init-913311e')
IMAGE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
FUNCS = W6/'export/functions.tsv'
LISTING = W6/'export/indexed/sho.text.jsonl.gz'
SITES = Path('runs/sho-libraries-913311e/generated/sites.tsv')
REGS = W6/'output/BindingLoss/registrations.tsv'
PINS = {
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    FUNCS: 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3',
    LISTING: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    SITES: '32451a8d864a04ca1f88928e0bc534ee89a7d9a5da7791c8e951fba9cc0f3547',
    REGS: 'd58f9f7732384a64fb0bf167060bbe7d4a0c007de1fdc2b9932918b60416d18f'}
EXTRA = {0x8c64f8: 'root-group', 0x8a93b8: 'Finale/App-secondary', 0x8a8688: 'Finale/App-shared-base',
         0x8cabd8: 'script-job-method', 0x8cabe0: 'script-job-provider', 0x8cabe8: 'script-job-type',
         0x8a7e74: 'WinFileSystem', 0x8a7fb8: 'file-block'}
FIELDS = ['entry', 'cell', 'run_start', 'run_end', 'known', 'reason']


class Refused(Exception):
    pass


def need(ok, why):
    if not ok:
        raise Refused(why)


class Evidence:
    def __init__(self):
        raw = {p: p.read_bytes() for p in PINS}
        for p, want in PINS.items():
            need(hashlib.sha256(raw[p]).hexdigest() == want, f'pin {p}')
        self.image = b = raw[IMAGE]
        pe = struct.unpack_from('<I', b, 60)[0]
        first = pe + 24 + struct.unpack_from('<H', b, pe + 20)[0]
        base = struct.unpack_from('<I', b, pe + 52)[0]
        self.sections = {}
        for i in range(struct.unpack_from('<H', b, pe + 6)[0]):
            q = first + 40*i
            size, va, rsize, off = struct.unpack_from('<4I', b, q + 8)
            self.sections[b[q:q+8].rstrip(b'\0').decode()] = (
                base + va, min(size, rsize), off, struct.unpack_from('<I', b, q + 36)[0])
        need(self.sections['.rdata'][3] == 0x40000040, 'rdata rights')
        need(self.sections['.text'][3] == 0x60000020, 'text rights')
        self.entries, self.ranges = set(), []
        for r in csv.DictReader(io.StringIO(raw[FUNCS].decode()), delimiter='\t'):
            e = int(r['entry_va'], 16)
            self.entries.add(e)
            for part in r['inclusive_ranges'].split(';'):
                a, z = part.split('-')
                self.ranges.append((int(a, 16), int(z, 16), e))
        self.ranges.sort()
        self.lines = {}
        for l in gzip.decompress(raw[LISTING]).splitlines():
            va, size, _ = l.split(b',', 2)
            self.lines[int(va[1:])] = (int(size), l)
        self.order = sorted(self.lines)
        self.site_owner = {}
        for l in raw[SITES].decode().splitlines()[1:]:
            p = l.split('\t')
            self.site_owner[int(p[0], 16)] = p[3]
        self.regs = list(csv.DictReader(io.StringIO(raw[REGS].decode()), delimiter='\t'))
        a, n, o, _ = self.sections['.text']
        self.text = b[o:o+n]
        a, n, o, _ = self.sections['.rdata']
        self.rdata = bytearray(b[o:o+n])

    def inside(self, name, va):
        a, n, _, _ = self.sections[name]
        return a <= va < a + n

    def cell(self, va):
        off = va - self.sections['.rdata'][0]
        need(off >= 0 and not off & 3 and off + 4 <= len(self.rdata), f'cell {va:#x}')
        return struct.unpack_from('<I', self.rdata, off)[0]

    def owner(self, va):
        i = bisect.bisect(self.ranges, (va, 1 << 40, 0)) - 1
        return self.ranges[i][2] if i >= 0 and self.ranges[i][0] <= va <= self.ranges[i][1] else None

    def ops(self, va):
        return json.loads(self.lines[va][1])

    def installs(self, va):
        """Listed, owned MOV imm32-to-memory whose final four bytes and stored constant equal va."""
        out, at, key = [], self.sections['.text'][0], struct.pack('<I', va)
        i = self.text.find(key)
        while i >= 0:
            for pc in range(at + i - 7, at + i - 1):
                if pc in self.lines and pc + self.lines[pc][0] == at + i + 4 and self.owner(pc):
                    _, _, name, ops = self.ops(pc)
                    const = ['const', va, 4]
                    temps = [o[1] for o in ops if o[0] == 'COPY' and o[2][0] == const]
                    if name == 'MOV' and (any(t[0] == 'ram' for t in temps) or any(
                            o[0] == 'STORE' and (o[2][2] == const or o[2][2] in temps) for o in ops)):
                        out.append(pc)
            i = self.text.find(key, i + 1)
        return sorted(out)

    def initial_words(self, va):
        a, n, o, _ = self.sections['.data']
        return [a + i for i in range(0, n - 3, 4) if struct.unpack_from('<I', self.image, o + i)[0] == va]


def maximal(ev, va):
    a = z = va
    while ev.inside('.text', ev.cell(a - 4)):
        a -= 4
    while ev.inside('.text', ev.cell(z)):
        z += 4
    need(z > a, f'empty run {va:#x}')
    return a, z


def body(ev, entry):
    """Direct-branch reachability over listed headers. Conditions are not interpreted."""
    seen, todo, exits, tails = set(), [entry], [], []
    while todo:
        pc = todo.pop()
        if pc in seen:
            continue
        need(pc in ev.lines, f'unlisted continuation {pc:#x}')
        need(ev.owner(pc) is None, f'runs into owner {pc:#x}')
        seen.add(pc)
        size, _, ops = ev.ops(pc)[1:]
        flow = True
        for o in ops:
            if o[0] in ('BRANCH', 'CBRANCH') and o[2][0][0] == 'ram':
                to = o[2][0][1]
                if ev.owner(to) is not None:
                    tails.append([hex(pc), hex(to)])
                    need(to in ev.entries, f'branch into owner interior {to:#x}')
                elif to != pc:
                    todo.append(to)
                flow &= o[0] == 'CBRANCH'
            elif o[0] in ('RETURN', 'BRANCHIND'):
                exits.append([hex(pc), o[0]])
                flow = False
        if flow:
            todo.append(pc + size)
    parts = []
    for pc in sorted(seen):
        if parts and parts[-1][1] > pc:
            raise Refused(f'overlap {pc:#x}')
        if parts and parts[-1][1] == pc:
            parts[-1][1] = pc + ev.lines[pc][0]
        else:
            parts.append([pc, pc + ev.lines[pc][0]])
    return seen, [[hex(a), hex(z)] for a, z in parts], sorted(exits), sorted(tails)


def boundary(ev, entry):
    """Last listed instruction before entry must be terminal and only CC may lie between."""
    pv = ev.order[bisect.bisect_left(ev.order, entry) - 1]
    end = pv + ev.lines[pv][0]
    off = ev.sections['.text'][0]
    gap = ev.text[end-off:entry-off]
    need(end <= entry and gap == b'\xcc'*len(gap), f'boundary {entry:#x}')
    ops = ev.ops(pv)[3]
    need(ops and ops[-1][0] in ('RETURN', 'BRANCH', 'BRANCHIND'), f'fallthrough into {entry:#x}')
    return {'previous': hex(pv), 'padding': len(gap)}


def derive(ev):
    tables = dict(EXTRA)
    for r in ev.regs:
        va = int(r['vtable_ro'], 16)
        need(ev.cell(va) == int(r['slot_value'], 16), f'registration slot 0 {va:#x}')
        tables[va] = r['task']
    found, receipt = {}, {'tables': [], 'entries': {}, 'grants': []}
    for start in sorted(tables):
        lo, hi = maximal(ev, start)
        sources = {c: (ev.installs(c), ev.initial_words(c)) for c in range(lo, hi, 4)}
        starts = [c for c in sources if any(sources[c])]
        need(sources[start][0], f'no install {start:#x}')
        end = min([c for c in starts if c > start] + [hi])
        slots = [(c, ev.cell(c)) for c in range(start, end, 4)]
        known = sum(t in ev.entries for _, t in slots)
        receipt['tables'].append({
            'name': tables[start], 'start': hex(start), 'end': hex(end), 'known': known,
            'maximal_run': [hex(lo), hex(hi)], 'start_conflict': lo != start,
            'all_witnessed_starts': [hex(c) for c in starts],
            'installs': [[hex(p), hex(ev.owner(p))] for p in sources[start][0]],
            'initial_rw_words': [hex(p) for p in sources[start][1]],
            'slots': [[hex(c), hex(t), 'entry' if t in ev.entries else 'missing'] for c, t in slots]})
        for c, t in slots:
            if t in ev.entries:
                continue
            need(ev.owner(t) is None, f'method inside another owner {t:#x}')
            found.setdefault(t, []).append((c, start, end, known, tables[start]))
    proposed, undecoded, used = [], [], {}
    for t, cells in sorted(found.items()):
        # First cell whose table has an owned method; otherwise first cell.
        c, start, end, known, name = min(cells, key=lambda x: (not x[3], x[0]))
        need(known or t not in ev.lines, f'no owned method {start:#x}')
        info = {'cells': [hex(x[0]) for x in cells], **boundary(ev, t)}
        listed = t in ev.lines
        if listed:
            need(ev.site_owner.get(t) == '', f'W10 already owns {t:#x}')
            seen, parts, exits, tails = body(ev, t)
            for pc in seen:
                need(used.setdefault(pc, t) == t, f'shared body {pc:#x}')
            info.update(components=parts, exits=exits, owned_tail_targets=tails)
        receipt['entries'][hex(t)] = info
        row = dict(entry=hex(t), cell=hex(c), run_start=hex(start), run_end=hex(end), known=str(known),
                   reason=f'{name}+{c-start:x}:mov-installed-table' + ('' if listed else ':undecoded-entry'))
        (proposed if listed else undecoded).append(row)
    return proposed, undecoded, receipt


def tsv(rows):
    return '\t'.join(FIELDS) + '\n' + ''.join('\t'.join(r[f] for f in FIELDS) + '\n' for r in rows)


def self_test(ev, good):
    checks = 0
    base = ev.sections['.rdata'][0]
    def refused(cell, value):
        nonlocal checks
        old = bytes(ev.rdata[cell-base:cell-base+4])
        ev.rdata[cell-base:cell-base+4] = struct.pack('<I', value)
        try:
            derive(ev)
        except Refused:
            checks += 1
        else:
            raise SystemExit(f'accepted {cell:#x}={value:#x}')
        finally:
            ev.rdata[cell-base:cell-base+4] = old
    refused(0x8c6504, 0x621c41)   # inside an instruction
    refused(0x8c6504, 0x621c62)   # listed start, previous instruction falls through
    refused(0x8c6504, 0x621c01)   # interior of an existing owner
    refused(0x8b2038, 0x496a50)   # disagrees with registration evidence
    old = ev.cell(0x8c6504)
    ev.rdata[0x8c6504-base:0x8c6504-base+4] = bytes(4)   # truncated run loses the row
    need('0x621c40' not in {r['entry'] for r in derive(ev)[0]}, 'missing cell still proposed')
    ev.rdata[0x8c6504-base:0x8c6504-base+4] = struct.pack('<I', old)
    checks += 1
    ev.entries.add(0x621c40)      # an existing entry is never proposed again
    need('0x621c40' not in {r['entry'] for r in derive(ev)[0]}, 'existing entry proposed')
    ev.entries.remove(0x621c40)
    checks += 1
    need(tsv(derive(ev)[0]) == good, 'not restored')
    return checks


if __name__ == '__main__':
    ev = Evidence()
    rows, undecoded, receipt = derive(ev)
    good = tsv(rows)
    here = Path(__file__).parent
    if '--check' in sys.argv:
        need(Path(sys.argv[sys.argv.index('--check') + 1]).read_bytes() == good.encode(), 'TSV differs')
        print('match', len(rows))
    elif '--self-test' in sys.argv:
        print('mutations refused or dropped:', self_test(ev, good))
    else:
        (here/'proposed.tsv').write_bytes(good.encode())
        (here/'undecoded.tsv').write_bytes(tsv(undecoded).encode())
        (here/'receipt.json').write_bytes((json.dumps(receipt, indent=1) + '\n').encode())
        print(len(receipt['tables']), 'tables', len(rows), 'proposed', len(undecoded), 'undecoded')
