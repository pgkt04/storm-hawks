"""Pinned W6 census. Read only the export, static PE bytes and source helpers."""
import csv
import gzip
import json
from collections import Counter, deque
from dataclasses import dataclass
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from std_calls import (BASE, CTOR_REASON, NAMES, Refuse, View, bindings, gen, require, transfer)

W6 = Path('runs/sho-init-913311e')
IMAGE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
LISTING = W6 / 'export/indexed/sho.text.jsonl.gz'
SITES = W6 / 'generated/sites.tsv'
FUNCTIONS = W6 / 'export/functions.tsv'
STARTUP = W6 / 'checks/startup.json'
PINS = {
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    LISTING: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    FUNCTIONS: 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3',
    SITES: 'be33506f6d394e3ffdaecf958d3ffe174bc66e99c4ae833b3432c3c345191c20',
    STARTUP: '5edda2562e2d95b6ba204f3ef331129fd85e5a2303cfc13c3717dd091aef4a0c',
}
BY_REASON = {'import:' + name: key for key, name in NAMES.items()}


@dataclass(frozen=True, slots=True)
class Site:
    pc: int
    width: int
    ops: int
    owner: int
    form: str
    kind: str
    target: int
    reason: str

    @classmethod
    def parse(cls, line):
        va, width, ops, owner, form, kind, target, reason = line.decode('ascii').rstrip('\r\n').split('\t')
        return cls(int(va, 16), int(width), int(ops), int(owner or '0', 16), form, kind, int(target or '0', 16), reason)


def select(roots, resumes):
    # Keep all selected symbols, actual WinMain incoming edges, and calls/returns
    # in the stop owners, their direct callees, and the latter's direct callees
    # constructing a narrow string. Include even stopped target edges.
    targets, direct, selected = set(), set(), {}
    with SITES.open('rb') as f:
        require(next(f).decode().strip() == gen.SITES.strip(), 'sites-schema')
        for line in f:
            target = line.rsplit(b'\t', 2)[1]
            if target:
                targets.add(int(target, 16))
            if b'\tCALL\t' not in line and b'\tRET\t' not in line:
                continue
            s = Site.parse(line)
            if s.reason in BY_REASON or s.owner in roots or s.pc + s.width in resumes:
                require(s.pc not in selected, 'duplicate-site')
                selected[s.pc] = s
            if s.owner in roots and s.kind == 'call':
                direct.add(s.target)
    def include(owners):
        with SITES.open('rb') as f:
            for line in f:
                if b'\tCALL\t' not in line and b'\tRET\t' not in line:
                    continue
                if int(line.split(b'\t', 4)[3] or b'0', 16) in owners:
                    s = Site.parse(line)
                    selected[s.pc] = s
    if direct:
        include(direct)
    nested = {s.target for s in selected.values() if s.owner in direct and s.kind == 'call'}
    nested.intersection_update(s.owner for s in selected.values() if s.reason == CTOR_REASON)
    if nested - direct - roots:
        include(nested - direct - roots)
    return selected, targets, roots | direct | nested


def ranked(counter):
    return [{'count': v, 'name': k} for k, v in sorted(counter.items(), key=lambda x: (-x[1], x[0]))]


def indexed(selected):
    """Six preceding rows + one lookahead. No decoding of unlisted bytes."""
    before = deque(maxlen=6)
    with gzip.open(LISTING, 'rb') as f:
        prev, pending = 0, None
        for line in f:
            pc = int(line[1:line.index(b',')])
            require(pc > prev, 'listing-order')
            prev = pc
            if pending:
                s, raw = pending
                if s.owner and (s.kind in ('call', 'service') or s.reason in BY_REASON):
                    require(pc == s.pc + s.width, 'missing-call-resume')
                yield s, json.loads(raw), before, line
                before.append(raw)
                pending = None
            if pc in selected:
                pending = selected[pc], line
            else:
                before.append(line)
        require(not pending, 'missing-final-resume')


