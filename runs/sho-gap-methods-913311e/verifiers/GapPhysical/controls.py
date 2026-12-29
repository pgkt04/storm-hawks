"""Read-only old-link examples + independent synthetic record mutations. Never execute PE/COFF."""
import hashlib
import json
import re
import struct
import sys
import tempfile
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
import verify as v
from physical import domain,prefix_key
import retained


def test(root,logs):
    rejected={};passed={}
    def no(key,func):
        try:func()
        except ValueError as e:rejected[key]=str(e);return
        raise AssertionError('accepted malformed control: '+key)
    g=root/'runs'/v.W41/'generated';old=root/'runs'/v.W40;w=g.parent;b=w/'build';v.checked(w/'INDEX.json',v.W41I);ix=v.jr(w/'INDEX.json');v.checked(b/'skyrace-offline.exe',ix['link']['sha256']);v.checked(b/'skyrace-offline.map',ix['integrity']['build/skyrace-offline.map']);v.checked(g/'generated.json',v.W41C);cat=v.jr(g/'generated.json');s,m,sec=v.symbols(b/'skyrace-offline.map');pe=v.Image((b/'skyrace-offline.exe').read_bytes());en=pe.unwind()
    pf,blocks,edges=v.program((g/'program.cpp').read_bytes());v.table(pe,s,m,blocks,edges);v.gate(pe,s);passed['whole_table']=[len(blocks),len(edges)]
    # Mutate only comparison data, never a file or PE instruction.
    bb=blocks.copy();a,z,e,n=bb[0];bb[0]=(a,z-1,e,n);no('narrower member',lambda:v.table(pe,s,m,bb,edges));bb[0]=(a,z,0,n);no('orphan alias',lambda:v.table(pe,s,m,bb,edges));nn=m.copy();nn[n]=m[blocks[1][3]];no('borrowed function RVA',lambda:v.table(pe,s,nn,blocks,edges));no('removed edge',lambda:v.table(pe,s,m,blocks,edges[:-1]));ee=edges.copy();j=next(i for i,edge in enumerate(ee) if edge[3]);ee[j]=(*ee[j][:3],0,0,0,0);no('frame payload loss',lambda:v.table(pe,s,m,blocks,ee))
    bad=s.copy();bad['whole::stop']=s['whole::ret'];no('redirected default stop',lambda:v.gate(pe,bad));bad=s.copy();bad['whole::program']=s['whole::dispatch'];no('unbound main accessor',lambda:v.gate(pe,bad))
    sample={17:[[17,21]],42:[[42,44],[45,49]]};wire=v.H+b'0x11\t00000011-00000014\n0x2a\t0000002a-0000002b;0000002d-00000030\n';assert v.read_roster(wire,sample)==sample;assert v.read_roster(v.H,sample)=={};passed['header_and_split_valid']=True
    no('overclaimed hole',lambda:v.read_roster(wire.replace(b'0000002b;0000002d-',b''),sample));no('partial final line',lambda:v.read_roster(wire[:-1],sample));no('duplicates',lambda:v.read_roster(wire+wire[len(v.H):],sample));no('noncanonical entry',lambda:v.read_roster(wire.replace(b'0x11',b'0x011'),sample));no('select unknown',lambda:v.read_roster(wire.replace(b'0x2a',b'0x2b'),sample));no('concealed CR',lambda:v.read_roster(wire.replace(b'\n',b'\r\n'),sample))
    assert v.subtract([(16,32)],[(18,20,0,''),(25,29,0,'')])==[(16,18),(20,25),(29,32)];no('clipped gap',lambda:v.subtract([(16,32)],[(15,20,0,'')]));no('overlapping selected ranges',lambda:v.subtract([(16,32)],[(18,21,0,''),(20,24,0,'')]))
    # Abstract label/status rows only, no invented operation is interpreted.
    with tempfile.TemporaryDirectory(dir=logs) as tmp:
        a=Path(tmp)/'before';p=Path(tmp)/'after';left=b'0x10\t1\t0\t0x10\tA\tstop\t\tclosed\n';right=left.replace(b'0x10',b'0x20');insert=b'0x18\t1\t0\t0x18\tITEM\tnative\t\t\n';a.write_bytes(v.HS+left+right);allowed={24:(24,[24,1,'ITEM',[]])}
        def trial(data):p.write_bytes(data);return v.split_delta(a,p,allowed)
        assert trial(v.HS+left+insert+right)=={24:('native',None,'')};passed['signed_old_stop_and_new_case']=True
        no('old stop withdrawal',lambda:trial(v.HS+left.replace(b'stop',b'native')+insert+right));no('late insertion',lambda:trial(v.HS+left+right+insert));no('service permission',lambda:trial(v.HS+left+insert.replace(b'native',b'service')+right));no('missing new case',lambda:trial(v.HS+left+right));no('swapped old record',lambda:trial(v.HS+right+insert+left));no('unbound added target',lambda:trial(v.HS+left+insert.replace(b'\t\t\n',b'\t0x20\t\n')+right))
    heads=v.prior_headers(pe,m,b,sec,g);c=v.Coff(b,sec,'00400000.cpp.obj',pe);rg=(g/'bands/00400000.cpp').read_bytes();v.need(v.digest(rg)==cat['files']['bands/00400000.cpp'],'source seal');reports={}
    for nm in ['fn_00401710','fn_00401730']:
        member=next(i[0] for i in v.MEMBER.finditer(rg) if i[1]==nm.encode());segments=member.split(b'\ncase ')[1:];calls=[];cases=[]
        for seg in segments:
            pc=int(seg.split(b':',1)[0],16);stmt=seg.splitlines()[2];names=[x.decode() for x in re.findall(rb'\b('+v.OP+rb')\(',stmt)]
            if stmt.startswith(b'return '):names.append(stmt.split(b' ',1)[1].split(b'(',1)[0].decode());
            assert names;calls.extend(names);cases.append((pc,len(names)))
        calls+=['stop'];start=m[nm];end=en[start];refs,places=c.prove(nm,start,end,s,calls);nt,unique,lits,dest=c.constants(refs,cases,start,end,places,heads);reports[nm]=[len(cases),len(calls),nt,unique,len(lits)];no('mismatched callee '+nm,lambda:c.prove(nm,start,end,s,['forbidden']+calls[1:]));no('off-by-one case '+nm,lambda:c.constants(refs,[(cases[0][0]+1,cases[0][1])]+cases[1:],start,end,places,heads));no('unmatched selector template '+nm,lambda:c.constants(refs,cases,start,end,places,set()))
        rr=v.operands.requests(member,dest,pe,places,{pc:(('branch' if n==2 else 'other'),None,'') for pc,n in cases});proof=v.operands.witnesses(pe,m,sec,b,g,rr);assert set(proof)=={pc for pc,n in cases};no('unbound physical argument '+nm,lambda:v.operands.receipt(pe,dest[0],places[:1],[0x1234abcd]))
    # A genuine old npos read remains in the preserved projection but cannot
    # prove a newly ordinary member. Reject even if its entry pointer is real.
    nm='fn_004017c0';no('prior local data role cannot underwrite new ordinary member',lambda:c.prove(nm,m[nm],en[m[nm]],s,['ret','stop']))
    passed['real_prior_members']=reports
    ob=old/'build';v.checked(old/'INDEX.json',v.W40I);oi=v.jr(old/'INDEX.json');v.checked(ob/'skyrace-offline.exe',oi['link']['sha256']);v.checked(ob/'skyrace-offline.map',oi['integrity']['build/skyrace-offline.map']);_,om,osec=v.symbols(ob/'skyrace-offline.map');op=v.Image((ob/'skyrace-offline.exe').read_bytes());passed['paired_W40_W41_changed_link']=retained.projection(ob,b,op,pe,osec,sec,om,m,{0x400000,0x660000,0x730000,0x810000});
    passed['validated_immutable_effect_code']=v.kernels.compare(ob,b,op,pe)
    return {'positive':passed,'rejected':rejected,'negative_count':len(rejected),'new_client_executed':False}
if __name__=='__main__':print(json.dumps(test(Path.cwd(),Path(sys.argv[1])),indent=2))
