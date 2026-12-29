"""Exclusive byte and entry accounting for sho.exe .text. Reads files as inert data.

Every logical .text byte gets exactly one label. Labels are painted in a fixed
order and the first one wins, so no range is counted twice. See result.md.
"""
import argparse
import csv
import gzip
import hashlib
import json
import re
import struct
import time
from bisect import bisect_right
from collections import Counter, defaultdict
from pathlib import Path

import capstone

EXE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
W0_SHA = 'fd7169dc8e9902630a3d7d3ed33da440c6f628df919a948af23188f9ee600247'
FUNCINFO_MAGIC = (0x19930520, 0x19930521, 0x19930522)

LABELS = (
    'residual',           # nothing below explains the byte
    'w0_body',            # W0 inclusive range, ordinary record
    'w0_thunk',           # W0 range, Ghidra thunk flag
    'w0_catch',           # W0 range, entry is a FuncInfo catch target: source-level code
    'w0_unwind',          # W0 range, entry is a FuncInfo unwind target: compiler cleanup
    'w0_eh_name_only',    # EH-looking name without a FuncInfo reference: never excluded
    'w1_span',            # W1 seed whose reported size equals its in-span reachable bytes
    'eh_stub',            # frame-handler registration stub
    'jump_table',         # dwords at the base used by an indexed JMP
    'index_table',        # byte selectors read immediately before such a JMP
    'npad',               # gap that is exactly one assembler alignment sequence
    'pad_cc',             # CC run touching a labelled byte or filling a gap
    'pad_cc_inner',       # other unowned CC run of 1-15 bytes that ends 16-aligned
    'cont_body',          # bytes reached if the CALL that ends a W0 range returns
    'cont_unwind',        # same, where that range belongs to an unwind funclet
    'after_call',         # rest of a gap that starts right after such a CALL
)
L = {name: i for i, name in enumerate(LABELS)}
OWNED_W0 = ('w0_body', 'w0_thunk', 'w0_catch', 'w0_unwind', 'w0_eh_name_only')
PADDING = ('npad', 'pad_cc', 'pad_cc_inner')
TABLES = ('jump_table', 'index_table')
COMPILER_EH = ('w0_unwind', 'eh_stub', 'cont_unwind')

# MSVC alignment fillers that leave registers unchanged, used alone or joined.
FILLER = re.compile(rb'(?:\x90|\x8b\xff|\x8d\x49\0|\x8d\x64\x24\0|\x05\0{4}|\x8d\x9b\0{4}'
                    rb'|\x8d\xa4\x24\0{4}|\xeb\x03\x8d\x49\0)+')
INNER_CC = re.compile(rb'(?<!\xcc)\xcc{1,15}(?!\xcc)')
_COOKIE = rb'(?:\x8b\x4a.|\x8b\x8a....)\x33\xc8\xe8....'
STUB = re.compile(
    rb'(?:\x8b\x54\x24\x08(?:\x8d\x42.|\x8d\x82....)' + _COOKIE
    + rb'(?:(?:\x83\xc0.|\x05....)' + _COOKIE + rb'|' + _COOKIE + rb')*)?'
    + rb'\xb8(?P<info>....)\xe9(?P<rel>....)', re.S)
INDEXED_JMP = re.compile(rb'\xff\x24[\x85\x8d\x95\x9d\xad\xb5\xbd](....)', re.S)
SELECTOR = re.compile(rb'\x0f\xb6[\x80-\x83\x85-\x8b\x8d-\x93\x95-\x9b\x9d-\xa3\xa5-\xab'
                      rb'\xad-\xb3\xb5-\xbb\xbd-\xbf](....)\Z', re.S)
ROW = re.compile(rb'\[(\d+),\s*(\d+),')
EH_NAME = ('Unwind@', 'Catch@', 'Catch_All@')


class CoverageError(ValueError):
    pass


def sha256(path):
    with open(path, 'rb') as fd:
        return hashlib.file_digest(fd, 'sha256').hexdigest()


