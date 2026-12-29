"""W44 Physics/method literal evidence. No instruction decoder or evaluator."""
import argparse
import csv
import hashlib
import json
import struct
from pathlib import Path


SITES = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
CAT = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
INDEX = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
ROSTER = '2ef674c37a07f9a6603bcd3e6dd65886ed81d910f8ebb416258b7cb26968e98a'
TRIAL = 'add9ce887885527673427bf21e07bb3ac72c13f1ef27f5069f5e5135c7a0d640'
ORIGINAL = '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed'
PARENT = '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
OWNERS = 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
FIRST, SECOND, THIRD = 0x4314f0, 0x431530, 0x4316d0
# (parent method entry, source label, W39 members line, witness, W43 caller PCs)
METHODS = {FIRST: (0x431f50, 'teleport', 320, 0xa0d348, (0x431ff2,)),
           SECOND: (0x432060, 'seek', 314, 0xa0d358, (0x432070, 0x43207d)),
           THIRD: (0x4320c0, 'chase', 283, 0xa0d368, (0x4320d0, 0x4320dd))}
BOUNDS = {FIRST: (0x43152f, 15, 44), SECOND: (0x4316c7, 126, 636), THIRD: (0x431802, 105, 542)}
# Fixed evidence: PC, raw bytes, direction, base register offset, displacement, byte width.
# Offsets 4, 24 are register-space ECX, ESI; the displacement is a separate constant operand.
FIELDS = {
    FIRST: [
        (0x4314f6,'899120010000','STORE',4,0x120,4), (0x4314ff,'899124010000','STORE',4,0x124,4),
        (0x431508,'898128010000','STORE',4,0x128,4), (0x431514,'89912c010000','STORE',4,0x12c,4),
        (0x43151d,'899130010000','STORE',4,0x130,4), (0x431526,'898134010000','STORE',4,0x134,4)],
    SECOND: [
        (0x431614,'8996a0000000','STORE',24,0xa0,4), (0x43161e,'8986a4000000','STORE',24,0xa4,4),
        (0x431628,'8996a8000000','STORE',24,0xa8,4), (0x43162e,'8986ac000000','STORE',24,0xac,4),
        (0x431636,'889e9c000000','STORE',24,0x9c,1), (0x431658,'dd9eb0000000','STORE',24,0xb0,8),
        (0x431663,'8bbebc000000','LOAD',24,0xbc,4), (0x431669,'d99eb8000000','STORE',24,0xb8,4),
        (0x43166f,'898ebc000000','STORE',24,0xbc,4)],
    THIRD: [
        (0x431780,'8b8654010000','LOAD',24,0x154,4), (0x43178d,'8b8654010000','LOAD',24,0x154,4),
        (0x4317af,'d99e58010000','STORE',24,0x158,4), (0x4317bd,'d99e5c010000','STORE',24,0x15c,4),
        (0x4317c5,'898654010000','STORE',24,0x154,4)]}
