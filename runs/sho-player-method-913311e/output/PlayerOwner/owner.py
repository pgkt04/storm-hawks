"""Static W41 nonminimum owner and named-source proof. No code imports from inputs."""
import argparse
import csv
import gzip
import hashlib
import io
import json
import re
from collections import Counter
from pathlib import Path
from struct import unpack_from

IMAGE='9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
LISTING='fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
INDEX='f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db'
W22='42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
W40='fba59732862d3031a26971d836b84007f9c4244b866570c7be7ac5946fcd8954'
SEALS={'8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26': W22,
       'b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d': W40}
TRUSTED={W22:('808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5','6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64'),
         W40:('83192b725c8da3ad34465d1c73b8f8bd74b31e4dbbd6be28651b13cd9639a356','096d298668de0944f70db195a4cac88372b27d1c7bae4914fd059645b38e3b66')}
PLAYER=0x43d430
CANCEL=0x44ff10
# Provenance assertions, not instructions or runnable entry points.
PAIR={PLAYER:('player',118,0x88f750,0x8a4ee8,0x43d3b0,0x43d3a6,0x43d440,48),
      CANCEL:('cancelCallback',59,0x890070,0x8a5018,0x44fe20,0x44fe18,0x44ff20,83)}
HEAD=b'entry\tname\tregistration\tslot\tdestination\tranges\n'
HEADER=b'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges'
ALIAS={0x687338:0x43d3e8,0x994348:0x43d3c9,0x99434c:0x43d3f9,0x994350:0x43d429,0x9956a8:0x44fe40,0x9956ac:0x44fe6b}
D=Path(__file__).resolve().parent

def need(ok,why):
    if not ok: raise ValueError(why)

def sha(b):return hashlib.sha256(b).hexdigest()

def signed(p,expected):
    b=p.read_bytes();need(sha(b)==expected,'digest '+str(p));return b

def rows(b):return list(csv.DictReader(io.StringIO(b.decode('utf-8')),delimiter='\t'))

def tsv(header,records):
    return (header+'\n'+''.join('\t'.join(map(str,r))+'\n' for r in records)).encode('ascii')

def select(packet,ceiling):
    need(packet in (HEAD,ceiling),'outside exact zero/one geometry gate')
    return packet!=HEAD

def scoped(x):return any(a<=x<b for _,_,_,_,_,a,b,_ in PAIR.values())

class Image:
    def __init__(self,b):
        nt=unpack_from('<I',b,60)[0];opt=nt+24
        need(b[nt:nt+4]==b'PE\0\0' and unpack_from('<H',b,opt)[0]==267,'PE32')
        self.base=unpack_from('<I',b,opt+28)[0]; self.b=b;self.sections={}
        need(self.base==0x400000,'preferred image')
        off=opt+unpack_from('<H',b,nt+20)[0]
        for i in range(unpack_from('<H',b,nt+6)[0]):
            name,n,rva,nraw,raw=unpack_from('<8sIIII',b,off+40*i)
            need(raw+nraw<=len(b),'section extent')
            self.sections[name.rstrip(b'\0').decode()]=(self.base+rva,n,nraw,raw)
    def offset(self,x,n,section,backed=True):
        v,m,r,o=self.sections[section]
        need(n>0 and v<=x and x+n<=v+(min(m,r) if backed else m),'section '+hex(x))
        return x-v+o
    def at(self,x,n,section='.text'):
        p=self.offset(x,n,section);return self.b[p:p+n]
    def word(self,x,section='.text'):return int.from_bytes(self.at(x,4,section),'little')
    def same(self,x,text):
        v=text.encode('ascii')+b'\0';need(self.at(x,len(v),'.rdata')==v,'spelling '+text)
    def only(self,x,*places):
        marker=x.to_bytes(4,'little');start=0
        for p in sorted(places):
            need(self.b.find(marker,start)==p,'competing literal '+hex(x));start=p+1
        need(self.b.find(marker,start)<0,'additional literal '+hex(x))

def relative(v,b,lead):
    need(b.startswith(lead) and len(b)-len(lead) in (1,4),'relative field '+hex(v))
    return v+len(b)+int.from_bytes(b[len(lead):],'little',signed=True)

