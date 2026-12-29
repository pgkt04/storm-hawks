"""Read immutable PE and listing data; neither instruction bytes nor P-Code are evaluated."""
import argparse
import csv
import gzip
from hashlib import sha256
import io
import json
from pathlib import Path
import struct


BASE = 0x400000
CREATE, CLOSE, REGISTER = 0x8a40b0, 0x8a40f8, 0x694c8c
NAMES = {CREATE: 'KERNEL32.dll!CreateSemaphoreA', CLOSE: 'KERNEL32.dll!CloseHandle',
         0x8a40fc: 'KERNEL32.dll!CreateMutexA', 0x8a4658: 'MSVCR80.dll!??_V@YAXPAX@Z'}
W34 = Path('runs/sho-switch-data-913311e')
EXPORT = Path('runs/sho-script-owners-913311e/export')
SITES = 'cbca3958a93c3f7e96fba2196b7460948bf6c2a884543ce404bb86ebc13538fc'
CATALOG = '0edcb231753d6911aa38c65f05d5da77ad9d7df4e95a661486d955f06ce4f190'
SWITCHES = 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
CENSUS = (0x45cbc3, 0x45d256, 0x45d40a, 0x59a670, 0x624b13, 0x74f936, 0x89725b, 0x89728b)
FIELDS = 'pc owner resume slot service save cell registration exit close'.split()
HEADER = ('\t'.join(FIELDS)+'\n').encode()


def need(cond, msg):
    if not cond:
        raise ValueError(msg)


def sealed(p, digest):
    b = p.read_bytes()
    need(sha256(b).hexdigest() == digest, str(p))
    return b


def encode(r):
    return ('\t'.join(hex(x) if type(x) is int else x for x in r)+'\n').encode('ascii')


def tsv(b):
    return csv.DictReader(io.StringIO(b.decode('ascii')), delimiter='\t')


def int4(b, pos):
    return struct.unpack_from('<I', b, pos)[0]


def references(b, value):
    needle = struct.pack('<I', value)
    pos, found = 0, []
    while (pos := b.find(needle, pos)) >= 0:
        found.append(pos + BASE)
        pos += 1
    return found


def imports(image):
    pe = int4(image, 60)
    opt = pe+24
    need(image[pe:pe+6] == b'PE\0\0L\x01' and struct.unpack_from('<H', image, opt)[0] == 0x10b and
         int4(image, opt+28) == BASE, 'PE32 i386 base')
    sections = opt + struct.unpack_from('<H', image, pe+20)[0]
    for i, (name, bounds, rights) in enumerate(((b'.text', (0x4a27f7, 0x1000, 0x4a3000, 0x1000), 0x60000020),
                                               (b'.rdata', (0x168d02,0x4a4000,0x169000,0x4a4000), 0x40000040),
                                               (b'.data', (0x67b24,0x60d000,0x47000,0x60d000), 0xc0000040))):
        s = sections+40*i
        need(image[s:s+8].rstrip(b'\0') == name and struct.unpack_from('<IIII', image, s+8) == bounds and
             int4(image,s+36) == rights, 'literal RVA/file mapping and permissions')
    def string(p):
        need(0x4a4000 <= p < 0x60cd02, 'name map')
        return image[p:image.index(0,p,0x60cd02)].decode('ascii')
    found = {}
    d = int4(image,opt+104)
    while image[d:d+20] != bytes(20):
        lookup, _, _, dll, iat = struct.unpack_from('<5I',image,d)
        i = 0
        while (name := int4(image,lookup+i)):
            if name < 0x80000000:
                label = string(dll)+'!'+string(name+2)
                slot = BASE+iat+i
                if label in NAMES.values() or slot in NAMES:
                    need(slot not in found and int4(image,iat+i) == name, 'duplicate/bound import')
                    found[slot] = label
            i += 4
        d += 20
    need(found == NAMES, 'unique named imports')
    return found


