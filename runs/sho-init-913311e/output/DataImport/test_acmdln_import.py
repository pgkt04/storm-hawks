"""Synthetic PE32 bytes only. Usage: python -I -B test_acmdln_import.py REPO"""
import copy
import struct
import sys
import unittest
from pathlib import Path

REPO = Path(sys.argv.pop(1)).resolve()
sys.path[:0] = [str(Path(__file__).resolve().parent), str(REPO / 'tools/offline')]
import acmdln_import as sut
from pe_imports import Image

BASE, TEXT, DATA = 0x10000000, 0x1000, 0x2000
IAT = DATA + 0x100
PC = BASE + TEXT + 0x10
TMP = ['unique', 0x80, 4]
GOOD = (('MSVCR80.dll', ('_wcmdln', '_acmdln')),)


def image(modules=GOOD, *, flags=0x40000040, slot_index=1, load=b'\xa1', use=b'\x8b\x30', extra=b'', iat_size=None):
    """One code and one import section; all IATs are contiguous from IAT."""
    data = bytearray(0x400)
    names, slot = 0x200, 0
    for m, (module, symbols) in enumerate(modules):
        thunks = []
        for symbol in symbols:
            thunks.append(DATA + names)
            data[names:names + len(symbol) + 3] = b'\0\0' + symbol.encode() + b'\0'
            names += len(symbol) + 4 & ~1
        raw = struct.pack(f'<{len(thunks) + 1}I', *thunks, 0)
        lookup, address = 0x180 + slot * 4, 0x100 + slot * 4
        data[lookup:lookup + len(raw)] = data[address:address + len(raw)] = raw
        struct.pack_into('<5I', data, m * 20, DATA + lookup, 0, 0, DATA + names, DATA + address)
        data[names:names + len(module) + 1] = module.encode() + b'\0'
        names += len(module) + 2 & ~1
        slot += len(thunks) + 1
    code = bytearray(0x200)
    body = load + struct.pack('<I', BASE + IAT + slot_index * 4) + use
    code[0x10:0x10 + len(body)] = body
    code[0x40:0x40 + len(extra)] = extra
    head = bytearray(0x200)
    head[:2] = b'MZ'
    struct.pack_into('<I', head, 60, 0x40)
    head[0x40:0x44] = b'PE\0\0'
    struct.pack_into('<HHIIIHH', head, 0x44, 0x14c, 2, 0, 0, 0, 224, 0x102)
    opt = 0x58
    struct.pack_into('<H', head, opt, 0x10b)
    struct.pack_into('<I', head, opt + 28, BASE)
    struct.pack_into('<II', head, opt + 56, 0x3000, 0x200)
    struct.pack_into('<I', head, opt + 92, 16)
    struct.pack_into('<II', head, opt + 96 + 8, DATA, 20 * (len(modules) + 1))
    struct.pack_into('<II', head, opt + 96 + 96, IAT, slot * 4 if iat_size is None else iat_size)
    for i, (name, rva, size, raw, mode) in enumerate(((b'.text', TEXT, 0x200, 0x200, 0x60000020),
                                                      (b'.rdata', DATA, 0x400, 0x400, flags))):
        at = opt + 224 + i * 40
        head[at:at + len(name)] = name
        struct.pack_into('<IIII', head, at + 8, size, rva, size, raw)
        struct.pack_into('<I', head, at + 36, mode)
    return Image(bytes(head + code + data))


def rows(slot_index=1, target=24):
    return [[PC, 5, 'MOV', [['COPY', ['register', 0, 4], [['ram', BASE + IAT + slot_index * 4, 4]]]]],
            [PC + 5, 2, 'MOV', [['LOAD', TMP, [sut.RAM, ['register', 0, 4]]],
                                ['COPY', ['register', target, 4], [TMP]]]]]


def owner(_):
    return PC


class Match(unittest.TestCase):
    def refuse(self, why, pe=None, listing=None, owners=owner):
        with self.assertRaisesRegex(sut.Refuse, f'^{why}$'):
            sut.match(listing or rows(), pe or image(), owners)

    def test_exact_pair_is_position_independent_metadata(self):
        found = sut.match(rows(), image(), owner)
        self.assertEqual((found['pc'], found['resume'], found['slot'], found['owner']),
                         (PC, PC + 5, BASE + IAT + 4, PC))
        # A different consumer register is still a dereference of the same cell.
        self.assertTrue(sut.match(rows(target=4), image(use=b'\x8b\x08'), owner))

    def test_other_or_ambiguous_imports(self):
        self.refuse('not-direct-eax-load', image(slot_index=0), rows(slot_index=0))
        for modules in ((('MSVCR80.dll', ('_wcmdln', '__p__acmdln')),), (('MSVCR80.dll', ('_wcmdln', '_ACMDLN')),),
                        (('MSVCR80.dll', ('_acmdln', '_acmdln')),),
                        (*GOOD, ('msvcrt.dll', ('_acmdln',)))):
            self.refuse('import-count', image(modules))
        for module in ('msvcrt.dll', 'MSVCR80D.dll', 'msvcr80.dll'):
            self.refuse('import-identity', image(((module, ('_wcmdln', '_acmdln')),)))

    def test_iat_must_be_read_only_and_contain_slot(self):
        self.refuse('slot-not-read-only', image(flags=0xc0000040))
        self.refuse('slot-not-read-only', image(flags=0x60000020))
        self.refuse('slot-outside-iat', image(iat_size=4))

    def test_register_alias_and_second_reference(self):
        slot = struct.pack('<I', BASE + IAT + 4)
        # MOV ECX,slot / a second A1 / a stored table word at an odd address.
        for extra in (b'\xb9' + slot, b'\xa1' + slot, b'\x90' + slot):
            self.refuse('other-slot-reference', image(extra=extra))
        through = rows()
        through[0][3] = [['LOAD', ['register', 0, 4], [sut.RAM, ['register', 4, 4]]]]
        self.refuse('not-direct-eax-load', listing=through)
        ecx = rows()
        ecx[0][3][0][1] = ['register', 4, 4]
        self.refuse('not-direct-eax-load', listing=ecx)
        partial = rows()
        partial[0][3][0][1:] = [['register', 0, 2], [['ram', BASE + IAT + 4, 2]]]
        self.refuse('not-direct-eax-load', listing=partial)

    def test_bytes_and_pcode_must_agree(self):
        self.refuse('load-bytes', image(load=b'\xa3'))
        self.refuse('dereference-bytes', image(use=b'\xff\xd0'))
        self.refuse('dereference-bytes', image(use=b'\x8b\x31'))
        self.refuse('dereference-pcode', image(use=b'\x8b\x38'))
        call = rows()
        call[1][2] = 'CALL'
        self.refuse('no-adjacent-dereference', listing=call)
        apart = rows()
        apart[1][0] += 1
        self.refuse('no-adjacent-dereference', listing=apart)
        copied = copy.deepcopy(rows())
        copied[1][3][0][2][1] = ['register', 4, 4]
        self.refuse('dereference-pcode', listing=copied)
        self.refuse('row-count', listing=rows()[:1])

    def test_unowned_or_split_body(self):
        self.refuse('owner', owners=lambda _: 0)
        self.refuse('owner', owners=lambda va: PC if va < PC + 5 else PC + 5)


if __name__ == '__main__':
    unittest.main()
