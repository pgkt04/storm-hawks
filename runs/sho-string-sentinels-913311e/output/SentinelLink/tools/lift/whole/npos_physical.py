"""W38 static host-PE linkage verifier; does not load or execute either image.

The approval is a separately pinned *selection*, not evidence for a new rule.
Physical proofs start at program()->blocks and the actual block's PC selector.
Unknown compiler forms fail closed. No disassembler or generator import.
"""
import argparse
from bisect import bisect_right
from collections import Counter
from dataclasses import dataclass
import hashlib
import json
from pathlib import Path
import re
import struct


def require(ok, message):
    if not ok:
        raise ValueError(message)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def pinned(path, digest):
    require(re.fullmatch('[a-f0-9]{64}', digest), f'invalid pin: {path}')
    data = path.read_bytes()
    require(sha(data) == digest, f'seal mismatch: {path}')
    return data


def signed(b):
    return int.from_bytes(b, 'little', signed=True)


def word(n):
    return struct.pack('<I', n)


class Image:
    def __init__(self, data):
        self.raw = data
        head, = struct.unpack_from('<I', data, 60)
        sig, arch, n, opt_size = struct.unpack_from('<4sHH12xH', data, head)
        opt = head + 24
        require(data[:2] == b'MZ' and sig == b'PE\0\0' and arch == 0x8664 and
                struct.unpack_from('<H', data, opt)[0] == 0x20b and opt_size >= 240,
                'not an x64 PE32+ file')
        self.base, = struct.unpack_from('<Q', data, opt + 24)
        self.sections = {}
        for i in range(n):
            name, virt, lo, size, pos, flags = struct.unpack_from('<8sIIII12xI', data, opt+opt_size+40*i)
            name = name.rstrip(b'\0'); hi = lo + min(virt, size)
            require(name not in self.sections and pos+size <= len(data) and
                    all(hi <= a or lo >= a+v for a,v,_,_ in self.sections.values()) and
                    all(pos+size <= r or pos >= r+s or not s or not size for _,_,r,s in self.sections.values()) and
                    bool(flags & 0x20000000) == (name == b'.text'), 'ambiguous section mapping')
            if name in (b'.text',b'.rdata',b'.pdata'):
                require(flags & 0xc0000000 == 0x40000000, 'non-readonly code/table')
            self.sections[name] = lo,min(size,virt),pos,size
        p, s = struct.unpack_from('<II', data, opt+112+3*8)
        self.windows = {}; last = self.sections[b'.text'][0]
        for lo, hi, _ in struct.iter_unpack('<III', self.data(p,s,b'.pdata')):
            require(last <= lo < hi, 'invalid unwind extents')
            self.offset(lo,hi-lo,b'.text'); self.windows[lo] = hi; last = hi

    def offset(self, rva, size, section):
        lo, extent, pos, _ = self.sections[section]
        require(size >= 0 and lo <= rva <= rva+size <= lo+extent, f'unbacked {section!r} RVA {rva:#x}+{size}')
        return rva-lo+pos

    def data(self, rva, size, section):
        pos = self.offset(rva,size,section)
        return self.raw[pos:pos+size]

    def body(self, address):
        return self.data(address,self.windows[address]-address,b'.text')

    def text(self, at, size):
        return self.data(at,size,b'.text')

    def cstring(self, at, expected):
        require(self.data(at,len(expected)+1,b'.rdata') == expected+b'\0', 'wrong bound text literal')


@dataclass(frozen=True)
class Site:
    pc: int
    owner: int
    resume: int
    slot: int
    reg: int
    reason: bytes
    next_op: tuple | None


SLOTS = {ty: (0x8a434c if ty==b'D' else 0x8a4258) for ty in (b'D', b'_W')}
REASONS = {b'import-value:MSVCP80.dll!?npos@?$basic_string@'+t+b'U?$char_traits@'+t+b'@std@@V?$allocator@'+t+b'@2@@std@@2IB': slot for t,slot in SLOTS.items()}
SITE = re.compile(rb'(?m)^(0x[0-9a-f]+)\t(5|6)\t1\t(0x[0-9a-f]+)?\tMOV\tstop\t\t(import-value:MSVCP80\.dll!\?npos@[^\r\n]+)$')
COPY = re.compile(rb'\[\["COPY",\["register",(0|4|8),4\],\[\["ram",([0-9]+),4\]\]\]\]')
BLOCK = re.compile(rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&((?:fn|part|orphan)_[a-f0-9]{8})\},$', re.M)
BR = struct.Struct('<III4xQ'); W36 = 'sho-sync-roots-913311e'; W37 = 'sho-thread-values-913311e'
W36_I = '56a1fa3836a4275a179de95297c1cb134abccd3dd10f1337778c2e5e0c9c9c70'
W37_I = '1309cc1515235ba174efa8a04098c1d3d73418b48c172e5661a59743cfaf034f'
STOP = b'whole::stop(unsigned int, char const*, char const*)'
LOAD = b'whole::load_npos_cell(whole::Client&, unsigned int)'
FIND = b'whole::npos_guest::find(unsigned int)'
RULES = b'whole::npos_guest::rules'
PSIG = b'(whole::Client&, unsigned int)'


