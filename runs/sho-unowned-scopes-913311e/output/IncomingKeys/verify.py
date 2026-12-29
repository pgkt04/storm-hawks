"""Seal and project only recorded addresses. No package code is imported or executed."""
import argparse
import bisect
import collections
import csv
import hashlib
import io
import json
from pathlib import Path
import re

DOMAINS = ('active', 'methods', 'helpers', 'mixed')
BASE = '60fe03ebdf93f956979a68cdc789cae4f188cc0eccaaa1f0c198f61f2e90b290'
TRIAL = 'a21f8dc4bcfa0a484965e68a252fc8d9b49373e3744a55bc30691695117405c7'
W45_SITES = '50afa59df0828cb3e28829b9f4a0720a8f43682e48beec0584f023c84229320d'
HEAD = b'domain\tpc\tkind\ttarget\tordinal\n'
SITE = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'


def need(ok, why):
    if not ok:
        raise ValueError(why)


def sha(raw):
    return hashlib.sha256(raw).hexdigest()


def checked(directory, rel, digest):
    path = directory / rel
    need(path.is_relative_to(directory) and path.resolve(strict=True) == path, f'nonlocal input {rel}')
    raw = path.read_bytes()
    need(sha(raw) == digest, f'digest mismatch: {rel}')
    return raw


def same(actual, expected, label):
    if actual != expected:
        raise ValueError(f'{label}: got {len(actual)} bytes {sha(actual)}, expected {len(expected)} bytes {sha(expected)}')


def records(raw):
    return csv.DictReader(io.StringIO(raw.decode('utf-8')), delimiter='\t')


def canon(addr):
    value = int(addr, 16)
    need(0 <= value <= 0xffffffff and hex(value) == addr, f'noncanonical address {addr}')
    return value


def table_map(raw):
    result = {}
    for r in records(raw):
        pc = canon(r['pc'])
        need(pc not in result, f'duplicate table PC {pc:#x}')
        arms = tuple(map(canon, r['targets'].split(',')))
        result[pc] = arms, canon(r['default'])
    return result


def contacts(domain, pc, kind, dest, table):
    if dest is not None:
        yield domain, pc, kind, dest, ''
    if table is not None:
        arms, default = table
        table_kind = {'active': 'switch', 'mixed': 'held-table'}[domain]
        for n, target in enumerate(arms):
            yield domain, pc, table_kind, target, str(n)
        yield domain, pc, table_kind, default, 'default'


def wire(r):
    domain, pc, kind, target, ordinal = r
    return f'{domain}\t{pc:#x}\t{kind}\t{target:#x}\t{ordinal}\n'.encode('ascii')


def project_incoming(raw, selectors):
    receivers = collections.defaultdict(list)
    projected = {}
    for selector, vas in sorted(selectors.items()):
        projected[selector] = {'roots':list(map(hex, sorted(vas))), 'incoming':[]}
        for va in vas:
            receivers[va].append(selector)
    fp = io.BytesIO(raw)
    need(fp.readline() == HEAD, 'wrong incoming table header')
    for line in fp:
        d,pc,k,t,o = line.removesuffix(b'\n').decode('ascii').split('\t')
        for selector in receivers.get(int(t,16), ()):
            projected[selector]['incoming'].append(dict(domain=d, pc=pc, kind=k, target=t, ordinal=o))
    return projected

