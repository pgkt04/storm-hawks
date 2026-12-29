"""Rank static startup frontiers. No execution, TSV edits or import dispatch.

The W4 TSV has names, not slots. Its companion ImportReview/sites.tsv is an
independently checked allowlist of exact PCs, names, slots, encodings and
continuations. Both inputs are pinned; declarations only narrow that list.
Each --local is PC:service:IAT (addresses in hex). No wildcard or default.
"""

import argparse
from collections import Counter, deque
import csv
from functools import lru_cache
import hashlib
import io
import json
import mmap
from pathlib import Path

ENTRY = 0x694faa
W4_SHA = '3375bac60374303ab4e0233cf62c4cd7ffc8e76a4c986cc0448fe5e5ad688ff4'
REVIEW_SHA = '44dcce4ba3dd0fbd4ec30f625a6a3e82e191e065949d29f5301a710c0cd09599'
FIELDS = 'va size ops owner mnemonic kind target reason'.split()
SUFFIX = 'O NO C NC Z NZ BE A S NS P NP L GE LE G'.split()
CONDITIONAL = {'J' + s for s in SUFFIX}
NATIVE = set('''MOV PUSH POP LEA MOVZX MOVSX ADD SUB CMP TEST INC DEC NEG NOT AND OR XOR
                IMUL SHL SHR SAR NOP CDQ CWDE LEAVE'''.split()) | {'SET' + s for s in SUFFIX}
# The SEH helpers copy the saved return PC to a different ESP. Matching only
# the resume address (as in a structural TSV walk) cannot satisfy CallPolicy.
RELOCATED_RETURNS = frozenset({0x6955c0, 0x6955d4})


