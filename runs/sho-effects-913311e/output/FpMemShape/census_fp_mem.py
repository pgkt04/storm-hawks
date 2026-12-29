"""Offline source-only classification. Input is pinned; P-Code is parsed as JSON, never executed."""
import csv
import gzip
import hashlib
import io
import json
import sys
from collections import Counter
from pathlib import Path

OUT = Path(__file__).resolve().parent
sys.path.insert(0, str(OUT))
from x87_shapes import RAM_ID, Rejected, validate

BASE = 0x400000
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
W6 = 'be33506f6d394e3ffdaecf958d3ffe174bc66e99c4ae833b3432c3c345191c20'
W9 = '6f6c986db0c7b4bdf11b35db8a252070791fe011e0a70ec79895a06b1ccffacd'


def check(ok, message):
    if not ok:
        raise ValueError(message)


def pinned(path, digest):
    raw = path.read_bytes()
    check(hashlib.sha256(raw).hexdigest() == digest, f'unexpected {path.name}')
    return raw


def rewind_pinned(src, digest):
    check(hashlib.file_digest(src, 'sha256').hexdigest() == digest, f'unexpected {src.name}')
    src.seek(0)


def selected_sites(path, digest):
    selected = {}
    with path.open('rb') as src:
        rewind_pinned(src, digest)
        check(src.readline().rstrip() == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason', 'site schema')
        for line in src:
            if b'\tFST\t' not in line and b'\tFILD\t' not in line:
                continue
            va, size, n, owner, form, kind, target, reason = line.decode('ascii').rstrip('\r\n').split('\t')
            pc = int(va, 16)
            check(pc not in selected and not target, 'duplicate/not an ordinary x87 site')
            selected[pc] = (int(size), int(n), owner, form, kind, reason)
    return selected


def audit(repo):
    root = repo / 'runs'
    w6, w9 = root/'sho-init-913311e', root/'sho-precision-913311e'
    owners = selected_sites(w6/'generated/sites.tsv', W6)
    check(owners == selected_sites(w9/'generated/sites.tsv', W9), 'different W6/W9 site origins or baseline')
    # Exercise the actual compiler lowering as source emission, never compile or execute it.
    sys.path.extend([str(repo/'tools/lift/whole'), str(repo/'tools/lift/integer')])
    import boot
    image = pinned(repo/'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    path = w6/'export/indexed/sho.text.jsonl.gz'
    widths = pinned(path.with_suffix('.gz.widths'), WIDTHS)
    tally = Counter({'fild_m16': 0})
    addressing, reasons, kinds, matched_owners, seen = Counter(), Counter(), Counter(), set(), set()
    distinct_lowerings = set()
    orphan_sites = 0
    table = io.StringIO(newline='')
    output = csv.writer(table, delimiter='\t', lineterminator='\n')
    output.writerow(('va','owner','bytes','sidecar_offset','selector_hex','form','fip_op','convert_op','mem_op','kind','reason'))
    i = 0
    with path.open('rb') as src:
        rewind_pinned(src, LISTING)
        with gzip.GzipFile(fileobj=src) as listing:
            for line in listing:
                end = i + line.count(b'["space",')
                if b',"FST",' in line or b',"FILD",' in line:
                    row = json.loads(line)
                    va, size, name, ops = row
                    check(name in ('FST', 'FILD') and va in owners and va not in seen, 'listing/census mismatch')
                    prev_size, prev_ops, owner, form, kind, reason = owners[va]
                    check((size, len(ops), name) == (prev_size, prev_ops, form), 'site/IR mismatch')
                    seen.add(va)
                    data = image[va-BASE:va-BASE+size]
                    side = widths[i:end]
                    try:
                        plan = validate(row, data, ram_id=RAM_ID, selector_widths=side)
                    except Rejected as error:
                        output.writerow((hex(va), owner, data.hex(), i, side.hex(), '-', '-', '-', '-', kind, str(error)))
                        reasons[str(error)] += 1
                    else:
                        statements = boot.scalar_ops(row, image, side)
                        check(form in boot.X87 and f'.{plan.form}(Insn{{pc,{size}}},' in statements[0],
                              'missing host lowering')
                        distinct_lowerings.add(tuple(statements))
                        orphan_sites += int(not owner)
                        tally[plan.form] += 1
                        addressing[('inline' if plan.ea.absolute else 'indirect') + '_' + plan.form] += 1
                        kinds[f'{kind}:{reason}'] += 1
                        matched_owners.add(owner)
                        output.writerow((hex(va), owner, data.hex(), i, side.hex(), plan.form, plan.fip_op,
                                         plan.convert_op, plan.memory_op, kind, reason))
                i = end
    check(i == len(widths) and seen == set(owners), 'selector or ledger coverage mismatch')
    raw = table.getvalue().encode('ascii')
    report = {'scope': 'static W6 matcher decisions, not dynamic or compiled coverage',
              'sha256': dict(image=IMAGE, listing=LISTING, widths=WIDTHS, w6_sites=W6, w9_sites=W9,
                             decisions=hashlib.sha256(raw).hexdigest()),
              'matched_by_host_form': dict(tally), 'addressing': dict(addressing),
              'matched': sum(tally.values()), 'considered': len(seen),
              'matched_owners': len(matched_owners - {''}), 'orphan_sites': orphan_sites,
              'distinct_lowered_statement_tuples': len(distinct_lowerings),
              'matched_prior_site_kinds': dict(kinds), 'rejections': dict(reasons), 'consumed_sidecar_bytes': i}
    return raw, report


if __name__ == '__main__':
    raw, report = audit(Path(sys.argv[1]))
    text = json.dumps(report, indent=2, sort_keys=True) + '\n'
    if sys.argv[2:] == ['--write']:
        (OUT/'sites.tsv').write_bytes(raw)
        (OUT/'receipt.json').write_bytes(text.encode('ascii'))
    else:
        check((OUT/'sites.tsv').read_bytes() == raw and (OUT/'receipt.json').read_bytes() == text.encode('ascii'),
              'receipt changed')
    print(text, end='')
