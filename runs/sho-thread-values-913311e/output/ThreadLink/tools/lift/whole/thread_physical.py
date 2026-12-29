"""Linked Win64/Clang profile for thread_link. Native files are read strictly as data."""
from bisect import bisect_right
from collections import Counter, defaultdict
from functools import lru_cache
import csv
import hashlib
import io
import json
import re
import struct


U = struct.Struct('<I'); I = struct.Struct('<i'); Q = struct.Struct('<Q')
FN = 'whole::'
INIT_PC, DATA_PC = 0x694d78, 0x694de2
CLIENT = 'whole::Client&'; UI = 'unsigned int'; SERVICE = 'whole::Service'; MACH = 'pcode::integer::Machine&'
LABEL = dict(local=f'{FN}local_call({CLIENT}, {UI}, {SERVICE})', stop=f'{FN}stop({UI}, char const*, char const*)',
             call=f'{FN}call({MACH}, {UI}, {UI}, {UI}, {UI})', init=f'{FN}initialize_c({CLIENT}, {UI}, {UI}, {UI}, {UI})',
             data=f'{FN}load_command_cell({CLIENT}, {UI})', sig=f'{FN}(anonymous namespace)::signature({UI}, {SERVICE})',
             body=f'{FN}(anonymous namespace)::local_call_body({CLIENT}, pcode::integer::Step&, pcode::Site, {SERVICE})',
             mutex=f'{FN}mutex_create({CLIENT}, whole::Frame&)', current=f'{FN}current_thread({CLIENT}, whole::Frame&)',
             step=f'pcode::integer::Step::Step({MACH}, {UI}, unsigned char)', push=f'{FN}op_PUSH_577c44190275928e({CLIENT}, {UI}, unsigned long long)',
             mask=f'{FN}op_PUSH_28a7df0b9706372b({CLIENT}, {UI}, unsigned long long, unsigned long long)',
             dispatch=f'{FN}dispatch(whole::Program const&, {CLIENT}, pcode::integer::Transfer)',
             ret=f'{FN}ret({CLIENT}, {UI}, unsigned char, {UI})',
             bind=f'{FN}text_calls::bind({CLIENT}, {UI}, {UI}, pcode::integer::ImportDefinition const&)',
             invoke=f'{FN}text_calls::invoke({CLIENT}, {UI}, {UI}, whole::text_calls::Use const&)',
             alloc='__cxa_allocate_exception', throw='__cxa_throw', blocked='typeinfo for whole::Blocked')
LABEL['finish'] = LABEL['body']+'::$_0::operator()() const'
LABEL['frame'] = 'whole::Frame::Frame(pcode::integer::Machine&, whole::Environment&, pcode::Site)'
DYNAMIC = {b'unmapped address',b'unlisted bytes',b'orphan or cross-owner jump',b'opaque register crossed its defining owner',
           b'invalid C initializer request',b'initializer requires an ordinary return frame',b'C table or entry frame mismatch',
           b'initializer lost its call frame or owner',b'initializer requires a balanced plain RET',b'initializer lost frame, table or saved register'}
REG = re.compile(rb'(?:\x48\x83\xec.|\x48\x81\xec.{4})((?:\x48\x89(?:\x4c\x24.|\x8c\x24.{4})|\x89(?:\x54\x24.|\x94\x24.{4})){2})',re.S)


def need(ok, message):
    if not ok: raise ValueError('thread physical: '+message)


def sha(b):return hashlib.sha256(b).hexdigest()


def cstr(image, va):
    start,size,off,_ = image.secs['.rdata']; need(start<=va<start+size, 'literal not in immutable .rdata')
    i = va-start+off; j=image.data.find(b'\0',i,min(off+size,i+4096))
    need(j>i,'bad string'); return image.data[i:j]


