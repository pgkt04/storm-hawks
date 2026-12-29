"""Compare a candidate generated client with W10 for unintended new control or service authority.

Reads TSV, C++ table text and PE bytes as data. It never imports the generator, never executes
client code and never approves anything: a clean result only means that no listed hazard was found.
Extent arithmetic and root witnesses belong to ArchiveOwners/verify_owners.py. Source statements
belong to tools/lift/audit_whole.py.
"""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
import hashlib
import json
from pathlib import Path
import re
import struct
import sys

IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
SITES = '32451a8d864a04ca1f88928e0bc534ee89a7d9a5da7791c8e951fba9cc0f3547'
CHECKPOINTS = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
BASE, TEXT = 0x400000, (0x401000, 0x8a37f7)
HEADER = 'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'
NEAR = 'call-unowned-resume', 'call-thunk', 'call-unresolved-entry'
BRANCH_STOP = 'out-of-body-branch'
BLOCK = re.compile(r'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&(?:fn|part|orphan)_([0-9a-f]{8})\},')
EDGE = re.compile(r'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)((?:,FrameAction::(?:open|close),\d+,0x[0-9a-f]+,0x[0-9a-f]+)?)\},')
CLIENT = re.compile(r'static constinit const Program client\{(0x[0-9a-f]+),blocks,edges\};')
FIXED = 'image_data.cpp', 'image_data.json', 'guest_command.hpp', 'observed_header_fields.hpp'


class Bad(ValueError):
    """Malformed or untrusted input: no comparison is possible."""


def need(ok, why):
    if not ok:
        raise Bad(why)


def sha(raw):
    return hashlib.sha256(raw).hexdigest()


def table(raw, fields, where):
    lines = raw.decode('utf-8').replace('\r\n', '\n').split('\n')
    need(lines and lines[-1] == '' and lines[0].split('\t')[:len(fields)] == fields, where + ': header')
    width = len(lines[0].split('\t'))
    for line in lines[1:-1]:
        row = line.split('\t')
        need(len(row) == width, where + ': row width')
        yield row


def addr(text):
    need(re.fullmatch(r'0x[1-9a-f][0-9a-f]*', text), f'bad address {text!r}')
    return int(text, 16)


def load_sites(raw):
    out, last = {}, TEXT[0]
    for va, size, ops, owner, form, kind, target, reason in table(raw, HEADER.split('\t'), 'sites.tsv'):
        pc, n = addr(va), int(size)
        need(last <= pc and 1 <= n <= 15 and pc + n <= TEXT[1], f'sites.tsv: order or overlap at {va}')
        need((kind == 'stop') == bool(reason), f'sites.tsv: stop reason at {va}')
        last = pc + n
        out[pc] = (n, int(ops), addr(owner) if owner else 0, form, kind, addr(target) if target else 0, reason)
    return out


def load_functions(raw):
    out = {}
    for row in table(raw, ['entry_va', 'name', 'thunk', 'name_source', 'body_byte_count', 'inclusive_ranges'], 'functions.tsv'):
        entry = int(row[0], 16)
        need(entry not in out and row[2] in ('0', '1'), 'functions.tsv: duplicate entry or thunk flag')
        out[entry] = (row[1], row[2] == '1', *row[3:6])
    return out


def spans(functions):
    out = []
    for entry, item in functions.items():
        for part in item[-1].split(';'):
            lo, hi = part.split('-')
            out.append((int(lo, 16), int(hi, 16) + 1, entry))
    out.sort()
    need(all(a[1] <= b[0] for a, b in zip(out, out[1:])), 'functions.tsv: overlapping owners')
    return out


class Pe:
    def __init__(self, raw):
        self.raw = raw
        head = struct.unpack_from('<I', raw, 0x3c)[0]
        count, optional = struct.unpack_from('<H', raw, head + 6)[0], struct.unpack_from('<H', raw, head + 20)[0]
        self.sections = {}
        for i in range(count):
            name, _, rva, size, offset = struct.unpack_from('<8sIIII', raw, head + 24 + optional + 40 * i)
            self.sections[name.rstrip(b'\0').decode('ascii')] = (BASE + rva, size, offset)

    def bytes(self, va, n):
        for start, size, offset in self.sections.values():
            if start <= va and va + n <= start + size:
                return self.raw[offset + va - start:offset + va - start + n]
        raise Bad(f'{va:#x}: outside initialized image data')

    def words(self, va, n):
        return struct.unpack(f'<{n}I', self.bytes(va, 4 * n))


