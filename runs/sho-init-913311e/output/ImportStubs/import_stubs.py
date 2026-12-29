"""Static evidence for individual E8 -> FF25 calls in the pinned x86 listing.

This module reads files as inert bytes. Nothing here dispatches guest or host code.
Use analyze(repo), then index the returned sites by the exact CALL PC, not by thunk.
"""
import argparse
from bisect import bisect_left
from collections import Counter, defaultdict
import csv
from dataclasses import dataclass
import gzip
import hashlib
import io
import json
from pathlib import Path
import struct

IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUNCTIONS = 'e802a8a0960dc9f8bfb683ed6e2d5f61decf08660b5b3050b47f6c4fd9d1222e'
W5_INDEX = '87ada2d5afdd7a49ee16db03969c08181fc8996d96db2f3b7edae0c3202a9265'
W3_INDEX = 'e340bc38f9365eaf7c36f22e82daf9087bb686f8992fc500b2ef3ee746ee7ab6'
CALL_FACTS = 'f5d332357f883a7bd8c02e34a502151a958327877554b29a30e973527e76b904'
IMPORT_POLICY = '95fcd62539f1e6bcf51b8edd17527e022d4dfec4c95a639463503ff78d000d63'
BLOB = 'sho.text.jsonl.gz'
MODULE = 'MSVCR80.dll'
SERVICES = {'memcpy': 'memory_copy', 'memset': 'memory_set'}
ESP = ['register', 16, 4]
RAM = ['const', 417, 8]  # Ghidra's LOAD/STORE address-space selector, not pointer width.


def need(condition, message):
    if not condition:
        raise ValueError(message)


def pinned(path, sha):
    data = path.read_bytes()
    need(hashlib.sha256(data).hexdigest() == sha, f'identity mismatch: {path.name}')
    return data


def tsv(data):
    # Keep large ledgers as bytes; do not materialize every row simultaneously.
    return csv.DictReader(io.TextIOWrapper(io.BytesIO(data), encoding='ascii', newline=''), delimiter='\t')


@dataclass(frozen=True)
class Binding:
    slot: int
    module: str
    name: str
    table: str
    kind: str
    bound: bool

    def exact(self):
        return (self.module == MODULE and self.name in SERVICES and self.kind == 'name'
                and self.table == 'import' and self.bound is False and 0 < self.slot <= 0xfffffffc
                and self.slot % 4 == 0)


def pe_slots(image):
    """Read just the normal import descriptors and unbound ILT/IAT pairs. Pinned PE only."""
    # These fixed RVA/file windows are specific to the SHA above. Verify them from section headers.
    u32 = lambda i: struct.unpack_from('<I', image, i)[0]
    pe = u32(0x3c)
    opt = pe + 24
    machine, nsects, _, _, _, optlen, _ = struct.unpack_from('<HHIIIHH', image, pe + 4)
    base = u32(opt + 28)
    need(image[:2] == b'MZ' and image[pe:pe+4] == b'PE\0\0' and machine == 0x14c
         and image[opt:opt+2] == b'\x0b\x01' and base == 0x400000, 'not pinned PE32')
    secs = {}
    for i in range(nsects):
        at = opt + optlen + i*40
        name = image[at:at+8].rstrip(b'\0')
        virtual, rva, length, file_at = struct.unpack_from('<4I', image, at + 8)
        if name in (b'.text', b'.rdata'):
            need(rva == file_at and name not in secs and virtual <= length, 'unexpected RVA mapping')
            secs[name] = (rva, rva + virtual, u32(at+36))
    text_lo, text_hi, text_flags = secs[b'.text']
    lo, hi, flags = secs[b'.rdata']
    need(text_flags == 0x60000020 and flags == 0x40000040, 'unexpected section rights')
    def read_rdata(rva, size):
        need(lo <= rva < rva + size <= hi, 'import data outside read-only section')
        return rva
    def cstr(rva):
        read_rdata(rva, 1)
        end = image.find(b'\0', rva, hi)
        need(end > rva, 'invalid import string')
        return image[rva:end].decode('ascii')
    directory = lambda n: struct.unpack_from('<II', image, opt + 96 + 8*n)
    need(directory(11) == directory(13) == (0, 0), 'bound/delay import directory')
    desc, size = directory(1)
    read_rdata(desc, size)
    iat_lo, iat_size = directory(12)
    read_rdata(iat_lo, iat_size)
    rows = []
    for at in range(desc, desc + size - 19, 20):
        ilt, stamp, chain, name, iat = struct.unpack_from('<5I', image, at)
        if not any((ilt, stamp, chain, name, iat)):
            break
        module = cstr(name)
        need(ilt and iat and not stamp and not chain, 'non-normal import descriptor')
        i = 0
        while True:
            slot = iat + 4*i
            need(iat_lo <= slot <= iat_lo + iat_size - 4, 'outside IAT directory')
            word = u32(read_rdata(ilt + 4*i, 4))
            need(word == u32(read_rdata(slot, 4)), 'ILT and IAT disagree')
            if not word:
                break
            ordinal = bool(word & 0x80000000)
            rows.append(Binding(base + slot, module, str(word & 0xffff) if ordinal else cstr(word+2),
                                'import', 'ordinal' if ordinal else 'name', False))
            i += 1
    else:
        raise ValueError('unterminated import descriptors')
    return unique_bindings(rows), (base + text_lo, base + text_hi)


