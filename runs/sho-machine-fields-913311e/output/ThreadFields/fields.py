"""W45. Compare inert labels, literal operands and static graph arcs only."""
import argparse
import gzip
import hashlib
import json
from pathlib import Path
import struct
import sys

sys.path.insert(0,str(Path(__file__).resolve().parent))
from flow import Graph, BASE, IMAGE, SITES, CAT, INDEX, addr, hx, need, pinned, rows
from planning import anchors, contacts, detached

OPERANDS='8210bfd6149b25a54ee90cf6f958171418200c0b07d9ee45e8ebecf69d55ba10'
LISTING='fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
WIDTHS='dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
BANDS='5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
CANON=b'pc\towner\tindex\tslot\tvector_reg\tindex_reg\tblock_reg\n'
RAM=['space','ram',0]
ALIGNED={0x7fa999,0x7fa99c,0x7fa9a0,0x7fa9a4,0x7faa30}


def words(n):
    return ['register',n,4]


def observations(base):
    data = pinned(base.parent/'output/TlsShape/operands.tsv',OPERANDS)
    held={addr(row['vector_load']):addr(row['w5_owner']) for row in rows(data) if row['adjacent_slot_load']=='-' and row['w5_owner']!='-'}
    need(len(held)==9,'owned candidate count')
    return held


def graph_operands(base,g,candidates,pe):
    d=base.parent/'export/indexed'
    listing=pinned(d/'sho.text.jsonl.gz',LISTING)
    widths=pinned(d/'sho.text.jsonl.gz.widths',WIDTHS)
    source={}; owners=set(candidates.values())
    bands={pc&0xffff0000 for pc in candidates}
    for band in rows(pinned(d/'sho.text.jsonl.gz.tsv',BANDS)):
        if addr(band['band_va']) not in bands:
            continue
        start,sz,w,n=map(int,(band['file_offset'],band['compressed_bytes'],band['widths_offset'],band['widths_bytes']))
        end=w+n
        for line in gzip.decompress(listing[start:start+sz]).splitlines():
            pc=int(line[1:line.index(b',')]); n=line.count(b'["space","ram",0]')
            if g.own[g.index[pc-BASE]] in owners:
                p,size,form,ops=json.loads(line)
                mem=[(c,x,a) for c,x,a in ops if c in ('LOAD','STORE')]
                need(pc==p and len(mem)==n and all(a[0]==RAM for _,_,a in mem),'memory operands')
                source[p]=(form,ops,pe[p-BASE:p-BASE+size].hex(),widths[w:w+n].hex())
            w+=n
        need(w==end,'sidecar boundary')
    return source


def find_triple(pc,o,src,g):
    f,ops,raw,sel=src[pc]
    need(f=='MOV' and sel=='04' and ops[0][2]==[words(272),['const',44,4]],'FS shape')
    vector=ops[-1][1]
    group=[p for p in sorted(src) if pc-16<=p<=pc+24 and g.own[g.index[p-BASE]]==o]
    indexes=[p for p in group if src[p][1][0][2]==[['ram',0xa6b0f4,4]]]
    need(len(indexes)==1,'single index')
    idx=indexes[0];index=src[idx][1][0][1]
    for s in group:
        f,ops,_,sel=src[s]
        if s<=max(pc,idx) or f!='MOV' or len(ops)!=4 or ops[0][0]!='INT_MULT':
            continue
        tmp,ea,val,b=[x[1] for x in ops]
        need(sel=='04' and ops==[['INT_MULT',tmp,[index,['const',4,4]]],['INT_ADD',ea,[vector,tmp]],['LOAD',val,[RAM,ea]],['COPY',b,[val]]],'slot use')
        regs=(vector[1],index[1],b[1])
        need(all(x==words(x[1]) and x[1] in range(0,32,4) for x in (vector,index,b)),'gpr triple')
        return (pc,o,idx,s,*regs)
    raise ValueError('missing local slot '+hex(pc))


def fields(form,ops,r,selector):
    # Direct base + literal displacement, unused unique names left as given.
    if not ops or ops[0][0]!='INT_ADD' or ops[0][2][0]!=words(r):
        return None
    _,ea,(_,d)=ops[0]
    if d[0]!='const' or d[2]!=4 or ea[0]!='unique':
        return None
    mem=[(c,out,a) for c,out,a in ops if c in ('LOAD','STORE') and a[1]==ea]
    if not mem:
        if form=='LEA' and ops[-1][0]=='COPY' and ops[-1][2]==[ea]:
            return {'offset':hex(d[1]),'role':'address-only','destination':hex(ops[-1][1][1])}
        return None
    sizes={out[2] if c=='LOAD' else a[2][2] for c,out,a in mem}
    need(len(sizes)==1 and selector=='04'*len(mem),'unverified field selector')
    n=sizes.pop();need(n in (1,4) and 0<=d[1]<=104-n,'TLS extent')
    return {'offset':hex(d[1]),'width':n,'role':''.join(c[0] for c,_,_ in mem)}


