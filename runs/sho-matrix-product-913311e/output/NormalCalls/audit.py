"""Independent normal-call local bound; requires a separately sealed approval for any post."""
import sys
from pathlib import Path
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE))
from ingress import *
from adjudicate import owner_words, roots
from projection import full
import argparse
PROLOGUES={ # (aligned reserve row, save PUSHes through end of prologue)
 0x432e60:(0x432e66,(0x432e69,0x432e6a)),0x505020:(0x505026,(0x50502c,0x50502d,0x505038)),
 0x536a20:(0x536a26,(0x536a2c,0x536a2d,0x536a33)),0x537ae0:(0x537ae6,(0x537af1,0x537af2,0x537b29)),
 0x555cc0:(0x555cc9,(0x555ccf,0x555cd6,0x555cd7)),0x80dec0:(0x80dec6,(0x80decc,0x80decd,0x80dee2)),
 0x60dd50:(0x60dd56,(0x60dd59,0x60dd5a,0x60dd5b))}

def nominal(d,f):
    o=f['owner'];sub,saves=PROLOGUES[o];need(d.bytes(o,6)==b'\x55\x8b\xec\x83\xe4\xf0','aligned local prologue');need(d.row(sub)[2]=='SUB' and d.bytes(sub)[:2] in (b'\x83\xec',b'\x81\xec'),'SUB ESP frame');reserve=int.from_bytes(d.bytes(sub)[2:],'little');need(['INT_SUB',ESP,[ESP,['const',reserve,4]]] in d.row(sub)[3],'typed frame reservation');
    for p in saves:need(pushreg(d,p) in (12,20,24,28),'nonvolatile save')
    low=12+4*len(saves);hi=low+reserve
    need(all(low<=a and a+n<=hi for a,n in zip(f['args'],WIDTH) if type(a)==int),'operand extent outside nominal locals')
    return dict(owner=o,reserve_at=sub,reserve=reserve,saves=saves,F_local_lower=low,F_local_end=hi)

def refs(d,f):
    p=f['pc']+5;offset=12;found={};barrier=None
    while d.owner(p)==f['owner']:
        _,n,form,g=d.row(p);lab=d.label[p]
        if lab[5]!='native':barrier=(p,lab[5]);break
        addrs={tuple(ESP):offset}
        for op,out,inp in g:
            if op=='INT_ADD' and inp[0][0]=='const' and inp[1]==ESP:addrs[tuple(out)]=offset+inp[0][1]
            if op in ('STORE','LOAD') and tuple(inp[1]) in addrs:
                dis=addrs[tuple(inp[1])];w=(out if op=='LOAD' else inp[-1])[2]
                for i,(a,nbytes) in enumerate(zip(f['args'],WIDTH)):
                    if type(a)==int and overlaps(a,nbytes,dis,w):found.setdefault(i,(p,op,dis,w))
            if form=='LEA' and op=='COPY' and tuple(inp[0]) in addrs:
                dis=addrs[tuple(inp[0])]
                for i,(a,nbytes) in enumerate(zip(f['args'],WIDTH)):
                    if type(a)==int and a<=dis<a+nbytes:found.setdefault(i,(p,'LEA',dis,nbytes))
        if defs(g,16):
            if form=='PUSH':offset-=4
            elif form=='POP':offset+=4
            else:barrier=(p,'stack expression');break
        p+=n
    return dict(first_operand_contacts=found,linear_cut=barrier)

def adjacency(d,f):
    pc=0x60ddaa;region=d.window(pc,6,3);need(tuple(d.bytes(p).hex() for p in region)==('8d4c2410','8d7314','51','83c308','53','56','e8278f0800','56','56','e8148f0800'),'adjacent vector packet');ea=['register',12,4];si=['register',24,4];g=d.row(0x60dda1)[3];u=g[0][1];need(g==[['INT_ADD',u,[ea,['const',20,4]]],['COPY',si,[u]]],'output from old base');need(['INT_ADD',ea,[ea,['const',8,4]]] in d.row(0x60dda5)[3] and [pushreg(d,p) for p in (0x60dda4,0x60dda8,0x60dda9)]==[4,12,24],'left from same base');need(d.row(0x60dd65)[3]==[['COPY',ea,[['register',4,4]]]],'preserved base root');need(d.bytes(0x60dd90)==b'\xeb\x0b' and d.label[0x60dd90][6]==hex(0x60dd9d) and d.bytes(0x60dd9b)==b'\xf3\xa5' and not defs(d.row(0x60dd9b)[3],12),'join origin');return dict(held='zero deltas do not enforce the same live object and +12 relation',right=28,output='B+20',input='B+8',base='EBX before 0x60dda1',receiver_copy=0x60dd65,join=0x60dd9d,normal_return=0x60ddaf,next_pushes=[0x60ddaf,0x60ddb0],next_stop=0x60ddb1,nominal=nominal(d,f))

