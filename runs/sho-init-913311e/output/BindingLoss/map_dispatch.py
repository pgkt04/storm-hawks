"""Static join of selected W1/W4/W5 records. No PE, translated code, or project imports."""
from collections import Counter, defaultdict
import csv
import gzip
import hashlib
import json
import mmap
from pathlib import Path
import re
import struct

W1 = Path('runs/sho-wave1-913311e/output')
W4 = Path('runs/sho-whole-913311e/generated')
W5 = Path('runs/sho-bringup-913311e/export')
G5 = W5.parent/'generated'
OUT = Path(__file__).parent
SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
APP, ROOT, ADD, GROUP = 0x42f170, 0x6233b0, 0x623e00, 0x623010
OWNERS = {APP:'App', ADD:'add', GROUP:'group', 0x426650:'Device', 0x42f830:'Script',
          0x42c040:'Finale', 0x65a770:'script_jobs', 0x657380:'script_provider'}
JOB = {'method': (0x65a6a0,0x65a6d1,0x8cabd8), 'provider': (0x65a6f0,0x65a709,0x8cabe0),
       'type': (0x65a720,0x65a739,0x8cabe8)}
REG = {i*4:r for i,r in enumerate('EAX ECX EDX EBX ESP EBP ESI EDI'.split())}
if not __debug__:
    raise RuntimeError('Assertions required')


def num(x): return int(x,16)
def sha(b): return hashlib.sha256(b).hexdigest()
def table(p):
    with p.open(encoding='utf8', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')


def save(name, rows):
    with (OUT/name).open('w',encoding='utf8',newline='') as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0]),delimiter='\t',lineterminator='\n')
        w.writeheader()
        w.writerows(rows)


def site(va, newer=False):
    # Only seek the requested VA in the numerically sorted W4 or W5 ledger.
    sites = sites5 if newer else sites4
    lo,hi = sites.find(b'\n')+1,len(sites)
    while lo<hi:
        mid=(lo+hi)//2
        start=sites.rfind(b'\n',lo-1,mid)+1
        end=sites.find(b'\n',mid)
        assert lo<=start<=mid<=end
        pc=num(sites[start:sites.find(b'\t',start)])
        if pc==va:
            _,size,n,owner,m,k,t,r=sites[start:end].decode().rstrip('\r').split('\t')
            if va in ins:
                a,s,mnem,ops=ins[va]
                assert (pc,int(size),int(n),m)==(a,s,len(ops),mnem), hex(va)
            return dict(owner=owner,kind=k,target=t,reason=r)
        if pc<va: lo=end+1
        else: hi=start
    return None


def page(va,rights):
    base=va & ~4095
    if base not in pages:
        symbol=f'page_{base:x}'.encode()
        tag=f'    {{0x{base:x}, Rights::{rights}, '.encode()
        assert data.find(tag)>=0,hex(va)
        if data.find(tag+b'{}},')!=-1:
            buf=b''
        else:
            assert data.find(tag+b'prefix('+symbol+b')},')!=-1,hex(va)
            a=data.find(b'constexpr pcode::u8 '+symbol+b'[] =')
            assert a>=0
            literals=data[a:data.find(b';',a)]
            chunks=literals.splitlines()[1:]
            assert chunks and all(re.fullmatch(rb'    "(?:\\x[0-9a-f]{2})+"',s) for s in chunks)
            buf=bytes.fromhex(b''.join(re.findall(rb'\\x(..)',literals)).decode())
            assert 0<len(buf)<=4096
        pages[base]=(buf.ljust(4096,b'\0'),rights)
    buf,policy=pages[base]
    assert rights==policy
    return buf


def word(va,rights='read'):
    assert va%4==0
    return struct.unpack_from('<I',page(va,rights),va%4096)[0]


def literal(va):
    buf=page(va,'read'); k=va%4096
    return buf[k:buf.index(b'\0',k)].decode('ascii')


