"""Qualify `CALL [MSVCR80!ldiv]` sites whose own bytes prove an EAX/EDX result. Inert bytes and P-Code only.

A hidden-result ABI would push a third dword, return its address in EAX and leave EDX undefined. Every
accepted window instead pushes exactly (numerator, 127773), then reads EDX with no intervening definition
and scales EAX and EDX by 2836 and 16807: the Park-Miller/Schrage pair, so EAX is the quotient and EDX the
remainder. Only the two literal instruction windows below are admitted; anything else is refused.
"""
import csv
import hashlib
import io
from typing import NamedTuple

from import_flow import effect, overlaps, require

IMPORT = 'MSVCR80.dll!ldiv'
SLOT = 0x8a45f0
Q, A, R, M = 127773, 16807, 2836, 0x7fffffff
EAX, ECX, EDX, ESP, ESI, EDI = 0, 4, 8, 16, 24, 28


def _r(n):
    return ['register', n, 4]


def _c(n):
    return ['const', n, 4]


def _u(n, size=4):
    return ['unique', n, size]


def _f(n):
    return ['register', n, 1]


def _status(reg):
    return [['INT_SLESS', _f(519), [_r(reg), _c(0)]], ['INT_EQUAL', _f(518), [_r(reg), _c(0)]],
            ['INT_AND', _u(301056), [_r(reg), _c(255)]], ['POPCOUNT', _u(301312, 1), [_u(301056)]],
            ['INT_AND', _u(301568, 1), [_u(301312, 1), ['const', 1, 1]]],
            ['INT_EQUAL', _f(514), [_u(301568, 1), ['const', 0, 1]]]]


def _push(raw, tmp, source):
    return raw, 'PUSH', lambda pc, ram: [['COPY', _u(tmp), [source]], ['INT_SUB', _r(ESP), [_r(ESP), _c(4)]],
                                         ['STORE', None, [ram, _r(ESP), _u(tmp)]]]