def sparse_sites(data):
    """Look up exact starts in a sorted W4 bytes/mmap without indexing 1.4M rows."""
    start = data.find(b'\n') + 1
    if data[:start].decode('ascii').split() != FIELDS:
        raise ValueError('wrong sites.tsv header')

    @lru_cache(maxsize=1024)
    def lookup(pc):
        lo, hi = start, len(data)
        while lo < hi:
            pos = max(lo, data.rfind(b'\n', lo, (lo + hi) // 2) + 1)
            va = int(data[pos:data.find(b'\t', pos)], 16)
            if pc < va:
                hi = pos
                continue
            end = data.find(b'\n', pos)
            if end == -1:
                end = len(data)
            if va == pc:
                fields = data[pos:end].decode('ascii').rstrip('\r').split('\t')
                return dict(zip(FIELDS, fields, strict=True))
            lo = end + 1
        return None

    return lookup


def reviewed(data):
    """Only the exact PE/W2/W3/W4 join from ImportReview is evidence."""
    if hashlib.sha256(data).hexdigest() != REVIEW_SHA:
        raise ValueError('unrecognized ImportReview evidence; no declarations accepted')
    rows = csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')
    return {int(r['pc'], 16): r for r in rows if r['eligibility'] == 'exact_same_owner'}


def declarations(items):
    result = {}
    for item in items:
        address, service, *slot = item.split(':')
        pc = int(address, 16)
        if len(slot) > 1 or pc in result:
            raise ValueError(f'ambiguous declaration: {item}')
        result[pc] = (service, int(slot[0], 16) if slot and slot[0] else None)
    return result


def import_blocker(row, exact, proposed):
    """None means a *hypothetical* fallthrough, not service success."""
    if (row['mnemonic'], row['size'], row['ops'], row['target']) != ('CALL', '6', '4', ''):
        return 'not-direct-iat-call'
    if exact is None:
        return 'unknown-external'
    if (row['va'] != exact['pc'] or row['owner'] != exact['owner']
            or row['reason'] != 'import:' + exact['import']
            or exact['resume'] != hex(int(row['va'], 16) + 6)
            or exact['resume_owner'] != row['owner']):
        return 'site-mismatch'
    if proposed is None:
        return 'undeclared-service'
    tag, slot = proposed
    if tag != exact['service']:
        return 'service-tag-mismatch'
    if slot is None or not exact.get('slot'):
        return 'missing-iat'
    if hex(slot) != exact['slot']:
        return 'iat-mismatch'
    return None


def frontier(lookup, evidence, declared, *, root=ENTRY, max_states=50000, max_depth=32,
             displaced=RELOCATED_RETURNS):
    """BFS on (PC, pending resume stack); lookup is also compatible with startup.index_sites."""
    if max_states < 1 or max_depth < 1:
        raise ValueError('positive search bounds required')
    queue = deque([(root, (), 0)])
    seen = {(root, ())}
    stops, assumed, cuts = {}, {}, Counter()
    while queue:
        pc, stack, steps = queue.popleft()
        row = lookup(pc)

        def stop(cause, dest=None):
            key = pc, cause, dest
            if key not in stops:
                stops[key] = dict(row or {'va': hex(pc)}, cause=cause, steps=steps,
                                  destination=None if dest is None else hex(dest),
                                  pending_resumes=list(map(hex, stack)))

        def edge(va, pending, transfer):
            dest = lookup(va)
            if not dest:
                stop('unlisted-' + transfer, va)
            elif transfer == 'call' and dest['owner'] != hex(va):
                stop('not-function-entry', va)
            elif (transfer not in ('call', 'return') and dest['owner'] != row['owner']
                  and not (transfer == 'jump' and dest['owner'] == hex(va))):
                stop('cross-owner-' + transfer, va)
            elif (va, pending) not in seen:
                if len(pending) > max_depth:
                    cuts['depth'] += 1
                elif len(seen) >= max_states:
                    cuts['states'] += 1
                else:
                    seen.add((va, pending))
                    queue.append((va, pending, steps + 1))

        if not row or not row['owner'] or (pc == root and row['owner'] != hex(root)):
            stop('unlisted-or-unowned')
            continue
        kind, form = row['kind'], row['mnemonic']
        resume = pc + int(row['size'])
        if kind == 'stop':
            if not row['reason'].startswith('import:'):
                stop('emitted-stop')
                continue
            exact = evidence.get(pc)
            blocker = import_blocker(row, exact, declared.get(pc))
            if blocker:
                stop(blocker)
            elif not lookup(resume) or lookup(resume)['owner'] != row['owner']:
                stop('invalid-service-resume', resume)
            else:
                if pc not in assumed:
                    assumed[pc] = dict(va=hex(pc), service=exact['service'], iat=exact['slot'],
                                       name=exact['import'], resume=hex(resume), steps=steps)
                edge(resume, stack, 'service')
        elif row['reason'] or pc in declared:
            stop('unexpected-tag')
        elif kind == 'native' and form in NATIVE and not row['target']:
            edge(resume, stack, 'fallthrough')
        elif kind == 'ret' and form == 'RET' and not row['target']:
            if pc in displaced:
                stop('relocated-return-slot')
            elif not stack:
                stop('unmatched-return')
            else:
                edge(stack[-1], stack[:-1], 'return')
        elif kind in ('call', 'branch'):
            if not row['target']:
                stop('indirect-' + kind)
                continue
            try:
                target = int(row['target'], 16)
            except ValueError:
                stop('invalid-target')
                continue
            if kind == 'call' and form == 'CALL' and row['size'] == '5' and row['ops'] == '3':
                if not lookup(resume) or lookup(resume)['owner'] != row['owner']:
                    stop('invalid-call-resume', resume)
                else:
                    edge(target, stack + (resume,), 'call')
            elif kind == 'branch' and form in CONDITIONAL:
                edge(resume, stack, 'fallthrough')
                edge(target, stack, 'branch')
            elif kind == 'branch' and form == 'JMP':
                edge(target, stack, 'jump')
            else:
                stop('unknown-form-or-tag')
        else:
            stop('unknown-form-or-tag')

    return dict(entry=hex(root), states=len(seen), truncated=bool(cuts), cut_edges=cuts,
                assumed_returns=list(assumed.values()),
                unused_declarations=list(map(hex, sorted(declared.keys() - assumed.keys()))),
                unresolved=sorted(stops.values(), key=lambda r: (r['steps'], int(r['va'], 16), r['cause'])))


def analyze(sites, ledger, declared, **bounds):
    evidence = reviewed(ledger.read_bytes())
    with sites.open('rb') as src, mmap.mmap(src.fileno(), 0, access=mmap.ACCESS_READ) as data:
        if hashlib.sha256(data).hexdigest() != W4_SHA:
            raise ValueError('W4 site identity mismatch; no declarations accepted')
        lookup = sparse_sites(data)
        strict = frontier(lookup, evidence, declared, **bounds)
        # Keep optimistic W4 shape separate. Never remove a blocker from the strict report.
        shape = frontier(lookup, evidence, declared, displaced=(), **bounds) if any(
            s['cause'] == 'relocated-return-slot' for s in strict['unresolved']) else strict
    return dict(scope='Static alternatives only; no values, faults, exception dispatch or service effects.',
                sites_sha256=W4_SHA, ledger_sha256=REVIEW_SHA, frontier=strict,
                structural_only_ignoring_slot_equality=shape)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('sites', type=Path)
    parser.add_argument('ledger', type=Path)
    parser.add_argument('--local', action='append', default=[], metavar='PC:SERVICE:IAT')
    parser.add_argument('--max-states', type=int, default=50000)
    parser.add_argument('--max-depth', type=int, default=32)
    args = parser.parse_args()
    try:
        report = analyze(args.sites, args.ledger, declarations(args.local),
                         max_states=args.max_states, max_depth=args.max_depth)
    except (OSError, ValueError) as error:
        parser.error(str(error))
    print(json.dumps(report, indent=2))