def load_listing(body_owners, single):
    # Only decode selected inclusive components and isolated edge witnesses.
    intervals=defaultdict(list)
    for owner in body_owners:
        for lo,hi in ranges[owner]:
            assert lo>>16==hi>>16
            intervals[lo & ~65535].append((lo,hi,owner))
    for va in single:
        intervals[va & ~65535].append((va,va,None))
    base=W5/'indexed/sho.text.jsonl.gz'
    idx=json.loads((base.parent/'index.json').read_bytes())
    assert idx['sha256']==SHA
    bands={num(r['band_va']):r for r in table(base.with_suffix('.gz.tsv'))}
    with base.open('rb') as f:
        for band,spans in sorted(intervals.items()):
            r=bands[band]; f.seek(int(r['file_offset'])); z=f.read(int(r['compressed_bytes']))
            h=sha(z); assert h==idx['bands'][f'0x{band:08x}']
            used_bands[hex(band)]=h
            text=gzip.decompress(z); pos=0
            for lo,hi,owner in sorted(spans,key=lambda x:x[0]):
                if lo in ins and owner is None: continue
                key=b'['+str(lo).encode()+b','
                pos=0 if text.startswith(key) else text.index(b'\n'+key,max(pos-1,0))+1
                pc=lo
                while pc<=hi:
                    end=text.index(b'\n',pos); row=json.loads(text[pos:end]); pos=end+1
                    assert row[0]==pc and row[1]>0 and pc not in ins, hex(pc)
                    ins[pc]=row
                    if owner is not None: bodies[owner].append(pc)
                    pc+=row[1]
                if owner is not None: assert pc==hi+1
            if band==0x650000:
                assert b'\n['+str(0x6564c0).encode()+b',' not in text


def direct(pc):
    op,_,args=ins[pc][3][-1]
    assert op=='CALL' and args[0][0]=='ram', hex(pc)
    return args[0][1]


def call(pc,dst):
    assert direct(pc)==dst,hex(pc)
    new=site(pc,True); assert new and new['target']==hex(dst),hex(pc)
    row=site(pc)
    if row is not None: assert row['target']==hex(dst),hex(pc)
    return row


def push(pc):
    _,_,m,ops=ins[pc]
    assert m=='PUSH' and ops[0][0]=='COPY' and ops[-1][0]=='STORE'
    return ops[0][2][0]


def store_esi(pc,vt):
    ops=ins[pc][3]
    return len(ops)==2 and ops[0][0]=='COPY' and ops[0][2]==[['const',vt,4]] and ops[1]==[
        'STORE',None,[['space','ram',0],['register',24,4],ops[0][1]]]


def target(va):
    def status(row):
        if row is None: return 'unlisted'
        if not row['owner']: return 'orphan'
        return 'entry' if row['owner']==hex(va) else 'interior'
    w5=status(site(va,True)); symbol=f'fn_{va:08x}'
    assert (w5=='entry')==(va in ranges)==(symbol in symbols),hex(va)
    return dict(slot_value=hex(va),w4_status=status(site(va)),w5_status=w5,
                w5_symbol=symbol if symbol in symbols else '')


def root_add(owner):
    body=bodies[owner]
    j,=[i for i,pc in enumerate(body) if ins[pc][3] and ins[pc][3][-1][0]=='CALL' and direct(pc)==ADD]
    root,eax,add=body[j-2:j+1]
    call(root,ROOT); assert push(eax)==['register',0,4]
    row=call(add,ADD)
    pushes=[pc for pc in body[:j-2] if ins[pc][2]=='PUSH']
    name,obj=pushes[-2:]
    assert push(name)[0]=='const'
    return root,add,hex(push(name)[1]),push(obj),obj,row


