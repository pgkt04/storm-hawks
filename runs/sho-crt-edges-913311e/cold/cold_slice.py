"""Static PE-entry/CRT evidence slice. No guest, translated body, import or callback is run.

Graph vertices are *listing addresses*, not machine states. A returned edge below is an
obligation (normal completion), never a prediction. The only pruning is by explicit
byte/IR implications under named premises. Not a general instruction interpreter.
"""
import argparse
import csv
import gzip
import hashlib
import json
import re
import struct
import sys
from collections import deque
from dataclasses import dataclass
from pathlib import Path

IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
IR = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
OWNERS = 'c09f51c817ecc91df5a06f6199f1b19700f0ddcf1c6512be8c2cbde896ca868b'
INDEX = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
W9 = '6f6c986db0c7b4bdf11b35db8a252070791fe011e0a70ec79895a06b1ccffacd'
ENTRY, COOKIE, CRT, PROLOG = 0x694faa, 0x695766, 0x694ce9, 0x69557c
C_CALL, CPP_CALL, C1, C2 = 0x694d78, 0x694da1, 0x694ec8, 0x6958aa
LOCK, STATE = 0xa74b14, 0xa74b10
FATAL, CSLOT, CPPSLOT = 0x6955f8, 0x695734, 0x69572e
SELECTED = {ENTRY, COOKIE, CRT, PROLOG, C1, C2, FATAL, CSLOT, CPPSLOT}
K32, MS = 'KERNEL32.dll!', 'MSVCR80.dll!'
SERVICE = {K32+'GetSystemTimeAsFileTime':'system_filetime', K32+'GetCurrentProcessId':'process_id',
           K32+'GetCurrentThreadId':'thread_id', K32+'GetTickCount':'tick_count',
           K32+'QueryPerformanceCounter':'performance_counter', K32+'GetStartupInfoA':'startup_info',
           K32+'InterlockedCompareExchange':'interlocked_compare_exchange', MS+'__set_app_type':'set_app'}
PREMISES = {
    'cookie-fresh': 'At the security initializer load the file-backed default has not been replaced.',
    'lock-fresh': 'Private, non-reentrant startup; no intervening or concurrent write to the initially zero lock. TIB.Self/StackBase readable, intact and stack disjoint; atomic service obeys its checked guest contract.',
    'state-fresh': 'The separate initially zero startup-state word is still zero at BOTH reads. No intervening writer, alias, concurrent or reentrant initializer.',
    'header-view': 'The six site/address/width-specific immutable PE32 header views are supplied, not an arbitrarily mapped header page.',
}


class Rejected(ValueError):
    pass


def need(ok, why):
    if not ok:
        raise Rejected(why)


def pinned(path, digest):
    with path.open('rb') as f:
        need(hashlib.file_digest(f, 'sha256').hexdigest() == digest, 'digest: ' + path.name)


