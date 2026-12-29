"""Join a physical W42 kernel invocation to a W46 row using literal typed-record correspondence."""
from collections import defaultdict
import json,re
from records import need, pack, sha, walk

# These formats are static source records, not executable inputs.
CALL=re.compile(rb'(op_\w+_[0-9a-f]{16})\(m,(0x[0-9a-f]+)((?:,0x[0-9a-f]+u(?:ll)?)*)\)')
ARG=re.compile(rb'0x([0-9a-f]+)(u(?:ll)?)')
CASE=re.compile(rb'^case (0x[0-9a-f]+):\n// guest \1 size=(\d+) ops=(\d+) kind=(native|branch|stop|ret)\n([^\n]+)\n',re.M)
DEF=re.compile(rb'^(void|bool) (op_\w+_[0-9a-f]{16})\(Client& m,u32 pc((?:,Word p\d+)*)\) \{\n(.*?)^\}\n',re.S|re.M)
LIT=re.compile(rb'(\["(?:const|ram)",)(\d+)(,\d+\])')
REGISTER=re.compile(rb'(\["register",)(\d+)(,[124]\])')
BODYREG=re.compile(rb'(s\.(?:reg|put)\()(\d+)(,[124][,)])')

def kernel_case(r):return r.form not in ('RET','CALL') and r.ops[-1][0]!='BRANCHIND'
def typed(r):return pack([r.size,r.form,r.ops]).encode()[1:]

def scan_source(src):return {int(m[1],16):m for m in CASE.finditer(src)}

def mask(tail,regex): return regex.sub(rb'\g<1>*\g<3>',tail)
def fields(tail,regex):return tuple(int(m[2]) for m in regex.finditer(tail))

def correspondence(old,new):
    if len(old)!=len(new):return None
    a=dict(zip(old,new)); b=dict(zip(new,old)); return a if len(a)==len(b) and all(a[x]==y for x,y in zip(old,new)) else None

def encoded(before,after,changes,is_branch):
    if len(before)!=len(after) or before[0]!=after[0]:return False
    if is_branch:
        n=2 if before[0]==15 else 1; return before[:n]==after[:n]
    if not changes:return before==after
    # Changed machine bytes must be fully covered by disjoint, corresponding literal fields.
    delta=sum(1<<i for i,(a,b) in enumerate(zip(before,after)) if a!=b)
    options={0}
    for x,y in changes.items():
        candidates=set()
        for n in (1,2,4,8):
            a=x.to_bytes(16,'little')[:n]; b=y.to_bytes(16,'little')[:n]
            if a==b:continue
            for i in range(1,len(before)-n+1):
                if before[i:i+n]==a and after[i:i+n]==b:candidates.add(((1<<n)-1)<<i)
        options={s|t for s in options for t in candidates if not s&t}
    return any(not delta&~s for s in options)

def materialize(old,oldraw,dpc,m,new,transformed=None):
    goal=typed(new); source=old if transformed is None else transformed
    if mask(source,LIT)!=mask(goal,LIT):return None
    pairs=correspondence(fields(source,LIT),fields(goal,LIT));
    if pairs is None or m[4] not in (b'native',b'branch') or int(m[2])!=new.size or int(m[3])!=len(new.ops):return None
    diff={x:y for x,y in pairs.items() if x!=y}
    if transformed is None and not encoded(oldraw,new.raw,diff,new.form.startswith('J')):return None
    call=CALL.search(m[5]);
    if call is None or int(call[2],16)!=dpc or call[1][:-17]!=b'op_'+new.form.encode():return None
    if m[4]==b'branch':
        # Direct branch examples must have an entirely identical typed condition.
        # Only the final four-byte RAM label can be substituted; the physical wrapper
        # must actually use that donor label and its own next-record coordinate.
        _,_,oo=json.loads(b'['+old); edge=oo[-1];dest=new.ops[-1]
        if edge[0] not in ('BRANCH','CBRANCH') or edge[2][0][0]!='ram' or edge[2][0][2]!=4 or edge[2][0][:1]+edge[2][0][2:]!=dest[2][0][:1]+dest[2][0][2:]:return None
        if oo[:-1]!=new.ops[:-1] or edge[:2]!=dest[:2] or edge[2][1:]!=dest[2][1:]:return None
        prefix=re.fullmatch(rb'return branch\((0x[0-9a-f]+),',m[5].split(b',',1)[0]+b',')
        if not prefix:return None
        exp=prefix[0]+f'{edge[2][0][1]:#x},{dpc+new.size:#x},'.encode()+call[0]+b');'
        if m[5]!=exp:return None
    elif m[5]!=call[0]+b';':return None
    args=ARG.sub(lambda v:hex(pairs.get(int(v[1],16),int(v[1],16))).encode()+v[2],call[3]);
    if len(set(ARG.findall(args)))!=len(ARG.findall(call[3])):return None
    return call[1],args

