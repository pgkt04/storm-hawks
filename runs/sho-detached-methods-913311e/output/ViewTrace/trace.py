"""Independent static W39 -> W42/W43 navigation proof. No lift imports or guest execution."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import hashlib
import io
import json
from pathlib import Path
import re

INDEX = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
LABELS = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
SITES = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
CATALOG = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
SEEDS = '77b4dcdec2d24f6ce6af7f0ea3e14d5faf2c14579158f0778c26548f0bd2460f'
GRANTS = '70b600111846cff7e3b1849e49d911413c8178750607f093513853b24e471b38'
BODIES = '91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a'
PACKETS = '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed'
ROSTER = 'd6d7953a5f91c9f5e80cc80616a5b0dfa9ac5d1840dadf8848bbe21d4d531a0a'
LABEL_HEADER = 'source line scope name role target witness'
SITE_HEADER = 'va size ops owner mnemonic kind target reason'
SAMPLES = ('Physics.teleport','Physics.seek','Physics.chase','Physics.stop','Physics.teleportSpace',
           'Entity.addTrap','Entity.delTrap','PyModel.action','Math.Vector2.flatDistTo',
           'Math.Vector4.flatDistTo','buffer.tp_hash','unicode.tp_richcompare')


def require(test, why):
    if not test:
        raise ValueError(why)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def read(path, pin):
    raw = path.read_bytes()
    require(digest(raw) == pin, f'wrong digest: {path}')
    return raw


def rows(raw, header):
    cols = header.split()
    require(raw.isascii() and b'\r' not in raw and raw.endswith(b'\n'), 'not ASCII LF')
    first, *rest = raw.decode('ascii').splitlines()
    require(first == '\t'.join(cols), f'expected {header}')
    return [dict(zip(cols, line.split('\t'), strict=True)) for line in rest]


def tsv(header, records):
    return ('\t'.join(header.split()) + '\n' + ''.join('\t'.join(map(str, r))+'\n' for r in records)).encode('ascii')


def span_key(body):
    return ';'.join(f'{a:08x}-{b-1:08x}' for a,b in body['ranges'])


def check_aliases(labels, seeds):
    cells = defaultdict(list)
    for r in labels:
        entry = r['target']
        if entry in seeds:
            delta = {('members','method'):4, ('protocols','protocol'):0, ('slots','slot'):0}[r['source'],r['role']]
            cells[entry].append(int(r['witness'],16)+delta)
    require({e:','.join(map(hex,sorted(v))) for e,v in cells.items()} == seeds, 'label / cell mismatch')


def projections(base, roster, labels):
    seeds = {r['entry']:r['cells'] for r in rows(read(base/'seeds.tsv',SEEDS), 'entry limit gap end cells')}
    check_aliases(labels,seeds)
    trial = json.loads(read(base/'trial/index.json', BODIES))
    bodies = trial['bodies']
    require(set(bodies)==set(seeds) and trial['authorized'] is False, 'unexpected signed domain')
    granted = {r['entry']:r['ranges'] for r in rows(read(base/'proposed.tsv',GRANTS),'entry ranges')}
    held = {e for e,b in bodies.items() if not (b['complete'] and b['contained'])}
    require(held == {'0x721040'} and not held.intersection(granted), 'incomplete held domain')
    require(all(span_key(bodies[e]) == k for e,k in granted.items()),'wrong grant ranges')
    selected = {e:span_key(bodies[e]) for e in sorted(bodies) if e not in granted and e not in held}
    require(read(roster,ROSTER)==tsv('entry ranges',selected.items()),'inspection does not equal residual')
    packets = {}
    for raw in read(base/'trial/packets.jsonl', PACKETS).splitlines():
        entry,(pc,size,mnem,ops),_,_ = json.loads(raw)
        e = hex(entry)
        spans = bodies[e]['ranges']
        require(any(a<=pc and pc+size<=b for a,b in spans) and pc not in packets, 'invalid packet key')
        packets[pc] = (e,hex(spans[-1][1]),str(size),str(len(ops)),mnem)
    packets = dict(sorted(packets.items()))
    expected = {pc:v for pc,v in packets.items() if v[0] in selected}
    require(len(packets)==3789 and len(expected)==3318 and len(selected)==95 and len(granted)==29,'unexpected census')
    return bodies,granted,selected,expected,packets


def marker(r):
    return '// guest {va} size={size} ops={ops} kind={kind}'.format_map(r)


def published(base, catalog, labels, bodies, granted, packets):
    def payload(name):
        return read(base/name,catalog['files'][name])
    targets = {r['target'] for r in labels}
    data = {r['target'] for r in labels if r['role']=='type'}
    gaps = [(int(r['start'],16),int(r['end_exclusive'],16)) for r in rows(payload('gaps.tsv'),'start end_exclusive bytes sha256')]
    def gap(va):
        i = bisect_right(gaps,(va,1<<32))-1
        return i>=0 and va<gaps[i][1]
    require({t for t in targets if gap(int(t,16))} == bodies.keys()-granted.keys(),'wrong gap split')
    wanted = targets - data - (bodies.keys()-granted.keys())
    issued = {hex(pc):v for pc,v in packets.items() if v[0] in granted}
    require(len(issued)==408, 'issued partition')
    for pc,(e,_,size,_,_) in packets.items():
        if e not in granted:
            require(gap(pc) and gap(pc+int(size)-1),f'not W42 gap: {pc:#x}')
    by_band = defaultdict(list)
    keys = {v.encode() for v in wanted.union(issued)}
    for line in io.BytesIO(payload('sites.tsv')):
        if line.partition(b'\t')[0] in keys:
            r = dict(zip(SITE_HEADER.split(),line.rstrip(b'\n').decode().split('\t'),strict=True))
            t = r['va']
            if t in issued:
                e,_,size,n,form = issued[t]
                require((r['owner'],r['size'],r['ops'],r['mnemonic'])==(e,size,n,form),f'issued mismatch {t}')
            else:
                require(r['owner'] in ('',t),f'owner mismatch {t}')
            by_band[f'bands/{int(t,16)&~65535:08x}.cpp'].append(r)
    out = {}
    for path, entries in by_band.items():
        raw = payload(path)
        last = line = 0
        for r in entries:
            t = r['va']
            pos = raw.find(f'\ncase {t}:\n{marker(r)}\n'.encode(),last)
            require(pos>=0 and t not in out, f'no exact W42 case {t}')
            line += raw.count(b'\n',last,pos+1)
            last = pos+1
            out[t] = ('issued' if t in issued else ('entry' if r['owner'] else 'unowned'),r['owner'],path,line+1)
    require(out.keys()==wanted.union(issued), 'missing issued cases')
    issued_coords = {t:out[t] for t in issued}
    out = {t:out[t] for t in sorted(wanted)}
    out.update({t:('data','','','') for t in data})
    return out,issued_coords


def detached(expected, source, sites, locations):
    require(source.isascii() and b'\r' not in source and source.endswith(b'\n'), 'source encoding')
    lines = source.decode('ascii').split('\n')
    cases = [i for i,s in enumerate(lines) if re.match(r'\s*case\b',s)]
    require([i+1 for i in cases] == [i for i,s in enumerate(lines) if s.lstrip().startswith('// guest ')], 'unpaired marker')
    result = []
    for (pc,(e,end,size,n,form)), i, r in zip(expected.items(),cases,rows(sites,SITE_HEADER),strict=True):
        require((r['va'],r['size'],r['ops'],r['owner'],r['mnemonic']) == (hex(pc),size,n,'',form), f'wrong geometry {pc:#x}')
        require(lines[i]==f'case {pc:#x}:' and lines[i+1]==marker(r), f'wrong case {pc:#x}')
        result.append((e,end,hex(pc),i+1))
    require(tsv('entry end pc line',result)==locations, 'noncanonical or mismatched location table')
    return {pc:line for _,_,pc,line in result}


def pc_query(pc, expected, bodies, granted, lines):
    if pc in expected:
        e,end,*_ = expected[pc]
        case = f'review.cpp:{lines[hex(pc)]}' if lines else 'candidate-no-source'
        return (hex(pc),e,end,case)
    for e,b in bodies.items():
        if any(a<=pc<z for a,z in b['ranges']):
            status = 'issued-W42-body' if e in granted else ('held-incomplete' if not b['complete'] else 'offcut')
            return (hex(pc),e,'',status)
    if any(b['ranges'][0][0]<=pc<b['ranges'][-1][1] for b in bodies.values()):
        return (hex(pc),'','','span-hole')
    return (hex(pc),'','','outside-trial')


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    for flag in ('root','baseline','roster'):
        ap.add_argument('--'+flag,type=Path,required=True)
    for flag in ('baseline-sha','baseline-catalog-sha','roster-sha'):
        ap.add_argument('--'+flag,required=True)
    ap.add_argument('--baseline-index-sha',required=True)
    ap.add_argument('--pc',action='append',type=lambda x:int(x,0),default=[])
    ap.add_argument('--post',type=Path)
    ap.add_argument('--emit',type=Path)
    ap.add_argument('--ledger',type=Path)
    group = ap.add_mutually_exclusive_group()
    group.add_argument('--name',action='append')
    group.add_argument('--va',type=lambda x:int(x,0))
    args = ap.parse_args()
    require((args.baseline_sha,args.baseline_catalog_sha,args.roster_sha)==(SITES,CATALOG,ROSTER),'unexpected pins')
    base = args.baseline
    catalog = json.loads(read(base/'generated.json',CATALOG))
    require(catalog['files']['sites.tsv']==SITES,'wrong site pin')
    index = base.parent/'INDEX.json'
    require(args.baseline_index_sha==INDEX,'wrong published W42 pin')
    signed = json.loads(read(index,INDEX))
    require(signed['integrity']['generated/generated.json']==CATALOG and signed['integrity']['generated/sites.tsv']==SITES
            and signed['input_sha256']==catalog['inputs']['client'],'index mismatch')
    labels = rows(read(args.root/'runs/sho-source-labels-913311e/labels.tsv',LABELS), LABEL_HEADER)
    bodies,granted,selected,expected,packets = projections(base.parent,args.roster,labels)
    mapping,issued_coords = published(base,catalog,labels,bodies,granted,packets)
    mapping['0x721040'] = ('held-incomplete','','','')
    lines = {}
    if args.post:
        artifacts = {p:(args.post/p).read_bytes() for p in ('review.cpp','sites.tsv','locations.tsv')}
        lines = detached(expected,*artifacts.values())
        hashes = {p:digest(raw) for p,raw in artifacts.items()}
        manifest = json.loads(read(args.post/'manifest.json','011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'))
        require(manifest['files']==hashes and manifest['scope']=='detached-source-only' and manifest['linked'] is False
                and manifest['runtime_authority'] is False and manifest['predecessor_index']==INDEX
                and manifest['roster']==ROSTER and manifest['trial']==PACKETS and manifest['entries']==len(selected)
                and manifest['rows']==len(lines), 'inconsistent inspection manifest')
        print('post_sha256',json.dumps(hashes))
        mapping.update({e:('inspection-only','','review.cpp',lines[e]) for e in selected})
    else:
        mapping.update({e:('candidate','','','') for e in selected})
    if args.ledger:
        def ledger():
            for pc,(e,_,size,ops,form) in packets.items():
                key = hex(pc)
                status,owner,path,line = issued_coords.get(key,mapping[e])
                if e in selected:
                    line = lines.get(key,'')
                yield e,span_key(bodies[e]),key,size,ops,form,status,owner,path,line
        data = tsv('trial_entry signed_ranges pc size ops mnemonic status owner file case_line',ledger())
        with args.ledger.open('xb') as f:
            f.write(data)
        print('ledger_sha256',digest(data))
    header = LABEL_HEADER+' W42_or_review owner file case_line signed_ranges'
    all_rows = [(*r.values(),*mapping[r['target']],span_key(bodies[r['target']]) if r['target'] in bodies else '') for r in labels]
    raw = tsv(header,all_rows)
    if args.emit:
        with args.emit.open('xb') as f:
            f.write(raw)
    print('crosswalk_sha256',digest(raw),'labels',len(labels),'targets',len(mapping),'inspection_pc',len(expected))
    print('labels',dict(Counter(r[7] for r in all_rows)),'targets',dict(Counter(v[0] for v in mapping.values())))
    if args.pc:
        print(tsv('pc trial_entry inspection_end detached_lookup',
                  (pc_query(pc,expected,bodies,granted,lines) for pc in args.pc)).decode(),end='')
    names = set(args.name or SAMPLES)
    matches = [r for r in all_rows if (r[5]==hex(args.va) if args.va is not None else r[2]+'.'+r[3] in names)]
    require(matches and (args.va is not None or {r[2]+'.'+r[3] for r in matches}==names),'no exact W39 match')
    print(tsv(header,matches).decode(),end='')


if __name__=='__main__':
    main()
