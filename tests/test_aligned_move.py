"""Synthetic MOVAPS byte/operand graph controls; never execute a guest row."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/integer'))
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import aligned_move
from emit import Refuse, TEXT

PC = 0x510020


def fixture(data, xmm_base, base, displacement=None):
    raw = bytes.fromhex(data)
    pointer = ['register', base, 4]
    graph = []
    if displacement is not None:
        address = ['unique', 0x6600, 4]
        graph.append(['INT_ADD', address, [pointer, ['const', displacement, 4]]])
        pointer = address
    payload, buffer = ['unique', 0xa600, 16], ['unique', 0xdb000, 16]
    graph.extend([['LOAD', payload, [['space', 'ram', 0], pointer]], ['COPY', buffer, [payload]]])
    graph.extend(['COPY', ['register', xmm_base+delta, 4], [['unique', 0xdb000+delta, 4]]]
                 for delta in (0, 4, 8, 12))
    return [PC, len(raw), 'MOVAPS', graph], raw, b'\x04'


def variants(node):
    # Mutate one edge only, preserving its neighboring operation/operand sequence.
    if type(node) is list:
        for i, original in enumerate(node):
            for other in variants(original):
                yield [*node[:i], other, *node[i+1:]]
    elif type(node) is str:
        yield node+'!'
    else:
        yield node ^ 1
        yield float(node)
        if node in (0, 1):
            yield bool(node)


class AlignedMoveTests(unittest.TestCase):
    def reject(self, row, raw, widths):
        with self.assertRaises(Refuse):
            aligned_move.lower(row, raw, widths)

    def test_alignment_sensitive_helper_and_destination_selection(self):
        for args, dst, base, disp in (
            (('0f2838', 0x13c0, 0), 7, 0, 0),
            (('0f2816', 0x1280, 24), 2, 24, 0),
            (('0f286e7f', 0x1340, 24, 127), 5, 24, 127),
            (('0f287680', 0x1380, 24, 0xffffff80), 6, 24, 0xffffff80),
        ):
            with self.subTest(encoding=args[0]):
                case = fixture(*args)
                result = aligned_move.decode(*case)
                self.assertEqual((result.load, result.xmm, result.address.base, result.address.index,
                                  result.address.scale, result.address.disp), (True, dst, base, None, 1, disp))
                self.assertEqual(aligned_move.lower(*case), [
                    f'packed_move::load_aligned(m,s,pc,{dst},u32({disp:#x}u+s.reg({base},4)));'])

    def test_lanes_selector_and_spurious_register_writes(self):
        row, raw, widths = fixture('0f287680', 0x1380, 24, 0xffffff80)
        graph = row[3]
        for mutation in variants(graph):
            self.reject([*row[:3], mutation], raw, widths)
        for i in range(len(graph)):
            self.reject([*row[:3], graph[:i]+graph[i+1:]], raw, widths)
        for i in range(4):
            for j in range(i+1, 4):
                swapped = graph.copy()
                swapped[i-4], swapped[j-4] = swapped[j-4], swapped[i-4]
                self.reject([*row[:3], swapped], raw, widths)
        for extra in (graph[-1], ['COPY', ['register', 24, 4], [['unique', 0xdb000, 4]]],
                      ['STORE', None, [['space', 'ram', 0], ['register', 24, 4], ['unique', 0xdb000, 16]]]):
            self.reject([*row[:3], graph+[extra]], raw, widths)
        self.reject([*row[:3], [['INT_ADD', graph[0][1], graph[0][2][::-1]], *graph[1:]]], raw, widths)
        for selector in (['const', 0x1a1, 4], ['space', 'register', 0], ['space', 'ram', False]):
            load = ['LOAD', graph[1][1], [selector, graph[1][2][1]]]
            self.reject([*row[:3], [graph[0], load, *graph[2:]]], raw, widths)

    def test_agreeing_unsupported_bytes_and_graph_remain_rejected(self):
        for args in (('0f2813', 0x1280, 12), ('0f284002', 0x1200, 0, 2), # EBX; EAX+disp8
                     ('0f288601000000', 0x1200, 24, 1), ('0f280424', 0x1200, 16),
                     ('0f280500000000', 0x1200, 20), ('0f28c0', 0x1200, 0),
                     ('0f29c0', 0x1200, 0), ('0f2906', 0x1200, 24), # reg-only and store
                     ('0f1006', 0x1200, 24), ('0f2846ff', 0x1200, 24, 255)):
            self.reject(*fixture(*args))

    def test_untrusted_extents_raw_selector_widths_and_mnemonic(self):
        row, raw, widths = fixture('0f286eff', 0x1340, 24, 0xffffffff)
        for i in range(len(raw)):
            for bit in range(8):
                self.reject(row, raw[:i]+bytes([raw[i] ^ (1<<bit)])+raw[i+1:], widths)
        for prefix in (0x2e, 0x66, 0x67, 0xf0, 0xf2, 0xf3):
            self.reject([PC,len(raw)+1,*row[2:]], bytes([prefix])+raw, widths)
        for form in ('MOVUPS','SHUFPS','MOVAPD',None):
            self.reject([PC,len(raw),form,row[3]], raw, widths)
        for bad in (b'', b'\x08', b'\x04\x04', bytearray(widths), None):
            self.reject(row, raw, bad)
        for bad in (bytearray(raw), raw[:-1], raw+b'\0'):
            self.reject(row, bad, widths)
        for pc in (True, float(PC), TEXT[0]-1, TEXT[1]-len(raw)+1):
            self.reject([pc,*row[1:]], raw, widths)
        self.reject([PC,float(len(raw)),*row[2:]], raw, widths)


if __name__ == '__main__':
    unittest.main()
