"""Entirely invented two-layout COFF/PE fixtures. The buffers are only compared, never loaded."""
import json
from pathlib import Path
import struct
import sys
from tempfile import TemporaryDirectory
sys.path.insert(0,str(Path(__file__).resolve().parent))
from records import PE,Map,gather,need,source
from inspect_frames import compare_member

H=bytes.fromhex
I=lambda n: struct.pack('<I',n)
S=lambda n: struct.pack('<i',n)
A=0x2a0; member=b'fn_000002a0'; stem=b'00000000.cpp.obj'
TX,RD,XD,PD=0x1000,0x4000,0x4300,0x5000
STOP=b'_ZN5whole4stopEjPKcS1_'; BR=b'_ZN5whole6branchEjjjb'; RET=b'_ZN5whole3retERNS_6ClientEjhj'
LABELS={STOP:b'whole::stop(unsigned int, char const*, char const*)',BR:b'whole::branch(unsigned int, unsigned int, unsigned int, bool)',RET:b'whole::ret(whole::Client&, unsigned int, unsigned char, unsigned int)'}


def compiled(name,narg):
    sym=b'_ZN5whole'+str(len(name)).encode()+name+b'ERNS_6ClientEj'+b'y'*narg
    label=b'whole::'+name+b'(whole::Client&, unsigned int'+b', unsigned long long'*narg+b')'
    return sym,label


def toy_coff(sections,member_sym,extern):
    names=[b'.text',b'.rdata',b'.xdata',b'.pdata']; syms=[(n,0,i+1) for i,n in enumerate(names)]; syms.append((member_sym,0,1));syms.extend((s,0,0) for s in extern)
    ids={s:i for i,(s,_,_) in enumerate(syms)}; hs=[]; data=bytearray(); start=20+40*len(names)
    for n in names:
        buf,rows=sections[n]; raw=start+len(data);data+=buf;rp=start+len(data)
        for pos,s,t in rows:data+=struct.pack('<IIH',pos,ids[s],t)
        flags=0x60500020 if n==b'.text' else 0x40300040
        hs.append(struct.pack('<8sIIIIIIHHI',n,0,0,len(buf),raw,rp,0,len(rows),0,flags))
    sym=start+len(data); pool=bytearray(4)
    for s,val,sid in syms:
        if len(s)>8:
            tag=bytes(4)+I(len(pool));pool+=s+b'\0'
        else:tag=s
        data+=struct.pack('<8sIhHBB',tag,val,sid,0,2,0)
    pool[:4]=I(len(pool)); return struct.pack('<HHIIIHH',0x8664,len(names),0,sym,len(syms),0,0)+b''.join(hs)+data+pool


def toy_pe(text,ro,pd):
    # Three minimal section records and the exception-directory pair suffice; not an executable fixture.
    opts=240; nt=0x80; opt=nt+24; data=bytearray(0x200);data[:2]=b'MZ';struct.pack_into('<I',data,60,nt);data[nt:nt+4]=b'PE\0\0'
    struct.pack_into('<HHIIIHH',data,nt+4,0x8664,3,0,0,0,opts,0);struct.pack_into('<H',data,opt,0x20b);struct.pack_into('<II',data,opt+112+3*8,PD,len(pd))
    for i,(s,rva,buf,flags) in enumerate(((b'.text',TX,text,0x60000000),(b'.rdata',RD,ro,0x40000000),(b'.pdata',PD,pd,0x40000000))):
        off=len(data); struct.pack_into('<8sIIIIIIHHI',data,opt+opts+40*i,s,len(buf),rva,len(buf),off,0,0,0,0,flags);data+=buf
    return bytes(data)


