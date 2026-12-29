"""Read-only input audit. Never imports repository modules or runs native/IR instructions.

Usage: python -I -B review.py REPOSITORY [--check]
Writes four evidence files beside this script, or compares them without writing.
"""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct

W6 = 'runs/sho-init-913311e/export/indexed/'
W16 = 'runs/sho-machine-ops-913311e/'
IR = 'sho.text.jsonl.gz'
PINS = {
    'image': ('Storm Hawks Sky Race/dev/game/sho.exe', '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'),
    'owners': ('runs/sho-methods-913311e/approved/export/functions.tsv', 'c09f51c817ecc91df5a06f6199f1b19700f0ddcf1c6512be8c2cbde896ca868b'),
    'sites': (W16+'generated/sites.tsv', 'f0840ae302d126474ba7eb7bd94a0fe62f6f366d20f27198be79ff33eadf758a'),
    'run': (W16+'INDEX.json', '55d084c52340d9687bc8769161ab65a27972d835e10198adadbc895cae3906df'),
    'constructors': (W16+'checks/constructors.tsv', 'd87480441c9e6997c6bd29e8609c23e45c63f240ef2e89e4afad97c47c22d704'),
    'order': ('runs/sho-bringup-913311e/output/InitTables/ordered_slots.tsv', 'ba864c512f45762cac0435772c35919ea72bff5072b3de1a065c5dbef720dd8b'),
    'regs': ('runs/sho-effects-913311e/output/CtorProof/registrations.tsv', '7fbd825aa980f7b4f53d5a196978f73b2e29d123b052143bd92cffa2cd517aa2'),
    'prior': ('runs/sho-libraries-913311e/output/HeapReview/evidence.json', '8c41f876ca55641ae609ad5bfd7c4ff32a58210874103e20dddfee46ce233b43'),
    'index': (W6+'index.json', 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db'),
    'ir': (W6+IR, 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'),
    'bands': (W6+IR+'.tsv', '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'),
    'widths': (W6+IR+'.widths', 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'),
    'registers': (W6+IR+'.registers.tsv', 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489'),
}
ESP, EAX, ESI, FOUR, SPACE = ['register',16,4], ['register',0,4], ['register',24,4], ['const',4,4], ['space','ram',0]
INT = lambda s: int(s, 16)

def need(ok, what):
    if not ok:
        raise ValueError(what)

def sha(b):
    return hashlib.sha256(b).hexdigest()

def rows(path):
    with path.open(encoding='utf-8', newline='') as src:
        yield from csv.DictReader(src, delimiter='\t', quoting=csv.QUOTE_NONE)

def named(items, name):
    return {INT(i[name]):i for i in items}

class PE:
    def __init__(self, data):
        self.data = data
        pe = struct.unpack_from('<I', data, 0x3c)[0]
        filehdr, opt = pe+4, pe+24
        u16 = lambda off: struct.unpack_from('<H', data, off)[0]
        need(data[:2] == b'MZ' and data[pe:pe+4] == b'PE\0\0' and u16(filehdr) == 0x14c and u16(opt)==0x10b, 'not x86 PE32')
        self.base = struct.unpack_from('<I', data, opt+28)[0]
        sections = opt+u16(filehdr+16)
        self.sections = []
        for i in range(u16(filehdr+2)):
            pos = sections+40*i
            name, vs, rva, rs, offset = struct.unpack_from('<8s4I', data, pos)
            flags = struct.unpack_from('<I', data, pos+36)[0]
            self.sections.append((name.rstrip(b'\0'), self.base+rva, vs, rs, offset, flags))
        self.imp = struct.unpack_from('<II', data, opt+104)

    def section(self, va, n):
        matches = [s for s in self.sections if s[1] <= va and va+n <= s[1]+s[2]]
        need(len(matches)==1, f'no unique mapped section at {va:#x}')
        return matches[0]

    def get(self, va, n):
        s = self.section(va, n)
        delta = va-s[1]
        need(delta+n <= s[3], f'not file backed at {va:#x}')
        raw = self.data[s[4]+delta:s[4]+delta+n]
        need(len(raw)==n, 'short file')
        return raw

    def import_at(self, slot):
        def cstring(rva):
            va = self.base+rva
            s = self.section(va, 1)
            p = s[4]+va-s[1]
            end = self.data.index(0, p, s[4]+min(s[2],s[3]))
            return self.data[p:end].decode('ascii')
        imports = []
        start, size = self.imp
        for pos in range(start, start+size, 20):
            orig, _, _, dll, first = struct.unpack('<5I', self.get(self.base+pos,20))
            if not any((orig,dll,first)):
                break
            need(orig and first and dll, 'incomplete import descriptor')
            for i in range(65536):
                name = int.from_bytes(self.get(self.base+orig+4*i,4),'little')
                if not name:
                    break
                if slot==self.base+first+4*i:
                    need(not name & 0x80000000, 'ordinal import')
                    imports.append(cstring(dll)+'!'+cstring(name+2))
        need(len(imports)==1, 'not a unique named import')
        return imports[0]

class Owners:
    def __init__(self, path):
        self.rows = named(rows(path), 'entry_va')
        self.known = {}
        intervals = []
        for start, r in self.rows.items():
            spans = [tuple(INT(n) for n in span.split('-')) for span in r['inclusive_ranges'].split(';')]
            intervals.extend((lo,hi+1,start) for lo,hi in spans)
            need(sum(hi+1-lo for lo,hi in spans)==int(r['body_byte_count']), 'owner extent size')
            self.known[start] = spans
        self.ranges = sorted(intervals)
        self.lows = [lo for lo,_,_ in self.ranges]
        need(all(a[1]<=b[0] for a,b in zip(self.ranges,self.ranges[1:])), 'owner overlap')

    def at(self, pc, n=1):
        i = bisect_right(self.lows,pc)-1
        if i>=0:
            lo, hi, owner = self.ranges[i]
            if lo<=pc and pc+n<=hi:
                return owner
        return 0

class Index:
    def __init__(self, files):
        self.ir = files['ir']
        self.widths = files['widths'].read_bytes()
        self.index = json.loads(files['index'].read_bytes())
        self.bands = named(rows(files['bands']), 'band_va')
        need(self.index['ram_id']==417 and self.index['language']=='x86:LE:32:default', 'IR dialect')

    def lines(self, bands):
        with self.ir.open('rb') as f:
            for key in sorted(bands):
                b = self.bands[key]
                f.seek(int(b['file_offset']))
                gz = f.read(int(b['compressed_bytes']))
                need(sha(gz)==self.index['bands'][b['band_va']], 'compressed band hash')
                cursor = int(b['widths_offset'])
                for line in gzip.decompress(gz).splitlines():
                    pc = int(line[1:line.index(b',')]); n = line.count(b'["space",')
                    yield pc, line, self.widths[cursor:cursor+n]
                    cursor += n
                need(cursor==int(b['widths_offset'])+int(b['widths_bytes']), 'selector cursor')

    def take(self, pcs):
        result = {}
        for pc,line,widths in self.lines({v&~65535 for v in pcs}):
            if pc in pcs:
                record=json.loads(line)
                memory=[args for op,_,args in record[3] if op in ('LOAD','STORE')]
                need(len(widths)==len(memory) and all(m[0]==SPACE for m in memory), 'memory selector format')
                result[pc] = (record,widths)
        need(set(result)==pcs, 'missing IR rows')
        return result

def near(pc, target, opcode=0xe8):
    return bytes([opcode]) + ((target-pc-5) & 0xffffffff).to_bytes(4,'little')

def check_call(pc, target, record, widths):
    need(record==[pc,5,'CALL', [['INT_SUB',ESP,[ESP,FOUR]], ['STORE',None,[SPACE,ESP,['const',pc+5,4]]],
                                ['CALL',None,[['ram',target,4]]]]] and widths==b'\x08', f'CALL shape at {pc:#x}')

def setup(window, pe, ir):
    # Straight-line single dword PUSH, optionally separated from CALL by an ESP-disjoint store.
    pc=window[-1]; candidates=window[:-1]; gap=[]
    while candidates:
        p=candidates[-1]; record,sw=ir[p]; _,n,mnem,ops=record; raw=pe.get(p,n)
        if mnem=='PUSH':
            need((n==2 and raw[0]==0x6a) or (n==5 and raw[0]==0x68), 'size not PUSH imm')
            size=int.from_bytes(raw[1:],'little',signed=True) & 0xffffffff
            tmp=ops[0][1]
            need(size>0 and tmp[0]=='unique' and tmp[2]==4 and sw==b'\x08' and ops==[
                ['COPY',tmp,[['const',size,4]]],['INT_SUB',ESP,[ESP,FOUR]],['STORE',None,[SPACE,ESP,tmp]]], 'PUSH shape')
            return p, size, list(reversed(gap))
        # MOV [ESP+disp8],GPR. Only a whole dword at a positive displacement >=4 is disjoint.
        need(n==4 and raw[0]==0x89 and raw[1]&0xc7==0x44 and raw[2]==0x24 and 4<=raw[3]<=127 and mnem=='MOV', f'unreviewed intervening row at {p:#x}')
        addr,src=ops[0][1],ops[1][1]; reg=['register',4*((raw[1]>>3)&7),4]
        need(addr[0]=='unique' and src[0]=='unique' and addr!=src and addr[2]==src[2]==4 and sw==b'\x04' and ops==[
            ['INT_ADD',addr,[['const',raw[3],4],ESP]],['COPY',src,[reg]],['STORE',None,[SPACE,addr,src]]], 'stack store shape')
        gap.append(p); candidates=candidates[:-1]
    raise ValueError(f'no constant size at {pc:#x}')

def tsv(records, fields):
    s=io.StringIO(newline=''); dst=csv.DictWriter(s,fieldnames=fields,delimiter='\t',lineterminator='\n'); dst.writeheader(); dst.writerows(records)
    return s.getvalue().encode()

def audit(repo):
    files={k:repo/path for k,(path,_) in PINS.items()}
    for k,p in files.items():
        with p.open('rb') as f:
            need(hashlib.file_digest(f,'sha256').hexdigest()==PINS[k][1], 'source hash: '+k)
    pe=PE(files['image'].read_bytes()); owners=Owners(files['owners']); idx=Index(files)
    order=[r for r in rows(files['order']) if r['phase']=='C++']; table=b''.join(pe.get(INT(r['slot_va']),4) for r in order)
    for i,r in enumerate(order):
        need(int(r['index'])==i and INT(r['slot_va'])==0x8a4a48+4*i and INT(r['target_va'])==int.from_bytes(table[i*4:i*4+4],'little'), 'C++ slots')
    roots=named((r for r in order if INT(r['target_va'])), 'target_va')
    need(len(order)==1954 and len(roots)==sum(INT(r['target_va'])!=0 for r in order)==1301 and
         all(owners.at(p)==p and owners.rows[p]['thunk']=='0' for p in roots), 'C++ root identity')
    regs=named(rows(files['regs']),'root'); ctors=named(rows(files['constructors']),'root')
    need(len(regs)==855 and set(regs)<=set(roots) and set(ctors)==set(roots), 'root universe')
    for p,r in regs.items():
        need(r['index']==roots[p]['index'] and r['slot']==roots[p]['slot_va'], 'registration slot identity')
    prior=json.loads(files['prior'].read_bytes()); prior_pcs=named(prior['sites'],'pc'); prov=prior['import']
    thunk,array,slot=map(INT,(prov['thunk'],prov['new[] stub'],prov['slot']))
    symbol=pe.import_at(slot)
    need(symbol=='MSVCR80.dll!??2@YAPAXI@Z' and pe.get(thunk,6)==b'\xff\x25'+slot.to_bytes(4,'little') and pe.get(array,5)==near(array,thunk,0xe9) and
         all(owners.rows[p]['thunk']=='1' and owners.known[p]==[(p,p+n-1)] for p,n in [(thunk,6),(array,5)]), 'thunk identity')

    # Discovery uses ALL indexed starts in approved root ranges, not registration order or a target-name predicate on W16.
    bands={key for p in roots for lo,hi in owners.known[p] for key in range(lo&~65535,hi+1,65536)}
    body=defaultdict(list); sizes=Counter(); hit={}; root_ir={}
    for pc,line,w in idx.lines(bands):
        o=owners.at(pc)
        if o not in roots: continue
        rec=json.loads(line); n=rec[1]; need(owners.at(pc,n)==o, 'instruction crosses root extent')
        body[o].append(pc); sizes[o]+=n; root_ir[pc]=(rec,w)
        if n==5:
            raw=pe.get(pc,n)
            for target in (thunk,array):
                if raw==near(pc,target):
                    check_call(pc,target,rec,w); hit[pc]=(o,target)
    need(all(sizes[o]==int(owners.rows[o]['body_byte_count']) for o in roots), 'incomplete root body coverage')
    extra={thunk,array,0x694d78,0x694d8e,0x694d93,0x694d95,0x694d97,0x694d9c,0x694da1,0x694da6,0x694bff,0x694c05}|set(prior_pcs)
    roothex={hex(x) for x in roots}; extrahex={hex(x) for x in extra}; sites={}; ledger_hits=set()
    for s in rows(files['sites']):
        if s['owner'] in roothex:
            pc=INT(s['va']); sites[pc]=s
            rec=root_ir[pc][0]
            need((s['owner'],int(s['size']),s['mnemonic'],int(s['ops']))==(hex(owners.at(pc,rec[1])),rec[1],rec[2],len(rec[3])), 'W16 root row differs')
            if s['mnemonic']=='CALL' and s['target'] in (hex(thunk),hex(array)): ledger_hits.add(pc)
        elif s['va'] in extrahex:
            sites[INT(s['va'])]=s
    need(ledger_hits==set(hit) and set(root_ir)<=set(sites) and not set(hit)&set(prior_pcs), 'W16 independently enumerated call set')
    need(all(sites[p]['kind']=='service' and sites[p]['owner']==r['owner'] and sites[p]['target']==hex(array if r['operation']=='new[]' else thunk) for p,r in prior_pcs.items()), 'previous four services')
    need(sites[0x694da1]['reason']=='offline:crt.constructor_dispatch', 'outer gate')
    summary=[]; protected={}; watch_globals=set(); local_callees=set(); previews=set(); selected_pcs=set(extra); root_list=[]
    for pc,(o,target) in sorted(hit.items()):
        path=body[o]; ix=path.index(pc); pre=path[:ix]; need(pre and pre[0]==o and all(sites[x]['kind']=='native' for x in pre) and
             all(a+root_ir[a][0][1]==b for a,b in zip(path[:ix],path[1:ix+1])), 'prefix not straight native rows')
        p,size,gap=setup(path[:ix+1],pe,root_ir); nextpc=pc+5; clean=nextpc
        if root_ir[clean][0][2]=='MOV':
            need(root_ir[clean][0][3]==[['COPY',ESI,[EAX]]] and pe.get(clean,2)==b'\x8b\xf0', 'non-cleanup resume')
            clean+=2
        rec=root_ir[clean][0]; need(pe.get(clean,3)==b'\x83\xc4\x04' and rec[1:3]==[3,'ADD'] and ['INT_ADD',ESP,[ESP,FOUR]] in rec[3], 'caller cleanup')
        for a in range(p+1,clean+3):
            need(a not in protected, 'overlapping setup windows'); protected[a]=pc
        ctor=ctors[o]; need(ctor['first_site']==hex(pc) and ctor['first_owner']==hex(o) and ctor['depth']=='0' and ctor['first_effect']=='import:'+symbol and
             ctor['class']=='blocked-certain' and sites[pc]['kind']=='stop' and sites[pc]['reason']=='call-thunk', 'prior root gate')
        after=path[ix+1:]; firstuse=next(a for a in after if any(EAX in args for _,_,args in root_ir[a][0][3])); branch=next(a for a in after if sites[a]['kind']=='branch')
        need(sites[branch]['mnemonic']=='JZ', 'not a zero/equal check')
        test=next(a for a in after if root_ir[a][0][2] in ('CMP','TEST'))
        need(test<branch, 'missing pointer comparison')
        pubs=defaultdict(list)
        for a in after:
            for op,out,args in root_ir[a][0][3]:
                if op=='COPY' and out and out[0]=='ram' and out[2]==4 and args[0][0]=='register' and pe.section(out[1],4)[0]==b'.data':
                    pubs[out[1]].append(a)
        need(len(pubs)==1, 'no unique absolute publication cell'); (cell,writes),=pubs.items(); watch_globals.add(cell)
        registration=regs.get(o,{}); candidate=INT(registration['argument']) if registration else None
        if candidate:
            call=INT(registration['registration_call']); push=INT(registration['push']); need(call>pc and sites[call]['target']=='0x694c8c' and pe.get(push,5)==b'\x68'+candidate.to_bytes(4,'little') and pe.get(call,5)==near(call,0x694c8c), 'registration evidence'); check_call(call,0x694c8c,*root_ir[call]); previews.add(candidate)
        local_callees.update(INT(sites[x]['target']) for x in after if sites[x]['kind']=='call' and sites[x]['target']!='0x694c8c')
        root_list.append(o); selected_pcs.update(path)
        volatile=[]
        for a in after[:after.index(branch)]:
            for op,_,args in root_ir[a][0][3]:
                for node in args:
                    if node[0]=='register' and 4<=node[1]<12:
                        volatile.append(f'{a:#x}:{op}:{node[1]}:{node[2]}')
        summary.append(dict(index=roots[o]['index'],slot=roots[o]['slot_va'],owner=hex(o),owner_extent=owners.rows[o]['inclusive_ranges'],pc=hex(pc),resume=hex(nextpc),target=hex(target),service_slot=hex(slot),w16=sites[pc]['reason'],push=hex(p),requested_bytes=size,gap=';'.join(map(hex,gap)),cleanup=hex(clean),first_eax_use=hex(firstuse),comparison=hex(test),conditional=hex(branch),zero_or_equal_target=sites[branch]['target'],literal_ecx_edx_inputs_before_first_jz=';'.join(dict.fromkeys(volatile)),publication_cell=hex(cell),root_stores=';'.join(map(hex,writes)),registration_call=registration.get('registration_call',''),possible_exit_argument=registration.get('argument',''),argument_W13_entry=(hex(candidate) if candidate in owners.rows else '') if candidate else '',other_root_calls=';'.join(hex(a)+':'+(sites[a]['target'] or sites[a]['reason']) for a in after if sites[a]['mnemonic']=='CALL')))

    # Audit every listed literal direct control target, including targets lost from a lowerer's reason column.
    # No interpretation, path evaluation or assumption about indirect entries.
    direct=re.compile(rb'\["(?:CALL|C?BRANCH)",null,\[\["ram",(\d+),4\]'); incoming=[]
    for a,line,_ in idx.lines(idx.bands):
        for match in direct.finditer(line):
            d=int(match[1]);
            if d in protected: incoming.append({'source':hex(a),'target':hex(d),'window':hex(protected[d])})
    # Select literal references through original .text bytes first; confirm typed IR nodes below.
    _, text, text_len, _, off, _=next(s for s in pe.sections if s[0]==b'.text'); needles=defaultdict(set)
    for cell in watch_globals:
        word=cell.to_bytes(4,'little'); pos=off
        while (pos:=pe.data.find(word,pos,off+text_len))!=-1:
            at=text+pos-off
            for a in range(at-11,at+1): needles[a].add(cell)
            pos+=1
    preview_unknown={p for p in previews if p not in owners.rows}; support={hex(p) for p in local_callees | (previews-preview_unknown)}
    open_previews={}; refs={}
    for s in rows(files['sites']):
        a=INT(s['va']); n=int(s['size']); start=a if a in preview_unknown else open_previews.pop(a,None)
        preview=start is not None and not s['owner']
        if preview and s['mnemonic']!='RET': open_previews[a+n]=start
        keep=preview or s['owner'] in support or a in selected_pcs
        if a in needles:
            for cell in needles[a]:
                if cell.to_bytes(4,'little') in pe.get(a,n): refs.setdefault(a,set()).add(cell); keep=True
        if keep:
            selected_pcs.add(a); sites[a]=s
    all_ir=idx.take(selected_pcs); witnesses=[]; xrefs=[]; accepted=Counter();
    for a in sorted(selected_pcs):
        (rec,widths),s=all_ir[a],sites[a]; n=rec[1]; o=owners.at(a,n)
        need((hex(o) if o else '', n, rec[2], len(rec[3]))==(s['owner'],int(s['size']),s['mnemonic'],int(s['ops'])), f'support row differs {a:#x}')
        witnesses.append(dict(pc=hex(a),bytes=pe.get(a,n).hex(),owner=s['owner'],kind=s['kind'],target=s['target'],reason=s['reason'],ir=rec,selector_widths=list(widths)))
        for cell in sorted(refs.get(a,())):
            roles=set()
            for op,out,args in rec[3]:
                if out and out[0]=='ram' and out[1]==cell: roles.add('absolute-write')
                for space,off,_ in args:
                    if off==cell and space in ('ram','const'): roles.add('absolute-read' if space=='ram' else 'literal-address')
            if roles:
                accepted[cell]+=1; xrefs.append(dict(cell=hex(cell),pc=hex(a),owner=s['owner'],mnemonic=rec[2],bytes=pe.get(a,n).hex(),typed_roles=';'.join(sorted(roles))))
    need(all_ir[thunk]==([thunk,6,'JMP',[['BRANCHIND',None,[['ram',slot,4]]]]],b'') and all_ir[array]==([array,5,'JMP',[['BRANCH',None,[['ram',thunk,4]]]]],b''), 'literal provider IR')
    evidence=b''.join(json.dumps(x,separators=(',',':')).encode()+b'\n' for x in witnesses)
    products={'sites.tsv':tsv(summary,summary[0].keys()), 'witness.jsonl':evidence, 'publication_refs.tsv':tsv(xrefs,xrefs[0].keys())}
    receipt=dict(scope='data only; no grants, execution, reachability or release claims',pins={p:h for p,h in PINS.values()},imagebase=hex(pe.base),symbol=symbol,thunk=hex(thunk),array_stub=hex(array),iat=hex(slot),ram_space_id=idx.index['ram_id'],selector_widths='one original address-space-selector width per LOAD/STORE in order, NOT access size; the memory value node has its own width',cpp_table_sha256=sha(table),table_words=len(order),distinct_roots=len(roots),non_null_registration_owners=len(regs),root_instruction_starts=len(root_ir),root_decoded_bytes=sum(sizes.values()),direct_calls=len(hit),by_target=dict(Counter(hex(t) for _,t in hit.values())),registration_subset=sum(o in regs for o,_ in hit.values()),other_subset=sum(o not in regs for o,_ in hit.values()),protected_definition='Every byte strictly after the size PUSH start through the last ADD ESP,4 byte, inclusive. The naturally encoded CALL return word is retained separately; not a literal branch.',all_listed_literal_control_targets_into_protected=incoming,first_blocker_of_first_ordered_root=ctors[INT(order[1]['target_va'])]['first_site'],prior_allocation_services=sorted(hex(x) for x in prior_pcs),root_callees_included=sorted(hex(x) for x in local_callees),orphan_argument_linear_previews=sorted(hex(x) for x in preview_unknown),literal_publication_refs={hex(x):accepted[x] for x in sorted(watch_globals)},witness_rows=len(witnesses),hashes={name:sha(b) for name,b in products.items()})
    products['receipt.json']=(json.dumps(receipt,indent=2)+'\n').encode()
    return products

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__); parser.add_argument('repository',type=Path); parser.add_argument('--check',action='store_true'); args=parser.parse_args()
    for name,data in audit(args.repository).items():
        path=Path(__file__).parent/name
        if args.check: need(path.read_bytes()==data, 'recorded output differs: '+name)
        else: path.write_bytes(data)
        print(sha(data),name)
