"""Tamper controls: a synthetic PE by default; --image/--generated adds in-memory W4 mutations.

Nothing is written, executed or displayed. Each control must fail for its own reason.
"""

import argparse
import hashlib
import io
import json
from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check_image_pages as checker

BASE, PE_AT, OPTIONAL_AT, TABLE_AT = 0x400000, 0x80, 0x98, 0x178
RDATA, DATA, TLS, RSRC = 0x2000, 0x4000, 0x6000, 0x7000
RAW = {'.text': 0x400, '.rdata': 0x600, '.data': 0x1a00, '.tls': 0x1c00, '.rsrc': 0x1e00}
IAT_SIZE, LOOKUP, DESCRIPTORS, TLS_DIR = 24, 0x100, 0x140, 0x180
# name: rva, virtual size, raw size, flags. .rdata spans two pages; .data has a zero page.
SHAPE = {
    '.text': (0x1000, 0x10, 0x200, 0x60000020), '.rdata': (RDATA, 0x1234, 0x1400, 0x40000040),
    '.data': (DATA, 0x1100, 0x200, 0xc0000040), '.tls': (TLS, 9, 0x200, 0xc0000040),
    '.rsrc': (RSRC, 0x30, 0x200, 0x40000040),
}
IMAGE = None, None


def put(data, at, fmt, *values):
    struct.pack_into(fmt, data, at, *values)


def synthetic():
    pe = bytearray(0x2000)
    pe[:2] = b'MZ'
    put(pe, 60, '<I', PE_AT)
    pe[PE_AT:PE_AT + 4] = b'PE\0\0'
    put(pe, PE_AT + 4, '<HH12xH', checker.I386, len(SHAPE), 224)
    put(pe, OPTIONAL_AT, '<H', checker.PE32)
    put(pe, OPTIONAL_AT + 28, '<III', BASE, checker.PAGE, 0x200)
    put(pe, OPTIONAL_AT + 56, '<II', 0x8000, 0x400)
    put(pe, OPTIONAL_AT + 92, '<I', 16)
    for index, value in ((1, (RDATA + DESCRIPTORS, 60)), (9, (RDATA + TLS_DIR, 24)), (12, (RDATA, IAT_SIZE))):
        put(pe, OPTIONAL_AT + 96 + index * 8, '<II', *value)
    for i, (name, (rva, size, raw_size, flags)) in enumerate(SHAPE.items()):
        put(pe, TABLE_AT + i * 40, '<8sIIII12xI', name.encode(), size, rva, raw_size, RAW[name], flags)
        for j in range(raw_size):
            pe[RAW[name] + j] = (j * 7 + i) % 255 + 1
    raw = RAW['.rdata']
    # Two modules: two slots, then one, plus an extra zero word at the directory end.
    for table in (0, LOOKUP):
        put(pe, raw + table, '<6I', 0x2200, 0x2210, 0, 0x80000007, 0, 0)
    put(pe, raw + DESCRIPTORS, '<15I', RDATA + LOOKUP, 0, 0, 0x2220, RDATA,
        RDATA + LOOKUP + 12, 0, 0, 0x2230, RDATA + 12, *[0] * 5)
    put(pe, raw + TLS_DIR, '<6I', BASE + TLS, BASE + TLS + 8, BASE + DATA + 0x1010, 0, 0, 0)
    put(pe, RAW['.data'], '<I', 0)
    return pe


def guest_pages(pe):
    pages = []
    for name, (rva, size, raw_size, flags) in list(SHAPE.items())[1:]:
        for at in range(0, size, checker.PAGE):
            data = bytearray(pe[RAW[name] + at:RAW[name] + min(at + checker.PAGE, size, raw_size)])
            if name == '.rdata' and at == 0:
                data[:IAT_SIZE] = bytes(IAT_SIZE)
            pages.append((BASE + rva + at, 'read_write' if flags >> 31 else 'read', bytes(data)))
    return pages


def render(pages):
    arrays, records = '', ''
    for va, rights, data in pages:
        data = data.rstrip(b'\0')
        if data:
            rows = ('"' + ''.join(f'\\x{b:02x}' for b in data[i:i + 64]) + '"' for i in range(0, len(data), 64))
            arrays += f'constexpr pcode::u8 page_{va:x}[] =\n    ' + '\n    '.join(rows) + ';\n'
        records += f'    {{{va:#x}, Rights::{rights}, {f"prefix(page_{va:x})" if data else "{}"}}},\n'
    return (checker.PREAMBLE + arrays + checker.TABLE + records + checker.EPILOGUE).encode()


