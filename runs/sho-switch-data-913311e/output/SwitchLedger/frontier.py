"""Static reachability classifier for the C++ initializer table over a generated site ledger.

Reads the generated ledger, any separately pinned switches.tsv, and the pinned PE as inert bytes. Nothing is executed or
emulated, no register or memory value is assumed, and no result authorizes a callback: the table
dispatch itself stays an offline-policy stop.

A path is 'clean' when no site on it is a generated stop or a dispatcher rejection. Paths are control-flow
over-approximations, so 'blocked' holds for every path, while a clean path may still be infeasible or fault.
"""
import argparse
import csv
import hashlib
import heapq
import io
import json
import struct
import sys
from collections import Counter, defaultdict, deque
from pathlib import Path

IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
BASE = 0x400000
TABLE = (0x8a4a48, 0x8a68d0)
COUNTS = (1954, 1301)
DISPATCH = 0x694da1
# Explicit refusal sites; neither the C++ table call nor the protected window procedure gains an edge.
SWITCH_HOLDS = frozenset((DISPATCH, 0x4012e2))
HEADER = ['va', 'size', 'ops', 'owner', 'mnemonic', 'kind', 'target', 'reason']
FALL = {'native', 'service', 'data', 'bind', 'invoke'}
KINDS = FALL | {'call', 'branch', 'ret', 'stop', 'initializer', 'switch'}
SWITCH_HEADER = 'pc\towner\tcmp\tja\tdefault\treg\ttable\ttargets'
# Documented as never returning to the call. Anything else is assumed able to return.
NORETURN = {'_CxxThrowException', 'abort', 'exit', '_exit', '_invoke_watson', '_amsg_exit', 'longjmp',
            '_endthread', '_endthreadex', '?terminate@@YAXXZ', 'ExitProcess', 'ExitThread',
            '?_Xlen@_String_base@std@@SAXXZ', '?_Xran@_String_base@std@@SAXXZ'}
TRAPS = {'INT3', 'HLT', 'UD2'}
EXIT = -1
RANK = {'never-return': 0, 'optional': 1, 'required': 2}
# certain: the only first stop on any path. unless-error: other first stops lie only on never-returning paths.
CLASSES = ('closed', 'open-path', 'blocked-certain', 'blocked-unless-error', 'blocked-after-optional',
           'blocked-alternatives', 'never-returns')
COLUMNS = ['slot_index', 'slot_va', 'root', 'class', 'first_effect', 'family', 'first_site', 'first_mnemonic',
           'first_owner', 'call_path', 'depth', 'earlier_optional', 'earlier_never_return', 'required_sites',
           'required_families', 'sufficient_families', 'clean_functions', 'services', 'candidates']


class Bad(ValueError):
    pass


def need(ok, why):
    if not ok:
        raise Bad(why)


def family(effect):
    kind, _, name = effect.partition(':')
    if kind in ('import', 'import-value', 'import-noreturn'):
        module, _, symbol = name.partition('!')
        if 'basic_string' in symbol and 'stream' not in symbol:
            return kind + ':msvcp-string'
        if module.upper().startswith('MSVCP'):
            return kind + ':msvcp-other'
        return kind + ':' + name
    if kind == 'instruction' or kind == 'x87':
        form = name.split('.')[0]
        if kind == 'x87' or form.startswith('F'):
            return 'x87'
        if form.endswith(('SS', 'PS', 'SD', 'PD', 'SS2SI', 'SD2SI', 'SI2SS', 'SI2SD')) and form != 'MOVSD':
            return 'sse'
    return effect


def switch_rows(raw):
    """Canonical, ordered sidecar; repeated targets within one table are significant."""
    def word(text):
        need(3 <= len(text) <= 10 and text.startswith('0x') and all(c in '0123456789abcdef' for c in text[2:]),
             'invalid switch dword')
        value = int(text, 16)
        need(hex(value) == text, 'noncanonical switch dword')
        return value

    need(raw.endswith(b'\n') and b'\r' not in raw, 'switches.tsv must be LF terminated')
    header, *lines = raw[:-1].decode('ascii').split('\n')
    need(header == SWITCH_HEADER, 'switches.tsv header')
    need(lines, 'empty switches.tsv: no published switch rows')
    out, previous = {}, -1
    for line in lines:
        fields = line.split('\t')
        need(len(fields) == 8, 'switch row width')
        pc, owner, cmp_va, ja, default, reg, table = map(word, fields[:7])
        targets = tuple(map(word, fields[7].split(',')))
        need(pc > previous and owner != 0, 'duplicate/unordered switch or missing owner')
        need(pc not in SWITCH_HOLDS, f'{pc:#x}: protected site cannot be a switch')
        need(reg in (0, 4, 8, 12, 20, 24, 28) and not table % 4 and 2 <= len(targets) <= 128,
             f'{pc:#x}: switch register, alignment or count')
        out[pc] = owner, cmp_va, ja, default, reg, table, targets
        previous = pc
    return out


