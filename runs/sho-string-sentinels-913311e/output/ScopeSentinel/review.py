"""Independent comparison of frozen graph sets and strict whole-cone literal census."""
import collections
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys

HERE=Path(__file__).resolve().parent
if hashlib.sha256((HERE/'scope.py').read_bytes()).hexdigest()!='ef3e742b61118a2e9781096870bf007817cb709453fd818744bd84342be645f6':
    raise ValueError('scope.py hash')
sys.path.insert(0,str(HERE))
import scope as s

PROPOSED='444c7c8455ee507748b2592ec8fc1ba69fe620ad578bef77750c370bef86b5ba'
PINS={36:('c528a4daa999ff371279aaf2a9128b9e9725efeb2751717255c9010e8ef8fa7a','3ac1d624609fe7f0dc2153c5eceddc1eb371608a2d01749139e1445ee2532343'),
      37:('21b8901bdbf2006b205a6ef17bc0bd68ef3fb4ce53e048686855dd28af00615b','30f0e165534d36ab0d0f813d51ed8b8ff4984b7f8f3e7b0cdd94b5fda3d2888a')}


def labels(v): return {int(x,16) for x in v}
def sealed(report): return s.sha(b''.join(struct.pack('<I',x) for x in sorted(report)))


def reconcile():
    reports={}
    for v,(our_pin,peer_pin) in PINS.items():
        ours=json.loads(s.read(HERE/f'w{v}.json',our_pin))
        peer=json.loads(s.read(HERE.parent/'NposPaths'/f'w{v}.json',peer_pin))
        s.check(peer['sites']==ours['baseline'] and peer['projected']==ours['projected'],'projection')
        s.check(ours['candidates'].keys()==peer['catalogue'].keys() and ours['approval_sha']==PROPOSED,'candidate roster')
        for key,item in ours['candidates'].items():
            other=peer['catalogue'][key]
            s.check(bool(other['hold'])==(item['role']!='probe'),'decision '+key)
            if item['owner']!='0x0':
                s.check(set(other['first_terminal'])=={p.split(':')[0] for p in item['terminals']},'local terminal '+key)
        for mode,name in (('matched','matched'),('liberal','conservative')):
            left=ours['cuts'][mode];right=peer['models'][name];delta=right['all_start_delta']
            s.check(right['roles_after']['entry']==left['entries'],'owner entries')
            for k,q in [('installer','FS-installer'),('service','service'),('roots','constructor')]:
                s.check(left['source_intersections'][k]==right['roles_after'][q],'source role '+k)
            digest={'count':left['nodes'],'sha256':left['sha256']}
            s.check(right['preimage_after']==right['preimage_before']==digest==delta['changed_origins'],'changed origins')
            s.check(delta['new_edges']==[[hex(p),hex(p+5)] for p in s.POS],'edge list')
            for pc,n in left['individual'].items():
                s.check(n==delta['per_producer'][pc]['starts']['count'],'individual count')
        reports[v]=peer
    # W37 already admits the 626a39 current-thread observation in the main-loop review.
    # Distinguish that prior difference from any projection in these four data sites.
    for mode,n in (('matched',274),('conservative',289)):
        before=reports[36]['models'][mode];after=reports[37]['models'][mode]
        src='0x42acf0'
        old=before['activation'][src]['before'];new=after['activation'][src]['before']
        s.check(old['count']==n and new['count']==n+2 and old['sha256']!=new['sha256'],'W37 main-loop review')
        s.check(not after['activation'][src]['added'] and not after['activation'][src]['selected_after'],'new main-loop ingress')
        updated=before['activation']|{src:before['activation'][src]|{'before':new}}
        s.check((before|{'activation':updated})==after,'other cross-baseline difference')
    return reports[37]


def rejected(raw):
    try:s.select(raw)
    except ValueError as e:
        s.check(str(e)=='unreviewed or noncanonical selection','wrong rejection');return
    raise ValueError('unreviewed selection accepted')


