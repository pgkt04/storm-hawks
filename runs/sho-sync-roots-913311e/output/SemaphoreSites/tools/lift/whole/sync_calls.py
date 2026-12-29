"""Match only signed, independently closed create calls in dormant constructor frames.

The saved word, registration and shutdown bodies are evidence, not new services.
No lookup by service name, constructor entry, import or handle value grants a call.
"""
from hashlib import sha256
from typing import NamedTuple

import typed_windows

BASE = 0x400000
TABLE = 0x8a4a48
DISPATCH = 0x694da1
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
HEADER = b'pc\towner\tresume\tslot\tservice\tsave\tcell\tregistration\texit\tclose\n'
BANDS = {
    0x690000: '5499e3ae112763d6a01e5fb343b2eaf46a29fc4ab89bae9f53074ee6b301b63c',
    0x890000: '8582f449e6e56ce6c6fb030e6f952deccde5015387a483d28d79a9b8bb498192',
    0x8a0000: '6b013667250c5b3ff8db27fef8d47a7fe4ab85b1b9837eaab3fc03c4974a780b',
}


class Body(NamedTuple):
    owner: int
    raw: bytes
    count: int
    graph: str
    widths: bytes

    def window(self):
        # Every recorded frame ends in a one-byte RET.
        return (self.owner, self.owner + len(self.raw) - 1, self.count, self.graph, self.widths,
                BANDS[self.owner & ~0xffff])

    def matches(self, image, layout):
        lo, hi = self.owner, self.owner + len(self.raw)
        row = layout.rows.get(lo)
        return (row is not None and row['thunk'] == '0' and lo not in layout.thunks and
                row['inclusive_ranges'] == f'{lo:08x}-{hi-1:08x}' and
                image.startswith(self.raw, lo - BASE) and all(layout.owner(p) == lo for p in range(lo, hi)))


REGISTER = Body(0x694c8c, bytes.fromhex('ff742404 e858ffffff f7d8 1bc0 f7d8 59 48 c3'), 8,
                'b9b6049eaf91265cf1c6c46d69a8f20cc5760ed502775b550d260463ce0efd99', b'\x04' + b'\x08'*4)


# This thunk and its E8 caller remain stopped. The guarded zero arm is not a
# license to skip deletion or the backedge on the other arm.
DELETE_THUNK = 0x69501a
DELETE_SLOT = 0x8a4658
_DELETE_WINDOW = (DELETE_THUNK, DELETE_THUNK, 1,
                  'f42f272207470873e347efee7b2324142c3d691f7756781870dd06f089f5ea94', b'', BANDS[0x690000])


def _delete_thunk(image, layout):
    row = layout.rows.get(DELETE_THUNK)
    return (row is not None and row['name'] == 'operator_delete[]' and row['thunk'] == '1' and
            DELETE_THUNK in layout.thunks and row['inclusive_ranges'] == '0069501a-0069501f' and
            all(layout.owner(v) == DELETE_THUNK for v in range(DELETE_THUNK, DELETE_THUNK+6)) and
            image.startswith(bytes.fromhex('ff2558468a00'), DELETE_THUNK-BASE))


class Rule(NamedTuple):
    index: int
    pc: int
    slot: int
    service: str
    save: int
    cell: int
    registration: int
    close: int
    root: Body
    exit: Body

    def line(self):
        return (f'{self.pc:#x}\t{self.root.owner:#x}\t{self.pc+6:#x}\t{self.slot:#x}\t{self.service}\t'
                f'{self.save:#x}\t{self.cell:#x}\t{self.registration:#x}\t{self.exit.owner:#x}\t'
                f'{self.close:#x}\n').encode('ascii')

    def key(self):
        return self.root.owner, self.save, self.cell, self.service

    def frame(self, image, layout):
        return (image.startswith(self.root.owner.to_bytes(4, 'little'), TABLE + self.index*4 - BASE) and
                self.root.matches(image, layout) and self.exit.matches(image, layout) and
                REGISTER.matches(image, layout) and layout.rows[REGISTER.owner]['name'] == '_atexit' and
                (self.slot != 0x8a40fc or _delete_thunk(image, layout)))


