"""Independent W40 supplement: distinguish target numeral widths from actual RAM storage spans."""
import argparse
from collections import Counter
import gzip
import hashlib
import io
import json
from pathlib import Path
import sys

sys.path.insert(0,str(Path(__file__).resolve().parent))
import assay


def compare(a, op, position, width, target, dest, kind):
    assay.need(op=='CBRANCH' and position==0 and width==4 and target==dest and kind=='branch',
               f'not a listed branch-only target at {a:#x}')


def main(root):
    im = assay.Image(assay.pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe',assay.IMAGE))
    labels = assay.ranges(im)
    domain = {t-assay.BASE:role for t,role in labels.items() if not role.startswith('aux.')}
    listing = assay.pinned(root/'runs/sho-script-owners-913311e/export/indexed/sho.text.jsonl.gz',assay.LIST)
    dest = {}
    lower = []
    sizes = Counter()
    memory_inputs, literal_sizes = Counter(),Counter()
    checked = set(labels)|set(domain)|{assay.OBSERVED[p]+assay.BASE for p in assay.PUSHES}
    operations = 0
    # Independent per-RAM-node interval intersection; no prefilter by the node's starting value.
    with gzip.GzipFile(fileobj=io.BytesIO(listing)) as rows:
        for row in rows:
            a,n,m,ops = json.loads(row)
            operations += len(ops)
            for j,(op,out,args) in enumerate(ops):
                if op in ('LOAD','STORE'):
                    space,t,_ = args[1]
                    memory_inputs[op+':'+space] += 1
                    if space=='const':
                        size = (out if op=='LOAD' else args[2])[2]
                        literal_sizes[op+':'+str(size)] += 1
                        assay.need(0<size and all(v not in checked for v in range(t,t+size)),
                                   f'literal storage overlap at {a:#x}')
                for k in range(-1 if out else 0,len(args)):
                    space,t,w = out if k<0 else args[k]
                    if space!='ram':
                        continue
                    sizes[w] += 1
                    touched = [v for v in range(t,t+w) if v in domain]
                    if touched and t not in domain:
                        lower.append((a,j,k,op,t,w,m,touched))
                        dest[a] = dest[t] = None
    assay.need(sum(sizes.values())==270219 and operations==6214283,'full RAM and operation coverage')
    base = root/'runs/sho-backward-methods-913311e/generated'
    sites = assay.pinned(base/'sites.tsv','b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d')
    wanted = {hex(t).encode() for t in dest}
    for line in io.BytesIO(sites):
        v = line.partition(b'\t')[0]
        if v in wanted:
            dest[int(v,16)] = line.decode('ascii').rstrip('\r\n').split('\t')
    answer = []
    for a,j,k,op,t,w,m,touched in lower:
        _,n,_,owner,mnem,kind,target,_ = dest[a]
        compare(a,op,k,w,t,int(target,16),kind)
        assay.need(mnem==m and dest[t][3]==owner and dest[t][5]=='native','literal label and owner')
        answer.append(dict(site=hex(a),mnemonic=m,op_index=j,operator=op,input=k,space='ram',width=w,
                           target=hex(t),target_mnemonic=dest[t][4],target_width=dest[t][1],owner=owner,
                           points_into_higher_VA=False,storage=False,numeric_overlap=list(map(hex,touched)),
                           domain=domain[touched[0]],bytes=im.at(a,int(n)).hex()))
    assay.need([(a,t) for a,j,k,op,t,w,m,touched in lower]==[(0x490047,0x490063),(0x595687,0x5956a6),
                   (0x5956c8,0x5956a6),(0x5956dd,0x5956a6)], 'lower numeric intersections')
    return dict(lower_only_crossing=answer,sizes=sizes,authority=False,sites_sha=hashlib.sha256(sites).hexdigest(),
                memory_input_spaces=memory_inputs,constant_address_widths=literal_sizes,
                explicit_literal_storage_overlaps=0,operations=operations)


if __name__=='__main__':
    p = argparse.ArgumentParser()
    p.add_argument('--root',type=Path,required=True)
    print(json.dumps(main(p.parse_args().root),indent=2))
