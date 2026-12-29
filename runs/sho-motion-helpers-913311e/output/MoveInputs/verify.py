"""Literal comparison only: no decoding, evaluating or traversing guest operations."""
import argparse
import csv
import hashlib
import json
from pathlib import Path
from struct import unpack_from

OUT = Path(__file__).resolve().parent
S = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
C = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
I = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
R = '2ef674c37a07f9a6603bcd3e6dd65886ed81d910f8ebb416258b7cb26968e98a'
CALLERS = {0x431f50:0x43202c, 0x432060:0x432083, 0x4320c0:0x4320e3}
HELPERS = {0x4314f0:0x43152f, 0x431530:0x4316c7, 0x4316d0:0x431802}
ROLES = [('320','teleport',0x431f50,0xa0d348,0x4314f0,[0x431ff2]),
         ('314','seek',0x432060,0xa0d358,0x431530,[0x432070,0x43207d]),
         ('283','chase',0x4320c0,0xa0d368,0x4316d0,[0x4320d0,0x4320dd])]
# PC, base register offset, literal displacement, operation, size in bytes.
FIELDS = [
 (0x4314f6,4,0x120,'STORE',4),(0x4314ff,4,0x124,'STORE',4),
 (0x431508,4,0x128,'STORE',4),(0x431514,4,0x12c,'STORE',4),
 (0x43151d,4,0x130,'STORE',4),(0x431526,4,0x134,'STORE',4),
 (0x431614,24,0xa0,'STORE',4),(0x43161e,24,0xa4,'STORE',4),
 (0x431628,24,0xa8,'STORE',4),(0x43162e,24,0xac,'STORE',4),
 (0x431636,24,0x9c,'STORE',1),(0x431658,24,0xb0,'STORE',8),
 (0x431663,24,0xbc,'LOAD',4),(0x431669,24,0xb8,'STORE',4),
 (0x43166f,24,0xbc,'STORE',4),(0x431780,24,0x154,'LOAD',4),
 (0x43178d,24,0x154,'LOAD',4),(0x4317af,24,0x158,'STORE',4),
 (0x4317bd,24,0x15c,'STORE',4),(0x4317c5,24,0x154,'STORE',4)]
INPUTS = [(0x4314f0,16,4),(0x4314f4,0,0),(0x4314fc,0,4),(0x431505,0,8),
          (0x43150e,16,8),(0x431512,0,0),(0x43151a,0,4),(0x431523,0,8),
          (0x43155d,16,0x30),(0x4315b8,16,0x28),(0x431606,16,0x14),
          (0x43160c,16,0x18),(0x431610,16,0xc),(0x43161a,16,0x1c),
          (0x431624,16,0x20),(0x431646,16,0xc),(0x43165e,16,0x10),
          (0x4316d4,16,0xc),(0x4317a4,16,0x18),(0x4317b5,16,0x10),
          (0x431f50,16,4),(0x431f65,16,0x2c),(0x432060,16,4),
          (0x43206b,16,8),(0x432076,16,8),(0x4320c0,16,4),
          (0x4320cb,16,8),(0x4320d6,16,8)]

def require(ok, what):
    if not ok:
        raise ValueError(str(what))

def pin(path, expected):
    with path.open('rb') as f:
        require(hashlib.file_digest(f,'sha256').hexdigest()==expected,path)
    return path

def tab(path):
    with path.open('r',encoding='ascii',newline='') as f:
        yield from csv.DictReader(f,delimiter='\t')

def save(name,columns,rows):
    with (OUT/name).open('w',encoding='ascii',newline='') as f:
        w=csv.writer(f,delimiter='\t',lineterminator='\n')
        w.writerow(columns.split()); w.writerows(rows)

