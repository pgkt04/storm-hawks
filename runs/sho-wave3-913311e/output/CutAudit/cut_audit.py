"""Static audit of code after CALL operator_delete at the end of W0 ranges.

Reads only: the PE file, the W0 function TSV, W2 cut_ranges / return-hypothesis TSVs and
selected bands of the W2 p-code index. Nothing from the inputs is executed.
"""
import argparse
import csv
import hashlib
import json
import struct
import zlib
from bisect import bisect_right
from collections import Counter, defaultdict
from pathlib import Path

import capstone
from capstone import x86

EXE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
DELETE = '??3@YAXPAX@Z'
# Imports whose documented contract is not to return.
NORETURN = {'_CxxThrowException', 'exit', '_exit', 'abort', '?terminate@@YAXXZ', 'ExitProcess',
            'longjmp', '_amsg_exit'}


class Image:
    def __init__(self, data):
        self.data = data
        pe = struct.unpack_from('<I', data, 0x3c)[0]
        if data[pe:pe + 4] != b'PE\0\0' or struct.unpack_from('<H', data, pe + 24)[0] != 0x10b:
            raise ValueError('not PE32')
        count, opt = (struct.unpack_from('<H', data, pe + k)[0] for k in (6, 20))
        self.base = struct.unpack_from('<I', data, pe + 52)[0]
        self.import_rva = struct.unpack_from('<I', data, pe + 128)[0]
        self.sections = []
        for i in range(count):
            at = pe + 24 + opt + 40 * i
            vsize, rva, rsize, raw = struct.unpack_from('<4I', data, at + 8)
            self.sections.append((data[at:at + 8].rstrip(b'\0').decode(), rva + self.base,
                                  min(vsize, rsize), raw))
        _, self.lo, size, raw = next(s for s in self.sections if s[0] == '.text')
        self.hi, self.text = self.lo + size, data[raw:raw + size]

    def offset(self, va):
        for _, start, size, raw in self.sections:
            if start <= va < start + size:
                return va - start + raw
        return None

    def u32(self, va, count=1):
        at = self.offset(va)
        if at is None or self.offset(va + 4 * count - 1) is None:
            return None
        return struct.unpack_from(f'<{count}I', self.data, at)

    def string(self, va):
        at = self.offset(va)
        return self.data[at:self.data.index(b'\0', at)].decode('ascii')

    def imports(self):
        """IAT slot VA -> (dll, name or ordinal)."""
        out, at = {}, self.import_rva + self.base
        while True:
            names, _, _, dll, iat = self.u32(at, 5)
            if not dll:
                return out
            i = 0
            while value := self.u32((names or iat) + self.base + 4 * i)[0]:
                out[iat + self.base + 4 * i] = (
                    self.string(dll + self.base),
                    f'#{value & 0xffff}' if value >> 31 else self.string(value + self.base + 2))
                i += 1
            at += 20


def eh_entries(image):
    """Catch and unwind entry VAs from every MSVC FuncInfo found by magic, own parser."""
    catches, unwinds = set(), set()
    _, start, size, raw = next(s for s in image.sections if s[0] == '.rdata')
    in_text = lambda va: image.lo <= va < image.hi
    for at in range(0, size - 28, 4):
        magic, states, unwind, tries, trymap = struct.unpack_from('<5I', image.data, raw + at)
        if magic & 0x1fffffff not in (0x19930520, 0x19930521, 0x19930522):
            continue
        if states > 4096 or tries > 4096:
            continue
        rows = image.u32(unwind, 2 * states) if states else ()
        blocks = image.u32(trymap, 5 * tries) if tries else ()
        if rows is None or blocks is None:
            continue
        unwinds.update(va for va in rows[1::2] if in_text(va))
        for i in range(tries):
            count, handlers = blocks[5 * i + 3:5 * i + 5]
            table = image.u32(handlers, 4 * count) if 0 < count < 4096 else None
            if table:
                catches.update(va for va in table[3::4] if in_text(va))
    return catches, unwinds