class Ledger:
    """Exact site rows. Owners are entry addresses; '' is orphan code that the dispatcher never enters."""
    def __init__(self, rows, entries, *, switches=None, nonthunks=(), pe=None):
        switches = switches or {}
        self.switches = {}
        switch_ops = {va: ops for pc, spec in switches.items() for va, ops in ((spec[1], '10'), (spec[2], '3'), (pc, '4'))}
        interiors = {v for pc, spec in switches.items() for v in (spec[2], pc)}  # targets here bypass all/part of guard
        self.entries = frozenset(entries)
        self.at = {}
        self.bodies = defaultdict(list)
        end = 0
        for row in rows:
            need(len(row) == 8, 'site row width')
            va, size, kind = int(row[0], 16), int(row[1]), row[5]
            need(va >= end and 1 <= size <= 15, f'overlapping or unordered site {va:#x}')
            need(kind in KINDS, f'unknown site kind {kind!r} at {va:#x}')
            if kind == 'switch':
                need(va in switches and not row[6] and not row[7], f'{va:#x}: unattested switch or stray fields')
            need((kind == 'stop') == bool(row[7]), f'stop reason mismatch at {va:#x}')
            end = va + size
            owner = int(row[3], 16) if row[3] else 0
            target = int(row[6], 16) if row[6] else None
            if switches:
                if va in switch_ops:
                    need(row[0] == hex(va) and row[1] == str(size) and row[2] == switch_ops[va] and
                         row[3] == hex(owner) and row[6] == ('' if target is None else hex(target)),
                         f'{va:#x}: noncanonical switch trio row')
                if target in interiors and (row[4] == 'CALL' or row[4].startswith(('J', 'LOOP'))):
                    raise Bad(f'{va:#x}: alternate edge into switch guard at {target:#x}')
            need(kind not in ('call', 'initializer') or target in self.entries, f'call target is not an entry at {va:#x}')
            need(owner == 0 or owner in self.entries, f'unknown owner at {va:#x}')
            self.at[va] = (size, owner, row[4], kind, target, row[7])
            if owner:
                self.bodies[owner].append(va)
        for entry in self.entries:
            need(self.at.get(entry, (0, 0))[1] == entry, f'entry {entry:#x} has no owned site')
        if switches:
            need(pe is not None, 'switch verification requires pinned image')
            self._link_switches(switches, nonthunks, pe)

    def _link_switches(self, switches, nonthunks, pe):
        guards = {v for pc, spec in switches.items() for v in (spec[1], spec[2], pc)}
        for pc, (owner, cmp_va, ja, default, reg, table, targets) in switches.items():
            width = pc - ja
            need(owner in nonthunks and self.at.get(pc) == (7, owner, 'JMP', 'switch', None, ''),
                 f'{pc:#x}: switch site/owner mismatch')
            need(ja == cmp_va + 3 and width in (2, 6) and
                 self.at.get(cmp_va) == (3, owner, 'CMP', 'native', None, '') and
                 self.at.get(ja) == (width, owner, 'JA', 'branch', default, ''), f'{pc:#x}: switch guard mismatch')
            index = reg // 4
            need(pe.read(cmp_va, 3) == bytes((0x83, 0xf8 + index, len(targets) - 1)), f'{pc:#x}: CMP bytes')
            branch = pe.read(ja, width)
            need(branch.startswith(b'\x77' if width == 2 else b'\x0f\x87') and encoded(branch, ja) == ('jcc', default),
                 f'{pc:#x}: JA bytes')
            need(pe.read(pc, 7) == bytes((0xff, 0x24, 0x85 + 8 * index)) + struct.pack('<I', table),
                 f'{pc:#x}: indexed JMP bytes')
            end = table + 4 * len(targets)
            # A listed x86 instruction that overlaps the table can begin up to 14 bytes before it.
            need(not any(start in self.at and start + self.at[start][0] > table for start in range(table - 14, end)),
                 f'{pc:#x}: table overlaps a listed site')
            need(pe.read_text(table, end - table) == struct.pack(f'<{len(targets)}I', *targets),
                 f'{pc:#x}: table bytes')
            for dest in (default, *targets):
                row = self.at.get(dest)
                need(row is not None and row[1] == owner and dest not in guards, f'{pc:#x}: invalid destination {dest:#x}')
                if row[2] == 'RET' or row[3] == 'ret':
                    raw = pe.read(dest, row[0]).lstrip(b'\x66\xf3')
                    need(row[2] == 'RET' and row[3] in ('ret', 'stop') and
                         (raw == b'\xc3' or len(raw) == 3 and raw[0] == 0xc2), f'{dest:#x}: false RET')
            self.switches[pc] = targets


class Node:
    __slots__ = ('stop', 'callee', 'next', 'opaque')

    def __init__(self, stop, callee, following, opaque=False):
        self.stop = stop          # missing effect, or None
        self.callee = callee      # local body entered before continuing
        self.next = following     # successors after the instruction and callee; EXIT is a normal return
        self.opaque = opaque      # original successors are not known


