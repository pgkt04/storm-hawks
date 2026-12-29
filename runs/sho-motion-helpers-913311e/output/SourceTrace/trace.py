"""Static source coordinates only. No guest instruction evaluation or dispatch."""
from pathlib import Path
from collections import Counter, defaultdict
from hashlib import sha256
import argparse, csv, json

OUT = Path(__file__).resolve().parent
BASE = ('771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b',
        '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7',
        '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23',
        '2ef674c37a07f9a6603bcd3e6dd65886ed81d910f8ebb416258b7cb26968e98a')
PINS = {
 'labels.tsv':'18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27',
 'export/functions.tsv':'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142',
 'trial/packets.jsonl':'6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed',
 'inspection.tsv':'d6d7953a5f91c9f5e80cc80616a5b0dfa9ac5d1840dadf8848bbe21d4d531a0a',
 'sources/manifest.json':'011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c',
 'seeds.tsv':'32f069712665504bb20ee29febb5d17131f0577eb676141a22bda8d0fb04208c',
 'secondary.tsv':'6017ec3a5e51d863f14b8384c63ebc81832b1c3d6832b826a9a6a7bfdba0fefa',
 'primary44':'add9ce887885527673427bf21e07bb3ac72c13f1ef27f5069f5e5135c7a0d640',
 'secondary44':'3f780ada9e77edb1c36d7b80de350457dfcb7d77866b9a04494175fb59262681'}

def check(ok, why):
    if not ok: raise ValueError(why)

def sealed(p, digest):
    with p.open('rb') as f:
        h=sha256()
        for block in iter(lambda:f.read(1<<20),b''): h.update(block)
    check(h.hexdigest()==digest,str(p))
    return p

def rows(p):
    with p.open(encoding='ascii',newline='') as f: yield from csv.DictReader(f,delimiter='\t')

def tsv(header, data):
    return (header.replace(' ','\t')+'\n'+''.join('\t'.join(map(str,r))+'\n' for r in data)).encode('ascii')

def roster(p):
    return {int(r['entry'],16):int(r['ranges'].split('-')[-1],16)+1 for r in rows(p)}

def coordinate(lines,n,pc):
    check(1<=n<=len(lines) and lines[n-1]==f'case {pc:#x}:', ('case',n,hex(pc)))

def direct(size,raw,ops):
    opcode,out,args=ops[-1]
    check(size==5 and len(raw)==10 and raw.startswith('e8') and opcode=='CALL' and out is None and len(args)==1,'not direct')
    kind,target,width=args[0]
    check(kind=='ram' and width==4 and type(target) is int,'bad direct operand')
    return target

def equality(a,b): check(a==b,'origin relation mismatch')

def controls():
    def reject(fn,*args):
        try: fn(*args)
        except ValueError: return
        raise AssertionError('control admitted')
    coordinate(['case 0x12:','case 0x13:'],1,18)
    reject(coordinate,['case 0x12:','case 0x13:'],2,18)
    reject(coordinate,['case 0x12:'],0,18)
    for kind,width in [('register',4),('ram',8)]:
        reject(direct,5,'e800000000',[['CALL',None,[[kind,20,width]]]])
    pair=[(43,10,12,20),(43,10,17,20)]
    for invalid in (pair[:1],pair+[pair[0]],pair[::-1],[(43,10,12,19),pair[1]]): reject(equality,invalid,pair)