def toy(directory,small,fault=''):
    if small:
        uw=H('0104010004c20000'); front=H('4883ec6848894c2458895424548b442454'); spill=H('48894c2438'); uns=H('488b4c2438');cli=H('488b4c2458');pcslot=H('8b4c2454'); result=H('4889442460');reload=H('488b4424604883c468c3')
    else:
        uw=H('0107020007011300'); front=H('4881ec9800000048898c2488000000899424840000008b842484000000');spill=H('48894c2440');uns=H('488b4c2440');cli=H('488b8c2488000000');pcslot=H('8b8c2484000000');result=H('4889842490000000');reload=H('488b8424900000004881c498000000c3')
    if fault=='unwind flags':uw=bytes([9])+uw[1:]
    if fault=='unwind allocation':uw=uw[:5]+bytes([0xa2])+uw[6:]
    if fault=='client home':front=front.replace(H('48894c2458'),H('48894c2454'))
    if fault=='pc source reload':front=front[:-1]+bytes([front[-1]-4])
    if fault=='selector reload':uns=uns[:-1]+b'\x40'
    if fault=='both selector fields':spill=spill[:-1]+b'\x30';uns=uns[:-1]+b'\x30'
    raw=bytearray(); actions=[]; labels=dict(LABELS); strings={}; armpos={}; cases=[]; terminal=[]
    def tag(b):raw.extend(b)
    def internal(size):p=len(raw);raw.extend(bytes(size));return p
    def ref(s):
        p=len(raw);actions.append((p,s));raw.extend(bytes(4));return p
    def string(s):strings[s]=None;ref(('literal',s))
    def absolute(pc):return hex(pc).encode()
    def case(pc,kind,stmt):armpos[pc]=len(raw);cases.append(b'case '+absolute(pc)+b':\n// guest '+absolute(pc)+b' size=2 ops=1 kind='+kind+b'\n'+stmt+b'\n')
    def stopcode(prefix,m,w):
        tag(prefix+H('488d15'));string(m);tag(H('4c8d05'));string(w);tag(b'\xe8');ref(STOP)
    def native(pc,name,args,extra,change=False):
        sy,lab=compiled(name,len(args)); labels[sy]=lab; code=name+b'(m,'+absolute(pc)+b''.join(b','+absolute(i)+b'u' for i in args)+b');';case(pc,b'native',code)
        client=cli[:-1]+b'\x48' if fault=='arm client offset' and change else cli
        tag(client+b'\xba'+I(pc+int(fault=='arm selector PC' and change))+extra+b'\xe8');ref(sy)
        if fault=='trailing fresh action' and change:tag(b'\xe8');ref(sy)
        if fault=='extra opaque byte' and change:tag(b'\x90')
    tag(front+b'\x05'+S(-A+int(fault=='selector low'))+H('89c1')+spill+b'\x2d'+I(14+int(fault=='selector high'))+H('0f87'));default_place=internal(4)
    tag(uns+H('488d05'));vec=ref(('vector',));tag(H('48630c884801c8ffe0') if fault!='opaque header byte' else H('48630c884801c8ffe1'))
    donor=b'op_MOV_0101010101010101';fresh=b'op_MOV_0202020202020202';donor1=b'op_ADD_0303030303030303';aligned=b'op_MOVAPS_0404040404040404';cond=b'op_JZ_0505050505050505';wide=b'op_MOV_0606060606060606'
    native(A,donor,(),b'')
    if small:native(A+2,fresh,(),b'',True)
    else:
        case(A+2,b'stop',b'return stop(0x2a2,"MOV","unknown-thread-field");');stopcode(b'\xb9'+I(A+2),b'MOV',b'unknown-thread-field')
    native(A+4,donor1,(7,),H('41b8')+I(7))
    if small:native(A+6,aligned,(37,),H('41b8')+I(38 if fault=='fresh literal' else 37))
    else:
        case(A+6,b'stop',b'return stop(0x2a6,"MOVAPS","sse-packed-memory");');stopcode(b'\xb9'+I(A+6),b'MOVAPS',b'sse-packed-memory')
    case(A+8,b'branch',b'return branch(0x2a0,0x2a4,0x2ac,'+cond+b'(m,0x2a8));');sy,lab=compiled(cond,0);labels[sy]=lab;tag(cli+b'\xba'+I(A+8)+b'\xe8');ref(sy)
    tag(H('4188c14180e101b9')+I(A)+b'\xba'+I(A+4+int(fault=='unplanned branch literal'))+H('41b8')+I(A+12)+b'\xe8');ref(BR)
    tag(result[:-1]+b'\x58' if fault=='result store' else result);bw=1 if fault=='terminal width' else 4;tag(b'\xeb' if bw==1 else b'\xe9');terminal.append((internal(bw),bw))
    case(A+10,b'ret',b'return ret(m,0x2aa,0x4u,0x0u);');tag(cli+b'\xba'+I(A+10)+H('41b8040000004531c9e8'));ref(RET);tag(result+b'\xeb');terminal.append((internal(1),1))
    native(A+12,wide,(1,2,3),H('41b80100000041b90200000048c74424')+bytes([40 if fault=='outgoing slot' else 32])+I(4 if fault=='unplanned immediate' else 3))
    case(A+14,b'stop',b'return stop(0x2ae,"dispatch","invented-hold");');stopcode(b'\xb9'+I(A+14),b'dispatch',b'invented-hold')
    default=len(raw); stopcode(pcslot[:-1]+b'\x58' if fault=='default pc' else pcslot,b'unhandled' if fault=='default diagnostic' else b'dispatch',b'unaligned instruction'); common=len(raw)
    if fault=='result reload':reload=reload.replace(H('488b442460'),H('488b442458'))
    if fault=='frame restore':reload=reload.replace(H('4883c468'),H('4883c458'))
    tag(reload)
    raw[default_place:default_place+4]=S(default-default_place-4+int(fault=='default label'))
    for p,width in terminal:
        dest=common+(1 if fault=='reload interior' else -1 if fault=='before reload' else 0); raw[p:p+width]=(dest-p-width).to_bytes(width,'little',signed=True)
    # Materialize independent COFF and linked fields for every typed relocation.
    text=bytearray(raw); rcode=[]; count=15;rd=bytearray(4*count);linked_rd=bytearray(rd);rtab=[]
    for s in strings:
        strings[s]=len(rd); rd+=s+b'\0';linked_rd+=s+b'\0'
    copy_label=len(rd)
    if fault=='literal alias split':rd+=b'dispatch\0';linked_rd+=b'dispatch\0'
    for i in range(count):
        off=armpos.get(A+i,default)
        if fault=='hole target' and i==1:off=armpos[A]
        if fault=='case alias' and i==4:off=armpos[A+2]
        if fault=='unbound label byte' and i==8:off+=1
        rd[4*i:4*i+4]=I(off+4*i+4+int(fault=='vector object addend' and i==2));linked_rd[4*i:4*i+4]=S(TX+off-RD)
        rtab.append((4*i,b'.text',3 if fault=='vector relocation type' and i==2 else 4))
    ext={s:TX+0x800+16*i for i,s in enumerate(labels)}
    for p,token in actions:
        if isinstance(token,tuple):
            addr=0 if token[0]=='vector' else strings[token[1]]
            if fault=='literal alias split' and p>=default and token==('literal',b'dispatch'):addr=copy_label
            target=RD+addr;objname=b'.rdata'
        else:
            addr=0;target=ext[token];objname=token
        if fault=='redirected external' and token==compiled(fresh,0)[0]:target=ext[compiled(donor,0)[0]]
        raw[p:p+4]=I(addr);text[p:p+4]=S(target-TX-p-4);rcode.append((p,objname,4))
    if fault=='unchanged COFF byte':raw[0]^=1
    if fault=='text relocation type':rcode[0]=(*rcode[0][:2],3)
    if fault=='unbound constant':linked_rd[strings[b'dispatch']]^=1
    msy,mlabel=compiled(member,0);unwind=uw;pend=I(0)+I(len(raw))+I(0)
    sects={b'.text':(raw,rcode),b'.rdata':(rd,rtab),b'.pdata':(pend,[(0,b'.text',3),(4,b'.text',3),(8,b'.xdata',3)]),b'.xdata':(unwind,[])}
    if fault=='pdata wrong symbol':sects[b'.pdata'][1][2]=(8,b'.text',3)
    path=directory/'fixture'/'bands'/stem.decode();path.parent.mkdir(parents=True,exist_ok=True);path.write_bytes(toy_coff(sects,msy,ext))
    io=bytearray(0x1000);io[:len(text)]=text;ro=bytearray(0x308);ro[:len(rd)]=linked_rd;ro[0x300:0x308]=uw if fault!='xdata object mismatch' else bytes(8)
    pe=PE(toy_pe(io,ro,I(TX)+I(TX+len(text))+I(XD)))
    maptext=bytearray()
    for n,r in ((b'.text',TX),(b'.rdata',RD),(b'.xdata',XD),(b'.pdata',PD)):
        maptext+=b'%08x %08x  4 fixture/bands/%s:(%s)\n'%(r,len(sects[n][0]),stem,n)
    for r,lab in [(TX,mlabel),*((ext[s],v) for s,v in labels.items())]:maptext+=b'%08x 00000000  0 %s\n'%(r,lab)
    if fault=='callee map alias':maptext+=b'%08x 00000000  0 wrong_label\n'%ext[compiled(fresh,0)[0]]
    mp=Map(bytes(maptext),{stem}); src=source(b'Transfer '+member+b'([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\n'+b''.join(cases)+b'default: return stop(pc,"dispatch","unaligned instruction");\n}\n}\n',member)
    return gather(directory,mp,pe,stem,member,src)