def screen_manifests(cand,img):
    raw=s.read(HERE.parent/'NposSource/proposed.tsv',PROPOSED)
    s.check(set(cand)>=s.select(raw)==s.POS.keys(),'selection')
    valid=raw.splitlines(keepends=True)[1:]
    for mask in range(16):
        sub=[r for i,r in enumerate(valid) if mask&(1<<i)]
        s.check(s.select(s.HEADER+b''.join(sub))=={int(r.split(b'\t',1)[0],16) for r in sub},'subset')
    held=0
    for p,o in cand.items():
        if p in s.POS:continue
        i=p-s.BASE;prefix=img[i:i+2];n,reg=(5,0) if prefix[0]==0xa1 else (6,{b'\x8b\x0d':4,b'\x8b\x15':8}[prefix])
        slot=s.u32(img,i+n-4);line=f'{p:#x}\t{o:#x}\t{p+n:#x}\t{slot:#x}\t{reg:#x}\n'.encode()
        rejected(s.HEADER+line);rejected(s.HEADER+b''.join(sorted([line,*valid])));held+=1
    for v in [s.HEADER+valid[0]*2,s.HEADER+b''.join(reversed(valid)),raw.replace(b'0x401750',b'0x40174f'),raw.replace(b'0x8a434c',b'0x8a4258'),raw.replace(b'0x401756',b'0x401757'),raw.replace(b'0x0\n',b'0x4\n'),raw.replace(b'\n',b'\r\n'),raw[:-1]]:rejected(v)
    return {'valid_subsets':16,'held_singletons':held,'held_mixed':held,'malformed_or_wrong_role':8}


def groups(g,peer,sites):
    # Independently group static origins by the labels newly exposed. The only
    # projected arcs are MOV fallthroughs; corridor members have one predecessor.
    corridors={}
    for p in s.POS:
        tail=set();pc=sites[p][0]
        while True:
            s.check(pc not in tail and sites[pc][1]==s.POS[p],'path role')
            pred=list(g.incoming(pc))
            s.check(not pred if not tail else pred==[prev],'foreign corridor ingress')
            tail.add(pc)
            if sites[pc][3] in (b'ret',b'stop'):break
            s.check(sites[pc][3]==b'native','corridor effect');prev=pc;pc=sites[pc][0]
        corridors[p]=tail
    all_new=set().union(*corridors.values());s.check(len(all_new)==29,'new destinations')
    ret=g.returning(g.rets);seen={};union=set()
    s.check(g.linear[0x626a3f]==6 and g.linear[0x626a40]==1 and not g.linear[0x626a46] and not ret[0x626a39] and 0x42acf0 in g.basin([0x626a39],ret),'main-loop review edge')
    for mode,gate in [('matched',ret),('conservative',None)]:
        target=peer['models'][mode]['all_start_delta'];got=collections.defaultdict(set)
        for p,tail in corridors.items():
            pc=hex(p);sources=g.basin([p],gate)
            s.check(sealed(sources)==target['per_producer'][pc]['starts']['sha256'],'per-origin SHA '+pc)
            for origin in sources:got[origin].update(tail)
        want={}
        for grp in target['groups']:
            for o in labels(grp['origins']):
                s.check(o not in want,'overlapping group');want[o]=labels(grp['new_labels'])
        s.check(dict(got)==want and all_new==labels(target['all_destinations']),'origin partition '+mode)
        union.update(got);seen[mode]={'origins':len(got),'pairs':sum(map(len,got.values())),'sha256':sealed(got)}
    s.check(len(union)==802 and union.isdisjoint(all_new),'corridor overlap')
    return union|all_new,seen


