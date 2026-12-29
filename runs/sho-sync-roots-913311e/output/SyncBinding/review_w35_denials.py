"""Independently reconcile the W35 negative-control expansion, as static data only."""
from bisect import bisect_right
from collections import Counter
from pathlib import Path
from types import SimpleNamespace
import io
import json
import runpy

here=Path(__file__).resolve().parent
s=SimpleNamespace(**runpy.run_path(str(here/'tools/lift/whole/sync_link.py')))
root=Path.cwd()
peer='2c7c79e86c7a3013f8f8a9b0f5a72a0ea695f2914122e0671dc96c218f7018e7'
r=s.trusted(here.parent/'SyncRoles/tools/lift/check_sync_roles.py',peer)

def sealed(which,idx):
    path=root/which
    seal=json.loads(s.pin(path/'INDEX.json',idx))
    key='checks/service-bindings.json'
    return json.loads(s.pin(path/key,seal['integrity'][key]))

a,b=sealed(s.W34,s.INDEX),sealed(s.W35,s.W35_INDEX)
assert all(a[k]==b[k] for k in ('callbacks','initializer','cpp_stopped','edges','typed_edges'))
old={int(k,16):v for k,v in a['not_services'].items()}; new={int(k,16):v for k,v in b['not_services'].items()}
assert len(old)==5301 and len(new)==5593 and all(new[k]==v for k,v in old.items())
assert not {0x50cd7f,0x50cd94,0x5693a1}&new.keys()
added=Counter(new[k] for k in new.keys()-old.keys())
assert added=={'call-thunk':290,'undecoded bytes':2}
folder=root/s.W35/'generated'; catalog=json.loads(s.pin(folder/'generated.json',s.W35_SEALS[1]))
gaps=s.pin(folder/'gaps.tsv',catalog['files']['gaps.tsv'])
intervals=[tuple(int(w,16) for w in line.split(b'\t')[:2]) for line in gaps.splitlines()[1:]]
assert all(lo<hi and (not i or intervals[i-1][1]<=lo) for i,(lo,hi) in enumerate(intervals))
starts=[lo for lo,_ in intervals]
remaining=set(new); sites=s.pin(folder/'sites.tsv',s.W35_SEALS[0]); stop=0
for line in io.BytesIO(sites):
    h=line.split(b'\t',1)[0]
    if not h.startswith(b'0x'): continue
    key=int(h,16)
    if key not in remaining:continue
    row=line[:-1].split(b'\t')
    assert row[5]==b'stop' and row[-1].decode()==new[key]
    remaining.remove(key);stop+=1
assert len(remaining)==57 and stop==5536
for pc in remaining:
    i=bisect_right(starts,pc)-1
    assert i>=0 and intervals[i][0]<=pc<intervals[i][1] and new[pc]=='undecoded bytes'
r.gap_roles(gaps,remaining)
fixture=b'start\tend_exclusive\tbytes\tsha256\n0x100\t0x104\t4\tfixture\n0x108\t0x10b\t3\tfixture\n'
r.gap_roles(fixture,{0x100,0x103,0x108,0x10a})
for x in (0xff,0x104,0x107,0x10b):
    try:r.gap_roles(fixture,{x})
    except ValueError:continue
    raise AssertionError('accepted key outside a half-open gap')
args=SimpleNamespace(root=root,baseline=folder,baseline_sha=s.W35_SEALS[0],baseline_catalog_sha=s.W35_SEALS[1],
                     approved=here/'ceiling.tsv',approved_sha='72620b3e36768f735c41cbf772163c88fb5866272fe4e7a67da3a9ab5fa182f2',post=None)
report=r.audit(args)
assert report['roles']['historical_denials']==5593 and report['roles']['undecoded_controls']==57
assert report['projected']['sites.tsv']=='b938f55a8e543c2971b1b073c5537a696abc7610b454974d62eb0742d5becdca' and report['activated']==[]
print(json.dumps(dict(peer=peer,old=len(old),new=len(new),added=added,exact_stop_reasons=stop,inside_half_open_gaps=len(remaining),
                      gap_mutations_rejected=4,products_disjoint=True,projected=report['projected'],authority='none'),indent=2))
