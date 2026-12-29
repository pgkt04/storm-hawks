"""Static W44 terminal/guard ledger. Stdlib only; no compiler or guest code is imported."""
import argparse
import csv
import gzip
import hashlib
import io
import json
import re
from collections import Counter
from pathlib import Path

S = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
C = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
I = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
R = '2ef674c37a07f9a6603bcd3e6dd65886ed81d910f8ebb416258b7cb26968e98a'
O = 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
P = '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'
T = 'add9ce887885527673427bf21e07bb3ac72c13f1ef27f5069f5e5135c7a0d640'
Q = '3f780ada9e77edb1c36d7b80de350457dfcb7d77866b9a04494175fb59262681'
T43 = '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed'
F43 = 'd6d7953a5f91c9f5e80cc80616a5b0dfa9ac5d1840dadf8848bbe21d4d531a0a'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
GAPS = 'b9724355e34aaaa057cb9af40c3ca1c67c66e45767e842d021e8d328644d7435'
POST = '961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e'
W43 = 'runs/sho-detached-methods-913311e'
W44 = 'runs/sho-motion-helpers-913311e'
B = 'runs/sho-gap-methods-913311e/generated'
GUARD_PCS = (0x40101d, 0x40102b, 0x401056, 0x4010d2, 0x401118, 0x4011f3, 0x401943, 0x401f74, 0x4039eb, 0x403a19, 0x4166f4, 0x41f491)
IMPORT_WITNESSES = {0x40a569, 0x625595}
REG_SOURCE = {'ffd0':0, 'ffd1':4, 'ffd2':8, 'ffd5':20}
ORDINARY = set('MOV PUSH ADD POP LEA CMP TEST XOR FSTP FLD SUB MOVSS MULSS ADDSS SAR FADD FLDZ FST SHL NEG OR FSUB SUBSS SETZ FCOMP FNSTSW SBB AND FMULP FMUL FADDP'.split())
SITE_FIELDS = 'va size ops owner mnemonic kind target reason'.split()
CLEANUPS = {'c3': 0, 'c20400': 4, 'c20800': 8, 'c20c00': 12, 'c21000': 16}
HEX = r'0x[0-9a-f]+'
PIN_FILES = {'trial': T, 'second': Q}


def need(ok, msg):
    if not ok:
        raise ValueError(msg)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def checked(path, pin):
    data = path.read_bytes()
    need(sha(data) == pin, 'pin: ' + str(path))
    return data


def compact(obj):
    return json.dumps(obj, separators=(',', ':'), ensure_ascii=True)


def tsv(data, fields):
    reader = csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')
    need(reader.fieldnames == fields, 'column mismatch: ' + str(fields))
    return list(reader)


def packet_rows(data):
    return [json.loads(l) for l in data.splitlines()]


def spans(data):
    ret = {}
    for row in tsv(data, ['entry','ranges']):
        entry = int(row['entry'], 16)
        rr = [tuple(int(x, 16) for x in s.split('-')) for s in row['ranges'].split(';')]
        need(entry not in ret and rr[0][0] == entry and all(lo <= hi for lo, hi in rr), 'entry extents')
        ret[entry] = rr
    return ret


def address_set(ranges):
    return {hex(i).encode() for rr in ranges.values() for a,b in rr for i in range(a,b+1)}


def case_line(pc, size, ops, kind):
    return f'// guest {pc:#x} size={size} ops={len(ops)} kind={kind}'


def stop_line(pc, form, why, ops):
    return f'return stop({pc:#x},"{form}","{why}"); // {compact(ops)}'


def literal_guard_signature(row):
    # Mask only literal guest branch destination coordinates. Everything else
    # (ops, outputs, use order, spaces, widths, register/unique/const values)
    # stays exact; internal REP exit and back-reference are checked separately.
    pc, size, form, ops = row
    shape = []
    for tag, dst, ins in ops:
        if tag in ('BRANCH','CBRANCH'):
            need(dst is None and ins and len(ins[0]) == 3 and ins[0][0] == 'ram' and ins[0][2] == 4, 'branch destination node')
            if form == 'MOVSD.REP':
                need(ins[0][1] == (pc if tag=='BRANCH' else pc+size), 'REP literal destinations')
            shape.append([tag, dst, [['ram', '<coordinate>', 4], *ins[1:]]])
        else:
            shape.append([tag,dst,ins])
    return size, form, compact(shape)


