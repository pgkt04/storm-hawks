"""Read-only W35 arithmetic product publication and host binding verifier. Not an admission oracle.

Never run target code or a producer. Only the three explicitly sealed earlier audit modules
are trusted code. Generated trees, candidate tools, maps and host/client PEs are data.
"""
import argparse
import csv
from dataclasses import dataclass
import gzip
from bisect import bisect_right
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys
from types import ModuleType

W32 = 'runs/sho-matrix-data-913311e'
W34 = 'runs/sho-switch-data-913311e'
W35 = 'runs/sho-matrix-product-913311e'
BASES = {
    W32: ('0ebbd74db5b9326d58977b69ea75f5b1e0f713a5b8e874b1f10477d54951fb9e',
          '4043bf3f03948a8d96c15e45e658a9b506e950857ff73c87f7182c445ee25bf1',
          'e9349bed739298215b87f6e13971e97e5b46730f7a5a8b6c3ae9d3ef691f83fd',
          '3b6b4690a9e3b7c77211bf1fd8a6ce272de9887fe7aa5014abd16ecb193bfe31',
          'adf3d9039963a44ef0b07b6b07792b42fcb8bc19b19c4a3875b0d194cce2e5b3'),
    W34: ('cbca3958a93c3f7e96fba2196b7460948bf6c2a884543ce404bb86ebc13538fc',
          '0edcb231753d6911aa38c65f05d5da77ad9d7df4e95a661486d955f06ce4f190',
          '893f66703d1ef471575bad4e7a20897a289f6233d98c54f7c50e8f04a709e0d4',
          '0b089a8155c9dbfbf30b3e9413e261e5fa39ca35209f7f235b9b6c3b3f8e36be',
          'e70f39101fe319275c498d70004e784badafa954fc39c180ab3d80eb3dcb72c0'),
}
W32_INDEX = '1651672dd6aa5d735de275d0900966b0a98c78905a781c296c2f6882888bc4fd'
W34_INDEX = '66d81cd0a00f2823e88df9552811933fd468d2cafb93f09ceb14846007a11ab0'
SWITCHES = 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
EDGE_PIN = '5887e86831f1d3100c0e0c1200a5d580ac66c2ae269a1b981a796d467bcf0a07'
MATRIX_ROWS = '27c3ec6624354824c1b69e921db18233d4a79f061921e21eb364d51561563659'
OLD_PAIRS = 'bfb54922c48a21ff3b89a8f29c4aa8304935553d56c6c3831b50cdd0a4758a3b'
W32_AUDIT = (W32+'/output/MatrixBinding/tools/lift/whole/check_matrix_binding.py',
             '93bb839b2213d3b2ea5cffd2855cf3adcb956e2b9d752cb9f6f1e996287b49b9')
RUNTIME_PINS = {'whole/matrix_product.hpp':'18dfe6ec7c73ef64851c1cb384abc3982cc21cf8459c81348b180357a30ec143',
                'whole/product_boundary.hpp':'08302d6d34397745dd5865cb3cfa0d9338db8f3f71205843fb2ed5e668b8e35d',
                'whole/matrix_frame.hpp':'3fb1b7705229cdff51444c498bb46a896a8e1db5977caaf19eb1d31e23639be5',
                'whole/matrix_boundary.hpp':'b794d66958581199b1cf04f1f649436ec4645cb92a4e8a2db4111c9b24f4fec5'}
W34_AUDIT = (W34+'/verifiers/tools/lift/whole/table_link.py',
             'daeeb6a32d3a65d28ba299c2e76e3f83c8243bd318829580f1ca178351bbd21e')
GRAPH_AUDIT = (W34+'/verifiers/tools/lift/whole/check_local_services.py',
               '00225ed855d67930558f17055d2a0a27e92d76c9e1e5ae7a6d939664856ef95e')
PRODUCER_SHA = '1a99def24f882150d069307cb25291a07de01676574dbb542a1a4a64f3356067'
LISTING = 'runs/sho-script-owners-913311e/export/indexed/sho.text.jsonl.gz'
LISTING_SHA = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
BANDS_SHA = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
CLIENT = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
PRODUCTS = {'matrix_product': (0x696cac, 0x8a495c, 'D3DXMatrixMultiply'),
            'normal_product': (0x696cd6, 0x8a49d8, 'D3DXVec3TransformNormal')}
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\tout_delta\tleft_delta\tright_delta\n'
U32 = struct.Struct('<I')
I32 = struct.Struct('<i')


def require(test, message):
    if not test:
        raise ValueError(message)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def sealed(path, pin):
    raw = path.read_bytes()
    require(sha(raw) == pin, 'wrong sealed bytes: '+str(path))
    return raw


def trusted(root, name, source):
    path, pin = source
    raw = sealed(root/path, pin)
    mod = ModuleType(name)
    mod.__file__ = str(root/path)
    sys.modules[name] = mod
    exec(compile(raw, mod.__file__, 'exec'), mod.__dict__)
    return mod


@dataclass(frozen=True)
class Site:
    pc: int
    owner: int
    resume: int
    target: int
    slot: int
    service: str
    out: int
    left: int
    right: int
    width = 5
    reason = 'call-thunk'

    @property
    def label(self):
        return 'd3dx9_36.dll!'+PRODUCTS[self.service][2]

    def packed(self, names):
        return struct.pack('<5I', self.pc, names.index(self.service), self.out, self.left, self.right)


def word(text):
    require(re.fullmatch(r'0x(?:0|[1-9a-f][0-9a-f]{0,7})',text), 'not a canonical dword: '+repr(text))
    return int(text,16)


