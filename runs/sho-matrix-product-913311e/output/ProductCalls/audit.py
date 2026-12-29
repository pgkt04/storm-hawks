"""Independent product call derivation, optional joint approval and exact post projection."""
import argparse,ast,csv,hashlib,io,json,sys
from collections import Counter
from pathlib import Path
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE))
from sources import Data,MAT,NORMAL,TARGET,HEADER,BASE,canonical,digest,W32,W34,IMAGE,PINS
from proof import setup,Hold
from review import derive,policy

# Peer proposals are evidence inputs only. Recheck the nominal normal deltas
# and typed packet independently before allowing their signatures into the pool.
NORMAL_PIN='7dbf0a706f94f9e7306189de74c80b1a4162ef36141961ba58491e3f31cf6814'
WINDOW_PIN='02da4a9856449188880a2ed0321c6d41f5b001be0a1310384a50fb9a3650b460'
NORMAL_DIR=HERE.parent/'NormalCalls'
PRODUCER=HERE/'tools/lift/whole/product_calls.py'
# Independent scope can only subtract. These three nominal candidates have
# respectively two earlier-role owners and an alternate arrival into the suffix.
ROLE_HOLDS={0x5111ff:'prior service/frame/registration',0x511463:'prior service/frame/registration',0x56944a:'alternate arrival at 0x569456'}

def window(d,a,last):
    b=a&~65535;assert (last&~65535)==b
    rows=hashlib.sha256();widths=bytearray();q=a;n=0
    while q<=last:
        line,width=d.band(b)[q];rows.update(line);widths.extend(width);n+=1
        assert d.row(q)[:2]==(d.site(q)[1],d.site(q)[4]) and d.owner(q)==d.owner(a)
        end=q+d.row(q)[0]
        if q==last:break
        q=end
    assert q==last and all(d.owner(v)==d.owner(a) for v in range(a,end))
    return (a,last,end,n,digest(memoryview(d.image)[a-BASE:end-BASE]),rows.hexdigest(),widths.hex())

def normal_pool(d):
    raw=(NORMAL_DIR/'proposed.tsv').read_bytes();win=(NORMAL_DIR/'windows.tsv').read_bytes()
    assert digest(raw)==NORMAL_PIN and digest(win)==WINDOW_PIN
    rows=csv.DictReader(io.StringIO(win.decode('ascii')),delimiter='\t');evidence={};canon=bytearray(HEADER)
    for r in rows:
        p,a,b=(int(r[k],16) for k in ('pc','first','last'));x=setup(d,p)
        assert d.calls[p]==NORMAL and a==x['first'] and b==p+5 and p not in evidence
        canon.extend(canonical(p,d.owner(p),NORMAL,x['delta']));evidence[p]=x
    assert bytes(canon)==raw
    return evidence

def sealed(d,pool):
    thunks={t:window(d,t,t) for t in TARGET};sites={};extra={}
    for p in sorted(pool):
        x=pool[p];o=d.owner(p);s=window(d,x['first'],p+5)
        sites[p]=(o,d.calls[p],x['delta'],s)
    for first,last in [(0x50cae0,0x50cb0c),(0x568ea0,0x568ecc)]:extra[first]=window(d,first,last)
    return {b:d.bands[b] for b in sorted({s[0]&~65535 for s in [*thunks.values(),*(x[3] for x in sites.values()),*extra.values()]})},thunks,sites,extra

def render(seals):
    bands,thunks,sites,extra=seals
    def w(a,b,e,n,r,g,s):return f"Window({a:#x}, {b:#x}, {e:#x}, {n},\n            {r!r},\n            {g!r}, {s!r})"
    print('BANDS = {');
    for b,h in bands.items():print(f'    {b:#x}: {h!r},')
    print('}\nTHUNKS = {')
    for t,x in thunks.items():print(f'    {t:#x}: {w(*x)},')
    print('}\nPROLOGUES = {')
    for o,x in extra.items():print(f'    {o:#x}: {w(*x)},')
    print('}\nRECORDS = {')
    for p,(o,t,delta,x) in sites.items():print(f'    {p:#x}: Record({o:#x}, {t:#x}, ({", ".join(map(hex,delta))}),\n        {w(*x)}),')
    print('}')

