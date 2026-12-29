"""Data-only W40 registration/alias evidence. A name or source row is not a grant."""
import argparse
import bisect
import csv
from collections import Counter, defaultdict
import hashlib
import gzip
import io
import json
from pathlib import Path
import re
import struct
import sys

I = '808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5'
C = '6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64'
S = '8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26'
PE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
W1 = 'runs/sho-wave1-913311e/output/'
W13 = 'runs/sho-methods-913311e/'
W22 = 'runs/sho-script-owners-913311e/'
W39 = 'runs/sho-source-labels-913311e/'
BIND = 'bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8'
SCRIPT = 'b313d0ca620b4f226c654c17243918afa2a086c8b17c49c24713626db5195627'
LAB = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
REF = '5b5c969e4b1a0d89600544903b4471f695bf1e16907e565018e722033d647b73'
LOC = '185ca3c937f6293521ec198af12a0c037d0f008f45e6aef4518cb1950187586a'
OWN = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
REPAIR = '994e8b02d9edd0d809dff16eacdde0218b1c7a52251a51bc8663ad0605de34b9'
METHODS = '01e2e89e5fa53140d91c05e735727f63cd324fa6e1d892e65b498779528ab1e1'
OUTCOMES = 'e88099e87bfd6e94201dd71fb25c523c84c651fb9575187533b5429dec2ff0af'
NAMES = {'worldDrawEnabled','player','cancelCallback','isKeyDown','axisDirection','setMasterVolume'}
HEADER = 'entry name registration slot destination ranges'.split()
U32 = struct.Struct('<I')


def need(ok, why):
    if not ok:
        raise ValueError(why)


def digest(b):
    return hashlib.sha256(b).hexdigest()


def pinned(p, h):
    b = p.read_bytes()
    need(digest(b) == h, 'SHA-256 mismatch: '+str(p))
    return b


def table(b):
    return list(csv.DictReader(io.StringIO(b.decode('ascii'), newline=''), delimiter='\t'))


def tsv(head, rows):
    return ('\t'.join(head)+'\n'+''.join('\t'.join(map(str,row))+'\n' for row in rows)).encode('ascii')


def h(x):
    return int(x, 16)


def v32(b, off):
    return U32.unpack_from(b, off)[0]


def rel(b, pos, va, opcode):
    need(b[pos] == opcode, 'missing literal relative field')
    return va + pos + 5 + struct.unpack_from('<i', b, pos+1)[0]


class Image:
    def __init__(self, data):
        self.data = data
        p = v32(data, 60)
        need(data[:2] == b'MZ' and data[p:p+4] == b'PE\0\0', 'PE signatures')
        n = struct.unpack_from('<H', data, p+6)[0]
        opt = p+24
        need(struct.unpack_from('<H', data, opt)[0] == 0x10b, 'not PE32')
        base = v32(data,opt+28)
        sh = opt + struct.unpack_from('<H',data,p+20)[0]
        self.sections = []
        for i in range(n):
            o=sh+i*40
            name=data[o:o+8].split(b'\0')[0].decode('ascii')
            vs,rva,rs,raw=struct.unpack_from('<IIII',data,o+8)
            need(raw+rs <= len(data), 'file section overrun')
            self.sections.append((name,base+rva,vs,raw,min(vs,rs)))

    def section(self, va, size, name=None, backed=True):
        for s,v,vs,o,fs in self.sections:
            if (name is None or name == s) and v<=va and va+size <= v+(fs if backed else vs):
                return s,v,vs,o,fs
        raise ValueError('VA outside expected section: '+hex(va))

    def read(self, va, size, name):
        _,v,_,o,_=self.section(va,size,name)
        return self.data[o+va-v:o+va-v+size]

    def byte_va(self, fileoff):
        for s,v,_,o,fs in self.sections:
            if o <= fileoff < o+fs:
                return s, v+fileoff-o
        return 'unmapped',None

    def string(self, va, name):
        need(self.read(va,len(name)+1,'.rdata') == name.encode('ascii')+b'\0', 'string spelling '+name)


def provenance(img, label, bind, crt=(0x8a4a48,0x8a68d0), registrar=0x65a6a0, atexit=0x694c8c, cleanup_target=0x657370):
    e,r,s=map(h,(label['target'],label['witness'],bind['crt_slot_va']))
    need(crt[0]<=s<crt[1] and s%4==0 and v32(img.read(s,4,'.rdata'),0)==r, 'CRT cell/root mismatch')
    b=img.read(r,37,'.text')
    need(b[0:16:5] == b'\x68\x68\x68\xb9' and b[25]==0x68 and b[35:37]==b'\x59\xc3', 'literal registration layout')
    ne,na,mod,obj,exitstub=(v32(b,p) for p in (1,6,11,16,26))
    need(ne==e and rel(b,20,r,0xe8)==h(bind['registrar_va'])==registrar, 'target or method registrar')
    need(rel(b,30,r,0xe8)==atexit, 'separate atexit registration')
    img.string(na,label['name']); img.string(mod,'BigWorld')
    _,v,_,_,fs=img.section(obj,0x2c,'.data',backed=False)
    need(obj>=v+fs, 'expected zero-fill method receiver, not another table cell')
    cleanup=img.read(exitstub,10,'.text')
    need(cleanup[:1]==b'\xb9' and v32(cleanup,1)==obj and rel(cleanup,5,exitstub,0xe9)==cleanup_target,'second receiver field/cleanup mismatch')
    head=img.read(e,9,'.text')
    need(head[0]==0x8b and head[1]&0xc7==0x44 and head[2:4]==b'\x24\x08','not the wrapper literal')
    d=rel(head,4,e,0xe9)
    need(d<e,'tail not backward')
    return dict(entry=e,registration=r,slot=s,destination=d,name=label['name'],member_ptr=na,module_ptr=mod,object=obj,cleanup=exitstub,root_bytes=b.hex(),wrapper_bytes=head.hex(),register_method=h(bind['registrar_va']),reg_field=r+20,exit_field=r+30,cleanup_bytes=cleanup.hex())


