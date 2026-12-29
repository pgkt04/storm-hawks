"""Propose metadata only, using fixed W6/W10 evidence. Never imports or runs the input."""
import argparse
from array import array
from bisect import bisect_left, bisect_right
from collections import Counter, defaultdict
from dataclasses import dataclass
import gzip
import hashlib
import itertools
import json
from pathlib import Path
import re
import struct


PINS = {
    'image': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'w6_owners': 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3',
    'w6_recovered': 'bf5527da307a2cef0a0f4bda51642c63e2cd487dc923fd7e8551b411a7b3553b',
    'w6_stream': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    'w10_owners': '54db2dd2d75f777a745dc45748e2a3d94837923031ff091a2460a47e9afb3375',
    'w10_sites': '32451a8d864a04ca1f88928e0bc534ee89a7d9a5da7791c8e951fba9cc0f3547',
}
TSV = 'entry\tcell\trun_start\trun_end\tknown\treason\n'
REASON = 'referenced-rdata-method-run'
REF_REG = ('eax', 'ecx', 'edx', 'ebx', 'esp', 'ebp', 'esi', 'edi')
EDGES = re.compile(rb'\["(BRANCH|CBRANCH|CALL)",null,\[\["ram",([0-9]+),4\]')
LITERAL = re.compile(rb'\["(?:ram|const)",([0-9]+),4\]')
BRANCH, COND, DIRECT_CALL = 1, 2, 3
EDGE_CODE = {b'BRANCH': BRANCH, b'CBRANCH': COND, b'CALL': DIRECT_CALL}


def require(ok, msg):
    if not ok:
        raise ValueError(msg)


def hx(value):
    return hex(value)


def write_json(path, value):
    path.write_text(json.dumps(value, indent=2, sort_keys=True) + '\n', encoding='utf-8', newline='\n')


def fingerprint(path):
    with path.open('rb') as f:
        digest = hashlib.sha256()
        for chunk in iter(lambda: f.read(1 << 20), b''):
            digest.update(chunk)
        return digest.hexdigest()


@dataclass(frozen=True)
class Section:
    name: str
    start: int
    end: int   # exclusive: both mapped and initialized
    offset: int
    flags: int

    def offset_of(self, va):
        return self.offset + va - self.start