def reference_window(key, row, previous, following):
    count = 4 if key == 'eq_ref' else 6
    return [json.loads(line) for line in list(previous)[-count:]] + [row, json.loads(following)]


def checked_edge(view, site, row):
    pc, n = row[:2]
    require(site.owner and site.owner not in view.layout.thunks and
            view.layout.owner(pc+n-1) == site.owner, 'edge-owner')
    _, edge = transfer(*row, site.owner, view.image)
    if edge:
        require(edge == (pc, site.target, pc+n) and site.target not in view.layout.thunks
                and view.layout.owner(site.target) == site.target and view.layout.owner(pc+n) == site.owner,
                'not-a-direct-owner-edge')
        return {'target': hex(site.target), 'resume': hex(pc+n)}
    return {'ret_pop': int.from_bytes(view.raw(row)[1:], 'little')}


def first_boundaries(setups):
    """Weaker necessary test, independent of closed()'s exact nine-row language.

    Even allowing arbitrary native instructions, the next non-native row must
    be the destructor for an uninterrupted local pair. A diagnostic only: an
    intervening native instruction can itself read or leak the object.
    """
    keys = {hex(pc).encode('ascii') for pc in setups}
    counts, pending = Counter(), None
    with SITES.open('rb') as f:
        for line in f:
            if pending is None and line.partition(b'\t')[0] not in keys:
                continue
            s = Site.parse(line)
            if pending is not None:
                if (s.owner, s.pc) != pending:
                    counts['gap-or-owner-change'] += 1
                elif s.kind == 'native':
                    pending = (s.owner, s.pc+s.width)
                    continue
                else:
                    label = s.kind
                    if s.kind == 'stop':
                        label += ':' + BY_REASON.get(s.reason, s.reason.partition(':')[0])
                    counts[label] += 1
                pending = None
            if s.pc in setups:
                pending = (s.owner, s.pc+s.width)
    require(pending is None and sum(counts.values()) == len(setups), 'incomplete-boundary-census')
    return dict(counts)