class Body:
    __slots__ = ('nodes', 'chain', 'returning', 'stops', 'calls', 'visited', 'services')


class Classifier:
    def __init__(self, ledger, roots, thunks=None):
        self.ledger = ledger
        self.thunks = thunks or {}  # entry -> 'module!symbol', proved from bytes
        self.roots = list(roots)
        need(len(set(self.roots)) == len(self.roots), 'duplicate root')
        need(all(r in ledger.entries for r in self.roots), 'root is not an owned entry')
        self.bodies = {}
        self.callers = defaultdict(set)
        self.effect_at = {}
        self.build()
        self.returns = self.fixpoint(lambda node: True)
        self.clean = self.fixpoint(lambda node: node.stop is None)
        for body in self.bodies.values():
            self.shape(body)
        self.first_cache, self.required_cache = {}, {}

    # --- original control flow -------------------------------------------------
    def node(self, va):
        size, owner, form, kind, target, why = self.ledger.at[va]
        resume = (va + size,)
        if kind in FALL:
            return Node(None, None, resume)
        if kind == 'ret':
            return Node(None, None, (EXIT,))
        if kind == 'switch':
            return Node(None, None, self.ledger.switches[va])
        if kind == 'call':
            return Node(None, target, resume)  # a thunk is an ordinary body: its JMP stays a missing effect
        if kind == 'branch':
            if form == 'JMP':
                need(target is not None, f'branch without target at {va:#x}')
                if target != owner and target in self.ledger.entries:
                    return Node(None, target, (EXIT,))
                return Node(None, None, (target,))
            # A repeated string step returns to itself; everything else has an encoded target.
            need(target is not None or form.endswith(('.REP', '.REPE', '.REPNE')), f'branch without target at {va:#x}')
            return Node(None, None, (va if target is None else target, *resume))
        if kind == 'initializer':
            return Node('policy:nested-initializer-walk', None, resume)
        if form in TRAPS or form == 'RET':
            return Node(why, None, () if form in TRAPS else (EXIT,))
        transfer = form in ('CALL', 'JMP')
        after = (EXIT,) if form == 'JMP' else resume
        if transfer:
            external = self.thunks.get(target if why == 'call-thunk' else va)
            if external and why in ('call-thunk', 'indirect-or-local-branch'):
                why = 'import:' + external
            if why.startswith(('import:', 'import-noreturn:')):
                gone = why.startswith('import-noreturn:') or why.rpartition('!')[2] in NORETURN
                return Node(why, None, () if gone else after)
            if target in self.ledger.entries and (form == 'CALL' or target != owner):
                return Node(why, target, after)
            if form == 'CALL':
                return Node(why, None, resume)
            if target is not None and self.ledger.at.get(target, (0, 0))[1] == owner:
                return Node(why, None, (target,))
            return Node(why, None, (EXIT,), True)
        if target is not None and form.startswith(('J', 'LOOP')):
            if self.ledger.at.get(target, (0, 0))[1] == owner:
                return Node(why, None, (target, *resume))
            return Node(why, None, (EXIT, *resume), True)
        return Node(why, None, resume)

    def build(self):
        work = deque(self.roots)
        while work:
            entry = work.popleft()
            if entry in self.bodies:
                continue
            body = self.bodies[entry] = Body()
            nodes = body.nodes = {}
            local = [entry]
            while local:
                va = local.pop()
                if va in nodes or va == EXIT:
                    continue
                row = self.ledger.at.get(va)
                if row is None or row[1] != entry:
                    # program.cpp dispatch() rejects both; the original continuation is not in evidence.
                    nodes[va] = Node('dispatch:' + ('unlisted' if row is None else 'orphan' if not row[1] else 'cross-owner'),
                                     None, (EXIT,), True)
                    self.effect_at[va] = nodes[va].stop
                    continue
                made = nodes[va] = self.node(va)
                if made.stop:
                    self.effect_at[va] = made.stop
                if made.callee is not None:
                    self.callers[made.callee].add(entry)
                    work.append(made.callee)
                local.extend(made.next)

    # --- interprocedural summaries --------------------------------------------
    def reaches_exit(self, body, passes, done):
        seen, work = {body}, [body]
        nodes = self.bodies[body].nodes
        while work:
            node = nodes[work.pop()]
            if not passes(node) or (node.callee is not None and node.callee not in done):
                continue
            for after in node.next:
                if after == EXIT:
                    return True
                if after not in seen:
                    seen.add(after)
                    work.append(after)
        return False

    def fixpoint(self, passes):
        """Least fixed point: recursion alone never proves a return."""
        done, work, queued = set(), deque(self.bodies), set(self.bodies)
        while work:
            entry = work.popleft()
            queued.discard(entry)
            if self.reaches_exit(entry, passes, done):
                done.add(entry)
                for caller in self.callers[entry]:
                    if caller not in done and caller not in queued:
                        queued.add(caller)
                        work.append(caller)
        return done

    def after(self, node):
        return node.next if node.callee is None or node.callee in self.returns else ()

    def shape(self, body):
        nodes = body.nodes
        entry = next(iter(nodes))
        # Reverse postorder of the original flow, ignoring which effects are missing.
        order, seen, stack = [], {entry}, [(entry, iter(self.after(nodes[entry])))]
        while stack:
            va, rest = stack[-1]
            for nxt in rest:
                if nxt not in seen:
                    seen.add(nxt)
                    stack.append((nxt, iter(() if nxt == EXIT else self.after(nodes[nxt]))))
                    break
            else:
                stack.pop()
                order.append(va)
        order.reverse()
        rank = {va: i for i, va in enumerate(order)}
        before = defaultdict(list)
        for va in order:
            if va != EXIT:
                for nxt in self.after(nodes[va]):
                    before[nxt].append(va)
        body.returning = set()
        work = [EXIT] if EXIT in rank else []
        while work:
            va = work.pop()
            if va not in body.returning:
                body.returning.add(va)
                work.extend(before[va])
        dom = {entry: entry}
        changed = EXIT in rank
        while changed:
            changed = False
            for va in order[1:]:
                best = None
                for p in before[va]:
                    if p not in dom:
                        continue
                    if best is None:
                        best = p
                        continue
                    a, b = p, best
                    while a != b:
                        while rank[a] > rank[b]:
                            a = dom[a]
                        while rank[b] > rank[a]:
                            b = dom[b]
                    best = a
                if dom.get(va) != best:
                    dom[va] = best
                    changed = True
        body.chain = []
        if EXIT in rank:
            va = EXIT
            while va != entry:
                va = dom[va]
                body.chain.append(va)
            body.chain.reverse()
        mandatory = set(body.chain)

        def role(va):
            return 'required' if va in mandatory else 'optional' if va in body.returning else 'never-return'

        # Sites reachable before any missing effect in this body.
        body.stops, body.calls, body.services = [], [], []
        seen, work = {entry}, [entry]
        while work:
            va = work.pop()
            node = nodes[va]
            if node.stop:
                body.stops.append((va, role(va)))
                continue
            if node.callee is not None:
                body.calls.append((va, node.callee, role(va)))
                if node.callee not in self.clean:
                    continue
            elif self.ledger.at[va][3] in ('service', 'invoke'):
                body.services.append(va)
            for nxt in node.next:
                if nxt != EXIT and nxt not in seen:
                    seen.add(nxt)
                    work.append(nxt)
        body.visited = len(seen)

    def first(self, entry):
        """(call sites, stop) for the first effect on every returning path, or (call sites, None) at a split."""
        if entry not in self.first_cache:
            found = ((), None)
            for va in self.bodies[entry].chain:
                node = self.bodies[entry].nodes[va]
                if node.stop:
                    found = ((), va)
                    break
                if node.callee is not None and node.callee not in self.clean:
                    path, site = self.first(node.callee)
                    found = ((va, *path), site)
                    break
            self.first_cache[entry] = found
        return self.first_cache[entry]

    def required(self, entry):
        """All missing sites crossed by every original returning path, through nested calls."""
        if entry not in self.required_cache:
            out = set()
            for va in self.bodies[entry].chain:
                node = self.bodies[entry].nodes[va]
                if node.stop:
                    out.add(va)
                if node.callee is not None:
                    out |= self.required(node.callee)
            self.required_cache[entry] = frozenset(out)
        return self.required_cache[entry]

    def frontier(self, root):
        """First-missing candidates on any path, with the strongest role over all calling contexts."""
        role, work = {root: 'required'}, [root]
        stops, services = {}, set()
        while work:
            entry = work.pop()
            outer = role[entry]
            body = self.bodies[entry]
            services.update(body.services)
            for va, inner in body.stops:
                joined = min(outer, inner, key=RANK.get)
                if va not in stops or RANK[joined] > RANK[stops[va]]:
                    stops[va] = joined
            for _, callee, inner in body.calls:
                joined = min(outer, inner, key=RANK.get)
                if callee not in role or RANK[joined] > RANK[role[callee]]:
                    role[callee] = joined
                    work.append(callee)
        return stops, set(role), services

    def classify(self, root):
        stops, functions, services = self.frontier(root)
        path, site = (), None
        if root not in self.returns:
            label = 'never-returns'
        elif root in self.clean:
            label = 'open-path' if stops else 'closed'
        else:
            path, site = self.first(root)
            label = 'blocked-alternatives' if site is None else 'blocked-certain' if len(stops) == 1 \
                else 'blocked-after-optional' if any(k != 'never-return' for v, k in stops.items() if v != site) \
                else 'blocked-unless-error'
            need(site is None or site in stops, f'inconsistent frontier for {root:#x}')
        others = Counter(kind for va, kind in stops.items() if va != site)
        return dict(root=root, label=label, path=path, site=site, stops=stops, functions=functions,
                    services=services, optional=others['optional'] + others['required'],
                    never=others['never-return'], required=self.required(root) if root in self.returns else frozenset())

    def witnesses(self):
        """Per body, a family set that is SUFFICIENT for one clean control-flow path to RET.

        One label per node, so the set may not be minimal; it is when it equals the required families."""
        bit, names = {}, []
        for effect in self.effect_at.values():
            name = family(effect)
            if name not in bit:
                bit[name] = 1 << len(names)
                names.append(name)
        cost = {va: bit[family(effect)] for va, effect in self.effect_at.items()}
        best = {}
        work, queued = deque(self.returns), set(self.returns)
        while work:
            entry = work.popleft()
            queued.discard(entry)
            nodes = self.bodies[entry].nodes
            heap, done, found = [(0, entry, 0)], set(), None
            while heap:
                size, va, have = heapq.heappop(heap)
                if va == EXIT:
                    found = have
                    break
                if va in done:
                    continue
                done.add(va)
                node = nodes[va]
                have |= cost.get(va, 0)
                if node.callee is not None:
                    if node.callee not in best:
                        continue
                    have |= best[node.callee]
                for after in node.next:
                    if after not in done:
                        heapq.heappush(heap, (have.bit_count(), after, have))
            old = best.get(entry)
            if found is not None and (old is None or found.bit_count() < old.bit_count()):
                best[entry] = found
                for caller in self.callers[entry] & self.returns:
                    if caller not in queued:
                        queued.add(caller)
                        work.append(caller)
        return {entry: frozenset(n for i, n in enumerate(names) if mask >> i & 1) for entry, mask in best.items()}

    def what_if(self, families):
        """Roots with a clean path if these families were supplied. A planning bound, never a success claim."""
        done = self.fixpoint(lambda node: node.stop is None or node.stop in families or family(node.stop) in families)
        return sum(root in done for root in self.roots)


