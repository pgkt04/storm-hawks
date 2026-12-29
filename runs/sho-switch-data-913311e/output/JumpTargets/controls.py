"""Static invented metadata fixtures; no game inputs, execution or lowering."""
import argparse
import hashlib
import importlib.util
import struct
import sys
import tempfile
import unittest
from pathlib import Path

spec=importlib.util.spec_from_file_location('jump_layout',Path(__file__).with_name('layout.py'))
layout=importlib.util.module_from_spec(spec); sys.modules[spec.name]=layout; spec.loader.exec_module(layout)
SCRATCH=None


def toy():
    b=bytearray(0x400); p=0x80; b[:2]=b'MZ'; struct.pack_into('<I',b,60,p); b[p:p+4]=b'PE\0\0'
    struct.pack_into('<HHIIIHH',b,p+4,0x14c,2,0,0,0,0x60,0); opt=p+24
    struct.pack_into('<H',b,opt,0x10b); struct.pack_into('<I',b,opt+28,0x1000); h=opt+0x60
    struct.pack_into('<8s4I',b,h,b'.text',0x40,0x200,0x60,0x200); struct.pack_into('<I',b,h+36,0x60000020)
    struct.pack_into('<8s4I',b,h+40,b'.rdata',0x20,0x400,0x40,0x300); struct.pack_into('<I',b,h+76,0x40000040)
    return b


