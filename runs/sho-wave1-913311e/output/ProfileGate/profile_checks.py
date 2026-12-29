"""Focused offline checks. Fixtures are inert synthetic bytes in a new scratch directory."""

import argparse
import hashlib
import os
from pathlib import Path
import sys
import tempfile
import unittest

# With -I, admit only this trusted checker directory; never a package/resource/profile directory.
sys.path.insert(0, str(Path(__file__).resolve().parent))
import profile_gate as gate


class Boundary(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(dir=SCRATCH)
        self.addCleanup(self.temp.cleanup)
        self.base = Path(self.temp.name)
        self.work = self.base / 'profile'
        self.dev = self.base / 'dev'
        self.values = {'offline.txt': b'cave_track', 'paths.xml': b'<root/>',
                       'entities/client/particles.bpf': b'{}', 'gui/common.bsd': b'{}',
                       'SHOConfig.xml': b'<root/>'}
        self.seed = b"{'name':'A'}\n"
        self.initial = (len(self.seed), hashlib.sha256(self.seed).hexdigest())
        for name, value in dict(self.values, **{'player.dat': self.seed}).items():
            self.put(self.work, name, value)

    def put(self, root, name, data):
        path = root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)
        return path

    def check(self):
        return gate.profile(self.work, self.values, self.initial)

    def refusal(self, reason, fn, *args):
        with self.assertRaises(gate.Blocked) as ctx:
            fn(*args)
        self.assertEqual(ctx.exception.issue['reason'], reason)

    def test_changed_same_size_and_longer_saves_are_never_reseeded(self):
        for value in [b"{'name':'B'}\n", b"{'name':'B', 'count': 2}\n"]:
            with self.subTest(value_length=len(value)):
                path = self.put(self.work, 'player.dat', value)
                self.refusal('noninitial_save_preserved', self.check)
                self.assertEqual(path.read_bytes(), value)

    def test_missing_save_remains_missing(self):
        path = self.work / 'player.dat'
        path.unlink()
        self.refusal('missing_entry', self.check)
        self.assertFalse(path.exists())

    def test_aliased_save_and_config_with_correct_bytes_block(self):
        for name, reason in [('player.dat', 'save_redirected_or_aliased'), ('SHOConfig.xml', 'aliased_file')]:
            with self.subTest(name=name):
                path = self.work / name
                external = self.base / ('outside-' + name)
                os.link(path, external)
                self.refusal(reason, self.check)
                self.assertTrue(os.path.samefile(path, external))
                self.assertEqual(external.read_bytes(), self.seed if name == 'player.dat' else self.values[name])
                external.unlink()

    def test_profile_only_accepts_expected_resource_roots_in_order(self):
        self.dev.mkdir()
        copies = {n: b'fixture' for n in gate.COPIES.values()}
        values = gate.expected_profile(self.dev, self.work, 'cave_track', copies)
        self.assertEqual(values['paths.xml'], b'<root><Paths><Path>../dev/res</Path>'
                                             b'<Path>../dev/big_res_packed</Path></Paths></root>')
        for name, data in values.items():
            self.put(self.work, name, data)
        self.assertEqual(gate.profile(self.work, values, self.initial)['save'], 'pinned_synthetic_initial')
        reversed_paths = b'<root><Paths><Path>../dev/big_res_packed</Path><Path>../dev/res</Path></Paths></root>'
        path = self.put(self.work, 'paths.xml', reversed_paths)
        self.refusal('profile_content_changed', gate.profile, self.work, values, self.initial)
        self.assertEqual(path.read_bytes(), reversed_paths)

    def test_marker_cannot_have_an_extra_line(self):
        path = self.put(self.work, 'offline.txt', b'cave_track\n(0,0,0)')
        self.refusal('size_exceeds_bound', self.check)
        self.assertEqual(path.read_bytes(), b'cave_track\n(0,0,0)')

    def test_cwd_overlay_and_unknown_directory_never_accepted(self):
        path = self.put(self.work, 'entities/client/extra.py', b'# inert fixture\n')
        self.refusal('unexpected_overlay_entry', self.check)
        path.unlink()
        (self.work / 'lib').mkdir()
        self.refusal('unexpected_overlay_entry', self.check)

    def test_expected_nested_dir_must_not_redirect(self):
        local = self.work / 'gui'
        outside = self.base / 'outside'
        local.rename(outside)
        if os.name == 'nt':
            import _winapi
            _winapi.CreateJunction(str(outside), str(local))
        else:
            local.symlink_to(outside, target_is_directory=True)
        self.refusal('redirected_or_wrong_type', self.check)
        self.assertEqual((outside / 'common.bsd').read_bytes(), self.values['gui/common.bsd'])

    def resource_fixture(self):
        names = set(gate.CONFIG) | {'res/spaces/cave_track/space.settings', 'res/spaces/cave_track/member.chunk',
                                    'res/entities/client/paired.py', 'res/entities/client/paired.pyc',
                                    'big_res_packed/entities/common/Lib/module.pyc', 'res/gui/sample.gui'}
        canonical = {n: b'fixture\n' for n in names}
        for name, data in canonical.items():
            self.put(self.dev, name, data)
        return {n: gate.blob_id(data) for n, data in canonical.items()}

    def test_content_gate_covers_competing_source_library_section_and_map(self):
        files = self.resource_fixture()
        for name in ['res/entities/client/paired.py', 'big_res_packed/entities/common/Lib/module.pyc',
                     'res/gui/sample.gui', 'res/spaces/cave_track/member.chunk']:
            with self.subTest(name=name):
                path = self.put(self.dev, name, b'changed\n')
                self.refusal('content_not_pinned', gate.resources, self.dev, files, ('cave_track',))
                path.write_bytes(b'fixture\n')

    def test_new_packed_search_candidate_blocks_without_opening_it(self):
        files = self.resource_fixture()
        self.put(self.dev, 'big_res_packed/entities/common/Lib/module.py', b'new\n')
        self.refusal('unexpected_overlay_entry', gate.resources, self.dev, files, ('cave_track',))

    def test_only_text_files_allow_uniform_checkout_eol_translation(self):
        oid = gate.blob_id(b'a\nb\n')
        for name in ['mod.py', 'tool.pyw']:
            path = self.put(self.dev, name, b'a\r\nb\r\n')
            self.assertEqual(gate.pinned_bytes(self.dev, name, oid), (b'a\nb\n', True))
            self.assertEqual(path.read_bytes(), b'a\r\nb\r\n')
        self.put(self.dev, 'mod.pyc', b'a\r\nb\r\n')
        self.refusal('content_not_pinned', gate.pinned_bytes, self.dev, 'mod.pyc', oid)
        self.put(self.dev, 'mixed.py', b'a\r\nb\n')
        self.refusal('content_not_pinned', gate.pinned_bytes, self.dev, 'mixed.py', oid)

    def test_report_cannot_replace_existing_file_or_write_anywhere_in_repo(self):
        existing = self.put(self.base, 'existing.json', b'untouched')
        with self.assertRaises(FileExistsError):
            gate.emit({}, self.work, str(existing))
        self.assertEqual(existing.read_bytes(), b'untouched')
        path = self.work / 'new.json'
        self.refusal('report_destination_must_be_outside_repo_and_unredirected', gate.emit, {}, self.work, str(path))
        self.assertFalse(path.exists())


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--scratch', type=Path, required=True, help='existing private fixture directory')
    SCRATCH = parser.parse_args().scratch.resolve(strict=True)
    unittest.main(argv=[sys.argv[0]], verbosity=2)
