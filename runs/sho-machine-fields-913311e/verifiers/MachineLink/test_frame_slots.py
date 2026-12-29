"""Synthetic Windows dispatch object records only."""
from pathlib import Path
import sys
import unittest
sys.path.insert(0, str(Path(__file__).resolve().parent))
from frame_slots import normalize

H = bytes.fromhex


def record(short):
    if short:
        # 104 bytes, selector spill 40, client 88, PC 84, result 96.
        info = H('0104010004c20000')
        begin = H('4883ec6848894c2458895424548b442454')
        client, pc, store = H('488b4c2458'), H('8b4c2454'), H('4889442460')
        end = H('488b4424604883c468c3')
    else:
        # 152 bytes, selector spill 40, client 136, PC 132, result 144.
        info = H('0107020007011300')
        begin = H('4881ec9800000048898c2488000000899424840000008b842484000000')
        client, pc, store = H('488b8c2488000000'), H('8b8c2484000000'), H('4889842490000000')
        end = H('488b8424900000004881c498000000c3')
    key = begin + H('050000000089c148894c24282d000000000f8700000000488b4c2428488d050000000048630c884801c8ffe0')
    arms = {1: ([(client + b'AA', 'op')], store+b'\xe9', -len(end)),
            None: ([(pc + H('488d15'), 'default')], end, None)}
    return key, info, arms


class Controls(unittest.TestCase):
    def test_both_widths_preserve_identity(self):
        left, right = [normalize(*record(short)) for short in (False, True)]
        self.assertEqual(left[0], right[0])
        self.assertEqual((left[1]['frame_bytes'], right[1]['frame_bytes']), (152, 104))

    def test_changed_fields_are_not_masked(self):
        for short in (True, False):
            key, info, arms = record(short)
            for data in (key, info):
                for i in range(len(data)):
                    bad = data[:i]+bytes([data[i]^1])+data[i+1:]
                    with self.assertRaises(ValueError):
                        normalize(bad if data is key else key, bad if data is info else info, arms)
            for bad in (0x10, 0x29, 0x50 if short else 0x80):
                with self.assertRaises(ValueError):
                    normalize(key.replace(H('4c2428'), H('4c24')+bytes([bad])), info, arms)
            for pc, (chunks, tail, ref) in arms.items():
                for i in range(len(tail)):
                    change = tail[:i]+bytes([tail[i]^1])+tail[i+1:]
                    with self.assertRaises(ValueError):
                        normalize(key, info, arms | {pc: (chunks, change, ref)})
                with self.assertRaises(ValueError):
                    normalize(key, info, arms | {pc: (chunks, tail, (ref or 0)+1)})
            self.assertNotEqual(normalize(key, info, arms)[0],
                                normalize(key, info, arms | {3: ([(b'foreign', 'op')], b'', None)})[0])


if __name__ == '__main__':
    unittest.main()
