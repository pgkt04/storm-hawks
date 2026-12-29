"""W21 generator certificate: exactly three WINMM period CALL sites, never whole IAT slots.

collect() consumes generate.emit's already sealed image, layout and PE-derived imports.
match() takes the selector slice passed to Compiler.instruction. A name is permission
only to select the guarded *synthetic* service; it is NOT a live caller, argument,
clock, begin/end or retirement receipt. Do not install these slots in abi.table().
"""
from hashlib import sha256
from typing import NamedTuple

import typed_windows


BASE = 0x400000
WINMAIN, CONFIG, CRT = 0x4014b0, 0x42b310, 0x694ce9
BEGIN, END = 0x8a48d8, 0x8a48dc


class Use(NamedTuple):
    owner: int
    slot: int
    symbol: str
    service: str


CALLS = {
    0x4015e8: Use(WINMAIN, BEGIN, 'WINMM.dll!timeBeginPeriod', 'period_begin'),
    0x4016c4: Use(WINMAIN, END, 'WINMM.dll!timeEndPeriod', 'period_end'),
    0x42b3c5: Use(CONFIG, BEGIN, 'WINMM.dll!timeBeginPeriod', 'period_begin'),
}
# Required outermost-first CALL site/target/resume; not an alternative root grant.
WINMAIN_CHAIN = ((0x694e24, WINMAIN, 0x694e29),)
CALLER_CHAINS = {WINMAIN: WINMAIN_CHAIN, CONFIG: WINMAIN_CHAIN + ((0x401600, CONFIG, 0x401605),)}

# Frozen literal byte spans (exclusive limit), exact decoded JSONL (inclusive last
# start) and corresponding LOAD/STORE space selectors, independently compressed
# export members. Exclude the unowned alignment gap 40165a..401660. Bind both
# main exits, the config return and all normal caller cleanup. No body is lowered.
BANDS = {
    0x400000: '5b7046cf36a41f84095afd38a86959c0c4e936df6fa32313a62bdccc897f9d24',
    0x420000: 'f86853f1860817719f4acb5b67f2c0a7a2b1e1df384a2e0f0ea0a4f3fb9dbb88',
    0x690000: '5499e3ae112763d6a01e5fb343b2eaf46a29fc4ab89bae9f53074ee6b301b63c',
    0x810000: 'd0b45dc44f9421e46e25abf41d431248503385943b6b97d150032085327a3d91',
}


class Window(NamedTuple):
    owner: int
    first: int
    last: int
    limit: int
    count: int
    raw: str
    graph: str
    selectors: str


