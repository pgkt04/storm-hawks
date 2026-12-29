"""Check the two sho CRT tables in static exports. No PE, disassembly or callback execution.

The slot map is ordered by table phase and increasing dword address, not target VA.
Unknown coverage is retained. No output of this tool constitutes a callable edge.
"""
import argparse
from bisect import bisect_left
from collections import Counter
import csv
from dataclasses import dataclass
import gzip
import hashlib
import io
import json
import mmap
from pathlib import Path
import re
import struct
import sys

IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
LISTING = 'sho.text.jsonl.gz'
LISTING_ID = '714d653dbfe33983bb020ea2dad51eff19ab6b8a7bd4cc4f80f5515d8aca99ef'
PAGE, BAND, DWORD = 4096, 65536, 4
TEXT_BEGIN, TEXT_END = 0x401000, 0x8a37f7
OWNER = 0x694ce9
MODULE = 'MSVCR80.dll'
POLICY = 'crt.constructor_dispatch'
FIELDS = ('phase', 'index', 'slot_va', 'target_va', 'order_witness', 'w1_header', 'w3_owner',
          'w3_header', 'w4_site', 'w4_kind', 'w4_reason', 'w4_body_stops')


@dataclass(frozen=True)
class Table:
    phase: str
    symbol: str
    call: int
    thunk: int
    iat: int
    begin: int
    end: int
    reason: str

    def slots(self):
        return range(self.begin, self.end, DWORD)


C = Table('C', '_initterm_e', 0x694d78, 0x695734, 0x8a4534, 0x8a68d4, 0x8a68e0, 'call-thunk')
CPP = Table('C++', '_initterm', 0x694da1, 0x69572e, 0x8a4538, 0x8a4a48, 0x8a68d0, 'offline:' + POLICY)
TABLES = (C, CPP)
# C has no W1 CrtRoots slot ledger. These are the three W4 data words, not three function entries.
C_PROFILE = dict(zip(C.slots(), (0, 0x694ec8, 0x6958aa), strict=True))
SITES_HEADER = 'va size ops owner mnemonic kind target reason'.split()
UNKNOWN = 'unknown'
GUARDS = {0x694d66: 0x694d88, 0x694d95: 0x694db2}
C_RESULT = (0x694d7f, 0x694d81, 0x694d83)


def check(ok, reason):
    if not ok:
        raise ValueError(reason)


def tsv(path, fields):
    with path.open('r', encoding='ascii', newline='') as f:
        reader = csv.DictReader(f, delimiter='\t')
        check(reader.fieldnames and set(fields) <= set(reader.fieldnames), f'missing header fields: {path.name}')
        yield from reader


def page_prefixes(path, needed):
    """Read only referenced page literals and page records. Missing is not zero."""
    pages = {}
    with path.open('rb') as f, mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ) as data:
        table = data.rfind(b'constexpr Page records[] = {')
        check(table >= 0, 'missing image page directory')
        end = data.find(b'};', table)
        check(end >= 0, 'incomplete image page directory')
        for page in sorted(needed):
            address = f'{page:x}'.encode('ascii')
            prefix = b'    {0x' + address + b', '
            pos = data.find(prefix, table, end)
            if pos < 0:
                continue
            check(data.find(prefix, pos + 1, end) < 0, f'duplicate mapping at {page:#x}')
            record = data[pos:data.find(b'\n', pos)].rstrip()
            symbol = b'page_' + address
            if record == prefix + b'Rights::read, {}},':
                pages[page] = bytes(PAGE)
                continue
            check(record == prefix + b'Rights::read, prefix(' + symbol + b')},', f'unexpected mapping at {page:#x}')
            decl = b'constexpr pcode::u8 ' + symbol + b'[] ='
            at = data.find(decl, 0, table)
            if at < 0:
                continue
            at += len(decl)
            stop = data.find(b';', at, min(table, at + 6 * PAGE))
            check(stop >= 0, f'incomplete literal for {page:#x}')
            literals = data[at:stop]
            check(re.fullmatch(rb'(?:\s*"(?:\\x[0-9a-f]{2})+")+\s*', literals), f'invalid literal at {page:#x}')
            raw = bytes.fromhex(b''.join(re.findall(rb'\\x([0-9a-f]{2})', literals)).decode('ascii'))
            check(0 < len(raw) <= PAGE, f'oversized literal at {page:#x}')
            # The mapped page is zero-extended after its *explicit* prefix, not on a missing mapping.
            pages[page] = raw.ljust(PAGE, b'\0')
    return pages