def controls():
    # No input, permission or package file needed. Same addresses have independent literal roles.
    ledgers = (
        ('active', 0x11, 'call', 0x90, None),
        ('active', 0x12, 'ret', None, None),
        ('active', 0x13, 'service', None, None),
        ('active', 0x14, 'branch', 0x14, None),
        ('active', 0x15, 'switch', None, ((0x90, 0xa0), 0xa0)),
        ('methods', 0x14, 'stop', 0x90, None),
        ('helpers', 0x14, 'stop', 0x90, None),
        ('mixed', 0x14, 'stop', None, None),
        ('mixed', 0x15, 'stop', None, ((0xa0, 0x90, 0xa0), 0xa0)),
    )
    rows = [r for entry in ledgers for r in contacts(*entry)]
    raw = HEAD + b''.join(map(wire, rows))
    expected = (HEAD + b'active\t0x11\tcall\t0x90\t\nactive\t0x14\tbranch\t0x14\t\n'
                b'active\t0x15\tswitch\t0x90\t0\nactive\t0x15\tswitch\t0xa0\t1\n'
                b'active\t0x15\tswitch\t0xa0\tdefault\nmethods\t0x14\tstop\t0x90\t\n'
                b'helpers\t0x14\tstop\t0x90\t\nmixed\t0x15\theld-table\t0xa0\t0\n'
                b'mixed\t0x15\theld-table\t0x90\t1\nmixed\t0x15\theld-table\t0xa0\t2\n'
                b'mixed\t0x15\theld-table\t0xa0\tdefault\n')
    same(raw, expected, 'synthetic literal projection')
    need([r[4] for r in rows if r[3] == 0xa0] == ['1', 'default', '0', '2', 'default'], 'duplicate/default loss')
    need([r[0] for r in rows if r[3] == 0x90] == ['active', 'active', 'methods', 'helpers', 'mixed'], 'incorrect root join')
    need(not any(r[3] == 0x91 for r in rows), 'neighbor invented')
    samples = project_incoming(raw, {'root':{0x90}, 'nearby':{0x91}, 'self':{0x14}, 'compound':{0x90, 0xa0}, 'source-only':{0x11}, 'unresolved':set()})
    def keys(name):
        return [(r['domain'], r['pc'], r['ordinal']) for r in samples[name]['incoming']]
    need(keys('root') == [('active','0x11',''),('active','0x15','0'),('methods','0x14',''),('helpers','0x14',''),('mixed','0x15','1')], 'inverse dropped/added a domain or row')
    need(keys('self') == [('active','0x14','')], 'self-contact filtered or source mistaken for target')
    need([r['ordinal'] for r in samples['compound']['incoming'] if r['kind']=='held-table'] == ['0','1','2','default'], 'join lost ordinal, duplicate destination, or ordering')
    need(len(keys('compound'))==10 and not any(keys(k) for k in ('nearby','source-only','unresolved')), 'compound, empty or exact root boundary failed')
    lines = raw.splitlines(keepends=True)
    wrong = {
        'drop-self': lines[:2]+lines[3:], 'drop-stop': lines[:6]+lines[7:],
        'implied-return': lines+[b'active\t0x12\tret\t0x13\t\n'],
        'invent-service': lines+[b'active\t0x13\tservice\t0x14\t\n'],
        'relabel-stop': [s.replace(b'\tstop\t', b'\tcall\t') for s in lines],
        'promote-mixed': [s.replace(b'held-table', b'switch') for s in lines],
        'drop-repeated-arm': lines[:-2]+lines[-1:], 'drop-default': lines[:-1],
        'move-default': lines[:-2]+lines[-2:][::-1],
        'sort-by-PC': lines[:1]+sorted(lines[1:], key=lambda s: int(s.split(b'\t')[1], 16)),
        'swap-domains': lines[:6]+lines[6:8][::-1]+lines[8:],
        'off-by-one-arm': [s.replace(b'0xa0\t2\n', b'0xa0\t3\n') for s in lines],
        'noncanonical-address': [s.replace(b'0xa0', b'0x00A0') for s in lines],
        'CRLF': [s.replace(b'\n', b'\r\n') for s in lines],
    }
    for label, mutation in wrong.items():
        try:
            same(b''.join(mutation), raw, label)
        except ValueError:
            pass
        else:
            raise ValueError('accepted mutation: '+label)
    return list(wrong)