# Inspect these arguments in the original parents AND helpers; no stack reconstruction.
# PC, raw, explicit mnemonic, immediate stack displacement or '-' if not an ESP-relative addressing row.
ARG = '''431f50 8b442404 MOV 4
431f5c 7405 JZ -
431f5e 8d58fc LEA -
431f61 eb02 JMP -
431f63 33db XOR -
431f65 8b74242c MOV 2c
431fe6 8d44240c LEA c
431fea 50 PUSH -
431feb 8d4c241c LEA 1c
431fef 51 PUSH -
431ff0 8bcb MOV -
432060 8b442404 MOV 4
432068 8d48fc LEA -
43206b 8b442408 MOV 8
43206f 50 PUSH -
432076 8b442408 MOV 8
43207a 33c9 XOR -
43207c 50 PUSH -
4320c0 8b442404 MOV 4
4320c8 8d48fc LEA -
4320cb 8b442408 MOV 8
4320cf 50 PUSH -
4320d6 8b442408 MOV 8
4320da 33c9 XOR -
4320dc 50 PUSH -
4314f0 8b442404 MOV 4
4314f4 8b10 MOV -
4314fc 8b5004 MOV -
431505 8b4008 MOV -
43150e 8b442408 MOV 8
431512 8b10 MOV -
43151a 8b5004 MOV -
431523 8b4008 MOV -
43153f 8bf1 MOV -
431541 8d442408 LEA 8
431549 50 PUSH -
431554 8d4c2414 LEA 14
431558 51 PUSH -
43155d 8b4c2430 MOV 30
431567 8d542414 LEA 14
43156f 52 PUSH -
431570 8d442434 LEA 34
431574 50 PUSH -
431575 6820b68a00 PUSH -
43157a 51 PUSH -
43157b c744242000000000 MOV 20
43158f 8b4c2408 MOV 8
431593 81f9b863a100 CMP -
43159b 33c9 XOR -
43159d 894c2408 MOV 8
4315a7 51 PUSH -
4315b4 8b4c2408 MOV 8
4315b8 8b442428 MOV 28
4315bc 3db863a100 CMP -
4315c3 32db XOR -
4315c7 688f698a00 PUSH -
4315cc 8d542418 LEA 18
4315d0 52 PUSH -
4315d1 50 PUSH -
4315d2 b301 MOV -
431602 8b4c2408 MOV 8
431606 8b542414 MOV 14
43160c 8b442418 MOV 18
431610 d85c240c FCOMP c
43161a 8b54241c MOV 1c
431624 8b442420 MOV 20
431634 dfe0 FNSTSW -
43163c f6c441 TEST -
431646 d844240c FADD c
43164a 8b4c2408 MOV 8
431650 dd05f8868a00 FLD -
43165e d9442410 FLD 10
431677 830101 ADD -
4316a1 8300ff ADD -
4316a6 8b4804 MOV -
4316a9 8b5118 MOV -
4316ac 50 PUSH -
4316b2 8305b863a10001 ADD -
4316d4 8b5c240c MOV c
4316d8 d95c2404 FSTP 4
4316df 53 PUSH -
4316e0 8bf1 MOV -
4316e7 8be8 MOV -
4316ec 83fd02 CMP -
4316f1 83fd03 CMP -
4316fa 6a00 PUSH -
4316fc 53 PUSH -
43170b 8b4704 MOV -
43170e 3d08e8a000 CMP -
431715 6808e8a000 PUSH -
431727 81ffb863a100 CMP -
431733 688f698a00 PUSH -
431738 8d44241c LEA 1c
43173c 50 PUSH -
43173d 6a01 PUSH -
43173f 53 PUSH -
431748 50 PUSH -
431759 83fd03 CMP -
43175e 688f698a00 PUSH -
431763 8d4c2414 LEA 14
431767 51 PUSH -
431768 6a02 PUSH -
43176a 53 PUSH -
431773 50 PUSH -
43178a 8300ff ADD -
431793 833800 CMP -
431798 8b5004 MOV -
43179b 50 PUSH -
43179c 8b4218 MOV -
4317a4 d9442418 FLD 18
4317b5 d9442410 FLD 10
4317cd 830001 ADD -
4317d0 8305b863a10001 ADD -'''
# Structural target operands only; no displacement decode, evaluation or reachability.
CALLS = {FIRST: [], SECOND: [(0x431583,0x6e7c80),(0x4315a8,0x6df870),(0x4315d4,0x657950),
    (0x4315f0,0x6e0f80),(0x431641,0x41fc20),(0x431685,0x6ea200),(0x431695,0x657140),(0x4316ad,'reg:8')],
    THIRD: [(0x4316e2,0x6dfe20),(0x4316fd,0x6dfe60),(0x43171b,0x6d5670),(0x431740,0x6dfe60),
    (0x431749,0x6577d0),(0x43176b,0x6dfe60),(0x431774,0x6577d0),(0x43179f,'reg:0'),(0x4317f0,0x6e0f80)]}
