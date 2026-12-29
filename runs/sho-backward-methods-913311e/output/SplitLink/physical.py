"""Read the linked LLD x64 image as inert bytes. No loader or instruction engine."""
import re
import hashlib
import struct
from bisect import bisect_right
from collections import Counter


def need(ok, why):
    if not ok:
        raise ValueError(why)


def u32(b, i):
    return struct.unpack_from('<I', b, i)[0]


def i32(b, i):
    return struct.unpack_from('<i', b, i)[0]


def word(n):
    return struct.pack('<I', n)


class Image:
    def __init__(self, data, imports):
        self.b = data
        pe = u32(data, 60)
        o = pe + 24
        need(data[:2] == b'MZ' and data[pe:pe+6] == b'PE\0\0d\x86' and data[pe+20:pe+22] == b'\xf0\0' and data[o:o+2] == b'\x0b\2' and u32(data,o+108) == 16, 'wrong PE32+ profile')
        self.base = struct.unpack_from('<Q', data, o+24)[0]
        n = struct.unpack_from('<H', data, pe+6)[0]
        self.sections = {}
        end = raw_end = 0
        for i in range(n):
            name, size, va, raw_size, offset, flags = struct.unpack_from('<8s4I12xI',data,o+240+40*i)
            name = name.rstrip(b'\0')
            need(name not in self.sections and end <= va and raw_end <= offset <= len(data)-raw_size, 'aliased PE section')
            need(bool(flags & 0x20000000) == (name == b'.text'), 'extra executable section')
            if name in (b'.text', b'.rdata', b'.pdata'):
                need(0 < size <= raw_size and flags == (0x60000020 if name == b'.text' else 0x40000040), 'section backing or rights')
            self.sections[name] = (va,va+min(size,raw_size),va-offset)
            end,raw_end=va+size,offset+raw_size
        self.shift = self.sections[b'.text'][2]
        dirs = [struct.unpack_from('<II',data,o+112+8*i) for i in range(16)]
        need(dirs[11] == dirs[13] == (0,0), 'bound/delay import')
        start, sz = dirs[1]; cursor, total = dirs[12]
        imports_found = {}
        p = self.at(start,sz)
        need(sz == 20*(len(imports)+1) and not any(data[p+sz-20:p+sz]), 'import descriptor geometry')
        for i in range(len(imports)):
            lookup, stamp, forward, dll_name, table = struct.unpack_from('<5I', data, p+20*i)
            dll = self.string(dll_name).decode('ascii')
            need(dll in imports and dll not in imports_found and stamp == forward == 0 and table == cursor, 'unexpected host DLL')
            seq = []
            for j in range(len(imports[dll])+1):
                a, b = self.at(lookup+8*j,8),self.at(cursor,8)
                slot = struct.unpack_from('<Q',data,a)[0]
                need(data[a:a+8] == data[b:b+8], 'bound IAT slot')
                cursor += 8
                if j == len(imports[dll]): need(slot == 0, 'unterminated IAT')
                else:
                    need(0 < slot < (1<<32), 'host import ordinal'); seq.append(self.string(slot+2).decode('ascii'))
            imports_found[dll] = seq
        need(cursor == dirs[12][0]+total and imports_found == imports, 'host import drift')
        rva,sz=dirs[3]; p=self.at(rva,sz,b'.pdata'); self.ends={}; last=0
        for lo,hi,unwind in struct.iter_unpack('<III',memoryview(data)[p:p+sz]):
            need(last <= lo < hi,'noncanonical unwind interval'); self.at(lo,hi-lo,b'.text');self.at(unwind,4)
            self.ends[lo]=hi; last=hi

    def at(self, rva, n=1, section=b'.rdata'):
        lo,hi,shift=self.sections[section]; need(n > 0 and lo <= rva <= hi-n, f'unbacked RVA {rva:#x}/{n} in {section!r}'); return rva-shift

    def string(self,rva):
        i=self.at(rva); z=self.b.index(b'\0',i,i+4096); self.at(rva,z-i+1); return self.b[i:z]


ROLES={b'call',b'initialize_c',b'branch',b'ret',b'stop',b'local_call',b'load_command_cell',b'load_npos_cell',b'text_calls::bind',b'text_calls::invoke'}
GENERATED=(b'fn_',b'part_',b'orphan_',b'op_')
MAP=re.compile(rb'^([0-9a-f]+)\s+([0-9a-f]+)\s+\d+\s+(.+)$')