def census(baseline, catalog, sites):
    candidates = {}; groups = {}
    for m in SITE.finditer(sites):
        pc, size, owner, reason = int(m[1],16),int(m[2]),int(m[3] or b'0',16),m[4]
        groups.setdefault(f'bands/{pc & ~65535:08x}.cpp', []).append((pc,size,owner,reason))
    for band, rows in groups.items():
        text = pinned(baseline/band,catalog['files'][band])
        for pc,size,owner,reason in rows:
            a = f'case {pc:#x}:\n// guest {pc:#x} size={size} ops=1 kind=stop\nreturn stop({pc:#x},"MOV","'.encode()+reason+b'"); // '
            require(text.count(a)==1 and reason in REASONS, 'unbound original site/source')
            p = text.index(a)+len(a); m = COPY.fullmatch(text[p:text.index(b'\n',p)])
            slot = REASONS[reason]
            require(m and int(m[2])==slot and pc not in candidates, 'incorrect original COPY')
            resume=pc+size
            after=text.index(b'\n',p)+1
            key=f'case {resume:#x}:\n// guest {resume:#x} size='.encode()
            require(text.startswith(key,after),'missing original resume arm')
            step=text.index(b'\n',after+len(key))+1
            nxt=re.fullmatch(rb'(op_[A-Z0-9]+_[0-9a-f]{16})\(m,(0x[0-9a-f]+)((?:,0x[0-9a-f]+u)*)\);',text[step:text.index(b'\n',step)])
            require(nxt and int(nxt[2],16)==resume or (not nxt and pc==0x813413), 'unsupported original resume')
            op=(nxt[1],tuple(int(x[:-1],16) for x in nxt[3].split(b',')[1:])) if nxt else None
            candidates[pc] = Site(pc,owner,resume,slot,int(m[1]),reason,op)
    require(Counter(x.slot for x in candidates.values()) == {0x8a434c:76,0x8a4258:8} and
            len({x.owner for x in candidates.values()})==49, 'incomplete original census')
    return candidates


def selection(raw, candidates):
    lines = raw.splitlines(keepends=True)
    require(lines[:1] == [b'pc\towner\tresume\tslot\treg\n'], 'invalid approval header')
    by_line = {('\t'.join(map(hex,(s.pc,s.owner,s.resume,s.slot,s.reg)))+'\n').encode():s.pc for s in candidates.values() if s.owner}
    require(all(k in by_line for k in lines[1:]),'approval differs from original tuple')
    pcs = [by_line[k] for k in lines[1:]]
    require(pcs==sorted(set(pcs)) and set(pcs)<={0x401751,0x4017c1,0x401821,0x8974b0}, 'duplicate, unordered or uncorroborated approval')
    return set(pcs)


SYMBOL = re.compile(rb'(?m)^([0-9a-fA-F]{8}) 00000000 +0 +([^\r\n]+)\r?$')


def symbols(linkmap, wanted):
    seen = {}
    for m in SYMBOL.finditer(linkmap):
        name = m[2]
        if name in wanted:
            at = int(m[1],16)
            require(seen.setdefault(name,at)==at,'ambiguous symbol '+repr(name))
    require(set(seen)==wanted, 'missing symbols: '+repr(wanted-set(seen)))
    require(len(seen)==len(set(seen.values())), 'aliased required symbols')
    return seen


def block_index(program, candidates):
    rows = [(int(m[1],16),int(m[2],16),int(m[3],16),b'whole::'+m[4]+PSIG) for m in BLOCK.finditer(program)]
    require(len(rows)==45790 and all(lo<hi and (i==0 or rows[i-1][1]<=lo) for i,(lo,hi,_,_) in enumerate(rows)), 'invalid program block inventory')
    starts = [r[0] for r in rows]; lookup = {}
    for s in candidates.values():
        i = bisect_right(starts,s.pc)-1; lo,hi,owner,name = rows[i]
        require(lo<=s.pc<s.resume<=hi and owner==s.owner, 'original dispatch owner/edge changed')
        lookup[s.pc] = (i,lo,hi,owner,name)
    return rows,lookup


# Win64 -O0 emitted tables: from incoming PC and Client spills, never an
# unanchored LEA/stop scan. Both long and short stack frames occur.
SWITCH = re.compile(rb'(?:\x48\x83\xec(?P<s8>.)|\x48\x81\xec(?P<s32>.{4}))'
    rb'(?:\x48\x89\x4c\x24(?P<c8>.)|\x48\x89\x8c\x24(?P<c32>.{4}))'
    rb'(?:\x89\x54\x24(?P<p8>.)\x8b\x44\x24(?P=p8)|\x89\x94\x24(?P<p32>.{4})\x8b\x84\x24(?P=p32))'
    rb'\x05(?P<neg>.{4})\x89\xc1\x48\x89\x4c\x24(?P<idx>.)'
    rb'(?:\x83\xe8(?P<b8>.)|\x2d(?P<b32>.{4}))'
    rb'(?:\x0f\x87(?P<d32>.{4})|\x77(?P<d8>.))\x48\x8b\x4c\x24(?P=idx)'
    rb'\x48\x8d\x05(?P<table>.{4})\x48\x63\x0c\x88\x48\x01\xc8\xff\xe0',re.S)


@dataclass(frozen=True)
class Dispatch:
    origin: int
    end: int
    cases: tuple
    default: int
    client: bytes
    pc_reload: bytes

    def key(self, pc):
        k=pc-self.origin
        require(0<=k<len(self.cases), f'key outside active selector: {pc:#x}')
        return self.cases[k]

    def interior(self, start,end,allowed):
        require(start<end<=self.end and not start<=self.default<end and
                all(not start<=a<end or allowed.get(i+self.origin)==a for i,a in enumerate(self.cases)) and
                all(self.key(k)==v for k,v in allowed.items()), 'foreign PC/default enters checked arm')