# --- pinned inputs ------------------------------------------------------------
class Pe:
    def __init__(self, raw):
        need(hashlib.sha256(raw).hexdigest() == IMAGE, 'image digest')
        self.raw = raw
        nt = struct.unpack_from('<I', raw, 0x3c)[0]
        count, optional = struct.unpack_from('<H', raw, nt + 6)[0], struct.unpack_from('<H', raw, nt + 20)[0]
        sections = range(nt + 24 + optional, nt + 24 + optional + 40 * count, 40)
        self.parts = [struct.unpack_from('<4I', raw, at + 8) for at in sections]
        self.text = [(BASE + rva, BASE + rva + min(virtual, stored))
                     for at, (virtual, rva, stored, _) in zip(sections, self.parts)
                     if raw[at:at + 8] == b'.text\0\0\0' and
                     struct.unpack_from('<I', raw, at + 36)[0] & 0xe0000020 == 0x60000020]

    def read_text(self, va, size):
        need(any(start <= va and va + size <= end for start, end in self.text), 'switch table outside immutable text')
        return self.read(va, size)

    def read(self, va, size):
        for _, rva, stored, offset in self.parts:
            at = va - BASE - rva
            if 0 <= at and at + size <= stored:
                return self.raw[offset + at:offset + at + size]
        raise Bad(f'no file bytes at {va:#x}')


