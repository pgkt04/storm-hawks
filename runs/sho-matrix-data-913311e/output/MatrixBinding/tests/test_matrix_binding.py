"""Independent invented byte and ledger controls. No code bytes are executable."""
import importlib.util
from pathlib import Path
import struct
import sys
import unittest


spec = importlib.util.spec_from_file_location('matrix_binding_audit', Path(__file__).resolve().parents[1]/'tools/lift/whole/check_matrix_binding.py')
audit = importlib.util.module_from_spec(spec)
sys.modules[spec.name] = audit
spec.loader.exec_module(audit)


class MatrixBinding(unittest.TestCase):
    def test_width_short_circuit(self):
        # Invented ordinals 9, 71, 3; both JE displacement encodings point to
        # the common boolean load. These are inert strings, not a test program.
        data = bytes.fromhex('b001 83bc24a800000009 8844242f 0f841f000000 '
                             'b001 83bc24a800000047 8844242f 740f '
                             '83bc24a800000003 0f94c0 8844242f '
                             '8a54242f b806000000 b905000000 f6c201 0f45c1 888424a7000000')
        short = {3,9,71}
        self.assertEqual(audit.width_chain(data,0,short),len(data))
        for old, new in [('0f841f','0f851f'), ('0f841f','0f841e'), ('740f','750f'), ('740f','740e'),
                         ('0f94c0','0f95c0'), ('a800000047','ac00000047'), ('a800000009','a800000003'),
                         ('8844242f','88442430'), ('b905','b906'), ('0f45c1','0f44c1')]:
            with self.subTest(change=new), self.assertRaises(audit.Refused):
                audit.width_chain(data.replace(bytes.fromhex(old),bytes.fromhex(new),1),0,short)

    def test_distinct_contributions_are_not_lld_references(self):
        address = 0x7010
        group = (b'generated.obj',b'.text$entry',0x7000,0x7040)
        symbols = {}
        for _ in range(3):
            audit.record(symbols,'entry',(address,group,b'entry'))
        self.assertEqual(symbols,{'entry':(address,group,b'entry')})
        for value in ((address+1,group,b'entry'), (address,(b'other.obj',*group[1:]),b'entry'),
                      (address,(*group[:3],0x7050),b'entry'), (address,group,b'overload')):
            with self.subTest(value=value), self.assertRaises(audit.Refused):
                audit.record(symbols,'entry',value)

    def test_width_and_result_shape(self):
        shape = bytes.fromhex('488b442420 c70004000000 c6400400 c6400501 c6400600 c7400804000000')
        audit.signature(shape,4)
        for i in (7,14,18,22,26):
            with self.subTest(field=i), self.assertRaises(audit.Refused):
                audit.signature(shape[:i]+bytes([shape[i]^1])+shape[i+1:],4)

    def test_ordinal_payload(self):
        self.assertEqual(audit.payload(bytes.fromhex('ba17050000 41b836000000'),11),(0x517,54))
        self.assertEqual(audit.payload(bytes.fromhex('ba2a050000 4531c0'),8),(0x52a,0))
        for raw in ('b917050000 41b836000000','ba17050000 41b936000000','ba2a050000 4531c9'):
            with self.subTest(raw=raw), self.assertRaises(audit.Refused):
                audit.payload(bytes.fromhex(raw),len(bytes.fromhex(raw)))

    def test_literal_permit_is_not_just_a_pc_set(self):
        data = (b'inline constexpr Rule rules[] = {\n'
                b' {0x701u, Service::turn, 0x20u, 0x20u},\n'
                b' {0x732u, Service::stretch, 0x0u, 0x0u},\n};')
        names = ['other','stretch','turn']
        expected = [(0x701,2,32,32),(0x732,1,0,0)]
        audit.matrix_header(data,names,expected)
        for old, new in ((b'0x20u',b'0x24u'),(b'0x732u',b'0x701u'),(b'turn',b'stretch'),(b'0x0u',b'0x20u')):
            with self.subTest(field=old), self.assertRaises(audit.Refused):
                audit.matrix_header(data.replace(old,new,1),names,expected)

    def test_exact_projection_not_subset(self):
        old = b'first\nsecond\nthird\n'
        projected = audit.edits(old, [(13,19,b'last\n'),(0,6,b'initial\n')])
        self.assertEqual(projected, audit.sha(b'initial\nsecond\nlast\n'))
        expected = {'ledger':projected, 'guard':'fixed', 'kernel':'same'}
        for altered in (expected|{'extra':'new'},expected|{'kernel':'other'},expected|{'guard':'dropped'},
                        {'ledger':projected,'guard':'fixed'},expected|{'ledger':audit.sha(b'initial\nlast\n')}):
            with self.assertRaises(audit.Refused):
                audit.compare_files(altered,expected)
        with self.assertRaises(audit.Refused):
            audit.edits(old,[(6,13,b'one'),(12,19,b'two')])

    def test_ambiguous_pe_alias(self):
        raw = bytearray(0x600)
        raw[:2] = b'MZ'; struct.pack_into('<I',raw,60,0x80)
        struct.pack_into('<4sHH12xH',raw,0x80,b'PE\0\0',0x8664,2,240)
        struct.pack_into('<H',raw,0x98,0x20b)
        struct.pack_into('<8sIIII12xI',raw,0x188,b'.text',64,0x1000,512,512,0x60000020)
        struct.pack_into('<8sIIII12xI',raw,0x1b0,b'.rdata',72,0x2000,512,1024,0x40000040)
        raw[1024:1028] = b'SAFE'
        image = audit.Image(bytes(raw))
        self.assertEqual(image.data(0x2000,4),b'SAFE')
        with self.assertRaises(audit.Refused):
            image.data(0x2047,2)
        for field, change in ((12,0x1010),(20,512),(36,0xc0000040)):
            bad = raw.copy(); struct.pack_into('<I',bad,0x1b0+field,change)
            with self.subTest(field=field), self.assertRaises(audit.Refused):
                audit.Image(bytes(bad))


if __name__ == '__main__':
    unittest.main()
