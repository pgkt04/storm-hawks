"""Closed compiler byte-record grammar. Field positions follow named, bound records, never search masks."""
from dataclasses import dataclass
import re
import struct
from records import need, one, decorate, SPECIAL

hx = bytes.fromhex
u32 = struct.Struct('<I').pack
i32 = struct.Struct('<i').pack
STOP, BRANCH, RET, MOVE = SPECIAL


def call(sn): return 'call',sn,SPECIAL[sn]


def frame_size(uw):
    need(len(uw)==8 and uw[0]==1 and uw[3]==0 and uw[1]==uw[4],'wrong unwind version/flags/prologue')
    if uw[2]==1:
        need(uw[5]&15==2 and uw[6:]==bytes(2),'not a single UWOP_ALLOC_SMALL')
        f=(uw[5]//16+1)*8
    else:
        need(uw[2]==2 and uw[5]==1,'not a single UWOP_ALLOC_LARGE')
        f=int.from_bytes(uw[6:],'little')*8
        need(f>128,'unexpected large record for small frame')
    need(uw[1]==len(stack_op(f,True)) and f%16==8,'allocation/prologue shape'); return f


def stack_op(n, reserve):
    need(0<n<2**31,'frame extent'); op=b'\xec' if reserve else b'\xc4'
    return b'\x48\x83'+op+bytes([n]) if n<128 else b'\x48\x81'+op+u32(n)


def slot(tag, form, off):
    need(0<=off<2**31 and form in (0x44,0x4c,0x54),'stack field')
    return tag+(bytes((form,0x24,off)) if off<128 else bytes((form+0x40,0x24))+u32(off))


@dataclass(frozen=True)
class Frame:
    size:int
    selector:int

    def __post_init__(self):
        need(self.selector in (56,64) and self.size%16==8,'selector class or frame size')
        ranges=[(0,32),(self.selector,self.selector+8),(self.pc,self.pc+4),(self.client,self.client+8),(self.result,self.result+8)]
        need(all(0<=a<b<=self.size for a,b in ranges) and all(b<=c for (_,b),(c,_) in zip(ranges,ranges[1:])), 'overlapping frame records')
    @property
    def client(self): return self.size-16
    @property
    def pc(self): return self.size-20
    @property
    def result(self): return self.size-8
    def load_client(self): return slot(hx('488b'),0x4c,self.client)
    def load_pc(self): return slot(hx('8b'),0x4c,self.pc)
    def reload(self): return slot(hx('488b'),0x44,self.result)+stack_op(self.size,False)+b'\xc3'
    def store_result(self): return slot(hx('4889'),0x44,self.result)


def prefix(f, start, low, high, default, vector):
    # All literal compiler header bytes are reproduced, including the two label references.
    b=(stack_op(f.size,True)+slot(hx('4889'),0x4c,f.client)+slot(hx('89'),0x54,f.pc)+slot(hx('8b'),0x44,f.pc)
       +b'\x05'+i32(-low)+hx('89c1')+slot(hx('4889'),0x4c,f.selector)+b'\x2d'+u32(high-low)+hx('0f87'))
    b+=i32(default-(start+len(b)+4))+slot(hx('488b'),0x4c,f.selector)+hx('488d05'); ptr=start+len(b)
    return b+i32(vector-(ptr+4))+hx('48630c884801c8ffe0'),ptr


def bind_header(d):
    header=d['header']; size=frame_size(d['unwind']); ref=one(header.ref, 'selector REL32 count')
    need(ref.kind=='vector' and ref.target==d['vector'], 'not the indexed vector reference')
    candidates=[]
    for offset in (56,64):
        if offset + 8 > size - 20:
            continue
        f=Frame(size,offset); code,ptr=prefix(f,header.start,d['low'],d['high'],d['default'],d['vector'])
        if code==header.blob and ptr==ref.pos: candidates.append(f)
    return one(candidates, 'selector does not match exact slot/guard/jump records')


def stop_parts(first, mnemonic, why):
    return [(first+hx('488d15'),('str',mnemonic)),(hx('4c8d05'),('str',why)),(b'\xe8',call(STOP))]


def common(f, a):
    parts,tail=a.pieces()
    need(parts==stop_parts(f.load_pc(),b'dispatch',b'unaligned instruction') and tail==f.reload(),'default body/reload/restore differs')
    place=a.start+len(a.blob)-len(tail)
    return place


def terminal(f, tail, end, reload_rva):
    store=f.store_result(); need(tail.startswith(store), 'return result not stored in frame-8')
    jump=tail[len(store):]
    need((len(jump),jump[:1]) in ((2,b'\xeb'),(5,b'\xe9')), 'terminal result-store/jump not exact')
    need(end+int.from_bytes(jump[1:],'little',signed=True)==reload_rva,'result jump misses common reload')
    return len(jump)-1


HEX=rb'0x[0-9a-f]+'
OP=rb'op_[A-Za-z0-9_]+_[0-9a-f]{16}'
NATIVE=re.compile(rb'('+OP+rb')\(m,('+HEX+rb')((?:,'+HEX+rb'u(?:ll)?)*?)\);')
STOPSTMT=re.compile(rb'return stop\(('+HEX+rb'),"([^"\\]+)","([^"\\]+)"\);(?: // [^\n]*)?')
BRANCHSTMT=re.compile(rb'return branch\(('+HEX+rb'),('+HEX+rb'),('+HEX+rb'),('+OP+rb'|move_string<4>)\(m,('+HEX+rb')\)\);')


def native(stmt, pc):
    m=NATIVE.fullmatch(stmt); need(m and int(m[2],16)==pc, 'native source label')
    return m[1], tuple(int(x.rstrip(b'ul'),16) for x in m[3].split(b',')[1:])


def bound_arm(f,pc,source,arm,reload_rva):
    """Semantic keys only for named compiler fields; all other bytes and reference order retained."""
    _,_,kind,stmt=source; fr,tail=arm.pieces(); end=arm.start+len(arm.blob)
    if kind==b'stop':
        m=STOPSTMT.fullmatch(stmt); need(m and int(m[1],16)==pc and fr==stop_parts(b'\xb9'+u32(pc),m[2],m[3]) and tail==b'', 'stop literal/callee/PC/body mismatch')
        return ('stop',tuple(fr)),0,0
    need(fr and all(v[0]=='call' and b.endswith(b'\xe8') for b,v in fr), 'wrong number/type of compiler action records')
    client=f.load_client(); first,ref=fr[0]; need(first.startswith(client+b'\xba'+u32(pc)), f'case {pc:#x} client/PC positional field')
    chunks=((first[len(client):],ref),*fr[1:])
    if kind==b'native':
        nm,args=native(stmt,pc); need(len(fr)==1 and ref==('call',*decorate(nm,len(args))) and not tail,'native arm boundary or target')
        # Four register arguments include Client and pc. All remaining argument bytes stay opaque and exact.
        outgoing=32+8*max(0,len(args)-2); need(outgoing<=f.selector,'outgoing arguments overlap selector')
        return ('client-native',chunks),0,outgoing
    if kind==b'branch':
        m=BRANCHSTMT.fullmatch(stmt); need(m and int(m[5],16)==pc and len(fr)==2 and fr[1][1]==call(BRANCH),'branch source/relocation mismatch')
        expect=call(MOVE) if m[4]==b'move_string<4>' else ('call',*decorate(m[4],0))
        need(ref==expect,'branch condition reference')
    else:
        need(kind==b'ret' and stmt.startswith(b'return ret(m,'+hex(pc).encode()+b',') and len(fr)==1 and ref==call(RET), 'ret source/relocation mismatch')
    width=terminal(f,tail,end,reload_rva)
    return ('client-transfer',kind,chunks,'result-store',width,'exact-common-reload'),width,32


def witness_form(f, pc, src, arm):
    """Only single-operation zero/one-extra-argument arms belong to this existing W42 family."""
    if src[2]!=b'native':return None
    name,args=native(src[3],pc); fr,tail=arm.pieces()
    if len(args)>1:return None
    need(len(fr)==1 and tail==b'' and fr[0][1]==('call',*decorate(name,len(args))), 'native witness external identity')
    arg=b'' if not args else b'\x41\xb8'+u32(args[0]) if args[0] else hx('31c04189c0')
    expected=f.load_client()+b'\xba'+u32(pc)+arg+b'\xe8'
    if fr[0][0]!=expected:return None
    return 'no-extra' if not args else 'literal-extra' if args[0] else 'zero-extra'
