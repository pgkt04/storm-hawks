"""Catalogue Python 2.5 print statements from inert .pyc data. Never imports, unmarshals or runs it.

usage: python -I -B print_formats.py CLIENT_DIR OUT.json
CLIENT_DIR is <checkout>/Storm Hawks Sky Race/dev/res/entities/client. .py files beside a .pyc are
compared by literal text only, so stale source is visible.
"""
import hashlib
import json
import re
import struct
import sys
from pathlib import Path

CODE_FIELDS = ('code', 'consts', 'names', 'varnames', 'freevars', 'cellvars', 'filename', 'name')


class Reader:
    """Bounded marshal v2 reader producing plain data."""

    def __init__(self, data):
        self.data, self.at, self.interned = data, 0, []

    def take(self, size):
        if size < 0 or self.at + size > len(self.data):
            raise ValueError(f'bad length {size} at {self.at}')
        self.at += size
        return self.data[self.at - size:self.at]

    def i32(self):
        return struct.unpack('<i', self.take(4))[0]

    def obj(self, depth=0):
        if depth > 60:
            raise ValueError('nesting')
        kind = self.take(1)
        if kind in b'NTF.':
            return {b'N': None, b'T': True, b'F': False, b'.': ...}[kind]
        if kind == b'i':
            return self.i32()
        if kind == b'I':
            return struct.unpack('<q', self.take(8))[0]
        if kind == b'g':
            return struct.unpack('<d', self.take(8))[0]
        if kind == b'f':
            return float(self.take(self.take(1)[0]))
        if kind == b'l':
            size = self.i32()
            digits = struct.unpack(f'<{abs(size)}H', self.take(2 * abs(size)))
            value = sum(digit << 15 * i for i, digit in enumerate(digits))
            return -value if size < 0 else value
        if kind in b'stu':
            text = self.take(self.i32())
            if kind == b't':
                self.interned.append(text)
            return text
        if kind == b'R':
            return self.interned[self.i32()]
        if kind == b'(':
            size = self.i32()
            if not 0 <= size <= len(self.data) - self.at:
                raise ValueError('tuple length')
            return tuple([self.obj(depth + 1) for _ in range(size)])
        if kind == b'c':
            self.take(16)
            code = {field: self.obj(depth + 1) for field in CODE_FIELDS}
            code['line'], code['lnotab'] = self.i32(), self.obj(depth + 1)
            return code
        raise ValueError(f'unsupported type {kind!r}')


def scopes(code, prefix=''):
    name = code['name'].decode('latin-1')
    path = f'{prefix}.{name}' if prefix else name
    yield path, code
    for item in code['consts']:
        if isinstance(item, dict):
            yield from scopes(item, '' if name == '<module>' else path)


def prints(code):
    """Yield (offset, line, string constants loaded for the statement, item count)."""
    raw, at, extended = code['code'], 0, 0
    lines, address, line = [], 0, code['line']
    for step in range(0, len(code['lnotab']), 2):
        address += code['lnotab'][step]
        line += code['lnotab'][step + 1]
        lines.append((address, line))
    pending, items = [], 0
    while at < len(raw):
        op, here, arg = raw[at], at, None
        at += 1
        if op >= 90:
            arg = raw[at] | raw[at + 1] << 8 | extended
            at += 2
        extended = arg << 16 if op == 143 else 0
        if op == 100 and isinstance(code['consts'][arg], bytes):  # LOAD_CONST
            pending.append(code['consts'][arg].decode('latin-1'))
        elif op in (71, 73):  # PRINT_ITEM, PRINT_ITEM_TO
            items += 1
        elif op in (72, 74):  # PRINT_NEWLINE, PRINT_NEWLINE_TO
            number = next((n for a, n in reversed(lines) if a <= here), code['line'])
            yield here, number, pending, items
            pending, items = [], 0
        elif not items and op in (1, 90, 95, 97, 125, 83):  # POP_TOP, STORE_*, RETURN_VALUE
            pending = []


def catalogue(root):
    modules, rows = [], []
    for path in sorted(root.rglob('*.pyc')):
        data = path.read_bytes()
        if data[:4] != b'\xb3\xf2\r\n':
            raise ValueError(f'not Python 2.5: {path.name}')
        rel = path.relative_to(root).with_suffix('').as_posix()
        reader = Reader(data[8:])
        top = reader.obj()
        if reader.at != len(reader.data):
            raise ValueError(f'trailing bytes: {rel}')
        source = path.with_suffix('.py')
        text = source.read_text('latin-1') if source.is_file() else None
        found = 0
        for scope, code in scopes(top):
            for offset, line, literals, items in prints(code):
                found += 1
                first = literals[0] if literals else ''
                row = {'module': rel, 'scope': scope, 'line': line, 'bytecode_offset': offset, 'items': items,
                       'literals': literals}
                if text is not None and first:
                    # Compare the raw source spelling, allowing either quote style.
                    row['literal_in_source'] = first.replace('\n', '\\n') in re.sub(r"\\(['\"])", r'\1', text)
                rows.append(row)
        modules.append({'module': rel, 'sha256': hashlib.sha256(data).hexdigest(), 'prints': found,
                        'has_source': text is not None})
    return {'method': 'bounded marshal read; literals loaded before each PRINT_NEWLINE; no execution',
            'modules': modules, 'prints': rows}


if __name__ == '__main__':
    result = catalogue(Path(sys.argv[1]))
    Path(sys.argv[2]).write_text(json.dumps(result, indent=1), encoding='utf-8', newline='\n')
    print(json.dumps({'modules': len(result['modules']), 'prints': len(result['prints']),
                      'literal_missing_from_source': [f"{r['module']}:{r['line']} {r['literals'][0]!r}"
                                                      for r in result['prints'] if r.get('literal_in_source') is False]}))
