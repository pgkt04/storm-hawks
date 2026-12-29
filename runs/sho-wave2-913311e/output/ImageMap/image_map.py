"""Describe one pinned PE32 as inert little-endian file data. Never construct an image."""
import argparse
import csv
import hashlib
import io
import json
import struct
from pathlib import Path


IMAGE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUNCTIONS_SHA = 'fd7169dc8e9902630a3d7d3ed33da440c6f628df919a948af23188f9ee600247'
DIRECTORIES = ('export', 'import', 'resource', 'exception', 'certificate_file_offset',
               'base_relocation', 'debug', 'architecture', 'global_pointer', 'tls',
               'load_config', 'bound_import', 'iat', 'delay_import', 'clr', 'reserved')


def require(ok, message):
    if not ok:
        raise ValueError(message)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def bounded_read(path, length):
    with path.open('rb') as stream:
        data = stream.read(length + 1)
    require(len(data) == length, f'unrecognized input length: {path.name}')
    return data


def partition(ranges, end, name):
    cursor = 0
    for lo, hi in sorted(ranges):
        require(lo == cursor and lo < hi <= end, f'{name} partition overlaps or has a gap')
        cursor = hi
    require(cursor == end, f'incomplete {name} partition')


def function_basis(path, text_va):
    """Independent byte-union check on W0 inclusive ranges; not an instruction count."""
    data = bounded_read(path, 1824601)
    require(digest(data) == FUNCTIONS_SHA, 'unrecognized W0 TSV (SHA-256 mismatch)')
    fragments = []
    entries = set()
    left, right = text_va
    with io.TextIOWrapper(io.BytesIO(data), encoding='utf-8', newline='') as stream:
        rows = csv.DictReader(stream, delimiter='\t')
        for row in rows:
            entry = int(row['entry_va'], 16)
            require(entry not in entries, 'duplicate function entry')
            entries.add(entry)
            n = 0
            for item in row['inclusive_ranges'].split(';'):
                lo, last = (int(x, 16) for x in item.split('-'))
                require(left <= lo <= last < right, 'body outside logical .text')
                fragments.append((lo, last + 1))
                n += last + 1 - lo
            require(n == int(row['body_byte_count']), 'body length mismatch')
    total = spans = 0
    pos = left - 1
    for lo, hi in sorted(fragments):
        if pos < lo:
            spans += 1
        total += max(0, hi - max(pos, lo))
        pos = max(pos, hi)
    return {'sha256': FUNCTIONS_SHA, 'distinct_entries': len(entries), 'input_fragments': len(fragments),
            'merged_adjacent_or_overlapping_spans': spans, 'union_bytes': total,
            'logical_text_bytes_outside_body_union': right - left - total}