def selection(raw):
    require(raw.startswith(HEADER) and raw.endswith(b'\n'), 'wrong approval header or terminator')
    rows = {}
    prev = 0
    # Permission for a narrower set comes only from a separately supplied pin.
    for line in raw[len(HEADER):].decode('ascii').split('\n')[:-1]:
        fields = line.split('\t')
        require(len(fields) == 9 and fields[5] in PRODUCTS, 'wrong approval columns/service')
        s = Site(*map(word, fields[:5]), fields[5], *map(word, fields[6:]))
        require(prev < s.pc and 0 < s.owner <= s.pc and s.resume == s.pc+5 and
                (s.target,s.slot) == PRODUCTS[s.service][:2], 'unordered or wrong typed call')
        widths = (64,64,64) if s.service == 'matrix_product' else (12,12,64)
        deltas = (s.out,s.left,s.right)
        for i,(a,n) in enumerate(zip(deltas,widths)):
            require(a,'no independently proved heap-only W35 activation; zero is not a local')
            require(not a%4 and a >= 12 and a+n <= 1<<32, 'invalid local interval')
            for j in range(i):
                b,m = deltas[j],widths[j]
                if b and max(a,b) < min(a+n,b+m):
                    require(j == 0 and (a,n) == (b,m), 'forbidden literal operand overlap')
        rows[s.pc] = s; prev = s.pc
    return rows


def guest_imports(raw):
    """Recover only the two sealed descriptor/slot names, without loading the image."""
    off = U32.unpack_from(raw,60)[0]
    sig,cpu,n,opt = struct.unpack_from('<4sHH12xH',raw,off)
    require(raw[:2] == b'MZ' and (sig,cpu,opt) == (b'PE\0\0',0x14c,224) and
            raw[off+24:off+26] == b'\x0b\x01', 'wrong guest format')
    base = U32.unpack_from(raw,off+52)[0]
    sections = [struct.unpack_from('<8sIIII12xI',raw,off+24+opt+i*40) for i in range(n)]
    def pos(rva, size, code=False):
        loc = [p+rva-va for name,v,va,l,p,flags in sections if va <= rva and rva+size <= va+min(v,l) and
               (not code or (name.rstrip(b'\0') == b'.text' and flags & 0xe0000000 == 0x60000000))]
        require(len(loc) == 1 and loc[0]+size <= len(raw), 'unmapped/ambiguous guest RVA')
        return loc[0]
    def name_at(rva):
        p = pos(rva,1); end = raw.index(b'\0', p, min(len(raw),p+1024)); pos(rva,end-p+1)
        return raw[p:end].decode('ascii')
    rva,size = struct.unpack_from('<II',raw,off+24+104)
    wanted = {x[1] for x in PRODUCTS.values()}; bindings = {}
    for i in range(0,size-19,20):
        ilt,t,chain,dll,iat = struct.unpack_from('<IIIII',raw,pos(rva+i,20))
        if (ilt,t,chain,dll,iat) == (0,0,0,0,0):
            break
        if name_at(dll) != 'd3dx9_36.dll':
            continue
        k = 0
        while (v := U32.unpack_from(raw,pos((ilt or iat)+4*k,4))[0]):
            slot = base+iat+4*k
            if slot in wanted:
                require(slot not in bindings and not v & 0x80000000,'ambiguous/nonnamed IAT')
                bindings[slot] = name_at(v+2)
            k += 1
    require(bindings == {s:name for _,s,name in PRODUCTS.values()}, 'wrong PE import name/slot')
    return lambda va,n: raw[pos(va-base,n,True):pos(va-base,n,True)+n]


def typed_sites(gen, code, rules, old):
    band = (gen/'bands/00690000.cpp').read_bytes()
    functions = (gen/'functions.tsv').read_bytes()
    for target,slot,name in PRODUCTS.values():
        old.only(band, (f'case {target:#x}:\n// guest {target:#x} size=6 ops=1 kind=stop\n'
            f'return stop({target:#x},"JMP","indirect-or-local-branch"); // [["BRANCHIND",null,[["ram",{slot},4]]]]\n').encode())
        old.only(functions, f'\n{target:08x}\t{name}\t1\tDEFAULT\t6\t{target:08x}-{target+5:08x}\t1\t1\t1\n'.encode())
        require(code(target,6) == b'\xff\x25'+U32.pack(slot),'wrong physical thunk')
    for s in rules.values():
        require(code(s.pc,5) == b'\xe8'+I32.pack(s.target-s.resume),'wrong physical E8')