def memory(ops):
    # Compare operands within one instruction only; no value or register propagation.
    for kind,dst,args in ops:
        if kind not in ('LOAD','STORE'):
            continue
        require(args[0]==['space','ram',0],'space')
        ref=args[1]
        width=(dst if kind=='LOAD' else args[2])[2]
        if ref[0]=='register':
            yield ref[1],0,kind,width
        else:
            for op,out,pair in ops:
                if op!='INT_ADD' or out!=ref or ref[0]!='unique':
                    continue
                a,b=pair
                if a[0]=='const': a,b=b,a
                if a[0]=='register' and b[0]=='const':
                    require(a[2]==b[2]==ref[2]==4,'address widths')
                    yield a[1],b[1],kind,width

def rows(path,bounds,image):
    data={}
    cursor=dict.fromkeys(bounds)
    for line,text in enumerate(path.open(encoding='ascii'),1):
        entry,(pc,n,m,ops),sel,raw=json.loads(text)
        if entry not in bounds: continue
        require(pc==(cursor[entry] or entry) and pc not in data,(line,hex(pc)))
        require(image[pc-0x400000:pc-0x400000+n].hex()==raw,(line,'image'))
        cursor[entry]=pc+n
        data[pc]=(entry,line,n,m,ops,sel,raw)
    require(cursor==bounds,'range ends')
    return data

def contacts(data):
    for pc,(entry,line,n,m,ops,sel,raw) in data.items():
        for op,dst,args in ops:
            if op not in ('CALL','CALLIND','BRANCH','CBRANCH','RETURN'): continue
            ref=args[0]
            if op in ('BRANCH','CBRANCH'):
                require(ref[0]=='ram' and ref[1] in data and data[ref[1]][0]==entry,hex(pc))
            if op=='CALL': require(ref[0]=='ram' and ref[2]==4,hex(pc))
            yield pc,op,ref

def role_links(labels,seeds,parent,sites):
    calls=list(contacts(parent))
    links=[]
    for number,name,source,witness,target,pcs in ROLES:
        match=[l for l in labels if l['source']=='members' and l['scope']=='Physics' and l['name']==name and l['role']=='method']
        require([(l['line'],l['target'],l['witness']) for l in match]==[(number,hex(source),hex(witness))],name)
        require([pc for pc,k,r in calls if k=='CALL' and r[1]==target]==pcs,name)
        require([s['cells'] for s in seeds if s['entry']==hex(target)]==[','.join(map(hex,pcs))],name)
        for pc in pcs:
            row=sites[pc]
            require(parent[pc][0]==source and parent[pc][-1].startswith('e8') and row['reason']=='call-unresolved-entry' and row['target']==hex(target),hex(pc))
            links.append((43,hex(source),hex(pc),hex(target)))
    return links

def check_sites(folder,data,bounds):
    loc={int(x['pc'],16):x for x in tab(folder/'locations.tsv') if int(x['entry'],16) in bounds}
    sites={int(x['va'],16):x for x in tab(folder/'sites.tsv') if int(x['va'],16) in data}
    require(loc.keys()==sites.keys()==data.keys(),'coverage')
    for pc,(e,line,n,m,ops,sel,raw) in data.items():
        site=sites[pc]
        require(loc[pc]['entry']==hex(e) and loc[pc]['end']==hex(bounds[e]),hex(pc))
        require((site['owner'],site['size'],site['ops'],site['mnemonic'])==('',str(n),str(len(ops)),m),hex(pc))
        if m=='CALL': require(site['kind']=='stop' and site['reason'],hex(pc))
    return sites,loc

def controls():
    # Independently invented data, never mutated guest instructions.
    tmp=['unique',159,4]
    def sample(reg=76,off=3,width=2,addr=tmp):
        return [['INT_ADD',tmp,[['register',reg,4],['const',off,4]]],['STORE',None,[['space','ram',0],addr,['register',86,width]]]]
    expected=[(76,3,'STORE',2)]
    require(list(memory(sample()))==expected,'synthetic positive')
    for args in (dict(reg=72),dict(off=9),dict(width=4),dict(addr=['unique',160,4])):
        require(list(memory(sample(**args)))!=expected,'synthetic negative')
    for entry in (None,95):
        fake={1:(1,3,1,'fiction',[['CBRANCH',None,[['ram',8,4]]]],'','')}
        if entry: fake[8]=(entry,4,1,'fiction',[],'','')
        try: list(contacts(fake))
        except ValueError: continue
        raise ValueError('synthetic branch escaped')