def registrations():
    rows=[]; found=set()
    for t in cold['tasks']:
        name=t['task']; reg=num(t['registering_function']); vt=num(t['vtable']); init=num(t['init'])
        get,add,n,obj,at,w4=root_add(reg)
        assert literal(num(n))==name and word(vt)==init and word(vt+8)==num(t['tick'])
        slot=root=via=write=None
        if name=='GUI/Alerts':
            via=0x425e01; call(via,reg); recv=obj[1]; write=0x46e3f9
            assert obj[0]=='const' and ins[write][3]==[['COPY',['ram',recv,4],[['const',vt,4]]]]
        elif name=='Device/ServerDiscovery':
            via=0x48fb52; call(via,reg); recv=None
            assert ins[0x48fb50][3]==[['COPY',['register',4,4],[['register',0,4]]]]
        elif t['crt_slot']:
            root=reg; slot=num(t['crt_slot']); assert obj[0]=='const' and (root,add,ADD) in edges
            recv=obj[1]; assert word(recv,'read_write')==vt
        else:
            (root,via,_),=[e for e in edges if e[0] in task_roots and e[2]==reg]
            slot=task_roots[root]; call(via,reg)
            assert via==root+5
            op,dest,args=ins[root][3][0]
            assert op=='COPY' and dest==['register',4,4] and args[0][0]=='const'
            recv=args[0][1]
        if obj[0]=='register':
            assert obj==['register',24,4]
            write,=[pc for pc in bodies[reg] if store_esi(pc,vt)]
            assert any(ins[pc][3]==[['COPY',['register',24,4],[['register',4,4]]]] for pc in bodies[reg] if pc<write)
            assert write<get
        if recv is not None: page(recv,'read_write')
        if root is not None:
            assert slot==task_roots[root] and word(slot)==root and roots[slot]==root
            found.add(root)
            assert site(via or add,True)['owner']==hex(root)
            assert f'fn_{root:08x}' in symbols
        assert f'fn_{reg:08x}' in symbols
        assert site(add,True)['owner']==hex(reg) and site(add,True)['kind']=='call'
        rows.append(dict(task=name,crt_slot=hex(slot) if slot else '',root=hex(root) if root else '',constructor_call=hex(via) if via else '',
                         registrar=hex(reg),receiver_push=hex(at),receiver=hex(recv) if recv else 'heap_if_allocated',
                         vptr_source=hex(write) if write else 'initial_rw_word',name_va=n,get_root=hex(get),add=hex(add),
                         w4_add=(w4['reason'] or w4['kind']) if w4 else 'unlisted',w5_add=site(add,True)['kind'],vtable_ro=hex(vt),**target(init)))
    assert found==set(task_roots) and len(found)==16 and len(rows)==18
    return rows


def groups():
    body=bodies[APP]; out=[]; previous=None
    for i,pc in enumerate(body):
        if ins[pc][2]!='CALL' or ins[pc][3][-1][0]!='CALL' or direct(pc)!=ADD: continue
        get,eax=body[i-2:i]; call(get,ROOT); call(pc,ADD); assert push(eax)==['register',0,4]
        args=[push(p) for p in body[:i-2] if ins[p][2]=='PUSH'][-(4 if previous else 3):]
        assert all(x[0]=='const' for x in args) and args[0][1]==args[-1][1]==0
        name=literal(args[-2][1]); rule=literal(args[1][1]) if previous else ''
        if previous: assert rule=='>'+previous
        out.append(dict(add=hex(pc),name=name,name_va=hex(args[-2][1]),rule=rule,rule_va=hex(args[1][1]) if previous else None))
        previous=name
    assert [x['name'] for x in out]=='Device Script Camera Canvas World Flora Facade Lens GUI Debug Finale'.split()
    return out