def imports(image):
    va,n = image.dirs[1]; need(n and n%20==0, 'import directory size')
    desc = list(struct.iter_unpack('<IIIII',image.at('.rdata',va,n)))
    need(desc[-1]==(0,)*5 and all(image.dirs[i]==(0,0) for i in (11,13,14)), 'unreviewed import shape')
    slots={}; dlls={}; iat,sz=image.dirs[12]; iat_ranges=[]
    for ilt,time,fwd,name,slot in desc[:-1]:
        dll=cstr(image,name).decode('ascii'); items=[]
        need(ilt and not time and not fwd and slot and dll not in dlls, 'duplicate, bound or forwarded import')
        for i in range(1024):
            v=Q.unpack(image.at('.rdata',ilt+8*i,8))[0]; p=slot+8*i
            need(iat<=p and p+8<=iat+sz and Q.unpack(image.at('.rdata',p,8))[0]==v, 'ILT/IAT mismatch')
            if not v:break
            need(v<2**32 and p not in slots,'ordinal/aliased import')
            item=cstr(image,v+2).decode('ascii'); need(item not in items,'duplicate import name')
            items.append(item); slots[p]=dll+'!'+item
        else:raise ValueError('unterminated import descriptors')
        need(items,'empty import descriptor'); dlls[dll]=sorted(items); iat_ranges.append((slot,p+8))
    ranges=sorted(iat_ranges)
    need(ranges and ranges[0][0]==iat and ranges[-1][1]==iat+sz and all(a[1]==b[0] for a,b in zip(ranges,ranges[1:])), 'ambiguous IAT span')
    return slots,dlls


def names_in_text(lines,image):
    names=defaultdict(set); start,size=image.secs['.text'][:2]
    for line in lines.splitlines():
        m=re.match(r'^([0-9a-f]{8}) 00000000 +0 +(.+)$',line)
        if m:
            va=int(m[1],16)
            if start<=va<start+size:names[va].add(m[2])
    return {va:tuple(sorted(ns)) for va,ns in names.items()}


def contacts(image,slots,names):
    # Record actual RIP-relative contacts and direct rel32 users of imported jumps.
    # Names, not just global opcode counts: moving a clock read into a new handler refuses.
    sensitive = {k:v for k,v in slots.items() if v.startswith('KERNEL32.dll!')}
    start,size=image.secs['.text'][:2]; text=image.at('.text',start,size); starts=sorted(names)
    counts=Counter(); thunks={}; kind=re.compile(rb'\xff[\x15\x25]|[\x48\x4c](?:\x8b|\x8d)[\x05\x0d\x15\x1d\x25\x2d\x35\x3d]')
    def home(va):
        i=bisect_right(starts,va)-1; need(i>=0,'unmapped import contact'); return names[starts[i]]
    for m in kind.finditer(text):
        e=m.end(); va=start+m.start()
        if e+4>size:continue
        dst=start+e+4+I.unpack_from(text,e)[0]; name=sensitive.get(dst)
        if name:
            k=m[0]; counts[(name,k.hex(),home(va))]+=1
            if k==b'\xff\x25': thunks[va]=name
    for va,ns in names.items():
        for nm in ns:
            if nm=='whole::sample_input()' or nm.startswith('whole::clock_service('):thunks[va]=nm
    for m in re.finditer(rb'[\xe8\xe9]',text):
        i=m.start();
        if i+5<=size:
            name=thunks.get(start+i+5+I.unpack_from(text,i+1)[0])
            if name:counts[(name,m[0].hex(),home(start+i))]+=1
    return counts


def read_slots(code):
    m=REG.match(code); need(m,'unsupported block spill prologue'); body=m[1]
    def slot(reg):
        sm,lg = (b'\x48\x89\x4c\x24',b'\x48\x89\x8c\x24') if reg=='m' else (b'\x89\x54\x24',b'\x89\x94\x24')
        return body[body.index(sm)+len(sm)] if sm in body else U.unpack_from(body,body.index(lg)+len(lg))[0]
    return slot('m'),slot('p'),m.end()


