"""Check inert PE and W5 data only; never import a client tool, load a module or run guest code."""
import argparse
import bisect
import csv
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys
from collections import Counter, defaultdict

sys.path.insert(0, str(Path(__file__).resolve().parent))
import tls_shape as tls  # this package's own pure predicates

PE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
INDEX_SHA = '87ada2d5afdd7a49ee16db03969c08181fc8996d96db2f3b7edae0c3202a9265'
FUNCTIONS_SHA = 'e802a8a0960dc9f8bfb683ed6e2d5f61decf08660b5b3050b47f6c4fd9d1222e'
RECOVERED_SHA = 'bf5527da307a2cef0a0f4bda51642c63e2cd487dc923fd7e8551b411a7b3553b'
SITES_SHA = '3375bac60374303ab4e0233cf62c4cd7ffc8e76a4c986cc0448fe5e5ad688ff4'
TEMPLATE_SHA = 'fabb5f2a56f371d6428b06e42b1105718d1d5fc9f99c5836625c54a38b1c6894'
GZ = 'sho.text.jsonl.gz'
PREFIX = re.compile(rb'\x64(?:\xa1|\x8b[\x05\x0d\x15\x1d\x25\x2d\x35\x3d])\x2c\x00\x00\x00')


def need(ok, message):
    if not ok:
        raise ValueError(message)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def pinned(path, expected):
    data = path.read_bytes()
    need(digest(data) == expected, f'wrong input: {path}')
    return data