def unique_bindings(rows):
    """No alias address or duplicate exact identity; no normalization of names."""
    by_slot = Counter(r.slot for r in rows)
    by_name = Counter((r.module, r.name) for r in rows)
    return {r.name: r for r in rows if r.exact() and by_slot[r.slot] == by_name[r.module, r.name] == 1}


def check_policy(rows, bindings):
    seen = set()
    slots = {v.slot for v in bindings.values()}
    for r in rows:
        if r['image'] != 'sho.exe':
            continue
        slot = int(r['iat_va'], 16)
        if slot not in slots and not (r['module'] == MODULE and r['name'] in SERVICES):
            continue
        b = bindings.get(r['name'])
        need(b and b.name not in seen and b.slot == slot and b.module == r['module']
             and (r['view'], r['table'], r['kind'], r['selector'], r['provider'], r['disposition'], r['forwarders'])
             == ('disk', 'import', 'name', b.name, 'host', 'MAPPED', ''), 'import policy mismatch')
        seen.add(b.name)
    need(seen == SERVICES.keys(), 'incomplete PE/policy binding')


@dataclass(frozen=True)
class Function:
    entry: int
    name: str
    thunk: bool
    size: int
    ranges: tuple  # half-open


class Owners:
    def __init__(self, functions):
        self.functions = {}
        spans = []
        for f in functions:
            need(f.entry not in self.functions, 'duplicate function entry')
            self.functions[f.entry] = f
            spans.extend((lo, hi, f.entry) for lo, hi in f.ranges)
        self.spans = sorted(spans)
        self.starts = []
        self.max_end = []
        end = 0
        for lo, hi, _ in self.spans:
            need(lo < hi, 'empty function range')
            self.starts.append(lo)
            end = max(end, hi)
            self.max_end.append(end)

    def sole(self, start, size):
        """Every byte must be covered by exactly one complete range, no interior sharing."""
        end = start + size
        index = bisect_left(self.starts, end) - 1
        owner = None
        while index >= 0 and self.max_end[index] > start:
            lo, hi, entry = self.spans[index]
            if hi > start:
                if owner is not None or lo > start or hi < end:
                    return None
                owner = entry
            index -= 1
        return owner


def functions(rows):
    for r in rows:
        spans = []
        for pair in r['inclusive_ranges'].split(';'):
            a, b = pair.split('-')
            spans.append((int(a, 16), int(b, 16) + 1))
        yield Function(int(r['entry_va'], 16), r['name'], r['thunk'] == '1', int(r['body_byte_count']), tuple(spans))


