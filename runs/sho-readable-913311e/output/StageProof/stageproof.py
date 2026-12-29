"""Offline location projection. No target source is imported, compiled or executed."""
import argparse
import bisect
import collections
import csv
import hashlib
import io
import json
import re
from pathlib import Path

INDEX = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
MANIFEST = 'ffe6b1b37a86064cd09a48f2a82e5b552b313a392e6a6b7a8b9f2adcb9d7ecdc'
CTOR = '1bc9c2fb905f3882a0844921eae3138371b02c566f200457705d0052a85e295e'
COLS = ('va','size','ops','owner','mnemonic','kind','target','reason')
CASE = re.compile(rb'^case (0x[0-9a-f]+):')

def require(ok, text):
    if not ok:
        raise ValueError(text)

def pinned(path, pin):
    b = path.read_bytes()
    require(hashlib.sha256(b).hexdigest() == pin, f'digest mismatch: {path}')
    return b

def tsv(b):
    return csv.DictReader(io.StringIO(b.decode('ascii')), delimiter='\t')

def scan(src, wanted, sites=None):
    loc = {}
    lines=enumerate(io.BytesIO(src),1)
    for n, line in lines:
        m = CASE.match(line)
        if m and (v := int(m[1],16)) in wanted:
            require(v not in loc, f'duplicate case {v:#x}')
            loc[v] = n
            if sites is not None:
                row=sites[v]
                _,meta=next(lines);_,body=next(lines)
                expected='// guest {va} size={size} ops={ops} kind={kind}'.format(**row)
                require(meta.rstrip(b'\r\n')==expected.encode('ascii'),f'{v:#x} case metadata')
                if row['kind']=='stop':
                    statement='return stop({},{},{});'.format(row['va'],json.dumps(row['mnemonic']),json.dumps(row['reason'])).encode('ascii')
                    require(body.split(b' //',1)[0].rstrip()==statement,f'{v:#x} stop expression')
                elif row['kind']=='service':
                    require(body.startswith(('local_call(m,'+row['va']+',Service::').encode('ascii')),f'{v:#x} local service body')
                elif row['kind']=='bind':
                    require(body.startswith(b'text_calls::bind('),f'{v:#x} bind body')
    return loc

def selected(b, wanted):
    stream = io.BytesIO(b)
    header = stream.readline().rstrip(b'\r\n').decode('ascii').split('\t')
    require(header in [list(COLS), [*COLS, 'line']], 'site columns')
    keys = {hex(v).encode() for v in wanted}
    result = {}
    for row in stream:
        k = row[:row.index(b'\t')]
        if k in keys:
            v = int(k,16)
            require(v not in result, f'duplicate site {v:#x}')
            result[v] = dict(zip(header,row.rstrip(b'\r\n').decode('ascii').split('\t'),strict=True))
    return result

def same(d, expected, where):
    for k,val in expected.items():
        require(d.get(k) == val, f'{where}: mismatched {k}: {d.get(k)} != {val}')

def causes(r,site):
    same(site,{k:r[k] for k in COLS if k != 'reason'},r['va'])
    cause = r['cause']
    if cause in ('emitted-stop','policy-gated','policy-unsupported'):
        same(site,{'kind':'stop','reason':r['reason']},cause)
    elif cause in ('missing-parent','wrong-parent'):
        require(site['kind'] in ('service','bind') and r['reason'].startswith('requires caller '),cause)
    elif cause == 'missing-cpu-feature':
        require(site['kind'] == 'native',cause)
    else:
        raise ValueError('unknown cause '+cause)

def projection(site, pos, projected):
    same(projected,{**site,'line':str(pos)},'projected row')