def rootmap(raw, rows):
    spans = sorted((lo, hi, canon(addr)) for addr, vals in raw.items() for lo, hi in vals)
    starts = [lo for lo, _, _ in spans]
    need(all(lo < hi and (not i or spans[i-1][1] <= lo) for i, (lo, hi, _) in enumerate(spans)), 'overlapping/empty trial intervals')
    def at(pc):
        i = bisect.bisect_right(starts, pc)-1
        return spans[i][2] if i >= 0 and pc < spans[i][1] else None
    pcs = {}
    for line in rows.splitlines():
        # Read only the recorded address. Do not interpret the form, tape, or operands.
        pc = json.loads(line)[0][0]
        need(pc not in pcs and at(pc) is not None, 'unmapped/repeated trial PC')
        pcs[pc] = at(pc)
    return pcs, at


def resolve_selectors(args, sealed, automatic):
    labels = list(records(sealed('labels.tsv')))
    export_targets = collections.defaultdict(set)
    by_name = collections.defaultdict(set)
    for r in labels:
        target = canon(r['target'])
        by_name[r['scope']+'.'+r['name']].add(target)
        if r['source'] == 'exports':
            export_targets[r['line']].add(target)
    scopes = collections.defaultdict(set)
    for n, (ref, use) in enumerate(zip(records(sealed('refs.tsv')), records(sealed('uses.tsv')), strict=True), 2):
        need(ref['source_line'] == str(n), 'unjoined reference ordinal')
        scopes[use['qualified_scope']].update(export_targets[ref['export_line']])
        # Unresolved script-only lookups can be defined yet have zero VA roots.
        if not ref['export_line']:
            by_name.setdefault(use['module']+'.'+use['member'], set())
    result = {'va '+hex(p): {p} for p in automatic | {canon(a) for a in args.va}}
    for option, values, index in [('name', args.name, by_name), ('scope', args.scope, scopes)]:
        for value in values:
            need(value in index, f'unknown {option}: {value}')
            result[option+' '+value] = index[value]
    return result