@dataclass(frozen=True)
class Thunk:
    entry: int
    binding: Binding
    encoding: bytes


def thunk_at(f, binding, owners, code, row):
    """A tail jump gets no service: this validates only a callee-side ingredient."""
    if (binding is None or not binding.exact() or not f.thunk or f.name != binding.name or f.size != 6
            or f.ranges != ((f.entry, f.entry+6),) or owners.sole(f.entry, 6) != f.entry):
        return None
    if code != b'\xff\x25' + binding.slot.to_bytes(4, 'little'):
        return None
    if row != [f.entry, 6, 'JMP', [['BRANCHIND', None, [['ram', binding.slot, 4]]]]]:
        return None
    return Thunk(f.entry, binding, code)


@dataclass(frozen=True)
class Site:
    pc: int
    owner: int
    resume: int
    thunk: int
    slot: int
    name: str
    encoding: bytes


def recognize(pc, code, row, next_row, thunks, owners):
    """One proven guest CALL PC or rejection; never a grant keyed on an IAT slot or thunk."""
    if len(code) != 5 or code[:1] != b'\xe8' or not 0 <= pc <= 0xffffffff - 5:
        return None, 'not-rel32'
    resume = pc + 5
    target = (resume + int.from_bytes(code[1:], 'little', signed=True)) & 0xffffffff
    thunk = thunks.get(target)
    if thunk is None:
        return None, 'not-certified-thunk'
    ops = [['INT_SUB', ESP, [ESP, ['const', 4, 4]]], ['STORE', None, [RAM, ESP, ['const', resume, 4]]],
           ['CALL', None, [['ram', target, 4]]]]
    if row != [pc, 5, 'CALL', ops]:
        return None, 'call-pcode'
    owner = owners.sole(pc, 5)
    if owner is None or owners.functions[owner].thunk:
        return None, 'call-owner'
    if (not isinstance(next_row, list) or len(next_row) != 4 or next_row[0] != resume
            or type(next_row[1]) is not int or not 1 <= next_row[1] <= 15
            or owners.sole(resume, next_row[1]) != owner):
        return None, 'resume-owner-or-boundary'
    return Site(pc, owner, resume, target, thunk.binding.slot, thunk.binding.name, code), 'exact'


class Listing:
    """Hash each selected gzip member. Deserialize only requested starts. Never import the exporter."""
    def __init__(self, directory):
        self.dir = directory
        self.index = json.loads(pinned(directory / 'index.json', W5_INDEX))
        need((self.index['sha256'], self.index['language'], self.index['compiler'], self.index['ram_id']) ==
             (IMAGE, 'x86:LE:32:default', 'windows', 417), 'listing identity')
        def artifact(suffix):
            name = BLOB + suffix
            return pinned(directory / name, self.index['artifacts'][name])
        regs = {(int(r['offset'], 16), int(r['bytes'])): r['name'] for r in tsv(artifact('.registers.tsv'))}
        need(regs.get((16, 4)) == 'ESP', 'x86 ESP metadata')
        self.widths = artifact('.widths')
        self.bands = {int(r['band_va'], 16): r for r in tsv(artifact('.tsv'))}

    def band(self, va):
        r = self.bands[va]
        with (self.dir / BLOB).open('rb') as f:
            f.seek(int(r['file_offset']))
            data = f.read(int(r['compressed_bytes']))
        need(hashlib.sha256(data).hexdigest() == self.index['bands'][r['band_va']], f'modified band {va:#x}')
        i, size = int(r['widths_offset']), int(r['widths_bytes'])
        return gzip.decompress(data), memoryview(self.widths)[i:i+size]

    def rows(self, band, raw, widths, addresses):
        rows = sparse_rows(raw, widths, addresses)
        # A member boundary is not an x86 instruction boundary. A listed instruction
        # in the neighboring member must not cover any byte of the selected interval.
        for near, neighbor, before in (([a for a in rows if a < band + 14], band - 65536, True),
                ([a for a, r in rows.items() if a + r[1] > band + 65536], band + 65536, False)):
            if near and neighbor in self.bands:
                other, _ = self.band(neighbor)
                pos = len(other) if before else 0
                for a in near:
                    if not disjoint(other, a, a + rows[a][1], pos, pos):
                        del rows[a]
        return rows


