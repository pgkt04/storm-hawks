"""Recognize checked anonymous CreateMutexA *call sites*, not providers or entries.

The generator supplies its reviewed PE import map, owner layout, checkpoint set
and independent approval digest. Selection is an intersection, never discovery
from a caller-supplied TSV. The exit is corroboration only; no consumer grant.
"""
from hashlib import sha256
from typing import NamedTuple

import typed_windows

BASE = 0x400000
CREATE, CLOSE = 0x8a40fc, 0x8a40f8
SYMBOL = 'KERNEL32.dll!CreateMutexA'
REGISTER = 0x694c8c
DISPATCH = 0x694da1
TABLE = 0x8a4a48
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
HEADER = b'pc\towner\tresume\tslot\tservice\tsave\tcell\tregistration\texit\tclose\n'
BANDS = {
    0x880000: '14fd3b55872c5cfa85d8b02503d2c73e30816010830cb1304b888b378e71fc7e',
    0x890000: '8582f449e6e56ce6c6fb030e6f952deccde5015387a483d28d79a9b8bb498192',
    0x8a0000: '6b013667250c5b3ff8db27fef8d47a7fe4ab85b1b9837eaab3fc03c4974a780b',
}


class Root(NamedTuple):
    index: int                 # dormant table slot; not a permitted caller
    owner: int
    save: int
    cell: int
    registration: int
    exit: int
    instructions: int
    exit_length: int
    graph: str                 # complete entry..RET typed window (both bodies)
    exit_graph: str

    def line(self):
        pc = self.owner + 6
        return (f'{pc:#x}\t{self.owner:#x}\t{pc+6:#x}\t{CREATE:#x}\tmutex_create\t{self.save:#x}\t'
                f'{self.cell:#x}\t{self.registration:#x}\t{self.exit:#x}\t{self.exit+6:#x}\n').encode('ascii')