class Controls(unittest.TestCase):
    def test_literal_survey_includes_unaligned_and_last_word_but_not_padding(self):
        b=toy(); value=0x12345678
        for off in (0x201,0x23c,0x26b,0x311,0x31d): struct.pack_into('<I',b,off,value)
        # The final rdata word at 31d would straddle its virtual end; raw backing is not enough.
        t=layout.Text(bytes(b)); self.assertEqual(sorted(t.literal_refs({value})),[(0x1201,value),(0x123c,value),(0x1411,value)])

    def test_gap_must_agree_with_full_occupancy_and_raw_bytes(self):
        b=toy(); b[0x208:0x214]=bytes(range(12)); t=layout.Text(bytes(b)); payload=bytes(range(12))
        header='start\tend_exclusive\tbytes\tsha256\n'
        def tab(a,end,raw): return (header+f'{a:#x}\t{end:#x}\t{len(raw)}\t{hashlib.sha256(raw).hexdigest()}\n').encode()
        ledger=tab(0x1208,0x1214,payload)
        gaps=layout.gap_proof(t,ledger,payload,[(0x1208,0x1214)])
        self.assertEqual(gaps.containing(0x120c,0x1214),(0x1208,0x1214,0))
        self.assertIsNone(gaps.containing(0x120c,0x1215))
        with self.assertRaises(ValueError): layout.gap_proof(t,ledger,payload,[(0x1208,0x1213)])
        with self.assertRaises(ValueError): layout.gap_proof(t,ledger,payload[::-1],[(0x1208,0x1214)])
        with self.assertRaises(ValueError): layout.gap_proof(t,tab(0x1208,0x1214,payload[::-1]),payload[::-1],[(0x1208,0x1214)])

    def test_short_ja_signed_displacement_and_distinct_register_hold(self):
        b=toy(); b[0x203:0x206]=bytes.fromhex('83 f9 03'); b[0x206:0x208]=bytes.fromhex('77 f8'); b[0x208:0x20f]=bytes.fromhex('ff 24 8d 20 12 00 00')
        sites=b'0x1203\t3\t10\t0x1203\tCMP\tnative\t\t\n0x1206\t2\t3\t0x1203\tJA\tbranch\t0x1200\t\n0x1208\t7\t4\t0x1203\tJMP\tstop\t\tindirect-or-local-branch\n'
        body=layout.Intervals([(0x1203,0x120f,0x1203)]); funcs={0x1203:{'body_byte_count':'12','thunk':'0'}}
        def single():
            _,_,_,_,(s,)=layout.scan_sites(layout.Text(bytes(b)),sites,body,funcs); return s
        s=single(); self.assertEqual((s.default,s.reg,s.n,s.table,s.holds),(0x1200,4,3,0x1220,[]))
        b[0x204]=0xfa
        self.assertIn('wrong-cmp-register-or-bound',single().holds)
        b[0x204]=0xf9; b[0x205]=0x80
        self.assertIn('wrong-cmp-register-or-bound',single().holds)

    def test_approval_preserves_order_duplicate_slots_and_owner(self):
        h=('\t'.join(layout.COLS)+'\n').encode(); s=layout.Shape(0x822,0x800,4,0x850,0x81d,0x820,0x83d,2,(0x835,0x80a,0x835)); f=s.fields()
        row=('\t'.join(f)+'\n').encode(); allowed={s.pc:f}; self.assertEqual(layout.approved_rows(h+row,allowed),[s.pc])
        for wrong in (h,h+row+row,h+row.replace(b'0x835,0x80a,0x835',b'0x80a,0x835,0x835'),h+row.replace(b'0x835,0x80a,0x835',b'0x835,0x80a'),h+row.replace(b'0x800',b'0x803'),h+row.replace(b'0x822',b'0x0822'),(h+row).replace(b'\n',b'\r\n')):
            with self.assertRaises(ValueError): layout.approved_rows(wrong,allowed)

    def test_cut_refuses_cycle_even_when_a_default_is_reachable(self):
        spec=importlib.util.spec_from_file_location('pair_check',Path(__file__).with_name('narrow_cut.py'))
        pair=importlib.util.module_from_spec(spec); spec.loader.exec_module(pair)
        n={0x910:(2,0x900,'JNZ','branch',0x918), 0x912:(2,0x900,'JMP','branch',0x910),
           0x918:(7,0x900,'JMP','stop',None)}
        seen,stops,exits,edges=pair.cut(n,[0x910],{})
        self.assertEqual((seen,stops,exits),({0x910,0x912,0x918},{0x918},set()))
        self.assertFalse(pair.terminating(edges,0x918))
        n[0x912]=(2,0x900,'JMP','branch',0x918)
        self.assertTrue(pair.terminating(pair.cut(n,[0x910],{})[3],0x918))
        n[0x912]=(2,0x900,'JMP','branch',0x51)
        _,_,outside,edges=pair.cut(n,[0x910],{}); self.assertEqual(outside,{0x51})
        self.assertFalse(pair.terminating(edges,0x918))

    def test_post_cannot_substitute_old_stop_or_add_resume_authority(self):
        header=b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
        unchanged=b'0x831\t1\t1\t0x800\tNOP\tnative\t\t\n'; old=b'0x822\t7\t4\t0x800\tJMP\tstop\t\tindirect-or-local-branch\n'
        new=old.replace(b'stop\t\tindirect-or-local-branch',b'switch\t\t'); baseline=header+old+unchanged; approved=b'fixture\n'
        with tempfile.TemporaryDirectory(dir=SCRATCH) as td:
            post=Path(td); (post/'switches.tsv').write_bytes(approved); catalog={}
            for rel in ('program.cpp','gaps.tsv','unlisted.bin','image_data.cpp','image_data.json','services.tsv','link_symbols.txt'):
                data=('invented '+rel).encode(); (post/rel).write_bytes(data); catalog[rel]=hashlib.sha256(data).hexdigest()
            run=lambda: layout.post_layout(post,approved,[0x822],catalog,baseline)
            ledger=post/'sites.tsv'; ledger.write_bytes(header+new+unchanged); run()
            for bad in (baseline, header+new.replace(b'switch\t\t',b'switch\t0x831\t')+unchanged,header+new+unchanged.replace(b'native',b'ret')):
                ledger.write_bytes(bad)
                with self.assertRaises(ValueError): run()
            ledger.write_bytes(header+new+unchanged); (post/'program.cpp').write_bytes(b'changed dispatch')
            with self.assertRaises(ValueError): run()


if __name__=='__main__':
    p=argparse.ArgumentParser(); p.add_argument('--scratch',required=True,type=Path); a=p.parse_args(); SCRATCH=a.scratch
    unittest.main(argv=[sys.argv[0]],verbosity=2)