def describe(pe, source):
    sections = []
    for name, (rva, size, raw_size, flags) in list(SHAPE.items())[1:]:
        used = min(size, raw_size)
        data = bytearray(pe[RAW[name]:RAW[name] + used])
        if name == '.rdata':
            data[:IAT_SIZE] = bytes(IAT_SIZE)
        sections.append(dict(
            name=name, va=hex(BASE + rva), rights='read_write' if flags >> 31 else 'read', virtual_size=size,
            raw_size=raw_size, initialized_bytes=used, initialized_sha256=hashlib.sha256(data).hexdigest(),
            zero_fill_bytes=size - used, page_padding_bytes=-size % checker.PAGE))
    return dict(image_sha256=sha(pe), source_sha256=sha(source), page_size=checker.PAGE, pages=len(guest_pages(pe)),
                sections=sections, iat=dict(va=hex(BASE + RDATA), bytes=IAT_SIZE, policy='zeroed, read-only'))


def sha(data):
    return hashlib.sha256(data).hexdigest()


def run(pe, source, metadata, expected=None):
    """Rebind every outer digest, so controls reach the content checks."""
    expected = expected or sha(pe)
    metadata = json.dumps(metadata).encode()
    manifest = {'files': {'image_data.cpp': sha(source), 'image_data.json': sha(metadata)},
                'inputs': {'client': expected}}
    return checker.check(io.BytesIO(pe), source, metadata, json.dumps(manifest).encode(), expected)