def spelling_cells(img, names):
    # Literal occurrences include suffixes; no supposition that every suffix names a method.
    _,v,_,off,n=next(s for s in img.sections if s[0]=='.rdata')
    result={}
    for name in names:
        pattern=name.encode('ascii')+b'\0'; pos=off; found=set()
        while True:
            pos=img.data.find(pattern,pos,off+n)
            if pos<0: break
            found.add(v+pos-off);pos+=1
        result[name]=found
    return result


def typed_origins(root, infos, img, gaps):
    # Compare archived typed records as data, never evaluate them. Exact slot, register,
    # address-space and literal widths distinguish a receiver from a method target.
    folder=root/(W22+'export/indexed');p=folder/'sho.text.jsonl.gz'
    index=table(pinned(folder/'sho.text.jsonl.gz.tsv','5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'))
    expected={}; out=[]
    for r in infos:
        a=r['registration']; z=r['cleanup']; e=r['entry']
        for delta,role,value in ((0,'push-target',e),(5,'push-member',r['member_ptr']),(10,'push-module',r['module_ptr']),(15,'mov-receiver',r['object']),(20,'call-method-registrar',0x65a6a0),(25,'push-cleanup',z),(30,'call-atexit',0x694c8c)):
            expected[a+delta]=(e,role,value)
        expected[z]=(e,'mov-cleanup-receiver',r['object']);expected[z+5]=(e,'jmp-cleanup',0x657370)
    for a,k in ((0x65a6d1,'store-descriptor'),(0x65a6da,'store-flags')):expected[a]=(0,k,0x8cabd8 if k=='store-descriptor' else 1)
    required_bands={a&~65535 for a in expected}; seen=set()
    with p.open('rb') as f:
        need(hashlib.file_digest(f,'sha256').hexdigest()=='fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a','indexed listing SHA')
        for row in index:
            if h(row['band_va']) not in required_bands:continue
            f.seek(int(row['file_offset']));block=gzip.decompress(f.read(int(row['compressed_bytes'])))
            for line in io.BytesIO(block):
                a=int(line[1:line.index(b',')]);
                if a not in expected:continue
                need(a not in seen,'repeated typed origin');seen.add(a)
                e,k,v=expected[a];_,size,mn,ops=json.loads(line);sp=['register',16,4];const=['const',v,4];ram=['ram',v,4];ecx=['register',4,4];space=['space','ram',0]
                if k.startswith('push-'):
                    t=ops[0][1];need((size,mn)==(5,'PUSH') and t[0]=='unique' and t[2]==4 and ops==[['COPY',t,[const]],['INT_SUB',sp,[sp,['const',4,4]]],['STORE',None,[space,sp,t]]],'typed registration PUSH')
                elif k.startswith('mov-'):
                    need((size,mn,ops)==(5,'MOV',[['COPY',ecx,[const]]]),'typed receiver MOV')
                elif k.startswith('call-'):
                    need((size,mn)==(5,'CALL') and ops==[['INT_SUB',sp,[sp,['const',4,4]]],['STORE',None,[space,sp,['const',a+5,4]]],['CALL',None,[ram]]],'typed registration CALL')
                elif k=='jmp-cleanup':need((size,mn,ops)==(5,'JMP',[['BRANCH',None,[ram]]]),'typed teardown JMP')
                elif k=='store-descriptor':
                    tmp=ops[0][1];need((size,mn)==(6,'MOV') and ops==[['COPY',tmp,[const]],['STORE',None,[space,['register',24,4],tmp]]],'typed method descriptor')
                elif k=='store-flags':
                    addr=ops[0][1];value=ops[1][1];need((size,mn)==(7,'MOV') and ops==[['INT_ADD',addr,[['register',24,4],['const',12,4]]],['COPY',value,[const]],['STORE',None,[space,addr,value]]],'typed method flags')
                out.append([hex(e) if e else '',hex(a),k,hex(v),mn,str(size),img.read(a,size,'.text').hex()])
    need(seen==set(expected),'missing typed registration witness')
    # An independently witnessed raw init is not necessarily even a listed site.
    need(img.read(0x6564c0,17,'.text')==bytes.fromhex('68 f5 03 00 00 6a 00 8d 41 04 8b 49 24 6a 00 50 51') and rel(img.read(0x6564d1,5,'.text'),0,0x6564d1,0xe8)==0x6e9610,'method descriptor/API fields')
    for g in table(gaps):
        lo,hi=h(g['start']),h(g['end_exclusive'])
        if lo<=0x6564c0 and 0x6564d6<=hi:
            need(hi-lo==int(g['bytes']) and digest(img.read(lo,hi-lo,'.text'))==g['sha256'],'gap bytes')
            out.extend([['','0x8cabdc','raw-init-cell','0x6564c0','','4',img.read(0x8cabdc,4,'.rdata').hex()],['','0x6564d1','raw-init-call-in-gap','0x6e9610','','5',img.read(0x6564d1,5,'.text').hex()],['',hex(lo),'W38-gap-end-exclusive',hex(hi),'',str(hi-lo),g[list(g)[3]]]]);break
    else: raise ValueError('descriptor initializer not in retained W38 gap')
    return out


