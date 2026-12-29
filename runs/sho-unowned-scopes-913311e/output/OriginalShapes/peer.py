"""Compare physical ledgers and signed-packet counts without importing another worker's code."""
import csv
from hashlib import sha256
import io
import json
from pathlib import Path


def require(ok, label):
    if not ok:
        raise ValueError(label)


def raw(path, digest):
    data = path.read_bytes()
    require(sha256(data).hexdigest() == digest, str(path))
    return data


def tsv(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


here = Path(__file__).resolve().parent
peer = here.parent/'ExtentAtlas'
a = json.loads((here/'proof.json').read_bytes())
b = json.loads((peer/'evidence.json').read_bytes())
ours = raw(here/'orphans.tsv', a['orphans_sha256'])
theirs = raw(peer/'orphans.tsv', b['orphans_sha256'])
require(ours == theirs and len(ours) == b['orphans_bytes'], 'inclusive rows')
require(ours.splitlines()[0].decode('ascii') == b['table_header'], 'header')
require([r for r in tsv(ours) if ';' in r['ranges'] or int(r['entry'], 16) != int(r['ranges'][:8], 16)] == b['exceptional'], 'split or reverse')
for left, right in [('entries','roots'), ('rows','packets'), ('fragments','fragments'), ('bytes','bytes'), ('ops','ops'), ('selectors','width_histogram'), ('kinds','cases'), ('stops','refusals')]:
    require(a[left] == b[right], left)
for left, right in [('ir','ir_jsonl_sha256'), ('widths','width_stream_sha256'), ('pe','pe_subset_sha256')]:
    require(a['subset_sha256'][left] == b[right], left)
for name, label in [('sho-init-913311e','W6'), ('sho-gap-methods-913311e','W42')]:
    require(a['owner_maps'][label]['functions'] == b['owner_census'][name], name)
packets = raw(Path('runs/sho-unowned-scopes-913311e/trial/packets.jsonl'), '72e30269c57600b33b90ecb6d15264a8b9fad6165614a80f9869ec95fc06d5dd')
rows = [json.loads(line) for line in packets.splitlines()]
parts = list(tsv(raw(here/'fragments.tsv', a['fragments_sha256'])))
ledger = list(tsv(raw(peer/'fragments.tsv', b['ledger_sha256'])))
require(len(parts) == len(ledger) == a['fragments'], 'complete ledgers')
virtual, _, ptr = [int(x,16) for x in a['text']]
pos = widths = irbytes = touching = 0
last = None
before = [0,0,0]
exceptional = {}
for own, other in zip(parts, ledger):
    for key in ('entry','end_exclusive','rows','bytes','ops','ir_sha256','widths_sha256'):
        require(own[key] == other[key], key)
    require((own['start'],own['pe_sha256']) == (other['first'],other['bytes_sha256']), 'fragment physical pair')
    start = int(own['start'], 16)
    end = int(own['end_exclusive'], 16)
    touching += (last == start)
    last = end
    require(start - virtual + ptr == int(other['pe_offset'], 16), 'raw offset')
    first = pos
    count = ops = 0
    while pos < len(rows) and rows[pos][0][0] < end:
        row, w, code = rows[pos]
        pc, n, _, items = row
        require(pc == start and pc + n <= end, 'tile')
        if pc < int(own['entry'], 16):
            before[0] += 1
            before[1] += n
            before[2] += len(items)
        count += len(bytes.fromhex(w))
        irbytes += len(json.dumps(row,separators=(',',':'))) + 1
        ops += len(items)
        pos += 1
        start += n
    require((start, count, pos-first, ops) == (end, int(other['selectors']), int(other['rows']), int(other['ops'])), 'fragment count')
    widths += count
    if any(x['entry'] == own['entry'] for x in b['exceptional']):
        exceptional.setdefault(own['entry'], []).append(pos-first)
require((pos, widths, irbytes) == (len(rows), b['selectors'], b['ir_jsonl_bytes']), 'totals')
index = raw(Path('runs/sho-init-913311e/export/indexed/sho.text.jsonl.gz.tsv'), '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665')
bands = {r[0][0] & ~65535 for r in rows}
require(len(bands) == b['bands'] and sum(int(r['instructions']) for r in tsv(index) if int(r['band_va'],16) in bands) == b['indexed_rows_examined'], 'original selected members')
targets = raw(Path('runs/sho-readable-913311e/project/review/targets.tsv'), 'c2f91bae144c7dadcb1be139e04ba29f6adb925862e2a506d110d724785af70a')
require(len({r['target'] for r in tsv(targets)}) == b['total_named'], 'named VAs')
print(json.dumps(dict(peer='ExtentAtlas', result='OK', rows=pos, ledger_entries=len(parts), orphans_sha256=a['orphans_sha256'],
                      ir_bytes=irbytes, width_bytes=widths, pre_entry_rows_bytes_ops=before, touching=touching, exceptional_rows=exceptional), indent=2))