BRANCH = {FIRST:'', SECOND:'''43158d:JZ:4315e5 431599:JNZ:4315a3 4315a1:JMP:4315b8 4315a5:JZ:4315b8
4315b2:JZ:4315e5 4315c1:JNZ:4315c7 4315c5:JMP:431606 4315e3:JNZ:431602 43163f:JP:431650 43164e:JMP:431656
431675:JZ:43167a 43167c:JZ:4316b2 43169f:JZ:4316b2 4316a4:JNZ:4316b2''',
    THIRD:'''4316ef:JZ:4316fa 4316f4:JNZ:4317e4 431709:JZ:431727 431713:JZ:431733 431725:JNZ:431733
43172d:JNZ:4317e4 431753:JNZ:4317e4 43175c:JNZ:431780 43177e:JNZ:4317e4 431788:JZ:4317a4 431796:JNZ:4317a4 4317cb:JZ:4317d0'''}
RET = {FIRST:[0x43152c],SECOND:[0x4315ff,0x4316c4],THIRD:[0x4317e1,0x4317ff]}
RAM=['space','ram',0]

def need(ok, why):
    if not ok:
        raise ValueError(why)

def pin(path, digest):
    h=hashlib.sha256()
    with path.open('rb') as f:
        for b in iter(lambda: f.read(1<<20), b''): h.update(b)
    need(h.hexdigest()==digest, f'pin mismatch: {path}')

def tsv(path):
    with path.open('r',encoding='ascii',newline='') as f:
        yield from csv.DictReader(f,delimiter='\t')

def records(path, wanted):
    with path.open('r',encoding='ascii') as f:
        for n,line in enumerate(f,1):
            entry,(pc,size,m,ops),sel,raw=json.loads(line)
            if entry in wanted:
                need(len(bytes.fromhex(raw))==size, 'wrong raw width: '+hex(pc))
                yield entry,pc,size,m,ops,sel,raw,n

def disp(out, args, reg):
    if not(out and out[0]=='unique' and out[2]==4 and len(args)==2): return None
    a,b=args
    # Preserve both syntactic orders; neither form is computed.
    if b==['register',reg,4]: a,b=b,a
    if a==['register',reg,4] and b[0]=='const' and b[2]==4: return b[1]
    return None

def local_fields(row, reg):
    _,pc,_,_,ops,_,raw,_=row
    for index,(op,addr,args) in enumerate(ops):
        if op!='INT_ADD': continue
        d=disp(addr,args,reg)
        if d is None: continue
        for mem,out,ins in ops[index+1:]:
            if mem in ('LOAD','STORE') and ins[:2]==[RAM,addr]:
                value=(out if mem=='LOAD' else ins[2]); yield pc,raw,mem,reg,d,value[2]

def call_operand(row):
    _,pc,_,m,ops,_,raw,_=row; op,out,args=ops[-1]
    need(m=='CALL' and out is None and len(args)==1 and args[0][2]==4, 'call shape: '+hex(pc))
    target=args[0]
    if op=='CALL':
        need(target[0]=='ram' and len(raw)==10 and raw.startswith('e8'), 'near direct call: '+hex(pc));return target[1]
    need(op=='CALLIND' and target[0]=='unique' and raw.startswith('ff'), 'indirect call shape: '+hex(pc))
    first=ops[0]; need(first[0]=='COPY' and first[1]==target and len(first[2])==1 and first[2][0][0]=='register' and first[2][0][2]==4, 'indirect call input: '+hex(pc))
    return 'reg:'+str(first[2][0][1])

def require_load(row, base, displacement, result):
    """Match one literal register-addressed MOV row; no register values or state."""
    ops=row[4]; width=4; source=['register',base,width]
    if displacement:
        op,source,args=ops[0]
        need(op=='INT_ADD' and disp(source,args,base)==displacement, 'load address shape: '+hex(row[1]))
        ops=ops[1:]
    need(len(ops)==2 and ops[0][0]=='LOAD' and ops[0][1][2]==width and ops[0][2]==[RAM,source]
         and ops[1]==['COPY',['register',result,width],[ops[0][1]]], 'load/COPY shape: '+hex(row[1]))