def local_provenance(prefix, code):
    """Three independent reaching-definition witnesses, no register file or execution.

    prefix is a contiguous same-owner native instruction suffix; its rows are typed,
    nearest first, starting immediately before the E8. Number PUSH sites in the static
    LEA→E8 interval to express the literal displacement relative to pre-E8 ESP.
    """
    regs = lambda r: ['register',4*r,4]
    esp=regs(4); pushes=[]; defs=[]; pending={}; depth=0
    for p,size,form,ops in prefix:
        raw=code(p,size)
        if form=='PUSH':
            require(len(pushes)<3 and len(raw)==1 and 0x50<=raw[0]<=0x57 and raw[0]!=0x54,'noncanonical argument PUSH')
            r=raw[0]-0x50
            require(len(ops)==3 and ops[0][0]=='COPY' and ops[0][1][0]=='unique' and ops[0][1][2]==4 and
                ops[0][2]==[regs(r)] and ops[1:]==[['INT_SUB',esp,[esp,['const',4,4]]],
                ['STORE',None,[['space','ram',0],esp,ops[0][1]]]],'PUSH bytes/typed source differ')
            pending[len(pushes)]=r; pushes.append(p); defs.append(None); depth+=4
        else:
            writes=[(out[1],out[1]+out[2]) for op,out,args in ops if out and out[0]=='register']
            hits=lambda r:any(a<4*r+4 and 4*r<b for a,b in writes)
            require(not hits(4),'unproved stack movement in argument collar')
            if form=='MOVSD.REP':
                transfers=[(op,ins[0]) for op,out,ins in ops if op in ('CALL','CALLIND','BRANCH','BRANCHIND','CBRANCH','RETURN')]
                require(depth==12 and raw==b'\xf3\xa5' and transfers==[('CBRANCH',['ram',p+2,4]),('BRANCH',['ram',p,4])]
                    and set(writes)=={(4,8),(24,28),(28,32)} and not any(hits(r) for r in pending.values()),
                    'REP is not a pre-PUSH, register-disjoint self/exit')
            if depth<12:
                for op,out,args in ops:
                    if op!='STORE': continue
                    addr=args[1]; add=[ins for tag,dst,ins in ops if tag=='INT_ADD' and dst==addr and len(ins)==2 and ins[0][0]=='const' and ins[1]==esp]
                    require(addr==esp or len(add)==1,'unproved write across argument words')
                    d=0 if addr==esp else int.from_bytes(U32.pack(add[0][0][1]),'little',signed=True)
                    require(depth+d>=12 or depth+d+args[2][2]<=depth,'interleaved argument overwrite')
            for j,r in list(pending.items()):
                if not hits(r): continue
                if len(raw)==2 and raw[0] in (0x89,0x8b) and raw[1]>=0xc0 and len(ops)==1:
                    left,right=(raw[1]>>3)&7,raw[1]&7
                    if raw[0]==0x89: left,right=right,left
                    require(left==r and right!=4 and ops==[['COPY',regs(left),[regs(right)]]],'wrong register copy')
                    pending[j]=right; continue
                require(form=='LEA' and len(raw) in (4,7) and raw[:3]==bytes([0x8d,(0x44 if len(raw)==4 else 0x84)+8*r,0x24]),
                        'unproved local source at '+hex(p))
                d=int.from_bytes(raw[3:],'little',signed=True)
                require(len(ops)==2 and ops[0][0]=='INT_ADD' and ops[0][1][0]=='unique' and ops[0][1][2]==4 and
                        ops[0][2]==[['const',d&0xffffffff,4],esp] and ops[1]==['COPY',regs(r),[ops[0][1]]], 'wrong typed LEA')
                defs[j]=(p,d+depth); del pending[j]
        if len(pushes)==3 and not pending:
            return pushes,defs
    raise ValueError('no complete contiguous local reaching-definition collar')


def displacement_proofs(root,gen,old,program,code,rules):
    if not rules: return {}
    blocks,starts,_=program
    # Need only the native prefix of the same active source block as each PC.
    ranges={}; bands=set()
    for s in rules.values():
        lo,hi,owner,sym=old.block_at(blocks,starts,s.pc); require(owner==s.owner,'wrong PC owner')
        ranges[lo]=max(s.pc,ranges.get(lo,0)); bands.update(range(lo>>16,(s.pc>>16)+1))
    lows=sorted(ranges)
    def needed(p):
        i=bisect_right(lows,p)-1
        return i>=0 and p<=ranges[lows[i]]
    raw=sealed(root/LISTING,LISTING_SHA); index=sealed(root/(LISTING+'.tsv'),BANDS_SHA)
    rows={}; prev={}
    for band in csv.DictReader(io.StringIO(index.decode('ascii')),delimiter='\t'):
        if int(band['band_va'],16)>>16 not in bands: continue
        off=int(band['file_offset']); length=int(band['compressed_bytes'])
        for line in gzip.decompress(raw[off:off+length]).splitlines():
            p=int(line[1:line.index(b',')])
            if not needed(p): continue
            row=json.loads(line); require(p not in rows and p+row[1] not in prev,'overlapping typed identity')
            rows[p]=row; prev[p+row[1]]=p
    native={}
    with (gen/'sites.tsv').open('rb') as f:
        next(f)
        for line in f:
            if b'\tnative\t' not in line and b'\tMOVSD.REP\tbranch\t' not in line: continue
            end=line.find(b'\t');p=int(line[:end],16)
            if p in rows:
                pc,n,ops,owner,form,kind,target,why=line.rstrip(b'\n').split(b'\t')
                require(int(n)==rows[p][1] and int(ops)==len(rows[p][3]) and form.decode()==rows[p][2], 'typed/ledger shape')
                if kind==b'native' or (rows[p][2]=='MOVSD.REP' and int(target,16)==p): native[p]=int(owner or b'0',16)
    result={}
    for s in rules.values():
        prefix=[]; p=s.pc; lo=old.block_at(blocks,starts,p)[0]
        while p in prev and (q:=prev[p])>=lo and native.get(q)==s.owner:
            prefix.append(rows[q]);p=q
        # No witnessed cross-object heap references have been authorized in this profile.
        # Never infer a zero-delta source by default when a definition is unresolved.
        pushes,defs=local_provenance(prefix,code)
        require([v for _,v in defs]==[s.out,s.left,s.right],'foreign approved displacement at '+hex(s.pc))
        result[hex(s.pc)]=dict(pushes=list(map(hex,pushes)),definitions=[hex(p) for p,v in defs])
    return result