def ledger(base,cat,idx,sites,owner_sha):
    need(idx['input_sha256']==IMAGE and idx['program']['listing']==LISTING and idx['program']['image']==IMAGE,'INDEX lineage')
    for k,v in [('client',IMAGE),('listing',LISTING),('functions',owner_sha)]:need(cat['inputs'][k]==v,'catalog '+k)
    need(sha(sites)==cat['files']['sites.tsv']==idx['integrity']['generated/sites.tsv'],'site lineage')
    b=signed(base/'functions.tsv',cat['files']['functions.tsv']); parts=b.splitlines()
    need(parts[0]==HEADER+b'\tinstructions\tops\tstops','function shape')
    owner=b''.join(l.rsplit(b'\t',3)[0]+b'\n' for l in parts)
    need(sha(owner)==owner_sha,'generated/owner join')
    owners={}
    for l in parts[1:]:
        f=l.split(b'\t');v=int(f[0],16);need(v not in owners,'duplicate owner');owners[v]=f
        for pair in f[5].split(b';'):
            a,b=(int(x,16) for x in pair.split(b'-'))
            need(not any(a<hi and lo<=b for _,_,_,_,_,lo,hi,_ in PAIR.values()),'old range touches method')
    for row in rows(signed(base/'switches.tsv',cat['files']['switches.tsv'])):
        need(not any(scoped(int(x,0)) for s in row.values() for x in s.split(',')),'switch contact')
    return owner,owners

def method_roots(pe,exports):
    bounds=pe.at(0x694d97,10); need(bounds[::5]==b'hh','CRT bounds')
    a,z=pe.word(0x694d9d),pe.word(0x694d98);need((a,z)==(0x8a4a48,0x8a68d0),'CRT interval')
    regs={int(r['crt_slot_va'],0):r for r in exports if r['kind']=='method'}
    roots={};cells=set();companions=set()
    for slot in range(a,z,4):
        root=pe.word(slot,'.rdata')
        if not root:continue
        b=pe.at(root,37)
        if b[0:35:5]!=bytes.fromhex('686868b9e868e8') or relative(root+20,b[20:25],b'\xe8')!=0x65a6a0:continue
        need(slot in regs and b[35:]==b'\x59\xc3','method origin')
        r=regs[slot]; target,name,module,cell,other=(pe.word(root+k) for k in (1,6,11,16,26))
        need((hex(root),hex(target),'0x65a6a0','literal')==(r['registration_va'],r['target_va'],r['registrar_va'],r['name_source']),'registration')
        pe.same(name,r['member']);pe.same(module,r['module']);pe.offset(cell,44,'.data',False)
        need(relative(root+30,b[30:35],b'\xe8')==0x694c8c and pe.at(other,1)==b'\xb9' and pe.word(other+1)==cell and relative(other+5,pe.at(other+5,5),b'\xe9')==0x657370,'paired companion')
        need(root not in roots and cell not in cells and other not in companions,'record reuse')
        roots[root]=(slot,target,name,module,cell,other);cells.add(cell);companions.add(other)
    need(len(roots)==len(regs)==sum(r['kind']=='method' for r in exports)==136,'method census')
    return roots

