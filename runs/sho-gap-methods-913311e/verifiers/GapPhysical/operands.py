"""Static C++-argument literal receipts, anchored to real relocation offsets and old arm bytes."""
import bisect
import collections
import re
import struct
from physical import Coff,need

NUM=re.compile(rb'0x[0-9a-f]+');EXT=re.compile(rb'\b(op_[A-Z0-9_]+_[0-9a-f]{16})\(');CASES=re.compile(rb'^case (0x[0-9a-f]+):\n// guest [^\n]+\n([^\n]+)',re.M)


def key(stmt):
    words={}
    def sub(m):
        v=int(m[0],16)
        # An immediate is not an address. Retain small encodings verbatim;
        # require a matching dword placement for every larger literal in both
        # arms, even if the old operand was well below the guest image base.
        if v<128:return m[0]
        return b'$'+str(words.setdefault(v,len(words))).encode()
    return NUM.sub(sub,stmt),tuple(words)


def receipt(pe,start,places,words):
    # Match positions relative to a typed external relocation, not to machine state.
    end=places[-1];buf=pe.span(start,end-start,'.text');result=[]
    for w in words:
        need(w<=0xffffffff,'unreviewed non-dword source literal');p=struct.pack('<I',w);arr=[];i=-1
        while (i:=buf.find(p,i+1))>=0:
            addr=start+i;z=bisect.bisect_left(places,addr)
            if (z and places[z-1]+4>addr) or places[z]<addr+4:continue
            # One preceding tag byte + distance + ordinal tie the emitted field to
            # the exact argument placement of the same old statement grammar.
            if i:arr.append((z,places[z]-addr,buf[i-1]))
        need(arr,'source argument absent from physical arm');result.append(tuple(arr))
    return tuple(result)


def requests(member,dest,pe,places,expected):
    pcs=list(CASES.finditer(member));prev=0;out=[]
    for m in pcs:
        pc=int(m[1],16);k,words=key(m[2]);n=2 if expected[pc][0]=='branch' else 1;sel=places[prev:prev+n];prev+=n
        out.append((pc,k,receipt(pe,dest[pc-int(pcs[0][1],16)],sel,words)))
    return out


def witnesses(pe,syms,sections,build,gen,requests):
    if not requests:return {}
    from verify import MEMBER
    pending=collections.defaultdict(set);proof={};lookup=collections.defaultdict(list)
    for pc,k,r in requests:pending[k].add(r);lookup[k,r].append(pc)
    # Visit nearby bands first; inspect only seals and static record members.
    allbands={k[0].split('.')[0] for k in sections};focused={f'{pc & ~65535:08x}' for pc,k,r in requests}
    for band in sorted(focused)+sorted(allbands-focused):
        if not pending:break
        c=Coff(build,sections,band+'.cpp.obj',pe);off,rr,rk=c.sec['.text'];ro,rs,sk=c.sec['.rdata'];base=c.sections['.text'][0];rb=c.sections['.rdata'][0];content=(gen/'bands'/(band+'.cpp')).read_bytes()
        for m in MEMBER.finditer(content):
            if not pending:break
            nm=m[1].decode();start=syms[nm];ix=bisect.bisect_left(rk,start-base)
            if ix>=len(rr) or not start<base+rr[ix][0]<start+110:continue
            at,j,t=rr[ix];name,_,sec=c.sym[j]
            if (name,t)!=(b'.rdata',4) or c.secno.get(sec)!='.rdata':continue
            add=struct.unpack_from('<i',c.b,off+at)[0];ji=bisect.bisect_left(sk,add)
            if ji>=len(rs) or rs[ji][0]!=add or rs[ji][2]!=4 or c.sym[rs[ji][1]][0]!=b'.text':continue
            cases=list(CASES.finditer(m[0]));lo=int(cases[0][1],16);hi=int(cases[-1][1],16);span=hi-lo+1
            if ji+span>len(rs) or rs[ji+span-1][0]!=add+4*(span-1):continue
            buf=pe.span(rb+add,4*span,'.rdata')
            for old in cases:
                k,words=key(old[2]);want=pending.get(k)
                if not want:continue
                pc=int(old[1],16);arm=rb+add+struct.unpack_from('<i',buf,4*(pc-lo))[0];n=1+int(old[2].startswith(b'return branch('));i=bisect.bisect_left(rk,arm-base);places=[]
                for p,j,t in rr[i:i+10]:
                    if c.sym[j][2]==0:places.append(base+p)
                    if len(places)==n:break
                if len(places)!=n or not 0<places[-1]-arm<180:continue
                try:match=receipt(pe,arm,places,words)
                except ValueError:continue
                if match in want:
                    for np in lookup[k,match]:proof[np]=pc
                    want.remove(match)
                    if not want:del pending[k]
    need(not pending,'missing sealed old operand placement for '+','.join(hex(p) for p,k,r in requests if p not in proof));return proof
