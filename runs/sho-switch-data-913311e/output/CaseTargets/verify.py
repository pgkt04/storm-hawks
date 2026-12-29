"""Read-only W34 interval witness. W22 literals and immutable PE data, never an evaluator."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
from dataclasses import dataclass, field
import gzip
from hashlib import sha256
import io
import json
from pathlib import Path
import re
import struct

SITES = '0ebbd74db5b9326d58977b69ea75f5b1e0f713a5b8e874b1f10477d54951fb9e'
CATALOG = '4043bf3f03948a8d96c15e45e658a9b506e950857ff73c87f7182c445ee25bf1'
OWNERS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
HEADER = 'pc\towner\tcmp\tja\tdefault\treg\ttable\ttargets\n'
LOW, HIGH = 0x401000, 0x8a37f7
HISTORIC = {
    'intervals.tsv': '010bec3980d1cb3edcb82ef3956c5daa810c8db6409f4ef8110b2d789376bfd9',
    'seeds.tsv': '8a9cf16af0b4cf90f8099cfc6e174ede3cd4c9c02d031c752fa35143c4149b17',
    'eh_stubs.tsv': '1cda4a539f3d6bb9eb8eca1ec2de4f3a55c95ed4005848865ee0d94e2beb31c8',
    'funclets.tsv': '9bc6a86729ef9dce977a1faf3b790a354549dd5a792420bce4bee6086b6bbfd6',
}
CHECKPOINTS = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'


def require(ok, reason):
    if not ok:
        raise ValueError(reason)


def sealed(path, digest):
    data = path.read_bytes()
    require(sha256(data).hexdigest() == digest, f'pin: {path}')
    return data


class Intervals:
    """Disjoint half-open ranges. Full containment, not nearest-owner lookup."""
    def __init__(self, rows):
        self.rows = sorted(rows)
        self.starts = [a for a, _, _ in self.rows]
        prior = 0
        for a, b, _ in self.rows:
            require(prior <= a < b <= 1 << 32, 'overlapping or inverted ranges')
            prior = b

    def enclosing(self, a, b):
        n = bisect_right(self.starts, a) - 1
        if n >= 0 and a < b <= self.rows[n][1]:
            return self.rows[n]
        return None

    def intersects(self, a, b):
        n = bisect_right(self.starts, b - 1) - 1
        return n >= 0 and self.rows[n][1] > a


def read_owners(export):
    bodies, names = [], {}
    for line in sealed(export / 'functions.tsv', OWNERS).splitlines()[1:]:
        entry, name, thunk, _, size, intervals = line.split(b'\t')
        owner = int(entry, 16)
        require(owner not in names, 'duplicate owner')
        names[owner] = (name, int(thunk))
        total = 0
        for interval in intervals.split(b';'):
            first, last = (int(x, 16) for x in interval.split(b'-'))
            bodies.append((first, last + 1, owner))
            total += last + 1 - first
        require(total == int(size), 'owner range size')
    return Intervals(bodies), names


def text_bytes(root):
    raw = sealed(root / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    pe, = struct.unpack_from('<I', raw, 60)
    opt = pe + 24
    table = opt + struct.unpack_from('<H', raw, pe + 20)[0]
    require(raw[pe:pe+4] == b'PE\0\0' and struct.unpack_from('<H', raw, opt)[0] == 0x10b and
            struct.unpack_from('<I', raw, opt + 28)[0] == 0x400000 and
            struct.unpack_from('<II', raw, opt + 136) == (0, 0), 'image base or relocations')
    require(struct.unpack_from('<8sIIII12xI', raw, table) ==
            (b'.text\0\0\0', HIGH-LOW, 4096, 4861952, 4096, 0x60000020), 'text section')
    sections = []
    for i in range(struct.unpack_from('<H', raw, pe + 6)[0]):
        vs, rva, stored, pos = struct.unpack_from('<4I', raw, table + 40*i + 8)
        sections.append((0x400000 + rva, memoryview(raw)[pos:pos+min(vs, stored)]))
    return sections[0][1], sections


def read_gaps(base, files, text):
    gaps = sealed(base / 'gaps.tsv', files['gaps.tsv'])
    data = memoryview(sealed(base / 'unlisted.bin', files['unlisted.bin']))
    spans, i = [], 0
    for line in gaps.splitlines()[1:]:
        start, end, length, digest = line.split(b'\t')
        a, b, n = int(start, 16), int(end, 16), int(length)
        piece = data[i:i+n]
        require(LOW <= a < b <= HIGH and b - a == n and piece == text[a-LOW:b-LOW] and
                sha256(piece).hexdigest().encode() == digest, f'gap {a:#x}')
        spans.append((a, b, i))
        i += n
    require(i == len(data), 'unlisted tail')
    return Intervals(spans), data


@dataclass
class Switch:
    pc: int
    owner: int
    cmp: int
    ja: int
    default: int
    reg: int
    table: int
    count: int
    cases: tuple = ()
    veto: set = field(default_factory=set)
    arrivals: set = field(default_factory=set)

    @property
    def end(self):
        return self.table + 4 * self.count

    def row(self):
        return '\t'.join(map(hex, (self.pc, self.owner, self.cmp, self.ja, self.default,
                                    self.reg, self.table))) + '\t' + ','.join(map(hex, self.cases)) + '\n'

    def data_span(self, gaps, bodies, unlisted):
        if self.table & 3:
            return 'unaligned-data'
        if self.end > 1 << 32:
            return 'wrapped-data'
        span = gaps.enclosing(self.table, self.end)
        if not span:
            return 'not-one-immutable-gap'
        if bodies.intersects(self.table, self.end):
            return 'data-in-owner-body'
        start, _, off = span
        # Literal little-endian dwords only. No disassembly, address evaluation or code discovery.
        self.cases = struct.unpack_from(f'<{self.count}I', unlisted, off + self.table - start)
        return ''


def shape(triple, text, anchors):
    (c, x, _, _, cm, *_), (j, y, _, _, jm, *_), (pc, _, _, owner, *_) = triple
    raw = text[pc-LOW:pc-LOW+7]
    if raw[:2] != b'\xff\x24' or raw[2] not in (0x85, 0x8d, 0x95, 0x9d, 0xad, 0xb5, 0xbd):
        return 'non-indexed-encoding'
    table = int.from_bytes(raw[3:], 'little')
    anchors[table].add(pc)
    if (cm, jm) != (b'CMP', b'JA'):
        return 'not-cmp-ja'
    if x != 3 or y not in (2, 6) or c + x != j or j + y != pc:
        return 'nonadjacent-or-size'
    idx = (raw[2] >> 3) & 7
    guard = text[c-LOW:j-LOW]
    ja = text[j-LOW:pc-LOW]
    if guard[:2] != bytes((0x83, 0xf8 + idx)) or not 1 <= guard[2] <= 127:
        return 'different-selector-or-limit'
    if (y == 2 and ja[0] != 0x77) or (y == 6 and ja[:2] != b'\x0f\x87'):
        return 'wrong-ja-encoding'
    target = pc + int.from_bytes(ja[1 if y == 2 else 2:], 'little', signed=True)
    return Switch(pc, owner, c, j, target, idx * 4, table, guard[2] + 1)


def decode(line):
    va, size, ops, owner, mnemonic, kind, target, reason = line[:-1].split(b'\t')
    return (int(va, 16), int(size), int(ops), int(owner, 16) if owner else 0, mnemonic,
            kind, int(target, 16) if target else 0, reason)


def discover(sites, text, gaps, bodies, names, data):
    anchors, candidates, rejected = defaultdict(set), [], {}
    prior = previous = None
    for line in io.BytesIO(sites):
        if b'\tJMP\t' in line and line.split(b'\t', 2)[1] == b'7':
            triple = list(map(decode, (prior, previous, line)))
            item = shape(triple, text, anchors)
            if isinstance(item, str):
                rejected[triple[2][0]] = item
            else:
                candidates.append(item)
                if not item.owner:
                    item.veto.add('unowned-guard')
                elif names[item.owner][1]:
                    item.veto.add('thunk')
                elif names[item.owner][0].startswith((b'Catch@', b'Unwind@', b'handler@')):
                    item.veto.add('handler')
                span = bodies.enclosing(item.cmp, item.pc + 7)
                if not span or span[2] != item.owner:
                    item.veto.add('guard-outside-owner')
                expected = [(item.cmp, 3, 10, item.owner, b'CMP', b'native', 0, b''),
                            (item.ja, item.pc - item.ja, 3, item.owner, b'JA', b'branch', item.default, b''),
                            (item.pc, 7, 4, item.owner, b'JMP', b'stop', 0, b'indirect-or-local-branch')]
                if expected != triple:
                    item.veto.add('noncanonical-guard-ledger')
                reason = item.data_span(gaps, bodies, data)
                if reason:
                    item.veto.add(reason)
        prior, previous = previous, line
    return candidates, anchors, rejected


def literal_graph(s):
    # Compare exact exported structure; no operation is evaluated.
    def u(x, size=4): return ['unique', x, size]
    def r(x, size=1): return ['register', x, size]
    def k(x, size=4): return ['const', x, size]
    reg, limited = r(s.reg, 4), [u(400128), k(s.count - 1)]
    cmp = [['COPY', u(400128), [reg]], ['INT_LESS', r(512), limited],
           ['INT_SBORROW', r(523), limited], ['INT_SUB', u(400640), limited],
           ['INT_SLESS', r(519), [u(400640), k(0)]], ['INT_EQUAL', r(518), [u(400640), k(0)]],
           ['INT_AND', u(301056), [u(400640), k(255)]], ['POPCOUNT', u(301312, 1), [u(301056)]],
           ['INT_AND', u(301568, 1), [u(301312, 1), k(1, 1)]],
           ['INT_EQUAL', r(514), [u(301568, 1), k(0, 1)]]]
    ja = [['BOOL_OR', u(98048, 1), [r(512), r(518)]], ['BOOL_NEGATE', u(98560, 1), [u(98048, 1)]],
          ['CBRANCH', None, [['ram', s.default, 4], u(98560, 1)]]]
    jump = [['INT_MULT', u(27904), [reg, k(4)]], ['INT_ADD', u(28416), [k(s.table), u(27904)]],
            ['LOAD', u(94720), [['space', 'ram', 0], u(28416)]], ['BRANCHIND', None, [u(94720)]]]
    for pc, n, name, ops, width in [(s.cmp, 3, 'CMP', cmp, b''), (s.ja, s.pc-s.ja, 'JA', ja, b''),
                                   (s.pc, 7, 'JMP', jump, b'\x04')]:
        yield pc, (json.dumps([pc, n, name, ops], separators=(',', ':')) + '\n').encode(), width


def protected(candidates, anchors, names):
    avoid = defaultdict(list)
    for s in candidates:
        for va in range(s.cmp, s.pc + 7):
            avoid[va].append((s, 'cmp' if va == s.cmp else 'guard'))
        if s.cases:
            for va in range(s.table, s.end):
                avoid[va].append((s, 'table'))
                if va in anchors and any(pc != s.pc for pc in anchors[va]):
                    s.veto.add('other-table-anchor')
    for va, spans in avoid.items():
        for s, role in spans:
            if len(spans) > 1:
                s.veto.add('overlapping-' + role)
            if va in names and role != 'cmp':
                s.veto.add('entry-into-' + role)
    for s in candidates:
        for va in (s.default, *s.cases):
            if va in names:
                s.veto.add('edge-into-entry')
            for other, role in avoid.get(va, ()):
                s.veto.add('edge-into-guard-or-table')
                if role != 'cmp':
                    other.veto.add('case-bypassing-guard-or-into-table')
    return avoid


def arrival(avoid, source, target, via):
    for s, role in avoid.get(target, ()):
        if via == 'next' and (source, target) in ((s.cmp, s.ja), (s.ja, s.pc)):
            continue
        s.arrivals.add((target, source, via, role))
        if role != 'cmp':
            s.veto.add('alternate-' + role + '-arrival')


def role_holds(root, candidates, bodies):
    folder = root / 'runs/sho-wave2-913311e/output/CoverageMap/data'

    def rows(name):
        for line in sealed(folder / name, HISTORIC[name]).splitlines()[1:]:
            yield line.split(b'\t')

    held = defaultdict(set)
    def hold(point, why):
        span = bodies.enclosing(point, point+1)
        if span:
            held[span[2]].add(why)

    hold(0x4012e2, 'window-procedure')
    for va, _, _, _, redirect, _ in rows('seeds.tsv'):
        hold(int(va, 16), 'historical-seed')
        if redirect:
            hold(int(redirect, 16), 'seed-redirect')
    for va, *_ in rows('funclets.tsv'):
        hold(int(va, 16), 'funclet')
    for stub, _, entries in rows('eh_stubs.tsv'):
        hold(int(stub, 16), 'eh-stub')
        for va in re.findall(rb'0x[0-9a-f]+', entries):
            hold(int(va, 16), 'eh-parent')
    for row in sealed(root / 'tools/offline/checkpoints.tsv', CHECKPOINTS).splitlines()[1:]:
        name, _, image, primary, _, additional, _ = row.split(b'\t')
        if image == b'sho':
            for va in [primary, *additional.split()]:
                if va != b'-':
                    hold(int(va, 16), 'checkpoint-' + name.decode('ascii'))
    labels = Intervals((int(a,16), int(b,16), kind) for a, b, _, kind in rows('intervals.tsv'))
    for s in candidates:
        s.veto.update(held[s.owner])
        label = labels.enclosing(s.table, s.end)
        if not label or label[2] != b'jump_table':
            s.veto.add('historical-label-mismatch')


def address_words(sections, candidates, avoid, owner_bytes):
    # Every byte alignment, every initialized section. These are ambiguity
    # witnesses, never evidence that a word will actually be used as an edge.
    words = re.compile(rb'(?=..[\x40-\x8a]\x00)', re.DOTALL)
    destinations = defaultdict(list)
    absolute = defaultdict(list)
    slots = set()
    for s in candidates:
        for t in set((s.default, *s.cases)):
            destinations[t].append(s)
        if s.cases:
            slots.update(range(s.table, s.end, 4))
    for first, section in sections:
        for match in words.finditer(section):
            i = match.start()
            t, = struct.unpack_from('<I', section, i)
            src = first + i
            if t in owner_bytes:
                absolute[owner_bytes[t]].append((src, t))
            for s, role in avoid.get(t, ()):
                if role == 'table' and src == s.pc+3 and t == s.table:
                    continue
                s.arrivals.add((t, src, 'word', role))
                if role != 'cmp':
                    s.veto.add('unexplained-word-into-' + role)
            for s in destinations.get(t, ()):
                if not (s.table <= src < s.end and src % 4 == 0):
                    s.arrivals.add((t, src, 'shared-slot' if src in slots else 'word', 'destination'))
    return absolute


def check_ledger(sites, gaps, candidates, avoid, bodies):
    owners = {s.owner for s in candidates if s.owner}
    cells = {t: owner for a, b, owner in bodies.rows if owner in owners for t in range(a, b)}
    local, inbound = defaultdict(dict), defaultdict(set)
    needed = {t for s in candidates for t in (s.default, *s.cases)}
    found = {}
    sizes = bytearray(HIGH - LOW)
    pos, i, index = LOW, 0, 0
    for start, end, _ in gaps.rows:
        require(not bodies.intersects(start, end), 'gap inside owner')
    stream = io.BytesIO(sites)
    next(stream)
    for line in stream:
        pc, n, _, owner, name, kind, target, _ = decode(line)
        if pos < pc:
            require(gaps.rows[i][:2] == (pos, pc), 'bad ledger gap')
            pos, i = pc, i + 1
        require(pos == pc and 1 <= n <= 15, 'non-partitioning sites')
        pos = pc + n
        sizes[pc-LOW] = n
        while index < len(bodies.rows) and bodies.rows[index][1] <= pc:
            index += 1
        if index < len(bodies.rows) and bodies.rows[index][0] < pos:
            start, stop, expected = bodies.rows[index]
            require(start <= pc and pos <= stop and expected == owner, 'owner mismatch')
        else:
            require(not owner, 'spurious owner')
        if owner in owners:
            local[owner][pc] = (n, name, kind, target)
        if target in cells and owner != cells[target]:
            if not owner or kind == b'stop' or target != cells[target]:
                inbound[cells[target]].add((pc, target, 'orphan-target' if not owner else 'foreign-target'))
        if pos in cells and owner != cells[pos] and name not in (b'JMP', b'RET'):
            if kind != b'stop' or name == b'CALL':
                inbound[cells[pos]].add((pc, pos, 'foreign-next' if owner else 'orphan-next'))
        if pc in needed:
            found[pc] = (n, owner, name)
        if target in avoid:
            arrival(avoid, pc, target, 'ledger')
        if pos in avoid and name != b'JMP' and kind not in (b'stop', b'ret'):
            arrival(avoid, pc, pos, 'next')
    require(pos == HIGH and i == len(gaps.rows), 'partition tail')
    return found, sizes, cells, local, inbound


DIRECT = re.compile(rb'\["(?:BRANCH|CBRANCH|CALL)",null,\[\["ram",([0-9]+),4\]')


def check_listing(export, candidates, found, sizes, avoid, cells, inbound):
    path = export / 'indexed/sho.text.jsonl.gz'
    widths = sealed(path.with_suffix('.gz.widths'), WIDTHS)
    expected = {pc: (s, graph, w) for s in candidates for pc, graph, w in literal_graph(s)}
    offset, last, n = 0, 0, 0
    with gzip.GzipFile(fileobj=io.BytesIO(sealed(path, LISTING))) as f:
        for line in f:
            pc, size, name, _ = line.split(b',', 3)
            pc, size = int(pc[1:]), int(size)
            require(last < pc and sizes[pc-LOW] == size, 'W22 site mismatch')
            last, n = pc, n + 1
            if pc in found:
                require(found[pc][2] == name[1:-1], 'target mnemonic mismatch')
            end = offset + line.count(b'["space",')
            if pc in expected:
                s, graph, w = expected.pop(pc)
                if line != graph:
                    s.veto.add('graph-' + name.decode().strip('"'))
                if widths[offset:end] != w:
                    s.veto.add('bad-selector-width')
            offset = end
            if b'[["ram",' in line:
                for match in DIRECT.finditer(line):
                    target = int(match[1])
                    if target in avoid:
                        arrival(avoid, pc, target, 'literal')
                    owner = cells.get(target)
                    if owner and owner != cells.get(pc) and target != owner:
                        roots = inbound[owner]
                        if not any(src == pc and dst == target for src, dst, _ in roots):
                            roots.add((pc, target, 'exterior-literal'))
    require(not expected and n == len(sizes)-sizes.count(0) and offset == len(widths), 'listing coverage')
    return n, offset


def destination(s, target, found, bodies, gaps):
    site = found.get(target)
    if not site:
        if not LOW <= target < HIGH:
            return 'outside-text'
        return 'gap' if gaps.enclosing(target, target+1) else 'interior'
    size, owner, _ = site
    if not owner:
        return 'unowned'
    if owner != s.owner:
        return 'foreign'
    span = bodies.enclosing(target, target+size)
    if not span or span[2] != owner:
        return 'outside-body'
    return ''


def local_graph(rows, overlay):
    """Every ordinary local call resume is included; no permission to return is inferred."""
    outgoing, pred = {}, defaultdict(set)
    for pc, (n, op, kind, target) in rows.items():
        edges = set(overlay.get(pc, ()))
        if kind == b'branch' or (kind == b'call' and target in rows):
            edges.add(target)
        if kind not in (b'stop', b'ret') and op != b'JMP':
            edges.add(pc+n)
        outgoing[pc] = edges
        for t in edges:
            pred[t].add(pc)
    return outgoing, pred


def predecessors(pred, starts):
    seen = set(starts)
    todo = list(seen)
    while todo:
        for src in pred.get(todo.pop(), ()):
            if src not in seen:
                seen.add(src)
                todo.append(src)
    return seen


def cut(s, rows, outgoing, pred, absolute, anchors):
    """Sufficient certificate for an isolated island. Every exit is the unchanged JA default.

    The interval must be completely tiled. Strict VA progress excludes cycles without
    deciding a single condition. Template cells may name starts, never interiors.
    """
    if s.default <= s.pc+7 or rows.get(s.default) != (7, b'JMP', b'stop', 0):
        return 'not-forward-jmp-denial', []
    if s.default not in anchors.get(s.end, ()):
        return 'not-adjacent-distinct-table', []
    if outgoing[s.default]:
        return 'default-not-terminal', []
    end = s.default + 7
    if not all(s.pc + 7 <= t <= s.default for t in s.cases):
        return 'target-outside-cut', []
    for src, target in absolute:
        if s.cmp < target < end and not (s.table <= src < s.end and src % 4 == 0 and
                                        s.cases[(src-s.table)//4] == target):
            return 'other-address-word', []
    for src, (_, _, _, target) in rows.items():
        if s.cmp < target < end and not s.cmp <= src < end:
            return 'other-local-explicit', []
    visited = set(s.cases)
    interval = []
    cursor = s.pc + 7
    while cursor < end:
        if cursor not in rows or cursor not in visited:
            return 'hole-or-uncovered-site', []
        n, _, kind, _ = rows[cursor]
        if any(not s.cmp <= p < end for p in pred[cursor]):
            return 'other-local-inbound', []
        succ = outgoing[cursor]
        if cursor != s.default:
            if kind not in (b'native', b'branch') or not succ:
                return 'not-a-pure-arm', []
            if any(not cursor < t <= s.default or t not in rows for t in succ):
                return 'non-forward-or-exit', []
            visited.update(succ)
        interval.append(cursor)
        cursor += n
    if cursor != end or visited != set(interval):
        return 'incomplete-tiling', []
    return '', interval


def isolate(candidates, local, inbound, absolute, anchors, bodies):
    # Overlay the entire structural ceiling, including rows independently vetoed
    # by role/alias controls. This is a graph overapproximation, never a grant.
    overlay = {s.pc: s.cases for s in candidates}
    columns = ['pc\towner\tarm_sites\tend\tadjacent_jmps\tinbound\tancestors\tstatus\n']
    routes = ['pc\tsource\ttarget\tkind\treaches_guard_or_arm\n']
    nodes = ['pc\tsite\tbytes\tkind\tpredecessors\tsuccessors\n']
    closed = set()
    starts = defaultdict(set)
    for start, _, owner in bodies.rows:
        if owner in local:
            starts[owner].update((start, owner))
    def words(values):
        return ','.join(map(hex, sorted(values)))
    for owner, rows in local.items():
        outgoing, pred = local_graph(rows, overlay)
        for s in candidates:
            if s.owner != owner:
                continue
            why, arm = cut(s, rows, outgoing, pred, absolute[owner], anchors)
            cone = predecessors(pred, (s.pc, s.cmp, s.ja, s.default, *s.cases, *arm))
            for src, dst, kind in sorted(inbound[owner]):
                contact = dst in cone or dst not in rows
                routes.append(f'{s.pc:#x}\t{src:#x}\t{dst:#x}\t{kind}\t{int(contact)}\n')
                if contact:
                    s.veto.add('denied-ingress-contact')
            if why:
                s.veto.add(why)
            if not s.veto:
                closed.add(s.pc)
            # Include even non-callable fragment boundaries. Absolute words are
            # ambiguous by default; only this table's exact own cells are exempt.
            for root in sorted(starts[owner]):
                contact = root in cone
                routes.append(f'{s.pc:#x}\t{root:#x}\t{root:#x}\tentry-or-fragment\t{int(contact)}\n')
                if contact:
                    s.veto.add('entry-or-fragment-contact')
            for src, dst in absolute[owner]:
                if s.table <= src < s.end and src % 4 == 0 and s.cases[(src-s.table)//4] == dst:
                    continue
                if dst in rows:
                    contact = dst in cone
                    routes.append(f'{s.pc:#x}\t{src:#x}\t{dst:#x}\taddress-word\t{int(contact)}\n')
                    if contact:
                        s.veto.add('address-word-contact')
            if not s.veto:
                for a in [s.cmp, s.ja, s.pc, *arm]:
                    n, _, kind, _ = rows[a]
                    nodes.append(f'{s.pc:#x}\t{a:#x}\t{n}\t{kind.decode()}\t{words(pred[a])}\t{words(outgoing[a])}\n')
            state = why or ('held' if s.veto else 'closed')
            columns.append(f'{s.pc:#x}\t{owner:#x}\t{len(arm)}\t{s.end:#x}\t{words(anchors.get(s.end, ()))}\t'
                           f'{len(inbound[owner])}\t{len(cone)}\t{state}\n')
    return closed, {'cuts.tsv': ''.join(columns), 'ingress.tsv': ''.join(routes), 'nodes.tsv': ''.join(nodes)}


def evidence(candidates, rejected, gaps):
    arrivals = ['pc\ttarget\tsource\tvia\trole\n']
    occupancy = ['pc\towner\ttable\tend\tgap_start\tgap_end\tentries\tdistinct\tdefault_repeats\tverdict\n']
    allowed = {}
    for s in candidates:
        for t, src, via, role in sorted(s.arrivals):
            arrivals.append(f'{s.pc:#x}\t{t:#x}\t{src:#x}\t{via}\t{role}\n')
        if s.veto:
            rejected[s.pc] = ','.join(sorted(s.veto))
        else:
            allowed[s.pc] = s.row()
        gap = gaps.enclosing(s.table, s.end) or (0, 0, 0)
        row = [*map(hex, (s.pc, s.owner, s.table, s.end, *gap[:2])), str(len(s.cases)),
               str(len(set(s.cases))), str(s.cases.count(s.default)), rejected.get(s.pc, 'structural')]
        occupancy.append('\t'.join(row) + '\n')
    veto = ['pc\treason\n'] + [f'{pc:#x}\t{why}\n' for pc, why in sorted(rejected.items())]
    return allowed, {'proposed.tsv': HEADER + ''.join(allowed.values()), 'arrivals.tsv': ''.join(arrivals),
                     'occupancy.tsv': ''.join(occupancy), 'veto.tsv': ''.join(veto)}


def subset(raw, allowed):
    lines = set(raw.splitlines(keepends=True))
    selected = {pc for pc, line in allowed.items() if line.encode() in lines}
    require(selected and raw == (HEADER + ''.join(allowed[pc] for pc in sorted(selected))).encode(),
            'not a nonempty ordered canonical subset')
    return selected


def postflight(post, sites, raw, approved, files):
    require((post / 'switches.tsv').read_bytes() == raw, 'switches differ')
    for name in ('gaps.tsv', 'unlisted.bin'):
        sealed(post / name, files[name])
    changes = set()
    with (post / 'sites.tsv').open('rb') as output:
        for old in io.BytesIO(sites):
            new = output.readline()
            if old == new:
                continue
            pc = int(old.partition(b'\t')[0], 16)
            require(pc in approved and old.endswith(b'\tstop\t\tindirect-or-local-branch\n') and
                    new == old.split(b'\tstop\t')[0] + b'\tswitch\t\t\n', 'unexpected ledger delta')
            changes.add(pc)
        require(not output.read(1) and changes == approved, 'incomplete ledger delta')


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root', type=Path, default=Path('.'))
    p.add_argument('--baseline', type=Path)
    p.add_argument('--baseline-sha', default=SITES)
    p.add_argument('--baseline-catalog-sha', default=CATALOG)
    p.add_argument('--emit', action='store_true', help='write private structural reports alongside this file')
    p.add_argument('--approved', type=Path)
    p.add_argument('--approved-sha')
    p.add_argument('--post', type=Path)
    args = p.parse_args()
    require((args.baseline_sha, args.baseline_catalog_sha) == (SITES, CATALOG), 'W32 required')
    require(bool(args.approved) == bool(args.approved_sha) and (not args.post or args.approved), 'approval pin required')
    base = args.baseline or args.root / 'runs/sho-matrix-data-913311e/generated'
    export = args.root / 'runs/sho-script-owners-913311e/export'
    files = json.loads(sealed(base / 'generated.json', CATALOG))['files']
    require(files['sites.tsv'] == SITES, 'inconsistent catalog')
    sites = sealed(base / 'sites.tsv', SITES)
    text, sections = text_bytes(args.root)
    bodies, names = read_owners(export)
    gaps, data = read_gaps(base, files, text)
    candidates, anchors, rejected = discover(sites, text, gaps, bodies, names, data)
    avoid = protected(candidates, anchors, names)
    found, sizes, cells, local, inbound = check_ledger(sites, gaps, candidates, avoid, bodies)
    n, widths = check_listing(export, candidates, found, sizes, avoid, cells, inbound)
    for s in candidates:
        for role, values in [('default', (s.default,)), ('case', s.cases)]:
            for t in values:
                problem = destination(s, t, found, bodies, gaps)
                if problem:
                    s.veto.add(f'{role}-{problem}@{t:#x}')
    structural = HEADER + ''.join(s.row() for s in candidates if not s.veto)
    # Keep the pre-role structural overlay for the independent ingress check.
    graph_rows = [s for s in candidates if not s.veto]
    absolute = address_words(sections, candidates, avoid, cells)
    role_holds(args.root, candidates, bodies)
    closed, certificates = isolate(graph_rows, local, inbound, absolute, anchors, bodies)
    allowed, reports = evidence(candidates, rejected, gaps)
    reports.update(certificates)
    reports['structural.tsv'] = structural
    reports['islands.tsv'] = HEADER + ''.join(s.row() for s in graph_rows if s.pc in closed)
    selected = set()
    if args.approved:
        raw = sealed(args.approved, args.approved_sha)
        selected = subset(raw, allowed)
        if args.post:
            postflight(args.post, sites, raw, selected, files)
    for name, report in reports.items():
        raw = report.encode('ascii')
        if args.emit:
            Path(__file__).with_name(name).write_bytes(raw)
        print(name, report.count('\n') - 1, sha256(raw).hexdigest())
    print(f'{n} sites {widths} selectors {len(names)} owners {len(bodies.rows)} intervals {len(gaps.rows)} gaps')
    print(f'{len(candidates)} shapes {sum(len(s.cases) for s in candidates if not s.veto)} admitted literals')
    print('holds (overlap)', Counter(r.partition('@')[0] for v in rejected.values() for r in v.split(',')))
    print('external subset', len(selected), 'postflight', bool(args.post))


if __name__ == '__main__':
    main()