def verify_operands(by):
    # Comparisons between expected operand names and row-local operands only. Never infer what registers contain.
    for p,base,off,result in [
        (0x4314f0,16,4,0),(0x4314f4,0,0,8),(0x4314fc,0,4,8),(0x431505,0,8,0),
        (0x43150e,16,8,0),(0x431512,0,0,8),(0x43151a,0,4,8),(0x431523,0,8,0),
        (0x43155d,16,0x30,4),(0x4315b8,16,0x28,0),(0x431606,16,0x14,8),(0x43160c,16,0x18,0),
        (0x43161a,16,0x1c,8),(0x431624,16,0x20,0),(0x431663,24,0xbc,28),(0x4316a6,0,4,4),(0x4316a9,4,0x18,8),
        (0x4316d4,16,0xc,12),(0x43170b,28,4,0),(0x431780,24,0x154,0),(0x43178d,24,0x154,0),
        (0x431798,0,4,8),(0x43179c,8,0x18,0)]:
        require_load(by[p],base,off,result)
    source_regs={0x4314f6:(8,4),0x4314ff:(8,4),0x431508:(0,4),0x431514:(8,4),0x43151d:(8,4),0x431526:(0,4),
                 0x431614:(8,4),0x43161e:(0,4),0x431628:(8,4),0x43162e:(0,4),0x431636:(12,1),0x43166f:(4,4),0x4317c5:(0,4)}
    for p,(reg,width) in source_regs.items():
        ops=by[p][4];need(ops[-2:]==[['COPY',ops[-1][2][2],[['register',reg,width]]],ops[-1]] and ops[-1][0]=='STORE','store COPY source: '+hex(p))
    for p in (0x431658,0x431669,0x4317af,0x4317bd):
        ops=by[p][4];i=next(i for i,x in enumerate(ops) if x[0]=='STORE')
        need(ops[i-1]==['FLOAT2FLOAT',ops[i][2][2],[['register',0x1100,10]]], 'FSTP width source: '+hex(p))

def literal_image(path):
    with path.open('rb') as f:
        def at(o,n): f.seek(o);return f.read(n)
        def ui(o,n): return int.from_bytes(at(o,n),'little')
        pe=ui(0x3c,4); need(at(0,2)==b'MZ' and at(pe,4)==b'PE\0\0' and ui(pe+24,2)==0x10b,'PE32 headers')
        base=ui(pe+52,4); top=pe+24+ui(pe+20,2); sections=[]
        for i in range(ui(pe+6,2)):
            s=top+40*i
            if at(s,8)==b'.text\0\0\0': sections.append(struct.unpack('<IIII',at(s+8,16)))
        need(len(sections)==1,'unique text section'); vlen,rva,rlen,raw=sections[0]
        return base+rva, raw, at(raw,min(vlen,rlen))

def source_rows(src, rows, report, *, movement):
    allpc={r[1] for r in rows}; loc={}; sites={}; cpp=(src/'review.cpp').read_text(encoding='ascii').splitlines()
    for name,key,target in [('locations.tsv','pc',loc),('sites.tsv','va',sites)]:
        for record in tsv(src/name):
            pc=int(record[key],16)
            if pc in allpc:
                need(pc not in target,'duplicate source PC '+hex(pc));target[pc]=record
        need(set(target)==allpc,'missing source rows in '+name)
    contacts=[]
    for row in rows:
        e,pc,n,m,ops,_,_,_=row; l=loc[pc]; s=sites[pc]; line=int(l['line']); k=s['kind']
        need(int(l['entry'],16)==e and (not movement or int(l['end'],16)==BOUNDS[e][0]) and 0<line<len(cpp)-1,'location: '+hex(pc))
        need(cpp[line-1]=='case '+hex(pc)+':' and cpp[line]==f'// guest {hex(pc)} size={n} ops={len(ops)} kind={k}', 'case: '+hex(pc))
        need((s['size'],s['ops'],s['owner'],s['mnemonic'])==(str(n),str(len(ops)),'',m),'site: '+hex(pc))
        if m=='CALL':
            operand=call_operand(row); direct=isinstance(operand,int)
            reason=('not-near-direct-call' if not direct else 'call-unresolved-entry' if operand in METHODS else 'call-unowned-resume')
            need((k,s['reason'],s['target'])==('stop',reason,hex(operand) if direct else ''),'call gained edge or wrong stop: '+hex(pc))
            ops_literal=json.dumps(ops,separators=(',',':'))
            need(cpp[line+1]==f'return stop({hex(pc)},"CALL","{reason}"); // '+ops_literal,'call stop statement: '+hex(pc))
            contacts.append([hex(e),hex(pc),line,hex(operand) if direct else operand,reason])
        elif movement and m.startswith('J'):
            need(k=='branch' and s['target']==hex(ops[-1][2][0][1]), 'branch site '+hex(pc))
        elif movement:
            need((k,s['reason'])==('ret' if m=='RET' else 'native',''), 'unexpected movement site kind: '+hex(pc))
    report['source_call_stops']=contacts
    return loc