class Image:
    """File-backed view of a PE32, enough to read constants by preferred VA."""

    def __init__(self, raw):
        self.raw = raw
        pe = struct.unpack_from('<I', raw, 0x3c)[0]
        if raw[:2] != b'MZ' or raw[pe:pe + 4] != b'PE\0\0':
            raise CoverageError('not a PE image')
        count, opt_size = struct.unpack_from('<H12xH', raw, pe + 6)
        opt = pe + 24
        if struct.unpack_from('<H', raw, opt)[0] != 0x10b:
            raise CoverageError('not PE32')
        self.base = struct.unpack_from('<I', raw, opt + 28)[0]
        self.sections = []
        for i in range(count):
            at = opt + opt_size + 40 * i
            vsize, rva, rsize, rptr = struct.unpack_from('<4I', raw, at + 8)
            name = raw[at:at + 8].rstrip(b'\0').decode('ascii')
            self.sections.append((name, self.base + rva, vsize, rptr, min(vsize, rsize)))
        text = [s for s in self.sections if s[0] == '.text']
        if len(text) != 1 or text[0][2] != text[0][4]:
            raise CoverageError('need one fully file-backed .text')
        _, self.lo, size, at, _ = text[0]
        self.hi = self.lo + size
        self.text = raw[at:at + size]

    def offset(self, va, size):
        for _, start, _, at, backed in self.sections:
            if start <= va and va + size <= start + backed:
                return at + va - start
        return None

    def read(self, fmt, va):
        at = self.offset(va, struct.calcsize(fmt))
        if at is None:
            raise CoverageError(f'unbacked read at {va:#x}')
        return struct.unpack_from(fmt, self.raw, at)


def load_w0(path):
    """{entry: (name, is_thunk, [(lo, hi_exclusive), ...])} from the inclusive-range TSV."""
    out = {}
    with open(path, encoding='utf-8', newline='') as fd:
        for row in csv.DictReader(fd, delimiter='\t'):
            va = int(row['entry_va'], 16)
            ranges = []
            for part in row['inclusive_ranges'].split(';'):
                lo, hi = (int(x, 16) for x in part.split('-'))
                if hi < lo:
                    raise CoverageError(f'{va:#x}: reversed range {part}')
                ranges.append((lo, hi + 1))
            if va in out:
                raise CoverageError(f'{va:#x}: duplicate entry')
            if sum(hi - lo for lo, hi in ranges) != int(row['body_byte_count']):
                raise CoverageError(f'{va:#x}: ranges disagree with body_byte_count')
            if not any(lo <= va < hi for lo, hi in ranges):
                raise CoverageError(f'{va:#x}: entry outside its own body')
            out[va] = (row['name'], row['thunk'] != '0', ranges)
    return out


def load_w1(shared, exe_sha):
    """Merge W1 seed reports and pseudocode manifests. Returns (seeds, input hashes)."""
    seeds, hashes = {}, {}
    slot = lambda va: seeds.setdefault(va, {'size': None, 'sources': [], 'redirect': None})
    for path in sorted(Path(shared).glob('mcp-*.json')):
        data = json.loads(path.read_bytes())
        if data['input'] != exe_sha:
            raise CoverageError(f'{path.name}: different executable')
        hashes[path.name] = sha256(path)
        for row in data['results']:
            va = int(row['address'], 16)
            if row['error'] or int(row['target'], 16) != va:
                raise CoverageError(f'{path.name}: unusable seed {row["address"]}')
            seed = slot(va)
            if seed['size'] not in (None, row['body_size']):
                raise CoverageError(f'{va:#x}: seed reports disagree on size')
            seed['size'] = row['body_size']
            seed['sources'].append(path.stem)
    for path in sorted(Path(shared).glob('*/manifest.json')):
        data = json.loads(path.read_bytes())
        if data['sha256'] != exe_sha:
            raise CoverageError(f'{path.parent.name}: different executable')
        hashes[f'{path.parent.name}/manifest.json'] = sha256(path)
        for row in data['functions']:
            if row['error']:
                raise CoverageError(f'{path.parent.name}: failed row {row["va"]}')
            seed = slot(int(row['va'], 16))
            seed['sources'].append(path.parent.name)
            if 'redirect' in row:
                seed['redirect'] = int(row['redirect'], 16)
    if not hashes:
        raise CoverageError('no W1 seed reports found')
    return seeds, hashes