def method_shapes(img, infos):
    # No assumption that an alternate root had to appear in the CRT: look through the
    # entire file-backed .text for literal target/name/module and a rel32 to registrar.
    _,v,_,start,length=img.section(infos[0]['registration'],37,'.text'); stop=start+length
    spell=spelling_cells(img,{'BigWorld'}|{r['name'] for r in infos})
    key={(m,n):r['entry'] for r in infos for m in spell['BigWorld'] for n in spell[r['name']]}
    entries={r['entry'] for r in infos}; hits=defaultdict(list)
    for m in re.finditer(rb'(?=\x68....\x68....\x68....\xb9....\xe8)', memoryview(img.data)[start:stop], re.S):
        i=m.start(); off=start+i; addr=v+i
        if i+25>length or addr+25+struct.unpack_from('<i',img.data,off+21)[0] != 0x65a6a0:
            continue
        target=v32(img.data,off+1); k=(v32(img.data,off+11),v32(img.data,off+6))
        for entry in {key.get(k),target} & entries: hits[entry].append(addr)
    for r in infos:
        need(hits[r['entry']]==[r['registration']], 'competing method root/target')
    return spell


def alternate_fields(img, infos, w1_fields):
    _,lo,_,off,n=img.section(infos[0]['registration'],1,'.text'); text=memoryview(img.data)[off:off+n]
    protected={r[k] for r in infos for k in ('entry','registration','cleanup')}|{0x6564c0}
    targets=protected|{0x65a6a0,0x6e9610}; matches=defaultdict(list)
    for m in re.finditer(rb'[\xe8\xe9]',text):
        i=m.start()
        if i+5>len(text):continue
        dst=lo+i+5+struct.unpack_from('<i',text,i+1)[0]
        if dst in targets: matches[dst].append((lo+i,text[i]))
    need(not any(matches[k] for k in protected),'unexpected raw direct field to wrapper, installer or cleanup')
    need(set(matches[0x65a6a0])=={(field,0xe8) for field in w1_fields},'alternate method registration field')
    helpers=[a for a,op in matches[0x6e9610]]; need(all(op==0xe8 for _,op in matches[0x6e9610]),'alternate raw direct encoding to module helper')
    prefix=img.read(0x6564c0,17,'.text')
    need([a for a in helpers if img.read(a-len(prefix),len(prefix),'.text')==prefix]==[0x6564d1],'unexpected second method-descriptor init shape')
    return helpers,protected


def near_rows(path, sha, infos, extra=()):
    view={a for r in infos for a in range(r['destination']-32,r['entry']+48)};view.update(extra)
    rows={}
    with path.open('rb') as f:
        need(hashlib.file_digest(f,'sha256').hexdigest()==sha,'site SHA-256 mismatch')
        f.seek(0); header=f.readline().rstrip(b'\r\n').decode('ascii').split('\t')
        for line in f:
            a=int(line[:line.index(b'\t')],16)
            if a in view:
                need(a not in rows,'duplicate nearby site')
                rows[a]=dict(zip(header,line.rstrip(b'\r\n').decode('ascii').split('\t'),strict=True))
    return rows


def spans(values):
    result=[]
    for a in sorted(values):
        if result and result[-1][1]+1==a: result[-1]=(result[-1][0],a)
        else: result.append((a,a))
    return result


def geometry(r, rows):
    e,d=r['entry'],r['destination']; todo=[e]; seen=set()
    need(rows[e]['mnemonic']=='MOV' and int(rows[e]['size'])==4 and rows[e+4]['target']==hex(d),'registered entry not exact start and backward edge')
    while todo:
        a=todo.pop()
        if a in seen: continue
        need(d<=a<=e+8 and a in rows,'foreign connected successor')
        row=rows[a]; seen.add(a)
        need(not row['owner'],'current owner overlap'); nxt=a+int(row['size']); k=row['kind']
        if k=='ret': continue
        if k=='branch':
            todo.append(h(row['target']))
            if row['mnemonic']=='JMP': continue
        elif k=='stop':
            # The contiguous return-address site is only a structural candidate; no
            # assertion that the call returns, and certainly no indirect-call grant.
            need(row['mnemonic']=='CALL' and row['reason'] in ('call-unowned-resume','not-near-direct-call'),'unknown terminal geometry')
        else: need(k=='native','foreign structural site kind')
        todo.append(nxt)
    body={b for a in seen for b in range(a,a+int(rows[a]['size']))}
    regions=spans(body)
    prev=max(a for a in rows if a<d); after=min(a for a in rows if a>e+8)
    left=prev+int(rows[prev]['size']); right=after-1
    need(not any(a not in seen for a in rows if left<=a<=right),'unaccounted listed interior')
    return body, seen, regions, set(range(left,right+1))-body