def certificate(d,f):
    a=f['first'];pc=f['pc'];z=pc+5+d.row(pc+5)[1];seq=d.byown[f['owner']];rg=seq[bisect_left(seq,a):bisect_left(seq,z)];return dict(first=a,last=pc+5,end=z,count=len(rg),raw=digest(d.bytes(a,z-a)),typed=digest(b''.join(d.lines[r] for r in rg)),selectors=b''.join(d.width[r] for r in rg).hex(),band_sha=d.bandsha[a&~65535])

def fields(line):
    need(line.endswith(b'\n') and b'\r' not in line,'noncanonical line endings');cols=line[:-1].decode('ascii').split('\t');need(len(cols)==9,'tuple width');nums=[]
    for i in (0,1,2,3,4,6,7,8):
        x=int(cols[i],16);need(0<=x<=0xffffffff and cols[i]==hex(x),'noncanonical u32');nums.append(x)
    pc,o,r,t,sl,a,b,c=nums;s=cols[5];need(r==pc+5 and (s,t,sl) in [('normal_product',T,SLOT),('matrix_product',0x696cac,0x8a495c)],'identity or resume');widths=(12,12,64) if s=='normal_product' else (64,64,64)
    for dis,n in zip((a,b,c),widths):need(dis==0 or dis%4==0 and 12<=dis and dis+n<=2**32,'bad delta')
    ds=(a,b,c)
    for i,j in combinations(range(3),2):
        if ds[i] and ds[j] and overlaps(ds[i],widths[i],ds[j],widths[j]):need(i==0 and ds[i]==ds[j] and widths[i]==widths[j],'noncanonical overlap')
    return pc,o,r,t,sl,s,a,b,c

def select(raw,pin,normal,d):
    need(digest(raw)==pin and raw.startswith(HEADER),'approval pin/schema');selected={};prev=0
    for line in raw[len(HEADER):].splitlines(keepends=True):
        pc,o,r,t,sl,s,a,b,c=row=fields(line);need(pc>prev,'out of order/duplicate');prev=pc
        if s=='normal_product':need(line in normal,'normal row outside local evidence')
        else:
            graph=d.row(pc);need(d.owner(pc)==d.owner(r)==o and all(d.owner(q)==o for q in range(pc,r+d.row(r)[1])) and d.bytes(pc,5)==b'\xe8'+(t-r).to_bytes(4,'little',signed=True) and graph==[pc,5,'CALL',[SUB,['STORE',None,[RAM,ESP,['const',r,4]]],['CALL',None,[['ram',t,4]]]]],'matrix physical frame (separate semantic verifier mandatory)')
        selected[pc]=row
    return selected