def symbols(im, text, generated, names, sources, switches):
    objects={}; found={}; saw=False
    templ={b'table_branch<'+b', '.join(str(t).encode()+b'u' for t in targets)+b'>':pc for pc,targets in switches.items()}
    wanted=names|ROLES|{b'client',b'edges',b'blocks',b'program',b'dispatch',b'main',b'npos_guest::find',b'npos_guest::rules'}|templ.keys()|{n+b'::targets' for n in templ}
    for l in text.splitlines():
        if b'whole::' not in l and not l.endswith((b' .text',b'.cpp.obj:(.text)',b' main')):continue
        m=MAP.fullmatch(l); need(m,'malformed map line'); desc=m[3]; va=int(m[1],16)
        if desc == b'.text':
            need(not saw and (va,va+int(m[2],16))==im.sections[b'.text'][:2], 'map/PE .text mismatch'); saw=True
        elif desc==b'main':need(found.setdefault(b'main',va)==va,'ambiguous main')
        elif desc.endswith(b'.cpp.obj:(.text)'):
            path=desc.replace(b'\\',b'/').removesuffix(b'.obj:(.text)'); prefix=b'/'+generated.parent.name.encode()+b'/generated/'
            if b'/generated/' not in path:continue
            need(prefix in path,'wrong generated object provenance'); unit=path.split(prefix)[-1]
            need(unit not in objects,'duplicate generated unit'); size=int(m[2],16); im.at(va,size,b'.text'); objects[unit]=(va,va+size)
        else:
            desc=desc.removeprefix(b'pcode::integer::Transfer ')
            if not desc.startswith(b'whole::'):continue
            name=desc[7:].partition(b'(')[0]
            if desc.endswith(b')::targets') and name in templ:name+=b'::targets'
            elif b')::' in desc:continue
            if name in wanted or name.startswith(GENERATED+(b'table_branch<',)):
                need(name in wanted and found.setdefault(name,va)==va, f'extra/aliased map symbol: {name!r}')
    need(saw and found.keys()==wanted and len(set(found.values()))==len(wanted), 'missing/aliased linked symbol')
    need(objects.keys()=={s.encode() for s in sources},'linked source set drift')
    for name in names:
        src=b'operations/'+name[-16:-15]+b'.cpp' if name.startswith(b'op_') else b'bands/'+name[-8:-4]+b'0000.cpp'
        lo,hi=objects[src]; va=found[name]; need(lo<=va<im.ends.get(va,0)<=hi,'wrong generated symbol body')
    return found,templ


def gate(im,sy):
    """Fingerprint the entire original owner guard, normalizing only literal RVAs.

    All 12 internal REL32 operands and the indirect execute field load remain
    byte-exact. Also bind both consumer calls at their original offsets in main.
    """
    origin=sy[b'dispatch']; lo=origin-im.shift; hi=im.ends[origin]-im.shift
    code=bytearray(im.b[lo:hi]);refs=[]
    for m in re.finditer(rb'(?:\x48\x8d\x15|\x4c\x8d\x05)(.{4})',bytes(code),re.S):
        p=m.start(1); literal=im.string(rel(im.b,lo+p,im.shift));refs.append(literal);code[p:p+4]=bytes(4)
    expected=(b'unmapped address',b'unlisted bytes',b'orphan or cross-owner jump',b'opaque register crossed its defining owner')
    need(refs==[w for reason in expected for w in (b'dispatch',reason)],'owner gate literals/order')
    stops=[p-lo for p,n in targets(im.b,lo,hi,im.shift,{sy[b'stop']:b'stop'})];need(len(stops)==4,'detached dispatch refusals')
    main=sy[b'main']; start=main-im.shift; uses=[(p-start,n.decode()) for p,n in targets(im.b,start,im.ends[main]-im.shift,im.shift,{sy[n]:n for n in (b'program',b'dispatch')})]
    need([n for _,n in uses]==['program','dispatch'],'main does not consume signed program and owner gate')
    return {'sha256_except_bound_literal_rvas':hashlib.sha256(code).hexdigest(),'bytes':len(code),'literals':[r.decode() for r in expected],'stop_operand_offsets':stops,'main_consumer_offsets':uses}