def touches(node,r):
    return node and node[0]=='register' and node[1]<r+4 and r<node[1]+node[2]


def trace(g,src,start,o,r,projection=False):
    """Stop at first full/partial def, transfer or explicit barrier. No inferred ABI.

    Projection also catalogues lexical continuations across a call or call stop;
    those rows are not evidence that the pointer remains available there.
    """
    work=[g.index[start-BASE]+1];seen=set();reads={};ends={}
    while work:
        i=work.pop()
        if i in seen:
            continue
        seen.add(i);p=g.pc[i];a=hex(p)
        if p not in src or g.own[i]!=o:
            ends[a]='outside';continue
        form,ops,raw,sel=src[p]
        if any(touches(b,r) for _,_,args in ops for b in args):
            field=fields(form,ops,r,sel)
            reads[a]={'form':form,'raw':raw,'selector':sel,**(field or {'role':'other-explicit-read'})}
        defs=[dest for _,dest,_ in ops if touches(dest,r)]
        if defs:
            ends[a]='overwrite' if defs[0]==words(r) else 'partial'; continue
        if p in g.stops or form=='CALL':
            if projection and form=='CALL' and g.own[i+1]==o and p+len(raw)//2==g.pc[i+1]:
                work.append(i+1);continue
            ends[a]=g.stops.get(p,'call-boundary');continue
        if g.jmp[i]:
            work.append(g.jmp[i])
        if g.linear[i]:
            work.append(i+1)
        elif not g.jmp[i]:
            ends[a]='terminal'
    return {'reads':reads,'ends':ends}


def inspect(g,src,row,can,cut):
    p,o,index,slot,v,i,b=row
    inst=g.index[p-BASE];owner=g.index[o-BASE]
    callers=g.inbound[o]
    rec={'triple':list(map(hex,row)),'caller_sites':hx(callers),
         'owner_roles':sorted(k for k,vv in g.roles.items() if o in vv),
         'owner_reaches':{name:inst in g.walk([owner],can,cut,liberal) for name,liberal in [('matched',False),('liberal',True)]}}
    rec['live']={label:trace(g,src,slot,o,r) for label,r in [('block',b),('index',i),('vector',v)] if label=='block' or r!=b}
    rec['lexical_block']=trace(g,src,slot,o,b,True)
    rec['addresses']={pc:trace(g,src,addr(pc),o,addr(field['destination'])) for pc,field in rec['live']['block']['reads'].items() if field['role']=='address-only'}
    rec['stores_between'] = hx(x for x,(_,ops,_,_) in src.items() if min(p,index)<x<slot and any(code=='STORE' for code,_,_ in ops))
    rec['unproved_stores'] = [q for q in rec['stores_between'] if src[addr(q)][0]!='PUSH']
    return rec


def roster(raw,trs):
    lines=raw.splitlines(keepends=True)
    need(lines and lines[0]==CANON,'noncanonical selection header')
    known={('\t'.join(map(hex,rec))+'\n').encode('ascii'):p for p,rec in trs.items()}
    pcs=[]
    for line in lines[1:]:
        need(line in known and (not pcs or pcs[-1]<known[line]),'noncanonical selection row')
        pcs.append(known[line])
    return set(pcs)


def post(args,approved):
    # Independent exact W42 site comparison, no authority over linked output.
    changed=set()
    with (args.baseline/'sites.tsv').open('rb') as f,(args.post/'sites.tsv').open('rb') as after:
        for old,new in zip(f,after,strict=True):
            if old==new:
                continue
            cols=old[:-1].split(b'\t');p=addr(cols[0])
            reason=b'unknown-thread-field' if p in approved else b'sse-packed-memory'
            need(p in approved|ALIGNED and cols[5:]==[b'stop',b'',reason] and new==b'\t'.join(cols[:5])+b'\tnative\t\t\n','unexpected classification change')
            changed.add(p)
    need(changed==approved|ALIGNED,'missing approved sites')
    for name in ('services.tsv','switches.tsv'):
        need((args.baseline/name).read_bytes()==(args.post/name).read_bytes(),'changed '+name)
    def edges(path):
        return (path/'program.cpp').read_bytes().split(b'> edges{{\n')[1].split(b'}};\n')[0]
    need(edges(args.baseline)==edges(args.post),'changed call graph')
    return hx(changed)