class Audit:
    def __init__(self, image, w0, catches, unwinds):
        self.image, self.w0 = image, w0
        self.catches, self.unwinds = catches, unwinds
        self.spans = sorted((lo, hi, va) for va, (_, ranges) in w0.items() for lo, hi in ranges)
        if any(a[1] > b[0] for a, b in zip(self.spans, self.spans[1:])):
            raise ValueError('W0 ranges overlap')
        self.starts = [s[0] for s in self.spans]
        self.iat = image.imports()
        self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.md.detail = True
        self.lite = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.boundaries = {}

    def span(self, va):
        i = bisect_right(self.starts, va) - 1
        return self.spans[i] if i >= 0 and va < self.spans[i][1] else None

    def next_owned(self, va):
        i = bisect_right(self.starts, va)
        return self.starts[i] if i < len(self.starts) else self.image.hi

    def one(self, va, hi):
        data = self.image.text[va - self.image.lo:min(hi, va + 16) - self.image.lo]
        return next(self.md.disasm(data, va, 1), None)

    def sweep(self, span):
        """Instruction starts of a W0 range by linear decode; empty if it does not tile."""
        lo, hi, _ = span
        if lo not in self.boundaries:
            starts, at = set(), lo
            for va, size, _, _ in self.lite.disasm_lite(
                    self.image.text[lo - self.image.lo:hi - self.image.lo], lo):
                starts.add(va)
                at = va + size
            self.boundaries[lo] = starts if at == hi else set()
        return self.boundaries[lo]

    def import_name(self, ins):
        """Import reached by a direct CALL/JMP through a JMP thunk, or by CALL/JMP [IAT]."""
        op = ins.operands[0]
        if op.type == x86.X86_OP_IMM:
            ins = self.one(op.imm & 0xffffffff, self.image.hi) if (
                self.image.lo <= op.imm & 0xffffffff < self.image.hi) else None
            if ins is None or ins.mnemonic != 'jmp':
                return None
            op = ins.operands[0]
        if op.type != x86.X86_OP_MEM or op.mem.base or op.mem.index:
            return None
        return self.iat.get(op.mem.disp & 0xffffffff, (None, None))[1]

    def trial(self, entry, root):
        """Follow flow from root over bytes W0 does not own. Returns (instructions, exits, issues)."""
        code, exits, issues, todo = {}, Counter(), set(), [root]
        used = {}
        while todo:
            va, how = todo.pop(), None
            while True:
                if va in code:
                    break
                span = self.span(va)
                if span:
                    if span[2] == entry:
                        exits['own_body'] += 1
                        if va not in self.sweep(span):
                            issues.add('own_body_mid_instruction')
                    elif va == span[2] and how == 'jump':
                        exits['tail_jump'] += 1
                    else:
                        issues.add('foreign_body')
                    break
                if not self.image.lo <= va < self.image.hi:
                    issues.add('outside_text')
                    break
                if va != root and (va in self.catches or va in self.unwinds):
                    issues.add('enters_eh_funclet')
                    break
                ins = self.one(va, self.next_owned(va))
                if ins is None:
                    issues.add('undecodable')
                    break
                if ins.mnemonic == 'int3':
                    issues.add('int3')
                    break
                if any(b in used for b in range(va, va + ins.size)):
                    issues.add('overlapping_decode')
                    break
                if any(b in self.catches or b in self.unwinds for b in range(va + 1, va + ins.size)):
                    issues.add('spans_eh_entry')
                    break
                code[va] = ins
                used.update((b, va) for b in range(va, va + ins.size))
                if ins.group(x86.X86_GRP_RET):
                    exits['ret'] += 1
                    break
                jump, call = ins.group(x86.X86_GRP_JUMP), ins.group(x86.X86_GRP_CALL)
                direct = (jump or call) and ins.operands[0].type == x86.X86_OP_IMM
                if call and self.import_name(ins) in NORETURN:
                    exits['noreturn_call'] += 1
                    break
                if jump and direct:
                    target = ins.operands[0].imm & 0xffffffff
                    if ins.mnemonic == 'jmp':
                        va, how = target, 'jump'
                        continue
                    # Conditional targets get the same checks through their own walk.
                    todo.append(target)
                elif jump:
                    if self.import_name(ins):
                        exits['import_tail_jump'] += 1
                    else:
                        issues.add('indirect_jump')
                    break
                va, how = va + ins.size, 'fall'
        return code, exits, issues


