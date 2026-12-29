"""Join pinned static checkpoint sites to W0/W1 entry records and outgoing p-code flow sites.

Static records only. A joined row is an address relation, never evidence that code ran.
Exit: 0 every site joined; 2 some site missing or refused; 3 inputs rejected.
"""
import argparse
from bisect import bisect_right
from collections import Counter
import csv
import gzip
import hashlib
import io
import json
from pathlib import Path
import sys

W0, W1, W2 = (f'runs/sho-wave{i}-913311e/' for i in range(3))
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
IMAGE_BASE = 0x400000
PINS = {
    'image': ('Storm Hawks Sky Race/dev/game/sho.exe', IMAGE),
    'checkpoints': (W2 + 'checks/checkpoints.json', '6585c20990c1c224c06c89621ff6d78a1808b8bbf652361d57ac65657a8ab95c'),
    'w0': (W0 + 'output/client-functions.tsv', 'fd7169dc8e9902630a3d7d3ed33da440c6f628df919a948af23188f9ee600247'),
    'seeds': (W2 + 'derived/coverage/seeds.tsv', '8a9cf16af0b4cf90f8099cfc6e174ede3cd4c9c02d031c752fa35143c4149b17'),
    'intervals': (W2 + 'derived/coverage/intervals.tsv', '010bec3980d1cb3edcb82ef3956c5daa810c8db6409f4ef8110b2d789376bfd9'),
    'cuts': (W2 + 'derived/coverage/cut_ranges.tsv', '9b77a6d38e37c6da3a35ef78872590da17073ef361ac37c815a724be16fd8274'),
    'flow': (W2 + 'derived/inventory/flow_sites.tsv', 'c4f0da79a1814197a2224a348fd77029eadcf0bdf5f93788acbf1d8205b4d9fa'),
    'flow_summary': (W2 + 'derived/inventory/flow_summary.json', '2034f388ac50d95c70b5a5e4d74b3f7da2633c5135da8c83df5e7f136523424a'),
    'listing': (W2 + 'export/indexed/sho.text.jsonl.gz', '0c49d45d7390f0e7cb23a27847d9bd357ef7356431198942fcc2793d4ab67e25'),
    'listing_index': (W2 + 'export/indexed/sho.text.jsonl.gz.tsv', 'e67ed05ebcf10401947f182d124742ed2eea35f354efc675187170f2c75f98e2'),
    'listing_manifest': (W2 + 'export/indexed/index.json', 'f9aec5b35762ab570e15903fab4ac58375fca4e2dbf4ed4363b6c91bde09ecf9'),
}
SITE_COLS = ('site', 'disposition', 'reasons', 'roles', 'bytes', 'instruction', 'owner_kind', 'owner_entry',
             'owner_fragment', 'owner_w1_status', 'w1_exact', 'listing', 'flow_relation', 'flow_site', 'steps',
             'flow_lines', 'flow_ops', 'target_state', 'targets', 'pinned_edge', 'gap_label', 'gap_range', 'cut_entry_hint')
CHECK_COLS = ('primary', 'id', 'phase', 'if_presented', 'primary_disposition', 'evidence_joined', 'evidence_missing',
              'evidence_refused', 'owner_entries', 'not_joined')
ENTRY_COLS = ('owner_kind', 'owner_entry', 'ranges', 'w1_status', 'w1_sources', 'sites', 'range_bytes', 'listed_bytes', 'flow_state',
              'flow_rows', 'flow_ops')
FLOW_COLS = ('owner_entry', 'flow_line', 'site_va', 'op_index', 'insn', 'op', 'operand', 'target_class', 'target_va',
             'target_backing', 'target_w0', 'target_w0_relation', 'false_successor', 'false_backing', 'pinned_site')


class Refused(ValueError):
    pass


def tsv_rows(text):
    return csv.DictReader(io.StringIO(text), delimiter='\t')


def spans(items):
    """Sorted half-open (lo, hi, entry) rows; overlap would make ownership a choice."""
    items = sorted(items)
    for lo, hi, entry in items:
        if not 0 <= lo < hi <= 1 << 32:
            raise Refused(f'bad range {lo:x}-{hi:x} of {entry}')
    for a, b in zip(items, items[1:]):
        if a[1] > b[0]:
            raise Refused(f'overlapping ranges {a[2]} and {b[2]} at {b[0]:x}')
    return items