def absolute(raw):
    """(address, reads, writes) for a [disp32] operand without base or index; None otherwise."""
    i = 0
    while raw[i] in (0x66, 0xf0, 0xf2, 0xf3):
        i += 1
    if raw[i] in (0x26, 0x2e, 0x36, 0x3e, 0x64, 0x65, 0x67):
        return None
    op = raw[i]
    if 0xa0 <= op <= 0xa3:
        return struct.unpack_from('<I', raw, i + 1)[0], op < 0xa2, op >= 0xa2
    wide = op == 0x0f
    if wide:
        i += 1
        op = raw[i]
    elif not (op < 0x40 and op & 7 < 4 or op in (0x62, 0x63, 0x69, 0x6b) or 0x80 <= op <= 0x8f
              or op in (0xc0, 0xc1, 0xc4, 0xc5, 0xc6, 0xc7) or 0xd0 <= op <= 0xd3 or 0xd8 <= op <= 0xdf
              or op in (0xf6, 0xf7, 0xfe, 0xff)):
        return None
    if len(raw) < i + 6 or raw[i + 1] & 0xc7 != 5:
        return None
    address, reg = struct.unpack_from('<I', raw, i + 2)[0], raw[i + 1] >> 3 & 7
    if wide:
        store = op in (0x11, 0x13, 0x17, 0x29, 0x2b, 0x7e, 0x7f, 0xd6, 0xe7) or 0x90 <= op <= 0x9f
        load = op in (0x10, 0x12, 0x16, 0x28, 0x6e, 0x6f, 0xb6, 0xb7, 0xbe, 0xbf) or 0x51 <= op <= 0x5f
        return address, not store, not load
    if op in (0x88, 0x89, 0x8f, 0xc6, 0xc7):
        return address, False, True
    if op in (0x8a, 0x8b, 0x84, 0x85, 0x69, 0x6b, 0xd8, 0xdc, 0xda, 0xde) or op < 0x40 and (op & 2 or op & 0x38 == 0x38):
        return address, True, False
    if op in (0x80, 0x81, 0x83) and reg == 7 or op in (0xf6, 0xf7) and reg not in (2, 3) or op == 0xff and reg > 1:
        return address, True, False
    if op in (0xd9, 0xdb, 0xdd, 0xdf):
        return address, reg in (0, 4, 5), reg not in (0, 5)
    return address, True, True