def static_constants(seals):
    # Check source as syntax/data only; no generator module import.
    def value(node):
        if isinstance(node,ast.Dict):return {value(a):value(b) for a,b in zip(node.keys,node.values)}
        if isinstance(node,ast.Call) and node.func.id in ('Window','Record') and not node.keywords:return tuple(map(value,node.args))
        return ast.literal_eval(node)
    tree=ast.parse(PRODUCER.read_bytes());keys=('BANDS','THUNKS','RECORDS','PROLOGUES')
    constants={n.targets[0].id:value(n.value) for n in tree.body if isinstance(n,ast.Assign) and isinstance(n.targets[0],ast.Name) and n.targets[0].id in keys}
    assert tuple(constants[k] for k in keys)==seals

def chain(d,selected,frames):
    # A co-selected E8 must restart the same pure boundary obligations, never
    # inherit a pass simply because the baseline originally stopped there.
    chains={}
    for p in selected:
        q=p;path=[]
        while q not in path:
            path.append(q);flow=frames[q]['flow'];assert not flow['hold'] and not flow['result_uses']
            if len(flow['ends'])!=1:raise ValueError('not one closed continuation')
            cut,kind=flow['ends'][0];q=int(cut,16);assert kind=='stop'
            if q not in selected:break
            assert d.owner(q)==d.owner(p) and frames[q]['first']==path[-1]+5
            assert all(frames[path[-1]]['post']['first'][name][2]=='def' for name in ('eax','ecx','edx'))
            assert frames[q]['delta'][1]==frames[path[-1]]['delta'][0]
        else:raise ValueError('cyclic service dependency')
        chains[hex(p)]={'services':list(map(hex,path)),'stop':hex(q)}
    return chains

def selection(d,a,local):
    if not a.approved and not a.approved_sha and not a.post:return None
    if not a.approved or not a.approved_sha:raise ValueError('approval file and pin required')
    raw=a.approved.read_bytes()
    if digest(raw)!=a.approved_sha or not raw.startswith(HEADER):raise ValueError('approval pin or header')
    allowed={canonical(p,d.owner(p),MAT,x['delta']):p for p,x in local.items() if p not in ROLE_HOLDS}
    seq=[]
    for row in raw[len(HEADER):].splitlines(keepends=True):
        p=allowed.get(row)
        if p is None or seq and p<=seq[-1]:raise ValueError('unreviewed, held, duplicate, or unordered approval')
        seq.append(p)
    return seq

def projection(d,a,selected):
    before=json.loads((d.base/'generated.json').read_bytes());files=before['files'];services=(d.base/'services.tsv').read_bytes();assert digest(services)==files['services.tsv']
    first,*rows=services.splitlines(keepends=True);result=hashlib.sha256();cursor=0
    for p in selected:
        t=d.calls[p];slot,symbol,svc=TARGET[t];prefix=f'{p:#x}\t5\t3\t{d.owner(p):#x}\tCALL\t'
        old=f'{prefix}stop\t{t:#x}\tcall-thunk\n'.encode();new=f'{prefix}service\t{t:#x}\t\n'.encode()
        start=d.ledger.index(old,cursor);assert d.ledger[start-1]==10
        result.update(memoryview(d.ledger)[cursor:start]);result.update(new);cursor=start+len(old)
        rows.append(f'{p:#x}\t{svc}\td3dx9_36.dll!{symbol}\n'.encode())
    result.update(memoryview(d.ledger)[cursor:]);rows.sort(key=lambda row:int(row.partition(b'\t')[0],16))
    # Generated owner metadata includes the number of remaining explicit stops.
    # Preserve every other byte, including the independent ops/instruction totals.
    func=(d.base/'functions.tsv').read_bytes();assert digest(func)==files['functions.tsv']
    delta=Counter(d.owner(p) for p in selected);projected=hashlib.sha256();cursor=0
    for owner in sorted(delta):
        start=func.index(f'\n{owner:08x}\t'.encode(),cursor)+1
        end=func.index(b'\n',start);field=func.rindex(b'\t',start,end)+1
        remaining=int(func[field:end])-delta[owner];assert remaining>=0
        projected.update(memoryview(func)[cursor:field]);projected.update(str(remaining).encode('ascii'));cursor=end
    projected.update(memoryview(func)[cursor:])
    pins={'sites.tsv':result.hexdigest(),'services.tsv':digest(first+b''.join(rows)),'functions.tsv':projected.hexdigest()}
    if a.post:
        cat=json.loads((a.post/'generated.json').read_bytes());after=cat['files']
        if selected:
            assert cat['inputs']['compiler']['runs/sho-matrix-product-913311e/approved.tsv']==a.approved_sha
            assert cat['inputs']['compiler']['tools/lift/whole/product_calls.py']==digest(PRODUCER.read_bytes())
        else:assert cat==before
        frozen=lambda fs:{n for n in fs if n in ('program.cpp','switches.tsv','gaps.tsv','unlisted.bin','link_symbols.txt') or n.startswith('operations/')}
        assert frozen(files)==frozen(after)
        for name,pin in {**pins,**{name:files[name] for name in frozen(files)}}.items():
            assert digest((a.post/name).read_bytes())==after[name]==pin,name
    return pins

