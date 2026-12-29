"""Recognition of reviewed, guest-only module-path uses. No generic IAT permission.

Input to collect is the same pinned PE, export, Layout, PE import map and denial map
as whole.generate.emit. The JSON audit report is NOT an input. This matcher does
not supply a path, implement a constructor or grant a subsequent service.
"""
from dataclasses import dataclass
import hashlib
import json

import emit as integer


@dataclass(frozen=True)
class PathUse:
    owner: int
    end: int                  # half-open whole owner, not just the CALL bytes
    first: int                # start of argument-provenance slice
    before: int               # previous thiscall; preserves EBX and pops one DWORD
    call: int
    resume: int
    consume: int              # same-buffer std::string(const char*) thiscall
    slot: int
    ctor: int
    capacity: int
    out_from_sp: int          # both offsets relative to ESP immediately before CALL
    object_from_sp: int
    bytes_hash: str
    rows_hash: str


FILENAME = 'KERNEL32.dll!GetModuleFileNameA'
STRING_CTOR = 'MSVCP80.dll!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z'
USES = (PathUse(
    0x403420, 0x40356b, 0x403461, 0x403479, 0x40349a, 0x4034a0, 0x4034a9,
    0x8a4104, 0x8a4334, 260, 0x70, 0x54,
    'f6bda1e11e8053d2596589066d1a004c9419f6ac642663bbd49196be9ac89181',
    '058e92420d7e73b6681b7b838bbb287c45a380358e3a4fa3216751f1cdce853c',
),)
BY_PC = {use.call: use for use in USES}


@dataclass(frozen=True, slots=True, eq=False, repr=False)
class _Checked:
    image: bytes
    pcs: frozenset


def _digest(data):
    return hashlib.sha256(data).hexdigest()


def _call(image, row, slot):
    """One six-byte FF /2 absolute-memory CALL and its complete four-op x86-32 IR."""
    pc, width, form, ops = row
    if form != 'CALL' or width != 6 or len(ops) != 4:
        return False
    offset = pc - integer.BASE
    if offset < 0 or image[offset:offset+6] != b'\xff\x15' + slot.to_bytes(4, 'little'):
        return False
    tmp = ops[0][1]
    return (tmp and tmp[0] == 'unique' and tmp[2] == 4 and ops == [
        ['COPY', tmp, [['ram', slot, 4]]],
        ['INT_SUB', integer.ESP, [integer.ESP, integer.FOUR]],
        ['STORE', None, [integer.RAM, integer.ESP, ['const', pc + width, 4]]],
        ['CALLIND', None, [tmp]]])


class _NoProof(Exception):
    pass


def _need(condition):
    if not condition:
        raise _NoProof