def iat(pe):
    raw, found = pe.raw, {}
    nt = struct.unpack_from('<I', raw, 0x3c)[0]
    at = struct.unpack_from('<I', raw, nt + 24 + 104)[0] + BASE

    def text(va):
        out = bytearray()
        while (byte := pe.read(va, 1)[0]) != 0:
            out.append(byte)
            va += 1
        return out.decode('ascii')

    while True:
        names, _, _, module, first = struct.unpack('<5I', pe.read(at, 20))
        if not module:
            return found
        label, i = text(BASE + module), 0
        while word := struct.unpack('<I', pe.read(BASE + (names or first) + 4 * i, 4))[0]:
            symbol = f'#{word & 0xffff}' if word >> 31 else text(BASE + word + 2)
            found[BASE + first + 4 * i] = f'{label}!{symbol}'
            i += 1
        at += 20


def import_thunks(pe, ledger, names):
    """Entries whose entire body is JMP [named import slot], from bytes; the ledger alone may not name them."""
    found = {}
    for entry, body in ledger.bodies.items():
        if len(body) == 1 and ledger.at[entry][2] == 'JMP' and ledger.at[entry][0] == 6:
            raw = pe.read(entry, 6)
            if raw[:2] == b'\xff\x25' and (name := names.get(struct.unpack('<I', raw[2:])[0])):
                found[entry] = name
    return found


def slots(pe):
    words = struct.unpack(f'<{(TABLE[1] - TABLE[0]) // 4}I', pe.read(TABLE[0], TABLE[1] - TABLE[0]))
    found = [(i, TABLE[0] + 4 * i, word) for i, word in enumerate(words) if word]
    need((len(words), len(found)) == COUNTS, 'constructor table shape')
    return found


def encoded(raw, va):
    """(class, direct target) of a control transfer; ('plain', None) otherwise."""
    i = 0
    while raw[i] in (0x66, 0x67, 0xf0, 0xf2, 0xf3, 0x26, 0x2e, 0x36, 0x3e, 0x64, 0x65):
        i += 1
    op, end = raw[i], va + len(raw)
    if op in (0xe8, 0xe9):
        return ('call' if op == 0xe8 else 'jmp'), (end + struct.unpack('<i', raw[-4:])[0]) & 0xffffffff
    if op == 0xeb or 0x70 <= op <= 0x7f or 0xe0 <= op <= 0xe3:
        return ('jmp' if op == 0xeb else 'jcc'), (end + struct.unpack('<b', raw[-1:])[0]) & 0xffffffff
    if op == 0x0f and 0x80 <= raw[i + 1] <= 0x8f:
        return 'jcc', (end + struct.unpack('<i', raw[-4:])[0]) & 0xffffffff
    if op in (0xc2, 0xc3, 0xca, 0xcb, 0xcf):
        return 'ret', None
    if op == 0xff and raw[i + 1] >> 3 & 7 in (2, 3, 4, 5):
        return ('call' if raw[i + 1] >> 3 & 7 in (2, 3) else 'jmp'), None
    return 'plain', None


def check_bytes(pe, model, names):
    """Every visited site must agree with the original bytes on class, length and direct target."""
    count = 0
    for body in model.bodies.values():
        for va in body.nodes:
            row = model.ledger.at.get(va)
            if row is None:
                continue
            size, _, form, kind, target, why = row
            raw = pe.read(va, size)
            seen, direct = encoded(raw, va)
            text = {'CALL': 'call', 'JMP': 'jmp', 'RET': 'ret'}.get(form, 'jcc' if form[0] == 'J' or form[:4] == 'LOOP' else 'plain')
            need(seen == text, f'{va:#x}: bytes are {seen}, ledger says {form}')
            if seen in ('call', 'jmp', 'jcc'):
                need(direct == target, f'{va:#x}: encoded target differs from ledger')
            need((kind == 'ret') <= (seen == 'ret') and (kind in ('call', 'initializer')) <= (seen == 'call'),
                 f'{va:#x}: kind {kind} contradicts bytes')
            need(kind not in ('native', 'data', 'bind') or seen == 'plain', f'{va:#x}: transfer recorded as {kind}')
            if why.startswith('import:'):
                need(raw[:2] in (b'\xff\x15', b'\xff\x25') and
                     names.get(struct.unpack('<I', raw[2:6])[0]) == why[7:], f'{va:#x}: import name differs from its slot')
            count += 1
    return count