def load(slot,reg):
    op={'m':(b'\x48\x8b\x4c\x24',b'\x48\x8b\x8c\x24'), 'p':(b'\x8b\x4c\x24',b'\x8b\x8c\x24'),
        'a':(b'\x8b\x44\x24',b'\x8b\x84\x24')}[reg]
    return op[0]+bytes([slot]) if slot<=127 else op[1]+U.pack(slot)


def ordinary(b):
    need(b[-8:-4]==b'\xc7\x44\x24\x20','missing fifth argument')
    resume=U.unpack_from(b,len(b)-4)[0]
    if b[-25]==0xba and b[-20:-18]==b'\x41\xb8' and b[-14:-12]==b'\x41\xb9':
        return (*[U.unpack_from(b,len(b)-i)[0] for i in (24,18,12)],resume,25)
    forms={(b'\x41\xb9',b'\x41\xb8',b'\x44\x89\xca'):'target',(b'\x41\xb8',b'\x41\xb9',b'\x44\x89\xc2'):'pc'}
    same=forms.get((bytes(b[-23:-21]),bytes(b[-17:-15]),bytes(b[-11:-8])))
    need(same,'unreviewed ordinary argument encoding')
    a,t=U.unpack_from(b,len(b)-21)[0],U.unpack_from(b,len(b)-15)[0]
    return (a,t,a,resume,23) if same=='target' else (a,a,t,resume,23)


DEFS = {0x40111e:(0x401080,0x8a46bc,28), 0x623e3e:(0x623e00,0x8a46b0,12),0x72fe60:(0x72fe10,0x8a4590,12)}
USES = {0x40112e:0x40111e,0x4011aa:0x40111e,0x623e4f:0x623e3e,0x72fe70:0x72fe60,0x72fe9c:0x72fe60}


def sealed_text_call(prefix, saved, role):
    if prefix[-5:-1]==b'\x4c\x8d\x4c\x24': offset,tail=prefix[-1],5
    else:
        need(prefix[-8:-4]==b'\x4c\x8d\x8c\x24','register import receipt not on stack')
        offset,tail=U.unpack_from(prefix,len(prefix)-4)[0],8
    i=len(prefix)-tail
    need(prefix[i-11]==0xba and prefix[i-6:i-4]==b'\x41\xb8','unbound register import owner/PC')
    owner,pc=U.unpack_from(prefix,i-10)[0],U.unpack_from(prefix,i-4)[0]
    source=pc if role=='bind' else USES.get(pc);need(source in DEFS and owner==DEFS[source][0], 'register import outside permitted use')
    words=[owner,source,*DEFS[source][1:]]+([pc] if role=='invoke' else [])
    stores=b''.join((b'\xc7\x44\x24'+bytes([offset+4*j]) if offset+4*j<=127 else b'\xc7\x84\x24'+U.pack(offset+4*j))+U.pack(word) for j,word in enumerate(words))
    need(bytes(prefix[:i-11]).endswith(saved+stores), 'forged register import word/operand')
    return pc