def jobs():
    counts=Counter(); out=[]; examples=[]; ledger=Counter(); missing=[]
    for r in bindings:
        kind=r['kind']; root=num(r['registration_va']); slot=num(r['crt_slot_va']); reg=num(r['registrar_va'])
        assert reg==JOB[kind][0] and word(slot)==roots[slot]==root and root in ranges
        via,=[pc for a,pc,b in edges if a==root and b==reg]
        assert any(lo<=via<=hi for lo,hi in ranges[root]); old=call(via,reg); counts[kind]+=1
        new=site(via,True); assert new['owner']==hex(root) and new['kind']=='call',hex(via)
        ledger[(old['reason'] or old['kind']) if old else 'unlisted']+=1
        if old is None: missing.append(dict(root=hex(root),site=hex(via),registrar=hex(reg)))
        assert f'fn_{root:08x}' in symbols and f'fn_{reg:08x}' in symbols
        if kind=='provider':
            dst=num(r['target_va']); assert push(root)==['const',dst,4] and via==root+20
            assert literal(push(root+5)[1])==r['member'] and literal(push(root+10)[1])==r['module']
            insn=ins[root+15][3][0]; assert insn[0]=='COPY' and insn[1]==['register',4,4] and insn[2][0][0]=='const'
            recv=insn[2][0][1]; page(recv,'read_write')
            examples.append(dict(name=r['module']+'.'+r['member'],slot=hex(slot),root=hex(root),receiver=hex(recv),
                                 callback_argument=hex(dst),w5_entry=dst in ranges))
    assert counts=={'provider':9,'method':136,'type':93}
    for kind,(reg,store,vt) in JOB.items():
        assert store_esi(store,vt)
        base,=[pc for pc in bodies[reg] if ins[pc][2]=='CALL' and direct(pc)==0x65a4e0]
        call(base,0x65a4e0)
        out.append(dict(kind=kind,crt_registrations=counts[kind],registrar=hex(reg),base_call=hex(base),
                        vptr_store=hex(store),slot_ro=hex(vt+4),**target(word(vt+4))))
    return dict(w4_registrar_call_status=dict(ledger),w4_unlisted=missing,w5_owned_registrar_calls=sum(counts.values()),
                vslot4=out,provider_callback_arguments=examples)


def load_from(pc,reg):
    # Identify a single base+constant dword read. This is local syntax, not a reaching-definition analysis.
    ops=ins[pc][3]
    if len(ops) not in (2,3) or ops[-2][0]!='LOAD' or ops[-1]!=['COPY',reg,[ops[-2][1]]]: return None
    base=ops[-2][2][1]; disp=0
    if len(ops)==3:
        kind,dest,(src,offset)=ops[0]
        if kind!='INT_ADD' or dest!=base or offset[0]!='const': return None
        base,disp=src,offset[1]
    return (base,disp) if base[0]=='register' else None


def operand(body,i,op):
    if op[0]=='ram':
        assert 0x8a4000<=op[1]<0x8a4a48 and word(op[1])==0
        return 'iat_memory',hex(op[1]),''
    assert op[0]=='register'
    va=body[i]
    if va in (0x623e4f,0x623f00):
        assert op==['register',12,4]
        return 'iat_via_ebx','0x8a46b0','0x623e3e'
    expr=REG[op[1]]; reads=[]
    for j in range(i-1,max(i-9,-1),-1):
        pc=body[j]; _,_,m,ops=ins[pc]
        if m.startswith('J') or m in ('CALL','RET'): break
        if not any(dst==op for _,dst,_ in ops): continue
        read=load_from(pc,op)
        if not read: break
        dest=REG[op[1]]; op,disp=read; reads.append(hex(pc))
        expr=expr.replace(dest,'['+REG[op[1]]+(f'+{disp:#x}' if disp else '')+']',1)
        if len(reads)==2: break
    return 'register_indirect',expr,','.join(reversed(reads))


def transfers():
    unresolved=[]; stops=[]; coverage={}
    for owner,label in OWNERS.items():
        body=bodies[owner]; kinds=Counter()
        for i,pc in enumerate(body):
            _,_,m,ops=ins[pc]; flow=[o for o in ops if o[0] in ('CALLIND','BRANCHIND')]
            if flow:
                row=site(pc); new=site(pc,True)
                assert row['owner']==new['owner']==hex(owner) and row['kind']==new['kind']=='stop' and len(flow)==1
                arg=flow[0][2][0]; assert ops[0][0]=='COPY' and ops[0][1]==arg
                src=ops[0][2][0]; kind,expr,reads=operand(body,i,src); kinds[kind]+=1
                unresolved.append(dict(scope=label,owner=hex(owner),site=hex(pc),resume=hex(pc+ins[pc][1]),
                                       transfer=flow[0][0],operand=REG[src[1]] if src[0]=='register' else f'[{src[1]:#x}]',
                                       form=kind,local_source=expr,load_sites=reads,w4_reason=row['reason'],w5_reason=new['reason'],status='unresolved'))
            elif m=='CALL':
                row=call(pc,direct(pc))
                new=site(pc,True)
                if 'stop' in (row['kind'],new['kind']):
                    stops.append(dict(scope=label,site=hex(pc),target=row['target'],w4=row['reason'] or row['kind'],w5=new['reason'] or new['kind']))
        coverage[label]=dict(ranges=[[hex(x),hex(y)] for x,y in ranges[owner]],instructions=len(body),indirect=dict(kinds))
    return unresolved,coverage,stops