def verify(args):
    root = args.root.resolve(strict=True)
    baseline = (root/args.baseline/'review').resolve(strict=True)
    trial = (root/args.trial).resolve(strict=True)
    cat = json.loads(checked(baseline, 'catalog.json', args.baseline_sha))
    idx = json.loads(checked(trial, 'index.json', args.trial_sha))
    need(idx['catalog'] == args.baseline_sha and cat['runtime_authority'] is False and cat['observed_gameplay'] is False and idx['authorized'] is False and idx['read_only'] is True, 'input authority changed')
    def sealed(key):
        return checked(baseline, key, cat['files'][key])
    status = {canon(r['target']):r['status'] for r in records(sealed('targets.tsv'))}
    need(cat['files']['targets.tsv'] == idx['targets'], 'trial target roster not bound')
    orphan, in_fragment = rootmap(idx['ranges'], checked(trial, 'packets.jsonl', idx['packets']))
    need(len(orphan) == idx['rows'] and {p for p,s in status.items() if s=='unowned'} == set(orphan.values()) == set(map(canon, idx['ranges'])), 'trial not exact unowned roster')
    tabs = {'active':table_map(sealed('switches.tsv')), 'mixed':table_map(sealed('mixed/tables.tsv'))}
    alt = {}
    small_pcs = set(orphan)
    for d in DOMAINS[1:]:
        source = sealed(d+'/sites.tsv')
        manifest = json.loads(sealed(d+'/manifest.json'))
        need(manifest['linked'] is False and manifest['runtime_authority'] is False and manifest['files']['sites.tsv'] == sha(source), 'detached ledger not sealed/held')
        alt[d] = source
        small_pcs.update(canon(r['va']) for r in records(source))
    for both in tabs.values():
        small_pcs.update(both)
    site_domains = collections.defaultdict(list)
    overlap_decisions = collections.defaultdict(dict)
    named_incoming = {p:collections.Counter() for p in status}
    orphan_tallies = {p:collections.Counter() for p in set(orphan.values())}
    blank_witness = {}
    mixed_provenance = {canon(r['pc']):r['source'] for r in records(sealed('mixed/provenance.tsv'))}
    contact_domains = {d:set() for d in DOMAINS}
    dests = {d:set() for d in DOMAINS}
    counts = collections.Counter()
    seen_trials = set()
    table_proof = {}
    witness = {}
    out = io.BytesIO(); out.write(HEAD)
    # Check exact eight-field W45 ledger, including every row with empty target, without loading it twice.
    source_hash = hashlib.sha256(SITE+b'\n')
    predecessor = root/'runs/sho-machine-fields-913311e'
    w45 = json.loads(checked(predecessor, 'INDEX.json', cat['linked_index']))
    need(w45['integrity']['generated/sites.tsv'] == W45_SITES and w45['integrity']['generated/switches.tsv'] == cat['files']['switches.tsv'], 'W45 site/switch seals differ')
    bands = sorted(k for k in cat['files'] if re.fullmatch(r'bands/[0-9a-f]{8}\.tsv', k))
    for d in DOMAINS:
        previous = -1
        tables = tabs.get(d, {})
        found_tables = set()
        sources = ((k, sealed(k)) for k in bands) if d=='active' else [(d, alt[d])]
        for key, payload in sources:
            fp = io.BytesIO(payload)
            need(fp.readline() == SITE + (b'\tline\n' if d=='active' else b'\n'), f'wrong site header {key}')
            for row in fp:
                if d=='active':
                    bare, ln = row.rsplit(b'\t', 1)
                    need(ln[:-1].isdigit() and ln.endswith(b'\n'), 'broken source line ordinal')
                    source_hash.update(bare); source_hash.update(b'\n')
                else:
                    bare = row.removesuffix(b'\n')
                va, _, _, owner, mnemonic, kind_b, dst, reason = bare.split(b'\t')
                pc = int(va,16)
                need(pc > previous, f'unsorted or duplicate PC in {key}: {va!r}')
                previous = pc
                if pc in small_pcs:
                    site_domains[pc].append(d)
                    overlap_decisions[pc][d] = (kind_b, dst, reason)
                trial_pc = pc in orphan
                if trial_pc and d=='active':
                    need(not owner, f'trial PC became owned: {pc:#x}')
                    seen_trials.add(pc)
                counts['sites',d] += 1
                if kind_b == b'stop' and not dst:
                    counts['blank-stop',d] += 1
                    if trial_pc:
                        tag = d+'/orphan/'+reason.decode()
                        if tag not in blank_witness:
                            blank_witness[tag] = {'pc':hex(pc), 'entry':hex(orphan[pc]), 'form':mnemonic.decode(), 'reason':reason.decode()}
                if trial_pc:
                    counts['sites-in-orphan',d] += 1
                    if d=='active':
                        tally = orphan_tallies[orphan[pc]]
                        tally['sites'] += 1
                        if kind_b==b'stop':
                            tally['withheld-literal' if dst else 'withheld-empty'] += 1
                            counts['orphan-stop',mnemonic.decode(),reason.decode(), 'literal' if dst else 'empty'] += 1
                if not dst and pc not in tables:
                    continue
                source_type = 'orphan' if trial_pc else 'owned' if owner else 'unowned-other'
                dest = canon(dst.decode()) if dst else None
                kind = kind_b.decode('ascii')
                tab = tables.get(pc)
                if tab is not None:
                    need((d == 'active' and kind == 'switch') or (d=='mixed' and kind=='stop' and reason==b'indirect-or-local-branch'), 'table lost source disposition')
                    found_tables.add(pc)
                    table_proof[d+':'+hex(pc)] = {'site_kind':kind, 'site_reason':reason.decode(), 'arms':[hex(x) for x in tab[0]], 'default':hex(tab[1])}
                for rec in contacts(d, pc, kind, dest, tab):
                    _,_,k,target,ord_ = rec
                    counts['contacts',d] += 1
                    counts['source-status',d,source_type,k] += 1
                    classification = status.get(target)
                    if classification is None:
                        classification = 'unnamed-orphan-case' if target in orphan else 'unnamed-orphan-byte' if in_fragment(target) is not None else 'unnamed-other'
                    counts['target-status',d,classification,k] += 1
                    if target in named_incoming:
                        named_incoming[target][d,k] += 1
                    if d=='mixed':
                        counts['mixed-provenance',mixed_provenance[pc],k] += 1
                    if target in orphan:
                        tally = orphan_tallies[orphan[target]]
                        edge = 'entry' if target==orphan[target] else 'nonentry'
                        tally['incoming-'+edge] += 1
                        same_extent = trial_pc and orphan[pc]==orphan[target]
                        counts['orphan-landing',d,k,edge,'same-extent' if same_extent else 'other-source'] += 1
                    if trial_pc:
                        orphan_tallies[orphan[pc]]['outgoing-contact'] += 1
                    if k=='stop':
                        counts['recorded-stop',d,reason.decode()] += 1
                    if pc==target:
                        counts['self',d,k] += 1
                    dests[d].add(target); contact_domains[d].add(pc)
                    out.write(wire(rec))
                    # Compact real examples; every witness must be an actual row, not a successor inference.
                    for tag in (d+'/'+k, d+'/'+classification, d+'/source-'+source_type+'/'+k, d+'/self' if pc==target else None):
                        if tag is not None and tag not in witness:
                            witness[tag] = {'domain':d,'pc':hex(pc),'kind':k,'target':hex(target),'ordinal':ord_,'site_owner':owner.decode(),'site_reason':reason.decode(),'site_form':mnemonic.decode()}
        need(found_tables == set(tables), f'orphan table metadata in {d}')
    need(source_hash.hexdigest() == W45_SITES, 'W47 band projection differs from exact W45 sites')
    need(seen_trials==set(orphan), 'trial PCs missing from active bands')
    raw = out.getvalue()
    # Complete overlap counts (a shared VA is never grounds for deleting a source-domain key).
    pairs = {}
    for n,d in enumerate(DOMAINS):
        for e in DOMAINS[n+1:]:
            intersect_pcs = sorted(p for p,ds in site_domains.items() if d in ds and e in ds)
            source_overlap = contact_domains[d] & contact_domains[e]
            target_overlap = dests[d] & dests[e]
            different = [pc for pc in intersect_pcs if overlap_decisions[pc][d]!=overlap_decisions[pc][e]]
            pairs[d+'+'+e] = {'sites':len(intersect_pcs),'contact_source_pcs':len(source_overlap),'target_vas':len(target_overlap),'example_contact_source':hex(min(source_overlap)) if source_overlap else None, 'example_target':hex(min(target_overlap)) if target_overlap else None,
                               'equal_kind_target_reason':len(intersect_pcs)-len(different), 'different_kind_target_reason':len(different),
                               'difference_example':({key:[field.decode() for field in overlap_decisions[different[0]][key]] for key in (d,e)} | {'pc':hex(different[0])}) if different else None}
    target_set = set.union(*dests.values())
    for t,s in status.items():
        counts['named-roots',s,'hit' if named_incoming[t] else 'no-literal-incoming'] += 1
    automatic = {t for table in tabs.values() for arms,default in table.values() for t in (*arms,default)}
    automatic.update(canon(x['target']) for x in witness.values())
    automatic.update(min(x) for d in DOMAINS for e in DOMAINS if d!=e and (x:=dests[d]&dests[e]))
    # Include a valid exact orphan VA with no inbound literal in addition to positive examples.
    untouched = set(orphan.values()) - target_set
    if untouched:
        automatic.add(min(untouched))
    selectors = resolve_selectors(args, sealed, automatic)
    fix = project_incoming(raw, selectors)
    evidence = {'contacts_sha256':sha(raw), 'bytes':len(raw), 'contact_rows':sum(counts['contacts',d] for d in DOMAINS), 'distinct_targets':len(target_set),'source_hash_w45':source_hash.hexdigest(), 'baseline_sha256':args.baseline_sha,'trial_sha256':args.trial_sha, 'named_unowned_exact_targets_hit':len(set(orphan.values()) & target_set),'named_unowned_exact_targets_without_incoming':len(untouched),'active_orphan_case_pcs':len(seen_trials), 'counts':{'/'.join(key):n for key,n in sorted(counts.items())}, 'overlap':pairs,'witnesses':witness,'literal_tables':table_proof, 'controls':controls()}
    evidence['blank_stop_witnesses'] = blank_witness
    evidence['orphan_extents_with_nonentry_landing'] = sum(bool(c['incoming-nonentry']) for c in orphan_tallies.values())
    evidence['orphan_extents_with_outgoing_contact'] = sum(bool(c['outgoing-contact']) for c in orphan_tallies.values())
    if args.post:
        post = (root/args.post/'review').resolve(strict=True)
        cat2 = json.loads(checked(post, 'catalog.json', args.post_sha))
        need(cat2['runtime_authority'] is False and cat2['observed_gameplay'] is False, 'post acquired authority')
        same(checked(post, 'contacts.tsv', cat2['files']['contacts.tsv']), raw, 'post contacts')
    if args.compare:
        same(args.compare.read_bytes(), raw, 'independent contacts')
    if args.emit:
        args.emit.mkdir(parents=True, exist_ok=True)
        def put(name, data):
            path = args.emit/name
            if not path.exists() or path.read_bytes()!=data:
                path.write_bytes(data)
        put('contacts.tsv', raw)
        for name,obj in [('evidence.json',evidence),('fixtures.json',fix)]:
            put(name, (json.dumps(obj, indent=2,sort_keys=True)+'\n').encode('ascii'))
        report = io.StringIO(); report.write('target\tstatus\ttotal\t'+'\t'.join(DOMAINS)+'\n')
        for p,tally in sorted(named_incoming.items()):
            report.write(f'{p:#x}\t{status[p]}\t{tally.total()}\t'+'\t'.join(str(sum(n for (source,_),n in tally.items() if source==d)) for d in DOMAINS)+'\n')
        put('root-incoming.tsv', report.getvalue().encode('ascii'))
        report = io.StringIO(); columns = ['sites','outgoing-contact','withheld-literal','withheld-empty','incoming-entry','incoming-nonentry']
        report.write('entry\t'+'\t'.join(columns)+'\n')
        for p,tally in sorted(orphan_tallies.items()):
            report.write(f'{p:#x}\t'+'\t'.join(str(tally[k]) for k in columns)+'\n')
        put('orphan-contacts.tsv', report.getvalue().encode('ascii'))
    print(json.dumps({key:evidence[key] for key in ('contacts_sha256','bytes','contact_rows','distinct_targets','named_unowned_exact_targets_hit','named_unowned_exact_targets_without_incoming','active_orphan_case_pcs')},sort_keys=True))
    print('domain contact rows:', {d:counts['contacts',d] for d in DOMAINS}, 'selectors:',len(fix), 'mutation controls rejected:',len(evidence['controls']))
    if args.compare: print('Matched independent complete contacts byte-for-byte.')
    if args.post: print('Matched post catalog pin and complete contacts byte-for-byte (read only).')


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root', type=Path, default=Path('.'))
    for item in ('baseline','trial','post'):
        p.add_argument('--'+item, type=Path, required=item!='post')
        p.add_argument('--'+item+'-sha', required=item!='post')
    p.add_argument('--emit', type=Path, help='write contacts.tsv, evidence.json and exact selected-root fixtures.json')
    p.add_argument('--compare', type=Path, help='compare a second independent complete contact artifact')
    for sel in ('va','name','scope'):
        p.add_argument('--'+sel, action='append', default=[], help='add an exact incoming projection to fixtures')
    a = p.parse_args()
    if bool(a.post) != bool(a.post_sha): p.error('--post and --post-sha required together')
    need(a.baseline_sha == BASE and a.trial_sha == TRIAL, 'wrong predecessor/trial pins for W48')
    verify(a)


if __name__ == '__main__':
    main()