def variant(old,oldraw,dpc,m,r):
    # Only direct GPR selectors in two physically witnessed record layouts.
    # Match literal ModRM/SIB fields; no addressing or instruction effects are evaluated.
    new=typed(r)
    if mask(old,REGISTER)!=mask(new,REGISTER):return None
    remap=correspondence(fields(old,REGISTER),fields(new,REGISTER))
    if remap is None:return None
    changes={a:b for a,b in remap.items() if a!=b}
    if not changes or any(v not in range(0,32,4) for pair in changes.items() for v in pair):return None
    def gpr(field):return remap.get(field*4,field*4)//4
    if len(oldraw)==3 and oldraw[:2]==b'\x66\x3b' and oldraw[2]>>6==3:
        b=oldraw[2];expected=oldraw[:2]+bytes([192|(gpr((b>>3)&7)<<3)|gpr(b&7)])
    elif len(oldraw)==4 and oldraw[0]==0x8b and oldraw[1]&0xc7==0x44:
        mrm,sib=oldraw[1:3]
        if sib>>3&7==4 or r.raw[2]>>3&7==4:return None
        expected=bytes([0x8b,(mrm&0xc7)|(gpr((mrm>>3)&7)<<3),(sib&192)|(gpr(sib>>3&7)<<3)|gpr(sib&7),oldraw[3]])
    else:return None
    if expected!=r.raw:return None
    trans=REGISTER.sub(lambda x:x[1]+str(remap[int(x[2])]).encode()+x[3],old)
    pair=materialize(old,oldraw,dpc,m,r,trans)
    return (pair,changes) if pair else None

def discover(c):
    goals={pc:r for pc,r in c.rows.items() if kernel_case(r)}; donor={}
    # Local sealed bands tend to contain the same literal shapes; prefer exact encodings first.
    bands=sorted(c.bands,key=lambda v:(v not in {x&~65535 for x in c.spans},v))
    for exact in (True,False):
        if not goals:break
        groups=defaultdict(lambda:defaultdict(list))
        for pc,r in goals.items():
            t=typed(r);k=(t if exact else mask(t,LIT),r.widths,r.raw[0]);groups[k][(t,r.raw)].append(r)
        prefixes={t[:t.index(b',',t.index(b',')+1)+1] for t,_,_ in groups}
        for band in bands:
            if not groups:break
            # Read compressed bands individually. C++ is read only for bands with a matching record.
            src=None; skipped=set()
            for d,tail,w in walk(*c.band(band)):
                pre=tail[:tail.index(b',',tail.index(b',')+1)+1]
                if pre not in prefixes:continue
                if not exact:
                    mark=(tail,w,c.raw(d,1))
                    if mark in skipped:continue
                k=(tail if exact else mask(tail,LIT),w,c.raw(d,1)[0]);variants=groups.get(k)
                if not variants:continue
                if src is None:src=scan_source(c.payload(f'bands/{band:08x}.cpp'))
                m=src.get(d)
                if not m or m[4] not in (b'native',b'branch') or not CALL.search(m[5]):continue
                if not exact:skipped.add(mark)
                for v,rr in list(variants.items()):
                    r=rr[0]; raw=c.raw(d,r.size)
                    if materialize(tail,raw,d,m,r) is not None:
                        for g in rr:donor[g.pc]=d;del goals[g.pc]
                        del variants[v]
                if not variants:del groups[k]
    if goals:
        groups=defaultdict(list)
        for r in goals.values():groups[mask(typed(r),REGISTER)].append(r)
        prefix={k.split(b',',2)[0]+b','+k.split(b',',2)[1] for k in groups}
        for band in sorted(c.bands):
            src=None
            for d,t,w in walk(*c.band(band)):
                if t[:t.index(b',',t.index(b',')+1)] not in prefix:continue
                k=mask(t,REGISTER)
                if k not in groups:continue
                if src is None:src=scan_source(c.payload(f'bands/{band:08x}.cpp'))
                m=src.get(d)
                if not m:continue
                for r in groups[k][:]:
                    if r.widths==w and variant(t,c.raw(d,r.size),d,m,r):
                        donor[r.pc]=d;del goals[r.pc];groups[k].remove(r)
                if not groups[k]:del groups[k]
            if not groups:break
    return donor,goals