def handlers(pe):
    """Handler addresses from FuncInfo, SEH4 scope tables and FS:[0] installers. Data only."""
    out = defaultdict(set)

    def put(va, role):
        if TEXT[0] <= va < TEXT[1]:
            out[va].add(role)

    start, size, _ = pe.sections['.rdata']
    for i, word in enumerate(pe.words(start, size // 4)):
        if not 0x19930520 <= word <= 0x19930522:
            continue
        _, states, unwind, tries, blocks = pe.words(start + 4 * i, 5)
        need(states < 5000 and tries < 500, 'implausible FuncInfo')
        for k in range(states):
            put(pe.words(unwind + 8 * k, 2)[1], 'unwind')
        for k in range(tries):
            *_, catches, first = pe.words(blocks + 20 * k, 5)
            for j in range(catches):
                put(pe.words(first + 16 * j, 4)[3], 'catch')
    start, size, offset = pe.sections['.text']
    text = pe.raw[offset:offset + TEXT[1] - TEXT[0]]
    for m in re.finditer(rb'\x68(....)\x64\xa1\0\0\0\0', text, re.S):
        put(int.from_bytes(m[1], 'little'), 'registered')
    return dict(out)


def scope_handlers(pe, opens):
    """PUSH scope-table; CALL SEH4-open. Only the leading well-formed records are read."""
    out = defaultdict(set)
    for site in opens:
        raw = pe.bytes(site - 5, 5)
        need(raw[0] == 0x68, f'{site:#x}: no scope-table push')
        at, index = int.from_bytes(raw[1:], 'little') + 16, 0
        while True:
            level, filt, body = pe.words(at + 12 * index, 3)
            good = (level == 0xfffffffe or level < index) and TEXT[0] <= body < TEXT[1] and (
                not filt or TEXT[0] <= filt < TEXT[1])
            if not good:
                break
            for va in (filt, body):
                if va:
                    out[va].add('scope')
            index += 1
        need(index, f'{site:#x}: empty scope table')
    return dict(out)


def load_program(text):
    entry = CLIENT.findall(text)
    need(len(entry) == 1, 'program.cpp: client table')
    a, b = text.find('const Block blocks[] = {'), text.find('const std::array<CallEdge,')
    end = text.find('static constinit const Program client')
    need(0 < a < b < end, 'program.cpp: table order')

    def body(lo, hi, form, where):
        rows = [r for r in text[lo:hi].split('\n')[1:] if r.startswith('{')]
        parsed = [form.fullmatch(r) for r in rows]
        need(rows and all(parsed), 'program.cpp: unparsed ' + where)
        return [m.groups() for m in parsed]
    blocks = [(int(lo, 16), int(hi, 16), int(owner, 16), int(name, 16)) for lo, hi, owner, name in body(a, b, BLOCK, 'block')]
    edges = {(int(s, 16), int(t, 16), int(r, 16)): frame for s, t, r, frame in body(b, end, EDGE, 'edge')}
    return int(entry[0], 16), blocks, edges


class Gate:
    def __init__(self, old, new, functions, old_functions, roots, denied, handler, grants, transfers, lowered):
        self.old, self.new = old, new
        self.functions, self.before = functions, old_functions
        self.roots, self.denied, self.handler = roots, denied, handler
        self.grants, self.transfers, self.lowered = grants, transfers, lowered
        self.thunks = {va for va, item in functions.items() if item[1]}
        self.fresh = functions.keys() - old_functions.keys()
        # A checkpoint guards one site. The callee remains reachable from every other caller, so
        # a new edge into it is reported even though the generator admits it.
        self.callees = {old[va][5] for va in denied if va in old and old[va][5]}
        self.findings, self.stats = [], Counter()
        self.used, self.incoming, self.out = set(), [], defaultdict(set)

    def fail(self, rule, va, why):
        self.findings.append((rule, hex(va) if va else '', why))

    def owner(self, va):
        row = self.new.get(va)
        return row[2] if row else 0

    def imported(self, row):
        """Name behind an explicit W10 import stop, directly or through its own thunk."""
        if row[6].startswith('import:'):
            return row[6][7:]
        if row[3] == 'CALL' and row[6] == 'call-thunk':
            thunk = self.old.get(row[5])
            return thunk[6].partition(':')[2] if thunk and thunk[6].startswith('import:') else None
        return None

    def expected(self, va, row, owner):
        """Kind and reason for an unchanged instruction under new ownership, derived apart from the generator."""
        size, _, home, form, kind, target, reason = row
        if va in self.denied:
            return kind, reason
        if form == 'CALL' and target and (kind == 'call' or reason in NEAR):
            if target not in self.functions:
                return 'stop', 'call-unresolved-entry'
            if target in self.denied:
                return 'stop', 'call-offline-boundary'
            if target in self.thunks:
                return 'stop', 'call-thunk'
            if not owner or self.owner(va + size) != owner:
                return 'stop', 'call-unowned-resume'
            return 'call', ''
        if target and form.startswith('J') and (kind == 'branch' or reason == BRANCH_STOP):
            inside = self.owner(target) == owner and target in self.new
            tail = (form == 'JMP' and owner and self.owner(target) == target
                    and target not in self.thunks and target not in self.denied)
            return ('branch', '') if inside or tail else ('stop', BRANCH_STOP)
        return kind, reason

    def grant(self, va, row, old):
        """An added local service needs one exact reviewed row; a slot-wide service name is not enough."""
        item = self.grants.get(va)
        if item is None:
            self.fail('service-expansion', va, f'{row[3]} became a local service without a site grant')
            return
        self.used.add(va)
        name = self.imported(old)
        if name is not None and name != item[1]:
            self.fail('service-binding', va, f'W10 names {name}, grant names {item[1]}')
        elif name is None:
            self.fail('service-binding', va, 'W10 has no import stop to bind this grant to')

    def rows(self):
        for va in self.old.keys() - self.new.keys():
            self.fail('lost-row', va, 'W10 instruction is absent')
        for va, row in self.new.items():
            size, _, owner, form, kind, target, reason = row
            old = self.old.get(va)
            if old is None:
                # W13 changes ownership only. A new decode needs its own listing review first.
                self.fail('candidate-only-row', va, f'{form} is not a W10 instruction start')
            elif old != row:
                self.changed(va, old, row)
            else:
                self.stats['unchanged'] += 1
                want = self.expected(va, old, owner)
                if want != (kind, reason) and va not in self.grants:
                    self.fail('stale-transfer', va, f'expected {want}, still {(kind, reason)}')
            self.transfer(va, row, old)

    def changed(self, va, old, row):
        owner, form, kind, reason = row[2], row[3], row[4], row[6]
        if (old[:2], old[3], old[5]) != (row[:2], row[3], row[5]):
            self.fail('instruction-changed', va, 'size, op count, mnemonic or static target differs')
            return
        if owner != old[2]:
            self.stats['newly-owned'] += 1
            if old[2] or owner not in self.fresh:
                self.fail('owner-changed', va, f'{old[2]:#x} -> {owner:#x}')
        if va in self.denied and (old[4], old[6]) != (kind, reason):
            self.fail('checkpoint', va, f'{old[6]} -> {kind}:{reason}')
            return
        want = self.expected(va, old, owner)
        if want == (kind, reason):
            self.stats[f'{old[4]}:{old[6].partition(":")[0]} -> {kind}:{reason.partition(":")[0]}'] += (old[4], old[6]) != want
            return
        if kind == 'service' and old[4] == 'stop':
            self.stats['new-service'] += 1
            self.grant(va, row, old)
        elif not row[5] and form in ('CALL', 'JMP') and kind != 'stop':
            self.fail('indirect-permission', va, f'computed {form}: {old[6]} -> {kind}')
        elif kind == 'native' and form in self.lowered and old[4] == 'stop' and old[6] == 'instruction:' + form:
            self.stats['lowered:' + form] += 1
        else:
            self.fail('transfer-rule', va, f'expected {want}, got {(kind, reason)}')

    def transfer(self, va, row, old):
        owner, kind, target = row[2], row[4], row[5]
        if kind not in ('call', 'branch', 'initializer') or not target:
            return
        home = self.owner(target)
        if not owner or home == owner and kind == 'branch':
            return
        if home == owner and target != owner:
            self.fail('transfer-rule', va, 'direct call into its own interior')
        was = old is not None and old[2] and old[4] == kind
        # W10 already holds four direct calls to __finally bodies; only additions are hazards.
        if target in self.handler and target != owner and not was:
            self.fail('handler-transfer', va, f'direct edge into {"/".join(sorted(self.handler[target]))} {target:#x}')
        if owner in self.fresh and home in self.fresh:
            self.out[owner].add(home)
        elif home in self.fresh:
            self.incoming.append((va, owner, target, kind))
        if target in self.callees and not was:
            self.fail('checkpoint-bypass', va, f'new {kind} reaches gated callee {target:#x}')

    def owner_map(self):
        """Bind candidate rows to the reviewed map; ArchiveOwners sees that map but never these rows."""
        ranges = spans(self.functions)
        starts = [item[0] for item in ranges]
        for va, row in self.new.items():
            end = va + row[0]
            i = bisect_right(starts, end - 1) - 1
            owner = ranges[i][2] if i >= 0 and va < ranges[i][1] else 0
            if owner != row[2] or owner and not ranges[i][0] <= va < end <= ranges[i][1]:
                self.fail('owner-map', va, f'row owner {row[2]:#x}, reviewed map {owner:#x}')
            # A dropped terminal instruction still tiles, so look for bodies left open.
            if row[2] in self.fresh and self.owner(end) != row[2] and (
                    row[4] in ('native', 'service') or row[4] == 'branch' and row[3] != 'JMP'):
                self.fail('open-body', va, 'new owner falls through past its extent')

    def ownership(self):
        for va in self.before.keys() - self.functions.keys():
            self.fail('lost-owner', va, 'W10 owner is absent')
        for va in self.before.keys() & self.functions.keys():
            if self.before[va] != self.functions[va]:
                self.fail('owner-metadata', va, 'name, thunk flag or ranges changed')
        for va in sorted(self.fresh):
            row = self.new.get(va)
            if va not in self.roots:
                self.fail('unlisted-root', va, 'new owner has no manifest row')
            if row is None or row[2] != va:
                self.fail('entry-row', va, 'entry is not the first instruction of its owner')
            elif row[3] == 'JMP' and not row[5] and va not in self.thunks:
                self.fail('thunk-shape', va, 'computed jump at entry is not marked as a thunk')
            if va in self.handler:
                self.fail('handler-root', va, '/'.join(sorted(self.handler[va])) + ' is not a method root')
            if va in self.denied:
                self.fail('checkpoint-root', va, 'entry is a checkpoint')
        for va, roles in self.handler.items():
            before, after = self.old.get(va), self.new.get(va)
            if before and after and before[2] != after[2]:
                self.fail('handler-owner', va, f'{"/".join(sorted(roles))} moved to {after[2]:#x}')
        for va in self.roots & self.before.keys():
            self.fail('existing-root', va, 'manifest entry was already an owner')

    def reach(self):
        """New owners named by existing owners, then by those owners. Everything else is dormant."""
        sites = {va for va, *_ in self.incoming}
        for va, owner, target, kind in self.incoming:
            if self.transfers.get(va) != (owner, target, kind):
                self.fail('incoming-transfer', va, f'existing owner {owner:#x} gains {kind} to new {target:#x}')
        for va in self.transfers.keys() - sites:
            self.fail('unused-transfer', va, 'reviewed transfer was not generated')
        for va in self.grants.keys() - self.used:
            self.fail('unused-grant', va, 'reviewed service was not generated')
        for form in sorted(f for f in self.lowered if not self.stats['lowered:' + f]):
            self.fail('unused-lowering', 0, form)
        todo = {target for _, _, target, _ in self.incoming}
        seen = set()
        while todo:
            va = todo.pop()
            seen.add(va)
            todo |= self.out[va] - seen
        return seen

    def program(self, before, after):
        entry, blocks, edges = after
        if entry != before[0]:
            self.fail('program-entry', entry, 'entry changed')
        wanted = {(va, row[5], va + row[0]) for va, row in self.new.items() if row[4] in ('call', 'initializer')}
        for site, target, _ in sorted(wanted ^ edges.keys()):
            self.fail('edge-table', site, f'edge to {target:#x} and site kind disagree')
        frames = [{key: frame for key, frame in part.items() if frame} for part in (before[2], edges)]
        for key in frames[0].keys() ^ frames[1].keys() | {k for k in frames[0].keys() & frames[1].keys() if frames[0][k] != frames[1][k]}:
            self.fail('frame-edge', key[0], 'guarded frame action differs')
        starts, last = [b[0] for b in blocks], 0
        for lo, hi, _, name in blocks:
            if not last <= lo < hi or name != lo:
                self.fail('block-table', lo, 'overlap, order or symbol')
            last = hi
        for va, row in self.new.items():
            i = bisect_right(starts, va) - 1
            if i < 0 or va + row[0] > blocks[i][1] or blocks[i][2] != row[2]:
                self.fail('block-table', va, 'row and block owner differ')


def load_grants(raw):
    out = {}
    for va, service, name in table(raw, ['va', 'service', 'import'], 'grants'):
        need(addr(va) not in out and service and '!' in name, 'grants: row')
        out[addr(va)] = service, name
    return out


def load_transfers(raw):
    out = {}
    for va, owner, target, kind in table(raw, ['va', 'owner', 'target', 'kind'], 'transfers'):
        need(addr(va) not in out and kind in ('call', 'branch'), 'transfers: row')
        out[addr(va)] = addr(owner), addr(target), kind
    return out


def services(gate, before, after):
    old, new = load_grants(before), load_grants(after)
    for va in old.keys() - new.keys() | {va for va in old.keys() & new.keys() if old[va] != new[va]}:
        gate.fail('service-ledger', va, 'W10 service row lost or changed')
    for va in new.keys() - old.keys():
        if gate.grants.get(va) != new[va]:
            gate.fail('service-ledger', va, f'ungranted {new[va][0]} for {new[va][1]}')
    kinds = {va for va, row in gate.new.items() if row[4] == 'service'}
    for va in kinds ^ new.keys():
        gate.fail('service-ledger', va, 'site kind and ledger disagree')


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--baseline', type=Path, required=True, help='W10 generated directory')
    p.add_argument('--candidate', type=Path, required=True, help='candidate generated directory')
    p.add_argument('--image', type=Path, required=True, help='original PE, read as bytes')
    p.add_argument('--checkpoints', type=Path, required=True, help='tools/offline/checkpoints.tsv')
    p.add_argument('--owners', type=Path, required=True, help='functions.tsv export used to generate the candidate')
    p.add_argument('--owner-receipt', type=Path, help='JSON printed by verify_owners.py; required when an owner is new')
    p.add_argument('--roots', type=Path, help='manifest TSV whose first column is entry; omit when no owner is new')
    p.add_argument('--grants', type=Path, help='reviewed TSV: va, service, import')
    p.add_argument('--transfers', type=Path, help='reviewed TSV: va, owner, target, kind')
    p.add_argument('--lowered', action='append', default=[], metavar='MNEMONIC', help='declared new instruction lowering')
    p.add_argument('--baseline-sha', default=SITES, help='sites.tsv digest; default W10')
    p.add_argument('--limit', type=int, default=40, help='examples printed per rule')
    args = p.parse_args(argv)
    try:
        raw = {(side, name): (getattr(args, side) / name).read_bytes() for side in ('baseline', 'candidate')
               for name in ('sites.tsv', 'functions.tsv', 'services.tsv', 'program.cpp')}
        need(sha(raw['baseline', 'sites.tsv']) == args.baseline_sha, 'baseline sites.tsv digest')
        image, policy = args.image.read_bytes(), args.checkpoints.read_bytes().replace(b'\r\n', b'\n')
        need(sha(image) == IMAGE, 'image digest')
        need(sha(policy) == CHECKPOINTS, 'checkpoint digest')
        denied = {int(r['primary_va'], 16) for r in csv.DictReader(policy.decode('ascii').splitlines(), delimiter='\t')
                  if r['image'] == 'sho' and r['if_presented'] in ('gated', 'unsupported')}
        roots = set()
        if args.roots:
            for row in table(args.roots.read_bytes(), ['entry'], 'roots'):
                need(addr(row[0]) not in roots, 'roots: duplicate')
                roots.add(addr(row[0]))
        old, new = (load_sites(raw[side, 'sites.tsv']) for side in ('baseline', 'candidate'))
        before, after = (load_program(raw[side, 'program.cpp'].decode('ascii')) for side in ('baseline', 'candidate'))
        pe = Pe(image)
        handler = handlers(pe)
        for va, roles in scope_handlers(pe, [k[0] for k, frame in before[2].items() if 'open' in frame]).items():
            handler[va] = handler.get(va, set()) | roles
        gate = Gate(old, new, *(load_functions(raw[side, 'functions.tsv']) for side in ('candidate', 'baseline')),
                    roots, denied, handler,
                    load_grants(args.grants.read_bytes()) if args.grants else {},
                    load_transfers(args.transfers.read_bytes()) if args.transfers else {}, set(args.lowered))
        owners = args.owners.read_bytes()
        if load_functions(owners) != gate.functions:
            gate.fail('owner-map', 0, 'generated functions.tsv differs from --owners')
        if args.owner_receipt:
            receipt = json.loads(args.owner_receipt.read_bytes())
            bound = {'new': sha(owners), 'sites': args.baseline_sha, 'proposed': sha(args.roots.read_bytes()) if args.roots else ''}
            if receipt.get('status') != 'PASS_OWNER_METADATA_ONLY' or any(receipt['sha256'].get(k) != v for k, v in bound.items()):
                gate.fail('owner-receipt', 0, 'receipt does not cover this map, baseline and manifest')
            delta = ''.join(f'{va:#x}\t{row[0]}\t{row[2]:#x}\n' for va, row in sorted(new.items())
                            if va not in old or old[va][2] != row[2])
            if receipt.get('expected_owner_delta_sha256') != sha(('va\tsize\towner\n' + delta).encode('ascii')):
                gate.fail('owner-receipt', 0, 'changed row owners differ from the receipt')
        elif gate.fresh:
            gate.fail('owner-receipt', 0, 'new owners without a verify_owners.py receipt')
        gate.owner_map()
        gate.ownership()
        gate.rows()
        gate.program(before, after)
        services(gate, raw['baseline', 'services.tsv'], raw['candidate', 'services.tsv'])
        for name in FIXED:
            sides = [path.read_bytes() if path.is_file() else None for path in (args.baseline / name, args.candidate / name)]
            if sides[0] != sides[1]:
                gate.fail('fixed-input', 0, name)
        exposed = gate.reach()
    except (OSError, ValueError, KeyError, struct.error) as exc:
        print(json.dumps({'status': 'refused', 'error': str(exc)}))
        return 2
    counts, shown = Counter(rule for rule, _, _ in gate.findings), defaultdict(list)
    for rule, va, why in sorted(gate.findings):
        if len(shown[rule]) < args.limit:
            shown[rule].append([va, why])
    print(json.dumps({
        'status': 'hazards' if gate.findings else 'no-listed-hazard', 'approval': False,
        'inputs': {'owners': sha(owners), **{f'{side}/{name}': sha(data) for (side, name), data in raw.items()}},
        'new_owners': len(gate.fresh), 'exposed_new_owners': [hex(v) for v in sorted(exposed)],
        'dormant_new_owners': len(gate.fresh - exposed),
        'skipped_roots': [hex(v) for v in sorted(gate.roots - gate.functions.keys())], 'handlers': len(handler),
        'gated_callees': len(gate.callees), 'rows': {k: v for k, v in sorted(gate.stats.items()) if v},
        'findings': dict(sorted(counts.items())), 'examples': shown}, indent=1))
    return 1 if gate.findings else 0


if __name__ == '__main__':
    sys.exit(main())