def all_words(b, targets):
    hits=defaultdict(list); view=memoryview(b)
    for shift in range(4):
        for i,(val,) in enumerate(struct.iter_unpack('<I', view[shift:shift+(len(b)-shift)//4*4])):
            if val in targets: hits[val].append(shift+4*i)
    return hits


def ranges_text(regions):
    return ';'.join(f'{a:08x}-{b:08x}' for a,b in regions)


def metadata_domains(r):
    return [(r['registration'],37,'registration'),(r['slot'],4,'CRT-slot'),(r['member_ptr'],len(r['name'])+1,'member-string'),(r['object'],44,'zero-fill-record'),(r['cleanup'],10,'cleanup')]


def metadata_ingress(img, infos, hits):
    rows=[]
    for r in infos:
        for base,size,role in metadata_domains(r):
            for address in range(base,base+size):
                for off in sorted(hits[address]):
                    section,source=img.byte_va(off)
                    rows.append([hex(r['entry']),role,hex(base),hex(address),address-base,hex(off),section,hex(source) if source is not None else 'unmapped', 'base' if base==address else 'interior-not-method-entry'])
    return rows


def detailed_aliases(img, infos, wordhits):
    aliases=[]
    for r in infos:
        e,reg=r['entry'],r['registration']
        check={r['registration']:{r['slot']},r['member_ptr']:{reg+6},r['object']:{reg+16,r['cleanup']+1},r['cleanup']:{reg+26}}
        for value, expected in check.items():
            need({img.byte_va(f)[1] for f in wordhits[value]} == expected,'extra/missing metadata field for '+hex(value))
        hazards=[]
        for val in sorted(r['body']|r['fence']):
            for off in sorted(wordhits[val]):
                section,va=img.byte_va(off)
                role='registration.target' if val==e and va==reg+1 else ('fence' if val in r['fence'] else 'external-body-word')
                if role!='registration.target':hazards.append(f'{section}:{hex(va) if va is not None else "unmapped"}->{hex(val)}')
                aliases.append([hex(e),hex(val),hex(off),section,'' if va is None else hex(va),val in r['starts'],role])
        need(len(wordhits[e])>=1 and any(img.byte_va(f)[1]==reg+1 for f in wordhits[e]),'no literal registration word')
        r['alias_holds']=hazards
    return aliases


def history_check(root, infos):
    affected=set().union(*(r['body'] for r in infos)); sorted_a=sorted(affected)
    def disjoint(rows):
        for row in rows:
            for span in row['inclusive_ranges'].split(';'):
                lo,hi=map(h,span.split('-')); i=bisect.bisect_left(sorted_a,lo)
                need(i==len(sorted_a) or sorted_a[i]>hi,'previous owner overlap')
    hist=json.loads(pinned(root/(W22+'export/repair.json'),REPAIR)); rev=hist['method_review']; sr=hist['script_review']
    need(rev['dispatch_authorized'] is False and sr['dispatch_authorized'] is False and set(rev['held'])=={'0x417800','0x41fe50'},'old approvals/holds changed')
    methods={h(x['entry']) for x in table(pinned(root/(W13+'proposed.tsv'),METHODS))};need(len(methods)==66,'W13 trial proposal count')
    oldrows=None
    for name,seal,num,missing in [(W13+'export/',rev['trial_map'],34120,set()),(W13+'approved/export/',hist['shutdown_review']['prior_map'],34118,set(map(h,rev['held']))),(W22+'export/',OWN,34243,set(map(h,rev['held'])))]:
        oldrows=table(pinned(root/(name+'functions.tsv'),seal));need(len(oldrows)==num,'prior owner count');disjoint(oldrows)
        need(methods-{h(row['entry_va']) for row in oldrows}==missing,'W13 held roots not preserved')
    for name,seal in [(W13+'approved/proposed.tsv',METHODS),(W13+'export/method_outcomes.tsv',OUTCOMES),(W13+'approved/export/method_outcomes.tsv',OUTCOMES),(W22+'proposed.tsv',sr['proposed_sha256']),(W22+'output/BodyProof/holds.tsv','fb750b92bc751cbb062e738b46d26b6f8ee8bf74200945dbbd3c46201b1eb783'),(W22+'output/BodyProof/extents.tsv','bd7446941a54b19b223b8a5b92eb370f4407ae147353503d336ee8ff1834577e'),(W22+'output/ExposureGate/holds.tsv','2e1a42d9f1ea51104233e42f7ad57d2cf44ea2d30d085873fcdb88902cdeb149')]:
        for x in table(pinned(root/name,seal)):
            lo=h(x['entry']);end=h(x['end_exclusive']) if 'end_exclusive' in x else lo+1;i=bisect.bisect_left(sorted_a,lo)
            need(i==len(sorted_a) or sorted_a[i]>=end,'prior proposal/hold overlaps')
    g=json.loads(pinned(root/(W13+'checks/evidence-geometry.json'),rev['geometry']))
    for record in g['records'].values():
        for part in record['components']:
            i=bisect.bisect_left(sorted_a,h(part['start']));need(i==len(sorted_a) or sorted_a[i]>=h(part['end_exclusive']),'W13 evidence geometry overlap')
    return oldrows


def source_rows(root):
    bindings=table(pinned(root/(W1+'BindingIndex/bindings_ext.tsv'),BIND)); labels=table(pinned(root/(W39+'labels.tsv'),LAB)); locs={r['target']:r for r in table(pinned(root/(W39+'output/LabelAudit/locations.tsv'),LOC))}
    picks=[]
    for i,r in enumerate(labels,2):
        if r['source']=='exports' and r['role']=='method' and locs[r['target']]['status']=='unowned':
            bind=bindings[int(r['line'])-2];need((r['scope'],r['name'],r['role'],r['target'],r['witness'])==tuple(bind[k] for k in ('module','member','kind','target_va','registration_va')) and bind['name_source']=='literal' and not bind['tp_new'],'literal method join')
            need(sum(x['target']==r['target'] for x in labels)==1 and sum(x['module']==r['scope'] and x['member']==r['name'] for x in bindings)==1,'shared role, key or alternate alias')
            need(r['scope']=='BigWorld' and locs[r['target']]['owner']=='','W39 owner ceiling')
            picks.append((i,r,bind,locs[r['target']]))
    need(len(picks)==len(NAMES) and {r['name'] for _,r,_,_ in picks}==NAMES,'outside six reviewed W39 rows')
    family={h(r['registration_va'])+20 for r in bindings if r['kind']=='method' and r['name_source']=='literal' and r['registrar_va']=='0x65a6a0'}
    return sorted(picks,key=lambda t:h(t[1]['target'])),labels,family


def script_evidence(root, infos):
    refs=table(pinned(root/(W39+'refs.tsv'),REF)); sites=table(pinned(root/(W1+'ApiReach/sites.tsv'),SCRIPT)); result=[]
    need(len(refs)==len(sites),'reference map length')
    byline={r['w1_line']:r for r in infos}; byname={r['name']:r for r in infos}; counts=Counter()
    for line,(ref,site) in enumerate(zip(refs,sites),2):
        need(ref['source_line']==str(line),'reference source physical line')
        via=byline.get(ref['export_line']); named=byname.get(site['member']) if site['module']=='BigWorld' else None
        need(via is named, 'reference dropped/substituted')
        if not via: continue
        need((site['extended_kind'],site['extended_target_va'],site['registration_va'],site['tp_new'],site['W0_registrar_va'],site['W0_candidate_va'],site['W0_role'])==('method',hex(via['entry']),hex(via['registration']),'','0x65a6a0',hex(via['entry']),'method'),'script source metadata disagreement')
        direct=site['origin']=='W0';need((direct and site['spelling']=='BigWorld.'+via['name']) or (via['name']=='player' and site['origin']=='dynamic_import' and site['spelling']=='__import__().player'),'unproved script spelling')
        counts[(via['entry'],direct)]+=1
        result.append([line,ref['export_line'],hex(via['entry']),site['origin'],site['spelling'],site['script'],site['record_file_offset'],site['qualified_scope'],site['candidate_phases'],site['line'],site['load_offset'],site['member_offset'],site['call_offset']])
    for r in infos:
        r['direct']=counts[r['entry'],True];r['extended']=r['direct']+counts[r['entry'],False]
        need(r['direct']==r['w1_direct'],'direct source counts')
    return result


def checked_approved(blob, allowed):
    # Byte-for-byte canonical subset. No automatic derivation of operator approvals.
    lines=blob.splitlines(keepends=True); need(lines and lines[0]==tsv(HEADER,[]),'approval header/encoding')
    seen=[]
    for line in lines[1:]:
        row=line.split(b'\t'); need(len(row)==6 and row[0] in allowed and allowed[row[0]]==line,'unproved/held/noncanonical approval row')
        e=int(row[0],16);need(not seen or e>seen[-1],'duplicate or unsorted approval');seen.append(e)
    return set(seen)


def formed(infos):
    ok={}; proposed=[]
    for r in infos:
        if not r['alias_holds']:
            e=r['entry']; row=(hex(e),r['name'],hex(r['registration']),hex(r['slot']),hex(r['destination']),ranges_text(r['regions'])); proposed.append(row);ok[hex(e).encode()]=b'\t'.join(v.encode() for v in row)+b'\n'
    return ok,tsv(HEADER,proposed)


def cases(g, sha_byfile, infos, approved):
    byband=defaultdict(list)
    for r in infos: byband[f"bands/{r['entry']&~65535:08x}.cpp"].append(r)
    out={}
    for path,items in byband.items():
        b=pinned(g/path,sha_byfile[path])
        for r in items:
            for va in (r['entry'],r['destination']):
                marker=f'\ncase {hex(va)}:\n'.encode();need(b.count(marker)==1,'missing unique exact generated case')
                p=b.index(marker)+1; start=b.rfind(b'\nTransfer ',0,p);end=b.find(b'(',start)
                need(start>=0 and end>start,'no preceding function header');fn=b[start+10:end].decode()
                accepted=r['entry'] in approved
                need((not accepted and fn.startswith('orphan_')) or (accepted and fn==('fn_' if va==r['entry'] else 'part_')+f'{va:08x}'),'incorrect generated identity: '+fn)
                out[va]=(path,b.count(b'\n',0,p)+1,fn)
    return out


def check_site_delta(before, after, infos, accepted, old_entries):
    need(before.keys()==after.keys(),'extra/missing listed start in the frozen or method windows')
    expected_owner={va:r for r in infos if r['entry'] in accepted for va in r['starts']}
    for va,prior in before.items():
        r=expected_owner.get(va)
        if r is None:
            need(after[va]==prior,'held method, registration or adjacent listing changed')
            continue
        candidate=dict(prior);candidate['owner']=hex(r['entry'])
        if prior['kind']=='stop' and prior['reason']=='call-unowned-resume':
            need(prior['mnemonic']=='CALL' and prior['target'] and h(prior['target']) in old_entries and va+int(prior['size']) in r['starts'],'unsupported callee or absent structural continuation')
            candidate['kind']='call';candidate['reason']=''
        need(after[va]==candidate,'post origin, target, instruction or stop disagreement')


def postcheck(a, root, infos, approved, old, before, frozen):
    rows=table(pinned(root/a.owners,a.owners_sha));oldmap={r['entry_va']:r for r in old};newmap={r['entry_va']:r for r in rows}
    need(len(newmap)==len(rows) and set(newmap)-set(oldmap)=={f'{x:08x}' for x in approved} and all(newmap.get(k)==r for k,r in oldmap.items()),'post exported owner set/original row delta')
    g=root/a.post; cat=json.loads((g/'generated.json').read_bytes()); hashes=cat['files']
    need(cat['inputs']['functions']==a.owners_sha and cat['inputs']['client']==PE and cat['inputs']['listing']=='fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a','incorrect post catalog bindings')
    postrows=near_rows(g/'sites.tsv',hashes['sites.tsv'],infos,frozen)
    check_site_delta(before,postrows,infos,approved,{int(k,16) for k,row in oldmap.items() if row['thunk']=='0'})
    for r in infos:
        entry=r['entry']; grant=entry in approved
        if grant:
            key=f'{entry:08x}';row=newmap[key];need((row['name'],row['name_source'],row['thunk'])==(f'FUN_{key}','DEFAULT','0') and row['inclusive_ranges']==ranges_text(r['regions']) and int(row['body_byte_count'])==len(r['body']),'incorrect reviewed owner identity/extents')
    return cases(g,hashes,infos,approved)


def inspect(a):
    root=a.root; g=root/a.baseline
    need((a.baseline_sha,a.baseline_catalog_sha,a.baseline_index_sha)==(S,C,I),'unreviewed baseline pin')
    idx=json.loads(pinned(g.parent/'INDEX.json',I))['integrity']; cat=json.loads(pinned(g/'generated.json',C)); hashes=cat['files']
    need(idx['generated/generated.json']==C and idx['generated/sites.tsv']==hashes['sites.tsv']==S and cat['inputs']['functions']==OWN and cat['inputs']['client']==PE,'baseline seal mismatch')
    img=Image(pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe',PE))
    need(img.read(0x694d97,10,'.text')==b'\x68'+U32.pack(0x8a68d0)+b'\x68'+U32.pack(0x8a4a48),'CRT bounds literal')
    need(img.read(0x65a6d1,6,'.text')==b'\xc7\x06'+U32.pack(0x8cabd8) and img.read(0x8cabdc,4,'.rdata')==U32.pack(0x6564c0),'method descriptor or init slot')
    infos=[]
    picks,all_labels,family=source_rows(root)
    for lineno,lab,bind,loc in picks:
        r=provenance(img,lab,bind);r.update(w1_line=lab['line'],w39_line=lineno,w37_band=loc['band'],w37_line=loc['line'],w1_direct=int(bind['direct_script_sites']));infos.append(r)
    spell=method_shapes(img,infos)
    origins=typed_origins(root,infos,img,pinned(g/'gaps.tsv',hashes['gaps.tsv']))
    helpers,protected=alternate_fields(img,infos,family)
    metadata_starts={r['registration']+i for r in infos for i in (0,5,10,15,20,25,30,35,36)}|{r['cleanup']+i for r in infos for i in (0,5)}
    frozen=set(helpers)|family|metadata_starts|{0x6564c0,0x8cabdc};baseline=near_rows(g/'sites.tsv',S,infos,frozen)
    for va in family:
        row=baseline[va];need((row['owner'],row['mnemonic'],row['kind'],row['target'])==(hex(va-20),'CALL','call','0x65a6a0'),'another registrar/owner layout')
    groups=defaultdict(list)
    for va in helpers:
        row=baseline.get(va)
        if row is None: label='raw-unlisted'
        else:
            need(row['mnemonic']=='CALL' and row['target']=='0x6e9610' and row['kind'] in ('stop','call'),'helper raw field not matched by listed transfer')
            label=row['kind']+(':'+row['reason'] if row['reason'] else '')
        groups[label].append(va)
    init_rows=[['registered-method-E8',hex(0x65a6a0),len(family),'W1 and W38 exact root+20 family'],['raw-E8/E9-to-scoped-registration-cleanup-or-wrapper',';'.join(map(hex,sorted(protected))),0,'no direct field'],['method-descriptor-prefix',hex(0x6e9610),1,'0x6564d1']]
    init_rows.extend([['generic-helper:'+k,'0x6e9610',len(fields),';'.join(map(hex,fields))] for k,fields in sorted(groups.items())])
    for r in infos:
        r['body'],r['starts'],r['regions'],r['fence']=geometry(r,baseline)
        envelope=r['body']|r['fence']; related=[(x['source'],x['line'],x['role'],x['name'],x['target']) for x in all_labels if h(x['target']) in envelope]
        need(related==[('exports',r['w1_line'],'method',r['name'],hex(r['entry']))],'alternative W39 role in body or fence')
    old=history_check(root,infos); script=script_evidence(root,infos)
    target_values=set()
    for r in infos:
        target_values.update(r['body']|r['fence']|spell[r['name']]);
        for va,size,_ in metadata_domains(r):target_values.update(range(va,va+size))
    wordhits=all_words(img.data,target_values);alias=detailed_aliases(img,infos,wordhits)
    for r in infos:
        need(not any(wordhits[v] for v in range(r['object']+1,r['object']+44)),'interior address of zero-fill method record')
        for val in sorted(spell[r['name']]-{r['member_ptr']}):
            need(not wordhits[val],'alternate referenced string spelling')
            origins.append([hex(r['entry']),hex(val),'alternate-string-without-raw-ref',r['name'],'',str(len(r['name'])+1),img.read(val,len(r['name'])+1,'.rdata').hex()])
    ctor=json.loads(pinned(g.parent/'checks/constructors.json',idx['checks/constructors.json']))
    need(ctor['authorized'] is False and ctor['dispatch_gate']=={'site':'0x694da1','reason':'offline:crt.constructor_dispatch'} and ctor['image']==PE and ctor['sites_sha256']==S,'constructor dispatch gate drift')
    roots=table(pinned(g.parent/'checks/constructors.tsv','1bc9c2fb905f3882a0844921eae3138371b02c566f200457705d0052a85e295e'))
    byroot={(x['root'],x['slot_va']):x for x in roots};need(len(byroot)==len(roots)==ctor['roots'],'constructor root/slot census');basecases=cases(g,hashes,infos,set())
    ok,proposal=formed(infos); approved=checked_approved(pinned(root/a.approved,a.approved_sha),ok) if a.approved else set()
    postcases=postcheck(a,root,infos,approved,old,baseline,frozen) if a.post else {}
    names=[]; geometry_rows=[];stages=[]
    for r in infos:
        e=r['entry'];rva=r['registration'];status=byroot[(hex(rva),hex(r['slot']))]; need(status['class']=='blocked-after-optional' and status['first_site']=='0x694bff' and status['family']=='import-value:MSVCR80.dll!_decode_pointer' and status['call_path']==f'{hex(rva+30)}>0x694c90','constructor role mismatch')
        names.append([hex(e),r['name'],r['w1_line'],r['w39_line'],hex(rva),hex(r['slot']),status['slot_index'],hex(r['member_ptr']),hex(r['module_ptr']),hex(r['object']),hex(r['cleanup']),hex(r['reg_field']),hex(r['exit_field']),r['root_bytes'],r['cleanup_bytes'],r['wrapper_bytes'],r['direct'],r['extended'],status['class'],status['first_site']]);geometry_rows.append([hex(e),hex(r['destination']),len(r['starts']),len(r['body']),ranges_text(r['regions']),ranges_text(spans(r['fence'])), ';'.join(r['alias_holds']) or 'none'])
        for va in (e,r['destination']):
            stages.append([hex(e),hex(va),r['w37_band'] if va==e else '',r['w37_line'] if va==e else '',*basecases[va],*postcases.get(va,('','',''))])
    outputs={'proposed.tsv':proposal,'registrations.tsv':tsv('entry name w1_line w39_line registration slot slot_index member_ptr module_ptr zero_fill_record cleanup registrar_field atexit_field root_bytes cleanup_bytes wrapper_bytes direct_script_sites extended_script_sites w38_constructor_class first_blocked_site'.split(),names),'geometry.tsv':tsv('entry destination starts bytes inclusive_ranges fences_inclusive raw_alias_holds'.split(),geometry_rows),'aliases.tsv':tsv('entry value file_offset section source_va target_listed_start classification'.split(),alias),'script.tsv':tsv('sites_line exports_line entry origin spelling script record_file_offset qualified_scope candidate_phases source_line load_offset member_offset call_offset'.split(),script),'locations.tsv':tsv('entry va w39_prior_band w39_prior_line w38_band w38_line w38_symbol post_band post_line post_symbol'.split(),stages)}
    outputs['origins.tsv']=tsv('entry witness role value mnemonic byte_count literal_or_gap_sha256'.split(),origins)
    outputs['metadata-ingress.tsv']=tsv('entry metadata_role metadata_base literal_value offset_within_metadata file_offset section source_va classification'.split(),metadata_ingress(img,infos,wordhits))
    outputs['init-census.tsv']=tsv('role target_or_target_set count source_fields_or_bound'.split(),init_rows)
    if a.verify_evidence:
        need(all((root/a.verify_evidence/k).read_bytes()==v for k,v in outputs.items()),'evidence artifact mismatch')
    if a.compare_proposed: need((root/a.compare_proposed).read_bytes()==proposal,'peer structural proposal differs')
    if a.table:
        sys.stdout.buffer.write(outputs[a.table]);return
    if a.write_evidence:
        dest=Path(__file__).resolve().parent
        need(not any((dest/k).exists() for k in outputs),'refused existing evidence output')
        for k,v in outputs.items():
            with (dest/k).open('xb') as f:f.write(v)
    print(json.dumps({'sources':'sealed historical static data only','scope':'registration and literal-alias ceiling; not dispatch approval','all_six':len(infos),'whole_file_windows':len(img.data)-3,'unexpected_words':sum(len(r['alias_holds']) for r in infos),'structurally_eligible_names':[r['name'] for r in infos if not r['alias_holds']],'script_rows':len(script),'approved_rows_compared':len(approved),'post_checked':bool(a.post),'artifacts':{k:digest(b) for k,b in outputs.items()}},sort_keys=True))


def controls():
    def refused(fn):
        try:fn()
        except ValueError:return
        raise ValueError('invented invalid case accepted')
    b=b'\x11\x22\x33\x44\x55\x66\x77\x88'; need(dict(all_words(b,{0x55443322,0x77665544}))=={0x55443322:[1],0x77665544:[3]},'off-alignment coverage')
    need(spans({1,2,4,5,7})==[(1,2),(4,5),(7,7)],'gap merging');
    # Invented file-backed text/string sections and a zero-fill data section.
    # Construct and inspect records only; no dispatch or opcode evaluation.
    im=Image.__new__(Image); im.sections=[('.text',0x1000,0x400,0,0x400),('.rdata',0x2000,0x100,0x400,0x100),('.data',0x3000,0x180,0x500,0x50)]
    im.data=bytearray(0x550)
    def put(va,bs,s):
        _,v,_,off,_=im.section(va,len(bs),s); im.data[off+va-v:off+va-v+len(bs)]=bs
    def edge(op,pc,dest):return bytes([op])+struct.pack('<i',dest-pc-5)
    root,entry,dst,member,module,obj,clean,reg,atexit,cleanfn,slot=0x1200,0x1190,0x1130,0x2040,0x2060,0x3080,0x1240,0x1260,0x1280,0x12a0,0x2024
    b=b''.join(b'\x68'+U32.pack(v) for v in (entry,member,module))+b'\xb9'+U32.pack(obj)+edge(0xe8,root+20,reg)+b'\x68'+U32.pack(clean)+edge(0xe8,root+30,atexit)+b'\x59\xc3'
    put(root,b,'.text');put(slot,U32.pack(root),'.rdata');put(member,b'example\0','.rdata');put(module,b'BigWorld\0','.rdata');put(entry,b'\x8b\x54\x24\x08'+edge(0xe9,entry+4,dst),'.text');put(clean,b'\xb9'+U32.pack(obj)+edge(0xe9,clean+5,cleanfn),'.text')
    lab={'target':hex(entry),'witness':hex(root),'name':'example'};bind={'crt_slot_va':hex(slot),'registrar_va':hex(reg)}
    def check():return provenance(im,lab,bind,(0x2020,0x2030),reg,atexit,cleanfn)
    need(check()['destination']==dst,'invented whole registration failed')
    for va,section in ((slot,'.rdata'),(member,'.rdata'),(module,'.rdata'),(root+1,'.text'),(root+6,'.text'),(root+20,'.text'),(root+21,'.text'),(root+31,'.text'),(clean+1,'.text'),(clean+6,'.text'),(entry+3,'.text')):
        orig=im.read(va,1,section);put(va,bytes([orig[0]^1]),section);refused(check);put(va,orig,section)
    head=tsv(HEADER,[]); rows=[b'0x41\ta\t0x61\t0xc0\t0x10\t00000010-00000011;00000041-00000042\n',b'0x51\tb\t0x71\t0xc4\t0x20\t00000020-00000021;00000051-00000052\n'];ok={x.split(b'\t')[0]:x for x in rows}
    need(checked_approved(head,ok)==set() and checked_approved(head+rows[1],ok)=={0x51},'empty/proper subset failed')
    for bad in (rows[0]*2,rows[1]+rows[0],rows[0].replace(b'0x41',b'0x041'),rows[0].replace(b'0x61',b'0x10'),rows[0].replace(b'00000011;',b'00000012;'),rows[0].replace(b'\n',b'\r\n'),rows[0].rstrip(),rows[0].replace(b'0x41',b'0x49')):
        refused(lambda:checked_approved(head+bad,ok))
    cold={16:{'owner':'','kind':'stop','reason':'call-unowned-resume','mnemonic':'CALL','target':'0x91','size':'5'},21:{'owner':'','kind':'ret','reason':'','mnemonic':'RET','target':'','size':'1'},30:{'owner':'','kind':'native','reason':'','mnemonic':'MOV','target':'','size':'1'}}
    hot={v:dict(x) for v,x in cold.items()};hot[16].update(owner='0x15',kind='call',reason='');hot[21]['owner']='0x15';fixture=[{'entry':21,'starts':{16,21}}]
    check_site_delta(cold,hot,fixture,{21},{0x91});check_site_delta(cold,cold,fixture,set(),{0x91})
    refused(lambda:check_site_delta(cold,{**hot,17:dict(hot[16])},fixture,{21},{0x91}));refused(lambda:check_site_delta(cold,hot,fixture,set(),{0x91}));refused(lambda:check_site_delta(cold,hot,fixture,{21},set()));refused(lambda:check_site_delta(cold,{**hot,30:{**hot[30],'owner':'0x15'}},fixture,{21},{0x91}))
    class Invented:
        @staticmethod
        def byte_va(off):return 'data',off+0x100
    r={'entry':0x41,'registration':0x160,'slot':0x1b0,'member_ptr':0xc0,'object':0xd0,'cleanup':0x180,'body':{0x40,0x41,0x42},'starts':{0x40,0x41},'fence':{0x3f,0x43}}
    hits=defaultdict(list,{0x160:[0xb0],0xc0:[0x66],0xd0:[0x70,0x81],0x180:[0x7a],0x41:[0x61]});detailed_aliases(Invented(),[r],hits);need(not r['alias_holds'],'clean invented origin held'); hits[0x42]=[9];hits[0x43]=[16]; detailed_aliases(Invented(),[r],hits);need(len(r['alias_holds'])==2,'offcut/fence not held');hits[0x160].append(0xb4);refused(lambda:detailed_aliases(Invented(),[r],hits));print('OK: invented all-offset, exact-gap, approval, duplicate root, interior/offcut and fence controls')


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root',type=Path,default=Path('.'))
    for k in ('baseline','baseline-sha','baseline-catalog-sha','baseline-index-sha','approved','approved-sha','post','owners','owners-sha','compare-proposed','verify-evidence','table'):ap.add_argument('--'+k)
    ap.add_argument('--write-evidence',action='store_true');ap.add_argument('--inventory',action='store_true');ap.add_argument('--self-test',action='store_true');a=ap.parse_args()
    if a.self_test:
        need(len(sys.argv)==2,'self-test accepts no inputs');controls();return
    need(all((a.baseline,a.baseline_sha,a.baseline_catalog_sha,a.baseline_index_sha)),'four baseline arguments required')
    need(bool(a.approved)==bool(a.approved_sha) and bool(a.approved)!=bool(a.inventory),'select external approval + SHA or --inventory')
    need(bool(a.post)==bool(a.owners)==bool(a.owners_sha) and not (a.post and a.inventory),'partial post pins or post inventory')
    need(not a.write_evidence or a.inventory,'write only structural evidence in inventory mode')
    need(not a.table or a.inventory and not a.write_evidence,'single table output requires inventory and no file writes')
    need(not a.post or not a.verify_evidence,'baseline artifacts cannot stand in for post evidence')
    inspect(a)

if __name__=='__main__':
    try:main()
    except (ValueError,OSError,KeyError,IndexError,struct.error) as e:sys.exit('REFUSE: '+str(e))