# W22 typed windows and independent image/owner/registration/close join. Slot
# 1641/1643 start identically, but traverse another object *before* their close.
ROOTS = (
    Root(4, 0x88e860, 0x88e871, 0xa53f44, 0x88e891, 0x89cbe0, 12, 61,
         'fd36aa9031f74953e78eac624cc6fd0b76946b30ff9a1ec12403def1a3016d17', '0760afd4630cc5edfa74d76f145df5ddf74d7dd94074a124de288102516e2a1f'),
    Root(5, 0x88e8a0, 0x88e8b1, 0xa53f5c, 0x88e8bd, 0x89cc20, 10, 13,
         'c20f926b99d70d39ca93ada002afec11ef3d06d5af464ee7fe9dd85c58bd244a', 'aab20f213a64f7638f6456d0ba6451d8ac49a66ae1957af092eee0ac7be06f24'),
    Root(6, 0x88e8d0, 0x88e8dc, 0xa53f7c, 0x88e8fc, 0x89cc70, 13, 61,
         'eba05cef4a6e7aab747d9588a29c58bc6765beb1ad684b32b8dc6e8d4f6d870a', 'f9765e60ac4afeb21af1d1f37b9b86e7f9b5c29f9f394a9d21cc353f278ca400'),
    Root(474, 0x890310, 0x890321, 0xa56380, 0x89032d, 0x89d950, 10, 13,
         'ff360d947f4adc980d4bfbaf2193209a632d14ebb8a5f55c46fd13ddc24338d3', '111fff280cbf6e2dd9731284acbe93aa6e3e7a3bf8d21d73bd9835cef524d745'),
    Root(846, 0x892f60, 0x892f71, 0xa5984c, 0x892f7d, 0x89edf0, 10, 13,
         '3cb6a50eec8538332555afd236862648083b9ed5cb5464ed4e759201d49958ef', 'a3056f6188b134da6953d41d293b2fe54ca89eaeb5b5f3a59dee376bc59a5268'),
    Root(848, 0x892fc0, 0x892fd1, 0xa5987c, 0x892fdd, 0x89ee00, 10, 13,
         'b7f36186c7280135af13050b466613a6ebe0b6078f27fa230e8cc99f5d37f8f1', '799d39abcbc3587c072a8f12c7cea9910d3f7c8c474cd003acc0cd71408c8b9b'),
    Root(850, 0x893010, 0x893021, 0xa598a4, 0x89302d, 0x89ee10, 10, 13,
         '583b0aa4c71089a34e1a16cf92f01123d72e521b5611500cce4baef225b0bf46', '5b4d755c2a0a11c75039c8dd9d5ed8bb16bce0eb10458558c1ba094c85d7268e'),
    Root(914, 0x8940a0, 0x8940b1, 0xa5a96c, 0x8940bd, 0x89f360, 10, 13,
         '5cb4974b1da1072363ba80de4f4918c05ff209f3c2e2e2329845940fb5e54424', '14bd2c0fd94ee83d979fb5162f2ce4e7484eb065a832c2a809c107a55d1e2ea1'),
    Root(1171, 0x896680, 0x896691, 0xa5c28c, 0x89669d, 0x8a0080, 10, 13,
         '1c732c0af19b7902d06ff94995fedf49306614d86f070784eb91be5ec44873c5', 'bbba280650a0f74eb2e1b1dc7884987c69c1d93db2bf3d5616b89ac0b22ae60c'),
    Root(1178, 0x8967f0, 0x896801, 0xa5c2d0, 0x89680d, 0x8a00f0, 10, 13,
         'c9c08c23a9872f6eddf872c719d1c56a1656c733756829817c8b82d3b6554505', '18631c82846c9f83f76cd97cfc65d21acb7e023311f86655faf10f0253b15894'),
    Root(1179, 0x896820, 0x896831, 0xa5c2d8, 0x89683d, 0x8a0100, 10, 13,
         'c00312a51db5809216094f98264c326ae1b1c476bf7fbb0214bb7b0b016584f7', '6e1f0fafa7a34b4595caf404b1891f0c9325b55f80bf58775640632087de2853'),
    Root(1184, 0x896890, 0x8968a1, 0xa62c50, 0x8968ad, 0x8a01b0, 10, 13,
         '7fe259793eb0782044863452f0593f732b0994e5a01b7bbb360de59884c0a39e', 'a2291cb749b81cc8054e9ba55c7e06a017acbd95f2f3b7b3af83d67cdb1321a2'),
    Root(1194, 0x896c30, 0x896c41, 0xa66468, 0x896c4d, 0x8a09a0, 10, 13,
         'b1bc5746930554160a36eb76a259a945c419accdd5102a6d126d607e9790f458', 'c6c716f5a902dd6175c0cbdcdaa04f1572b6b51a447feb9a821033d139d92f06'),
    Root(1210, 0x896ee0, 0x896ef1, 0xa66638, 0x896efd, 0x8a0d20, 10, 13,
         'f91edd119eb82d389ca870f557f2a0fb637a153c4a9d09211ca82077e860506c', '072dae7ced95ad270e9bdf7c880242980454e6eacfc12f99c43a3dbaf7b46cea'),
    Root(1213, 0x896f50, 0x896f61, 0xa6695c, 0x896f6d, 0x8a0e60, 10, 13,
         'd02efbbcde272ee70a0d5e3256878339c5213136ca0483f426dc1e1f8a019d8d', '801892480b9c825974bd9a7f2754cb0cf4ea9aca90e9536348f1902b86a07504'),
    Root(1223, 0x897220, 0x897231, 0xa67550, 0x89723d, 0x8a1330, 10, 13,
         'e1ec067e9e7b3a08d82ddd5581c8df8a13e3a22d485955b4758f9dbbda3cf072', '374d90fc3b07828418418f1abec95e92cf8670df1a010c70f601e08ba413c138'),
    Root(1247, 0x897950, 0x897961, 0xa67bf8, 0x89796d, 0x8a1620, 10, 13,
         '9fb628a5b5ac7f6c2b6627fd3503e084b334f24f624a6d3d999aaf9356732f45', 'e31a314fbb8692b94002706135dffa592daf56775b695daadeb552721dac854e'),
)
_BY_PC = {r.owner + 6: r for r in ROOTS}
_CREATE_PREFIX = bytes.fromhex('6a00 6a00 6a00 ff15 fc408a00')
_CLOSE_CALL = bytes.fromhex('50 ff15 f8408a00')


def _selected(raw, expected):
    if sha256(raw).hexdigest() != expected or not raw.startswith(HEADER):
        raise ValueError('unreviewed mutex manifest')
    known = {r.line(): r for r in ROOTS}
    chosen = []
    for line in raw[len(HEADER):].splitlines(keepends=True):
        r = known.get(line)
        if r is None or (chosen and chosen[-1].owner >= r.owner):
            raise ValueError('unconfirmed, duplicate, or unordered mutex row')
        chosen.append(r)
    return chosen


def _owned(layout, owner, stop):
    row = layout.rows.get(owner)
    return (row is not None and row['thunk'] == '0' and owner not in layout.thunks and
            row['inclusive_ranges'] == f'{owner:08x}-{stop-1:08x}' and
            all(layout.owner(pc) == owner for pc in range(owner, stop)))


