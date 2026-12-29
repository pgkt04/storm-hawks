"""Seven reviewed MSVCP80 numeric_limits<float> calls; no slot or arrival grant.

The generator supplies the sealed image, function map and PE-derived imports.
The windows cover the operand sources and the actual ST0 users, including both
pops after the second 0x898cb0 call. This does not admit constructor dispatch.
"""
import typed_windows


BASE = 0x400000
MAX, EPSILON = 0x8a4284, 0x8a42c8
PROVIDERS = {
    MAX: ('MSVCP80.dll!?max@?$numeric_limits@M@std@@SAMXZ', 'limits_max'),
    EPSILON: ('MSVCP80.dll!?epsilon@?$numeric_limits@M@std@@SAMXZ', 'limits_epsilon'),
}
CALLS = {
    0x598b77: (0x598680, MAX), 0x598b81: (0x598680, MAX), 0x59ebba: (0x59eba0, MAX),
    0x82058a: (0x81fe60, EPSILON), 0x824b75: (0x824900, EPSILON),
    0x898cb1: (0x898cb0, MAX), 0x898cba: (0x898cb0, MAX),
}
OWNERS = frozenset(owner for owner, _ in CALLS.values())
BANDS = {
    0x590000: '61bf46775b5b1b930bb749877238ed7c2adf31ccd70880c056e5e7292b545195',
    0x820000: '1705b71e4a203540346cb1a1cf4ef52f22dad4115b8047d33d9e321eb89c23fb',
    0x890000: '8582f449e6e56ce6c6fb030e6f952deccde5015387a483d28d79a9b8bb498192',
}
# owner, first/last instruction starts, count, typed rows SHA, selectors, guest bytes
WINDOWS = (
    (0x598680, 0x598b43, 0x598b95, 18, '7cda7c5afbc95bee08549666fecdcb04aa2a0d5527dcba3bc0a1b5168b38ec10',
     '0404040404040404040408040804040404',
     '8b95b40000008b85bc0000008b8dc00000008bb5b00000008bbdb8000000895424248b95c40000008944242c894c2430'
     '89542434ff1584428a00d95c2424ff1584428a008b442424d9e08b4c242cd95c24308b542430'),
    (0x59eba0, 0x59eba0, 0x59ebcf, 17, 'a4a3336fbb51757ba80958a13eaa725c4588ecd45b0aa5d78dab7bd0858b33f2',
     '08080808080808040404', '51a1d0c2a50056576aff508bf1ff15f4408a00c605d4c2a50001ff1584428a00d95c2408'
     '8b76388b0e33d233ff3bce0f84c4000000'),
    (0x81fe60, 0x82057a, 0x82059a, 10, 'fc684b716ab37cbae0dd85e87a69698bc3a77fbbb383051f9d6c392c6ff5728d',
     '0404040804', 'f30f11442450d9442450d9e1d95c2418ff15c8428a00d9442418d9c9dff1ddd87702'),
    (0x824900, 0x824b5a, 0x824b85, 12, '4484852d61e4dec685aa264c46f92c5bded634caea421d9f5baaa51ea9aba038',
     '040404040804', '83c410898ba8000000d983b8000000d8a3bc000000d9e1d95c2430ff15c8428a00d9442430d9c9dff1ddd87735'),
    (0x898cb0, 0x898cb0, 0x898cd0, 9, '830c919bca67077962c0f8644f9093f3cd94bbfb1f486cc491ed158ea2d42a17',
     '08080408040808', '51ff1584428a00d91c24ff1584428a00d90424d91da0b5a600d91da4b5a60059c3'),
)


def collect(export, image, layout, imports, denied):
    if any(imports.get(slot) != symbol for slot, (symbol, _) in PROVIDERS.items()):
        raise ValueError('numeric_limits: import identity')
    for owner, start, _, _, _, _, code in WINDOWS:
        raw = bytes.fromhex(code)
        if (owner in layout.thunks or owner in denied or layout.owner(owner) != owner or
                any(layout.owner(v) != owner or v in denied for v in range(start, start + len(raw))) or
                image[start - BASE:start - BASE + len(raw)] != raw):
            raise ValueError(f'numeric_limits: caller window {start:#x}')
    typed_windows.verify(export, ((first, last, count, digest, bytes.fromhex(widths), BANDS[first & ~65535])
                                  for _, first, last, count, digest, widths, _ in WINDOWS))
    return CALLS.copy()


def match(approved, row, owner, image, layout, widths):
    pc, size, form, ops = row
    site = CALLS.get(pc)
    if (not site or approved.get(pc) != site or site[0] != owner or owner in layout.thunks or
            size != 6 or form != 'CALL' or widths != b'\x08' or
            layout.owner(pc) != owner or layout.owner(pc + 6) != owner):
        return None
    slot = site[1]
    if image[pc - BASE:pc - BASE + 6] != b'\xff\x15' + slot.to_bytes(4, 'little'):
        return None
    tmp, esp = ['unique', 388864, 4], ['register', 16, 4]
    expected = [['COPY', tmp, [['ram', slot, 4]]],
                ['INT_SUB', esp, [esp, ['const', 4, 4]]],
                ['STORE', None, [['space', 'ram', 0], esp, ['const', pc + 6, 4]]],
                ['CALLIND', None, [tmp]]]
    return PROVIDERS[slot][1] if ops == expected else None
