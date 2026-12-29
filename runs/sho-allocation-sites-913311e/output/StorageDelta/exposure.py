"""Static least fixed points on emitted ledger labels. No IR, values, machine or execution.

CALL contributes a callee contact; it can contribute a continuation only if the callee
has a matched structural RET derivation. A conditional contributes both literal arms.
A stopped call's target column is never an outgoing edge. Constructor records and
guard owners are separate review seeds, never targets invented at the dispatch gate.
"""
from array import array
from collections import Counter, defaultdict, deque
from dataclasses import dataclass
from hashlib import sha256


@dataclass(slots=True)
class Event:
    pc: int
    owner: int
    kind: str
    target: int
    resume: int
    label: str
    guard: bool
    unconditional: bool


class Skeleton:
    def __init__(self, lo, hi, marks, protected, selected, watch=()):
        self.lo = lo
        self.index = array('i', [-1]) * (hi - lo)
        self.events = []
        self.pending = []
        self.previous = (0, 0)
        self.marks = marks
        self.protected = protected
        self.selected = selected
        self.watch = set(watch) | set(selected)

    def add(self, pc, size, owner, form, kind, target, reason):
        if self.previous != (pc, owner):
            self.pending.clear()  # no invented fallthrough across a gap/owner
        self.previous = pc + size, owner
        if not owner:
            return
        self.pending.append(pc)
        if kind == 'native' and pc not in self.marks:
            return
        if kind == 'branch' and not target:
            raise ValueError(f'branch without a literal target at {pc:#x}')
        label = self.marks.get(pc, reason or kind)
        if kind == 'stop' and not reason:
            raise ValueError(f'unlabeled stop at {pc:#x}')
        i = len(self.events)
        self.events.append(Event(pc, owner, kind, target, pc + size, label,
                                 pc in self.protected or kind in ('bind', 'invoke'), form == 'JMP'))
        for start in self.pending:
            self.index[start-self.lo] = i
        self.pending.clear()

    def at(self, pc):
        return self.index[pc-self.lo] if self.lo <= pc < self.lo+len(self.index) else -1

    def edges(self, projection, cut_guards):
        """No edge to an import/initializer callback, register target, orphan or unlisted VA."""
        n = len(self.events)
        a, b = array('i', [-1])*n, array('i', [-1])*n
        calls, rets = bytearray(n), bytearray(n)
        for i, ev in enumerate(self.events):
            kind = ev.kind
            if (kind == 'stop' and not (projection and ev.pc in self.selected)) or kind == 'initializer':
                continue
            if cut_guards and ev.guard:
                continue
            if kind == 'ret':
                rets[i] = 1
                continue
            cont = self.at(ev.resume)
            if cont >= 0 and self.events[cont].owner != ev.owner:
                cont = -1
            if kind in ('call', 'branch'):
                dest = self.at(ev.target)
                if dest >= 0 and self.events[dest].owner != ev.owner:
                    if self.events[dest].owner != ev.target or (kind == 'branch' and not ev.unconditional):
                        raise ValueError(f'unexpected inter-owner transfer at {ev.pc:#x}')
                a[i] = dest
                if not ev.unconditional:
                    b[i] = cont
                calls[i] = kind == 'call'
            else:
                a[i] = cont
        return a, b, calls, rets

    def owner_scope(self, seeds):
        # Stop targets and ordinary CALL resumes are NOT new owner references.
        arcs = defaultdict(set)
        for ev in self.events:
            if ev.kind not in ('call','branch') or not ev.target:
                continue
            dest = self.at(ev.target)
            if dest >= 0:
                owner = self.events[dest].owner
                if owner != ev.owner:
                    arcs[ev.owner].add(owner)
        mask = defaultdict(int)
        for i, (pc, _) in enumerate(seeds):
            at = self.at(pc)
            if at < 0:
                raise ValueError(f'missing review seed {pc:#x}')
            mask[self.events[at].owner] |= 1 << i
        q = deque(mask); pending = set(q)
        while q:
            src = q.popleft(); pending.remove(src)
            for dst in arcs.get(src, ()):
                union = mask[dst] | mask[src]
                if union != mask[dst]:
                    mask[dst] = union
                    if dst not in pending:
                        pending.add(dst); q.append(dst)
        return mask


def may_return(a, b, calls, rets):
    # Hyperedges: call = AND(target, own resume); branch = OR. Cycles require a base RET.
    rev = defaultdict(list)
    for i, x in enumerate(a):
        if x >= 0:
            rev[x].append(i)
        if b[i] >= 0 and b[i] != x:
            rev[b[i]].append(i)
    result = rets.copy(); q = deque(i for i in range(len(a)) if rets[i])
    while q:
        for i in rev.get(q.popleft(), ()):
            if result[i] or (calls[i] and not (a[i] >= 0 and b[i] >= 0 and result[a[i]] and result[b[i]])):
                continue
            result[i] = 1; q.append(i)
    return result