def read_calls(mx,image,labels,blocks,starts,services,held,names,edges):
    base,n=image.secs['.text'][:2]; text=image.at('.text',base,n)
    by_host={labels['whole::'+b[3].decode('ascii')+'(whole::Client&, unsigned int)'].rva:b for b in blocks}
    wanted={v:k for k,v in labels.items() if k in ('local','stop','init','data','call','current','sig','body','bind','invoke')}
    protected=sorted((labels[k],image.unwind[labels[k]]) for k in ('local','body','sig','bind','invoke','current') if k in labels)
    pst=[x[0] for x in protected]
    counts=Counter(); found={}; guards=set(); dynamic=set(); chosen={}; gateway=[]; internals=Counter()
    ordinals={s:i for i,s in enumerate(names)}
    @lru_cache(maxsize=None)
    def spills(home):return read_slots(text[home-base:home-base+32])
    @lru_cache(maxsize=None)
    def string(va):return cstr(image,va)
    def remember(role,pc,host,at):
        need((role,pc) not in found,'duplicate '+role+f' at {pc:#x}'); found[role,pc]=at
        target=mx.block_at(blocks,starts,pc); need(tuple(target)==by_host[host],f'wrong owner or dispatch block at {pc:#x}')
        if pc in (0x626a39,0x626a40,0x6269e1,0x626b33,0x626b74):chosen[hex(pc)]=hex(at)
    for m in re.finditer(rb'[\xe8\xe9]|\x0f[\x80-\x8f]',text):
        i=m.start(); e=m.end()
        if e+4>n:continue
        dst=base+e+4+I.unpack_from(text,e)[0]; role=wanted.get(dst)
        if not role:
            j=bisect_right(pst,dst)-1
            if j>=0 and dst<protected[j][1]:
                need(pst[j]<=base+i<protected[j][1], 'foreign direct transfer into a service gateway interior')
            continue
        addr=base+i; need(text[i]==0xe8,'non-call direct transfer to '+role)
        ix=bisect_right(image.starts,addr)-1; need(ix>=0,'missing call extent'); host=image.starts[ix]
        need(addr+5<=image.unwind[host], 'call leaves native function')
        if role in ('body','sig'):
            valid=('local','invoke') if role=='body' else ('body',)
            caller=next((k for k in valid if host==labels[k]),None);need(caller,'unexpected gateway caller')
            internals[caller,role]+=1;continue
        if role=='current':
            need(host==labels['body'],'current_thread directly used outside designated dispatcher'); gateway.append(addr);continue
        if role=='stop':
            need(text[i-14:i-11]==b'\x48\x8d\x15' and text[i-7:i-4]==b'\x4c\x8d\x05', 'unbound stop literals')
            ins=string(addr-7+I.unpack_from(text,i-11)[0]); reason=string(addr+I.unpack_from(text,i-4)[0])
            if i>=19 and text[i-19]==0xb9:
                pc=U.unpack_from(text,i-18)[0]; need(pc in held and held[pc][1:]==(ins,reason),'wrong explicit stop')
                remember(role,pc,host,addr)
            elif host in by_host:
                arg=load(spills(host)[1],'p');need(text[i-14-len(arg):i-14]==arg and
                    (ins,reason)==(b'dispatch',b'unaligned instruction') and host not in guards,'detached block default')
                guards.add(host)
            else:
                need(reason in DYNAMIC and reason not in dynamic,'extra or repeated dynamic stop')
                home, form = ('dispatch',b'dispatch') if reason in list_dispatch else (('init',b'CALL') if reason in INIT_GUARDS else ('ret',b'RET'))
                need(host==labels[home] and ins==form, 'wrong dynamic guard owner/mnemonic')
                dynamic.add(reason)
            continue
        need(host in by_host,'guest effect outside active dispatch block'); saved=load(spills(host)[0],'m'); counts[role]+=1
        if role in ('bind','invoke'):
            pc=sealed_text_call(text[i-96:i],saved,role);remember(role,pc,host,addr);continue
        if role=='local':
            pc,ordinal=mx.payload(text,i); k=8 if text[i-3:i]==b'\x45\x31\xc0' else 11
            need(pc in services and ordinal==ordinals[services[pc][0]],'wrong PC/ordinal')
        elif role in ('call','init'):
            owner,pc,target,resume,k=ordinary(text[i-34:i]); need(edges.get(pc)==(target,resume) and
                by_host[host][2]==owner and (pc==INIT_PC)==(role=='init'),'wrong direct call arguments/action')
        else:
            need(text[i-5]==0xba,'missing command-cell PC'); pc=U.unpack_from(text,i-4)[0]; k=5
            need(pc==DATA_PC, 'wrong command-cell PC')
        need(text[i-k-len(saved):i-k]==saved,'not the incoming Client')
        remember(role,pc,host,addr)
    want={('local',pc) for pc in services}|{('stop',pc) for pc in held}|{('data',DATA_PC)}|{('init' if pc==INIT_PC else 'call',pc) for pc in edges}
    want.update(('bind',pc) for pc in DEFS);want.update(('invoke',pc) for pc in USES)
    need(internals=={('local','body'):1,('invoke','body'):1,('body','sig'):1}, 'detached DIRECT/REGISTER gateway or unknown-signature check')
    need(found.keys()==want and guards==by_host.keys() and dynamic==DYNAMIC,'incomplete call, stop or unknown-key guard census')
    return dict(direct=dict(counts),explicit_stops=len(held),block_defaults=len(guards),dynamic_guards=sorted(s.decode() for s in dynamic),
                cut=chosen),found,gateway


