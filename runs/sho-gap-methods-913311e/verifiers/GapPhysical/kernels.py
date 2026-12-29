"""Exact same-object PE readback for old operation kernels and handwritten runtime TUs."""
import bisect
import re
import struct
from physical import relative,need
from retained import names_by_rva


def maps(build):
    row=re.compile(rb'([0-9a-f]+) ([0-9a-f]+) +[0-9]+ +([^ ].*):\(([^()]+)\)');segments=[];code={};mp=build/'skyrace-offline.map'
    for raw in mp.open('rb'):
        m=row.fullmatch(raw.rstrip(b'\r\n'))
        if not m:continue
        va,size=int(m[1],16),int(m[2],16);path,section=m[3].decode(),m[4].decode()
        if not size:continue
        key=re.sub(r'/runs/sho-(?:player-method|backward-methods|gap-methods)-913311e/', '/runs/PREV/',path)
        segments.append((va,va+size,key,section))
        if section=='.text' and (re.fullmatch(r'CMakeFiles/skyrace-offline\.dir/whole/[^/]+\.cpp\.obj',path) or re.search(r'/generated/operations/[0-9a-f]\.cpp\.obj$',path)):
            need(key not in code,'duplicate immutable TU');code[key]=(va,size,path)
    segments.sort();return code,segments,[s[0] for s in segments],names_by_rva(mp)


def import_slots(pe):
    imports=pe.imports();va,n=pe.dirs[1];out={}
    for ild,stamp,fwd,dll,first in pe.records(va,n//20,'<IIIII'):
        if not dll:break
        label=pe.cstr(dll)
        for i,name in enumerate(imports[label]):out[first+8*i]=('import-slot',label,name)
    return out


def tag(r,segments,starts,names,pe,iat):
    if r in names:return names[r]
    if r in iat:return iat[r]
    if pe.secs['.text'][0]<=r<=pe.secs['.text'][1]-6:
        z=pe.span(r,6,'.text');slot=relative(z,r,2)
        if z[:2]==b'\xff\x25' and slot in iat:return ('bound import veneer',iat[slot])
    i=bisect.bisect_right(starts,r)-1
    need(i>=0 and segments[i][0]<=r<segments[i][1],'unmapped immutable code reference');a,b,p,s=segments[i];return (p,s,r-a)


def compare(ob,nb,op,np):
    ac,aseg,ast,an=maps(ob);bc,bseg,bst,bn=maps(nb);need(set(ac)==set(bc) and len(ac)>=18,'kernel/runtime object roster');total=refs=0
    oi=import_slots(op);ni=import_slots(np)
    for key,(old,size,oldpath) in ac.items():
        new,ns,newpath=bc[key];oldp=(ob/oldpath).resolve();newp=(nb/newpath).resolve();need(oldp.is_relative_to(ob.resolve()) and newp.is_relative_to(nb.resolve()),'kernel object outside build');obj=oldp.read_bytes();need(size==ns and newp.read_bytes()==obj,'changed native object '+key)
        need(struct.unpack_from('<H',obj)[0]==0x8664 and obj[20:28]==b'.text\0\0\0','kernel primary section');sz,raw,rp,_,nr=struct.unpack_from('<IIIIH',obj,36);need(sz==size,'kernel extent')
        if nr==65535 and struct.unpack_from('<I',obj,56)[0]&0x1000000:nr=struct.unpack_from('<I',obj,rp)[0]-1;rp+=10
        ao=op.span(old,size,'.text');bo=np.span(new,size,'.text');last=0
        for i in range(nr):
            where,sym,t=struct.unpack_from('<IIH',obj,rp+10*i);need(t==4 and last<=where<=size-4 and ao[last:where]==bo[last:where]==obj[raw+last:raw+where],'changed immutable linked code '+key)
            ov=relative(ao,old,where);nv=relative(bo,new,where);need(tag(ov,aseg,ast,an,op,oi)==tag(nv,bseg,bst,bn,np,ni),'kernel/effect callee or local constant changed '+key);last=where+4;refs+=1
        need(ao[last:]==bo[last:]==obj[raw+last:raw+size],'changed immutable code tail '+key);total+=size
    return {'identical_coff_objects':len(ac),'linked_primary_text_bytes':total,'bound_relocations':refs}