def frame_slots(stack,*slots):
    size=signed(stack); occupied=[]
    for displacement,width in slots:
        lo=signed(displacement); hi=lo+width
        require(0x20<=lo<hi<=size and all(hi<=a or lo>=b for a,b in occupied), 'invalid/overlapping incoming selector spills')
        occupied.append((lo,hi))


def dispatch(pe,start,lo,hi):
    end=pe.windows[start]; code=pe.text(start,min(100,end-start)); m=SWITCH.match(code)
    if m is None:
        return short_dispatch(pe,start,lo,hi,code)
    frame_slots(m['s8'] or m['s32'],(m['c8'] or m['c32'],8),(m['p8'] or m['p32'],4),(m['idx'],8))
    require(-signed(m['neg'])==lo, 'stale dispatch origin')
    bound = signed(m['b8'] or m['b32']); d = 'd32' if m['d32'] else 'd8'
    default=start+m.end(d)+signed(m[d]); table=start+m.end('table')+signed(m['table'])
    require(0<=bound<hi-lo and bound<0x10000, 'unbounded native selector')
    cases=tuple(table+x for x, in struct.iter_unpack('<i',pe.data(table,4*(1+bound),b'.rdata')))
    require(all(start+m.end()<=a<end for a in (*cases,default)), 'foreign switch target')
    client=(b'\x48\x8b\x4c\x24'+m['c8']) if m['c8'] else (b'\x48\x8b\x8c\x24'+m['c32'])
    reload=(b'\x8b\x4c\x24'+m['p8']) if m['p8'] else (b'\x8b\x8c\x24'+m['p32'])
    return Dispatch(lo,end,cases,default,client,reload)


# Three-key compare chain in the dormant byte alias block (no table).
SHORT = re.compile(rb'\x48\x83\xec(?P<stack>.)\x48\x89\x4c\x24(?P<c>.)\x89\x54\x24(?P<p>.)\x8b\x44\x24(?P=p)\x89\x44\x24(?P<x>.)'
    rb'\x2d(?P<a>.{4})\x74(?P<da>.)\xeb\x00\x8b\x44\x24(?P=x)\x2d(?P<b>.{4})\x74(?P<db>.)\xeb\x00'
    rb'\x8b\x44\x24(?P=x)\x2d(?P<f>.{4})\x74(?P<df>.)\xeb(?P<dd>.)',re.S)


def short_dispatch(pe,start,lo,hi,code):
    m=SHORT.match(code)
    require(m,'unrecognized host PC switch at '+hex(lo))
    frame_slots(m['stack'],(m['c'],8),(m['p'],4),(m['x'],4))
    keys={int.from_bytes(m[k],'little'):start+m.end('d'+k)+signed(m['d'+k]) for k in ('a','b','f')}
    default=start+m.end('dd')+signed(m['dd']); end=pe.windows[start]
    require(len(keys)==3 and min(keys)==lo and max(keys)<hi and hi-lo<128 and
            all(start+m.end()<=a<end for a in (*keys.values(),default)), 'invalid short selector')
    return Dispatch(lo,end,tuple(keys.get(i,default) for i in range(lo,hi)),default,b'\x48\x8b\x4c\x24'+m['c'],b'\x8b\x4c\x24'+m['p'])


def call(pe, at, expected):
    code=pe.text(at,5)
    require(code[:1]==b'\xe8' and at+5+signed(code[1:])==expected, f'incorrect direct transfer at {at:#x}')


def stop(pe, at, end, pc_load, mnemonic, reason, target):
    n=len(pc_load)
    require(at+n+19<=end, 'truncated stop setup')
    code=pe.text(at,n+19)
    require(code[:n]==pc_load and code[n:n+3]==b'\x48\x8d\x15' and code[n+7:n+10]==b'\x4c\x8d\x05', 'incorrect stop arguments')
    pe.cstring(at+n+7+signed(code[n+3:n+7]),mnemonic)
    pe.cstring(at+n+14+signed(code[n+10:n+14]),reason)
    call(pe,at+n+14,target)
    return at+n+19


def load(pe, at, pc, selector, target):
    setup = selector.client+b'\xba'+word(pc)
    require(at+len(setup)+5<=selector.end and pe.text(at,len(setup))==setup, 'wrong selected Client/pc at arm')
    branch=at+len(setup); call(pe,branch,target)
    return branch


FIND_LAST = b'import:MSVCP80.dll!?find_last_of@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEIPBDI@Z'
BARRIERS = {0x40176e:FIND_LAST,0x4017de:FIND_LAST,0x40183d:FIND_LAST,0x694da1:b'offline:crt.constructor_dispatch',
            0x8974da:b'import:MSVCP80.dll!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z'}
ALIASES = {0x8974b7:(b'op_MOV_e28d5275cc42dd1f',(0xa67b80,)), 0x8974c0:(b'op_MOV_b31466ad34288e22',(0xa67b80,)),
           0x8974c5:(b'op_MOV_6da4150e86d371b8',(0xa67b84,)),0x8974f0:(b'op_MOV_c2a7f527a5a3cda2',(0xa67b80,)),
           0x8974f5:(b'op_MOV_89ffe8f6a817ff77',(0xa11698,))}


def opname(op):
    name,args=op
    return b'whole::'+name+b'(whole::Client&, unsigned int'+b', unsigned long long'*len(args)+b')'


