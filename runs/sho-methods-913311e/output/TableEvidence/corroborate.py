"""Independent metadata comparison with frozen TableRoots and initialized receiver controls."""
from collections import Counter, defaultdict
import csv
import gzip
from hashlib import sha256
import json
from pathlib import Path
from struct import unpack_from

OUT = Path(__file__).parent
PARTNER = OUT.parent / 'TableRoots'
FROZEN = 'c08d9c3ba1218d22110c6ca21d52ca9887713b435ebbc3e4a2a9d4bf58d42ea4'
summary = json.loads((OUT/'summary.json').read_text())
PE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
W6 = Path('runs/sho-init-913311e/export/indexed/sho.text.jsonl.gz')
W10 = Path('runs/sho-libraries-913311e/generated/sites.tsv')


def digest(path):
    h = sha256()
    with path.open('rb') as stream:
        while chunk := stream.read(1 << 20):
            h.update(chunk)
    return h.hexdigest()


def read(path):
    with path.open('r', encoding='ascii', newline='') as stream:
        return list(csv.DictReader(stream, delimiter='\t'))


def save(name, columns, data):
    with (OUT/name).open('w', encoding='ascii', newline='') as stream:
        writer = csv.writer(stream, delimiter='\t', lineterminator='\n')
        writer.writerow(columns.split())
        writer.writerows(data)


for path in (PE, W6, W10):
    assert digest(path) == summary['inputs'][path.as_posix()]
assert digest(OUT/'proposed.tsv') == summary['proposed_sha256']
peer = json.loads((PARTNER/'evidence.json').read_text())
assert digest(PARTNER/'proposed.tsv') == peer['proposed_sha256'] == FROZEN
rows = read(PARTNER/'proposed.tsv')
assert [r['entry'] for r in rows] == sorted(peer['entries'], key=lambda x: int(x, 16))
ours = {r['entry']: r for r in read(OUT/'proposed.tsv')}
cells = {r['cell']: r for r in read(OUT/'cells.tsv')}
installed = read(OUT/'installers.tsv')
by_pc = {r['source']: r for r in installed if r['source_kind'] in ('head', 'field')}
raw = PE.read_bytes()
# Pinned PE; see section RVA==file offset assertion in evidence.py.
va = lambda s: int(s, 16)
code = lambda a,n: raw[a-0x400000:a-0x400000+n]
word = lambda a: unpack_from('<I', raw, a-0x400000)[0]
printable = lambda x: all(32 <= b < 127 for b in va(x).to_bytes(4, 'little')[:3])

# Don't treat a lone MOV ECX, &cell as sufficient. Require exact matching global
# operands in a contiguous, single-owner, W6/W10-listed five-row sequence.
chains = {}
for r in installed:
    if r['source_kind'] != 'seed-ecx-transfer':
        continue
    a = va(r['source']); d = va(r['destination'])
    if (code(a-9, 2) == b'\x8b\x15' and word(a-7) == d and code(a-3, 2) == b'\x8b\x02'
            and 0x50 <= raw[a-1-0x400000] <= 0x57 and code(a, 1) == b'\xb9' and word(a+1) == d
            and code(a+5, 2) == b'\xff\xd0'):
        assert word(d) == va(r['base'])
        chains[a] = r