def describe(data, functions=None):
    view = memoryview(data)
    size = len(data)
    require(size == 6651904 and digest(view) == IMAGE_SHA, 'unrecognized PE (size or SHA-256 mismatch)')

    def unpack(fmt, at):
        return struct.unpack_from('<' + fmt, view, at)

    def u32(at):
        return unpack('I', at)[0]

    def u16(at):
        return unpack('H', at)[0]

    def span_digest(lo, hi):
        require(0 <= lo <= hi <= size, 'file range outside input')
        return digest(view[lo:hi])

    pe = u32(60)
    require(data.startswith(b'MZ') and data[pe:pe + 4] == b'PE\0\0', 'not PE')
    machine, nsections, timestamp, symptr, nsyms, optsize, characteristics = unpack('HHIIIHH', pe + 4)
    opt = pe + 24
    require(machine == 0x14c and u16(opt) == 0x10b and optsize == 224, 'not the pinned PE32 layout')
    entry, base_code, base_data, base, sa, fa = unpack('6I', opt + 16)
    image_size, headers = unpack('2I', opt + 56)
    dll_flags = u16(opt + 70)
    ndirs = u32(opt + 92)
    require(ndirs == len(DIRECTORIES) and 96 + ndirs * 8 <= optsize, 'unexpected directory count')
    require(base + image_size <= 2**32 and 0 < headers <= size and fa > 0 and sa > 0,
            'invalid image extent or alignment')
    table = opt + optsize
    table_end = table + 40 * nsections
    require(table_end <= headers <= image_size, 'section table outside header extent')
    sections = []
    segments = []

    def segment(kind, section, lo_file, lo_rva, n):
        require(n >= 0, f'invalid range in {kind}')
        if n == 0:
            return
        rec = {'kind': kind, 'length': n}
        if section is not None:
            rec['section'] = section
        if lo_file is not None:
            hi = lo_file + n
            rec.update(file=[lo_file, hi], file_sha256=span_digest(lo_file, hi))
            if kind in {'raw_overhang_ambiguous', 'header_slack', 'file_gap', 'overlay'}:
                rec['nonzero_file_bytes'] = n - data.count(b'\0', lo_file, hi)
        if lo_rva is not None:
            require(0 <= lo_rva < lo_rva + n <= image_size, 'RVA range outside image')
            rec['rva'] = [lo_rva, lo_rva + n]
        segments.append(rec)

    segment('header_prefix', None, 0, 0, table_end)
    segment('header_slack', None, table_end, table_end, headers - table_end)
    file_end = image_end = headers
    for k in range(nsections):
        at = table + 40 * k
        name = data[at:at + 8].rstrip(b'\0').decode('ascii')
        vs, rva, raw, off, reloc_at, lines_at, reloc_n, lines_n, flags = unpack('6I2HI', at + 8)
        require(rva % sa == 0 and off % fa == 0 and vs > 0 and
                off + raw <= size and rva + vs <= image_size, 'section not bounded')
        aligned = (vs + sa - 1) // sa * sa
        require(raw <= aligned, 'raw bytes extend beyond aligned virtual envelope')
        segment('file_gap', None, file_end, None, off - file_end)
        segment('image_gap', None, None, image_end, rva - image_end)
        common = min(vs, raw)
        segment('section_file', name, off, rva, common)
        if vs > raw:
            segment('section_zero_fill', name, None, rva + raw, vs - raw)
        if raw > vs:
            segment('raw_overhang_ambiguous', name, off + vs, rva + vs, raw - vs)
        segment('virtual_alignment_slack', name, None, rva + max(raw, vs), aligned - max(raw, vs))
        section = {'name': name, 'coff_characteristics': flags, 'header_file': [at, at + 40],
                   'raw_file': [off, off + raw], 'raw_file_sha256': span_digest(off, off + raw),
                   'logical_rva': [rva, rva + vs], 'aligned_envelope_rva': [rva, rva + aligned],
                   'section_table_coff_relocations': [reloc_at, reloc_n],
                   'section_table_line_numbers': [lines_at, lines_n],
                   'read': bool(flags & 0x40000000), 'write': bool(flags & 0x80000000),
                   'execute': bool(flags & 0x20000000), 'code': bool(flags & 0x20),
                   'initialized_data': bool(flags & 0x40), 'uninitialized_data': bool(flags & 0x80)}
        sections.append(section)
        file_end, image_end = off + raw, rva + aligned
    segment('overlay', None, file_end, None, size - file_end)
    segment('image_gap', None, None, image_end, image_size - image_end)
    partition([s['file'] for s in segments if 'file' in s], size, 'stream')
    partition([s['rva'] for s in segments if 'rva' in s], image_size, 'image')

    def region(rva, n):
        require(n > 0, 'empty access')
        for s in segments:
            if 'rva' in s and s['rva'][0] <= rva and rva + n <= s['rva'][1]:
                return s
        raise ValueError('access crosses region boundary or is outside image')

    def locate(rva, n):
        s = region(rva, n)
        require(s['kind'] in {'section_file', 'header_prefix'}, 'RVA not backed by accepted file bytes')
        return s['file'][0] + rva - s['rva'][0]

    def backed(rva, n):
        off = locate(rva, n)
        return {'file': [off, off + n], 'rva': [rva, rva + n], 'file_sha256': span_digest(off, off + n)}

    def string_at(rva):
        s = region(rva, 1)
        off = locate(rva, 1)
        end = data.find(b'\0', off, s['file'][1])
        require(end >= 0, 'unterminated PE metadata name')
        return data[off:end].decode('ascii')

    def word_at(rva):
        return u32(locate(rva, 4))

    directories = {}
    for idx, key in enumerate(DIRECTORIES):
        address, length = unpack('II', opt + 96 + 8 * idx)
        if address == length == 0:
            directories[key] = None
        elif key == 'certificate_file_offset':
            directories[key] = {'file': [address, address + length], 'file_sha256': span_digest(address, address + length)}
        else:
            require(address and length, 'partial PE directory extent')
            directories[key] = backed(address, length)

    require(characteristics & 1 and directories['base_relocation'] is None, 'unrecognized relocation policy')
    tls_dir = directories['tls']['rva']
    require(tls_dir[1] - tls_dir[0] == 24, 'unexpected TLS directory size')
    start, end, index, callbacks, trailing_zeros, tls_flags = unpack('6I', locate(tls_dir[0], 24))
    require(base <= start < end <= base + image_size, 'invalid TLS template VA interval')
    idx_rva, cb_rva = index - base, callbacks - base
    idx_region = region(idx_rva, 4)
    require(idx_region.get('section') and idx_region['kind'] in {'section_zero_fill', 'section_file'}, 'TLS index outside section')
    cb_entries = []
    pos = cb_rva
    while (value := word_at(pos)):
        require(region(value - base, 1)['kind'] == 'section_file', 'TLS callback outside logical file-backed image')
        cb_entries.append({'slot_rva': pos, 'target_va': value})
        pos += 4
    tls = {'directory_pointer_unit': 'VA', 'template': backed(start - base, end - start),
           'template_va': [start, end], 'additional_zero_fill_per_thread': trailing_zeros,
           'template_bytes_per_thread_before_alignment': end - start + trailing_zeros,
           'characteristics': tls_flags, 'index_slot': {'rva': [idx_rva, idx_rva + 4], 'va': index,
           'origin_kind': idx_region['kind'], 'runtime_value': 'loader-owned; not observed'},
           'callback_array_va': callbacks, 'callback_array': backed(cb_rva, pos + 4 - cb_rva),
           'callback_entries': cb_entries, 'callback_null_terminator_rva': pos}

    # Descriptor and thunk arrays, not a resolver. Bound all reads to the declared structures.
    import_lo, import_hi = directories['import']['rva']
    iat_lo, iat_hi = directories['iat']['rva']
    imports, runs = [], []
    nbound = nnamed = nordinal = 0
    for desc_rva in range(import_lo, import_hi, 20):
        require(desc_rva + 20 <= import_hi, 'partial import descriptor')
        ilt, stamp, chain, name_rva, iat = unpack('5I', locate(desc_rva, 20))
        if not any((ilt, stamp, chain, name_rva, iat)):
            require(desc_rva + 20 == import_hi, 'unaccounted bytes after import sentinel')
            break
        require(ilt and iat_lo <= iat < iat_hi and iat % 4 == 0, 'unexpected IAT/ILT origin')
        n = ordinals = 0
        while True:
            require(iat + 4 * (n + 1) <= iat_hi, 'IAT missing sentinel')
            selector, initial = word_at(ilt + 4 * n), word_at(iat + 4 * n)
            if selector == 0:
                require(initial == 0, 'mismatched thunk sentinel')
                break
            if selector & 0x80000000:
                require(selector & 0x7fff0000 == 0, 'reserved ordinal bits set')
                ordinals += 1
            else:
                locate(selector, 2)
                require(string_at(selector + 2), 'empty import name')
            nbound += (selector != initial)
            n += 1
        size_with_null = (n + 1) * 4
        imports.append({'descriptor_rva': desc_rva, 'dll': string_at(name_rva), 'timestamp': stamp,
                        'forwarder_chain': chain, 'slot_count': n, 'by_name': n - ordinals,
                        'by_ordinal': ordinals, 'iat_including_null': backed(iat, size_with_null),
                        'ilt_including_null': backed(ilt, size_with_null)})
        nnamed += n - ordinals
        nordinal += ordinals
        runs.append((iat - iat_lo, iat + size_with_null - iat_lo))
    else:
        raise ValueError('missing import descriptor sentinel')
    partition(runs, iat_hi - iat_lo, 'IAT array including sentinels')
    require(nbound == 0 and directories['bound_import'] is None, 'unexpected bound import state')

    executable = [s for s in sections if s['execute']]
    require(len(executable) == 1 and executable[0]['name'] == '.text', 'unexpected executable section set')
    text_lo, text_hi = executable[0]['logical_rva']
    require(text_lo <= entry < text_hi, 'entry outside .text')
    coverage = {'text': backed(text_lo, text_hi - text_lo), 'text_va': [base + text_lo, base + text_hi],
                'logical_text_bytes': text_hi - text_lo, 'export_row_unit': '[preferred_VA, byte_count, mnemonic, ops]',
                'instruction_span_rule': 'positive byte_count, whole [VA, VA+byte_count) inside logical .text; ascending, disjoint; reject wrong origin/overflow; do not trim crossing instructions',
                'numerator': 'union of verified instruction byte spans, never number of rows or sum of function envelopes',
                'denominator': 'logical .text bytes only; excludes header, alignment, padding, other sections and overlay',
                'limits': 'section membership and W0 body ownership are not disassembly, callable-entry, translation, reachability or runtime evidence'}
    if functions is not None:
        coverage['w0_static_function_body_basis'] = function_basis(functions, coverage['text_va'])
    kinds = {}
    for s in segments:
        kinds[s['kind']] = kinds.get(s['kind'], 0) + s['length']
    data_names = [s['name'] for s in sections if s['initialized_data'] and not s['code']]
    initialized = sum(s['length'] for s in segments if s.get('section') in data_names and s['kind'] == 'section_file')
    zero_fill = sum(s['length'] for s in segments if s.get('section') in data_names and s['kind'] == 'section_zero_fill')
    return {'schema': 'sho-pe32-map-v1', 'source': {'sha256': IMAGE_SHA, 'file_length': size,
            'repo_relative_path': 'Storm Hawks Sky Race/dev/game/sho.exe', 'baseline_commit': '913311e027f30ba27b887cb5a66569b8ffe7329d'},
            'conventions': {'endpoints': 'all interval pairs [start,end), integer byte offsets',
            'origin': 'preferred VA = ImageBase + RVA; file offset is not an RVA; PE32 little-endian',
            'translation': 'only header_prefix/section_file: FO = file.start + RVA - rva.start for a wholly contained access',
            'section_zero_fill': 'logical zero-origin bytes at preferred base; no backing file offset (not a runtime value)',
            'header_slack': 'known header stream bytes after section table; retain but do not interpret',
            'raw_overhang_ambiguous': 'known raw bytes beyond VirtualSize; RVA gives aligned candidate location only, not logical/initialized/mappable bytes',
            'virtual_alignment_slack': 'aligned virtual envelope outside logical extent without file association; refuse reads',
            'hash_domain': 'SHA-256 over exactly stated file bytes; no substituted zero-fill, relocated, imported, or loader-authored state'},
            'pe': {'machine': machine, 'magic': u16(opt), 'coff_characteristics': characteristics,
            'coff_timestamp': timestamp, 'dll_characteristics': dll_flags, 'pe_file_offset': pe,
            'coff_symbol_offset': symptr, 'coff_symbol_count': nsyms, 'optional_header_size': optsize,
            'header_file_extent': [0, headers], 'section_table_file': [table, table_end],
            'optional_size_of_code_initialized_uninitialized': list(unpack('3I', opt + 4)),
            'base_of_code_rva': base_code, 'base_of_data_rva': base_data, 'preferred_image_base': base,
            'image_size': image_size, 'preferred_image_va': [base, base + image_size],
            'entry_rva': entry, 'entry_preferred_va': base + entry, 'entry_file_offset': locate(entry, 1),
            'section_alignment': sa, 'file_alignment': fa},
            'sections': sections, 'segments': segments, 'bytes_per_segment_kind': kinds,
            'initialized_data_manifest': {'sections_in_table_order': data_names, 'logical_bytes': initialized + zero_fill,
            'file_origin_bytes': initialized, 'zero_origin_bytes': zero_fill,
            'record_selector': 'select segments for listed sections with kind=section_file (file SHA and translation) or section_zero_fill (implicit zero origin, no file SHA)',
            'scope': 'COFF initialized-data sections excluding code; not all are writable. Header optional SizeOfInitializedData/SizeOfUninitializedData are not logical bounds. Logical origin is not post-loader memory: e.g. IAT and TLS index are loader-owned.'},
            'stream_trailing_overlay_bytes': size - file_end, 'directories': directories,
            'relocations': {'coff_relocations_stripped': bool(characteristics & 1),
            'dynamic_base_requested': bool(dll_flags & 0x40), 'base_relocation_directory': None,
            'base_relocation_entry_count': 0, 'rebase_supported_by_manifest': False},
            'tls': tls, 'imports': {'slot_width': 4, 'slot_encoding': 'for 0 <= i < slot_count, slot_rva = iat_including_null.rva[0] + 4*i; ILT selector uses corresponding ILT address; final dword is sentinel, never a callable slot',
            'status': 'static, unbound; manifest does not resolve imports or provide callable addresses',
            'descriptor_null_rva': desc_rva, 'by_name': nnamed, 'by_ordinal': nordinal,
            'iat_nonnull_slots_differing_from_ilt': nbound, 'descriptors': imports}, 'program_coverage': coverage}


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('image', type=Path, help='exact pinned sho.exe')
    ap.add_argument('--functions', type=Path, help='exact W0 client-functions.tsv for an independent body-union cross-check')
    ap.add_argument('--output', type=Path, required=True, help='metadata JSON; new or existing file, not an input')
    args = ap.parse_args()
    try:
        require(all(args.output.resolve() != p.resolve() for p in (args.image, args.functions) if p is not None), 'output would overwrite input')
        if args.output.exists():
            require(not any(args.output.samefile(p) for p in (args.image, args.functions) if p is not None), 'output aliases input')
        manifest = describe(bounded_read(args.image, 6651904), args.functions)
        args.output.write_bytes((json.dumps(manifest, ensure_ascii=True, indent=2, sort_keys=True) + '\n').encode('ascii'))
    except (ValueError, OSError, struct.error, csv.Error) as exc:
        ap.exit(2, f'image_map: {exc}\n')


if __name__ == '__main__':
    main()
