"""Score static evidence, never game progress. Reads only named TSV/JSON metadata files."""
import argparse
from array import array
from bisect import bisect_left, bisect_right
from collections import Counter, deque, namedtuple
import csv
from functools import lru_cache
from hashlib import sha256
import json
from pathlib import Path
import sys

PHASES = ('startup', 'menu', 'world')
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
ROOTS = {'pe_entry': 0x694faa, 'c_first': 0x694ec8, 'c_second': 0x6958aa,
         'winmain': 0x4014b0, 'app': 0x42f170, 'finale': 0x42c040, 'update': 0x42acf0}
COND = set('JA JAE JB JBE JC JCXZ JECXZ JE JG JGE JL JLE JNA JNAE JNB JNBE JNC JNE JNG JNGE JNL JNLE JNO JNP JNS JNZ JO JP JPE JPO JS JZ LOOP LOOPE LOOPNE LOOPNZ LOOPZ'.split())
BRANCH = COND | {'JMP', 'CMPSB.REPE'}
CONTROL = BRANCH | {'CALL', 'RET'}
Site = namedtuple('Site', 'va size owner mnemonic kind target reason')


def require(ok, message):
    if not ok:
        raise ValueError(message)


def va(s):
    n = int(s, 16)
    require(0 <= n < 2**32, 'address outside 32-bit image')
    return n


def digest(path):
    h = sha256()
    with path.open('rb') as f:
        for block in iter(lambda: f.read(1 << 18), b''):
            h.update(block)
    return h.hexdigest()