class Synthetic(unittest.TestCase):
    def setUp(self):
        self.pe = synthetic()
        self.pages = guest_pages(self.pe)

    def verify(self, pe=None, pages=None, source=None, edit=None, expected=None):
        pe = self.pe if pe is None else pe
        source = render(self.pages if pages is None else pages) if source is None else source
        metadata = describe(pe, source)
        if edit:
            edit(metadata)
        return run(pe, source, metadata, expected)

    def refuse(self, reason, **inputs):
        with self.assertRaisesRegex(checker.Rejected, reason):
            self.verify(**inputs)

    def page(self, index, **changes):
        pages = list(self.pages)
        va, rights, data = pages[index]
        pages[index] = changes.get('va', va), changes.get('rights', rights), changes.get('data', data)
        return pages

    def test_accepts(self):
        report = self.verify()
        self.assertEqual([s['pages'] for s in report['sections']], [2, 2, 1, 1])
        self.assertEqual((report['iat']['modules'], report['iat']['slots'], report['iat']['zero_words']), (2, 3, 3))
        self.assertEqual(report['tls']['callbacks'], 0)
        self.assertNotIn('.text raw', [r['purpose'] for r in report['pe_reads']])

    def test_each_section_byte(self):
        for index, name in enumerate(('.rdata', '.rdata', '.data', None, '.tls', '.rsrc')):
            data = bytearray(self.pages[index][2]) or bytearray(1)
            data[-1] ^= 1
            with self.subTest(index):
                self.refuse(f"{name or '.data'}: page . contents", pages=self.page(index, data=bytes(data)))

    def test_import_clearing(self):
        first = self.pages[0][2]
        for at in (0, 4, 12):  # each original slot restored
            data = bytearray(first)
            data[at:at + 4] = self.pe[RAW['.rdata'] + at:RAW['.rdata'] + at + 4]
            self.refuse('rdata: page 0 contents', pages=self.page(0, data=bytes(data)))
        over = bytearray(first)
        over[IAT_SIZE:IAT_SIZE + 4] = bytes(4)
        self.refuse('rdata: page 0 contents', pages=self.page(0, data=bytes(over)))

    def test_padding_and_file_tail(self):
        tail = self.pe[RAW['.tls'] + 9:RAW['.tls'] + 10]
        self.refuse('tls: page 0 contents', pages=self.page(4, data=self.pages[4][2] + tail))

    def test_records(self):
        self.refuse('page 0 rights', pages=self.page(0, rights='read_write'))
        self.refuse('page 0 rights', pages=self.page(2, rights='read'))
        self.refuse('page 1 address', pages=self.page(1, va=self.pages[1][0] + checker.PAGE * 9))
        self.refuse('page count', pages=self.pages[:-1])
        self.refuse('page 0 address', pages=[self.pages[1], self.pages[0], *self.pages[2:]])
        self.refuse('duplicate page array', pages=[*self.pages, self.pages[0]])

    def test_cpp_grammar(self):
        source = render(self.pages)
        for old, new, reason in (
                (b'N - 1}', b'N}', 'preamble'), (b'"\\x', b'"\\0\\x', 'array grammar'),
                (b'prefix(page_403000)', b'prefix(page_402000)', 'array binding'),
                (b'prefix(page_403000)', b'{}', 'unreferenced'),
                (b'return records', b'return {}', 'record grammar'),
                (b'Rights::read,', b'Rights::write,', 'record grammar')):
            self.assertIn(old, source)
            self.refuse(reason, source=source.replace(old, new, 1))
        self.refuse('record grammar', source=source + b'\n')
        self.refuse('not ASCII', source=source + b'\xff')

    def test_pe_structure(self):
        rdata, dirs = RAW['.rdata'], OPTIONAL_AT + 96
        flags = {name: TABLE_AT + i * 40 + 36 for i, name in enumerate(SHAPE)}
        for at, value, reason in (
                (dirs + 12 * 8 + 4, 16, 'outside cleared range'), (dirs + 12 * 8 + 4, 28, 'erase a non-import'),
                (dirs + 11 * 8, 1, 'bound imports'), (dirs + 13 * 8, 1, 'delay imports'),
                (rdata + 20, 5, 'erase a non-import'), (rdata + LOOKUP, 0x2204, 'disagree'),
                (rdata + DESCRIPTORS + 4, 1, 'descriptor fields'),
                (rdata + DESCRIPTORS + 36, RDATA, 'disagree'),
                (rdata + TLS_DIR + 8, BASE + RDATA, 'index not writable'),
                (rdata + TLS_DIR, BASE + DATA, 'TLS template'),
                (flags['.rdata'], 0xc0000040, 'rdata: flags'), (flags['.rsrc'], 0x60000040, 'rsrc: flags'),
                (flags['.data'] - 24, 0x5000, 'gap or overlap'), (OPTIONAL_AT + 56, 0x9000, 'SizeOfImage')):
            pe = bytearray(self.pe)
            put(pe, at, '<I', value)
            with self.subTest(at=at, value=value):
                self.refuse(reason, pe=pe, pages=self.pages)
        self.refuse('image digest', expected='0' * 64)

    def test_metadata_and_manifest(self):
        for edit in (lambda m: m['iat'].update(policy='kept'), lambda m: m.update(pages=5),
                     lambda m: m['sections'][3].update(initialized_sha256='0' * 64),
                     lambda m: m['sections'][0].update(zero_fill_bytes=False), lambda m: m.update(extra=1)):
            self.refuse('metadata disagrees', edit=edit)
        source = render(self.pages)
        metadata = json.dumps(describe(self.pe, source)).encode()
        for manifest, reason in ((b'{}', 'shape'), (b'{"files":{},"files":{}}', 'duplicate'), (b'{', 'invalid'),
                                 (json.dumps({'files': {'image_data.cpp': '0', 'image_data.json': sha(metadata)},
                                              'inputs': {'client': sha(self.pe)}}).encode(), 'binding')):
            with self.assertRaisesRegex(checker.Rejected, reason):
                checker.check(io.BytesIO(self.pe), source, metadata, manifest, sha(self.pe))


class Generated(unittest.TestCase):
    """One in-memory byte change per real section, with outer digests rebound."""

    def test_w4(self):
        image, generated = IMAGE
        if image is None:
            self.skipTest('no --image/--generated')
        pe = image.read_bytes()
        source = (generated / 'image_data.cpp').read_bytes()
        metadata = json.loads((generated / 'image_data.json').read_bytes())
        run(pe, source, metadata, checker.CLIENT_SHA256)
        for section in metadata['sections']:
            changed = bytearray(source)
            at = changed.index(f"page_{int(section['va'], 16):x}[] =".encode())
            digit = changed.index(b'\\x', at) + 3
            changed[digit] = ord('1') if changed[digit] != ord('1') else ord('2')
            with self.subTest(section['name']), self.assertRaisesRegex(
                    checker.Rejected, f"{section['name']}: page 0 contents"):
                run(pe, changed, {**metadata, 'source_sha256': sha(changed)}, checker.CLIENT_SHA256)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--image', type=Path)
    parser.add_argument('--generated', type=Path)
    args = parser.parse_args()
    if (args.image is None) != (args.generated is None):
        parser.error('--image and --generated go together')
    IMAGE = args.image, args.generated
    unittest.main(argv=sys.argv[:1], verbosity=2)