def scan_eh(image):
    """Handler stubs that load a FuncInfo with a known magic, plus the funclets it lists."""
    # stubs: {start: (end, FuncInfo VA, jump target)}
    stubs, unwind, catch = {}, defaultdict(set), defaultdict(set)
    parsed = {}
    for m in STUB.finditer(image.text):
        info = struct.unpack('<I', m['info'])[0]
        at = image.offset(info, 20)
        if at is None or struct.unpack_from('<I', image.raw, at)[0] not in FUNCINFO_MAGIC:
            continue
        stub, end = image.lo + m.start(), image.lo + m.end()
        stubs[stub] = end, info, end + struct.unpack('<i', m['rel'])[0]
        if info not in parsed:
            _, states, states_at, tries, tries_at = image.read('<5I', info)
            actions, handlers = [], []
            for i in range(states):
                to, action = image.read('<iI', states_at + 8 * i)
                if not -1 <= to < states:
                    raise CoverageError(f'FuncInfo {info:#x}: bad unwind state')
                if action:
                    actions.append(action)
            for i in range(tries):
                *_, count, first = image.read('<4iI', tries_at + 20 * i)
                handlers += [image.read('<IIiI', first + 16 * j)[3] for j in range(count)]
            if any(not image.lo <= va < image.hi for va in actions + handlers):
                raise CoverageError(f'FuncInfo {info:#x}: funclet outside .text')
            parsed[info] = actions, handlers
        for va in parsed[info][0]:
            unwind[va].add(stub)
        for va in parsed[info][1]:
            catch[va].add(stub)
    return stubs, unwind, catch


class Painter:
    def __init__(self, image):
        self.lo, self.hi = image.lo, image.hi
        self.labels = bytearray(self.hi - self.lo)

    def free(self, lo, hi):
        if not self.lo <= lo < hi <= self.hi:
            raise CoverageError(f'range [{lo:#x},{hi:#x}) is outside .text')
        return self.labels.count(0, lo - self.lo, hi - self.lo)

    def paint(self, lo, hi, label):
        """Label the still-free bytes. Returns how many were already taken."""
        taken = hi - lo - self.free(lo, hi)
        a, b, value = lo - self.lo, hi - self.lo, L[label]
        if not taken:
            self.labels[a:b] = bytes((value,)) * (b - a)
        else:
            for i in range(a, b):
                if not self.labels[i]:
                    self.labels[i] = value
        return taken

    def runs(self, only=None):
        pattern = rb'(.)\1*' if only is None else re.escape(bytes((L[only],))) + rb'+'
        for m in re.finditer(pattern, bytes(self.labels), re.S):
            yield self.lo + m.start(), self.lo + m.end(), LABELS[self.labels[m.start()]]


def reach(decoder, image, roots, lo, hi, noreturn, exits=()):
    """Byte map of [lo,hi) reached from roots. Direct calls to noreturn stop, every other
    CALL returns, jumps may leave. None if flow decodes badly, overlaps itself, hits INT3
    or falls out other than at exits."""
    if hi > image.hi:
        return None
    seen, starts, todo = bytearray(hi - lo), set(), list(roots)
    while todo:
        va = todo.pop()
        while va not in starts:
            if not lo <= va < hi:
                if va in exits:
                    break
                return None
            ins = next(decoder.disasm(image.text[va - image.lo:hi - image.lo], va, 1), None)
            if ins is None or ins.mnemonic == 'int3' or any(seen[va - lo:va - lo + ins.size]):
                return None
            starts.add(va)
            seen[va - lo:va - lo + ins.size] = b'\1' * ins.size
            if ins.group(capstone.x86.X86_GRP_RET):
                break
            jump = ins.group(capstone.x86.X86_GRP_JUMP)
            if ((jump or ins.group(capstone.x86.X86_GRP_CALL))
                    and ins.operands[0].type == capstone.x86.X86_OP_IMM):
                target = ins.operands[0].imm & 0xffffffff
                if jump and lo <= target < hi:
                    todo.append(target)
                elif not jump and target in noreturn:
                    break
            if ins.mnemonic == 'jmp':
                break
            va += ins.size
    return seen