list_dispatch = {b'unmapped address',b'unlisted bytes',b'orphan or cross-owner jump',b'opaque register crossed its defining owner'}
INIT_GUARDS = {b'invalid C initializer request',b'initializer requires an ordinary return frame',b'C table or entry frame mismatch'}


def normal_gateway(image, labels):
    va=labels['local']; end=image.unwind[va]; code=bytearray(image.at('.text',va,end-va)); calls=[]
    for m in re.finditer(b'\xe8',code):
        i=m.start()
        if i+5<=len(code):
            dst=va+i+5+I.unpack_from(code,i+1)[0]
            if dst in (labels['step'],labels['body']):calls.append((i,dst))
    need([dst for _,dst in calls]==[labels['step'],labels['body']], 'unbound fused-width-to-Step/body chain')
    for i,_ in calls:code[i+1:i+5]=b'\0'*4
    return sha(code)


def sig_guard(mx,image,labels,names):
    va=labels['sig']; code=bytes(image.at('.text',va,image.unwind[va]-va)); m=mx.ABI.search(code)
    need(m and code.count(b'\x0f\x87')>=1,'missing signature bounds gate'); j=code.index(b'\x0f\x87',m.start(),m.end())+6
    target=va+j+I.unpack_from(code,j-4)[0]; b=bytes(image.at('.text',target,63))
    fixed=('b918000000e8','4889c18b44243c8901488d05','48894108488d05','48894110488d15','31c04189c0e8')
    rule=re.compile(b''.join(re.escape(bytes.fromhex(s))+rb'(.{4})' for s in fixed),re.S)
    m=rule.match(b);need(m,'unknown service does not throw reviewed Blocked')
    values=[target+m.end(i)+I.unpack(m[i])[0] for i in range(1,6)]
    need(values[0]==labels['alloc'] and values[3:]==[labels['blocked'],labels['throw']] and
         cstr(image,values[1])==b'service' and cstr(image,values[2])==b'not a declared direct import', 'unknown service refusal detached')
    return hex(target)


def branch_target(text,base):
    if text[0]==0xe9:return base+5+I.unpack_from(text,1)[0]
    if text[0]==0xeb:return base+2+int.from_bytes(text[1:2],'little',signed=True)
    return base


def frame_finish(image,labels,client,frame,finish):
    home=labels['body']; code=bytes(image.at('.text',home,image.unwind[home]-home))
    spill=bytes.fromhex('48898c24')+client
    need(code[15:15+len(spill)]==spill and code[:3]==b'\x48\x81\xec', 'current arm not using incoming Client spill')
    calls=[m.start() for m in re.finditer(b'\xe8',code) if m.start()+5<=len(code) and home+m.end()+4+I.unpack_from(code,m.end())[0]==labels['frame']]
    need(len(calls)==1,'ambiguous active Frame constructor')
    j=calls[0]; collar=bytes.fromhex('488d8c24')+frame+bytes.fromhex('48894c24')
    need(code[j-1-len(collar):j-1]==collar,'not the checked stack Frame')
    saved=code[j-1:j]; cap=bytes.fromhex('488b5424')+saved+bytes.fromhex('48899424'); start=j+5
    need(code.startswith(cap,start),'finish does not capture the constructed Frame')
    closure=code[start+len(cap):start+len(cap)+4]; pre=bytes.fromhex('488d8c24')+closure
    expected=pre+b'\xe8'+I.pack(labels['finish']-finish-len(pre)-5)+bytes.fromhex('904881c4')+code[3:7]+b'\xc3'
    need(image.at('.text',finish,len(expected))==expected,'not the active ordinary finish/restore/RET')