def header(raw, pos):
    split = raw.index(b',', pos)
    return int(raw[pos+1:split]), int(raw[split+1:raw.index(b',', split+1)])


def disjoint(raw, lo, hi, left, right):
    """The selected record is [left,right); check nearby sorted records in the same bytes."""
    while left:
        pos = raw.rfind(b'\n', 0, left-1) + 1
        va, size = header(raw, pos)
        if va + 15 <= lo:
            break
        if va + size > lo:
            return False
        left = pos
    return right == len(raw) or header(raw, right)[0] >= hi


def sparse_rows(raw, widths, addresses):
    """Ascending exact lookup; count sidecar operands only once across the intervening bytes."""
    rows = {}
    prev = w = 0
    for va in sorted(addresses):
        key = b'[' + str(va).encode('ascii') + b','
        if raw.startswith(key):
            pos = 0
        else:
            found = raw.find(b'\n' + key, prev)
            if found < 0:
                continue
            pos = found + 1
        w += raw.count(b'["space",', prev, pos)
        prev = pos
        end = raw.index(b'\n', pos)
        row = json.loads(raw[pos:end])
        if not 1 <= row[1] <= 15 or not disjoint(raw, va, va + row[1], pos, end + 1):
            continue
        k = w
        for op, _, inputs in row[3]:
            if op in ('LOAD', 'STORE'):
                need(inputs[0] == ['space', 'ram', 0] and k < len(widths), 'invalid RAM width metadata')
                inputs[0] = ['const', 417, widths[k]]
                k += 1
        rows[va] = row
    return rows


def candidate_starts(raw, entries):
    """Only the two address-bearing direct CALL p-code operands, never register/indirect flows."""
    for entry in entries:
        needle = b'["CALL",null,[["ram",' + str(entry).encode('ascii') + b',4]]]'
        pos = 0
        while (hit := raw.find(needle, pos)) != -1:
            begin = raw.rfind(b'\n', 0, hit) + 1
            yield int(raw[begin+1:raw.index(b',', begin)])
            pos = hit + len(needle)


