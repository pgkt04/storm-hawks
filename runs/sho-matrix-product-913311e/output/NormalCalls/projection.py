"""Physical post-projection only. No emitted sources are imported or evaluated."""
from collections import Counter,defaultdict
from model import digest,hashfile,need,json

def projected_case(before,pc,service,graph):
    key=f'case {pc:#x}:\n// guest {pc:#x} size=5 ops=3 kind='.encode();old=key+f'stop\nreturn stop({pc:#x},"CALL","call-thunk"); // '.encode()+json.dumps(graph,separators=(',',':')).encode()+b'\n';new=key+f'service\nlocal_call(m,{pc:#x},Service::{service});\n'.encode();need(before.count(old)==1,'predecessor case mismatch '+hex(pc));return before.replace(old,new,1)

def full(d,post,z,rows,pin):
    pre=d.cat['files'];after=z['files'];need(set(pre)==set(after),'generated file inventory');bs=defaultdict(list);counts=Counter()
    for pc,o,r,t,sl,s,*ds in rows.values():bs[f'bands/{pc&~65535:08x}.cpp'].append((pc,s));counts[o]+=1
    exceptions=set(bs)|{'functions.tsv','sites.tsv','services.tsv','program.json'}
    for k in set(pre)-exceptions:need(pre[k]==after[k]==hashfile(post/k),'nonselected file drift: '+k)
    for k,changes in bs.items():
        b=(d.base/k).read_bytes();need(digest(b)==pre[k],'baseline band pin')
        for pc,s in changes:b=projected_case(b,pc,s,d.row(pc)[3])
        need(digest(b)==after[k]==hashfile(post/k),'post case delta '+k)
    path='functions.tsv';b=(d.base/path).read_bytes();need(digest(b)==pre[path],'baseline functions pin');header,*body=b.splitlines(keepends=True);new=[];cleared=0
    for line in body:
        key=int(line.partition(b'\t')[0],16);n=counts.pop(key,0)
        if n:
            prefix,_,tail=line.rpartition(b'\t');st=int(tail);need(st>=n,'owner stop underflow');cleared+=st==n;line=prefix+b'\t'+str(st-n).encode()+b'\n'
        new.append(line)
    need(not counts and digest(header+b''.join(new))==after[path]==hashfile(post/path),'nonexact owner delta')
    path='program.json';b=(d.base/path).read_bytes();need(digest(b)==pre[path] and hashfile(post/path)==after[path],'program summary pins');expected=json.loads(b);n=len(rows);expected['kinds']['stop']-=n;expected['kinds']['service']+=n;expected['stops']['call-thunk']-=n;expected['local_effects']+=n;expected['functions_with_stops']-=cleared;need(expected==json.loads((post/path).read_bytes()),'program summary drift')
    if not rows:return
    compiler=z['inputs']['compiler'];old=d.cat['inputs']['compiler'];ledger='runs/sho-matrix-product-913311e/approved.tsv';producer='tools/lift/whole/product_calls.py';gen='tools/lift/whole/generate.py';want=dict(old);want[ledger]=pin;want[producer]=hashfile(d.root/producer);want[gen]=hashfile(d.root/gen);need(compiler==want and {**z['inputs'],'compiler':old}==d.cat['inputs'] and z['space']==d.cat['space'],'unexpected producer/catalog dependency');need(z.keys()==d.cat.keys(),'catalog metadata drift')
