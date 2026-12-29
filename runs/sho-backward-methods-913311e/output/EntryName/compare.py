"""Compare peer evidence as inert tables only; no peer code imports."""
import csv
import json
import re
from pathlib import Path
from hashlib import sha256

D = Path(__file__).parent
N = D.parent/'NameOrigins'
W = Path('runs/sho-wave1-913311e/output')
G = Path('runs/sho-string-sentinels-913311e/generated')


def require(ok, reason):
    if not ok:
        raise ValueError(reason)


def table(path):
    with path.open('r',encoding='ascii', newline='') as stream:
        return list(csv.DictReader(stream,delimiter='\t'))


def digest(data):
    return sha256(data).hexdigest()


def main():
    local = json.loads((D/'evidence.json').read_bytes())
    methods = local['methods']
    pe = Path('Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    require(digest(pe) == local['pins']['Storm Hawks Sky Race/dev/game/sho.exe'], 'image seal')
    proposal = (D/'proposed.tsv').read_bytes()
    require(proposal == (N/'proposed.tsv').read_bytes(), 'proposal')
    labels = table(Path('runs/sho-source-labels-913311e/labels.tsv'))
    sources = table(W/'ApiReach/sites.tsv')
    tabs = {k: table(N/f'{k}.tsv') for k in ('geometry','registrations','script','origins','locations','aliases','metadata-ingress')}
    require(len(tabs['geometry']) == len(tabs['registrations']) == 6, 'method cardinality')
    raw, metadata, targets, source_lines, typed = set(), set(), set(), set(), {}
    for entry, r in methods.items():
        e, name, root, slot, dest, ranges = r['row'].split('\t')
        require(e == entry,'evidence')
        record, = [s for s in tabs['registrations'] if s['entry'] == entry]
        w39, = [i for i,a in enumerate(labels,2) if a['target'] == e]
        expected = (name,str(r['export_line']),str(w39),root,slot,str(r['slot_index']),r['name'],r['module'],
                    r['object'],r['cleanup'],r['root_bytes'],r['constructor_class'],r['constructor_cut'])
        fields = 'name w1_line w39_line registration slot slot_index member_ptr module_ptr zero_fill_record cleanup root_bytes w38_constructor_class first_blocked_site'.split()
        require(tuple(record[x] for x in fields) == expected, 'registration '+e)
        g, = [s for s in tabs['geometry'] if s['entry'] == entry]
        start,end = [int(x,16) for x in r['fence_inclusive_exclusive']]
        holes = set(range(start,end))
        for span in ranges.split(';'):
            a,b = [int(x,16) for x in span.split('-')]
            holes.difference_update(range(a,b+1))
        other = set()
        for span in g['fences_inclusive'].split(';'):
            a,b = [int(x,16) for x in span.split('-')]
            other.update(range(a,b+1))
        require(g['destination'] == dest and g['inclusive_ranges']==ranges and int(g['starts']) == r['sites']
                and holes == other and end-start-len(holes) == int(g['bytes']), 'geometry '+e)
        direct, dynamic = r['script']['direct_lines'],r['script']['dynamic_lines']
        require(len(direct)==int(record['direct_script_sites']) and len(direct+dynamic)==int(record['extended_script_sites']), 'script counts')
        source_lines.update((i,r['export_line'],e) for i in direct+dynamic)
        targets.update([(e,e),(e,dest)])
        raw.add((e,e,r['entry_literal'],'True'))
        for x in r['body_aliases']:
            raw.add((e,x['value'],hex(int(x['file'],16)+0x400000),str(x['listed_start'])))
        metadata.update([(e,root,slot),(e,r['name'],r['name_literal']),(e,r['cleanup'],r['cleanup_literal'])])
        metadata.update((e,r['object'],a) for a in r['object_literals'])
        metadata.update((e,x['value'],hex(int(x['file'],16)+0x400000)) for x in r['root_aliases'])
        for k,value in enumerate([e,r['name'],r['module'],r['object'],'0x65a6a0',r['cleanup'],'0x694c8c']):
            typed[e,hex(int(root,16)+k*5)] = value
        typed[e,r['cleanup']] = r['object']
        typed[e,hex(int(r['cleanup'],16)+5)] = '0x657370'
    for key,fields,values in [('aliases',['entry','value','source_va','target_listed_start'],raw),
                              ('metadata-ingress',['entry','literal_value','source_va'],metadata),
                              ('locations',['entry','va'],targets)]:
        require(len(tabs[key]) == len(values) and {tuple(r[k] for k in fields) for r in tabs[key]} == values,key)
    require(len(tabs['script']) == len(source_lines) and
            {(int(r['sites_line']),int(r['exports_line']),r['entry']) for r in tabs['script']} == source_lines, 'source lines')
    for r in tabs['script']:
        s = sources[int(r['sites_line'])-2]
        require(all(r[k] == s[k] for k in r.keys() & s.keys()) and r['source_line']==s['line'], 'script provenance')
    for r in tabs['origins']:
        off = int(r['witness'],16)-0x400000
        b = pe[off:off+int(r['byte_count'])]
        require(r['literal_or_gap_sha256'] == (digest(b) if len(b)>64 else b.hex()), 'origin bytes')
        if (r['entry'],r['witness']) in typed:
            require(typed.pop((r['entry'],r['witness'])) == r['value'], 'typed operand')
    require(not typed,'missing typed row')
    cat = (G/'generated.json').read_bytes()
    require(digest(cat) == local['baseline']['catalog'], 'catalog seal')
    pins = json.loads(cat)['files']
    for band in {r['w38_band'] for r in tabs['locations']}:
        require(re.fullmatch(r'bands/[0-9a-f]{8}\.cpp',band), 'band path')
        data = (G/band).read_bytes()
        require(digest(data) == pins[band], 'band seal')
        for r in tabs['locations']:
            if r['w38_band'] == band:
                key = f"\ncase {r['va']}:\n".encode()
                at = data.index(key)+1
                symbol = data[data.rindex(b'\nTransfer ',0,at)+10:at].split(b'(',1)[0]
                require(data.count(b'\n',0,at)+1 == int(r['w38_line']) and symbol.decode()==r['w38_symbol'],'case location')
    print('matched',digest(proposal), {k:len(v) for k,v in tabs.items()})
    print('peer_sha256', {k:digest((N/(k+'.tsv')).read_bytes()) for k in tabs})


if __name__ == '__main__':
    main()