def provenance(base, post, root, raw, gen_pin, producer_pin):
    old = base['inputs']['compiler']
    g = 'tools/lift/whole/generate.py'; p = 'tools/lift/whole/product_calls.py'; a = W35+'/approved.tsv'
    require(p not in old and a not in old and g in old and gen_pin != old[g], 'not a fresh product producer')
    for path,pin in ((g,gen_pin),(p,producer_pin)):
        require(isinstance(pin,str) and re.fullmatch('[a-f0-9]{64}',pin), 'post requires independent --generator-sha and --producer-sha')
        sealed(root/path,pin)
    require((root/a).read_bytes() == raw, 'active producer approval differs')
    inputs = base['inputs'] | {'compiler': old | {g:gen_pin,p:producer_pin,a:sha(raw)}}
    require(post['space'] == base['space'] and post['inputs'] == inputs, 'unexpected compiler input or changed evidence')
    return inputs


def previous(old, root, names):
    tables,_ = old.old_permits(root,True)
    approval = sealed(root/W32/'approved.tsv','77979a6cfa862ec8c6a88ece727e24ae5cec34678508c8e29980dd7871096230')
    sites = old.approved(approval)
    rows,delta_pin = old.matrix_rows(root,CLIENT,sites,names,root/W32/'deltas.tsv')
    tables['matrix'] = b''.join(struct.pack('<4I',*r) for r in rows)
    require(sha(tables['matrix']) == MATRIX_ROWS and delta_pin == '2370cf743967fdbe41f9054cf240d0d6c1717302c638fb3bb8472f42fb727860','W32 placement drift')
    return tables,rows


def rule_header(data, rules, names):
    # Whole header, not an initializer discovered inside comments, #if 0 or a shadow namespace.
    # Only whitespace, comments and optional zero defaults on the delta members are immaterial.
    require(b'\\\n' not in data.replace(b'\r\n',b'\n'),'spliced rule declaration')
    data = re.sub(rb'//[^\n]*|/\*.*?\*/',b' ',data,flags=re.S)
    groups = re.fullmatch(rb'\s*#pragma\s+once\s*\n\s*#include\s+"service\.hpp"\s*\n'
        rb'\s*namespace\s+whole::product_detail\s*\{\s*struct\s+Rule\s*\{\s*u32\s+pc\s*;'
        rb'\s*Service\s+service\s*;\s*u32\s+out_delta(?:\s*=\s*0u?)?\s*,\s*left_delta(?:\s*=\s*0u?)?'
        rb'\s*,\s*right_delta(?:\s*=\s*0u?)?\s*;\s*\};\s*inline\s+constexpr\s+Rule\s+rules\[\]\s*=\s*\{([^;]+)\};\s*\}\s*',data)
    require(groups,'wrong rule table declaration or extraneous code')
    compact = re.sub(rb'\s+',b'',groups[1]).decode('ascii')
    want = ''.join(f'{{{s.pc:#x}u,Service::{s.service},{s.out:#x}u,{s.left:#x}u,{s.right:#x}u}},' for s in rules.values())
    require(compact == want,'wrong source product placement')
    return b''.join(s.packed(names) for s in rules.values())


def product_symbols(raw, objects, count):
    args=b'(whole::Client&, whole::Frame&, whole::Service)'
    inner = b'whole::product_detail::apply'+args[:-1]+b', std::__1::span<whole::product_detail::Rule const, 18446744073709551615ull>)'
    named = {b'whole::product_boundary'+args:'product_wrapper',b'whole::product_detail::rules':'product',inner:'product_inner'}
    mat=b'std::__1::array<unsigned int, 16ull>'; vec=b'std::__1::array<unsigned int, 3ull>'
    for name,value in ((b'multiply',mat),(b'transform_normal',vec)):
        named[b'whole::matrix_wire::'+name+b'('+value+b'&, '+value+b' const&, '+mat+b' const&)']=name.decode('ascii')
    span = re.compile(rb'std::__1::span<whole::product_detail::Rule const, 18446744073709551615ull>::span\[abi:\w+\]<(\d+)ull>\(whole::product_detail::Rule const \(&\) \[\1ull\]\)')
    group = None; found = {}
    for line in raw.splitlines():
        if b':(.' in line:
            a,s,_,rest = line.split(None,3); obj,sec = rest.split(b':(',1)
            group = obj,sec[:-1],int(a,16),int(a,16)+int(s,16)
        elif b'product_detail::' in line or b'whole::product_boundary' in line or b'whole::matrix_wire::' in line:
            a,s,align,label = line.split(None,3); addr = int(a,16); ctor = span.fullmatch(label)
            key = named.get(label)
            if ctor:
                require(int(ctor[1]) == count,'unexpected product span extent')
                key = 'product_ctor'
            if not key:
                continue
            require(group and group[0] == objects['whole/service.cpp'] and group[2] == addr < group[3] and
                    (int(s,16),align) == (0,b'0'), 'wrong product object/symbol')
            sec = group[1]
            require(sec.split(b'$',1)[0] == (b'.rdata' if key=='product' else b'.text'), 'wrong product contribution')
            if key=='product':
                require(group[3]-addr == 20*count,'product table extent')
            record=(addr,group,label); require(found.setdefault(key,record)==record,'ambiguous product map symbol: '+key)
    require(set(found) == set(named.values()) | {'product_ctor'} and len({v[0] for v in found.values()}) == len(found),'missing/overlapping product symbols')
    return {key:(addr,group[3]) for key,(addr,group,_) in found.items()}


def branch(raw, pc):
    if raw[:1] == b'\xeb':
        return pc+2+int.from_bytes(raw[1:2],'little',signed=True)
    require(raw[:1] == b'\xe9','not a direct case tail')
    return pc+5+I32.unpack_from(raw,1)[0]


