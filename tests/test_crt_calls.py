"""An FF15 matching a permitted slot still needs the precise call and return graph."""
from copy import deepcopy
from pathlib import Path
import sys
from types import SimpleNamespace
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import crt_calls


class CrtCalls(unittest.TestCase):
    def test_noncanonical_or_cross_family_call(self):
        owner, pc = 0x401020, 0x401030
        tmp, sp = ['unique', 388864, 4], ['register', 16, 4]
        for service, slot in [('c_allocate', 0x8a45bc), ('aligned_allocate', 0x8a4624)]:
            with self.subTest(service=service):
                layout = SimpleNamespace(owner=lambda v: owner, thunks=set())
                data = bytes(pc-0x400000) + b'\xff\x15' + slot.to_bytes(4, 'little')
                row = [pc, 6, 'CALL', [
                    ['COPY', tmp, [['ram', slot, 4]]],
                    ['INT_SUB', sp, [sp, ['const', 4, 4]]],
                    ['STORE', None, [['space', 'ram', 0], sp, ['const', pc + 6, 4]]],
                    ['CALLIND', None, [tmp]]]]
                approval = {pc: (owner, slot, service)}

                def recognize(graph, allowed=approval, widths=b'\x08'):
                    return crt_calls.match(allowed, graph, owner, data, layout, widths)

                self.assertEqual(recognize(row), service)
                self.assertIsNone(recognize(row, {}))
                other = 'c_allocate' if service == 'aligned_allocate' else 'aligned_allocate'
                self.assertIsNone(recognize(row, {pc: (owner, slot, other)}))
                self.assertIsNone(recognize(row, widths=b'\x04'))
                for path, bad in [((1,), 6.0), ((3, 1, 2, 1, 1), 8), ((3, 2, 2, 0, 2), False),
                                  ((3, 2, 2, 2, 1), pc+5), ((3, 3, 2, 0), ['register', 0, 4])]:
                    mutated = deepcopy(row)
                    part = mutated
                    for key in path[:-1]:
                        part = part[key]
                    part[path[-1]] = bad
                    self.assertIsNone(recognize(mutated))
                layout.owner = lambda v: 0 if v == pc+6 else owner
                self.assertIsNone(recognize(row))


if __name__ == '__main__':
    unittest.main()
