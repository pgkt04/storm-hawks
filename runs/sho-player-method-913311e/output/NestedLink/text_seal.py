"""Whole linked host .text comparison using map coordinates and literal linker-field records.
Reject unfamiliar changes. No instruction is run, decoded into effects, or emulated.
"""
from bisect import bisect_right
from collections import Counter
import struct
from physical import need,rel,u32

def primary(k):return k[0].startswith((b'generated/bands/',b'generated/operations/')) and k[1]==b'.text'

def coords(im,parts):
    lo,hi,_=im.sections[b'.text'];return sorted((a,n,(k,j)) for k,ls in parts.items() for j,(a,n) in enumerate(ls) if lo<=a<hi and n)

def groups(im):
    pe=u32(im.b,60);o=pe+24;rights=tuple((k,u32(im.b,o+240+40*i+36)) for i,k in enumerate(im.sections));return (u32(im.b,o+16),struct.unpack_from('<II',im.b,o+112+12*8),rights,im.b[pe+22:pe+24],im.b[o+32:o+40],im.b[o+68:o+72])

def envelope(b,q):
    # (field-width, trailing immediate-width, class). Only complete typed field forms;
    # retain ordinary absolute data, literals, opcodes and stack slots byte for byte.
    if q>=1 and b[q-1] in (0xe8,0xe9):return 0,'direct'
    if q<2:return None
    op,m=b[q-2:q];
    if m&0xc7!=5:return None
    if op in (0x87,0x8d,0x8b,0x89,0x8a,0x88,0x03,0x0b,0x23,0x2b,0x33,0x39,0x3b,0x63,0xff):return 0,'rip'
    if op in (0x80,0x83,0xc6) or op==0xf6 and m==5:return 1,'rip+imm8'
    if op in (0x81,0xc7) or op==0xf7 and m==5:return 4,'rip+imm32'
    if q>=3 and b[q-3]==0x0f and (0x90<=op<=0x9f or op in (0x10,0x11,0x28,0x29,0x2e,0x2f,0x54,0x57,0x58,0x59,0x5c,0x5e,0x65,0x66,0x6e,0x6f,0x7f,0xaf,0xb1,0xb6,0xb7,0xbe,0xbf,0xdb,0xdf,0xef,0xfd,0xfe)):return 0,'rip-extended'
    return None

def diff_span(b,c,lo,lo2,n,origin,origin2,maps,counts):
    # Coordinates, not an interpreter: nonrelocation bytes must match. For every changed word
    # require one and only one admissible field offset and correspondingly relocated target.
    if b[lo:lo+n]==c[lo2:lo2+n]:return
    i=0;last=0
    while i<n:
        if b[lo+i]==c[lo2+i]:i+=1;continue
        candidates=[]
        for j in range(max(last,0,i-3),min(i+1,n-3)):
            typ=envelope(b,lo+j)
            if typ is None or typ!=envelope(c,lo2+j):continue
            tail,kind=typ
            if j+4+tail>n:continue
            a=origin+j+4+tail+struct.unpack_from('<i',b,lo+j)[0];z=origin2+j+4+tail+struct.unpack_from('<i',c,lo2+j)[0]
            if maps(a,z,kind):candidates.append((j,kind))
        need(len(candidates)==1,f'unexplained or ambiguous physical text change at {origin+i:#x}: {b[max(lo,lo+i-8):lo+i+8].hex()} / {c[max(lo2,lo2+i-8):lo2+i+8].hex()} ({candidates})');j,kind=candidates[0];counts[kind]+=1;last=i=j+4

def seal(old,new,oldmap,newmap,oldparts,newparts,chosen):
    im,_,sy=old;im2,_,sy2=new;og,oi,*of=groups(im);ng,ni,*nf=groups(im2);need(of==nf and oi[1]==ni[1] and im.base==im2.base,'linked entry/header/import contract drift');oldsy,oldby=oldmap;newsy,_=newmap
    old_ranges=sorted((a,a+n,k,j) for k,ls in oldparts.items() for j,(a,n) in enumerate(ls) if n);starts=[a for a,_,_,_ in old_ranges];oldcomplete=coords(im,oldparts);newcomplete=coords(im2,newparts);need([k for _,_,k in oldcomplete]==[k for _,_,k in newcomplete],'different executable contributor or link order');a1=oldcomplete[-1][0]+oldcomplete[-1][1];a2=newcomplete[-1][0]+newcomplete[-1][1];_,end1,_=im.sections[b'.text'];_,end2,_=im2.sections[b'.text'];need(end1-a1==end2-a2,'host thunk section extent changed');cache={}
    def mapped(a,z,mode):
        if mode=='direct' and not im.sections[b'.text'][0]<=a<end1:return False
        if a in cache:return cache[a]==z
        n={newsy[k] for k in oldby.get(a,()) if k in newsy}
        if len(n)==1:
            v=n.pop();cache[a]=v;return v==z
        if oi[0]<=a<oi[0]+oi[1]:return z-ni[0]==a-oi[0]
        if a1<=a<end1:return z-a2==a-a1
        i=bisect_right(starts,a)-1
        if i<0:return False
        lo,hi,k,j=old_ranges[i]
        if a>=hi or k not in newparts or len(newparts[k])<=j:return False
        q,n=newparts[k][j]
        return hi-lo==n and a-lo==z-q
    need(mapped(og,ng,'direct'),'different linked process entry');prev,prev2=im.sections[b'.text'][0],im2.sections[b'.text'][0];counts=Counter();usage=Counter()
    for (a,n,(k,_)),(z,size,_) in zip(oldcomplete,newcomplete):
        for x,begin,end in ((im,prev,a),(im2,prev2,z)):
            gap=end-begin;need(0<=gap<16 and x.b[begin-x.shift:end-x.shift]==b'\xcc'*gap,'hidden extra executable text contribution')
        prev,prev2=a+n,z+size
        if primary(k):continue
        need(n==size,'non-generated executable contributor changed size: '+repr(k));diff_span(im.b,im2.b,a-im.shift,z-im2.shift,n,a,z,mapped,counts);usage['frozen_non_primary_contributions']+=1;usage['non_primary_bytes']+=n
    diff_span(im.b,im2.b,a1-im.shift,a2-im2.shift,end1-a1,a1,a2,mapped,counts)
    # Thunk tail is compiler-independent: ordered 16-aligned 6-byte IAT field records, surrounded by fixed linker fill.
    for x,at,stop,iat in ((im,a1,end1,oi),(im2,a2,end2,ni)):
        b=x.b;pos=at-x.shift;limit=stop-x.shift;refs=[]
        while pos<limit:
            if b[pos]==0xcc:pos+=1;continue
            need((pos+x.shift)%16==0 and limit-pos>=6 and b[pos:pos+2]==b'\xff\x25','unsigned thunk tail');va=rel(b,pos+2,x.shift);need(iat[0]<=va<iat[0]+iat[1] and (va-iat[0])%8==0,'unbound import thunk');refs.append(va-iat[0]);pos+=6
        if x is im:expected=refs
        else:need(refs==expected,'thunk order/target drift')
    need(len(im2.ends)==len(im.ends)+int(chosen),'unwind interval cardinality');usage.update({'thunks':len(expected),'old_unwind_intervals':len(im.ends),'post_unwind_intervals':len(im2.ends),'startup_rva':ng,'remaining_text_bytes':usage['non_primary_bytes']+end1-a1});usage['frozen_rel32_records_compared']=sum(counts.values());return dict(usage)
