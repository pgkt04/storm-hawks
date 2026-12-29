"""Negative-only comparison of static owner, target, resume, slot and terminal labels.
No guest functions, IR, expressions, project or historical scripts are invoked.
"""
import argparse, csv, hashlib, io, json, re, struct, sys
from array import array
from collections import Counter, defaultdict, deque
from pathlib import Path

S38='8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26'
C38='6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64'
I38='808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5'
S40='b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d'
C40='096d298668de0944f70db195a4cac88372b27d1c7bae4914fd059645b38e3b66'
I40='83192b725c8da3ad34465d1c73b8f8bd74b31e4dbbd6be28651b13cd9639a356'
O38='42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
O40='fba59732862d3031a26971d836b84007f9c4244b866570c7be7ac5946fcd8954'
IMG='9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
IR='fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
POL='9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
W1='bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8'
L39='18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
R39='5b5c969e4b1a0d89600544903b4471f695bf1e16907e565018e722033d647b73'
SCR={'PropertyRoots/anchors':'a5a858031c9d6aec792c4ca7301155bbee0a32cd989a092a4d4079dfb2cf54ab','PropertyRoots/maps':'26286144ec3aa1038c64b3775829acc88af311ab2093fd04fe46cc89945263ba','PropertyRoots/refusals':'d02880f1ed1b0b41c299580bf1f44baf320b71e28261e205e2228259a9e00610','ProtocolRoots/anchors':'c5addbc1a9d203be31945a515024ea05300133de510dc6fce2f8a1f49de8afc9','ProtocolRoots/refusals':'261617ac3702bc095b0d977c657a3ef3b66bd259e7e99ecb327af599fa1d186b','ProtocolRoots/tables':'03eddd97aa6a1caffde4b66e600a6bd8f61b185320d708db81d0ce31420d8943'}
W38='runs/sho-string-sentinels-913311e'; W22='runs/sho-script-owners-913311e'; W40='runs/sho-backward-methods-913311e'
HEADER=b'entry\tname\tregistration\tslot\tdestination\tranges\n'
ROW=b'0x43d430\tplayer\t0x88f750\t0x8a4ee8\t0x43d3b0\t0043d3b0-0043d438\n'
B=0x400000; LO=0x401000; HI=0x8a37f7; E=0x43d430; D=0x43d3b0; R=0x88f750; SLOT=0x8a4ee8; CE=0x44ff10; CD=0x44fe20
STOP,FLOW,RET,CALL,JMP,BR,SW,INIT=range(8)
K={b'stop':STOP,b'native':FLOW,b'ret':RET,b'call':CALL,b'branch':BR,b'switch':SW,b'initializer':INIT,b'service':FLOW,b'bind':FLOW,b'invoke':FLOW,b'data':FLOW}

def ck(ok,text):
    if not ok: raise ValueError(text)
def sha(raw): return hashlib.sha256(raw).hexdigest()
def pin(p,s):
    raw=p.read_bytes(); ck(sha(raw)==s,'digest mismatch: '+str(p)); return raw
def tsv(b): return csv.DictReader(io.StringIO(b.decode('utf8'),newline=''),delimiter='\t')
def ns(x): return int(x,16) if x else 0
def hx(v): return [hex(x) for x in sorted(v)]
def seal(v):
    vs=sorted(v)
    if vs and vs[-1]>0xffffffff:
        return {'count':len(vs),'not_u32':sum(p>0xffffffff for p in vs),'sha256_sorted_hex_lf':sha(''.join(hex(p)+'\n' for p in vs).encode('ascii'))}
    return {'count':len(vs),'sha256_le32':sha(b''.join(struct.pack('<I',p) for p in vs))}
def word(b,p): return struct.unpack_from('<I',b,p)[0]
def literal(b): return {int(m[0],16) for m in re.finditer(rb'(?<!\w)0[xX][0-9a-fA-F]+',b)}
def selection(b):
    ck(b in (HEADER,HEADER+ROW),'not exact header or single reviewed player tuple'); return b!=HEADER

def triples(program):
    m=re.search(rb'static constinit const std::array<CallEdge,(\d+)> edges\{\{\n(.*?)\}\};\n',program,re.S); ck(m,'edge table absent')
    out={}; h=rb'0x[0-9a-f]+'; pat=rb'\{('+h+rb'),('+h+rb'),('+h+rb')(,FrameAction::(?:open|close),\d+,'+h+rb','+h+rb')?\},'
    for line in m[2].splitlines():
        q=re.fullmatch(pat,line); ck(q,'malformed direct-call tuple'); p,d,n=map(ns,q.groups()[:3]); ck(p not in out,'duplicate direct call'); out[p]=(d,n,q[4] or b'')
    ck(len(out)==int(m[1]) and list(out)==sorted(out),'edge count/order'); return out