def derive(image, ledger):
    imports(image)
    need(references(image, CREATE) == [pc+2 for pc in CENSUS] and
         all(image[pc-BASE:pc-BASE+2] == b'\xff\x15' for pc in CENSUS), 'raw CreateSemaphoreA census')
    slots = {i: v for i,(v,) in enumerate(struct.iter_unpack('<I',image[0x4a4a48:0x4a68d0])) if v}
    need(len(slots) == len(set(slots.values())) == 1301, 'constructor table census')
    rules = []
    for row in tsv(ledger):
        i = int(row['slot_index']); owner = slots.pop(i)
        need(int(row['slot_va'],16) == 0x8a4a48+4*i and int(row['root'],16) == owner, 'table join')
        if row['first_effect'] != 'import:'+NAMES[CREATE]:
            continue
        p = owner-BASE
        prefix = bytes.fromhex('6a00 68ff7f0000 6a00 6a00 ff15b0408a00 68')
        need(image.startswith(prefix,p) and row['class'] == 'blocked-certain' and row['first_site'] == hex(owner+11)
             and row['first_owner'] == hex(owner) and row['first_mnemonic'] == 'CALL' and
             (row['depth'],row['call_path'],row['earlier_optional'],row['earlier_never_return']) == ('0','','0','0'),
             'four literal argument producers and unique first effect')
        pc = owner+11; resume = pc+6; save = resume+5; reg = save+5
        exit = int4(image,resume-BASE+1); cell = int4(image,save-BASE+1)
        need(image[save-BASE] == 0xa3 and image[reg-BASE] == 0xe8 and
             reg+5+struct.unpack_from('<i',image,reg-BASE+1)[0] == REGISTER and
             image[reg-BASE+5:reg-BASE+7] == b'\x59\xc3' and
             image.startswith(b'\xa1'+struct.pack('<I',cell)+bytes.fromhex('50 ff15f8408a00 c3'),exit-BASE),
             'EAX save, cdecl registration cleanup and same-cell close')
        need(not cell%4 and 0xa54000 <= cell <= 0xa74b20, 'aligned full writable zero-fill dword')
        need(references(image,owner) == [0x8a4a48+4*i] and references(image,exit) == [resume+1],
             'literal entry/registration census')
        rules.append((pc,owner,resume,CREATE,'semaphore_create',save,cell,reg,exit,exit+6))
    need(not slots and [r[0] for r in rules] == list(CENSUS[-2:]), 'two roots only')
    need([references(image,r[6]) for r in rules] == [[0x604961,0x6049d1,0x604ad0,0x897267,0x8a1341],
                                                     [0x6049a6,0x6049f2,0x897297,0x8a1351]], 'cell references')
    return rules


