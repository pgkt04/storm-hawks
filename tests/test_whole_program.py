import json
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
sys.path.insert(0, str(Path(__file__).resolve().parent))
import generate
import link_regressions
import strict_link_metadata


A = 0x401000
REG = ['register', 0, 4]
TMP = ['unique', 24, 4]


def function(entry, lo, hi):
    return dict(entry_va=f'{entry:08x}', name='sample', thunk='0', name_source='DEFAULT',
                inclusive_ranges=f'{lo:08x}-{hi-1:08x}', body_byte_count=str(hi-lo))


def emit(rows, denied=None, slots=None, functions=None):
    body = functions if functions is not None else [function(A, A, rows[-1][0] + rows[-1][1])]
    compiler = generate.Compiler(generate.Layout(body), b'', denied or {}, slots or {})
    for row in rows:
        compiler.add(row[0], (json.dumps(row, separators=(',', ':')) + '\n').encode('ascii'))
    return compiler, compiler.end_band().decode('ascii')


class Whole(unittest.TestCase):
    def test_unsupported_instruction_retains_neighbors_and_raw_effects(self):
        raw = [['COPY', TMP, [REG]], ['CALLOTHER', None, [TMP]]]
        rows = [[A, 1, 'NOP', []], [A + 1, 2, 'MOV', raw], [A + 3, 2, 'MOV', [['COPY', REG, [TMP]]]],
                [A + 5, 1, 'NOP', []]]
        compiler, text = emit(rows)
        self.assertEqual(compiler.kinds, {'native': 2, 'stop': 2})
        self.assertIn('return stop(0x401001,', text)
        self.assertIn(json.dumps(raw, separators=(',', ':')), text)
        self.assertIn('undefined-or-partial-temporary', text)
        self.assertIn('case 0x401005:', text)
        self.assertEqual(len(compiler.used), 1)
        self.assertIn('\t4\t3\t2\n', compiler.functions().decode())

    def test_import_is_named_but_cannot_be_called(self):
        ops = [['COPY', TMP, [['ram', 0x6000, 4]]], ['CALLIND', None, [TMP]]]
        compiler, source = emit([[A, 6, 'CALL', ops]], slots={0x6000: 'demo.dll!name'})
        self.assertIn('import:demo.dll!name', source)
        self.assertFalse(compiler.calls)
        self.assertEqual(compiler.kinds, {'stop': 1})
        ops.insert(1, ['COPY', TMP, [REG]])
        self.assertIsNone(generate.static_import(ops, {0x6000: 'demo.dll!name'}))

    def test_startup_leave_and_fs_are_guest_only(self):
        sp, bp = ['register', 16, 4], ['register', 20, 4]
        leave = [['COPY', sp, [bp]], ['LOAD', bp, [generate.integer.RAM, sp]],
                 ['INT_ADD', sp, [sp, ['const', 4, 4]]]]
        load = ['unique', 32, 4]
        fs = [['INT_ADD', TMP, [generate.FS_OFFSET, ['const', 0, 4]]],
              ['LOAD', load, [generate.integer.RAM, TMP]], ['COPY', REG, [load]]]
        compiler, _ = emit([[A, 1, 'LEAVE', leave], [A + 1, 6, 'MOV', fs]])
        self.assertEqual(compiler.kinds['native'], 2)
        body = ''.join(compiler.ops.functions.values())
        self.assertIn('exception_list_address', body)
        self.assertIn('s.put(16,4,s.reg(20,4))', body)
        self.assertIn('s.put(20,4,s.load(s.reg(16,4),4))', body)
        fs[0][2][1][1] = 0x18
        self.assertEqual(emit([[A, 6, 'MOV', fs]])[0].kinds['native'], 1)
        broken = [fs[0], ['LOAD', REG, [generate.integer.RAM, TMP]]]
        self.assertEqual(emit([[A, 6, 'MOV', broken]])[0].stops['unknown-thread-field'], 1)
        fs[0][2][1][1] = 0x30
        compiler, _ = emit([[A, 6, 'MOV', fs]])
        self.assertEqual(compiler.stops['unknown-thread-field'], 1)

    def test_typed_service_only_for_corroborated_call_and_owner(self):
        slot, resume = 0x6000, A + 6
        raw = bytes(0x1000) + b'\xff\x15\x00\x60\x00\x00'
        ops = [['COPY', TMP, [['ram', slot, 4]]],
               ['INT_SUB', generate.integer.ESP, [generate.integer.ESP, generate.integer.FOUR]],
               ['STORE', None, [generate.integer.RAM, generate.integer.ESP, ['const', resume, 4]]],
               ['CALLIND', None, [TMP]]]
        row = [A, 6, 'CALL', ops]
        layout = generate.Layout([function(A, A, resume + 1)])
        services = {slot: 'tick_count'}
        self.assertEqual(generate.abi.match(raw, row, layout, services), 'tick_count')
        self.assertIsNone(generate.abi.match(raw[:-1], row, layout, {}))
        self.assertIsNone(generate.abi.match(raw[:-1] + b'\x01', row, layout, services))
        self.assertIsNone(generate.abi.match(raw, row, generate.Layout([function(A, A, resume)]), services))
        ops[2][2][-1][1] += 4
        self.assertIsNone(generate.abi.match(raw, row, layout, services))

    def test_tls_requires_an_exact_encoding_and_selector(self):
        load = ['unique', 32, 4]
        ops = [['INT_ADD', TMP, [generate.FS_OFFSET, ['const', 0x2c, 4]]],
               ['LOAD', load, [generate.integer.RAM, TMP]], ['COPY', REG, [load]]]
        row = [A, 6, 'MOV', ops]
        raw = bytes(0x1000) + b'\x64\xa1\x2c\0\0\0'
        candidate = ('vector', (0, 8, 12))
        self.assertEqual(emit([row])[0].stops['unknown-thread-field'], 1)
        self.assertTrue(generate.boot.tls_ops(row, raw, b'\x04', candidate))
        for opcodes, widths in [(raw[1:], b'\x04'), (raw, b'\x08'), (raw, b''), (raw, b'\x04\x04')]:
            with self.assertRaises(generate.Refuse):
                generate.boot.tls_ops(row, opcodes, widths, candidate)

    def test_initialization_import_loads_are_not_zero_values(self):
        row = [A, 5, 'MOV', [['COPY', REG, [['ram', 0x6000, 4]]]]]
        compiler, _ = emit([row], slots={0x6000: 'demo!data'})
        self.assertIn('import-value:demo!data', compiler.stops)
        compiler, _ = emit([row], slots={0x6000: 'demo!data'}, denied={A: 'offline:gate'})
        self.assertIn('offline:gate', compiler.stops)
        with self.assertRaisesRegex(generate.Refuse, 'inside-instruction'):
            emit([row], denied={A+1: 'offline:gate'})

    def test_terminal_thunk_and_hint_return_are_not_ordinary_edges(self):
        integer = generate.integer
        image = bytes(0x1000) + b'\xe8\x02\0\0\0\xf3\xc3\xc3'
        layout = generate.Layout([function(A, A, A+7), function(A+7, A+7, A+8)])
        compiler = generate.Compiler(layout, image, {}, {})
        compiler.no_return = {A+7: 'import-noreturn:synthetic'}
        call = [['INT_SUB', integer.ESP, [integer.ESP, integer.FOUR]],
                ['STORE', None, [integer.RAM, integer.ESP, ['const', A+5, 4]]],
                ['CALL', None, [['ram', A+7, 4]]]]
        ret = [['LOAD', integer.EIP, [integer.RAM, integer.ESP]],
               ['INT_ADD', integer.ESP, [integer.ESP, integer.FOUR]], ['RETURN', None, [integer.EIP]]]
        for row in ([A, 5, 'CALL', call], [A+5, 2, 'RET', ret]):
            compiler.add(row[0], json.dumps(row).encode('ascii'))
        self.assertEqual(compiler.stops, {'import-noreturn:synthetic': 1})
        self.assertFalse(compiler.calls)
        self.assertIn(b'return ret(m,0x401005,2,0);', compiler.end_band())

    def test_policy_precedes_supported_ops_and_tail_transfer(self):
        tail = [A, 2, 'JMP', [['BRANCH', None, [['ram', A + 2, 4]]]]]
        rows = [tail, [A+2, 1, 'NOP', []]]
        bodies = [function(A, A, A+2), function(A+2, A+2, A+3)]
        compiler, text = emit(rows, functions=bodies)
        self.assertIn('return branch(0x401002,0x401002,0x401002,', text)
        self.assertIn('fn_00401002', text)
        blocked, _ = emit(rows, denied={A+2: 'offline:test'}, functions=bodies)
        self.assertEqual(blocked.kinds, {'stop': 2})
        self.assertIn('offline:test', blocked.stops)
        bodies[1]['thunk'] = '1'
        through_thunk, _ = emit(rows, functions=bodies)
        self.assertEqual(through_thunk.stops['out-of-body-branch'], 1)

    def test_opaque_gaps_and_unowned_code_do_not_become_caller_bytes(self):
        rows = [[A, 1, 'NOP', []], [A+4, 1, 'NOP', []]]
        compiler, text = emit(rows, functions=[function(A, A, A+1)])
        self.assertEqual(compiler.gaps, [(A+1, A+4)])
        self.assertIn('orphan_00401004', text)
        self.assertEqual(compiler.owners[0], [1, 0, 0, 1])
        self.assertEqual(compiler.owners[A], [1, 0, 0, 1])
        self.assertEqual(len(compiler.blocks), 2)

    def test_changed_policy_and_image_never_admitted(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'policy.tsv'
            path.write_bytes(b'')
            with self.assertRaisesRegex(generate.Refuse, 'policy'):
                generate.security_stops(path)
            with self.assertRaisesRegex(generate.Refuse, 'image'):
                generate.emit(Path(tmp), Path(tmp), b'not an application', {})

    def test_generation_receipt_rejects_missing_modified_or_stale_inputs(self):
        with tempfile.TemporaryDirectory() as tmp:
            dest = Path(tmp)
            inputs = {'client': 'original', 'compiler': {'lower': 'sha'}}
            sources = ['image_data.cpp', 'program.cpp', 'bands/00400000.cpp']
            outputs = {'program.json', 'sources.cmake', 'link_symbols.txt', 'functions.tsv', 'sites.tsv', 'gaps.tsv',
                       'image_data.json', 'services.tsv', 'unlisted.bin', 'guest_command.hpp', 'observed_header_fields.hpp',
                       'vfs_bootstrap_catalog.hpp', 'switches.tsv', *sources}
            files = {}
            for name in outputs:
                contents = json.dumps({'sources': sources}).encode() if name == 'program.json' else name.encode()
                generate.commit_output(dest / name, contents)
                files[name] = generate.digest(contents)
            (dest / 'generated.json').write_text(json.dumps({'inputs': inputs, 'files': files}))
            self.assertTrue(generate.current(dest, inputs))
            self.assertFalse(generate.current(dest, {**inputs, 'client': 'different'}))
            self.assertFalse(generate.current(dest, {**inputs, 'compiler': {'lower': 'new'}}))
            path = dest / 'bands/00400000.cpp'
            path.write_bytes(b'altered')
            self.assertFalse(generate.current(dest, inputs))
            path.unlink()
            self.assertFalse(generate.current(dest, inputs))

    def test_storage_stack_window_rejects_changed_width_count_and_overlap(self):
        check = generate.storage_calls.check_argument
        for raw, size in ((b'\x6a\xff', 255), (b'\x6a\x00', 0), (b'\x68\x08', 8),
                          (b'\x68\x00\x02\x00\x00', 0x201), (b'\x6a\x08\x89\x5c\x24\x03', 8),
                          (b'\x6a\x08', None), (b'\x54', None), (b'\x53\x2b\xe0', None)):
            with self.subTest(raw=raw, size=size), self.assertRaises(generate.Refuse):
                check(raw, size)

    def test_storage_window_evidence_cannot_cross_the_argument_or_change_call_role(self):
        check = generate.storage_calls.check_argument
        for code in ('c644240403', 'c784240001000012345678', '895c2410', '889c24bc000000'):
            check(bytes.fromhex('6a28' + code), 40)
        for code in ('c644240301', 'c744240400', 'c64c240401', '889c24ffffffff', '890c2504',
                     '890c24', '894620', '83c701', '8944240489442408'):
            with self.subTest(code=code), self.assertRaises(generate.Refuse):
                check(bytes.fromhex('6a28' + code), 40)
        for pc in (0x62350f, 0x68b5d2):
            with self.subTest(pc=pc), self.assertRaises(generate.Refuse):
                check(bytes.fromhex('6a28'), 40, pc=pc)

    def test_unknown_profiles_cannot_select_a_path(self):
        with tempfile.TemporaryDirectory() as tmp:
            for name in ('', '../cave_track', 'saharr_test_2/..', '--res C:\\'):
                with self.assertRaisesRegex(generate.Refuse, 'unapproved command profile'):
                    generate.select_command(Path(tmp), {}, name)
            self.assertFalse(list(Path(tmp).iterdir()))

    def test_static_link_metadata_contracts(self):
        with tempfile.TemporaryDirectory() as scratch:
            for case in link_regressions.run(strict_link_metadata, Path(scratch), True):
                with self.subTest(case=case['case']):
                    self.assertTrue(case['pass'], case)


if __name__ == '__main__':
    unittest.main()
