"""Rank static sho.exe startup blockers; read TSV evidence only, write JSON to stdout.

Inputs, in order: generated sites.tsv (single-line records, unquoted VA/size,
sorted nonoverlapping x86 starts, owner = function entry or blank), offline
checkpoints.tsv (image-qualified hex primary VAs), W1 ApiReach/route.tsv
(script record offsets and call offsets, NOT native VAs). No guessing across
holes. Trust emitted kinds, using the mnemonic only to distinguish branch arms.
A call needs a named target equal to its owner; only a matched ret resumes it.

Frontier rank = fewest static instruction edges examined from the PE entry,
then VA. Both conditional arms are candidates, not predictions. Values, faults,
exception flow and changes to saved return addresses are not modeled. Cutoffs
are search limits, not guest stops. Independent review ranks follow startup
checkpoints first, and numbered script phases before shared/alternative rows;
source order breaks ties. Neither evidence order nor a seed implies execution.
"""

import argparse
from array import array
from bisect import bisect_left
from collections import Counter, deque
import csv
from functools import lru_cache
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import switch_table

ENTRY = 0x694FAA
# The same emitted site may be a service for one caller and a refusal for
# another. These are necessary ordinary E8 parents, not an execution grant.
WINMAIN = {0x694e24: 0x694ce9}
CONFIG = {0x401600: 0x4014b0}
SLASH = {0x88f112: 0x88f100, 0x42f1a3: 0x42f170}
PARENTS = {
    0x403739: {0x404085: 0x403f70, 0x404e56: 0x404e00},
    0x404204: {0x404880: 0x4046d0},
    0x7b2495: {0x622119: 0x622070},
    0x7b2822: {0x62212f: 0x622070},
    0x4014fb: WINMAIN, 0x401531: WINMAIN,
    0x4015e8: WINMAIN, 0x4016c4: WINMAIN,
    0x42b3c5: CONFIG, 0x42b3cb: CONFIG,
    0x623e3e: SLASH, 0x623e4f: SLASH,
}
# Prior ordinary calls, outermost first. Absence means the service only
# restricts its immediate caller; () requires precisely the one root frame.
ANCESTRY = {0x694e24: (), 0x401600: (WINMAIN,), 0x42f1a3: (WINMAIN, {0x401611: 0x4014b0})}
# Entry VAs from the W1 ColdStart analysis. These are separate review roots,
# not extra runtime entry points or paths that bypass the import boundary.
PHASES = (
    ('crt', 0x694ce9), ('winmain', 0x4014b0), ('config', 0x42b310),
    ('app', 0x42f170), ('devices', 0x426650), ('scripts', 0x42f830),
    ('entities', 0x47eb70), ('personality', 0x42c040), ('main_loop', 0x42acf0),
)
FIELDS = 'va size ops owner mnemonic kind target reason'.split()
CONDITIONAL = set('''JA JAE JB JBE JC JCXZ JECXZ JE JG JGE JL JLE JNA JNAE JNB
    JNBE JNC JNE JNG JNGE JNL JNLE JNO JNP JNS JNZ JO JP JPE JPO JS JZ LOOP CMPSB.REPE
    MOVSB.REP MOVSD.REP STOSW.REP STOSD.REP LOOPE LOOPNE LOOPNZ LOOPZ'''.split())


def index_sites(stream, switches=None):
    """Keep just two packed columns (~12 bytes/start) and a small parsed cache."""
    header = stream.readline()
    if header.decode('utf-8-sig').rstrip('\r\n').split('\t') != FIELDS:
        raise ValueError('unexpected sites.tsv header')
    starts, offsets = array('I'), array('Q')
    if switches is None:
        switches = {}
    switch_count = 0
    offset, end = len(header), 0
    for line in stream:
        address, length, _ = line.split(b'\t', 2)
        va, size = int(address, 16), int(length)
        if va < end or not 1 <= size <= 15 or va + size > 1 << 32:
            raise ValueError(f'invalid, overlapping or unsorted site at {va:#x}')
        if b'\tswitch\t' in line:
            if va not in switches:
                raise ValueError(f'{va:#x}: missing switch table')
            switch_count += 1
        starts.append(va)
        offsets.append(offset)
        offset += len(line)
        end = va + size

    @lru_cache(maxsize=1024)
    def lookup(va):
        i = bisect_left(starts, va)
        if i == len(starts) or starts[i] != va:
            return None
        stream.seek(offsets[i])
        fields = next(csv.reader([stream.readline().decode('utf-8')], delimiter='\t'))
        entry = dict(zip(FIELDS, fields, strict=True))
        if entry['kind'] == 'switch':
            entry['targets'] = switches[va].targets
        return entry

    if switch_count != len(switches):
        raise ValueError('unmatched switch table')
    for entry in switches.values():
        entry.validate(lookup)
    return lookup


def rows(path):
    with path.open(encoding='utf-8-sig', newline='') as stream:
        yield from csv.DictReader(stream, delimiter='\t')


def ranked(items, key):
    return [dict(rank=i, **row) for i, row in enumerate(sorted(items, key=key), 1)]