def cleanup(audit, root):
    """How the first straight-line instructions release the cdecl argument, if they show it."""
    va, called = root, False
    for n in range(16):
        ins = audit.one(va, audit.image.hi)
        if ins is None:
            return 'none_seen'
        if ins.mnemonic == 'add' and ins.op_str.startswith('esp, '):
            if called:
                return 'add_esp_after_next_call'
            return 'add_esp_first' if n == 0 else 'add_esp_later'
        if ins.mnemonic == 'pop' and n == 0:
            return 'pop_first'
        if ins.group(x86.X86_GRP_RET) or ins.group(x86.X86_GRP_JUMP):
            return 'none_seen'
        called |= ins.group(x86.X86_GRP_CALL)
        va += ins.size
    return 'none_seen'


def rows(path):
    with open(path, encoding='utf-8', newline='') as stream:
        yield from csv.DictReader(stream, delimiter='\t')


def load_w0(path):
    out = {}
    for r in rows(path):
        ranges = [tuple(int(x, 16) + i for i, x in enumerate(p.split('-')))
                  for p in r['inclusive_ranges'].split(';')]
        out[int(r['entry_va'], 16)] = (r['name'], ranges)
    return out


def band_rows(listing, index, wanted):
    """Rows of the chosen 64 KiB bands of the gzip listing: va -> (size, mnemonic, ops)."""
    out = {}
    with open(listing, 'rb') as stream:
        for r in rows(index):
            if int(r['band_va'], 16) not in wanted:
                continue
            stream.seek(int(r['file_offset']))
            text = zlib.decompress(stream.read(int(r['compressed_bytes'])), 31)
            for line in text.splitlines():
                va, size, mnemonic, ops = json.loads(line)
                out[va] = (size, mnemonic, ops)
    return out


