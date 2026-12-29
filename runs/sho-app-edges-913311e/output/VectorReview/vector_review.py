"""Independent W21 evidence only. Compare inert bytes, typed records and source text; issue no grant."""
import argparse
from collections import Counter
import csv
import gzip
import hashlib
import json
from pathlib import Path
import re
import struct


W6 = 'runs/sho-init-913311e/export/indexed/'
W20 = 'runs/sho-window-contracts-913311e/'
W17 = 'runs/sho-shutdown-913311e/export/functions.tsv'
IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
BASE = 0x400000
PINS = {
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    W6+'index.json': 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db',
    W17: '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc',
    W20+'INDEX.json': '287953566e07e0acb30d3f7885dfba909a0d9a49a8e5db771d99e2962338304e',
    W20+'generated/sites.tsv': '6a1b64dd4dd371c00408546589f69f739f7b305e42ba81b0273b09a074e1a8c7',
    W20+'generated/services.tsv': '6d72b289372c95a279c3c8578e235d3af8aa3efc725df05d59970ec129eacf76',
    W20+'checks/startup.json': 'eb31ba4df5d9e692f1a852a7bfe540b30d9989a1641f5a895198a3a3c37d8f1a',
    W20+'generated/bands/00620000.cpp': '1f5b302a1447f722be6467d7b28748e5678679aaf4e2df63fc1445378e87fad4',
    W20+'generated/operations/9.cpp': 'b2b9cd990bbe033e5caad51cdabbeda01b8f6ab46626cec2a1bad1f6d6c2aa07',
    W20+'source/tools/lift/whole/service.cpp': '2af17bdcda6afdf6d1b4f5644f83bd180e94452de08b95eb188c1ffa8b2d099d',
    W20+'source/tools/lift/whole/program.hpp': 'a298b9698b6d43bfa99e4f68ccf64f7e4b544683e4fd8adf9c0ffde40d0a777c',
    W20+'source/tools/lift/integer/machine.hpp': '7c0816b0720ea76bf1418525f4a4fb4eb573503445554367a8006304dc1b91b7',
    W20+'source/tools/lift/whole/scale_storage.hpp': '2b1e115487618fb9220ad561060fa6364b497d502870abb3d9073b00d0814dca',
}
# Half-open W17 owner, count, SHA256(complete PE bytes || exact W6 JSONL || selector-width bytes).
OWNERS = {
    0x622070: (0x622225, 182, 'd1969350c7789214cfaa8070cc81328df474e22c96710e396e25eeeda534b5a6'),
    0x623130: (0x62320d, 82, '283c0ccd37e83704ec845845b18b2cec7bb01dd214aa6de6238d751ec3617e4b'),
    0x6234c0: (0x6235e8, 106, 'a5bb8a74afc0e233748ba186b922a32788709e1e6a48e031bc4ee654cca77e1e'),
    0x7b2800: (0x7b2831, 18, '9e66a2d38873725e7c1c7e3a42949ead3456019c9d7f56722eaff8dcdc158378'),
    0x50aaa0: (0x50aad0, 19, '053daa25ee98b7a34949595d0b46bcfb209e024a1b29a4d95f3f536b239eeabd'),
    0x669e20: (0x669e4e, 21, 'b78e11941e6050ced9e056e557019240bf09899ce9710b01b70207439689609e'),
    0x7b2480: (0x7b24db, 26, '3e8e6d1d20977e9cba7dac2e199e079628650febc5991b1c17d7b43b50d64a9e'),
    0x694fc6: (0x694fcc, 1, '9420a9970633c312d08fa4d067f090811e992842bdc1ea0f12d248b004d49a6f'),
}
# Stack push producers, in increasing PC order. Last push is first argument.
PUSHES = {
    0x62212f: ((0x62212a, 'ebp'), (0x62212b, 'eax'), (0x62212c, 'ecx')),
    0x62214e: ((0x622146, 'eax'), (0x62214a, 'eax'), (0x62214b, 'ecx')),
    0x6221b1: ((0x6221ae, 'eax'), (0x6221af, 'ebp'), (0x6221b0, 'edi')),
    0x6221f9: ((0x6221f2, 'ebp'), (0x6221f7, 'ebp'), (0x6221f8, 'ebx')),
    0x622204: ((0x6221fe, 'ebp'), (0x6221ff, 'ebx'), (0x622200, 'edi')),
}
ROLE = {
    0x62212f: ('B', 'P', 'new base', 'nonempty prefix requires old live storage and a distinct scaled reservation'),
    0x62214e: ('P', 'E', 'return of 62213d', 'interposed 669e20; suffix empty at append'),
    0x6221b1: ('P', 'E', 'shifted position', 'spare capacity and nonempty short suffix; empty at append'),
    0x6221f9: ('tail split', 'E', 'E', 'spare capacity and suffix at least insertion size; not append'),
    0x622204: ('P', 'tail split', 'E (destination end)', 'strictly positive remainder; 622201 has already stored new end'),
}
WRAPPERS = {0x7b2800: (0x7b2822, 'eax ecx eax edx'), 0x50aaa0: (0x50aac3, 'ecx edx ecx esi')}
CALLERS = {0x6231f3: 0x623130, 0x623572: 0x6234c0}
DIRECT = re.compile(rb'\["(CALL|BRANCH|CBRANCH)",null,\[\["ram",([0-9]+),([0-9]+)\]')
REG = {name: ['register', 4*i, 4] for i,name in enumerate('eax ecx edx ebx esp ebp esi edi'.split())}
ESP = REG['esp']
RAM = ['space', 'ram', 0]