def direct(ops):
    op, dst, ins = ops[-1]
    if op in ('CBRANCH', 'BRANCH', 'CALL'):
        need(dst is None and len(ins[0]) == 3 and ins[0][0] == 'ram' and ins[0][2] == 4, 'direct terminal node')
        return ins[0][1]
    return None


def held_statement(body, pc, form, ops):
    mm = re.fullmatch(r'return stop\('+hex(pc)+r',"'+re.escape(form)+r'","([^"\\]+)"\); // (.+)', body)
    need(mm is not None and mm[2] == compact(ops), f'missing exact retained ops/stop statement {pc:#x}')
    return mm[1]


def native_id(row, widths, raw):
    _, size, form, ops = row
    return size, form, compact(ops), widths, raw


def native_line(stmt, form, pc):
    # No statement before/after this one, no other parameters or side effects.
    mm = re.fullmatch(r'(op_'+re.escape(form.replace('.','_'))+r'_[0-9a-f]{16})\(m,'+hex(pc)+r'((?:,0x[0-9a-f]+u(?:ll)?)*)\);', stmt)
    need(mm is not None, f'invalid native statement {pc:#x}')
    return mm[1], mm[2]


def kernel_body(source, name):
    head = 'bool '+name+'(Client& m,u32 pc) {\n'
    need(source.count(head)==1, f'kernel definition: {name}')
    start = source.index(head)
    return source[start:source.index('\n}\n', start)+3]


def old_witnesses(root, base, cat, image, selected_keys):
    idxdir = base.parent/'export/indexed'
    manifest = cat['inputs']['compiler']
    def meta(name):
        return checked(idxdir/name, manifest[(idxdir/name).relative_to(root).as_posix()])
    index = json.loads(meta('index.json'))
    by_band = {int(r['band_va'], 16): r for r in tsv(meta('sho.text.jsonl.gz.tsv'), 'band_va file_offset compressed_bytes instructions decoded_bytes ops empty_ops widths_offset widths_bytes'.split())}
    widths = meta('sho.text.jsonl.gz.widths')
    special = set(GUARD_PCS) | IMPORT_WITNESSES; wanted = {x >> 16 << 16 for x in special}
    guards, imports, natives, bodies = {}, {}, {}, {}
    with (idxdir/'sho.text.jsonl.gz').open('rb') as stream:
        for band in sorted(wanted):
            b = by_band[band]; off = int(b['widths_offset']); limit = off+int(b['widths_bytes'])
            stream.seek(int(b['file_offset'])); packed = stream.read(int(b['compressed_bytes']))
            need(sha(packed) == index['bands'][b['band_va']], 'W42 packet member')
            name = f'bands/{band:08x}.cpp'; code = checked(base/name, cat['files'][name]).decode('ascii')
            cases = {int(a,16):(tag,stmt) for a,tag,stmt in re.findall(r'^case (0x[0-9a-f]+):\n(// guest [^\n]+)\n([^\n]+)', code, re.M)}
            for line in gzip.decompress(packed).splitlines():
                n = line.count(b'["STORE",') + line.count(b'["LOAD",')
                sel = widths[off:off+n].hex(); off += n
                at = line.index(b','); pc = int(line[1:at]); sig = line[at+1:-1]
                if pc not in special and sig not in selected_keys:
                    continue
                row = json.loads(line); _, size, form, ops = row
                raw = image[pc-0x400000:pc-0x400000+size].hex(); tag, stmt = cases[pc]
                if pc in GUARD_PCS:
                    target = direct(ops); need(tag == case_line(pc,size,ops,'branch'), 'W42 baseline guard tag')
                    mm = re.fullmatch(r'return branch\('+HEX+','+hex(target)+','+hex(pc+size)+r',((?:op_[\w]+|move_string<4>))\(m,'+hex(pc)+r'\)\);',stmt)
                    need(mm is not None, 'W42 baseline guard statement')
                    key = literal_guard_signature(row)
                    need(key not in guards, 'duplicate witness predicate')
                    guards[key] = (mm[1],sel,raw if form=='MOVSD.REP' else raw[:4 if size==6 else 2],pc)
                elif pc in IMPORT_WITNESSES:
                    why = held_statement(stmt,pc,form,ops)
                    need(tag == case_line(pc,size,ops,'stop'), 'W42 baseline import stop')
                    imports[(form,sel,raw)] = (row, sel, raw, why)
                elif tag == case_line(pc,size,ops,'native'):
                    key=native_id(row,sel,raw); name_args=native_line(stmt, form, pc)
                    need(key not in natives or natives[key][0]==name_args,'baseline conflicting ordinary equivalent')
                    natives.setdefault(key,(name_args,pc))
            need(off==limit,'W42 width extent')
    need(len(guards)==12 and len(imports)==2, 'missing W42 witness')
    for op in {v[0] for v in guards.values() if v[0].startswith('op_')}:
        name = f'operations/{op[-16]}.cpp'
        if name not in bodies:
            bodies[name] = checked(base/name, cat['files'][name]).decode('ascii')
    return guards, imports, natives, {op:kernel_body(bodies[f'operations/{op[-16]}.cpp'],op) for op,_,_,_ in guards.values() if op.startswith('op_')}


