"""Offline W22 RDTSC inventory and optional successor site comparison; reads data only."""

import argparse
from bisect import bisect_right
from collections import Counter
from contextlib import ExitStack
import csv
from dataclasses import dataclass
import gzip
import hashlib
import json
from pathlib import Path
import struct


SEALS = {
    'INDEX.json': 'b3783d063a14cda8764396fe77a2f4f6fd76f34c0c75dbd9d3ff3a0306139eef',
    'export/functions.tsv': '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    'export/indexed/sho.text.jsonl.gz': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    'export/indexed/sho.text.jsonl.gz.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    'generated/sites.tsv': 'cd7dcd927c320b75119169ad92014125dbce9c76958b2b0ac6ff131223d16426',
}
PE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
SITE_HEADER = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'
# The independent witness compares canonical JSON tokens; no Python numeric equality
# (which would conflate false/0 or 8.0/8), and no evaluation of any operator.
GRAPH = (b'[["CALLOTHER",["unique",577024,8],[["const",76,4]]],'
         b'["SUBPIECE",["register",8,4],[["unique",577024,8],["const",4,4]]],'
         b'["SUBPIECE",["register",0,4],[["unique",577024,8],["const",0,4]]]]')
SHAPE = b'2,"RDTSC",' + GRAPH + b']'


class Mismatch(ValueError):
    pass


def need(ok, message):
    if not ok:
        raise Mismatch(message)


def seal(src, sha):
    need(hashlib.file_digest(src, 'sha256').hexdigest() == sha, f'bad seal: {src.name}')
    src.seek(0)


@dataclass(frozen=True)
class Text:
    image: bytes
    lo: int
    length: int
    offset: int

    @classmethod
    def pe32(cls, image):
        header = struct.unpack_from('<I', image, 60)[0]
        need(image[:2] == b'MZ' and image[header:header+4] == b'PE\0\0', 'PE signature')
        machine, sections = struct.unpack_from('<HH', image, header + 4)
        optional = header + 24
        need(machine == 0x14c and struct.unpack_from('<H', image, optional)[0] == 0x10b, 'not PE32 x86')
        base = struct.unpack_from('<I', image, optional + 28)[0]
        table = optional + struct.unpack_from('<H', image, header + 20)[0]
        matches = []
        for i in range(sections):
            name, vs, rva, raw_size, offset = struct.unpack_from('<8sIIII', image, table + 40*i)
            if name == b'.text\0\0\0':
                need(offset + raw_size <= len(image), 'truncated text section')
                matches.append(cls(image, base+rva, min(vs, raw_size), offset))
        need(len(matches) == 1, 'missing or ambiguous text section')
        return matches[0]

    def at(self, va, size):
        delta = va - self.lo
        need(0 <= delta <= self.length - size, f'outside .text: {va:#x}')
        return self.image[self.offset+delta:self.offset+delta+size]


class Owners:
    def __init__(self, intervals):
        self.spans = sorted(intervals)  # inclusive ranges as exported
        self.starts = []
        last = -1
        for lo, hi, owner in self.spans:
            need(last < lo <= hi and owner != 0, 'invalid/overlapping exported ranges')
            self.starts.append(lo)
            last = hi

    @classmethod
    def from_tsv(cls, lines):
        spans = []
        for row in csv.DictReader(lines, delimiter='\t'):
            owner = int(row['entry_va'], 16)
            for span in row['inclusive_ranges'].split(';'):
                start, end = span.split('-')
                spans.append((int(start, 16), int(end, 16), owner))
        return cls(spans)

    def get(self, va):
        i = bisect_right(self.starts, va) - 1
        return self.spans[i][2] if i >= 0 and va <= self.spans[i][1] else None


def inventory(listing, width_count, text, owners):
    stamps = {}
    cursor = 0
    for line in listing:
        end = cursor + line.count(b'["space",')
        # Fast literal prefilter is safe on the sealed compact JSONL. SHAPE is
        # then compared in full (including order, selectors and all outputs).
        if b',"RDTSC",' in line:
            addr, shape = line.rstrip(b'\r\n').split(b',', 1)
            va = int(addr[1:])
            need(addr == f'[{va}'.encode() and shape == SHAPE and end == cursor, f'wrong graph {va:#x}')
            need(text.at(va, 2) == b'\x0f\x31', f'wrong bytes {va:#x}')
            owner = owners.get(va)
            need(owners.get(va+1) == owner, f'straddles owner {va:#x}')
            need(va not in stamps, f'duplicate graph {va:#x}')
            stamps[va] = (owner, cursor)
        cursor = end
    need(cursor == width_count, 'unconsumed or missing selector widths')
    return stamps