def dispatch_contract(mx,image,labels,names,gateway,admitted):
    funcs={k:(labels[k],image.unwind[labels[k]]) for k in ('sig','body')}
    # mx.switch needs the matrix reader API, but all reads must use the very same pinned PE.
    class View:
        def read(self,va,n):return image.at('.text',va,n)
        def data(self,va,n):return image.at('.rdata',va,n)
    view=View(); sig=mx.switch(view,funcs,'sig',len(names)); body=mx.switch(view,funcs,'body',len(names))
    default=sig_guard(mx,image,labels,names)
    answer={'unknown_signature':default}
    def arm(index,callee):
        va=body[index];b=bytes(view.read(va,36));m=re.match(rb'\x48\x8b\x8c\x24(.{4})\x48\x8d\x94\x24(.{4})\xe8(.{4})',b,re.S)
        need(m and va+m.end()+I.unpack(m[3])[0]==callee,'wrong Client/Frame forwarding or handler')
        return m[1],m[2],va+m.start(3)-1,branch_target(b[m.end():],va+m.end())
    old=arm(names.index('mutex_create'),labels['mutex'])
    frame_finish(image,labels,old[0],old[1],old[3])
    answer.update(ordinary_finish=hex(old[3]),finish_lambda=hex(labels['finish']))
    if not admitted:
        need(not gateway,'identity has current-thread call');return answer
    n=names.index('current_thread');need(n==len(names)-1 and len(gateway)==1 and n in body and
        list(body.values()).count(body[n])==1,'ambiguous current-thread ordinal/case')
    mx.signature(bytes(view.read(sig[n],30)),0)
    new=arm(n,labels['current'])
    need(new[:2]==old[:2] and new[2]==gateway[0] and new[3]==old[3] and funcs['body'][0]<=new[3]<funcs['body'][1],
         'current-thread Client/Frame/finish misbound')
    answer.update(ordinal=n,case=hex(body[n]),handler=hex(labels['current']),finish=hex(new[3]),signature=hex(sig[n]))
    return answer


DENSE = '9cc741983ce5d2cd2178e1048f6f0fff8efc85a751bb7084bf190bf010cd705e'


def dense_values(cells, block, first, resume, default, *, count=233, holes=152, digest=DENSE):
    # W34's old first arm is 5+7+7+5 = 24 bytes. The only permissible size
    # shift is the checked replacement itself, never a shift inferred from a table entry alone.
    need(len(cells)==count and cells.count(default)==holes and len(set(cells))==count-holes+1 and
         cells.count(first)==cells.count(resume)==1,'missing/aliased case, unknown-key arm or cut')
    delta=resume-first-24
    normalized=b''.join(I.pack(target-block-(delta if target>=resume else 0)) for target in cells)
    need(sha(normalized)==digest, 'dense selector differs at a listed or unaligned key')


def dense_key(code, i, machine, pcs, entry):
    # The all-keys proof depends on using the very index checked by JA.
    # Local spill offsets can move when a stopped arm becomes a returning call.
    head=load(pcs,'a')+b'\x05'+U.pack((-entry)&0xffffffff)
    m=re.match(rb'\x89\xc1\x48\x89\x4c\x24(.)\x2d\xe8\x00\x00\x00\x0f\x87(.{4})'
               rb'\x48\x8b\x4c\x24\1\x48\x8d\x05(.{4})\x48\x63\x0c\x88\x48\x01\xc8\xff\xe0',
               code[i+len(head):i+len(head)+39],re.S)
    need(code.startswith(head,i) and m,'wrong dense-switch key/extent or mismatched reload')
    slot=m[1][0]
    need(0x20<=slot<=0x78 and not slot%8 and slot+8<=min(pcs,machine), 'invalid or aliased dense-switch key')
    return tuple(i+len(head)+m.end(k)+I.unpack(m[k])[0] for k in (2,3))


