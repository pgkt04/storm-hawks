"""Sealed loads of an imported C++ data pointer. No DLL, call or entry grant.

A match covers just the first MOV. The following LOAD, byte reads, copies,
argument pushes, return and stopped imports remain ordinary guest instructions.
"""
from hashlib import file_digest, sha256
from typing import NamedTuple

import typed_windows

BASE = 0x400000
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
SOURCES = {
    'functions.tsv': 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142',
    'indexed/sho.text.jsonl.gz': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    'indexed/sho.text.jsonl.gz.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
}
BANDS = {0x400000: '5b7046cf36a41f84095afd38a86959c0c4e936df6fa32313a62bdccc897f9d24',
         0x890000: '8582f449e6e56ce6c6fb030e6f952deccde5015387a483d28d79a9b8bb498192'}
NARROW = 0x8a434c
STRING = '?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@'
# The last two are the unchanged first stopped CALLs. Neither is a data grant.
IMPORTS = {NARROW: '?npos@' + STRING + '2IB',
           0x8a4348: '?find_last_of@' + STRING + 'QBEIPBDI@Z',
           0x8a4334: '??0' + STRING + 'QAE@PBD@Z'}
HEADER = b'pc\towner\tresume\tslot\treg\n'


class Packet(NamedTuple):
    owner: int          # all seven observed windows start at the owner entry
    owner_end: int      # exclusive end of the signed, contiguous body
    last: int           # last instruction start in the observation window
    end: int            # first byte after that instruction
    rows: int
    raw: str
    graph: str
    widths: bytes

    def window(self):
        return self.owner, self.last, self.rows, self.graph, self.widths, BANDS[self.owner & ~0xffff]

    def matches(self, image, layout):
        first, end = self.owner, self.end
        row = layout.rows.get(first)
        return (row is not None and row['thunk'] == '0' and first not in layout.thunks and
                row['inclusive_ranges'] == f'{first:08x}-{self.owner_end-1:08x}' and
                all(layout.owner(a) == first for a in range(first, end)) and
                sha256(memoryview(image)[first-BASE:end-BASE]).hexdigest() == self.raw)


# Literal signed windows through the original find_last_of stop (app) or RET
# (initializer). Only the four keys, not the other instructions, can match.
PACKETS = {
    0x401751: Packet(0x401750, 0x4017b3, 0x40176e, 0x401774, 11,
                     '308fa47fa709355f22ec82d5185a9dc8adbcc8689212a3e04d9a46cfdad8c60a',
                     '1d0147e321e804af86f948176bf982da2a85caa635163e886d60bf496c399333',
                     bytes.fromhex('08 04 08 04 08 08 08 04 08')),
    0x4017c1: Packet(0x4017c0, 0x40181b, 0x4017de, 0x4017e4, 11,
                     '7ad891c5c6ad630132aac1484b39aef9d939568bc5bd155c646d29f9aebdb9bb',
                     '323182495545a0c2643c5478ede4ae6ffdf6b4ef5995ace53712d9d14b0a7fc4',
                     bytes.fromhex('08 04 08 08 04 08 08 04 08')),
    0x401821: Packet(0x401820, 0x401876, 0x40183d, 0x401843, 10,
                     'f4d0c3040221f40844d86e12d78185e2f9a66283cf1a340af95fa390c54c23ea',
                     '757e1d544d4b938dedb2658b7395050e0bc0693ff40e749eb0454809584aa9b8',
                     bytes.fromhex('08 04 08 04 08 08 04 08')),
    0x8974b0: Packet(0x8974b0, 0x8974be, 0x8974bd, 0x8974be, 4,
                     'e837b4284ad317bab0daa87374f3ae2ccadd34d589e9a81d056e505a4aff874e',
                     'ebac71e58c05469192a9618efaf5f66a145320c9ce37a32e399e2c0d099d5833', b'\x04\x08'),
}
# Preserve the byte observation at table slot 1242, the slot-1243 stopping
# CALL, and the separate dword observation/fan-out at slot 1244. No CALL or
# table dispatch follows from signing their bytes and width sidecars.
FOLLOWERS = (
    Packet(0x8974c0, 0x8974cb, 0x8974ca, 0x8974cb, 3,
           '5c34310dd0ab41b2b1912d965ae8eb52a9673ffb5e8c10c240135a95662ab02f',
           'd2ec47f244558b8dde084adc39e2d250f6f3c0fcdc2bd0f4666632dc27f1d860', b'\x08'),
    Packet(0x8974d0, 0x8974ec, 0x8974da, 0x8974e0, 3,
           'eba72780ba15dfbb18ec08fa7ae7d2b447d7ad640e98cf2b21b3e7d7a39b320c',
           'ae84110e3b2ce9a624605aef500e04db331b7abf143cd6e55c3470e4cdd1a7ec', b'\x08\x08'),
    Packet(0x8974f0, 0x8978b6, 0x8978b5, 0x8978b6, 194,
           '038135a65a4869d89bf04ffeb1f92577c3f1f100c9864bd6f5b0203aec8a43fa',
           'c7a0e3251d5d868355a4d073b9553724d57b120bffdfe42e9c6e6375335f28ee', b'\x08'),
)