def contact_kind(target, entries, thunks, w44):
    if target in thunks:
        return 'W42-thunk', 'call-thunk'
    if target in entries:
        return 'W42-nonthunk', 'call-unowned-resume'
    need(target in w44, 'uncategorized direct destination')
    return 'W44-source-only', 'call-unresolved-entry'


def compare_import(rr, old):
    row, widths, raw = rr; pc,size,form,ops=row
    oldrow, oldsel, oldraw, why = old; oldpc, oldsize, oldform, oldops=oldrow
    need((size,form,widths,raw)==(oldsize,oldform,oldsel,oldraw), 'import witness bytes/selector')
    if form=='CALL':
        def shape(op, resume):
            need(len(op)==4 and op[2][0]=='STORE' and op[2][2][-1]==['const',resume,4], 'retained import resume')
            return compact([*op[:2],[op[2][0],op[2][1],[*op[2][2][:-1],['const','<resume>',4]]],op[-1]])
        need(shape(ops,pc+size)==shape(oldops,oldpc+size), 'import witness typed shape')
    else:
        need(compact(ops)==compact(oldops), 'import-value witness typed identity')
    return why


def coordinate_matches(raw, target, next_pc, width):
    # Compare coordinate differences in two records. Do not reconstruct a PC
    # by executing the instruction, follow the destination, or read guest data.
    delta = target - next_pc
    need(-(1 << (8*width-1)) <= delta < (1 << (8*width-1)) and
         bytes.fromhex(raw)[-width:] == delta.to_bytes(width,'little',signed=True), 'literal relative coordinate')


def indirect_operand(ops, raw, sel, terminal):
    u=['unique',388864,4]; esp=['register',16,4]
    suffix=[['INT_SUB',esp,[esp,['const',4,4]]], ['STORE',None,[['space','ram',0],esp,['const',terminal,4]]],['CALLIND',None,[u]]]
    if raw in REG_SOURCE:
        need(sel=='08' and ops==[['COPY',u,[['register',REG_SOURCE[raw],4]]],*suffix], 'indirect register literal tuple')
        return 'register:'+str(REG_SOURCE[raw])+':4'
    need(raw=='ff54241c' and sel=='0408' and ops==[['INT_ADD',['unique',30208,4],[['const',28,4],esp]],['LOAD',['unique',94720,4],[['space','ram',0],['unique',30208,4]]],['COPY',u,[['unique',94720,4]]],*suffix], 'indirect stack literal tuple')
    return 'stack:esp+0x1c:4'