def case_cut(image,labels,found,admitted):
    va=labels['whole::fn_00626a30(whole::Client&, unsigned int)'].rva; end=image.unwind[va]
    code=bytes(image.at('.text',va,end-va)); machine,pcs,i=read_slots(code)
    # This pinned owner uses a dense subtract/bounds/relative jump table. Key is the incoming PC.
    guard_off,table_off=dense_key(code,i,machine,pcs,0x626a30)
    default,table=va+guard_off,va+table_off
    cells=[table+d for d, in I.iter_unpack(image.at('.rdata',table,233*4))]
    arm=lambda pc:cells[pc-0x626a30]
    a,r,h=map(arm,(0x626a39,0x626a3f,0x626a40)); ml=load(machine,'m')
    def call(start,prefix,dst):
        j=start+len(prefix); expected=prefix+b'\xe8'+I.pack(dst-j-5)
        need(image.at('.text',start,len(expected))==expected,'wrong instruction arm or direct consumer');return j+5
    need(call(arm(0x626a37),ml+b'\xba'+U.pack(0x626a37)+b'\x41\xb8'+U.pack(1)+b'\x41\xb9'+U.pack(4),labels['mask'])==a,'mask not fallthrough')
    if admitted:
        n=found['local',0x626a39]; need(n+5==r and a+len(ml)+11==n, 'current_thread not entered/falling through at selected keys')
    else:need(found['stop',0x626a39]==a+19, 'identity no longer stops at first cut')
    need(call(r,ml+b'\xba'+U.pack(0x626a3f)+b'\x41\xb8'+U.pack(4),labels['push'])==h and
         found['stop',0x626a40]==h+19, 'PUSH does not reach original affinity denial')
    dense_values(cells,va,a,r,default)
    arg=load(pcs,'p'); guard=bytes(image.at('.text',default,len(arg)+19)); g=default+len(arg)
    need(guard.startswith(arg+b'\x48\x8d\x15') and guard[len(arg)+7:len(arg)+10]==b'\x4c\x8d\x05' and
         guard[len(arg)+14]==0xe8 and g+19+I.unpack_from(guard,len(arg)+15)[0]==labels['stop'] and
         cstr(image,g+7+I.unpack_from(guard,len(arg)+3)[0])==b'dispatch' and
         cstr(image,g+14+I.unpack_from(guard,len(arg)+10)[0])==b'unaligned instruction', 'JA does not preserve unknown-PC guard')
    image.immutable([(table,table+4*len(cells)),(va,end)])
    return {'table':hex(table),'first':hex(a),'push':hex(r),'affinity_stop':hex(h),'default':hex(default),'keys':len(cells),'arm_offsets_sha':DENSE}


