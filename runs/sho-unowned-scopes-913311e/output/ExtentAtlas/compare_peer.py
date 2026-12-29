"""Compare independently generated ExtentAtlas/OriginalShapes data; never import either worker."""
import argparse
from bisect import bisect_right
from collections import Counter
import csv
from hashlib import sha256
import io
import json
from pathlib import Path


def require(condition, what):
    if not condition:
        raise ValueError(what)


def raw(path, pin):
    data = path.read_bytes()
    require(sha256(data).hexdigest() == pin, 'wrong digest '+str(path))
    return data


def rows(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


def compare(root, mine, peer):
    a = json.loads((mine/'evidence.json').read_bytes()); b = json.loads((peer/'proof.json').read_bytes())
    table = raw(mine/'orphans.tsv',a['orphans_sha256'])
    require(raw(peer/'orphans.tsv',b['orphans_sha256']) == table, 'root table differs')
    f = list(rows(raw(mine/'fragments.tsv',a['ledger_sha256'])))
    g = list(rows(raw(peer/'fragments.tsv',b['fragments_sha256'])))
    actual = {(int(x['entry'],16),int(x['start'],16)):x for x in g}
    require(len(f) == len(g) == len(actual) == a['fragments'] == b['fragments'],'fragment key census')
    starts = [int(s['first'],16) for s in f]; ends = [int(s['end_exclusive'],16) for s in f]
    require(starts == sorted(starts) and len(set(starts)) == len(starts), 'source ledger order')
    # The independent worker tables use different schemas. Check every fragment, not
    # just each entry's aggregate counts; derive individual cut kinds from sealed W47.
    counts = [Counter() for _ in f]; ordinals = Counter(); review = root/'runs/sho-readable-913311e/project/review'
    cat = json.loads(raw(review/'catalog.json','60fe03ebdf93f956979a68cdc789cae4f188cc0eccaaa1f0c198f61f2e90b290'))
    bands = {band for lo,hi in zip(starts,ends) for band in range(lo>>16,((hi-1)>>16)+1)}
    for band in sorted(bands):
        name = 'bands/%08x.tsv'%(band<<16)
        for row in io.BytesIO(raw(review/name,cat['files'][name])):
            va = row[:row.index(b'\t')]
            if va == b'va': continue
            pc = int(va,16); i = bisect_right(starts,pc)-1
            if i >= 0 and pc < ends[i]: counts[i][row.split(b'\t',6)[5].decode('ascii')] += 1
    for i,s in enumerate(f):
        e = int(s['entry'],16); q = actual[(e,starts[i])]
        for field in ('end_exclusive','rows','bytes','ops','ir_sha256','widths_sha256'):
            require(s[field] == q[field],f'{hex(e)} fragment {i} differs: {field}')
        require(s['bytes_sha256'] == q['pe_sha256'] and int(q['part']) == ordinals[e], 'fragment PE or part')
        ordinals[e] += 1
        for kind in ('native','branch','ret','stop'):
            require(counts[i][kind] == int(q['stops' if kind == 'stop' else kind]), 'fragment emitted kinds')
    for own,other in (('roots','entries'),('packets','rows'),('ops','ops'),('bytes','bytes'),('width_histogram','selectors'),('cases','kinds'),('refusals','stops')):
        require(a[own] == b[other],f'aggregate {own}')
    subset = {k:a[name] for k,name in [('ir','ir_jsonl_sha256'),('pe','pe_subset_sha256'),('widths','width_stream_sha256')]}
    require(subset == b['subset_sha256'] and b['inspection_only'] is True,'component stream/inspection disposition')
    require(b['regenerated_packets_sha256'] == '72e30269c57600b33b90ecb6d15264a8b9fad6165614a80f9869ec95fc06d5dd','packet regeneration')
    owners = {}
    for name,era,pin in [('sho-gap-methods-913311e','W42','bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'),
                         ('sho-init-913311e','W6','d60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3')]:
        census = rows(raw(root/'runs'/name/'export/functions.tsv',pin)); n = sum(x['inclusive_ranges'].count(';')+1 for x in census)
        owners[era] = {'functions':a['owner_census'][name], 'ranges':n,'intersections':0}
    require(b['owner_maps'] == owners,'owner census')
    exceptional = [[x['entry'],x['ranges'],*[int(x[k]) for k in ('rows','bytes','ops','native','branch','ret','stops')]] for x in a['exceptional']]
    require(exceptional == b['exceptional'],'exceptional rows')
    return {'check':'OriginalShapes: OK', 'root_rows':a['roots'],'root_bytes':len(table),'root_sha256':a['orphans_sha256'],
            'fragments':len(f),'individual_component_matches':len(f)*3,'individual_kind_matches':len(f)*4,
            'subset_sha256':subset,'owners':owners}


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__); p.add_argument('--root',type=Path,required=True)
    p.add_argument('--mine',type=Path,default=Path(__file__).resolve().parent); p.add_argument('--peer',type=Path,required=True)
    a = p.parse_args(); print(json.dumps(compare(a.root,a.mine,a.peer),sort_keys=True))
