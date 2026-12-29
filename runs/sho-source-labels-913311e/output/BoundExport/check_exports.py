"""Compare two literal registration forms and two direct-set byte families to W1.

Private, static navigation data only. No instruction decoder or execution. The
registration VA is evidence, not an owner or a promise that anything was run.
"""
import argparse
import csv
import hashlib
import io
import struct
import sys
from collections import Counter
from pathlib import Path
from typing import NamedTuple


W1 = Path('runs/sho-wave1-913311e/output')
INPUTS = {
    'image': (Path('Storm Hawks Sky Race/dev/game/sho.exe'),
              '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'),
    'exports': (W1 / 'BindingIndex/bindings_ext.tsv',
                'bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8'),
    'types': (W1 / 'EngineTypes/types.tsv',
              'ec31ff9a3e5826559cb15f911febc3fa3ea1aca65e0642a1a12296e55d350cc7'),
}
HEADER = b'source\tline\tscope\tname\trole\ttarget\twitness\n'


def require(condition, why):
    if not condition:
        raise ValueError(why)


def pinned(root, key):
    path, digest = INPUTS[key]
    data = (root / path).read_bytes()
    require(hashlib.sha256(data).hexdigest() == digest, f'SHA-256 mismatch: {path}')
    return data


def rows(data):
    # Require a logical row per physical line, rather than assigning a row ordinal
    # after accepting multiline fields. csv handles doubled quotes in W1 text.
    reader = csv.DictReader(io.StringIO(data.decode('ascii'), newline=''), delimiter='\t', strict=True)
    for line, row in enumerate(reader, 2):
        require(reader.line_num == line and None not in row and None not in row.values(),
                f'not one complete TSV record at physical line {line}')
        yield line, row


class Section(NamedTuple):
    name: str
    va: int
    virtual_size: int
    file_size: int
    offset: int


class Image:
    def __init__(self, data, base, sections):
        self.data = data
        self.base = base
        self.sections = sections

    @classmethod
    def from_pe(cls, data):
        require(data[:2] == b'MZ', 'DOS header')
        pe = struct.unpack_from('<I', data, 0x3c)[0]
        require(data[pe:pe + 6] == b'PE\0\0\x4c\x01', 'PE32/i386 header')
        num = struct.unpack_from('<H', data, pe + 6)[0]
        opt_size = struct.unpack_from('<H', data, pe + 20)[0]
        opt = pe + 24
        require(struct.unpack_from('<H', data, opt)[0] == 0x10b, 'PE32 optional header')
        base = struct.unpack_from('<I', data, opt + 28)[0]
        sections = []
        for i in range(num):
            name, vsize, rva, raw_size, off = struct.unpack_from('<8s4I', data, opt + opt_size + 40*i)
            require(off + raw_size <= len(data), 'section outside image file')
            sections.append(Section(name.rstrip(b'\0').decode('ascii'), base + rva, vsize, raw_size, off))
        return cls(data, base, sections)

    def section(self, va, size, name, raw=True):
        for s in self.sections:
            limit = min(s.file_size, s.virtual_size) if raw else s.virtual_size
            if s.name == name and s.va <= va <= s.va + limit - size:
                return s
        raise ValueError(f'{hex(va)}+{size} outside {name} ({"file" if raw else "virtual"})')

    def at(self, va, size, name):
        s = self.section(va, size, name)
        pos = s.offset + va - s.va
        return self.data[pos:pos+size]

    def word(self, va, name):
        s = self.section(va, 4, name)
        return struct.unpack_from('<I', self.data, s.offset + va - s.va)[0]

    def string(self, va):
        s = self.section(va, 1, '.rdata')
        pos = s.offset + va - s.va
        end = self.data.find(b'\0', pos, s.offset + min(s.virtual_size, s.file_size))
        require(end > pos, f'bad string at {hex(va)}')
        text = self.data[pos:end].decode('ascii')
        require(all(' ' <= c <= '~' for c in text) and not any(c in text for c in '/\\'),
                f'not a label string at {hex(va)}')
        return text


class Layout(NamedTuple):
    crt_start: int
    crt_end: int
    registrars: dict
    type_marker: int
    module_literal_helper: int
    direct_attribute: int
    direct_object: int
    direct_origins: tuple


LAYOUT = Layout(0x8a4a48, 0x8a68d0, {0x65a6a0: 'method', 0x65a6f0: 'provider', 0x65a720: 'type'},
                0xa15380, 0x6f63a0, 0x6df800, 0x6e9fa0, (0x44cc8f, 0x662d22))