def table(path):
    with path.open(encoding='utf-8-sig', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')


class Ranges:
    """Inclusive, possibly discontiguous, non-overlapping owners. Never entry + size."""
    def __init__(self, rows):
        self.parts, self.thunks, all_parts = {}, set(), []
        for r in rows:
            owner = va(r['entry_va'])
            spans = sorted(tuple(map(va, p.split('-'))) for p in r['inclusive_ranges'].split(';'))
            require(owner not in self.parts and any(lo <= owner <= hi for lo, hi in spans), 'bad owner entry')
            require(all(lo <= hi for lo, hi in spans) and sum(hi-lo+1 for lo, hi in spans) == int(r['body_byte_count']), 'bad owner width')
            require(r['thunk'] in ('0', '1'), 'bad thunk flag')
            if r['thunk'] == '1':
                self.thunks.add(owner)
            self.parts[owner] = spans
            all_parts.extend((lo, hi, owner) for lo, hi in spans)
        self.sorted = sorted(all_parts)
        self.starts = [lo for lo, _, _ in self.sorted]
        require(all(a[1] < b[0] for a, b in zip(self.sorted, self.sorted[1:])), 'overlapping corrected ranges')

    def owner(self, pc, width=1):
        i = bisect_right(self.starts, pc) - 1
        if i >= 0:
            _, hi, owner = self.sorted[i]
            if pc <= hi:
                require(pc + width - 1 <= hi, f'site straddles corrected range at {pc:#x}')
                return owner
        require(i+1 == len(self.starts) or pc+width <= self.starts[i+1], f'orphan overlaps owner at {pc:#x}')
        return None


class Sites:
    def __init__(self, stream, ranges):
        self.stream, self.ranges = stream, ranges
        header = stream.readline()
        require(header.decode('utf-8-sig').split() == 'va size ops owner mnemonic kind target reason'.split(), 'bad sites header')
        self.pcs, self.offsets = array('I'), array('Q')
        h = sha256(header)
        offset, end = len(header), 0
        for raw in stream:
            p, n, _ = raw.split(b'\t', 2)
            pc, size = va(p), int(n)
            require(end <= pc and 1 <= size <= 15 and pc + size <= 2**32, 'overlapping or invalid site')
            self.pcs.append(pc)
            self.offsets.append(offset)
            end, offset = pc + size, offset + len(raw)
            h.update(raw)
        self.digest = h.hexdigest()
        self.get = lru_cache(maxsize=2048)(self._get)

    def _get(self, pc):
        i = bisect_left(self.pcs, pc)
        if i == len(self.pcs) or self.pcs[i] != pc:
            return None
        self.stream.seek(self.offsets[i])
        _, size, _, owner, op, kind, target, reason = self.stream.readline().decode().rstrip('\r\n').split('\t')
        site = Site(pc, int(size), va(owner) if owner else None, op, kind, va(target) if target else None, reason)
        require(self.ranges.owner(pc, site.size) == site.owner, f'ledger owner disagrees with corrected range at {pc:#x}')
        return site


def intact(sites, pc, owner):
    s = sites.get(pc)
    return s is not None and owner is not None and s.owner == owner


def walk(sites, policy, dispatch, root, limit=8192, depth=20):
    """Graph of site metadata, NOT guest simulation. Returns require a matched call-site resume."""
    cuts, frontier = Counter(), {}
    service_sites, data_sites = set(), set()
    if root in sites.ranges.thunks or not intact(sites, root, root):
        return {'missing_entry': hex(root), 'states': 0}
    queue, seen = deque([(root, (), 0)]), {(root, ())}
    root_returns = 0
    while queue:
        pc, stack, steps = queue.popleft()
        s = sites.get(pc)
        nxt = pc + s.size

        def stop(group, cause, dest=None):
            key = (pc, group, cause, dest)
            if key not in frontier:
                frontier[key] = dict(site=hex(pc), owner=hex(s.owner), distance=steps, category=group, cause=cause,
                                     emitted_kind=s.kind, emitted_reason=s.reason, destination=None if dest is None else hex(dest))

        def edge(dest, owner, context, label):
            if not intact(sites, dest, owner):
                stop('missed_edge', 'absent-or-wrong-owner-' + label, dest)
            elif (dest, context) not in seen:
                if len(context) > depth:
                    cuts['call_depth'] += 1
                elif len(seen) >= limit:
                    cuts['states'] += 1
                else:
                    seen.add((dest, context))
                    queue.append((dest, context, steps+1))

        if pc in dispatch and dispatch[pc] == 'callback':
            stop('callback_activation_unknown', policy.get(pc) or s.reason or 'callback effects and return not proved')
        elif pc in policy:
            stop('indirect_target_unknown' if dispatch.get(pc) == 'indirect' else 'policy_boundary', policy[pc])
        elif s.kind == 'stop':
            stop('indirect_target_unknown' if dispatch.get(pc) == 'indirect' else 'emitted_stop', s.reason)
        elif s.kind == 'initializer':
            stop('callback_activation_unknown', 'requires ordered callback outcomes; not an ordinary returning CALL')
        elif dispatch.get(pc) == 'indirect' and s.kind != 'service':
            stop('indirect_target_unknown', 'no reviewed closed destination set')
        elif s.kind in ('native','data') and s.mnemonic in CONTROL:
            stop('opaque_transfer', s.kind + ' kind has control mnemonic')
        elif s.kind in ('native', 'service', 'data'):
            if s.kind == 'service':
                service_sites.add(pc)
            elif s.kind == 'data':
                data_sites.add(pc)
            edge(nxt, s.owner, stack, 'fallthrough')
        elif s.kind == 'ret':
            if stack:
                edge(*stack[-1], stack[:-1], 'resume')
            else:
                root_returns += 1
        elif s.kind == 'branch' and s.mnemonic == 'CMPSB.REPE' and s.target != pc:
            stop('missed_edge', 'repeat-without-explicit-self-target', s.target)
        elif s.kind in ('call', 'branch') and s.target is None:
            stop('indirect_target_unknown', 'no explicit destination')
        elif s.kind == 'call':
            if not intact(sites, nxt, s.owner):
                stop('missed_edge', 'absent-or-wrong-owner-call-resume', nxt)
            elif s.target in sites.ranges.thunks:
                stop('missed_edge', 'thunk-not-function-body', s.target)
            else:
                edge(s.target, s.target, stack+((nxt, s.owner),), 'call')
        elif s.kind == 'branch' and s.mnemonic in BRANCH:
            owner = s.owner
            if s.mnemonic != 'JMP':
                edge(nxt, owner, stack, 'fallthrough')
            elif s.target in sites.ranges.parts and s.target != owner:
                if s.target in sites.ranges.thunks:
                    stop('missed_edge', 'tail-to-thunk', s.target)
                    continue
                owner = s.target
            edge(s.target, owner, stack, 'branch')
        else:
            stop('opaque_transfer', s.kind + ':' + s.mnemonic)
    return dict(states=len(seen), cuts=dict(cuts), root_return_shapes=root_returns,
                conditional_service_fallthroughs=[hex(pc) for pc in sorted(service_sites)],
                conditional_data_fallthroughs=[hex(pc) for pc in sorted(data_sites)],
                frontier=sorted(frontier.values(), key=lambda r: (r['distance'], int(r['site'], 16), r['cause'])))


def route_index(rows):
    index = {}
    for r in rows:
        for pair in r['offset_target_pairs'].split(';'):
            at, name = pair.split(':', 1)
            key = (r['script'], va(r['record_file_offset']), int(at))
            require(key not in index or index[key] == name, 'conflicting script edge witness')
            index[key] = name
    return index


def native(r, ranges, sites, policy):
    pc, owner = va(r['site']), va(r['record'])
    rel = r['relation']
    dst = None if r['target'] == '-' else va(r['target'])
    result = dict(owner=hex(owner), site=hex(pc), expected_target=hex(dst) if dst is not None else None,
                  source_owned=ranges.owner(pc) == owner, target_owned_entry=dst in ranges.parts if dst is not None else None,
                  witness=False if sites else None, direct_lowered=None)
    if rel in ('call', 'jump') and sites:
        result['direct_lowered'] = False
    if sites is None:
        return dict(result, status='no-sites-supplied')
    s = sites.get(pc)
    if not s or s.owner != owner:
        return dict(result, status='missing-site' if not s else 'wrong-owner')
    result.update(kind=s.kind, reason=s.reason, actual_target=hex(s.target) if s.target is not None else None)
    expect_op = {'jump': 'JMP', 'load': 'MOV'}.get(rel, 'CALL')
    if s.mnemonic != expect_op or s.target != dst:
        return dict(result, status='witness-form-or-target-mismatch')
    result['witness'] = True
    if pc in policy:
        return dict(result, status='policy-boundary', policy=policy[pc])
    if s.kind == 'stop':
        return dict(result, status='emitted-stop')
    if rel == 'callback' and s.kind == 'initializer':
        return dict(result, status='guarded-initializer-shape-only')
    if rel not in ('call', 'jump'):
        return dict(result, status='listed-only')
    if (rel == 'call' and s.kind == 'service' and s.size == 5 and dst in ranges.thunks
            and intact(sites, dst, dst) and intact(sites, pc+s.size, owner)):
        return dict(result, status='local-service-instead-of-thunk-edge', local_service_shape=True)
    expected_kind = 'call' if rel == 'call' else 'branch'
    if s.kind != expected_kind or dst in ranges.thunks or not intact(sites, dst, dst):
        return dict(result, status='not-lowered-to-owned-nonthunk-entry')
    if rel == 'call' and not intact(sites, pc + s.size, owner):
        return dict(result, status='unowned-resume')
    return dict(result, direct_lowered=True, status='represented-direct-edge')


def score_rows(rows, ranges, sites, policy, routes):
    phases = {p: [] for p in PHASES}
    dispatch, ids = {}, set()
    for r in rows:
        phase, label, rel = r['phase'], r['id'], r['relation']
        require(phase in phases and label not in ids, 'bad phase or duplicate witness id')
        ids.add(label)
        if rel.startswith('script-'):
            require(rel in ('script-site', 'script-callback', 'script-indirect'), 'unknown script relation')
            path, record = r['record'].rsplit('@', 1)
            k = ('entities/client/'+path, va(record), int(r['site']))
            actual = routes.get(k)
            d = dict(record=r['record'], offset=k[2], target=r['target'], actual=actual, witness=actual == r['target'],
                     status='route-metadata-only' if actual == r['target'] else 'missing-or-different-route-edge')
        else:
            require(rel in ('call', 'jump', 'load', 'callback', 'indirect'), 'unknown native relation')
            d = native(r, ranges, sites, policy)
            if rel in ('callback', 'indirect'):
                pc = va(r['site'])
                require(pc not in dispatch, 'ambiguous dispatch annotation')
                dispatch[pc] = rel
        phases[phase].append(dict(id=label, relation=rel, **d, evidence_needed=r['evidence_needed']))
    result = {}
    for phase, evidence in phases.items():
        def ids_where(f):
            return [e['id'] for e in evidence if f(e)]
        has_native = any(not e['relation'].startswith('script-') for e in evidence)
        result[phase] = dict(runtime_status='NOT_OBSERVED', requires_phase={'startup': None, 'menu': 'startup', 'world': 'menu'}[phase],
            score=dict(expected_witnesses=len(evidence), matched=sum(e['witness'] is True for e in evidence),
                       unmeasured=sum(e['witness'] is None for e in evidence),
                       required_direct=sum(e['relation'] in ('call','jump') for e in evidence),
                       represented_direct=sum(e.get('direct_lowered') is True for e in evidence) if sites is not None else None,
                       local_service_instead_of_direct=sum(bool(e.get('local_service_shape')) for e in evidence) if sites is not None else None),
            missed_edges=ids_where(lambda e: e['witness'] is False or (e.get('direct_lowered') is False and not e.get('local_service_shape'))),
            unmeasured_native_witnesses=ids_where(lambda e: e['witness'] is None),
            selected_native_stops=(ids_where(lambda e: e.get('kind') == 'stop' or e['status'] == 'policy-boundary')
                                   if sites is not None and has_native else None),
            callback_activation_unknown=ids_where(lambda e: e['relation'] in ('callback', 'script-callback')),
            indirect_resolution_unproved=ids_where(lambda e: e['relation'] in ('indirect', 'script-indirect')),
            evidence=evidence)
    return result, dispatch


def callback_summary(rows, ranges, sites):
    summary = {}
    # Original table contract, not an invocation schedule. Boundaries and null slots matter.
    for phase, begin, end in [('C', 0x8a68d4, 0x8a68e0), ('C++', 0x8a4a48, 0x8a68d0)]:
        slots = [(va(r['slot_va']), va(r['target_va'])) for r in rows if r['phase'] == phase]
        require([p for p, _ in slots] == list(range(begin, end, 4)), 'incomplete, repeated or reordered '+phase+' slot table')
        targets = sorted({t for _, t in slots if t})
        missing = [t for t in targets if t not in ranges.parts or t in ranges.thunks]
        unlisted, holes, stops = [], [], Counter()
        stop_sites = []
        if sites is not None:
            for t in targets:
                if not intact(sites,t,t):
                    unlisted.append(hex(t))
                for lo, hi in ranges.parts.get(t, ()):
                    expected = lo
                    i = bisect_left(sites.pcs, lo)
                    while i < len(sites.pcs) and sites.pcs[i] <= hi:
                        s = sites.get(sites.pcs[i]); i += 1
                        if expected < s.va:
                            holes.append([hex(t), hex(expected), hex(s.va)])
                        expected = s.va+s.size
                        if s.kind == 'stop':
                            family = s.reason.partition(':')[0]
                            stops[family] += 1
                            if phase == 'C' or len(stop_sites) < 5:
                                stop_sites.append([hex(t), hex(s.va), s.reason])
                    if expected < hi+1:
                        holes.append([hex(t), hex(expected), hex(hi+1)])
        summary[phase] = dict(slots=len(slots), nulls=sum(t == 0 for _,t in slots), nonnull_distinct=len(targets),
             missing_nonthunk_entries=[hex(t) for t in missing], unlisted_starts=unlisted if sites else None,
             body_holes_half_open=holes if sites else None, local_stop_counts=stops if sites else None,
             local_stop_examples=stop_sites if sites else None, activation='UNKNOWN; slot values do not dispatch callbacks')
    require(all(r['phase'] in summary for r in rows), 'unknown callback table')
    return summary


def load_json(path):
    return json.loads(path.read_text(encoding='utf-8-sig'))


def report(args):
    ref = args.repo/'runs/sho-init-913311e'
    paths = dict(ranges=args.export/'functions.tsv', repair=args.export/'repair.json',
                 resolved=ref/'export/resolved_calls.tsv', callbacks=ref/'output/TableReview/slots.tsv',
                 routes=args.repo/'runs/sho-wave1-913311e/output/ApiReach/route.tsv',
                 checkpoints=args.repo/'tools/offline/checkpoints.tsv', witnesses=Path(__file__).with_name('witnesses.tsv'))
    hashes = {k:digest(p) for k,p in paths.items()}
    receipt = load_json(paths['repair'])
    ranges = Ranges(table(paths['ranges']))
    require(receipt['sha256'] == IMAGE and receipt['functions_sha256'] == hashes['ranges'] and receipt['internal_entries'] == len(ranges.parts), 'range identity, image or count mismatch')
    routes = route_index(table(paths['routes']))
    checkpoints = {}
    for r in table(paths['checkpoints']):
        if r['image'] == 'sho':
            require(r['if_presented'] in ('reached','gated','unsupported'), 'unknown checkpoint class')
            if r['if_presented'] != 'reached':
                pc = va(r['primary_va'])
                require(pc not in checkpoints, 'ambiguous checkpoint')
                checkpoints[pc] = r['if_presented']+':'+r['id']
    probes = list(table(paths['witnesses']))
    slots = list(table(paths['callbacks']))
    repairs = list(table(paths['resolved']))
    require(len({va(r['site']) for r in repairs}) == len(repairs), 'duplicate corrected call site')
    require(all(r['outcome'] == 'defined' for r in repairs), 'unknown repair disposition')
    # Only the component reachable from non-null C targets *within this reference ledger*.
    # No C++ callback is added as a root and no edge is activated by this selection.
    component = {va(r['target_va']) for r in slots if r['phase'] == 'C' and va(r['target_va'])}
    while True:
        added = {va(r['target']) for r in repairs if va(r['caller']) in component} - component
        if not added:
            break
        component.update(added)
    for r in repairs:
        if va(r['caller']) in component:
            probes.append(dict(phase='startup', id='crt.repair.'+format(va(r['site']), 'x'), relation='call',
                            record=r['caller'], site=r['site'], target=r['target'],
                            evidence_needed='Corrected direct target, non-thunk body, valid resume and callee effects. An entry alone is not a returning callback.'))

    def measure(sites):
        phases, dispatch = score_rows(probes, ranges, sites, checkpoints, routes)
        resolved = []
        for r in repairs:
            resolved.append(native(dict(record=r['caller'], site=r['site'], target=r['target'], relation='call'), ranges, sites, checkpoints))
        return dict(schema='sho.static-phase-score/1', mode='paired-sites' if sites else 'ranges-only', metadata_sha256=hashes,
            observations=0, launch_clearance=False, score_definition='Independent reference-witness and represented direct-edge counts, not an execution percentage.',
            corrected_ranges=dict(entries=len(ranges.parts), components=len(ranges.sorted)),
            site_rows=len(sites.pcs) if sites else None, milestones=phases,
            reference_direct_repairs=dict(total=len(resolved), source_in_declared_owner=sum(r['source_owned'] for r in resolved),
                target_entries=sum(r['target_owned_entry'] for r in resolved),
                represented=sum(r['direct_lowered'] is True for r in resolved) if sites else None,
                local_service_instead_of_direct=sum(bool(r.get('local_service_shape')) for r in resolved) if sites else None, edges=resolved),
            crt_table_inventory=callback_summary(slots, ranges, sites),
            structural_frontiers={name:walk(sites, checkpoints, dispatch, pc) for name, pc in ROOTS.items()} if sites else None,
            limits=['Only pe_entry is the process entry. All other roots are independent review seeds, never bypasses.',
                    'Walk: 8192 states/20 calls per root, both conditional arms (including explicit REPE self+next), matched abstract returns. Typed data/services have conditional fallthrough only. Initializers do not fall through. No values, exceptions, lifetime, frame validity, or temporal delivery.',
                    'Callback and indirect classifications are exclusive reviewed witness roles. Unclassified non-near/indirect-or-local emitted stops keep the generator reason; they are not invented callbacks.',
                    'Only selected route offsets, metadata inputs and queried owner joins are checked. Missing route rows and unknown effects are not observations. No loader, guest content, compiler, run, or host action.'])
    if args.ranges_only:
        return measure(None)
    gen = args.generated
    manifest = load_json(gen/'generated.json')
    ins = manifest['inputs']
    require((ins['client'], ins['functions'], ins['listing'], ins['policy']) == (IMAGE, hashes['ranges'], receipt['instruction_sha256'], hashes['checkpoints']), 'generated/export/policy provenance mismatch')
    hashes['generated_receipt'] = digest(gen/'generated.json')
    with (gen/'sites.tsv').open('rb') as f:
        sites = Sites(f, ranges)
        require(sites.digest == manifest['files']['sites.tsv'] and len(sites.pcs) == receipt['export']['instructions'], 'site digest/count mismatch')
        hashes['sites'] = sites.digest
        return measure(sites)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', required=True, type=Path)
    parser.add_argument('--export', required=True, type=Path)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument('--generated', type=Path)
    mode.add_argument('--ranges-only', action='store_true')
    try:
        print(json.dumps(report(parser.parse_args()), indent=2, sort_keys=True))
    except (OSError, ValueError, KeyError, TypeError, csv.Error) as exc:
        sys.exit('static metadata rejected: '+str(exc))
