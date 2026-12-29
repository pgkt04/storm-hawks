"""Caller-scoped binary64 floor/ceil recognition. No slot or thunk is an entry grant."""
from hashlib import sha256
from typing import NamedTuple

BASE = 0x400000
THUNK = 0x69521e
FLOOR = 0x8a45f8
CEIL = 0x8a45ac
JUMP = b'\xff\x25' + FLOOR.to_bytes(4, 'little')
INDIRECT = b'\xff\x15' + CEIL.to_bytes(4, 'little')


class Use(NamedTuple):
    owner: int
    slot: int
    symbol: str
    service: str
    target: int | None


def _floor(owner):
    return Use(owner, FLOOR, 'MSVCR80.dll!floor', 'floor_value', THUNK)


CALLS = {
    0x4312f0: _floor(0x4312c0),
    0x4ad0de: _floor(0x4ad090),
    0x4d278b: Use(0x4d2740, CEIL, 'MSVCR80.dll!ceil', 'ceil_value', None),
    0x508d5c: _floor(0x508d10),
    0x6c7a2f: _floor(0x6c79e0),
}
OWNERS = frozenset(use.owner for use in CALLS.values())


class Window(NamedTuple):
    last: int  # final instruction start
    limit: int  # exclusive byte limit
    count: int
    raw: str
    graph: str
    selectors: str
    band: str


# From owner entry through a private SUB ESP,8 / arithmetic / FSTP m64 [ESP],
# CALL, immediate FMUL ST0,m32 and ADD ESP,8, through FSTP m32 or RET.
# The ceil tail kills XMM5 with XORPS and reloads XMM0 before COMISS.
WINDOWS = {
    0x4312c0: Window(0x431302, 0x431303, 20,
        '78ccffe3ce59e82e4aa6a43e3d93f2831e587169697e75caf637c19fc217007b',
        '33f855c89d2788f364ded58121766c66aafca16470b3a53ef8729c75dcfa46f5', '0404080408',
        'ca58b7a478de422301ec97f0fb5e65d44f5dc26ef35f968bcdc3ac67a3b75c04'),
    0x4ad090: Window(0x4ad0ee, 0x4ad0f2, 29,
        'bbde68e65731e1ecc456461552038ecb1adbe2f0fb9a7f58631e54306f590fad',
        '988afb3eb10cb1197633518c26e50d583c394a556f8f05f838bfce2956ef155a', '0804040808040408040404040408040404',
        '2adc54cc5778cc9f65bc039a6cc63434ea7ec0722f8fbccc46e19a2a60949fd2'),
    0x4d2740: Window(0x4d27a2, 0x4d27a6, 28,
        'b2fd74ca77ac3d5ba37a81ee25d1aa0b30f279e02da2f43821c864c5d840e0d3',
        '5633ff8396cc379027669e7ad5e34dab2a38bcdd508eec8b4533285ee3dc253d', '080804080808080808040404040408040404',
        'bf557c6ebb5c2e1a085df9d361a58ed20fdf825dd4203e7ceaaa28bcd6bfcd62'),
    0x508d10: Window(0x508d6c, 0x508d70, 29,
        '0ea2c3ff447a9b705fa6ecd6a54b3f5a23d1ea8bafe2966d3db869574aa6ea88',
        '7032d888cd6a7eeaa924bf3df801ddb85cbea88ba3de4df3af10314b42654c98', '08040808040408040404040408040404',
        '4c90a785665350f84ce4cb2f7888460ffee1e0a7cfc36ef259bd77d7358050dd'),
    0x6c79e0: Window(0x6c7a3f, 0x6c7a43, 30,
        'f309636404c198b4ae149d491a30bf4c14b80076ee8119af619aff9ec73f5d71',
        '7e7a083b99b1e0a7bc303479c7b092b619c8f31f3c82afd95ce4cce2d5f38982', '080404080804040808040404040408040404',
        '4eb3ce3a46804ebcea1f036d381934f50ed3e7429607a5943c2a59d2bc7180c8'),
    THUNK: Window(THUNK, THUNK + 6, 1,
        '1dae8e05b010f4148f6475218b1cdf4378b43ef517480bc2d425b450faad9f88',
        'bc2c7ed72587497d25e5380b6a8610d50a814f30dc330e7d080fd6ae9e2d1ac3', '',
        '5499e3ae112763d6a01e5fb343b2eaf46a29fc4ab89bae9f53074ee6b301b63c'),
}


def validate(image, layout, imports, denied):
    for slot, name in ((FLOOR, 'MSVCR80.dll!floor'), (CEIL, 'MSVCR80.dll!ceil')):
        if [address for address, symbol in imports.items() if symbol == name] != [slot]:
            raise ValueError('floor/ceil import identity')
    thunk = layout.rows.get(THUNK)
    if (THUNK not in layout.thunks or not thunk or thunk['name'] != 'floor' or
            thunk['inclusive_ranges'] != '0069521e-00695223' or not image.startswith(JUMP, THUNK - BASE)):
        raise ValueError('floor thunk identity')
    for owner, window in WINDOWS.items():
        if ((owner != THUNK and owner in layout.thunks) or
                any(v in denied or layout.owner(v) != owner for v in range(owner, window.limit))):
            raise ValueError(f'floor/ceil ownership or policy at {owner:#x}')
        if sha256(memoryview(image)[owner-BASE:window.limit-BASE]).hexdigest() != window.raw:
            raise ValueError(f'floor/ceil changed frame at {owner:#x}')


def collect(export, image, layout, imports, denied):
    import typed_windows

    validate(image, layout, imports, denied)
    typed_windows.verify(export, ((owner, w.last, w.count, w.graph, bytes.fromhex(w.selectors), w.band)
                                  for owner, w in WINDOWS.items()))
    return CALLS.copy()


def match(approved, row, owner, image, layout, widths):
    """Recheck the current instruction, even for previously collected windows."""
    pc, size, form, ops = row
    use = CALLS.get(pc)
    if (use is None or approved.get(pc) != use or owner != use.owner or owner in layout.thunks or
            form != 'CALL' or widths != b'\x08' or size != (5 if use.target else 6) or
            any(layout.owner(v) != owner for v in range(pc, pc + size + 1))):
        return None
    esp = ['register', 16, 4]
    expected = [
        ['INT_SUB', esp, [esp, ['const', 4, 4]]],
        ['STORE', None, [['space', 'ram', 0], esp, ['const', pc + size, 4]]],
    ]
    if use.target:
        raw = b'\xe8' + (THUNK - pc - 5).to_bytes(4, 'little', signed=True)
        if THUNK not in layout.thunks or not image.startswith(JUMP, THUNK - BASE):
            return None
        expected.append(['CALL', None, [['ram', THUNK, 4]]])
    else:
        raw = INDIRECT
        tmp = ['unique', 388864, 4]
        expected.insert(0, ['COPY', tmp, [['ram', CEIL, 4]]])
        expected.append(['CALLIND', None, [tmp]])
    return use.service if image.startswith(raw, pc - BASE) and ops == expected else None
