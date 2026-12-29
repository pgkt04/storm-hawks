"""Synthetic, static whole-program audit fixtures. No C++ compilation or guest execution."""
from contextlib import redirect_stdout
import gzip
import hashlib
import io
import json
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift'))
import audit_whole as audit


HEADER = 'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges'
FIRST = '00401001\tfirst\t0\tDEFAULT\t9\t00401001-00401008;0040100b-0040100b'
SECOND = '00410002\tsecond\t0\tDEFAULT\t5\t00410002-00410006'
SITES = (
    'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
    '0x401001\t1\t0\t0x401001\tNOP\tnative\t\t\n'
    '0x401002\t2\t1\t0x401001\tJNZ\tbranch\t0x410002\t\n'
    '0x401004\t5\t1\t0x401001\tCALL\tcall\t0x410002\t\n'
    '0x401009\t2\t1\t\tCALL\tstop\t\tindirect\n'
    '0x40100b\t1\t1\t0x401001\tRET\tret\t\t\n'
    '0x40ffff\t3\t2\t\tCMOVZ\tnative\t\t\n'
    '0x410002\t5\t1\t0x410002\tCALL\tstop\t0x401001\tunsupported\n'
)
BAND = '''#include "runtime.hpp"
// guest 0x401001 size=1 ops=0 kind=native
op_NOP(m,0x401001);
// guest 0x401002 size=2 ops=1 kind=branch
return branch(0x401001,0x410002,0x401004,op_JNZ(m,0x401002));
// guest 0x401004 size=5 ops=1 kind=call
return call(m,0x401001,0x401004,0x410002,0x401009);
// guest 0x401009 size=2 ops=1 kind=stop
return stop(0x401009,"CALL","indirect"); // [["CALLIND",null,[["register",0,4]]]]
// guest 0x40100b size=1 ops=1 kind=ret
return ret(m,0x40100b,0);
// guest 0x40ffff size=3 ops=2 kind=native
op_CMOVZ(m,0x40ffff);
'''
LAST = '''// guest 0x410002 size=5 ops=1 kind=stop
return stop(0x410002,"CALL","unsupported"); // [["CALL",null,[["ram",4198401,4]]]]
'''
REG = ['register', 0, 4]
ZF = ['register', 518, 1]
ROWS = [
    [0x401001, 1, 'NOP', []],
    [0x401002, 2, 'JNZ', [['CBRANCH', None, [['ram', 0x410002, 4], ZF]]]],
    [0x401004, 5, 'CALL', [['CALL', None, [['ram', 0x410002, 4]]]]],
    [0x401009, 2, 'CALL', [['CALLIND', None, [REG]]]],
    [0x40100b, 1, 'RET', [['RETURN', None, [REG]]]],
    [0x40ffff, 3, 'CMOVZ', [['CBRANCH', None, [['const', 2, 4], ZF]], ['COPY', REG, [REG]]]],
    [0x410002, 5, 'CALL', [['CALL', None, [['ram', 0x401001, 4]]]]],
]


def gap(start, end):
    return f'{start:#x}\t{end:#x}\t{end - start}\t' + 'a' * 64 + '\n'