def find(table, va):
    i = bisect_right(table, (va, 1 << 33)) - 1
    return table[i] if i >= 0 and va < table[i][1] else None


def w0_ranges(text):
    out, seen = [], set()
    for r in tsv_rows(text):
        entry = int(r['entry_va'], 16)
        if entry in seen:
            raise Refused(f'duplicate W0 entry {entry:x}')
        seen.add(entry)
        for part in r['inclusive_ranges'].split(';'):
            lo, hi = part.split('-')
            out.append((int(lo, 16), int(hi, 16) + 1, entry))
    return spans(out)


def seed_table(text):
    out = {}
    for r in tsv_rows(text):
        va = int(r['va'], 16)
        if va in out:
            raise Refused(f'duplicate W1 seed {va:x}')
        out[va] = (r['status'], int(r['w1_size'] or 0), r['sources'])
    return out


def interval_table(text):
    return spans((int(r['lo'], 16), int(r['hi_exclusive'], 16), r['label']) for r in tsv_rows(text))


def cut_table(text):
    return spans((int(r['gap_lo'], 16), int(r['gap_hi_exclusive'], 16), int(r['w0_entry'], 16)) for r in tsv_rows(text))


class Join:
    """`row(va)` gives (size, ops) for a listed instruction start; `flows[va]` its (line, record) rows."""

    def __init__(self, w0, seeds, intervals, cuts, flows, row):
        self.w0, self.seeds, self.intervals, self.cuts, self.flows, self.row = w0, seeds, intervals, cuts, flows, row
        self.w1 = spans((va, va + size, va) for va, (status, size, _) in seeds.items() if status == 'span_proven')
        self.unproven = sorted((va, va + size) for va, (status, size, _) in seeds.items() if status == 'extent_unproven')

    def owner(self, va):
        """(kind, entry, lo, hi, reason)"""
        a, b = find(self.w0, va), find(self.w1, va)
        if a and b:
            return '-', None, None, None, 'refused:w0_and_w1_both_contain_site'
        if a or b:
            lo, hi, entry = a or b
            return ('w0' if a else 'w1'), entry, lo, hi, None
        if any(lo <= va < hi for lo, hi in self.unproven):
            return '-', None, None, None, 'refused:w1_extent_unproven'
        return '-', None, None, None, 'missing:no_containing_entry_record'

    def outgoing(self, va, limit):
        """First flow-bearing row at or after va through byte-contiguous rows below limit."""
        steps = 0
        while va < limit:
            if va in self.flows:
                return va, steps, None
            row = self.row(va)
            if row is None:
                return None, steps, f'missing:listing_gap_before_flow_at_{va:08x}'
            va, steps = va + row[0], steps + 1
        return None, steps, f'missing:no_flow_before_range_end_{limit:08x}'

    def site(self, key, info, roles):
        out = dict.fromkeys(SITE_COLS, '-')
        out.update(site=key, roles=','.join(roles), bytes=info['bytes'], instruction=info['instruction'])
        image, va = key.split(':')
        va = int(va, 16)
        if image != 'sho':
            # Numeric VAs in other namespaces are never looked up in client tables.
            out.update(disposition='refused', reasons='refused:other_image_namespace')
            return out
        reasons = []
        kind, entry, lo, hi, why = self.owner(va)
        if why:
            reasons.append(why)
        else:
            seed = self.seeds.get(entry)
            out.update(owner_kind=kind, owner_entry=f'{entry:08x}', owner_fragment=f'{lo:08x}-{hi:08x}',
                       owner_w1_status=seed[0] if seed else 'no_w1_record')
        out['w1_exact'] = self.seeds[va][0] if va in self.seeds else '-'
        gap = None if kind != '-' else find(self.intervals, va)
        if gap:
            cut = find(self.cuts, va)
            out.update(gap_label=gap[2], gap_range=f'{gap[0]:08x}-{gap[1]:08x}',
                       cut_entry_hint=f'{cut[2]:08x}' if cut else '-')
        row = self.row(va)
        if row is None:
            out['listing'] = 'not_listed'
            reasons.append('missing:instruction_not_listed')
            out['flow_relation'] = 'unavailable'
        elif row[0] != len(bytes.fromhex(info['bytes'])):
            out['listing'] = 'length_conflict'
            reasons.append('refused:listing_length_conflict')
            out['flow_relation'] = 'unavailable'
        else:
            out['listing'] = 'listed_start'
            limit = hi if kind != '-' else gap[1] if gap else va + row[0]
            at, steps, why = self.outgoing(va, limit)
            out['steps'] = steps
            if why:
                reasons.append(why)
                out['flow_relation'] = 'unavailable'
            else:
                self.describe(out, va, at, info, row, reasons)
        out['reasons'] = ';'.join(reasons) or '-'
        out['disposition'] = 'refused' if any(r.startswith('refused') for r in reasons) else 'missing' if reasons else 'joined'
        return out

    def listed_bytes(self, lo, hi):
        total = 0
        while lo < hi:
            row = self.row(lo)
            size = row[0] if row else 0
            total += size
            lo += size or 1
        return total

    def describe(self, out, va, at, info, row, reasons):
        rows = self.flows[at]
        out.update(flow_relation='exact' if at == va else 'next_contiguous', flow_site=f'{at:08x}',
                   flow_lines=','.join(str(n) for n, _ in rows),
                   flow_ops=','.join(f"{r['op_index']}:{r['op']}" for _, r in rows))
        direct = [r['target_va'] for _, r in rows if r['target_class'] == 'direct-ram']
        others = {r['target_class'] for _, r in rows} - {'direct-ram'}
        out['targets'] = ','.join(direct) or '-'
        out['target_state'] = '+'.join(sorted(others | ({'direct-ram'} if direct else set())))
        pinned = info.get('direct_target_va')
        if at != va and (pinned or 'slot_va' in info):
            reasons.append('refused:pinned_transfer_has_no_flow_row')
        elif pinned:
            ok = f'{int(pinned, 16):08x}' in direct
            out['pinned_edge'] = 'direct_agrees' if ok else 'direct_conflicts'
            if not ok:
                reasons.append('refused:pinned_target_conflict')
        elif 'slot_va' in info:
            slot = ['ram', int(info['slot_va'], 16), 4]
            ok = any(slot in inputs for _, _, inputs in row[1])
            # Naming the slot read does not resolve the callee.
            out['pinned_edge'] = 'slot_read_agrees' if ok else 'slot_read_conflicts'
            if not ok:
                reasons.append('refused:pinned_slot_conflict')