def run(a):
    w = a.baseline.parent
    idx = json.loads(pinned(w/'INDEX.json',INDEX))['integrity']
    catalog = json.loads(pinned(a.baseline/'generated.json',idx['generated/generated.json']))['files']
    manifest = json.loads(pinned(a.root/'runs/sho-native-fields-913311e/source-manifest.json',MANIFEST))['files']
    post=None
    if a.post:
        require(bool(a.post_sha),'external --post-sha required')
        post=json.loads(pinned(a.post/'review/catalog.json',a.post_sha))
        same(post,dict(schema=1,scope='static-source-review',linked_index=INDEX,source_manifest=MANIFEST,runtime_authority=False,observed_gameplay=False),'catalog')
    def review(name, pin, path):
        base=pinned(path,pin)
        if post is not None:
            require(post['files'][name]==pin, 'post receipt '+name)
            pinned(a.post/'review'/name,pin)
        return base
    def check(name):
        return json.loads(review(name,idx['checks/'+name],w/'checks'/name))
    startup,cold,ctor=(check(x+'.json') for x in ('startup','cold','constructors'))
    slots=list(tsv(review('constructors.tsv',CTOR,w/'checks/constructors.tsv')))
    coords=[]
    def mark(key,v,detail='',image='sho',role='code'):
        coords.append((key,int(v,16),image,role,detail))
    mark('startup/entry',startup['entry_va'])
    stop_rows=[]; checkpoints=[]; cold_stops=[]
    summaries={}
    for grp,n in [('frontier',startup['frontier']),*((n['name'],n) for n in startup['native_review'])]:
        prefix='startup/'+grp
        if 'entry' in n:
            require(n['review_only'] is True,grp); mark(prefix+'/entry',n['entry'])
        summaries[grp]=collections.Counter(r['cause'] for r in n['first_stops'])
        for r in n['first_stops']:
            k=f"{prefix}/stop/{r['rank']}"; mark(k,r['va'],r['cause']+'; '+r['reason']); stop_rows.append(r)
            for i,v in enumerate(r['pending_resumes']): mark(f'{k}/resume/{i}',v)
            if r['destination']: mark(k+'/destination',r['destination'])
            if r['cause'] in ('missing-parent','wrong-parent'):
                for i,v in enumerate(re.findall(r'0x[0-9a-f]+',r['reason'])): mark(f'{k}/required-caller/{i}',v)
    for r in startup['checkpoint_review']:
        k='checkpoint/'+str(r['rank'])+'/'+r['id']; im=r['image']; primary=r['primary_va']; role='code' if im=='sho' else 'foreign'
        mark(k,primary,r['if_presented']+'; '+r['mapping'],im,role)
        if im=='sho':
            require(r['mapping']=='listed' and int(primary,16)==int(r['site']['va'],16),k);checkpoints.append(r['site'])
        else: require('site' not in r and r['mapping']=='other-image',k)
        for i,v in enumerate(r['additional_evidence_vas'].split()):
            if v!='-':mark(f'{k}/additional/{i}',v,'additional evidence only',im,'context' if im=='sho' else 'foreign')
    for profile in ('structural','conditional_cold'):
        c=cold[profile];p='cold/'+profile
        for i,r in enumerate(c['frontier']):
            k=f'{p}/frontier/{i}';mark(k,r['va'],r['kind']+'; '+r['reason']);cold_stops.append(r)
            for field in ('pending_resumes','required_prior_sites'):
                for j,v in enumerate(r[field]):mark(f'{k}/{field}/{j}',v)
        for v,fac in c['services_if_their_guards_pass'].items():mark(p+'/service/'+v,v,fac)
        for v,dests in c['unpruned_branches'].items():
            mark(p+'/unpruned/'+v,v)
            for j,dest in enumerate(dests):mark(f'{p}/unpruned/{v}/{j}',dest)
        for v,row in c['pruned'].items():
            mark(p+'/pruned/'+v,v,row['premise'])
            for key in ('kept','excluded'):mark(f'{p}/pruned/{v}/{key}',row[key],row['premise'])
    facts=cold['facts']; table=facts['c_table']
    for k in ('begin','end_exclusive'):mark('cold/c_table/'+k,table[k],role='data')
    for i,v in enumerate(table['slots']):mark(f'cold/c_table/slot/{i}',v,role='code' if int(v,16) else 'null')
    mark('cold/c_table/resume',table['outer_resume'])
    for j,v in enumerate(table['callback_rets_not_reached']):mark(f'cold/c_table/return/{j}',v,'not reached')
    for v,d in facts['thunk_iat_slots'].items():mark('cold/thunk/'+v,v);mark('cold/thunk/'+v+'/slot',d,role='data')
    for j,v in enumerate(facts['header_read_sites']):mark(f'cold/header-read/{j}',v)
    mark('cold/downstream',facts['downstream_inventory_only']['va'],'inventory only')
    for j,row in enumerate(facts['zero_words']): mark(f'cold/zero-word/{j}',row['va'],role='data')
    for k in ('directory','array'):mark('cold/tls/'+k,facts['pe_tls'][k],role='data')
    require(ctor['authorized'] is False and len(slots)==ctor['roots'],'constructor authorization or count')
    require(collections.Counter(r['class'] for r in slots)==collections.Counter(ctor['classes']),'constructor classes')
    mark('constructors/gate',ctor['dispatch_gate']['site'],ctor['dispatch_gate']['reason'])
    for s in slots:
        k='constructors/'+s['slot_index'];mark(k+'/slot',s['slot_va'],s['class'],role='data');mark(k+'/root',s['root'],s['class'])
        if s['first_site']:mark(k+'/first',s['first_site'],s['first_effect'])
        if s['first_owner']:mark(k+'/owner',s['first_owner'])
        for i,v in enumerate(filter(None,s['call_path'].split('>'))):mark(f'{k}/path/{i}',v)
    by_index={int(s['slot_index']):s for s in slots}
    require(len(by_index)==len(slots),'duplicate constructor index')
    for group,cls in [('closed_roots','closed'),('open_path_roots','open-path')]:
        require(collections.Counter(ctor[group])==collections.Counter(s['root'] for s in slots if s['class']==cls),group)
    for group in ('first_not_closed_slot','first_blocked_slot'):
        r=ctor[group];slot=by_index[r['index']];same(slot,{'root':r['root']},group)
        if 'label' in r:same(slot,{'class':r['label']},group)
        if 'site' in r:same(slot,{'first_site':r['site'],'first_effect':r['effect']},group)
    for r in ctor['families_added_in_slot_order']+ctor['closed_inputs']:
        same(by_index[r['index']],{'root':r['root']},'constructor rollup')
        for j,wr in enumerate(r.get('earlier_writers',[])):
            require(wr['slot']<r['index'],'constructor earlier writer order')
            same(by_index[wr['slot']],{'root':wr['root']},'constructor earlier writer root')
            mark(f"constructors/{r['index']}/earlier-writer/{j}/cell",wr['cell'],'reported data cell only',role='data')
    first_counts=collections.Counter((s['first_site'],s['first_effect']) for s in slots)
    for r in ctor['shared_first_sites']:
        require(first_counts[(r['site'],r['effect'])]==r['roots'],'shared first site count')
    wanted={v for k,v,im,role,d in coords if im=='sho'}
    sites=selected(pinned(a.baseline/'sites.tsv',idx['generated/sites.tsv']),wanted)
    positions={}
    for band in sorted({v & ~65535 for v in wanted}):
        name=f'bands/{band:08x}.cpp'; keys={v for v in wanted if (v & ~65535)==band}
        if name not in catalog:
            require(not keys.intersection(sites),'missing source band');continue
        pin=catalog[name];require(manifest['generated/'+name]==pin,'compiler provenance')
        positions.update(scan(pinned((a.post/'generated' if a.post else a.baseline)/name,pin),keys,sites))
        if post is not None:
            rel=name[:-3]+'tsv';pr=selected(pinned(a.post/'review'/rel,post['files'][rel]),keys)
            require(pr.keys()==(sites.keys() & keys),'missing/surplus review site')
            for v,row in pr.items():projection(sites[v],positions[v],row)
    require(sites.keys()==positions.keys(),'source cases vs linked TSV')
    for r in stop_rows:causes(r,sites[int(r['va'],16)])
    for r in checkpoints:same(sites[int(r['va'],16)],r,'checkpoint')
    for r in cold_stops:
        site=sites[int(r['va'],16)]
        same(site,{'owner':r['owner']},'cold frontier')
        if r['kind'] in ('emitted-stop','policy-stop'):
            same(site,{'kind':'stop','reason':r['reason']},'cold stop')
        else:
            require(r['kind'] in ('scope-exit','unproven-header-read') and site['kind']!='stop','scope frontier is not a guest stop')
    same(sites[int(ctor['dispatch_gate']['site'],16)],{'kind':'stop','reason':ctor['dispatch_gate']['reason']},'constructor gate')
    for s in slots:
        if s['first_site']:same(sites[int(s['first_site'],16)],{'mnemonic':s['first_mnemonic'],'owner':s['first_owner']},'first effect')
    detached={}
    for domain,run_name,m_pin in [('methods','sho-detached-methods-913311e','011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'),('helpers','sho-motion-helpers-913311e','961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e'),('mixed','sho-mixed-tails-913311e','a75b758b0d3fcb320c19dfac468cd48a710b9923c50fc4694797b427d38b5ae1')]:
        src=a.root/'runs'/run_name/'sources'
        m=json.loads(review(domain+'/manifest.json',m_pin,src/'manifest.json'))
        require(m['linked'] is False,'detached source must be unlinked')
        detached[domain]=scan(review(domain+'/review.cpp',m['files']['review.cpp'],src/'review.cpp'),wanted)
    gaps=list(tsv(review('gaps.tsv',catalog['gaps.tsv'],a.baseline/'gaps.tsv')))
    bounds=sorted((int(g['start'],16), int(g['end_exclusive'],16)) for g in gaps)
    starts=[lo for lo,hi in bounds]
    rows=[]
    for key,v,im,role,d in coords:
        site=sites.get(v) if im=='sho' else None
        if role=='code':require(site is not None,key+' no physical case')
        if role in ('data','null','foreign'):require(site is None,key+' spurious active case')
        status=('linked-owned' if site['owner'] else 'linked-unowned') if site else role
        interval=None
        if role=='context' and not site:
            i=bisect.bisect_right(starts,v)-1
            if i>=0 and v < bounds[i][1]:status='gap';interval=list(map(hex,bounds[i]))
            else:status='not-a-case'
        overlay={f'review/{domain}/review.cpp':loc[v] for domain,loc in detached.items() if im=='sho' and v in loc}
        rows.append(dict(context=key,image=im,va=hex(v),role=role,status=status,gap=interval,source=f'generated/bands/{v & ~65535:08x}.cpp' if site else '',line=positions[v] if site else None,site=site,detached=overlay,detail=d))
    b=b''.join((json.dumps(r,sort_keys=True,separators=(',',':'))+'\n').encode() for r in rows)
    if a.rows:a.rows.write_bytes(b)
    return dict(scope='source coordinates only; no runtime authority',native_stages=len(startup['native_review']),first_stop_causes=summaries,cold_frontiers={k:len(cold[k]['frontier']) for k in ('structural','conditional_cold')},constructor_slots=len(slots),checkpoints=len(startup['checkpoint_review']),checkpoint_images=collections.Counter(r['image'] for r in startup['checkpoint_review']),occurrences=len(rows),distinct_active=len(sites),unlinked_context=[r for r in rows if r['role']=='context' and not r['site']],receipt_sha256=hashlib.sha256(b).hexdigest())