class Binding(NamedTuple):
    module: str
    member: str
    kind: str
    target: int
    registration: int
    registrar: int
    crt: int
    source: str


class Cursor:
    """Consume literal fields in bounded .text bytes; never follow guest flow."""
    def __init__(self, image, addr):
        self.image = image
        self.pos = addr

    def has(self, signature):
        return self.image.at(self.pos, len(signature), '.text') == signature

    def exact(self, signature):
        require(self.has(signature), f'signature mismatch at {hex(self.pos)}')
        self.pos += len(signature)

    def field(self):
        value = self.image.word(self.pos, '.text')
        self.pos += 4
        return value

    def operand(self, prefix):
        self.exact(prefix)
        return self.field()

    def edge(self, dest):
        self.exact(b'\xe8' + struct.pack('<I', (dest - (self.pos + 5)) & 0xffffffff))


def witness_layout(image, layout, bounds_at, descriptor_fields):
    c = Cursor(image, bounds_at)
    require(c.operand(b'\x68') == layout.crt_end and c.operand(b'\x68') == layout.crt_start,
            'CRT bounds literals')
    for entry, role in layout.registrars.items():
        offset, expected_init = descriptor_fields[role]
        vtable = Cursor(image, entry + offset).operand(b'\xc7\x06')
        require(image.word(vtable + 4, '.rdata') == expected_init, f'{role} init descriptor cell')


def regular(image, layout, cells):
    # Enumerate actual CRT cells, not rows returned by bindings_ext.tsv. The two
    # fixed-width forms have a PC-relative field at +20 or +21, respectively.
    result = []
    for slot, root in cells:
        if not root:
            continue
        for width, source in ((20, 'literal'), (21, 'tp_name')):
            edge = image.at(root + width, 5, '.text')
            dest = (root + width + 5 + int.from_bytes(edge[1:], 'little')) & 0xffffffff
            if edge[0] != 0xe8 or dest not in layout.registrars:
                continue
            kind = layout.registrars[dest]
            c = Cursor(image, root)
            if source == 'literal':
                target = c.operand(b'\x68')
                name = c.operand(b'\x68')
            else:
                require(kind == 'type', 'tp_name registration of a non-type')
                cell = c.operand(b'\xa1')
                target = c.operand(b'\x68')
                c.exact(b'\x50')
                require(cell == target + 12, f'wrong tp_name cell at {hex(root)}')
                name = image.word(cell, '.data')
            module = c.operand(b'\x68')
            destination_record = c.operand(b'\xb9')
            image.section(destination_record, 4, '.data', raw=False)  # may be zero-fill
            c.edge(dest)
            image.section(target, 1, '.data' if kind == 'type' else '.text')
            result.append(Binding(image.string(module), image.string(name), kind, target, root,
                                  dest, slot, source))
    require(len({b.registration for b in result}) == len(result), 'non-unique regular CRT registration')
    return result


def direct(image, layout, root):
    # A separately attested search origin for each non-CRT layout; no string
    # suffix or executable-looking target suffices without the remaining fields.
    c = Cursor(image, root)
    module = image.string(c.operand(b'\x68'))
    c.edge(layout.module_literal_helper)
    if c.has(b'\x68'):
        target = c.operand(b'\x68')
        member = image.string(c.operand(b'\x68'))
        c.exact(b'\x50')
        c.edge(layout.direct_attribute)
        return [Binding(module, member, 'type', target, root, layout.direct_attribute, 0, 'direct_setattr')]

    # Qualified-name form. Check '.' literal, the file-backed strrchr hint/name
    # record, target reference and repeated fallback name fields. The last form
    # has *two* independently checked setter records for one exported name.
    symbol_cell = c.operand(b'\x8b\x3d')
    symbol_rva = image.word(symbol_cell, '.rdata')
    require(image.string(image.base + symbol_rva + 2) == 'strrchr', 'qualified-name helper symbol')
    result = []
    while True:
        typ = c.operand(b'\x83\x05')
        c.exact(b'\x01\x6a\x2e')
        name_va = c.operand(b'\x68')
        qualified = image.string(name_va)
        prefix, sep, name = qualified.rpartition('.')
        require(sep and prefix == module and name, 'inconsistent module-qualified spelling')
        require(image.word(typ + 12, '.data') == name_va, 'qualified type name pointer mismatch')
        if not result:
            c.exact(b'\x8b\xf0')
        c.exact(b'\xff\xd7\x83\xc4' + (b'\x0c' if not result else b'\x14') + b'\x85\xc0')
        last = c.has(b'\x74\x15')
        c.exact((b'\x74\x15' if last else b'\x74\x05') + b'\x83\xc0\x01')

        def setter():
            require(c.operand(b'\x68') == typ, 'qualified setter target mismatch')
            c.exact(b'\x50\x56')
            c.edge(layout.direct_object)

        if last:
            setter()
            c.exact(b'\x83\xc4\x0c\x5f\x5e\xc3')
        else:
            c.exact(b'\xeb\x05')
        require(c.operand(b'\xb8') == name_va, 'qualified fallback spelling mismatch')
        setter()
        result.append(Binding(module, name, 'type', typ, root, layout.direct_object, 0, 'direct_setattr'))
        if last:
            c.exact(b'\x83\xc4\x0c\x5f\x5e\xc3')
            return result


