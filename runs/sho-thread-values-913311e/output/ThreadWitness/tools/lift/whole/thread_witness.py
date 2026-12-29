"""Static, independent veto on a zero-argument current-thread value window. No guest evaluation."""
import argparse
from collections import deque
import csv
from functools import lru_cache
import gzip
from hashlib import sha256
import io
import json
from pathlib import Path
import re
import struct


W34 = 'sho-switch-data-913311e'
W35 = 'sho-matrix-product-913311e'
W36 = 'sho-sync-roots-913311e'
ANCHOR = '66d81cd0a00f2823e88df9552811933fd468d2cafb93f09ceb14846007a11ab0'
SITES = 'cbca3958a93c3f7e96fba2196b7460948bf6c2a884543ce404bb86ebc13538fc'
CATALOG = '0edcb231753d6911aa38c65f05d5da77ad9d7df4e95a661486d955f06ce4f190'
SWITCH = 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
OWNERS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
SDK = Path('C:/Users/z/src/gta-chinatown-pc/output/win/clang64/include/ddk/wdm.h')
SDK_SHA = 'e0cff7f80d403ad20f04a33a1f1e5f6d5f7b190bb0474e80902a84583292c1ae'
SITE = 0x626a39
CALLEE = 0x626a30
PARENTS = {0x626b33: 0x626b20, 0x626b74: 0x626b50}
SLOT = 0x8a4078
HEADER = b'pc\towner\tresume\tslot\tservice\n'
PROPOSAL = HEADER + b'0x626a39\t0x626a30\t0x626a3f\t0x8a4078\tcurrent_thread\n'
SITE_ROW = b'0x626a39\t6\t4\t0x626a30\tCALL\tstop\t\timport:KERNEL32.dll!GetCurrentThread\n'
ROW_HEADER = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
# Only these separately sealed predecessor decisions may differ from W34. Not W37 approvals.
MATRIX = {pc: ('matrix_product', 'd3dx9_36.dll!D3DXMatrixMultiply') for pc in (0x50cd7f, 0x50cd94, 0x5693a1)}
SYNC = {0x89725b: ('semaphore_create', 'KERNEL32.dll!CreateSemaphoreA'),
        0x89728b: ('semaphore_create', 'KERNEL32.dll!CreateSemaphoreA'),
        0x89a356: ('mutex_create', 'KERNEL32.dll!CreateMutexA'),
        0x89a396: ('mutex_create', 'KERNEL32.dll!CreateMutexA')}
ROLE = {SITE: ('current_thread', 'KERNEL32.dll!GetCurrentThread')}
EARLIER = {0x41f14f:b'0x41f14f\t5\t3\t0x41f120\tCALL\tservice\t0x694fd8\t\n',
           0x621386:b'0x621386\t6\t4\t0x621380\tCALL\tservice\t\t\n'}
WINDOWS = (
    (0x6269e1, 0x6269e7, 1, 0, '71d769a3ea75c8cbce25e0140a4c95f851fae0eb4050342edcb7626a0ba46b9b'),
    (0x626a30, 0x626a46, 9, 8, '5f8b86707f81a2fd537f234f7534d0511dd44a6fea1d8bfd990790ae7cf9440d'),
    (0x626b20, 0x626b38, 5, 1, '519c94f9c4397e9674f5f838e0602831281f385f9efacba5de8ef3c1e2c4ffe2'),
    (0x626b50, 0x626b79, 9, 1, 'f6acd9541d14a02db9467c958710456ec4f450e5bb71d38926d303a122f7772f'),
)


def need(test, reason):
    if not test:
        raise ValueError(reason)


def digest(b):
    return sha256(b).hexdigest()


def pinned(path, seal):
    b = path.read_bytes()
    need(digest(b) == seal, f'wrong external seal: {path}')
    return b


def unique(items):
    result = dict(items)
    need(len(result) == len(items), 'duplicate JSON key')
    return result


def manifest(path, seal):
    return json.loads(pinned(path, seal), object_pairs_hook=unique)


def tab(raw):
    return csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t')