def paint_tables(image, painter):
    """Tables at the exact base of an indexed JMP. Length is a scan, not a decoded bound."""
    bases, selectors, claimed = {}, {}, 0
    for m in INDEXED_JMP.finditer(image.text):
        base = struct.unpack('<I', m[1])[0]
        if not image.lo <= base < image.hi:
            continue
        bases.setdefault(base, 0)
        before = SELECTOR.search(image.text, max(0, m.start() - 7), m.start())
        if before:
            sel = struct.unpack('<I', before[1])[0]
            if image.lo <= sel < image.hi:
                selectors[sel] = base
    stops = set(bases) | set(selectors)
    for base in sorted(bases):
        at = base
        while at + 4 <= image.hi and (at == base or at not in stops):
            target = image.read('<I', at)[0]
            if not image.lo <= target < image.hi or painter.free(at, at + 4) != 4:
                break
            at += 4
        bases[base] = (at - base) // 4
        if at > base:
            painter.paint(base, at, 'jump_table')
        else:
            claimed += 1
    for sel, base in sorted(selectors.items()):
        at = sel
        while (at < image.hi and (at == sel or at not in stops)
               and image.text[at - image.lo] < bases[base] and painter.free(at, at + 1)):
            at += 1
        if at > sel:
            painter.paint(sel, at, 'index_table')
    return {'indexed_jmp_bases': len(bases), 'bases_without_free_entries': claimed,
            'selector_bases': len(selectors)}


def is_filler(data):
    if len(data) > 15:
        return False
    if len(data) > 2 and data[0] == 0xeb and data[1] == len(data) - 2:
        data = data[2:]
    return FILLER.fullmatch(data) is not None


def paint_gaps(image, painter, w0, unwind, catch, decoder, noreturn):
    """Label fillers and post-CALL gaps. Returns one row per post-CALL gap."""
    ends = {hi: va for va, (_, _, ranges) in w0.items() for _, hi in ranges}
    # Falling through is only an ordinary exit into the middle of a listed body.
    fragments = {lo for _, _, ranges in w0.values() for lo, _ in ranges} - w0.keys()
    truncated = []
    for lo, hi, _ in list(painter.runs('residual')):
        data = image.text[lo - image.lo:hi - image.lo]
        if is_filler(data):
            painter.paint(lo, hi, 'npad')
            continue
        lead = len(data) - len(data.lstrip(b'\xcc'))
        tail = len(data) - len(data.rstrip(b'\xcc')) if lead < len(data) else 0
        if lead:
            painter.paint(lo, lo + lead, 'pad_cc')
        if tail:
            painter.paint(hi - tail, hi, 'pad_cc')
        inner = [m.span() for m in INNER_CC.finditer(data, lead, len(data) - tail)
                 if (lo + m.end()) % 16 == 0]
        for a, b in inner:
            painter.paint(lo + a, lo + b, 'pad_cc_inner')
        at = lo - image.lo
        if not lead and lo in ends and at >= 5 and image.text[at - 5] == 0xe8:
            callee = lo + struct.unpack_from('<i', image.text, at - 4)[0]
            if not image.lo <= callee < image.hi:
                continue
            stop = lo + inner[0][0] if inner else hi - tail
            entry = ends[lo]
            is_unwind = entry in unwind
            roots = [lo] if is_unwind else [lo] + [va for va in catch if lo < va < stop]
            seen = reach(decoder, image, roots, lo, stop, noreturn, fragments)
            reached = 0
            if seen:
                for m in re.finditer(rb'\x01+', bytes(seen)):
                    painter.paint(lo + m.start(), lo + m.end(), 'cont_unwind' if is_unwind else 'cont_body')
                reached = sum(seen)
            if reached != stop - lo:
                painter.paint(lo, stop, 'after_call')
            truncated.append((f'{entry:#x}', LABELS[painter.labels[at - 1]], f'{lo - 5:#x}',
                              f'{callee:#x}', f'{lo:#x}', f'{stop:#x}', stop - lo, reached))
    return truncated


