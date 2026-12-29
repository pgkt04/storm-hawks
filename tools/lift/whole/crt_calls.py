"""Sealed literal CRT reservations. Only selected CALL PCs, never an IAT-wide service."""
import json
from hashlib import sha256

from emit import BASE, ESP, FOUR, RAM, TEXT, require
import typed_windows

HEADER = 'pc\towner\tresume\tslot\tservice\tpush\tsize\talignment\tcleanup'
PROVIDERS = {
    'c_allocate': (0x8a45bc, 'MSVCR80.dll!malloc', ''),
    'aligned_allocate': (0x8a4624, 'MSVCR80.dll!_aligned_malloc', '0x10'),
}
INDEX = 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db'
EAX = ['register', 0, 4]
SUB = ['INT_SUB', ESP, [ESP, FOUR]]


def _line(row):
    return (json.dumps(row, separators=(',', ':')) + '\n').encode('ascii')


def _push(pc, width, size):
    tmp = ['unique', 543488 if width == 2 else 544512, 4]
    return [pc, width, 'PUSH', [['COPY', tmp, [['const', size, 4]]], SUB, ['STORE', None, [RAM, ESP, tmp]]]]


def _call(pc, slot):
    tmp = ['unique', 388864, 4]
    return [pc, 6, 'CALL', [['COPY', tmp, [['ram', slot, 4]]], SUB,
                            ['STORE', None, [RAM, ESP, ['const', pc+6, 4]]], ['CALLIND', None, [tmp]]]]


def _flags(value):
    byte, count, bit = ['unique', 301056, 4], ['unique', 301312, 1], ['unique', 301568, 1]
    return [['INT_SLESS', ['register', 519, 1], [value, ['const', 0, 4]]],
            ['INT_EQUAL', ['register', 518, 1], [value, ['const', 0, 4]]],
            ['INT_AND', byte, [value, ['const', 255, 4]]], ['POPCOUNT', count, [byte]],
            ['INT_AND', bit, [count, ['const', 1, 1]]], ['INT_EQUAL', ['register', 514, 1], [bit, ['const', 0, 1]]]]


def _arith(pc, form, left, right, result):
    carry, overflow = ['register', 512, 1], ['register', 523, 1]
    if form == 'TEST':
        ops = [['COPY', flag, [['const', 0, 1]]] for flag in (carry, overflow)]
        ops.append(['INT_AND', result, [left, right]])
    else:
        add = form == 'ADD'
        ops = [] if add else [['COPY', right, [['register', 12, 4]]]]
        ops.extend([['INT_CARRY' if add else 'INT_LESS', carry, [left, right]],
                    ['INT_SCARRY' if add else 'INT_SBORROW', overflow, [left, right]],
                    ['INT_ADD' if add else 'INT_SUB', result, [left, right]]])
    return [pc, 3 if form == 'ADD' else 2, form, ops + _flags(result)]


def _consumer(pc, code, aligned):
    if code[:2] == b'\x85\xc0':
        return _arith(pc, 'TEST', EAX, EAX, ['unique', 673280, 4])
    if code[:2] == b'\x3b\xc3':
        return _arith(pc, 'CMP', EAX, ['unique', 404736, 4], ['unique', 405248, 4])
    if aligned and code[:3] == b'\x89\x44\x24' and len(code) == 4 and 0 < code[3] < 128:
        addr, args, length = ['unique', 30208, 4], [['const', code[3], 4], ESP], 4
    else:
        require(code[:3] == (b'\x89\x45\xd4' if aligned else b'\x89\x46\x0c'), 'CRT result')
        reg, disp = (20, 0xffffffd4) if aligned else (24, 12)
        addr, args, length = ['unique', 26112, 4], [['register', reg, 4], ['const', disp, 4]], 3
    value = ['unique', 41728, 4]
    return [pc, length, 'MOV', [['INT_ADD', addr, args], ['COPY', value, [EAX]], ['STORE', None, [RAM, addr, value]]]]


def collect(export, image, layout, imports, denied, raw, expected):
    """The caller supplies the separately pinned approval, PE-derived imports and sealed owner map."""
    require(sha256(raw).hexdigest() == expected, 'unreviewed CRT reservations')
    header, *lines, tail = raw.decode('ascii').split('\n')
    require(header == HEADER and lines and not tail, 'CRT reservation ledger')
    index = (export / 'indexed/index.json').read_bytes()
    require(sha256(index).hexdigest() == INDEX, 'CRT band index')
    bands = json.loads(index)['bands']
    sites, windows = {}, []
    previous = 0
    for line in lines:
        fields = line.split('\t')
        require(len(fields) == 9 and fields[4] in PROVIDERS, 'CRT reservation row')
        pc, owner, push, size = (int(fields[i], 16) for i in (0, 1, 5, 6))
        service = fields[4]
        slot, symbol, align = PROVIDERS[service]
        resume, use, width = pc+6, pc+9, pc-push
        require(fields == [hex(pc), hex(owner), hex(resume), hex(slot), service, hex(push), hex(size), align,
                           hex(resume)] and imports.get(slot) == symbol and previous < pc, 'CRT reservation identity')
        first, amount = (push-2, 8) if align else (push, 4)
        require(TEXT[0] <= first and use < TEXT[1] and width in (2, 5) and 0 < size <= 16 << 20 and
                (width == 5 or size <= 127), 'CRT literal')
        literal = (b'\x6a' if width == 2 else b'\x68') + size.to_bytes(width-1, 'little')
        code = (b'\x6a\x10' if align else b'') + literal + b'\xff\x15' + slot.to_bytes(4, 'little')
        require(image[first-BASE:use-BASE] == code + bytes((0x83, 0xc4, amount)), 'CRT reservation bytes')
        result = _consumer(use, image[use-BASE:use-BASE+4], bool(align))
        end = use + result[1]
        require(owner and owner not in layout.thunks and not first < owner < end and end <= TEXT[1] and
                all(layout.owner(v) == owner and v not in denied for v in range(first, end)), 'CRT reservation window')
        rows = [_push(first, 2, 16)] if align else []
        rows.extend((_push(push, width, size), _call(pc, slot), _arith(resume, 'ADD', ESP, ['const', amount, 4], ESP), result))
        widths = b'\x08' * (len(rows)-2) + (b'\x04' if result[2] == 'MOV' else b'')
        graph = sha256(b''.join(map(_line, rows))).hexdigest()
        windows.append((first, use, len(rows), graph, widths, bands[f'0x{first & ~65535:08x}']))
        sites[pc] = owner, slot, service
        previous = pc
    typed_windows.verify(export, windows)
    return sites


def match(approved, row, owner, image, layout, widths):
    if not isinstance(row, (list, tuple)) or len(row) != 4 or type(row[0]) is not int:
        return None
    pc = row[0]
    if pc not in approved or type(widths) is not bytes or widths != b'\x08':
        return None
    entry, slot, service = approved[pc]
    if (service not in PROVIDERS or PROVIDERS[service][0] != slot or not owner or entry != owner or
            owner in layout.thunks or layout.owner(pc) != owner or layout.owner(pc+6) != owner or
            image[pc-BASE:pc-BASE+6] != b'\xff\x15' + slot.to_bytes(4, 'little')):
        return None
    return service if _line(row) == _line(_call(pc, slot)) else None
