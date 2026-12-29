"""Emit FNSTSW provenance rows, not runtime grants. Run with the repository root as argv[1]."""
import csv
import gzip
import hashlib
import json
import sys
from collections import Counter, defaultdict
from pathlib import Path


HERE = Path(__file__).resolve().parent
REPO = Path(sys.argv[1]).resolve()
sys.path[:0] = [str(HERE), str(REPO / 'tools/lift/integer'), str(REPO / 'tools/lift/whole')]
import status_shape
from emit import BASE

E = 'runs/sho-methods-913311e/approved/export/'
LIST = E + 'indexed/sho.text.jsonl.gz'
SITE = 'runs/sho-crt-edges-913311e/generated/sites.tsv'
IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
PINS = {
    SITE: '9b5ee5e59ed724f9816b6081886bcd0e381ea26a25c4acadfde36c78a68ca41a',
    LIST: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    LIST + '.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    E + 'functions.tsv': 'c09f51c817ecc91df5a06f6199f1b19700f0ddcf1c6512be8c2cbde896ca868b',
    LIST + '.registers.tsv': 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489',
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
}
COMPARE = {'FCOMP', 'FCOM', 'FCOMPP', 'FUCOMP', 'FUCOMPP', 'FUCOM'}
FIELDS = {('register', 0x1090+i, 1): f'C{i}' for i in range(4)} | {('register', 0x10a2, 2): 'FSW'}


def req(ok, why):
    if not ok:
        raise ValueError(why)


def digest(p):
    with p.open('rb') as f:
        return hashlib.file_digest(f, 'sha256').hexdigest()