def main():
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--root',type=Path,default=Path('.'))
    parser.add_argument('--baseline',type=Path);parser.add_argument('--baseline-sha',default=W34[0]);parser.add_argument('--baseline-catalog-sha',default=W34[1]);parser.add_argument('--approved',type=Path);parser.add_argument('--approved-sha');parser.add_argument('--post',type=Path);parser.add_argument('--emit',type=Path);parser.add_argument('--render',action='store_true');a=parser.parse_args()
    if not __debug__:raise ValueError('assertions required')
    pins=(a.baseline_sha,a.baseline_catalog_sha);d=Data(a.root,a.baseline,pins)
    frames,holds,ignored=derive(d);local={p:x for p,x in frames.items() if p not in holds};norm=normal_pool(d)
    assert len(frames)==50 and len(local)==6 and len(norm)==10 and ROLE_HOLDS.keys()<=local.keys()
    scope=(HERE.parent/'ProductScope'/('w34' if pins==W34 else 'w32')/'veto.tsv').read_bytes()
    assert digest(scope)=='aa4150741bfd178ad8d32ed409d0b9a502f17d5ca0c59a44ba80b744b9b40e94'
    roles={int(x['pc'],16):x['veto'] for x in csv.DictReader(io.StringIO(scope.decode('ascii')),delimiter='\t')}
    potential={p:x for p,x in local.items() if roles[p]=='none-observed-NOT-authority'}
    assert potential.keys()==local.keys()-ROLE_HOLDS.keys() and all(roles[p]!='none-observed-NOT-authority' for p in norm)
    seals=sealed(d,{**potential,**norm})
    proposal=HEADER+b''.join(canonical(p,d.owner(p),MAT,x['delta']) for p,x in potential.items())
    windows=b'pc\tfirst\tlast\n'+b''.join(f'{p:#x}\t{x["first"]:#x}\t{p+5:#x}\n'.encode() for p,x in local.items())
    if a.emit:
        a.emit.mkdir(parents=True,exist_ok=True);(a.emit/'proposed.tsv').write_bytes(proposal);(a.emit/'windows.tsv').write_bytes(windows)
    if a.render:render(seals);return
    static_constants(seals);sel=selection(d,a,local)
    report={'baseline':pins,'export':PINS,'image':IMAGE,'contacts':d.contacts,'normal_local':NORMAL_PIN,'unlisted':[[hex(p),hex(t)] for p,t in d.raw.items() if p not in d.calls],
            'proposal':digest(proposal),'windows':digest(windows),'producer':digest(PRODUCER.read_bytes()),'ignored':ignored,
            'matrix_frames':{hex(p):x for p,x in frames.items()},'matrix_holds':{hex(p):x for p,x in sorted(holds.items())},
            'matrix_local':list(map(hex,local)),'scope_exclusions':{hex(p):reason for p,reason in ROLE_HOLDS.items()},'normal_role':'all held: owner address materialized',
            'selection':None if sel is None else list(map(hex,sel)),'projection':None if sel is None else projection(d,a,sel),'chains':None if sel is None else chain(d,sel,local),'post':bool(a.post)}
    print(json.dumps(report,indent=2,sort_keys=True))

if __name__=='__main__':main()
