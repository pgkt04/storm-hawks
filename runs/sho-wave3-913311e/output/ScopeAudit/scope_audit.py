"""Read-only single-image PE32 import/call witnesses and portable scope controls."""
import argparse
import csv
import gzip
import json
import struct
from collections import Counter
from pathlib import Path

CRT = 'msvcr80.dll'
DELETE = '??3@YAXPAX@Z'
# Selected ABI contrasts, not a universal noreturn oracle. The PE carries no attribute.
CONTRACT = {
    DELETE: 'scalar deallocation: normal return possible',
    '??_V@YAXPAX@Z': 'array deallocation: separate overload',
    '??2@YAPAXI@Z': 'scalar allocation: separate operation',
    '??1exception@std@@UAE@XZ': 'destructor: separate operation',
    'abort': 'process termination', 'exit': 'process termination',
    '_exit': 'process termination', '?terminate@@YAXXZ': 'termination',
    '_amsg_exit': 'fatal CRT termination', '_invoke_watson': 'fatal CRT termination',
    '_CxxThrowException': 'exception transfer: no normal return (not necessarily process exit)',
    '_cexit': 'returning cleanup, not exit', '_onexit': 'registration, not exit',
    '__dllonexit': 'registration, not exit',
    '_invalid_parameter_noinfo': 'handler dispatch: not an unconditional exit rule',
    '_set_invalid_parameter_handler': 'handler installation: not termination',
    '_purecall': 'out of scope: no inference from spelling',
}


def h(n):
    return f'0x{n:08x}'


