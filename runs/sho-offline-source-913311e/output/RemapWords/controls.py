"""Only synthetic static fixtures; imports just the adjacent trusted verifier."""
import json
import struct
import sys
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import verify as v


class Fixtures(unittest.TestCase):
    def test_shapes(self):
        short = [bytes.fromhex(s) for s in ('83fa13','7712','0fb69a00205000','ff249df01f5000')]
        long = [bytes.fromhex(s) for s in ('3d90000000','0f8700010000','0fb6b000205000','ff24b5f01f5000')]
        self.assertEqual(v.byte_fields(short,18), (8,12,19,0x501ff0,0x502000))
        self.assertEqual(v.byte_fields(long,256), (0,24,144,0x501ff0,0x502000))
        for row, delta in ((short,18),(long,256)):
            with self.assertRaisesRegex(ValueError,'default label'):
                v.byte_fields(row,delta+1)
            for i,pos in ((0,0),(1,0),(2,0),(2,2),(3,2)):
                damaged = row.copy()
                field = bytearray(damaged[i])
                field[pos] ^= 1
                damaged[i] = bytes(field)
                with self.assertRaises(ValueError):
                    v.byte_fields(damaged,delta)

    def test_alias_and_widths(self):
        ops = v.typed(8,12,19,0x501ff0,0x502000,0x6010,True)[2]
        site = ['0x6001','7','3','0x6000','MOVZX']
        record = [0x6001,7,'MOVZX',[
            ['INT_ADD',['unique',26624,4],[['register',8,4],['const',0x502000,4]]],
            ['LOAD',['unique',94208,1],[['space','ram',0],['unique',26624,4]]],
            ['INT_ZEXT',['register',12,4],[['unique',94208,1]]]]]
        line = json.dumps(record,separators=(',',':')).encode('ascii')
        self.assertEqual(v.exact_listing((line,17,b'\4'),site,ops,True),17)
        for before,after in [(b'94208,1',b'94208,4'),(b'26624,4',b'26625,4'),(b'"ram"',b'"other"'),(b'12,4',b'8,4'),(b'"INT_ZEXT"',b'"INT_SEXT"')]:
            with self.assertRaisesRegex(ValueError,'typed listing'):
                v.exact_listing((line.replace(before,after,1),17,b'\4'),site,ops,True)
        for widths in (b'',b'\1',b'\10',b'\4\4'):
            with self.assertRaisesRegex(ValueError,'selector width'):
                v.exact_listing((line,17,widths),site,ops,True)

    def test_pe_and_unlisted(self):
        image = bytearray(0x4a4000)
        image[:2] = b'MZ'
        struct.pack_into('<I',image,60,264)
        struct.pack_into('<4sHH',image,264,b'PE\0\0',0x14c,5)
        struct.pack_into('<H',image,284,224)
        struct.pack_into('<H',image,288,0x10b)
        struct.pack_into('<III',image,316,0x400000,4096,4096)
        struct.pack_into('<8sIIII',image,512,b'.text',4859895,4096,4861952,4096)
        for i in range(1,5):
            struct.pack_into('<8sIIII',image,512+40*i,b'.other',1,0x500000+i,1,0x500000+i)
        struct.pack_into('<II3s',image,0x1100,0x400104,0x400090,b'\0\1\0')
        text = v.Text(image)
        a = 0x401100
        gaps = [(a-1,a+11,5)]
        self.assertEqual(v.literals(text,gaps,2,a,a+8),([0x400104,0x400090],b'\0\1\0',[hex(a-1),hex(a+11),6,14,17]))
        for miss in ([],gaps+gaps,[(a,a+10,0)],[(a,a+8,0),(a+8,a+11,8)]):
            with self.assertRaisesRegex(ValueError,'unlisted'):
                v.literals(text,miss,2,a,a+8)
        with self.assertRaisesRegex(ValueError,'dword'):
            v.literals(text,gaps,2,a,a+7)
        with self.assertRaisesRegex(ValueError,'logical'):
            text.read(text.end-1,text.end+1)
        image[512+20] ^= 1
        with self.assertRaisesRegex(ValueError,'geometry'):
            v.Text(image)

    def test_labels(self):
        seq = [['0x11'],['0x12'],['0x14'],['0x15','7','4','0x10','JMP','stop','','indirect-or-local-branch']]
        entry = dict(zip('va size ops owner mnemonic kind target reason'.split(),seq[-1]))
        entry.update(cause='emitted-stop', destination=None, path=['0x1','0x11','0x12','0x14','0x15'])
        group = [('0x1',entry)]
        self.assertEqual(v.contacts(group,seq),[1])
        with self.assertRaisesRegex(ValueError,'duplicate root'):
            v.contacts(group+group,seq)
        entry['path'][2] = '0x13'
        with self.assertRaisesRegex(ValueError,'suffix'):
            v.contacts(group,seq)

    def test_post(self):
        with TemporaryDirectory(dir=HERE) as tmp:
            post = Path(tmp)
            data = b'pc\ttargets\tselectors\n0x11\t0x12,0x10\t0011\n'
            files = {'frontiers.json':b'{}','gaps.tsv':b'gap','query.py':b'# synthetic','remaps.tsv':data}
            for name, raw in files.items():
                (post/name).write_bytes(raw)
            hashes = {k:v.sha(b) for k,b in files.items()}
            catalog = dict(files=hashes,runtime_authority=False)
            old = hashes.copy()
            del old['remaps.tsv']
            old['query.py'] = v.sha(b'# old')
            base = dict(files=old,runtime_authority=False)
            v.check_post(base,post,catalog,data)
            for bad in (data[::-1], data[:-1], data.replace(b'\n',b'\r\n'),data.replace(b'0011',b'1100'),data.replace(b'0x12,0x10',b'0x10,0x12')):
                (post/'remaps.tsv').write_bytes(bad)
                for candidate in (catalog,dict(catalog,files={**hashes,'remaps.tsv':v.sha(bad)})):
                    with self.assertRaises(ValueError):
                        v.check_post(base,post,candidate,data)
            (post/'remaps.tsv').write_bytes(data)
            for value in (0,True):
                with self.assertRaisesRegex(ValueError,'scope'):
                    v.check_post(base,post,dict(catalog,runtime_authority=value),data)
            (post/'gaps.tsv').write_bytes(b'other')
            with self.assertRaisesRegex(ValueError,'digest'):
                v.check_post(base,post,catalog,data)


if __name__ == '__main__':
    unittest.main()