def ledger():
    with (REPO / SITE).open(encoding='ascii', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')


def main():
    for path, expected in PINS.items():
        req(digest(REPO / path) == expected, 'unapproved ' + path)
    image = (REPO / IMAGE).read_bytes()
    widths = (REPO / (LIST + '.widths')).read_bytes()
    sinks, watches, wanted = {}, {}, set()
    owner = end = producer = None
    gap = []
    pending_next = None
    for r in ledger():
        pc, size, name = int(r['va'], 16), int(r['size']), r['mnemonic']
        same = owner == r['owner'] and end == pc
        if pending_next is not None:
            req(same, 'next listing discontinuity')
            pending_next.update(next_va=r['va'], next_form=name,
                                next_bytes=image[pc-BASE:pc-BASE+size].hex(), next_kind=r['kind'])
            pending_next = None
        if not same:
            producer = None
            gap.clear()
        if name == 'FNSTSW':
            req(r['kind'] == 'stop' and r['reason'] == 'instruction:FNSTSW', 'sink provenance')
            req(producer and producer['mnemonic'] in COMPARE and producer['kind'] == 'stop', 'producer provenance')
            req(producer['reason'] == 'instruction:' + producer['mnemonic'], 'producer reason')
            req(all(x['kind'] == 'native' for x in gap), 'non-native intervening site')
            before = int(producer['va'], 16)
            sinks[pc] = out = dict(va=r['va'], owner=r['owner'], w14_reason=r['reason'], producer_va=producer['va'],
                                   producer_form=producer['mnemonic'], producer_reason=producer['reason'],
                                   intervening=','.join(x['va']+':'+x['mnemonic'] for x in gap),
                                   intervening_count=len(gap))
            for addr in range(before+1, pc+1):
                watches[addr] = pc  # post-producer direct destinations incl the sink itself
            wanted.update((before, pc))
            pending_next = out
        if name.startswith('F'):
            producer = r
            gap.clear()
        elif producer is not None:
            gap.append(r)
        owner, end = r['owner'], pc + size
    req(sinks and not pending_next, 'missing FNSTSW/next listing')

    # Qualify a *listing* predecessor for each direct edge bypassing a linear producer.
    # This is never used to eliminate the host knownness check.
    edges = defaultdict(list)
    owner = end = producer = None
    for r in ledger():
        pc = int(r['va'], 16)
        if pc != end or r['owner'] != owner:
            producer = None
        dest = int(r['target'], 16) if r['target'] else None
        if dest in watches:
            edges[watches[dest]].append(f"{r['va']}:{r['mnemonic']}->{r['target']}")
            req(producer is not None and producer['mnemonic'] in COMPARE and producer['kind'] == 'stop'
                and int(producer['va'],16) + int(producer['size']) == pc, 'alternate producer not adjacent')
            wanted.add(int(producer['va'], 16))
            sinks[watches[dest]].update(alt_producer_va=producer['va'], alt_producer_form=producer['mnemonic'])
        if r['mnemonic'].startswith('F'):
            producer = r
        owner, end = r['owner'], pc+int(r['size'])

    # Raw selector slices by the generator's global compressed-space cursor.
    raw_rows = {}
    n, cursor = 0, 0
    with gzip.open(REPO / LIST, 'rb') as f:
        for line in f:
            pc = int(line[1:line.index(b',')])
            count = line.count(b'["space",')
            if pc in wanted or b'"FNSTSW"' in line:
                row = json.loads(line)
                _, size, name, ops = row
                data = image[pc-BASE:pc-BASE+size]
                side = widths[cursor:cursor+count]
                if name == 'FNSTSW':
                    req(pc in sinks, 'unaccounted FNSTSW in indexed listing')
                    status_shape.check(row, data, side)
                    sinks[pc].update(raw=data.hex(), width_offset=cursor, width_bytes=len(side))
                else:
                    req(name in COMPARE, 'unexpected candidate producer')
                    # Record output coordinates only. Do not evaluate the body or infer other FSW bits.
                    writes = [f'{FIELDS[tuple(o)]}@{i}' for i, (_, o, _) in enumerate(ops)
                              if o and tuple(o) in FIELDS]
                    req(len(writes) == 5 and {w.split('@')[0] for w in writes} == set(FIELDS.values()),
                        'expected C0..C3 and full FSW output coordinates')
                    raw_rows[pc] = (name, data.hex(), side.hex(), ','.join(writes))
            n += 1
            cursor += count
    req(cursor == len(widths) and len(raw_rows) + len(sinks) == len(wanted), 'incomplete listing join')
    counts = {k: Counter() for k in ('producer_form','intervening_count','next_form','immediate_test_bytes')}
    for pc, out in sinks.items():
        req('raw' in out, 'FNSTSW row missing')
        name, data, side, writes = raw_rows[int(out['producer_va'],16)]
        req(name == out['producer_form'], 'linear producer mismatch')
        out.update(producer_raw=data, producer_widths=side, producer_outputs=writes,
                   incoming_edges=','.join(edges[pc]))
        if out.get('alt_producer_va'):
            name, data, side, writes = raw_rows[int(out['alt_producer_va'],16)]
            req(name == out['alt_producer_form'], 'alternate producer mismatch')
            out.update(alt_producer_raw=data, alt_producer_widths=side, alt_producer_outputs=writes)
        for k in ('producer_form','intervening_count','next_form'):
            counts[k][out[k]] += 1
        if out['next_form'] == 'TEST':
            counts['immediate_test_bytes'][out['next_bytes']] += 1
    target = HERE / 'sites.tsv'
    with target.open('w', encoding='ascii', newline='') as f:
        fields = 'va owner raw width_offset width_bytes w14_reason producer_va producer_form producer_reason producer_raw producer_widths producer_outputs intervening_count intervening incoming_edges alt_producer_va alt_producer_form alt_producer_raw alt_producer_widths alt_producer_outputs next_va next_form next_bytes next_kind'.split()
        writer = csv.DictWriter(f, fieldnames=fields, delimiter='\t', lineterminator='\n')
        writer.writeheader()
        writer.writerows(sinks.values())
    report = dict(inputs=PINS, indexed_instructions=n, selector_bytes=cursor, fnstsw_rows=len(sinks),
                  unique_owners=len({r['owner'] for r in sinks.values() if r['owner']}),
                  unowned_sinks=sum(not r['owner'] for r in sinks.values()), distinct_compare_rows=len(raw_rows),
                  extra_direct_edges=sum(map(len,edges.values())), counts=counts, sites_sha256=digest(target))
    print(json.dumps(report, sort_keys=True, indent=2))


if __name__ == '__main__':
    main()