class Graph:
    def __init__(self,raw,old,sw,img,roles,policy):
        self.index=array('I',[0])*(HI-LO); self.pc=array('I',[0]); self.owner=array('I',[0]); self.size=bytearray([0]); self.k=bytearray([STOP]); self.goal=array('I',[0]); self.nxt=array('I',[0]); self.dst=array('I',[0]); self.rev=defaultdict(list); self.extra={}; self.arm={}; self.term={}; self.special={}; self.local={}; self.new={};self.registrations={};self.creators={}; self.scopes=set(); self.forbidden=[]; self.incoming=defaultdict(list);self.switch=sw
        end=0;push=None;prior_owner=0; matched=0; control={}; self.target_rows=[];self.cancel={}; rows=io.BytesIO(raw); ck(rows.readline()==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n','site columns')
        for i,line in enumerate(rows,1):
            a,l,ops,o,m,k,t,why=line[:-1].split(b'\t'); p=ns(a); n=int(l); f=ns(o); target=ns(t); typ=JMP if m==b'JMP' and k==b'branch' else K[k]; ck(LO<=p and end<=p and p+n<=HI,'ordered site bounds');
            if p!=end or f!=prior_owner: push=None
            self.index[p-LO]=i; self.pc.append(p);self.size.append(n);self.goal.append(target);self.nxt.append(0);self.dst.append(0)
            if (D<=target<E+9 or CD<=target<CE+9): self.target_rows.append((p,target,m.decode(),k.decode(),f))
            if D<=p<E+9:
                ck(not f and p+n<=E+9 and (not self.local or p==end),'candidate row extent');self.local[p]=line;f=E
                if k==b'stop':
                    ck((m,why,n)==(b'CALL',b'call-unowned-resume',5) and target and img[p-B]==0xe8 and target==p+5+struct.unpack_from('<i',img,p+1-B)[0],'expected signed direct call'); typ=CALL; self.new[p]=(target,p+n,b'')
                else: ck(typ in (FLOW,RET,JMP,BR) and not why,'nonordinary candidate row')
            elif p<D<p+n or p<E+9<p+n: raise ValueError('extent straddle')
            if CD<=p<CE+9:
                ck(not f,'cancelCallback already owned');self.cancel[p]=(m,k,why,target)
            if k in (b'call',b'initializer'):
                ck(old[p][:2]==(target,p+n) and f,'signed call/resume disagreement'); matched+=1;roles['old-resume'].add(p+n)
                if target==0x694c8c:
                    ck(push,'unbound exit registration');self.registrations[p]=push;roles['exit-register'].update((p,push[0]));roles['exit-callback'].add(push[1]);roles['exit-register-owner'].add(f)
                if target in (0x65a6a0,0x6f94a0): self.creators[p]=(f,target);roles['method-creator-call'].add(p);roles['method-creator-owner'].add(f)
            if m==b'PUSH':push=(p,word(img,p+1-B)) if n==5 and img[p-B]==0x68 else None
            elif m not in (b'MOV',b'MOVSS'):push=None
            if m==b'RDTSC':roles['timestamp'].add(p)
            if k==b'stop' and p not in self.new:
                self.term[i]=why.decode(); symbol=why.split(b'!')[-1]
                if symbol in (b'CreateMutexA',b'CreateSemaphoreA',b'_beginthreadex',b'CreateThread'):roles['refused-creator'].add(p)
                if m==b'CALL' or m.startswith(b'J'):roles['stopped-transfer'].add(p)
            if k in (b'service',b'bind',b'invoke',b'data',b'initializer',b'switch'):
                self.special[i]=k.decode();roles[k.decode()].add(p)
            if p in policy: ck(k==b'stop' and why.decode()==policy[p],'checkpoint '+hex(p));roles['gated-destination'].update([target] if target else [])
            if (p<D and p+n==D) or (p<E and p+n==E): self.forbidden.append((p,p+n,k.decode(),m.decode(),f))
            self.owner.append(f);self.k.append(typ if f else STOP);prior_owner=f;end=p+n
        ck(i==1422697 and matched==len(old) and len(self.local)==48 and sum(self.size[self.id(p)] for p in self.local)==137,'site/call/candidate census');ck(len(self.new)==7 and self.pc[self.id(E)-1]==E-1,'player wrapper layout');
        ck(sum((m,k,why,t)==(b'CALL',b'stop',b'not-near-direct-call',0) for m,k,why,t in self.cancel.values())==2,'held cancelCallback indirect calls')
        self.init=self.id(0x694d78);self.initial=self.id(0x694ec8); self.second=self.id(0x6958aa)
        for u in range(1,len(self.pc)):
            f=self.owner[u]; p=self.pc[u]; t=self.goal[u]; typ=self.k[u]; n=self.id(p+self.size[u]); d=self.id(t)
            if not f: continue
            if typ in (FLOW,BR,CALL,INIT) and n and self.owner[n]==f:self.nxt[u]=n
            if typ in (CALL,INIT):
                ck(n and self.nxt[u] and d and self.owner[d]==t,'incorrect entry/continuation '+hex(p));self.dst[u]=self.initial if typ==INIT else d
                self.incoming[t].append((p,f,'call' if typ==CALL else 'initializer'))
            elif typ in (JMP,BR) and d and (self.owner[d]==f or (typ==JMP and self.owner[d]==t)):
                self.dst[u]=d
                if self.owner[d]!=f:self.incoming[t].append((p,f,'tail'))
            elif typ==SW:
                ck(p in sw,'switch missing');self.arm[u]=tuple(self.id(v) for v in sw[p]);ck(all(v and self.owner[v]==f for v in self.arm[u]),'foreign/offcut switch arm')
            if self.dst[u]:self.rev[self.dst[u]].append(u)
            for v in self.arm.get(u,()):self.rev[v].append(u)
        ck(len(self.arm)==len(sw)==2,'switch mismatch'); self.localids={self.id(p) for p in self.local}
        # All actual incoming heads into any of the 48 labels, not merely the declared entry.
        arrivals={}
        for v in self.localids:
            u=v-1;adj=self.rev.get(v,[])+([u] if self.nxt[u]==v else []);arrivals[self.pc[v]]=sorted(self.pc[i] for i in adj if i not in self.localids)
        ck(not any(arrivals.values()),'foreign predecessor into candidate: '+str(arrivals));ck(all(D<=p<E+9 for p,t,*_ in self.target_rows if D<=t<E+9),'raw signed target into candidate');ck(not self.rev.get(self.id(E)) and [self.pc[x] for x in self.rev[self.id(D)]]==[E+4],'entry/lower attribution');
        ck(not any(D<=d<E+9 for d,n,f in old.values()) and not any(D<=n<E+9 for d,n,f in old.values()),'old edge or resume into body')
    def id(self,p):return self.index[p-LO] if LO<=p<HI else 0
    def returns(self,cut=frozenset()):
        good=bytearray(len(self.pc));todo=deque()
        for v,k in enumerate(self.k):
            if k==RET and v not in cut:good[v]=1;todo.append(v)
        while todo:
            v=todo.popleft()
            for u in (*self.rev.get(v,()),v-1):
                if u<=0 or good[u] or u in cut:continue
                k=self.k[u];n=self.nxt[u];t=self.dst[u]
                if k in (CALL,INIT): yes=good[t] and good[n]
                elif k==SW: yes=any(good[q] for q in self.arm[u])
                else:yes=good[t] or good[n]
                if yes:good[u]=1;todo.append(u)
        return good
    def walk(self,roots,ret,loose=False,cut=frozenset(),local=None):
        seen=set();todo=[self.id(p) for p in roots]; blocked=set()
        while todo:
            u=todo.pop()
            if not u or u in seen or (local is not None and self.owner[u]!=local):continue
            seen.add(u);k=self.k[u];n=self.nxt[u];d=self.dst[u]
            if u in cut or not self.owner[u] or k in (RET,STOP):continue
            if k==SW:todo.extend(self.arm[u]);continue
            if d:todo.append(d)
            if k in (CALL,INIT):
                if not ret[d]:blocked.add(u)
                if not loose and not ret[d]:continue
                if k==INIT:todo.append(self.second)
            if n:todo.append(n)
        return seen,blocked

def roleset(root,base,idx,cat,img,old):
    roles=defaultdict(set);roles['PE-entry']={0x694faa};roles['C-callback']={0x694ec8,0x6958aa};roles['window-procedure']={0x4012b0};roles['C-helper']={0x695734};roles['C-call']={0x694d78};roles['held-C++-dispatcher']={0x694da1};roles['registrar-helper']={0x65a6a0,0x6f94a0};roles['atexit-helper']={0x694c8c};roles['descriptor-helper']={0x6e9610};roles['descriptor-gap']={0x6564c0,0x6564d1}
    def check(n):return json.loads(pin(base.parent/('checks/'+n+'.json'),idx['integrity']['checks/'+n+'.json']))
    pe=word(img,60); opt=pe+24; ck(word(img,opt+28)==B and B+word(img,opt+16)==0x694faa,'entry');rows=[]
    for i in range(struct.unpack_from('<H',img,pe+6)[0]):
        name,vs,rva,size,off=struct.unpack_from('<8sIIII',img,opt+224+40*i);rows.append((name.rstrip(b'\0'),B+rva,off,min(size,vs)))
    def readva(p,n):
        matches=[img[off+p-va:off+p-va+n] for label,va,off,size in rows if va<=p and p+n<=va+size];ck(len(matches)==1,'not uniquely file backed: '+hex(p));return matches[0]
    def w(p):return word(readva(p,4),0)
    tls=B+word(img,opt+96+9*8);ck(w(w(tls+12))==0 and struct.unpack('<III',readva(0x8a68d4,12))==(0,0x694ec8,0x6958aa),'TLS/C slots')
    for p,(d,n,frame) in old.items():
        if frame:roles['frame'].update((p,d,n,*map(ns,frame.split(b',')[-2:])))
    # Collect conservative handler/installer labels independently. Table base is a file-backed signed
    # DATA range, cross-validated with ALL installer literals. Do not read beyond directory extent.
    table=0x993040; count=6870; values=struct.unpack('<%dI'%count,readva(table,count*4));ck(all(a<b for a,b in zip(values,values[1:])),'handler data order'); safe={B+v for v in values}; textva,off,size=next((v,o,n) for lab,v,o,n in rows if lab==b'.text');text=memoryview(img)[off:off+size]; ins={textva+m.start():word(text,m.start()+1) for m in re.finditer(rb'\x68....\x64\xa1\0\0\0\0',text,re.S)};ck(len(ins)==count and set(ins.values())==safe,'handler data and distinct literal mismatch');roles['raw-installer'].update(ins);roles['resolved-handler'].update(safe);scopes={word(text,m.start()+3) for m in re.finditer(rb'\x6a\xfe\x68....\x68....\x64\xa1\0\0\0\0',text,re.S)}
    for p,(d,n,f) in old.items():
        if f.startswith(b',FrameAction::open,'):ck(readva(p-5,1)==b'\x68','frame scope field');scopes.add(w(p-4))
    scoped=set()
    for s in scopes:
        j=0
        while True:
            parent,flt,body=struct.unpack('<III',readva(s+16+12*j,12));
            if not((parent==0xfffffffe or parent<j) and LO<=body<HI and (not flt or LO<=flt<HI)):break
            scoped.add(body);scoped.update([flt] if flt else []);j+=1
        ck(j,'empty scope')
    rdv,rdo,rds=next((v,o,n) for lab,v,o,n in rows if lab==b'.rdata');rd=memoryview(img)[rdo:rdo+rds];unwind=set();catches=set();rec=0
    for m in re.finditer(rb'[\x20-\x22]\x05\x93\x19',rd):
        pos=m.start();ck(pos%4==0,'unaligned function info');states,actions,tries,blocks=struct.unpack_from('<4I',rd,pos+4);rec+=1
        if states:unwind.update(v for _,v in struct.iter_unpack('<II',readva(actions,states*8)) if v)
        for j in range(tries):
            n,handlers=struct.unpack('<II',readva(blocks+j*20+12,8));catches.update(w(handlers+16*i+12) for i in range(n))
    roles['handler']=safe|unwind|catches|scoped;ck((rec,len(scopes),len(scoped),len(roles['handler']))==(6869,9,16,23116),'handler coverage');
    ctorraw=pin(base.parent/'checks/constructors.tsv','1bc9c2fb905f3882a0844921eae3138371b02c566f200457705d0052a85e295e'); ct=list(tsv(ctorraw)); tablewords=[(p,w(p)) for p in range(0x8a4a48,0x8a68d0,4) if w(p)];ck(tablewords==[(ns(r['slot_va']),ns(r['root'])) for r in ct],'ctor slot identity/order');roots={ns(r['root']):r for r in ct};roles['C++-root'].update(roots);ck(len(roots)==1301 and roots[R]['slot_index']=='296' and ns(roots[R]['slot_va'])==SLOT and roots[R]['first_site']=='0x694bff','named slot and refusal');ctor=check('constructors');ck(ctor['authorized'] is False and ctor['dispatch_gate']=={'site':'0x694da1','reason':'offline:crt.constructor_dispatch'} and ctor['first_blocked_slot']['index']==1 and ctor['first_blocked_slot']['site']=='0x694bff','ordered startup refusal');
    st=check('startup');roles['native-review']={ns(x['entry']) for x in st['native_review']}; sv=check('service-bindings');roles['service-refusal'].update(map(ns,sv['not_services'])); pol={}
    for r in tsv(pin(root/'tools/offline/checkpoints.tsv',POL)):
        if r['image']!='sho':continue
        if r['primary_va']!='-':roles['checkpoint'].add(ns(r['primary_va']))
        if r['additional_evidence_vas']!='-':roles['checkpoint-evidence'].update(map(ns,r['additional_evidence_vas'].split()))
        if r['if_presented'] in ('unsupported','gated'):pol[ns(r['primary_va'])]='offline:'+r['id']
    roles['policy']=set(pol);ck(len(pol)==39,'checkpoint population');
    for rel,pinsha in idx['source_snapshot'].items():
        if rel.startswith(('tools/lift/whole/','tools/lift/integer/')) and rel.endswith(('.hpp','.cpp','.py')):roles['source-runtime-anchor'].update(literal(pin(base.parent/'source'/rel,pinsha)))
    for rel,s in cat['inputs']['compiler'].items():
        if rel.startswith('runs/sho-') and rel.endswith(('/approved.tsv','/proposed.tsv','/grants.tsv','/verified-owners.json')):roles['previous-authority-evidence'].update(literal(pin(root/rel,s)))
    for nm,s in SCR.items():roles['W22-script-witness'].update(literal(pin(root/W22/'output'/(nm+'.tsv'),s)))
    rel=W22+'/checks/preflight.json';pf=json.loads(pin(root/rel,cat['inputs']['compiler'][rel]));roles['W22-getter-closure'].update(map(ns,pf['records']));
    for cl in pf['summary']['clear_destination_closures'].values():roles['W22-getter-closure'].update(map(ns,cl['owners']))
    ck(len(roles['W22-getter-closure'])==42,'prior getter closure'); roles['named-registration']={R};roles['named-exit']={0x89d390}; roles['cancel-registration']={0x890070};
    csr=check('cold');ck(csr['conditional_cold']['entered_second_callback_in_graph'] is False,'prior cold boundary');signed={'startup_states':st['frontier']['states'],'startup_first_stops':[r['va'] for r in st['frontier']['first_stops']],'conditional_cold':[(q['va'],q['reason']) for q in csr['conditional_cold']['frontier']],'table_first_blocked':ctor['first_blocked_slot'],'registration_row':roots[R],'neighbors':[[hex(p),hex(w(p))] for p in range(SLOT-8,SLOT+9,4)]};return roles,pol,signed,readva

def bindings(root,readva,roles):
    def allrows(name,digest):return list(tsv(pin(root/name,digest)))
    def unique(q,why):ck(len(q)==1,why);return q[0]
    rows=allrows('runs/sho-wave1-913311e/output/BindingIndex/bindings_ext.tsv',W1);lbl=allrows('runs/sho-source-labels-913311e/labels.tsv',L39);refs=allrows('runs/sho-source-labels-913311e/refs.tsv',R39); result={}
    for name,e,r,s in [('player',E,R,SLOT),('cancelCallback',CE,0x890070,0x8a5018)]:
        row=unique([q for q in rows if q['module']=='BigWorld' and q['member']==name and q['kind']=='method'],'W1 identity');ck((ns(row['target_va']),ns(row['registration_va']),ns(row['crt_slot_va']),ns(row['registrar_va']),row['name_source'])==(e,r,s,0x65a6a0,'literal'),'binding'); label=unique([q for q in lbl if q['source']=='exports' and q['scope']=='BigWorld' and q['name']==name and q['role']=='method'],'W39 identity');ck((ns(label['target']),ns(label['witness']))==(e,r),'W39 tuple'); refs1=[int(q['source_line']) for q in refs if q['export_line']==label['line']];ck(len(set(refs1))==len(refs1),'duplicate use');ck(readva(s,4)==struct.pack('<I',r) and readva(r,5)==b'\x68'+struct.pack('<I',e),'named slot points only to registration');result[name]={'W39_export_line':label['line'],'source_line_ids':refs1,'W1_direct_script_sites':int(row['direct_script_sites']),'native_authority':False}
    ck(len(result['player']['source_line_ids'])==120 and result['player']['W39_export_line']=='118','W39 player count');
    # These are annotation populations, not roots; do not smuggle orphan targets into seeds.
    for row in lbl:
        roles['W39-all-annotation-targets'].add(ns(row['target']));roles['W39-all-annotation-witnesses'].add(ns(row['witness']))
        if row['source']=='exports' and row['role']=='method':roles['W39-method-label'].add(ns(row['target']));roles['W39-registration-witness'].add(ns(row['witness']))
    ck(len(lbl)==2735 and [row['name'] for row in lbl if D<=ns(row['target'])<E+9]==['player'] and not any(D<=ns(row['witness'])<E+9 for row in lbl),'other source annotation in candidate')
    return result

def census(g,roots,ret,loose,cut,roles,services,label,detail=True):
    reach,no_ret=g.walk(roots,ret,loose,cut); va={g.pc[u] for u in reach}; entered=va&g.local.keys(); terminals={g.pc[u]:g.term.get(u,'unowned') for u in reach if g.k[u]==STOP}
    if not detail:return {'labels':seal(va),'owned_labels':seal(g.pc[u] for u in reach if g.owner[u]),'unowned_seed_terminals':seal(g.pc[u] for u in reach if not g.owner[u]),'candidate':hx(entered),'stopped_sites':seal(terminals),'service_sites':seal(va&services.keys()),'nonreturn_calls':seal(g.pc[u] for u in no_ret)}
    dangling=hx(g.pc[u] for u in reach if (g.k[u] in (JMP,BR) and not g.dst[u]) or (g.k[u] in (FLOW,BR,INIT,CALL) and not g.nxt[u]));covered={k:hx(v&va) for k,v in roles.items() if k not in ('owner','old-resume','thunk') and v&va}; return {'labels':seal(va),'candidate':hx(entered),'stopped_sites':{hex(k):v for k,v in sorted(terminals.items())},'missing_or_cross_owner_successor':dangling,'structurally_nonreturning_calls':hx(g.pc[u] for u in no_ret),'roles':covered,'service_rows':{hex(v):services[v] for v in sorted(va&services.keys())},'root_can_return':{hex(p):bool(ret[g.id(p)]) for p in roots},'local_possible_returns':hx(g.pc[u] for u in reach if g.k[u]==RET and g.owner[u] in roots),'cut_contacts':hx(g.pc[u] for u in reach&cut)}

def callers(g,targets,r,roles):
    result={}; cache={}
    for t in sorted(targets):
        rows=[]
        for p,o,kind in sorted(g.incoming[t]):
            if p in g.new:continue
            if o not in cache:
                cache[o]=tuple(g.walk([o],r,loose,local=o)[0] for loose in (False,True))
            rows.append([hex(p),hex(o),kind,*[g.id(p) in q for q in cache[o]]])
        result[hex(t)]={'old_call_or_tail':len(rows),'own_caller_entry_matched':sum(q[-2] for q in rows),'own_caller_entry_liberal':sum(q[-1] for q in rows),'eligible_evidence':rows,'returnable':bool(r[g.id(t)]),'role_at_target':sorted(role for role,vs in roles.items() if t in vs)}
    return result

def exact_derivative(g,ret,loose,cut,roles,services):
    """Compare invented entry against EXISTING call-site-qualified old caller entries.
    No generic RET-to-caller edge; matching a summary is not permission or guaranteed return.
    Distinguish the small old executable seed set from hypothetical old caller entries.
    """
    potential,nonreturn=g.walk([E],ret,loose,cut); newcalls={p:(d,n) for p,(d,n,_) in g.new.items() if g.id(p) in potential};oldroots={}; covered=set(); packets={}; pe=g.walk([0x694faa],ret,loose,cut)[0]
    for t in sorted({d for d,n in newcalls.values()}):
        shared=[]; witness=None; oldcut=g.walk([t],ret,loose,cut)[0]
        for p,o,kind in sorted(g.incoming[t]):
            if p in g.new or kind!='call':continue
            if o not in oldroots:oldroots[o]=g.walk([o],ret,loose,cut,local=o)[0]
            if g.id(p) not in oldroots[o] or g.id(p) in cut:continue
            shared.append(p)
            if witness is None:witness=(o,p)
        ck(witness,'no eligible old ordinary caller: '+hex(t));o,p=witness;old_active=g.walk([o],ret,loose,cut)[0];ck(g.id(p) in old_active and oldcut<=old_active and not g.localids&old_active,'old site-specific witness did not cover trial derivative');covered.update(oldcut);v={g.pc[u] for u in oldcut};
        packets[hex(t)]={'new_callers':hx(c for c,(d,n) in newcalls.items() if d==t),'old_eligible_ordinary_calls':seal(shared),'old_eligible_site_list':hx(shared),'old_witness_entry_call_target':[hex(o),hex(p),hex(t)],'old_callee_rows':seal(v),'old_services':{hex(p):services[p] for p in sorted(v&services.keys())},'old_callee_may_return_under_cut':bool(ret[g.id(t)]),'old_stops':{hex(g.pc[u]):g.term[u] for u in sorted(oldcut) if u in g.term},'guard_stamps':{k:hx(v&roles[k]) for k in ('raw-installer','handler','frame','exit-register','registrar-helper','sync-creator','allocation','policy','bind','invoke','initializer','switch','data','service-refusal') if v&roles[k]}}
    external=potential-g.localids;ck(external==covered,'outside cut is not exactly the union of previously entry-qualified old call cones');
    return {'eligible_trial_calls':{hex(p):[hex(d),hex(n),bool(ret[g.id(d)])] for p,(d,n) in sorted(newcalls.items())},'target_packets':packets,'external_cut':seal(g.pc[u] for u in external),'unwitnessed_external':0,'external_already_in_PE_entry_cut':seal(g.pc[u] for u in external&pe),'trial_services_not_in_PE_cut':hx(p for p in services if g.id(p) in external and g.id(p) not in pe),'candidate_local_nonreturn':hx(g.pc[u] for u in nonreturn&g.localids)}

def old_observations(g,readva,roles):
    # Preserve W40's eight image words (six adverse + two named literal forms), no inference
    # from RVA==VA. The source that looks like an interior word in .text is also a listed
    # direct call; report the complete signed label and its original successor, not a new edge.
    cases={0x687338:(0x43d3e8,'listed_call_window'),0x994348:(0x43d3c9,'rva_data'),0x99434c:(0x43d3f9,'rva_data'),0x994350:(0x43d429,'rva_data'),0x9956a8:(0x44fe40,'rva_data'),0x9956ac:(0x44fe6b,'rva_data'),0x88f751:(E,'player_registration_operand'),0x890071:(CE,'held_registration_operand')};out={}
    for pc,(v,role) in cases.items():
        raw=readva(pc,4);ck(word(raw,0)==v,'retained raw word changed');rec={'bytes_le':raw.hex(),'unaligned_word_as_VA':hex(v),'points_at_listed_start_if_read_as_VA':bool(g.id(v)),'other_typed_role':role,'no_edge':True}
        if role=='rva_data':
            resolved=B+v;ck(resolved in roles['resolved-handler'] and g.id(resolved) and not g.owner[g.id(resolved)],'resolved handler is not a preserved held label');rec.update(resolved_RVA_as_VA=hex(resolved),data_index=(pc-0x993040)//4,resolved_owner='none')
        elif role=='listed_call_window':
            u=g.id(pc);ck(u and g.k[u]==CALL and g.pc[g.dst[u]]==0x68b710 and g.pc[g.nxt[u]]==pc+5,'unrelated listed CALL');rec.update(enclosing_owner=hex(g.owner[u]),signed_target=hex(g.pc[g.dst[u]]),signed_resume=hex(g.pc[g.nxt[u]]),instruction_bytes=readva(pc,5).hex())
        else:ck(readva(pc-1,5)==b'\x68'+raw and g.id(pc-1),'literal registration row')
        out[hex(pc)]=rec
    return out

def held_control(g,ret,loose,cut):
    """Separate negative trial only, no mutation to owners, STOP rows, calls or continuations."""
    todo=[CE];seen=set();external=set();terminal=set();stalled=set();returns=set();contacts={}
    while todo:
        p=todo.pop()
        if p in seen:continue
        ck(p in g.cancel,'cancel local label escaped enclosure');seen.add(p);m,k,reason,d=g.cancel[p];n=p+g.size[g.id(p)]
        if k==b'ret':returns.add(p);continue
        if k==b'branch':
            todo.append(d)
            if m==b'JMP':continue
        elif k==b'stop':
            ck(m==b'CALL','unexpected cancel stop');
            if reason==b'not-near-direct-call':ck(not d,'unresolved target');terminal.add(p);continue
            ck(reason==b'call-unowned-resume' and d and g.owner[g.id(d)]==d,'not ordinary diagnostic');external.add(d);contacts[p]=(d,n)
            if not loose and not ret[g.id(d)]:stalled.add(p);continue
        else:ck(k==b'native','cancel role')
        todo.append(n)
    ext=g.walk(external,ret,loose,cut)[0];return {'frozen_rows':len(g.cancel),'local_labels':hx(seen),'ordinary_contact_if_reached':{hex(p):[hex(d),hex(n)] for p,(d,n) in sorted(contacts.items())},'nonreturning_local_calls':hx(stalled),'retained_indirect_stop':hx(terminal),'local_RET':hx(returns),'whole_cut':seal(seen|{g.pc[u] for u in ext}),'candidate_edges_emitted':0,'control_admitted':False}

def preimage(g,targets,ret,loose):
    # Exact reverse preimage; callee-return never creates a generic callee-to-caller edge.
    seen={g.id(p) for p in targets};todo=list(seen);init=g.init
    while todo:
        u=todo.pop();preds=list(g.rev.get(u,())); q=u-1
        if q>0 and g.nxt[q]==u and (g.k[q] not in (CALL,INIT) or loose or ret[g.dst[q]]):preds.append(q)
        if u==g.second and (loose or ret[g.initial]):preds.append(init)
        for v in preds:
            if v and v not in seen:seen.add(v);todo.append(v)
    return {g.pc[q] for q in seen}

def projection(g,raw,export,select):
    if not select:return sha(raw),sha(export)
    ch={line:line.split(b'\t') for line in g.local.values()};patches={}
    for original,columns in ch.items():
        p=ns(columns[0]);columns[3]=hex(E).encode()
        if p in g.new:columns[5]=b'call';columns[7]=b'\n'
        patches[original]=b'\t'.join(columns)
    h=hashlib.sha256();buf=bytearray()
    for line in io.BytesIO(raw):
        buf.extend(patches.get(line,line));
        if len(buf)>262144:h.update(buf);buf.clear()
    h.update(buf);lines=export.splitlines(keepends=True);ck(all(x.endswith(b'\n') for x in lines),'owner LF'); new=b'0043d430\tFUN_0043d430\t0\tDEFAULT\t137\t0043d3b0-0043d438\n';ck(not any(x.startswith(b'0043d430\t') for x in lines),'old owner');return h.hexdigest(),sha(lines[0]+b''.join(sorted(lines[1:]+[new])))

def audit(a):
    root=a.root; base=a.baseline; ss=a.baseline_sha; cs=a.baseline_catalog_sha; ix=a.baseline_index_sha; sel=selection(pin(a.approved,a.approved_sha));w38=root/W38; idx38=json.loads(pin(w38/'INDEX.json',I38));cat38=json.loads(pin(w38/'generated/generated.json',C38));ck(ss in (S38,S40),'unrecognized baseline sites');
    if ss==S38:ck((cs,ix)==(C38,I38),'unrecognized W38 tuple')
    else:ck(base.resolve()==(root/W40/'generated').resolve() and (cs,ix)==(C40,I40),'W40 requires independently signed catalog/INDEX')
    ck(not (sel and a.post and ss!=S40),'W38 allows hypothetical player projection only, not a selected active post')
    if a.post:
        ck(a.owners and a.owners_sha,'post requires export and digest'); active=(root/'runs/sho-player-method-913311e'); intended=(ss==S40 and a.post.resolve()==(active/'generated').resolve() and a.owners.resolve()==(active/'export/functions.tsv').resolve()); identity=(not sel and a.post.resolve()==base.resolve() and a.owners.resolve()==(root/(W22 if ss==S38 else W40)/'export/functions.tsv').resolve());ck(intended or identity,'post must be the named W41 lineage or exact empty predecessor identity')
    idx=json.loads(pin(base.parent/'INDEX.json',ix));cat=json.loads(pin(base/'generated.json',cs));f=cat['files'];ck(f['sites.tsv']==ss==idx['integrity']['generated/sites.tsv'] and idx['integrity']['generated/generated.json']==cs,'baseline chain');oldowner=O38 if ss==S38 else O40; ck((cat['inputs']['client'],cat['inputs']['listing'],cat['inputs']['policy'],cat['inputs']['functions'])==(IMG,IR,POL,oldowner),'baseline input tuple'); before=pin(root/(W22 if ss==S38 else W40)/'export/functions.tsv',oldowner); img=pin(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMG)
    def get(n):return pin(base/n,f[n])
    pg=get('program.cpp');old=triples(pg); roles,policy,signed,readva=roleset(root,base,idx,cat,img,old);ck(idx['integrity']['checks/startup.json']==idx38['integrity']['checks/startup.json'],'changed old PE/review startup receipts'); signed['predecessor_sites']=ss; signed['W38_prior_startup_anchor']=idx38['integrity']['checks/startup.json'];meta=bindings(root,readva,roles);sw={}
    for row in tsv(get('switches.tsv')):
        p,o,c,j,d,table=(ns(row[k]) for k in ('pc','owner','cmp','ja','default','table'));v=tuple(map(ns,row['targets'].split(',')));ck(v==struct.unpack('<5I',readva(table,20)) and p not in sw,'switch vector');roles['switch-identities'].update((p,o,c,j,d,table,*v));sw[p]=v
    holds=list(tsv(pin(root/W22/'output/ExposureGate/holds.tsv','2e1a42d9f1ea51104233e42f7ad57d2cf44ea2d30d085873fcdb88902cdeb149'))); ck(len(holds)==643 and all(not (ns(x['entry'])<E+9 and D<ns(x['end_exclusive'])) for x in holds),'W22 held getter overlaps new projection');roles['W22-preserved-held']={ns(x['entry']) for x in holds}; signed['W22_held_scope']={'families':len(holds),'unresolved_transfer_examples':{x['entry']:x['reasons'] for x in holds if x['entry'] in ('0x432da0','0x47f870','0x529920')},'no_waivers':True}
    if ss==S40:
        previous=list(tsv(pin(root/W40/'proposed.tsv','f5a6ae7950cdb01c6dddd107125af74c2fdffaeabaf6727af30a4a1158a5d589'))); roles['W40-four-previous-owner']={ns(x['entry']) for x in previous};ck(len(roles['W40-four-previous-owner'])==4 and E not in roles['W40-four-previous-owner'] and CE not in roles['W40-four-previous-owner'],'W40 owner scope')
    for row in tsv(before):
        e=ns(row['entry_va']);roles['owner'].add(e)
        if row['thunk']=='1':roles['thunk'].add(e)
        if row['name'].startswith(('Catch','Unwind')):ck(e in roles['handler'],'held handler outside census')
    raw=get('sites.tsv');g=Graph(raw,old,sw,img,roles,policy);services={ns(row['va']):row['service'] for row in tsv(get('services.tsv'))};ck(services.keys()==roles['service'] and len(services)==1969 and len(roles['frame'])==36,'service and frame roster');
    roles['listed-installer']={p for p in roles['raw-installer'] if g.id(p)};roles['installer-owner']={g.owner[g.id(p)] for p in roles['listed-installer'] if g.owner[g.id(p)]};roles['allocation']={p for p,v in services.items() if v in ('allocate_new','allocate_array','c_allocate','aligned_allocate')};roles['sync-creator']={p for p,v in services.items() if v in ('mutex_create','semaphore_create')}; roles['sync-creator-owner']={g.owner[g.id(p)] for p in roles['sync-creator']};ck((len(roles['raw-installer']),len(roles['listed-installer']),len(roles['installer-owner']),len(g.registrations),len(roles['exit-callback']),len(roles['sync-creator']))==(6870,6869,6866,1084,1080,21),'installer/callback/creator coverage');
    members=pin(root/'runs/sho-wave1-913311e/output/EngineTypes/members.tsv','c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397');roles['method-creator-member-witness']={ns(x['method_creator_call_va']) for x in tsv(members) if x['method_creator_call_va']};
    for lab in ('source-runtime-anchor','previous-authority-evidence','handler','raw-installer','frame','old-resume','owner','thunk','W22-script-witness','W22-getter-closure','policy','gated-destination','checkpoint','checkpoint-evidence','PE-entry','C-callback','C++-root','exit-callback','exit-register','service','switch-identities','bind','invoke','data','initializer','service-refusal','window-procedure','sync-creator','method-creator-member-witness'):
        ck(not roles[lab]&set(range(D,E+9)),'protected byte in area: '+lab)
    targets={d for d,n,f in g.new.values()}; forbidden={'handler','raw-installer','policy','gated-destination','frame','thunk','checkpoint','service','bind','invoke','data','initializer','switch-identities','exit-callback','exit-register','C-callback','C++-root','PE-entry','registrar-helper','descriptor-helper','sync-creator','window-procedure'}
    for v in targets:ck(v in roles['owner'] and all(v not in roles[q] for q in forbidden),'protected direct callee '+hex(v))
    ck(len(targets)==6 and g.registrations[R+30]==(R+25,0x89d390) and g.creators[R+20]==(R,0x65a6a0),'registration role or ordinary callee count');ck(g.term[g.id(0x404371)]=='not-near-direct-call' and g.term[g.id(0x419ec4)]=='import:KERNEL32.dll!GetFileAttributesExA','virtual caller or unrelated service refusal');ck(g.term[g.id(0x694da1)]=='offline:crt.constructor_dispatch' and g.term[g.id(0x694f37)].endswith('!_encode_pointer'),'startup/control drift');
    r=g.returns(); critical_ids={g.id(p) for lab in ('handler','raw-installer','frame','exit-register','exit-callback','checkpoint','service','bind','invoke','data','initializer','switch-identities','registrar-helper','atexit-helper','descriptor-helper','sync-creator','C++-root','timestamp') for p in roles[lab] if g.id(p)}; specials=set(g.special); clean=g.returns(specials);guard=g.returns(critical_ids);ck(not r[g.initial] and r[g.second],'C callback return evidence');cuts={};origin={}; wide={}; exactbytes=set(range(D,E+9));keys={'named-registration','named-exit','cancel-registration','PE-entry','native-review','C-callback','C-helper','C-call','held-C++-dispatcher','window-procedure','C++-root','handler','installer-owner','exit-callback','service','W22-getter-closure','W22-script-witness','registrar-helper','method-creator-call','method-creator-owner','method-creator-member-witness','W39-registration-witness','sync-creator-owner','refused-creator','descriptor-helper','frame','bind','invoke','data','initializer','policy','switch-identities'}
    for mode,ret,loose,cut in [('matched',r,False,set()),('liberal',r,True,set()),('first_generated_effect',clean,False,specials),('first_protected_or_effect',guard,False,critical_ids)]:
        cuts[mode]={'trial_derivative_vs_qualified_old_callers':exact_derivative(g,ret,loose,cut,roles,services),'held_cancel_only':held_control(g,ret,loose,cut)}
        for name,p in [('hypothetical-player',E),('named-registration',R),('held-registration',0x890070),('PE-entry',0x694faa),('virtual-caller',0x404371)]:cuts[mode][name]=census(g,[p],ret,loose,cut,roles,services,name)
        if mode in ('matched','liberal'):
            inc=preimage(g,g.local.keys(),ret,loose);ck(inc==g.local.keys(),'exterior reach into player in '+mode);origin[mode]={'all_candidate_preimages':hx(inc),'entry_preimage':hx(preimage(g,[E],ret,loose)),'lower_preimage':hx(preimage(g,[D],ret,loose))};ck(origin[mode]['entry_preimage']==[hex(E)],'external registered entry');
            wide[mode]={}
            rolekeys=keys|{'W39-all-annotation-witnesses','W22-preserved-held','raw-installer','listed-installer','exit-register','exit-register-owner','resolved-handler','checkpoint-evidence','service-refusal','sync-creator','atexit-helper'}
            if ss==S40:rolekeys.add('W40-four-previous-owner')
            for role in sorted(rolekeys):
                rr=roles[role];overlap=rr&exactbytes;ck(not overlap,'actual/retained root role in trial enclosure: '+role); w=census(g,rr,ret,loose,cut,roles,services,role,False);ck(not w['candidate'],'old-origin exposed new label');wide[mode][role]=w
            # Do not convert W39 annotations into executable roots. Stress all OTHER labeled method targets separately.
            for lab in ('W39-method-label','W39-all-annotation-targets'):
                w=census(g,roles[lab]-{E},ret,loose,cut,roles,services,lab,False);ck(not w['candidate'],'other W39 annotation reaches player');wide[mode][lab+'-other-than-player_counterfactual']=w
            for name in ['named-registration','held-registration','PE-entry','virtual-caller']:ck(not cuts[mode][name]['candidate'],'method exposure from '+name)
    signed['retained_W40_words']=old_observations(g,readva,roles);callersets=callers(g,targets,r,roles);ck(all(x['own_caller_entry_matched'] for x in callersets.values()),'an old target lacks any qualified old caller');calls={hex(p):[hex(d),hex(n)] for p,(d,n,_) in sorted(g.new.items())};mayreturn=hx(g.pc[i] for i in g.localids if r[i]);first=g.walk([E],r,cut={g.id(p) for p in g.new})[0];direct_before={p for p in g.local if p in g.incoming and any(o!=E for _,o,_ in g.incoming[p])};ck(not direct_before,'old call or tail');
    sproj,oproj=projection(g,raw,before,sel);post=None
    if a.post:
        ck(a.owners and a.owners_sha==oproj,'independent expected owner seal');pin(a.owners,oproj);pin(a.post/'sites.tsv',sproj);pf=json.loads((a.post/'generated.json').read_bytes());ck(pf['inputs']['functions']==oproj and pf['files']['sites.tsv']==sproj,'post index inputs');after_pg=pin(a.post/'program.cpp',pf['files']['program.cpp']);pold=triples(after_pg);ck(pold==(old|g.new if sel else old),'post ordinary/guarded edge tuples');
        if sel:
            def once(b,old,new):ck(b.count(old)==1,'post unique grammar: '+repr(old));return b.replace(old,new)
            # Reverse the reviewed named record differences in memory, then compare the entire
            # original byte string. No C++ emission, execution or physical linkage claim.
            after_pg=once(after_pg,b'Transfer part_0043d3b0(Client&,u32);\nTransfer fn_0043d430(Client&,u32);\n',b'Transfer orphan_0043d3b0(Client&,u32);\n');after_pg=once(after_pg,b'{0x43d3b0,0x43d430,0x43d430,&part_0043d3b0},\n{0x43d430,0x43d439,0x43d430,&fn_0043d430},\n',b'{0x43d3b0,0x43d439,0x0,&orphan_0043d3b0},\n');after_pg=once(after_pg,f'std::array<CallEdge,{len(pold)}> edges'.encode(),f'std::array<CallEdge,{len(old)}> edges'.encode())
            for p,(d,n,_) in g.new.items():after_pg=once(after_pg,f'{{{p:#x},{d:#x},{n:#x}}},\n'.encode(),b'')
        ck(after_pg==pg,'changed non-reviewed generated dispatch, effect, root or ordinary caller record')
        for n in ('services.tsv','switches.tsv','image_data.json','image_data.cpp','guest_command.hpp','observed_header_fields.hpp','vfs_bootstrap_catalog.hpp','unlisted.bin','gaps.tsv'):
            ck(pf['files'][n]==f[n],'post immutable '+n);pin(a.post/n,f[n]);
        post={'static_rows_checked':True,'actual_W41_post':intended,'owners':oproj,'sites':sproj,'direct_edges':len(pold),'linked_verified':False}
    else:ck(not a.owners and not a.owners_sha,'owners require --post')
    return {'scope':'negative graph and role audit only; no ownership or execution authority','baseline':ss,'catalog':cs,'index':ix,'approved':a.approved_sha,'selected':sel,'projected':{'sites':sproj,'owners':oproj,'new_ordinary_calls_selected':calls if sel else {},'old_edges':len(old),'new_privileged_entries_or_resumes_from_old_origins':0},'signed_old_startup_W38':signed,'annotation_only':meta,'roots_unchanged_projected_by_no_foreign_predecessor':wide,'trial_independent_of_selection':{'call_triples':calls,'first_ordinary_cut':hx(g.pc[i] for i in first),'local_may_return':mayreturn,'old_returnable':sum(r)-len(mayreturn),'potential_returnable_after':sum(r),'all_origins':origin,'direct_callee_old_qualified_callers':callersets,'cuts':cuts,'inbound_raw_target_rows':[[hex(p),hex(t),m,k,hex(f)] for p,t,m,k,f in g.target_rows if D<=t<E+9],'held_cancel_indirect_stops':hx(p for p,(m,k,why,t) in g.cancel.items() if why==b'not-near-direct-call')},'roles':{k:seal(v) for k,v in sorted(roles.items())},'post':post}

def main():
    p=argparse.ArgumentParser(allow_abbrev=False);p.add_argument('--root',type=Path,required=True);p.add_argument('--baseline',type=Path,required=True);p.add_argument('--baseline-sha',required=True);p.add_argument('--baseline-catalog-sha',required=True);p.add_argument('--baseline-index-sha',required=True);p.add_argument('--approved',type=Path,required=True);p.add_argument('--approved-sha',required=True);p.add_argument('--post',type=Path);p.add_argument('--owners',type=Path);p.add_argument('--owners-sha');a=p.parse_args();print(json.dumps(audit(a),sort_keys=True,indent=2))
if __name__=='__main__':
    try:main()
    except (ValueError,KeyError,OSError,struct.error,IndexError) as e:print('REFUSED:',e,file=sys.stderr);sys.exit(2)