class Bands:
    """Decode only the 64 KiB listing bands that a site needs."""

    def __init__(self, blob, index_text, digests):
        self.blob, self.digests, self.cache = blob, digests, {}
        self.index = {int(r['band_va'], 16): (int(r['file_offset']), int(r['compressed_bytes']), int(r['instructions']))
                      for r in tsv_rows(index_text)}

    def __call__(self, va):
        base = va & ~0xffff
        if base not in self.index:
            return None
        if base not in self.cache:
            at, size, count = self.index[base]
            member = self.blob[at:at + size]
            if hashlib.sha256(member).hexdigest() != self.digests[f'0x{base:08x}']:
                raise Refused(f'band digest mismatch {base:x}')
            lines = gzip.decompress(member).splitlines()
            rows = {int(line[1:line.index(b',')]): line for line in lines}
            if len(rows) != count or len(lines) != count:
                raise Refused(f'band row count mismatch {base:x}')
            self.cache[base] = rows
        line = self.cache[base].get(va)
        if line is None:
            return None
        _, size, _, ops = json.loads(line)
        return size, ops


def verify_bytes(image, ledger):
    for key, info in ledger['instructions'].items():
        kind, va = key.split(':')
        if kind == 'sho':
            at = int(va, 16) - IMAGE_BASE
            raw = bytes.fromhex(info['bytes'])
            if int(info['file_offset'], 16) != at or image[at:at + len(raw)] != raw:
                raise Refused(f'checkpoint bytes differ from image at {key}')