def source_join(root,pe):
    q=root/'runs/sho-wave1-913311e/output'; w=root/'runs/sho-source-labels-913311e'
    e=rows(signed(q/'BindingIndex/bindings_ext.tsv','bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8'))
    s=rows(signed(q/'ApiReach/sites.tsv','b313d0ca620b4f226c654c17243918afa2a086c8b17c49c24713626db5195627'))
    l=rows(signed(w/'labels.tsv','18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'))
    r=rows(signed(w/'refs.tsv','5b5c969e4b1a0d89600544903b4471f695bf1e16907e565018e722033d647b73'))
    need(len(s)==len(r)==426 and len(e)==242,'reference cardinality')
    roots=method_roots(pe,e); keys={(x['module'],x['member']):i for i,x in enumerate(e,2)}
    need(len(keys)==len(e),'ambiguous key');pair_lines={}
    for entry,(name,line,reg,slot,*_) in PAIR.items():
        need(keys['BigWorld',name]==line and roots[reg][:2]==(slot,entry),'physical export')
        pair_lines[entry]=next(i for i,z in enumerate(l,2) if list(z.values())==['exports',str(line),'BigWorld',name,'method',hex(entry),hex(reg)])
    for i,z in enumerate(l,2):
        for col in ('target','witness'):
            if scoped(int(z[col],0)): need(col=='target' and i==pair_lines[int(z[col],0)],'alternate label')
    need(any(list(x.values())==['exports','12','BigWorld','Entity','type','0xa0e808','0x44cc8f'] for x in l),'Entity data witness')
    out=[];count=Counter();links=[]
    for j,(ref,site) in enumerate(zip(r,s),2):
        line=keys.get((site['module'],site['member']))
        need(ref=={'source_line':str(j),'export_line':str(line or '')},'physical join')
        if line is None:
            need(j==45 and site['member']=='FullScreenApsectRatio','unresolved source');links.append(None);continue
        exp=e[line-2];links.append(exp)
        need([exp[k] for k in ('kind','target_va','tp_new','registration_va')]==[site[k] for k in ('extended_kind','extended_target_va','tp_new','registration_va')],'extended source')
        v=int(exp['target_va'],0)
        if not scoped(v):continue
        need(v in PAIR and int(exp['registration_va'],0)==PAIR[v][2] and line==PAIR[v][1],'alias export')
        need([site[k] for k in ('W0_registrar_va','W0_role','W0_candidate_va')]==['0x65a6a0','method',hex(v)],'W0 join')
        need((site['origin'],site['spelling'])==(('dynamic_import','__import__().player') if j==193 else ('W0','BigWorld.'+PAIR[v][0])),'literal origin')
        count[v,site['origin']]+=1;out.append((j,line,pair_lines[v],*site.values()))
    need(count=={(PLAYER,'W0'):119,(PLAYER,'dynamic_import'):1,(CANCEL,'W0'):6},'use multiplicity')
    for v in PAIR:need(int(e[PAIR[v][1]-2]['direct_script_sites'])==count[v,'W0'],'direct count')
    return roots,l,links,tsv('source_line\texport_line\tlabel_line\t'+'\t'.join(s[0]),out)

def listing(root,pe,wanted):
    g=root/'runs/sho-script-owners-913311e/export/indexed'; idx=json.loads(signed(g/'index.json',INDEX));name='sho.text.jsonl.gz'
    need(idx['sha256']==IMAGE and idx['artifacts'][name]==LISTING,'producer provenance')
    def artifact(k):return signed(g/(name+k),idx['artifacts'][name+k])
    data=artifact('');widths=artifact('.widths');bands=rows(artifact('.tsv'));proof={};bucket={x>>16 for x in wanted}
    for band in bands:
        high=int(band['band_va'],0)
        if high>>16 not in bucket:continue
        off=int(band['file_offset']);part=data[off:off+int(band['compressed_bytes'])];wo=int(band['widths_offset'])
        need(sha(part)==idx['bands'][band['band_va']],'producer band')
        for line in gzip.decompress(part).splitlines(keepends=True):
            pc=int(line[1:line.index(b',')]);k=line.count(b'["space",');w=widths[wo:wo+k];wo+=k
            if pc not in wanted:continue
            v,n,m,o=json.loads(line)
            selector=b'\x08' if m in ('PUSH','POP','CALL','RET') else b'\x04'
            need(v==pc and pc not in proof and w==selector*k,'unique producer widths '+hex(pc))
            proof[pc]=(m,o,pe.at(pc,n),sha(line),w)
        need(wo==int(band['widths_offset'])+int(band['widths_bytes']),'producer width extent')
    need(proof.keys()==wanted,'producer completeness');return proof

def direct(pc,ops,raw,target):
    sp=['register',16,4];word=['const',4,4]
    need(len(raw)==5 and relative(pc,raw,b'\xe8')==target and ops==[
        ['INT_SUB',sp,[sp,word]],['STORE',None,[['space','ram',0],sp,['const',pc+5,4]]],['CALL',None,[['ram',target,4]]]],'ordinary direct packet '+hex(pc))

def push(record,value):
    m,ops,b,*_=record;tmp=['unique',544512,4];sp=['register',16,4]
    need(m=='PUSH' and b==b'\x68'+value.to_bytes(4,'little') and ops==[
        ['COPY',tmp,[['const',value,4]]],['INT_SUB',sp,[sp,['const',4,4]]],['STORE',None,[['space','ram',0],sp,tmp]]],'immediate producer')

