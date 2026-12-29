"""Bind ldiv_calls to pinned W12/W13 evidence and write sites.tsv plus receipt.json. No guest byte is executed."""
import argparse
import csv
import hashlib
import importlib.util
import io
import json
import sys
from bisect import bisect_right
from collections import Counter, defaultdict, deque
from pathlib import Path

SITES_SHA = '62738a69afb48174ea38128af439b2f31772a0d85388d504dbdc72a9817f0ff0'
W13_SHA = '6ad64025814a80a6416749c2a557eb5bca113faadf3cdc3f86beab4ae132e759'
COLUMNS = ['va', 'owner', 'resume', 'form', 'status', 'window_va', 'window_bytes', 'numerator', 'denominator',
           'quotient', 'remainder', 'first_edx_read', 'first_eax_read', 'cleanup_va', 'cleanup_bytes',
           'ldiv_argument_bytes', 'owed_call', 'ecx_dead_at', 'post_call', 'ignored_words', 'late_entries', 'w13',
           'crt_roots_reaching', 'crt_roots_requiring', 'crt_first_slot', 'crt_first_root']


def load(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    module = importlib.util.module_from_spec(spec)
    sys.modules[name] = module
    spec.loader.exec_module(module)
    return module


def pinned(path, sha):
    raw = path.read_bytes()
    if hashlib.sha256(raw).hexdigest() != sha:
        raise ValueError(f'unexpected digest: {path}')
    return raw


def handler_table(image, base):
    """Extent of the PE32 load-config SafeSEH table. Its dwords are RVAs, so they never name base+RVA text as VAs."""
    word = lambda at: int.from_bytes(image[at:at + 4], 'little')
    opt = word(0x3c) + 24
    config = word(opt + 96 + 10 * 8)               # sections holding it have raw offset == RVA in this image
    table, count = word(config + 0x40), word(config + 0x44)
    rvas = [word(table - base + 4 * i) for i in range(count)]
    if not count or rvas != sorted(set(rvas)):
        raise ValueError('SafeSEH table is not strictly ascending')
    return table, table + 4 * count


class Evidence:
    """import_flow.Client for either ownership table, with coincidental code words explained away."""

    def __init__(self, client, flow, starts, sizes, sehandlers):
        self.client, self.flow, self.starts, self.sizes = client, flow, starts, sizes
        self.sehandlers = sehandlers
        self.cache = {}

    def explained(self, target, source, kind):
        if kind != 'word':
            return None
        if self.sehandlers[0] <= source < self.sehandlers[1]:
            return 'safeseh-rva' if (source - self.sehandlers[0]) % 4 == 0 else None
        i = bisect_right(self.starts, source) - 1
        if i < 0 or source >= self.starts[i] + self.sizes[i]:
            return None
        va, size = self.starts[i], self.sizes[i]
        if source + 4 > va + size:
            return 'instruction-straddle' if i + 1 < len(self.starts) and self.starts[i + 1] == va + size else None
        ops = next(iter(self.client.listing.instructions(va, va + size)))[3]
        nodes = [n for _, out, inputs in ops for n in (out, *inputs) if n]
        return None if any(n[0] in ('const', 'ram') and n[1] == target for n in nodes) else 'not-an-operand'

    def owner(self, entry):
        if entry not in self.cache:
            whole = self.client.owner(entry)
            kept, dropped = {entry}, []
            for target, source, kind in whole.entering:
                why = self.explained(target, source, kind)
                if why:
                    dropped.append((target, source, why))
                elif target in whole.roots:
                    kept.add(target)
            item = self.flow.Owner(entry, list(whole.rows.values()), whole.code, whole.ram, kept,
                                   self.client.imports, self.client.services)
            item.dropped = dropped
            self.cache[entry] = item
        return self.cache[entry]

    def callee(self, target):
        if target not in self.client.layout.rows or target in self.client.layout.thunks:
            raise self.flow.Refuse('callee-unowned')
        return self.owner(target)


def reowned(client, flow, repo):
    """The same client with the W13 owner table; incoming control is rescanned, not copied."""
    import generate
    from ghidra_listing import Listing
    from pe_imports import Image
    run = repo / 'runs/sho-methods-913311e/export'
    table = pinned(run / 'functions.tsv', W13_SHA)
    other = object.__new__(flow.Client)
    other.__dict__.update(client.__dict__)
    other.layout = generate.Layout(csv.DictReader(table.decode().splitlines(), delimiter='\t'))
    other.listing = Listing(run / 'indexed')
    other.incoming, other.loads, other.gaps = defaultdict(set), [], []
    other.scan_listing(run / 'indexed/sho.text.jsonl.gz', generate.integer.TEXT)
    other.scan_gaps()
    other.scan_words(Image(client.image))
    return other


def crt(repo, image, sites):
    """Per site: C++ initializer roots whose static local-call closure reaches it, and those that cannot avoid it."""
    tool = load('frontier', repo / 'runs/sho-effects-913311e/output/CtorFrontier/frontier.py')
    ledger, _, _ = tool.load(repo / 'runs/sho-effects-913311e/generated', SITES_SHA)
    pe = tool.Pe(image)
    table = tool.slots(pe)
    model = tool.Classifier(ledger, [r for _, _, r in table], tool.import_thunks(pe, ledger, tool.iat(pe)))
    slot = {root: i for i, _, root in table}
    result = {}
    for site in sites:
        home = ledger.at[site][1]
        reach = set()
        if home in model.bodies and site in model.bodies[home].nodes:
            reach, work = {home}, deque([home])
            while work:
                for caller in model.callers[work.popleft()] - reach:
                    reach.add(caller)
                    work.append(caller)
        result[site] = sorted(slot[r] for r in reach if r in slot)
    need = {site: [] for site in sites}
    for i, _, root in table:
        if root in model.returns:
            for site in model.required(root) & need.keys():
                need[site].append(i)
    return result, need, {i: root for i, _, root in table}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', type=Path, required=True)
    parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args()
    repo, here = args.repo.resolve(), Path(__file__).resolve().parent
    sys.path[:0] = [str(here), str(repo / 'tools/lift/whole')]
    import import_flow as flow
    client = flow.Client(repo)
    import acmdln_import
    import ldiv_calls as calls
    from pe_imports import Image
    ledger = pinned(repo / 'runs/sho-effects-913311e/generated/sites.tsv', SITES_SHA)
    rows = list(csv.reader(io.StringIO(ledger.decode('ascii')), delimiter='\t'))[1:]
    starts, sizes = [int(r[0], 16) for r in rows], [int(r[1]) for r in rows]
    kinds = dict(zip(starts, rows))
    listed = [int(r[0], 16) for r in rows if r[7] == 'import:' + calls.IMPORT]
    pe = Image(client.image)
    if [s for s, n in client.imports.items() if n == calls.IMPORT] != [calls.SLOT]:
        raise ValueError('ldiv is not bound to exactly one import slot')
    if acmdln_import.section_flags(pe, calls.SLOT - pe.base) & 0x80000000:
        raise ValueError('writable import slot')
    # Every occurrence of the slot address, at any alignment in the file, must be one of the listed calls.
    needle, words, at = calls.SLOT.to_bytes(4, 'little'), [], client.image.find(calls.SLOT.to_bytes(4, 'little'))
    while at >= 0:
        words.append(at + flow.BASE)
        at = client.image.find(needle, at + 1)
    if words != [pc + 2 for pc in listed]:
        raise ValueError('unlisted reference to the ldiv slot')
    seh = handler_table(client.image, pe.base)
    first = Evidence(client, flow, starts, sizes, seh)
    second = Evidence(reowned(client, flow, repo), flow, starts, sizes, seh)
    reach, need, roots = crt(repo, client.image, listed)
    out, status, dropped, w13 = [], Counter(), Counter(), Counter()
    for pc in listed:
        home = int(kinds[pc][3], 16)
        item = dict.fromkeys(COLUMNS, '')
        item.update(va=hex(pc), owner=hex(home), resume=hex(pc + 6))
        try:
            owner = first.owner(home)
            site = calls.match(owner, pc, first.callee)
            span = range(site.start, site.start + len(site.window))
            body = [va for va in span if va in kinds]
            flow.require(all((kinds[va][5] == 'stop') == (va == pc) and kinds[va][3] == kinds[pc][3] for va in body),
                         'ledger-window')
            noted = [d for d in owner.dropped if d[0] in span]
            dropped.update(d[2] for d in noted)
            try:
                same = (second.client.layout.owner(pc) == home
                        and second.client.layout.rows[home] == client.layout.rows[home]
                        and calls.match(second.owner(home), pc, second.callee) == site)
                item['w13'] = 'identical' if same else 'differs'
            except flow.Refuse as why:
                item['w13'] = 'refuse:' + str(why)
            item.update(
                form=site.form, status='qualified', window_va=hex(site.start), window_bytes=site.window.hex(),
                numerator=f'{site.numerator}@[ESP]', denominator=f'{calls.Q}@[ESP+4]', quotient='EAX', remainder='EDX',
                first_edx_read=hex(site.first_edx_read), first_eax_read=hex(site.first_eax_read),
                cleanup_va=hex(site.cleanup), cleanup_bytes=site.cleanup_bytes, ldiv_argument_bytes=8,
                owed_call=hex(site.owed_call) if site.owed_call else '',
                ecx_dead_at=';'.join(map(hex, site.ecx_closed)),
                post_call='EAX=quot;EDX=rem;ESP=call-entry(args kept);EBX,EBP,ESI,EDI,DF kept;ECX,flags undefined',
                late_entries=';'.join(map(hex, calls.late_entries(owner, site))),
                ignored_words=';'.join(f'{t:#x}<{s:#x}:{why}' for t, s, why in noted))
        except flow.Refuse as why:
            item['status'] = 'refuse:' + str(why)
        item.update(crt_roots_reaching=len(reach[pc]), crt_roots_requiring=len(need[pc]))
        if reach[pc]:
            item.update(crt_first_slot=reach[pc][0], crt_first_root=hex(roots[reach[pc][0]]))
        status[item['status'], item['form']] += 1
        w13[item['w13']] += 1
        out.append(item)
    args.out.mkdir(parents=True, exist_ok=True)
    text = io.StringIO()
    writer = csv.DictWriter(text, COLUMNS, delimiter='\t', lineterminator='\n')
    writer.writeheader()
    writer.writerows(out)
    data = text.getvalue().encode('ascii')
    (args.out / 'sites.tsv').write_bytes(data)
    good = [r for r in out if r['status'] == 'qualified']
    receipt = {
        'inputs': {'image': hashlib.sha256(client.image).hexdigest(), 'w12_sites': SITES_SHA,
                   'w6_functions': flow.FUNCTIONS_SHA, 'w13_functions': W13_SHA, 'listing': flow.LISTING_SHA},
        'tools': {p.name: hashlib.sha256(p.read_bytes()).hexdigest() for p in
                  (here / 'ldiv_calls.py', here / 'build_sites.py', repo / 'tools/lift/whole/import_flow.py')},
        'import': calls.IMPORT, 'slot': hex(calls.SLOT), 'slot_words_in_image': len(words), 'listed': len(listed),
        'status': {'|'.join(k): v for k, v in sorted(status.items())}, 'w13': dict(w13),
        'owners': len({r['owner'] for r in good}), 'ignored_words_in_windows': dict(dropped),
        'late_entries': {r['va']: r['late_entries'] for r in good if r['late_entries']},
        'safeseh_table': [hex(v) for v in seh],
        'windows': {k: v for k, v in Counter(r['window_bytes'] for r in good).items()},
        'crt': {'initializer_roots': len(roots), 'qualified_sites_reached': sum(r['crt_roots_reaching'] > 0 for r in good),
                'qualified_sites_required': sum(r['crt_roots_requiring'] > 0 for r in good),
                'roots_reaching_any': len({i for r in good for i in reach[int(r['va'], 16)]}),
                'roots_requiring_any': len({i for r in good for i in need[int(r['va'], 16)]}),
                'unqualified_reached': [r['va'] for r in out if r['status'] != 'qualified' and r['crt_roots_reaching']]},
        'sites_tsv': hashlib.sha256(data).hexdigest()}
    if receipt['sites_tsv'] == calls.SITES_SHA:
        one = calls.approved(data, client.image, client.layout, client.imports)
        receipt['approved'] = {'w12': len(one), 'w13_same': one == calls.approved(
            data, client.image, second.client.layout, client.imports)}
    (args.out / 'receipt.json').write_bytes((json.dumps(receipt, indent=1) + '\n').encode())
    print(json.dumps(receipt, indent=1))
    for r in out:
        if r['status'] != 'qualified' or r['w13'] != 'identical':
            print(r['va'], r['owner'], r['status'], r['w13'])


if __name__ == '__main__':
    main()