def table(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


class ClientPe:
    def __init__(self, image):
        self.image = image
        nt, = struct.unpack_from('<I', image, 0x3c)
        need(image[:2] == b'MZ' and image[nt:nt+4] == b'PE\0\0', 'not PE')
        machine, count = struct.unpack_from('<HH', image, nt + 4)
        opt = nt + 24
        nopt, = struct.unpack_from('<H', image, nt + 20)
        need(machine == 0x14c and struct.unpack_from('<H', image, opt)[0] == 0x10b, 'not PE32/i386')
        self.base, = struct.unpack_from('<I', image, opt + 28)
        self.size, = struct.unpack_from('<I', image, opt + 56)
        nr, = struct.unpack_from('<I', image, opt + 92)
        need(nr > 9 and nopt >= 96 + 10*8, 'missing TLS data directory')
        rva, length = struct.unpack_from('<II', image, opt + 96 + 9*8)
        need(length == 24, 'TLS directory size')
        self.tls_va = self.base + rva
        self.sections = []
        for i in range(count):
            sh = opt + nopt + 40*i
            vs, rva, rs, offset = struct.unpack_from('<IIII', image, sh + 8)
            flags, = struct.unpack_from('<I', image, sh + 36)
            name = image[sh:sh+8].rstrip(b'\0').decode('ascii')
            self.sections.append((self.base + rva, vs, offset, rs, flags, name))

    def section(self, va, size):
        found = [s for s in self.sections if size > 0 and s[0] <= va and va + size <= s[0] + s[1]]
        need(len(found) == 1, f'non-unique virtual section at {va:#x}')
        return found[0]

    def raw(self, va, size, name):
        base, _, offset, rs, _, actual = self.section(va, size)
        at = va - base
        need(actual == name and at + size <= rs and offset + at + size <= len(self.image),
             f'wrong section / not file-backed at {va:#x}')
        return self.image[offset + at:offset + at + size]

    def directory(self):
        fields = struct.unpack('<6I', self.raw(self.tls_va, 24, '.rdata'))
        need((self.base, self.size, self.tls_va, fields) == (0x400000, 0x679000, 0x992e68,
             (0xa75000, 0xa75068, tls.INDEX_VA, 0x8a68e8, 0, 0)), 'unexpected PE TLS layout')
        start, end, index, callback_table, zero_fill, flags = fields
        raw = self.raw(start, end - start, '.tls')
        nonzero = [[i, b] for i, b in enumerate(raw) if b]
        need(len(raw) == tls.BLOCK_BYTES and digest(raw) == TEMPLATE_SHA and nonzero == [[60, 1]], 'template')
        sec = self.section(index, 4)
        need(index % 4 == 0 and index >= sec[0] + sec[3] and sec[5] == '.data' and sec[4] == 0xc0000040,
             'module index must lie entirely in zero-filled RW .data')
        need(self.raw(callback_table, 4, '.rdata') == bytes(4), 'nonempty PE callback table refused')
        tls_section = self.section(start, 1)
        return dict(directory_va=hex(self.tls_va), directory_rva=hex(self.tls_va-self.base),
                    directory_bytes=24, template_begin=hex(start), template_end_exclusive=hex(end),
                    template_bytes=len(raw), template_sha256=digest(raw), nonzero_offset_values=nonzero,
                    tls_section_virtual_bytes=tls_section[1], index_va=hex(index), index_storage='RW .data virtual tail',
                    callback_table_va=hex(callback_table), first_callback_word=0,
                    size_of_zero_fill=zero_fill, characteristics=flags, image_size=hex(self.size))


def candidates(pe, w4_sites, w5):
    seeds = defaultdict(set)
    sha = hashlib.sha256()
    excluded = []
    w4_rows = w4_bytes = 0
    with w4_sites.open('rb') as f:
        for line in f:
            sha.update(line)
            stop = line.rstrip().endswith(b'\tunknown-thread-field')
            if not stop and (b'\tMOV\t' not in line or (b'\t6\t3\t' not in line and b'\t7\t3\t' not in line)):
                continue
            v, size, ops, _, mnemonic, _, _, _ = line.rstrip(b'\r\n').split(b'\t')
            shaped = size in (b'6', b'7') and ops == b'3' and mnemonic == b'MOV'
            if not shaped and not stop:
                continue
            va = int(v, 16)
            blob = pe.raw(va, int(size), '.text')
            w4_rows += int(shaped)
            w4_bytes += len(blob) if shaped else 0
            if PREFIX.fullmatch(blob):
                seeds[va].add('W4-shaped-MOV')
                if stop:
                    seeds[va].add('W4-stop')
            elif stop:
                need(blob == bytes.fromhex('64a118000000'), f'unclassified W4 stop at {va:#x}')
                excluded.append(va)
    need(sha.hexdigest() == SITES_SHA, 'wrong W4 sites')
    recovered = {int(row['va'], 16) for row in table(pinned(w5/'recovered.tsv', RECOVERED_SHA))}
    intervals = []
    recovered_ranges = recovered_bytes = 0
    for row in table(pinned(w5/'functions.tsv', FUNCTIONS_SHA)):
        owner = int(row['entry_va'], 16)
        for pair in row['inclusive_ranges'].split(';'):
            lo, hi = (int(n, 16) for n in pair.split('-'))
            if owner in recovered:
                blob = pe.raw(lo, hi-lo+1, '.text')
                recovered_ranges += 1
                recovered_bytes += len(blob)
                for match in PREFIX.finditer(blob):
                    seeds[lo+match.start()].add('W5-recovered-range')
            intervals.append((lo, hi, owner))
    sites = sorted(seeds)
    owners = defaultdict(set)
    for lo, hi, owner in intervals:
        for i in range(bisect.bisect_left(sites, lo), bisect.bisect_right(sites, hi)):
            owners[sites[i]].add(owner)
    return seeds, owners, dict(w4_shape_rows=w4_rows, w4_shape_bytes=w4_bytes,
                               w4_excluded_non_tls=[hex(v) for v in excluded],
                               w5_recovery_entries=len(recovered), w5_recovery_ranges=recovered_ranges,
                               w5_recovery_range_bytes=recovered_bytes)


def read_windows(directory, sites):
    index = json.loads(pinned(directory/'index.json', INDEX_SHA))
    need(index['language'] == 'x86:LE:32:default' and index['ram_id'] == 417 and index['sha256'] == PE_SHA,
         'unsupported listing')
    def meta(ext):
        return pinned(directory/(GZ+ext), index['artifacts'][GZ+ext])
    bands = {int(r['band_va'], 16):r for r in table(meta('.tsv'))}
    widths = meta('.widths')
    # Include only adjacent instruction starts for each candidate. The band checksum
    # authenticates the skipped bytes too, without parsing an unrelated owner's p-code.
    selected = defaultdict(set)
    for va in sites:
        for x in range(va-8, va+33):
            selected[x & ~0xffff].add(x)
    records = {}
    with (directory/GZ).open('rb') as f:
        for band, points in selected.items():
            row = bands[band]
            f.seek(int(row['file_offset']))
            compressed = f.read(int(row['compressed_bytes']))
            need(digest(compressed) == index['bands'][row['band_va']], f'wrong band {band:#x}')
            offset = int(row['widths_offset'])
            limit = offset + int(row['widths_bytes'])
            last = max(points)
            for line in gzip.decompress(compressed).splitlines():
                va = int(line[1:line.index(b',')])
                if va > last:
                    break
                count = line.count(b'["space",')
                need(offset+count <= limit, 'bad width cursor')
                if va in points:
                    ins = json.loads(line)
                    pos = offset
                    for opcode, _, inp in ins[3]:
                        if opcode in ('LOAD', 'STORE'):
                            need(pos < offset+count and inp[0] == ['space', 'ram', 0], 'memory space')
                            inp[0] = ['const', 417, widths[pos]]
                            pos += 1
                    need(pos == offset + count and va not in records, 'malformed instruction')
                    records[va] = ins
                offset += count
    return records, len(selected)


def contiguous_slot(ins, reg, records, previous):
    """Local adjacent triple only. No branch following, execution or claim of dominance."""
    va, size, _, _ = ins
    before = previous.get(va)
    after = records.get(va+size)
    if after is None:
        return None
    for idx, slot in ((before, after), (after, records.get(after[0]+after[1]))):
        idxreg = tls.index_load(idx)
        blockreg = tls.indexed_slot_load(slot, reg, idxreg)
        if blockreg is not None:
            return idx[0], idxreg, slot[0], blockreg
    return None


def witnesses(pe, records, triples):
    # Only these two explicitly bounded examples get a final dependent-store claim.
    # Verify the original instruction bytes and the exact def/use chain in the listing.
    evidence = []
    for owner, vec, store, disp, value in ((0x401730, 0x401735, 0x401743, 4, ['register', 0, 1]),
                                          (0x897450, 0x897455, 0x89745f, 92, ['const', 1, 1])):
        need(triples.get(vec) == (owner, 0, vec+7, 8), 'missing adjacent TLS chain')
        ins = records[store]
        if store == 0x401743:
            gap = records[0x40173f]
            need(pe.raw(gap[0], gap[1], '.text') == bytes.fromhex('8a442404') and
                 gap[2:] == ['MOV', [['INT_ADD', ['unique',30208,4], [['const',4,4], ['register',16,4]]],
                                      ['LOAD', ['unique',94208,1], [tls.RAM, ['unique',30208,4]]],
                                      ['COPY', ['register',0,1], [['unique',94208,1]]]]], 'unexpected interposed operation')
        dword_ptr, byte_value = ['unique',26624,4], ['unique',41216,1]
        need(ins[2:] == ['MOV', [['INT_ADD', dword_ptr, [['register',8,4], ['const',disp,4]]],
                                 ['COPY', byte_value, [value]], ['STORE', None, [tls.RAM, dword_ptr, byte_value]]]],
             'unexpected byte-store effects')
        need(tls.checked_range(tls.BLOCK, disp, 1) == tls.BLOCK+disp, 'out-of-block store')
        evidence.append(dict(owner=hex(owner), index_load=hex(owner), vector_load=hex(vec), slot_load=hex(vec+7),
                             store=hex(store), block_offset=hex(disp), access_bytes=1,
                             source='AL from [ESP+4]' if value[0]=='register' else 'constant 1'))
    slot = 0x8a5d9c
    need(struct.unpack('<I', pe.raw(slot, 4, '.rdata'))[0] == 0x897450, 'expected static CRT root')
    evidence[1].update(crt_cpp_table_slot=hex(slot), crt_cpp_slot_index=(slot-0x8a4a48)//4)
    return evidence


def audit(pe_path, w4_sites, w5):
    pe = ClientPe(pinned(pe_path, PE_SHA))
    directory = pe.directory()
    seeds, owners, coverage = candidates(pe, w4_sites, w5)
    records, nbands = read_windows(w5/'indexed', seeds)
    previous = {r[0]+r[1]: r for r in records.values()}
    rows, triples = [], {}
    for va in sorted(seeds):
        ins = records.get(va)
        need(ins is not None, f'not a W5 instruction start: {va:#x}')
        raw = pe.raw(va, ins[1], '.text')
        reg = tls.vector_load(*ins[1:], raw)
        need(reg is not None, f'unrecognized W5 FS operand: {va:#x}')
        proof = contiguous_slot(ins, reg, records, previous)
        row = dict(vector_load=hex(va), w5_owner=';'.join(map(hex, sorted(owners[va]))) or '-',
                   source='+'.join(sorted(seeds[va])), encoded=raw.hex(), destination=tls.REGS[reg//4],
                   adjacent_index_load='-', index_reg='-', adjacent_slot_load='-', block_reg='-')
        if proof:
            index, idxreg, slot, blockreg = triples[va] = proof
            row.update(adjacent_index_load=hex(index), index_reg=tls.REGS[idxreg//4],
                       adjacent_slot_load=hex(slot), block_reg=tls.REGS[blockreg//4])
        rows.append(row)
    coverage.update(selected_bands=nbands, parsed_window_records=len(records), vector_loads=len(rows),
                    unique_w5_owner=sum(len(owners[va])==1 for va in seeds), adjacent_index_slot_triples=len(triples),
                    destination_counts=dict(Counter(r['destination'] for r in rows)))
    report = dict(scope='W4 6/7-byte three-op MOV sites and unknown-thread-field stops, plus absolute MOV load encodings in all W5 recovered.tsv owner ranges; selected W5 windows only; no reachability or dynamic pointer authority',
                  client_sha256=PE_SHA, directory=directory, coverage=coverage, dependent_witnesses=witnesses(pe, records, triples))
    return report, rows


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    for name in ('pe', 'w4_sites', 'w5_export', 'receipt_dir'):
        ap.add_argument(name, type=Path)
    args = ap.parse_args()
    report, rows = audit(args.pe, args.w4_sites, args.w5_export)
    with (args.receipt_dir/'operands.tsv').open('w', newline='', encoding='ascii') as f:
        writer = csv.DictWriter(f, rows[0].keys(), delimiter='\t', lineterminator='\n')
        writer.writeheader()
        writer.writerows(rows)
    (args.receipt_dir/'report.json').write_text(json.dumps(report, indent=2)+'\n', encoding='ascii')
    print(json.dumps(report['coverage'], sort_keys=True))


if __name__ == '__main__':
    main()
