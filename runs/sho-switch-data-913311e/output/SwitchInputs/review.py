"""Compare independent original-byte receipts; no grants or code execution."""
import csv
import json
from pathlib import Path
import re
import sys

OUT = Path(__file__).resolve().parent
sys.path.insert(0, str(OUT))
sys.path.insert(0, str(Path('tools/lift/whole').resolve()))
import derive
import typed_windows


def input_rows(name):
    with (OUT/name).open(encoding='ascii', newline='') as stream:
        return list(csv.DictReader(stream, delimiter='\t'))


def main():
    other = OUT.parent/'SwitchProof'
    records = json.loads((other/'census.json').read_bytes())['records']
    image = derive.pinned(Path('Storm Hawks Sky Race/dev/game/sho.exe'),
                          '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd')
    typed, tables = [], {}
    triples = input_rows('triplet.tsv')
    for r in triples:
        theirs = records[r['pc']]
        assert [r[k] for k in ('cmp','ja','default','reg','table')] == [theirs[k] for k in ('cmp','ja','default','reg','table')]
        assert (theirs['selector_at'], theirs['selector_bytes'], theirs['typed_sha'], theirs['table_sha']) == (
            int(r['width_at']), r['widths'], r['graph_sha'], r['table_sha'])
        typed.append((int(r['cmp'],16), int(r['pc'],16), 3, r['graph_sha'], bytes.fromhex(r['widths']), r['band_sha']))
        t = int(r['table'], 16)
        for cell in range(t,t+4*(1+int(r['max_index']))):
            tables.setdefault(cell, []).append(int(r['pc'],16))
    typed_windows.verify(derive.EXPORT, typed)
    dw = input_rows('dwords.tsv')
    for r in dw:
        assert r['target'] == records[r['pc']]['targets'][int(r['ordinal'])]
    print('verified graph windows', len(typed), 'and ordered dwords', len(dw))
    # All alignments in the original file. Only subtract the source's own
    # 4-byte displacement field. A coincidence vetoes; it never grants.
    refs = []
    for hit in re.finditer(rb'(?=(..[\x40-\x8a]\x00))', image, re.S):
        value = int.from_bytes(hit[1], 'little')
        for pc in tables.get(value, ()):
            if hit.start() != pc-derive.BASE+3:
                refs.append((hex(pc),hex(value),hex(hit.start())))
    derive.save('table-words.tsv', 'pc byte file_offset', sorted(refs))
    drop = {p.encode('ascii') for p,b,o in refs}
    raw = b''.join(line for line in (OUT/'proposed.tsv').read_bytes().splitlines(keepends=True)
                   if line.partition(b'\t')[0] not in drop)
    # Seal the reviewed projection, independently of later peer vetoes.
    assert derive.digest(raw) == '8a5be0f73a1a2667282887dde74bc9fe37c6f950179ab732dd6dc2d5f8542c07'
    assert set((other/'proposed.tsv').read_bytes().splitlines()) <= set(raw.splitlines())
    print('reviewed extra literal veto', len(raw.splitlines())-1, derive.digest(raw))


if __name__ == '__main__':
    main()