def predict(packet, entries, owners, thunks, pcl, guards, imports):
    entry,row,sel,raw = packet; pc,size,form,ops=row; target = direct(ops)
    kind='native'; reason=''; stmt=None; cls='ordinary'; witness=''; token=''; contact_operand=''
    imported=imports.get((form,sel,raw))
    if imported:
        witness=hex(imported[0][0]); reason=compare_import((row,sel,raw),imported)
        kind='stop'; cls = 'held-import' if form=='CALL' else 'held-import-value'
        contact_operand='ram:'+hex(ops[0][2][0][1])+':4'
    elif form=='CALL':
        kind='stop'
        if ops[-1][0]=='CALL':
            need(raw.startswith('e8') and size==5 and sel=='08', 'near CALL record')
            cls,reason=contact_kind(target, owners, thunks, entries)
            coordinate_matches(raw,target,pc+size,4)
            need(ops[-2][0]=='STORE' and ops[-2][2][-1]==['const',pc+size,4], 'near CALL retained resume')
        else:
            need(ops[-1][0]=='CALLIND' and raw.startswith('ff') and target is None, 'unexpected indirect form')
            cls,reason='unresolved-indirect','not-near-direct-call'
            contact_operand=indirect_operand(ops,raw,sel,pc+size)
    elif form=='RET':
        need(target is None and raw in CLEANUPS and sel=='08' and ops[-1]==['RETURN',None,[['register',644,4]]], 'RET certificate')
        esp=['register',16,4]; eip=['register',644,4]
        literal_ops=[['LOAD',eip,[['space','ram',0],esp]],['INT_ADD',esp,[esp,['const',4,4]]]]
        if raw!='c3': literal_ops.append(['INT_ADD',esp,[esp,['const',CLEANUPS[raw],4]]])
        need(ops==[*literal_ops,['RETURN',None,[eip]]],'RET literal record')
        kind,cls='ret','return'; stmt=f'return ret(m,{pc:#x},{size},{CLEANUPS[raw]});'
    elif form.startswith('J') or form=='MOVSD.REP':
        spec=guards.get(literal_guard_signature(row)); need(spec is not None, 'no W42 guard with exact typed predicate')
        token,oldsel,encoding,wit=spec; witness=hex(wit)
        need(sel==oldsel and raw.startswith(encoding) and target in pcl and pcl[target]==entry, 'guard encoding, selectors or local destination')
        if form!='MOVSD.REP': coordinate_matches(raw,target,pc+size,1 if size==2 else 4)
        # Unconditional JMP can sit at an orphan end. The next-address literal
        # remains in the generated return; it does not constitute an issued edge.
        if form!='JMP':
            need(pcl.get(pc+size)==entry, 'conditional/REP next address outside this orphan')
        stmt=f'return branch(0x0,{target:#x},{pc+size:#x},{token}(m,{pc:#x}));'
        kind,cls='branch',('rep-local' if form=='MOVSD.REP' else 'direct-local')
    else:
        need(form in ORDINARY and target is None and pcl.get(pc+size)==entry, f'unhandled ordinary or orphan fallthrough {pc:#x}')
    if kind=='stop': stmt=stop_line(pc,form,reason,ops)
    return {'entry':entry,'row':row,'widths':sel,'raw':raw,'kind':kind,'reason':reason,'target':target,'statement':stmt,'class':cls,'witness':witness,'guard':token,'contact_operand':contact_operand}


def check_statement(expected, actual, exact_native=None):
    pc,size,form,ops=expected['row']
    if expected['kind']=='native':
        invocation=native_line(actual,form,pc)
        if exact_native is not None:
            need(invocation==exact_native,f'ordinary literal witness mismatch {pc:#x}')
        return invocation
    need(actual==expected['statement'], f'wrong retained terminal/guard at {pc:#x}')
    return None