def require(ok, why):
    if not ok:
        raise ValueError(why)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def pinned(root, path, pins):
    data = (root/path).read_bytes()
    require(sha(data) == pins[path], 'input seal: '+path)
    return data


def providers(pe):
    h, = struct.unpack_from('<I', pe, 60)
    opt = h+24
    section = opt+struct.unpack_from('<H', pe, h+20)[0]
    require(pe[h:h+4] == b'PE\0\0' and struct.unpack_from('<I',pe,opt+28)[0] == BASE and
            pe[section:section+8] == b'.text\0\0\0' and
            struct.unpack_from('<4I', pe, section+8) == (0x4a27f7,0x1000,0x4a3000,0x1000), 'raw text geometry')
    imp, size = struct.unpack_from('<II', pe, opt+104)
    identities = {0x8a465c:b'memmove_s', 0x8a46a0:b'??3@YAXPAX@Z', 0x8a4690:b'??2@YAPAXI@Z'}
    # This pinned image has identity RVAs throughout the relevant file-backed sections.
    for pos in range(imp, imp+size, 20):
        ilt,stamp,forward,name,iat = struct.unpack_from('<5I', pe, pos)
        if not pe.startswith(b'MSVCR80.dll\0', name):
            continue
        require(ilt and iat and not stamp and not forward, 'unbound provider')
        for slot, symbol in identities.items():
            q = slot-BASE
            ref, = struct.unpack_from('<I', pe, q)
            require(iat <= q and (q-iat)%4 == 0 and ref == struct.unpack_from('<I',pe,ilt+q-iat)[0]
                    and pe.startswith(symbol+b'\0',ref+2), f'provider {slot:x}')
        return
    raise ValueError('missing provider')


def arrival_check(edges):
    for source,kind,target in edges:
        for owner in (0x622070,0x623130,0x6234c0,*WRAPPERS):
            end = OWNERS[owner][0]
            if owner < target < end:
                require(owner <= source < end and kind != 'CALL', f'unproved interior arrival {source:x}->{target:x}')
    require(Counter((s,k) for s,k,t in edges if t == 0x622070) == Counter((pc,'CALL') for pc in CALLERS),
            'parent arrival set')
    require(Counter((s,t) for s,k,t in edges if 0x622070 <= s < 0x622225 and t in WRAPPERS and k=='CALL') ==
            Counter((pc,0x50aaa0 if pc==0x622204 else 0x7b2800) for pc in PUSHES), 'wrapper arrival set')


def owner_check(owner, raw, body, widths):
    end,count,pin = OWNERS[owner]
    require(len(raw)==end-owner and body.count(b'\n')==count and body.count(b'["space",')==len(widths) and
            sha(raw+body+widths)==pin, f'owner bytes, IR or widths {owner:x}')


