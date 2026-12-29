"""Independent subtraction and named nonlocal counter-witnesses; no discovery grants."""
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
from flow import *
from struct import iter_unpack

# Owner-entry and interior absolute address *coincidences*, conservatively
# adverse even when the referring word might never be a pointer at runtime.
def owner_words(d,frames):
    owners={f['owner'] for f in frames.values()};inside={v:o for a,b,o in d.ranges if o in owners for v in range(a,b+1)};hits=defaultdict(list)
    for shift in range(4):
        end=shift+(len(d.img)-shift)//4*4
        for j,(v,) in enumerate(iter_unpack('<I',memoryview(d.img)[shift:end])):
            if v in inside:hits[inside[v]].append((shift+4*j,v))
    return {p:sorted(hits[f['owner']]) for p,f in frames.items() if f['owner'] in hits}

def literal(d,p,h):
    n=len(bytes.fromhex(h));need(d.row(p)[1]==n and d.bytes(p,n).hex()==h,'changed residual witness '+hex(p))

def roots(d,gr,fs):
    details={};family={}
    # Repeated callers carry a matrix derived from an array index, not a
    # proved heap object. Trace the actual preserved register of each push;
    # don't infer a domain from the fact that the index stride is 64.
    for p,f in fs.items():
        if not 0x5fc540<=f['owner']<=0x5ff960:continue
        o=f['owner'];q=f['pushes'][2];r=pushreg(d,q);need(r in (12,28),'unexpected matrix register');defs0=[v for v in d.byown[o] if v<q and defs(d.row(v)[3],r)];b=d.bytes(defs0[-1]);reg=regname(r)
        if b in (b'\x83\xc3\x50',b'\x83\xc7\x50'):
            at=defs0[-2];g=d.row(at)[3];need(d.row(at)[2]=='MOV' and any(k=='LOAD' for k,_,_ in g) and any(k=='INT_MULT' for k,_,_ in g) and d.bytes(at) in (b'\x8b\x1c\x82',b'\x8b\x1c\x88',b'\x8b\x3c\x82',b'\x8b\x3c\x88'),'indexed table load '+hex(at));a=defs0[-2:];why='indexed pointer LOAD + 0x50'
        else:
            a=defs0[-3:];need(len(a)==3 and d.row(a[0])[2]=='MOV' and d.bytes(a[1]) in (b'\xc1\xe3\x06',b'\xc1\xe7\x06') and d.row(a[2])[2]=='ADD','scaled dynamic matrix');why='data-dependent index << 6 plus borrowed base'
        family[p]=dict(owner=o,register=reg,push=q,producers=[(v,d.bytes(v).hex(),d.row(v)[2]) for v in a],hypothesis=why,parents=sorted(gr.parents[o]),hold='no proved origin/extent of either indexed or borrowed parent object; zero is not arbitrary readable storage')
    # Owner 528790's REP has a literal output structure, no EAX/ESP write.
    p=0x5287d2;o=d.owner(p)
    for v,h in ((0x5287b9,'b910000000'),(0x5287be,'8d7c2430'),(0x5287c2,'8d442430'),(0x5287c6,'f3a5'),(0x5287c8,'8b4d10'),(0x5287cb,'50'),(0x5287cc,'51'),(0x5287cd,'8d542414'),(0x5287d1,'52')):literal(d,v,h)
    need(d.label[0x5287c6][5:7]==['branch','0x5287c6'] and not defs(d.row(0x5287c6)[3],0) and not defs(d.row(0x5287c6)[3],16) and not gr.parents[o],'REP or published issuer changed')
    a,z=d.code;b=d.img;raw=[IMAGEBASE+m.start()+a for m in re.finditer(b'\xe8',b[a:z-4]) if (IMAGEBASE+a+m.start()+5+int.from_bytes(b[a+m.start()+1:a+m.start()+5],'little',signed=True))==o];need(raw==[0x5294e6] and d.owner(raw[0]) is None,'unowned raw caller')
    details[p]=dict(out_delta=0x18,right_delta=0x3c,left='MOV ECX,[EBP+0x10] at 0x5287c8; then PUSH ECX 0x5287cc',issuer=raw,published_parents=[],hold='unpublished caller argument; neither live allocation origin nor proved local')
    # In the sole direct parent of 5e8680, the fourth parameter is a pointer
    # to that parent's stack local, even though the callee obtains it by MOV.
    for v,h in ((0x5e8a01,'8d542450'),(0x5e8a05,'52'),(0x5e8a06,'50'),(0x5e8a07,'51'),(0x5e8a08,'8d542424'),(0x5e8a0c,'52'),(0x5e8a0d,'e86efcffff'),(0x5e8684,'83ec0c'),(0x5e8687,'53'),(0x5e8688,'56'),(0x5e8689,'57'),(0x5e86a6,'8b5c2428')):literal(d,v,h)
    need(gr.parents[0x5e8680]==[(0x5e8a0d,0x5e8a12)],'parent join')
    for p in (0x5e86c0,0x5e86f9,0x5e8726):
        need(pushreg(d,fs[p]['pushes'][2])==12,'wrong matrix push');details[p]=dict(out_delta=0x18,right='EBX from [ESP+0x28] = [owner entry ESP+16] after 12 saved + 12 local and prior stdcall',parent=0x5e8a0d,parent_producer=0x5e8a01,parent_F_delta=0x60,hold='4th caller argument is an enclosing stack local, not heap or current positive delta')
    p=0x5f3e84
    for v,h in ((0x5f3e43,'8b7c2410'),(0x5f3e47,'8bf1'),(0x5f3e5c,'8d5e48'),(0x5f3e65,'83c614'),(0x45e69d,'a1f038a500'),(0x45e6a5,'50'),(0x45e6a6,'e895571900')):literal(d,v,h)
    need([pushreg(d,k) for k in fs[p]['pushes']]==[12,24,28] and (0x45e6a6,0x45e6ab) in gr.parents[0x5f3e40],'object relation');details[p]=dict(out='receiver+0x48',left='receiver+0x14',right='borrowed [entry ESP+4]; one parent LOAD from global cell 0xa538f0',hold='exact same receiver and out-left=0x34 cannot be encoded by two zero deltas')
    p=0x7dc835
    for v,h in ((0x7dc610,'6aff'),(0x7dc612,'681f4d8800'),(0x7dc61d,'50'),(0x7dc61e,'81eccc000000'),(0x7dc624,'53'),(0x7dc625,'55'),(0x7dc626,'56'),(0x7dc627,'57'),(0x7dc62f,'50'),(0x7dc64b,'757b'),(0x7dc6ef,'8bbc24f4000000'),(0x7dc82a,'57'),(0x7dd118,'8d4c2434'),(0x7dd11c,'51'),(0x7dd11d,'57'),(0x7dd11e,'8d542448'),(0x7dd122,'52'),(0x7dd123,'50'),(0x7dd126,'e8e5f4ffff')):literal(d,v,h)
    need(d.label[0x7dc64b][6]=='0x7dc6c8' and (0x7dd126,0x7dd12b) in gr.parents[0x7dc610] and all(not defs(d.row(v)[3],16) for v in d.byown[0x7dc610] if 0x7dc6c8<=v<0x7dc6ef),'borrowed path changed');details[p]=dict(out_delta=0x4c,left_delta=0x80,right='EDI from [ESP+0xf4]; branch 0x7dc64b -> 0x7dc6c8 skips optional calls, entry ESP-0xec, gives borrowed arg [entry ESP+8]',parent=0x7dd126,parent_F_delta=0x50,hold='second word in parent call comes from LEA EDX,[ESP+0x48] after two of four pushes; enclosing local, not proved heap')
    return dict(counterexamples=details,computed_matrix=family)