def operation(pe,sel,pc,op,sym):
    a=sel.key(pc); _,args=op
    prefix=sel.client+b'\xba'+word(pc)
    if args== (0,255,1):
        prefix+=bytes.fromhex('31 c0 41 89 c0 41 b9 ff 00 00 00 48 c7 44 24 20 01 00 00 00')
    else:
        require(len(args)<=1 and all(args),'unknown original argument convention')
        if args: prefix+=b'\x41\xb8'+word(args[0])
    require(pe.text(a,len(prefix))==prefix, f'changed continuation arguments {pc:#x}')
    call(pe,a+len(prefix),sym[opname(op)])
    end=a+len(prefix)+5; sel.interior(a,end,{pc:a}); return end


def original_keys(sites,lo,hi):
    marker=f'\n{lo:#x}\t'.encode();at=sites.index(marker)+1; keys=[]
    while at<len(sites):
        end=sites.index(b'\t',at);pc=int(sites[at:end],16)
        if pc>=hi: break
        keys.append(pc); at=sites.index(b'\n',end)+1
    return keys


def domain(sel,keys):
    # A hole redirected to an *earlier* ordinary arm might fall through to the
    # new helper. Check every legal key and every hole, not just direct edges
    # into that helper's body. Save exact layout order for post comparison.
    labels=[(sel.origin+i,a) for i,a in enumerate(sel.cases) if a!=sel.default]
    require(keys==[p for p,a in labels] and len(labels)==len({a for p,a in labels}), 'aliased case or changed allowed/default key domain')
    return sha(b''.join(word(p) for p,a in sorted(labels,key=lambda item:item[1])))


def physical(pe, linkmap, program, sites, candidates, approved):
    rows,lookup=block_index(program,candidates)
    starts=[r[0] for r in rows]
    app_prefix={0x401750,0x4017c0,0x401820}
    push=(b'op_PUSH_8c8b9ac7ec8fb54c',(4,))
    for pc in BARRIERS.keys()|ALIASES.keys()|{0x694de2}|app_prefix:
        i=bisect_right(starts,pc)-1; lo,hi,owner,name=rows[i]
        require(lo<=pc<hi and owner,'unowned witness')
        lookup[pc]=(i,lo,hi,owner,name)
    want={b'whole::program()',b'whole::client',b'whole::blocks',b'whole::edges',STOP,*(row[3] for row in rows),
          *(opname(s.next_op) for s in candidates.values() if s.next_op),*(opname(op) for op in ALIASES.values()),
          b'whole::load_command_cell'+PSIG,opname((b'op_MOV_6e0802417e702389',())),opname(push)}
    if approved: want.update((FIND,LOAD,RULES))
    sym=symbols(linkmap,want)
    prog,client,blocks,edges=[sym[b'whole::'+x] for x in (b'program()',b'client',b'blocks',b'edges')]
    require(pe.text(prog,8)==b'\x48\x8d\x05'+struct.pack('<i',client-prog-7)+b'\xc3' and
            struct.unpack('<I4xQQQQ',pe.data(client,40,b'.rdata'))==(0x694faa,pe.base+blocks,len(rows),pe.base+edges,61385), 'inactive program or dispatch span')
    # Reject an unrelated/earlier row borrowing an approved interval/entry,
    # not just a redirect at the row selected by the expected guest PC.
    mapped=BR.iter_unpack(pe.data(blocks,len(rows)*BR.size,b'.rdata'))
    for actual,(lo,hi,owner,symbol) in zip(mapped,rows,strict=True):
        require(actual==(lo,hi,owner,pe.base+sym[symbol]),'redirected physical dispatch row')
    parsed={}; calls={}; report=[]; domains={}
    def selector(pc):
        i,lo,hi,owner,name=lookup[pc]; host=sym[name]
        if host not in parsed:
            sel=dispatch(pe,host,lo,hi)
            domains[lo]=domain(sel,original_keys(sites,lo,hi))
            stop(pe,sel.default,sel.end,sel.pc_reload,b'dispatch',b'unaligned instruction',sym[STOP])
            parsed[host]=sel
        return host,parsed[host]
    for pc,s in sorted(candidates.items()):
        host,sel=selector(pc); arm=sel.key(pc)
        if s.next_op: operation(pe,sel,s.resume,s.next_op,sym)
        if pc in approved:
            branch=load(pe,arm,pc,sel,sym[LOAD]); resume=branch+5
            require(s.next_op and sel.key(s.resume)==resume,'resume is not the next original native case')
            sel.interior(arm,resume,{pc:arm}); calls[pc]=branch
        else:
            end=stop(pe,arm,sel.end,b'\xb9'+word(pc),b'MOV',s.reason,sym[STOP]); sel.interior(arm,end,{pc:arm})
        report.append({'pc':hex(pc),'arm_rva':hex(arm),'block_rva':hex(host),'default_rva':hex(sel.default),'action':'load' if pc in approved else 'stop'})
    for pc,reason in BARRIERS.items():
        host,sel=selector(pc); arm=sel.key(pc)
        end=stop(pe,arm,sel.end,b'\xb9'+word(pc),b'CALL',reason,sym[STOP]); sel.interior(arm,end,{pc:arm})
    for pc,op in ALIASES.items():
        _,sel=selector(pc); end=operation(pe,sel,pc,op,sym)
        require(end==sel.key(pc+(6 if pc==0x8974b7 else 5)),'startup alias fallthrough drift')
    # The only earlier data class must remain a separate, live helper and its
    # own original resume/LOAD, not a new npos rule or a dead symbol.
    _,cmd=selector(0x694de2); arm=cmd.key(0x694de2)
    after=load(pe,arm,0x694de2,cmd,sym[b'whole::load_command_cell'+PSIG])+5
    require(after==cmd.key(0x694de7),'command-data resume drift')
    cmd.interior(arm,after,{0x694de2:arm}); operation(pe,cmd,0x694de7,(b'op_MOV_6e0802417e702389',()),sym)
    for pc in app_prefix:
        _,app=selector(pc); require(operation(pe,app,pc,push,sym)==app.key(pc+1),'wrong app prefix fallthrough')
    return report, calls, sym, domains