def typed(export, rules):
    # Build exact JSON operand structures, then compare serializations. No operation is invoked.
    names = list(tsv(sealed(export/'functions.tsv','42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226')))
    spans = {REGISTER: REGISTER+18}
    for pc,owner,resume,slot,service,save,cell,reg,exit,close in rules:
        spans[owner] = reg+7; spans[exit] = close+7
    seen = set()
    for row in names:
        owner = int(row['entry_va'],16)
        for pair in row['inclusive_ranges'].split(';'):
            a,z = (int(n,16) for n in pair.split('-'))
            for lo,hi in spans.items():
                if lo <= z and a < hi:
                    need(lo == owner == a and z == hi-1 and row['thunk'] == '0' and lo not in seen and
                         len(pair) == len(row['inclusive_ranges']) and int(row['body_byte_count']) == hi-lo and
                         (lo != REGISTER or row['name'] == '_atexit'), 'noncontiguous, overlapping or thunk frame')
                    seen.add(lo)
    need(seen == set(spans), 'missing frame owner')
    p = export/'indexed/sho.text.jsonl.gz'
    regs = {(int(r['offset'],16),int(r['bytes'])):r['name'] for r in tsv(sealed(p.with_suffix('.gz.registers.tsv'),
            'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489'))}
    need([regs[i,4] for i in (0,4,16,644)] == ['EAX','ECX','ESP','EIP'], 'register identities')
    packed = sealed(p,'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a')
    selectors = sealed(p.with_suffix('.gz.widths'),'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f')
    bands = list(tsv(sealed(p.with_suffix('.gz.tsv'),'5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665')))
    # These are other literal references, not eligible save, wait or release operations.
    readers = {0x604960:(0xa67558,0), 0x6049d0:(0xa67558,0), 0x604ace:(0xa67558,8),
               0x6049a4:(0xa6755c,8), 0x6049f0:(0xa6755c,4)}
    get = {}
    for band in bands:
        if not any(a & ~65535 == int(band['band_va'],16) for a in (*spans,*readers)):
            continue
        o = int(band['file_offset']); off = int(band['widths_offset'])
        data = gzip.decompress(packed[o:o+int(band['compressed_bytes'])]); n = 0
        for line in data.splitlines(True):
            at = int(line[1:line.index(b',')]); width = line.count(b'["space",')
            if at in readers or any(a <= at < z for a,z in spans.items()):
                need(at not in get, 'duplicate typed instruction')
                get[at] = (line, selectors[off+n:off+n+width])
            n += width
        need(n == int(band['widths_bytes']), 'width member')
    # Independently project typed source identities into the sealed baseline's
    # eight site columns. The only first-effect stops in these windows are the
    # two creates and their two closes. Do not turn a recorded RET into an edge.
    sites={}
    stops={r[0]:NAMES[CREATE] for r in rules} | {r[9]:NAMES[CLOSE] for r in rules}
    direct={r[7]:REGISTER for r in rules} | {REGISTER+4:0x694bed}
    for at,(line,_) in get.items():
        _,size,form,ops=json.loads(line)
        owner=next((lo for lo,hi in spans.items() if lo<=at<hi),0x604960 if at<=0x6049a4 else 0x6049c0)
        kind='stop' if at in stops else 'call' if at in direct else 'ret' if form=='RET' else 'native'
        target=hex(direct[at]) if at in direct else ''; reason='import:'+stops[at] if at in stops else ''
        sites[at]=f'{at:#x}\t{size}\t{len(ops)}\t{owner:#x}\t{form}\t{kind}\t{target}\t{reason}\n'.encode()
    def exact(at,size,name,ops,n=1):
        need(get.pop(at) == ((json.dumps([at,size,name,ops],separators=(',',':'))+'\n').encode(),bytes([8])*n),
             f'typed operands/widths {at:#x}')
    # Named constants describe static operand labels, not CPU state.
    def reg(i): return ['register',i,4]
    def con(i): return ['const',i,4]
    def tmp(i): return ['unique',i,4]
    def ram(i): return ['ram',i,4]
    def cp(a,b): return ['COPY',a,[b]]
    esp,eax,ecx,ip,space = reg(16),reg(0),reg(4),reg(644),['space','ram',0]
    up=['INT_ADD',esp,[esp,con(4)]]
    def stack(t): return [['INT_SUB',esp,[esp,con(4)]],['STORE',None,[space,esp,t]]]
    def push(t,x): return [cp(t,x),*stack(t)]
    def indirect(at,slot): return [cp(tmp(388864),ram(slot)),*stack(con(at+6)),['CALLIND',None,[tmp(388864)]]]
    ret=[['LOAD',ip,[space,esp]],up,['RETURN',None,[ip]]]
    for pc,owner,resume,slot,service,save,cell,registration,exit,close in rules:
        for a,size,x in ((owner,2,0),(owner+2,5,32767),(owner+7,2,0),(owner+9,2,0),(resume,5,exit)):
            exact(a,size,'PUSH',push(tmp(544512 if size==5 else 543488),con(x)))
        exact(pc,6,'CALL',indirect(pc,CREATE)); exact(save,5,'MOV',[cp(ram(cell),eax)],0)
        exact(registration,5,'CALL',[*stack(con(registration+5)),['CALL',None,[ram(REGISTER)]]])
        exact(registration+5,1,'POP',[cp(tmp(541440),con(0)),['LOAD',tmp(541440),[space,esp]],up,cp(ecx,tmp(541440))])
        exact(registration+6,1,'RET',ret); exact(exit,5,'MOV',[cp(eax,ram(cell))],0)
        # The register PUSH graph uses a different temporary from immediate PUSH forms.
        exact(exit+5,1,'PUSH',push(tmp(267520),eax))
        exact(close,6,'CALL',indirect(close,CLOSE)); exact(close+6,1,'RET',ret)
    for at,(cell,dst) in readers.items():
        exact(at,5 if dst==0 else 6,'MOV',[cp(reg(dst),ram(cell))],0)
    register_rows = sorted(get)
    need(register_rows == [REGISTER+x for x in (0,4,9,11,13,15,16,17)] and
         sha256(b''.join(get[a][0] for a in register_rows)).hexdigest() ==
         'b9b6049eaf91265cf1c6c46d69a8f20cc5760ed502775b550d260463ce0efd99' and
         b''.join(get[a][1] for a in register_rows) == bytes.fromhex('0408080808'), 'whole registration frame')
    return spans, sites


