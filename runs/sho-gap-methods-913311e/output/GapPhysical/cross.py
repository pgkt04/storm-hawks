"""Compare independent W41 projections to GapLedger output (never import peer code)."""
from pathlib import Path
import hashlib
import json
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
import verify as v


def run(root,peer,report):
    g=root/'runs'/v.W41/'generated';idx=g.parent/'INDEX.json';v.checked(idx,v.W41I);v.checked(g/'generated.json',v.W41C);cat=v.jr(g/'generated.json');v.checked(g/'sites.tsv',v.W41S);guest=(root/'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes();v.need(v.digest(guest)==v.GUEST,'guest');rows,ok,holds=v.trial(root/'runs'/v.W42,guest);ap=(peer/'proposed.tsv').read_bytes();s=v.read_roster(ap,ok);d=v.jr(report);v.need(d['approved_sha']==v.digest(ap) and d['baseline_sha']==[v.W41S,v.W41C,v.W41I],'peer report baseline');states,ordinary,hazards,sites=v.forecast(g,s,rows);v.need(not hazards,'unexpected ledger hold');kinds=dict(v.collections.Counter(x[0] for x in states.values()));v.need(d['kinds']==kinds and d['sites']==len(states),'peer status projection');c=[list(map(hex,r)) for r in ordinary];v.need(c==d['ordinary_added'],'peer call, target or continuation');add=v.extra_blocks(s,rows);before=v.gap_data(g,guest);after=v.subtract(before,add);gh=hashlib.sha256(b'start\tend_exclusive\tbytes\tsha256\n');uh=hashlib.sha256()
    for a,b in after:
        data=guest[a-0x400000:b-0x400000];uh.update(data);gh.update(f'{a:#x}\t{b:#x}\t{len(data)}\t{v.digest(data)}\n'.encode())
    prefix,baseblocks,edges=v.program((g/'program.cpp').read_bytes());bs=sorted(baseblocks+add);es=sorted(edges+[(p,t,r,0,0,0,0) for e,p,t,r in ordinary]);h=hashlib.sha256(prefix)
    for a,b,e,n in bs:h.update(f'Transfer {n}(Client&,u32);\n'.encode())
    h.update(b'static constinit const Block blocks[] = {\n')
    for a,b,e,n in bs:h.update(f'{{{a:#x},{b:#x},{e:#x},&{n}}},\n'.encode())
    h.update(f'}};\nstatic constinit const std::array<CallEdge,{len(es)}> edges{{{{\n'.encode())
    for p,t,r,act,sz,ret,mate in es:
        ext=f',FrameAction::{("open","close")[act-1]},{sz},{ret:#x},{mate:#x}' if act else '';h.update(f'{{{p:#x},{t:#x},{r:#x}{ext}}},\n'.encode())
    h.update(b'}};\nstatic constinit const Program client{0x694faa,blocks,edges};\nconst Program& program() { return client; }\n}\n')
    identities={'sites.tsv':sites,'gaps.tsv':gh.hexdigest(),'unlisted.bin':uh.hexdigest(),'program.cpp':h.hexdigest()}
    for f,p in [('functions.tsv',g/'functions.tsv'),('owners',g.parent/'export/functions.tsv')]:
        head,*old=p.read_bytes().splitlines(keepends=True);extra=[]
        for e in s:
            r=rows[e];hdr=f'{e:08x}\tFUN_{e:08x}\t0\tDEFAULT\t{sum(x[1] for x in r)}\t'.encode()+v.rows_bytes(s[e]);extra.append(hdr+(f'\t{len(r)}\t{sum(len(x[3]) for x in r)}\t0'.encode() if f=='functions.tsv' else b'')+b'\n')
        identities[f]=v.digest(head+b''.join(sorted(old+extra)))
    for k,vv in identities.items():v.need(vv==(d['owners_sha'] if k=='owners' else d['projections'][k]),f'peer {k} mismatch')
    v.need((len(bs),len(es),len(after),sum(b-a for a,b in after))==(d['after']['blocks'],d['edges_after'],d['after']['gaps'],d['after']['unlisted_bytes']),'peer aggregate counts')
    return {'peer_code_sha256':v.digest((peer/'ledger.py').read_bytes()),'peer_report_sha256':v.digest(report.read_bytes()),'proposal':v.digest(ap),'entries':len(s),'sites':len(states),'kinds':kinds,'added_ordinary_calls_with_exact_pc_target_resume':len(c),'residual_gaps':len(after),'identities':identities,'old_functions':len(baseblocks),'new_blocks':len(add),'edges':len(es),'post_exercised':False}
if __name__=='__main__':print(json.dumps(run(Path.cwd(),Path(sys.argv[1]),Path(sys.argv[2])),indent=2))