def definitions(c):
    out={}; header=None
    for h in '0123456789abcdef':
        data=c.payload('operations/'+h+'.cpp');anchor=b'namespace whole {\n';top=data[:data.index(anchor)+len(anchor)]
        if header is None:header=top
        need(top==header,'operation header mismatch')
        for m in DEF.finditer(data):
            name=m[2];need(name not in out and name[-16:-15].decode()==h,'duplicate or wrong definition group');out[name]=m[0]
    return header,out

def kernel_id(body,size):
    pat=b' {\n    Step s(m,pc,'+str(size).encode()+b');\n    ';need(pat in body and body.endswith(b'\n}\n'),'step body');payload=body.split(pat,1)[1][:-3]
    return sha(str(size).encode()+b':Step:'+payload)[:16].encode()

def rejoin(c,donors):
    header,defs=definitions(c); names={}; uses={}; groups=defaultdict(lambda:defaultdict(list)); details={}
    need(set(donors)=={pc for pc,r in c.rows.items() if kernel_case(r)},'witness coverage')
    for pc,dpc in donors.items(): groups[dpc&~65535][dpc].append(c.rows[pc])
    for band,refs in groups.items():
        src=scan_source(c.payload(f'bands/{band:08x}.cpp'))
        for d,tail,w in walk(*c.band(band)):
            if d not in refs:continue
            for r in refs[d]:
                need(r.widths==w,'ordered selector mismatch'); old=c.raw(d,r.size)
                pair=materialize(tail,old,d,src[d],r);changes={};mode='exact' if old==r.raw else 'literal'
                if pair is None:
                    v=variant(tail,old,d,src[d],r);need(v is not None,'incompatible typed donor '+hex(r.pc));pair,changes=v;mode='register'
                name,args=pair;body=defs[name];need(name[-16:]==kernel_id(body,r.size),'signed donor kernel identity')
                if changes:
                    seen=set()
                    def label(a):
                        n=int(a[2]);seen.add(n);return a[1]+str(changes.get(n,n)).encode()+a[3]
                    body=BODYREG.sub(label,body);need(changes.keys()<=seen,'unwitnessed body register field')
                    key=name[:-16]+kernel_id(body,r.size);body=body.replace(name,key);name=key
                    if name in defs:need(defs[name]==body,'inconsistent existing register variant')
                    else:mode+='-new'
                head=body.split(b' {\n')[0];sign=b'bool' if r.form.startswith('J') else b'void';expected=sign+b' '+name+b'(Client& m,u32 pc'+b''.join(b',Word p'+str(i).encode() for i in range(args.count(b',')))+b')';need(head==expected,'wrong return type/parameter arity')
                uses[r.pc]=(name,args);need(names.setdefault(name,body)==body,'conflicting signed kernel');details[r.pc]=(mode,d,sha(tail))
    need(set(uses)==set(donors),'missing signed donor'); return header,names,uses,details