def graph(sites,switches,spans,required):
    owners = {v:a for a,z in spans.items() if a != REGISTER for v in range(a,z)}
    ingress = []
    def edge(src,dest,implicit):
        if dest in owners:
            need(src in owners and owners[src] == owners[dest] and implicit,'alternate ingress '+hex(src)+'->'+hex(dest))
            ingress.append((src,dest))
    for r in tsv(switches):
        for dest in [r['default'],*r['targets'].split(',')]: edge(int(r['pc'],16),int(dest,16),False)
    observed = []
    required=dict(required)
    for pc,owner,reason in ((0x604969,0x604960,'import:KERNEL32.dll!WaitForSingleObject'),
                            (0x6049b0,0x604960,'import:KERNEL32.dll!ReleaseSemaphore'),
                            (0x6049d9,0x6049c0,'import:KERNEL32.dll!ReleaseSemaphore'),
                            (0x604ad8,0x6049c0,'import:KERNEL32.dll!ReleaseSemaphore'),
                            (0x6049f9,0x6049c0,'not-near-direct-call')):
        size=2 if pc==0x6049f9 else 6
        required[pc]=f'{pc:#x}\t{size}\t4\t{owner:#x}\tCALL\tstop\t\t{reason}\n'.encode()
    required[0x694bff]=b'0x694bff\t6\t1\t0x694bed\tMOV\tstop\t\timport-value:MSVCR80.dll!_decode_pointer\n'
    required[0x694da1]=b'0x694da1\t5\t3\t0x694ce9\tCALL\tstop\t0x69572e\toffline:crt.constructor_dispatch\n'
    string_ctor=b'import:MSVCP80.dll!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@'
    required[0x88e82a]=b'0x88e82a\t6\t4\t0x88e820\tCALL\tstop\t\t'+string_ctor+b'PBD@Z\n'
    required[0x88e845]=b'0x88e845\t6\t4\t0x88e840\tCALL\tstop\t\t'+string_ctor+b'XZ\n'
    for line in io.BytesIO(sites):
        if line.startswith(b'va\t'): continue
        va,size,ops,owner,mnemonic,kind,target,why=line.rstrip(b'\n').split(b'\t')
        src=int(va,16)
        if src in required: need(line==required.pop(src),f'changed protected baseline role {src:#x}')
        if target: edge(src,int(target,16),False)  # includes stopped direct target records too
        if kind not in (b'stop',b'ret',b'switch') and not (kind == b'branch' and mnemonic == b'JMP'):
            edge(src,src+int(size),True)
        if b'CreateSemaphoreA' in why:
            need(why == b'import:KERNEL32.dll!CreateSemaphoreA' and kind == b'stop' and
                 mnemonic == b'CALL' and (size,ops)==(b'6',b'4'), 'raw site role changed'); observed.append(src)
    need(not required and len(ingress)==20 and tuple(observed) == CENSUS, 'missing protected role, edge or stopped census')
    return len(ingress)


def generated(p,sites_pin=None,catalog_pin=None):
    catalog = json.loads(sealed(p/'generated.json',catalog_pin) if catalog_pin else (p/'generated.json').read_bytes())
    pins=catalog['files']; need(not sites_pin or sites_pin==pins['sites.tsv'],'inconsistent site seal')
    need(pins['switches.tsv']==SWITCHES,'switch sidecar changed')
    need(pins['image_data.json']=='a9d47ed1f6ba3c21ff24174dc4de3de5c4b16e15c80d85da29a4422d68f882f8' and
         pins['image_data.cpp']=='a7dbfbab21a64d6cd4de0adff8018f000f62f8f2d1dfc009ee5c4e35d4435c19',
         'page catalog drift')
    pages=json.loads(sealed(p/'image_data.json',pins['image_data.json']))
    need(sealed(p/'image_data.cpp',pins['image_data.cpp']).count(b'{0xa67000, Rights::read_write, {}},')==1,
         'guest cells page contribution')
    data=[s for s in pages['sections'] if s['name']=='.data']
    need(len(data)==1 and data[0]['rights']=='read_write' and int(data[0]['va'],16)==0xa0d000 and
         data[0]['initialized_bytes']==0x47000 and data[0]['virtual_size']==0x67b24 and
         data[0]['zero_fill_bytes']==0x67b24-0x47000 and pages['page_size']==4096,'guest writable zero-fill mapping')
    return tuple(sealed(p/name,pins[name]) for name in ('sites.tsv','services.tsv','switches.tsv'))


