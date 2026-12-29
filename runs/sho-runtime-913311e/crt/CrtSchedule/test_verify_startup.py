"""Negative controls: in-memory changes to one constant, byte or listing row must be rejected."""
import copy
import sys
import unittest
from pathlib import Path

HERE = Path(__file__).parent
sys.path.insert(0, str(HERE))
import verify_startup as v  # noqa: E402

IMAGE, LISTING, OWNERS, CONST = v.load(Path(sys.argv.pop(1)), HERE / 'startup_c.hpp')


def patched(va, xor=1):
    data = bytearray(IMAGE.data)
    rva = va - IMAGE.base
    start, offset = next((s, o) for size, s, _, o, _ in IMAGE.sections if s <= rva < s + size)
    data[offset + rva - start] ^= xor
    return v.Image(bytes(data))


class Controls(unittest.TestCase):
    def rejects(self, text, image=IMAGE, listing=LISTING, owners=OWNERS, const=CONST):
        with self.assertRaisesRegex(ValueError, text):
            v.check(image, listing, owners, const)

    def test_pinned_input_passes(self):
        v.check(IMAGE, LISTING, OWNERS, CONST)

    def test_every_table_byte(self):
        for va in range(*CONST['bounds']):
            self.rejects('table words', patched(va))

    def test_every_call_and_thunk_byte(self):
        for key in ('c', 'cpp'):
            site, thunk, _ = CONST[key]
            for va in range(site - 10, site + 7):
                self.rejects('call shape', patched(va))
            for va in range(thunk, thunk + 6):
                self.rejects('thunk bytes|import', patched(va))

    def test_callback_return(self):
        for index, (entry, site) in enumerate(CONST['slots']):
            if entry:
                self.rejects('return site', patched(site))
                self.rejects('EAX before', patched(site - 1))
                const = copy.deepcopy(CONST)
                const['slots'][index] = (entry, site - 2)
                self.rejects('return site', const=const)
                self.rejects('listing gap', listing={k: r for k, r in LISTING.items() if k != entry})
                self.rejects('owner', owners={k: r for k, r in OWNERS.items() if k != entry})

    def test_explicit_stack_access(self):
        for entry, _ in CONST['slots']:
            for register in v.STACK if entry else ():
                size, _, ops = LISTING[entry]
                row = [size, 'MOV', ops + [['COPY', ['register', 0, 4], [register]]]]
                self.rejects('explicit ESP or EBP', listing={**LISTING, entry: row})

    def test_swapped_helpers(self):
        self.rejects('call shape', const={**CONST, 'c': CONST['cpp'], 'cpp': CONST['c']})


unittest.main()
