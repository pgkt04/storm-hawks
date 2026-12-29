"""One image resource load and one guest class registration. No window or callback grant."""
import hashlib
import struct

import abi
from emit import BASE, bounds, require
import typed_windows


OWNER = 0x4014b0
CALLS = {0x4014fb: (0x8a4844, 'USER32.dll!LoadCursorA', 'load_cursor'),
         0x401531: (0x8a484c, 'USER32.dll!RegisterClassA', 'register_class')}
WINDOWS = (
    (0x694e1b, 0x694e24, 5, '38297f91c0a9d62a5fb97e18fb3c9541ac4f8fc1c8457ce987dcdf47fb1eeb02',
     bytes.fromhex('0808080808'), '5499e3ae112763d6a01e5fb343b2eaf46a29fc4ab89bae9f53074ee6b301b63c'),
    (OWNER, 0x40153a, 42, '2bc18ac13393ec71e238eaba330be3cba6ea074bff20b9a766a3956b660d2643',
     bytes.fromhex('080808040808080808040404080804080808040404040408040404040408'),
     '5b7046cf36a41f84095afd38a86959c0c4e936df6fa32313a62bdccc897f9d24'),
)


def collect(export, image, layout, imports, denied):
    for start, end, owner, digest in (
        (0x694e1b, 0x694e29, 0x694ce9, 'd1d0b8c284e2233f92bba132816b96bce4db42decea03593b94cf66e1a347eb4'),
        (OWNER, 0x401540, OWNER, '583dcf29c03550852c569f7bcaef900d4bf52d031cda4c8c28669b139a2535d7'),
    ):
        require(owner not in layout.thunks and all(layout.owner(v) == owner and v not in denied for v in range(start, end))
                and hashlib.sha256(image[start-BASE:end-BASE]).hexdigest() == digest, 'WinMain call window')
    require(all(layout.owner(pc) == 0x401080 and image[pc-BASE] == 0xc3 for pc in (0x401287, 0x4012a1)),
            'unreviewed command returns')
    # Pointer identity only. Its target remains absent from all callback/edge permissions.
    require(bounds(layout.rows[0x4012b0]) == [(0x4012b0, 0x401497)] and
            image[0x4a694c:0x4a6950] == b'App\0', 'window class identity')
    optional = struct.unpack_from('<I', image, 0x3c)[0] + 24
    require(struct.unpack_from('<II', image, optional + 112) == (0x676000, 0x2b78) and
            hashlib.sha256(image[0x655000:0x657b78]).hexdigest() ==
            'f96419c7ce6f22b2d40f8debc5d1b119c1a4a47ee4cfba4803e069ec941e2193', 'cursor directory')
    typed_windows.verify(export, WINDOWS)
    require(all(imports.get(slot) == symbol for slot, symbol, _ in CALLS.values()), 'window import identity')
    return {pc: (slot, name) for pc, (slot, _, name) in CALLS.items()}


def match(approved, row, owner, image, layout, widths):
    pc = row[0]
    if owner != OWNER or pc not in approved or widths != b'\x08':
        return None
    slot, service = approved[pc]
    return abi.match(image, row, layout, {slot: service})