def descriptor(pe,proof,roots,sites):
    push(proof[0x694d97],0x8a68d0);push(proof[0x694d9c],0x8a4a48)
    m,o,b,*_=proof[0x65a6d1]; tmp=['unique',41728,4]
    need(m=='MOV' and b==bytes.fromhex('c706d8ab8c00') and o==[['COPY',tmp,[['const',0x8cabd8,4]]],['STORE',None,[['space','ram',0],['register',24,4],tmp]]],'method descriptor')
    need([pe.word(0x8cabd8+4*i,'.rdata') for i in range(6)]==[0x65a750,0x6564c0,0x65a750,0x657380,0x65a750,0x6573e0],'descriptor roles')
    pe.only(0x8cabd8,pe.offset(0x65a6d3,4,'.text'))
    for v,(_,_,reg,slot,*_) in PAIR.items():
        _,entry,name,module,cell,other=roots[reg]
        for k,value in [(0,entry),(5,name),(10,module),(25,other)]:push(proof[reg+k],value)
        for pc in (reg+15,other):
            need(proof[pc][1]==[['COPY',['register',4,4],[['const',cell,4]]]],'record producer')
        pe.only(cell,*(pe.offset(x,4,'.text') for x in (reg+16,other+1)))
        pe.only(v,pe.offset(reg+1,4,'.text'))
        for k,t in [(20,0x65a6a0),(30,0x694c8c)]:
            direct(reg+k,*proof[reg+k][1:3],t);need(sites[reg+k][5:]==['call',hex(t),''],'registration edge')
        need(proof[other+5][1]==[['BRANCH',None,[['ram',0x657370,4]]]],'companion branch')
        need([pc-reg for pc in sites if reg<=pc<reg+37]==[0,5,10,15,20,25,30,35,36] and all(sites[reg+k][3]==hex(reg) for k in (0,5,10,15,20,25,30,35,36)),'registration extent')
    push(proof[0x43d403],0x8abd5c);pe.only(0x8abd5c,pe.offset(0x43d404,4,'.text'));pe.same(0x8abd5c,'BigWorld.player: Expected an entity\n')
    push(proof[0x43d3ec],0xa0e808)
    need(proof[0x43d3e5][2]==bytes.fromhex('3d08e8a000') and all(o[2][-1]==['const',0xa0e808,4] for o in proof[0x43d3e5][1][:3]),'Entity type literal')

def closure(start,edges,returns):
    seen=set();stack=[start]
    while stack:
        x=stack.pop(); need(x in edges,'offcut or missing successor')
        if x not in seen:seen.add(x);stack.extend(edges[x])
    need(seen==edges.keys(),'disconnected producer')
    good=set(returns)
    while True:
        n=len(good);good.update(x for x,ys in edges.items() if any(y in good for y in ys))
        if n==len(good):break
    need(good==seen,'structural terminal missing')