def check_post(path, expected, native_witnesses, guard_bodies):
    man=json.loads(checked(path/'manifest.json',POST)); need(man['linked'] is False and man['runtime_authority'] is False and man['scope']=='detached-helpers-only' and man['schema']==1,'post authority')
    need([man[k] for k in ('predecessor_index','roster','parent_manifest','trial','second','owners')]==[I,R,P,T,Q,O],'post ancestry')
    cpp=checked(path/'review.cpp',man['files']['review.cpp']).decode('ascii'); rows=tsv(checked(path/'sites.tsv',man['files']['sites.tsv']),SITE_FIELDS)
    loc=tsv(checked(path/'locations.tsv',man['files']['locations.tsv']),['entry','end','pc','line'])
    for token,body in guard_bodies.items():
        need(kernel_body(cpp,token)==body, f'predicate definition changed {token}')
    lines=cpp.splitlines(); need(len(re.findall(r'^case ',cpp,re.M))==len(expected),'hidden or missing cases')
    need(cpp.count('default: return stop(pc,"dispatch","unaligned instruction");')==len({r['entry'] for r in expected}), 'incorrect alignment guard count')
    repeats={}; old_native=0; coords={}; literal=0
    for i,(ex,site,where) in enumerate(zip(expected,rows,loc,strict=True)):
        ep=ex['entry']; pc,size,form,ops=ex['row']; target=ex['target']; kind=ex['kind']
        need([site[k] for k in SITE_FIELDS]==[hex(pc),str(size),str(len(ops)),'',form,kind,'' if target is None else hex(target),ex['reason']], f'changed ledger {pc:#x}')
        ix=int(where['line'])-1; need(2<=ix<=len(lines)-4,'post case line bounds')
        need((where['entry'],where['end'],where['pc'])==(hex(ep),hex(ex['limit']),hex(pc)) and lines[ix:ix+2]==[f'case {pc:#x}:',case_line(pc,size,ops,kind)],f'case/coordinate mismatch {pc:#x}')
        if i==0 or ep!=expected[i-1]['entry']:
            need(lines[ix-2:ix]==[f'Transfer orphan_{ep:08x}([[maybe_unused]] Client& m,u32 pc) {{','switch(pc) {'], 'missing isolated entry or switch')
        if i+1==len(expected) or ep!=expected[i+1]['entry']:
            need(lines[ix+3:ix+6]==['default: return stop(pc,"dispatch","unaligned instruction");','}','}'],'altered orphan end guard')
        else:
            need(int(loc[i+1]['line'])==ix+4,'extra case statement')
        key=native_id(ex['row'],ex['widths'],ex['raw']) if kind=='native' else None; witness=native_witnesses.get(key); prior=witness[0] if witness else repeats.get(key)
        value=check_statement(ex,lines[ix+2],prior)
        if kind=='native':
            repeats[key]=value; old_native+=bool(witness)
        if kind=='stop': literal+=1
        coords[pc]=ix+1
    kinds=dict(Counter(r['kind'] for r in expected)); stops=dict(Counter(r['reason'] for r in expected if r['kind']=='stop'))
    need(man['entries']==27 and man['rows']==len(expected) and kinds==man['kinds'] and stops==man['stops'], 'post counts')
    return {'exact_retained_stop_statements':literal,'exact_branch_statements':kinds['branch'],'exact_return_statements':kinds['ret'],'W42_matched_native_call_sites':old_native,'native_call_sites':kinds['native'],'W42_predicate_definitions_equal':len(guard_bodies),'exact_default_guards':27,'manifest_sha256':sha((path/'manifest.json').read_bytes())},coords


def rejected(f, key):
    try:
        f()
    except ValueError as exc:
        need(key in str(exc),'different control rejection: '+str(exc)); return
    raise ValueError('synthetic control was accepted: '+key)


def synthetic():
    # Separately invented coordinate corpus. No guest traces or arithmetic.
    ops=[['TEST_TAG',None,[['register',454,3]]]]; pc=0xa1
    def anchor(kind,stmt,form):
        return {'kind':kind,'statement':stmt,'row':[pc,2,form,ops]}
    hold=stop_line(pc,'CASE','withheld',ops); a=anchor('stop',hold,'CASE')
    check_statement(a,hold)
    rejected(lambda:check_statement(a,hold.partition(' // ')[0]),'wrong retained terminal')
    rejected(lambda:check_statement(a,hold.replace('454,3','455,3')),'wrong retained terminal')
    rejected(lambda:check_statement(a,'return call(m,0xa1);'),'wrong retained terminal')
    rejected(lambda:check_statement(a,hold+'\nside_effect();'),'wrong retained terminal')
    branch='return branch(0x0,0xb7,0xa3,op_FAKE_1234567812345678(m,0xa1));'; b=anchor('branch',branch,'FAKE')
    for changed in (branch.replace('0x0','0xf'), branch.replace('0xb7','0xb8'),branch.replace('0xa3','0xa4'),branch.replace('12345678','98765432'),branch.replace('0xa1','0xa0')):
        rejected(lambda:check_statement(b,changed),'wrong retained terminal')
    rr=anchor('ret','return ret(m,0xa1,2,21);','RET'); rejected(lambda:check_statement(rr,'return ret(m,0xa1,2,22);'),'wrong retained terminal')
    n=anchor('native',None,'FAKE'); stmt='op_FAKE_1234567812345678(m,0xa1,0x5u);'; allowed=check_statement(n,stmt)
    rejected(lambda:check_statement(n,stmt.replace('0x5u','0x6u'),allowed),'ordinary literal witness mismatch')
    rejected(lambda:check_statement(n,stmt+' evil();',allowed),'invalid native')
    need(contact_kind(1,{1,2},{1},{3})==('W42-thunk','call-thunk') and contact_kind(2,{1,2},{1},{3})==('W42-nonthunk','call-unowned-resume') and contact_kind(3,{1,2},{1},{3})==('W44-source-only','call-unresolved-entry'),'synthetic contacts')
    rejected(lambda:contact_kind(4,{1,2},{1},{3}),'uncategorized direct destination')
    coordinate_matches('aa02',7,5,1); coordinate_matches('aafe',3,5,1)
    rejected(lambda:coordinate_matches('aa03',7,5,1),'literal relative coordinate')
    rejected(lambda:coordinate_matches('aaff',-124,5,1),'literal relative coordinate')
    return 15


