"""Independent stream projection of ledger, owner totals and program/catalog symbol manifest."""
import collections
import hashlib
import json


def metadata(api,base,blocks,roles,allops,new):
    h=hashlib.sha256();owner_changes=collections.Counter();stops=collections.Counter();ns=0;held=[];symbols=b''.join(n.encode()+b'\n' for *_,n in blocks)+b''.join(n+b'\n' for n in sorted(allops.keys()|new.keys()));orig=b''.join(n.encode()+b'\n' for *_,n in blocks)+b''.join(n+b'\n' for n in sorted(allops));api.need((base/'link_symbols.txt').read_bytes()==orig,'old physical roster is not linked source manifest')
    with (base/'sites.tsv').open('rb') as f:
        h.update(next(f))
        for line in f:
            if b'\tstop\t' not in line:h.update(line);continue
            a,sz,n,ow,mn,kind,target,reason=line[:-1].split(b'\t');pc=int(a,16)
            if pc in roles:
                api.need(kind==b'stop' and not target,'transfer in writable set');line=b'\t'.join((a,sz,n,ow,mn,b'native',b'',b''))+b'\n';ns+=1
                if ow:owner_changes[int(ow,16)]+=1
            else:
                stops[reason.decode()]+=1
                if reason==b'unknown-thread-field':held.append(hex(pc))
            h.update(line)
    fh=hashlib.sha256();cleared=0
    with (base/'functions.tsv').open('rb') as f:
        fh.update(next(f))
        for line in f:
            pc=int(line.partition(b'\t')[0],16)
            if pc in owner_changes:
                bef,was=line.rsplit(b'\t',1);left=int(was)-owner_changes[pc];api.need(left>=0,'owner underflow');cleared+=(left==0);line=bef+b'\t'+str(left).encode()+b'\n'
            fh.update(line)
    st=json.loads((base/'program.json').read_bytes());st['kinds']['native']+=ns;st['kinds']['stop']-=ns;st['instruction_bodies']+=len(new);st['stops']=dict(stops.most_common());st['functions_with_stops']-=cleared
    return {'link_symbols.txt':api.digest(symbols),'sites.tsv':h.hexdigest(),'functions.tsv':fh.hexdigest(),'program.json':api.digest((json.dumps(st,indent=2)+'\n').encode())},st,held