def abi_shapes(image, syms, sig, names):
    # RCX is the incoming MS-ABI structure-result pointer. Every positive arm
    # writes the *same* spilled result object then branches to its actual return.
    start,end = syms['sig']; head = bytes.fromhex('4883ec48 48894c2420 4889c8 4889442428 48894c2440 8954243c')
    require(image.read(start,len(head)) == head,'signature result pointer not from caller')
    tail = bytes.fromhex('488b442428 4883c448 c3'); exits = set(); result = []
    for i,addr in sorted(sig.items()):
        code = bytes(image.read(addr,35)); name = names[i]
        if name in ('string_length','string_compare'):
            require(code.startswith(bytes.fromhex('b918000000e8')),'formerly denied signature no longer rejected')
            result.append(None); continue
        m = re.match(rb'\x48\x8b\x44\x24\x20\xc7\x00(.{4})\xc6\x40\x04([\0\1])\xc6\x40\x05([\0\1])'
                     rb'\xc6\x40\x06([\0\1])\xc7\x40\x08(.{4})',code,re.S)
        require(m,'not an exact signature assignment: '+name)
        ret = branch(code[m.end():],addr+m.end()); exits.add(ret)
        require(start <= ret and ret+len(tail)<=end and image.read(ret,len(tail))==tail,'wrong ABI result return')
        shape = [int.from_bytes(v,'little') for v in m.groups()]
        if name in PRODUCTS:
            require(shape == [3,0,1,0,4],'wrong product ABI shape')
        else:
            result.append(shape)
    require(len(exits)==1,'signature arms do not share a return')
    return sha(json.dumps(result,separators=(',',':')).encode('ascii'))


# Complete, straight-line Clang/Win64 dense guest-PC switch selector. Relate the
# incoming PC in EDX and Client in RCX to *the exact native case*, not to an
# instruction sequence that merely happens to occur somewhere in the right band.
SWITCH_HEAD = re.compile(rb'(?:\x48\x83\xec(?P<f8>.)|\x48\x81\xec(?P<f32>.{4}))'
    rb'(?:\x48\x89\x4c\x24(?P<c8>.)|\x48\x89\x8c\x24(?P<c32>.{4}))'
    rb'(?:\x89\x54\x24(?P<p8>.)\x8b\x44\x24(?P=p8)|\x89\x94\x24(?P<p32>.{4})\x8b\x84\x24(?P=p32))'
    rb'\x05(?P<neg>.{4})\x89\xc1\x48\x89\x4c\x24(?P<index>.)'
    rb'(?:\x83\xe8(?P<b8>.)|\x2d(?P<b32>.{4}))'
    rb'\x0f\x87(?P<default>.{4})\x48\x8b\x4c\x24(?P=index)\x48\x8d\x05(?P<table>.{4})'
    rb'\x48\x63\x0c\x88\x48\x01\xc8\xff\xe0',re.S)


def selector_head(raw,start,end,lo,hi):
    head = SWITCH_HEAD.match(raw)
    require(head,'unrecognized native PC switch (held) at '+hex(lo))
    def number(a,b): return int.from_bytes(head[a] or head[b],'little',signed=True)
    frame = number('f8','f32'); client = number('c8','c32'); pc = number('p8','p32')
    index = int.from_bytes(head['index'],'little',signed=True); limit=number('b8','b32')
    fields = sorted(((client,client+8),(pc,pc+4),(index,index+8)))
    require(32<=fields[0][0] and fields[0][1]<=fields[1][0] and fields[1][1]<=fields[2][0] and fields[2][1]<=frame
            and I32.unpack(head['neg'])[0] == -lo and 0<limit<hi-lo,'wrong PC switch key/range/slots')
    default = start+head.end('default')+I32.unpack(head['default'])[0]
    table = start+head.end('table')+I32.unpack(head['table'])[0]
    require(start+head.end()<=default<end,'default leaves native function')
    return client,start+head.end(),table,4*(limit+1)


def native_selector(image, start, end, lo, hi):
    client,min_arm,table,n=selector_head(image.at('.text',start,min(end-start,100)),start,end,lo,hi)
    dest = [table+x for x, in I32.iter_unpack(image.at('.rdata',table,n))]
    require(all(min_arm<=x<end for x in dest),'native table leaves function')
    return client,dest,(table,table+n)


def check_arm(pc, lo, dest, client, address, code, ordinal):
    i=pc-lo
    require(0<=i<len(dest) and dest.count(dest[i])==1,'aliased/missing active product case')
    if ordinal is not None:
        load=b'\x48\x8b\x4c\x24'+bytes([client]) if client<128 else b'\x48\x8b\x8c\x24'+U32.pack(client)
        prefix=load+b'\xba'+U32.pack(pc)+b'\x41\xb8'+U32.pack(ordinal)
        require(code[:len(prefix)]==prefix and address==dest[i]+len(prefix),'detached Client/PC/ordinal arm')
    else:
        require(code[:5]==b'\xb9'+U32.pack(pc) and address==dest[i]+19,'detached stop case')
    require(i+5<len(dest) and dest[i+5]==address+5,'resume not at successor case boundary')


