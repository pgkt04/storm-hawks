"""Sealed three-pointer caller windows, never general D3DX entry or import grants."""
from hashlib import sha256
from typing import NamedTuple

import typed_windows

BASE = 0x400000
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\tout_delta\tleft_delta\tright_delta\n'


class Import(NamedTuple):
    slot: int
    name: str
    service: str


IMPORTS = {
    0x696cac: Import(0x8a495c, 'D3DXMatrixMultiply', 'matrix_product'),
    0x696cd6: Import(0x8a49d8, 'D3DXVec3TransformNormal', 'normal_product'),
}


class Window(NamedTuple):
    first: int
    last: int  # inclusive instruction start
    end: int   # exclusive byte end
    count: int
    raw: str
    graph: str
    selectors: str


class Record(NamedTuple):
    owner: int
    target: int
    deltas: tuple[int, int, int]  # out, left, right relative to pre-CALL ESP
    window: Window


# Local signatures alone do not grant a service. Require the separate, pinned
# caller selection after negative-role review. The packet includes the complete
# first resumed instruction. 50cd7f also includes the count and both REP bases.
BANDS = {
    0x500000: '4c90a785665350f84ce4cb2f7888460ffee1e0a7cfc36ef259bd77d7358050dd',
    0x530000: '2bb430057dec9717a02cae3ad64407f598320915f56fef055fd8a2abd584f21a',
    0x550000: '92e16faca37d0814e0890600b978f80f39aef4596c01cb276b677876eb79b38e',
    0x560000: '404a42f0583b16f39d947cccc746440642dd7630ac3c1257ae4d2013b9dc724e',
    0x690000: '5499e3ae112763d6a01e5fb343b2eaf46a29fc4ab89bae9f53074ee6b301b63c',
    0x800000: 'c72a256785ca99fdb25fe23f5dd6b9cca170ab2acc9874eaafa8fa6abdc6ab70',
}
THUNKS = {
    0x696cac: Window(0x696cac, 0x696cac, 0x696cb2, 1,
            'ee660fa68d582d1ad9238cc179c3e1b8c016ea861decc57313b784f7cdc023da',
            '2d8b49b85761d76b755fd4799e4a9c13950bc449207b7a7612556525cd9599c7', ''),
    0x696cd6: Window(0x696cd6, 0x696cd6, 0x696cdc, 1,
            'b9b9fe44471d953424da1391b4e20029a2605aaf3f8a57b103aed7e46958bedd',
            '7b60fdea24696c85e7c07f227994176e450f22f5899d52b091d8abaf651cf5f3', ''),
}
PROLOGUES = {
    0x50cae0: Window(0x50cae0, 0x50cb0c, 0x50cb12, 16,
            '2aab47aa56762fac5df53dce7c1f9e17832ce123c8a071dd64380fcefa7efd81',
            'dc83b76665b4872d6a962e67d042959fdb2416ac160ea7c8b2f1ed1cbf683b0b', '08080804080808080804'),
    0x568ea0: Window(0x568ea0, 0x568ecc, 0x568ed2, 16,
            '28ded01a67b04a144731f10300c63359e760953fbfbef1a4ab8c7b40920d0636',
            '98e55f3b2258d922f04c7c51906c89f1b0e0415d48291a40334647f684a0b044', '08080804080808080804'),
}
RECORDS = {
    0x5052e2: Record(0x505020, 0x696cd6, (0x4c, 0x4c, 0x9c),
        Window(0x5052d2, 0x5052e7, 0x5052ee, 8,
            'edc71e642bc93b266bb09183ad75eb152eda0ca903c861fae0f19ffeb0c37dc4',
            '1ad470edfd71d6873da559250f1caec75f464fb2b2c9e34e4a8ecef0e90686ee', '08080808')),
    0x5052fa: Record(0x505020, 0x696cd6, (0x90, 0x90, 0x9c),
        Window(0x5052e7, 0x5052ff, 0x505306, 8,
            '032ecb69d102bd9653428e4a7a0c2b468deb8947a1db0cecf485c4b32528b64a',
            '957be8626e3a4597deec2d19b20fb9a5cba957bf5bb587afb27a59bc1aef30ff', '08080808')),
    0x505440: Record(0x505020, 0x696cd6, (0x4c, 0x4c, 0x9c),
        Window(0x505430, 0x505445, 0x50544c, 8,
            'edd7f3a04fe6a0a6b79cf6db9a8e15b947dd42342e39d3e7c116538407a17a3d',
            'e0d094badf73b0393465e854501c2632ce0ea49ea51dd39a0fb8cde62a435e65', '08080808')),
    0x505455: Record(0x505020, 0x696cd6, (0x58, 0x58, 0x9c),
        Window(0x505445, 0x50545a, 0x505460, 8,
            'b277330c3dccf56ca3f244f0d22507757c3a5dad9387dc2c53e1a914cda4e096',
            '6911d6dafa6e0d443d064b63540151f1d12a7bbec53227be3a6ee52dfa2c2f28', '0808080804')),
    0x50cd7f: Record(0x50cae0, 0x696cac, (0x60, 0x60, 0xa0),
        Window(0x50cd5d, 0x50cd84, 0x50cd8b, 12,
            'bdb95349f71bd6f6ea7384be06e95eef81d3ccc67c5e8126c0cc3986d946a1d7',
            '1a91920962507844947e283fe7b8c54d322f879b9a2d094ce150c9b9acbc6afc', '040408080808')),
    0x50cd94: Record(0x50cae0, 0x696cac, (0x60, 0x60, 0x120),
        Window(0x50cd84, 0x50cd99, 0x50cd9d, 8,
            '088d12abd858f06b9d30a44cffa627c36c001ee6968c7c965342da2affa1560e',
            'a8d60febbf62551db06c66bc67b81cd26b00005091b0a87a04d3062adcb1f90f', '08080808')),
    0x536ec5: Record(0x536a20, 0x696cd6, (0x28, 0x4c, 0xcc),
        Window(0x536eb3, 0x536eca, 0x536ece, 8,
            '04b01bf624dbca50faeb1995e0892651afa18f8426987567b7fe66f0733f1078',
            '605f9d8721b70add39b81d08fea75f2f8f82effe6610b517e4e05ba39c816a8a', '0808080804')),
    0x556473: Record(0x555cc0, 0x696cd6, (0x6c, 0x2c, 0x1cc),
        Window(0x556461, 0x556478, 0x55647c, 8,
            '6d2a71e5ffeea35789e8de7974d6c17ed5674a7da8599e994bbd2edd08eb4b4f',
            'aa7a1dff930855732631f05a1448f82ba8306b816a0de42e24626bad1e7bdc27', '0808080804')),
    0x55653f: Record(0x555cc0, 0x696cd6, (0x54, 0x2c, 0x7c),
        Window(0x556530, 0x556544, 0x55654a, 8,
            '6ffc9d0f4c0a1a22e7aa51d23ece87a97531eefd7e1028d94469052fda15e179',
            'a2189cc0b15d4546c2d0700ce4775a7bbcc9345fc889392194dd94b62552bdc5', '0808080804')),
    0x5693a1: Record(0x568ea0, 0x696cac, (0x50, 0x50, 0x90),
        Window(0x569391, 0x5693a6, 0x5693aa, 8,
            '4217cf1165b80344f7cfda86c249b5599b4b6098ff5fec1ca4833079a5cf2a74',
            '5c4326c0d123ab08cb563bb945a863d7dfd90bab6d5830bf6f1eb4743de6529e', '08080808')),
    0x80e0ba: Record(0x80dec0, 0x696cd6, (0x64, 0x70, 0x7c),
        Window(0x80e091, 0x80e0bf, 0x80e0c8, 13,
            'c0de069ef0e165ab2863051a0a96629c22264af0bab823070affa73069734183',
            '9830b66a87aa978b6fa03a179e22607e9f95e4cf4de8b89808f7b081a7d10103', '0804040808040804')),
    0x80e14b: Record(0x80dec0, 0x696cd6, (0x58, 0x4c, 0x7c),
        Window(0x80e123, 0x80e150, 0x80e159, 13,
            '338ef9654d5497fc5cc6b941eb8ff5565a52cb0ffc1df34a43163f8128b37f4b',
            '6c003c837d828d07fb6d3baec647eb2efbbcc8897659a11d5bd6b2f6c348ded5', '0804040808040804')),
    0x80e245: Record(0x80dec0, 0x696cd6, (0x3c, 0x3c, 0x7c),
        Window(0x80e230, 0x80e24a, 0x80e24e, 10,
            'fdcd773b3b24f19a508ec515efd2a2746560a713be6937d17c20520611754d46',
            '89d1957b3cba9dfb0fc3d3b7df222dc0d022f9562d210db344b1e750d54fa800', '040804080808')),
}


