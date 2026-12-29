"""Independently check generated guest data pages against explicit PE32 reads.

Does not import or run the generator, load the image, or run generated code. Prints
only structure, counts and digests, never section contents. Exit: 0 ok, 1 rejected.
"""

import argparse
import hashlib
import json
from pathlib import Path
import re
import struct
import sys

CLIENT_SHA256 = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
PAGE = 4096
WORD = 4
I386, PE32 = 0x14c, 0x10b
SECTION_HEADER, OPTIONAL_FIXED, IMPORT_DESCRIPTOR, TLS_DIRECTORY = 40, 96, 20, 24
MAX_SECTIONS, MAX_DESCRIPTORS = 96, 1024
DIR_IMPORT, DIR_RELOC, DIR_TLS, DIR_BOUND, DIR_IAT, DIR_DELAY, DIRECTORIES = 1, 5, 9, 11, 12, 13, 16
CODE_SECTION = '.text'
CODE_FLAGS = 0x60000020
READ_DATA, WRITE_DATA = 0x40000040, 0xc0000040  # initialized, never executable
DATA_FLAGS = {'.rdata': READ_DATA, '.data': WRITE_DATA, '.tls': WRITE_DATA, '.rsrc': READ_DATA}
RIGHTS = {READ_DATA: 'read', WRITE_DATA: 'read_write'}
IAT_POLICY = 'zeroed, read-only'

# The non-data C++ is semantic too: a changed prefix() could drop or add bytes.
PREAMBLE = '''// Generated private guest data. No PE loader or host bindings.
#include "image.hpp"

namespace whole::image_detail {
namespace {
using Rights = pcode::GuestMemory::Rights;
static_assert(pcode::GuestMemory::page_size == 4096);

// Ignore only the terminator contributed by the C++ literal, not embedded NULs.
template <std::size_t N>
constexpr std::span<const pcode::u8> prefix(const pcode::u8 (&data)[N]) noexcept {
    static_assert(N - 1 <= pcode::GuestMemory::page_size);
    return {data, N - 1};
}

'''
TABLE = '\nconstexpr Page records[] = {\n'
EPILOGUE = '''};
}  // namespace

std::span<const Page> pages() noexcept { return records; }
}  // namespace whole::image_detail
'''
ARRAY = re.compile(r'constexpr pcode::u8 page_([1-9a-f][0-9a-f]{0,7})\[\] =\n'
                   r'((?:    "(?:\\x[0-9a-f]{2})+"\n)*    "(?:\\x[0-9a-f]{2})+");\n')
ENTRY = re.compile(r'    \{0x([1-9a-f][0-9a-f]{0,7}), Rights::(read|read_write), '
                   r'(?:\{\}|prefix\(page_([1-9a-f][0-9a-f]{0,7})\))\},\n')
NOT_HEX = re.compile(r'[^0-9a-f]+')


class Rejected(ValueError):
    pass


def require(condition, reason):
    if not condition:
        raise Rejected(reason)


def digest(data):
    return hashlib.sha256(data).hexdigest()


class Reader:
    """Exact file-offset reads, with the purpose of every range retained."""

    def __init__(self, stream, size):
        self.stream, self.size, self.ranges = stream, size, []

    def read(self, offset, size, purpose):
        require(0 <= offset and 0 < size and offset + size <= self.size, f'{purpose}: read outside file')
        self.stream.seek(offset)
        data = self.stream.read(size)
        require(len(data) == size, f'{purpose}: short read')
        self.ranges.append({'purpose': purpose, 'offset': offset, 'size': size})
        return data


