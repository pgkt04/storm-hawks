"""One checked memmove_s use under an exact prior append and allocation history."""
from hashlib import sha256

import abi
from emit import BASE, require
import typed_windows

SITE, OWNER, SLOT = 0x7b2822, 0x7b2800, 0x8a465c
SYMBOL = 'MSVCR80.dll!memmove_s'
# Owner, first/last instruction starts, limit, rows, byte hash, IR hash, selector widths.
WINDOWS = (
    (0x6236e0, 0x6237d4, 0x6237e6, 0x6237eb, 10,
     'a0513eebeec7b4133571589b3d035f96b87ee79a5c43b21b18059740630b26cc',
     '3f16fc44ff5f3e6436c294deb9ebde2e1d75804c36382048759214388beae914', '04040808080408080808'),
    (0x6234c0, 0x623536, 0x623572, 0x623577, 26,
     'cb87a443e0cdc3cf7544c585f4e80674e3cbbad48e5a9965d1a5f40f4c7171dd',
     '18dc141f1bf7b9c278bfeb71f159967fa7f02f7bb4e01a97ebe530dde2af4a92', '0404040404040408080808'),
    (0x622070, 0x622070, 0x62212f, 0x622134, 80,
     'e783cd17e9cc34cb8da96295390952a3ae76fc668acf31da6f10e2ebc9279006',
     '36153a6f9d20cf00348a8e035384f992a5cd470939498b82abcdbf9c568984d1',
     '040808040404080404040804080404080808040408080808'),
    (OWNER, OWNER, 0x7b282e, 0x7b2831, 18,
     'b6e6803f3b374b7cf9feb6634b7b54a59a964b8fd42389387ca68edfac73bfd6',
     '3bedbf4a45bcf96cb841965292cf45d47f6bce06c43f39f7565e2807a9503318', '0404040808080808080808'),
)
BANDS = {0x620000: '4a1c466bbef7120387bb35b05949912ec3a7f4bb08335a18cc7d6b09dec74244',
         0x7b0000: 'db74cdf9cc98efdf47ff43178aa2b17609cdfdc0d485945362963c1bf4627081'}


def collect(export, image, layout, imports, denied):
    require(imports.get(SLOT) == SYMBOL, 'move provider')
    for owner, start, _, end, _, pin, *_ in WINDOWS:
        require(owner not in layout.thunks and all(layout.owner(pc) == owner and pc not in denied
                for pc in range(start, end)) and sha256(memoryview(image)[start-BASE:end-BASE]).hexdigest() == pin,
                'move caller window')
    typed_windows.verify(export, ((first, last, count, graph, bytes.fromhex(widths), BANDS[first & ~65535])
                                  for _, first, last, _, count, _, graph, widths in WINDOWS))
    return {SITE: 'move_secure'}


def match(approved, row, owner, image, layout, widths):
    if row[0] != SITE or owner != OWNER or widths != b'\x08' or SITE not in approved:
        return None
    return abi.match(image, row, layout, {SLOT: approved[SITE]})