def _key(r):
    i = IMPORTS[r.target]
    return r.owner, r.target, i.slot, i.service


def _line(pc, r):
    owner, target, slot, service = _key(r)
    out, left, right = r.deltas
    return (f'{pc:#x}\t{owner:#x}\t{pc+5:#x}\t{target:#x}\t{slot:#x}\t{service}\t'
            f'{out:#x}\t{left:#x}\t{right:#x}\n').encode('ascii')


_LINES = {_line(pc, r): pc for pc, r in RECORDS.items()}


def _selected(raw, expected):
    if sha256(raw).hexdigest() != expected or not raw.startswith(HEADER):
        raise ValueError('product approval pin or columns')
    selected = []
    for line in raw[len(HEADER):].splitlines(keepends=True):
        pc = _LINES.get(line)
        if pc is None or (selected and pc <= selected[-1]):
            raise ValueError('unconfirmed, duplicate or unordered product caller')
        selected.append(pc)
    if not selected:
        raise ValueError('empty product selection')
    return selected


def _owned(image, layout, owner, window):
    return (all(layout.owner(v) == owner for v in range(window.first, window.end)) and
            sha256(memoryview(image)[window.first-BASE:window.end-BASE]).hexdigest() == window.raw)


def _thunk(image, layout, target):
    i = IMPORTS[target]
    row = layout.rows.get(target)
    return (row is not None and target in layout.thunks and row['thunk'] == '1' and row['name'] == i.name and
            row['inclusive_ranges'] == f'{target:08x}-{target+5:08x}' and
            image.startswith(b'\xff\x25' + i.slot.to_bytes(4, 'little'), target-BASE) and
            _owned(image, layout, target, THUNKS[target]))