# Relocation descriptors and full non-relocation seals from the *independent*
# invented-only probe (W38 output/Main, SHA256 exe fa60b2f0...90c17, map
# a583a336...bf077). These do not come from an enabled game build. The probe
# was not executed. Every normalized rel32 must first resolve to the reviewed
# target, including both throws, the optional/receipt checks and the Step.
ALLOC_EX=b'__cxa_allocate_exception'; THROW=b'__cxa_throw'; RTTI=b'typeinfo for whole::Blocked'
BOUND=b'whole::npos_guest::Page::bound_to(pcode::GuestMemory const&) const'
EPOCH=b'pcode::GuestMemory::snapshot_epoch() const'
TARGETS={0x1d:FIND,0x3a:ALLOC_EX,0x6d:THROW,
    0xa7:b'pcode::integer::Step::Step(pcode::integer::Machine&, unsigned int, unsigned char)',
    0xbb:b'std::__1::optional<whole::npos_guest::Page>::operator bool[abi:nqe230108]() const',
    0xd5:b'std::__1::__optional_storage_base<whole::npos_guest::Page, false>::operator->[abi:nqe230108]()',
    0xec:BOUND,0xfa:ALLOC_EX,0x12d:THROW,
    0x16d:b'pcode::integer::Step::put(unsigned int, unsigned int, unsigned long long)',
    0x177:b'pcode::integer::Step::retire()'}
LITERALS={0x4b:b'MOV',0x56:b'unapproved npos data site',0x61:None,
          0x10b:b'MOV',0x116:b'npos storage unavailable',0x121:None}


def reference(code,base,offset,opcode):
    field=offset+len(opcode)
    require(code[offset:field]==opcode and field+4<=len(code), 'changed static relocation opcode')
    target=base+field+4+signed(code[field:field+4]); code[field:field+4]=bytes(4)
    return target


def find_body(pe,find,table,size):
    code=bytearray(pe.body(find))
    # Three RIP-relative addresses: range ref, begin and one-past end base.
    # Full probe seal validates the comparison against spilled input ECX, both
    # PC-equal return and not-equal stride-12 edge, and nullptr on exhaustion.
    for off in (8,20,32):
        require(reference(code,find,off,b'\x48\x8d\x05')==table, 'inactive or redirected rule loop')
    require(0<size<128 and code[39:43]==b'\x48\x83\xc0'+bytes([size]), 'incorrect active rule end')
    code[42]=36
    require(sha(code)=='e1bb86570cf4f64a620a932737158973027cff182f5819890dab6b6bc3aab436', 'changed lookup stride/equality/default or return origin')


def rule_consumer(pe,linkmap,sy,rows,*,baseline,probe=False):
    load,find,table=[sy[n] for n in (LOAD,FIND,RULES)]
    packed=b''.join(struct.pack('<III',r.pc,r.slot,r.reg) for r in rows)
    require(packed and table%4==0 and pe.data(table,len(packed),b'.rdata')==packed, 'wrong active data rule records')
    contributions=[(b'.text$_ZN5whole14load_npos_cellERNS_6ClientEj',load,pe.windows[load]-load),
                   (b'.text$_ZN5whole10npos_guest4findEj',find,pe.windows[find]-find),
                   (b'.rdata$_ZN5whole10npos_guest5rulesE',table,len(packed))]
    owners=[]
    for member,rva,size in contributions:
        hits=re.findall(rb'(?m)^([0-9a-fA-F]{8}) ([0-9a-fA-F]{8}) +\d+ +([^\r\n]+):\('+re.escape(member)+rb'\)\r?$',linkmap)
        require(len(hits)==1 and (int(hits[0][0],16),int(hits[0][1],16))==(rva,size), 'missing or redirected contributor/extent')
        obj=hits[0][2].replace(b'\\',b'/')
        if not probe:
            bands={f'/sho-string-sentinels-913311e/generated/bands/{r.pc & ~65535:08x}.cpp.obj'.encode() for r in rows}
            loader_object=member.startswith(b'.rdata$') and obj==b'CMakeFiles/skyrace-offline.dir/whole/loader.cpp.obj'
            require(loader_object or obj.startswith(b'CMakeFiles/skyrace-offline.dir/') and any(obj.endswith(s) for s in bands), 'new rule code/table outside approved translation units')
        owners.append(obj.decode('utf-8'))
    find_body(pe,find,table,len(packed))
    sy=symbols(linkmap,set(TARGETS.values())|{RTTI,EPOCH}); code=bytearray(pe.body(load))
    for off,name in TARGETS.items():
        require(reference(code,load,off,b'\xe8')==sy[name], 'redirected runtime step: '+repr(name))
        pe.offset(sy[name],1,b'.text')
    for off,value in LITERALS.items():
        dest=reference(code,load,off,b'\x48\x8d'+(b'\x15' if value is None else b'\x05'))
        if value is not None: pe.cstring(dest,value)
        else:
            require(dest==sy[RTTI],'wrong exception class'); pe.offset(dest,16,b'.rdata')
    # In particular this seal binds null lookup to throw, matched pointer to
    # offsets +8 (instruction size & destination reg) and +4 (narrow slot),
    # expected length 5/6, put width 4, distinct cells and exactly one retire.
    # W36 lacks thread_ref: independent W36 probe field is +0x3158, W37
    # (+thread_ref) field is +0x3170. Never accept the other baseline's ABI.
    seals={W36:'c999992fc7cee9a198fe6b49833aad840e2ffd6c76609d774ee3c26d6378f86c',
           W37:'849d27aa51fc9e2eefebc5ceb683506713a50026ce68a644be8cfe9e4c6673c7'}
    require(sha(code)==seals[baseline], 'changed selected helper, ABI or branches')
    bound=sy[BOUND]; check=bytearray(pe.body(bound))
    require(reference(check,bound,0x3b,b'\xe8')==sy[EPOCH] and sha(check)=='0fc8bf0ee3cb66741a48e318b7c930fb5647d29602fd42a8e90ad03f7a777616', 'changed RAM identity/epoch receipt')
    return {'lookup_call_rva':load+0x1d,'helper_rva':hex(load),'lookup_rva':hex(find),'rules_rva':hex(table),
            'rules_bytes':len(packed),'rules_sha256':sha(packed),'mapped_objects':owners}