def owner_index(w0):
    spans = sorted((lo, hi, va) for va, (_, _, ranges) in w0.items() for lo, hi in ranges)
    starts = [s[0] for s in spans]

    def owner(va):
        i = bisect_right(starts, va) - 1
        return spans[i][2] if i >= 0 and va < spans[i][1] else None
    return owner


def combine(image, w0, seeds):
    painter = Painter(image)
    stubs, unwind, catch = scan_eh(image)
    if unwind.keys() & catch.keys():
        raise CoverageError('funclet listed as both unwind and catch')
    owner = owner_index(w0)
    records = Counter()
    for va, (name, thunk, ranges) in w0.items():
        label = ('w0_unwind' if va in unwind else 'w0_catch' if va in catch
                 else 'w0_eh_name_only' if name.startswith(EH_NAME)
                 else 'w0_thunk' if thunk else 'w0_body')
        records[label] += 1
        for lo, hi in ranges:
            if painter.paint(lo, hi, label):
                raise CoverageError(f'{va:#x}: W0 ranges overlap')

    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    decoder.detail = True
    noreturn = {va for va, (name, _, _) in w0.items() if name == '_CxxThrowException'}
    entries = w0.keys() | seeds.keys()
    seed_rows, seed_counts, redirects = [], Counter(), []
    for va in sorted(seeds):
        seed = seeds[va]
        size, w0_size = seed['size'], None
        if va in w0:
            w0_size = sum(hi - lo for lo, hi in w0[va][2])
            status = ('w0_only_size' if size is None else 'w0_same_size' if size == w0_size
                      else 'w0_size_conflict')
        elif owner(va) is not None:
            status = 'inside_other_w0_body'
        elif size is None:
            status = 'entry_without_extent'
        elif not all(reach(decoder, image, [va], va, va + size, noreturn) or (0,)):
            status = 'extent_unproven'
        elif painter.free(va, va + size) != size:
            status = 'span_overlap'
        else:
            status = 'span_proven'
            painter.paint(va, va + size, 'w1_span')
        seed_counts[status] += 1
        target = seed['redirect']
        if target is not None:
            code = image.text[va - image.lo:va - image.lo + 5]
            if code[0] != 0xe9 or va + 5 + struct.unpack('<i', code[1:])[0] != target:
                raise CoverageError(f'{va:#x}: redirect is not a direct JMP to {target:#x}')
            redirects.append({'va': f'{va:#x}', 'target': f'{target:#x}',
                              'target_in_w0': target in w0, 'target_is_seed': target in seeds})
        seed_rows.append((f'{va:#x}', status, size or '', w0_size or '',
                          f'{target:#x}' if target else '', ','.join(sorted(set(seed['sources'])))))

    stub_conflict = sum(painter.paint(lo, end, 'eh_stub') > 0 for lo, (end, _, _) in stubs.items())
    tables = paint_tables(image, painter)
    truncated = paint_gaps(image, painter, w0, unwind, catch, decoder, noreturn)

    counts = Counter(painter.labels)
    by_label = {name: counts[i] for i, name in enumerate(LABELS)}
    segments = Counter(label for _, _, label in painter.runs())
    total = image.hi - image.lo
    if sum(by_label.values()) != total:
        raise CoverageError('label bytes do not add up to .text')
    add = lambda *names: sum(by_label[n] for n in names)
    not_code = add(*PADDING, *TABLES)
    compiler_eh = add(*COMPILER_EH)
    lift = total - not_code - compiler_eh
    known = add('w0_body', 'w0_thunk', 'w0_catch', 'w1_span')

    parents = defaultdict(set)
    for m in re.finditer(rb'(?=[\x68\xb8](....))', image.text, re.S):
        stub = struct.unpack('<I', m[1])[0]
        if stub in stubs:
            parents[stub].add(owner(image.lo + m.start()))
    missing_catch = sorted(va for va in catch if va not in w0)
    alias = {int(r['va'], 16) for r in redirects} | {va for va in w0 if w0[va][1]}
    summary = {
        'text_half_open': [f'{image.lo:#x}', f'{image.hi:#x}'],
        'text_bytes': total,
        'bytes_by_label': by_label,
        'segments_by_label': dict(segments),
        'tiers': {
            'T0_text': total,
            'T1_minus_padding_and_tables': total - not_code,
            'T2_minus_compiler_exception_code': lift,
            'T2_known_extent': known,
            'T2_extent_if_call_returns': add('cont_body'),
            'T2_no_extent': add('after_call', 'residual', 'w0_eh_name_only'),
        },
        'w0_union_bytes': add(*OWNED_W0),
        'w1_added_bytes': add('w1_span'),
        'ranges_cut_after_call': {
            'by_callee': dict(Counter(f'{r[3]} {w0.get(int(r[3], 16), ("?",))[0]}' for r in truncated)),
            'entries_by_label': dict(Counter(dict((r[0], r[1]) for r in truncated).values())),
        },
        'entries': {
            'w0_records': dict(records),
            'w1_seeds': len(seeds),
            'w1_status': dict(seed_counts),
            'union': len(entries),
            'aliases_removed': len(alias),
            'union_without_aliases': len(entries - alias),
            'union_without_aliases_and_unwind': len(entries - alias - unwind.keys()),
        },
        'redirects': redirects,
        'exception_data': {
            'handler_stubs': len(stubs),
            'stub_targets': dict(Counter(f'{s[2]:#x}' for s in stubs.values())),
            'stubs_overlapping_earlier_label': stub_conflict,
            'unwind_targets': len(unwind),
            'unwind_without_w0_entry': sum(va not in w0 for va in unwind),
            'catch_targets': len(catch),
            'catch_without_w0_entry': len(missing_catch),
            'stubs_with_one_parent': sum(len(parents[s]) == 1 and None not in parents[s] for s in stubs),
            'stubs_with_no_reference_found': sum(not parents[s] for s in stubs),
        },
        'tables': tables,
    }
    eh_rows = []
    for stub in sorted(stubs):
        found = sorted(f'{p:#x}' if p is not None else 'unowned' for p in parents[stub])
        eh_rows.append((f'{stub:#x}', f'{stubs[stub][1]:#x}', ','.join(found)))
    funclet_rows = [(f'{va:#x}', kind, int(va in w0), LABELS[painter.labels[va - image.lo]],
                     ','.join(f'{s:#x}' for s in sorted(users)))
                    for kind, table in (('catch', catch), ('unwind', unwind))
                    for va, users in sorted(table.items())]
    return painter, summary, {'seeds': seed_rows, 'eh_stubs': eh_rows, 'funclets': funclet_rows,
                              'cut_ranges': truncated}