WINDOWS = (
    Window(CRT, 0x694e1b, 0x694e24, 0x694e29, 5,
           'd1d0b8c284e2233f92bba132816b96bce4db42decea03593b94cf66e1a347eb4',
           '38297f91c0a9d62a5fb97e18fb3c9541ac4f8fc1c8457ce987dcdf47fb1eeb02', '0808080808'),
    Window(WINMAIN, WINMAIN, 0x401658, 0x40165a, 132,
           'cc3531fa6d826ef34aa72df429e529ba3a33245ef3d1d82f38691585e6d153f5',
           'e2fa15b608d7ebce4940f8751c921eb7650fc35949b7de53256cbeba2f937117',
           '080808040808080808040404080804080808040404040408040404040408080808080808080808080808080808080808'
           '080408080408080808080808080808080808080808080808080808040808080408080804080404080808080808'),
    Window(WINMAIN, 0x401660, 0x4016e0, 0x4016e3, 44,
           'fffb796d5a45711177b57e184e9f0ec9050010a6af38c8d572c0df66940ed26c',
           '3be4559e32abe4d122c1d894346da15d30aaf7839ba23495f85caac192fee789',
           '080808080808040808080808080808040808080404080808080808'),
    Window(CONFIG, CONFIG, 0x42b3d1, 0x42b3d7, 50,
           '2e8ecfdfc9a4596a58ea4f14c81c82ec1b1ce315e2f557f127041b153e896ec6',
           '39a67026da97c739e993033b765104daedd3954a3fe3086418864054ed98f38a',
           '080804080808080808040404040404040404040404040804040404040404040408040404080804'),
    Window(CONFIG, 0x42b68d, 0x42b6a2, 0x42b6a5, 10,
           '83eb441a4f742412c816e8a3c9e24bb9720a304e9d78ecaeca994d906b14ed76',
           '36d2fe16a56f1b7cc41e05bd57a9582f4d36cc8229b919ba77dd6f7b02130f82', '0404080808080808'),
    Window(0x811b80, 0x811b80, 0x811bb6, 0x811bb7, 17,
           '00b69647eb096fd7b6b35017bca089964cf0f15054c839a3a5a9970bbb3f6eed',
           '072c4444181d985e1b809e21a524a7d8229d37c58a3a1a2b946408c61568fa09', '0808040404040408'),
    Window(0x42a250, 0x42a250, 0x42a2f3, 0x42a2f4, 52,
           '8a65692d8b02008c3a009cc57ade7a26f45011aca3f27da27ba7b315a2c3cd71',
           'e09d8e3512500003839a587ff353d227088b720e8e148504aed9175b9b7a1b21',
           '0808040808080808040404080408080408040408040408080804080408080404040408080808'),
    Window(0x42acf0, 0x42aff5, 0x42aff5, 0x42aff8, 1,
           'e598d0c3ba86d917b177d7adde0556aa99bc355543c57aee0a3e50b684dd7e99',
           'cfd5367105e0603bbebe42def7365263898fdea284f6c9e50bdfdb6d9f99380c', '08'),
    Window(0x42f170, 0x42f341, 0x42f341, 0x42f344, 1,
           '1d10894625976bca9d8906f3ecf1e766b94e9219ec3bf1c30e02feea5e18e45a',
           '956e5f363967fefc8193c7af5f3e9b8bb8f470414a43263b3120acd1790ff080', '08'),
)


def collect(export, image, layout, imports, denied):
    """Fail closed as a unit on evidence drift; return a site map, not a slot map."""
    for w in WINDOWS:
        if w.owner in layout.thunks or any(layout.owner(v) != w.owner or v in denied
                                            for v in range(w.first, w.limit)):
            raise ValueError(f'period owner/boundary {w.first:#x}')
        if sha256(memoryview(image)[w.first - BASE:w.limit - BASE]).hexdigest() != w.raw:
            raise ValueError(f'period instruction bytes {w.first:#x}')
    # The extent immediately beyond the direct caller and the typed IAT call is
    # material too: do not bind a call whose fallthrough lost its owner.
    if layout.owner(0x694e29) != CRT or 0x694e29 in denied:
        raise ValueError('period CRT resume')
    if any(imports.get(u.slot) != u.symbol for u in CALLS.values()) or (
            imports.get(0x8a48e0) != 'WINMM.dll!timeGetTime'):
        raise ValueError('period import identity')
    typed_windows.verify(export, ((w.first, w.last, w.count, w.graph, bytes.fromhex(w.selectors),
                                   BANDS[w.first & ~65535]) for w in WINDOWS))
    return CALLS.copy()


def match(approved, row, owner, image, layout, widths):
    """Compiler.instruction predicate for *this* row, including its sidecar width."""
    pc, size, form, ops = row
    use = CALLS.get(pc)
    if (use is None or approved.get(pc) != use or use.owner != owner or owner in layout.thunks or
            layout.owner(pc) != owner or size != 6 or layout.owner(pc + size) != owner or
            form != 'CALL' or widths != b'\x08' or
            image[pc - BASE:pc - BASE + 6] != b'\xff\x15' + use.slot.to_bytes(4, 'little')):
        return None
    tmp = ['unique', 388864, 4]
    sp = ['register', 16, 4]
    graph = [
        ['COPY', tmp, [['ram', use.slot, 4]]],
        ['INT_SUB', sp, [sp, ['const', 4, 4]]],
        ['STORE', None, [['space', 'ram', 0], sp, ['const', pc + 6, 4]]],
        ['CALLIND', None, [tmp]],
    ]
    return use.service if ops == graph else None