def contacts(keys,raw,img,export):
    span={};controls={};return_refs={};types=collections.Counter()
    stream=io.BytesIO(raw);next(stream)
    for row in stream:
        a,n,_,o,m,k,t,why=row[:-1].split(b'\t');p=int(a,16);q=p+int(n)
        if p in keys:span.update(dict.fromkeys(range(p,q),p))
        if m==b'CALL' and q in keys:return_refs[p]=(q,k.decode())
        if t and int(t,16) in keys:controls[p]=(int(t,16),k.decode())
    s.check(len(span)==2798 and set(span.values())==keys,'cone ownership')
    expected={0x46a236:0x5d7e80,0x46a46d:0x5d7e80,0x46d674:0x5d7e80,0x46d6df:0x5d7e80,
              0x574d9d:0x5d89ce,0x6e7e6d:0x5d8957,0x72f7bc:0x5d8fe8,0x8a5dac:0x8974b0,
              0x98ea70:0x5f4449,0x98fa86:0x5f4449}
    refs={}
    for hit in re.finditer(rb'(?=..[\x40-\x89]\0)',img,re.S):
        i=hit.start();v=s.u32(img,i)
        if v in span:refs[i+s.BASE+(0x21000 if i>=0x654000 else 0)]=v
    s.check(refs==expected,'unexpected raw contact')
    # Exact W22 numerical tokens, including unowned/blocked sources. Reject an
    # unaccounted-for literal even if the destination is not a listed key.
    pt=re.compile(b'"(?:const|ram)",(?:'+b'|'.join(sorted({str(v).encode()[:-3] for v in span}))+b')')
    pushes={0x4dead6,0x4deba1,0x4debd2,0x4dec21}
    cursor=0
    widths=s.read(export/'indexed/sho.text.jsonl.gz.widths',s.WID)
    for line in gzip.GzipFile(fileobj=io.BytesIO(s.read(export/'indexed/sho.text.jsonl.gz',s.LIST))):
        start=cursor;cursor+=line.count(b'["LOAD",')+line.count(b'["STORE",')
        pc=int(line[1:line.index(b',')])
        if pc not in pushes and not pt.search(line):continue
        _,n,m,ops=json.loads(line)
        if pc in pushes:
            s.check(n==1 and m=='PUSH' and img[pc-s.BASE]==0x51 and widths[start:cursor]==b'\x08' and ops[0][0]=='COPY' and ops[0][2]==[['register',4,4]] and ops[-1]==['STORE',None,[['space','ram',0],['register',16,4],ops[0][1]]],'wide alias')
            pushes.remove(pc)
        for code,d,args in ops:
            for node in [d,*args]:
                if not node or node[0] not in ('const','ram') or node[1] not in span:continue
                space,v,w=node;s.check(w==4 and v in keys,'interior/partial operand')
                if space=='const':
                    s.check(code=='STORE' and m=='CALL' and v==pc+n and return_refs[pc][0]==v,'unexpected constant')
                    types['resume_'+return_refs.pop(pc)[1]]+=1
                else:
                    s.check(code in ('CALL','BRANCH','CBRANCH') and controls[pc][0]==v,'unexpected RAM operand')
                    types[code+'_'+controls.pop(pc)[1]]+=1
    s.check(not pushes and cursor==len(widths) and sum(types.values())==199,'incomplete typed contacts')
    s.check(not return_refs and not controls,'unmatched reference '+str((return_refs,controls))[:240])
    return {'keys':len(keys),'bytes':len(span),'typed_contacts':types,'raw_word_to_enclosing_key':{hex(k):[hex(v),hex(span[v])] for k,v in refs.items()}}


def main():
    peer=reconcile();base=Path('runs/sho-thread-values-913311e');export=Path('runs/sho-script-owners-913311e/export')
    img=s.read(Path('Storm Hawks Sky Race/dev/game/sho.exe'),s.IMG)
    idx=json.loads(s.read(base/'INDEX.json','1309cc1515235ba174efa8a04098c1d3d73418b48c172e5661a59743cfaf034f'))
    cat=json.loads(s.read(base/'generated/generated.json',idx['integrity']['generated/generated.json']))
    owned,_,_=s.ranges(s.read(export/'functions.tsv',s.FUN));raw=s.read(base/'generated/sites.tsv',s.W37)
    fan={s.u32(img,p+1-s.BASE) for p in range(0x8974f5,0x8978b5,5)}
    near,short,_=s.raw_roles(img,owned,fan)
    switches={int(r['pc'],16):tuple(int(t,16) for t in r['targets'].split(',')) for r in s.rows(s.read(base/'generated/switches.tsv',s.SW))}
    g,_,cand,sites,_,_=s.corpus(raw,img,owned,near,short,switches,s.read(base/'generated/program.cpp',cat['files']['program.cpp']))
    keys,models=groups(g,peer,sites)
    blocked=labels(json.loads(s.read(base/'checks/service-bindings.json',idx['integrity']['checks/service-bindings.json']))['not_services'])
    s.check(len(blocked)==5609 and not keys&blocked,'denied service origin')
    result={'authority':False,'controls':screen_manifests(cand,img),'models':models,'denied_service_addresses':len(blocked),'peer_projections':2,
            'owned_first_terminals_equal':len(cand)-1,'literal_census':contacts(keys,raw,img,export)}
    print(json.dumps(result,sort_keys=True,indent=2))


if __name__=='__main__':main()