def read_layout(reader):
    dos = reader.read(0, 64, 'DOS header')
    require(dos[:2] == b'MZ', 'not MZ')
    pe, = struct.unpack_from('<I', dos, 60)
    head = reader.read(pe, 24, 'COFF header')
    require(head[:4] == b'PE\0\0', 'not PE')
    machine, count, optional_size = struct.unpack_from('<HH12xH', head, 4)
    require(machine == I386, 'not i386')
    require(0 < count <= MAX_SECTIONS, 'section count')
    require(optional_size == OPTIONAL_FIXED + DIRECTORIES * 8, 'optional header size')
    optional = reader.read(pe + 24, optional_size, 'optional header')
    require(struct.unpack_from('<H', optional)[0] == PE32, 'not PE32')
    base, alignment, file_alignment = struct.unpack_from('<III', optional, 28)
    image_size, header_size = struct.unpack_from('<II', optional, 56)
    require(alignment == PAGE and base % PAGE == 0, 'image alignment')
    require(file_alignment and image_size % PAGE == 0 and base + image_size <= 1 << 32, 'image extent')
    require(struct.unpack_from('<I', optional, 92)[0] == DIRECTORIES, 'directory count')
    directories = [struct.unpack_from('<II', optional, OPTIONAL_FIXED + i * 8) for i in range(DIRECTORIES)]

    table = reader.read(pe + 24 + optional_size, count * SECTION_HEADER, 'section table')
    sections, next_rva = [], None
    for i in range(count):
        name, size, rva, raw_size, raw, flags = struct.unpack_from('<8sIIII12xI', table, i * SECTION_HEADER)
        try:
            name = name.rstrip(b'\0').decode('ascii')
        except UnicodeDecodeError:
            raise Rejected('section name encoding') from None
        require(size and raw_size and rva % PAGE == 0, f'{name}: section shape')
        require(raw % file_alignment == 0 and raw >= header_size and raw + raw_size <= reader.size,
                f'{name}: raw extent')
        require(next_rva is None or rva == next_rva, f'{name}: section gap or overlap')
        next_rva = rva + (size + PAGE - 1) // PAGE * PAGE
        sections.append({'name': name, 'rva': rva, 'size': size, 'raw': raw, 'raw_size': raw_size,
                         'flags': flags, 'initialized': min(size, raw_size)})
    require(next_rva == image_size, 'sections do not end at SizeOfImage')
    require([s['name'] for s in sections] == [CODE_SECTION, *DATA_FLAGS], 'section inventory')
    require(sections[0]['flags'] == CODE_FLAGS, 'code section flags')
    for s in sections[1:]:
        require(s['flags'] == DATA_FLAGS[s['name']], f"{s['name']}: flags")
    return base, image_size, directories, sections


def locate(sections, rva, size, what):
    """Bytes must be initialized contents of exactly one (non-overlapping) data section."""
    for s in sections[1:]:
        if s['rva'] <= rva and rva + size <= s['rva'] + s['initialized']:
            return s, rva - s['rva']
    raise Rejected(f'{what}: outside initialized data')


def check_imports(sections, blobs, directories):
    """Show the cleared directory is exactly the loader-written slots plus zero separators."""
    require(directories[DIR_BOUND] == (0, 0), 'bound imports')
    require(directories[DIR_DELAY] == (0, 0), 'delay imports')
    iat, iat_size = directories[DIR_IAT]
    require(0 < iat_size and iat % WORD == 0 and iat_size % WORD == 0, 'IAT shape')
    owner, start = locate(sections, iat, iat_size, 'IAT')
    require(owner['flags'] == READ_DATA, 'IAT is writable')

    def words(rva, limit, what):
        section, offset = locate(sections, rva, WORD, what)
        data, out = blobs[section['name']], []
        while len(out) <= limit:
            require(offset + WORD <= section['initialized'], f'{what}: unterminated')
            value, = struct.unpack_from('<I', data, offset)
            if not value:
                return out
            out.append(value)
            offset += WORD
        raise Rejected(f'{what}: too long')

    rva, _ = directories[DIR_IMPORT]
    slots, separators, modules = set(), set(), 0
    limit = iat_size // WORD
    while True:
        require(modules <= MAX_DESCRIPTORS, 'import descriptors unterminated')
        section, offset = locate(sections, rva + modules * IMPORT_DESCRIPTOR, IMPORT_DESCRIPTOR, 'import descriptor')
        lookup, stamp, _, name, first = fields = struct.unpack_from('<5I', blobs[section['name']], offset)
        if not any(fields):
            break
        require(lookup and name and first and not stamp and first % WORD == 0, 'import descriptor fields')
        lookups = words(lookup, limit, 'import lookup')
        require(lookups and lookups == words(first, limit, 'import slots'), 'lookup and IAT disagree')
        lookup_end = lookup + (len(lookups) + 1) * WORD
        require(lookup_end <= iat or lookup >= iat + iat_size, 'lookup table inside cleared range')
        mine = range(first, first + len(lookups) * WORD, WORD)
        require(iat <= first and mine.stop + WORD <= iat + iat_size, 'import slot outside cleared range')
        require(slots.isdisjoint(mine), 'import slot owned twice')
        slots.update(mine)
        separators.add(mine.stop)
        modules += 1
    require(modules, 'no imports')
    require(slots.isdisjoint(separators), 'separator is an import slot')
    data = blobs[owner['name']]
    for at in range(iat, iat + iat_size, WORD):
        if at not in slots:
            offset = start + at - iat
            require(data[offset:offset + WORD] == bytes(WORD), 'clearing would erase a non-import value')
    return owner['name'], start, {'modules': modules, 'slots': len(slots), 'zero_words': limit - len(slots)}