def _frame(r, image):
    cursor = r.owner - BASE
    push = b'\x68' + r.exit.to_bytes(4, 'little')
    store = b'\xa3' + r.cell.to_bytes(4, 'little')
    # In the immediate-save form the later PUSH follows MOV EAX,0x100;
    # neither that setup nor any store is folded into the service.
    reg = b'\xe8' + (REGISTER - r.registration - 5).to_bytes(4, 'little', signed=True) + b'\x59\xc3'
    return (image.startswith(_CREATE_PREFIX, cursor) and
            ((r.save == r.owner + 17 and image.startswith(push + store, cursor + 12)) or
             (r.save == r.owner + 12 and image.startswith(store + b'\xb8\x00\x01\x00\x00' + push, cursor + 12))) and
            image.startswith(reg, r.registration - BASE) and
            image.startswith(b'\xa1' + r.cell.to_bytes(4, 'little') + _CLOSE_CALL, r.exit - BASE) and
            image.startswith(r.owner.to_bytes(4, 'little'), TABLE + r.index * 4 - BASE))


def _windows(r):
    end = r.registration + 6  # final C3 address
    yield r.owner, end, r.instructions, r.graph, b'\x08' * 8, BANDS[r.owner & ~65535]
    long_exit = r.exit_length == 61
    yield (r.exit, r.exit + r.exit_length - 1, 13 if long_exit else 4, r.exit_graph,
           b'\x08' * (5 if long_exit else 3), BANDS[r.exit & ~65535])


def collect(export, image, layout, imports, denied, raw, expected):
    selected = _selected(raw, expected)
    if sha256(image).hexdigest() != IMAGE or DISPATCH not in denied:
        raise ValueError('wrong PE or missing constructor-dispatch veto')
    for slot, name in ((CREATE, SYMBOL), (CLOSE, 'KERNEL32.dll!CloseHandle')):
        if [va for va, symbol in imports.items() if symbol == name] != [slot]:
            raise ValueError('mutex import identity')
    if not _owned(layout, REGISTER, REGISTER + 18) or layout.rows[REGISTER]['name'] != '_atexit':
        raise ValueError('registration owner')
    for r in selected:
        root_end, exit_end = r.registration + 7, r.exit + r.exit_length
        if (not _owned(layout, r.owner, root_end) or not _owned(layout, r.exit, exit_end) or
                any(v in denied for lo, hi in ((r.owner, root_end), (r.exit, exit_end), (REGISTER, REGISTER+18))
                    for v in range(lo, hi))):
            raise ValueError('mutex evidence ownership or policy')
        # .text, .rdata and the disk-backed .data prefix have file offset
        # equal to RVA. The first three dwords are *file-backed zeros*;
        # later dwords are virtual zero fill beyond SizeOfRawData.
        if (r.cell & 3 or not 0xa0d000 <= r.cell <= 0xa74b24 - 4 or
                (r.cell < 0xa54000 and not image.startswith(b'\0' * 4, r.cell - BASE)) or
                not _frame(r, image)):
            raise ValueError('mutex bytes, slot, or cell')
    typed_windows.verify(export, (w for r in selected for w in _windows(r)))
    return {r.owner + 6: (r.owner, r.save, r.cell) for r in selected}


def _identical(actual, expected):
    # No coercion: Python otherwise equates an arbitrary bool/float operand
    # with its integer value, even deep inside a typed operand graph.
    if type(actual) is not type(expected):
        return False
    if isinstance(expected, (list, tuple)):
        return len(actual) == len(expected) and all(map(_identical, actual, expected))
    return actual == expected


def match(approved, row, owner, image, layout, widths):
    pc, size, form, ops = row
    r = _BY_PC.get(pc)
    if (r is None or type(pc) is not int or type(owner) is not int or owner != r.owner or
            not _identical(approved.get(pc), (owner, r.save, r.cell)) or type(size) is not int or size != 6 or
            form != 'CALL' or widths != b'\x08' or not _owned(layout, owner, r.registration + 7) or
            not _owned(layout, r.exit, r.exit + r.exit_length) or not _frame(r, image)):
        return None
    esp, tmp = ['register', 16, 4], ['unique', 388864, 4]
    expected = [
        ['COPY', tmp, [['ram', CREATE, 4]]],
        ['INT_SUB', esp, [esp, ['const', 4, 4]]],
        ['STORE', None, [['space', 'ram', 0], esp, ['const', pc + 6, 4]]],
        ['CALLIND', None, [tmp]],
    ]
    return 'mutex_create' if _identical(ops, expected) else None
