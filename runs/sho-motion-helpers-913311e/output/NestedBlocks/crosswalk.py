"""Compare independent FieldRoles artifacts, never import peer scripts or load the candidate."""
from collections import Counter,defaultdict
import json
from pathlib import Path
import re
import sys

HERE = Path(__file__).resolve().parent
sys.path.append(str(HERE))
from proof import require,pin,w,lines,sha,SIG,encoded,boundaries,references,physical,origin_bytes,SHEAD,LHEAD,check_bytes


REGISTERS = {0x49b015:{4:8}, 0x49b029:{0:28,24:0}, 0x49b03f:{4:0}}


def main(root, peer):
    wave = root/'runs/sho-motion-helpers-913311e'
    base = root/'runs/sho-gap-methods-913311e/generated'
    packets = w.trials(wave)
    rows = {x[1][0]:x for x in packets}
    files,spans,owners = boundaries(base,wave/'inspection.tsv',wave,packets)
    refs,bodies,header = references(base,files,wave,rows)
    data,report = physical(rows,spans,owners,refs,bodies,header,origin_bytes(root,rows,spans,owners))
    their = json.loads((peer/'preflight.json').read_bytes())
    require(their['manifest']==report['manifest_sha256'] and all(their[k]==report[k] for k in ('files','kinds','kernels','stops')), 'receipt')
    selected = (peer/'donors.tsv').read_bytes()
    donors = {int(pc,16):int(donor,16) for pc,donor in lines(selected,'pc\tdonor')}
    require(list(donors)==sorted(refs) and len(selected.splitlines())==len(refs)+1,'donor set')
    evidence = ['entry\tend\tpc\tcase_line\tmnemonic\tkind\ttarget\treason\tdonor\tkernel\targs\tselectors\traw\ttyped_ops_sha256']
    entry_kinds = defaultdict(Counter)
    for loc,site in zip(lines(data['locations.tsv'],LHEAD),lines(data['sites.tsv'],SHEAD),strict=True):
        e,end,s,line = loc
        pc = int(s,16)
        _,(_,_,form,ops),sel,raw = rows[pc]
        name,args = refs.get(pc,('',''))
        ref = donors.get(pc,{0x46db36:0x40a569,0x52b980:0x625595}.get(pc))
        tape = json.dumps(ops,separators=(',',':')).encode()
        entry_kinds[e][site[5]] += 1
        evidence.append('\t'.join([*loc,form,*site[5:],hex(ref) if ref else '',name,args,sel,raw,sha(tape)]))
    check_bytes('case-proof.tsv',(peer/'case-proof.tsv').read_bytes(),encoded(evidence))
    require(their['entries']=={hex(e):dict(end=hex(end),rows=sum(entry_kinds[hex(e)].values()),kinds=entry_kinds[hex(e)]) for e,end in spans.items()}, 'entry map')
    # Rejoin each distinct donor to pinned W42 listing bytes, original selector
    # slices and physical invocation. The peer's three register variants are not
    # our two variants; the final definition must still be byte-identical.
    image = pin(root/'Storm Hawks Sky Race/dev/game/sho.exe','9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd')
    stream = w.indexes(base)
    path = base.parent/'export/indexed/sho.text.jsonl.gz'
    widths = pin(Path(str(path)+'.widths'),'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f')
    need = defaultdict(list)
    for pc,other in donors.items():
        need[other].append(pc)
    distinct = len(need)
    counts = Counter()
    index = pin(Path(str(path)+'.tsv'),w.OFFSETS).splitlines()[1:]
    for block in index:
        band,_,_,_,_,_,_,start,count = block.split(b'\t')
        band = int(band,16)
        if not any((x&0xffff0000)==band for x in need):
            continue
        listing,src = w.band_view(base,stream,band)
        offset = int(start)
        for line in listing.splitlines():
            head,_,frag = line.partition(b',')
            other = int(head[1:])
            n = frag.count(b'["LOAD",')+frag.count(b'["STORE",')
            offset += n
            for pc in need.pop(other,()):
                _,row,sel,raw = rows[pc]
                require(widths[offset-n:offset].hex()==sel,'selector')
                orig = image[other-0x400000:other-0x400000+row[1]].hex()
                require(image[pc-0x400000:pc-0x400000+row[1]].hex()==raw,'image bytes')
                edits = REGISTERS.get(pc,{})
                adj = re.sub(rb'\["register",(\d+),4\]', lambda m:f'["register",{edits.get(int(m[1]),int(m[1]))},4]'.encode(),frag)
                sym,lit = w.invocation(w.statement(src,other),other,row[2],adj,w.fields(row))
                wanted,args = refs[pc]
                require(lit==args,'argument list')
                if edits:
                    rel = f'operations/{sym[-16]}.cpp'
                    donor_body = next(m[0] for m in SIG.finditer(pin(base/rel,files[rel]).decode()) if m[1]==sym)
                    translated = re.sub(r's\.(reg|put)\((\d+),4',lambda m:f's.{m[1]}({edits.get(int(m[2]),int(m[2]))},4',donor_body)
                    require(translated.replace(sym,wanted)==bodies[wanted], 'register donor text')
                    counts['register-slot-substitution']+=1
                else:
                    require(sym==wanted,'regular donor kernel')
                    counts['identical-encoding' if raw==orig else 'literal-substitution']+=1
        require(offset==int(start)+int(count),'selector coverage')
    require(not need and counts==their['literal_matches'] and distinct==their['distinct_donors'],'donor equivalence')
    ours = {int(pc,16):int(donor,16) for pc,donor,*_ in lines((HERE/'witness.tsv').read_bytes(),w.FIELDS.strip())}
    return dict(entries=len(spans),cases=len(rows),invocations=len(refs),kernel_names=len(bodies),donor_method=counts,
                different_regular_references=sum(donors[x]!=y for x,y in ours.items()),distinct_donors=distinct,
                donor_sha256=sha(selected),case_proof_sha256=sha(encoded(evidence)),manifest_sha256=their['manifest'])


if __name__=='__main__':
    print(json.dumps(main(Path(sys.argv[1]),Path(sys.argv[2]) if len(sys.argv)>2 else HERE.parent/'FieldRoles'),sort_keys=True,indent=2))