def listing(root, pe, files, pins):
    index = json.loads(files[W6+'index.json'])
    require(index['sha256']==pins[IMAGE] and index['language']=='x86:LE:32:default', 'listing identity')
    gz = W6+'sho.text.jsonl.gz'
    pins.update({W6+k:v for k,v in index['artifacts'].items() if not k.endswith('registers.tsv')})
    bands = csv.DictReader(pinned(root,gz+'.tsv',pins).decode('ascii').splitlines(),delimiter='\t')
    widths = pinned(root,gz+'.widths',pins)
    rows, evidence, edges = {}, {}, []
    count = 0
    packed_hash = hashlib.sha256()
    with (root/gz).open('rb') as stream:
        for band in bands:
            require(stream.tell()==int(band['file_offset']), 'band offset')
            packed = stream.read(int(band['compressed_bytes']))
            require(sha(packed)==index['bands'][band['band_va']], 'band seal')
            packed_hash.update(packed)
            data = gzip.decompress(packed)
            if int(band['band_va'],16)==0x620000:
                pc = 0x6237e6
                start = data.index(b'\n[%d,'%pc)+1
                offset = int(band['widths_offset'])+data.count(b'["space",',0,start)
                va,n,mn,ops = json.loads(data[start:data.index(b'\n',start)])
                require(va==pc and n==5,'outer call extent')
                call((0x6236e0,pe[pc-BASE:pc-BASE+n],mn,ops,widths[offset:offset+1]),pc,0x6234c0)
            # All literal RAM control targets, not merely final operations or classified W20 calls.
            for m in DIRECT.finditer(data):
                count += 1
                t = int(m[2])
                if 0x622070<=t<0x622225 or 0x623130<=t<0x62320d or 0x6234c0<=t<0x6235e8 or 0x7b2800<=t<0x7b2831 or 0x50aaa0<=t<0x50aad0:
                    off = data.rfind(b'\n',0,m.start())+2
                    edges.append((int(data[off:data.index(b',',off)]),m[1].decode('ascii'),t))
            for owner,(end,n,pin) in OWNERS.items():
                if owner & ~65535 != int(band['band_va'],16):
                    continue
                start = data.index(b'\n[%d,'%owner)+1
                cursor = start
                for _ in range(n):
                    cursor = data.index(b'\n',cursor)+1
                body = data[start:cursor]
                offset = int(band['widths_offset'])+data.count(b'["space",',0,start)
                side = widths[offset:offset+body.count(b'["space",')]
                raw = pe[owner-BASE:end-BASE]
                owner_check(owner,raw,body,side)
                evidence[owner] = (raw,body,side)
                pc = owner
                wi = 0
                for line in body.splitlines():
                    va,size,mn,ops = json.loads(line)
                    require(va==pc and va not in rows and size>0,'duplicate/gap in typed rows')
                    selectors = line.count(b'["space",')
                    rows[va] = (owner,raw[pc-owner:pc-owner+size],mn,ops,side[wi:wi+selectors])
                    wi += selectors
                    pc += size
                require(pc==end, 'owner end')
        require(not stream.read(1) and packed_hash.hexdigest()==pins[gz], 'listing seal')
    require(count==216063 and evidence.keys()==OWNERS.keys(), 'control/owner coverage')
    arrival_check(edges)
    return rows,evidence,edges,count


def sidecars(root, files, rows, pins):
    owners = files[W17].splitlines()
    for owner,(end,_,_) in OWNERS.items():
        found = [x.split(b'\t') for x in owners if x.startswith(b'%08x\t'%owner)]
        require(len(found)==1 and found[0][-2:]==[str(end-owner).encode(),b'%08x-%08x'%(owner,end-1)], 'owner extent')
    sites = W20+'generated/sites.tsv'
    digest = hashlib.sha256()
    selected = {}
    prefixes = tuple(f'{o:#x}'.encode() for o in OWNERS)
    pattern = re.compile(rb'\t(' + b'|'.join(prefixes) + rb')\t')
    outer = []
    with (root/sites).open('rb') as f:
        for line in f:
            digest.update(line)
            if line.startswith(b'0x6237e6\t') or line.endswith(b'\t0x6234c0\t\n'):
                outer.append(line.rstrip(b'\r\n'))
            if not pattern.search(line):
                continue
            fields = line.rstrip(b'\r\n').decode('ascii').split('\t')
            if fields[3].encode() not in prefixes:
                continue
            pc = int(fields[0],16)
            require(pc not in selected and pc in rows, 'unmatched site')
            owner,raw,mn,ops,_ = rows[pc]
            require(fields[:5]==[hex(pc),str(len(raw)),str(len(ops)),hex(owner),mn], f'site join {pc:x}')
            selected[pc] = tuple(fields[5:])
    require(digest.hexdigest()==pins[sites] and rows.keys()==selected.keys(), 'sites seal/coverage')
    require(outer==[b'0x6237e6\t5\t3\t0x6236e0\tCALL\tcall\t0x6234c0\t'],'outer direct-call census')
    require(any(x.startswith(b'006236e0\t') and x.endswith(b'006236e0-0062377c;00623780-006237f6')
                for x in owners),'outer owner extent')
    return selected