# Require every partner table and installer, not just each selected target, to
# agree with the original section and independent W6 evidence.
matching_refs = {}
for base, table in peer['tables'].items():
    lo, hi = va(base), va(table['end_exclusive'])
    assert table['start'] == base and lo % 4 == 0 and lo >= 0x8a68e0
    assert [va(c['cell']) for c in table['cells']] == list(range(lo, hi, 4))
    assert word(lo-4) == va(table['left_nontext_word']) and word(hi) == va(table['right_nontext_word'])
    voters = defaultdict(set)
    for ref in table['base_installers']:
        addr = va(ref['pc']); primary = by_pc[ref['pc']]
        enc = bytes.fromhex(ref['bytes'])
        assert primary['base'] == base and primary['owner'] == ref['owner']
        assert primary['destination'] == f"{ref['base_register']}{ref['field_offset']:+#x}"
        assert enc == code(addr, len(enc)) and enc[:1] == b'\xc7' and int.from_bytes(enc[-4:], 'little') == lo
        matching_refs[addr] = ref
        voters[ref['field_offset']].add(ref['owner'])
    assert max(map(len, voters.values())) >= 2
    for c in table['cells']:
        independent = cells[c['cell']]
        assert independent['entry'] == c['target'] == hex(word(va(c['cell'])))
        assert independent['run_start'] == base and independent['run_end'] == table['end_exclusive']
        assert int(independent['known']) == table['known'] and int(independent['distinct']) == table['known_distinct']
        assert (independent['status'] == 'known') == (c['status'] == 'known-entry')

spans = []
for row in rows:
    x = row['entry']
    assert x in ours
    selected = cells[row['cell']]
    assert all(row[k] == selected[k] for k in ('entry', 'cell', 'run_start', 'run_end', 'known'))
    assert selected['status'] == 'anchored' and selected['listing'] == 'listed'
    item = peer['entries'][x]
    assert item['selected_cell'] == row['cell'] == min(item['all_qualified_cells'], key=va)
    for alias in item['all_qualified_cells']:
        assert cells[alias]['entry'] == x and cells[alias]['status'] == 'anchored'
    e = item['extent']
    assert e['start'] == x
    spans.append((va(x), va(e['end_exclusive']), e))
assert all(a < b for a,b,_ in spans) and all(a[1] <= b[0] for a,b in zip(spans, spans[1:]))

wanted = set(matching_refs)
for a in chains:
    wanted.update((a-9, a-3, a-1, a, a+5))
for _, _, e in spans:
    wanted.update((va(e['prior_terminal_pc']), va(e['next_listed_start'])))
sites = {}
# Row and interval comparisons only. This does not reconstruct paths or execute sites.
with W10.open('rb') as src:
    next(src)
    ix = 0
    for line in src:
        a = int(line[:line.index(b'\t')], 16)
        if ix < len(spans) and a >= spans[ix][1]:
            ix += 1
        if a in wanted or (ix < len(spans) and spans[ix][0] <= a < spans[ix][1]):
            _, n, count, owner, m, k, _, reason = line.decode().rstrip('\r\n').split('\t')
            sites[a] = (int(n), int(count), owner, m, k, reason)
assert wanted <= sites.keys()
ops = {}
with gzip.open(W6, 'rb') as src:
    for line in src:
        a = int(line[1:line.index(b',')])
        if a not in sites:
            continue
        _, n, m, graph = json.loads(line)
        assert (n, len(graph), m) == (sites[a][0], sites[a][1], sites[a][3])
        if a in wanted:
            ops[a] = graph
assert wanted == ops.keys()
for a, ref in matching_refs.items():
    assert ops[a] == ref['pcode'] and sites[a][2:5] == (ref['owner'], 'MOV', 'native')

site_count = 0
stop_count = 0
for start, end, e in spans:
    prior = va(e['prior_terminal_pc'])
    pad = prior + sites[prior][0]
    assert sites[prior][3] in ('RET', 'JMP') and 0 <= start-pad == e['padding_before'] <= 15
    assert code(pad, start-pad) == b'\xcc' * (start-pad)
    nxt = va(e['next_listed_start'])
    assert 0 <= nxt-end == e['padding_after'] <= 15 and code(end, nxt-end) == b'\xcc' * (nxt-end)
    p = start
    stops = []
    for i in range(e['instructions']):
        n, _, owner, m, k, why = sites[p]
        assert not owner
        if k == 'stop':
            stops.append({'pc':hex(p), 'mnemonic':m, 'reason':why})
        if i == e['instructions']-1:
            assert p == va(e['terminal_pc']) and m in ('RET', 'JMP')
        p += n
    assert p == end and stops == e['existing_stops']
    site_count += e['instructions']
    stop_count += len(stops)