def shape(entry,proof,sites,owners):
    _,_,_,_,low,a,b,count=PAIR[entry];end=entry+9
    tiles=[pc for pc in sites if a<=pc<b]
    need(tiles[0]==low and len(tiles)==count and entry in tiles and tiles[-1]==entry+4,'nonminimum shape')
    need(sites[a-1][4:]==['RET','ret','',''] and b in sites,'outer boundaries')
    edges={};rets=[];calls=[];held=[];ops_total=0
    for pc,nxt in zip(tiles,tiles[1:]+[end]):
        m,ops,raw,_,_=proof[pc];s=sites[pc];ops_total+=len(ops)
        need(pc+len(raw)==nxt and not s[3],'coverage')
        kind,target,reason=s[5:];dst=int(target,0) if target else None
        control=[x for x in ops if x[0] in ('CALL','CALLIND','BRANCH','CBRANCH','BRANCHIND','RETURN','CALLOTHER')]
        if m=='CALL':
            if dst is None:
                need(entry==CANCEL and raw==b'\xff\xd2' and len(ops)==4 and control==[['CALLIND',None,[['unique',388864,4]]]] and (kind,reason)==('stop','not-near-direct-call'),'computed refusal')
                held.append(pc)
            else:
                need((kind,reason)==('stop','call-unowned-resume') and owners[dst][2]==b'0' and sites[dst][3]==hex(dst),'old direct callee')
                direct(pc,ops,raw,dst);calls.append([hex(pc),hex(dst),hex(nxt),owners[dst][1].decode()])
            # Formal continuation only for the ordinary-call structural test.
            edges[pc]=[nxt] if dst is not None else []
        elif m in ('JMP','JZ','JNZ'):
            prefix={'JMP':b'\xe9','JZ':b'\x74' if len(raw)==2 else b'\x0f\x84','JNZ':b'\x75'}[m]
            need((kind,reason)==('branch','') and dst==relative(pc,raw,prefix) and dst in tiles,'branch record')
            need(control==[ops[-1]] and ops[-1][:2]==['BRANCH' if m=='JMP' else 'CBRANCH',None] and ops[-1][2][0]==['ram',dst,4],'typed branch')
            edges[pc]=[dst] if m=='JMP' else [dst,nxt]
        elif m=='RET':
            need(raw==b'\xc3' and s[5:]==['ret','',''] and control==[['RETURN',None,[['register',644,4]]]],'terminal')
            edges[pc]=[];rets.append(pc)
        else:
            need(not control and s[5:]==['native','',''],'unknown control')
            edges[pc]=[nxt]
    expected=0 if entry==PLAYER else 4
    need(proof[entry][2]==bytes((0x8b,0x44+2*expected,0x24,8)) and proof[entry][1]==[
         ['INT_ADD',['unique',30208,4],[['const',8,4],['register',16,4]]],
         ['LOAD',['unique',94720,4],[['space','ram',0],['unique',30208,4]]],
         ['COPY',['register',expected,4],[['unique',94720,4]]]],'wrapper producer')
    need(edges[entry]==[entry+4] and edges[entry+4]==[low] and [p for p,ys in edges.items() if low in ys]==[entry+4] and all(entry not in ys for ys in edges.values()),'entry/tail distinction')
    if entry==PLAYER:
        need(not held and len(calls)==7 and len({x[1] for x in calls})==6 and ops_total==206 and rets==[0x43d3d0,0x43d414,0x43d42f],'player cut')
        closure(entry,edges,rets)
    else:need(held==[0x44fe97,0x44feb1],'held indirects')
    return edges,dict(entry=hex(entry),lower=hex(low),instructions=len(tiles),bytes=end-low,ops=ops_total,terminals=list(map(hex,rets)),ordinary=calls,held=list(map(hex,held)))

def cases(text,pcs,entry,low,selected):
    pattern=re.compile(rb'^(?:Transfer ((?:part|fn|orphan)_[0-9a-f]{8})\(|case (0x[0-9a-f]+):)',re.M)
    scope='';found={};out=[];prev=0;line=1
    expected_names={f'part_{low:08x}',f'fn_{entry:08x}'} if selected else {f'orphan_{low:08x}'}
    domain=expected_names|{f'fn_{low:08x}',f'part_{low:08x}',f'fn_{entry:08x}',f'orphan_{low:08x}'}
    declarations=[]
    for hit in pattern.finditer(text):
        if hit[1]:
            scope=hit[1].decode()
            if scope in domain:declarations.append(scope)
            continue
        v=int(hit[2],0)
        if v not in pcs:
            need(scope not in domain,'foreign case in owner scope');continue
        need(v not in found,'duplicate case');found[v]=scope
        line+=text.count(b'\n',prev,hit.start());prev=hit.start()
        expected=(f'part_{low:08x}' if v<entry else f'fn_{entry:08x}') if selected else f'orphan_{low:08x}'
        need(scope==expected,'case partition '+hex(v));out.append((hex(v),line,scope))
    need(list(found)==list(pcs) and Counter(declarations)==Counter(expected_names),'case domain')
    return out

def projection(before,functions,site_old,edges,enabled):
    owner_row=b'0043d430\tFUN_0043d430\t0\tDEFAULT\t137\t0043d3b0-0043d438'
    owner_after=before;fn_after=functions;site_after=site_old
    if enabled:
        def insert(data,row):
            pos=data.index(b'\n0043d4a0\t')+1
            return data[:pos]+row+b'\n'+data[pos:]
        owner_after=insert(before,owner_row);fn_after=insert(functions,owner_row+b'\t48\t206\t0')
        start=site_old.index(b'\n0x43d3b0\t')+1;end=site_old.index(b'\n0x43d440\t')+1
        lines=site_old[start:end].splitlines();need([int(l.split(b'\t')[0],0) for l in lines]==list(edges),'site projection coverage')
        changed=[]
        for l in lines:
            f=l.split(b'\t');f[3]=b'0x43d430'
            if f[4]==b'CALL':f[5]=b'call';f[7]=b''
            changed.append(b'\t'.join(f)+b'\n')
        site_after=site_old[:start]+b''.join(changed)+site_old[end:]
    return owner_after,fn_after,site_after