def word_at(pages, slot):
    base = slot // PAGE * PAGE
    return None if base not in pages else struct.unpack_from('<I', pages[base], slot - base)[0]


def image_bounds(header):
    check(header['image_sha256'] == IMAGE and header['page_size'] == PAGE, 'wrong generated image header')
    sections = [s for s in header['sections'] if s['name'] == '.rdata']
    check(len(sections) == 1 and sections[0]['rights'] == 'read', 'missing read-only .rdata')
    first = int(sections[0]['va'], 16)
    limit = first + sections[0]['initialized_bytes']
    iat = header['iat']
    start = int(iat['va'], 16)
    end = start + iat['bytes']
    check(iat['policy'] == 'zeroed, read-only' and first <= start < end <= limit, 'wrong guest IAT header')
    for t in TABLES:
        check(start <= t.iat <= end - DWORD and end <= t.begin < t.end <= limit,
              f'{t.phase} thunk or table outside its declared region')
    return {'begin': hex(start), 'end_exclusive': hex(end), 'policy': iat['policy']}


def reference(path, spec):
    out, last = {}, spec.begin - DWORD
    for row in tsv(path, ('slot_va', 'target_va')):
        slot, target = int(row['slot_va'], 16), int(row['target_va'], 16)
        check(slot in spec.slots() and slot > last, f'out-of-range, duplicate or reordered reference slot {slot:#x}')
        out[slot], last = target, slot
    return out


def slot_order(spec, pages, expected, source):
    for index, slot in enumerate(spec.slots()):
        word = word_at(pages, slot)
        if word is not None and slot in expected:
            check(word == expected[slot], f'{spec.phase} slot {slot:#x}: expected {expected[slot]:#x}, got {word:#x}')
        if word:
            check(TEXT_BEGIN <= word < TEXT_END, f'{spec.phase} slot {slot:#x}: outside first-party .text')
        state = source if word is not None and slot in expected else UNKNOWN
        yield index, slot, word, state