def audit():
    for file, expected in PINS.items():
        require(gen.hash_file(file) == expected, 'changed:' + str(file))
    pe = gen.Image(IMAGE.read_bytes())
    require(pe.base == BASE and pe.offset(gen.integer.TEXT[0] - BASE,
            gen.integer.TEXT[1] - gen.integer.TEXT[0]) == gen.integer.TEXT[0] - BASE, 'non-flat-text')
    slots = bindings(pe, pe.imports() + pe.delay_imports())
    with FUNCTIONS.open(encoding='ascii') as f:
        layout = gen.Layout(csv.DictReader(f, delimiter='\t'))
    win, = (item for item in json.loads(STARTUP.read_bytes())['native_review'] if item['name'] == 'winmain')
    require(win['review_only'] and not win['truncated'], 'untrusted-winmain-review')
    stops = [s for s in win['first_stops'] if s['reason'] == CTOR_REASON]
    roots = {int(s['owner'], 16) for s in stops}
    resumes = {int(r, 16) for s in stops for r in s['pending_resumes']}
    selected, targets, owners = select(roots, resumes)
    view = View(pe, pe.data, layout, slots, targets)
    # A complete owner matching the language must have its ctor as row 4.
    # Save only such owners, and feed the entire interval to closed().
    short = {}
    focused, setups, resumed = {}, {}, {}
    seen, symbols, refused, setup_refused = set(), Counter(), Counter(), Counter()
    references = []
    for site, row, previous, following in indexed(selected):
        pc, width, form, ops = row
        require((pc, width, form, len(ops), layout.owner(pc)) ==
                (site.pc, site.width, site.form, site.ops, site.owner), 'index-site-disagreement')
        seen.add(pc)
        focus = site.owner in owners or pc+width in resumes
        proof = {'pc': hex(pc), 'owner': hex(site.owner), 'bytes': view.raw(row).hex()}
        if site.reason in BY_REASON:
            key = BY_REASON[site.reason]
            try:
                require(site.kind == 'stop' and not site.target, 'not-iat-stop')
                require(view.identity(row) == key, 'site-import-disagreement')
            except Refuse as error:
                refused[key + ':' + str(error)] += 1
                require(not focus, 'unverified-focused-call')
                continue
            symbols[key] += 1
            proof.update(identity=key, resume=hex(pc+width))
            if key == 'ctor_z':
                prior = [json.loads(line) for line in list(previous)[-4:]]
                prefix = prior[-4:] if prior and prior[-1][2] == 'PUSH' else prior[-2:]
                try:
                    setup = view.setup(prefix + [row])
                except Refuse as error:
                    setup_refused[str(error)] += 1
                else:
                    setups[pc] = setup
                    proof['input_only'] = setup
                    if len(prior) >= 3 and prior[-3][0] == site.owner:
                        short[site.owner] = []
            elif key in ('eq_ref', 'plus_z'):
                try:
                    use = view.reference_use(reference_window(key, row, previous, following))
                except Refuse as error:
                    proof['no_ctor_eax_proof'] = str(error)
                else:
                    references.append(use)
        elif focus and site.kind == 'service' and int.from_bytes(view.raw(row)[2:], 'little') in slots:
            proof.update(existing_w6_service=view.identity(row), resume=hex(pc+width))
        elif focus and site.kind in ('call', 'ret'):
            proof.update(checked_edge(view, site, row))
            if pc + width in resumes:
                resumed[pc + width] = (site.owner, site.target)
        elif focus:
            proof['not_admitted'] = site.reason or site.kind
        if focus:
            focused[pc] = proof
    require(len(seen) == len(selected), 'missing-listing-row')
    closed = []
    if short:
        with gzip.open(LISTING, 'rb') as f:
            for line in f:
                va = int(line[1:line.index(b',')])
                owner = layout.owner(va)
                if owner in short:
                    short[owner].append(json.loads(line))
        for rows in short.values():
            try:
                closed.append(view.closed(rows))
            except Refuse:
                continue
    accepted = {item['ctor'] for item in closed}
    frontier = []
    for stop in stops:
        owner = int(win['entry'], 16)
        for resume in stop['pending_resumes']:
            caller, target = resumed[int(resume, 16)]
            require(owner == caller, 'pending-resume-owner')
            owner = target
        pc = int(stop['va'], 16)
        require(owner == int(stop['owner'], 16) and focused[pc].get('identity') == 'ctor_z', 'frontier-owner')
        frontier.append(dict(rank=stop['rank'], steps=stop['steps'], **focused[pc],
                             closed=stop['va'] in accepted, pending_resumes=stop['pending_resumes']))
    require(sum(setup_refused.values()) + len(setups) == symbols['ctor_z'], 'prefix-partition')
    return {
        'scope': 'static-review-only: no service, execution, permission, or path feasibility',
        'pins': {p.as_posix(): digest for p, digest in PINS.items()},
        'slot_identity_only': {hex(slot): {'name': NAMES[key], 'id': key} for slot, key in sorted(slots.items())},
        'winmain_bounded_inputs': frontier,
        'winmain_closed_count': sum(item['closed'] for item in frontier),
        'all_closed_count': len(closed), 'closed': closed,
        'ranked_closed_uses': ranked(Counter(item['form'] for item in closed)),
        'ctor_eax_reference_evidence_not_admitted': references,
        'ranked_input_setups_only': ranked(Counter(s['form'] for s in setups.values())),
        'ranked_input_lengths_only': ranked(Counter(str(s['length']) for s in setups.values())),
        'rejected_input_setups': dict(setup_refused),
        'first_non_native_after_bounded_input_only': first_boundaries(setups),
        'verified_identity_only': dict(symbols), 'rejected_identity': dict(refused),
        'direct_and_boundary_evidence': list(focused.values()),
    }


if __name__ == '__main__':
    print(json.dumps(audit(), indent=2))