def verify_seeds(root, hashes, seeds, used):
    """Every W1 record used must still be a successful result in the raw W1 responses, at the same size."""
    found = {}
    for name, digest in sorted(hashes.items()):
        data = (root / W1 / 'shared' / name).read_bytes()
        if hashlib.sha256(data).hexdigest() != digest:
            raise Refused(f'W1 input digest mismatch {name}')
        if name.startswith('mcp-'):
            for r in json.loads(data)['results']:
                if not r['error'] and r.get('body_size'):
                    found.setdefault(int(r['address'], 16), set()).add(r['body_size'])
    for va in used:
        if found.get(va) != {seeds[va][1]}:
            raise Refused(f'W1 seed {va:x} not backed by one raw result size')


def roles_of(ledger):
    roles = {key: [] for key in ledger['instructions']}
    for primary, c in ledger['checkpoints'].items():
        for key in c['instruction_evidence']:
            if key not in roles:
                raise Refused(f'checkpoint evidence without instruction: {key}')
            roles[key].append(c['id'] + ('*' if key == primary else ''))
    return roles


def order(key):
    image, va = key.split(':')
    return image != 'sho', image, int(va, 16)


def write(path, cols, rows):
    with path.open('w', encoding='utf-8', newline='') as f:
        w = csv.DictWriter(f, cols, delimiter='\t', lineterminator='\n')
        w.writeheader()
        w.writerows(rows)


def tally(rows, name):
    return dict(sorted(Counter(r[name] for r in rows).items()))