def arm_bindings(old, image, syms, blocks, starts, pairs, services, names, selected):
    results = {}; blocks_seen={}; spans=set()
    for pc in sorted(selected):
        lo,hi,owner,symbol = old.block_at(blocks,starts,pc); start,end = syms[symbol]
        require(start in image.unwind and image.unwind[start]<=end,'native owner extent/exception directory')
        end = image.unwind[start]
        if start not in blocks_seen:
            blocks_seen[start] = native_selector(image,start,end,lo,hi)
        client,dest,table = blocks_seen[start]; spans.update(((start,end),table))
        require(0<=pc-lo<len(dest),'selected key outside native switch')
        arm=dest[pc-lo]; address=int(pairs[hex(pc)],16)
        ordinal=names.index(services[pc][0]) if pc in services else None
        check_arm(pc,lo,dest,client,address,image.at('.text',arm,19),ordinal)
        results[hex(pc)]={'owner':hex(owner),'block':symbol.decode(),'native_case_rva':hex(arm),
                          'call_rva':hex(address),'resume_rva':hex(address+5),'pc_table_rva':hex(table[0])}
    return results,spans


def selectors(old, image, syms, va, names, has_product):
    # Read each physical ordinal table, not strings or an enum declaration alone.
    body = old.switch(image,syms,'body',len(names)); sig = old.switch(image,syms,'sig',len(names))
    local = bytes(image.read(va['local'],syms['local'][1]-va['local']))
    five = {'memory_copy','memory_set','allocate_new','allocate_array','release_new','release_array',
            'control_precision','floor_value',*old.TARGETS}
    if has_product:
        five.update(PRODUCTS)
    short = {names.index(n) for n in five}; old.width_gateway(local,va,short)
    def case(*group):
        start = body[names.index(group[0])]
        require({names[n] for n,addr in body.items() if addr == start} == set(group), 'merged/split service case')
        end = min((x for x in body.values() if x > start),default=syms['body'][1]); return start,bytes(image.read(start,end-start))
    def call(start,code,key):
        offsets = old.relative(code,start,b'\xe8',va[key]); require(len(offsets) == 1,'detached '+key); return offsets[0]
    call(va['body'],image.read(va['body'],syms['body'][1]-va['body']),'sig')
    start,rel = case('release_new','release_array')
    p,q,r = (call(start,rel,k) for k in ('permit','reject','release'))
    require(p < q < r and rel[p-3:p] == b'\x45\x31\xc9' and rel[p+5:p+8] == b'\xa8\x01\x75' and
            p+9+rel[p+8] == q+5 and rel[q-7:q-4] == b'\x48\x8d\x15' and
            image.data(start+q+I32.unpack_from(rel,q-4)[0],28) == b'unconfirmed storage release\0','release guard')
    start,crt = case('c_allocate','aligned_allocate'); args = crt[:call(start,crt,'crt_wrapper')]
    require(re.fullmatch(rb'\x48\x8b\x8c\x24.{4}\x44\x8b\x84\x24.{4}\x48\x8d\x94\x24.{4}',args,re.S) and
            rel[r-len(args):r] == args,'wrong Client/Frame/Service common forwarding')
    start,mut = case('mutex_create'); require(mut[:call(start,mut,'create')] == args[:8]+args[16:],'mutex forwarding')
    start,mat = case(*old.TARGETS); old_call=call(start,mat,'matrix_wrapper')
    require(mat[:old_call] == args,'matrix forwarding'); old_exit=branch(mat[old_call+5:],start+old_call+5)
    for n,words in [('mutex_create',3),('matrix_transpose',2),('matrix_translation',4),('matrix_scaling',4)]:
        old.signature(bytes(image.read(sig[names.index(n)],30)),words)
    if has_product:
        start,code = case(*PRODUCTS)
        at=call(start,code,'product_wrapper')
        require(code[:at] == args and branch(code[at+5:],start+at+5)==old_exit,'product dispatch forwarding/retirement')
        for n in PRODUCTS:
            old.signature(bytes(image.read(sig[names.index(n)],30)),3)
    def partition(sel):
        return [sorted(names[k] for k,v in sel.items() if v == sel[i] and names[k] not in PRODUCTS)
                for i in sorted(sel) if names[i] not in PRODUCTS]
    return dict(five_byte_ordinals=sorted(short), old_body_classes=partition(body),old_abi_classes=partition(sig),
                old_abi_shapes_sha256=abi_shapes(image,syms,sig,names),
                cases={n:hex(body[names.index(n)]) for n in (*old.TARGETS,*PRODUCTS) if n in names})


def consumer_edges(text,lo,syms):
    expected={'product_wrapper':'body','product_inner':'product_wrapper','product_ctor':'product_wrapper',
              'multiply':'product_inner','transform_normal':'product_inner'}
    targets={syms[k][0]:k for k in expected};require(len(targets)==len(expected),'aliased product entry')
    seen={}
    for m in re.finditer(rb'[\xe8\xe9]|\x0f[\x80-\x8f]',text):
        pos=m.end()
        if pos+4>len(text):continue
        k=targets.get(lo+pos+4+I32.unpack_from(text,pos)[0])
        if not k:continue
        at=lo+m.start(); a,b=syms[expected[k]]
        require(m[0]==b'\xe8' and a<=at and lo+pos+4<=b and k not in seen,'foreign/multiple product transfer: '+k)
        seen[k]=at
    require(seen.keys()==expected.keys(),'missing mapped product consumer')
    return seen