def linked_ingress(pe, allowed):
    # Conservative direct rel32 census in file-backed .text. All discovered
    # entries (including redirects into interiors) must be explained. Internal
    # local branches aren't claims about arbitrary indirect-control reachability.
    homes=sorted(allowed); text_base,size,pos,_=pe.sections[b'.text']; seen=set()
    for m in TRANSFERS.finditer(pe.raw,pos,pos+size):
        p=m.start(); n=len(m[1]); field=p+n
        if field+4>pos+size: continue
        at=text_base+p-pos; dst=at+n+4+struct.unpack_from('<i',pe.raw,field)[0]
        i=bisect_right(homes,dst)-1
        if i<0: continue
        home=homes[i]; end=pe.windows[home]
        if dst>=end or home<=at<end and dst!=home: continue
        require(m[1]==b'\xe8' and dst==home and at in allowed[home], f'unexplained direct transfer {at:#x} -> {dst:#x}')
        seen.add((home,at))
    require(seen=={(home,at) for home,sites in allowed.items() for at in sites}, 'missing direct calls')


TRANSFERS=re.compile(rb'(?=([\xe8\xe9]|\x0f[\x80-\x8f]))')


def publication(post,cat,files,compiler):
    receipt={**cat,'files':files,'inputs':{**cat['inputs'],'compiler':compiler}}
    content=(json.dumps(receipt,sort_keys=True,indent=2)+'\n').encode()
    require((post/'generated.json').read_bytes()==content,'candidate receipt is not the full independent projection')
    groups={'.':{'generated.json'}}
    for rel in files:
        path=Path(rel);group=path.parent.as_posix();groups.setdefault(group,set()).add(path.name)
        if group!='.':groups['.'].add(group)
    for group,expected in groups.items():
        folder=post/group
        require(not folder.is_symlink() and not folder.is_junction(),'aliased publication root')
        entries=list(folder.iterdir());require({p.name for p in entries}==expected,'changed generated inventory')
        for p in entries:
            directory=group=='.' and p.name in groups
            require(not p.is_symlink() and not p.is_junction() and (p.is_dir() if directory else p.is_file()),'aliased or nonregular artifact')
    for rel,seal in files.items():
        with (post/rel).open('rb') as f: require(hashlib.file_digest(f,'sha256').hexdigest()==seal,'changed generated payload: '+rel)
    return sha(content)


def project(base,cat,sites,candidates,approved):
    files=cat['files'].copy()
    if not approved: return files
    # Reconstruct selected arm boundaries directly, including original PC and
    # resume labels. Preserve every byte before/after the two changed lines.
    for band in sorted({pc & ~65535 for pc in approved}):
        rel=f'bands/{band:08x}.cpp'; data=pinned(base/rel,files[rel]); out=hashlib.sha256(); cursor=0
        for pc in sorted(p for p in approved if p & ~65535==band):
            s=candidates[pc]; start=data.index(f'case {pc:#x}:\n// guest {pc:#x} '.encode(),cursor)
            begin=data.index(b' kind=stop\n',start); end=data.index(f'case {s.resume:#x}:\n'.encode(),begin)
            require(data[begin:end].count(b'\n')==2,'extra selected predecessor arm content')
            out.update(memoryview(data)[cursor:begin]); out.update(f' kind=data\nload_npos_cell(m,{pc:#x});\n'.encode());cursor=end
        out.update(memoryview(data)[cursor:]);files[rel]=out.hexdigest()
    selected={hex(p).encode() for p in approved}; stop_counts=Counter(); kinds={}; h=hashlib.sha256();view=memoryview(sites);last=0
    # Read each classification, avoiding per-row copying of the entire site ledger.
    for m in re.finditer(rb'(?m)^(0x[0-9a-f]+)\t\d+\t\d+\t[^\t]*\t[^\t]+\t([^\t]+)\t[^\t]*\t([^\n]*)$',sites):
        kind=m[2]
        if m[1] in selected:
            require(kind==b'stop','approved row not a stop');h.update(view[last:m.start(2)]);h.update(b'data\t\t');last=m.end();kind=b'data'
        elif kind==b'stop': stop_counts[m[3].decode('ascii')]+=1
        kind=kind.decode('ascii');kinds[kind]=kinds.get(kind,0)+1
    h.update(view[last:]);files['sites.tsv']=h.hexdigest()
    data=pinned(base/'functions.tsv',files['functions.tsv']);h=hashlib.sha256();last=0;cleared=0
    for owner,count in sorted(Counter(candidates[p].owner for p in approved).items()):
        i=data.index(f'\n{owner:08x}\t'.encode(),last)+1;end=data.index(b'\n',i);j=data.rindex(b'\t',i,end)+1
        remaining=int(data[j:end])-count; require(remaining>=0,'negative owner stop census'); cleared+=not remaining
        h.update(memoryview(data)[last:j]);h.update(str(remaining).encode());last=end
    h.update(memoryview(data)[last:]);files['functions.tsv']=h.hexdigest()
    stats=json.loads(pinned(base/'program.json',files['program.json']));require(sum(kinds.values())==stats['instructions'],'partial site inventory')
    stats.update(kinds=kinds,stops=dict(stop_counts.most_common()),functions_with_stops=stats['functions_with_stops']-cleared)
    files['program.json']=sha((json.dumps(stats,indent=2)+'\n').encode())
    return files


