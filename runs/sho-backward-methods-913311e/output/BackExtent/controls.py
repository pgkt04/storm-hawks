"""Invented graph / TSV controls for the owner-geometry verifier. No game inputs or instructions."""
import json
from pathlib import Path
import sys
import tempfile
from types import SimpleNamespace

sys.path.insert(0,str(Path(__file__).resolve().parent))
import extent as v


def run():
    rejected=[]; accepted=[]
    def no(name,fn,reason):
        try: fn()
        except ValueError as e:
            if reason not in str(e): raise AssertionError((name,str(e),reason)) from e
        else: raise AssertionError('not refused: '+name)
        rejected.append(name)

    h=v.HEADER
    one=('0x130','Alpha','0x770','0x880','0x100','00000100-00000102;00000130-00000131')
    two=('0x240','Beta','0x780','0x888','0x201','00000201-00000208;00000240-00000242')
    def approved(*rows): return v.parse_approval(v.packed(h,rows),[one,two])
    assert not approved() and set(approved(two))=={0x240} and tuple(approved(one,two))==(0x130,0x240)
    accepted+=['empty selection','proper subset','full canonical selection']
    no('duplicate selection',lambda:approved(one,one),'order')
    no('unsorted selection',lambda:approved(two,one),'order')
    for idx,val,why in ((0,'0x100','lower-address alias'),(1,'Beta','label swapped'),(2,'0x771','root rebinding'),(3,'0x881','slot rebinding'),(4,'0x101','offcut destination'),(5,'00000100-00000131','covered gap'),(5,'00000100-00000101;00000130-00000131','clipped lower tail'),(5,'00000100-00000102','missing true wrapper')):
        r=list(one);r[idx]=val;no(why,lambda:approved(tuple(r)),'unknown')
    no('unreviewed entry',lambda:approved(('0x250',*two[1:])),'unknown')
    no('CRLF approval',lambda:v.parse_approval(v.packed(h,[one]).replace(b'\n',b'\r\n'),[one]),'LF')
    no('wrong header',lambda:v.parse_approval(v.packed(h[::-1],[one]),[one]),'schema')
    no('missing final LF',lambda:v.parse_approval(v.packed(h,[one])[:-1],[one]),'LF')
    # Only abstract vertex labels and successor sets, not machine operations or simulated behavior.
    edges={31:((32,),'ordinary'),32:((9,),'edge'),9:((9,13),'two-way'),13:((),'return')}
    selected=set(edges); assert set(v.closure(31,selected,edges.__getitem__))==selected; accepted.append('nonminimum entry / loop / disjoint component')
    no('edge to offcut or gap',lambda:v.closure(31,selected,(edges|{32:((10,),'edge')}).__getitem__),'offcut')
    no('leaf points beyond envelope',lambda:v.closure(31,selected,(edges|{13:((700,),'ordinary')}).__getitem__),'outside')
    no('unconnected listed island',lambda:v.closure(31,selected|{15},edges.__getitem__),'unreached')
    no('cycle without terminal',lambda:v.closure(31,selected,(edges|{13:((9,),'edge')}).__getitem__),'route')
    tile=lambda p,n:SimpleNamespace(pc=p,n=n)
    assert v.intervals([tile(32,1),tile(9,4),tile(31,1)])==[(9,13),(31,33)];accepted.append('adjacent tiles coalesce without filling holes')
    no('overlapping tiles',lambda:v.intervals([tile(1,3),tile(2,1)]),'overlap')
    # Invented post ledger and owner map. Keep test debris under this directory only.
    with tempfile.TemporaryDirectory(prefix='control-',dir=Path(__file__).resolve().parent) as temp:
        d=Path(temp);oh=('entry_va','name','thunk','name_source','body_byte_count','inclusive_ranges')
        old=('00000070','FUN_00000070','0','DEFAULT','1','00000070-00000070')
        new=('00000130','FUN_00000130','0','DEFAULT','5',one[-1]); oldmap=v.packed(oh,[old]); base=[]; changed=[]
        for pc,n,owner,m,k,t,r in ((0x70,1,'0x70','Existing','stop','','held'),(0x100,2,'','Record','native','',''),(0x102,1,'','Record','ret','',''),(0x130,1,'','Record','stop','0x70','call-unowned-resume'),(0x131,1,'','Record','branch','0x100','')):
            b=(hex(pc),str(n),'1',owner,m,k,t,r);base.append(b); changed.append(b if pc==0x70 else (*b[:3],'0x130',m,'call' if r=='call-unowned-resume' else k,t,'' if r=='call-unowned-resume' else r))
        hsite=tuple(v.SITE_HEAD.decode().split('\t')); sel={0x130:one}; bypc={int(r[0],16):0x130 for r in base[1:]}
        extras=('instructions','ops','stops');base_functions=v.packed((*oh,*extras),[(*old,'1','1','1')]);provenance={'client':'invented-image','listing':'invented-register-ledger'}
        def check(om,ss,selection=sel,change=None,corrupt_functions=False):
            mapdata=v.packed(oh,om); dst=v.packed(hsite,ss); (d/'owners.tsv').write_bytes(mapdata);(d/'sites.tsv').write_bytes(dst)
            fx=v.packed((*oh,*extras),[(*r,*((('8' if corrupt_functions else '4'),'4','0') if r[0]==new[0] else ('1','1','1'))) for r in om]);(d/'functions.tsv').write_bytes(fx)
            pin=v.sha(mapdata);(d/'generated.json').write_text(json.dumps({'inputs':{**provenance,'functions':pin,**(change or {})},'files':{'sites.tsv':v.sha(dst),'functions.tsv':v.sha(fx)}}))
            return v.postcheck(d,d/'owners.tsv',pin,oldmap,selection,bypc,v.packed(hsite,base),base_functions,provenance)
        assert check([old],base,{})['sites_assigned']==0 and check([old,new],changed)['sites_assigned']==4;accepted+=['empty synthetic post','exact synthetic proper-subset post']
        no('unsigned new owner',lambda:check([old,new],changed,{}),'owner set')
        no('changed former owner',lambda:check([(*old[:1],'bad',*old[2:]),new],changed),'existing owner')
        no('alias as post symbol',lambda:check([old,(new[0],'Alpha',*new[2:])],changed),'default symbol')
        no('filled post geometry gap',lambda:check([old,(*new[:-1],'00000100-00000131')],changed),'geometry')
        no('wrong post byte count',lambda:check([old,(*new[:4],'4',new[-1])],changed),'count')
        no('old hold erased',lambda:check([old,new],[(*changed[0][:5],'native','',''),*changed[1:]]),'unapproved')
        no('approved tile assigned to lower alias',lambda:check([old,new],[changed[0],(*changed[1][:3],'0x100',*changed[1][4:]),*changed[2:]]),'identity')
        no('permission broadened on non-call',lambda:check([old,new],[*changed[:2],(*changed[2][:5],'native','',''),*changed[3:]]),'permission')
        no('changed signed call destination',lambda:check([old,new],[*changed[:3],(*changed[3][:6],'0x71',''),changed[4]]),'identity')
        no('special service instead of ordinary edge',lambda:check([old,new],[*changed[:3],(*changed[3][:5],'service',*changed[3][6:]),changed[4]]),'classification')
        no('extra post site',lambda:check([old,new],[*changed,changed[-1]]),'additional rows')
        no('stale image',lambda:check([old,new],changed,change={'client':'different'}),'provenance')
        no('stale typed ledger on empty post',lambda:check([old],base,{},change={'listing':'different'}),'provenance')
        no('incorrect generated method totals despite correct export',lambda:check([old,new],changed,corrupt_functions=True),'generated nonminimum')
        no('changed approved bytes despite filename',lambda:v.pinned(d/'owners.tsv','0'*64),'hash mismatch')
    return {'invented_only':True,'accepted':accepted,'refused':rejected}


if __name__=='__main__':print(json.dumps(run(),sort_keys=True))