def consumers(old, image, syms, table):
    """A call merely present in a map or in a dead copy is not a binding."""
    lo,n = image.sections[b'.text'][:2]; text = image.read(lo,n)
    edges=consumer_edges(text,lo,syms)
    # A PE rdata hit alone is insufficient. The colocated array span must be the
    # exact one consumed by the reviewed, complete wrapper/constructor collars.
    va = {k:v[0] for k,v in syms.items()}
    require(image.data(va['product'], len(table)) == table,'wrong PE product PC/ordinal/deltas')
    old.wrapper(image,va,'product',len(table)//20)
    bounds = sorted([syms[k] for k in ('product','product_inner','product_ctor','product_wrapper')])
    require(all(x[1] <= y[0] for x,y in zip(bounds,bounds[1:])), 'overlapping product contributions')
    return {k:hex(at) for k,at in edges.items()}


def switches(t, active, root, gen, build, objects, map_bytes):
    base = sealed(root/W34/'approved.tsv',SWITCHES)
    require((gen/'switches.tsv').read_bytes() == base,'wrong switch arms')
    rows = list(csv.DictReader(io.StringIO(base.decode('ascii')),delimiter='\t'))
    evidence = t.active_cpp((gen/'program.cpp').read_text('ascii'),rows)
    t.active_cases(gen,evidence[0],evidence[3],rows)
    result = t.physical(active,io.StringIO(map_bytes.decode('utf8')),*evidence,
                        {k:v.decode('ascii') for k,v in objects.items()},build.resolve().as_posix())
    require(result['edges_sha'] == EDGE_PIN and len(result['calls']) == 2,'wrong linked switch/edge set')
    return result


def width_pairs(names,short,services,seen):
    ordinals={n:i for i,n in enumerate(names)}
    require(services.keys()==seen.keys(),'incomplete actual width evidence')
    packed=bytearray()
    for pc,(n,_) in sorted(services.items()):
        i=ordinals[n]; width=5 if i in short else 6
        require(width==seen[pc],'linked gateway width differs from active site')
        packed.extend(struct.pack('<III',pc,i,width))
    return packed


def link(old,root,gen,lift,build,program,services,held,names,tables,selected,is_switch,pins=None):
    objects,ninja = old.graph(gen,lift,build)
    graph=trusted(root,'_w35_reviewed_graph',GRAPH_AUDIT)
    files=graph.active_sources((gen/'sources.cmake').read_text('ascii'),(lift/'CMakeLists.txt').read_text('utf8'))
    require(graph.ninja_sources((build/'build.ninja').read_text('utf8'),files)=={'runtime':lift.as_posix()+'/',
            'generated':gen.as_posix()+'/'},'wrong active CMake/Ninja source graph')
    pe = (build/'skyrace-offline.exe').read_bytes(); raw = (build/'skyrace-offline.map').read_bytes()
    hashes = (sha(pe),sha(raw),ninja)
    require(pins is None or hashes == pins,'wrong predecessor PE/map/Ninja')
    image = old.Image(pe)
    syms = old.parse_map(raw,image,objects,True,len(tables['matrix'])//16)
    blocks,starts,edges = program
    va = old.tables(image,syms,blocks,edges,{k:v for k,v in tables.items() if k != 'product'})
    consumer_rvas={}
    if 'product' in tables:
        more = product_symbols(raw,objects,len(tables['product'])//20)
        require(not set(v[0] for v in syms.values()) & {v[0] for v in more.values()},'product/old symbol alias')
        syms.update(more); va.update({k:v[0] for k,v in more.items()})
        consumer_rvas=consumers(old,image,syms,tables['product'])
    t = trusted(root,'_w35_reviewed_switch',W34_AUDIT); active=t.Image(pe)
    checks = selectors(old,image,syms,va,names,'product' in tables)
    tracked = set(selected) | {pc for pc,(name,_) in services.items() if name in old.TARGETS}
    bound = old.calls(image,syms,va,blocks,starts,services,held,names,sorted(tracked))
    arm_records,spans=arm_bindings(old,active,syms,blocks,starts,bound['selected'],services,names,tracked)
    for k,data in tables.items():
        spans.add((va[k],va[k]+len(data)))
    spans.add((va['storage'],va['storage']+12000)); spans.add((va['edges'],va['edges']+len(edges)))
    active.immutable(list(spans))
    seen = {int(m[1],16):int(m[2]) for m in old.SERVICE.finditer((gen/'sites.tsv').read_bytes())}
    pairs=width_pairs(names,set(checks['five_byte_ordinals']),services,seen)
    require(bound['services'] == len(pairs)//12, 'width binding extent')
    result = bound | dict(pe_sha256=hashes[0], map_sha256=hashes[1], ninja_sha256=ninja, blocks=len(blocks),
        edges=len(edges)//old.EDGE.size, edges_sha256=sha(edges),pc_ordinal_width_sha256=sha(pairs),
        controls={k:{'rva':hex(va[k]),'bytes':len(v),'sha256':sha(v)} for k,v in tables.items()},
        selectors=checks,constructors_sha256=old.PAIRS,storage_sha256=old.STORAGE,native_arms=arm_records)
    if consumer_rvas:result['product_consumers']=consumer_rvas
    if is_switch:
        result['switch'] = switches(t,active,root,gen,build,objects,raw)
    return result


def verify(a):
    root = a.root.resolve(); gen = a.baseline.resolve(); lift = (a.lift or root/'tools/lift').resolve()
    require(lift == (root/'tools/lift').resolve(),'unexpected active lift root')
    key = next((k for k in BASES if gen == (root/k/'generated').resolve()),None)
    require(key is not None,'not a sealed predecessor path'); sites_pin,cat_pin,*pins = BASES[key]
    require((a.baseline_sha,a.baseline_catalog_sha) == (sites_pin,cat_pin),'cannot repin baseline')
    require(not a.build or a.post,'build supplied without post'); require(not a.post or a.build,'post requires build')
    old = trusted(root,'_w35_reviewed_matrix',W32_AUDIT)
    seal = old.decode(sealed(root/W32/'INDEX.json',W32_INDEX))
    cat,_ = old.catalog(gen,cat_pin); require(cat['files']['sites.tsv'] == sites_pin and cat['inputs']['client'] == CLIENT,'wrong input/site pin')
    is_switch = key == W34
    base_index = old.decode(sealed(root/W34/'INDEX.json',W34_INDEX)) if is_switch else seal
    require(base_index['link']['sha256'] == pins[0] and base_index['integrity']['build/skyrace-offline.map']==pins[1]
            and base_index['integrity']['generated/sites.tsv']==sites_pin
            and base_index['integrity']['generated/generated.json']==cat_pin,'predecessor INDEX link/catalog pins')
    require(cat['files'].get('switches.tsv') == (SWITCHES if is_switch else None),'wrong predecessor switch state')
    program = old.dispatch((gen/'program.cpp').read_bytes()); require(sha(program[2]) == EDGE_PIN,'wrong dispatch edges')
    names = old.enum(old.snapshot(root/W32,seal,'service.hpp'))
    tables,matrix_rows = previous(old,root,names)
    raw = sealed(a.approved,a.approved_sha); rules = selection(raw)
    code = guest_imports(sealed(root/'Storm Hawks Sky Race/dev/game/sho.exe',CLIENT))
    typed_sites(gen,code,rules,old)
    displacement = displacement_proofs(root,gen,old,program,code,rules)
    projected,before,after,held = old.project(gen,cat['files'],rules,*program[:2]); post_names = names+list(PRODUCTS)
    require(len(before)==1961 and len(held)==(59302 if is_switch else 59304),'predecessor controls')
    pre = link(old,root,gen,lift,gen.parent/'build',program,before,held,names,tables,rules,is_switch,tuple(pins))
    require(pre['pc_ordinal_sha256'] == OLD_PAIRS and pre['storage_member'] == '0x2820','predecessor service placements')
    estimated = b''.join(s.packed(post_names) for s in rules.values())
    report = dict(mode='preflight',authorized=False,baseline_sites=sites_pin,baseline_catalog=cat_pin,
                  approved_sha=sha(raw),projected={k:v for k,v in projected.items() if cat['files'][k]!=v},
                  product_table_sha256=sha(estimated),services=len(after),stops=len(held)-len(rules),baseline=pre,
                  local_definition_readback=displacement,
                  placements=[dict(pc=hex(s.pc),service=s.service,ordinal=post_names.index(s.service),width=5,
                              deltas=list(map(hex,[s.out,s.left,s.right]))) for s in rules.values()])
    if a.post:
        require(rules,'empty projection cannot activate product services')
        require(a.producer_sha==PRODUCER_SHA,'missing/wrong independent sealed product_calls.py digest')
        # Intersection of the independently screened W35 role, issuer, interval
        # and clobber evidence. Reordering, grafting a delta, or admitting a
        # dormant normal is not a postflight of this reviewed publication.
        cohort={0x50cd7f:('matrix_product',0x60,0x60,0xa0),0x50cd94:('matrix_product',0x60,0x60,0x120),
                0x5693a1:('matrix_product',0x50,0x50,0x90)}
        require(all(cohort.get(s.pc)==(s.service,s.out,s.left,s.right) for s in rules.values()),'outside W35 publication cohort')
        for name,pin in RUNTIME_PINS.items():
            require(sha((lift/name).read_bytes().replace(b'\r\n',b'\n'))==pin,'unreviewed active product boundary: '+name)
        post = a.post.resolve(); build = a.build.resolve(); catalog,post_pin = old.catalog(post)
        inputs = provenance(cat,catalog,root,raw,a.generator_sha,a.producer_sha)
        old.compare_files(catalog['files'],projected)
        expected = (json.dumps(dict(space=cat['space'],inputs=inputs,files=projected),indent=2,sort_keys=True)+'\n').encode('ascii')
        require((post/'generated.json').read_bytes()==expected,'noncanonical post catalog')
        require(old.enum((lift/'whole/service.hpp').read_bytes()) == post_names,'wrong active service enum')
        old.matrix_header((lift/'whole/matrix_sites.hpp').read_bytes(),names,matrix_rows)
        packed = rule_header((lift/'whole/product_sites.hpp').read_bytes(),rules,post_names)
        post_bound = link(old,root,post,lift,build,program,after,{k:v for k,v in held.items() if k not in rules},
                          post_names,tables | {'product':packed},rules,is_switch)
        for attr in ('old_body_classes','old_abi_classes','old_abi_shapes_sha256'):
            require(pre['selectors'][attr] == post_bound['selectors'][attr],'old service selector partition drift')
        require(pre['storage_member'] == post_bound['storage_member'],'storage guard member changed')
        report.update(mode='linked-postflight',post_catalog=post_pin,linked=post_bound,
                      generator_sha=a.generator_sha,producer_sha=a.producer_sha)
    return report


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root',type=Path,default=Path('.')); p.add_argument('--baseline',type=Path,required=True)
    p.add_argument('--baseline-sha',required=True); p.add_argument('--baseline-catalog-sha',required=True)
    p.add_argument('--approved',type=Path,required=True); p.add_argument('--approved-sha',required=True)
    p.add_argument('--post',type=Path); p.add_argument('--build',type=Path); p.add_argument('--lift',type=Path)
    p.add_argument('--generator-sha'); p.add_argument('--producer-sha')
    try:
        print(json.dumps(verify(p.parse_args()),sort_keys=True,indent=2))
    except (OSError,ValueError,TypeError,KeyError,IndexError,struct.error,OverflowError) as exc:
        p.error(str(exc))


if __name__ == '__main__':
    main()
