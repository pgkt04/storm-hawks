"""Two purpose-specific direct-import proofs. Raw slot occurrences, register loads,
full-path queries and the audit report never select a service. The caller must
also enforce the offline gates and the corresponding runtime frame checks.
"""
from collections import ChainMap
from dataclasses import dataclass
import hashlib
import json


# W6 whole-owner extents (half-open) and SHA256 of compact JSON of gather's rows.
# Include *both* explicit callers of the path owner and the one of the env owner:
# an unchanged FF 15 with an altered caller, branch, definition or use is not proof.
BODIES = {
    0x403570: ([(0x403570, 0x4038db)], '2fa2405265b6c82ff04b64e66328a8740b848e9e411349fa18544760ef222e72'),
    0x403f70: ([(0x403f70, 0x40418a)], '5599df3b831ba578971db2db8d65b4c29598c01b48b581f68cb4c67d609846f3'),
    0x404190: ([(0x404190, 0x4044e9), (0x4044f0, 0x4046c4)],
               '57856941fc86f74f20b9477b6dad4e511f33e0f62e0315c606edeef4efc3f8a7'),
    0x4046d0: ([(0x4046d0, 0x40472a), (0x404730, 0x4048bd)],
               'a58875a82a35aae9916850110c00c21e3af15ac7ecaa6cb4d3cad102460b8759'),
    0x404e00: ([(0x404e00, 0x404f3c)], '7c8b5456a475da49c073b06768a358decda30fe50edf5f552cb306212d8df69c'),
}
BASE = 0x400000
NAME = 0x8a6cb4
_STRING = '?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@'
SYMBOL = {
    0x8a4838: 'SHLWAPI.dll!PathCanonicalizeA',
    0x8a4100: 'KERNEL32.dll!GetFullPathNameA',
    0x8a4354: 'MSVCP80.dll!?c_str@' + _STRING + 'QBEPBDXZ',
    0x8a43e0: 'MSVCP80.dll!??4' + _STRING + 'QAEAAV01@PBD@Z',
    0x8a4334: 'MSVCP80.dll!??0' + _STRING + 'QAE@PBD@Z',
    0x8a4688: 'MSVCR80.dll!getenv',
    0x8a4668: 'MSVCR80.dll!_putenv',
}


@dataclass(frozen=True)
class Use:
    owner: int
    pc: int
    slot: int
    service: str
    callers: tuple  # (owner, E8 site) pairs, not arbitrary destinations
    other_imports: tuple


PATH = Use(0x403570, 0x403739, 0x8a4838, 'canonicalize_path',
           ((0x403f70, 0x404085), (0x404e00, 0x404e56)), (0x8a4354, 0x8a43e0, 0x8a4100))
ENV = Use(0x404190, 0x404204, 0x8a4688, 'resource_environment', ((0x4046d0, 0x404880),),
          (0x8a4334, 0x8a4668))
USES = {use.pc: use for use in (PATH, ENV)}


@dataclass(frozen=True, slots=True, eq=False, repr=False)
class _Checked:
    image: bytes
    pcs: frozenset


_SP = ['register', 16, 4]
_RAM = ['space', 'ram', 0]
_ZF = ['register', 518, 1]
_EAX, _ECX, _EDX, _EBP, _ESI = (['register', r, 4] for r in (0, 4, 8, 20, 24))


def _const(n):
    return ['const', n, 4]


def _save(value):
    return [['INT_SUB', _SP, [_SP, _const(4)]], ['STORE', None, [_RAM, _SP, value]]]


def _call(image, row, pc, slot):
    # integer.gather yields lists; Compiler.add hands instruction() a tuple.
    if len(row) != 4 or row[0] != pc or row[1] != 6 or row[2] != 'CALL':
        return False
    tmp = ['unique', 0x5ef00, 4]
    return (image[pc-BASE:pc-BASE+6] == b'\xff\x15' + slot.to_bytes(4, 'little') and
            row[3] == [['COPY', tmp, [['ram', slot, 4]]], *_save(_const(pc + 6)), ['CALLIND', None, [tmp]]])


def _edge(image, rows, pc, target):
    resume = pc + 5
    return (resume in rows and image[pc-BASE:resume-BASE] == b'\xe8' + (target-resume).to_bytes(4, 'little', signed=True)
            and rows.get(pc) == [pc, 5, 'CALL', [*_save(_const(resume)), ['CALL', None, [['ram', target, 4]]]]])


def _push(row, value):
    literal = value[0] == 'const'
    tmp = ['unique', 0x84f00 if literal else 0x41500, 4]
    return row[1:] == [5 if literal else 1, 'PUSH', [['COPY', tmp, [value]], *_save(tmp)]]


def _lea(row, reg, displacement):
    tmp = ['unique', 0x7600, 4]
    return row[1:] == [4, 'LEA', [['INT_ADD', tmp, [_const(displacement), _SP]], ['COPY', reg, [tmp]]]]


def _mov(row, dst, src):
    return row[1:] == [2, 'MOV', [['COPY', dst, [src]]]]


def _cleanup(row, amount):
    return row[1:3] == [3, 'ADD'] and row[3][2:3] == [['INT_ADD', _SP, [_SP, _const(amount)]]]


def _zero_branch(row, target):
    return row[2:] == ['JZ', [['CBRANCH', None, [['ram', target, 4], _ZF]]]]