def load(directory, expected=None, *, switches_sha=None, pe=None):
    directory = Path(directory)
    raw = (directory / 'sites.tsv').read_bytes()
    sha = hashlib.sha256(raw).hexdigest()
    names = (directory / 'functions.tsv').read_bytes()

    def unique(pairs):
        obj = dict(pairs)
        need(len(obj) == len(pairs), 'ambiguous generation receipt')
        return obj

    recorded = json.loads((directory / 'generated.json').read_bytes(), object_pairs_hook=unique)['files']
    need(recorded.get('sites.tsv') == sha and recorded.get('functions.tsv') == hashlib.sha256(names).hexdigest(),
         'ledger differs from its generation receipt')
    need(expected is None or expected.lower() == sha, 'sites.tsv digest')
    rows = csv.reader(io.StringIO(raw.decode('ascii')), delimiter='\t')
    need(next(rows) == HEADER, 'sites.tsv header')
    functions = csv.DictReader(io.StringIO(names.decode()), delimiter='\t')
    services = {}
    path = directory / 'services.tsv'
    if path.is_file():
        data = path.read_bytes()
        need(recorded.get('services.tsv') == hashlib.sha256(data).hexdigest(), 'services.tsv digest')
        services = {int(r['va'], 16): r['service'] for r in csv.DictReader(io.StringIO(data.decode()), delimiter='\t')}
    path = directory / 'switches.tsv'
    switches, nonthunks = {}, set()
    if path.exists() or 'switches.tsv' in recorded or switches_sha is not None:
        need(path.is_file() and switches_sha is not None, 'switches.tsv and independent --switches-sha required')
        need(expected is not None, 'independent --sites-sha required for switch publication')
        data = path.read_bytes()
        need(recorded.get('switches.tsv') == switches_sha == hashlib.sha256(data).hexdigest(), 'switches.tsv digest')
        switches = switch_rows(data)
    if switches:
        owners = {s[0] for s in switches.values()}
        entries = []
        for row in functions:
            entry = int(row['entry_va'], 16)
            if entry in owners:
                need(entry not in nonthunks and row.get('thunk') == '0', f'{entry:#x}: switch owner not a unique nonthunk')
                nonthunks.add(entry)
            entries.append(entry)
    else:
        entries = [int(row['entry_va'], 16) for row in functions]
    return Ledger(rows, entries, switches=switches, nonthunks=nonthunks, pe=pe), services, sha


def closed_inputs(pe, model, table, closed):
    """Encoded absolute reads of each stop-free root that an earlier slot's original closure may store.

    Only [disp32] operands are seen; computed stores can add dependencies, never remove these."""
    data = {}
    for entry, body in model.bodies.items():
        reads, writes = set(), set()
        for va in body.nodes:
            row = model.ledger.at.get(va)
            hit = row and row[2] != 'LEA' and absolute(pe.read(va, row[0]))
            if hit:
                if hit[1]:
                    reads.add(hit[0])
                if hit[2]:
                    writes.add(hit[0])
        data[entry] = reads, writes
    first, out = {}, []
    for index, _, root in table:
        seen, work = {root}, [root]
        while work:
            for node in model.bodies[work.pop()].nodes.values():
                if node.callee is not None and node.callee not in seen:
                    seen.add(node.callee)
                    work.append(node.callee)
        if root in closed:
            reads = set().union(*(data[f][0] for f in seen))
            out.append(dict(index=index, root=hex(root), absolute_reads=len(reads),
                            earlier_writers=[dict(cell=hex(a), slot=first[a][0], root=hex(first[a][1]),
                                                  writer_has_clean_path=first[a][1] in model.clean)
                                             for a in sorted(reads) if a in first]))
        for address in set().union(*(data[f][1] for f in seen)):
            first.setdefault(address, (index, root))
    return out