def controls():
    def fake(ops): return (0,17,1,'MOV',ops,'','ab',0)
    addr=['unique',190,4]; wrong=['unique',191,4];value=['unique',800,2]; reg=['register',333,4]; off=['const',9123,4]
    add=['INT_ADD',addr,[reg,off]]; store=['STORE',None,[RAM,addr,value]]
    expected=[(17,'ab','STORE',333,9123,2)]
    def get(ops): return list(local_fields(fake(ops),333))
    need(get([add,store])==expected,'synthetic positive field')
    alternatives={
        'same displacement wrong base':[['INT_ADD',addr,[['register',332,4],off]],store],
        'nonconstant displacement':[['INT_ADD',addr,[reg,['ram',9123,4]]],store],
        'same ordinal wrong address temp':[add,['STORE',None,[RAM,wrong,value]]],
        'non-RAM space':[add,['STORE',None,[['space','alt',0],addr,value]]],
        'width from value not address':[add,['STORE',None,[RAM,addr,['unique',800,4]]]],
        'prior not subsequent use':[store,add],
        'load not store':[add,['LOAD',value,[RAM,addr]]],
        'same set wrong order':[add,store, ['LOAD',value,[RAM,addr]]],
    }
    for label,ops in alternatives.items():
        if label=='same set wrong order':
            swapped=[add,ops[-1],store];need(sorted(get(ops))==sorted(get(swapped)) and get(ops)!=get(swapped),label)
        else: need(get(ops)!=expected,label)
    direct=(0,17,5,'CALL',[['CALL',None,[['ram',444,4]]]],'','e8aabbccdd',0)
    need(call_operand(direct)==444,'synthetic direct positive')
    for label,bad in [('direct not RAM',['CALL',None,[['unique',444,4]]]),('indirect not direct',['CALLIND',None,[['ram',444,4]]])]:
        try: call_operand(direct[:4]+([bad],)+direct[5:])
        except ValueError: continue
        raise ValueError(label)
    return [*alternatives,'direct not RAM','indirect not direct']