def roles_for(g,pcs):
    return {k:hx(v&pcs) for k,v in g.roles.items() if k!='owner' and v&pcs}


def stress(g,p,can,cut):
    out={}
    for name,liberal in [('matched',False),('liberal',True)]:
        labels=g.walk(g.labels([p]),can,cut,liberal); pcs=g.addresses(labels)
        out[name]={'labels':len(labels),'roles':roles_for(g,pcs),'barriers':{hex(q):g.stops[q] for q in sorted(pcs&g.stops.keys()) if g.index[q-BASE] not in g.candidates-cut}}
    return out


def analyze(args):
    need((args.baseline_sha,args.baseline_catalog_sha,args.baseline_index_sha)==(SITES,CAT,INDEX),'W42 only')
    candidates=observations(args.baseline)
    g=Graph(args.root,args.baseline,candidates)
    pe=pinned(args.root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE)
    need(struct.unpack_from('<6I',pe,0x992e68-BASE)==(0xa75000,0xa75068,0xa6b0f4,0x8a68e8,0,0) and pe[0x8a68e8-BASE:0x8a68ec-BASE]==bytes(4),'TLS metadata')
    anchors(g,args.root,args.baseline)
    inventory=detached(g,args.baseline,pe)
    src=graph_operands(args.baseline,g,candidates,pe)
    triples={p:find_triple(p,o,src,g) for p,o in candidates.items()}
    pre=g.returns(g.candidates);need(sum(pre)==796729,'signed return census')
    shots={p:inspect(g,src,row,pre,g.candidates) for p,row in triples.items()}
    possible={p:row for p,row in triples.items() if not shots[p]['unproved_stores']}
    approved=roster(pinned(args.approved,args.approved_sha),possible)
    selected=g.labels(approved);cut=g.candidates-selected
    after=g.returns(cut,pre)
    resume={hex(g.pc[i]):hex(g.pc[i+1]) for i,flag in enumerate(g.call) if flag and not pre[g.jmp[i]] and after[g.jmp[i]]}
    gained={g.pc[i] for i in range(len(pre)) if after[i] and not pre[i]}
    result={'scope':'W42 static label graphs and direct literal field observations only; no dispatch clearance.',
            'approved':hx(approved),'before_returns':sum(pre),'after_returns':sum(after),'gained_returnable':hx(gained),'new_resume_witness':resume,
            'vectors':{hex(p):obj for p,obj in shots.items()},'roots':{},'optional':inventory,
            'origins':contacts(g,pe,pre,after,cut)}
    for p,shot in shots.items():
        single=g.candidates-g.labels([p]);alone=g.returns(single,pre)
        shot['isolated_hypothesis']=stress(g,p,alone,single)
        shot['isolated_return_gain']=sum(alone)-sum(pre)
    for k,root in sorted(g.roles.items()):
        seeds=g.labels(root)
        report={'seeds':len(root),'labels':len(seeds)}
        for name,liberal in [('matched',False),('liberal',True)]:
            before=g.walk(seeds,pre,g.candidates,liberal)
            now=g.walk(seeds,after,cut,liberal)
            need(before<=now,'lost old paths')
            add=g.addresses(now-before)
            report[name]={'count':len(before),'old_hits':hx(g.addresses(before&g.candidates)),
                          'post_hits':hx(g.addresses(now&g.candidates)),'added':len(add),'added_roles':roles_for(g,add),
                          'added_stops':hx(add&g.stops.keys()-approved),
                          'added_label_sha':hashlib.sha256(b''.join(struct.pack('<I',p) for p in sorted(add))).hexdigest()}
            del before,now
        result['roots'][k]=report
    need([result['roots'][k][mode]['count'] for k in ('activation','constructor','handler','installer-owner') for mode in ('matched','liberal')]==[1363,1398,55128,60539,107724,112399,487305,555603],'prior graph cardinalities')
    if args.post:
        result['post']=post(args,approved)
    return result


def main():
    parser=argparse.ArgumentParser(allow_abbrev=False)
    for name in ('root','baseline','approved','post'):
        parser.add_argument('--'+name,required=name!='post',type=Path)
    for name in ('baseline-sha','baseline-catalog-sha','baseline-index-sha','approved-sha'):
        parser.add_argument('--'+name,required=True)
    print(json.dumps(analyze(parser.parse_args()),indent=2,sort_keys=True))


if __name__=='__main__':
    main()
