"""Exercise the sealed Python matcher on static W22 metadata, without importing a generator."""
import argparse
from bisect import bisect_right
import gzip
from hashlib import sha256
from itertools import combinations
import json
from pathlib import Path
import sys


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--root',type=Path,required=True)
    cli.add_argument('--producer',type=Path,required=True); cli.add_argument('--producer-sha',required=True)
    cli.add_argument('--semaphore',type=Path,required=True); cli.add_argument('--mutex',type=Path,required=True)
    a=cli.parse_args(); here=Path(__file__).resolve().parent
    sys.path[:0]=[str(here),str(a.producer.resolve().parent),str((a.root/'tools/lift/whole').resolve())]
    import semaphore_sites as v
    v.sealed(a.producer,a.producer_sha)
    v.sealed(a.root/'tools/lift/whole/typed_windows.py','ebdce199f1a3e87009b801b2eebe8c7359efd9aa3402838a90c2d192dabe2390')
    import sync_calls as m
    import typed_windows
    v.need(Path(m.__file__).resolve()==a.producer.resolve() and Path(typed_windows.__file__).resolve()==
           (a.root/'tools/lift/whole/typed_windows.py').resolve(),'module shadow')
    sem=v.sealed(a.semaphore,'684609313943aacee6b246bbd3a9ee35be140ba871d7c6253a3601b4816a1df5')
    mutex=v.sealed(a.mutex,'c29d53bcccf773c8a2c7dfb011e16a2f1ab2e7de490d1744901005ac5d7c11a1')
    v.need(sem.startswith(v.HEADER) and mutex.startswith(v.HEADER),'peer headers')
    full=sem+mutex[len(v.HEADER):]; lines=full[len(v.HEADER):].splitlines(keepends=True)
    receipts={int(r['pc'],16):(int(r['owner'],16),int(r['save'],16),int(r['cell'],16),r['service']) for r in v.tsv(full)}
    image=v.sealed(a.root/'Storm Hawks Sky Race/dev/game/sho.exe','9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd')
    imports=v.imports(image)
    policy=v.sealed(a.root/'tools/offline/checkpoints.tsv','9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc')
    denied={int(r['primary_va'],16) for r in v.tsv(policy) if r['image']=='sho' and r['if_presented'] in ('gated','unsupported')}
    export=a.root/v.EXPORT
    class Layout:
        def __init__(self):
            rows=v.tsv(v.sealed(export/'functions.tsv','42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'))
            self.rows={int(r['entry_va'],16):r for r in rows}; self.thunks={p for p,r in self.rows.items() if r['thunk']=='1'}
            self.spans=sorted((*map(lambda t:int(t,16),pair.split('-')),p) for p,r in self.rows.items() for pair in r['inclusive_ranges'].split(';'))
            self.starts=[t[0] for t in self.spans]
        def owner(self,pc):
            i=bisect_right(self.starts,pc)-1
            return self.spans[i][2] if i>=0 and pc<=self.spans[i][1] else 0
    layout=Layout()
    p=export/'indexed/sho.text.jsonl.gz'
    packed=v.sealed(p,'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a')
    widths=v.sealed(p.with_suffix('.gz.widths'),'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f')
    index=v.tsv(v.sealed(p.with_suffix('.gz.tsv'),'5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'))
    seen={}
    for r in index:
        band=int(r['band_va'],16)
        if not any(pc&~65535==band for pc in receipts):continue
        pos=int(r['file_offset']); data=gzip.decompress(packed[pos:pos+int(r['compressed_bytes'])]); width_pos=int(r['widths_offset'])
        for line in data.splitlines():
            pc=int(line[1:line.index(b',')]); n=line.count(b'["space",')
            if pc in receipts: seen[pc]=(json.loads(line),widths[width_pos:width_pos+n])
            width_pos+=n
    v.need(seen.keys()==receipts.keys(),'missing graph')
    checked=0
    for n in range(len(lines)+1):
        for subset in combinations(lines,n):
            candidate=v.HEADER+b''.join(subset); pin=sha256(candidate).hexdigest()
            selected=m.collect(export,image,layout,imports,denied,candidate,pin)
            expected={int(r['pc'],16):receipts[int(r['pc'],16)] for r in v.tsv(candidate)}
            v.need(selected==expected,'producer projection is not set intersection')
            for pc,(row,w) in seen.items():
                result=m.match(selected,row,layout.owner(pc),image,layout,w)
                v.need(result==(expected[pc][-1] if pc in expected else None),f'incorrect match {pc:#x}')
            checked+=1
    print(json.dumps(dict(producer=a.producer_sha,joined_candidate=sha256(full).hexdigest(),subsets=checked,
                          exact_calls=len(seen),selection_checks=checked*len(seen)),sort_keys=True))


if __name__=='__main__': main()
