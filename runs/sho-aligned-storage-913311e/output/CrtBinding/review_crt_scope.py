"""Independent readback of CrtScope's physical identities and reported crossing chains (data only)."""
from array import array
from collections import Counter, deque
import csv
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys


def hard(ok,why):
    if not ok: raise ValueError(why)


def checked(path,pin):
    b=path.read_bytes(); hard(hashlib.sha256(b).hexdigest()==pin,'pin '+str(path)); return b


def rows(raw): return list(csv.DictReader(io.StringIO(raw.decode('ascii')),delimiter='\t'))
def h(s): return int(s,16) if s else 0


def check(folder,proposal):
    r=json.loads((folder/'receipt.json').read_bytes()); hard(r['authority']=='none','not a negative-only receipt')
    pc_rows=rows(checked(folder/'physical.tsv',r['digests']['physical.tsv'])); paths=rows(checked(folder/'paths.tsv',r['digests']['paths.tsv']))
    hrows=rows(checked(folder/'holds.tsv',r['digests']['holds.tsv'])); veto={h(row['pc']) for row in hrows}
    inventory={h(x['pc']):x for x in pc_rows}; local={h(p['pc']):p for p in rows(checked(proposal,'314ae0272d11acbe18282c9393f1c613ae05b83f6a107582acbfa87632828bb9'))}
    image=checked(Path('Storm Hawks Sky Race/dev/game/sho.exe'),'9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd');
    nt=struct.unpack_from('<I',image,60)[0]; count=struct.unpack_from('<H',image,nt+6)[0]; off=nt+24+struct.unpack_from('<H',image,nt+20)[0]
    data={name.rstrip(b'\0'):(size,va,rawsz,ptr) for name,size,va,rawsz,ptr in [struct.unpack_from('<8sIIII',image,off+40*i) for i in range(count)]}
    size,rva,_,raw=data[b'.text']; base=0x400000+rva; code=image[raw:raw+size]; contacts={}; census=Counter()
    for slot in (0x8a45bc,0x8a4624):
        for m in re.finditer(re.escape(struct.pack('<I',slot)),code):
            i=m.start()-2; p=base+i; op=code[i:i+2]; form='CALL' if op==b'\xff\x15' else 'JMP' if op==b'\xff\x25' else 'MOV'
            hard(form!='MOV' or op[0]==0x8b and op[1]&0xc7==5,'unknown physical form'); contacts[p]=(slot,form); census[(hex(slot),form)]+=1
    hard(len(inventory)==len(pc_rows) and contacts=={p:(h(x['slot']),x['form']) for p,x in inventory.items()},'physical contact set')
    hard(local.keys()=={p for p,x in inventory.items() if h(x['end_exclusive'])} and veto=={h(k) for k in r['held']} and
         all(set(x['reasons'].split(';'))==set(r['held'][x['pc']]) for x in hrows),'local candidates or holds differ')
    for p,row in local.items():
        x=inventory[p]; push,consumer=h(row['push']),p+9; aligned=row['service']=='aligned_allocate'; width=p-push
        hard(h(x['owner'])==h(row['owner']) and h(x['start'])==push-2*aligned and (not aligned or code[push-base-2:push-base]==b'\x6a\x10')
             and code[push-base:p-base]==bytes([106 if width==2 else 104])+h(row['size']).to_bytes(width-1,'little') and
             code[p-base+6:consumer-base]==bytes([0x83,0xc4,8 if aligned else 4]) and
             code[consumer-base:h(x['end_exclusive'])-base].hex()==x['use'],'owner, literal or consumer at '+hex(p))
    # Reconstruct ordinary adjacency independently from site rows, not the peer's graph arrays.
    gen=Path('runs/sho-transcendentals-913311e/generated')
    if r['sites']=='399daf68fc1c7c8110b3120f9edf27bd8423d8f3d0a6bb98172dc4b9e2ae8bbb': gen=Path('runs/sho-numeric-abi-913311e/generated')
    else: hard(r['sites']=='f8672ad92e2534bece855ca34156a01cedcdfa834fb5e3020db3fe76c448be93','unknown predecessor')
    sites=checked(gen/'sites.tsv',r['sites']); ends=base+size
    width=bytearray(size); fall=bytearray(size); home=array('I',[0])*size; target={}; returns=set(); calls={}
    services={h(x['va']):x['service'] for x in rows(checked(gen/'services.tsv',r['services']))}
    stream=io.BytesIO(sites); next(stream); stops={};
    for line in stream:
        a,n,_,o,m,kind,t,reason=line.rstrip(b'\n').split(b'\t'); pc=h(a); i=pc-base; owner=h(o); sz=int(n); width[i]=sz; home[i]=owner
        if kind==b'stop':
            if pc in inventory or pc in (0x694bff,0x694c05,0x694c13,0x694da1): stops[pc]=reason.decode()
        if kind==b'ret': returns.add(pc)
        if kind in (b'call',b'initializer'): calls[pc]=(h(t),pc+sz)
        if owner and kind!=b'stop' and kind!=b'ret':
            if m!=b'JMP': fall[i]=sz
            if t and kind in (b'branch',b'call',b'initializer'): target[pc]=h(t)
    def edges(p,projected):
        i=p-base
        if not 0<=i<size or not width[i]: return
        if b:=target.get(p): yield b
        n=6 if projected and p in local else fall[i]; q=p+n
        if n and q<ends and home[i] and home[i]==home[q-base]: yield q
    for p,(slot,form) in contacts.items():
        x=inventory[p]; i=p-base
        if width[i]:
            expect=('indirect-or-local-branch' if form=='JMP' else ('import:' if form=='CALL' else 'import-value:')+'MSVCR80.dll!'+('malloc' if slot==0x8a45bc else '_aligned_malloc'))
            hard(home[i]==h(x['owner']) and width[i]==6 and stops.get(p)==expect,'stale physical ownership or binding')
        else: hard('unlisted' in x['holds'].split(';'),'unlisted operand lost')
    # Verify recorded crossing chains without trusting the peer's BFS parent maps. All omitted
    # intervals must be shortest same-owner paths, and their lengths must sum to the receipt.
    cache={}
    def segment(a,z,phase):
        key=(a,z,phase)
        if key in cache:return cache[key]
        seen={a}; todo=deque([(a,0)]); owner=home[a-base]
        while todo:
            p,depth=todo.popleft()
            if p==z: cache[key]=depth; return depth
            for q in edges(p,phase):
                if q not in seen and home[q-base]==owner and not (phase and p in local):
                    seen.add(q);todo.append((q,depth+1))
        raise ValueError('absent same-owner interval '+hex(a)+'>'+hex(z))
    matched=set(); ret_count=0; graphs={}
    def straight(start):
        if start in graphs: return graphs[start]
        seen={start}; todo=[start]
        while todo:
            cur=todo.pop()
            if cur==0x89b5be: continue
            for q in edges(cur,True):
                if cur in calls and q==calls[cur][0]:continue
                if q not in seen: seen.add(q);todo.append(q)
        graphs[start]=seen;return seen
    for record in rows(checked(folder/'matched.tsv',r['digests']['matched.tsv'])):
        p,t,c,z=map(h,(record[k] for k in ('pc','target','caller','resume'))); found=set(map(h,record['returns'].split(';')))
        hard(p in local and calls.get(c)==(t,z) and code[c-base:c-base+1]==b'\xe8' and
             z==c+5 and z+struct.unpack_from('<i',code,c-base+1)[0]==t and p in straight(t),'incorrect paired caller')
        hard(found==returns.intersection(straight(p+6)) and all(code[q-base] in (0xc2,0xc3) for q in found),'missing or spurious paired RET')
        hard((p,c,z) not in matched,'duplicate matched row'); matched.add((p,c,z));ret_count+=len(found)
    heads=set(); crossing_count=0; roles=Counter(); counts=Counter()
    for row in paths:
        a,z=h(row['first']),h(row['last']); pc=h(row['pc']); phase=row['graph']=='projected'; role=row['role']; decision=row['decision']
        direction=row['direction']
        bound=((pc,h(direction[7:]),a) in matched if direction.startswith('return:') else
               pc+6==a if direction=='to' else h(inventory[pc]['start'])<=z<h(inventory[pc]['end_exclusive']))
        hard(pc in local and bound,'path endpoint does not bind collar')
        nsteps=0; cursor=a
        for item in row['crossings'].split(';') if row['crossings'] else []:
            left,right=map(h,item.split('>')); nsteps+=segment(cursor,left,phase)+1
            hard(right in edges(left,phase),'forged crossing '+item); cursor=right; crossing_count+=1
        nsteps+=segment(cursor,z,phase)
        hard(nsteps+1==int(row['nodes']),'incorrect distance at '+hex(pc)+': '+str((nsteps+1,row['nodes'])))
        if decision=='hold': heads.add(pc)
        if row['direction']=='to' and role=='prior-alloc': hard(services[z].startswith('allocate_'),'prior allocation endpoint')
        if row['direction']=='to' and role=='release': hard(services[z].startswith('release_'),'prior release endpoint')
        if row['direction']=='to' and role=='registration': hard(target.get(z)==0x694c8c,'not registration edge')
        if decision=='registration-cut': hard(pc==0x89b588 and '0x89b5be>' in row['crossings'] or (pc==0x89b588 and z==0x89b5be),'wrong exception')
        roles[role]+=1; counts[decision]+=1
    hard(heads<=veto and all(p in heads or any(x.startswith(('overlap:','owner:','ingress:','outside-registration:','independent:')) for x in r['held'][hex(p)]) for p in veto-heads),'held row without witness')
    role_rows=rows(checked(folder/'role_holds.tsv',r['digests']['role_holds.tsv'])); role_pcs={h(x['pc']) for x in role_rows}
    hard(role_pcs==heads and len(role_pcs)==20 and role_pcs<=(veto-{0x89b588}) and len(veto)==27,'role/suffix hold composition')
    root_refs=[m.start() for m in re.finditer(re.escape(struct.pack('<I',0x89b560)),image)]
    hard(root_refs==[0x4a6660] and target.get(0x89b5be)==0x694c8c and target.get(0x694c90)==0x694bed and
         code[0x89b5b9-base:0x89b5be-base]==bytes.fromhex('68d0308a00') and stops.get(0x694bff)=='import-value:MSVCR80.dll!_decode_pointer' and
         stops.get(0x694c05)=='not-near-direct-call' and stops.get(0x694c13)=='import:MSVCR80.dll!_onexit' and
         stops.get(0x694da1)=='offline:crt.constructor_dispatch','detached initializer / registration boundary')
    return dict(ok=True,receipt_sha256=hashlib.sha256((folder/'receipt.json').read_bytes()).hexdigest(),files=r['digests'],contacts=len(contacts),
        forms={k+' '+v:n for (k,v),n in census.items()},qualified=len(local),paths=len(paths),crossings=crossing_count,decisions=dict(counts),
        distinct_checked_intraowner_segments=len(cache),matched=len(matched),return_witnesses=ret_count,role_holds=len(role_pcs),held=list(map(hex,sorted(veto))),registration_stop='0x694bff',status='structural witness only; not reachability, sufficiency or approval')


if __name__=='__main__':
    print(json.dumps(check(Path(sys.argv[1]),Path(sys.argv[2])),indent=2,sort_keys=True))