def _path_flow(r, image):
    # Both arms use the same fixed local at S+6c, S after stdcall cleanup.
    # At either LEA the preceding PUSH moved SP down by 4. The other arm's
    # explicit 260 and the cookie at S+170 bound the destination. No grant
    # follows for its non-null LPSTR* output or CWD/drive resolution.
    local = 0x170 - 260
    if not (_lea(r[0x40379f], _ECX, 0x14) and _push(r[0x4037a3], _ECX) and
            _lea(r[0x4037a4], _EDX, local + 4) and _push(r[0x4037a8], _EDX) and
            _push(r[0x4037a9], _const(260)) and _lea(r[0x403734], _ECX, local + 4) and
            _push(r[0x403738], _ECX)):
        return False
    for pc, slot, source, skip, dest in ((PATH.pc, PATH.slot, 0x40372d, 0x4037fe, _EDX),
                                         (0x4037b7, 0x8a4100, 0x4037b0, 0x4037ce, _EAX)):
        if not (_mov(r[source-2], _ECX, _ESI) and _call(image, r[source], source, 0x8a4354)
                and _push(r[source+6], _EAX) and _call(image, r[pc], pc, slot)):
            return False
        test, branch = r[pc+6], r[pc+8]
        use = branch[0] + branch[1]
        tmp = ['unique', 0xa4600, 4]
        if not (test[1:3] == [2, 'TEST'] and test[3][2] == ['INT_AND', tmp, [_EAX, _EAX]] and
                test[3][4] == ['INT_EQUAL', _ZF, [tmp, _const(0)]] and _zero_branch(branch, skip)
                and _lea(r[use], dest, local) and _push(r[use+4], dest)
                and _mov(r[use+5], _ECX, _ESI) and _call(image, r[use+7], use+7, 0x8a43e0)):
            return False
    # The first pointer argument of the path owner names caller-local storage.
    # The first LEA precedes one more push + CALL; the second, two pushes + CALL.
    return (_lea(r[0x404078], _EDX, 0x50 - 8) and _push(r[0x40407c], _EDX) and _cleanup(r[0x40408a], 12)
            and _lea(r[0x404e48], _ECX, 0x3c - 12) and _push(r[0x404e4d], _ECX) and _cleanup(r[0x404e5b], 12))


def _env_flow(r, image):
    # EBP was zeroed before both entries into the PUSH. On null the branch
    # skips the non-null string constructor and resource-path parse completely.
    name = b'BW_RES_PATH\0'
    compare = r[0x40420f][3]
    rhs, diff = ['unique', 0x62d00, 4], ['unique', 0x62f00, 4]
    return (image[NAME-BASE:NAME-BASE+len(name)] == name and
            _call(image, r[0x404827], 0x404827, 0x8a4668) and  # separate unsupported mutator
            r[0x4041d4][3][2] == ['INT_XOR', _EBP, [_EBP, _EBP]] and
            _push(r[ENV.pc-5], _const(NAME)) and _call(image, r[ENV.pc], ENV.pc, ENV.slot) and
            _mov(r[ENV.pc+6], _ESI, _EAX) and _cleanup(r[ENV.pc+8], 4) and
            compare[0] == ['COPY', rhs, [_EBP]] and compare[3] == ['INT_SUB', diff, [_ESI, rhs]] and
            compare[5] == ['INT_EQUAL', _ZF, [diff, _const(0)]] and _zero_branch(r[0x404211], 0x40428e) and
            _push(r[0x40422f], _ESI) and _call(image, r[0x40423f], 0x40423f, 0x8a4334))


def _body_ok(owner, rows):
    return hashlib.sha256(json.dumps(rows, separators=(',', ':')).encode('ascii')).hexdigest() == BODIES[owner][1]


def _eligible(use, image, bodies, imports):
    # bodies contains only layout-, policy- and whole-IR-checked owners.
    if not use.callers or any(imports.get(s) != SYMBOL[s] for s in (use.slot, *use.other_imports)):
        return False
    if use.owner not in bodies or any(parent not in bodies or not _edge(image, bodies[parent], pc, use.owner)
                                      for parent, pc in use.callers):
        return False
    rows = ChainMap(bodies[use.owner], *(bodies[parent] for parent, _ in use.callers))
    return _path_flow(rows, image) if use == PATH else use == ENV and _env_flow(rows, image)


def collect(export, image, layout, imports, denied):
    """Run once after whole.generate checks its immutable image and layout inputs."""
    import emit as integer
    if type(image) is not bytes or hashlib.sha256(image).hexdigest() != integer.IMAGE:
        return _Checked(image, frozenset())
    ranges = {}
    for owner, (spans, _) in BODIES.items():
        if (owner in layout.rows and owner not in layout.thunks and integer.bounds(layout.rows[owner]) == spans
                and all(layout.owner(pc) == owner and pc not in denied for a, b in spans for pc in range(a, b))):
            ranges[owner] = spans
    bodies = {owner: {row[0]: row for row in rows}
              for owner, rows in integer.gather(export / 'indexed', ranges) if _body_ok(owner, rows)}
    return _Checked(image, frozenset(u.pc for u in USES.values() if _eligible(u, image, bodies, imports)))


def match(checked, row, owner, image):
    """Inside the ordinary direct-import branch only, never a general IAT rule."""
    use = USES.get(row[0]) if row else None
    if (use and owner == use.owner and isinstance(checked, _Checked) and image is checked.image
            and use.pc in checked.pcs and _call(image, row, use.pc, use.slot)):
        return use.service
    return None