chain_rows = []
for a,r in sorted(chains.items()):
    addr = va(r['destination'])
    assert all(sites[p][2] == r['owner'] for p in (a-9, a-3, a-1, a, a+5))
    assert sites[a+5][3:] == ('CALL', 'stop', 'not-near-direct-call')
    assert ops[a-9] == [['COPY', ['register',8,4], [['ram',addr,4]]]]
    tmp = ops[a-3][0][1]
    assert tmp[0] == 'unique' and tmp[2] == 4
    assert ops[a-3] == [['LOAD', tmp, [['space','ram',0], ['register',8,4]]], ['COPY',['register',0,4],[tmp]]]
    assert sites[a-1][3] == 'PUSH' and ops[a] == [['COPY',['register',4,4],[['const',addr,4]]]]
    op = ops[a+5]
    assert op[0][0] == 'COPY' and op[0][2] == [['register',0,4]] and op[-1] == ['CALLIND',None,[op[0][1]]]
    chain_rows.append((r['base'], r['destination'], r['owner'], hex(a-9), hex(a-3), hex(a), hex(a+5), sites[a+5][5]))
save('receiver_chains.tsv', 'base data_cell owner load_data load_slot_zero mov_ecx call stop_reason', chain_rows)

# Keep ranked discovery separate from the much narrower frozen comparison set.
ranked = read(OUT/'ranked.tsv')
base_owners = defaultdict(lambda: defaultdict(set))
for r in by_pc.values():
    if r['owner']:
        base_owners[r['base']][r['destination'].split('+')[-1]].add(r['owner'])
confidence = []
for r in ranked:
    x, base = r['entry'], r['run_start']
    votes = max(map(len, base_owners[base].values()), default=0)
    if x in peer['entries']:
        tier = '1-frozen-intersect'
    elif r['status'] != 'anchored':
        tier = '5-' + r['status']
    elif r['listing'] == 'gap':
        tier = '4-unlisted'
    elif votes >= 2 and int(r['distinct']) >= 2 and not printable(x):
        tier = '2-repeated-store'
    else:
        tier = '3-listed-review'
    confidence.append((tier, x, r['cell'], base, r['run_end'], r['known'], r['installer'], r['installer_owner'],
                       votes, int(printable(x)), peer['entries'].get(x, {}).get('selected_cell', '')))
save('confidence.tsv','tier entry cell run_start run_end known source owner max_same_offset_owners printable_triple frozen_cell',sorted(confidence))
assert not any(0x8a700c <= va(x) < 0x8a705c or x == '0x987034' for x in cells)
assert '0x695014' not in ours
assert not set(summary['indexed_or_transfer_refs']).intersection(cells)
assert {r['run_start'] for r in ranked if r['source_kind'] == 'seed-ecx-transfer'} <= {s[0] for s in chain_rows}
check = {
    'partner_sha256': FROZEN, 'entries': len(rows), 'tables': len(peer['tables']),
    'matched_cells': sum(len(t['cells']) for t in peer['tables'].values()), 'matched_installers': len(matching_refs),
    'matched_aliases_including_selected': sum(len(e['all_qualified_cells']) for e in peer['entries'].values()),
    'matched_w10_ownerless_sites': site_count, 'matched_w10_stops': stop_count,
    'matched_bytes': sum(z-a for a,z,_ in spans), 'receiver_chains': len(chains),
    'discovery_only': dict(Counter(x[0] for x in confidence)),
    'printable_triples_in_anchored_discovery': sum(printable(x) for x in ours),
    'printable_triples_in_frozen': sum(printable(r['entry']) for r in rows),
}
result = json.dumps(check, indent=2, sort_keys=True)
(OUT/'cross-check.json').write_text(result + '\n', encoding='ascii')
print(result)