def sparse_listing(indexed, wanted):
    """Read only queried bands; deserialize only the requested instruction starts."""
    index = json.loads((indexed / 'index.json').read_bytes())
    check((index['sha256'], index['language'], index['artifacts'][LISTING]) ==
          (IMAGE, 'x86:LE:32:default', LISTING_ID), 'wrong W3 listing identity')
    required = {pc // BAND * BAND for pc in wanted}
    seen, out = set(), {}
    with (indexed / LISTING).open('rb') as f:
        for row in tsv(indexed / (LISTING + '.tsv'), ('band_va', 'file_offset', 'compressed_bytes')):
            base = int(row['band_va'], 16)
            if base not in required:
                continue
            check(base not in seen, f'duplicate W3 band {base:#x}')
            seen.add(base)
            f.seek(int(row['file_offset']))
            block = f.read(int(row['compressed_bytes']))
            check(hashlib.sha256(block).hexdigest() == index['bands'][row['band_va']], f'changed W3 band {base:#x}')
            with gzip.GzipFile(fileobj=io.BytesIO(block)) as plain:
                for line in plain:
                    address = int(line[1:line.index(b',')])
                    if address in wanted:
                        check(address not in out, f'duplicate W3 header {address:#x}')
                        out[address] = json.loads(line)
    check(seen == required, 'missing W3 instruction band')
    return out


def sparse_sites(path, wanted):
    """Seek a lower bound in the sorted W4 TSV for each queried band, then scan only its requested range."""
    groups = {}
    for va in wanted:
        groups.setdefault(va // BAND, []).append(va)
    out = {}
    with path.open('rb') as f:
        fields = f.readline().decode('ascii').split()
        check(fields == SITES_HEADER, 'unexpected W4 site header')
        start = f.tell()
        size = f.seek(0, 2)
        for group in groups.values():
            low, high = min(group), max(group)
            a, b = start, size
            while b - a > BAND:
                mid = (a + b) // 2
                f.seek(mid)
                f.readline()  # finish the partial row
                row = f.readline()
                if row and int(row.partition(b'\t')[0], 16) < low:
                    a = f.tell()  # a is always a row start
                else:
                    b = mid
            f.seek(a)
            previous = -1
            for row in f:
                va = int(row.partition(b'\t')[0], 16)
                check(previous < va, f'non-monotone W4 site near {va:#x}')
                previous = va
                if va > high:
                    break
                if va >= low and va in wanted:
                    out[va] = dict(zip(fields, row.decode('ascii').rstrip('\r\n').split('\t'), strict=True))
    return out


def owners(path, roots):
    """Test component intervals, including noncontiguous function bodies."""
    pcs = sorted(roots)
    out = {}
    for r in tsv(path, ('entry_va', 'inclusive_ranges', 'thunk', 'name')):
        for span in r['inclusive_ranges'].split(';'):
            a, b = (int(x, 16) for x in span.split('-'))
            i = bisect_left(pcs, a)
            while i < len(pcs) and pcs[i] <= b:
                pc = pcs[i]
                check(pc not in out, f'conflicting owner at {pc:#x}')
                out[pc] = r
                i += 1
    return out


def w1_headers(path, roots):
    manifest = json.loads(path.read_bytes())
    check(manifest['sha256'] == IMAGE, 'wrong W1 seeded DB identity')
    out = {}
    for f in manifest['functions']:
        pc = int(f['va'], 16)
        if pc in roots:
            check(pc not in out, f'duplicate W1 header at {pc:#x}')
            out[pc] = 'seeded-pseudoc' if f['error'] is None and f['file'] else UNKNOWN
    return out


def anchor_pcs(spec):
    return {spec.call + delta for delta in (-10, -5, 0, 5, 6)} | {spec.thunk}


def verify_anchor(spec, listing, db, sites, imports):
    """Match stack writes, exact thunk slot, caller cleanup, W2 names and emitted W4 stops."""
    esp = ['register', 16, DWORD]
    space = ['space', 'ram', 0]
    def c(x): return ['const', x, DWORD]
    def ram(x): return ['ram', x, DWORD]
    def tmp(n): return n and n[0] == 'unique' and n[2] == DWORD
    def ops(va, size, name):
        rec = listing.get(va)
        check(rec and rec[:3] == [va, size, name], f'missing or wrong W3 {name} at {va:#x}')
        return rec[3]
    down = ['INT_SUB', esp, [esp, c(DWORD)]]
    up = ['INT_ADD', esp, [esp, c(DWORD)]]
    for pc, value in ((spec.call - 10, spec.end), (spec.call - 5, spec.begin)):
        p = ops(pc, 5, 'PUSH')
        t = p[0][1]
        check(tmp(t) and p == [['COPY', t, [c(value)]], down, ['STORE', None, [space, esp, t]]],
              f'wrong CRT table bound/stack push at {pc:#x}')
    check(ops(spec.call, 5, 'CALL') == [down, ['STORE', None, [space, esp, c(spec.call + 5)]],
                                        ['CALL', None, [ram(spec.thunk)]]], f'wrong call/return slot at {spec.call:#x}')
    for pc in (spec.call + 5, spec.call + 6):
        p = ops(pc, 1, 'POP')
        t = p[0][1]
        check(tmp(t) and p == [['COPY', t, [c(0)]], ['LOAD', t, [space, esp]], up,
                              ['COPY', ['register', 4, DWORD], [t]]], f'wrong caller cleanup at {pc:#x}')
    check(ops(spec.thunk, 6, 'JMP') == [['BRANCHIND', None, [ram(spec.iat)]]], f'wrong IAT thunk at {spec.thunk:#x}')
    for pc in anchor_pcs(spec) - {spec.thunk}:
        check(pc in db and int(db[pc]['entry_va'], 16) == OWNER, f'missing W3 CRT caller owner at {pc:#x}')
    row = db.get(spec.thunk)
    check(row and int(row['entry_va'], 16) == spec.thunk and row['thunk'] == '1', f'missing W3 thunk {spec.thunk:#x}')
    check(imports.get(spec.iat) == [(MODULE, spec.symbol)], f'missing or ambiguous sho.exe import at {spec.iat:#x}')
    for pc, who, kind, reason in ((spec.call, OWNER, 'CALL', spec.reason),
                                  (spec.thunk, spec.thunk, 'JMP', 'indirect-or-local-branch')):
        r = sites.get(pc)
        check(r and (r['mnemonic'], r['kind'], r['reason'], int(r['owner'], 16)) == (kind, 'stop', reason, who),
              f'missing or changed W4 stop at {pc:#x}')
    check(int(sites[spec.call]['target'], 16) == spec.thunk, f'wrong W4 thunk at {spec.call:#x}')


def verify_result_path(listing):
    for pc, skip in GUARDS.items():
        row = listing.get(pc)
        check(row and row[1:3] == [2, 'JNZ'] and row[3][-1][0] == 'CBRANCH' and
              row[3][-1][2][0] == ['ram', skip, 4], f'wrong conditional phase skip at {pc:#x}')
    test, jz, jmp = (listing.get(pc) for pc in C_RESULT)
    eax, zf = ['register', 0, 4], ['register', 518, 1]
    check(test and test[1:3] == [2, 'TEST'], 'missing C-result test')
    ands = [out for op, out, args in test[3] if op == 'INT_AND' and args == [eax, eax]]
    check(len(ands) == 1 and ['INT_EQUAL', zf, [ands[0], ['const', 0, 4]]] in test[3], 'wrong C-result test')
    check(jz and jz[1:] == [2, 'JZ', [['CBRANCH', None, [['ram', 0x694d8e, 4], zf]]]], 'wrong zero continuation')
    check(jmp and jmp[1:] == [5, 'JMP', [['BRANCH', None, [['ram', 0x694eb6, 4]]]]], 'wrong failure edge')


def coverage(pc, w1, w3, w4, headers, sites):
    a, b, h, s = w3.get(pc), w4.get(pc), headers.get(pc), sites.get(pc)
    def owner(row): return None if row is None else int(row['entry_va'], 16)
    a_owner, b_owner = owner(a), owner(b)
    if a and b:
        check(a_owner == b_owner, f'W3/W4 owner mismatch at {pc:#x}')
    s_owner = None
    if s:
        s_owner = int(s['owner'], 16) if s['owner'] else None
        if b:
            check(s_owner == b_owner, f'W4 site/body owner mismatch at {pc:#x}')
        if a:
            check(s_owner == a_owner, f'W3 owner/W4 site disagreement at {pc:#x}')
        if h:
            check((h[1], h[2], len(h[3])) == (int(s['size']), s['mnemonic'], int(s['ops'])),
                  f'W3/W4 instruction header mismatch at {pc:#x}')
    label = UNKNOWN if not s or (s_owner and not b) else 'entry' if b_owner == pc else 'interior' if b_owner else 'orphan'
    return (w1.get(pc, UNKNOWN), hex(a_owner) if a else UNKNOWN, h[2] if h else UNKNOWN,
            label, s['kind'] if s else UNKNOWN, (s['reason'] or '-') if s else UNKNOWN,
            b['stops'] if b_owner == pc else UNKNOWN)


def analyze(repo, ref=None, export=None, gen=None):
    runs = repo / 'runs'
    one, two, three, four = [runs / f'sho-{w}-913311e' for w in ('wave1', 'wave2', 'wave3', 'whole')]
    export = export if export is not None else three / 'export'
    gen = gen if gen is not None else four / 'generated'
    w4_id = json.loads((gen / 'program.json').read_bytes())
    check((w4_id['image'], w4_id['listing']) == (IMAGE, LISTING_ID), 'wrong W4 program identity')
    iat = image_bounds(json.loads((gen / 'image_data.json').read_bytes()))
    needed = {base for t in TABLES for base in range(t.begin // PAGE * PAGE, t.end, PAGE)}
    needed.update(t.iat // PAGE * PAGE for t in TABLES)
    pages = page_prefixes(gen / 'image_data.cpp', needed)
    for spec in TABLES:
        check(word_at(pages, spec.iat) in (0, None), f'nonzero guest IAT entry at {spec.iat:#x}')
    expected_cpp = reference(ref or one / 'output/CrtRoots/table.tsv', CPP)
    order = {C: list(slot_order(C, pages, C_PROFILE, 'W4-profile')),
             CPP: list(slot_order(CPP, pages, expected_cpp, 'W1-table'))}
    roots = {word for seq in order.values() for _, _, word, _ in seq if word}
    anchors = {pc for t in TABLES for pc in anchor_pcs(t)} | set(C_RESULT) | GUARDS.keys()
    wanted = roots | anchors
    w3 = owners(export / 'functions.tsv', wanted)
    w4 = owners(gen / 'functions.tsv', wanted)
    w1 = w1_headers(one / 'shared/initializers/manifest.json', roots)
    headers = sparse_listing(export / 'indexed', wanted)
    sites = sparse_sites(gen / 'sites.tsv', wanted)
    imports = {}
    for r in tsv(two / 'output/ImportPolicy/sites.tsv', ('image', 'view', 'table', 'iat_va', 'module', 'kind', 'name')):
        if (r['image'], r['view'], r['table'], r['kind']) == ('sho.exe', 'disk', 'import', 'name'):
            imports.setdefault(int(r['iat_va'], 16), []).append((r['module'], r['name']))
    policy_rows = [r for r in tsv(two / 'output/BootGate/checkpoints.tsv', ('image', 'id', 'primary_va', 'if_presented'))
                   if r['image'] == 'sho' and r['id'] == POLICY]
    check(len(policy_rows) == 1 and (int(policy_rows[0]['primary_va'], 16), policy_rows[0]['if_presented']) ==
          (CPP.call, 'unsupported'), 'missing or changed constructor checkpoint')
    verify_result_path(headers)
    report = {'image': IMAGE, 'scope': 'static table order and entry coverage only; effects and activation unknown',
              'guest_iat': iat,
              'abi': {'machine': 'x86-32 little-endian', 'helper_convention': '__cdecl',
                      'pre_call_slots': ['ESP+0: begin', 'ESP+4: end_exclusive'],
                      'thunk_entry_slots': ['ESP+0: return VA', 'ESP+4: begin', 'ESP+8: end_exclusive'],
                      'caller_cleanup_bytes': 8, 'callback_args': 0, 'entry_width_bytes': DWORD,
                      'expected_walk': 'increasing slot VA, skip null words, upper bound excluded'},
              'order': 'C then C++ on applicable fresh-state path only; both dispatch sites have a state guard',
              'checkpoint': {'site': hex(CPP.call), 'id': POLICY, 'if_presented': 'unsupported'}, 'tables': []}
    slots = []
    complete = True
    for t in TABLES:
        verify_anchor(t, headers, w3, sites, imports)
        unique, counts, kinds = set(), Counter(), Counter()
        for i, va, word, witness in order[t]:
            cell = (t.phase, i, hex(va), UNKNOWN if word is None else hex(word), witness)
            if witness == UNKNOWN:
                counts['unknown_order'] += 1
                complete = False
            if word is None or word == 0:
                counts['missing_word' if word is None else 'null'] += 1
                slots.append(cell + ('-',) * (len(FIELDS) - len(cell)))
                continue
            unique.add(word)
            cov = coverage(word, w1, w3, w4, headers, sites)
            slots.append(cell + cov)
            w1_header, owner, header, site, kind, _, stops = cov
            counts['nonnull'] += 1
            counts['w1_seeded_headers'] += w1_header != UNKNOWN
            counts['w3_instruction_starts'] += header != UNKNOWN
            counts['w3_entry' if owner == hex(word) else 'w3_owner_unknown' if owner == UNKNOWN else 'w3_interior'] += 1
            counts['w4_site_' + site] += 1
            if stops != UNKNOWN:
                counts['w4_body_with_stops' if int(stops) else 'w4_body_zero_local_stops'] += 1
            kinds[kind] += 1
        report['tables'].append({'phase': t.phase, 'symbol': MODULE + '!' + t.symbol, 'call': hex(t.call),
                                 'thunk': hex(t.thunk), 'iat_slot': hex(t.iat), 'w4_call_stop': t.reason,
                                 'begin': hex(t.begin), 'end_exclusive': hex(t.end), 'slots': len(t.slots()),
                                 'return_va': hex(t.call + 5),
                                 'expected_callback_type': ('int' if t == C else 'void') + ' (__cdecl *)(void)',
                                 'expected_result': ('EAX: int; first nonzero stops C walk; caller branches to '
                                                     '0x694eb6 on nonzero' if t == C else 'void; no EAX result consumed'),
                                 'distinct_nonnull': len(unique), 'counts': dict(sorted(counts.items())),
                                 'first_site_kind': dict(sorted(kinds.items()))})
    report['order_status'] = 'matched' if complete else 'unknown-incomplete-reference-or-data'
    return report, slots, complete


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--repo', type=Path, required=True, help='checkout containing the supplied W1/W2/W3/W4 exports')
    p.add_argument('--reference', type=Path, help='alternate ordered C++ slot_va,target_va TSV (same image)')
    p.add_argument('--w3-export', type=Path, help='directory containing corrected indexed/ and functions.tsv')
    p.add_argument('--w4-generated', type=Path, help='directory containing generated image/program headers and TSVs')
    p.add_argument('--format', choices=('summary', 'slots'), default='summary')
    args = p.parse_args()
    try:
        report, slots, complete = analyze(args.repo, args.reference, args.w3_export, args.w4_generated)
    except (OSError, ValueError, KeyError, IndexError, EOFError) as err:
        p.exit(1, f'CRT evidence rejected or unavailable: {err}\n')
    if args.format == 'slots':
        w = csv.writer(sys.stdout, delimiter='\t', lineterminator='\n')
        w.writerow(FIELDS)
        w.writerows(slots)
    else:
        print(json.dumps(report, indent=2))
    return 0 if complete else 2


if __name__ == '__main__':
    sys.exit(main())
