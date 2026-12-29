"""Compare independent model data only: proposed tuples, packets, return rows and suffixes."""
import json,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
from audit import HERE,window,Data,MAT,digest,setup,W34,W32
from proof import effect,DIRTY,EAX

PEER=HERE.parent/'ProductSites'

def verify_window(d,w):
    a,l,e,n,r,g,s=window(d,int(w['first'],16),int(w['last'],16))
    assert (w['size'],w['count'],w['bytes_sha'],w['typed_sha'],w['widths'])==(e-a,n,r,g,s)

def joined(d,p,active):
    q=p+5;walk=[];dirty=DIRTY|EAX
    while q not in walk:
        walk.append(q);_,n,_,o,m,k,t,_=d.site(q);assert o==d.owner(p)
        if k=='stop':
            if q not in active:break
            assert dirty & ((1<<12)-1)==0 and setup(d,q)['first']==p+5
            dirty=DIRTY|EAX;q+=n;continue
        reads,writes,_=effect(d,q);assert not (dirty&reads)
        dirty&=~writes
        if k=='native':q+=n
        else:assert k=='branch' and m=='JMP' and t;q=t
    else:raise ValueError('loop in selected suffix')
    return list(map(hex,walk))

def check(d,name):
    peerfile=PEER/f'project-{name}.json';peer=json.loads(peerfile.read_bytes());own=json.loads((HERE/f'{name}.json').read_bytes())
    assert [peer['baseline'],peer['catalog']]==own['baseline'] and not peer['post']
    for field in ('services.tsv','sites.tsv','functions.tsv'):
        if field=='functions.tsv' and field not in peer['projection']:continue
        assert peer['projection'][field]==own['projection'][field]
    assert peer['selected']==peer['survive_local_checks']==own['selection'] and (HERE/'proposed.tsv').read_bytes()==(PEER/'proposed.tsv').read_bytes()
    assert peer['physical']==211 and peer['listed']==210 and peer['unlisted_gap']=='0x81f6f7'
    assert peer['orphan']==[hex(q) for q,t in d.calls.items() if t==MAT and not d.owner(q)]
    assert set(peer['all_local'])==set(own['matrix_frames'])
    active={int(s,16) for s in peer['selected']};starts={};result={}
    for pc in peer['all_local']:
        p=int(pc,16);s=peer['sites'][pc];x=own['matrix_frames'][pc]
        assert s['owner']==hex(d.owner(p)) and s['deltas']==list(map(hex,x['delta'])) and s['pushes']==sorted(x['pushes'],reverse=True)
        assert s['defs']==[x['pushes'][q][1] for q in s['pushes']]
        verify_window(d,s['window'])
        if int(s['first'],16)!=x['first']:
            assert x['rep'] and p not in active and int(s['first'],16)==x['address_start']
            starts[pc]={'peer':s['first'],'extended':hex(x['first'])}
        if p not in active:continue
        assert not s['arrivals'] and not s['owner_exposures'] and not s['holds'] and not s['continuation']['holds']
        authority=s['authority'];verify_window(d,authority['prologue'])
        for w in authority['issuer_windows']:verify_window(d,w)
        assert s['callers']==[hex(q) for q,r in d.rev[d.owner(p)]]
        assert s['nominal_bounds']['saves']==x['reserve']['saved']
        assert s['nominal_bounds']['sub']==x['reserve']['sub']
        assert s['nominal_bounds']['reserve']==hex(x['reserve']['reserved'])
        assert s['continuation']['first_eax']==[[x['post']['first']['eax'][0],'overwrite']]
        assert s['continuation']['visited']==x['flow']['states']
        assert not x['flow']['result_uses']
        walk=joined(d,p,active);assert walk==s['selected_suffix']['walk'] and walk[-1]==own['chains'][pc]['stop']
        ref=authority['first_output_reference'][0];push=authority['first_output_push'];reg=int(authority['output_register'],16)
        assert ref==x['post']['refs'][0][0] and walk.index(ref)<walk.index(push)
        assert d.row(int(ref,16))[2][-1][1]==['register',reg,4]
        assert d.row(int(push,16))[2][0][-1]==[['register',reg,4]]
        assert all(not (effect(d,int(q,16))[1]&(15<<reg)) for q in walk[walk.index(ref)+1:walk.index(push)])
        result[pc]={'callers':s['callers'],'first_ref':ref,'push':push,'walk':walk}
    return {'report_sha':digest(peerfile.read_bytes()),'projection':peer['projection'],'selected':result,'local_setup_equal':len(peer['all_local']),'extra_prefixes_on_holds':starts}

if __name__=='__main__':
    d=Data();out={}
    for name,pin in [('w32',W32),('w34',W34)]:
        # The immutable PE, W22 export and W34-ledger fresh check cover the exact
        # same selected suffixes; W32 matrices otherwise have independent receipts.
        out[name]=check(d,name)
    assert out['w32']['selected']==out['w34']['selected']
    print(json.dumps(out,indent=2,sort_keys=True))