def physical(mx,tab,graph,root,post,lift,build,idx,blocks,starts,services,held,names,admitted):
    files=graph.active_sources((post/'sources.cmake').read_text('ascii'),(lift/'CMakeLists.txt').read_text('utf8'))
    roots=graph.ninja_sources((build/'build.ninja').read_text('utf8'),files)
    need(roots=={'runtime':lift.as_posix()+'/','generated':post.as_posix()+'/'}, 'stale Ninja root')
    objects,ninja=mx.graph(post,lift,build); objs={k:v.decode() for k,v in objects.items()}
    switch_rows=list(csv.DictReader((post/'switches.tsv').read_text('ascii').splitlines(),delimiter='\t'))
    ev=tab.active_cpp((post/'program.cpp').read_text('ascii'),switch_rows);tab.active_cases(post,ev[0],ev[3],switch_rows)
    data=(build/'skyrace-offline.exe').read_bytes(); image=tab.Image(data)
    map_raw=(build/'skyrace-offline.map').read_bytes(); link=map_raw.decode('utf8')
    linked=tab.physical(image,io.StringIO(link),*ev,objs,build.as_posix())
    need(linked['edges_sha']=='5887e86831f1d3100c0e0c1200a5d580ac66c2ae269a1b981a796d467bcf0a07' and linked['edges']==61385, 'wrong active edge span')
    want={tab.block_symbol(b[3]):('.text',{objs[f'bands/{b[0]&~65535:08x}.cpp']}) for b in ev[0]}
    for key,name in LABEL.items():
        if key=='current' and not admitted:continue
        unit='whole/service.cpp' if key in ('body','sig','local','current','mutex','invoke','frame','finish') else ('whole/program.cpp' if key in ('data','init','ret','dispatch','stop','call') else None)
        want[name]=('.rdata' if key=='blocked' else '.text',{objs[unit]} if unit else None)
    labs=tab.map_labels(io.StringIO(link),image,want,ev[3],objs,build.as_posix());labels={k:labs[n].rva for k,n in LABEL.items() if n in labs}
    labels.update({tab.block_symbol(b[3]):labs[tab.block_symbol(b[3])] for b in ev[0]})
    edgebytes=image.at('.rdata',int(linked['edges_rva'],16),56*linked['edges']);edges={r[0]:r[1:3] for r in mx.EDGE.iter_unpack(edgebytes)}
    report, found, gateway=read_calls(mx,image,labels,blocks,starts,services,held,names,edges)
    slots,dlls=imports(image);need(dlls==idx['link']['imports'], 'host import set differs')
    old=root/'runs/sho-switch-data-913311e'; reference=(old/'INDEX.json').read_bytes()
    need(sha(reference)=='66d81cd0a00f2823e88df9552811933fd468d2cafb93f09ceb14846007a11ab0','wrong W34 host contact seal')
    seal=json.loads(reference); b=(old/'build/skyrace-offline.exe').read_bytes(); m=(old/'build/skyrace-offline.map').read_bytes()
    need(sha(b)==seal['link']['sha256'] and sha(m)==seal['integrity']['build/skyrace-offline.map'], 'sealed host contact reference changed')
    prev=tab.Image(b); oldnames=names_in_text(m.decode(),prev); newnames=names_in_text(link,image)
    prior=contacts(prev,imports(prev)[0],oldnames); active=contacts(image,slots,newnames)
    need(prior==active, 'new or moved host clock/thread/system API contact')
    # Reference gateway must be the actual chosen predecessor, not W34 if W35 added a width-five ordinal.
    base=root/('runs/sho-sync-roots-913311e' if 'semaphore_create' in names else 'runs/sho-matrix-product-913311e' if 'matrix_product' in names else 'runs/sho-switch-data-913311e')
    if base!=old:
        b=(base/'build/skyrace-offline.exe').read_bytes(); m=(base/'build/skyrace-offline.map').read_bytes()
        need(sha(b)==idx['link']['sha256'] and sha(m)==idx['integrity']['build/skyrace-offline.map'],'wrong baseline gateway PE/map')
        prev=tab.Image(b);oldnames=names_in_text(m.decode(),prev)
    ref={k:next(va for va,ns in oldnames.items() if LABEL[k] in ns) for k in ('local','body','step')}
    norm=normal_gateway(prev,ref); need(normal_gateway(image,labels)==norm,'physical prior width/gateway changed')
    report.update(case_cut=case_cut(image,labels,found,admitted),dispatch=dispatch_contract(mx,image,labels,names,gateway,admitted),
                  imports={k:len(v) for k,v in dlls.items()},host_contacts=sum(active.values()),host_contact_sha=sha(repr(sorted(active.items())).encode()),
                  gateway_sha=norm,linked_switches=linked,ninja_sha=ninja,host_sha=sha(data),map_sha=sha(map_raw))
    return report
