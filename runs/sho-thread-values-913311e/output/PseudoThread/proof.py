"""Static W37 call recognizer controls. Consume inert bytes and typed labels only."""
import argparse
from bisect import bisect_right
from copy import deepcopy
import csv
import gzip
from hashlib import file_digest, sha256
import io
import json
from pathlib import Path
import re
from struct import unpack_from
import sys

HERE = Path(__file__).resolve().parent
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
BAND = '4a1c466bbef7120387bb35b05949912ec3a7f4bb08335a18cc7d6b09dec74244'
WINDOWS = 'ebdce199f1a3e87009b801b2eebe8c7359efd9aa3402838a90c2d192dabe2390'
PROPOSAL = '055598f71787be3d9fe4c4b2e5b77a2ebbeb02a5494f32028f8925b9f65c6d91'
SWITCH = 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
INDEX = {
    'sho-switch-data-913311e': '66d81cd0a00f2823e88df9552811933fd468d2cafb93f09ceb14846007a11ab0',
    'sho-matrix-product-913311e': 'a960491c06f19f61379589d3527d313f2b2b314f41ae3f58a3390220d2c073e4',
}
APPROVALS = {
    'sho-switch-data-913311e': SWITCH,
    'sho-matrix-product-913311e': 'cbbb4c95609b5adf8d18a7b32778599f2c133afc9cbc0775682a323e0560acb8',
    'sho-sync-roots-913311e': '72620b3e36768f735c41cbf772163c88fb5866272fe4e7a67da3a9ab5fa182f2',
}
INPUTS = {
    'client': IMAGE,
    'functions': '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    'listing': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    'policy': '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc',
}
# W35 and W36 ledgers are byte projections from W34, not evidence of publication.
# Require the caller's independent catalog seal AND a corresponding published INDEX.
STAGES = {
    'sho-switch-data-913311e': ('cbca3958a93c3f7e96fba2196b7460948bf6c2a884543ce404bb86ebc13538fc',
        '97c550ea44dd7d19e682c2174114e22abff3f7d84d4d04a33786191015b2603a',
        '0edcb231753d6911aa38c65f05d5da77ad9d7df4e95a661486d955f06ce4f190'),
    'sho-matrix-product-913311e': ('11194156b916eaf8f0354bb54b6360bdbf521338f05b40befb2bbc854782ec51',
        '87d6378e2f5f4be076714636f93285bf4c48fc9332eac4464c7ce7cd6001bd68',
        '1d8b9ab9043f37119955c572fc0c9b3945f1a01fd31b491d112d6fb8a75bed95'),
    'sho-sync-roots-913311e': ('b938f55a8e543c2971b1b073c5537a696abc7610b454974d62eb0742d5becdca',
        '33a2fc3485dffeec896b6583dd715ef6f7571994274a62f5f298f743b0279e53', None),
}
BASE, PC, OWNER, SLOT = 0x400000, 0x626a39, 0x626a30, 0x8a4078
PARENTS = {0x626b33: 0x626b20, 0x626b74: 0x626b50}
COUNTERS = {0x74f4b6, 0x74f581, 0x74f640, 0x74f781, 0x74f88e}


def need(ok, why):
    if not ok:
        raise ValueError(why)


def digest(data):
    return sha256(data).hexdigest()


def read(path, seal):
    data = path.read_bytes()
    need(digest(data) == seal, str(path))
    return data