def check_tls(base, sections, blobs, directories):
    rva, size = directories[DIR_TLS]
    require(size == TLS_DIRECTORY, 'TLS directory size')
    section, offset = locate(sections, rva, size, 'TLS directory')
    begin, end, index, callbacks, zero_fill, _ = struct.unpack_from('<6I', blobs[section['name']], offset)
    require(begin < end, 'TLS template range')
    owner, _ = locate(sections, begin - base, end - begin, 'TLS template')
    require(owner['name'] == '.tls', 'TLS template not in .tls')
    slot = next((s for s in sections[1:] if s['rva'] <= index - base <= s['rva'] + s['size'] - WORD), None)
    require(slot is not None and slot['flags'] == WRITE_DATA, 'TLS index not writable guest data')
    count = 0
    if callbacks:
        owner, at = locate(sections, callbacks - base, WORD, 'TLS callbacks')
        while True:
            require(at + WORD <= owner['initialized'], 'TLS callbacks unterminated')
            if blobs[owner['name']][at:at + WORD] == bytes(WORD):
                break
            count, at = count + 1, at + WORD
    return {'template_va': hex(begin), 'template_bytes': end - begin, 'zero_fill': zero_fill,
            'index_va': hex(index), 'callbacks': count}


def parse_source(text):
    """Return ordered (va, rights, initial bytes); accept only the exact emitted C++ grammar."""
    require(text.startswith(PREAMBLE), 'source preamble')
    position, arrays = len(PREAMBLE), {}
    while match := ARRAY.match(text, position):
        va = int(match[1], 16)
        require(va not in arrays, 'duplicate page array')
        arrays[va] = bytes.fromhex(NOT_HEX.sub('', match[2].replace('\\x', '')))
        require(len(arrays[va]) <= PAGE, 'oversized page array')
        position = match.end()
    require(text.startswith(TABLE, position), 'source array grammar')
    position += len(TABLE)
    records, used = [], set()
    while match := ENTRY.match(text, position):
        va, data = int(match[1], 16), b''
        if match[3]:
            source = int(match[3], 16)
            require(source == va and source in arrays, 'page array binding')
            data = arrays[source]
            used.add(source)
        records.append((va, match[2], data))
        position = match.end()
    require(text[position:] == EPILOGUE, 'source record grammar')
    require(used == arrays.keys(), 'unreferenced page array')
    return records


def unique(pairs):
    out = dict(pairs)
    require(len(out) == len(pairs), 'duplicate JSON key')
    return out


def load_json(data, what):
    try:
        return json.loads(data, object_pairs_hook=unique)
    except (UnicodeDecodeError, json.JSONDecodeError):
        raise Rejected(f'{what}: invalid JSON') from None


def canonical(value):
    # Unlike ==, distinguishes 1 from true and 1.0.
    return json.dumps(value, sort_keys=True)