def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--root',type=Path,required=True); cli.add_argument('--baseline',type=Path,required=True)
    for key in ('baseline-sha','baseline-catalog-sha','approved-sha'): cli.add_argument('--'+key,required=True)
    cli.add_argument('--approved',type=Path,required=True); cli.add_argument('--post',type=Path)
    a=cli.parse_args(); root=a.root
    sealed(root/W34/'INDEX.json','66d81cd0a00f2823e88df9552811933fd468d2cafb93f09ceb14846007a11ab0')
    if a.baseline.resolve()==(root/W34/'generated').resolve():
        need((a.baseline_sha,a.baseline_catalog_sha)==(SITES,CATALOG),'incorrect W34 anchor pins')
    image=sealed(root/'Storm Hawks Sky Race/dev/game/sho.exe','9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd')
    rows=derive(image,sealed(root/W34/'checks/constructors.tsv','6464581b25f65b0f1bc26eb34f8963e7b7b2e4160ac04b43574930c2386d0f16'))
    spans,required=typed(root/EXPORT,rows); approved=sealed(a.approved,a.approved_sha)
    # These two externally corroborated tuples participate only in the global
    # post-difference check. They are NOT derived by this semaphore proof.
    peers=[(0x89a356,0x89a350,0x89a35c,0x8a40fc,'mutex_create',0x89a361,0xa6ecd0,0x89a36d,0x8a2b40,0x8a2b6d),
           (0x89a396,0x89a390,0x89a39c,0x8a40fc,'mutex_create',0x89a3a1,0xa6ed38,0x89a3ad,0x8a2b80,0x8a2bad)]
    need(sha256(HEADER+b''.join(map(encode,peers))).hexdigest()==
         'c29d53bcccf773c8a2c7dfb011e16a2f1ab2e7de490d1744901005ac5d7c11a1','peer manifest identity')
    known={encode(r):r for r in (*rows,*peers)}
    need(approved.startswith(HEADER),'approval header'); chosen=[]
    for line in approved[len(HEADER):].splitlines(keepends=True):
        need(line in known and (not chosen or chosen[-1][0]<known[line][0]),'unknown, repeated or unordered approval')
        chosen.append(known[line])
    sites,services,switches=generated(a.baseline,a.baseline_sha,a.baseline_catalog_sha)
    ingress=graph(sites,switches,spans,required)
    prior=list(tsv(sealed(root/'runs/sho-mutex-issuance-913311e/approved.tsv',
                          'ebd0c7e905f76b926421661039653fe635c0eddae7e7c58d7c9aafd2426d2e64')))
    prior_roles={r['pc']:(r['service'],'KERNEL32.dll!CreateMutexA') for r in prior}
    need(b'semaphore_create' not in services and {r['va']:(r['service'],r['import']) for r in tsv(services)
         if r['service']=='mutex_create' or r['import'].endswith('!CreateMutexA')} == prior_roles,'prior receipts')
    if a.post:
        post_sites,post_services,_=generated(a.post)
        expected=sha256(); cursor=0; view=memoryview(sites)
        for pc,owner,resume,slot,service,save,cell,reg,exit,close in chosen:
            base=f'{pc:#x}\t6\t4\t{owner:#x}\tCALL\t'.encode(); before=base+f'stop\t\timport:{NAMES[slot]}\n'.encode()
            pos=sites.find(before,cursor)
            need(pos>0 and sites[pos-1]==10,'source promotion row')
            expected.update(view[cursor:pos]); expected.update(base+b'service\t\t\n'); cursor=pos+len(before)
        expected.update(view[cursor:])
        hdr,*lines=services.splitlines(keepends=True)
        lines.extend(f'{r[0]:#x}\t{r[4]}\t{NAMES[r[3]]}\n'.encode() for r in chosen)
        need(expected.digest()==sha256(post_sites).digest() and
             hdr+b''.join(sorted(lines,key=lambda l:int(l.split(b'\t',1)[0],16)))==post_services,
             'extra, missing or changed effect')
    print(json.dumps(dict(sites_sha=a.baseline_sha,approved_sha=a.approved_sha,raw_calls=[hex(s) for s in CENSUS],
                          projected=[hex(r[0]) for r in chosen],proposal_sha=sha256(HEADER+b''.join(map(encode,rows))).hexdigest(),
                          closed_frames=len(spans)-1,recorded_internal_resumes=ingress,external_ingress=0,
                          switches=2,constructor_roots=1301,post_checked=bool(a.post)),sort_keys=True))


if __name__=='__main__': main()