def _pop(reg):
    return bytes((0x58 + reg // 4,)), 'POP', lambda pc, ram: [
        ['COPY', _u(541440), [_c(0)]], ['LOAD', _u(541440), [ram, _r(ESP)]],
        ['INT_ADD', _r(ESP), [_r(ESP), _c(4)]], ['COPY', _r(reg), [_u(541440)]]]


def _add(raw, reg, value):
    return raw, 'ADD', lambda pc, ram: [
        ['INT_CARRY', _f(512), [_r(reg), _c(value)]], ['INT_SCARRY', _f(523), [_r(reg), _c(value)]],
        ['INT_ADD', _r(reg), [_r(reg), _c(value)]], *_status(reg)]


def _scale(raw, reg, value):
    wide = _u(485888, 8)
    return raw, 'IMUL', lambda pc, ram: [
        ['INT_SEXT', _u(485120, 8), [_r(reg)]], ['INT_SEXT', _u(485376, 8), [_c(value)]],
        ['INT_MULT', wide, [_u(485120, 8), _u(485376, 8)]], ['SUBPIECE', _r(reg), [wide, _c(0)]],
        ['SUBPIECE', _u(486656), [wide, _c(4)]], ['INT_SEXT', _u(308992, 8), [_r(reg)]],
        ['INT_NOTEQUAL', _f(512), [_u(308992, 8), wide]], ['COPY', _f(523), [_f(512)]]]


def _jns(skip):
    return bytes((0x79, skip)), 'JNS', lambda pc, ram: [
        ['BOOL_NEGATE', _u(99072, 1), [_f(519)]], ['CBRANCH', None, [['ram', pc + 2 + skip, 4], _u(99072, 1)]]]


_DENOMINATOR = _push(b'\x68' + Q.to_bytes(4, 'little'), 544512, _c(Q))
_CALL = (b'\xff\x15' + SLOT.to_bytes(4, 'little'), 'CALL', lambda pc, ram: [
    ['COPY', _u(388864), [['ram', SLOT, 4]]], ['INT_SUB', _r(ESP), [_r(ESP), _c(4)]],
    ['STORE', None, [ram, _r(ESP), _c(pc + 6)]], ['CALLIND', None, [_u(388864)]]])
_QUOTIENT = _scale(b'\x69\xc0' + R.to_bytes(4, 'little'), EAX, R)
_REMAINDER = _scale(b'\x69\xd2' + A.to_bytes(4, 'little'), EDX, A)
_COMBINE = (b'\x2b\xd0', 'SUB', lambda pc, ram: [
    ['INT_LESS', _f(512), [_r(EDX), _r(EAX)]], ['INT_SBORROW', _f(523), [_r(EDX), _r(EAX)]],
    ['INT_SUB', _r(EDX), [_r(EDX), _r(EAX)]], *_status(EDX)])
_RESULT = (b'\x8b\xc2', 'MOV', lambda pc, ram: [['COPY', _r(EAX), [_r(EDX)]]])
_M = M.to_bytes(4, 'little')

# name -> (numerator register, dwords already owed by an earlier cdecl call, exact window)
FORMS = {
    'settled': (ECX, 0, (_DENOMINATOR, _push(b'\x51', 267520, _r(ECX)), _CALL, _REMAINDER, _QUOTIENT,
                         _add(b'\x83\xc4\x08', ESP, 8), _COMBINE, _jns(6), _add(b'\x81\xc2' + _M, EDX, M))),
    'carried': (EAX, 4, (_DENOMINATOR, _push(b'\x50', 267520, _r(EAX)), _CALL, _QUOTIENT, _REMAINDER,
                         _add(b'\x83\xc4\x18', ESP, 24), _pop(EDI), _COMBINE, _pop(ESI), _RESULT, _jns(5),
                         _add(b'\x05' + _M, EAX, M))),
}


class Site(NamedTuple):
    pc: int
    owner: int
    resume: int
    form: str
    numerator: str
    start: int            # first byte of the exact window
    window: bytes
    first_edx_read: int
    first_eax_read: int
    cleanup: int
    cleanup_bytes: int
    owed_call: int        # earlier cdecl call whose arguments share the cleanup, or 0
    ecx_closed: tuple     # sites that overwrite ECX, or leave by RET, before any read


def _window(owner, pc, form):
    """PCs of one contiguous exact window around the call, or Refuse."""
    _, _, steps = FORMS[form]
    at = pc - len(steps[0][0]) - len(steps[1][0])
    start, found = at, []
    for i, (raw, mnemonic, ir) in enumerate(steps):
        row = owner.rows.get(at)
        require(row is not None and row[1] == len(raw) and row[2] == mnemonic and owner.code[at] == raw,
                f'window-bytes:{form}:{i}')
        require(row[3] == ir(at, owner.ram), f'window-ir:{form}:{i}')
        if 0 < i <= 2:
            # Another way in before the call could change the pushed words. Later entries cannot change
            # what this call returns to, so they are reported by late_entries() instead of refused.
            require(at not in owner.roots and owner.preds[at] == {found[-1]}, f'window-entry:{form}:{i}')
        found.append(at)
        at += len(raw)
    return start, at, found


def _balanced(callee):
    """Every path of a small call-free body returns by C3 at its entry stack height."""
    height, todo = {}, [(callee.entry, 0)]
    while todo:
        pc, depth = todo.pop()
        if pc in height:
            require(height[pc] == depth, 'callee-height-join')
            continue
        height[pc] = depth
        _, _, form, ops = callee.rows[pc]
        if ops and ops[-1][0] == 'RETURN':
            require(callee.code[pc] == b'\xc3' and depth == 0, 'callee-return')
            continue
        require(None not in callee.graph[pc] and not any(o[0] in ('CALL', 'CALLIND', 'CALLOTHER') for o in ops),
                'callee-control')
        writes = [o for o in ops if overlaps(o[1], ESP)]
        if writes:
            require(form in ('PUSH', 'POP') and writes ==
                    [['INT_SUB' if form == 'PUSH' else 'INT_ADD', _r(ESP), [_r(ESP), _c(4)]]], 'callee-stack')
            depth += 4 if form == 'PUSH' else -4
            require(depth >= 0, 'callee-stack')
        todo.extend((n, depth) for n in callee.graph[pc])
    require(callee.roots == {callee.entry}, 'callee-entry')


def _owed(owner, start, count, callee_at):
    """The direct call just before the window left exactly `count` caller-cleaned dwords."""
    pc = start - 5
    row, raw = owner.rows.get(pc), owner.code.get(pc)
    require(row is not None and row[1] == 5 and row[2] == 'CALL' and raw[0] == 0xe8
            and start not in owner.roots and owner.preds[start] == {pc}, 'owed-call')
    target = start + int.from_bytes(raw[1:], 'little', signed=True) & 0xffffffff
    require(row[3] == [['INT_SUB', _r(ESP), [_r(ESP), _c(4)]], ['STORE', None, [owner.ram, _r(ESP), _c(start)]],
                       ['CALL', None, [['ram', target, 4]]]], 'owed-call-ir')
    require(callee_at is not None, 'owed-callee')
    owner.arguments(pc, count)
    _balanced(callee_at(target))
    return pc


def _volatile(owner, start, reg):
    """Prove a caller-saved register is dead after the call; its old value must not be relied on."""
    seen, todo, closed = set(), [start], []
    while todo:
        pc = todo.pop()
        if pc in seen:
            continue
        seen.add(pc)
        ops = owner.rows[pc][3]
        kind = effect(ops, reg)
        require(kind in ('kill', 'none'), f'volatile-{kind}:{pc:#x}')
        if kind == 'kill':
            closed.append(pc)
        elif ops and ops[-1][0] == 'RETURN':
            closed.append(pc)
        else:
            require(None not in owner.graph[pc] and not any(o[0] in ('CALL', 'CALLIND', 'CALLOTHER') for o in ops),
                    f'volatile-escape:{pc:#x}')
            todo.extend(owner.graph[pc])
    return tuple(sorted(closed))


def late_entries(owner, site):
    """Possible extra entries after the call but inside the window. Evidence only."""
    return sorted(pc for pc in owner.roots if site.pc < pc < site.start + len(site.window))


def match(owner, pc, callee_at=None):
    """Site for one call in an import_flow.Owner, or Refuse. `callee_at(va)` supplies a direct callee's Owner."""
    require(owner.slots.get(SLOT) == IMPORT, 'import-binding')
    row = owner.rows.get(pc)
    require(row is not None and owner.code[pc] == _CALL[0], 'not-ldiv-call')
    # The first post-call instruction separates the forms; it never selects by address.
    form = 'settled' if owner.code.get(pc + 6) == _REMAINDER[0] else 'carried'
    reg, owed, _ = FORMS[form]
    start, end, found = _window(owner, pc, form)
    call = _owed(owner, start, owed, callee_at) if owed else 0
    first = {r: next(p for p in found[3:] if effect(owner.rows[p][3], r) != 'none') for r in (EAX, EDX)}
    require(all(effect(owner.rows[p][3], r) == 'read' for r, p in first.items()), 'result-not-read')
    return Site(pc, owner.entry, pc + 6, form, {EAX: 'EAX', ECX: 'ECX'}[reg], start,
                b''.join(owner.code[p] for p in found), first[EDX], first[EAX], found[5],
                owner.code[found[5]][2], call, _volatile(owner, pc + 6, ECX))


SITES_SHA = 'a758ee3380bc8f25b7a3cfe99ddc8dd75daaf5df17ef274d06f2d65b89c769d5'
SITE_COUNT = 167


def approved(raw, image, layout, imports):
    """{call pc: owner} from the pinned table, rechecked against image bytes and the caller's owner table.

    `image` is the pinned client indexed by VA - 0x400000. Works with the W6/W12 and W13 `generate.Layout`.
    """
    require(hashlib.sha256(raw).hexdigest() == SITES_SHA, 'unreviewed-ldiv-sites')
    require([s for s, name in imports.items() if name == IMPORT] == [SLOT], 'import-binding')
    windows = {name: b''.join(step[0] for step in steps) for name, (_, _, steps) in FORMS.items()}
    result = {}
    for row in csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t'):
        pc, owner, start, resume = (int(row[k], 16) for k in ('va', 'owner', 'window_va', 'resume'))
        window = windows[row['form']]
        require(row['status'] == 'qualified' and pc not in result and pc + 6 == resume and start + 6 == pc
                and bytes.fromhex(row['window_bytes']) == window
                and image[start - 0x400000:start - 0x400000 + len(window)] == window, 'ldiv-site-bytes')
        require(owner in layout.rows and owner not in layout.thunks
                and all(layout.owner(va) == owner for va in range(start, start + len(window))), 'ldiv-site-owner')
        result[pc] = owner
    require(len(result) == SITE_COUNT, 'ldiv-site-count')
    return result


def service(row, owner, sites, ram):
    """Service name for one listing row, None if it is not an approved site, Refuse if an approved row differs."""
    pc, size, form, ops = row
    if sites.get(pc) != owner:
        return None
    require(size == 6 and form == 'CALL' and ops == _CALL[2](pc, ram), 'ldiv-site-ir')
    return 'long_divide'