def fields(line):
    row = line.rstrip(b'\r\n').split(b'\t')
    need(len(row) == 8, 'wrong site field count')
    return row


def reconcile(stamps, old, new=None):
    need(next(old, b'').rstrip(b'\r\n') == SITE_HEADER, 'baseline site header')
    if new is not None:
        need(next(new, b'').rstrip(b'\r\n') == SITE_HEADER, 'successor site header')
    seen = set()
    rows = []
    other = Counter()
    for line in old:
        target = b'\tRDTSC\t' in line
        candidate = next(new, None) if new is not None else line
        need(candidate is not None, 'successor missing site')
        if not target and line == candidate:
            continue
        before, after = fields(line), fields(candidate)
        va = int(before[0], 16)
        need(before[:5] == after[:5] and before[6] == after[6], f'changed site identity {va:#x}')
        if not target:
            if before[5:] != after[5:]:
                # CPUID was already lowered. A virtual profile may change only
                # the checked guest feature result, never its site admission.
                need(before[4] != b'CPUID', f'changed CPUID site {va:#x}')
                other[before[4].decode('ascii')] += 1
            continue
        need(va in stamps and va not in seen, f'missing graph or repeated site {va:#x}')
        owner, cursor = stamps[va]
        expected = hex(owner).encode() if owner is not None else b''
        need(before == [hex(va).encode(), b'2', b'3', expected, b'RDTSC', b'stop', b'', b'instruction:RDTSC'],
             f'baseline site/owner mismatch {va:#x}')
        if new is not None:
            need(after[5:] == [b'native', b'', b''], f'not a clean native transition {va:#x}')
        seen.add(va)
        rows.append({'va': hex(va), 'owner': hex(owner) if owner is not None else None,
                     'selector_offset': cursor, 'before': 'stop', 'after': 'native' if new is not None else None})
    need(new is None or next(new, None) is None, 'successor has extra site')
    need(seen == stamps.keys(), 'indexed RDTSC missing from sites')
    return rows, dict(sorted(other.items()))


def audit(base, exe, successor=None):
    prefix = 'export/indexed/sho.text.jsonl.gz'
    with ExitStack() as stack:
        def opened(path):
            return stack.enter_context(path.open('rb'))
        inputs = {rel: opened(base / rel) for rel in SEALS}
        for rel, sha in SEALS.items():
            seal(inputs[rel], sha)
        image = opened(exe).read()
        need(hashlib.sha256(image).hexdigest() == PE_SHA, 'unexpected PE hash')
        text = Text.pe32(image)
        owners = Owners.from_tsv(line.decode('utf-8') for line in inputs['export/functions.tsv'])
        listing = stack.enter_context(gzip.GzipFile(fileobj=inputs[prefix]))
        stamps = inventory(listing, inputs[prefix+'.widths'].seek(0, 2), text, owners)
        rows, other = reconcile(stamps, inputs['generated/sites.tsv'], opened(successor) if successor else None)
    distinct = {owner for owner, _ in stamps.values() if owner is not None}
    orphans = [hex(va) for va, (owner, _) in stamps.items() if owner is None]
    need(len(rows) == 69 and len(distinct) == 47 and orphans == ['0x4bab38'], 'changed W22 stamp census')
    return {'scope': 'static RDTSC graph, bytes, ownership and sites only; no runtime clearance',
            'size': 2, 'bytes': '0f31', 'ops': 3, 'selector_count': 0,
            'graph_sha256': hashlib.sha256(GRAPH).hexdigest(), 'rows': len(rows), 'distinct_owners': len(distinct),
            'orphans': orphans, 'successor_compared': successor is not None,
            'other_mnemonic_changes_not_audited': other, 'sites': rows}


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('baseline', type=Path, help='sealed W22 root')
    p.add_argument('pe', type=Path, help='original sealed PE32 file as data')
    p.add_argument('--successor-sites', type=Path, help='optional complete generated sites.tsv')
    args = p.parse_args()
    print(json.dumps(audit(args.baseline, args.pe, args.successor_sites), indent=2))


if __name__ == '__main__':
    main()