def push(row, source):
    _,raw,mn,ops,widths = row
    if isinstance(source,int):
        origin = ['const',source,4]
        code = b'\x6a'+bytes([source])
        temp = ['unique',0x84b00,4]
    else:
        origin = REG[source]
        code = bytes([0x50+origin[1]//4])
        temp = ['unique',0x41500,4]
    require(mn=='PUSH' and raw==code and widths==b'\x08' and ops==[
        ['COPY',temp,[origin]],['INT_SUB',ESP,[ESP,['const',4,4]]],['STORE',None,[RAM,ESP,temp]]], 'push producer')


def call(row, pc, target, indirect=False):
    _,raw,mn,ops,widths = row
    resume = pc+(6 if indirect else 5)
    pre = [['INT_SUB',ESP,[ESP,['const',4,4]]],['STORE',None,[RAM,ESP,['const',resume,4]]]]
    ram = ['ram',target,4]
    if indirect:
        tmp = ['unique',0x5ef00,4]
        expected = [['COPY',tmp,[ram]],*pre,['CALLIND',None,[tmp]]]
        code = b'\xff\x15'+struct.pack('<I',target)
    else:
        expected = [*pre,['CALL',None,[ram]]]
        code = b'\xe8'+struct.pack('<i',target-resume)
    require(mn=='CALL' and raw==code and widths==b'\x08' and ops==expected, f'call encoding/IR {pc:x}')


def range_sources(rows, sites):
    """Bind the named producers/consumers to typed operands; never derive guest values."""
    def const(n):
        return ['const',n,4]

    def unique(n):
        return ['unique',n,4]

    # ESP displacement versus descriptor field. The address operand order differs.
    for pc,base,disp,dest in (
        (0x6231e6,'esi',8,'eax'), (0x623565,'esi',8,'eax'),
        (0x62211e,'esi',4,'ecx'), (0x622126,'esp',20,'eax'),
        (0x622142,'esp',20,'ecx'), (0x622147,'esi',8,'eax'), (0x622153,'esi',4,'eax'),
        (0x62218d,'esi',8,'ebp'), (0x622190,'esp',20,'edi'),
        (0x7b2800,'esp',8,'eax'), (0x7b2804,'esp',4,'ecx'), (0x7b2808,'esp',12,'edx'),
        (0x50aaa0,'esp',8,'eax'), (0x50aaa4,'esp',4,'edx'), (0x50aaae,'esp',16,'esi')):
        addr = unique(0x7600 if base=='esp' else 0x6600)
        pair = [const(disp),ESP] if base=='esp' else [REG[base],const(disp)]
        tmp = unique(0x17200)
        require(rows[pc][3]==[['INT_ADD',addr,pair],['LOAD',tmp,[RAM,addr]],['COPY',REG[dest],[tmp]]],
                'range source '+hex(pc))
    for pc,disp,src in ((0x62315e,4,'ebx'),(0x623161,8,'ebx'),(0x623164,12,'ebx'),(0x622201,8,'eax')):
        addr,tmp = unique(0x6600),unique(0xa300)
        require(rows[pc][3]==[['INT_ADD',addr,[REG['esi'],const(disp)]],['COPY',tmp,[REG[src]]],
                              ['STORE',None,[RAM,addr,tmp]]], 'descriptor store '+hex(pc))
    for pc,dst,src in ((0x6231f1,'ecx','esi'),(0x623570,'ecx','esi'),(0x622124,'ebp','eax'),
                       (0x622194,'ecx','ebp'),(0x6221f3,'ebx','ebp'),(0x7b282b,'eax','esi'),(0x50aacc,'eax','esi')):
        require(rows[pc][3]==[['COPY',REG[dst],[REG[src]]]], 'register source '+hex(pc))
    for pc,op,dst,src in ((0x62315c,'INT_XOR','ebx','ebx'),(0x622196,'INT_SUB','ecx','edi'),
                          (0x6221ac,'INT_ADD','eax','edi'),(0x6221f5,'INT_SUB','ebx','eax'),
                          (0x7b280c,'INT_SUB','eax','ecx'),(0x50aaa8,'INT_SUB','eax','edx'),
                          (0x50aab9,'INT_SUB','esi','ecx')):
        require([op,REG[dst],[REG[dst],REG[src]]] in rows[pc][3], 'range operand '+hex(pc))
    for pc,reg in ((0x7b280e,'eax'),(0x50aaaa,'eax'),(0x622198,'ecx')):
        require(rows[pc][3][:3]==[['INT_AND',unique(0x99400),[const(2),const(31)]],
                                  ['COPY',unique(0x99500),[REG[reg]]],
                                  ['INT_SRIGHT',REG[reg],[REG[reg],unique(0x99400)]]], 'signed count '+hex(pc))
    for pc,src,dst in ((0x62219b,'ebx','eax'),(0x7b2811,'eax','eax'),(0x50aab2,'eax','ecx')):
        require(rows[pc][3]==[['INT_MULT',unique(0x6d00),[REG[src],const(4)]],
                              ['INT_ADD',unique(0x6f00),[const(0),unique(0x6d00)]],
                              ['COPY',REG[dst],[unique(0x6f00)]]], 'word scale '+hex(pc))
    for pc,mn,target in ((0x6220d3,'JNC',0x62218d),(0x6221aa,'JNC',0x6221f2),
                         (0x7b281c,'JZ',0x7b282b),(0x50aabd,'JLE',0x50aacc),(0x62216a,'JZ',0x622175)):
        branch,out,inputs = rows[pc][3][-1]
        require(rows[pc][2]==mn and branch=='CBRANCH' and out is None and inputs[0]==['ram',target,4]
                and sites[pc]==('branch',hex(target),''), 'range branch '+hex(pc))
    for pc in (0x7b2818,0x50aaad):
        push(rows[pc],'esi')


def anchors(rows, sites, files):
    band = files[W20+'generated/bands/00620000.cpp']
    for pc in (*CALLERS,*PUSHES,0x622119,0x62213d):
        target = (0x622070 if pc in CALLERS else {0x622119:0x7b2480,0x62213d:0x669e20,0x622204:0x50aaa0}.get(pc,0x7b2800))
        call(rows[pc],pc,target)
        owner = CALLERS.get(pc,0x622070)
        require(rows[pc][0]==owner and sites[pc]==('call',hex(target),'') and
                band.count(b'return call(m,0x%x,0x%x,0x%x,0x%x);'%(owner,pc,target,pc+5))==1,'emitted call')
    for seq in PUSHES.values():
        for pc,reg in seq:
            push(rows[pc],reg)
    for start in (0x6231ed,0x62356c):
        for d,src in [(0,'ecx'),(1,1),(3,'eax')]:
            push(rows[start+d],src)
    for wrapper,(pc,registers) in WRAPPERS.items():
        call(rows[pc],pc,0x8a465c,True)
        for va,src in enumerate(registers.split(),pc-4):
            push(rows[va],src)
        require(rows[pc][0]==wrapper and sites[pc]==('stop','','import:MSVCR80.dll!memmove_s'),'import refusal')
    for pc,raw in {0x6231e6:'8b4608',0x623565:'8b4608',0x622201:'894608',0x62216a:'7409',
                   0x622172:'83c404',0x62218a:'c20c00',0x7b282e:'c20c00',0x50aacf:'c3',
                   0x62221b:'83c418',0x694fc6:'ff25a0468a00'}.items():
        require(rows[pc][1].hex()==raw,'anchor '+hex(pc))
    push(rows[0x62216c],'eax')
    call(rows[0x62216d],0x62216d,0x694fc6)
    require(rows[0x694fc6][3]==[['BRANCHIND',None,[['ram',0x8a46a0,4]]]],'release thunk')
    require(sites[0x62216d]==('stop','0x694fc6','call-thunk') and sites[0x62350f]==('stop','0x694fd8','call-thunk'), 'required holds')
    services = files[W20+'generated/services.tsv'].splitlines()
    for pc,name in [(0x62317e,'allocate_new'),(0x7b2495,'allocate_new'),(0x623193,'memory_set'),(0x62236c,'release_new')]:
        require(sum(x.startswith(f'{pc:#x}\t{name}\t'.encode()) for x in services)==1,'distinct storage service')
    require(not any(x.startswith((b'0x62216d\t',b'0x7b2822\t',b'0x50aac3\t')) for x in services), 'unexpected grant')
    service = files[W20+'source/tools/lift/whole/service.cpp']
    require(b'case Service::release_array: return {1, true, false};' in service and
            service.index(b'stage_external_clobbers(step);') < service.index(b'if (frame.has_result()) step.put(') and
            b'step.invalidate_volatile();' in files[W20+'source/tools/lift/whole/program.hpp'] and
            b'next.gpr_known &= ~gpr_mask(0, 12);' in files[W20+'source/tools/lift/integer/machine.hpp'], 'volatile baseline')
    kernel = files[W20+'generated/operations/9.cpp'].split(b'void op_XOR_988346022badd88f(',1)[1].split(b'\n}',1)[0]
    require(kernel.index(b's.put(4,4,Word{0});') < kernel.index(b's.reg(4,4)') and
            b'op_XOR_988346022badd88f(m,0x6231aa,' in band, 'do not infer an earlier stale ECX read')


def receipt_path(rows,sites):
    # Count consecutive emitted metadata records, not paths through a VM.
    counts = []
    transfers = []
    for start,end in ((0x7b249a,0x7b24a1),(0x62211e,0x622134),(0x7b2800,0x7b2822)):
        pcs = sorted(pc for pc in rows if start<=pc<end)
        counts.append(len(pcs))
        transfers.extend((hex(pc),sites[pc][0]) for pc in pcs if sites[pc][0]!='native')
    require(counts==[3,9,13] and transfers==[('0x7b24a0','ret'),('0x62212f','call'),('0x7b281c','branch')],
            'retired scaled-allocation interval')
    return {'row_counts':counts,'transfers':transfers,'parent_chain':['0x6237e6','0x623572','0x62212f'],
            'gate':'conditional prefix only; not a grant; earlier stop 0x62350f and later stop 0x62216d'}


def definitions(rows, start, end, names):
    # Register-touch ordering, not a value analysis. Reject even partial or address reads before a full definition.
    pending = set(names)
    found = {}
    pc = start
    while pc<end:
        _,raw,mn,ops,_ = rows[pc]
        require(mn not in ('CALL','JMP') and (mn!='RET' or pc+len(raw)==end), 'transfer before end')
        for kind,out,inputs in ops:
            require(kind not in ('CBRANCH','BRANCH','BRANCHIND','CALL','CALLIND'), 'nonlinear continuation')
            for name in tuple(pending):
                lo = REG[name][1]
                for space,off,width in inputs:
                    require(not(space=='register' and off<lo+4 and lo<off+width),f'stale {name} at {pc:x}')
                if out==REG[name]:
                    pending.remove(name)
                    found[name] = hex(pc)
        pc += len(raw)
    require(pc==end,'continuation boundary')
    return found, pending


def release(rows):
    local,missing = definitions(rows,0x622172,0x62218d,('eax','ecx','edx'))
    require(local=={'edx':'0x622175','eax':'0x622179'} and missing=={'ecx'}, 'W18 local refusal')
    tails = {}
    for pc,stop,first in [(0x6231f8,0x6231fe,0x6231fa),(0x623577,0x623589,0x623586)]:
        tail,unknown = definitions(rows,pc,stop,missing)
        require(not unknown and tail=={'ecx':hex(first)}, 'continuation definition')
        tails[hex(pc)] = tail
    return {'before_ret':local,'undefined_at_ret':sorted(missing),'ordinary_caller_first_writes':tails,
            'status':'stop; W18 local rule fails; extended volatile-use check is not allocation provenance'}


def frontier(app):
    require(app['review_only'] is True and app['truncated'] is False and app['entry']=='0x42f170', 'frontier scope')
    prefix = ['0x42f1a2','0x6233f5','0x623376','0x6231f8']
    result = {}
    for pc,top in [('0x7b2822','0x6221b6'),('0x50aac3','0x622209'),('0x62216d',None)]:
        matches = [x for x in app['first_stops'] if x['va']==pc]
        require(len(matches)==1 and matches[0]['cause']=='emitted-stop' and
                matches[0]['pending_resumes']==prefix+([top] if top else []), 'startup path '+pc)
        result[pc]=matches[0]['pending_resumes']
    return result


def controls(rows,evidence,edges,app,sites):
    rejected = []
    def refuse(label,fn,*args):
        try:
            fn(*args)
        except ValueError:
            rejected.append(label)
        else:
            raise ValueError('control admitted: '+label)
    for owner in (0x622070,0x623130,0x6234c0,*WRAPPERS):
        raw,body,side = evidence[owner]
        refuse(f'{owner:x} raw',owner_check,owner,raw[:-1]+b'\x90',body,side)
        refuse(f'{owner:x} IR',owner_check,owner,raw,body.replace(b'"register"',b'"constant"',1),side)
        refuse(f'{owner:x} width',owner_check,owner,raw,body,bytes([side[0]^12])+side[1:])
    refuse('extra parent',arrival_check,edges+[(0x623572,'CALL',0x622070)])
    refuse('bypass PUSH',arrival_check,edges+[(0x623572,'BRANCH',0x62216d)])
    refuse('wrong PUSH role',push,rows[0x6221b0],'eax')
    refuse('wrong wrapper',call,rows[0x622204],0x622204,0x7b2800)
    refuse('wrong IAT',call,rows[0x50aac3],0x50aac3,0x8a46a0,True)
    altered_sites = dict(sites)
    altered_sites[0x622124] = ('stop','','')
    refuse('extra producer barrier',receipt_path,rows,altered_sites)
    refuse('short producer sequence',receipt_path,{pc:r for pc,r in rows.items() if pc!=0x7b2819},sites)
    for dst,src in ((0x62211e,0x622147),(0x622201,0x623161),(0x6221ac,0x6221f5),
                    (0x7b2804,0x50aaa4),(0x7b2811,0x50aab2),(0x50aabd,0x7b281c)):
        altered = dict(rows)
        altered[dst] = rows[src]
        refuse(f'wrong producer {dst:x}',range_sources,altered,sites)
    for pc in (0x6231f8,0x623577):
        altered = dict(rows)
        owner,raw,mn,ops,side = rows[pc]
        altered[pc] = owner,raw,mn,[['COPY',REG['eax'],[REG['ecx']]],*ops],side
        refuse(f'stale caller {pc:x}',release,altered)
    for pc in ('0x7b2822','0x50aac3','0x62216d'):
        stop = next(x for x in app['first_stops'] if x['va']==pc)
        refuse('duplicate '+pc,frontier,{**app,'first_stops':app['first_stops']+[stop]})
        refuse('forged resume '+pc,frontier,{**app,'first_stops':[{**x,'pending_resumes':[]} if x is stop else x for x in app['first_stops']]})
    return rejected


def review(root,negative):
    pins = dict(PINS)
    files = {k:pinned(root,k,pins) for k in pins if k!=W20+'generated/sites.tsv'}
    pe = files[IMAGE]
    providers(pe)
    rows,evidence,edges,count = listing(root,pe,files,pins)
    sites = sidecars(root,files,rows,pins)
    anchors(rows,sites,files)
    range_sources(rows,sites)
    app, = [x for x in json.loads(files[W20+'checks/startup.json'])['native_review'] if x['name']=='app']
    moves = {}
    for pc,seq in PUSHES.items():
        wrapper = int(sites[pc][1],16)
        moves[hex(pc)] = {'resume':hex(pc+5),'wrapper':hex(wrapper),'import':hex(WRAPPERS[wrapper][0]),
                          'pushes':[f'{va:x}:{reg}' for va,reg in seq], 'incoming':ROLE[pc][:3], 'hold':ROLE[pc][3]}
    return {'grants':[], 'scope':'static evidence only; B=old begin, P=position, E=old end',
            'rows':len(rows),'owner_seals':{hex(o):p for o,(_,_,p) in OWNERS.items()},'pins':pins,
            'literal_controls':count,'entry_calls':{hex(o):sum(t==o and k=='CALL' for _,k,t in edges) for o in (*WRAPPERS,0x622070)},
            'direct_parents':{hex(pc):hex(o) for pc,o in CALLERS.items()},'move_witnesses':moves,
            'startup_review_only':frontier(app),'release':release(rows),
            'prefix_receipt':receipt_path(rows,sites),
            'rejected_controls':controls(rows,evidence,edges,app,sites) if negative else []}


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root',type=Path,required=True)
    parser.add_argument('--controls',action='store_true')
    args = parser.parse_args()
    print(json.dumps(review(args.root,args.controls),sort_keys=True,indent=2))
