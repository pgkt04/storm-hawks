"""Synthetic CPython 2.5 records only. Neither originals nor generated code are executed."""
from dataclasses import replace
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2]/'tools/py25'))
import pyc_compare as records
import verify_recovery as proof


def module(code, consts=()):
    return records.Code(0, 0, 0, 1, code, consts, (b'Item',), (), (), (), b'fixture', b'<module>', 1, b'')


class RecoverBinding(unittest.TestCase):
    def test_default_import_requires_exact_level_name_and_star_record(self):
        text = b'# header\nfrom .Item import *\n'
        code = module(bytes.fromhex('6400006401006b000054'), (
            records.Value('int', -1), records.Value('tuple', (records.Value('bytes', b'*'),))))
        corrected, witness = proof.recover_import(records, text, code, 2)
        self.assertEqual(corrected, b'# header\nfrom Item import *\n')
        self.assertEqual(witness['original_offset'], 6)
        for bad in (replace(code, names=(b'Other',)), replace(code, code=code.code*2),
                    replace(code, code=code.code[:-1]+b'\x01'),
                    replace(code, consts=(records.Value('int', 1), code.consts[1])),
                    replace(code, consts=(records.Value('int', 0), code.consts[1])),
                    replace(code, consts=(code.consts[0], records.Value('tuple', (records.Value('bytes', b'one'),))))):
            with self.assertRaises(ValueError):
                proof.recover_import(records, text, bad, 2)
        for bad in (text*2, text.replace(b'.Item', b'..Item'), text.replace(b'from', b'    from')):
            with self.assertRaises(ValueError):
                proof.recover_import(records, bad, code, 2)

    def test_global_requires_both_exact_store_delta_and_decompiler_witness(self):
        text = b'Item = None\n\n# global Item ## Warning: Unused global'
        real, candidate = module(b'\x61\0\0'), module(b'\x5a\0\0')
        fixed, evidence = proof.recover_global(records, text, real, candidate)
        self.assertEqual(fixed, b'global Item\nItem = None\n')
        self.assertEqual(evidence['original_name_index'], 0)
        for bad in (text.replace(b'global Item', b'global Other'), b'Item = 1\n'+text,
                    text.replace(b'Item =', b'    Item ='), text+b'\n'+text.splitlines()[-1]):
            with self.assertRaises(ValueError):
                proof.recover_global(records, bad, real, candidate)
        for bad in (real, replace(candidate, flags=2), replace(candidate, code=b'\x01'),
                    replace(candidate, code=b'\x65\0\0')):
            with self.assertRaises(ValueError):
                proof.recover_global(records, text, real, bad)


if __name__ == '__main__':
    unittest.main()