def tsv(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


def pe(image):
    def u32(off):
        return unpack_from('<I',image,off)[0]

    nt = u32(0x3c)
    opt = nt+24
    need(image.startswith(b'PE\0\0\x4c\x01',nt) and image.startswith(b'\x0b\x01',opt) and u32(opt+28)==BASE, 'PE32')
    section = opt+unpack_from('<H',image,nt+20)[0]
    for i,name,vsize,rva in ((0,b'.text',0x4a27f7,0x1000),(1,b'.rdata',0x168d02,0x4a4000)):
        start = section+40*i
        need(image.startswith(name+b'\0',start) and u32(start+8)==vsize and u32(start+16)>=vsize and
             u32(start+12)==rva==u32(start+20), 'file-backed section with RVA == raw')
    need(unpack_from('<II',image,opt+104)==(0x606d08,0x140) and
         unpack_from('<II',image,opt+192)==(0x4a4000,0xa48), 'import + IAT directories')
    descriptors = []
    for off in range(0x606d08,0x606e48,20):
        ilt,stamp,fwd,dll,iat = unpack_from('<5I',image,off)
        if dll and image.startswith(b'KERNEL32.dll\0',dll):
            descriptors.append((off,ilt,stamp,fwd,dll,iat))
    need(descriptors == [(0x606de4,0x606e94,0,0,0x60ba5c,0x4a404c)], 'KERNEL32 descriptor')
    _,ilt,_,_,_,iat = descriptors[0]
    imports = {}
    for idx in range((0x4a4a48-iat)//4):
        value = u32(ilt+4*idx)
        need(value==u32(iat+4*idx), 'unbound ILT/IAT equality')
        if not value:
            break
        need(0x4a4000<=value<0x60cd02, 'KERNEL32 named RVA')
        imports[BASE+iat+4*idx] = 'KERNEL32.dll!'+image[value+2:image.index(b'\0',value+2,0x60cd02)].decode('ascii')
    else:
        raise ValueError('unterminated ILT')
    for idx,rva,hint,symbol in ((11,0x60b92a,0x145,'GetCurrentThread'),(12,0x60b912,0x33f,'SetThreadAffinityMask')):
        need(u32(ilt+4*idx)==rva and unpack_from('<H',image,rva)[0]==hint and
             imports[BASE+iat+4*idx]=='KERNEL32.dll!'+symbol, 'name join')
    for word,positions in ((SLOT,[0x6269e3,0x626a3b]),(SLOT+4,[0x6269ee,0x626a42]),(0x6269e0,[0x626a50]),
                           (OWNER,[]),(PC,[]),(0x626a40,[]),(0x626b20,[]),(0x626b50,[])):
        matches = [m.start()+BASE for m in re.finditer(re.escape(word.to_bytes(4,'little')),image)]
        need(matches==positions, f'absolute literal census {word:#x}')
    return imports


class Layout:
    def __init__(self, data):
        self.rows = {int(r['entry_va'],16):r for r in tsv(data)}
        self.thunks = {k for k,r in self.rows.items() if r['thunk']=='1'}
        self.spans = sorted((*[int(x,16) for x in span.split('-')],k) for k,r in self.rows.items()
                            for span in r['inclusive_ranges'].split(';'))
        self.starts = [x[0] for x in self.spans]
        need(all(a[1]<b[0] for a,b in zip(self.spans,self.spans[1:])), 'owner overlap')

    def owner(self, pc):
        ix = bisect_right(self.starts,pc)-1
        return self.spans[ix][2] if ix>=0 and pc<=self.spans[ix][1] else 0


def graphs(export):
    p = export/'indexed/sho.text.jsonl.gz'
    index = read(p.with_suffix('.gz.tsv'),'5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665')
    row = next(r for r in tsv(index) if int(r['band_va'],16)==0x620000)
    with p.open('rb') as f:
        need(file_digest(f,'sha256').hexdigest()==INPUTS['listing'], 'listing')
        f.seek(int(row['file_offset']))
        packed = f.read(int(row['compressed_bytes']))
    need(digest(packed)==BAND,'62 typed band')
    data = gzip.decompress(packed)
    widths = read(p.with_suffix('.gz.widths'),'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f')
    start = data.index(f'\n[{0x6269e0},'.encode())+1
    end = data.index(f'\n[{0x626bd0},'.encode())+1
    pos = int(row['widths_offset'])+data.count(b'["space",',0,start)
    result = {}
    for line in data[start:end].splitlines():
        record = json.loads(line)
        n = line.count(b'["space",')
        result[record[0]] = (record,widths[pos:pos+n])
        pos += n
    return result


def baseline(args):
    base = args.baseline.resolve()
    name = base.parent.name
    need(name in STAGES and base==(args.root/'runs'/name/'generated').resolve(), 'unpublished baseline')
    site_pin,service_pin,cat_pin = STAGES[name]
    need(args.baseline_sha==site_pin and (cat_pin is None or cat_pin==args.baseline_catalog_sha), 'stage pins')
    index = (base.parent/'INDEX.json').read_bytes()
    if name in INDEX:
        need(digest(index)==INDEX[name], 'publication anchor')
    seals = json.loads(index)['integrity']
    need(seals['generated/generated.json']==args.baseline_catalog_sha, 'catalog publication')
    catalog = json.loads(read(base/'generated.json',args.baseline_catalog_sha))
    need(INPUTS.items()<=catalog['inputs'].items(), 'changed listing, client or policy')
    for predecessor,pin in APPROVALS.items():
        path = f'runs/{predecessor}/approved.tsv'
        need(catalog['inputs']['compiler'][path]==pin, 'wrong predecessor approval')
        read(args.root/path,pin)
        if predecessor==name:
            break
    for file,pin in (('sites.tsv',site_pin),('services.tsv',service_pin),('switches.tsv',SWITCH)):
        need(catalog['files'][file]==seals['generated/'+file]==pin,'ledger binding')
    switches = read(base/'switches.tsv',SWITCH)
    for r in tsv(switches):
        need(all(not OWNER<=int(v,16)<0x626bcb for v in r['targets'].split(',')), 'switch ingress')
    return read(base/'sites.tsv',site_pin), read(base/'services.tsv',service_pin), catalog['inputs']['compiler']


def contacts(sites,image,layout,typed):
    # Raw E8/E9-shaped contacts require a listing join; never infer *executed* edges.
    near = {}
    for m in re.compile(b'[\xe8\xe9]').finditer(image,0x1000,0x4a37f7-4):
        i = m.start()
        dest = BASE+i+5+unpack_from('<i',image,i+1)[0]
        if OWNER<=dest<0x626bcb:
            need(image[i]==0xe8 and dest in (OWNER,*PARENTS.values()),'raw interior contact')
            near[BASE+i]=dest
    named = {}
    orphan = set()
    for m in re.finditer(rb'\t0x626[ab][0-9a-f]{2}\t',sites):
        line = sites[sites.rfind(b'\n',0,m.start())+1:sites.index(b'\n',m.start())].split(b'\t')
        if not line[6]:
            continue
        src,owner,dst = int(line[0],16),int(line[3] or b'0',16),int(line[6],16)
        if not OWNER<=dst<0x626bcb or owner==layout.owner(dst):
            continue
        need(line[1:3]==[b'5',b'3'] and line[4]==b'CALL' and layout.owner(src)==owner,'non-call contact')
        if not owner:
            orphan.add(src)
            need(line[5]==b'stop' and line[7]==b'call-unowned-resume','orphan incoming edge')
        else:
            need(line[5]==b'call' and layout.owner(src+5)==owner,'unowned resume')
        named[src]=dst
    need(orphan=={0x451e1f,0x4bab3e} and named==near and len(near)==55 and
         {s:layout.owner(s) for s,t in near.items() if t==OWNER}==PARENTS,'incoming census')
    esp = ['register',16,4]
    for src in PARENTS:
        record,width = typed[src]
        need(width==b'\x08' and record==[src,5,'CALL',[
            ['INT_SUB',esp,[esp,['const',4,4]]],['STORE',None,[['space','ram',0],esp,['const',src+5,4]]],
            ['CALL',None,[['ram',OWNER,4]]]]], 'ordinary call and return cell')
    for pc,source in ((0x626a33,12),(0x626a34,20),(0x626a35,24),(0x626a36,28),(0x626a37,None),(0x626a3f,0)):
        record,width = typed[pc]
        node = ['const',1,4] if source is None else ['register',source,4]
        tmp = ['unique',543488 if source is None else 267520,4]
        need(width==b'\x08' and record==[pc,2 if source is None else 1,'PUSH',[
            ['COPY',tmp,[node]],['INT_SUB',esp,[esp,['const',4,4]]],
            ['STORE',None,[['space','ram',0],esp,tmp]]]], 'saved word, mask and result use')
    need(typed[OWNER][0][3][2]==['INT_SUB',esp,[esp,['const',40,4]]], 'local area')
    # The only resumed row before the mandatory stop reads no other volatile or flags.
    return {hex(dst): [hex(s) for s,t in near.items() if t==dst and s not in orphan]
            for dst in (OWNER,*PARENTS.values())}


def held(sites):
    lines = re.finditer(rb'(?m)^0x(?:626[9ab]|74f[45678])[0-9a-f]{2}\t[^\n]+',sites)
    rows = {int(m[0].split(b'\t',1)[0],16):m[0].decode().split('\t') for m in lines}
    result = {pc:r[-1] for pc,r in rows.items() if r[5]=='stop' and pc!=PC and
              (0x6269e0<=pc<0x626b19 or pc in COUNTERS or pc in (0x74f4c6,0x74f58f,0x74f64e,0x74f78f,0x74f89c))}
    need(rows[0x626a3f][1:]==['1','3','0x626a30','PUSH','native','',''] and
         result[0x626a40]=='import:KERNEL32.dll!SetThreadAffinityMask' and
         result[0x6269e1]=='import-value:KERNEL32.dll!GetCurrentThread' and COUNTERS<=result.keys(), 'held role')
    return {hex(k):v for k,v in result.items()}


def controls(module,export,image,layout,imports,denied,selection,typed):
    def collect(blob=selection,pin=PROPOSAL,slots=imports,veto=denied,pe=image):
        return module.collect(export,pe,layout,slots,veto,blob,pin)

    selected = collect()
    need(selected=={PC:(OWNER,SLOT,'current_thread')}, 'only candidate')
    row,w = typed[PC]
    need(module.match(selected,row,OWNER,image,layout,w)=='current_thread', 'positive typed call')
    need(module.match(selected,tuple(row),OWNER,image,layout,w)=='current_thread', 'generator tuple')
    counts = {'positive':2,'collect_rejected':0,'match_rejected':0,'window_rejected':0}
    # Controls challenge the actual W22 selector file and packed graph lookup,
    # without creating or mutating any listing or generated artifact.
    for window in module._WINDOWS:
        for index,bad in ((2,window[2]+1),(3,'0'*64),(4,b'\x04'+window[4][1:]),(5,'0'*64)):
            altered = list(window)
            altered[index] = bad
            try:
                module.typed_windows.verify(export,[altered])
            except ValueError:
                counts['window_rejected']+=1
            else:
                raise ValueError('accepted wrong typed window')

    def reject(**kw):
        try:
            collect(**kw)
        except ValueError:
            counts['collect_rejected']+=1
        else:
            raise ValueError('accepted altered collection: '+','.join(kw))

    def miss(record=row,owner=OWNER,width=w,approved=selected,pe=image):
        need(module.match(approved,record,owner,pe,layout,width) is None,'unexpected typed grant')
        counts['match_rejected']+=1

    reject(pin='0'*64)
    for blob in (selection.splitlines(True)[0], selection[:-1], selection.replace(b'\n',b'\r\n'),
                 selection+selection.splitlines(True)[1],selection.replace(b'626a39',b'6269e1'),
                 selection.replace(b'626a3f',b'626a40'),selection.replace(b'8a4078',b'8a407c'),
                 selection.replace(b'current_thread',b'counter_increment')):
        reject(blob=blob,pin=digest(blob))
    for va in (OWNER,PC,PC+1,PC+6,PC+7,0x626b33,0x626b74,SLOT,SLOT+4):
        reject(veto=denied|{va})
    for va in (SLOT,SLOT+4):
        reject(slots=imports|{va:'KERNEL32.dll!GetCurrentThreadId'})
        reject(slots=imports|{0x11111111:imports[va]})
    for va in (OWNER,*PARENTS.values()):
        layout.thunks.add(va)
        reject(); miss()
        layout.thunks.remove(va)
    for pc,(other,width) in typed.items():
        if pc!=PC:
            miss(record=other,owner=layout.owner(pc),width=width)
    for w2 in (b'',b'\x04',b'\x08\x08'):
        miss(width=w2)
    miss(owner=0x626b20); miss(owner=float(OWNER)); miss(approved={})
    for bad in ((OWNER,SLOT,'thread_id'),(OWNER,SLOT+4,'current_thread'),(OWNER,float(SLOT),'current_thread')):
        miss(approved={PC:bad})
    for path,value in (((0,),float(PC)),((1,),6.0),((2,),'JMP'),((3,0,2,0,1),SLOT+4),((3,0,2,0,2),2),
                       ((3,1,1,1),20),((3,1,2,1,1),8),((3,2,2,0,2),False),((3,2,2,2,1),PC+7),
                       ((3,3,0),'CALL'),((3,3,2,0,1),388865)):
        other = deepcopy(row)
        parent = other
        for index in path[:-1]:
            parent=parent[index]
        parent[path[-1]]=value
        miss(record=other)
    changed = bytearray(image)
    for pc in (OWNER,0x626a38,PC+2,PC+6,PC+9,0x626b34,0x626b75):
        changed[pc-BASE]^=1
        reject(pe=changed); miss(pe=changed)
        changed[pc-BASE]^=1
    return counts


def projection(sites,services):
    old = b'0x626a39\t6\t4\t0x626a30\tCALL\tstop\t\timport:KERNEL32.dll!GetCurrentThread\n'
    need(sites.count(old)==1, 'one stopped direct IAT row')
    off = sites.index(old)
    h = sha256(memoryview(sites)[:off])
    h.update(b'0x626a39\t6\t4\t0x626a30\tCALL\tservice\t\t\n')
    h.update(memoryview(sites)[off+len(old):])
    lines = services.splitlines(True)
    lines.append(b'0x626a39\tcurrent_thread\tKERNEL32.dll!GetCurrentThread\n')
    return {'sites.tsv':h.hexdigest(), 'services.tsv':digest(lines[0]+b''.join(sorted(lines[1:]))),'switches.tsv':SWITCH}


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    for name in ('root','baseline','approved','post'):
        ap.add_argument('--'+name,type=Path,required=name!='post')
    for name in ('baseline-sha','baseline-catalog-sha','approved-sha'):
        ap.add_argument('--'+name,required=True)
    args = ap.parse_args()
    root = args.root.resolve()
    lib = root/'tools/lift/whole'
    read(lib/'typed_windows.py',WINDOWS)
    source = HERE/'tools/lift/whole'
    sys.path.insert(0,str(lib))
    import typed_windows
    sys.path.insert(0,str(source))
    import thread_calls
    need(Path(typed_windows.__file__).resolve()==lib/'typed_windows.py' and
         Path(thread_calls.__file__).resolve()==source/'thread_calls.py','matcher path')
    need(args.approved_sha==PROPOSAL,'candidate manifest seal')
    raw = read(args.approved,PROPOSAL)
    export = root/'runs/sho-script-owners-913311e/export'
    layout = Layout(read(export/'functions.tsv',INPUTS['functions']))
    policy = read(root/'tools/offline/checkpoints.tsv',INPUTS['policy'])
    denied = {int(r['primary_va'],16) for r in tsv(policy) if r['image']=='sho' and r['if_presented'] in ('gated','unsupported')}
    image = read(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE)
    imports = pe(image)
    typed = graphs(export)
    sites,services,compiler = baseline(args)
    incoming = contacts(sites,image,layout,typed)
    checks = controls(thread_calls,export,image,layout,imports,denied,raw,typed)
    expected = projection(sites,services)
    matcher = digest((source/'thread_calls.py').read_bytes())
    if args.post:
        post = json.loads((args.post/'generated.json').read_bytes())
        need(INPUTS.items()<=post['inputs'].items(), 'wrong post sources')
        post_inputs = post['inputs']['compiler']
        need(post_inputs['tools/lift/whole/thread_calls.py']==matcher and
             post_inputs['runs/sho-thread-values-913311e/approved.tsv']==PROPOSAL, 'wrong post matcher or selection')
        for key,pin in compiler.items():
            if key.endswith('/approved.tsv'):
                need(post_inputs[key]==pin, 'changed prior approval')
        for file,pin in expected.items():
            need(post['files'][file]==pin,'wrong post ledger')
            read(args.post/file,pin)
    print(json.dumps({'matcher':matcher,'approval':digest(raw),'baseline':args.baseline_sha,
                      'catalog':args.baseline_catalog_sha,'KERNEL32_ILT_IAT':[imports[SLOT],imports[SLOT+4]],
                      'owned_direct_contacts':incoming,'orphan_incoming_stops':['0x451e1f','0x4bab3e'],
                      'held':held(sites),'controls':checks,'expected':expected,'post_checked':bool(args.post)},indent=2))


if __name__=='__main__':
    main()