def controls():
    src=b'// case 0x10:\ncase 0x10:\ncase 0x11:\n';require(scan(src,{16})=={16:2},'literal source filter')
    site=dict(va='0x10',size='3',ops='1',owner='0x10',mnemonic='CALL',kind='service',target='',reason='fixture')
    stop=dict(site,cause='missing-parent',reason='requires caller 0x20');causes(stop,site)
    projection(site,2,dict(site,line='2'))
    cases={'duplicate-case':lambda:scan(src+b'case 0x10:\n',{16}),'off-by-one':lambda:projection(site,2,dict(site,line='3')),'wrong-owner':lambda:projection(site,2,dict(site,owner='0x11',line='2')),'as-emitted-stop':lambda:causes(dict(stop,cause='emitted-stop'),site),'missing-parent-on-stop':lambda:causes(dict(stop,kind='stop'),dict(site,kind='stop'))}
    stopped=dict(site,kind='stop',reason='invented')
    good=b'case 0x10:\n// guest 0x10 size=3 ops=1 kind=stop\nreturn stop(0x10,"CALL","invented");\n'
    require(scan(good,{16},{16:stopped})=={16:1},'literal emitted stop')
    cases['changed-stop-operand']=lambda:scan(good.replace(b'invented',b'different'),{16},{16:stopped})
    cases['wrong-case-kind']=lambda:scan(good.replace(b'kind=stop',b'kind=native'),{16},{16:stopped})
    for name,fn in cases.items():
        try:fn()
        except ValueError:continue
        raise ValueError('unexpected acceptance: '+name)
    return {'accepted':['literal-case','valid-parent-cut','exact-line'],'rejected':list(cases)}

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--root',type=Path,default=Path('.'));p.add_argument('--baseline',type=Path);p.add_argument('--post',type=Path);p.add_argument('--post-sha');p.add_argument('--rows',type=Path);p.add_argument('--controls',action='store_true');a=p.parse_args()
    if not a.baseline:a.baseline=a.root/'runs/sho-machine-fields-913311e/generated'
    print(json.dumps(controls() if a.controls else run(a),indent=2,sort_keys=True))