def report(model, table, services, sha, bytes_checked, steps=8):
    rows, results = [], []
    enough = model.witnesses()
    for index, slot, root in table:
        r = model.classify(root)
        results.append((index, r))
        site = r['site']
        effect = model.effect_at[site] if site is not None else ''
        row = model.ledger.at.get(site, (0, 0, '', '', None, ''))
        rows.append([index, hex(slot), hex(root), r['label'], effect, family(effect) if effect else '',
                     hex(site) if site is not None else '', row[2], hex(row[1]) if row[1] else '',
                     '>'.join(map(hex, r['path'])), len(r['path']), r['optional'], r['never'], len(r['required']),
                     ';'.join(sorted({family(model.effect_at[v]) for v in r['required']})),
                     ';'.join(sorted(enough.get(root, ()))), len(r['functions']),
                     ';'.join(sorted({services.get(v, 'unnamed') for v in r['services']})),
                     '' if site is not None and len(r['stops']) == 1 else
                     ';'.join(f'{v:x}:{k[0]}' for v, k in sorted(r['stops'].items())[:12])])
    labels = Counter(r['label'] for _, r in results)
    blocked = [r for _, r in results if r['label'].startswith('blocked')]
    firsts = Counter(model.effect_at[r['site']] for r in blocked if r['site'] is not None)
    shared = Counter(r['site'] for r in blocked if r['site'] is not None)
    needs = Counter(f for r in blocked for f in {family(model.effect_at[v]) for v in r['required']})
    alone = Counter(next(iter(k)) for r in blocked
                    if len(k := {family(model.effect_at[v]) for v in r['required']}) == 1)
    met, by_slot = set(), []
    for index, _, root in table:
        if fresh := enough.get(root, frozenset()) - met:
            by_slot.append(dict(index=index, root=hex(root), adds=sorted(fresh)))
            met |= fresh
    # Families are needed jointly, so candidates are whole sufficient sets rather than single families.
    bundles = Counter(enough[r['root']] for r in blocked if r['root'] in enough)
    minimal = sum(enough.get(r['root']) == {family(model.effect_at[v]) for v in r['required']} for r in blocked)
    supplied, greedy = frozenset(), []
    current = sum(root in model.clean for root in model.roots)
    while len(greedy) < steps:
        moves = {b - supplied for b in bundles} - {frozenset()}
        moves = sorted(moves, key=lambda b: (-sum(n for k, n in bundles.items() if k <= supplied | b) / len(b), sorted(b)))[:12]
        score = {b: model.what_if(supplied | b) for b in moves}
        best = min(moves, key=lambda b: (-(score[b] - current) / len(b), sorted(b)), default=None)
        if best is None or score[best] == current:
            break
        supplied |= best
        greedy.append(dict(add=sorted(best), roots_with_clean_path=score[best], gain=score[best] - current))
        current = score[best]
    first_bad = next(((i, r) for i, r in results if r['label'] not in ('closed', 'open-path')), None)
    first_open = next(((i, r) for i, r in results if r['label'] != 'closed'), None)
    summary = dict(
        authorized=False, dispatch_gate=dict(site=hex(DISPATCH), reason=model.ledger.at[DISPATCH][5]
                                             if DISPATCH in model.ledger.at else 'absent'),
        image=IMAGE, sites_sha256=sha, roots=len(results), classes={c: labels[c] for c in CLASSES},
        functions_in_original_closure=len(model.bodies), visited_sites_matching_bytes=bytes_checked,
        first_not_closed_slot=first_open and dict(index=first_open[0], root=hex(first_open[1]['root']), label=first_open[1]['label']),
        first_blocked_slot=first_bad and dict(index=first_bad[0], root=hex(first_bad[1]['root']),
                                              effect=first_bad[1]['site'] is not None and model.effect_at[first_bad[1]['site']],
                                              site=first_bad[1]['site'] is not None and hex(first_bad[1]['site'])),
        first_required_effects=dict(firsts.most_common(40)), first_required_effects_distinct=len(firsts),
        shared_first_sites=[dict(site=hex(v), effect=model.effect_at[v], roots=n) for v, n in shared.most_common(15)],
        roots_requiring_family=dict(needs.most_common(30)), only_required_family=dict(alone.most_common(15)),
        sufficient_family_sets=[dict(families=sorted(k), roots=n) for k, n in bundles.most_common(20)],
        blocked_roots_where_sufficient_equals_required=minimal,
        families_added_in_slot_order=by_slot,
        greedy_clean_path_bound=greedy,
        closed_roots=[hex(r['root']) for _, r in results if r['label'] == 'closed'],
        open_path_roots=[hex(r['root']) for _, r in results if r['label'] == 'open-path'])
    return summary, rows


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--generated', type=Path, required=True)
    parser.add_argument('--image', type=Path, required=True)
    parser.add_argument('--sites-sha', help='require this sites.tsv digest (required for switch publication)')
    parser.add_argument('--switches-sha', help='independently sealed switches.tsv digest (required if present)')
    parser.add_argument('--json', type=Path, required=True)
    parser.add_argument('--tsv', type=Path, required=True)
    parser.add_argument('--supply', action='append', default=[], metavar='A;B',
                        help='also count roots with a clean path if these effects or families existed (planning only)')
    args = parser.parse_args()
    try:
        pe = Pe(args.image.read_bytes())
        ledger, services, sha = load(args.generated, args.sites_sha, switches_sha=args.switches_sha, pe=pe)
        table = slots(pe)
        names = iat(pe)
        model = Classifier(ledger, [root for _, _, root in table], import_thunks(pe, ledger, names))
        summary, rows = report(model, table, services, sha, check_bytes(pe, model, names))
        if args.switches_sha is not None:
            summary['switches_sha256'] = args.switches_sha
        summary['closed_inputs'] = closed_inputs(pe, model, table, {int(r, 16) for r in summary['closed_roots']})
        summary['supplied_clean_path_bound'] = {s: model.what_if(set(s.split(';'))) for s in args.supply}
    except (Bad, OSError, KeyError, UnicodeDecodeError, json.JSONDecodeError) as why:
        print(f'REJECT: {why}', file=sys.stderr)
        return 1
    args.json.write_bytes((json.dumps(summary, indent=1) + '\n').encode())
    with args.tsv.open('w', newline='') as out:
        writer = csv.writer(out, delimiter='\t', lineterminator='\n')
        writer.writerow(COLUMNS)
        writer.writerows(rows)
    print(json.dumps(summary['classes']))
    return 0


if __name__ == '__main__':
    sys.exit(main())
