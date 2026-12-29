"""Independent W32 transpose evidence. Reads inert PE, listings and ledgers; no lifted code runs."""
import argparse
import bisect
import csv
import gzip
import hashlib
import io
import json
import re
import struct
from collections import Counter, defaultdict, deque
from pathlib import Path

W30 = Path('runs/sho-aligned-storage-913311e')
W31 = Path('runs/sho-mutex-issuance-913311e')
EXP = Path('runs/sho-script-owners-913311e/export')
EXE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
SHA_INDEX = 'b925dbc665976284da6d7d22688fad11e0a07ff64a622443691a4fe81b3793fe'
SHA_SITES = 'e8fc25188f24009182966044559e013e6611b6488508717e328ba3f81357a380'
SHA_CAT = 'f43e72cf768a66da4c36a00513373fcd0e6b9cefa2c7d7741b2c93b696597d11'
SHA_IMG = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
SHA_FUNC = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
SHA_W31_ALLOW = 'ebd0c7e905f76b926421661039653fe635c0eddae7e7c58d7c9aafd2426d2e64'
PINS = {'': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
        '.tsv': '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
        '.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
        '.registers.tsv': 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489'}
THUNK, SLOT = 0x696d0c, 0x8a49b4
NAME = 'd3dx9_36.dll!D3DXMatrixTranspose'
FAMILY = {'matrix_transpose': (THUNK, SLOT, NAME),
          'matrix_translation': (0x696cfa, 0x8a49c0, 'd3dx9_36.dll!D3DXMatrixTranslation'),
          'matrix_scaling': (0x696d18, 0x8a49ac, 'd3dx9_36.dll!D3DXMatrixScaling')}
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\n'
SH = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
VH = b'va\tservice\timport\n'
# Bounds and literal setup bytes independently transcribed from the inert PE. This map
# is a closed inspection surface, not a list of permissions. All PCs are rediscovered.
FORMS = {
  0x4afa4a: (0x4af2d0, '8d8424a4000000508bc851', 0xac, 'self'),
  0x50cda1: (0x50cae0, '8d442454508bc851', 0x5c, 'self'),
  0x510f8e: (0x510ec0, '8d442410508bc851', 0x18, 'self'),
  0x5c712b: (0x5c70d0, '8b0783c050508d4c241451', 0x18, 'object-field'),
  0x5e89e8: (0x5e89b0, '8d442450508bc851', 0x58, 'self'),
  0x60dd8b: (0x60dd50, '8d542410528bc250', 0x18, 'self'),
  0x7f4d6e: (0x7f4d30, '8b4d0c83c40c518d54241452', 0x18, 'borrowed-argument'),
  0x7fa7bc: (0, '8d8d60ffffff518d95e0feffff52', None, 'orphan'),
}
# Additional interval for the one direct real caller of the early-return path,
# and the published immediate next call common to two resume PCs. Not new edges.
EXTRA = ((0x5edad1, 0x5edb20), (0x5a74f0, 0x5a7557), (0x5a6dd0,0x5a6ef4),
         (0x5e8680,0x5e869a), (0x817bf0,0x817c36), (0x694bed,0x694c95))
RESUME_LEN = dict(zip(FORMS,(7,5,5,2,3,2,3,3),strict=True))
EXISTING_CALLS = {0x50cda6:0x5a74f0,0x510f93:0x5a74f0,0x5a7530:0x5a6dd0,
                  0x5e8a0d:0x5e8680,0x5edb1b:0x817bf0}
W31_IDENT = ('d053e327ba28f74669b5f51dfae9dae737e50b19aed8de820e90d3eb7e3180e1',
             '029c81860c0fd788566b340f67b2407ef1aa8b8536059db3a0f64402e61c1fb6')
ROLE = {0x4afa4a:'indirect-only caller owner: LE32(0x4af2d0) at file offset 0x4b3a3c, no published direct caller',
        0x50cda1:'registration-bearing immediate callee 0x5a74f0: 0x5a753a -> 0x694c8c -> 0x694bed, frame open 0x694bf4 and retained _onexit stop 0x694c13',
        0x510f8e:'registration-bearing immediate callee 0x5a74f0: 0x5a753a -> 0x694c8c -> 0x694bed, frame open 0x694bf4 and retained _onexit stop 0x694c13'}

def need(test, msg):
    if not test: raise ValueError(msg)

def h(b): return hashlib.sha256(b).hexdigest()
def pin(path, sha):
    b = path.read_bytes(); need(h(b) == sha, 'pin: '+str(path)); return b

def tsv(b): return csv.DictReader(io.StringIO(b.decode('ascii')), delimiter='\t')
def out_tsv(head, rows):
    return ('\t'.join(head)+'\n'+''.join('\t'.join(map(str, row))+'\n' for row in rows)).encode('ascii')
def check_equal(a,b,why):
    # In particular reject bool vs int and integer vs float in typed operand graphs.
    need(json.dumps(a,separators=(',',':')) == json.dumps(b,separators=(',',':')), why)

def u16(b,o): return struct.unpack_from('<H', b,o)[0]
def u32(b,o): return struct.unpack_from('<I', b,o)[0]
def rel32(b,o): return struct.unpack_from('<i', b,o)[0]
def dword(x): return struct.pack('<I',x)

class PE:
    def __init__(self,b):
        self.b=b; hdr=u32(b,60); opt=hdr+24
        need(b[:2]==b'MZ' and b[hdr:hdr+4]==b'PE\0\0' and u16(b,hdr+4)==0x14c and u16(b,opt)==0x10b,'i386 PE32 required')
        self.base=u32(b,opt+28); self.entry=self.base+u32(b,opt+16); self.imp=self.base+u32(b,opt+104)
        self.loadcfg=self.base+u32(b,opt+96+10*8)
        self.sections=[]; end=opt+u16(b,hdr+20)
        for i in range(u16(b,hdr+6)):
            off=end+i*40; sz,rva,rawsz,pos=struct.unpack_from('<4I',b,off+8)
            self.sections.append((b[off:off+8].rstrip(b'\0').decode(),self.base+rva,pos,min(sz,rawsz),u32(b,off+36)))
        ((_,self.lo,self.pos,n,_),)=[s for s in self.sections if s[4]&0x20000000]; self.text=b[self.pos:self.pos+n]; self.hi=self.lo+n
    def off(self,v,n):
        for _,start,pos,size,_ in self.sections:
            if start<=v and v+n<=start+size:return pos+v-start
        raise ValueError(f'not backed by section {v:#x} +{n}')
    def at(self,v,n):
        start=self.off(v,n);return self.b[start:start+n]
    def w(self,v):return u32(self.at(v,4),0)
    def name(self,v):
        start=self.off(v,1);return self.b[start:self.b.index(b'\0',start,start+1024)].decode('ascii')
    def imports(self):
        found=[];desc=self.imp
        while any(self.at(desc,20)):
            ilt,_,_,dn,iat=struct.unpack('<5I',self.at(desc,20));dll=self.name(self.base+dn);i=0
            while self.w(self.base+ilt+4*i):
                word=self.w(self.base+ilt+4*i); slot=self.base+iat+4*i
                if not (word>>31):
                    symbol=self.name(self.base+word+2)
                    if symbol=='D3DXMatrixTranspose' or slot==SLOT:
                        need(self.w(slot)==word and dll+'!'+symbol==NAME and slot==SLOT,'ILT/name/IAT disagreement')
                        found.append(dict(descriptor=hex(desc),ilt=hex(self.base+ilt+4*i),iat=hex(slot),hint_name=hex(self.base+word),hint=u16(self.at(self.base+word,2),0),name=NAME))
                i+=1
            desc+=20
        need(len(found)==1,'import multiplicity');return found[0]
    def roots(self):
        table=self.w(self.loadcfg+64); n=self.w(self.loadcfg+68)
        return [self.entry,*(self.base+x for x in struct.unpack(f'<{n}I',self.at(table,n*4)))]


def direct(pe,pc,target):
    b=pe.at(pc,5);return b[0]==0xe8 and pc+5+rel32(b,1)==target

# Formal identities only. No dynamic operands are evaluated or substituted.
def R(i): return ['register',i,4]
def U(i): return ['unique',i,4]
def C(i): return ['const',i,4]
def A(i): return ['ram',i,4]
def op(k,o,*ins): return [k,o,list(ins)]
SPACE=['space','ram',0]; SP=R(16); DOWN=op('INT_SUB',SP,SP,C(4))
def callgraph(pc,target): return [DOWN,op('STORE',None,SPACE,SP,C(pc+5)),op('CALL',None,A(target))]

def push(r):return ['PUSH',[op('COPY',U(267520),R(r)),DOWN,op('STORE',None,SPACE,SP,U(267520))], '08']
def mov(dst,src):return ['MOV',[op('COPY',R(dst),R(src))],'']
def lea(dst,base,disp,tmp,rev=False):
    ins=[R(base),C(disp)] if rev else [C(disp),R(base)]
    return ['LEA',[op('INT_ADD',U(tmp),*ins),op('COPY',R(dst),U(tmp))],'']
def load(dst,base,disp=None):
    ptr=R(base) if disp is None else U(26112)
    addr=[] if disp is None else [op('INT_ADD',ptr,R(base),C(disp))]
    return ['MOV',addr+[op('LOAD',U(94720),SPACE,ptr),op('COPY',R(dst),U(94720))],'04']
def add(dst,c):
    x=R(dst); z=C(c); l=U(301056); p=['unique',301312,1];t=['unique',301568,1]; fl=lambda i:['register',i,1]
    return ['ADD',[op('INT_CARRY',fl(512),x,z),op('INT_SCARRY',fl(523),x,z),op('INT_ADD',x,x,z),op('INT_SLESS',fl(519),x,C(0)),op('INT_EQUAL',fl(518),x,C(0)),op('INT_AND',l,x,C(255)),op('POPCOUNT',p,l),op('INT_AND',t,p,['const',1,1]),op('INT_EQUAL',fl(514),t,['const',0,1])],'']
def expected(pc):
    _,_,delta,role=FORMS[pc]
    if role=='self':
        s,d=(8,0) if pc==0x60dd8b else (0,4)
        frame=[lea(s,16,delta-8,32512 if delta>127 else 30208),push(s),mov(d,s),push(d)]
    elif role=='object-field':frame=[load(0,28),add(0,80),push(0),lea(4,16,20,30208),push(4)]
    elif role=='borrowed-argument':frame=[load(4,20,12),add(16,12),push(4),lea(8,16,20,30208),push(8)]
    else:frame=[lea(4,20,0xffffff60,26624,True),push(4),lea(8,20,0xfffffee0,26624,True),push(8)]
    return frame+[['CALL',callgraph(pc,THUNK),'08']]

def corpus(root,intervals,watch):
    base=root/EXP/'indexed/sho.text.jsonl.gz'; inp={k:pin(Path(str(base)+k),v) for k,v in PINS.items()}; typed={}; refs=[]
    # Find any constant/address operand naming any byte of a collar (including
    # interior instruction bytes). Parse only those rows, not the whole IR into RAM.
    pattern=re.compile(rb'\["(?:ram|const)",(?:'+b'|'.join(str(i).encode() for i in sorted(watch))+rb'),\d+\]')
    for member in tsv(inp['.tsv']):
        band=int(member['band_va'],0);off=int(member['file_offset']); n=int(member['compressed_bytes']); body=gzip.decompress(inp[''][off:off+n]); ws=int(member['widths_offset']); end=ws+int(member['widths_bytes']);
        need(body.count(b'["space",')==end-ws,'selector sidecar coverage')
        for m in pattern.finditer(body):
            start=body.rfind(b'\n',0,m.start())+1;pc=int(body[start+1:body.index(b',',start)]); space,val,width=json.loads(m.group());refs.append((pc,val,'typed '+space+':'+str(width)))
        # Load only the disjoint bounded owner-local intervals needed below.
        wanted=sorted((max(band,a),min(band+65536,b)) for a,b in intervals if a<band+65536 and band<b)
        if not wanted:continue
        last=0
        for line in io.BytesIO(body):
            pc=int(line[1:line.index(b',')]);
            while last<len(wanted) and pc>=wanted[last][1]:last+=1
            if last==len(wanted):break
            w=line.count(b'["space",');
            if wanted[last][0]<=pc:
                _,sz,m,ops=json.loads(line);typed[pc]=(sz,m,ops,inp['.widths'][ws:ws+w].hex(),h(line))
            ws+=w
    return typed,refs

def baseline(root,base,sha,catsha):
    integrity=json.loads(pin(root/W30/'INDEX.json',SHA_INDEX))['integrity'];need(integrity['generated/sites.tsv']==SHA_SITES and integrity['generated/generated.json']==SHA_CAT,'W30 INDEX')
    w30=root/W30/'generated';cat0=json.loads(pin(w30/'generated.json',SHA_CAT))['files']; cat=json.loads(pin(base/'generated.json',catsha)); files=cat['files']; need(files['sites.tsv']==sha,'catalog sites');
    read=lambda n:pin(base/n,files[n]);raw=read('sites.tsv');services=read('services.tsv');program=read('program.cpp')
    protected={'program.cpp','gaps.tsv','unlisted.bin'}|{n for n in cat0 if n.startswith('operations/')};need({n:files.get(n) for n in protected}=={n:cat0[n] for n in protected},'changed dispatch, gaps or operation catalog')
    if (sha,catsha)!=(SHA_SITES,SHA_CAT):
        sealed=json.loads(pin(root/W31/'INDEX.json','0c194ceeb50928dd90d82fbbd665d01ba089f5ef8702a2ec912d8cf1e94aad10'))['integrity']
        need((sha,catsha)==W31_IDENT==(sealed['generated/sites.tsv'],sealed['generated/generated.json']),'not the separately sealed W31')
        prior=pin(root/W31/'approved.tsv',SHA_W31_ALLOW);changes={int(row['pc'],0):(int(row['owner'],0),'mutex_create','KERNEL32.dll!CreateMutexA') for row in tsv(prior)}
        need(len(changes)==17 and cat['inputs']['compiler'].get(W31.as_posix()+'/approved.tsv')==SHA_W31_ALLOW,'W31 provenance');delta(pin(w30/'sites.tsv',SHA_SITES),pin(w30/'services.tsv',cat0['services.tsv']),raw,services,changes,True)
    else:need(files==cat0,'W30 catalog')
    return raw,services,program,files

def parse_site(line):
    v,n,ops,o,m,k,t,why=line.rstrip(b'\n').decode().split('\t');return int(v,0),(int(n),int(ops),int(o,0) if o else 0,m,k,int(t,0) if t else 0,why)

def geometry(raw,program,pe,func):
    init={pc:pc-len(bytes.fromhex(blob)) for pc,(_,blob,_,_) in FORMS.items()}; watch0={i for pc,a in init.items() for i in range(a,pc+5+RESUME_LEN[pc])}
    detail={}; geom=bytearray(pe.hi-pe.lo); refs=[]; count=0
    # Include prologues and complete local continuations (until conservative cuts), plus matched frame records.
    intervals=sorted([*EXTRA,(THUNK,THUNK+6),*((owner,owner+55) for owner,_,_,_ in FORMS.values() if owner),*((a,pc+0xd0) for pc,a in init.items())]);
    # Coalesce overlaps, preserving monotonicity.
    merged=[]
    for a,b in intervals:
        if merged and a<=merged[-1][1]:merged[-1]=(merged[-1][0],max(merged[-1][1],b))
        else:merged.append((a,b))
    starts=[a for a,_ in merged]; stream=io.BytesIO(raw); need(stream.readline()==SH,'site columns')
    for line in stream:
        pc,(n,num,owner,m,k,t,why)=parse_site(line);off=pc-pe.lo;need(0<=off<len(geom) and n<=15 and not any(geom[off:off+n]),'overlapping/outside decoded geometry');geom[off:off+n]=bytes([n])+b'\xff'*(n-1);count+=1
        ix=bisect.bisect_right(starts,pc)-1
        if ix>=0 and pc<merged[ix][1]:detail[pc]=(n,num,owner,m,k,t,why)
        if t in watch0:refs.append((pc,t,'ledger target'))
        if m=='CALL' and pc+n in watch0:refs.append((pc,pc+n,'ledger saved resume'))
    need(count==1422697,'full site census')
    blocks=[];edges=[]
    for a,b,o in re.findall(rb'^\{(0x[\da-f]+),(0x[\da-f]+),(0x[\da-f]+),&(?:fn|part|orphan)_[\da-f]+\},$',program,re.M):
        x,y,z=(int(p,16) for p in (a,b,o));blocks.append((x,y,z));
        if x in watch0:refs.append((z,x,'dispatch head'))
        if y in watch0:refs.append((z,y,'dispatch end'))
    for a,b,c in re.findall(rb'^\{(0x[\da-f]+),(0x[\da-f]+),(0x[\da-f]+)(?:,FrameAction::[^}]+)?\},$',program,re.M):
        x,y,z=(int(p,16) for p in (a,b,c));edges.append((x,y,z));
        if y in watch0:refs.append((x,y,'edge target'))
        if z in watch0:refs.append((x,z,'edge return'))
    need(len(blocks)==45790 and len(edges)>61000,'program control tables')
    watch_sorted=sorted(watch0);claims=defaultdict(list)
    for row in tsv(func):
        owner=int(row['entry_va'],16)
        if owner in watch0:refs.append((owner,owner,'owner entry'))
        for rg in row['inclusive_ranges'].split(';'):
            x,y=(int(p,16) for p in rg.split('-')); j=bisect.bisect_left(watch_sorted,x)
            while j<len(watch_sorted) and watch_sorted[j]<=y:claims[watch_sorted[j]].append((owner,row['thunk']));j+=1
    for pc,start in init.items():
        owner=FORMS[pc][0];end=pc+5+RESUME_LEN[pc]; need(all(claims[v]==([(owner,'0')] if owner else []) for v in range(start,end)),f'body claim {pc:#x}')
        span=[b for b in blocks if b[0]<end and start<b[1]];need(len(span)==1 and span[0][0]<=start and end<=span[0][1] and (span[0][2]==owner if owner else True),'generated block overlap')
        need(detail[pc]==(5,3,owner,'CALL','stop',THUNK,'call-thunk') and detail[pc+5][2]==owner and detail[pc+5][0]==RESUME_LEN[pc],'original stop/owned resume')
    return init,watch0,geom,detail,refs,merged,edges,blocks

FLAGS=(512,514,516,518,519,523);FPCOND=tuple(range(0x1090,0x1094));CLOBBERS=frozenset([*range(4,12),*FLAGS,*FPCOND,*(r+i for r in range(0x1200,0x1400,0x40) for i in range(16))]);
def nodebytes(n,aggregate=False):
    if not n or n[0]!='register':return set()
    start,size=n[1:];ids=set(range(start,start+size));
    if aggregate and ids & set(range(0x280,0x284)):ids.update(FLAGS)
    if aggregate and ids & {0x10a2,0x10a3}:ids.update(FPCOND)
    return ids

def data_roles(ops,unset,result):
    # Track undefined bytes and only identity copies of the returned pointer. No
    # computation of register values, guessed pointer identity, flags or addresses.
    bad=set(); control=[];uses=[]; live=set(unset);ids=set(result);tmp=set()
    internal=any(k in ('BRANCH','CBRANCH') and args[0][0]=='const' for k,_,args in ops)
    for i,(k,o,args) in enumerate(ops):
        def whole(n):return n is not None and n[2]==4 and ((n[0]=='register' and n[1] in ids) or (n[0]=='unique' and n[1] in tmp))
        for j,arg in enumerate(args):
            bad.update(live & nodebytes(arg,True));
            if whole(arg):
                uses.append((i,j,k));
                if j==0 and k in ('CALLIND','BRANCHIND','RETURN'):control.append(i)
        copy=k=='COPY' and len(args)==1 and whole(args[0])
        if o and not internal:
            writes=nodebytes(o);live.difference_update(writes)
            if o[0] in ('register','unique'):
                s=ids if o[0]=='register' else tmp;s.difference_update({a for a in s if a<o[1]+o[2] and o[1]<a+4})
                if copy and o[2]==4:s.add(o[1])
    return frozenset(live),frozenset(ids),sorted(bad),control,uses

def liveness(pc,detail,typed,pe,edges):
    real_parents=sorted((a,c) for a,b,c in edges if b==FORMS[pc][0]);start=(pc+5,CLOBBERS,frozenset({0}),(),False);q=deque([start]);seen=set();adverse=set();sinks=set();results=set();retjoins=set();nodes=set();result_kills=set();live_at_cut=set()
    while q:
        at,stale,ids,returns,outer=q.popleft();state=at,stale,ids,returns,outer
        if state in seen:continue
        seen.add(state); nodes.add(at);need(len(seen)<4096 and at in typed and at in detail,f'unbounded or missing liveness row {at:#x}')
        n,num,owner,m,k,t,_=detail[at];sz,mn,ops,ws,_=typed[at];need((n,num,m)==(sz,len(ops),mn),'liveness/site mismatch')
        stale1,ids1,bad,ctrl,uses=data_roles(ops,stale,ids)
        if uses:results.add((at,tuple(uses)))
        if ids and not ids1:result_kills.add(at)
        if bad or ctrl:adverse.add((at,tuple(bad),tuple(ctrl)));continue
        def put(dest,rr=returns,oo=outer):q.append((dest,stale1,ids1,rr,oo))
        if k=='ret':
            code=pe.at(at,n);need(code[:1] in (b'\xc3',b'\xc2') and ws=='08' and ops[0]==op('LOAD',R(644),SPACE,SP) and ops[-1]==op('RETURN',None,R(644)),'near return graph')
            cleanup=u16(code,1) if code[:1]==b'\xc2' else 0;need(ops[1:-1]==[op('INT_ADD',SP,SP,C(4))]+([op('INT_ADD',SP,SP,C(cleanup))] if cleanup else []),'return cleanup graph')
            if returns:put(returns[-1],returns[:-1]);retjoins.add((at,returns[-1]))
            elif not outer and owner==0x5e89b0:
                need(real_parents==[(0x5edad1,0x5edad6)],'exact parent edge census')
                for site,resume in real_parents:
                    need(direct(pe,site,owner) and typed[site][1:4]==('CALL',callgraph(site,owner),'08') and detail[site][4]=='call' and detail[resume][2]==detail[site][2], 'parent edge evidence');put(resume,(),True);retjoins.add((at,resume))
            else:sinks.add((at,k))
        elif k=='call' and at in EXISTING_CALLS:
            need(EXISTING_CALLS[at]==t and (at,t,at+5) in edges and direct(pe,at,t) and typed[at][1:4]==('CALL',callgraph(at,t),'08') and len(returns)<2,'matched call edge evidence');put(t,returns+(at+5,))
        elif k in ('call','service','stop','bind','invoke','data','initializer'):
            sinks.add((at,k));live_at_cut.add((at,tuple(sorted(ids)),len(stale)))
        elif k=='native':put(at+n)
        elif k=='branch':
            need(any(o in ('CBRANCH','BRANCH') and args[0]==A(t) for o,_,args in ops),'branch target');put(t)
            if m!='JMP':put(at+n)
        else:raise ValueError('unknown site kind '+k)
    return dict(states=len(seen),visited=list(map(hex,sorted(nodes))),adverse=[dict(pc=hex(p),stale=list(map(hex,ss)),result_control=list(cc)) for p,ss,cc in sorted(adverse)],sinks=[(hex(p),k) for p,k in sorted(sinks)],matched_returns=[(hex(p),hex(r)) for p,r in sorted(retjoins)],result_reads=[(hex(p),u) for p,u in sorted(results)],result_kills=list(map(hex,sorted(result_kills))),at_cut=[dict(pc=hex(a),exact_result_register_offsets=list(map(hex,ids)),remaining_invalid_lane_ids=left) for a,ids,left in sorted(live_at_cut)])

def raw_ingress(pe,geom,watch):
    contacts=[];noise=[];text=pe.text
    def hit(src,dst,label,size,allow_unlisted=True):
        if dst not in watch:return
        mark=geom[src-pe.lo]; record=(src,dst,label)
        if mark==255 or (mark and size and mark!=size):noise.append(record)
        elif mark or allow_unlisted:contacts.append(record)
    for m in re.finditer(rb'[\xe8\xe9\xeb\x70-\x7f\xe0-\xe3]|\x0f[\x80-\x8f]',text):
        # re.finditer on two-byte Jcc may consume the apparent 2nd byte, which
        # is neither a short branch nor another long-branch opcode.
        j=m.start();v=pe.lo+j;opb=text[j];d=6 if opb==15 else 5 if opb in (232,233) else 2
        if j+d>len(text):continue
        dst=v+d+(rel32(text,j+d-4) if d>2 else struct.unpack_from('b',text,j+1)[0]);hit(v,dst,'raw relative transfer',d)
        if opb==232:hit(v,v+5,'raw E8 return',5)
    # FF /2,/3 calls at EVERY preceding byte, not just a guessed length. For
    # listed sources validate actual listed CALL separately; unlisted plausible
    # alternate endings are vetoes. Prefixes only enlarge this negative surface.
    prefixes={0x26,0x2e,0x36,0x3e,0x64,0x65,0x66,0x67,0xf0,0xf2,0xf3}
    for dst in sorted(watch):
        for n in range(2,16):
            src=dst-n;j=src-pe.lo;i=j
            if not 0<=j<len(text)-2:continue
            while i<j+n-1 and text[i] in prefixes:i+=1
            if i+2<=j+n and text[i]==255 and ((text[i+1]>>3)&7) in (2,3):hit(src,dst,'possible raw FF call return',n,True)
    # Entire inert file, including headers, alignment padding and last partial word.
    # Source for this contact kind is a FILE offset, never an invented VA.
    pattern=re.compile(b'(?=('+b'|'.join(re.escape(dword(v)) for v in sorted(watch))+b'))')
    for m in pattern.finditer(pe.b):contacts.append((m.start(),u32(m.group(1),0),'absolute PE word (file offset)'))
    for root in pe.roots():
        if root in watch:contacts.append((0,root,'PE entry/SafeSEH'))
    return contacts,noise

# Evidence from actual case labels and all explicit generated branch/call arms.
# Never import, compile or evaluate an operation body. Hex strings only.
CASE=re.compile(rb'^case (0x[0-9a-f]+):\n// guest (0x[0-9a-f]+) size=(\d+) ops=(\d+) kind=(\w+)\n([^\n]*)',re.M)

def emitted(base,files,geom,pe,watch,typed,detail):
    hits=[];cases={};labels=bytearray(len(geom));ncase=0;nband=0
    for fn,sha in files.items():
        if not fn.startswith('bands/'):continue
        src=pin(base/fn,sha);nband+=1
        for match in CASE.finditer(src):
            va=int(match[1],0);n=int(match[3]);k=match[5];body=match[6];i=va-pe.lo
            need(match[1]==match[2] and 0<=i<len(geom) and geom[i]==n and not labels[i],'unexpected emitted geometry');labels[i]=1;ncase+=1
            if va in typed:
                z,m,ops,ws,_=typed[va];need((z,m,len(ops),k.decode())==(n,detail[va][3],int(match[4]),detail[va][4]),'emitted graph metadata');cases[va]=(k,body)
            if k==b'branch':
                arm=re.match(rb'return branch\(0x[0-9a-f]+,(0x[0-9a-f]+),(0x[0-9a-f]+),',body);need(arm and int(arm[2],0)==va+n,'branch alternate');dests=[(int(arm[1],0),'emitted branch target'),(int(arm[2],0),'emitted branch alternate')]
            elif k in (b'call',b'initializer'):
                arm=re.fullmatch(rb'return (?:call|initialize_c)\(m,0x[0-9a-f]+,(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)\);',body);need(arm and int(arm[1],0)==va,'call arm');dests=[(int(arm[2],0),'emitted call target'),(int(arm[3],0),'emitted call return')]
            else:continue
            hits.extend((va,v,kind) for v,kind in dests if v in watch)
    need(ncase==1422697 and nband==75 and typed.keys()==cases.keys(),'generated case coverage')
    for pc in FORMS:
        ops=json.dumps(callgraph(pc,THUNK),separators=(',',':'));wanted=f'return stop({pc:#x},"CALL","call-thunk"); // {ops}'.encode();need(cases[pc]==(b'stop',wanted),'original stop arm')
    for pc,file,opname in [(0x5c7136,'e','op_SHL_ee3c921f159e43e2'),(0x7f4d7f,'1','op_SHL_1d7f43f90463778f')]:
        need(cases[pc][1].startswith(f'{opname}(m,{pc:#x},'.encode()),'adverse flag user binding');name=f'operations/{file}.cpp';src=pin(base/name,files[name]);a=src.index(('void '+opname+'(').encode());b=src.index(b'\n}',a);body=src[a:b];need(all(f's.prior_flag({off})'.encode() in body for off in (512,514,518,519,523)),'stale-flag operands')
    return hits,ncase


def corroborate(pc,typed,pe):
    # Check exact caller-side use of the restored stack local. This establishes
    # consistency with stdcall's two-dword pop, not a peek inside an unexamined DLL.
    uses={0x4afa4a:(0x4afa4f,8,0xa4,0),0x50cda1:(0x50cdbb,4,0x58,4),0x510f8e:(0x510fa8,4,0x14,4),0x5e89e8:(0x5e8a01,8,0x50,0),0x60dd8b:(0x60dd9d,4,0x10,0)}
    if pc not in uses:return None
    v,r,d,pushed=uses[pc];n,m,ops,ws,sha=typed[v];check_equal([m,ops,ws],lea(r,16,d,32512 if d>127 else 30208),'returned local reference');
    if pushed:need(pe.at(v-2,2)==b'\x6a\x04' and typed[v-2][1]=='PUSH','one intervening push before reuse')
    at=v+n
    if pc==0x60dd8b:
        need(at==0x60dda1 and pe.at(at,3)==bytes.fromhex('8d7314'),'interposed preserving LEA');check_equal(list(typed[at][1:4]),lea(24,12,20,26112,True),'interposed LEA writes ESI only');at+=3
    check_equal(list(typed[at][1:4]),push(r),'re-addressed local actually pushed')
    need(FORMS[pc][2]==8+d-pushed,'callee pop vs local use');return dict(expected_argument_pop=8,result='EAX = checked output (success)',post_local_use=hex(v),instruction=pe.at(v,n).hex(),disp=hex(d),prior_push_bytes=pushed,graph_sha=sha)


def final_local_extent(pc,pe,detail,typed):
    # These two remaining owners have small, explicit reservations with a 64-byte
    # memset frame naming the same local before the still-blocked intervening thunk.
    # All measurements here are encoded displacements and allocation extents.
    if pc not in (0x5e89e8,0x60dd8b):return None
    owner=FORMS[pc][0]; large=pc==0x5e89e8; reserve=0x84 if large else 0x44
    setpc,prior,first=(0x5e89c8,0x5e89db,0x5e89bf) if large else (0x60dd67,0x60dd7a,0x60dd5c)
    local=0x50 if large else 0x10; prefix=bytes.fromhex('55 8bec 83e4f0')+(b'\x81\xec'+dword(reserve) if large else b'\x83\xec\x44')+bytes.fromhex('535657')
    need(pe.at(owner,len(prefix))==prefix and owner+len(prefix)==first,'local reservation and saved registers')
    disp=local+4
    setup=b'\x6a\x40\x8d\x44\x24'+bytes([disp])+bytes.fromhex('6a00 50')+(b'' if large else bytes.fromhex('8bd9'))
    need(first+len(setup)==setpc and pe.at(first,len(setup))==setup and direct(pe,setpc,0x695020),'prior local extent literal')
    for at,value in ((first,64),(first+6,0)):
        n,m,ops,ws,_=typed[at];tem=U(543488);check_equal([m,ops,ws],['PUSH',[op('COPY',tem,C(value)),DOWN,op('STORE',None,SPACE,SP,tem)],'08'],'prior literal and selector')
    check_equal(list(typed[first+2][1:4]),lea(0,16,disp,30208),'prior frame destination')
    check_equal(list(typed[first+8][1:4]),push(0),'prior output pointer')
    need(detail[setpc][4:6]==('service',0x695020) and typed[setpc][1:4]==('CALL',callgraph(setpc,0x695020),'08'),'original prior local service')
    need(detail[prior][4:]==('stop',0x696ca6,'call-thunk') and direct(pe,prior,0x696ca6),'preceding stop must remain')
    need(12<=local and local+64==12+reserve and FORMS[pc][2]==local+8,'local not exactly last 64 bytes below aligned anchor')
    return dict(prologue_bytes=prefix.hex(),stack_allocation=hex(reserve),saved_gpr_bytes=12,prior_size_push=hex(first),prior_local_service=hex(setpc),still_stopped_predecessor=hex(prior),local_delta_after_argument_pop=hex(local),frame_delta=hex(local+8),extent=64)

def role_witness(pe,program,edges,detail,typed):
    owner=0x4af2d0;offsets=[m.start() for m in re.finditer(re.escape(dword(owner)),pe.b)];parents=[(a,c) for a,b,c in edges if b==owner];need(0x4b3a3c in offsets and not parents,'indirect-only owner evidence')
    for a,b in [(0x50cda6,0x5a74f0),(0x510f93,0x5a74f0),(0x5a753a,0x694c8c),(0x694c90,0x694bed),(0x694bf4,0x69557c)]:
        need((a,b,a+5) in edges and direct(pe,a,b) and detail[a][4]=='call' and typed[a][1:4]==('CALL',callgraph(a,b),'08'),'registration-chain evidence')
    need(b'{0x694bf4,0x69557c,0x694bf9,FrameAction::open,20,0x6955c0,0x694c7d},' in program and detail[0x694c13][-1]=='import:MSVCR80.dll!_onexit','frame/open-stop witness')
    return {hex(k):v for k,v in ROLE.items()}

def analyze(root,base,files,raw,program):
    pe=PE(pin(root/EXE,SHA_IMG));imp=pe.imports();fu=pin(root/EXP/'functions.tsv',SHA_FUNC)
    need(b'00696d0c\tD3DXMatrixTranspose\t1\tDEFAULT\t6\t00696d0c-00696d11\n' in fu,'exact named W22 thunk/extent')
    init,watch,geom,detail,arr,intervals,edges,blocks=geometry(raw,program,pe,fu)
    calls=[pe.lo+m.start() for m in re.finditer(b'\xe8',pe.text) if m.start()+5<=len(pe.text) and direct(pe,pe.lo+m.start(),THUNK)];need(calls==list(FORMS),'raw E8 census')
    slotrefs=[pe.lo+m.start() for m in re.finditer(re.escape(dword(SLOT)),pe.text)];need(slotrefs==[THUNK+2] and pe.at(THUNK,6)==b'\xff\x25'+dword(SLOT),'raw FF25/slot census')
    need([m.start() for m in re.finditer(re.escape(dword(SLOT)),pe.b)]==[pe.off(THUNK+2,4)] and dword(THUNK) not in pe.b,'absolute slot or thunk reference surface')
    typed,refs=corpus(root,intervals,watch);full,noise=raw_ingress(pe,geom,watch);physical,ncase=emitted(base,files,geom,pe,watch,typed,detail);arr.extend(refs);arr.extend(full);arr.extend(physical);role_facts=role_witness(pe,program,edges,detail,typed)
    need(detail[THUNK]==(6,1,THUNK,'JMP','stop',0,'indirect-or-local-branch') and typed[THUNK][1:4]==('JMP',[op('BRANCHIND',None,A(SLOT))],''),'tail JMP not stopped')
    gaps=list(tsv(pin(base/'gaps.tsv',files['gaps.tsv'])));actual_gaps=[(int(s['start'],0),int(s['end_exclusive'],0)) for s in gaps];need(len(actual_gaps)==27412,'gap census')
    info={};pool={};denials=[];collars=[]
    for pc,start in init.items():
        owner,blob,delta_out,role=FORMS[pc];need(pe.at(start,pc-start)==bytes.fromhex(blob),'raw collar')
        need(not any(a<pc+5 and start<b for a,b in actual_gaps),'raw gap intersects collar')
        cursor=start;rows=[]
        for intent in expected(pc):
            n,m,ops,ws,digest=typed[cursor];check_equal([m,ops,ws],intent,f'typed graph/order/selector at {cursor:#x}')
            need(detail[cursor][:5]==(n,len(ops),owner,m,'stop' if cursor==pc else 'native'), 'site roles')
            rows.append(dict(pc=hex(cursor),bytes=pe.at(cursor,n).hex(),mnemonic=m,ops=len(ops),selector=ws,line_sha=digest));cursor+=n
        need(cursor==pc+5,'missing/conflated return');rows.append(dict(pc=hex(cursor),bytes=pe.at(cursor,typed[cursor][0]).hex(),mnemonic=typed[cursor][1],selector=typed[cursor][3],line_sha=typed[cursor][4]))
        end=cursor+RESUME_LEN[pc];hits=[(s,d,k) for s,d,k in arr if start<=d<end]; exceptional={'typed const:4','ledger saved resume','raw E8 return','edge return'}
        bad=[(s,d,k) for s,d,k in hits if d>start and not (s==pc and d==pc+5 and k in exceptional)]
        reasons=[];live=None
        if not owner:reasons.append('unowned setup, call and resume (listed orphan; not a gap)')
        if bad:reasons.append('independent interior ingress: '+str([(hex(s),hex(d),k) for s,d,k in bad]))
        if owner:
            live=liveness(pc,detail,typed,pe,edges)
            for v in live['adverse']:reasons.append('volatile/result hold '+v['pc']+' stale '+','.join(v['stale'])+' result-control '+str(v['result_control']))
        if reasons:denials.append((hex(pc),'; '.join(reasons)))
        else:pool[pc]=(owner,pc+5,THUNK,SLOT,'matrix_transpose')
        prologue=[] if not owner else [(hex(v),pe.at(v,n).hex(),m,ws,sha) for v,(n,m,_,ws,sha) in sorted(typed.items()) if owner<=v<owner+31 and detail[v][2]==owner]
        info[hex(pc)]=dict(owner=hex(owner) if owner else None,rows=rows,prologue=prologue,role=role,frame_delta=hex(delta_out) if delta_out else None,raw_e8_target=hex(THUNK),owned=bool(owner),in_gap=False,arrivals=[(hex(s),hex(d),k) for s,d,k in hits],live=live,holds=reasons)
        info[hex(pc)]['callee_cleanup_witness']=corroborate(pc,typed,pe)
        info[hex(pc)]['final_local_extent']=final_local_extent(pc,pe,detail,typed)
        info[hex(pc)]['independent_role_veto']=role_facts.get(hex(pc))
        info[hex(pc)]['embedded_overlaps']=[(hex(s),hex(d),k) for s,d,k in noise if start<=d<end]
        collars.append((hex(pc),hex(start),hex(pc+5),role,hex(delta_out) if delta_out else '-'))
    return pool,denials,collars,dict(import_identity=imp,thunk_bytes=pe.at(THUNK,6).hex(),thunk_selector=typed[THUNK][3],text_slot_words=list(map(hex,slotrefs)),raw_E8s=list(map(hex,calls)),raw_unlisted_E8s=[],gap_count=len(actual_gaps),owner_count=34243,program_blocks=len(blocks),program_edges=len(edges),site_count=1422697,inputs={'exe':SHA_IMG,'functions':SHA_FUNC,'index':SHA_INDEX,**{'listing'+k:v for k,v in PINS.items()}},sites=info)

def proposal(pool):return HEADER+b''.join(('\t'.join([hex(pc),*(hex(v) for v in row[:-1]),row[-1]])+'\n').encode() for pc,row in sorted(pool.items()))

def choose(data,sha,pool):
    need(h(data)==sha and data.startswith(HEADER) and data.endswith(b'\n') and b'\r' not in data,'unbound/noncanonical approval');out={};prev=0
    for line in data[len(HEADER):].splitlines():
        pc,o,res,t,s,name=line.decode().split('\t');nums=[int(v,16) for v in (pc,o,res,t,s)];need(all(0<v<=0xffffffff and hex(v)==word for v,word in zip(nums,[pc,o,res,t,s])),'noncanonical address');p,owner,resume,target,slot=nums
        need(p>prev and name in FAMILY and (target,slot)==FAMILY[name][:2] and resume==p+5,'approval tuple');prev=p
        if name=='matrix_transpose':need(p not in ROLE and pool.get(p)==(owner,resume,target,slot,name),'held/nonmember transpose approval')
        out[p]=(owner,name,FAMILY[name][2])
    return out

def delta(before,sv,after,after_sv,chosen,mutex=False):
    prefix=b'import:KERNEL32.dll!CreateMutexA' if mutex else b'call-thunk'; before_h=hashlib.sha256(SH);seen=set()
    need(before.startswith(SH) and after.startswith(SH) and sv.startswith(VH) and after_sv.startswith(VH),'post table header')
    stream=io.BytesIO(before);stream.readline()
    for line in stream:
        v=int(line[:line.index(b'\t')],0)
        if v in chosen:
            owner,name,_=chosen[v];fields=line[:-1].split(b'\t');want_target=b'' if mutex else hex(FAMILY[name][0]).encode()
            need(fields==[hex(v).encode(),b'6' if mutex else b'5',b'4' if mutex else b'3',hex(owner).encode(),b'CALL',b'stop',want_target,prefix],'not an exact stopped site');fields[5]=b'service';fields[7]=b'';line=b'\t'.join(fields)+b'\n';seen.add(v)
        before_h.update(line)
    need(seen==chosen.keys() and before_h.hexdigest()==h(after),'post entire site projection');by={int(row[:row.index(b'\t')],0):row for row in io.BytesIO(sv[len(VH):])}
    for p,(_,name,provider) in chosen.items():
        need(p not in by,'existing service collision');by[p]=f'{p:#x}\t{name}\t{provider}\n'.encode()
    need(after_sv==VH+b''.join(by[p] for p in sorted(by)),'post entire services projection')

def band_projection(before,after,chosen):
    """Hash untouched bytes and compare the one exact two-line replacement per PC."""
    pos=0;expected=hashlib.sha256();data=memoryview(before)
    for pc,(_,name,_) in sorted(chosen.items()):
        marker=f'case {pc:#x}:\n// guest {pc:#x} size=5 ops=3 kind='.encode()
        original=marker+f'stop\nreturn stop({pc:#x},"CALL","call-thunk"); // '.encode()+json.dumps(callgraph(pc,FAMILY[name][0]),separators=(',',':')).encode()+b'\n'
        at=before.index(original,pos)
        expected.update(data[pos:at]);expected.update(marker+f'service\nlocal_call(m,{pc:#x},Service::{name});\n'.encode());pos=at+len(original)
    expected.update(data[pos:]);need(expected.hexdigest()==h(after),'unselected or malformed post case')


def projected_files(base,post,prior_files,files,chosen):
    need(set(prior_files)==set(files),'unexpected generated artifact set')
    owners=Counter(owner for owner,_,_ in chosen.values());byband=defaultdict(dict)
    for pc,row in chosen.items():byband[f'bands/{pc & ~65535:08x}.cpp'][pc]=row
    need(not set(byband)-set(prior_files),'no selected band')
    for name,digest in prior_files.items():
        if name in ('sites.tsv','services.tsv','program.json','functions.tsv'):continue
        after=pin(post/name,files[name])
        if name in byband:band_projection(pin(base/name,digest),after,byband[name])
        else:need(files[name]==digest,'post changed unrelated artifact: '+name)
    src=io.BytesIO(pin(base/'functions.tsv',prior_files['functions.tsv']));expected=hashlib.sha256(src.readline());zeroed=0;seen=set()
    for line in src:
        col=line[:-1].split(b'\t');o=int(col[0],16)
        if o in owners:
            remaining=int(col[-1])-owners[o];need(remaining>=0 and o not in seen,'owner stop count');seen.add(o);zeroed+=remaining==0;col[-1]=str(remaining).encode();line=b'\t'.join(col)+b'\n'
        expected.update(line)
    need(seen==owners.keys() and expected.hexdigest()==h(pin(post/'functions.tsv',files['functions.tsv'])),'post owner projection')
    meta=json.loads(pin(base/'program.json',prior_files['program.json']));n=len(chosen);meta['kinds']['stop']-=n;meta['kinds']['service']+=n;meta['local_effects']+=n;meta['stops']['call-thunk']-=n;meta['functions_with_stops']-=zeroed
    need(meta==json.loads(pin(post/'program.json',files['program.json'])),'post program summary projection')

def controls():
    # Invented declarative metadata only; never run or replay recovered operations.
    stale=frozenset({4,5,6,7,512,0x120e,0x1092});r=lambda i,w:['register',i,w]
    graph=[op('COPY',r(4,1),C(31)),op('COPY',U(1),R(4))];need(data_roles(graph,stale,{0})[2]==[5,6,7],'partial low-byte kill')
    need(data_roles([op('COPY',r(4,1),r(4,1))],stale,{0})[2]==[4],'self-read before write'); need(data_roles([op('COPY',U(1),r(640,4)),op('COPY',U(1),r(0x10a2,2)),op('COPY',U(1),r(0x1208,8))],stale,{0})[2]==[512,0x1092,0x120e],'packed aliases')
    alias=[op('COPY',U(23),R(0)),op('COPY',R(24),U(23)),op('BRANCHIND',None,R(24))];need(data_roles(alias,stale,{0})[3]==[2],'copied result control');need(not data_roles(alias[:2]+[op('COPY',r(25,1),['const',11,1]),alias[-1]],stale,{0})[3],'partial alias invalidation')
    no_kill=[op('CBRANCH',None,C(2),r(19,1)),op('COPY',R(4),C(22)),op('COPY',U(7),R(4))];need(data_roles(no_kill,stale,{0})[2]==[4,5,6,7],'conditional skip retains bytes')
    pc,owner=0x9901,0x9801;sample={pc:(owner,pc+5,THUNK,SLOT,'matrix_transpose')}; good=proposal(sample);base=SH+f'{pc:#x}\t5\t3\t{owner:#x}\tCALL\tstop\t{THUNK:#x}\tcall-thunk\n'.encode();aft=base.replace(b'\tstop\t',b'\tservice\t').replace(b'call-thunk',b'');newsv=VH+f'{pc:#x}\tmatrix_transpose\t{NAME}\n'.encode();sel=choose(good,h(good),sample);delta(base,VH,aft,newsv,sel)
    for data,pool in [(good,{}),(good.replace(b'0x9901',b'0x09901'),sample),(good.replace(b'0x9906',b'0x9908'),sample),(good+good[len(HEADER):],sample),(good.replace(b'0x8a49b4',b'0x8a49b0'),sample)]:
        try:choose(data,h(data),pool)
        except ValueError:continue
        raise ValueError('malformed synthetic approval accepted')
    for sa,sv in [(aft.replace(b'0x9801',b'0x9802'),newsv),(aft,newsv+newsv[len(VH):]),(base,newsv)]:
        try:delta(base,VH,sa,sv,sel)
        except ValueError:continue
        raise ValueError('synthetic drift accepted')
    old=f'case {pc:#x}:\n// guest {pc:#x} size=5 ops=3 kind=stop\nreturn stop({pc:#x},"CALL","call-thunk"); // '.encode()+json.dumps(callgraph(pc,THUNK),separators=(',',':')).encode()+b'\n'
    fresh=f'case {pc:#x}:\n// guest {pc:#x} size=5 ops=3 kind=service\nlocal_call(m,{pc:#x},Service::matrix_transpose);\n'.encode()
    band_projection(b'outside\n'+old+b'outside\n',b'outside\n'+fresh+b'outside\n',sel)
    for bad in (fresh.replace(b'transpose',b'scaling'),fresh+b'wrong collateral\n',fresh.replace(b'ops=3',b'ops=4')):
        try:band_projection(old,bad,sel)
        except ValueError:continue
        raise ValueError('malformed synthetic case projection accepted')
    print('Invented metadata controls passed: byte kills, packed aliases, COPY identity, conditional skip, signed site/service projection and case-body collateral drift.')

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--root',type=Path,default=Path('.'));p.add_argument('--baseline',type=Path);p.add_argument('--baseline-sha',default=SHA_SITES);p.add_argument('--baseline-catalog-sha',default=SHA_CAT);p.add_argument('--out',type=Path);p.add_argument('--approved',type=Path);p.add_argument('--approved-sha');p.add_argument('--post',type=Path);p.add_argument('--controls',action='store_true');a=p.parse_args()
    if a.controls:controls();return
    base=a.baseline or a.root/W30/'generated';raw,sv,prog,files=baseline(a.root,base,a.baseline_sha,a.baseline_catalog_sha);pool,holds,collars,report=analyze(a.root,base,files,raw,prog);manifest=proposal(pool)
    report.update(baseline_sites=h(raw),baseline_catalog=a.baseline_catalog_sha,proposal_sha=h(manifest));need(bool(a.approved)==bool(a.approved_sha) and (not a.post or a.approved),'separate approval and digest required')
    if a.approved:
        chosen=choose(a.approved.read_bytes(),a.approved_sha,pool);report['approved_sha']=a.approved_sha;report['approved_count']=len(chosen)
        for pc,(owner,name,_) in chosen.items():
            row=f'\n{pc:#x}\t5\t3\t{owner:#x}\tCALL\tstop\t{FAMILY[name][0]:#x}\tcall-thunk\n'.encode()
            need(row in raw,'approved tuple not an exact predecessor stop')
        if a.post:
            catb=(a.post/'generated.json').read_bytes();cat=json.loads(catb);post_files=cat['files'];delta(raw,sv,pin(a.post/'sites.tsv',post_files['sites.tsv']),pin(a.post/'services.tsv',post_files['services.tsv']),chosen)
            projected_files(base,a.post,files,post_files,chosen)
            before=json.loads(pin(base/'generated.json',a.baseline_catalog_sha));prior_inputs=dict(before['inputs']);post_inputs=dict(cat['inputs']);oldc=prior_inputs.pop('compiler');newc=post_inputs.pop('compiler')
            need(post_inputs==prior_inputs and cat['space']==before['space'],'changed post noncompiler provenance')
            if chosen or oldc!=newc:
                approve_name='runs/sho-matrix-data-913311e/approved.tsv';matcher='tools/lift/whole/matrix_calls.py';generator='tools/lift/whole/generate.py'
                need(set(newc)==set(oldc)|{approve_name,matcher} and newc.get(approve_name)==a.approved_sha and re.fullmatch('[0-9a-f]{64}',newc[matcher]) and all(newc[k]==v for k,v in oldc.items() if k!=generator) and newc[generator]!=oldc[generator],'post compiler provenance drift')
            report['post_catalog']=h(catb);report['post_sites']=post_files['sites.tsv']
    if a.out:
        a.out.mkdir(parents=True,exist_ok=True);(a.out/'proposed.tsv').write_bytes(manifest)
        (a.out/'deltas.tsv').write_bytes(out_tsv(('pc','out_delta','in_delta'),[(hex(pc),hex(FORMS[pc][2]),hex(FORMS[pc][2]) if FORMS[pc][3]=='self' else '0x0') for pc in pool]))
        allholds=[(pc,'local',why) for pc,why in holds]+[(hex(pc),'role',why) for pc,why in ROLE.items()]
        allholds.append((hex(THUNK),'boundary','FF25 tail JMP remains an indirect-or-local-branch stop; the slot or the import stub is never a grant'))
        allholds.sort(key=lambda row:int(row[0],0))
        (a.out/'holds.tsv').write_bytes(out_tsv(('pc','stage','reason'),allholds));(a.out/'after_roles.tsv').write_bytes(proposal({pc:v for pc,v in pool.items() if pc not in ROLE}))
        (a.out/'collars.tsv').write_bytes(out_tsv(('pc','start','resume','source','out_delta'),collars));(a.out/'receipt.json').write_bytes((json.dumps(report,indent=2,sort_keys=True)+'\n').encode())
    print(json.dumps({'local_rows':list(map(hex,pool)),'proposal_sha':h(manifest),'local_holds':holds,'after_roles':[hex(pc) for pc in pool if pc not in ROLE],'post':report.get('post_sites')},sort_keys=True))

if __name__=='__main__':
    try:main()
    except (ValueError,AssertionError,KeyError,IndexError,struct.error,OSError) as e:raise SystemExit('refused: '+str(e))