class ListingCount:
    """Instruction starts and bytes per label. Feed ascending rows to accept(), then finish()."""

    def __init__(self, lo, labels):
        self.lo, self.labels = lo, labels
        self.end = 0
        self.starts, self.sizes = [0] * len(LABELS), [0] * len(LABELS)
        self.crossing = 0

    @classmethod
    def from_intervals(cls, path):
        """Use the labels in a finished intervals.tsv."""
        lo, labels = None, bytearray()
        with open(path, encoding='utf-8', newline='') as fd:
            for row in csv.DictReader(fd, delimiter='\t'):
                start = int(row['lo'], 16)
                lo = start if lo is None else lo
                if start != lo + len(labels):
                    raise CoverageError(f'{path}: intervals do not tile at {start:#x}')
                labels += bytes((L[row['label']],)) * int(row['bytes'])
        return cls(lo, labels)

    def accept(self, row):
        self.add(row[0], row[1])

    def add(self, va, length):
        at = va - self.lo
        if at < self.end or not 1 <= length <= 15 or at + length > len(self.labels):
            raise CoverageError(f'{va:#x}: unordered, overlapping or outside .text')
        self.end = at + length
        first = self.labels[at]
        self.starts[first] += 1
        if self.labels.count(first, at, self.end) == length:
            self.sizes[first] += length
        else:
            self.crossing += 1
            for value in self.labels[at:self.end]:
                self.sizes[value] += 1

    def finish(self):
        total = self.labels.count
        return {'instructions': sum(self.starts), 'instruction_bytes': sum(self.sizes),
                'instructions_by_label': dict(zip(LABELS, self.starts)),
                'bytes_by_label': dict(zip(LABELS, self.sizes)),
                'unlisted_bytes_by_label': {name: total(i) - self.sizes[i] for i, name in enumerate(LABELS)},
                'instructions_crossing_labels': self.crossing}