def main():
    arg=argparse.ArgumentParser(description=__doc__)
    for name,default in [('root','.'),('baseline',B),('roster',W44+'/inspection.tsv'),('baseline-sha',S),('baseline-catalog-sha',C),('baseline-index-sha',I),('roster-sha',R)]: arg.add_argument('--'+name,default=default)
    arg.add_argument('--post'); arg.add_argument('--evidence',type=Path); a=arg.parse_args()
    need([a.baseline_sha,a.baseline_catalog_sha,a.baseline_index_sha,a.roster_sha]==[S,C,I,R], 'supplied pins are not W44 pins')
    root=Path(a.root).resolve(); base=root/a.baseline; rost=root/a.roster; w43=root/W43; index=json.loads(checked(base.parent/'INDEX.json',I)); cat=json.loads(checked(base/'generated.json',C)); r=spans(checked(rost,R)); r43=spans(checked(w43/'inspection.tsv',F43))
    need(index['input_sha256']==cat['inputs']['client']==IMAGE and index['integrity']['generated/generated.json']==C and index['integrity']['generated/sites.tsv']==cat['files']['sites.tsv']==S and cat['files']['gaps.tsv']==GAPS and index['live_clearance'] is False,'predecessor chain')
    owners=tsv(checked(base.parent/'export/functions.tsv',O),'entry_va name thunk name_source body_byte_count inclusive_ranges'.split()); ents={int(x['entry_va'],16) for x in owners}; thunks={int(x['entry_va'],16) for x in owners if x['thunk']=='1'}
    image=checked(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE)
    packets=sorted([p for d,pin in PIN_FILES.items() for p in packet_rows(checked(rost.parent/d/'packets.jsonl',pin))],key=lambda p:p[1][0]); bypc={x[1][0]:x[0] for x in packets};
    need(len(packets)==len(bypc)==1440 and len(r)==27 and {x[0] for x in packets}==set(r),'packet set')
    for e,row,w,raw in packets:
        pc,n,_,_=row; need(image[pc-0x400000:pc-0x400000+n].hex()==raw,'packet literal bytes')
    selected={compact(row[1:])[1:-1].encode() for _,row,_,_ in packets if row[2] in ORDINARY}; guards,imports,native_wits,guard_bodies=old_witnesses(root,base,cat,image,selected)
    expected=[predict(p,r,ents,thunks,bypc,guards,imports) for p in packets]
    next_pc={e:e for e in r}
    for x in expected:
        e=x['entry']; pc,n=x['row'][:2]; need(len(r[e])==1 and next_pc[e]==pc,'discontiguous W44 entry'); x['limit']=r[e][0][1]+1; next_pc[e]=pc+n
    need(all(next_pc[e]==r[e][0][1]+1 for e in r),'W44 packet incomplete')
    w44_bytes=address_set(r); w43_bytes=address_set(r43); direct_tgt={hex(x['target']).encode() for x in expected if x['row'][2]=='CALL' and x['target'] is not None}
    old_ingress=[]; issued_targets={}; contents=checked(base/'sites.tsv',S)
    for line in io.BytesIO(contents):
        cells=line.rstrip(b'\r\n').split(b'\t'); pc,target=cells[0],cells[-2]
        need(pc not in w44_bytes,'overlapping W42 listing')
        if pc in direct_tgt:issued_targets[int(pc,16)]=cells
        if target in w43_bytes or target in w44_bytes: old_ingress.append([c.decode() for c in cells])
    del contents
    need(old_ingress==[['0x65c100','5','1','0x65c100','JMP','stop','0x65b8c0','out-of-body-branch']], 'changed W42 incoming cuts across either corpus')
    # Read the *actual* held W42 line too; its retained operand is data, not an edge.
    old_band='bands/00650000.cpp'; old_code=checked(base/old_band,cat['files'][old_band]).decode('ascii'); held42=stop_line(0x65c100,'JMP','out-of-body-branch',[['BRANCH',None,[['ram',0x65b8c0,4]]]])
    need('\ncase 0x65c100:\n// guest 0x65c100 size=5 ops=1 kind=stop\n'+held42+'\n' in old_code,'W42 ingress physical stop')
    need(set(issued_targets)=={t for t in (x['target'] for x in expected) if t in ents}, 'listed W42 destination identity')
    for t,cells in issued_targets.items():
        need(int(cells[3],16)==t and (cells[5]==b'stop')==(t in thunks), 'owned target row/thunk terminal')
    parent=json.loads(checked(w43/'sources/manifest.json',P)); need(parent['runtime_authority'] is False and parent['linked'] is False and parent['roster']==F43 and parent['trial']==T43 and parent['owners']==O,'W43 authority')
    src43=checked(w43/'sources/review.cpp',parent['files']['review.cpp']).decode('ascii').splitlines(); s43=tsv(checked(w43/'sources/sites.tsv',parent['files']['sites.tsv']),SITE_FIELDS); l43=tsv(checked(w43/'sources/locations.tsv',parent['files']['locations.tsv']),['entry','end','pc','line']); trial43={r[1][0]:r for r in packet_rows(checked(base.parent/'trial/packets.jsonl',T43))}; prior=[]
    old_stop_reasons=Counter(); old_call_classes=Counter()
    for s,l in zip(s43,l43,strict=True):
        pc=int(s['va'],16); e,row,_,raw=trial43[pc]; ix=int(l['line'])-1
        if s['kind']=='stop':
            need(s['va']==l['pc'] and hex(e)==l['entry'] and s['owner']=='' and src43[ix:ix+3]==[f'case {pc:#x}:',case_line(pc,row[1],row[3],'stop'),stop_line(pc,row[2],s['reason'],row[3])],'incomplete retained W43 stop')
            old_stop_reasons[s['reason']]+=1
        if row[2]=='CALL':
            t=direct(row[3]); need(s['kind']=='stop', 'W43 enabled call')
            if t is None:
                need(raw.startswith('ff') and s['target']=='' and s['reason']=='not-near-direct-call', 'W43 indirect contact')
                old_call_classes['unresolved-indirect']+=1
            else:
                cls,why=contact_kind(t,ents,thunks,r); coordinate_matches(raw,t,pc+row[1],4)
                need(raw.startswith('e8') and hex(t)==s['target'] and why==s['reason'], 'W43 direct contact')
                old_call_classes[cls]+=1
        if s['target'].encode() not in w44_bytes:continue
        pc=int(s['va'],16); e,row,_,raw=trial43[pc]; ix=int(l['line'])-1; target=direct(row[3]); need(target in r and s['va']==l['pc'] and hex(e)==l['entry'] and raw.startswith('e8') and s['owner']=='' and s['reason']=='call-unresolved-entry' and row[2]=='CALL' and s['kind']=='stop' and hex(target)==s['target'] and src43[ix:ix+3]==[f'case {pc:#x}:',case_line(pc,row[1],row[3],'stop'),stop_line(pc,'CALL',s['reason'],row[3])], 'W43 held physical origin')
        prior.append([hex(e),hex(pc),hex(target),l['line'],s['reason']])
    need(len(prior)==45 and len({v[2] for v in prior})==26,'W43 inbound count')
    need(sum(old_stop_reasons.values())==330 and old_stop_reasons==parent['stops'] and old_call_classes=={'W42-nonthunk':238,'W42-thunk':12,'W44-source-only':45,'unresolved-indirect':24},'W43 hold totals')
    reasons=Counter(x['reason'] for x in expected if x['reason']); kinds=Counter(x['kind'] for x in expected); cls=Counter(x['class'] for x in expected); directs=[x for x in expected if x['row'][2]=='CALL' and x['target'] is not None]
    report={'scope':'static-source-only','executed_game_or_generated_code':False,'linked':False,'runtime_authority':False,'entries':len(r),'rows':len(expected),'kinds':kinds,'stops':reasons,'classes':cls,'enabled_calls':0,'W42_verified_old_ingress':old_ingress,'W42_to_W44_literal_target_contacts':0,'W43_held_incoming':len(prior),'W43_held_distinct_targets':len({v[2] for v in prior}),'distinct_direct_targets_W44':len({x['target'] for x in directs}),'W42_targets_with_held_first_instruction':sorted(hex(t) for t,c in issued_targets.items() if c[5]==b'stop'),'W42_guard_witnesses':len(guards),'exact_reference_native_sites':sum(native_id(x['row'],x['widths'],x['raw']) in native_wits for x in expected if x['kind']=='native'),'native_reference_scope':'exact records in the three W42 bands used for guard/import witnesses; no substitution of values','synthetic_rejections':synthetic()}
    need(kinds=={'native':1140,'branch':127,'ret':50,'stop':123} and reasons=={'call-thunk':6,'call-unowned-resume':83,'call-unresolved-entry':1,'not-near-direct-call':31,'import:MSVCR80.dll!sprintf':1,'import-value:MSVCR80.dll!memmove_s':1}, 'unanticipated holds')
    need([(hex(x['row'][0]),hex(x['target'])) for x in expected if x['class']=='W44-source-only']==[('0x52d1e2','0x52c930')], 'W44 source-only contact')
    call_rows=[x for x in expected if x['row'][2]=='CALL']; report['enabled_calls']=sum(x['kind']!='stop' for x in call_rows)
    need(len(call_rows)==122 and not report['enabled_calls'], 'call enabled')
    report['literal_indirect_operands']=Counter(x['contact_operand'] for x in expected if x['contact_operand'])
    report['typed_branch_RAM_label_occurrences']=sum(tag in ('BRANCH','CBRANCH') for x in expected if x['kind']=='branch' for tag,_,_ in x['row'][3])
    report['last_record_kind_by_entry']=Counter(x['kind'] for x in expected if x['row'][0]+x['row'][1]==x['limit'])
    report['W43_retained_stops']=old_stop_reasons; report['W43_held_call_classes']=old_call_classes
    coords={}
    if a.post:
        path=root/a.post; report['post'],coords=check_post(path,expected,native_wits,guard_bodies)
        links=sorted([(43,int(e,16),int(pc,16),int(t,16)) for e,pc,t,_,_ in prior]+[(44,x['entry'],x['row'][0],x['target']) for x in expected if x['class']=='W44-source-only'],key=lambda v:(v[0],v[2]))
        origin_bytes=('layer\tentry\tpc\ttarget\n'+''.join(f'{layer}\t{e:#x}\t{pc:#x}\t{t:#x}\n' for layer,e,pc,t in links)).encode('ascii')
        m=json.loads(checked(path/'manifest.json',POST)); need(checked(path/'origins.tsv',m['files']['origins.tsv'])==origin_bytes,'origin file differs from literal stopped contacts')
        report['post']['inert_origin_coordinates']=len(links)
    if a.evidence:
        def emit(name,headers,rows):
            out=io.StringIO(); wr=csv.writer(out,delimiter='\t',lineterminator='\n'); wr.writerow(headers); wr.writerows(rows); (a.evidence/name).write_bytes(out.getvalue().encode('ascii'))
        a.evidence.mkdir(parents=True,exist_ok=True)
        def row_evidence(x):
            pc,size,form,ops=x['row']; t=x['target']; w=native_wits.get(native_id(x['row'],x['widths'],x['raw'])) if x['kind']=='native' else None
            statement=x['statement'] or (f'{w[0][0]}(m,{pc:#x}{w[0][1]});' if w else '')
            labels=','.join(hex(ins[0][1]) for tag,_,ins in ops if tag in ('BRANCH','CBRANCH') and ins[0][0]=='ram') if x['kind']=='branch' else ''
            return [hex(x['entry']),hex(pc),size,form,x['kind'],x['class'],'' if t is None else hex(t),x['reason'],x['widths'],x['raw'],len(ops),sha(compact(ops).encode()),x['witness'] or (hex(w[1]) if w else ''),x['guard'],statement,coords.get(pc,''),x['contact_operand'],labels]
        emit('ledger.tsv','entry pc size mnemonic kind classification target reason selectors raw ops typed_sha256 witness_pc guard expected_statement post_case_line literal_contact_operand ordered_branch_labels'.split(),(row_evidence(x) for x in expected))
        emit('parent-cuts.tsv',['parent_entry','pc','target','case_line','reason'],prior)
        emit('direct-targets.tsv',['target','count','status','W42_first_mnemonic','W42_first_kind','W42_first_reason'],([hex(t),sum(x['target']==t for x in directs),next(x['class'] for x in directs if x['target']==t),*((s[4].decode(),s[5].decode(),s[-1].decode()) if (s:=issued_targets.get(t)) else ('','',''))] for t in sorted({x['target'] for x in directs})))
        (a.evidence/'report.json').write_bytes((json.dumps(report,indent=2,sort_keys=True)+'\n').encode())
    print(json.dumps(report,sort_keys=True))


if __name__=='__main__':
    main()
