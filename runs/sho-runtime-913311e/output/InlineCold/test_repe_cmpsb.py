"""Synthetic recognizer checks. usage: python -I -B test_repe_cmpsb.py REPO"""
import copy
import sys
import unittest
from pathlib import Path

REPO = Path(sys.argv.pop(1)).resolve()
sys.path[:0] = [str(Path(__file__).resolve().parent), str(REPO / 'tools/lift/integer')]
from emit import BASE, Refuse
import repe_cmpsb

VA = BASE + 0x1000


def image(code=b'\xf3\xa6'):
    return bytes(VA - BASE) + code + bytes(8)


def nodes(value, path=()):
    """Every scalar position in the P-Code tree."""
    if isinstance(value, list):
        for i, item in enumerate(value):
            yield from nodes(item, path + (i,))
    else:
        yield path, value


def replace(tree, path, value):
    tree = copy.deepcopy(tree)
    at = tree
    for key in path[:-1]:
        at = at[key]
    at[path[-1]] = value
    return tree


class Recognizer(unittest.TestCase):
    def refuse(self, row, data=None):
        with self.assertRaises(Refuse):
            repe_cmpsb.lower(row, VA, data or image())

    def test_self_branch(self):
        row = [VA, 2, 'CMPSB.REPE', repe_cmpsb.shape(VA)]
        self.assertEqual(repe_cmpsb.lower(row, 0x400800, image()),
                         'return branch(0x400800,0x401000,0x401002,op_CMPSB_REPE(m,0x401000));')

    def test_each_operand_is_pinned(self):
        ops = repe_cmpsb.shape(VA)
        for path, value in nodes(ops):
            others = [value + 1, float(value)] if type(value) is int else [str(value) + '_']
            if value in (0, 1):
                others.append(bool(value))
            for other in others:
                with self.subTest(path=path, other=other):
                    self.refuse([VA, 2, 'CMPSB.REPE', replace(ops, path, other)])

    def test_operation_order_and_count(self):
        ops = repe_cmpsb.shape(VA)
        for i in range(len(ops)):
            with self.subTest(i=i):
                self.refuse([VA, 2, 'CMPSB.REPE', ops[:i] + ops[i + 1:]])
                self.refuse([VA, 2, 'CMPSB.REPE', ops[:i + 1] + ops[i:]])
                if i:
                    self.refuse([VA, 2, 'CMPSB.REPE', ops[:i - 1] + [ops[i], ops[i - 1]] + ops[i + 1:]])

    def test_other_instructions(self):
        ops = repe_cmpsb.shape(VA)
        for form in ('CMPSB.REPNE', 'CMPSB', 'CMPSD.REPE', 'SCASB.REPNE', 'MOVSB.REP'):
            self.refuse([VA, 2, form, ops])
        # REPNE, CMPSD, no prefix, FS override, 16-bit address size, truncated image.
        for code in (b'\xf2\xa6', b'\xf3\xa7', b'\xa6\x90', b'\x64\xf3\xa6', b'\x67\xf3\xa6'):
            self.refuse([VA, 2, 'CMPSB.REPE', ops], image(code))
        self.refuse([VA, 2, 'CMPSB.REPE', ops], bytes(VA - BASE) + b'\xf3')
        self.refuse([VA, 3, 'CMPSB.REPE', ops])
        self.refuse([VA, 2, 'CMPSB.REPE', repe_cmpsb.shape(VA + 2)])


if __name__ == '__main__':
    unittest.main()