def main():
    a=argparse.ArgumentParser()
    for k,d in [('root','.'),('baseline','runs/sho-gap-methods-913311e/generated'),('baseline-sha',S),('baseline-catalog-sha',C),('baseline-index-sha',I),('roster','runs/sho-motion-helpers-913311e/inspection.tsv'),('roster-sha',R),('post',None)]:
        a.add_argument('--'+k,default=d)
    args=a.parse_args(); controls()
    require((args.baseline_sha,args.baseline_catalog_sha,args.baseline_index_sha,args.roster_sha)==(S,C,I,R),'CLI pins')
    root=Path(args.root); baseline=root/args.baseline; base=baseline.parent
    roster=pin(root/args.roster,R); helper=roster.parent
    index=json.loads(pin(base/'INDEX.json',I).read_bytes())
    cat=json.loads(pin(baseline/'generated.json',C).read_bytes())
    require(index['integrity']['generated/sites.tsv']==cat['files']['sites.tsv']==S and index['integrity']['generated/generated.json']==C,'baseline linkage')
    pin(baseline/'sites.tsv',S)
    gap=pin(baseline/'gaps.tsv','b9724355e34aaaa057cb9af40c3ca1c67c66e45767e842d021e8d328644d7435')
    image=pin(root/'Storm Hawks Sky Race/dev/game/sho.exe','9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd').read_bytes()
    pe=unpack_from('<I',image,60)[0]; section=pe+24+unpack_from('<H',image,pe+20)[0]
    require(unpack_from('<I',image,pe+52)[0]==0x400000 and unpack_from('<8sIIII',image,section)==(b'.text\0\0\0',4859895,4096,4861952,4096),'text VA/file mapping')
    g=[x for x in tab(gap) if x['start']=='0x4314e8']
    require(len(g)==1 and g[0]['end_exclusive']=='0x431810' and hashlib.sha256(image[0x314e8:0x31810]).hexdigest()==g[0]['sha256'],'gap bytes')
    with (baseline/'sites.tsv').open('rb') as f:
        near=[l.split(b'\t') for l in f if l.startswith(b'0x431') and b'0x4314e7'<=l[:8]<=b'0x431810']
    require([r[:5] for r in near]==[[b'0x4314e7',b'1',b'3',b'0x431420',b'RET'],[b'0x431810',b'1',b'3',b'0x431810',b'PUSH']],'gap flanks')
    labels=list(tab(pin(root/'runs/sho-source-labels-913311e/labels.tsv','18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27')))
    old=root/'runs/sho-detached-methods-913311e/sources'
    manifest=json.loads(pin(old/'manifest.json','011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c').read_bytes())
    for file,digest in manifest['files'].items(): pin(old/file,digest)
    require(manifest['runtime_authority'] is False and manifest['linked'] is False,'W43 authority')
    parent=rows(pin(base/'trial/packets.jsonl','6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed'),CALLERS,image)
    sites,locations=check_sites(old,parent,CALLERS)
    seeds=list(tab(pin(helper/'seeds.tsv','32f069712665504bb20ee29febb5d17131f0577eb676141a22bda8d0fb04208c')))
    links=role_links(labels,seeds,parent,sites)
    trial=json.loads(pin(helper/'trial/index.json','b8d9ad80f049ddb78eba5f9386aa2aa1866b453816a7ea331d7e3f96a920c741').read_bytes())
    require(trial['authorized'] is False,'trial authority')
    for e,end in HELPERS.items():
        b=trial['bodies'][hex(e)]
        require(b['complete'] and b['contained'] and b['ranges']==[[e,end]],hex(e))
        require([x['ranges'] for x in tab(roster) if x['entry']==hex(e)]==[f'{e:08x}-{end-1:08x}'],hex(e))
    nested=rows(pin(helper/'trial/packets.jsonl','add9ce887885527673427bf21e07bb3ac72c13f1ef27f5069f5e5135c7a0d640'),HELPERS,image)
    bases={0x4314f0:4,0x431530:24,0x4316d0:24}
    fields=[(p,r,d,k,w) for p,row in nested.items() for r,d,k,w in memory(row[4]) if r==bases[row[0]]]
    for p,r in [(0x4316a9,4),(0x43179c,8)]:
        require(list(memory(nested[p][4]))==[(r,0x18,'LOAD',4)],hex(p))
    require(fields==FIELDS,fields)
    allrows=parent|nested
    for p,r,d in INPUTS:
        require(list(memory(allrows[p][4]))==[(r,d,'LOAD',4)],hex(p))
    for p in [0x43153f,0x4316e0]:
        require(nested[p][4]==[['COPY',['register',24,4],[['register',4,4]]]],hex(p))
    owner_file=pin(base/'export/functions.tsv','bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142')
    direct=[ref[1] for _,kind,ref in contacts(nested) if kind=='CALL']
    with owner_file.open(encoding='utf-8') as f:
        owners={int(r['entry_va'],16) for r in csv.DictReader(f,delimiter='\t') if r['thunk']=='0'}
    require(len(direct)==15 and set(direct)<=owners and owners.isdisjoint(HELPERS),'W42 owner boundary')
    if args.post:
        post=root/args.post
        published=json.loads(pin(post/'manifest.json','961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e').read_bytes())
        require(published['runtime_authority'] is False and published['linked'] is False,'W44 authority')
        for file,digest in published['files'].items(): pin(post/file,digest)
        extra,lines=check_sites(post,nested,HELPERS); sites.update(extra); locations.update(lines)
        for p,kind,ref in contacts(nested):
            site=sites[p]
            require(site['target']==(hex(ref[1]) if ref[0]=='ram' else ''),hex(p))
            require(site['reason']=={'CALL':'call-unowned-resume','CALLIND':'not-near-direct-call'}.get(kind,''),hex(p))
        require([(int(o['layer']),o['entry'],o['pc'],o['target']) for o in tab(post/'origins.tsv') if int(o['target'],16) in HELPERS]==links,'post origins')
    save('movement-links.tsv','layer entry pc target',links)
    save('fields.tsv','pc base_register_offset displacement operation width',[(hex(p),r,hex(d),k,w) for p,r,d,k,w in fields])
    save('inputs.tsv','pc base_register_offset displacement operation width',[(hex(p),r,hex(d),'LOAD',4) for p,r,d in INPUTS])
    save('records.tsv','layer entry packet_line pc bytes mnemonic selector typed_operands',[(43 if e in CALLERS else 44,hex(e),line,hex(p),raw,m,sel,json.dumps(ops,separators=(',',':'))) for p,(e,line,n,m,ops,sel,raw) in allrows.items()])
    save('control.tsv','entry pc mnemonic bytes operation space operand width source_line stop_reason',[(hex(allrows[p][0]),hex(p),allrows[p][3],allrows[p][-1],k,r[0],hex(r[1]),r[2],locations.get(p,{}).get('line',''),sites.get(p,{}).get('reason','')) for p,k,r in contacts(allrows)])
    print('OK: 6 synthetic negatives; 5 links, 20 field records, 28 input witnesses')
    for e in CALLERS|HELPERS:
        group=[x for x in allrows.values() if x[0]==e]
        print(hex(e),len(group),group[0][1],group[-1][1],sum(x[3]=='CALL' for x in group),sum(x[3].startswith('J') for x in group))

if __name__=='__main__': main()