def source_rules(raw,rows):
    require(b'\\' not in raw, 'escaped or continued rule header')
    text=re.sub(rb'//[^\r\n]*',b'',raw).strip()
    pat=(rb'#pragma[ \t]+once\r?\n\s*#include[ \t]+(?:"pcode_runtime\.hpp"|<cstdint>)\r?\n\s*'
         rb'namespace\s+whole::npos_guest\s*\{\s*(?:using\s+pcode::u32\s*;\s*)?'
         rb'struct\s+Rule\s*\{\s*(?:u32|std::uint32_t)\s+pc\s*,\s*slot\s*,\s*reg\s*;\s*\}\s*;\s*'
         rb'inline\s+constexpr\s+Rule\s+rules\s*\[\s*\]\s*=\s*\{(?P<rows>[^;]*?)\}\s*;\s*\}')
    m=re.fullmatch(pat,text);require(m,'unreviewed rule header grammar')
    integer=rb'\s*(0x[0-9a-f]+|0|[1-9][0-9]*)u?\s*';entry=re.compile(rb'\s*\{'+integer+b','+integer+b','+integer+rb'\}\s*(,?)\s*')
    raw=m['rows'];p=0;values=[]
    while p<len(raw):
        match=entry.match(raw,p);require(match is not None,'unreviewed rule initializer');p=match.end()
        require(p==len(raw) or match[4]==b',','missing rule separator');values.append(tuple(int(x,0) for x in match.groups()[:3]))
    require(values==[(r.pc,r.slot,r.reg) for r in rows],'source rule rows differ from approval')


def runtime_sources(run,index,lift,rows):
    whole=lift/'whole'
    def lines(raw):
        require(not re.search(rb'\\[ \t]*\r?\n',raw),'unexpected line splicing')
        return [s.strip() for s in raw.splitlines() if s.strip() and not s.lstrip().startswith(b'//')]
    def prior(name):
        path='tools/lift/whole/'+name;return lines(pinned(run/'source'/path,index['source_snapshot'][path]))
    prog=lines((whole/'program.hpp').read_bytes()); loader=lines((whole/'loader.cpp').read_bytes())
    if rows:
        # Verify the reviewed implementations, not a similarly named substitute.
        source_rules((whole/'npos_sites.hpp').read_bytes(),rows)
        for name,h in (('npos_load.hpp','98e1876fee34ceab6ba5319d32a8c22bfcf000992302e4593641a4a847921a59'),
                       ('npos_page.hpp','6f4c60e918f726b9251be91b8e2cf917f41764c118ef04e54e4010785a7e811b')):
            require(sha((whole/name).read_bytes().replace(b'\r\n',b'\n'))==h,'unreviewed runtime source '+name)
        page=b'#include "npos_page.hpp"'; load_header=b'#include "npos_load.hpp"'; field=b'std::optional<npos_guest::Page> npos;'
        require(prog.count(page)==prog.count(field)==prog.count(load_header)==1 and prog[-1]==load_header and
                prog.index(page)<prog.index(b'namespace whole {') and prog[prog.index(field)+1]==b'period_model::State period{};', 'wrong Client integration')
        for line in (page,field,load_header):prog.remove(line)
        install=b'm.npos.emplace(m.ram, site);'; tls=b'require(m.ram.store(site, t::teb_vector.location.value, t::teb_vector.value.value));'
        require(loader.count(install)==1 and loader.index(tls)<loader.index(install)<loader.index(b'}',loader.index(tls)), 'missing/early or repeated Page installation')
        loader.remove(install)
    require(prog==prior('program.hpp') and loader==prior('loader.cpp'),'unexpected Client/loader changes')


