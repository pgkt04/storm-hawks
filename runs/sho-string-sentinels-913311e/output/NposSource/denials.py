"""Exercise the sealed producer on static metadata (not the guest instructions)."""
from collections import Counter
import csv
from hashlib import sha256
from itertools import combinations
import json
from pathlib import Path
import sys

OUT = Path(__file__).resolve().parent
sys.path.insert(0, str(OUT))
from evidence import BASE, EXPORT, F, I, ROOT, gather, read

POS = '444c7c8455ee507748b2592ec8fc1ba69fe620ad578bef77750c370bef86b5ba'
PRODUCER = 'a4b5e9d0d62fe2334cd7261238a88a8d0d52e0bcf5830739825225791c01c166'
HEADER = b'pc\towner\tresume\tslot\treg\n'

def main():
    producer=OUT/'tools/lift/whole/npos_cells.py'
    read(producer,PRODUCER)
    sys.path[:0]=[str(producer.parent),str(ROOT/'tools/lift/whole')]
    import npos_cells
    from generate import Layout, import_names, security_stops
    assert Path(npos_cells.__file__).resolve()==producer
    image=read(ROOT/'Storm Hawks Sky Race/dev/game/sho.exe',I)
    layout=Layout(csv.DictReader(read(EXPORT/'functions.tsv',F).decode().splitlines(),delimiter='\t'))
    imports=import_names(image); denied=set(security_stops(ROOT/'tools/offline/checkpoints.tsv'))
    corpus=gather()
    four=read(OUT/'proposed.tsv',POS)
    positive={int(row.split(b'\t')[0],16) for row in four[len(HEADER):].splitlines()}
    def line(c):
        fields=(c['pc'],c['owner'],c['pc']+len(bytes.fromhex(c['rows'][0][1])),c['slot'],c['reg'])
        return ('\t'.join(hex(v) for v in fields)+'\n').encode('ascii')
    def key(c): return (c['owner'],c['slot'],c['reg'])
    def collect(rows, names=imports, veto=denied):
        return npos_cells.collect(EXPORT,image,layout,names,veto,rows,sha256(rows).hexdigest())
    def rejected(rows, **args):
        try: collect(rows,**args)
        except ValueError: return True
        return False
    positives=[c for c in corpus if c['pc'] in positive]
    assert len(positives)==4 and HEADER+b''.join(map(line,positives))==four
    counts=Counter()
    for n in range(len(positives)+1):
        for subset in combinations(positives,n):
            raw=HEADER+b''.join(map(line,subset))
            assert collect(raw)=={c['pc']:key(c) for c in subset}
            counts['exact_subset']+=1
    # Forge every key at once using its actual signed row (including wrong-scope
    # rows that have perfectly good A1 or 8B loads). Forgery cannot widen the roster.
    spoof={c['pc']:key(c) for c in corpus}
    full=collect(four)
    for c in corpus:
        r=c['rows'][0];pc=c['pc']; row=[pc,len(bytes.fromhex(r[1])),r[3],r[4]]
        assert c['owner']==layout.owner(pc)
        for tag,selection in [('pinned',full),('forged',spoof)]:
            got=npos_cells.match(selection,row,c['owner'],image,layout,bytes.fromhex(r[2]))
            assert got is (pc in positive),hex(pc)
            counts[f'{tag}_{"positive" if got else "rejected"}']+=1
        if pc not in positive:
            assert rejected(HEADER+line(c))
            counts['held_repinned_singleton']+=1
            assert rejected(HEADER+b''.join(line(z) for z in sorted([*positives,c],key=lambda z:z['pc'])))
            counts['held_repinned_mixed']+=1
    for slot in (0x8a434c,0x8a4348,0x8a4334):
        target=imports[slot].split('!')[1]
        assert rejected(four,names=imports|{0x8a4ff0:'Other.dll!'+target})
        counts['duplicate_symbol_foreign_provider']+=1
        for delta in (-3,-2,-1,1,2,3):
            assert rejected(four,names=imports|{slot+delta:'Other.dll!opaque'})
            counts['partial_import_overlap']+=1
    for a in (*range(0x8a5dac,0x8a5dbc),0x8974da,0x8974df,0x8974f0,0x8978b5):
        assert rejected(four,veto=denied|{a})
        counts['retained_startup_evidence_policy']+=1
    print(json.dumps({'producer_sha256':PRODUCER,'manifest_sha256':POS,'counts':counts},indent=2,sort_keys=True))

if __name__=='__main__': main()