def listed_in_flow(listing, index, sites):
    """Rows already present in the W2 listing inside each site's flow bytes.

    A row is misaligned if it overlaps the flow but is not one of its instructions."""
    out, by_band = [], defaultdict(list)
    for r in sites:
        for band in {va & ~0xffff for va in r['code']}:
            by_band[band].append(r)
    with open(listing, 'rb') as stream:
        for b in rows(index):
            here = by_band.get(int(b['band_va'], 16))
            if not here:
                continue
            stream.seek(int(b['file_offset']))
            text = zlib.decompress(stream.read(int(b['compressed_bytes'])), 31)
            owned = {v: r for r in here for va, i in r['code'].items() for v in range(va, va + i.size)}
            found = defaultdict(list)
            for line in text.splitlines():
                if (va := int(line[1:line.index(b',')])) in owned:
                    found[owned[va]['site']].append(json.loads(line)[:3])
            for r in here:
                if r['site'] in found:
                    got = found[r['site']]
                    bad = [f'{va:#x} {size} {name}' for va, size, name in got
                           if va not in r['code'] or r['code'][va].size != size]
                    out.append({'site': f"{r['site']:#x}", 'rows': len(got),
                                'first': f'{got[0][0]:#x}', 'misaligned': bad})
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--exe', required=True)
    ap.add_argument('--w0', required=True)
    ap.add_argument('--w2', required=True, help='wave 2 run directory')
    ap.add_argument('--bands', default='0x400000,0x600000,0x690000,0x6b0000,0x7c0000')
    ap.add_argument('--out', required=True)
    args = ap.parse_args()
    data = Path(args.exe).read_bytes()
    if hashlib.sha256(data).hexdigest() != EXE_SHA:
        raise SystemExit('unexpected executable')
    image, w0, w2 = Image(data), load_w0(args.w0), Path(args.w2)
    catches, unwinds = eh_entries(image)
    audit = Audit(image, w0, catches, unwinds)
    slot = next(va for va, (_, name) in audit.iat.items() if name == DELETE)
    thunk = image.text.find(b'\xff\x25' + struct.pack('<I', slot)) + image.lo

    raw_calls, tail_jumps = [], []
    for op, dest in ((0xe8, raw_calls), (0xe9, tail_jumps)):
        at = image.text.find(op)
        while at >= 0 and at + 5 <= len(image.text):
            va = image.lo + at
            if va + 5 + struct.unpack_from('<i', image.text, at + 1)[0] == thunk:
                dest.append(va)
            at = image.text.find(op, at + 1)

    # Every W0 range that ends in a direct CALL or CALL [IAT] and is not followed by W0 code.
    enders, controls = Counter(), []
    for span in audit.spans:
        lo, hi, _ = span
        if audit.span(hi):
            continue
        starts = audit.sweep(span)
        for size in (5, 6):
            if hi - size in starts:
                ins = audit.one(hi - size, hi)
                if ins and ins.size == size and ins.group(x86.X86_GRP_CALL):
                    op = ins.operands[0]
                    where = f'{op.imm & 0xffffffff:#x}' if op.type == x86.X86_OP_IMM else ins.op_str
                    name = audit.import_name(ins)
                    enders[f'{where} {name}'] += 1
                    if name in NORETURN:
                        controls.append((span[2], hi))

    w2_cut = {int(r['call_site'], 16): r for r in rows(w2 / 'derived/coverage/cut_ranges.tsv')}
    w2_trial = {int(r['site'], 16): r for r in rows(w2 / 'checks/return-hypothesis.tsv')}
    listing = band_rows(w2 / 'export/indexed/sho.text.jsonl.gz',
                        w2 / 'export/indexed/sho.text.jsonl.gz.tsv',
                        {int(b, 16) for b in args.bands.split(',')})
    wanted = {int(b, 16) for b in args.bands.split(',')}

    out, claims, unlisted = [], defaultdict(set), []
    pcode = Counter()
    for site in raw_calls:
        span = audit.span(site)
        if not span:
            unlisted.append(site)
            continue
        entry, lo = span[2], site + 5
        gap_hi = audit.next_owned(lo)
        site_ok = site in audit.sweep(span) and span[1] == lo
        code, exits, issues = audit.trial(entry, lo)
        if not site_ok:
            issues.add('site_not_range_end_instruction')
        if lo in catches or lo in unwinds:
            issues.add('continuation_is_eh_entry')
        size = sum(i.size for i in code.values())
        far = sum(i.size for va, i in code.items() if not lo <= va < gap_hi)
        for va, i in code.items():
            for b in range(va, va + i.size):
                claims[b].add(entry)
        if site & ~0xffff in wanted:
            row = listing.get(site)
            pcode['sites'] += 1
            good = row and row[0] == 5 and row[1] == 'CALL' and any(
                op[0] == 'CALL' and op[2][0][:2] == ['ram', thunk] for op in row[2])
            pcode['site_is_direct_CALL_to_thunk'] += bool(good)
            hits = [listing.get(va) for va in code if va & ~0xffff in wanted]
            pcode['continuation_instructions'] += len(hits)
            pcode['continuation_listed'] += sum(h is not None for h in hits)
            pcode['continuation_listed_same_size'] += sum(
                1 for va, i in code.items() if va in listing and listing[va][0] == i.size)
            pcode['sites_with_any_continuation_listed'] += any(hits)
            pcode['sites_with_all_continuation_listed'] += bool(hits) and all(hits)
        cut = w2_cut.get(site)
        w2_hi = int(cut['gap_hi_exclusive'], 16) if cut else None
        in_gap = sorted(va for va in catches if lo < va < (w2_hi or gap_hi))
        out.append({
            'site': site, 'entry': entry,
            'parent': 'unwind' if entry in unwinds else 'catch' if entry in catches else 'body',
            'gap_lo': lo, 'w2_gap_hi': w2_hi, 'flow_bytes': size, 'flow_instructions': len(code),
            'bytes_outside_gap': far, 'cleanup': cleanup(audit, lo),
            'exits': exits, 'issues': issues, 'catches_in_gap': in_gap,
            'w2_reached': int(cut['reached_bytes']) if cut else None,
            'w2_verdict': w2_trial[site]['verdict'] if site in w2_trial else None,
            'code': code})

    shared = {b for b, who in claims.items() if len(who) > 1}
    for r in out:
        if any(b in shared for va, i in r['code'].items() for b in range(va, va + i.size)):
            r['issues'].add('shared_with_other_entry')
        w2_bytes = r['w2_gap_hi'] - r['gap_lo'] if r['w2_gap_hi'] else None
        r['whole_gap'] = w2_bytes == r['flow_bytes'] and not r['bytes_outside_gap']
        r['class'] = ('split_at_eh_entry' if r['issues'] == {'enters_eh_funclet'} else
                      'refuse' if r['issues'] else
                      'flow_whole_gap' if r['whole_gap'] else 'flow_ranges_only')

    dest = Path(args.out)
    dest.mkdir(parents=True, exist_ok=True)
    with open(dest / 'sites.tsv', 'w', encoding='utf-8', newline='\n') as stream:
        head = ('site', 'w0_entry', 'parent', 'class', 'issues', 'gap_lo', 'w2_gap_hi',
                'w2_reached_bytes', 'flow_bytes', 'flow_ranges', 'bytes_outside_gap',
                'catch_entries_in_gap', 'cleanup', 'exits', 'w2_verdict')
        stream.write('\t'.join(head) + '\n')
        for r in out:
            merged = []
            for va in sorted(r['code']):
                end = va + r['code'][va].size
                if merged and merged[-1][1] == va:
                    merged[-1][1] = end
                else:
                    merged.append([va, end])
            cells = (f"{r['site']:#x}", f"{r['entry']:#x}", r['parent'], r['class'],
                     ','.join(sorted(r['issues'])) or '-', f"{r['gap_lo']:#x}",
                     f"{r['w2_gap_hi']:#x}" if r['w2_gap_hi'] else '-', r['w2_reached'],
                     r['flow_bytes'], ';'.join(f'{a:#x}-{b:#x}' for a, b in merged) or '-',
                     r['bytes_outside_gap'], ','.join(f'{v:#x}' for v in r['catches_in_gap']) or '-',
                     r['cleanup'], ','.join(f'{k}={v}' for k, v in sorted(r['exits'].items())) or '-',
                     r['w2_verdict'])
            stream.write('\t'.join(map(str, cells)) + '\n')

    # Same questions asked after calls that do not return: a test of what the evidence can tell apart.
    control = Counter()
    for entry, lo in controls:
        issues = audit.trial(entry, lo)[2]
        how = cleanup(audit, lo)
        control['sites'] += 1
        control['flow_without_issue'] += not issues
        control['cleanup_first'] += how in ('add_esp_first', 'pop_first')

    flow_vas = {va for r in out for va in r['code']}
    inventory = Counter()
    for f in rows(w2 / 'derived/inventory/flow_sites.tsv'):
        va = int(f['site_va'], 16)
        if va in w2_cut and f['op'] == 'CALL' and f['target_va'] != '-':
            inventory['sites_direct_CALL_to_thunk'] += int(f['target_va'], 16) == thunk
        inventory['rows_at_continuation_instructions'] += va in flow_vas

    split = [r for r in out if r['class'] == 'split_at_eh_entry']
    split_shapes = Counter()
    for r in split:
        at = r['gap_lo'] - image.lo, r['catches_in_gap'][0] - image.lo, r['w2_gap_hi'] - image.lo
        tail = image.text[at[1]:at[2]]
        last = audit.one(r['w2_gap_hi'] - 5, image.hi)
        split_shapes[f"prefix {image.text[at[0]:at[1]].hex()}; catch {tail[:-5].hex()} "
                     f"{last.mnemonic} {audit.import_name(last)}; "
                     f"catch in W0: {r['catches_in_gap'][0] in w0}"] += 1

    gap_catches = {v for r in out for v in r['catches_in_gap']}
    ok_bytes = {b for r in out if r['class'] in ('flow_whole_gap', 'flow_ranges_only') for va, i in r['code'].items()
                for b in range(va, va + i.size)}
    summary = {
        'inputs': {n: hashlib.sha256(Path(p).read_bytes()).hexdigest() for n, p in (
            ('exe', args.exe), ('w0', args.w0),
            ('cut_ranges', w2 / 'derived/coverage/cut_ranges.tsv'),
            ('return_hypothesis', w2 / 'checks/return-hypothesis.tsv'))},
        'import': {'slot': f'{slot:#x}', 'dll_and_name': audit.iat[slot], 'thunk': f'{thunk:#x}',
                   'thunk_bytes': image.text[thunk - image.lo:thunk - image.lo + 6].hex(),
                   'w0_name': w0[thunk][0] if thunk in w0 else None},
        'raw_e8_matches': len(raw_calls), 'raw_e8_outside_w0': len(unlisted),
        'raw_e8_outside_w0_decoded_in_a_continuation': sum(va in flow_vas for va in unlisted),
        'raw_e9_matches': len(tail_jumps),
        'after_noreturn_control': dict(control),
        'w2_flow_sites': dict(inventory),
        'listed_rows_in_flow_of_non_consistent_sites': listed_in_flow(
            w2 / 'export/indexed/sho.text.jsonl.gz', w2 / 'export/indexed/sho.text.jsonl.gz.tsv',
            [r for r in out if r['w2_verdict'] != 'consistent']),
        'split_shapes': dict(split_shapes),
        'split_prefix_bytes': sum(r['flow_bytes'] for r in split),
        'split_catch_bytes': sum(r['w2_gap_hi'] - r['catches_in_gap'][0] for r in split),
        'sites': len(out), 'site_set_equals_w2': {r['site'] for r in out} == set(w2_cut) == set(w2_trial),
        'w0_ranges_ending_in_call_then_gap': dict(enders.most_common()),
        'eh': {'catches': len(catches), 'unwinds': len(unwinds),
               'catches_without_w0_record': len(catches - w0.keys()),
               'catches_in_gaps': len(gap_catches),
               'sites_with_catch_in_gap': sum(bool(r['catches_in_gap']) for r in out)},
        'classes': dict(Counter(r['class'] for r in out)),
        'classes_by_parent': {f'{a}/{b}': n for (a, b), n in sorted(
            Counter((r['parent'], r['class']) for r in out).items())},
        'issues': dict(Counter(i for r in out for i in r['issues'])),
        'class_by_w2_verdict': {f'{a}/{b}': n for (a, b), n in sorted(
            Counter((r['w2_verdict'], r['class']) for r in out).items())},
        'cleanup': dict(Counter(r['cleanup'] for r in out)),
        'exits': dict(sum((r['exits'] for r in out), Counter())),
        'unsplit_flow_unique_bytes': len(ok_bytes),
        'bytes_w2_reached_total': sum(r['w2_reached'] or 0 for r in out),
        'pcode_bands': args.bands, 'pcode': dict(pcode),
    }
    (dest / 'summary.json').write_text(json.dumps(summary, indent=1) + '\n', encoding='utf-8')
    print(json.dumps(summary, indent=1))


if __name__ == '__main__':
    main()
