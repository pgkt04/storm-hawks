"""Invented static metadata comparisons only. Run from checkout with python -I -B."""
import importlib.util
import io
import json
from pathlib import Path
import struct
from types import SimpleNamespace
import unittest

spec = importlib.util.spec_from_file_location('closure', Path(__file__).with_name('closure.py'))
c = importlib.util.module_from_spec(spec)
spec.loader.exec_module(c)
A, B, C = 0x450050, 0x8c3500, c.e.BASE+8
ROOTS = {A:(C,B,B+12)}
CODE = {v:A for v in range(A,A+3)}
WATCH = {v:B for v in range(B,B+12)}
MEMBERS = {B:[A]}
SITES = {A:(A+2,0,b'JZ',b'branch',A+2), A+2:(A+3,0,b'RET',b'ret',0)}


def ledger(lines, edges=None):
    return SimpleNamespace(lines=lambda: io.BytesIO(lines), program=SimpleNamespace(edges=edges or {}))


class Controls(unittest.TestCase):
    def setUp(self):
        self.reasons = set()

    def hold(self, entry, reason, detail):
        self.assertEqual(entry,A)
        self.reasons.add(reason)

    def test_exact_manifest(self):
        header = c.HEADER.encode('ascii')
        row = ('\t'.join(map(hex,(A,A+3,C,B,B+12)))+'\n').encode('ascii')
        self.assertEqual(c.manifest(header+row,ROOTS),{A:A+3})
        self.assertEqual(c.manifest(header,ROOTS),{})
        for bad in [row+row,row[:-1],row.replace(b'0x4',b'0x04'),row.replace(b'\n',b'\r\n'),
                    row.replace(hex(C).encode(),hex(C+4).encode()),row+b'\n']:
            with self.assertRaises(ValueError):
                c.manifest(header+bad,ROOTS)

    def test_alias_alignment_and_wrong_witness(self):
        for shift in range(4):
            raw = bytearray(64)
            for off,v in [(8,A),(16+shift,A),(24+shift,A+1),(32+shift,B+11),(40+shift,B),(48+shift,B+12)]:
                struct.pack_into('<I',raw,off,v)
            hits = c.raw_aliases(raw,ROOTS,CODE,WATCH,MEMBERS,{},self.hold)
            self.assertEqual(hits,{'entry-word':1,'interior-word':1,'table-interior-word':1,'table-base-word':1})
            struct.pack_into('<I',raw,8,A+1)
            with self.assertRaises(ValueError):
                c.raw_aliases(raw,ROOTS,CODE,WATCH,MEMBERS,{},self.hold)

    def test_unowned_entrance_and_mid_instruction(self):
        c.reference(A,A+2,CODE,SITES,self.hold,'site-target')
        self.assertFalse(self.reasons)
        c.reference(A-10,A+2,CODE,SITES,self.hold,'site-target')
        c.reference(A,A+1,CODE,SITES,self.hold,'site-target')
        self.assertEqual(self.reasons,{'outside-site-target','local-site-target'})

    def test_graph_positions_not_same_line_exemptions(self):
        branch = ['CBRANCH',None,[['ram',A+2,4],['register',0,1]]]
        def line(pc,*ops):
            return json.dumps([pc,2,'JZ',ops],separators=(',',':')).encode('ascii')
        other = lambda target: ['COPY',['register',0,4],[['ram',target,4]]]
        rows = [line(A,branch),line(A-2,other(A-4))]
        c.graph_refs(rows,CODE,SITES,WATCH,MEMBERS,{},self.hold)
        self.assertFalse(self.reasons)
        rows = [line(A,branch,other(A+2)),line(A-2,branch),line(A-8,other(A-2)),line(A-1,other(B+1))]
        c.graph_refs(rows,CODE,SITES,WATCH,MEMBERS,{},self.hold)
        self.assertEqual(self.reasons,{'local-literal','outside-branch','straddling-ram','table-operand'})

    def test_conflicting_destination_or_nonstore(self):
        d = ('esi',0)
        for other in [None,('eax',0),('esi',4),('edi',2)]:
            self.assertTrue(c.ambiguous(d,other))
        self.assertFalse(c.ambiguous(d,('edi',8)))
        self.assertTrue(c.matching_store(b'\xc7\x06'+struct.pack('<I',B),B,d))
        self.assertFalse(c.matching_store(b'\xc7\x07'+struct.pack('<I',B),B,d))
        tmp = ['unique',16,4]
        ops = [['COPY',tmp,[['const',B,4]]], ['STORE',None,[['space','ram',0],['register',24,4],tmp]]]
        self.assertTrue(c.store_graph([A,6,'MOV',ops],(A+2,B,d)))
        ops[1][2][2] = ['unique',20,4]
        self.assertFalse(c.store_graph([A,6,'MOV',ops],(A+2,B,d)))

    def test_successor_cannot_erase_typed_action_or_change_installer(self):
        site = f'{A:#x}\t2\tnative\n'.encode()
        old = ledger(site,{A:(A+2,A+3,'typed')})
        with self.assertRaises(ValueError):
            c.stable_inputs(old,ledger(site),CODE,set())
        with self.assertRaises(ValueError):
            c.stable_inputs(ledger(site),ledger(site.replace(b'native',b'stop')),{}, {A})

    def test_unowned_ret_cannot_mask_stop_call_or_gap(self):
        def run(m='MOV',kind='native',size=2,owner='',end=3):
            text = f'{A:#x}\t{size}\t1\t{owner}\t{m}\t{kind}\t\t\n{A+2:#x}\t1\t1\t\tRET\tret\t\t\n'
            return c.site_scan(ledger(text.encode()),ROOTS,ROOTS,set(),{A:A+end})[2]
        self.assertEqual(run(),{A:A+3})
        for bad in [dict(m='CALL'),dict(kind='stop'),dict(size=1),dict(owner=hex(A)),dict(end=1)]:
            with self.assertRaises(ValueError):
                run(**bad)


if __name__ == '__main__':
    unittest.main()