def approved(raw):
    need(raw in (HEADER, PROPOSAL), 'unapproved PC, duplicate, noncanonical or changed grant')
    return raw == PROPOSAL


def occurrence(data, needle, start, end):
    p = data.find(needle, start, end)
    while p >= 0:
        yield p
        p = data.find(needle, p + 1, end)


def image_inputs(root):
    data = pinned(root / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    # Pinned PE32 x86 only; raw offsets of both used sections equal RVA.
    word = lambda at: struct.unpack_from('<I', data, at)[0]
    pe = word(0x3c)
    opt = pe + 24
    need(data[pe:pe+6] == b'PE\0\0\x4c\x01' and data[opt:opt+2] == b'\x0b\x01' and word(opt+28) == 0x400000,
         'wrong PE32 x86 image')
    sections = opt + struct.unpack_from('<H', data, pe+20)[0]
    for off, s, start in ((sections, b'.text\0\0\0', 0x1000), (sections+40, b'.rdata\0\0', 0x4a4000)):
        need(data[off:off+8] == s and word(off+12) == word(off+20) == start, 'wrong raw/RVA binding')
    def string(at):
        need(0x4a4000 <= at < 0x60cd02, 'import name outside immutable rdata')
        return data[at:data.index(b'\0', at, min(at+1024, 0x60cd02))].decode('ascii')
    imports = {}
    imp, size = struct.unpack_from('<II', data, opt+104)
    for off in range(imp, imp+size, 20):
        orig, _, _, name, iat = struct.unpack_from('<5I', data, off)
        if not name:
            break
        module = string(name)
        ix = 0
        while (target := word((orig or iat) + 4*ix)):
            slot = 0x400000 + iat + 4*ix
            need(slot not in imports, 'duplicate import slot')
            imports[slot] = module + '!' + (f'#{target & 0xffff}' if target >> 31 else string(target+2))
            if slot in (SLOT,SLOT+4):
                want=((11,0x60b92a,0x145) if slot==SLOT else (12,0x60b912,0x33f))
                need(off==0x606de4 and orig==0x606e94 and iat==0x4a404c and word(iat+4*ix)==target and
                     (ix,target,struct.unpack_from('<H',data,target)[0])==want, 'wrong literal import descriptors or IAT cells')
            ix += 1
    need(imports[SLOT] == ROLE[SITE][1] and imports[SLOT+4] == 'KERNEL32.dll!SetThreadAffinityMask', 'wrong IAT names')
    need([k for k,v in imports.items() if v == ROLE[SITE][1]] == [SLOT], 'ambiguous thread import')
    base, lo, hi = 0x400000, 0x1000, 0x4a37f7
    need(list(occurrence(data, struct.pack('<I', SLOT), lo, hi)) == [0x2269e3, 0x226a3b], 'slot literal census')
    literal = {0x6269e1:'8b3578408a00', CALLEE:'83ec28535556576a01ff1578408a0050ff157c408a00',
               0x626b20:'b8010000008405b87ca60075170905b87ca600e8f8feffff',
               0x626b50:'b80100000083ec088405c87ca60075610905c87ca6008405b87ca60075160905b87ca600e8b7feffff'}
    for pc, form in literal.items():
        need(data.startswith(bytes.fromhex(form),pc-base), 'wrong prefix bytes')
    arrivals={}
    for opcode in (b'\xe8', b'\xe9'):
        near = []
        for p in occurrence(data, opcode, lo, hi-4):
            dst = (base+p+5+struct.unpack_from('<i', data,p+1)[0]) & 0xffffffff
            if CALLEE <= dst < 0x626b19 or 0x626b20 <= dst < 0x626bcb:
                need(dst in (CALLEE,0x626b20,0x626b50) and opcode==b'\xe8','near interior/branch raw arrival')
                arrivals[base+p]=dst
                if dst==CALLEE: near.append((base+p,dst))
        need(near == ([(p,CALLEE) for p in PARENTS] if opcode == b'\xe8' else []), 'raw near incoming census')
    sdk = pinned(SDK, SDK_SHA).splitlines()
    need(sdk[15542:15544] == [b'#define NtCurrentThread() ( (HANDLE)(LONG_PTR) -2 )',
                              b'#define ZwCurrentThread() NtCurrentThread()'], 'guest NT profile constant evidence')
    return literal,arrivals


def frame_extent(reserved, saved, word):
    """Static byte intervals from the declarations; never read or fabricate stack contents."""
    need(word==4 and 0<=reserved<=0x7f and not reserved%word,'not a dword-aligned imm8 local extent')
    need(saved==('EBX','EBP','ESI','EDI'), 'wrong x86 nonvolatile save sequence')
    # The literal mask follows all saved registers in this decreasing stack.
    offsets={reg:word*i for i,reg in enumerate(reversed(saved),1)}
    end=word*(len(saved)+1)+reserved
    return dict(S_minus_P=end,required_relative_span=[-word,end+word],saved_at_P_plus=offsets,
                local_interval=[word*(len(saved)+1),end],argument_bytes=0,cleanup_bytes=0)


def typed(root):
    export = root / 'runs/sho-script-owners-913311e/export'
    owners = pinned(export/'functions.tsv', OWNERS)
    spans = {CALLEE:(CALLEE,0x626b18), 0x626b20:(0x626b20,0x626b4f), 0x626b50:(0x626b50,0x626bca)}
    for row in tab(owners):
        entry = int(row['entry_va'],16)
        for interval in row['inclusive_ranges'].split(';'):
            lo,hi = (int(x,16) for x in interval.split('-'))
            if any(a <= hi and lo <= b for a,b in spans.values()):
                need(spans.get(entry) == (lo,hi) and row['thunk'] == '0' and ';' not in row['inclusive_ranges'], 'overlapped owner window')
            need(not (lo <= 0x6269e1 <= hi), 'import-value is not ownerless')
    idx = export/'indexed'
    directory = pinned(idx/'sho.text.jsonl.gz.tsv','5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665')
    rec = next(r for r in tab(directory) if int(r['band_va'],16) == 0x620000)
    listing = pinned(idx/'sho.text.jsonl.gz', LISTING)
    off = int(rec['file_offset'])
    band = memoryview(listing)[off:off+int(rec['compressed_bytes'])]
    need(digest(band) == '4a1c466bbef7120387bb35b05949912ec3a7f4bb08335a18cc7d6b09dec74244', 'wrong 62 typed band')
    data = gzip.decompress(band)
    widths = pinned(idx/'sho.text.jsonl.gz.widths','dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f')
    evidence = {}; frame = None
    for first, end, count, selectors, seal in WINDOWS:
        begin = data.index(f'\n[{first},'.encode())+1
        limit = data.index(f'\n[{end},'.encode(),begin)+1
        chunk = data[begin:limit]
        actual = [json.loads(line) for line in chunk.splitlines()]
        need(len(actual)==count and digest(chunk)==seal and chunk.count(b'["space",')==selectors, 'wrong typed instructions')
        need(all(a[0]+a[1]==b[0] for a,b in zip(actual,actual[1:])) and actual[-1][0]+actual[-1][1]==end, 'prefix gap')
        pos = int(rec['widths_offset']) + data.count(b'["space",',0,begin)
        need(widths[pos:pos+selectors] == bytes([8])*selectors, 'wrong RAM selector (distinct from dword width)')
        evidence[hex(first)] = dict(end=hex(end),count=count,typed_sha256=seal,selectors_hex=widths[pos:pos+selectors].hex())
        if first==CALLEE:
            # Inspect operand declarations, not their execution. The verified graph
            # fingerprint includes register/temporary widths, stores and instruction order.
            _,dest,(src,imm)=next(op for op in actual[0][3] if op[0]=='INT_SUB')
            need(dest==src==['register',16,4] and imm[0]=='const' and imm[2]==4, 'not an ESP dword reservation')
            saves={12:'EBX',20:'EBP',24:'ESI',28:'EDI'}
            saved=[]
            for _,_,mn,ops in actual[1:5]:
                incoming=ops[0][2][0]
                need(mn=='PUSH' and incoming[0]=='register' and incoming[2]==4,'not a dword register save')
                saved.append(saves[incoming[1]])
            need(actual[5][3][0][2]==[['const',1,4]] and actual[7][3][0][2]==[['register',0,4]],'mask / returned EAX width')
            frame=frame_extent(imm[1],tuple(saved),dest[2])
    return evidence,frame


def lookup_rows(data):
    need(data.startswith(ROW_HEADER) and data.endswith(b'\n'), 'site ledger format')
    @lru_cache(maxsize=1024)
    def row(pc):
        lo, hi = len(ROW_HEADER), len(data)
        while lo < hi:
            pos = data.rfind(b'\n', lo-1, (lo+hi)//2)+1
            end = data.index(b'\n',pos)+1
            va = int(data[pos:data.index(b'\t',pos)],16)
            if va == pc:
                return data[pos:end]
            if va < pc:
                lo = end
            else:
                hi = pos
        return None
    return row


def to_service(row):
    parts = row.rstrip(b'\n').split(b'\t')
    need(len(parts)==8 and parts[4:6]==[b'CALL',b'stop'] and parts[7], 'not a stopped named call')
    return b'\t'.join(parts[:5]+[b'service',parts[6],b''])+b'\n'


def change_hash(raw, edits):
    out, start = sha256(), 0
    buf = memoryview(raw)
    for old, new in edits:
        i = raw.find(b'\n'+old, start-1 if start else 0)+1
        need(i >= start and i != 0 and raw.find(b'\n'+old,i)<0, 'missing/ambiguous ledger row')
        out.update(buf[start:i]); out.update(new); start = i+len(old)
    out.update(buf[start:])
    return out.hexdigest()


def services(raw, added):
    lines = raw.splitlines(keepends=True)
    need(lines.pop(0)==b'va\tservice\timport\n', 'services header')
    converted = [(int(x.partition(b'\t')[0],16), x) for x in lines]
    need(all(a[0]<b[0] for a,b in zip(converted,converted[1:])), 'noncanonical service order')
    need(not ({va for va,_ in converted} & added.keys()), 'already listed service')
    converted.extend((va, f'{va:#x}\t{name}\t{imp}\n'.encode()) for va,(name,imp) in added.items())
    return digest(b'va\tservice\timport\n'+b''.join(x for _,x in sorted(converted)))


def predecessor(args):
    runs = args.root/'runs'; w34 = runs/W34
    anchor = manifest(w34/'INDEX.json', ANCHOR)['integrity']
    need((anchor['generated/sites.tsv'],anchor['generated/generated.json']) == (SITES,CATALOG), 'W34 index pins')
    base = args.baseline.resolve(); choices = {(runs/n/'generated').resolve():n for n in (W34,W35,W36)}
    need(base in choices, 'not a published canonical W34/W35/W36 baseline')
    name = choices[base]
    jf = manifest(base/'generated.json',args.baseline_catalog_sha)
    need(jf['inputs']['client']==IMAGE and jf['inputs']['listing']==LISTING and jf['inputs']['functions']==OWNERS and jf['inputs']['policy']==POLICY, 'wrong baseline inputs')
    files = jf['files']
    need(files['sites.tsv']==args.baseline_sha and files['switches.tsv']==SWITCH, 'wrong baseline sites/switch catalog')
    b34 = w34/'generated'; before_files=manifest(b34/'generated.json',CATALOG)['files']
    orig = pinned(b34/'sites.tsv',SITES); sv34 = pinned(b34/'services.tsv', before_files['services.tsv'])
    additions = {}
    if name != W34:
        for stage, subset in ((W35,MATRIX), (W36,SYNC)):
            if stage == W36 and name != W36:
                continue
            rel = f'runs/{stage}/approved.tsv'; seal = jf['inputs']['compiler'][rel]
            want=('cbbb4c95609b5adf8d18a7b32778599f2c133afc9cbc0775682a323e0560acb8' if stage==W35 else
                  '72620b3e36768f735c41cbf772163c88fb5866272fe4e7a67da3a9ab5fa182f2')
            need(seal==want,'unknown predecessor approval seal')
            selected = {}
            for r in tab(pinned(args.root/rel,seal)):
                pc = int(r['pc'],16)
                need(pc in subset and r['service']==subset[pc][0] and pc not in selected, 'invalid predecessor service')
                selected[pc] = subset[pc]
            need(selected == subset, 'incomplete predecessor decision set')
            additions.update(selected)
        # Caller supplies independent sites + catalog pins. The published INDEX must agree as well.
        index_file=base.parent/'INDEX.json'
        if name==W35:
            index_pin='a960491c06f19f61379589d3527d313f2b2b314f41ae3f58a3390220d2c073e4'
            need(args.baseline_index_sha is None or args.baseline_index_sha==index_pin,'incorrect W35 index seal')
        else:
            index_pin=args.baseline_index_sha
        index_data=pinned(index_file,index_pin) if index_pin else index_file.read_bytes()
        ix = json.loads(index_data,object_pairs_hook=unique)['integrity']
        need(ix['generated/generated.json']==args.baseline_catalog_sha and ix['generated/sites.tsv']==args.baseline_sha,'unpublished predecessor')
        if name==W35:
            need((args.baseline_sha,args.baseline_catalog_sha)==('11194156b916eaf8f0354bb54b6360bdbf521338f05b40befb2bbc854782ec51',
                '1d8b9ab9043f37119955c572fc0c9b3945f1a01fd31b491d112d6fb8a75bed95'),'unknown W35 seals')
    else:
        need((args.baseline_sha,args.baseline_catalog_sha)==(SITES,CATALOG),'incorrect W34 seals')
        need(args.baseline_index_sha is None or args.baseline_index_sha==ANCHOR,'incorrect W34 index seal')
    row34 = lookup_rows(orig)
    need(change_hash(orig,[(row34(p),to_service(row34(p))) for p in sorted(additions)])==args.baseline_sha, 'extra prior row delta')
    need(services(sv34,additions)==files['services.tsv'],'extra prior service delta')
    owner_counts={}
    for pc in additions:
        owner=int(row34(pc).split(b'\t')[3],16)
        owner_counts[owner]=owner_counts.get(owner,0)+1
    f34=pinned(b34/'functions.tsv',before_files['functions.tsv'])
    need(owner_stop_hash(f34,owner_counts)==files['functions.tsv'],'extra predecessor owner/stop-count delta')
    for key in ('gaps.tsv','unlisted.bin','link_symbols.txt'):
        need(files[key]==before_files[key], 'predecessor geometry changed: '+key)
    sites = orig if name==W34 else pinned(base/'sites.tsv',args.baseline_sha)
    sv = sv34 if name==W34 else pinned(base/'services.tsv',files['services.tsv'])
    return sites, sv, files, pinned(base/'switches.tsv',SWITCH), name


def owner_stop_hash(raw,subtractions):
    changes=[]
    for pc,n in sorted(subtractions.items()):
        i=raw.index(f'\n{pc:08x}\t'.encode())+1; j=raw.index(b'\n',i)+1
        old=raw[i:j]; head,tail=old.rsplit(b'\t',1); count=int(tail)
        need(0<n<=count,'invalid owner stop-count change')
        changes.append((old,head+f'\t{count-n}\n'.encode()))
    return change_hash(raw,changes)


def switch_owners(lookup,tabs):
    reviewed={}
    for r in tab(tabs):
        pc,owner,cmp,ja,default=(int(r[k],16) for k in ('pc','owner','cmp','ja','default'))
        targets=[int(x,16) for x in r['targets'].split(',')]
        def fields(p):
            row=lookup(p); need(row is not None, 'unlisted switch destination')
            v=row.rstrip(b'\n').split(b'\t'); need(v[3]==hex(owner).encode(),'cross-owner switch destination')
            return v
        need(fields(cmp)[4:7]==[b'CMP',b'native',b''] and cmp+int(fields(cmp)[1])==ja,'wrong switch compare')
        need(fields(ja)[4:7]==[b'JA',b'branch',hex(default).encode()] and ja+int(fields(ja)[1])==pc,'wrong switch default')
        need(fields(pc)[4:8]==[b'JMP',b'switch',b'',b''] and pc not in reviewed,'switch fallthrough or duplicate')
        for addr in [default,*targets]: fields(addr)
        reviewed[hex(pc)]=[hex(addr) for addr in targets]
    return reviewed


def ingress(data, tabs):
    # Named target column only, not a raw pointer read or an inferred dynamic incoming arc.
    incoming = []
    for hit in re.finditer(rb'\t0x626a[234][0-9a-f]\t', data):
        line = data[data.rfind(b'\n',0,hit.start())+1:data.index(b'\n',hit.end())].split(b'\t')
        if line[6] and CALLEE <= int(line[6],16) < 0x626a46:
            incoming.append((int(line[0],16),line[5],int(line[6],16)))
    need(incoming == [(p,b'call',CALLEE) for p in PARENTS], 'extra/missing named incoming prefix edge')
    for r in tab(tabs):
        need(all(not CALLEE<=int(item,16)<0x626a46 for item in r['targets'].split(',')), 'switch entering exact prefix')


def walk(lookup,root,denied,spec,prior):
    """Conservative main-loop-only graph slice. Data/flags/time/P-Code are not evaluated."""
    start = (root,()); queue = deque([(start,0)]); seen={start}; stops={}; edges=set()
    site,owner,parents,selected = spec
    while queue:
        (pc,stack),distance = queue.popleft()
        r = lookup(pc)
        need(r is not None,'unlisted main-loop node')
        _,size,_,own,mn,kind,target,reason = r.rstrip(b'\n').split(b'\t')
        owner_pc = int(own or b'0',16); nxt = pc+int(size); dst = int(target,16) if target else None
        def edge(addr,pending,transfer):
            d = lookup(addr); need(d is not None,'unlisted main-loop destination')
            incoming_owner=int(d.split(b'\t')[3] or b'0',16)
            need(transfer=='resume' or (incoming_owner==addr if transfer=='call' else incoming_owner==owner_pc),'cross-owner/inexact main-loop edge')
            state=(addr,pending); edges.add(((pc,stack),state))
            if state not in seen:
                need(len(seen)<1000 and len(pending)<=16,'unexpected main-loop graph bound')
                seen.add(state); queue.append((state,distance+1))
        if pc in denied:
            why='checkpoint:'+denied[pc]
        elif pc==site and selected:
            parent=stack[-1]-5 if stack else None
            pr = lookup(parent) if parent in parents else None
            if pr and pr.rstrip(b'\n').split(b'\t')[1:7]==[b'5',b'3',hex(parents[parent]).encode(),b'CALL',b'call',hex(owner).encode()] and owner_pc==owner:
                edge(nxt,stack,'fallthrough'); continue
            why='missing-ordinary-parent'
        elif kind==b'stop': why=reason.decode()
        elif mn==b'RDTSC': why='guest timestamp counter absent'
        # These are existing conditional service resumes of the W34 report, not
        # evidence either service retired. No other service is traversed.
        elif kind==b'service' and prior.get(pc)==r: edge(nxt,stack,'fallthrough'); continue
        elif kind==b'native': edge(nxt,stack,'fallthrough'); continue
        elif kind==b'branch' and mn in (b'JMP',b'JZ',b'JNZ',b'JC',b'JNC',b'JBE',b'JA',b'JL',b'JLE',b'JG',b'JGE',b'JS',b'JNS'):
            if mn != b'JMP': edge(nxt,stack,'fallthrough')
            edge(dst,stack,'branch'); continue
        elif kind==b'call' and mn==b'CALL': edge(dst,stack+(nxt,),'call'); continue
        elif kind==b'ret' and mn==b'RET':
            if stack: edge(stack[-1],stack[:-1],'resume')
            continue
        else: raise ValueError(f'unreviewed main-loop graph form at {pc:#x}: {kind!r} {mn!r}')
        stops[pc,stack] = (why,distance)
    return seen,edges,stops


def main_loop(rows,policy,selected):
    denied={int(r['primary_va'],16):r['id'] for r in tab(policy) if r['image']=='sho' and r['if_presented']!='reached'}
    def run(on): return walk(rows,0x42acf0,denied,(SITE,CALLEE,PARENTS,on),EARLIER)
    seen,edges,before=run(False); after_nodes,after_edges,after=run(selected)
    stack=(0x42ad1e,0x41f16e,0x621393,0x626b79); origin=(SITE,stack); push=(0x626a3f,stack); affinity=(0x626a40,stack)
    need(len(seen)==204 and before=={
        (0x62139c,(0x42ad1e,0x41f16e)):('guest timestamp counter absent',55),
        (0x42ad2e,()):('import:MSVCP80.dll!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z',60),
        origin:('import:KERNEL32.dll!GetCurrentThread',61),
        (0x620fe1,(0x42ad25,0x621313)):('import-value:MSVCR80.dll!fprintf',66)}, 'changed baseline first cuts')
    need(after_nodes==seen|({push,affinity} if selected else set()),'excess main-loop states')
    need(after_edges==edges|({(origin,push),(push,affinity)} if selected else set()),'excess main-loop continuation')
    expect = dict(before)
    if selected:
        del expect[origin]; expect[affinity]=('import:KERNEL32.dll!SetThreadAffinityMask',63)
    need(after==expect,'lost or extra main-loop first cut')
    def out(stops): return [dict(pc=hex(pc),pending=list(map(hex,stack)),reason=why,steps=n) for (pc,stack),(why,n) in sorted(stops.items(),key=lambda p:(p[1][1],p[0]))]
    callers={}
    for parent,owner in PARENTS.items():
        pending=(parent+5,); o=(SITE,pending); p=(0x626a3f,pending); a=(0x626a40,pending)
        def direct(on): return walk(rows,owner,denied,(SITE,CALLEE,PARENTS,on),EARLIER)
        old,oe,oc=direct(False); new,ne,nc=direct(selected)
        need(set(oc)=={o} and set(nc)==({a} if selected else {o}), 'wrong ordinary caller first cut')
        need(new==old|({p,a} if selected else set()) and ne==oe|({(o,p),(p,a)} if selected else set()),
             'inferred return or other additional edge in caller')
        callers[hex(owner)]={'pre_states':len(old),'conditional_states':len(new),'pre':out(oc),'conditional':out(nc)}
    for root in (CALLEE,SITE):
        seen0,edges0,stops0=walk(rows,root,denied,(SITE,CALLEE,PARENTS,False),EARLIER)
        seen1,edges1,stops1=walk(rows,root,denied,(SITE,CALLEE,PARENTS,selected),EARLIER)
        need(seen0==seen1 and edges0==edges1 and set(stops0)==set(stops1)=={(SITE,())},'detached authority')
        callers[hex(root)]={'pre':out(stops0),'conditional':out(stops1)}
    return dict(root='0x42acf0',pre_states=len(seen),conditional_states=len(after_nodes),pre=out(before),conditional=out(after),
                ordinary_and_detached_reviews=callers,conditional_prior_resumes={'0x41f14f':'allocate_new','0x621386':'thread_id'},
                conditional_only=True,no_live_reachability=True,remaining_runtime_refusal_at_site=selected)


def certify(args):
    selected = approved(pinned(args.approved,args.approved_sha))
    literal,arrivals = image_inputs(args.root); evidence,frame = typed(args.root)
    data, sv, files, switches, name = predecessor(args)
    row = lookup_rows(data); ingress(data,switches); switch_arcs=switch_owners(row,switches)
    outside={0x451e1f:0x626b50,0x4bab3e:0x626b20}; ordinary={k:0 for k in (CALLEE,0x626b20,0x626b50)}
    need(all(arrivals.get(pc)==dst for pc,dst in outside.items()),'missing previously held caller')
    for pc,dst in arrivals.items():
        v=row(pc).rstrip(b'\n').split(b'\t')
        need(v[1:3]==[b'5',b'3'] and v[4]==b'CALL' and v[6]==hex(dst).encode(), 'incorrect listed external arrival')
        if pc in outside:
            need(v[3]==b'' and v[5]==b'stop' and v[7]==b'call-unowned-resume','newly enabled held caller')
        else:
            need(v[3] and v[5]==b'call' and not v[7],'unapproved raw arrival'); ordinary[dst]+=1
    need(ordinary=={CALLEE:2,0x626b20:29,0x626b50:22}, 'wrong ordinary caller population')
    need(row(SITE)==SITE_ROW and row(0x6269e1).endswith(b'\t\tMOV\tstop\t\timport-value:KERNEL32.dll!GetCurrentThread\n'), 'wrong service/orphan classification')
    for pc,owner in PARENTS.items():
        need(row(pc)==f'{pc:#x}\t5\t3\t{owner:#x}\tCALL\tcall\t{CALLEE:#x}\t\n'.encode(),'changed protected direct call')
    projection = main_loop(row,pinned(args.root/'tools/offline/checkpoints.tsv',POLICY),selected)
    fs = pinned(args.baseline/'functions.tsv',files['functions.tsv'])
    expected={'sites.tsv':change_hash(data,[(SITE_ROW,to_service(SITE_ROW))] if selected else []),
              'services.tsv':services(sv,ROLE if selected else {}),'switches.tsv':SWITCH,
              'functions.tsv':owner_stop_hash(fs,{CALLEE:1} if selected else {})}
    for key in ('gaps.tsv','unlisted.bin','link_symbols.txt'):
        expected[key]=files[key]
    if args.post:
        catalog=json.loads((args.post/'generated.json').read_bytes(),object_pairs_hook=unique)['files']
        for file,seal in expected.items():
            need(catalog[file]==seal,'post catalog differs from projection: '+file); pinned(args.post/file,seal)
    return dict(mode='post static ledgers' if args.post else 'pre static projection',
                baseline=name,baseline_sites=args.baseline_sha,baseline_catalog=args.baseline_catalog_sha,approval=args.approved_sha,
                selected=selected,bytes={hex(pc):b for pc,b in literal.items()},windows=evidence,parents={'0x626b33':{'owner':'0x626b20','resume':'0x626b38','caller_local_bytes':0},'0x626b74':{'owner':'0x626b50','resume':'0x626b79','caller_local_bytes':8}},
                frame=dict(frame,notation='P=ESP before FF15; S=protected direct-parent return slot',pending_return='[P-4,P)',
                           mask='dword [P] = 1; not a current_thread argument',parent_return='[S,S+4)',
                           necessary_history='EAX=1, low bit of dword [a67cb8] set; [a67cc8] also set for 626b74. Necessary, never proof the branch ran.',
                           result='EAX=0xfffffffe only under defined NT x86 guest profile; not ID, memory, host token or capability'),
                raw_near_contacts={'ordinary_counts':{hex(k):n for k,n in ordinary.items()},'held':{hex(k):hex(v) for k,v in outside.items()},'interior_targets':0,'near_jumps':0},
                main_loop=projection,expected=expected,same_owner_switch_arcs=switch_arcs,physical_verified=False,
                scope='static candidate only; no call made, no host or guest history inferred, no callback/return/calibration/authority. Physical post checked separately.')


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    for name in ('root','baseline','approved','post'): ap.add_argument('--'+name,type=Path,required=name!='post')
    for name in ('baseline-sha','baseline-catalog-sha','approved-sha'): ap.add_argument('--'+name,required=True)
    ap.add_argument('--baseline-index-sha',help='optional additional independent publication INDEX pin; sites/catalog pins are always required')
    try: report = certify(ap.parse_args())
    except (ValueError,KeyError,TypeError,IndexError,OSError,struct.error,StopIteration) as e: ap.exit(1,f'REJECT: {e}\n')
    print(json.dumps(report,sort_keys=True,indent=2))


if __name__=='__main__':
    main()