def frozen_tables(im,sy,templ,switches,roles):
    out={};b=im.b
    for name,pc in templ.items():
        fn=sy[name]; table=sy[name+b'::targets']; vec=switches[pc]; raw=struct.pack('<'+'I'*len(vec),*vec);p=im.at(table,len(raw));need(b[p:p+len(raw)]==raw,'linked switch vector')
        a=fn-im.shift;end=im.ends[fn]-im.shift
        refs=[i-a for i in range(a+3,end-3) if b[i-3:i]==b'\x48\x8d\x0d' and rel(b,i,im.shift)==table]
        need(len(refs)==2,'unbound active switch vector');out[hex(pc)]={'vector':list(map(hex,vec)),'references':refs}
    find=sy[b'npos_guest::find'];rules=sy[b'npos_guest::rules'];helper=sy[b'load_npos_cell'];pcs=sorted(p for p,v in roles.items() if v[0]==b'load_npos_cell');data=b''.join(struct.pack('<III',p,0x8a434c,0) for p in pcs)
    a=im.at(rules,len(data));need(len(pcs)==4 and b[a:a+len(data)]==data,'wrong linked imported data rules')
    f=im.at(find,129,b'.text');h=im.at(helper,34,b'.text');need(im.ends[find]==find+129 and b[f+39:f+43]==b'\x48\x83\xc0'+bytes([len(data)]) and b[h+29]==0xe8 and rel(b,h+30,im.shift)==find,'detached data producer')
    code=bytearray(b[f:f+129]); at=[]
    for p in (11,23,35):
        need(code[p-3:p]==b'\x48\x8d\x05' and rel(code,p,find)==rules,'wrong active data rule base');code[p:p+4]=bytes(4);at.append(p)
    out['npos']={'pc':list(map(hex,pcs)),'rules_sha256':hashlib.sha256(data).hexdigest(),'lookup_sha256_except_table_rvas':hashlib.sha256(code).hexdigest(),'producer_prefix_sha256':hashlib.sha256(b[h:h+29]).hexdigest(),'references':at};return out


def tables(im,sy,entry,blocks,edges):
    a=sy[b'program']; p=im.at(a,8,b'.text'); b=im.b
    need(b[p:p+8]==b'\x48\x8d\x05'+struct.pack('<i',sy[b'client']-a-7)+b'\xc3','program accessor bypass')
    p=im.at(sy[b'client'],40)
    need(b[p:p+40]==struct.pack('<I4x4Q',entry,im.base+sy[b'blocks'],len(blocks),im.base+sy[b'edges'],len(edges)),'active Program mismatch')
    p=im.at(sy[b'blocks'],len(blocks)*24)
    for lo,hi,owner,name in blocks:
        need(b[p:p+24]==struct.pack('<III4xQ',lo,hi,owner,im.base+sy[name]),f'wrong active block {lo:#x}');p+=24
    p=im.at(sy[b'edges'],len(edges)*56)
    for row in edges:
        need(b[p:p+56]==struct.pack('<QQQI4xQQQ',*row),f'wrong active edge {row[0]:#x}');p+=56


def rel(b,p,shift):return p+4+shift+i32(b,p)


