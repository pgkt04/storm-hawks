"""Supplemental width-vs-address audit, independently consumes the signed primary origin packet. No guest evaluation."""
import bisect
from collections import Counter
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import sys

def pin(path,h):
    b=path.read_bytes()
    if hashlib.sha256(b).hexdigest()!=h:raise ValueError('digest '+str(path))
    return b

def audit(root,packet):
    proof=json.loads(pin(packet,'0ae0a58339d4e98af53bcfd4d020d6c429463c97fc370b506cc1fb562a758ff3'));starts={}
    for d in proof['scans']['domains']:
        for mode,base in [('VA',0),('hypothetical RVA numeral',0x400000)]:
            if base and not d['rva_shapes_also_scanned']:continue
            lo=int(d['start'],16)-base;starts.setdefault(lo,[]).append((mode,d['name'],d['start']))
    boundaries=sorted(starts);pat=re.compile(rb'\["ram",(\d+),(\d+)\]');l=pin(root/'runs/sho-script-owners-913311e/export/indexed/sho.text.jsonl.gz',proof['input_digests']['listing']);out=[];widths=Counter();n=0
    access=re.compile(rb'\["(LOAD|STORE)",(?:null|\[[^\[\]]+\]),\[(\[[^\[\]]+\]),\["(\w+)",');access_counts=Counter();literal_overlaps=[]
    for line in gzip.GzipFile(fileobj=io.BytesIO(l)):
        n+=1;matches=set()
        if b'"LOAD"' in line or b'"STORE"' in line:
            occurrences=0;literal=False
            for am in access.finditer(line):
                op,space,pointer_space=am.groups();occurrences+=1
                if space!=b'["space","ram",0]':raise ValueError('unrecognized LOAD/STORE space')
                access_counts[op.decode()+':'+pointer_space.decode()]+=1;literal|=pointer_space==b'const'
            if occurrences!=line.count(b'["LOAD",')+line.count(b'["STORE",'):raise ValueError('unparsed access record')
            if literal:
                pc,_,_,ops=json.loads(line)
                for idx,(op,d,inputs) in enumerate(ops):
                    if op not in ('LOAD','STORE') or inputs[1][0]!='const':continue
                    a=inputs[1][1];w=(d if op=='LOAD' else inputs[2])[2]
                    for domain in proof['scans']['domains']:
                        for base in ((0,0x400000) if domain['rva_shapes_also_scanned'] else (0,)):
                            lo=int(domain['start'],16)-base;hi=int(domain['end_exclusive'],16)-base
                            if a<hi and lo<a+w:literal_overlaps.append((pc,idx,op,a,w,domain['name'],base))
        for m in pat.finditer(line):
            v,w=map(int,m.groups());widths[w]+=1;i=bisect.bisect_right(boundaries,v)
            if i<len(boundaries) and boundaries[i]<v+w:matches.add((v,w))
        if not matches:continue
        pc,size,mne,ops=json.loads(line)
        for j,(op,o,ins) in enumerate(ops):
            for k,node in enumerate([o,*ins],-1):
                if not node or node[0]!='ram' or tuple(node[1:]) not in matches:continue
                v,w=node[1:];i=bisect.bisect_right(boundaries,v)
                while i<len(boundaries) and boundaries[i]<v+w:
                    for mode,name,source_lo in starts[boundaries[i]]:
                        role='typed transfer destination; no memory extent' if k==0 and op in ('CALL','CBRANCH','BRANCH') else 'RAM storage (HOLD)'
                        out.append({'source':hex(pc),'mnemonic':mne,'op':op,'op_index':j,'input_or_minus1_for_output':k,'size':w,'numeral':hex(v),'boundary_numeral':hex(boundaries[i]),'interpretation':mode,'area':name,'watched_VA_start':source_lo,'role':role})
                    i+=1
    if n!=1422697 or widths!=Counter({1:1067,2:67,4:268693,8:392}):raise ValueError('typed scope changed')
    bs=pin(root/'runs/sho-backward-methods-913311e/generated/sites.tsv',proof['input_digests']['baseline_sites']);keys={z[k] for z in out for k in ('source','numeral')};sites={}
    for ln in io.BytesIO(bs):
        pc=ln.split(b'\t',1)[0].decode('ascii');
        if pc in keys:sites[pc]=ln.rstrip(b'\n').decode('ascii').split('\t')
    for o in out:
        src=sites[o['source']];actual=sites.get(o['numeral']);o['source_site']=src;o['actual_target_site']=actual
        if 'no memory extent' not in o['role'] or not actual or src[5]!='branch' or src[6]!=o['numeral']:raise ValueError('unexplained spatial overlap: '+str(o))
    if literal_overlaps:raise ValueError('literal LOAD or STORE interval intersects watched domain: '+repr(literal_overlaps))
    return {'input_primary':packet.name,'rows':n,'RAM_width_counts':widths,'overlaps':out,'actual_memory_overlaps':0,'LOAD_STORE_pointer_space_counts':access_counts,'literal_LOAD_STORE_overlaps':literal_overlaps,'authority':False}

if __name__=='__main__':
    if len(sys.argv)!=3:raise SystemExit('usage: overlaps.py ROOT W40_PRIMARY_RECEIPT')
    print(json.dumps(audit(Path(sys.argv[1]),Path(sys.argv[2])),sort_keys=True,indent=2))