CASES={
    'unwind flags':'unwind version', 'unwind allocation':'selector does not match', 'client home':'selector does not match',
    'pc source reload':'selector does not match', 'selector reload':'selector does not match', 'both selector fields':'selector does not match',
    'selector low':'selector does not match', 'selector high':'selector does not match', 'opaque header byte':'selector does not match',
    'default label':'selector does not match','arm client offset':'client/PC','arm selector PC':'client/PC',
    'fresh literal':'missing complete predecessor','extra opaque byte':'native arm boundary','trailing fresh action':'native arm boundary',
    'unplanned branch literal':'unchanged arm differs','result store':'result not stored','terminal width':'unchanged arm differs',
    'unplanned immediate':'unchanged arm differs','outgoing slot':'unchanged arm differs','default pc':'default body',
    'default diagnostic':'default body','result reload':'default body','frame restore':'default body','reload interior':'misses common',
    'before reload':'misses common','hole target':'hole labels','case alias':'duplicated, permuted','unbound label byte':'native arm boundary',
    'vector object addend':'unbound vector slot','vector relocation type':'wrong section relocation','redirected external':'wrong call destination',
    'unchanged COFF byte':'opaque span','text relocation type':'REL32 type','unbound constant':'bound literal',
    'pdata wrong symbol':'wrong section relocation','xdata object mismatch':'COFF/PE UNWIND_INFO','callee map alias':'wrong call destination',
    'literal alias split':'relocation label split','literal alias merge':'relocation label merged',
}


def run():
    with TemporaryDirectory(dir=Path(__file__).resolve().parent) as w:
        p=Path(w);old=toy(p,False);new=toy(p,True);positive,changes=compare_member(member,old,new,{A+2},[])
        need(changes=={A+2,A+6} and positive['unplanned']==6 and positive['W45']['terminal_REL8']==positive['W45']['terminal_REL32']==1,'bad invented positive control')
        refusals={}
        for case,wanted in CASES.items():
            before=toy(p,False,'literal alias split') if case=='literal alias merge' else old
            try:compare_member(member,before,toy(p,True,case),{A+2},[])
            except ValueError as error:
                need(wanted in str(error),f'wrong negative-control path {case!r}: {error}');refusals[case]=str(error)
            else:raise ValueError('unrejected negative control: '+case)
    return dict(invented_positive='8 cases, 7 holes, 2 changed, 2 distinct exact exit widths',negatives=len(refusals),refusals=refusals)

if __name__=='__main__':print(json.dumps(run(),indent=2,sort_keys=True))