def _line(pc, owner):
    return f'{pc:#x}\t{owner:#x}\t{pc+5:#x}\t{NARROW:#x}\t0x0\n'.encode('ascii')


_LINES = {_line(pc, p.owner): pc for pc, p in PACKETS.items()}


def _selected(raw, expected):
    if type(raw) is not bytes or sha256(raw).hexdigest() != expected or not raw.startswith(HEADER):
        raise ValueError('npos approval pin or columns')
    selected = []
    for line in raw[len(HEADER):].splitlines(keepends=True):
        pc = _LINES.get(line)
        if pc is None or (selected and pc <= selected[-1]):
            raise ValueError('unconfirmed, duplicate or unordered npos observation')
        selected.append(pc)
    return selected


def _import(slot, imports):
    symbol = IMPORTS[slot]
    return (imports.get(slot) == 'MSVCP80.dll!' + symbol and
            [a for a, name in imports.items() if name.rpartition('!')[2] == symbol] == [slot] and
            not any(a in imports for a in range(slot-3, slot+4) if a != slot))


def collect(export, image, layout, imports, denied, raw, expected):
    selected = _selected(raw, expected)
    if sha256(image).hexdigest() != IMAGE:
        raise ValueError('wrong npos PE')
    for name, pin in SOURCES.items():
        with (export / name).open('rb') as f:
            if file_digest(f, 'sha256').hexdigest() != pin:
                raise ValueError('wrong npos input: ' + name)
    packets = [PACKETS[pc] for pc in selected]
    slots = {NARROW} if selected else set()
    if any(pc != 0x8974b0 for pc in selected):
        slots.add(0x8a4348)
    if 0x8974b0 in selected:
        # These four entries and aliases are inert evidence on the far side
        # of an explicit dispatch veto, not permissions to enter a callback.
        table = 0x8a4a48 + 4*1241
        owners = (0x8974b0, *(p.owner for p in FOLLOWERS))
        if (0x694da1 not in denied or
                any(not image.startswith(o.to_bytes(4, 'little'), table + 4*i - BASE)
                    for i, o in enumerate(owners)) or
                any(a in denied for a in range(table, table+16)) or
                any(a in denied for a in range(0xa67b80, 0xa67b85))):
            raise ValueError('npos initializer observations or dispatch policy')
        slots.add(0x8a4334)
        packets.extend(FOLLOWERS)
    for slot in slots:
        if not _import(slot, imports) or any(a in denied for a in range(slot, slot+4)):
            raise ValueError('npos import identity or policy')
    for p in packets:
        if not p.matches(image, layout) or any(a in denied for a in range(p.owner, p.end)):
            raise ValueError('npos packet owner, bytes or policy')
    typed_windows.verify(export, [p.window() for p in packets])
    return {pc: (PACKETS[pc].owner, NARROW, 0) for pc in selected}


def _same(value, expected):
    # bool/int and float/int compare equal in Python; typed operands must not.
    if type(value) is not type(expected):
        return False
    if isinstance(expected, (list, tuple)):
        return len(value) == len(expected) and all(map(_same, value, expected))
    return value == expected


def match(approved, row, owner, image, layout, widths):
    if type(row) not in (list, tuple) or len(row) != 4 or type(row[0]) is not int:
        return False
    pc, size, form, ops = row
    p = PACKETS.get(pc)
    return (p is not None and type(owner) is int and owner == p.owner and
            _same(approved.get(pc), (owner, NARROW, 0)) and type(size) is int and size == 5 and
            form == 'MOV' and type(widths) is bytes and widths == b'' and
            _same(ops, [['COPY', ['register', 0, 4], [['ram', NARROW, 4]]]]) and
            image.startswith(b'\xa1\x4c\x43\x8a\x00', pc-BASE) and p.matches(image, layout))