def main():
    ap=argparse.ArgumentParser()
    for k in ['root','baseline','roster','post']: ap.add_argument('--'+k,type=Path,required=k!='post')
    for k in ['baseline','baseline-catalog','baseline-index','roster']: ap.add_argument('--'+k+'-sha',required=True)
    a=ap.parse_args(); controls()
    check((a.baseline_sha,a.baseline_catalog_sha,a.baseline_index_sha,a.roster_sha)==BASE,'pin set')
    runs=a.root/'runs'; old=a.root/a.baseline; prev=old.parent
    lbl=runs/'sho-source-labels-913311e'; parents=runs/'sho-detached-methods-913311e'
    inspect=a.root/a.roster; helpers=inspect.parent
    for p,h in zip((old/'sites.tsv',old/'generated.json',prev/'INDEX.json',inspect),BASE): sealed(p,h)
    def pin(root,key): return sealed(root/key,PINS[key])
    owned={int(r['entry_va'],16) for r in rows(pin(prev,'export/functions.tsv'))}
    roots=roster(pin(parents,'inspection.tsv')); nested=roster(inspect)
    check((len(roots),len(nested))==(95,27) and not (owned & (roots.keys()|nested.keys()) or roots.keys() & nested.keys()),'entry domains')
    aliases=defaultdict(list)
    for n,r in enumerate(rows(pin(lbl,'labels.tsv')),2):
        e=int(r['target'],16)
        if e in roots: aliases[e].append((n,*r.values()))
        check(e not in nested,'unexpected direct label')
    check(aliases.keys()==roots.keys(),'missing label')
    records={}; byentry=defaultdict(list); links=[]; calls={}; last=[]
    for layer,path,domain in [(43,pin(prev,'trial/packets.jsonl'),roots),(44,sealed(helpers/'trial/packets.jsonl',PINS['primary44']),nested),(44,sealed(helpers/'second/packets.jsonl',PINS['secondary44']),nested)]:
        with path.open(encoding='ascii') as f:
            for line,text in enumerate(f,1):
                e,(pc,size,m,ops),sel,raw=json.loads(text)
                if layer==43 and e not in domain: continue
                check(e in domain and e<=pc<domain[e] and pc not in records,'packet domain')
                records[pc]=(e,domain[e],layer,path.parent.name,line,size,m,ops,raw)
                byentry[e].append(pc)
                if m=='CALL' and raw.startswith('e8'):
                    t=direct(size,raw,ops); calls[pc]=t
                    if t not in owned: links.append((layer,e,pc,t))
                    if path.parent.name=='second': last.append((pc,t))
    links.sort(key=lambda r:(r[0],r[2]))
    check(last==[(0x52c974,0x52bf80)] and last[0][1] in owned,'second closure')
    check(len(records)==4758 and all(e in records and records[e][0]==e for e in roots.keys()|nested.keys()),'record count')
    expected=[]
    for layer,key in [(43,'seeds.tsv'),(44,'secondary.tsv')]:
        for r in rows(pin(helpers,key)):
            for cell in r['cells'].split(','):
                pc=int(cell,16); expected.append((layer,records[pc][0],pc,int(r['entry'],16)))
    equality(links,sorted(expected,key=lambda r:(r[0],r[2])))
    check(Counter(r[0] for r in links)=={43:45,44:1} and {r[-1] for r in links}==nested.keys(),'link coverage')
    origins=tsv('layer entry pc target',[(l,hex(e),hex(pc),hex(t)) for l,e,pc,t in links])
    lines={}; stops=defaultdict(list); unresolved=defaultdict(list)
    def source(folder,layer):
        meta=json.loads((folder/'manifest.json').read_bytes())
        check(meta['linked'] is False and meta['runtime_authority'] is False,'non-grant')
        def file(name): return sealed(folder/name,meta['files'][name])
        if layer==44: equality(file('origins.tsv').read_bytes(),origins)
        text=file('review.cpp').read_text('ascii').splitlines()
        pcs={pc for pc,r in records.items() if r[2]==layer}
        seen=set()
        for r in rows(file('locations.tsv')):
            pc=int(r['pc'],16); n=int(r['line'])
            check(pc in pcs and pc not in seen and (r['entry'],r['end'])==tuple(map(hex,records[pc][:2])),'location')
            coordinate(text,n,pc); lines[pc]=n; seen.add(pc)
        check(pcs==seen,'location coverage')
        for r in rows(file('sites.tsv')):
            pc=int(r['va'],16); seen.remove(pc)
            e,end,w,stage,line,size,m,ops,raw=records[pc]
            check((r['owner'],r['mnemonic'],r['size'],r['ops'])==('',m,str(size),str(len(ops))),'site')
            if r['kind']=='stop': stops[e].append((pc,r['reason']))
            if r['reason']=='call-unresolved-entry': unresolved[e].append(pc)
            if m=='CALL':
                check(r['kind']=='stop','call authority')
                if pc in calls: check(r['target']==hex(calls[pc]),'destination')
                if pc in calls and calls[pc] in nested:
                    n=lines[pc]
                    check(text[n+1]=='return stop('+hex(pc)+',"CALL","call-unresolved-entry"); // '+json.dumps(ops,separators=(',',':')),'literal stop')
        check(not seen,'site coverage')
        equality(sorted(pc for e in unresolved for pc in unresolved[e] if records[pc][2]==layer),[pc for l,e,pc,t in links if l==layer])
    pin(parents,'sources/manifest.json'); source(parents/'sources',43)
    if a.post:
        sealed(a.root/a.post/'manifest.json','961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e')
        source(a.root/a.post,44)
        check(sum(len(stops[e]) for e in nested)==123,'nested stop count')
    def case(pc): return lines.get(pc,'')
    def first(e):
        if not stops[e]: return ('','','')
        pc,reason=min(stops[e]); return (hex(pc),case(pc),reason)
    def origin(pc):
        e,end,w,stage,line,size,m,ops,raw=records[pc]
        return (hex(pc),line,case(pc),raw,hex(calls[pc]))
    def destination(t): return (records[t][3],records[t][4],case(t),*first(t))
    paths=[]; indices=[]
    for e in sorted(roots):
        for label in aliases[e]:
            indices.append((*label,case(e),*first(e),hex(min(unresolved[e])) if unresolved[e] else '',len(unresolved[e])))
            for pc in sorted(unresolved[e]):
                t=calls[pc]; extra=[p for layer,entry,p,u in links if layer==44 and entry==t]
                for p in extra or [None]:
                    tail=(*origin(p),*destination(calls[p])) if p else ('',)*11
                    paths.append((*label,case(e),*first(e),*origin(pc),*destination(t),*tail))
    check(len(paths)==45 and sum(bool(r[-6]) for r in paths)==2,'context count')
    key='labels_line source line scope name role target witness entry_case first_stop first_case reason'
    cols='pc packet_line call_case bytes helper stage helper_line helper_case helper_first_stop helper_first_case helper_reason'
    prefix='post-' if a.post else ''
    for name,data in [('origins.tsv',origins),('roles.tsv',tsv(key+' first_unresolved uses',indices)),('paths.tsv',tsv(key+' '+cols+' '+' '.join('next_'+x for x in cols.split()),paths)),('records.tsv',tsv('entry stage packet_line pc case',[(hex(e),records[pc][3],records[pc][4],hex(pc),case(pc)) for e in sorted(nested) for pc in sorted(byentry[e])]))]:
        dest=OUT/(prefix+name)
        if dest.exists(): equality(dest.read_bytes(),data)
        else: dest.write_bytes(data)
    print('origins',sha256(origins).hexdigest(),'contexts',len(paths),'first stops before unresolved',sum(bool(unresolved[e]) and min(stops[e])[0]<min(unresolved[e]) for e in roots),'post',bool(a.post))

if __name__=='__main__': main()