def run(root, out):
    data = {}
    for name, (rel, digest) in PINS.items():
        data[name] = (root / rel).read_bytes()
        if hashlib.sha256(data[name]).hexdigest() != digest:
            raise Refused(f'pinned input changed: {name}')
    text = {k: data[k].decode('utf-8-sig') for k in ('w0', 'seeds', 'intervals', 'cuts', 'flow', 'listing_index')}
    ledger = json.loads(data['checkpoints'])
    index = json.loads(data['listing_manifest'])
    if index['sha256'] != IMAGE or ledger['inputs']['sho']['sha256'] != IMAGE:
        raise Refused('image identity mismatch')
    verify_bytes(data['image'], ledger)
    flows = {}
    for line, r in enumerate(tsv_rows(text['flow']), 2):
        va = int(r['site_va'], 16)
        flows.setdefault(va, []).append((line, r))
    by_va = sorted(flows)
    seeds = seed_table(text['seeds'])
    join = Join(w0_ranges(text['w0']), seeds, interval_table(text['intervals']), cut_table(text['cuts']), flows,
                Bands(data['listing'], text['listing_index'], index['bands']))
    roles = roles_of(ledger)
    sites = [join.site(k, ledger['instructions'][k], roles[k]) for k in sorted(roles, key=order)]
    for cell in ledger['event_static_vtable_cells']:
        row = dict.fromkeys(SITE_COLS, '-')
        row.update(site=f"{cell['image']}:{cell['data_va']}", disposition='refused', reasons='refused:data_cell_not_instruction')
        sites.append(row)
    status = {r['site']: r for r in sites}

    checks = []
    for primary in sorted(ledger['checkpoints'], key=order):
        c = ledger['checkpoints'][primary]
        rows = [status[k] for k in c['instruction_evidence']]
        n = Counter(r['disposition'] for r in rows)
        checks.append(dict(primary=primary, id=c['id'], phase=c['phase'], if_presented=c['if_presented'],
                           primary_disposition=status[primary]['disposition'], evidence_joined=n['joined'],
                           evidence_missing=n['missing'], evidence_refused=n['refused'],
                           owner_entries=','.join(sorted({r['owner_entry'] for r in rows} - {'-'})) or '-',
                           not_joined=','.join(r['site'] for r in rows if r['disposition'] != 'joined') or '-'))

    owned = {}
    for r in sites:
        if r['owner_entry'] != '-':
            owned.setdefault((r['owner_kind'], int(r['owner_entry'], 16)), []).append(r['site'])
    verify_seeds(root, json.loads(data['flow_summary'])['w1_sha256'], seeds, [e for k, e in owned if k == 'w1'])
    ranges = {}
    for kind, table in (('w0', join.w0), ('w1', join.w1)):
        for lo, hi, entry in table:
            if (kind, entry) in owned:
                ranges.setdefault((kind, entry), []).append((lo, hi))
    entries, edges = [], []
    for (kind, entry), members in sorted(owned.items(), key=lambda x: x[0][1]):
        ops = Counter()
        for lo, hi in ranges[kind, entry]:
            for va in by_va[bisect_right(by_va, lo - 1):bisect_right(by_va, hi - 1)]:
                for line, r in flows[va]:
                    if r['source_w0'] != (f'{entry:08x}' if kind == 'w0' else '-'):
                        raise Refused(f'flow row {line} disagrees about its W0 owner')
                    ops[r['op']] += 1
                    pinned = f'sho:0x{va:x}'
                    edges.append(dict({c: r[c] for c in FLOW_COLS if c in r}, owner_entry=f'{entry:08x}', flow_line=line,
                                      pinned_site=pinned if pinned in roles else '-'))
        size = sum(b - a for a, b in ranges[kind, entry])
        listed = sum(join.listed_bytes(a, b) for a, b in ranges[kind, entry])
        seed = seeds.get(entry, ('no_w1_record', 0, '-'))
        entries.append(dict(owner_kind=kind, owner_entry=f'{entry:08x}',
                            ranges=';'.join(f'{a:08x}-{b:08x}' for a, b in ranges[kind, entry]), w1_status=seed[0],
                            w1_sources=seed[2], sites=','.join(members), range_bytes=size, listed_bytes=listed,
                            flow_state='complete' if listed == size else 'missing:range_not_fully_listed', flow_rows=sum(ops.values()),
                            flow_ops=','.join(f'{k}:{v}' for k, v in sorted(ops.items())) or '-'))
    edges.sort(key=lambda r: r['flow_line'])

    out.mkdir(parents=True, exist_ok=True)
    outputs = {'sites.tsv': (SITE_COLS, sites), 'checkpoints.tsv': (CHECK_COLS, checks),
               'entries.tsv': (ENTRY_COLS, entries), 'entry_flows.tsv': (FLOW_COLS, edges)}
    for name, (cols, rows) in outputs.items():
        write(out / name, cols, rows)
    summary = {
        'schema': 'sho.checkpoint-join/1',
        'basis': 'static address relations; no site, edge or entry was observed running',
        'launch_authorized': False,
        'inputs': {k: {'path': p, 'sha256': h} for k, (p, h) in PINS.items()},
        'rows': {name: len(rows) for name, (_, rows) in outputs.items()},
        'outputs_sha256': {name: hashlib.sha256((out / name).read_bytes()).hexdigest() for name in outputs},
        'disposition': tally(sites, 'disposition'),
        'reasons': dict(sorted(Counter(x for r in sites for x in r['reasons'].split(';') if x != '-').items())),
        'owner_kind': tally(sites, 'owner_kind'),
        'flow_relation': tally(sites, 'flow_relation'),
        'target_state': tally(sites, 'target_state'),
        'pinned_edge': tally(sites, 'pinned_edge'),
        'primary_disposition': tally(checks, 'primary_disposition'),
        'entry_flow_state': tally(entries, 'flow_state'),
        'checkpoints_fully_joined': sum(r['not_joined'] == '-' for r in checks),
        'listing_bands_decoded': len(join.row.cache),
    }
    (out / 'summary.json').write_text(json.dumps(summary, indent=1, sort_keys=True) + '\n', encoding='utf-8', newline='\n')
    return summary


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('repo', type=Path)
    p.add_argument('out', type=Path)
    a = p.parse_args()
    try:
        s = run(a.repo, a.out)
    except (Refused, OSError, KeyError) as e:
        print(f'rejected: {type(e).__name__}: {e}', file=sys.stderr)
        return 3
    print(json.dumps({k: s[k] for k in ('disposition', 'reasons', 'owner_kind', 'flow_relation', 'target_state', 'pinned_edge',
                                        'primary_disposition', 'entry_flow_state', 'checkpoints_fully_joined', 'rows', 'listing_bands_decoded')}, indent=1))
    return 0 if set(s['disposition']) == {'joined'} else 2


if __name__ == '__main__':
    sys.exit(main())
