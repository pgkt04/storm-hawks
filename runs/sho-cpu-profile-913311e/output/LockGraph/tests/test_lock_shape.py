"""Invented instruction records at synthetic PCs. Only literal structure is compared."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
from emit import Refuse, TEXT
from lock_shape import lower


PC = 0x520100


def c(value, width=4):
    return ('const', value, width)


def r(offset, width=4):
    return ('register', offset, width)


def u(offset, width=4):
    return ('unique', offset, width)


def op(code, destination, *inputs):
    return (code, destination, inputs)


def cases():
    ptr, word = u(26112), u(41728)
    low, count, odd = u(301056), u(301312, 1), u(301568, 1)
    snapshot, diff, total = u(1438208), u(1438720), u(1452288)
    cf, pf, zf, sf, of = (r(n, 1) for n in (512, 514, 518, 519, 523))
    mem = ('space', 'ram', 0)
    read, write = op('LOAD', word, mem, ptr), op('STORE', None, mem, ptr, word)
    addr = op('INT_ADD', ptr, r(4), c(4))
    start, end = op('CALLOTHER', None, c(17)), op('CALLOTHER', None, c(18))
    parity = (op('POPCOUNT', count, low), op('INT_AND', odd, count, c(1, 1)),
              op('INT_EQUAL', pf, odd, c(0, 1)))
    add = (start, addr, read, op('INT_CARRY', cf, word, c(1)),
           read, op('INT_SCARRY', of, word, c(1)), read, op('INT_ADD', word, word, c(1)), write,
           read, op('INT_SLESS', sf, word, c(0)), read, op('INT_EQUAL', zf, word, c(0)),
           read, op('INT_AND', low, word, c(255)), *parity, end)
    xadd = (start, addr, read, op('INT_CARRY', cf, word, r(0)),
            read, op('INT_SCARRY', of, word, r(0)), read, op('INT_ADD', total, word, r(0)),
            read, op('COPY', r(0), word), op('COPY', word, total), write,
            op('INT_SLESS', sf, total, c(0)), op('INT_EQUAL', zf, total, c(0)),
            op('INT_AND', low, total, c(255)), *parity, end)
    cmpxchg = (addr, start, read, op('COPY', snapshot, word), op('INT_LESS', cf, r(0), snapshot),
               op('INT_SBORROW', of, r(0), snapshot), op('INT_SUB', diff, r(0), snapshot),
               op('INT_SLESS', sf, diff, c(0)), op('INT_EQUAL', zf, diff, c(0)),
               op('INT_AND', low, diff, c(255)), *parity, op('CBRANCH', None, c(3), zf),
               op('COPY', r(0), snapshot), op('BRANCH', None, c(3)), op('COPY', word, r(8)), write, end)
    for form, raw, graph, n in (('ADD.LOCK', 'f0 83 41 04 01', add, 7),
                                ('XADD.LOCK', 'f0 0f c1 41 04', xadd, 5),
                                ('CMPXCHG.LOCK', 'f0 0f b1 51 04', cmpxchg, 2)):
        yield (PC, 5, form, graph), bytes.fromhex(raw), b'\x04' * n


def replace(tree, before, after):
    if tree == before:
        return after
    if type(tree) is tuple:
        return tuple(replace(item, before, after) for item in tree)
    return tree


def corrupt(node):
    """One occurrence only; even two uses of the exact same LOAD are separate evidence."""
    if type(node) is tuple:
        for i, item in enumerate(node):
            for changed in corrupt(item):
                yield (*node[:i], changed, *node[i + 1:])
    elif type(node) is int:
        yield node + 1
        yield float(node)  # Python equality alone would accept this impostor.
        if node in (0, 1):
            yield bool(node)
    elif type(node) is str:
        yield node + '!'
    else:  # null output of a STORE, userop or branch
        yield r(0)


class LockedShapes(unittest.TestCase):
    def test_three_distinct_translations_independent_of_site(self):
        bodies = set()
        for row, raw, widths in cases():
            body = tuple(lower(row, raw, widths))
            self.assertEqual(body, tuple(lower((TEXT[1] - 5, *row[1:]), raw, widths)))
            bodies.add(body)
        self.assertEqual(len(bodies), 3)

    def test_every_typed_use_def_and_output(self):
        for row, raw, widths in cases():
            for graph in corrupt(row[3]):
                with self.assertRaises(Refuse):
                    lower((*row[:3], graph), raw, widths)

    def test_order_and_multiplicity_including_both_fences(self):
        for row, raw, widths in cases():
            graph = row[3]
            for i in range(len(graph)):
                invalid = [graph[:i] + graph[i + 1:], graph[:i] + (graph[i],) + graph[i:]]
                if i + 1 < len(graph):
                    invalid.append(graph[:i] + (graph[i + 1], graph[i]) + graph[i + 2:])
                for changed in invalid:
                    with self.assertRaises(Refuse):
                        lower((*row[:3], changed), raw, widths)

    def test_selector_identity_and_independent_sidecar(self):
        for row, raw, widths in cases():
            for bad in (None, bytearray(widths), widths[:-1], widths + b'\x04', b''):
                with self.assertRaises(Refuse):
                    lower(row, raw, bad)
            for i in range(len(widths)):
                with self.assertRaises(Refuse):
                    lower(row, raw, widths[:i] + b'\x08' + widths[i + 1:])
            for selector in (c(417), ('ram', 417, 4), ('space', 'register', 0), ('space', 'ram', False)):
                with self.assertRaises(Refuse):
                    lower((*row[:3], replace(row[3], ('space', 'ram', 0), selector)), raw, widths)

    def test_coherent_unwitnessed_operands_and_temporaries(self):
        for row, raw, widths in cases():
            # Move the EA base from ECX to EDX in BOTH the bytes and the graph.
            k = 2 if row[2] == 'ADD.LOCK' else 3
            changed = raw[:k] + bytes([raw[k] + 1]) + raw[k + 1:]
            with self.assertRaises(Refuse):
                lower((*row[:3], replace(row[3], r(4), r(8))), changed, widths)
            # Move the EA displacement in both. Other const:4 nodes (such as
            # relative branch displacements) remain intact.
            changed = raw[:k + 1] + b'\xf8' + raw[k + 2:]
            with self.assertRaises(Refuse):
                lower((*row[:3], replace(row[3], c(4), c(0xfffffff8))), changed, widths)
            # Coherent temp renaming or narrowing still isn't this typed m32 graph.
            for substitute in (u(4096), u(41728, 1), u(26112), r(12)):
                with self.assertRaises(Refuse):
                    lower((*row[:3], replace(row[3], u(41728), substitute)), raw, widths)
            if row[2] == 'ADD.LOCK':
                with self.assertRaises(Refuse):
                    lower((*row[:3], replace(row[3], c(1), c(0xffffffff))), raw[:-1] + b'\xff', widths)

    def test_local_branch_targets_not_addresses_or_exit_edges(self):
        row, raw, widths = tuple(cases())[-1]
        graph = row[3]
        for i, code in ((13, 'CBRANCH'), (15, 'BRANCH')):
            for target in (c(2), c(4), c(6), c(0xfffffffd), ('ram', PC + 5, 4)):
                changed = op(code, None, target, *graph[i][2][1:])
                with self.assertRaises(Refuse):
                    lower((*row[:3], (*graph[:i], changed, *graph[i + 1:])), raw, widths)
        # Inverting both register arms is not equivalent to the exported ZF branch.
        with self.assertRaises(Refuse):
            lower((*row[:3], (*graph[:14], graph[16], graph[15], graph[14], *graph[17:])), raw, widths)

    def test_extent_prefix_group_and_decoy_grammars(self):
        for row, raw, widths in cases():
            for altered in (raw[1:], b'\x66' + raw, b'\x67' + raw, raw + b'\x90', bytearray(raw),
                            b'\xf3' + raw[1:], b'\xf0\x0f\xb1\xc0\x04'):
                with self.assertRaises(Refuse):
                    lower((PC, len(altered), *row[2:]), altered, widths)
            for col in range(len(raw)):
                with self.assertRaises(Refuse):
                    lower(row, raw[:col] + bytes([raw[col] ^ 1]) + raw[col + 1:], widths)
            for badrow in ((True, *row[1:]), (TEXT[1] - 4, *row[1:]), (TEXT[0] - 1, *row[1:]),
                           (PC, 5.0, *row[2:]), (PC, 5, row[2].split('.')[0], row[3]), row[:3]):
                with self.assertRaises(Refuse):
                    lower(badrow, raw, widths)
            for decoy, other_raw, _ in cases():
                if decoy[2] != row[2]:
                    with self.assertRaises(Refuse):
                        lower(row, other_raw, widths)
                    with self.assertRaises(Refuse):
                        lower((*decoy[:3], row[3]), other_raw, widths)


if __name__ == '__main__':
    unittest.main()