class Image:
    def __init__(self, raw):
        self.raw = raw
        require(raw[:2] == b'MZ', 'not MZ')
        pe = struct.unpack_from('<I', raw, 60)[0]
        require(raw[pe:pe + 4] == b'PE\0\0', 'not PE')
        machine, count = struct.unpack_from('<HH', raw, pe + 4)
        size = struct.unpack_from('<H', raw, pe + 20)[0]
        opt = pe + 24
        require(machine == 0x14c and struct.unpack_from('<H', raw, opt)[0] == 0x10b, 'not PE32/i386')
        self.base = struct.unpack_from('<I', raw, opt + 28)[0]
        self.sections = {}
        for i in range(count):
            name, vs, va, sz, off, flags = struct.unpack_from('<8sIIII12xI', raw, opt + size + 40*i)
            name = name.rstrip(b'\0').decode('ascii'); first = self.base + va
            require(name not in self.sections and off + sz <= len(raw), 'ambiguous or truncated PE section')
            self.sections[name] = Section(name, first, first + min(vs, sz), off, flags)
        self.text, self.ro = self.sections['.text'], self.sections['.rdata']
        require(self.text.flags & 0xe0000020 == 0x60000020, 'not RX code')
        require(self.ro.flags & 0xe0000040 == 0x40000040, 'not R-only initialized data')
        ndir = struct.unpack_from('<I', raw, opt + 92)[0]
        require(ndir <= (size - 96)//8, 'truncated data directories')
        self.directories = []
        for i in range(ndir):
            rva, n = struct.unpack_from('<II', raw, opt + 96 + 8*i)
            if rva and n and i != 4:  # certificate directory uses file offsets
                self.directories.append((self.base+rva, self.base+rva+n))

    def code(self, va, n):
        s = self.text
        require(s.start <= va <= va+n <= s.end, 'instruction outside initialized text')
        p = s.offset_of(va)
        return self.raw[p:p+n]

    def word(self, s, va):
        return struct.unpack_from('<I', self.raw, s.offset_of(va))[0]

    def runs(self):
        ro, t = self.ro, self.text
        start = None; cells = []
        for a in range((ro.start+3) & ~3, ro.end-3, 4):
            v = self.word(ro, a)
            if t.start <= v < t.end:
                if start is None:
                    start = a
                cells.append(v)
            elif start is not None:
                yield start, cells
                start = None; cells = []
        if start is not None:
            yield start, cells


class Owners:
    def __init__(self, w6, w10, recovered):
        self.by_entry = {}; self.thunks = set(); self.initializers = set()
        with recovered.open('rb') as f:
            require(next(f).rstrip(b'\r\n') == b'va\tkind\tdisposition', 'unexpected recovered schema')
            for l in f:
                a, kind, _ = l.rstrip(b'\r\n').split(b'\t')
                if kind == b'initializer':
                    self.initializers.add(int(a, 16))
        ranges = []
        with w6.open('rb') as f, w10.open('rb') as g:
            h = next(f).rstrip(b'\r\n').split(b'\t'); ghead = next(g).rstrip(b'\r\n').split(b'\t')
            require(h == b'entry_va name thunk name_source body_byte_count inclusive_ranges'.split() and ghead[:6] == h, 'owner schema')
            for l, r in itertools.zip_longest(f, g):
                require(l is not None and r is not None, 'owner count differs')
                v = l.rstrip(b'\r\n').split(b'\t'); w = r.rstrip(b'\r\n').split(b'\t')
                require(len(v) == 6 and w[:6] == v, 'W10 owner differs from W6')
                entry = int(v[0], 16); rr = []
                if v[2] == b'1':
                    self.thunks.add(entry)
                for item in v[5].split(b';'):
                    lo, hi = (int(x, 16) for x in item.split(b'-'))
                    require(lo <= hi, 'inverted owner range'); rr.append((lo, hi+1)); ranges.append((lo, hi+1))
                require(entry not in self.by_entry, 'duplicate owner'); self.by_entry[entry] = rr
        ranges.sort(); self.lo = array('I'); self.until = array('I'); last = 0
        for a, b in ranges:
            last = max(last, b); self.lo.append(a); self.until.append(last)

    def declared(self, a, b):
        """Any overlap with any declared byte in [a,b), including disjoint owner ranges."""
        i = bisect_left(self.lo, b) - 1
        return i >= 0 and self.until[i] > a

    def contains(self, owner, a, b):
        return any(lo <= a and b <= hi for lo, hi in self.by_entry.get(owner, ()))


def table_store(raw, value, ops):
    """Whitelisted C7 /0 [non-stack base + nonnegative literal offset], imm32.

    Match annotations structurally, including register/temporary linkage. No P-Code evaluation.
    """
    if len(raw) not in (6, 7, 10) or raw[0] != 0xc7 or int.from_bytes(raw[-4:], 'little') != value:
        return None
    mod, sub, reg = raw[1] >> 6, (raw[1] >> 3) & 7, raw[1] & 7
    if sub != 0 or reg in (4, 5) or mod >= 3 or len(raw) != (6, 7, 10)[mod]:
        return None
    disp = int.from_bytes(raw[2:-4], 'little', signed=True)
    if disp < 0:
        return None
    base = ['register', 4*reg, 4]
    if disp:
        if len(ops) != 3:
            return None
        add, copy, store = ops
        if (add[0] != 'INT_ADD' or not temp4(add[1]) or
                add[2] != [['const', disp, 4], base]):
            return None
        dest = add[1]
    else:
        if len(ops) != 2:
            return None
        copy, store = ops; dest = base
    if (copy[0] != 'COPY' or not temp4(copy[1]) or copy[2] != [['const', value, 4]] or
            copy[1] == dest or store != ['STORE', None, [['space', 'ram', 0], dest, copy[1]]]):
        return None
    return reg, disp


def temp4(node):
    return isinstance(node, list) and len(node) == 3 and node[0] == 'unique' and node[2] == 4


class Sites:
    def __init__(self, image, owners, stream, checkpoint, cell_addrs):
        self.pc = array('I'); self.length = bytearray(); self.owner = array('I'); self.type_id = array('H')
        self.to = array('I'); self.form = []; forms = {}; self.edge_type = bytearray(); self.edge_to = array('I')
        self.control = bytearray(); self.incoming = defaultdict(list); self.refs = defaultdict(list); self.inside_mark = set()
        self.ignored_ref_forms = Counter(); self.literal_sources = defaultdict(set); prev = image.text.start
        self.import_jumps = set()
        with gzip.open(stream, 'rb') as f, checkpoint.open('rb') as g:
            require(next(g).strip() == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason', 'site schema')
            for l, r in itertools.zip_longest(f, g):
                require(l is not None and r is not None, 'unpaired W6/W10 instruction')
                p, z, m, ops = l.split(b',', 3); a = int(p[1:]); size = int(z); mnemonic = m[1:-1]
                va, n, nops, own, mm, kind, target, reason = r.rstrip(b'\r\n').split(b'\t')
                require((a, size, mnemonic) == (int(va, 16), int(n), mm), 'W6/W10 instruction does not agree')
                require(prev <= a and 1 <= size <= 15 and a+size <= image.text.end, 'invalid instruction interval')
                prev = a + size; owner = int(own, 16) if own else 0
                self.pc.append(a); self.length.append(size); self.owner.append(owner); self.to.append(int(target, 16) if target else 0)
                key = (mnemonic, kind, reason)
                if key not in forms:
                    forms[key] = len(self.form); self.form.append(key)
                self.type_id.append(forms[key]); ec = 0; edge_target = 0
                if b'["ram",' in ops:
                    for match in EDGES.finditer(ops):
                        tag = EDGE_CODE[match[1]]; dest = int(match[2]); self.incoming[dest].append((a,tag))
                        ec = 255 if ec else tag; edge_target = dest
                self.edge_type.append(ec); self.edge_to.append(edge_target)
                self.control.append((1 if b'["CALLIND",' in ops else 0) | (2 if b'["BRANCHIND",' in ops else 0) |
                                    (4 if b'["RETURN",' in ops else 0) | (8 if int(nops) == 0 else 0))
                if size >= 4:
                    # An aligned cell referenced by a literal operand of a real listed
                    # instruction may start another object. Raw substring or arbitrary
                    # P-Code constant alone is not even used for this conservative veto.
                    for match in LITERAL.finditer(ops):
                        literal = int(match[1])
                        if literal in cell_addrs and literal.to_bytes(4,'little') in image.code(a,size):
                            self.literal_sources[literal].add(a); self.inside_mark.add(literal)
                if mnemonic == b'JMP' and size == 6 and image.code(a,2) == b'\xff\x25':
                    self.import_jumps.add(a)
                if mnemonic != b'MOV' or size < 6:
                    continue
                offset = image.text.offset_of(a)
                if image.raw[offset] != 0xc7:
                    continue
                value = struct.unpack_from('<I', image.raw, offset+size-4)[0]
                if value not in cell_addrs:
                    continue
                # Also veto nested table starts suggested by immediate stores that are
                # NOT eligible as a positive base witness, including stack forms.
                if image.raw[offset+1] & 0x38 or image.raw[offset+1] >> 6 == 3:
                    continue
                self.inside_mark.add(value)
                if not owner or kind != b'native' or not owners.contains(owner, a, a+size):
                    self.ignored_ref_forms['not-native-in-declared-owner'] += 1; continue
                raw = image.raw[offset:offset+size]; row_ops = json.loads(l)[3]
                shape = table_store(raw, value, row_ops)
                if shape is None or len(row_ops) != int(nops):
                    self.ignored_ref_forms['not-whitelisted-base-store'] += 1; continue
                reg, disp = shape
                self.refs[value].append({'pc': hx(a), 'owner': hx(owner), 'bytes': raw.hex(), 'base_register': REF_REG[reg],
                                         'field_offset': disp, 'pcode': row_ops})
        self.edge_destinations = sorted(self.incoming)

    def index(self, va):
        i = bisect_left(self.pc, va)
        return i if i < len(self.pc) and self.pc[i] == va else -1

    def rowform(self, i):
        return self.form[self.type_id[i]]

    def exact_owner_entry(self, owners, target):
        k = self.index(target)
        return (k >= 0 and self.owner[k] == target and self.rowform(k)[1] != b'data' and
                owners.contains(target,target,target+self.length[k]))

    def classify(self, owners, target):
        if target in owners.initializers:
            return 'initializer-target'
        if target in owners.thunks or target in self.import_jumps:
            return 'thunk-or-absolute-jump'
        i = self.index(target)
        if i < 0:
            j = bisect_left(self.pc, target)-1
            if j >= 0 and target < self.pc[j]+self.length[j]:
                return 'mid-instruction'
            return 'unlisted-text-byte'
        if self.rowform(i)[1] == b'data':
            return 'data-site'
        if target in owners.by_entry:
            if self.owner[i] == target and owners.contains(target, target, target+self.length[i]):
                return 'known-entry'
            return 'inconsistent-known-start'
        if self.owner[i] or owners.declared(target, target+self.length[i]):
            return 'inside-existing-owner'
        if target & 15:
            return 'unaligned-ownerless-start'
        return 'listed-ownerless-start'


def ascii_word(v):
    b = v.to_bytes(4, 'little')
    return b[3] == 0 and all(0x20 <= x < 0x7f for x in b[:3])


def ambiguous_text(v):
    b = v.to_bytes(4, 'little')
    return ascii_word(v) or (b[1] == b[3] == 0 and 0x20 <= b[0] < 0x7f and 0x20 <= b[2] < 0x7f)


def corroborated(refs):
    by_offset = defaultdict(set)
    for ref in refs:
        by_offset[ref['field_offset']].add(ref['owner'])
    return any(len(owners) >= 2 for owners in by_offset.values())


def relative_edge(raw, a):
    if len(raw) == 2 and (raw[0] == 0xeb or 0x70 <= raw[0] <= 0x7f):
        kind, disp = (BRANCH if raw[0] == 0xeb else COND), raw[1:]
    elif len(raw) == 5 and raw[0] in (0xe8, 0xe9):
        kind, disp = (DIRECT_CALL if raw[0] == 0xe8 else BRANCH), raw[1:]
    elif len(raw) == 6 and raw[0] == 0x0f and 0x80 <= raw[1] <= 0x8f:
        kind, disp = COND, raw[2:]
    else:
        return None
    return kind, a + len(raw) + int.from_bytes(disp, 'little', signed=True)


def terminal(image, owners, sites, i):
    """Narrow structural terminators only. A tail JMP must name an existing exact entry."""
    a = sites.pc[i]; raw = image.code(a, sites.length[i]); m,k,r = sites.rowform(i)
    if (m == b'RET' and k == b'ret' and sites.control[i] == 4 and
            (raw == b'\xc3' or len(raw) == 3 and raw[0] == 0xc2)):
        return 'near-ret'
    if m == b'JMP' and (k == b'branch' or (k,r) == (b'stop',b'out-of-body-branch')):
        edge = relative_edge(raw, a); t = sites.edge_to[i]
        if (edge == (BRANCH,t) and sites.edge_type[i] == BRANCH and sites.control[i] == 0 and sites.to[i] in (0,t) and
                t in owners.by_entry and sites.classify(owners,t) == 'known-entry'):
            return 'direct-tail-to-existing-entry'
    return None


def padding(image, a, b):
    return 0 <= b-a <= 15 and image.code(a,b-a) == b'\xcc'*(b-a)


def reject(tag, **detail):
    return tag, detail


def body(image, owners, sites, entry, boundaries):
    i = sites.index(entry); n = len(sites.pc)
    if i <= 0 or sites.classify(owners,entry) != 'listed-ownerless-start':
        return reject('not-new-listed-start')
    p = sites.pc[i-1]; pe = p + sites.length[i-1]; prior = terminal(image, owners, sites, i-1)
    if prior is None or not padding(image,pe,entry):
        return reject('no-isolated-left-boundary', prior_pc=hx(p), prior_end=hx(pe))
    if sites.rowform(i)[0] in (b'NOP',b'INT3'):
        return reject('padding-or-trap-at-start')
    j = i; kind_end = None
    while j < n:
        a = sites.pc[j]; e = a + sites.length[j]
        if e-entry > 16384:
            return reject('unbounded-extent')
        if sites.owner[j] or (j > i and a in boundaries):
            return reject('crosses-owner-or-another-anchor', pc=hx(a))
        if j+1 == n:
            return reject('no-right-boundary')
        b = sites.pc[j+1]
        if b != e or b in boundaries or sites.owner[j+1]:
            kind_end = terminal(image,owners,sites,j)
            if kind_end is None or not padding(image,e,b) or not (b in boundaries or (b != e and b % 16 == 0)):
                return reject('partial-or-open-right-boundary', pc=hx(a), next_pc=hx(b))
            break
        j += 1
    end = sites.pc[j] + sites.length[j]
    if owners.declared(entry,end):
        return reject('body-overlaps-declared-range')
    branch_edges = []; stops = []; calls = []; posts = []; internal_targets = set(); returns = []
    for k in range(i,j+1):
        a = sites.pc[k]; size = sites.length[k]; e = a + size; m,kind,reason = sites.rowform(k)
        ec,t = sites.edge_type[k], sites.edge_to[k]; ctrl = sites.control[k]; target = sites.to[k]
        if kind == b'stop':
            stops.append({'pc': hx(a), 'mnemonic': m.decode(), 'reason': reason.decode()})
        if ctrl & 8 or kind == b'data':
            return reject('empty-or-data-in-body', pc=hx(a))
        if m == b'RET' and terminal(image,owners,sites,k) == 'near-ret' and not ec:
            returns.append(hx(a))
            if k < j:
                posts.append(e)
        elif ec in (BRANCH,COND) and ctrl == 0 and kind in (b'branch', b'stop'):
            edge = relative_edge(image.code(a,size),a)
            if edge != (ec,t) or target not in (0,t):
                return reject('branch-form-mismatch', pc=hx(a))
            if k == j and kind_end == 'direct-tail-to-existing-entry':
                pass
            elif kind != b'branch' or target != t or not entry <= t < end or sites.index(t) < 0:
                return reject('branch-outside-or-not-at-listed-boundary', pc=hx(a), target=hx(t))
            else:
                internal_targets.add(t)
            branch_edges.append({'pc':hx(a),'target':hx(t)})
            if ec == BRANCH and k < j:
                posts.append(e)
        elif m == b'CALL' and kind in (b'call',b'stop'):
            raw = image.code(a,size)
            if ec == DIRECT_CALL and not ctrl and relative_edge(raw,a) == (ec,t) and target in (0,t):
                # A declared thunk/initializer may corroborate a literal CALL operand;
                # it can never corroborate our table or turn the stopped CALL into a grant.
                if not sites.exact_owner_entry(owners,t):
                    return reject('call-to-nonentry', pc=hx(a), target=hx(t))
                calls.append({'pc':hx(a),'target':hx(t)})
            elif ctrl == 1 and not ec and not target and len(raw) >= 2 and raw[0] == 0xff and raw[1] & 0x38 == 0x10:
                calls.append({'pc':hx(a),'target':None})
            else:
                return reject('unlisted-call-form', pc=hx(a))
        elif kind != b'native' or ec or ctrl:
            return reject('unlisted-body-form', pc=hx(a), mnemonic=m.decode(), kind=kind.decode(), reason=reason.decode())
    if any(post not in internal_targets for post in posts):
        return reject('unexplained-island-after-transfer')
    # Check all literal W6 direct branches/calls, not only edges granted by W10.
    # Include targets in the middle of instructions, not just labelled sites.
    incoming_calls = []
    first = bisect_left(sites.edge_destinations,entry); last = bisect_left(sites.edge_destinations,end)
    for dest in sites.edge_destinations[first:last]:
        for src, ec in sites.incoming[dest]:
            if not entry <= src < end:
                if dest != entry or ec != DIRECT_CALL:
                    return reject('external-edge-into-body', pc=hx(src), target=hx(dest))
                incoming_calls.append(hx(src))
    return 'accepted', {'start':hx(entry), 'end_exclusive':hx(end), 'instructions':j-i+1,
                        'first_mnemonic':sites.rowform(i)[0].decode(), 'terminal_pc':hx(sites.pc[j]),
                        'terminal':kind_end, 'prior_terminal_pc':hx(p), 'prior_terminal':prior,
                        'padding_before':entry-pe,'next_listed_start':hx(sites.pc[j+1]),'padding_after':sites.pc[j+1]-end,
                        'returns':returns,'direct_branches':branch_edges, 'calls':calls,'existing_stops':stops,
                        'external_direct_calls_to_entry':incoming_calls}


def shape_controls():
    value = 0x11223344; enc = b'\xc7\x06' + value.to_bytes(4,'little')
    temp = ['unique',123,4]; cp = ['COPY',temp,[['const',value,4]]]
    store = ['STORE',None,[['space','ram',0],['register',24,4],temp]]
    base = [cp,store]
    require(table_store(enc,value,base) == (6,0), 'positive structural control')
    cases = {'partial-immediate': (enc[:-1],base), 'register-destination':(bytes([0xc7,0xc6])+enc[2:],base),
             'absolute-not-object':(bytes([0xc7,0x05])+bytes(4)+enc[2:],base),
             'stack-spill':(bytes([0xc7,0x44,0x24,0x04])+enc[2:],base),
             'wrong-register':(bytes([0xc7,0x07])+enc[2:],base), 'bare-constant-no-store': (enc,[cp]),
             'wrong-value':(enc,[['COPY',temp,[['const',value+4,4]]],store]),
             'different-temporary':(enc,[cp,['STORE',None,[['space','ram',0],['register',24,4],['unique',127,4]]]]),
             'not-four-byte-constant':(enc,[['COPY',temp,[['const',value,2]]],store]),
             'extra-operation':(enc,base+[cp]), 'wrong-modrm-extension':(bytes([0xc7,0x0e])+enc[2:],base)}
    for name,(raw,ops) in cases.items():
        require(table_store(raw,value,ops) is None, 'failed negative control: '+name)
    repeated = [{'owner':'0x1000','field_offset':0},{'owner':'0x1000','field_offset':0}]
    mismatched = [repeated[0],{'owner':'0x2000','field_offset':4}]
    require(not corroborated(repeated) and not corroborated(mismatched), 'independence control')
    return sorted([*cases,'repeated-same-owner','unmatched-field-offset'])


def produce(args):
    paths = {'image':args.image, 'w6_owners':args.w6_export/'functions.tsv',
             'w6_recovered':args.w6_export/'recovered.tsv',
             'w6_stream':args.w6_export/'indexed'/'sho.text.jsonl.gz',
             'w10_owners':args.w10_generated/'functions.tsv', 'w10_sites':args.w10_generated/'sites.tsv'}
    for name,path in paths.items():
        require(fingerprint(path) == PINS[name], 'unrecognized input: '+name)
    image = Image(args.image.read_bytes()); owners = Owners(paths['w6_owners'],paths['w10_owners'],paths['w6_recovered'])
    runs = list(image.runs()); cell_addrs = {s+4*i for s,vs in runs for i in range(len(vs))}
    sites = Sites(image,owners,paths['w6_stream'],paths['w10_sites'],cell_addrs)
    static_refs = defaultdict(list)
    for section in (image.ro, image.sections['.data']):
        for src in range((section.start+3)&~3, section.end-3, 4):
            value = image.word(section,src)
            if value in cell_addrs:
                static_refs[value].append(src)
    # classify once per target (the image has many duplicate table words).
    classes = {v:sites.classify(owners,v) for _,vs in runs for v in vs}
    class_counts = Counter(); negatives = {}; probes = {}; run_counts = Counter(); body_counts = Counter()
    passing_runs = []; boundaries = set(owners.by_entry)
    def observe(tag, value):
        negatives.setdefault(tag,value)
    for s,vs in runs:
        n = len(vs); end = s+4*n; cs = [classes[v] for v in vs]
        for i,(v,c) in enumerate(zip(vs,cs)):
            class_counts[c] += 1
            if c not in ('known-entry','listed-ownerless-start') and c not in probes:
                probes[c] = {'cell':hx(s+4*i),'target':hx(v),'run_start':hx(s),'run_end':hx(end)}
        kc = cs.count('known-entry'); ku = len({v for v,c in zip(vs,cs) if c == 'known-entry'})
        bad = next((i for i,c in enumerate(cs) if c not in ('known-entry','listed-ownerless-start')),None)
        ascii_i = next((i for i,(v,c) in enumerate(zip(vs,cs)) if c != 'known-entry' and ambiguous_text(v)),None)
        refs = sites.refs.get(s,[])
        interior = next((a for a in range(s+4,end,4) if a in sites.inside_mark or a in static_refs),None)
        ex = {'run_start':hx(s),'run_end':hx(end),'cells':n,'known':kc,'known_distinct':ku}
        if s-4 < image.ro.start or end+4 > image.ro.end:
            tag = 'no-complete-two-sided-delimiters'
        elif any(a < end and s < b for a,b in image.directories):
            tag = 'pe-directory-overlap'
        elif n < 3:
            tag = 'short-or-isolated-word'
        elif kc == n:
            tag = 'already-entirely-owned'
        elif ku < 2 or kc*2 <= n or ku*2 <= len(set(vs)):
            tag = 'insufficient-known-majority'
        elif bad is not None:
            tag = 'invalid-cell:'+cs[bad]; ex.update(cell=hx(s+4*bad),target=hx(vs[bad]))
        elif ascii_i is not None:
            tag = 'string-like-unknown-cell'; ex.update(cell=hx(s+4*ascii_i),target=hx(vs[ascii_i]))
        elif interior is not None:
            tag = 'referenced-interior-not-one-proven-run'
            ex.update(interior_cell=hx(interior), code_sources=sorted(hx(a) for a in sites.literal_sources.get(interior,())),
                      aligned_data_sources=[hx(a) for a in static_refs.get(interior,())])
        elif not refs:
            tag = 'no-whitelisted-base-store'
        elif ambiguous_sources := sites.literal_sources.get(s,set()) - {int(r['pc'],16) for r in refs}:
            tag = 'other-code-reference-to-base'; ex['sources'] = sorted(hx(a) for a in ambiguous_sources)
        elif not corroborated(refs):
            tag = 'no-independent-installers-at-same-offset'; ex['observed_installers'] = [x['pc'] for x in refs]
        else:
            tag = 'qualified-table'; passing_runs.append((s,vs,kc,ku)); boundaries.update(vs)
        run_counts[tag] += 1
        if tag not in ('qualified-table','already-entirely-owned'):
            observe(tag,ex)
    witnesses = defaultdict(list); run_evidence = {}; candidates = {}; candidate_status = {}
    for s,vs,kc,ku in passing_runs:
        end = s+4*len(vs); accepted_here = False
        for i,v in enumerate(vs):
            if classes[v] != 'listed-ownerless-start':
                continue
            if v not in candidate_status:
                candidate_status[v] = body(image,owners,sites,v,boundaries)
                body_counts[candidate_status[v][0]] += 1
            result,e = candidate_status[v]
            if result != 'accepted':
                observe(result,{'entry':hx(v),'cell':hx(s+4*i),'run_start':hx(s),'run_end':hx(end),**e}); continue
            accepted_here = True; candidates[v] = e; witnesses[v].append((s+4*i,s,end,kc))
        if accepted_here:
            run_evidence[hx(s)] = {'start':hx(s),'end_exclusive':hx(end),'known':kc,'known_distinct':ku,
                                   'left_nontext_word':hx(image.word(image.ro,s-4)),'right_nontext_word':hx(image.word(image.ro,end)),
                                   'base_installers':sites.refs[s], 'aligned_static_references_to_base':[hx(a) for a in static_refs.get(s,())],
                                   'cells':[{'cell':hx(s+4*i),'target':hx(v),'status':classes[v]} for i,v in enumerate(vs)]}
    rows = [TSV]; entry_evidence = {}
    for v,ww in sorted(witnesses.items()):
        ww.sort(); cell,s,end,kc = ww[0]; rows.append(f'{hx(v)}\t{hx(cell)}\t{hx(s)}\t{hx(end)}\t{kc}\t{REASON}\n')
        entry_evidence[hx(v)] = {'selected_cell':hx(cell),'all_qualified_cells':[hx(x[0]) for x in ww],'extent':candidates[v]}
    # Control from the fixed repair evidence; diagnostic only, never an input to eligibility.
    collision = 0x987034
    if image.ro.start <= collision < image.ro.end-3:
        x = image.word(image.ro,collision); rr = next(((s,vs) for s,vs in runs if s <= collision < s+4*len(vs)),None)
        require(rr is not None and ascii_word(x) and x not in candidates,'ASCII collision unexpectedly eligible')
        probes['historical-ascii-collision'] = {'cell':hx(collision),'bytes':x.to_bytes(4,'little').hex(),'text_value':hx(x),
                                               'status':classes[x],'run_start':hx(rr[0]),'cells':len(rr[1])}
    ro = image.ro; rem = ro.end % 4
    if rem:
        probes['partial-final-rdata-word'] = {'cell':hx(ro.end-rem),'initialized_end_exclusive':hx(ro.end),'available_bytes':rem,
                                              'scanned':ro.end-rem in cell_addrs}
        require(ro.end-rem not in cell_addrs,'included partial word')
    data = image.sections['.data']
    for a in range((data.start+3)&~3,data.end-3,4):
        v = image.word(data,a)
        if v in owners.by_entry:
            require(a not in cell_addrs,'included writable section'); probes['writable-section']={'cell':hx(a),'target':hx(v),'section':data.name,'scanned':False};break
    synthetic = shape_controls()
    args.out.mkdir(parents=True,exist_ok=True); payload = ''.join(rows).encode('ascii')
    write_json(args.out/'evidence.json', {'schema':1,'purpose':'metadata candidates only; no changes to owners, grants, checkpoints, body ranges or invocation',
        'input_sha256':PINS,'pe':{'image_base':hx(image.base),'text':[hx(image.text.start),hx(image.text.end)],'rdata':[hx(ro.start),hx(ro.end)]},
        'census':{'w6_w10_paired_sites':len(sites.pc),'existing_owners':len(owners.by_entry),'maximal_text_pointer_runs':len(runs),
                  'word_counts_by_target':dict(class_counts),'run_outcomes':dict(run_counts),'candidate_outcomes':dict(body_counts),
                  'ignored_base_stores_by_reason':dict(sites.ignored_ref_forms),'proposed':len(candidates)},
        'proposed_sha256':hashlib.sha256(payload).hexdigest(),'tables':run_evidence,'entries':entry_evidence})
    write_json(args.out/'controls.json',{'description':'Static data comparisons only. Examples are first in address order, not extra proposal rows.',
                                      'synthetic_shape_rejections':synthetic,'real_word_controls':probes,'real_rejected_examples':negatives})
    # Publish the sorted proposal only after every structural check and sidecar succeeded.
    stage = args.out/'proposed.tsv.tmp'; stage.write_bytes(payload); stage.replace(args.out/'proposed.tsv')
    print(json.dumps({'proposed':len(candidates),'qualified_tables':len(passing_runs),'tables_with_proposals':len(run_evidence),
                      'sha256':hashlib.sha256(payload).hexdigest(),'candidate_outcomes':dict(body_counts)},sort_keys=True))


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--image',type=Path,required=True); p.add_argument('--w6-export',type=Path,required=True)
    p.add_argument('--w10-generated',type=Path,required=True); p.add_argument('--out',type=Path,required=True)
    produce(p.parse_args())
