"""Synthetic labels, receipts and CLI JSON only; no input project needed."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import verify as v


class Controls(unittest.TestCase):
    def test_suffix(self):
        labels = ['0x20','0x21','0x22','0x23']
        sites = {addr:dict(va=addr, size='1', ops='1', owner='0x20', mnemonic=m, kind=k,
                           target='',reason='indirect-or-local-branch' if k=='stop' else '')
                 for addr,m,k in zip(labels,v.NAMES,('native','branch','native','stop'))}
        stop = dict(sites['0x23'], cause='emitted-stop', rank=1, steps=3, path=labels,
                    destination=None, checkpoint=None)
        def group(x):
            return dict(first_stops=[x],truncated=True)
        one = {'0x20':group(stop)}
        self.assertEqual(v.relation(one,sites)[0]['0x23'],{'0x20':dict(rank=1,steps=3,truncated=True)})
        # A second suffix to the same endpoint must not pass even at equal multiplicity.
        both = dict(one)
        both['0x21'] = group(dict(stop,path=labels[1:],steps=2))
        with self.assertRaisesRegex(ValueError,'alternate suffix'):
            v.relation(both,sites)
        for bad in (dict(stop,steps=4),dict(stop,rank=2),dict(stop,destination='0x77')):
            with self.assertRaises(ValueError):
                v.relation({'0x20':group(bad)},sites)
        sites['0x22']['owner'] = '0x21'
        with self.assertRaisesRegex(ValueError,'one adjacent owner'):
            v.relation(one,sites)

    def test_export_identity(self):
        label = dict(source='exports',line='19',scope='A',name='shared',witness='0x30',role='method',target='0x40')
        other = dict(label,line='20',scope='B')
        ref = dict(source_line='2',export_line='19')
        use = dict(script='a',record_file_offset='0x1',member_offset='10',extended_kind='method',
                   extended_target_va='0x40',tp_new='',module='A',member='shared',registration_va='0x30')
        def join(r,u):
            return v.script_links([label,other],[r],[u],{'0x40':['0x88']})
        self.assertEqual(join(ref,use)[0]['pcs'],['0x88'])
        for r in (dict(ref,export_line='20'),dict(ref,source_line='3'),dict(ref,export_line='')):
            with self.assertRaises(ValueError):
                join(r,use)
        with self.assertRaises(ValueError):
            join(ref,dict(use,registration_va='0x31'))

    def test_cli_union(self):
        row = dict(cmp='0x10',ja='0x11',load='0x12',pc='0x13',roots='0x40,0x41',default='0x55',owner='0x8')
        other = dict(row,cmp='0x20',ja='0x21',load='0x22',pc='0x23',roots='0x41')
        rows = [row,other]
        cases = [dict(domain='active',va='0x12'),dict(domain='mixed',va='0x23')]
        self.assertEqual(v.project(rows,{'0x40'},cases),[row])
        self.assertEqual(v.project(rows,{'0x41'},cases),rows)
        self.assertEqual(v.project(rows,{'0x4'},cases[1:]),[])
        for k in v.SITES:
            self.assertEqual(v.project(rows,set(),[dict(domain='active',va=row[k])]),[row])
        for k in ('owner','default'):
            self.assertEqual(v.project(rows,set(),[dict(domain='active',va=row[k])]),[])
        probe = dict(expected=dict(remaps=rows),frontier_keys=['0x41'])
        for wrong in ([],rows[::-1],rows+[row],[row,dict(other,roots='0x40')]):
            with self.assertRaisesRegex(ValueError,'wrong CLI remaps'):
                v.check_answer(probe,dict(frontiers={'0x41':{}},remaps=wrong))
        with self.assertRaisesRegex(ValueError,'unexpected remaps field'):
            v.check_answer(dict(expected={},frontier_keys=[]),dict(remaps=[]))

    def test_literal_extent(self):
        data = bytes.fromhex('88000000880000000403')
        gaps = ('start\tend_exclusive\tbytes\tsha256\n0x10\t0x1a\t10\t'+v.digest(data)+'\n').encode()
        row = dict(table='0x10',remap='0x18',limit='0x1')
        intact = dict(row)
        v.attach_words([intact],gaps,data)
        self.assertEqual((intact['targets'],intact['selectors']),('0x88,0x88','0403'))
        for bad in (dict(row,limit='0x2'),dict(row,table='0x11')):
            with self.assertRaises(ValueError):
                v.attach_words([bad],gaps,data)
        with self.assertRaisesRegex(ValueError,'wrong gap bytes'):
            v.attach_words([row],gaps,data[::-1])


if __name__ == '__main__':
    unittest.main()