def tsv(path):
    with path.open(encoding='utf-8-sig', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')


def u32(b):
    return struct.unpack('<I', b)[0]


class PE:
    def __init__(self, b):
        self.b = b
        self.nt = nt = u32(b[60:64]); opt = nt + 24
        need(b[:2] == b'MZ' and b[nt:nt+6] == b'PE\0\0L\x01' and b[opt:opt+2] == b'\x0b\x01', 'i386 PE32')
        self.base = u32(b[opt+28:opt+32]); self.entry = self.base + u32(b[opt+16:opt+20])
        first = opt + struct.unpack_from('<H', b, nt+20)[0]
        self.sections = {}
        for k in range(first, first + 40*struct.unpack_from('<H', b, nt+6)[0], 40):
            name = b[k:k+8].rstrip(b'\0').decode('ascii')
            vs, rva, rs, fo = struct.unpack_from('<4I', b, k+8)
            self.sections[name] = (self.base+rva, vs, rs, fo, u32(b[k+36:k+40]))
        self.imports = {}
        directory, size = struct.unpack_from('<II', b, opt+104)
        for rva in range(directory, directory+size, 20):
            lookup, stamp, _, dll, iat = struct.unpack('<5I', self.raw(self.base+rva, 20))
            if not any((lookup, stamp, dll, iat)):
                break
            need(lookup and iat and not stamp, 'unbound imports required')
            j = 0
            module = self.string(dll)
            while name := u32(self.raw(self.base+lookup+j, 4)):
                slot = self.base+iat+j
                need(u32(self.raw(slot, 4)) == name and slot not in self.imports, 'IAT/ILT disagreement')
                self.imports[slot] = module+'!'+(self.string(name+2) if name < 2**31 else '#'+str(name&65535))
                j += 4

    def raw(self, va, n):
        for start, vs, rs, fo, _ in self.sections.values():
            d = va-start
            if 0 <= d and d+n <= min(vs, rs):
                return self.b[fo+d:fo+d+n]
        raise Rejected(f'not file-backed: {va:#x}/{n}')

    def string(self, rva):
        for start, vs, rs, fo, _ in self.sections.values():
            d = self.base+rva-start
            if 0 <= d < min(vs,rs):
                pos = fo+d
                end = self.b.find(b'\0',pos,fo+min(vs,rs))
                need(end >= pos, 'unterminated import string')
                return self.b[pos:end].decode('ascii')
        raise Rejected('import string outside file-backed sections')

    def zero_word(self, va):
        start, vs, rs, _, rights = self.sections['.data']
        need(va%4 == 0 and start+rs <= va and va+4 <= start+vs and rights & 0xe0000000 == 0xc0000000,
             f'not an aligned R/W virtual-only .data dword: {va:#x}')
        return {'va':hex(va), 'basis':'virtual zero-fill (no file bytes)', 'range':[hex(start+rs),hex(start+vs)], 'initial_value':0}


@dataclass(frozen=True)
class Row:
    owner: int
    raw: bytes
    form: str
    ops: list


@dataclass(frozen=True)
class Site:
    kind: str
    target: int | None
    reason: str


@dataclass
class Evidence:
    pe: PE
    rows: dict
    sites: dict
    services: dict
    cases: dict
    program_entry: int
    edges: set
    policy: dict
    headers: tuple
    data: dict
    digests: dict


def load(image, export, generated, policy, expected=None):
    listing = export/'indexed/sho.text.jsonl.gz'; index = listing.with_suffix('.gz.tsv')
    for path, sha in ((image,IMAGE),(listing,IR),(index,INDEX),(export/'functions.tsv',OWNERS),(policy,POLICY)):
        pinned(path, sha)
    m = json.loads((generated/'generated.json').read_bytes()); g = m['files']
    for key, sha in [('client',IMAGE),('functions',OWNERS),('listing',IR),('policy',POLICY)]:
        need(m['inputs'][key] == sha, 'generated/input: '+key)
    if expected is not None:
        need(expected == g['sites.tsv'], 'generation sites pin')
    files = ('sites.tsv','services.tsv','program.cpp','bands/00690000.cpp','image_data.json','observed_header_fields.hpp')
    for name in files:
        pinned(generated/name, g[name])
    pe = PE(image.read_bytes()); spans = []
    for row in tsv(export/'functions.tsv'):
        owner = int(row['entry_va'],16)
        if owner in SELECTED:
            spans += [(int(a,16),int(b,16),owner) for a,b in (s.split('-') for s in row['inclusive_ranges'].split(';'))]
    ix, = (r for r in tsv(index) if int(r['band_va'],16) == ENTRY & ~65535)
    with listing.open('rb') as f:
        f.seek(int(ix['file_offset'])); band = gzip.decompress(f.read(int(ix['compressed_bytes'])))
    rows = {}
    for line in band.splitlines():
        # The pinned JSONL member stores the integer VA as its first column.
        va = int(line[1:line.index(b',')]); span = next(((end,own) for start,end,own in spans if start<=va<=end), None)
        if span is None: continue
        v,n,form,ops = json.loads(line); end,own = span
        need(v == va and va not in rows and va+n-1 <= end, 'owner/IR extent')
        rows[va] = Row(own, pe.raw(va,n), form, ops)
    for a,b,_ in spans:
        while a <= b: a += len(rows[a].raw)
        need(a == b+1, 'untiled owner')
    sites = {}; wanted = {hex(v).encode():v for v in rows}
    with (generated/'sites.tsv').open('rb') as f:
        need(f.readline().rstrip().split(b'\t') == b'va size ops owner mnemonic kind target reason'.split(), 'sites schema')
        for line in f:
            if not line.startswith(b'0x69'): continue
            va = wanted.get(line.split(b'\t',1)[0]);
            if va is None: continue
            _,n,op,own,form,kind,target,why = line.decode().rstrip('\r\n').split('\t'); r = rows[va]
            need(va not in sites and (int(n),int(op),int(own,16),form)==(len(r.raw),len(r.ops),r.owner,r.form), f'site/IR: {va:#x}')
            sites[va] = Site(kind, int(target,16) if target else None, why)
    need(sites.keys() == rows.keys(), 'missing site')
    services = {}
    for r in tsv(generated/'services.tsv'):
        va = int(r['va'],16)
        if va in rows:
            need(va not in services, 'duplicate service'); services[va] = (r['service'],r['import'])
    # Cross-check statements for transfers and service calls, not arbitrary C++ or compiled effects.
    edges = set(); blocks = {}; entries = []
    with (generated/'program.cpp').open(encoding='ascii') as f:
        for line in f:
            if line.startswith('{0x69'):
                if '&' not in line: edges.add(line.strip()); continue
                m = re.fullmatch(r'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&(\w+)\},\s*',line)
                need(m is not None, 'program block syntax'); start,end,owner=map(lambda x:int(x,16),m.groups()[:3])
                if owner in SELECTED:
                    need(m[4] not in blocks and start<end, 'duplicate/empty program block'); blocks[m[4]]=start,end,owner
            elif line.startswith('static constinit const Program client{'):
                m = re.fullmatch(r'static constinit const Program client\{(0x[0-9a-f]+),blocks,edges\};\s*',line)
                need(m is not None,'generated program entry'); entries.append(int(m[1],16))
    program_entry,=entries
    cases = {}; band_text = (generated/files[3]).read_text('ascii')
    case = re.compile(r'^case (0x[\da-f]+):\n// guest \1 size=(\d+) ops=(\d+) kind=(\w+)\n([^\n]+)',re.M)
    fn = re.compile(r'^Transfer (\w+)\(\[\[maybe_unused\]\] Client& m,u32 pc\) \{\nswitch\(pc\) \{\n',re.M)
    definitions=list(fn.finditer(band_text))
    for i,h in enumerate(definitions):
        if h[1] not in blocks: continue
        start,end,owner=blocks[h[1]]; endpos=definitions[i+1].start() if i+1<len(definitions) else len(band_text)
        for match in case.finditer(band_text,h.end(),endpos):
            addr,n,op,kind,stmt=match.groups(); va=int(addr,16); r=rows[va]
            need(start<=va and va+len(r.raw)<=end and owner==r.owner and va not in cases and
                 (int(n),int(op),kind)==(len(r.raw),len(r.ops),sites[va].kind), f'bound case/IR: {addr}')
            cases[va]=stmt.split(' //',1)[0]
    need(cases.keys() == sites.keys(), 'missing bound case')
    pol = {int(r['primary_va'],16):(r['id'],r['if_presented']) for r in tsv(policy) if r['image']=='sho'}
    fields = (generated/'observed_header_fields.hpp').read_text('ascii')
    table = re.search(r'^inline constexpr HeaderField observed\[\] = \{\n(.*?)^\};$', fields, re.M|re.S)
    need(table is not None, 'missing header view table'); headers = []
    for line in table[1].splitlines():
        m = re.fullmatch(r'    \{(0x[0-9a-f]+)u, (0x[0-9a-f]+)u, (\d+)u, (0x[0-9a-f]+)u\},', line)
        need(m is not None, 'unreviewed header view entry'); headers.append(tuple(int(x,0) for x in m.groups()))
    return Evidence(pe,rows,sites,services,cases,program_entry,edges,pol,tuple(headers),json.loads((generated/'image_data.json').read_bytes()),
                    {'image':IMAGE,'listing':IR,'owners':OWNERS,'policy':POLICY,**{name:g[name] for name in files}})


def reg(off,n=4): return ['register',off,n]
def con(x,n=4): return ['const',x,n]
def ram(x): return ['ram',x,4]
MEM = ['space','ram',0]


def source_facts(e):
    """Cross-source premises for this client's evidence claims, *not* guest effects."""
    pe = e.pe; rows = e.rows
    def bytes_at(va, words):
        for word in words.split():
            need(rows[va].raw == bytes.fromhex(word), f'byte witness: {va:#x}')
            va += len(rows[va].raw)
    def copy(va,dst,src):
        need(rows[va].ops == [['COPY',dst,[src]]], f'typed COPY: {va:#x}')
    def push(va,src):
        ops = rows[va].ops; tmp = ops[0][1]
        need(tmp[0]=='unique' and tmp[2]==4 and ops == [['COPY',tmp,[src]],['INT_SUB',reg(16),[reg(16),con(4)]],
             ['STORE',None,[MEM,reg(16),tmp]]], f'PUSH: {va:#x}')
    def base_load(va,base,off,out):
        ops = rows[va].ops; ea,val = ops[0][1],ops[1][1]
        need(ea != val and all(t[0]=='unique' and t[2]==4 for t in (ea,val)) and ops == [
             ['INT_ADD',ea,[base,con(off)]],['LOAD',val,[MEM,ea]],['COPY',out,[val]]], f'base/field load: {va:#x}')
    def compare(va,left,right):
        ops = rows[va].ops; t = ops[0][1]; d = ops[3][1]
        need(ops[0]==['COPY',t,[right]] and ops[3]==['INT_SUB',d,[left,t]] and
             ops[5]==['INT_EQUAL',reg(518,1),[d,con(0)]] and sum(n==reg(518,1) for _,n,_ in ops)==1, f'comparison/ZF: {va:#x}')
    def test(va,r):
        ops = rows[va].ops; t = ops[2][1]
        need(ops[2]==['INT_AND',t,[r,r]] and ops[4]==['INT_EQUAL',reg(518,1),[t,con(0)]] and
             sum(n==reg(518,1) for _,n,_ in ops)==1, f'TEST/ZF: {va:#x}')
    def thunk(va,name):
        r = rows[va]; slot = u32(r.raw[2:]); need(r.raw[:2]==b'\xff\x25' and r.ops == [['BRANCHIND',None,[ram(slot)]]]
             and pe.imports[slot]==MS+name, f'thunk import: {va:#x}'); return hex(slot)
    need(pe.entry == e.program_entry == ENTRY and e.policy[ENTRY] == ('crt.entry','reached') and e.policy[CPP_CALL]==('crt.constructor_dispatch','unsupported'), 'entry or constructor policy')
    for va, edge in [(ENTRY,'{0x694faa,0x695766,0x694faf},'),(0x694cf0,'{0x694cf0,0x69557c,0x694cf5,FrameAction::open,88,0x6955c0,0x694ec2},'),
                     (C_CALL,'{0x694d78,0x695734,0x694d7d},')]:
        entries = {s for s in e.edges if s.startswith('{'+hex(va)+',') and '&' not in s}
        need(entries == ({edge} if e.sites[va].kind != 'stop' else set()), f'call/frame edge: {va:#x}')
    need(not any(s.startswith('{'+hex(CPP_CALL)+',') and '&' not in s for s in e.edges), 'constructor edge')
    bytes_at(ENTRY,'e8b7070000 e935fdffff'); bytes_at(0x694ce9,'6a58 6878f09e00 e887080000')
    bytes_at(0x69576c,'a18841a100 8365f800 8365fc00 53 57 bf4ee640bb 3bc7 bb0000ffff 740d'); bytes_at(0x6957e7,'89358841a100 f7d6 89358c41a100')
    cookie = u32(rows[0x69576c].raw[1:]); sentinel = u32(rows[0x69577b].raw[1:])
    copy(0x69576c,reg(0),ram(cookie)); copy(0x69577b,reg(28),con(sentinel)); compare(0x695780,reg(0),reg(28)); copy(0x695782,reg(12),con(0xffff0000))
    need(u32(pe.raw(cookie,4)) == sentinel, 'file default differs from compared value')
    z = [pe.zero_word(v) for v in (LOCK,STATE)]
    data = next(r for r in e.data['sections'] if r['name']=='.data'); start,vs,rs,_,_ = pe.sections['.data']
    need(e.data['image_sha256']==IMAGE and (int(data['va'],16),data['virtual_size'],data['initialized_bytes'],data['zero_fill_bytes'],data['rights'])
         == (start,vs,rs,vs-rs,'read_write'), 'generated data zero-fill')
    bytes_at(0x694d15,'64a118000000 8b7004 bf144ba700 6a00 56 57 ff1564408a00 85c0 7418 3bc6 7507')
    base_load(0x694d15,reg(272),24,reg(0)); base_load(0x694d1b,reg(0),4,reg(24)); copy(0x694d1e,reg(28),con(LOCK))
    for va,src in [(0x694d23,con(0)),(0x694d25,reg(24)),(0x694d26,reg(28))]: push(va,src)
    test(0x694d2d,reg(0)); compare(0x694d31,reg(0),reg(24))
    bytes_at(0x694d35,'33f6 46 8bde eb10'); bytes_at(0x694d49,'33f6 46 a1104ba700 3bc6 750a'); bytes_at(0x694d5f,'a1104ba700 85c0 7520 8935104ba700')
    for x in (0x694d35,0x694d49):
        need(['INT_XOR',reg(24),[reg(24),reg(24)]] in rows[x].ops and ['INT_ADD',reg(24),[reg(24),con(1)]] in rows[x+2].ops, 'ESI one producers')
    for x in (0x694d4c,0x694d5f): copy(x,reg(0),ram(STATE))
    compare(0x694d51,reg(0),reg(24)); test(0x694d64,reg(0)); copy(0x694d68,ram(STATE),reg(24))
    bytes_at(0x694d6e,'68e0688a00 68d4688a00 e8b7090000'); bytes_at(0x694d97,'68d0688a00 68484a8a00 e888090000')
    begin,end = (u32(rows[x].raw[1:]) for x in (0x694d73,0x694d6e)); push(0x694d73,con(begin)); push(0x694d6e,con(end))
    start,vs,rs,_,rights = pe.sections['.rdata']; need(start<=begin<end<=start+min(vs,rs) and rights&0xe0000000==0x40000000, 'table is not read only')
    slots = struct.unpack('<3I', pe.raw(begin,end-begin)); need(slots==(0,C1,C2) and all(rows[t].owner==t for t in slots if t), 'C-only slot order/entries')
    tls_rva,tls_size=struct.unpack_from('<II',pe.b,pe.nt+24+96+9*8)
    need(tls_size==24, 'TLS directory size'); tls=struct.unpack('<6I',pe.raw(pe.base+tls_rva,24)); tls_callbacks=tls[3]
    need(start<=tls_callbacks<=start+min(vs,rs)-4 and u32(pe.raw(tls_callbacks,4))==0,'nonempty or unproved PE TLS callback array')
    imports = {hex(C_CALL):thunk(CSLOT,'_initterm_e'), hex(CPP_CALL):thunk(CPPSLOT,'_initterm'), '0x694d57':thunk(FATAL,'_amsg_exit')}
    for stub in (CSLOT,CPPSLOT,FATAL):
        need(e.sites[stub].kind=='stop' and stub not in e.services and e.cases[stub] ==
             f'return stop({stub:#x},"JMP","{e.sites[stub].reason}");', f'no direct thunk admission: {stub:#x}')
    rets = []
    for cb in (C1,C2):
        ret, = [v for v,r in rows.items() if r.owner==cb and r.form=='RET']
        need(rows[ret].raw==b'\xc3' and rows[ret].ops[-1]==['RETURN',None,[reg(644)]], f'callback RET: {cb:#x}'); rets.append(hex(ret))
    bytes_at(0x694f28,'6a02 a3e0b0a600 ff151c458a00 6aff ff1574458a00'); push(0x694f28,con(2)); push(0x694f35,con(0xffffffff))
    # This later data-import site is inventory only, not another step/stop after a refused CALL.
    adjust=0x694f65; bytes_at(adjust,'a128458a00'); adjust_slot=u32(rows[adjust].raw[1:]); copy(adjust,reg(0),ram(adjust_slot))
    need(pe.imports[adjust_slot]==MS+'_adjust_fdiv','downstream import identity')
    nt=pe.nt; fields=[(C1,0,2),(0x694ed7,60,4),(0x694edc,nt,4),(0x694ee8,nt+24,2),(0x694f12,nt+0x74,4),(0x694f1d,nt+0xe8,4)]
    hdr = tuple((s,pe.base+o,w,int.from_bytes(pe.b[o:o+w],'little')) for s,o,w in fields)
    need(e.headers == hdr and tuple(v for _,_,_,v in hdr)==(0x5a4d,nt,0x4550,0x10b,16,0), 'six PE32 header fields')
    bytes_at(C1,'66813d000040004d5a 7404'); bytes_at(0x694ed7,'a13c004000 81b80000400050450000 75eb 0fb78818004000 81f90b010000 741b')
    bytes_at(0x694f12,'83b8740040000e 76b8'); bytes_at(0x694d3c,'68e8030000 ff15b8408a00'); bytes_at(0x694d55,'6a1f e89c080000')
    return {'zero_words':z,'security_file_word_matches_comparison':True,'security_result':'unknown; neither sampled nor computed',
            'atomic_arguments':['&'+hex(LOCK),'load32(load32(FS:0x18) + 4), the TIB StackBase','0'],
            'c_table':{'begin':hex(begin),'end_exclusive':hex(end),'slots':list(map(hex,slots)),'outer_resume':hex(C_CALL+len(rows[C_CALL].raw)),'callback_rets_not_reached':rets},
            'thunk_iat_slots':imports,'header_read_sites':[hex(s) for s,_,_,_ in hdr],
            'pe_tls':{'directory':hex(pe.base+tls_rva),'array':hex(tls_callbacks),'first_word':0,'scope':'No image-declared TLS callbacks; not a proof against loader or other writes.'},
            'downstream_inventory_only':{'va':hex(adjust),'form':rows[adjust].form,'import':pe.imports[adjust_slot],
                                         'kind':e.sites[adjust].kind,'reason':e.sites[adjust].reason}}


# These are implications of the byte/IR witnesses above, not branch hints supplied to guest code.
RULES = {
    0x695787: ('cookie-fresh',0x695796,'Loaded file default equals comparison operand; intervening MOV does not write ZF.'),
    0x694d2f: ('lock-fresh',0x694d49,'CompareExchange returns the old dword, not a BOOL and not StackBase. Old=0 makes TEST/JZ taken.'),
    0x694d53: ('state-fresh',0x694d5f,'Both incoming blocks define ESI=1. First state read=0 is not 1; JNZ skips _amsg_exit.'),
    0x694d66: ('state-fresh',0x694d68,'Second state read=0; TEST/JNZ falls through to the store of ESI before the C bounds.'),
    0x694ed1: ('header-view',0x694ed7,'Immutable DOS signature matches.'),
    0x694ee6: ('header-view',0x694ee8,'Signature at immutable e_lfanew matches.'),
    0x694ef5: ('header-view',0x694f12,'Immutable optional-header magic is PE32, not PE32+.'),
    0x694f19: ('header-view',0x694f1b,'Directory count is greater than 14.'),
}
HARD = {0x694d41:('import:'+K32+'Sleep',K32+'Sleep'), 0x694d57:('call-thunk',MS+'_amsg_exit'),
        CPP_CALL:('offline:crt.constructor_dispatch',MS+'_initterm'), 0x694f37:('import:'+MS+'_encode_pointer',MS+'_encode_pointer')}


def direct(va,r):
    b = r.raw; signed = lambda s: int.from_bytes(s,'little',signed=True)
    if b[:1] in (b'\xe8',b'\xe9') and len(b)==5 or b[:1]==b'\xeb' and len(b)==2:
        opcode = 'CALL' if b[0]==0xe8 else 'BRANCH'
    else:
        need(len(b)==2 and b[0] in (0x74,0x75,0x76), f'unknown direct transfer: {va:#x}'); opcode='CBRANCH'
    target = va+len(b)+signed(b[1:]); op,out,args=r.ops[-1]
    need(op==opcode and out is None and args[0]==ram(target), f'raw/IR transfer: {va:#x}')
    if opcode == 'CBRANCH':
        zf=reg(518,1); t=args[1]; decl = {0x74:('JZ',[]),0x75:('JNZ',[['BOOL_NEGATE',t,[zf]]]),
                                           0x76:('JBE',[['BOOL_OR',t,[reg(512,1),zf]]])}
        form,prefix=decl[b[0]]; need(form==r.form and r.ops[:-1]==prefix and (b[0]!=0x74 or t==zf), f'branch flags: {va:#x}')
    if opcode == 'CALL':
        need(r.ops[:-1]==[['INT_SUB',reg(16),[reg(16),con(4)]],['STORE',None,[MEM,reg(16),con(va+5)]]], f'call residue: {va:#x}')
    return target


def call_import(e,va):
    r=e.rows[va]
    if r.raw[:1]==b'\xe8':
        dest=direct(va,r); stub=e.rows[dest]; slot=u32(stub.raw[2:]);
        need(stub.raw[:2]==b'\xff\x25' and stub.ops==[['BRANCHIND',None,[ram(slot)]]], f'not a named import thunk: {va:#x}')
    else:
        need(r.raw[:2]==b'\xff\x15' and len(r.raw)==6, f'IAT call shape: {va:#x}'); slot=u32(r.raw[2:]); t=r.ops[0][1]
        need(t[0]=='unique' and t[2]==4 and r.ops==[['COPY',t,[ram(slot)]],['INT_SUB',reg(16),[reg(16),con(4)]],
             ['STORE',None,[MEM,reg(16),con(va+6)]],['CALLIND',None,[t]]], f'IAT call IR: {va:#x}')
    return e.pe.imports[slot]


def frontier(e, premises):
    # Finite static call graph: two ordinary direct calls, one admitted C-table transfer.
    # No simulated stack contents, values, services, flag changes, or callback returns.
    root=(ENTRY,()); queue=deque([root]); seen=set(); stops={}; services={}; pruned={}; branches={}; visited=set(); preds={}
    while queue:
        va,pending=queue.popleft()
        if (va,pending) in seen: continue
        seen.add((va,pending)); visited.add(va)
        r=e.rows[va]; s=e.sites[va]; stmt=e.cases[va]; resume=va+len(r.raw)
        def stop(kind,reason,imp=None):
            stops[(va,pending)]={'va':hex(va),'owner':hex(r.owner),'kind':kind,'reason':reason,
                                 'import':imp,'pending_resumes':[hex(a) for _,a in pending]}
        def edge(to,frames):
            node=(to,frames); preds.setdefault(node,set()).add((va,pending)); queue.append(node)
        def inside(to):
            need(to in e.rows and e.rows[to].owner==r.owner, f'nonlocal ordinary edge: {va:#x} -> {to:#x}')
            edge(to,pending)
        if s.kind=='stop':
            need(bool(s.reason) and stmt==f'return stop({va:#x},"{r.form}","{s.reason}");', f'stop statement: {va:#x}')
            imp=call_import(e,va) if r.form=='CALL' and (r.raw.startswith(b'\xff\x15') or va in HARD or va==C_CALL) else None
            if va in HARD: need((s.reason,imp)==HARD[va],f'hard import/policy boundary: {va:#x}')
            if s.reason.startswith('import:'): need(s.reason=='import:'+str(imp), f'stop import: {va:#x}')
            if r.raw.startswith(b'\xe8'): need(s.target==direct(va,r), f'stopped call target: {va:#x}')
            stop('policy-stop' if va==CPP_CALL else 'emitted-stop',s.reason,imp); continue
        need(va not in HARD and (va not in e.policy or e.policy[va][1]=='reached'), f'denial changed: {va:#x}')
        if va==0x694db2:
            stop('scope-exit','later CRT on a structural state-skip arm; not a completed initializer'); continue
        if va in (0x694eff,0x694f0a):
            stop('unproven-header-read','PE32+ arm lacks site-specific header view; no general header mapping assumed'); continue
        if s.kind=='service':
            imp=call_import(e,va); name=SERVICE.get(imp)
            need(s.target is None and not s.reason and name and e.services.get(va)==(name,imp) and stmt==f'local_call(m,{va:#x},Service::{name});', f'service binding: {va:#x}')
            services[va]=imp; inside(resume)
        elif s.kind=='native':
            need(va not in e.services and s.target is None and not s.reason and r.form not in ('CALL','RET') and not r.form.startswith('J')
                 and re.fullmatch(r'op_'+re.escape(r.form)+r'_[\da-f]{16}\(m,'+hex(va)+r'(?:,0x[0-9a-f]+u)*\);',stmt), f'non-native fallthrough: {va:#x}')
            inside(resume)
        elif s.kind in ('call','initializer'):
            target=direct(va,r); c=s.kind=='initializer'
            need(target==s.target and r.form=='CALL' and e.rows[target].owner==target and e.rows[resume].owner==r.owner
                 and stmt==f'return {"initialize_c" if c else "call"}(m,{r.owner:#x},{va:#x},{target:#x},{resume:#x});', f'call/source edge: {va:#x}')
            if c:
                need((va,target,resume)==(C_CALL,CSLOT,0x694d7d), 'not the reviewed C frame'); target=C1
            else:
                need((va,target) in ((ENTRY,COOKIE),(0x694cf0,PROLOG)), f'unreviewed call: {va:#x}')
            need(all(o!=target for o,_ in pending), 'cyclic call in slice'); edge(target,pending+((target,resume),))
        elif s.kind=='ret':
            need(r.owner in (COOKIE,PROLOG) and pending and pending[-1][0]==r.owner and r.raw==b'\xc3' and
                 r.ops==[['LOAD',reg(644),[MEM,reg(16)]],['INT_ADD',reg(16),[reg(16),con(4)]],['RETURN',None,[reg(644)]]] and
                 stmt==f'return ret(m,{va:#x},1,0);', f'no matched normal return: {va:#x}')
            edge(pending[-1][1],pending[:-1])
        elif s.kind=='branch':
            target=direct(va,r); need(s.target==target and not s.reason, f'branch ledger target: {va:#x}')
            owner=e.rows[target].owner; need(owner==r.owner or (va,target)==(0x694faf,CRT), f'unreviewed cross-owner jump: {va:#x}')
            need(re.fullmatch(fr'return branch\({owner:#x},{target:#x},{resume:#x},op_{r.form}_[\da-f]{{16}}\(m,{va:#x}\)\);',stmt), f'branch statement: {va:#x}')
            arms=(target,) if r.form=='JMP' else (target,resume)
            if len(arms)==2: branches[va]=list(map(hex,arms))
            if va in RULES:
                name,keep,why=RULES[va]; need(len(arms)==2 and keep in arms, f'branch implication: {va:#x}')
                if name in premises:
                    pruned[va]={'premise':name,'kept':hex(keep),'excluded':hex(next(a for a in arms if a!=keep)),'why':why}; arms=(keep,)
            for dest in arms: edge(dest,pending)
        else:
            raise Rejected(f'unreviewed site kind at {va:#x}: {s.kind}')
    # Which gates dominate each frontier vertex? A site being present on *some* structural
    # branch is not enough. Use intersection over all predecessors, projecting onto just
    # import/call/frame gates. This is ordinary finite graph analysis, not path execution.
    tracked=sorted(({ENTRY,COOKIE,0x6957f9,0x694cf0,0x6955c0,0x694d68,C_CALL,C1}|services.keys()) & visited)
    bits={pc:1<<i for i,pc in enumerate(tracked)}; all_bits=(1<<len(bits))-1
    common={n:all_bits for n in seen}; common[root]=bits.get(ENTRY,0); changed=True
    while changed:
        changed=False
        for node,parents in preds.items():
            if node==root: continue
            value=all_bits
            for parent in parents: value &= common[parent]
            value |= bits.get(node[0],0)
            if value!=common[node]: common[node]=value; changed=True
    for node,sink in stops.items():
        sink['required_prior_sites']=list(map(hex,(pc for pc in tracked if pc!=node[0] and common[node]&bits[pc])))
    return {'premises':sorted(premises),'states':len(seen),'services_if_their_guards_pass':{hex(k):v for k,v in services.items()},
            'pruned':{hex(k):v for k,v in pruned.items()},'unpruned_branches':{hex(k):v for k,v in branches.items() if k not in pruned},
            'frontier':[stops[key] for key in sorted(stops)],'entered_first_callback_in_graph':C1 in visited,'entered_second_callback_in_graph':C2 in visited}


def analyze(e):
    facts=source_facts(e)
    need(set(e.services)=={v for v,s in e.sites.items() if s.kind=='service'}, 'service ledger/site disagreement')
    # Denials stay binding even if the new generation has an earlier stop and never visits them.
    for va,(why,name) in HARD.items():
        s=e.sites[va]; need(s.kind=='stop' and s.reason==why and call_import(e,va)==name and va not in e.services and
                            e.cases[va]==f'return stop({va:#x},"CALL","{why}");', f'hard denial: {va:#x}')
    return {'scope':'Static instruction-start edges on a bounded PE-entry prefix, not execution, functional correctness or permission. Scope exits are not stops in the guest.',
            'digests':e.digests,'facts':facts,'premises':PREMISES,
            'normal_edge_obligations':['Graph transfer checks do not establish the semantics of every generated native operation or an executable build. Correct lowering, budget, register/flag availability, mapping, stack and TIB guards are required.',
                'Security initializer must be called and return normally through its own matched frame. Filetime, process ID, thread ID, tick and counter inputs and output buffers can fail earlier. No sample or derived value is supplied. Post-input branches remain unknown.',
                'SEH opener must pass its typed frame contract. GetStartupInfoA needs its full writable frame-local output buffer. No exception transfer is assumed.',
                'Every import labelled service still requires its ABI, arguments, guest memory, return-slot, service policy and result contracts. No service is executed here.',
                'C-only table requires exact caller, owned return slot, depth, guest words, bounds and held frame. No callback RET is assumed; no C++ callback edge is added.'],
            'structural':frontier(e,set()),'conditional_cold':frontier(e,set(PREMISES)),
            'limits':'Neither profile estimates the first runtime fault. Scope ends at denied imports/policy, unproved reads, or departure from the reviewed prefix. No code after an unresolved import is followed.'}


def arguments():
    p=argparse.ArgumentParser(description=__doc__); p.add_argument('--repo',type=Path,default=Path('.'))
    p.add_argument('--generated',type=Path,required=True,help='complete generation to inspect; never regenerated')
    p.add_argument('--export',type=Path,help='confirmed method export; defaults under --repo'); p.add_argument('--image',type=Path)
    p.add_argument('--policy',type=Path,help='immutable offline checkpoints TSV'); p.add_argument('--expect-sites-sha256',help='optional independently supplied generation identity')
    return p.parse_args()


def from_args(a):
    return load(a.image or a.repo/'Storm Hawks Sky Race/dev/game/sho.exe',a.export or a.repo/'runs/sho-methods-913311e/approved/export',a.generated,
                a.policy or a.repo/'tools/offline/checkpoints.tsv',a.expect_sites_sha256)


if __name__=='__main__':
    try:
        print(json.dumps(analyze(from_args(arguments())),indent=2))
    except (ValueError, KeyError, IndexError, StopIteration, OSError, struct.error) as err:
        sys.exit('evidence rejected: '+str(err))
