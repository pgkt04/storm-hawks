"""W21: distinguish three WINMM timeGetTime imports from one candidate service.

The two late calls remain explicit refusals. The config call additionally needs
live shadow-frame, prior period and scalar-clock checks at the service boundary.
"""
from hashlib import sha256
from typing import NamedTuple


BASE, SLOT = 0x400000, 0x8a48e0
IMPORT, SERVICE = 'WINMM.dll!timeGetTime', 'time_get'
CONFIG, TICK = 0x42b310, 0x42b3cb


class Use(NamedTuple):
    owner: int
    slot: int
    symbol: str
    service: str


CALLS = {TICK: Use(CONFIG, SLOT, IMPORT, SERVICE)}
WATCH = {0x420518: 0x420510, TICK: CONFIG, 0x42f327: 0x42f170}
BANDS = {
    0x400000: '5b7046cf36a41f84095afd38a86959c0c4e936df6fa32313a62bdccc897f9d24',
    0x420000: 'f86853f1860817719f4acb5b67f2c0a7a2b1e1df384a2e0f0ea0a4f3fb9dbb88',
    0x810000: 'd0b45dc44f9421e46e25abf41d431248503385943b6b97d150032085327a3d91',
}


class Window(NamedTuple):
    owner: int
    first: int
    last: int    # last instruction start
    limit: int   # exclusive byte limit
    count: int
    raw: str
    graph: str
    selectors: str


# Bind the ordinary caller, config stack envelope, helper cleanup, both adjacent
# imports and the original result consumer. A matching late FF15 is not a grant.
WINDOWS = (
    Window(0x4014b0, 0x4015e6, 0x401600, 0x401605, 6,
           '49c3132fc0bd0106fc210cb925c883d1f5d31ef47d1a622e1d43a58989c1b937',
           'b328042d72d72625125c0951fdc830d94b74dd7096f9d50e2d29df3dd976d86a', '0808080408'),
    Window(CONFIG, CONFIG, 0x42b3ed, 0x42b3f2, 57,
           '942afdaf65075c865297e7aacd3ef83c210afa28d11f19f39457fa964424a8b1',
           'f0508fbe4c6408cbedd2005e1e09fe4ef86ddf76a4480a0453ccf1b1985c4d3d',
           '0808040808080808080404040404040404040404040408040404040404040404080404040808040808040808'),
    Window(CONFIG, 0x42b68d, 0x42b6a2, 0x42b6a5, 10,
           '83eb441a4f742412c816e8a3c9e24bb9720a304e9d78ecaeca994d906b14ed76',
           '36d2fe16a56f1b7cc41e05bd57a9582f4d36cc8229b919ba77dd6f7b02130f82', '0404080808080808'),
    Window(0x811b80, 0x811b80, 0x811bb6, 0x811bb7, 17,
           '00b69647eb096fd7b6b35017bca089964cf0f15054c839a3a5a9970bbb3f6eed',
           '072c4444181d985e1b809e21a524a7d8229d37c58a3a1a2b946408c61568fa09', '0808040404040408'),
    Window(0x420510, 0x420510, 0x420522, 0x420527, 9,
           '7fd2809603fc06ec7888090abb127c44be8f0fd7529f53ee84952128338e65be',
           '166a0114cf6fd43d0fb466cef6c7550b12a056a23bb628737a1b727b74c54512', '0808080808'),
    Window(0x42f170, 0x42f31e, 0x42f341, 0x42f344, 10,
           'eee1b641e914ec2ac759b426f02083ff431dc833c1beaa1b82e3592009d679e5',
           'a0e38148cf571832fbff84675aa320c23183f8d7040ee1b92334037f26732b91', '08080404080808'),
)


def validate(image, layout, imports, denied):
    """Use the generator's sealed image, PE-derived imports and disjoint owners."""
    if ([s for s, name in imports.items() if name == IMPORT] != [SLOT] or
            imports.get(0x8a48d8) != 'WINMM.dll!timeBeginPeriod'):
        raise ValueError('timer import identity')
    operand = SLOT.to_bytes(4, 'little')
    if image.count(operand) != len(WATCH) or any(
            not image.startswith(b'\xff\x15' + operand, pc - BASE) for pc in WATCH):
        raise ValueError('timer operand census')
    if layout.owner(0x401605) != 0x4014b0 or 0x401605 in denied:
        raise ValueError('config caller resume')
    for w in WINDOWS:
        if w.owner in layout.thunks or any(layout.owner(v) != w.owner or v in denied
                                           for v in range(w.first, w.limit)):
            raise ValueError(f'timer owner or policy at {w.first:#x}')
        if sha256(memoryview(image)[w.first - BASE:w.limit - BASE]).hexdigest() != w.raw:
            raise ValueError(f'timer byte window at {w.first:#x}')


def collect(export, image, layout, imports, denied):
    import typed_windows

    validate(image, layout, imports, denied)
    typed_windows.verify(export, ((w.first, w.last, w.count, w.graph, bytes.fromhex(w.selectors),
                                   BANDS[w.first & ~65535]) for w in WINDOWS))
    return CALLS.copy()


def match(approved, row, owner, image, layout, widths):
    pc, size, form, ops = row
    use = CALLS.get(pc)
    if (use is None or approved.get(pc) != use or owner != use.owner or owner in layout.thunks or
            size != 6 or form != 'CALL' or widths != b'\x08' or
            any(layout.owner(v) != owner for v in range(pc, pc + 7)) or
            not image.startswith(b'\xff\x15' + SLOT.to_bytes(4, 'little'), pc - BASE)):
        return None
    target = ['unique', 388864, 4]
    sp = ['register', 16, 4]
    expected = [
        ['COPY', target, [['ram', SLOT, 4]]],
        ['INT_SUB', sp, [sp, ['const', 4, 4]]],
        ['STORE', None, [['space', 'ram', 0], sp, ['const', pc + size, 4]]],
        ['CALLIND', None, [target]],
    ]
    return use.service if ops == expected else None