def check(stream, source, metadata, manifest, expected_image=CLIENT_SHA256):
    """All arguments are inert: a binary PE stream and the bytes of three generated files."""
    size = stream.seek(0, 2)
    stream.seek(0)
    require(hashlib.file_digest(stream, 'sha256').hexdigest() == expected_image, 'image digest')
    reader = Reader(stream, size)
    base, image_size, directories, sections = read_layout(reader)
    data_sections = sections[1:]
    blobs = {s['name']: reader.read(s['raw'], s['raw_size'], f"{s['name']} raw") for s in data_sections}
    iat_owner, iat_offset, imports = check_imports(sections, blobs, directories)
    iat, iat_size = directories[DIR_IAT]
    tls = check_tls(base, sections, blobs, directories)

    try:
        records = parse_source(source.decode('ascii'))
    except UnicodeDecodeError:
        raise Rejected('source is not ASCII') from None
    require(len(records) == sum((s['size'] + PAGE - 1) // PAGE for s in data_sections), 'page count')

    report, described, cursor = [], [], 0
    for s in data_sections:
        name, initialized = s['name'], s['initialized']
        raw = blobs[name]
        logical = bytearray(raw[:initialized])
        if name == iat_owner:
            logical[iat_offset:iat_offset + iat_size] = bytes(iat_size)
        page_count = (s['size'] + PAGE - 1) // PAGE
        expected = logical + bytes(page_count * PAGE - initialized)
        mapped = hashlib.sha256()
        for i in range(page_count):
            va, rights, data = records[cursor]
            cursor += 1
            require(va == base + s['rva'] + i * PAGE, f'{name}: page {i} address')
            require(rights == RIGHTS[s['flags']], f'{name}: page {i} rights')
            actual = data.ljust(PAGE, b'\0')
            require(actual == expected[i * PAGE:(i + 1) * PAGE], f'{name}: page {i} contents')
            mapped.update(actual)
        described.append({
            'name': name, 'va': hex(base + s['rva']), 'rights': RIGHTS[s['flags']],
            'virtual_size': s['size'], 'raw_size': s['raw_size'], 'initialized_bytes': initialized,
            'initialized_sha256': digest(logical), 'zero_fill_bytes': s['size'] - initialized,
            'page_padding_bytes': page_count * PAGE - s['size'],
        })
        report.append({
            'name': name, 'va': hex(base + s['rva']), 'pages': page_count, 'rights': RIGHTS[s['flags']],
            'file_initialized_sha256': digest(raw[:initialized]),
            'guest_initialized_sha256': digest(logical), 'guest_pages_sha256': mapped.hexdigest(),
            # A page-granular loader would expose these; the generator deliberately zeros them.
            'nonzero_raw_tail_bytes': s['raw_size'] - initialized - raw[initialized:].count(0),
        })

    wanted = {
        'image_sha256': expected_image, 'source_sha256': digest(source), 'page_size': PAGE,
        'pages': len(records), 'sections': described,
        'iat': {'va': hex(base + iat), 'bytes': iat_size, 'policy': IAT_POLICY},
    }
    require(canonical(load_json(metadata, 'metadata')) == canonical(wanted), 'metadata disagrees')
    bound = load_json(manifest, 'manifest')
    try:
        hashes = bound['files']['image_data.cpp'], bound['files']['image_data.json'], bound['inputs']['client']
    except (KeyError, TypeError):
        raise Rejected('manifest shape') from None
    require(hashes == (digest(source), digest(metadata), expected_image), 'manifest binding')
    code = sections[0]
    return {
        'ok': True, 'image_sha256': expected_image, 'source_sha256': digest(source),
        'metadata_sha256': digest(metadata), 'pages': len(records), 'sections': report,
        'iat': {'va': hex(base + iat), 'bytes': iat_size, **imports}, 'tls': tls,
        'relocation_directory': directories[DIR_RELOC] != (0, 0),
        'unmapped': {'headers': [hex(base), hex(base + code['rva'])],
                     'code': [hex(base + code['rva']), hex(base + data_sections[0]['rva'])]},
        'image_end': hex(base + image_size), 'pe_reads': reader.ranges,
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('image', type=Path, help='pinned PE, read as inert data')
    parser.add_argument('generated', type=Path, help='directory with image_data.cpp/.json and generated.json')
    args = parser.parse_args()
    try:
        with args.image.open('rb') as stream:
            result = check(stream, *((args.generated / name).read_bytes()
                                     for name in ('image_data.cpp', 'image_data.json', 'generated.json')))
    except (Rejected, OSError) as error:
        print(json.dumps({'ok': False, 'reason': str(error)}))
        return 1
    print(json.dumps(result, indent=2))
    return 0


if __name__ == '__main__':
    sys.exit(main())
