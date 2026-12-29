"""The zero-argument current-thread value at one direct IAT call, not a handle API."""
from hashlib import sha256

import typed_windows

BASE = 0x400000
OWNER, PC, SLOT = 0x626a30, 0x626a39, 0x8a4078
SERVICE = 'current_thread'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
BAND = '4a1c466bbef7120387bb35b05949912ec3a7f4bb08335a18cc7d6b09dec74244'
_LEDGER = ('pc\towner\tresume\tslot\tservice\n'
           f'{PC:#x}\t{OWNER:#x}\t{PC+6:#x}\t{SLOT:#x}\t{SERVICE}\n').encode('ascii')

# Entire ordinary parent bodies; callee through the *stopped* affinity call.
# The other slot reference is a load in unowned text, never a second call.
_WINDOWS = (
    (0x6269e1, 0x6269e1, 1, '71d769a3ea75c8cbce25e0140a4c95f851fae0eb4050342edcb7626a0ba46b9b', b'', BAND),
    (OWNER, 0x626a40, 9, '5f8b86707f81a2fd537f234f7534d0511dd44a6fea1d8bfd990790ae7cf9440d', b'\x08' * 8, BAND),
    (0x626b20, 0x626b4f, 11, 'b26a87f8c5e49a986c6491385f5607f70db776957007ea689dfbc4aa11737a96', b'\x08' * 3, BAND),
    (0x626b50, 0x626bca, 30, 'd7d7284d1c68aa1628d869658576b094c6be97fec90d62550258f17f6122a241',
     bytes.fromhex('080404040404040808'), BAND),
)
# Non-thunk owner, exclusive end, required straight bytes from entry. The
# literal 1 below is pre-pushed for affinity, NOT consumed by current_thread.
_FRAMES = (
    (OWNER, 0x626b19, bytes.fromhex('83ec28 53 55 56 57 6a01 ff1578408a00 50 ff157c408a00')),
    (0x626b20, 0x626b50, bytes.fromhex('b801000000 8405b87ca600 7517 0905b87ca600 e8f8feffff a3b07ca600')),
    (0x626b50, 0x626bcb, bytes.fromhex('b801000000 83ec08 8405c87ca600 7561 0905c87ca600 '
                                       '8405b87ca600 7516 0905b87ca600 e8b7feffff a3b07ca600')),
)


def _frames(image, layout):
    for entry, end, prefix in _FRAMES:
        row = layout.rows.get(entry)
        if (row is None or row['thunk'] != '0' or entry in layout.thunks or
                row['inclusive_ranges'] != f'{entry:08x}-{end-1:08x}' or
                not image.startswith(prefix, entry-BASE) or
                any(layout.owner(v) != entry for v in range(entry, end))):
            return False
    return True


def collect(export, image, layout, imports, denied, raw, expected):
    if raw != _LEDGER or sha256(raw).hexdigest() != expected:
        raise ValueError('unreviewed current-thread selection')
    if sha256(image).hexdigest() != IMAGE or not _frames(image, layout) or layout.owner(0x6269e1):
        raise ValueError('current-thread image, owners or setup')
    for slot, symbol in ((SLOT, 'KERNEL32.dll!GetCurrentThread'), (SLOT+4, 'KERNEL32.dll!SetThreadAffinityMask')):
        if [va for va, name in imports.items() if name == symbol] != [slot]:
            raise ValueError('current-thread import identity')
    if (any(v in denied for entry, end, _ in _FRAMES for v in range(entry, end)) or
            any(v in denied for v in range(SLOT, SLOT+8))):
        raise ValueError('current-thread policy conflict')
    typed_windows.verify(export, _WINDOWS)
    return {PC: (OWNER, SLOT, SERVICE)}


def _same(actual, expected):
    # bool/float operands otherwise compare equal to integers in nested lists.
    if type(actual) is not type(expected):
        return False
    if isinstance(expected, (list, tuple)):
        return len(actual) == len(expected) and all(map(_same, actual, expected))
    return actual == expected


def match(approved, row, owner, image, layout, widths):
    if type(row) not in (tuple, list) or len(row) != 4:
        return None
    pc, size, form, ops = row
    if (not _same(pc, PC) or not _same(owner, OWNER) or not _same(size, 6) or form != 'CALL' or
            widths != b'\x08' or not _same(approved.get(pc), (OWNER, SLOT, SERVICE)) or not _frames(image, layout)):
        return None
    esp, target = ['register', 16, 4], ['unique', 388864, 4]
    expected = [
        ['COPY', target, [['ram', SLOT, 4]]],
        ['INT_SUB', esp, [esp, ['const', 4, 4]]],
        ['STORE', None, [['space', 'ram', 0], esp, ['const', PC+6, 4]]],
        ['CALLIND', None, [target]],
    ]
    return SERVICE if _same(ops, expected) else None