def checkpoints(path, lookup):
    seeds, sho = [], {}
    for row in rows(path):
        va = int(row['primary_va'], 16)
        if row['if_presented'] not in ('reached', 'gated', 'unsupported'):
            raise ValueError(f"unknown policy: {row['id']}")
        if row['id'] == 'crt.entry' and (row['image'] != 'sho' or va != ENTRY):
            raise ValueError('checkpoint contradicts PE entry')
        if row['image'] == 'sho':
            if va in sho:
                raise ValueError(f'duplicate sho checkpoint at {va:#x}')
            sho[va] = row
            row['site'] = lookup(va)
            row['mapping'] = 'listed' if row['site'] else 'unlisted'
        else:
            row['mapping'] = 'other-image'
        seeds.append(row)
    return seeds, sho


def script_seeds(path):
    # One seed per code record, not per source line or ambiguous scope name.
    records = {}
    for line, row in enumerate(rows(path), 2):
        script = row['script']
        offset = int(row['record_file_offset'], 16)
        scope = row['qualified_scope']
        phases = row['candidate_phases'].split(';')
        phase = min((p for p in phases if p[:2].isdigit()), default=None)
        if phase is None:
            phase = 'shared' if any(p.startswith('shared_') for p in phases) else 'alternative'
        key = script, offset
        if key not in records:
            records[key] = dict(script=script, record_file_offset=hex(offset),
                                qualified_scope=scope, review_phase=phase, evidence=[])
        record = records[key]
        if record['qualified_scope'] != scope or record['review_phase'] != phase:
            raise ValueError(f'inconsistent route record on line {line}')
        record['evidence'].append(dict(line=line, candidate_phases=phases,
                                       offset_target_pairs=row['offset_target_pairs'],
                                       review_context=row['review_context']))
    return ranked(records.values(), lambda r: (r['review_phase'] == 'alternative', r['review_phase']))


def parent_matches(lookup, site, stack, parents):
    if not stack or stack[-1] - 5 not in parents:
        return False
    pc = stack[-1] - 5
    outer = ANCESTRY.get(pc)
    if outer is not None and len(stack) != len(outer) + 1:
        return False
    if pc == 0x62212f:
        # This exact append path is a suffix: its caller can itself be nested.
        if len(stack) < 3:
            return False
        outer = ({0x6237e6: 0x6236e0}, {0x623572: 0x6234c0})
    target = site['owner']
    for resume, allowed in zip(reversed(stack), (parents, *reversed(outer or ()))):
        call = resume - 5
        if call not in allowed:
            return False
        caller = lookup(call)
        if (not caller or caller['kind'] != 'call' or int(caller['size']) != 5 or
                caller['owner'] != hex(allowed[call]) or caller['target'] != target):
            return False
        target = caller['owner']
    return True


def paired_caller(lookup, stack):
    # The authenticated image has only root+5 -> wrapper, wrapper+70 -> ctor.
    # A structural caller does not prove that the earlier allocation retired.
    if len(stack) < 2:
        return False
    root, wrapper = stack[-2] - 10, stack[-1] - 75
    for origin, call, target in ((root, root+5, wrapper), (wrapper, wrapper+70, 0x68b550)):
        edge = lookup(call)
        if (not edge or edge['kind'] != 'call' or edge['size'] != '5' or
                edge['owner'] != hex(origin) or edge['target'] != hex(target)):
            return False
    return True