RULES = (
    Rule(1224, 0x89725b, 0x8a40b0, 'semaphore_create', 0x897266, 0xa67558, 0x89726b, 0x8a1346,
         Body(0x897250, bytes.fromhex('6a00 68ff7f0000 6a00 6a00 ff15b0408a00 6840138a00 a35875a600 e81cdadfff 59 c3'),
              10, '9bf0cfa4abc4b8961f81da47ee73a093aef72bd4a14eff782c26bd6c9e5ef6ff', b'\x08'*9),
         Body(0x8a1340, bytes.fromhex('a15875a600 50 ff15f8408a00 c3'),
              4, 'b968976b120874580e426781e1a28a8188ebed947e6b214d0a5fec25512ac26e', b'\x08'*3)),
    Rule(1225, 0x89728b, 0x8a40b0, 'semaphore_create', 0x897296, 0xa6755c, 0x89729b, 0x8a1356,
         Body(0x897280, bytes.fromhex('6a00 68ff7f0000 6a00 6a00 ff15b0408a00 6850138a00 a35c75a600 e8ecd9dfff 59 c3'),
              10, '6a61464245f32453515f1c1b7b89d340aac50ff6ef0f93c569e8a96923b42f97', b'\x08'*9),
         Body(0x8a1350, bytes.fromhex('a15c75a600 50 ff15f8408a00 c3'),
              4, '9c48f66b3be13eb3b65944d633ada3cbae981cc6d8638af7ec395f1139389b04', b'\x08'*3)),
    # W31's 17 immediate-close rows stay with mutex_calls. These two distinct
    # exit graphs have an initial load from cell-8 and two guarded local arms.
    Rule(1641, 0x89a356, 0x8a40fc, 'mutex_create', 0x89a361, 0xa6ecd0, 0x89a36d, 0x8a2b6d,
         Body(0x89a350, bytes.fromhex('6a00 6a00 6a00 ff15fc408a00 68402b8a00 a3d0eca600 c605d4eca60000 e81aa9dfff 59 c3'),
              10, '455f261b80353fc6ac4634087a63ecbdf6bae221b2f6ca864b46b3d17464b42e', b'\x08'*8),
         Body(0x8a2b40, bytes.fromhex('a1c8eca600 85c0 741e 56 8d9b00000000 8b30 50 e8c224dfff 83c404 85f6 '
                                     '8bc6 a3c8eca600 75ea 5e a1d0eca600 50 ff15f8408a00 c3'),
              18, '025f04e431f50fc333ff8f3342dadd18a1691897238678250f62997c0b2982cb', bytes.fromhex('0804080808080808'))),
    Rule(1643, 0x89a396, 0x8a40fc, 'mutex_create', 0x89a3a1, 0xa6ed38, 0x89a3ad, 0x8a2bad,
         Body(0x89a390, bytes.fromhex('6a00 6a00 6a00 ff15fc408a00 68802b8a00 a338eda600 c6053ceda60000 e8daa8dfff 59 c3'),
              10, '0ae771a694a8c61ec90edfd6241b733ddbfd1ba37db2cb88aae3af6afbbe8160', b'\x08'*8),
         Body(0x8a2b80, bytes.fromhex('a130eda600 85c0 741e 56 8d9b00000000 8b30 50 e88224dfff 83c404 85f6 '
                                     '8bc6 a330eda600 75ea 5e a138eda600 50 ff15f8408a00 c3'),
              18, '809dbcbf9e80bd64c8db9353cad81402ced60e327e27100f7943e551df7b423b', bytes.fromhex('0804080808080808'))),
)
_BY_PC = {r.pc: r for r in RULES}
_BY_LINE = {r.line(): r for r in RULES}
_IMPORTS = {0x8a40b0: 'KERNEL32.dll!CreateSemaphoreA', 0x8a40fc: 'KERNEL32.dll!CreateMutexA',
            0x8a40f8: 'KERNEL32.dll!CloseHandle', DELETE_SLOT: 'MSVCR80.dll!??_V@YAXPAX@Z'}


def _selected(raw, expected):
    if sha256(raw).hexdigest() != expected or not raw.startswith(HEADER):
        raise ValueError('sync approval pin or columns')
    selected = []
    for line in raw[len(HEADER):].splitlines(keepends=True):
        r = _BY_LINE.get(line)
        if r is None or (selected and r.pc <= selected[-1].pc):
            raise ValueError('unconfirmed, duplicate or unordered sync caller')
        selected.append(r)
    return selected


def collect(export, image, layout, imports, denied, raw, expected):
    selected = _selected(raw, expected)
    if sha256(image).hexdigest() != IMAGE or DISPATCH not in denied:
        raise ValueError('wrong sync image or missing dispatch veto')
    slots = {r.slot for r in selected} | {0x8a40f8}
    windows = []
    if 0x8a40fc in slots:
        slots.add(DELETE_SLOT)
        if any(v in denied for v in range(DELETE_THUNK, DELETE_THUNK+6)):
            raise ValueError('sync deletion evidence overlaps denied address')
        windows.append(_DELETE_WINDOW)
    for slot in slots:
        if slot in denied or [a for a, s in imports.items() if s == _IMPORTS[slot]] != [slot]:
            raise ValueError('sync import identity or policy')
    bodies = {REGISTER} if selected else set()
    for r in selected:
        if (not r.frame(image, layout) or not 0xa54000 <= r.cell <= 0xa74b20 or r.cell & 3 or
                any(v in denied for v in range(TABLE + 4*r.index, TABLE + 4*r.index + 4)) or
                any(v in denied for v in range(r.cell, r.cell + 4))):
            raise ValueError('sync body, table or aligned virtual zero-fill cell')
        bodies.update((r.root, r.exit))
    if any(v in denied for b in bodies for v in range(b.owner, b.owner + len(b.raw))):
        raise ValueError('sync evidence overlaps denied address')
    windows.extend(b.window() for b in bodies)
    typed_windows.verify(export, windows)
    return {r.pc: r.key() for r in selected}


def _same(a, b):
    if type(a) is not type(b):
        return False
    if isinstance(b, (list, tuple)):
        return len(a) == len(b) and all(map(_same, a, b))
    return a == b


def match(approved, row, owner, image, layout, widths):
    if type(row) not in (list, tuple) or len(row) != 4 or type(row[0]) is not int:
        return None
    pc, size, form, ops = row
    r = _BY_PC.get(pc)
    if (r is None or type(owner) is not int or owner != r.root.owner or not _same(approved.get(pc), r.key()) or
            type(size) is not int or size != 6 or form != 'CALL' or widths != b'\x08' or not r.frame(image, layout)):
        return None
    esp, target = ['register', 16, 4], ['unique', 388864, 4]
    expected = [['COPY', target, [['ram', r.slot, 4]]],
                ['INT_SUB', esp, [esp, ['const', 4, 4]]],
                ['STORE', None, [['space', 'ram', 0], esp, ['const', pc+6, 4]]],
                ['CALLIND', None, [target]]]
    return r.service if _same(ops, expected) else None