def analyze(repo):
    """Return (exact PC->Site, diagnostic counts). Pinned inputs only; no ambient artifact imports."""
    runs = repo / 'runs'
    w5 = runs / 'sho-bringup-913311e/export'
    w3 = runs / 'sho-wave3-913311e'
    image = pinned(repo / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    bindings, text = pe_slots(image)
    check_policy(tsv(pinned(runs / 'sho-wave2-913311e/output/ImportPolicy/sites.tsv', IMPORT_POLICY)), bindings)
    def code(va, n):
        return image[va-0x400000:va-0x400000+n] if text[0] <= va < va+n <= text[1] else b''
    owners = Owners(functions(tsv(pinned(w5 / 'functions.tsv', FUNCTIONS))))
    listing = Listing(w5 / 'indexed')
    candidates = [f for f in owners.functions.values() if f.name in bindings]
    # Reject duplicate symbolic entries even when one of the competing shapes looks right.
    need(Counter(f.name for f in candidates) == Counter(SERVICES.keys()), 'nonunique or missing thunk names')
    groups = defaultdict(set)
    for f in candidates:
        groups[f.entry & ~65535].add(f.entry)
    thunk_rows = {}
    for band, starts in groups.items():
        thunk_rows.update(listing.rows(band, *listing.band(band), starts))
    thunks = {}
    for f in candidates:
        t = thunk_at(f, bindings[f.name], owners, code(f.entry, 6), thunk_rows.get(f.entry))
        need(t is not None, f'invalid thunk {f.entry:#x}')
        thunks[t.entry] = t

    # W3 enumerates all its listed CALL sites. Reuse its pinned TSV for unchanged bands;
    # W5 also added instructions, so query exactly the two direct targets in changed bands.
    old = json.loads(pinned(w3 / 'export/indexed/index.json', W3_INDEX))
    changed = {int(k,16) for k,h in listing.index['bands'].items() if old['bands'].get(k) != h}
    old_sites = set()
    facts = tsv(pinned(w3 / 'output/CallFacts/call_targets.tsv', CALL_FACTS))
    target_keys = {f'{entry:08x}' for entry in thunks}
    for r in facts:
        if r['static_target'] in target_keys and r['form'] == 'rel32':
            old_sites.add(int(r['site_va'], 16))
    starts = defaultdict(set)
    for pc in old_sites:
        starts[pc & ~65535].add(pc)
    all_sites = set()
    records = {}
    cross_band = defaultdict(set)
    for band in sorted(changed | starts.keys()):
        raw, widths = listing.band(band)
        sites = starts[band]
        if band in changed:
            sites.update(candidate_starts(raw, thunks))
        all_sites.update(sites)
        requested = set(sites)
        for pc in sites:
            resume_band = (pc+5) & ~65535
            if band == resume_band:
                requested.add(pc+5)
            else:
                cross_band[resume_band].add(pc+5)
        records.update(listing.rows(band, raw, widths, requested))
    for band, requested in cross_band.items():
        if band in listing.bands:
            records.update(listing.rows(band, *listing.band(band), requested))
    exact, reasons, by_import, rejected = {}, Counter(), Counter(), {}
    for pc in sorted(all_sites):
        site, why = recognize(pc, code(pc, 5), records.get(pc), records.get(pc+5), thunks, owners)
        reasons[why] += 1
        if site is not None:
            exact[pc] = site
            by_import[site.name] += 1
        else:
            rejected[hex(pc)] = why
    summary = dict(image_sha256=IMAGE, w5_functions_sha256=FUNCTIONS, w5_index_sha256=W5_INDEX,
                   scope='static exact CALL sites only', old_candidates=len(old_sites),
                   additional_w5_candidates=len(all_sites-old_sites), changed_bands_queried=len(changed),
                   candidates=len(all_sites), exact_sites=len(exact), by_import=dict(sorted(by_import.items())),
                   decisions=dict(sorted(reasons.items())), rejected=rejected,
                   thunks={t.binding.name: [hex(t.entry), hex(t.binding.slot)] for t in thunks.values()})
    return exact, summary


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('repo', type=Path)
    p.add_argument('--sites', type=Path, help='write exact-site evidence TSV (not policy)')
    p.add_argument('--pc', type=lambda s: int(s, 0), help='query one exact caller site; absent returns 1')
    args = p.parse_args()
    try:
        exact, summary = analyze(args.repo)
        if args.sites:
            with args.sites.open('w', encoding='ascii', newline='') as f:
                out = csv.writer(f, delimiter='\t', lineterminator='\n')
                out.writerow('pc owner resume thunk slot module name service call_bytes thunk_bytes'.split())
                for s in exact.values():
                    out.writerow([*(hex(n) for n in (s.pc, s.owner, s.resume, s.thunk, s.slot)), MODULE, s.name,
                                  SERVICES[s.name], s.encoding.hex(), (b'\xff\x25'+s.slot.to_bytes(4,'little')).hex()])
        if args.pc is not None:
            s = exact.get(args.pc)
            print(json.dumps(None if s is None else dict(pc=hex(s.pc), resume=hex(s.resume), owner=hex(s.owner),
                             thunk=hex(s.thunk), slot=hex(s.slot), module=MODULE, name=s.name)))
            return int(s is None)
        print(json.dumps(summary, indent=2, sort_keys=True))
        return 0
    except (ValueError, OSError, KeyError, struct.error) as err:
        p.error(str(err))


if __name__ == '__main__':
    raise SystemExit(main())