def selector(im,va,labels):
    """Bind sparse two-key or dense table to the incoming PC. Return active key arms and default."""
    p=im.at(va,96,b'.text'); b=im.b[p:p+96]
    h=re.match(rb'(?:\x48\x83\xec(.)|\x48\x81\xec(.{4}))(?:\x48\x89\x4c\x24(.)\x89\x54\x24(.)|\x48\x89\x8c\x24(.{4})\x89\x94\x24(.{4}))',b,re.S)
    need(h,'selector frame'); frame=int.from_bytes(h[1] or h[2],'little',signed=True);arg=h[3] or h[5]; key=h[4] or h[6]
    small=len(arg)==1; keyoff=int.from_bytes(key,'little',signed=True); argoff=int.from_bytes(arg,'little',signed=True)
    need(32 <= keyoff <= keyoff+4 <= argoff <= argoff+8 <= frame,'aliased incoming selector slots')
    klient=(b'\x48\x8b\x4c\x24' if small else b'\x48\x8b\x8c\x24')+arg
    incoming=(b'\x8b\x44\x24' if small else b'\x8b\x84\x24')+key
    fallback=(b'\x8b\x4c\x24' if small else b'\x8b\x8c\x24')+key
    i=h.end();need(b.startswith(incoming,i),'incorrect PC reload');i+=len(incoming)
    if len(labels)==2:
        need(b.startswith(b'\x89\x44\x24',i),'two-key PC spill'); slot=b[i+3:i+4]; need(32 <= slot[0] <= keyoff-4,'sparse PC spill aliases'); i+=4
        arms={}
        for k in labels:
            need(b[i:i+6]==b'\x2d'+word(k)+b'\x74','sparse key drift'); arms[k]=va+i+7+struct.unpack_from('<b',b,i+6)[0];i+=7
            if k==labels[0]:
                need(b.startswith(b'\xeb\x00\x8b\x44\x24'+slot,i),'sparse PC reload drift');i+=6
        need(b[i:i+1]==b'\xeb','sparse default'); default=va+i+2+struct.unpack_from('<b',b,i+1)[0]; first=va+i+2
    else:
        top=labels[-1]-labels[0]; slot=b[i+11:i+12]; need(len(slot)==1 and 32<=slot[0]<=keyoff-8,'dense PC spill aliases')
        anchor=b'\x05'+struct.pack('<i',-labels[0])+b'\x89\xc1\x48\x89\x4c\x24'+slot+(b'\x83\xe8'+bytes([top]) if top<128 else b'\x2d'+word(top))
        need(b.startswith(anchor,i),'dense selector bound');i+=len(anchor)
        if b[i:i+1]==b'\x77':default=va+i+2+struct.unpack_from('<b',b,i+1)[0];i+=2
        else:need(b.startswith(b'\x0f\x87',i),'dense unsigned bound');default=rel(b,i+2,va);i+=6
        need(b[i:i+8]==b'\x48\x8b\x4c\x24'+slot+b'\x48\x8d\x05' and b[i+12:i+21]==bytes.fromhex('48 63 0c 88 48 01 c8 ff e0'),'dense key selector')
        table=rel(b,i+8,va); pos=im.at(table,(top+1)*4); first=va+i+21
        arms={labels[0]+j:d for j in range(top+1) if (d:=table+i32(im.b,pos+4*j))!=default}
    need(list(arms)==labels and list(arms.values())==sorted(set(arms.values())) and first==min(arms.values()) and max(arms.values())<default<im.ends[va], 'wrong, shared or nonmonotone active arm')
    p=im.at(default,len(fallback),b'.text'); need(im.b.startswith(fallback,p),'wrong default PC');return arms,default,klient,fallback


def targets(b,p,end,shift,address):
    while (p:=b.find(b'\xe8',p,end-4))!=-1:
        name=address.get(rel(b,p+1,shift))
        if name is not None:yield p,name
        p+=1


def call_literal(b,p):
    need(b[p-8:p-4]==b'\xc7\x44\x24\x20','direct call resume form')
    tail=b[p-11:p-8]
    if b[p-23:p-21]==b'\x41\xb9' and b[p-17:p-15]==b'\x41\xb8' and tail==b'\x44\x89\xca':
        target=u32(b,p-21);return target,u32(b,p-15),target,u32(b,p-4)
    if b[p-23:p-21]==b'\x41\xb8' and b[p-17:p-15]==b'\x41\xb9' and tail==b'\x44\x89\xc2':
        pc=u32(b,p-21);return pc,pc,u32(b,p-15),u32(b,p-4)
    need(b[p-25:p-24]==b'\xba' and b[p-20:p-18]==b'\x41\xb8' and b[p-14:p-12]==b'\x41\xb9','direct call argument form')
    return u32(b,p-24),u32(b,p-18),u32(b,p-12),u32(b,p-4)


def branch_literal(b,p):
     # Literal host argument records; also bind preceding predicate PC at the
     # adjacent REL32. Compare the three destinations, never evaluate condition.
     if b[p-16]==0xb9 and b[p-11]==0xba and b[p-6:p-4]==b'\x41\xb8':
         o,t,r,i=u32(b,p-15),u32(b,p-10),u32(b,p-4),p-16
     elif b[p-13:p-11]==b'\x31\xc9' and b[p-11]==0xba and b[p-6:p-4]==b'\x41\xb8':
         o,t,r,i=0,u32(b,p-10),u32(b,p-4),p-13
     elif b[p-13]==0xba and b[p-8:p-6]==b'\x41\xb8' and b[p-2:p]==b'\x89\xd1':
         o=t=u32(b,p-12);r,i=u32(b,p-6),p-13
     elif b[p-14]==0xb9 and b[p-9:p-7]==b'\x41\xb8' and b[p-3:p]==b'\x44\x89\xc2':
         o=u32(b,p-13);r=t=u32(b,p-7);i=p-14
     else:raise ValueError('branch argument tuple')
     pred=b'\x41\x88\xc1'+(b'' if o else b'\x31\xc0')+b'\x41\x80\xe1\x01';q=i-len(pred)
     need(b[q:i]==pred and b[q-5]==0xe8 and b[q-10]==0xba,'branch PC/helper form');return u32(b,q-9),o,t,r