class WholeAudit(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.export = Path(temp.name) / 'export'
        self.generated = Path(temp.name) / 'generated'
        (self.export / 'indexed').mkdir(parents=True)
        (self.generated / 'bands').mkdir(parents=True)
        members = [gzip.compress(''.join(json.dumps(row) + '\n' for row in rows).encode(), mtime=0)
                   for rows in (ROWS[:-1], ROWS[-1:])]
        self.listing = self.export / 'indexed/sho.text.jsonl.gz'
        self.listing.write_bytes(b''.join(members))
        self.write_inventory(FIRST, SECOND)
        self.write('sites.tsv', SITES)
        self.write('bands/00400000.cpp', BAND)
        self.write('bands/00410000.cpp', LAST)
        self.write('gaps.tsv', 'start\tend_exclusive\tbytes\tsha256\n' + gap(0x401000, 0x401001)
                   + gap(0x40100c, 0x40ffff) + gap(0x410007, 0x8a37f7))

    def write_inventory(self, first, second):
        raw = f'{HEADER}\n{first}\n{second}\n'.encode()
        (self.export / 'functions.tsv').write_bytes(raw)
        manifest = dict(sha256=audit.IMAGE, internal_entries=2,
                        instruction_sha256=hashlib.sha256(self.listing.read_bytes()).hexdigest(),
                        functions_sha256=hashlib.sha256(raw).hexdigest(),
                        export=dict(instructions=7, decoded_bytes=19, ops=7, empty_ops=1, bands=2))
        (self.export / 'repair.json').write_text(json.dumps(manifest), encoding='utf-8')
        self.write('functions.tsv', f'{HEADER}\tinstructions\tops\tstops\n{first}\t4\t3\t0\n{second}\t1\t1\t1\n')

    def write(self, relative, text):
        (self.generated / relative).write_text(text, encoding='utf-8')

    def reject_changes(self, relative, changes):
        original = (self.generated / relative).read_text(encoding='utf-8')
        for old, new, diagnostic in changes:
            with self.subTest(old=old, new=new):
                self.write(relative, original.replace(old, new, 1))
                with self.assertRaisesRegex(ValueError, diagnostic):
                    audit.audit(self.export, self.generated)

    def test_entry_orphan_and_stop_coverage(self):
        status = audit.audit(self.export, self.generated)
        self.assertEqual(status['entry_kinds'], {'native': 1, 'stop': 1})
        self.assertEqual(status['orphans'], dict(instructions=2, decoded_bytes=5, ops=3, stops=1))
        self.assertEqual(status['kinds'], dict(native=2, branch=1, call=1, ret=1, stop=2))
        self.assertEqual(status['gaps'], dict(intervals=3, bytes=0x8a37f7 - 0x401000 - 19, sha256_checked=False))

    def test_gap_only_records_are_not_appended_or_confused_with_old_sites(self):
        base = ['[20,2,"NEW",[]]', '[42,1,"END",[]]']
        rows = [(24, b'[24,1,"ONE",[]]\n', b''), (27, b'[27,1,"TWO",[]]\n', b'')]
        self.assertEqual([r[0] for r in audit.listing_rows(base, rows)], [20, 24, 27, 42])
        with self.assertRaisesRegex(ValueError, 'supplement'):
            list(audit.listing_rows(base[:-1], rows))
        with self.assertRaisesRegex(ValueError, 'unreviewed supplemental'):
            audit.supplemental_rows(self.export, {'supplement': {'proposal': 'bad'}}, None)

    def test_site_identity_and_control(self):
        self.reject_changes('sites.tsv', [
            ('0x401001\t1\t0', '0x401001\t1\t1', 'op count'),
            ('\t\tCALL\tstop', '\t0x401001\tCALL\tstop', 'owner'),
            ('branch\t0x410002', 'branch\t0x410003', 'static target'),
            ('stop\t0x401001', 'stop\t', 'static target'),
            ('CMOVZ\tnative\t', 'CMOVZ\tnative\t0x2', 'static target'),
            ('stop\t\tindirect', 'native\t\t', 'kind'),
            ('indirect', '', 'reason'), ('NOP\tnative\t\t', 'NOP\tnative\t\tbad', 'reason'),
            ('0x401002', '0x401001', 'identity'), ('\tunsupported\n', '\tunsupported\nextra\n', 'extra'),
        ])

    def test_service_does_not_accept_swapped_names_or_unrelated_callers(self):
        self.write('services.tsv', 'va\tservice\timport\n0x401001\tthread_id\tKERNEL32.dll!GetCurrentThreadId\n')
        proof = audit.ServiceProof(self.export, self.generated)
        tmp = ['unique', 28, 4]
        ops = [['COPY', tmp, [['ram', 0x8a404c, 4]]], ['CALLIND', None, [tmp]]]
        with self.assertRaisesRegex(ValueError, 'binding'):
            proof.consume('0x401001', '0x401001', '', 6, ops, None)
        proof.stubs = {'0x401001': {'thunk': '0x695030', 'owner': '0x401000'}}
        with self.assertRaisesRegex(ValueError, 'approved memory service caller'):
            proof.near('0x401001', '0x401001', '0x695030')
        with self.assertRaisesRegex(ValueError, 'approved memory service caller'):
            proof.near('0x401001', '0x401000', '0x695020')
        with self.assertRaisesRegex(ValueError, 'unmatched service'):
            audit.audit(self.export, self.generated)

    def test_delete_target_alone_is_not_a_release_grant(self):
        proof = audit.ServiceProof(self.export, self.generated)
        proof.storage = {'0x401001': {'owner': '0x401000', 'target': '0x694fc6', 'service': 'release_new'}}
        with self.assertRaisesRegex(ValueError, 'storage witness'):
            proof.near('0x401002', '0x401000', '0x694fc6')
        with self.assertRaisesRegex(ValueError, 'storage witness'):
            proof.near('0x401001', '0x401000', '0x69501a')

    def test_indexed_jump_requires_the_exact_source_table_and_dword_load(self):
        rule = audit.switch_table.Switch(0x401005, 0x401000, 0x401000, 0x401003, 0x401011,
                                         8, 0x401020, (0x401010, 0x401012))
        line = '0x401005\t7\t4\t0x401000\tJMP\tswitch\t\t\n'
        scale, ptr, word = ['unique', 27904, 4], ['unique', 28416, 4], ['unique', 94720, 4]
        ops = [['INT_MULT', scale, [['register', 8, 4], ['const', 4, 4]]],
               ['INT_ADD', ptr, [['const', 0x401020, 4], scale]],
               ['LOAD', word, [['space', 'ram', 0], ptr]], ['BRANCHIND', None, [word]]]
        def check(table):
            return audit.check_site(io.StringIO(line), '0x401005', 7, 'JMP', ops, '0x401000', table)
        self.assertEqual(check(rule), ('switch', '', ''))
        for invalid in (None, rule._replace(table=0x401024), rule._replace(reg=0), rule._replace(owner=0x401001)):
            with self.assertRaisesRegex(ValueError, 'switch'):
                check(invalid)
        other = rule._replace(targets=tuple(reversed(rule.targets))).statement()
        source = iter([(0x400000, '// guest 0x401005 size=7 ops=4 kind=switch', other, other)])
        with self.assertRaisesRegex(ValueError, 'statement'):
            audit.check_source(source, rule.pc, '0x401005', 7, ops, '0x401000', 'switch', '', 'JMP', '', table=rule)
        word[2] = 2
        with self.assertRaisesRegex(ValueError, 'switch operands'):
            check(rule)

    def test_imported_address_is_not_the_value_or_the_command_cell(self):
        address, owner = '0x401751', '0x401750'
        row = f'{address}\t5\t1\t{owner}\tMOV\tdata\t\t\n'
        ops = [['COPY', ['register', 0, 4], [['ram', 0x8a434c, 4]]]]
        self.assertEqual(audit.check_site(io.StringIO(row), address, 5, 'MOV', ops, owner), ('data', '', ''))
        for bad in (['ram', 0x8a453c, 4], ['ram', 0x8a4258, 4], ['const', 0xffffffff, 4]):
            with self.assertRaisesRegex(ValueError, 'data import'):
                audit.check_site(io.StringIO(row), address, 5, 'MOV', [['COPY', ops[0][1], [bad]]], owner)
        marker = f'// guest {address} size=5 ops=1 kind=data'
        swapped = f'load_command_cell(m,{address});'
        with self.assertRaisesRegex(ValueError, 'statement'):
            audit.check_source(iter([(0x400000, marker, swapped, swapped)]), int(address, 16),
                               address, 5, ops, owner, 'data', '', 'MOV', '')

    def test_wrong_register_binding_cannot_be_called(self):
        reg = ['register', 28, 4]
        ops = [['COPY', reg, [['ram', 0x8a46bc, 4]]]]
        row = '0x40111e\t6\t1\t0x401080\tMOV\tbind\t\t\n'
        self.assertEqual(audit.check_site(io.StringIO(row), '0x40111e', 6, 'MOV', ops, '0x401080'), ('bind', '', ''))
        reg[1] = 12
        with self.assertRaisesRegex(ValueError, 'definition mismatch'):
            audit.check_site(io.StringIO(row), '0x40111e', 6, 'MOV', ops, '0x401080')
        with self.assertRaisesRegex(ValueError, 'unapproved register'):
            audit.check_site(io.StringIO(row.replace('0x40111e', '0x40111f')), '0x40111f', 6, 'MOV', ops, '0x401080')

    def test_source_is_not_just_a_marker_count(self):
        self.reject_changes('bands/00400000.cpp', [
            ('size=1 ops=0', 'size=2 ops=0', 'marker'),
            ('kind=stop', 'kind=native', 'marker'),
            ('op_NOP(m,0x401001);', '// op_NOP(m,0x401001);', 'statement'),
            ('return stop(0x401009,"CALL","indirect");', 'op_CALL(m,0x401009);', 'stop statement'),
            ('CALLIND', 'CALL', 'stop statement'),
            ('"indirect"', '"wrong"', 'stop statement'),
            ('op_JNZ(m,0x401002)', 'op_JNZ(m,0x401004)', 'branch statement'),
            ('0x410002,0x401009);', '0x410002,0x40100a);', 'call statement'),
            ('// guest', '#if 0\n// guest', 'outside marker'),
            ('// guest', '// guest 0x401000 size=1 ops=0 kind=native\nop_NOP(m,0x401000);\n// guest', 'marker'),
        ])

    def test_cross_band_instruction_belongs_to_start_band(self):
        before, crossing = BAND.split('// guest 0x40ffff')
        self.write('bands/00400000.cpp', before)
        self.write('bands/00410000.cpp', '// guest 0x40ffff' + crossing + LAST)
        with self.assertRaisesRegex(ValueError, 'wrong source band'):
            audit.audit(self.export, self.generated)

    def test_function_identity_and_counts(self):
        self.reject_changes('functions.tsv', [
            ('first', 'renamed', 'metadata'), ('\t4\t3\t0', '\t4\t3\t1', 'counts'),
            (SECOND + '\t1\t1\t1\n', '', 'missing entry'),
        ])

    def test_partial_ownership_and_interior_entry(self):
        self.write_inventory(FIRST.replace('\t9\t', '\t8\t').replace('-00401008', '-00401007'), SECOND)
        with self.assertRaisesRegex(ValueError, 'crosses function'):
            audit.audit(self.export, self.generated)
        self.write_inventory(FIRST, SECOND.replace('00410002', '00410003', 1))
        self.write('sites.tsv', SITES.replace('0x410002\tCALL', '0x410003\tCALL'))
        with self.assertRaisesRegex(ValueError, 'entry not at an instruction start'):
            audit.audit(self.export, self.generated)

    def test_exact_gap_complement(self):
        self.reject_changes('gaps.tsv', [
            ('0x401000', '0x401001', 'interval'), ('0x40ffff', '0x410000', 'interval'),
            ('a' * 64, 'a' * 63, 'SHA-256'), (gap(0x410007, 0x8a37f7), '', 'interval'),
        ])

    def test_gap_hash_uses_mapped_image_bytes(self):
        digest = hashlib.sha256(b'ab').hexdigest()
        row = f'0x401000\t0x401002\t2\t{digest}\n'
        audit.check_gap(io.StringIO(row), 0x401000, 0x401002, io.BytesIO(bytes(4096) + b'ab'))
        with self.assertRaisesRegex(ValueError, 'SHA-256 differs'):
            audit.check_gap(io.StringIO(row), 0x401000, 0x401002, io.BytesIO(bytes(4096) + b'ac'))

    def test_cli_rejects_replaced_listing_as_json(self):
        self.listing.write_bytes(gzip.compress(b''))
        output = io.StringIO()
        with redirect_stdout(output):
            rc = audit.main([str(self.export), str(self.generated)])
        self.assertNotEqual(rc, 0)
        status = json.loads(output.getvalue())
        self.assertFalse(status['ok'])
        self.assertIn('SHA-256 mismatch', status['error'])


if __name__ == '__main__':
    unittest.main()