def _caller(image, layout, pc, r):
    row = layout.rows.get(r.owner)
    return (row is not None and row['thunk'] == '0' and r.owner not in layout.thunks and
            image.startswith(b'\xe8' + (r.target-pc-5).to_bytes(4, 'little', signed=True), pc-BASE) and
            _owned(image, layout, r.owner, r.window))


def collect(export, image, layout, imports, denied, raw, expected):
    selected = _selected(raw, expected)
    if sha256(image).hexdigest() != IMAGE:
        raise ValueError('wrong product PE')
    windows = []

    def include(w):
        if any(v in denied for v in range(w.first, w.end)):
            raise ValueError('product window crosses policy boundary')
        windows.append((w.first, w.last, w.count, w.graph, bytes.fromhex(w.selectors), BANDS[w.first & ~65535]))

    for target in {RECORDS[p].target for p in selected}:
        i = IMPORTS[target]
        name = 'd3dx9_36.dll!' + i.name
        if ([v for v, s in imports.items() if s == name] != [i.slot] or not _thunk(image, layout, target) or
                any(v in denied for v in range(i.slot, i.slot+4))):
            raise ValueError('product import or thunk identity')
        include(THUNKS[target])
    for owner in {RECORDS[p].owner for p in selected} & PROLOGUES.keys():
        w = PROLOGUES[owner]
        if not _owned(image, layout, owner, w):
            raise ValueError('product frame prologue')
        include(w)
    for pc in selected:
        r = RECORDS[pc]
        if r.owner in denied or not _caller(image, layout, pc, r):
            raise ValueError('product caller ownership, bytes or policy')
        include(r.window)
    typed_windows.verify(export, windows)
    return {pc: _key(RECORDS[pc]) for pc in selected}


def _same(actual, expected):
    if type(actual) is not type(expected):
        return False
    if isinstance(expected, (list, tuple)):
        return len(actual) == len(expected) and all(map(_same, actual, expected))
    return actual == expected


def match(approved, row, owner, image, layout, widths):
    if type(row) not in (list, tuple) or len(row) != 4 or type(row[0]) is not int:
        return None
    pc, size, form, ops = row
    r = RECORDS.get(pc)
    if (r is None or type(owner) is not int or owner != r.owner or not _same(approved.get(pc), _key(r)) or
            type(size) is not int or size != 5 or form != 'CALL' or widths != b'\x08' or
            not _caller(image, layout, pc, r) or not _thunk(image, layout, r.target)):
        return None
    esp = ['register', 16, 4]
    expected = [['INT_SUB', esp, [esp, ['const', 4, 4]]],
                ['STORE', None, [['space', 'ram', 0], esp, ['const', pc+5, 4]]],
                ['CALL', None, [['ram', r.target, 4]]]]
    return IMPORTS[r.target].service if _same(ops, expected) else None
