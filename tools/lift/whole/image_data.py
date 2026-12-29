"""Emit private C++ guest pages from the pinned PE32 data sections, never code."""

import hashlib
import json
from pathlib import Path
import struct


IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
PAGE = 4096
# Initialized data, readable, not executable. Only .data and .tls are writable.
FLAGS = {'.rdata': 0x40000040, '.data': 0xc0000040, '.tls': 0xc0000040, '.rsrc': 0x40000040}

HEADER = b'''// Generated private guest data. No PE loader or host bindings.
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
FOOTER = b'''};
}  // namespace

std::span<const Page> pages() noexcept { return records; }
}  // namespace whole::image_detail
'''


def _literal(source, va, initial):
    # map_page zeroes everything not supplied, including wholly uninitialized pages.
    data = initial.rstrip(b'\0')
    if not data:
        return '{}'
    name = f'page_{va:x}'
    source.extend(f'constexpr pcode::u8 {name}[] =\n'.encode('ascii'))
    for offset in range(0, len(data), 64):
        encoded = data[offset:offset + 64].hex(' ').replace(' ', r'\x')
        source.extend(('    "\\x' + encoded + '"\n').encode('ascii'))
    source[-1:] = b';\n'
    return f'prefix({name})'


def _stable(path, data):
    if path.is_file() and path.stat().st_size == len(data):
        view = memoryview(data)
        with path.open('rb') as existing:
            if all(existing.read(65536) == view[i:i + 65536] for i in range(0, len(view), 65536)):
                return
    path.write_bytes(data)


def generate(image: bytes, destination: Path) -> dict:
    """Write image_data.cpp and image_data.json, returning the same metadata."""
    if type(image) is not bytes or len(image) != 6651904 or hashlib.sha256(image).hexdigest() != IMAGE:
        raise ValueError('expected the pinned PE32 image')

    pe, = struct.unpack_from('<I', image, 0x3c)
    count, opt_size = struct.unpack_from('<H12xH', image, pe + 6)
    opt = pe + 24
    base, alignment = struct.unpack_from('<II', image, opt + 28)
    # Directories 11..13: no bound or delay imports. The full IAT, including
    # separators, occupies the beginning of the first read-only data page.
    bound, bound_size, iat, iat_size, delay, delay_size = struct.unpack_from('<6I', image, opt + 96 + 11 * 8)
    if alignment != PAGE or bound or bound_size or delay or delay_size or not 0 < iat_size <= PAGE:
        raise ValueError('unexpected PE alignment or import layout')

    source = bytearray(HEADER)
    records = bytearray(b'\nconstexpr Page records[] = {\n')
    sections = []
    pages = 0
    for i in range(count):
        name, size, rva, raw_size, raw, flags = struct.unpack_from(
            '<8sIIII12xI', image, opt + opt_size + i * 40)
        name = name.rstrip(b'\0').decode('ascii')
        if name == '.text':
            continue
        if FLAGS.get(name) != flags or rva % PAGE:
            raise ValueError(f'unapproved data section {name!r}')
        rights = 'read_write' if flags & 0x80000000 else 'read'
        # File alignment tails are not logical section contents. Conversely,
        # .data extends beyond its disk prefix and needs whole zero pages.
        initialized = min(size, raw_size)
        if name == '.rdata' and (iat != rva or iat_size > initialized):
            raise ValueError('IAT not contained in read-only prefix')
        digest = hashlib.sha256()
        for offset in range(0, size, PAGE):
            va = base + rva + offset
            data = image[raw + offset:raw + min(offset + PAGE, initialized)]
            if rva + offset == iat:
                data = bytes(iat_size) + data[iat_size:]
            digest.update(data)
            prefix = _literal(source, va, data)
            records.extend(f'    {{{va:#x}, Rights::{rights}, {prefix}}},\n'.encode('ascii'))
            pages += 1
        sections.append({
            'name': name, 'va': hex(base + rva), 'rights': rights,
            'virtual_size': size, 'raw_size': raw_size, 'initialized_bytes': initialized,
            'initialized_sha256': digest.hexdigest(), 'zero_fill_bytes': size - initialized,
            'page_padding_bytes': -size % PAGE,
        })
    if [s['name'] for s in sections] != list(FLAGS):
        raise ValueError('unexpected section inventory')
    source.extend(records)
    source.extend(FOOTER)
    metadata = {
        'image_sha256': IMAGE, 'source_sha256': hashlib.sha256(source).hexdigest(),
        'page_size': PAGE, 'pages': pages, 'sections': sections,
        'iat': {'va': hex(base + iat), 'bytes': iat_size, 'policy': 'zeroed, read-only'},
    }
    destination.mkdir(parents=True, exist_ok=True)
    _stable(destination / 'image_data.cpp', source)
    _stable(destination / 'image_data.json', (json.dumps(metadata, sort_keys=True, indent=2) + '\n').encode('ascii'))
    return metadata