def walk(lookup, policy, max_states, max_depth, *, root=ENTRY, paths=False):
    """BFS over (instruction start, pending resume VAs), never VA alone.

    Optional paths are predecessor labels, not traces or evidence of retirement.
    The first enqueued predecessor wins even if two paths reach the same cut.
    """
    if max_states < 1 or max_depth < 1:
        raise ValueError('search bounds must be positive')
    entry = lookup(root)
    if not entry or entry['owner'] != hex(root):
        raise ValueError('missing PE function entry')
    queue = deque([(root, (), 0)])
    seen = {(root, ()): None} if paths else {(root, ())}
    stops, cutoffs = {}, Counter()
    while queue:
        va, stack, steps = queue.popleft()
        site = lookup(va)
        kind = site['kind']
        resume = va + int(site['size'])
        target = int(site['target'], 16) if site['target'] else None
        checkpoint = policy.get(va)
        if checkpoint and root == ENTRY:
            checkpoint.setdefault('entry_walk_steps', steps)

        def stop(cause, destination=None):
            key = va, cause, destination
            if key not in stops:
                stops[key] = dict(site, cause=cause, steps=steps,
                                  destination=hex(destination) if destination is not None else None,
                                  checkpoint=checkpoint['id'] if checkpoint else None,
                                  pending_resumes=list(map(hex, stack)))
                if paths:
                    state = va, stack
                    path = []
                    while state is not None:
                        path.append(hex(state[0]))
                        state = seen[state]
                    path.reverse()
                    stops[key]['path'] = path

        def edge(address, context, transfer):
            dest = lookup(address)
            if dest is None:
                stop('unlisted-' + transfer, address)
            elif transfer == 'call' and dest['owner'] != hex(address):
                stop('not-function-entry', address)
            elif (transfer in ('branch', 'fallthrough') and dest['owner'] != site['owner']
                  and not (transfer == 'branch' and site['mnemonic'] == 'JMP' and dest['owner'] == hex(address))):
                stop('cross-owner-' + transfer, address)
            elif (address, context) not in seen:
                if len(context) > max_depth:
                    cutoffs['depth'] += 1
                elif len(seen) >= max_states:
                    cutoffs['states'] += 1
                else:
                    if paths:
                        seen[address, context] = va, stack
                    else:
                        seen.add((address, context))
                    queue.append((address, context, steps + 1))

        if checkpoint and checkpoint['if_presented'] != 'reached':
            stop('policy-' + checkpoint['if_presented'])
        elif kind == 'stop':
            stop('emitted-stop')
        elif kind == 'native' and site['mnemonic'] == 'RDTSC':
            # The normal thread profile advertises no timestamp counter.
            # A supported synthetic profile does not grant a startup clock.
            site = dict(site, reason='guest timestamp counter absent')
            stop('missing-cpu-feature')
        elif kind == 'initializer':
            if (va, target, resume) != (0x694d78, 0x695734, 0x694d7d):
                stop('unknown-table', target)
            else:
                edge(0x694ec8, stack + (resume,), 'call')
        elif kind == 'ret':
            if stack:
                # The first C callback can fail early or continue with the same
                # saved resume. The second returns through the outer caller.
                if va == 0x694fa9 and stack[-1] == 0x694d7d:
                    edge(0x6958aa, stack, 'call')
                edge(stack[-1], stack[:-1], 'resume')
        elif kind == 'service' and va == 0x68b5d2 and not paired_caller(lookup, stack):
            site = dict(site, reason='requires paired constructor callers and retired first scalar')
            stop('missing-parent' if len(stack) < 2 else 'wrong-parent')
        elif kind in ('service', 'bind', 'invoke') and va in PARENTS and not parent_matches(lookup, site, stack, PARENTS[va]):
            site = dict(site, reason='requires caller ' + ' or '.join(map(hex, PARENTS[va])))
            stop('missing-parent' if not stack else 'wrong-parent')
        elif kind in ('native', 'service', 'data', 'bind', 'invoke'):
            edge(resume, stack, 'fallthrough')
        elif kind == 'switch':
            # The separate JA already covers the default. No sequential edge
            # and no choice of a runtime index during this graph traversal.
            for address in site['targets']:
                edge(address, stack, 'branch')
        elif kind in ('call', 'branch') and target is None:
            stop('indirect-' + kind)
        elif kind == 'call':
            edge(target, stack + (resume,), 'call')
        elif kind == 'branch':
            mnemonic = site['mnemonic'].upper()
            if mnemonic in CONDITIONAL:
                edge(resume, stack, 'fallthrough')
                edge(target, stack, 'branch')
            elif mnemonic == 'JMP':
                edge(target, stack, 'branch')
            else:
                stop('unknown-branch-form')
        else:
            raise ValueError(f'unknown site kind at {va:#x}: {kind}')

    return dict(states=len(seen), max_states=max_states, max_depth=max_depth,
                truncated=bool(cutoffs), cut_edges=cutoffs,
                first_stops=ranked(stops.values(), lambda r: (r['steps'], int(r['va'], 16), r['cause'])))


def analyze(sites, checkpoints_path, route, *, max_states=50000, max_depth=32):
    tables = sites.with_name('switches.tsv')
    switches = switch_table.parse(tables.read_bytes()) if tables.is_file() else {}
    with sites.open('rb') as stream:
        lookup = index_sites(stream, switches)
        seeds, policy = checkpoints(checkpoints_path, lookup)
        frontier = walk(lookup, policy, max_states, max_depth)
        phases = []
        for label, va in PHASES:
            phase = {'name': label, 'entry': hex(va), 'review_only': True}
            site = lookup(va)
            if site and site['owner'] == hex(va):
                review = walk(lookup, policy, min(max_states, 2000), max_depth, root=va)
                phase.update(states=review['states'], truncated=review['truncated'],
                             first_stops=review['first_stops'][:8], stop_count=len(review['first_stops']))
            else:
                phase.update(unresolved=True)
            phases.append(phase)
    return dict(entry_va=hex(ENTRY), native_review=phases,
                scope='Static control-flow candidates only. Review seeds are independent; no runtime reachability or grants.',
                frontier=frontier,
                checkpoint_review=ranked(seeds, lambda r: r['phase'] != 'startup'),
                script_review=script_seeds(route))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('sites', type=Path)
    parser.add_argument('checkpoints', type=Path)
    parser.add_argument('route', type=Path)
    parser.add_argument('--max-states', type=int, default=50000)
    parser.add_argument('--max-depth', type=int, default=32)
    args = parser.parse_args()
    print(json.dumps(analyze(args.sites, args.checkpoints, args.route,
                             max_states=args.max_states, max_depth=args.max_depth), indent=2))