def scan_listing(path, painter):
    """Stream the [va,length,...] row heads of an export. Operations are not parsed."""
    count = ListingCount(painter.lo, painter.labels)
    with gzip.open(path, 'rb') as fd:
        for number, line in enumerate(fd, 1):
            m = ROW.match(line)
            if not m:
                raise CoverageError(f'listing line {number}: bad row head')
            count.add(int(m[1]), int(m[2]))
    return {'sha256': sha256(path), **count.finish()}


def write_tsv(path, header, rows):
    with open(path, 'w', encoding='utf-8', newline='') as fd:
        out = csv.writer(fd, delimiter='\t', lineterminator='\n')
        out.writerow(header)
        out.writerows(rows)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--exe', required=True)
    ap.add_argument('--w0', required=True, help='W0 client-functions.tsv')
    ap.add_argument('--w1-shared', required=True, help='W1 shared directory')
    ap.add_argument('--out', required=True)
    ap.add_argument('--listing', help='optional instruction export, .jsonl.gz')
    args = ap.parse_args()
    begin = time.perf_counter()
    for path, pin in ((args.exe, EXE_SHA), (args.w0, W0_SHA)):
        if sha256(path) != pin:
            raise CoverageError(f'{path}: SHA-256 differs from the pinned input')
    image = Image(Path(args.exe).read_bytes())
    seeds, hashes = load_w1(args.w1_shared, EXE_SHA)
    painter, summary, tables = combine(image, load_w0(args.w0), seeds)
    summary['inputs'] = {'sho.exe': EXE_SHA, 'client-functions.tsv': W0_SHA, **hashes}
    summary['capstone'] = capstone.__version__
    if args.listing:
        summary['listing'] = scan_listing(args.listing, painter)
    out = Path(args.out)
    out.mkdir(parents=True, exist_ok=True)
    write_tsv(out / 'intervals.tsv', ('lo', 'hi_exclusive', 'bytes', 'label'),
              ((f'{lo:#x}', f'{hi:#x}', hi - lo, label) for lo, hi, label in painter.runs()))
    write_tsv(out / 'unowned.tsv', ('lo', 'hi_exclusive', 'bytes', 'label', 'head'),
              ((f'{lo:#x}', f'{hi:#x}', hi - lo, label, image.text[lo - image.lo:min(hi, lo + 16) - image.lo].hex())
               for lo, hi, label in painter.runs() if label in ('residual', 'after_call')))
    write_tsv(out / 'seeds.tsv', ('va', 'status', 'w1_size', 'w0_size', 'redirect', 'sources'), tables['seeds'])
    write_tsv(out / 'cut_ranges.tsv', ('w0_entry', 'w0_label', 'call_site', 'callee', 'gap_lo',
                                       'gap_hi_exclusive', 'gap_bytes', 'reached_bytes'), tables['cut_ranges'])
    write_tsv(out / 'eh_stubs.tsv', ('stub', 'funcinfo', 'parent_entries'), tables['eh_stubs'])
    write_tsv(out / 'funclets.tsv', ('va', 'kind', 'w0_entry', 'label', 'stubs'), tables['funclets'])
    (out / 'coverage.json').write_text(json.dumps(summary, indent=1) + '\n', encoding='utf-8', newline='\n')
    print(json.dumps({k: v for k, v in summary.items() if k != 'inputs'}, indent=1))
    print(f'{time.perf_counter() - begin:.2f}s')


if __name__ == '__main__':
    main()