def route_evidence(rows,rules,script):
    # Singleton values of immutable slots, never singleton target claims about mutable receivers.
    by_group={r['name']:r['add'] for r in rules}
    routes=[]; cells=[]
    for r in rows:
        if r['w5_symbol']:
            cells.append(dict(source=r['task'],slot=r['vtable_ro'],value=r['slot_value'],symbol=r['w5_symbol']))
        if r['task'] in ('Device/App','Script/App','Finale/App'):
            group=r['task'].split('/')[0]
            assert r['crt_slot'] and r['w5_symbol'] and r['w5_add']=='call'
            routes.append(dict(task=r['task'],status='unresolved',rule_install=by_group[group],
                               conditional_path=['0x42f2ce','0x6230d7','0x6230d7'],
                               receiver_if_registered=r['receiver'],slot_if_unchanged=r['vtable_ro'],
                               blockers=['constructor_checkpoint','registration_success','live_root_and_subgroup',
                                         'sorted_snapshot_membership','prior_results','receiver_lifetime_and_vptr']))
    assert len(routes)==3
    for job in script['vslot4']:
        if job['w5_symbol']:
            cells.append(dict(source='job/'+job['kind'],slot=job['slot_ro'],value=job['slot_value'],symbol=job['w5_symbol']))
    cells.append(dict(source='root_or_group',slot='0x8c64f8',value=hex(GROUP),symbol=f'fn_{GROUP:08x}'))
    return dict(unresolved_routes=routes,linked_ro_cells=cells,
                scope='Each value is exact for a named read-only cell only. No receiver, path, or call-site set is proved.')