def number(text):
    return int(text, 16) if text else 0


def typed(image, layout, target, types):
    require(image.word(target + 4, '.data') == layout.type_marker, f'type marker at {hex(target)}')
    name_va = image.word(target + 12, '.data')
    name = image.string(name_va)
    new = image.word(target + 0x9c, '.data')
    if new:
        image.section(new, 1, '.text')
    r = types.get(target)
    require(r is not None and r['type'] == name and number(r['name_va']) == name_va
            and number(r['tp_new']) == new, f'W1 type record at {hex(target)}')
    return name, new


def render(image, layout, exports, types):
    cells = [(s, image.word(s, '.rdata')) for s in range(layout.crt_start, layout.crt_end, 4)]
    actual = regular(image, layout, cells)
    for root in layout.direct_origins:
        require(not any(v == root for _, v in cells), 'direct-set origin unexpectedly in CRT table')
        actual.extend(direct(image, layout, root))
    evidence = Counter(actual)
    labels = bytearray(HEADER)
    for line, r in exports:
        b = Binding(r['module'], r['member'], r['kind'], number(r['target_va']), number(r['registration_va']),
                    number(r['registrar_va']), number(r['crt_slot_va']), r['name_source'])
        require(evidence[b] > 0, f'no exact PE registration tuple for exports:{line} {b.module}.{b.member}')
        evidence[b] -= 1
        new = 0
        if b.kind == 'type':
            t_name, new = typed(image, layout, b.target, types)
            require(t_name == r['tp_name'], f'exports:{line} exported type record spelling')
        # Non-type provider metadata may mention a type. Its return value is not
        # itself a proved type record, and arbitrary slots are not new labels.
        require(number(r['tp_new']) == new, f'exports:{line} tp_new does not match a type cell')
        pairs = [(b.kind, b.target)]
        if new:
            pairs.append(('tp_new', new))
        for role, target in sorted(pairs):
            labels.extend(f'exports\t{line}\t{b.module}\t{b.member}\t{role}\t{hex(target)}\t{hex(b.registration)}\n'.encode('ascii'))
    require(not any(evidence.values()), 'PE registration missing from TSV')
    return bytes(labels)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, default=Path('.'))
    parser.add_argument('--emit', type=Path, help='create NEW_PATH exclusively')
    parser.add_argument('--verify', type=Path, help='require exact existing canonical bytes')
    a = parser.parse_args()
    img = Image.from_pe(pinned(a.root, 'image'))
    witness_layout(img, LAYOUT, 0x694d97, {'method': (0x31, 0x6564c0), 'provider': (0x19, 0x657380),
                                         'type': (0x19, 0x6573e0)})
    exports = list(rows(pinned(a.root, 'exports')))
    records = list(rows(pinned(a.root, 'types')))
    types = {number(r['type_va']): r for _, r in records}
    require(len(types) == len(records), 'ambiguous type record VA')
    data = render(img, LAYOUT, exports, types)
    if a.verify:
        require(a.verify.read_bytes() == data, f'candidate labels differ: {a.verify}')
    if a.emit:
        with a.emit.open('xb') as f:
            f.write(data)
    count = data.count(b'\n') - 1
    print(f'{len(exports)} W1 records; {count} export labels; sha256 {hashlib.sha256(data).hexdigest()}')


if __name__ == '__main__':
    try:
        main()
    except (OSError, ValueError, struct.error, csv.Error) as exc:
        sys.exit(str(exc))
