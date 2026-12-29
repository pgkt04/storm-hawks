"""Read back direct exports, shared method targets and methods without W22 entries."""
import argparse
import bisect
from collections import Counter
import csv
import hashlib
import io
import json
from pathlib import Path


def checked(path, digest):
    b = path.read_bytes()
    if hashlib.sha256(b).hexdigest() != digest:
        raise ValueError(f'SHA-256 mismatch: {path}')
    return b


def records(b):
    return csv.DictReader(io.StringIO(b.decode('ascii'), newline=''), delimiter='\t')


def need(ok, why):
    if not ok:
        raise ValueError(why)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root', type=Path, default=Path('.'))
    a = ap.parse_args()
    runs = a.root / 'runs'
    exports = checked(runs/'sho-wave1-913311e/output/BindingIndex/bindings_ext.tsv',
                      'bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8')
    lines = {str(i) for i,r in enumerate(records(exports), 2) if r['name_source'] == 'direct_setattr'}
    labels = checked(Path(__file__).with_name('labels.tsv'), 'd59f40c9a863f8ed483a6b598dbdae42a42dbfa0843b19a77a4d8bda19e0bf33')
    all_labels = list(records(labels))
    owners = checked(runs/'sho-script-owners-913311e/export/functions.tsv',
                     '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226')
    owner_rows = list(records(owners))
    entries = {hex(int(r['entry_va'], 16)):r['thunk'] for r in owner_rows}
    tally = Counter(r['target'] for r in all_labels if r['role'] == 'method')
    held = sorted(int(v, 16) for v in tally if v not in entries)
    for row in owner_rows:
        for span in row['inclusive_ranges'].split(';'):
            lo, hi = (int(x, 16) for x in span.split('-'))
            i = bisect.bisect_left(held, lo)
            need(i == len(held) or held[i] > hi, 'method without an entry is inside W22 owner span')
    selected = [r for r in all_labels if r['line'] in lines or (r['role'] == 'method'
                and (tally[r['target']] > 1 or r['target'] not in entries))]
    code = {r['target'] for r in selected if r['role'] != 'type'}
    w37 = runs/'sho-thread-values-913311e'
    index = json.loads(checked(w37/'INDEX.json', '1309cc1515235ba174efa8a04098c1d3d73418b48c172e5661a59743cfaf034f'))
    integrity = index['integrity']
    g = w37/'generated'
    manifest = json.loads(checked(g/'generated.json', integrity['generated/generated.json']))['files']
    need(manifest['sites.tsv'] == integrity['generated/sites.tsv'], 'W37 sites manifest disagreement')
    sites = checked(g/'sites.tsv', manifest['sites.tsv'])
    bands = {f'bands/{int(v,16)&~0xffff:08x}.cpp' for v in code}
    text = {band:checked(g/band, manifest[band]) for band in bands}
    locations = {}
    for addr in {r['target'] for r in selected}:
        tag = b'\n' + addr.encode('ascii') + b'\t'
        if addr not in code:
            need(addr not in entries and tag not in sites, 'data appears as an entry or instruction start')
            locations[addr] = ['data', '', '', '']
            continue
        need(sites.count(tag) == 1, 'not an exact unique W37 instruction start')
        p = sites.index(tag) + 1
        fields = sites[p:sites.index(b'\n', p)].split(b'\t')
        owner = fields[3].decode('ascii')
        v = int(addr, 16)
        if owner:
            need(owner == addr and entries.get(addr) == '0', 'not an exact W22/W37 non-thunk entry')
            fn_prefix = f'\nTransfer fn_{v:08x}('.encode('ascii')
            status = 'entry'
        else:
            need(v in held, 'unexpected empty owner')
            fn_prefix = b'\nTransfer orphan_'
            status = 'unowned'
        band = f'bands/{v&~0xffff:08x}.cpp'
        source = text[band]
        case = b'\ncase ' + addr.encode('ascii') + b':\n'
        need(source.count(case) == 1, 'absent or duplicate case line')
        p = source.index(case) + 1
        fn = source.rfind(b'\nTransfer ', 0, p)
        need(fn >= 0 and source.startswith(fn_prefix, fn), 'case in wrong function or orphan block')
        locations[addr] = [status, owner, band, str(1+source.count(b'\n', 0, p))]
    print('line\tscope\tname\trole\ttarget\tstatus\towner\tband\tline_in_band')
    for r in selected:
        print('\t'.join([r[k] for k in ('line', 'scope', 'name', 'role', 'target')] + locations[r['target']]))


if __name__ == '__main__':
    main()