def _stack_use(use, rows, image):
    """Straight-line static provenance, not an instruction executor. The only
    values retained are constants and offsets from the initial ESP. Exact owner
    bytes/IR are bound separately below, including flags and surrounding CFG.
    All aliasable stores in the slice must be aligned DWORDs to known stack slots.
    """
    regs = {16: ('sp', 0)}
    slots = {}
    seen = []
    output = None
    object_at = None
    for row in rows:
        pc, _, form, ops = row
        if not use.first <= pc <= use.consume:
            continue
        if form == 'CALL':
            _need(regs[16] is not None and regs[16][0] == 'sp')
            sp = regs[16][1]
            if pc == use.before:
                _need(_call(image, row, use.ctor))
                cleanup = 4
            elif pc == use.call:
                _need(_call(image, row, use.slot) and pc + row[1] == use.resume)
                output = ('sp', sp + use.out_from_sp)
                object_at = ('sp', sp + use.object_from_sp)
                _need(slots.get(sp) == ('c', 0) and slots.get(sp + 4) == output
                      and slots.get(sp + 8) == ('c', use.capacity))
                # No earlier store in the slice or argument/return word is within the buffer.
                _need(output[1] >= sp + 12 and all(
                    pos + 4 <= output[1] or pos >= output[1] + use.capacity for pos in slots))
                cleanup = 12
            elif pc == use.consume:
                _need(_call(image, row, use.ctor) and output is not None
                      and slots.get(sp) == output and regs.get(4) == object_at)
                return seen == [use.before, use.call]
            else:
                return False
            # Model only ABI, never callee execution. Volatile regs become unknown.
            for r in (0, 4, 8):
                regs.pop(r, None)
            regs[16] = ('sp', sp + cleanup)
            seen.append(pc)
            continue
        if form == 'XOR':
            _need(pc == use.first)
            defs = [(op, out, args) for op, out, args in ops
                    if out and out[0] == 'register' and out[1] < 32]
            _need(len(defs) == 1)
            op, reg, args = defs[0]
            _need(op == 'INT_XOR' and reg[2] == 4 and args == [reg, reg])
            regs[reg[1]] = ('c', 0)
            continue
        _need(form in ('PUSH', 'LEA', 'MOV'))
        temps = {}

        def value(node):
            space, off, width = node
            _need(width == 4)
            if space == 'const':
                return ('c', off)
            if space == 'register':
                return regs.get(off)
            _need(space == 'unique' and off in temps)
            return temps[off]

        for op, out, args in ops:
            if op == 'STORE':
                _need(out is None and len(args) == 3 and args[0] == integer.RAM)
                address = value(args[1])
                _need(address and address[0] == 'sp' and address[1] % 4 == 0)
                slots[address[1]] = value(args[2])
                continue
            if op == 'COPY' and len(args) == 1:
                result = value(args[0])
            elif op in ('INT_ADD', 'INT_SUB') and len(args) == 2:
                a, b = (value(node) for node in args)
                if op == 'INT_ADD' and a and a[0] == 'c':
                    a, b = b, a
                _need(a and a[0] == 'sp' and b and b[0] == 'c' and 0 <= b[1] < 0x80000000)
                result = ('sp', a[1] + (b[1] if op == 'INT_ADD' else -b[1]))
            else:
                return False
            _need(out and out[2] == 4 and out[0] in ('unique', 'register'))
            (regs if out[0] == 'register' else temps)[out[1]] = result
    return False


def _layout_matches(use, layout, imports, denied):
    row = layout.rows.get(use.owner)
    return (row is not None and use.owner not in layout.thunks
            and integer.bounds(row) == [(use.owner, use.end)]
            and all(layout.owner(pc) == use.owner for pc in range(use.owner, use.end))
            and not any(use.first <= pc < use.consume + 6 for pc in denied)
            and imports.get(use.slot) == FILENAME and imports.get(use.ctor) == STRING_CTOR)


def _proof(use, image, rows):
    # Pinned whole-owner IR binds boundaries, every path/definition and consumers
    # after the immediate use. It also precludes branch entries into the slice in
    # this owner; existing generator rules reject transfers to other owners' interiors.
    raw = memoryview(image)[use.owner-integer.BASE:use.end-integer.BASE]
    if (_digest(raw) != use.bytes_hash or
            _digest(json.dumps(rows, separators=(',', ':')).encode('ascii')) != use.rows_hash):
        return False
    try:
        return _stack_use(use, rows, image)
    except _NoProof:
        return False


def collect(export, image, layout, imports, denied):
    """Prepare once; ambiguity or missing evidence is not a capability."""
    if not isinstance(image, bytes):
        raise TypeError('module flow requires the immutable pinned PE bytes')
    eligible = [use for use in USES if _layout_matches(use, layout, imports, denied)]
    # The use classification includes downstream helpers, PE imports and other
    # callers outside this owner. Never issue a receipt for a different image
    # just because the short call/consumer slice still agrees.
    if not eligible or _digest(image) != integer.IMAGE:
        return _Checked(image, frozenset())
    ranges = {u.owner: [(u.owner, u.end)] for u in eligible}
    proofs = set()
    for owner, rows in integer.gather(export / 'indexed', ranges):
        proofs.update(u.call for u in eligible if u.owner == owner and _proof(u, image, rows))
    return _Checked(image, frozenset(proofs))


def match(checked, row, owner, image):
    """Only for the real emitted instruction, *after* normal offline-policy checks."""
    use = BY_PC.get(row[0])
    return bool(use and isinstance(checked, _Checked) and image is checked.image
                and row[0] in checked.pcs and owner == use.owner
                and row[0] + row[1] == use.resume and _call(image, row, use.slot))
