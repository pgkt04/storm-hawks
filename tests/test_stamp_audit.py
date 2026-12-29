"""Invented evidence records only: these tests never run an instruction or translator."""

import io
from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import stamp_audit as audit


# Independent fixture, including a selector owned by an unrelated neighboring row.
STAMP = (b'[32,2,"RDTSC",[["CALLOTHER",["unique",577024,8],[["const",76,4]]],'
         b'["SUBPIECE",["register",8,4],[["unique",577024,8],["const",4,4]]],'
         b'["SUBPIECE",["register",0,4],[["unique",577024,8],["const",0,4]]]]]\n')
NEIGHBOR = b'[16,2,"MOV",[["LOAD",["register",0,4],[["space","ram",0],["register",4,4]]]]]\n'
HEADER = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
STOP = b'0x20\t2\t3\t0x18\tRDTSC\tstop\t\tinstruction:RDTSC\n'
NATIVE = b'0x20\t2\t3\t0x18\tRDTSC\tnative\t\t\n'
OTHER = b'0x10\t2\t1\t\tMOV\tnative\t\t\n'


def inventory(line=STAMP, signature=b'\x0f\x31', spans=((24, 33, 24),), side=b'\x04'):
    return audit.inventory([NEIGHBOR, line], len(side), audit.Text(signature, 32, len(signature), 0), audit.Owners(spans))


def comparison(stamps, old=STOP, new=NATIVE):
    return audit.reconcile(stamps, io.BytesIO(HEADER + old), io.BytesIO(HEADER + new))


class StampEvidence(unittest.TestCase):
    def test_pe_text_rva_is_not_a_file_offset(self):
        raw = bytearray(0x400)
        raw[:2] = b'MZ'
        struct.pack_into('<I', raw, 60, 0x40)
        raw[0x40:0x44] = b'PE\0\0'
        struct.pack_into('<HH', raw, 0x44, 0x14c, 1)
        struct.pack_into('<H', raw, 0x54, 0xe0)
        struct.pack_into('<H', raw, 0x58, 0x10b)
        struct.pack_into('<I', raw, 0x74, 0x600000)
        # Large virtual span, only four bytes backed by this section on disk.
        struct.pack_into('<8sIIII', raw, 0x138, b'.text\0\0\0', 0x200, 0x21000, 4, 0x300)
        raw[0x302:0x304] = b'\x0f\x31'
        text = audit.Text.pe32(raw)
        self.assertEqual(text.at(0x621002, 2), b'\x0f\x31')
        with self.assertRaisesRegex(audit.Mismatch, 'outside .text'):
            text.at(0x621003, 2)  # must not borrow the following file byte
        with self.assertRaisesRegex(audit.Mismatch, 'outside .text'):
            text.at(0x600302, 2)  # mapping the raw offset as an RVA

    def test_separate_address_graph_owner_and_width_evidence(self):
        stamps = inventory()
        self.assertEqual(stamps, {32: (24, 1)})
        rows, other = comparison(stamps, OTHER + STOP, OTHER + NATIVE)
        self.assertEqual(rows, [{'va': '0x20', 'owner': '0x18', 'selector_offset': 1,
                                 'before': 'stop', 'after': 'native'}])
        self.assertEqual(other, {})

    def test_canonical_operands_edges_and_no_unclaimed_selectors(self):
        cases = [STAMP.replace(b'577024', b'577025', 1),              # dangling uses
                 STAMP.replace(b'["const",4,4]', b'["const",0,4]'),  # reversed high slice
                 STAMP.replace(b'["register",0,4]', b'["register",8,4]'),
                 STAMP.replace(b'76,4', b'76,true'), STAMP.replace(b'0,4', b'0.0,4'),
                 STAMP.replace(b'["unique",', b'["space",', 1),
                 STAMP.replace(b'[32,2,', b'[32,3,')]
        for line in cases:
            with self.subTest(line=line), self.assertRaises(audit.Mismatch):
                inventory(line=line)
        with self.assertRaisesRegex(audit.Mismatch, 'widths'):
            inventory(side=b'')
        with self.assertRaisesRegex(audit.Mismatch, 'wrong bytes'):
            inventory(signature=b'\x0f\xa2')
        with self.assertRaisesRegex(audit.Mismatch, 'outside .text'):
            inventory(signature=b'\x0f')

    def test_crossing_ranges_and_false_ownership(self):
        for spans in [((32, 32, 32),), ((33, 34, 33),), ((24, 32, 24), (32, 34, 32))]:
            with self.subTest(spans=spans), self.assertRaises(audit.Mismatch):
                inventory(spans=spans)
        stamps = inventory(spans=())
        with self.assertRaisesRegex(audit.Mismatch, 'owner'):
            comparison(stamps)
        rows, _ = comparison(stamps, STOP.replace(b'0x18', b''), NATIVE.replace(b'0x18', b''))
        self.assertIsNone(rows[0]['owner'])

    def test_wrong_baseline_stamp_not_legitimized_by_successor(self):
        for before in [STOP.replace(b'instruction:RDTSC', b'offline-policy'),
                       STOP.replace(b'\t3\t', b'\t4\t'), NATIVE]:
            with self.subTest(before=before), self.assertRaises(audit.Mismatch):
                comparison(inventory(), before, NATIVE)
        with self.assertRaisesRegex(audit.Mismatch, 'missing from sites'):
            comparison(inventory(), OTHER, OTHER)
        with self.assertRaisesRegex(audit.Mismatch, 'repeated site'):
            comparison(inventory(), STOP*2, NATIVE*2)

    def test_full_successor_join_rejects_count_preserving_swaps_and_stale_stops(self):
        for after in [STOP, NATIVE.replace(b'\tnative\t\t\n', b'\tnative\t\told reason\n'),
                      NATIVE.replace(b'\t\t\n', b'\t0x22\t\n'), NATIVE.replace(b'0x18', b'0x17'),
                      NATIVE.replace(b'RDTSC', b'RDTSCP'), NATIVE+NATIVE, b'']:
            with self.subTest(after=after), self.assertRaises(audit.Mismatch):
                comparison(inventory(), STOP, after)
        with self.assertRaisesRegex(audit.Mismatch, 'identity'):
            comparison(inventory(), OTHER + STOP, NATIVE + OTHER)
        cpu = b'0x10\t2\t74\t0x10\tCPUID\tnative\t\t\n'
        with self.assertRaisesRegex(audit.Mismatch, 'changed CPUID site'):
            comparison(inventory(), cpu + STOP, cpu.replace(b'native', b'stop') + NATIVE)


if __name__ == '__main__':
    unittest.main()