def contacts(graph, seeds, project, cut):
    a, b, calls, rets = graph.edges(project, cut)
    returns = may_return(a, b, calls, rets)
    masks = [0]*len(a)
    for i, (pc, _) in enumerate(seeds):
        idx = graph.at(pc)
        if idx < 0:
            raise ValueError(f'seed has no listed owned event: {pc:#x}')
        masks[idx] |= 1 << i
    q = deque(i for i, m in enumerate(masks) if m); queued = bytearray(len(a))
    for i in q:
        queued[i] = 1
    while q:
        i = q.popleft(); queued[i] = 0; x, y = a[i], b[i]; bits = masks[i]
        # Always enter an ordinary direct callee. Never join returns to other call sites.
        if calls[i] and (x < 0 or not returns[x]):
            y = -1
        for d in (x, y):
            if d < 0:
                continue
            union = masks[d] | bits
            if union != masks[d]:
                masks[d] = union
                if not queued[d]:
                    queued[d] = 1; q.append(d)
    returned = sum(1 << i for i, (pc, _) in enumerate(seeds) if returns[graph.at(pc)])
    return masks, returned


def bit_indices(n):
    while n:
        k = n & -n; yield k.bit_length()-1; n ^= k


def intervals(values):
    out = []
    for x in sorted(values):
        if out and out[-1][-1]+1 == x:
            out[-1][-1] = x
        else:
            out.append([x, x])
    return ','.join(str(l) if l == r else f'{l}-{r}' for l,r in out)


def closure_report(g, seeds):
    # Indices refer to this exact independent seed table, not paths or activation order.
    labels = [f'{pc:#x}\t{role}' for pc, role in seeds]
    result = {'seeds': labels, 'lexical_owner_may_reference': {}, 'profiles': {}}
    seen = g.owner_scope(seeds)
    for pc in sorted(g.watch):
        index = g.at(pc)
        if index < 0 or g.events[index].pc != pc:
            raise ValueError(f'watch site absent from graph: {pc:#x}')
        owner = g.events[index].owner
        result['lexical_owner_may_reference'][hex(pc)] = intervals(bit_indices(seen[owner]))
    for cut in (True, False):
        old, before_ret = contacts(g, seeds, False, cut)
        new, after_ret = contacts(g, seeds, True, cut) if g.selected else (old, before_ret)
        if before_ret & ~after_ret:
            raise ValueError('a projected structural return disappeared')
        additions, effects = {}, {}
        oldh, newh = sha256(), sha256(); totals = Counter(); newly = Counter()
        for i, ev in enumerate(g.events):
            if old[i] & ~new[i]:
                raise ValueError(f'a structural contact disappeared at {ev.pc:#x}')
            observable = ev.kind in ('stop','service','bind','invoke','data','initializer') or ev.pc in g.marks
            if not observable:
                continue
            changed = ev.pc in g.selected
            key = f'{ev.pc:#x}/{ev.kind}/{ev.label}'
            newkey = f'{ev.pc:#x}/service/allocate_new' if changed else key
            if old[i]:
                oldh.update(f'{key}\t{old[i]:x}\n'.encode('ascii')); totals['before_root_site_pairs'] += old[i].bit_count()
            if new[i]:
                newh.update(f'{newkey}\t{new[i]:x}\n'.encode('ascii')); totals['projected_root_site_pairs'] += new[i].bit_count()
            delta = new[i] & ~old[i]
            if changed:
                effects[hex(ev.pc)] = {'before_at_stop': intervals(bit_indices(old[i])),
                                       'projected_at_service': intervals(bit_indices(new[i]))}
            if delta:
                additions[newkey] = intervals(bit_indices(delta)); newly[ev.kind if not changed else 'service'] += delta.bit_count()
        result['profiles']['guard_contacts_terminal' if cut else 'guard_continuations_structural_only'] = {
            'before_contact_sha256': oldh.hexdigest(), 'projected_contact_sha256': newh.hexdigest(),
            'before_structural_return': intervals(bit_indices(before_ret)),
            'new_structural_return': intervals(bit_indices(after_ret & ~before_ret)),
            'new_contacts': additions, 'new_contact_pairs': dict(newly), 'approved_contacts': effects,
            'baseline_watched_contacts': {hex(pc): intervals(bit_indices(old[g.at(pc)])) for pc in sorted(g.watch)}, **totals}
    return result