def postcheck(d,post,rows,pin):
    z=json.loads((post/'generated.json').read_bytes());pre=d.cat['files'];aft=z['files'];need(hashfile(post/'sites.tsv')==aft['sites.tsv'] and hashfile(post/'services.tsv')==aft['services.tsv'],'post catalog link')
    if rows:need(z['inputs']['compiler'].get('runs/sho-matrix-product-913311e/approved.tsv')==pin,'post approval link')
    else:need(d.cat==z and (d.base/'generated.json').read_bytes()==(post/'generated.json').read_bytes(),'identity-only empty selection')
    full(d,post,z,rows,pin)
    cur=0;out=sha256();view=memoryview(d.sites);prior=(d.base/'services.tsv').read_bytes();need(digest(prior)==pre['services.tsv'],'baseline services');header,*svc=prior.splitlines(keepends=True)
    for pc,o,r,t,sl,s,*ds in rows.values():
        prefix=f'{pc:#x}\t5\t3\t{o:#x}\tCALL\t'.encode();old=prefix+f'stop\t{t:#x}\tcall-thunk\n'.encode();pos=d.sites.find(old,cur);need(pos>0 and d.sites[pos-1]==10,'approved row not a unique stopped predecessor');out.update(view[cur:pos]);out.update(prefix+f'service\t{t:#x}\t\n'.encode());cur=pos+len(old);imp='D3DXVec3TransformNormal' if s=='normal_product' else 'D3DXMatrixMultiply';svc.append(f'{pc:#x}\t{s}\td3dx9_36.dll!{imp}\n'.encode())
    out.update(view[cur:]);svc.sort(key=lambda l:int(l.split(b'\t',1)[0],16));need(out.hexdigest()==aft['sites.tsv'] and digest(header+b''.join(svc))==aft['services.tsv'],'nonexact full sites/services delta')

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path,required=True);ap.add_argument('--baseline',type=Path,required=True);ap.add_argument('--baseline-sha',required=True);ap.add_argument('--baseline-catalog-sha',required=True);ap.add_argument('--approved',type=Path);ap.add_argument('--approved-sha');ap.add_argument('--post',type=Path);ap.add_argument('--emit',type=Path);a=ap.parse_args();pins=a.baseline_sha,a.baseline_catalog_sha;need(pins in (W32,W34),'unsealed predecessor');base=a.baseline.resolve();need(hashfile(base/'generated.json')==pins[1] and hashfile(base/'sites.tsv')==pins[0],'baseline pin');d=Evidence(a.root.resolve(),base);need(d.cat['files']['sites.tsv']==pins[0],'catalog disagreement');thunk(d);gr=Graph(d);fs={p:setup(d,p) for p in d.calls};shapes={p:f for p,f in fs.items() if not f['hold']};conditional=adjacency(d,fs[0x60ddaa]);packets=shapes|{0x60ddaa:fs[0x60ddaa]};ih,ir=check(d,gr,packets);flows={p:gr.trace(p) for p in packets};nom={p:nominal(d,f) for p,f in shapes.items()};use={p:refs(d,f) for p,f in shapes.items()};sig={p:certificate(d,f) for p,f in packets.items()};allowed=[p for p in shapes if p not in ih and not flows[p]['hold']];normal={frame_line(fs[p]) for p in allowed};prop=HEADER+b''.join(frame_line(fs[p]) for p in allowed);windows=b'pc\tfirst\tlast\n'+b''.join(f'{p:#x}\t{sig[p]["first"]:#x}\t{sig[p]["last"]:#x}\n'.encode() for p in allowed)
    report=dict(baseline=list(pins),W22=PINS,import_evidence=d.imports,raw_only=d.unlisted,frame_count=len(fs),frames=fs,nominal_frames=nom,adjacent_held=conditional,continuations=flows,operand_uses=use,signatures=sig,ingress=ir,ingress_holds=ih,allowed=allowed,proposal_sha=digest(prop),windows_sha=digest(windows))
    ledger=d.base/'services.tsv';need(hashfile(ledger)==d.cat['files']['services.tsv'],'service ledger pin')
    old={int(r['va'],16):r['service'] for r in table(ledger) if r['service'] in ('matrix_scaling','matrix_transpose','matrix_translation')};need(set(old)=={0x49facb,0x502cb1,0x528771,0x528f2b,0x528fbe,0x5b42e6,0x5e89e8,0x60dd8b},'earlier matrix issuer inventory')
    report['previous_matrix_prefixes']={p:gr.trace(p) for p in old};cross={v for item in report['previous_matrix_prefixes'].values() for v,k in item['boundaries'] if k=='stop'}&fs.keys();need(cross=={0x60ddaa},'earlier matrix contact changed');report['earlier_normal_contacts']=sorted(cross)
    wide=owner_words(d,{p:fs[p] for p in allowed}); report['owner_word_holds']=wide
    report['nonlocal_holds']=roots(d,gr,fs)
    final=normal-{frame_line(fs[p]) for p in wide};report['normal_after_owner_words']=[p for p in allowed if p not in wide]
    if a.approved:
        rows=select(a.approved.read_bytes(),a.approved_sha,final,d);report['selection']=list(rows)
        # Negative evidence only: this table can subtract, never establish a tuple.
        vpath=HERE.parent/'ProductScope'/('w34' if pins==W34 else 'w32')/'veto.tsv';vpin='aa4150741bfd178ad8d32ed409d0b9a502f17d5ca0c59a44ba80b744b9b40e94';need(hashfile(vpath)==vpin,'scope veto pin');scope={(int(row['pc'],16),int(row['owner'],16),int(row['resume'],16),int(row['target'],16),int(row['slot'],16),row['service']) for row in table(vpath) if row['veto']=='none-observed-NOT-authority'}
        need(all(row[:6] in scope for row in rows.values()),'scope veto');report['scope_veto_sha']=vpin
        if a.post:postcheck(d,a.post,rows,a.approved_sha)
    else:need(not a.post and not a.approved_sha,'post requires pinned approval')
    if a.emit:
        out=a.emit.resolve();need(out==HERE or out.name=='NormalCalls' and out.parent.name=='logs','output boundary');out.mkdir(parents=True,exist_ok=True)
        for name,data in [('proposed.tsv',prop),('windows.tsv',windows),('w34.json' if pins==W34 else 'w32.json',(json.dumps(report,sort_keys=True,indent=2)+'\n').encode())]:
            dest=out/name
            if not dest.is_file() or dest.read_bytes()!=data:dest.write_bytes(data)
    print(json.dumps(dict(pins=pins,local_upper_bound=list(map(hex,allowed)),normal_after_owner_words=report['normal_after_owner_words'],selected=report.get('selection'),proposal=digest(prop),windows=digest(windows),raw_only=list(map(hex,d.unlisted)),frame_count=len(fs),preliminary=len(shapes),post=bool(a.post))))
if __name__=='__main__':main()