def run(args):
    base=args.baseline.resolve(); root=args.root.resolve(); run=base.parent
    require(base.name=='generated' and run.parent==(root/'runs').resolve() and run.name in (W36,W37), 'unexpected baseline location')
    require(args.baseline_index_sha=={W36:W36_I,W37:W37_I}[run.name], 'unreviewed predecessor index')
    index=json.loads(pinned(run/'INDEX.json',args.baseline_index_sha)); files=index['integrity']
    known={W36:('b938f55a8e543c2971b1b073c5537a696abc7610b454974d62eb0742d5becdca','6c9d356ea94d056bbcd25f284c296b4ab91b3187f8d93c7441cd86be40993fec'),
           W37:('8da3aedcff244e4652aa0db7315cbc64e37cea3c9d36fff0afbaeed1202d9d7f','ccfcca3df89eb47d31988ef31caf30e96353e8c1520ed5917278ec50c1dd2899')}
    require((args.baseline_sha,args.baseline_catalog_sha)==known[run.name] and index['live_clearance'] is False and index['observed_gameplay'] is False,'unreviewed predecessor')
    require((args.baseline_sha,args.baseline_catalog_sha)==(files['generated/sites.tsv'],files['generated/generated.json']), 'baseline pins disagree with index')
    cat=json.loads(pinned(base/'generated.json',args.baseline_catalog_sha)); sites=pinned(base/'sites.tsv',args.baseline_sha)
    require(cat['files']['sites.tsv']==args.baseline_sha, 'unbound baseline site bytes')
    candidates=census(base,cat,sites); approved=selection(pinned(args.approved,args.approved_sha),candidates)
    program=pinned(base/'program.cpp',cat['files']['program.cpp'])
    expected_files=project(base,cat,sites,candidates,approved)
    ref=Image(pinned(run/'build/skyrace-offline.exe',index['link']['sha256'])); linkmap=pinned(run/'build/skyrace-offline.map',files['build/skyrace-offline.map'])
    orig,_,_,domains=physical(ref,linkmap,program,sites,candidates,set())
    result={'baseline_index_sha256':args.baseline_index_sha, 'baseline_host_sha256':index['link']['sha256'], 'baseline_site_sha256':args.baseline_sha,
            'baseline_map_sha256':files['build/skyrace-offline.map'],'approved_sha256':args.approved_sha,'approved':[hex(p) for p in sorted(approved)],
            'original_stops':orig, 'original_resume_calls':sum(s.next_op is not None for s in candidates.values()),'preserved_barriers':list(map(hex,sorted(BARRIERS))),
            'preserved_aliases':list(map(hex,sorted(ALIASES))),'mode':'baseline only; not a post-link proof','executed_client':False,
            'selector_domains':{hex(k):v for k,v in sorted(domains.items())},
            'changed_payloads':{p:h for p,h in expected_files.items() if cat['files'][p]!=h}}
    if args.post is None:
        require(args.build is None,'no build without post publication'); return result
    require(args.generator_sha and args.producer_sha,'post mode needs independent source pins')
    post=args.post.resolve(); lift=args.lift.resolve()
    require(post==(root/'runs/sho-string-sentinels-913311e/generated').resolve(),'not the W38 publication')
    projected=dict(cat['inputs']['compiler']); keys=['tools/lift/whole/generate.py','tools/lift/whole/npos_cells.py','runs/sho-string-sentinels-913311e/approved.tsv']
    for name,h in zip(keys,(args.generator_sha,args.producer_sha,args.approved_sha),strict=True): projected[name]=h
    catalog_sha=publication(post,cat,expected_files,projected)
    for file,pin in (('generate.py',args.generator_sha),('npos_cells.py',args.producer_sha)): pinned(lift/'whole'/file,pin)
    pinned(root/keys[2],args.approved_sha)
    runtime_sources(run,index,lift,[candidates[p] for p in sorted(approved)])
    site_sha=expected_files['sites.tsv']
    result.update(mode='verified generated publication only; not a physical post-link proof',post_catalog_sha256=catalog_sha,post_site_sha256=site_sha)
    if not args.build: return result
    build=args.build.resolve();host=Image((build/'skyrace-offline.exe').read_bytes()); outmap=(build/'skyrace-offline.map').read_bytes()
    active,calls,sy,post_domains=physical(host,outmap,program,sites,candidates,approved)
    require(post_domains==domains,'redirected or reordered selector key in post')
    if approved:
        runtime=rule_consumer(host,outmap,sy,[candidates[pc] for pc in sorted(approved)],baseline=run.name)
        linked_ingress(host,{sy[LOAD]:set(calls.values()),sy[FIND]:{runtime['lookup_call_rva']}})
    else:
        require(all(s not in outmap for s in (RULES,FIND,LOAD)), 'unexpected runtime authority with empty approval'); runtime={}
    result.update(mode='static physical post-link',post_host_sha256=sha(host.raw),post_map_sha256=sha(outmap),
                  selected_calls={hex(p):hex(v) for p,v in calls.items()},post_sites=active,rule_consumer=runtime)
    return result


def cli():
    parser=argparse.ArgumentParser(description=__doc__)
    for k in ('root','baseline','approved','lift','post','build'):
        parser.add_argument('--'+k,type=Path,required=k in ('baseline','approved'),default={'root':Path('.'),'lift':Path('tools/lift')}.get(k))
    for k in ('baseline-index-sha','baseline-sha','baseline-catalog-sha','approved-sha','generator-sha','producer-sha'):
        parser.add_argument('--'+k,required=k not in ('generator-sha','producer-sha'))
    args=parser.parse_args()
    try: print(json.dumps(run(args),indent=2))
    except (ValueError,KeyError,OSError,struct.error,IndexError,TypeError) as error: parser.exit(1,'npos physical: '+str(error)+'\n')


if __name__=='__main__': cli()