def run():
    raw=(W5/'functions.tsv').read_bytes()
    assert sha(raw)=='e802a8a0960dc9f8bfb683ed6e2d5f61decf08660b5b3050b47f6c4fd9d1222e'
    assert sha((W5/'indexed/index.json').read_bytes())=='87ada2d5afdd7a49ee16db03969c08181fc8996d96db2f3b7edae0c3202a9265'
    assert cold['image_sha256']==SHA==json.loads((W4/'image_data.json').read_bytes())['image_sha256']
    for r in csv.DictReader(raw.decode().splitlines(),delimiter='\t'):
        ranges[num(r['entry_va'])]=[tuple(map(num,v.split('-'))) for v in r['inclusive_ranges'].split(';')]
    bodies_needed=set(OWNERS)|{num(t['registering_function']) for t in cold['tasks']}|set(task_roots)|{ROOT,0x623340}
    bodies_needed.update(x[0] for x in JOB.values())
    bodies_needed.update(num(r['registration_va']) for r in bindings if r['kind']=='provider')
    one={pc for a,pc,b in edges if b in {x[0] for x in JOB.values()} and a not in bodies_needed}
    direct_links={0x401611:APP,0x62317e:0x694fd8,0x694da1:0x69572e,0x425e01:0x46e3a0,0x48fb52:0x48f900,
                  0x44cc2c:0x65a950,0x65ab79:0x65a770,0x65ab64:0x6e9600,0x65ab74:0x716970}
    load_listing(bodies_needed,one|set(direct_links)|{0x401890,0x48fb50,0x496b30})
    for a,b in direct_links.items(): call(a,b)
    assert ins[0x401890][3][0][2]==[['ram',0x8a46b0,4]] and site(0x401890)['reason']=='import:MSVCR80.dll!strchr'
    assert ins[0x623e3e][3]==[['COPY',['register',12,4],[['ram',0x8a46b0,4]]]] and word(0x8a46b0)==0
    assert site(0x623e3e,True)['reason']=='import-value:MSVCR80.dll!strchr'
    call(0x42f2c3,ROOT); call(0x6233f0,0x623340); call(0x623ebe,0x623340); call(0x624073,0x623340)
    assert ins[0x623402][3]==[['COPY',['register',0,4],[['const',0xa67c08,4]]]]
    assert word(0xa67c08,'read_write')==word(0xa67c54,'read_write')==0
    assert store_esi(0x62336b,0x8c64f8) and word(0x8c64f8)==GROUP
    assert site(0x6564c0) is None and not any(lo<=p<=hi for rr in ranges.values() for lo,hi in rr for p in (0x6564c0,0x496b30))
    rows=registrations(); rules=groups(); script=jobs(); unresolved,coverage,stops=transfers()
    routes=route_evidence(rows,rules,script)
    print('W4 omitted',script['w4_unlisted'],'linked cells',len(routes['linked_ro_cells']))
    summary=dict(image_sha256=SHA,mode='static_evidence_only',indirect_grants=[],closed_dispatch_sets=[],
                 root=dict(site='0x42f2ce',getter='0x6233b0',receiver_rw='0xa67c08',guard_rw='0xa67c54',
                           ctor='0x623340',write='0x62336b',vslot0_ro='0x8c64f8',**target(GROUP)),
                 conditional_sites={'0x6230d7':'mutable copied receiver vector, vslot 0',
                                    '0x6240f0':'new insertion and original group +0x48 set, vslot 0',
                                    '0x65a7bf':'job queue, vslot +4','0x657387':'mutable provider field +0xc'},
                 group_rules=rules,script=script,coverage=coverage,local_direct_call_stops=stops,**routes,
                 add_import_read=dict(site='0x623e3e',slot='0x8a46b0',w4=site(0x623e3e),w5=site(0x623e3e,True)),
                 w5_band_sha256=used_bands,w4_selected_page_sha256={hex(k):sha(v[0]) for k,v in sorted(pages.items())})
    save('registrations.tsv',rows); save('unresolved.tsv',unresolved)
    (OUT/'dispatch.json').write_text(json.dumps(summary,indent=2)+'\n',encoding='utf8',newline='\n')
    print('rows',len(rows),'transfers',len(unresolved),'direct call stops',len(stops),'pages',len(pages),'bands',len(used_bands))
    for name,c in coverage.items(): print(name,c)
    print('local source forms',Counter(r['local_source'] for r in unresolved if r['form']=='register_indirect'))
    print('W5 absent',[(x['task'],x['slot_value']) for x in rows if x['w5_status']!='entry'])
    print('job slots',script['vslot4'])
    print('direct',Counter((x['scope'],x['w5']) for x in stops)); print('W4 registrar',script['w4_registrar_call_status'])


if __name__=='__main__':
    roots={num(r['slot_va']):num(r['target_va']) for r in table(W1/'CrtRoots/table.tsv')}
    edges={(num(r['root_va']),num(r['site_va']),num(r['target_va'])) for r in table(W1/'CrtRoots/direct_edges.tsv') if r['kind']=='call'}
    task_roots={num(r['root']):num(r['slot']) for r in table(W1/'ColdStart/crt-effects.tsv') if r['adds_task']=='1'}
    cold=json.loads((W1/'ColdStart/startup-order.json').read_bytes())
    bindings=[r for r in table(W1/'BindingIndex/bindings_ext.tsv') if r['crt_slot_va']]
    pages={}; ins={}; bodies=defaultdict(list); ranges={}; used_bands={}
    symbols=set((G5/'link_symbols.txt').read_text(encoding='ascii').splitlines())
    with (W4/'sites.tsv').open('rb') as s, (G5/'sites.tsv').open('rb') as t, (W4/'image_data.cpp').open('rb') as d, \
            mmap.mmap(s.fileno(),0,access=mmap.ACCESS_READ) as sites4, mmap.mmap(t.fileno(),0,access=mmap.ACCESS_READ) as sites5, \
            mmap.mmap(d.fileno(),0,access=mmap.ACCESS_READ) as data:
        run()