def rows(path):
    with path.open(encoding='utf-8', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')


class Image:
    def __init__(self, file):
        self.file = file
        dos = self.raw(0, 64)
        pe = int.from_bytes(dos[60:64], 'little')
        coff = self.raw(pe, 24)
        if dos[:2] != b'MZ' or coff[:4] != b'PE\0\0' or coff[4:6] != b'\x4c\x01':
            raise ValueError('not an i386 PE')
        nsects = struct.unpack_from('<H', coff, 6)[0]
        sz = struct.unpack_from('<H', coff, 20)[0]
        opt = self.raw(pe + 24, sz)
        if len(opt) < 112 or opt[:2] != b'\x0b\x01' or struct.unpack_from('<I', opt, 92)[0] < 2:
            raise ValueError('expected a PE32 import directory')
        self.base = struct.unpack_from('<I', opt, 28)[0]
        self.dir_rva, self.dir_size = struct.unpack_from('<II', opt, 104)
        self.sections = []
        for i in range(nsects):
            s = self.raw(pe + 24 + sz + i * 40, 40)
            virtual_size, rva, raw_size, offset = struct.unpack_from('<IIII', s, 8)
            self.sections.append((rva, min(virtual_size, raw_size), offset, s[:8].rstrip(b'\0')))

    def raw(self, off, size):
        self.file.seek(off)
        data = self.file.read(size)
        if len(data) != size:
            raise ValueError('short PE read')
        return data

    def mapping(self, rva, size, text=False):
        hits = [(offset + rva - start, start + length - rva)
                for start, length, offset, name in self.sections
                if start <= rva and rva + size <= start + length and (not text or name == b'.text')]
        if len(hits) != 1:
            raise ValueError(f'not uniquely file-backed: {h(rva)}+{size}')
        return hits[0]

    def data(self, rva, size, text=False):
        return self.raw(self.mapping(rva, size, text)[0], size)

    def insn(self, va, size):
        return self.data(va - self.base, size, True)

    def cstr(self, rva):
        off, remaining = self.mapping(rva, 1)
        data = self.raw(off, min(remaining, 4096))
        if b'\0' not in data:
            raise ValueError('unterminated or unsupported long import name')
        return data[:data.index(0)].decode('ascii')

    def crt_imports(self):
        result = {}
        directory = []
        for off in range(0, self.dir_size - 19, 20):
            at = self.dir_rva + off
            desc = struct.unpack('<5I', self.data(at, 20))
            if not any(desc):
                return directory, result
            oft, _, _, dll_name, ft = desc
            dll = self.cstr(dll_name)
            if dll.lower() != CRT:
                continue
            if not oft or not ft:
                raise ValueError('separate import lookup and address tables required')
            directory.append({'dll': dll, 'descriptor_rva': h(at), 'ilt_rva': h(oft), 'iat_rva': h(ft)})
            _, available = self.mapping(oft, 4)
            for j in range(available // 4):
                ilt = oft + j * 4
                x, = struct.unpack('<I', self.data(ilt, 4))
                if not x:
                    break
                if x & 0x80000000:
                    continue  # no exact spelling for an ordinal import
                symbol = self.cstr(x + 2)
                if symbol not in CONTRACT:
                    continue
                slot = self.base + ft + j * 4
                if slot in result:
                    raise ValueError('duplicate IAT slot')
                result[slot] = {'dll': dll, 'symbol': symbol, 'contract_interpretation': CONTRACT[symbol],
                                'index_zero_based': j, 'ilt_entry_rva': h(ilt), 'hint_name_rva': h(x),
                                'hint': int.from_bytes(self.data(x, 2), 'little'),
                                'iat_va': h(slot), 'iat_disk_dword': self.data(ft+j*4, 4).hex(),
                                'w0_ff25_thunks': []}
            else:
                raise ValueError('unterminated import lookup table')
        raise ValueError('unterminated import descriptors')


def rel(site, data):
    return (site + 5 + int.from_bytes(data[1:5], 'little', signed=True)) & 0xffffffff


def classify(site, encoded, entries, imports, canonical, metadata):
    """Read-only disposition; external identity is an exact (DLL, raw name, slot) join."""
    if len(encoded) != 5 or encoded[:1] != b'\xe8':
        return 'not_direct_rel32'
    target = rel(site, encoded)
    if target not in entries:
        return 'not_exact_entry'
    body, marked = entries[target]
    if len(body) == 5 and body[:1] == b'\xe9':
        return 'internal_alias'
    if not marked or len(body) != 6 or body[:2] != b'\xff\x25':
        return 'not_exact_iat_thunk'
    symbol = imports.get(int.from_bytes(body[2:], 'little'))
    if symbol is None:
        return 'unproven_import'
    dll, name = symbol
    if dll.lower() != CRT or name != DELETE:
        return 'different_import'
    if target != canonical:
        return 'noncanonical_stub'
    if metadata.get('no_return') is False:
        return 'no_change'
    if (metadata.get('no_return') is not True or metadata.get('no_return_origin') != 'ANALYSIS'
            or metadata.get('site_flow_override') != 'NONE' or metadata.get('successor_user_data') is not False
            or metadata.get('user_body_edit') is not False):
        return 'preserve_metadata'
    allowed_sources = {'ANALYSIS', 'IMPORTED', 'DEFAULT'}
    if any(metadata.get(k) not in allowed_sources for k in ('name_source', 'signature_source', 'thunk_source')):
        return 'preserve_metadata'
    return 'review_candidate'


def fixtures(path):
    casebook = json.loads(path.read_text(encoding='utf-8'))
    entries = {int(va, 0): (bytes.fromhex(x['bytes']), x['thunk']) for va, x in casebook['entries'].items()}
    imports = {int(va, 0): (x['dll'], x['raw_name']) for va, x in casebook['imports'].items()}
    results = []
    for x in casebook['cases']:
        metadata = casebook['reviewed_metadata'] | casebook['overlays'][x['edit']]
        decision = classify(int(x['site'], 0), bytes.fromhex(x['bytes']), entries, imports,
                            int(casebook['canonical_thunk_va'], 0), metadata)
        if decision != x['expect']:
            raise ValueError(f"{x['id']}: got {decision}, expected {x['expect']}")
        results.append({'case': x['id'], 'decision': decision})
    return results


SITES = {
    0x4019c7: 'scalar delete', 0x401aca: 'throw', 0x40a4d6: 'array delete',
    0x694d57: 'fatal CRT thunk', 0x694e38: 'IAT exit', 0x694e9b: 'IAT returning cleanup',
    0x401019: 'register call', 0x401212: 'internal operator_new alias',
    0x4019b9: 'adjacent IAT exception destructor',
}


def listed(indexed, sites):
    widths = {}
    data = indexed / 'sho.text.jsonl.gz'
    with data.open('rb') as f:
        for row in rows(indexed / 'sho.text.jsonl.gz.tsv'):
            band = int(row['band_va'], 0)
            wanted = {a for a in sites if (a & ~0xffff) == band}
            if not wanted:
                continue
            f.seek(int(row['file_offset']))
            for line in gzip.decompress(f.read(int(row['compressed_bytes']))).splitlines():
                # Row prefix is [decimal-va,length,...]; only parse chosen records.
                addr = int(line[1:line.index(b',')])
                if addr in wanted:
                    _, n, mnemonic, ops = json.loads(line)
                    widths[addr] = (n, mnemonic, [op[0] for op in ops if op[0] in ('CALL','CALLIND','BRANCH','BRANCHIND')])
    if set(widths) != set(sites):
        raise ValueError(f'missing requested listing starts: {set(sites)-set(widths)}')
    return widths


def audit(image, w0, w2):
    directory, imp = image.crt_imports()
    ids = {slot: (r['dll'], r['symbol']) for slot, r in imp.items()}
    scalar_slot, = [slot for slot, r in imp.items() if r['symbol'] == DELETE]
    entries, measured, source_pairs = {}, {}, Counter()
    for r in rows(w0):
        source_pairs[r['thunk'] + ':' + r['name_source']] += 1
        if r['thunk'] != '1':
            continue
        a, n = int(r['entry_va'],16), int(r['body_byte_count'])
        if n not in (5, 6) or r['inclusive_ranges'].lower() != f'{a:08x}-{a+n-1:08x}':
            continue
        code = image.insn(a, n)
        entries[a] = (code, True)
        info = {'entry_va': h(a), 'display_name': r['name'], 'name_source': r['name_source'], 'bytes': code.hex()}
        measured[a] = info
        if n == 6 and code[:2] == b'\xff\x25':
            slot = int.from_bytes(code[2:], 'little')
            if slot in imp:
                imp[slot]['w0_ff25_thunks'].append(info)
    target, = [int(r['entry_va'],0) for r in imp[scalar_slot]['w0_ff25_thunks']]
    report = {'preferred_image_base': h(image.base), 'pe_import_directory_rva': h(image.dir_rva),
              'selected_descriptors': directory, 'selected_imports': list(imp.values()),
              'w0_thunk_and_name_source_counts': dict(sorted(source_pairs.items()))}
    widths = listed(w2 / 'export/indexed', SITES)
    witnesses = []
    for a, caption in SITES.items():
        n, mnemonic, ops = widths[a]
        code = image.insn(a, n)
        item = {'label': caption, 'site_va': h(a), 'site_bytes': code.hex(), 'listed_mnemonic': mnemonic,
                'listed_transfers': ops, 'next_raw_8_not_a_flow_claim': image.insn(a+n,8).hex(),
                'offline_scope': classify(a, code, entries, ids, target, {})}
        if code[:1] == b'\xe8' and len(code) == 5:
            dest = rel(a, code)
            item['target_va'] = h(dest)
            if dest in measured:
                item['exact_entry'] = measured[dest]
                body = entries[dest][0]
                if body[:2] == b'\xff\x25':
                    slot = int.from_bytes(body[2:], 'little')
                    item['iat_slot_va'] = h(slot)
                    item['import_identity'] = ids.get(slot)
                elif body[:1] == b'\xe9' and len(body) == 5:
                    onward = rel(dest, body)
                    item['internal_jump_destination_va'] = h(onward)
                    if onward in measured:
                        item['onward_entry'] = measured[onward]
                        onward_bytes = entries[onward][0]
                        if onward_bytes[:2] == b'\xff\x25':
                            slot = int.from_bytes(onward_bytes[2:], 'little')
                            item['onward_iat_slot_va'] = h(slot)
                            item['onward_import_identity'] = ids.get(slot)
        elif code[:2] == b'\xff\x15' and len(code) == 6:
            slot = int.from_bytes(code[2:], 'little')
            item['static_iat_slot_va'] = h(slot)
            item['static_import_identity'] = ids.get(slot)
        witnesses.append(item)
    report['bounded_site_witnesses'] = witnesses
    counts, residual_counts, seen = Counter(), Counter(), set()
    for r in rows(w2 / 'checks/return-hypothesis.tsv'):
        site = int(r['site'],0)
        code = image.insn(site,5)
        if site in seen or code[:1] != b'\xe8' or rel(site, code) != target:
            raise ValueError(f'non-unique or different-target hypothesis: {h(site)}')
        seen.add(site)
        counts[r['verdict']] += 1
        if r['verdict'] != 'consistent':
            residual_counts[r['verdict'] + ':owned_after_trial_bytes=' + r['owned_after_trial_bytes']] += 1
    report['w2_hypotheses'] = {'unique_raw_e8_sites_to_target': len(seen), 'target_va': h(target),
                               'by_w2_verdict': dict(counts), 'residuals': dict(residual_counts)}
    return report


def main():
    p = argparse.ArgumentParser(description=__doc__)
    modes = p.add_subparsers(dest='mode', required=True)
    evidence = modes.add_parser('audit')
    for arg in ('pe', 'w0_functions', 'w2_root'):
        evidence.add_argument(arg, type=Path)
    controls = modes.add_parser('fixtures')
    controls.add_argument('cases', type=Path)
    a = p.parse_args()
    if a.mode == 'audit':
        with a.pe.open('rb') as f:
            result = audit(Image(f), a.w0_functions, a.w2_root)
    else:
        result = fixtures(a.cases)
    print(json.dumps(result, indent=2, ensure_ascii=True))


if __name__ == '__main__':
    main()