def stop_literal(im,p):
    b=im.b;need(b[p-14:p-11]==b'\x48\x8d\x15' and b[p-7:p-4]==b'\x4c\x8d\x05','stop literal references')
    return im.string(rel(b,p-11,im.shift)),im.string(rel(b,p-4,im.shift))


def global_roles(im,sy,templ,blocks,roles):
    """Every privileged helper or stop in every generated block, from linked bytes."""
    active={sy[n]:n for n in ROLES|templ.keys()}; missing=dict(roles); counts=Counter();b=im.b;issued={};rets=hashlib.sha256()
    for lo,hi,owner,name in blocks:
        va=sy[name]; defaults=0
        for p,n in targets(b,va-im.shift,im.ends[va]-im.shift,im.shift,active):
            if n==b'stop':
                op,why=stop_literal(im,p)
                if (op,why)==(b'dispatch',b'unaligned instruction'):defaults+=1;continue
                need(b[p-19]==0xb9,'wrong stop PC');pc=u32(b,p-18); detail=(n,op,why)
            elif n==b'ret':
                if b[p-3:p]==b'\x45\x31\xc9':q,cleanup=p-3,0
                else:need(b[p-6:p-4]==b'\x41\xb9','return cleanup');q,cleanup=p-6,u32(b,p-4)
                need(b[q-6:q-4]==b'\x41\xb8' and b[q-11]==0xba,'return literal identity');pc,length=u32(b,q-10),u32(b,q-4);detail=(n,length)
                need(length in (1,2,3) and (not cleanup or length==3 and cleanup<65536),'unbound return cleanup');rets.update(struct.pack('<III',pc,length,cleanup))
            elif n==b'branch':
                pc,dest,t,r=branch_literal(b,p);detail=(n,dest,t,r)
            elif n in (b'call',b'initialize_c'):
                o,pc,t,r=call_literal(b,p);need(o==owner,'direct call wrong owner');detail=(n,t,r)
            elif n in (b'load_npos_cell',b'load_command_cell',b'local_call'):
                q=p; ordinal=None
                if n==b'local_call':
                    if b[p-3:p]==b'\x45\x31\xc0':ordinal=0;q-=3
                    else:need(b[p-6:p-4]==b'\x41\xb8','service ordinal');ordinal=u32(b,p-4);q-=6
                need(b[q-5]==0xba,'wrong service/data PC');pc=u32(b,q-4);detail=(n,ordinal)
            elif n in templ:
                need(b[p-14:p-13]==b'\xba' and b[p-9:p-7]==b'\x41\xb8' and b[p-3:p]==b'\x45\x31\xc9','switch site form');pc=u32(b,p-13);need(pc==templ[n] and u32(b,p-7)==owner,'switch identity');detail=(b'switch',owner)
            else:
                q=p-(5 if b[p-5:p-1]==b'\x4c\x8d\x4c\x24' else 8);need(b[q:q+4] in (b'\x4c\x8d\x4c\x24',b'\x4c\x8d\x8c\x24') and b[q-11]==0xba and b[q-6:q-4]==b'\x41\xb8' and u32(b,q-10)==owner,'bind/invoke caller');pc=u32(b,q-4);detail=(n,owner)
                offset=b[q+4] if p-q==5 else u32(b,q+4);width=4 if n==b'text_calls::bind' else 5;cursor=q-11;fields=[]
                for k in reversed(range(width)):
                    slot=offset+4*k; head=b'\xc7\x44\x24'+bytes([slot]) if slot<128 else b'\xc7\x84\x24'+word(slot)
                    cursor-=len(head)+4;need(b.startswith(head,cursor),'disconnected bind/use record field');fields.insert(0,u32(b,cursor+len(head)))
                need(fields[0]==owner and fields[1 if width==4 else 4]==pc,'wrong bound descriptor identity');issued[hex(pc)]=list(map(hex,fields))
            need(lo<=pc<hi and missing.pop(pc,None)==detail, f'unexpected/misbound active {n!r} at {pc:#x}');counts[n.decode()]+=1
        need(defaults==1,f'default count {lo:#x}')
    need(not missing,'missing physical permission, refusal, or service');return dict(counts),issued,rets.hexdigest()