def impact(labels,links,owners,after):
    def role(v,k):
        if k=='type':return 'data'
        return 'entry' if int(v,0) in owners or after and int(v,0)==PLAYER else 'not_entry'
    return {'label_counts':dict(Counter(role(x['target'],x['role']) for x in labels)),
            'reference_counts':dict(Counter(role(r['target_va'],r['kind']) if r else 'unresolved' for r in links)),
            'method_reference_counts':dict(Counter(role(r['target_va'],'method') for r in links if r and r['kind']=='method'))}

def run(a):
    need(a.baseline_sha in SEALS,'unsealed predecessor')
    owner_sha=SEALS[a.baseline_sha]
    need((a.baseline_index_sha,a.baseline_catalog_sha)==TRUSTED[owner_sha],'unsealed predecessor tuple')
    need(not a.post or owner_sha==W40,'W38 preview only; W40 required for post')
    wave='sho-backward-methods-913311e' if owner_sha==W40 else 'sho-string-sentinels-913311e'
    need(a.baseline.resolve()==(a.root/'runs'/wave/'generated').resolve(),'baseline path')
    idx=json.loads(signed(a.baseline.parent/'INDEX.json',a.baseline_index_sha)); cat=json.loads(signed(a.baseline/'generated.json',a.baseline_catalog_sha))
    need(idx['integrity']['generated/generated.json']==a.baseline_catalog_sha,'catalog/index lineage')
    site_old=signed(a.baseline/'sites.tsv',a.baseline_sha)
    before,owners=ledger(a.baseline,cat,idx,site_old,owner_sha)
    source=a.root/('runs/sho-backward-methods-913311e' if owner_sha==W40 else 'runs/sho-script-owners-913311e')/'export/functions.tsv'
    need(signed(source,owner_sha)==before,'owner source join')
    pe=Image(signed(a.root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE))
    roots,labels,links,uses=source_join(a.root,pe)
    gaps=rows(signed(a.baseline/'gaps.tsv',cat['files']['gaps.tsv']))
    for l,r in [(0x6564b6,0x656560)]+[(x,y) for e,(_,_,_,_,lo,start,end,_) in PAIR.items() for x,y in [(start,lo),(e+9,end)]]:
        body=pe.at(l,r-l);need(any(list(x.values())==[hex(l),hex(r),str(r-l),sha(body)] for x in gaps),'unlisted boundary')
        if l!=0x6564b6:need(body==b'\xcc'*(r-l),'fence bytes')
    for p,x in ALIAS.items():need(pe.word(p,'.text' if p==0x687338 else '.rdata')==x,'lost original alias')
    sites={};ingress=[]; wanted={0x694d97,0x694d9c,0x65a6d1,0x687338};watch=set(wanted)
    for e,(_,_,reg,slot,low,start,end,_) in PAIR.items():
        other=roots[reg][-1]; watch.update(range(start-1,end+1));watch.update(range(reg,reg+37));watch.update([other,other+5])
    for line in io.BytesIO(site_old):
        if not line.startswith(b'0x'):continue
        pc=int(line[:line.index(b'\t')],0)
        if pc not in watch and b'\t0x43d' not in line and b'\t0x44f' not in line:continue
        f=line.rstrip(b'\n').decode().split('\t')
        if f[6] and scoped(int(f[6],0)):ingress.append((pc,int(f[6],0)))
        if pc in watch:
            sites[pc]=f;wanted.add(pc)
    # A destination can be earlier than the source, so join exact records by anchored line.
    for pc in {int(f[6],0) for f in sites.values() if f[4]=='CALL' and f[6]}:
        if pc not in sites:
            start=site_old.index(f'\n{pc:#x}\t'.encode())+1
            sites[pc]=site_old[start:site_old.index(b'\n',start)].decode().split('\t')
    proof=listing(a.root,pe,wanted)
    for pc,(m,o,b,*_) in proof.items():need(sites[pc][:3]+[sites[pc][4]]==[hex(pc),str(len(b)),str(len(o)),m],'tile join')
    direct(0x687338,*proof[0x687338][1:3],0x68b710)
    descriptor(pe,proof,roots,sites)
    info={};all_edges={}; case_rows=[];tile_rows=[];aliases=[]
    for e,(name,_,_,_,low,_,_,_) in PAIR.items():
        edges,info[name]=shape(e,proof,sites,owners);all_edges[e]=edges
        key=f'bands/{e&~65535:08x}.cpp';text=signed(a.baseline/key,cat['files'][key]);locs=cases(text,edges,e,low,False)
        case_rows.extend((key,pc,line,fn,('part_0043d3b0' if int(pc,0)<e else 'fn_0043d430') if e==PLAYER else fn) for pc,line,fn in locs)
        for pc,ys in edges.items():
            m,o,b,d,w=proof[pc];tile_rows.append((hex(e),hex(pc),b.hex(),m,len(o),w.hex(),d,*sites[pc][5:],','.join(map(hex,ys))))
            for address,value in ALIAS.items():
                if pc<=value<pc+len(b):aliases.append((hex(address),hex(value),hex(e),hex(pc),value-pc,m,'retained','unapproved'))
    need(len(aliases)==6,'alias accounting')
    for pc,dst in ingress:need(any(pc in edges and dst in edges[pc] for edges in all_edges.values()),'foreign ingress')
    ceiling=HEAD+b'0x43d430\tplayer\t0x88f750\t0x8a4ee8\t0x43d3b0\t0043d3b0-0043d438\n'
    enabled=select(signed(a.approved,a.approved_sha),ceiling)
    fns=signed(a.baseline/'functions.tsv',cat['files']['functions.tsv'])
    owner_after,fn_after,site_after=projection(before,fns,site_old,all_edges[PLAYER],enabled)
    if a.post:
        trial=a.root/'runs'/('sho-player-method-913311e' if enabled else wave)
        need(a.post.resolve()==(trial/'generated').resolve() and a.owners.resolve()==(trial/'export/functions.tsv').resolve(),'post paths')
        need(signed(a.owners,a.owners_sha)==owner_after,'post owner identity')
        for k,b in [('functions.tsv',fn_after),('sites.tsv',site_after)]:need((a.post/k).read_bytes()==b,'post '+k)
        for e,edges in all_edges.items():cases((a.post/f'bands/{e&~65535:08x}.cpp').read_bytes(),edges,e,PAIR[e][4],enabled and e==PLAYER)
    report=dict(baseline=a.baseline_sha,catalog=a.baseline_catalog_sha,index=a.baseline_index_sha,approval=a.approved_sha,
                observed=info,method_roots=len(roots),labels_before=impact(labels,links,owners,False),labels_after=impact(labels,links,owners,enabled),
                selected=int(enabled),projected_sha256={'owners':sha(owner_after),'functions':sha(fn_after),'sites':sha(site_after)},
                declared_focal_uses=126,alias_count=len(aliases),descriptor_6564c0='unlisted; held',physical_source_post=bool(a.post and enabled),identity_control=bool(a.post and not enabled),runtime_authority=False)
    if a.record:
        files={'proposed.tsv':ceiling,'empty.tsv':HEAD,'uses.tsv':uses,
            'tiles.tsv':tsv('entry\tpc\tbytes\tmnemonic\tops\twidths\tproducer_line_sha256\tkind\ttarget\treason\tstructural_successors',tile_rows),
            'cases.tsv':tsv('file\tpc\tbaseline_line\tbaseline_scope\tif_player_selected',case_rows),
            'aliases.tsv':tsv('cell\tword\tentry\tcontaining_pc\toffset\tmnemonic\tobservation\tauthority',aliases),
            'origins.tsv':tsv('root\tslot\tentry\tmember_ptr\tmodule_ptr\trecord\tcompanion',((hex(reg),*map(hex,rr)) for reg,rr in roots.items()))}
        for k,b in files.items():
            path=D/k
            if path.exists():need(path.read_bytes()==b,'existing evidence differs '+k)
            else:path.write_bytes(b)
    print(json.dumps(report,sort_keys=True,indent=2))

if __name__=='__main__':
    p=argparse.ArgumentParser()
    for field in ('root','baseline','approved','post','owners'):p.add_argument('--'+field,type=Path,required=field not in ('post','owners'))
    for field in ('baseline','baseline-catalog','baseline-index','approved','owners'):p.add_argument('--'+field+'-sha',required=field!='owners')
    p.add_argument('--record',action='store_true');a=p.parse_args()
    need(bool(a.post)==bool(a.owners)==bool(a.owners_sha),'post argument set');run(a)