def pair_check(folder, rows, report, ploc):
    by={r[1]:r for r in rows}
    child_pc={r[1] for r in rows if r[0] in METHODS}
    peers=list(tsv(folder/'records.tsv'));need(len(peers)==len(rows) and {int(v['pc'],16) for v in peers}==set(by),'peer record inventory')
    for v in peers:
        p=int(v['pc'],16);e,_,_,m,ops,sel,raw,ln=by[p]
        need((int(v['layer']),int(v['entry'],16),int(v['packet_line']),v['bytes'],v['mnemonic'],v['selector'],json.loads(v['typed_operands']))==
             (44 if e in METHODS else 43,e,ln,raw,m,sel,ops),'peer literal record: '+hex(p))
    fields=[(f['pc'],str(f['base_register']),f['displacement'],f['kind'],str(f['width_bytes'])) for g in report['movement'].values() for f in g['fields']]
    memcols=['pc','base_register_offset','displacement','operation','width']
    need([tuple(v[k] for k in memcols) for v in tsv(folder/'fields.tsv')]==fields,'peer receiver inventory/order')
    inputs=list(tsv(folder/'inputs.tsv')); need(len(inputs)==28 and len({v['pc'] for v in inputs})==28,'peer input inventory')
    for v in inputs:
        pc=int(v['pc'],16);reg=int(v['base_register_offset']);offset=int(v['displacement'],16);width=int(v['width']); r=by[pc]
        forms=[(d,w) for _,_,op,_,d,w in local_fields(r,reg) if op=='LOAD']
        forms.extend((0,out[2]) for op,out,args in r[4] if op=='LOAD' and args==[RAM,['register',reg,4]])
        need(v['operation']=='LOAD' and (offset,width) in forms and pc in {int(r['pc'],16) for r in report['argument_operands']}, 'peer argument operand: '+hex(pc))
    branches_calls_returns=[r for r in rows if r[3]=='CALL' or r[3]=='RET' or r[3].startswith('J')]
    cs=list(tsv(folder/'control.tsv'));need([int(v['pc'],16) for v in cs]==[r[1] for r in branches_calls_returns],'peer control list')
    stops={int(v[1],16):v[4] for v in report['wrappers']['source_call_stops']}
    for v,r in zip(cs,branches_calls_returns):
        e,p,_,m,ops,_,raw,_=r;op,_,args=ops[-1];a=args[0]
        need((v['entry'],v['mnemonic'],v['bytes'],v['operation'],v['space'],v['operand'],int(v['width']))==(hex(e),m,raw,op,a[0],hex(a[1]),a[2]),'peer control operands '+hex(p))
        if p not in child_pc: need(int(v['source_line'])==int(ploc[p]['line']) and v['stop_reason']==stops.get(p,''),'peer old source stop '+hex(p))
    origins=[(int(v['layer']),int(v['entry'],16),int(v['pc'],16),int(v['target'],16)) for v in tsv(folder/'movement-links.tsv')]
    need(origins==[(43,pe,p,e) for e,(pe,_,_,_,cells) in METHODS.items() for p in cells],'peer movement links')
    return {'worker':'MoveInputs','agrees':True,'literal_rows':len(peers),'receiver_accesses':len(fields),'input_rows':len(inputs),'control_rows':len(cs),'links':len(origins)}

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root',type=Path,default=Path('.'));parser.add_argument('--baseline',type=Path,default=Path('runs/sho-gap-methods-913311e/generated'))
    parser.add_argument('--baseline-sha',default=SITES);parser.add_argument('--baseline-catalog-sha',default=CAT);parser.add_argument('--baseline-index-sha',default=INDEX)
    parser.add_argument('--roster',type=Path,default=Path('runs/sho-motion-helpers-913311e/inspection.tsv'));parser.add_argument('--roster-sha',default=ROSTER)
    parser.add_argument('--pair',type=Path,help='compare independent preflight TSVs (no peer code executed)')
    parser.add_argument('--post',type=Path); a=parser.parse_args(); root=a.root; b=root/a.baseline; roster=root/a.roster; w=roster.parent; old=b.parent; parent=root/'runs/sho-detached-methods-913311e/sources'; labels=root/'runs/sho-source-labels-913311e/labels.tsv'; image=root/'Storm Hawks Sky Race/dev/game/sho.exe'
    need((a.baseline_sha,a.baseline_catalog_sha,a.baseline_index_sha,a.roster_sha)==(SITES,CAT,INDEX,ROSTER),'unrecognized evidence pins')
    pins={b/'sites.tsv':SITES,b/'generated.json':CAT,old/'INDEX.json':INDEX,roster:ROSTER,old/'export/functions.tsv':OWNERS,
          b/'gaps.tsv':'b9724355e34aaaa057cb9af40c3ca1c67c66e45767e842d021e8d328644d7435',parent/'manifest.json':PARENT,
          w/'trial/index.json':'b8d9ad80f049ddb78eba5f9386aa2aa1866b453816a7ea331d7e3f96a920c741',w/'trial/packets.jsonl':TRIAL,old/'trial/packets.jsonl':ORIGINAL,
          w/'seeds.tsv':'32f069712665504bb20ee29febb5d17131f0577eb676141a22bda8d0fb04208c',labels:'18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27',image:IMAGE}
    registers=old/'export/indexed/sho.text.jsonl.gz.registers.tsv';pins[registers]='f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489'
    for path,digest in pins.items():pin(path,digest)
    pm=json.loads((parent/'manifest.json').read_bytes());trial=json.loads((w/'trial/index.json').read_bytes());need(pm['linked'] is False and pm['runtime_authority'] is False and trial['authorized'] is False and trial['rollback_verified'] is True,'inspection-only evidence')
    for name in ('review.cpp','locations.tsv','sites.tsv'):pin(parent/name,pm['files'][name])
    children=list(records(w/'trial/packets.jsonl',METHODS)); wrappers=list(records(old/'trial/packets.jsonl',{v[0] for v in METHODS.values()})); rows=wrappers+children
    bypc={r[1]:r for r in rows};need(len(rows)==len(bypc),'duplicate PC')
    verify_operands(bypc)
    imageva,rawptr,imagebytes=literal_image(image)
    for _,pc,n,_,_,_,raw,_ in rows:
        i=pc-imageva; need(0<=i<=len(imagebytes)-n and imagebytes[i:i+n]==bytes.fromhex(raw),'image literal mismatch: '+hex(pc))
    need(any(g['start']=='0x4314e8' and g['end_exclusive']=='0x431810' for g in tsv(b/'gaps.tsv')),'W42 common gap')
    rr={int(r['entry'],16):r['ranges'] for r in tsv(roster)}; ss={int(r['entry'],16):r for r in tsv(w/'seeds.tsv')}
    roles=list(tsv(labels));owners={int(v['entry_va'],16):v['thunk'] for v in tsv(old/'export/functions.tsv')}; report={'scope':'static literal evidence, no execution or permissions','synthetic_rejections':controls(),'movement':{},'wrappers':{}}
    ploc=source_rows(parent,wrappers,report['wrappers'],movement=False)
    canonical_aliases={'EAX','ECX','EDX','EBX','ESP','EBP','ESI','EDI','AL','AH','BL','EIP','ZF','PF','ST0'}
    report['register_aliases']={r['name']:[r['offset'],int(r['bytes'])] for r in tsv(registers) if r['name'] in canonical_aliases}
    need(set(report['register_aliases'])==canonical_aliases,'register evidence incomplete')
    allorigins=[(int(r['va'],16),int(r['target'],16)) for r in tsv(parent/'sites.tsv') if r['target'] in set(map(hex,METHODS))]
    need(allorigins==[(p,e) for e,(_,_,_,_,cells) in METHODS.items() for p in cells],'extra or missing W43 target witness')
    for e,(pe,name,line,wit,cells) in METHODS.items():
        group=[r for r in children if r[0]==e];end,nops,totalops=BOUNDS[e];pcset={r[1] for r in group}
        need((len(group),sum(len(r[4]) for r in group))==(nops,totalops),'body totals: '+hex(e))
        cursor=e
        for r in group: need(r[1]==cursor,'body geometry '+hex(cursor));cursor+=r[2]
        need(cursor==end and rr[e]==f'{e:08x}-{end-1:08x}' and trial['bodies'][hex(e)]=={'complete':True,'contained':True,'ranges':[[e,end]]},'body bounds: '+hex(e))
        fieldrows=[v for r in group for v in local_fields(r,4 if e==FIRST else 24)]
        need(fieldrows==FIELDS[e],'ordered receiver evidence: '+hex(e))
        fields=[]
        for p,raw,kind,base,off,width in fieldrows:
            row=bypc[p]; fields.append({'pc':hex(p),'trial_line':row[7],'file_offset':hex(rawptr+p-imageva),'bytes':raw,'mnemonic':row[3],'base_register':base,'displacement':hex(off),'kind':kind,'width_bytes':width,'typed_ops':row[4]})
        r_role=[r for r in roles if (r['source'],r['line'],r['scope'],r['name'],r['role'],r['target'],r['witness'])==('members',str(line),'Physics',name,'method',hex(pe),hex(wit))]
        need(r_role==[r for r in roles if r['target']==hex(pe)],'unreported W39 alias '+hex(pe))
        pcells=tuple(r[1] for r in wrappers if r[0]==pe and r[3]=='CALL' and call_operand(r)==e)
        need(len(r_role)==1 and pcells==cells and ss[e]['cells']==','.join(map(hex,cells)) and ss[e]['gap']=='0x4314e8' and ss[e]['end']=='0x431810','role or call aliases: '+hex(e))
        callrows=[r for r in group if r[3]=='CALL'];calls=[(r[1],call_operand(r)) for r in callrows];need(calls==CALLS[e],'call inventory: '+hex(e))
        for _,target in calls:
            if isinstance(target,int): need(owners.get(target)=='0','direct target not exact W42 non-thunk owner')
        branches=[]
        for _,p,n,m,ops,_,raw,ln in group:
            if not m.startswith('J'):continue
            op,out,args=ops[-1];need(op==('BRANCH' if m=='JMP' else 'CBRANCH') and out is None and args[0][0]=='ram' and args[0][2]==4 and args[0][1] in pcset,'branch operand '+hex(p))
            branches.append((p,m,args[0][1],ln,raw,args[1:]))
        expect=[s.split(':') for s in BRANCH[e].split()];need([(p,m,t) for p,m,t,*_ in branches]==[(int(p,16),m,int(t,16)) for p,m,t in expect],'branch list '+hex(e))
        rets=[r for r in group if r[3]=='RET'];need([r[1] for r in rets]==RET[e] and all(r[6]==('c20800' if e==FIRST else 'c20400') and r[4][-1]==['RETURN',None,[['register',644,4]]] for r in rets),'return list '+hex(e))
        report['movement'][hex(e)]={'range_exclusive':[hex(e),hex(end)],'rows':len(group),'file_bytes':end-e,'typed_ops':totalops,'source_label':r_role[0],
            'W43_origins':[[hex(c),bypc[c][6],int(ploc[c]['line'])] for c in cells],'first_W43_call_in_PC_order':next(st for st in report['wrappers']['source_call_stops'] if st[0]==hex(pe)),
            'fields':fields,'branches':[[hex(p),m,hex(t),ln,raw,flags] for p,m,t,ln,raw,flags in branches],
            'calls':[[hex(p),hex(t) if isinstance(t,int) else t,('exact-W42-owner; no transfer' if isinstance(t,int) else 'indirect-unresolved'),r[6],r[7]] for (p,t),r in zip(calls,callrows)],
            'returns':[[hex(r[1]),r[6],r[7]] for r in rets]}
    report['argument_operands']=[]
    for line in ARG.splitlines():
        p,raw,m,d=line.split();row=bypc[int(p,16)];need((row[3],row[6])==(m,raw),'argument literal: '+p)
        if d!='-':need(any(disp(out,args,16)==int(d,16) for op,out,args in row[4] if op=='INT_ADD'),'stack literal '+p)
        report['argument_operands'].append({'entry':hex(row[0]),'pc':hex(row[1]),'bytes':raw,'mnemonic':m,'trial_line':row[7],'esp_displacement':None if d=='-' else '0x'+d,'typed_ops':row[4]})
    for p in (0x43153f,0x4316e0): need(bypc[p][4]==[['COPY',['register',24,4],[['register',4,4]]]], 'receiver register copy: '+hex(p))
    if a.pair:report['peer']=pair_check(a.pair,rows,report,ploc)
    if a.post:
        post=root/a.post;pin(post/'manifest.json','961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e')
        manifest=json.loads((post/'manifest.json').read_bytes());need(manifest['runtime_authority'] is False and manifest['linked'] is False and manifest['scope']=='detached-helpers-only' and manifest['trial']==TRIAL and manifest['parent_manifest']==PARENT,'post authority')
        for name in ('sites.tsv','locations.tsv','review.cpp','origins.tsv'):pin(post/name,manifest['files'][name])
        origins=[(int(r['layer']),int(r['entry'],16),int(r['pc'],16),int(r['target'],16)) for r in tsv(post/'origins.tsv') if int(r['target'],16) in METHODS]
        need(origins==[(43,pe,p,e) for e,(pe,_,_,_,pcs) in METHODS.items() for p in pcs],'post movement origins')
        postreport=report['post']={};cloc=source_rows(post,children,postreport,movement=True)
        postreport['movement_field_case_lines']=[[hex(p),int(cloc[p]['line'])] for v in FIELDS.values() for p,*_ in v]
    print(json.dumps(report,sort_keys=True,separators=(',',':')))

if __name__=='__main__': main()
