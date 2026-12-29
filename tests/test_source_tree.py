"""Offline source publication: only invented text fixtures, no compiler or guest inputs."""
import hashlib
import json
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import source_tree as tree


def digest(data):
    return hashlib.sha256(data).hexdigest()


class SourceTree(unittest.TestCase):
    def setUp(self):
        scratch = tempfile.TemporaryDirectory()
        self.addCleanup(scratch.cleanup)
        self.source = Path(scratch.name) / 'snapshot'
        self.dest = self.source.parent / 'standalone'
        self.files = {name: self.save('generated/' + name, name.encode()) for name in tree.GENERATED}
        self.files['sites.tsv'] = self.save('generated/sites.tsv', b'private evidence')
        names = (tree.CMAKE, 'tools/lift/whole/main.cpp', 'tests/lift/test_GuestRam.cpp', 'tools/lift/a.py')
        self.runtime = {name: self.save('source/' + name, name.encode()) for name in names}
        self.save('source/neighbor.dll', b'untrusted')
        self.save('generated/unlisted.hpp', b'not selected')

    def save(self, name, contents):
        target = self.source / name
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(contents)
        return digest(contents)

    def make_link(self, path, target, *, directory=False):
        try:
            path.symlink_to(target, target_is_directory=directory)
        except OSError as exc:
            if getattr(exc, 'winerror', None) == 1314:
                self.skipTest('creating symlinks requires Windows symlink privilege')
            raise

    def seal(self):
        catalog = dict(space='cave_track', inputs=dict(client=tree.IMAGE, listing='fixture'), files=self.files)
        receipt = self.save('generated/generated.json', json.dumps(catalog).encode())
        index = dict(input_sha256=tree.IMAGE, integrity={'generated/generated.json': receipt},
                     source_snapshot=self.runtime, live_clearance=False,
                     program=dict(functions=1, listing='fixture', kinds={'native': 1}),
                     link=dict(functions=1), source_audit=dict(ok=True, kinds={'native': 1}))
        return self.save('INDEX.json', json.dumps(index).encode())

    def test_only_sealed_compile_inputs(self):
        pin = self.seal()
        tree.publish(self.source, self.dest, pin)
        files = {p.relative_to(self.dest).as_posix() for p in self.dest.rglob('*') if p.is_file()}
        expected = {'generated/' + name for name in tree.GENERATED}
        expected.update({tree.CMAKE, 'tools/lift/whole/main.cpp', 'tests/lift/test_GuestRam.cpp', 'source-manifest.json'})
        self.assertEqual(files, expected)
        with self.assertRaisesRegex(ValueError, 'fresh'):
            tree.publish(self.source, self.dest, pin)
        self.assertEqual((self.dest / tree.CMAKE).read_bytes(), tree.CMAKE.encode())

    def test_changed_source_does_not_publish_a_partial_project(self):
        pin = self.seal()
        for file in ('generated/bands/008a0000.cpp', 'source/tools/lift/whole/main.cpp'):
            path = self.source / file
            data = path.read_bytes()
            path.write_bytes(b'X' + data[1:])
            with self.assertRaisesRegex(ValueError, 'changed build input'):
                tree.publish(self.source, self.dest, pin)
            self.assertFalse(self.dest.exists())
            path.write_bytes(data)

    def test_a_dangling_destination_is_not_fresh(self):
        target = self.dest.with_name('not-requested')
        self.make_link(self.dest, target, directory=True)
        with self.assertRaisesRegex(ValueError, 'fresh'):
            tree.publish(self.source, self.dest, self.seal())
        self.assertTrue(self.dest.is_symlink())
        self.assertFalse(target.exists())

    def test_hash_matching_metadata_must_still_be_local(self):
        pin = self.seal()
        for rel in ('INDEX.json', 'generated/generated.json'):
            path = self.source / rel
            outside = self.source.parent / path.name
            path.rename(outside)
            self.make_link(path, outside)
            with self.assertRaisesRegex(ValueError, 'linked'):
                tree.publish(self.source, self.dest, pin)
            self.assertFalse(self.dest.exists())
            path.unlink()
            outside.rename(path)

    def test_reviewed_case_aliases_of_build_inputs_are_not_ignored(self):
        self.files['SOURCES.CMAKE'] = self.files['sources.cmake']
        with self.assertRaisesRegex(ValueError, 'source set'):
            tree.publish(self.source, self.dest, self.seal())
        self.assertFalse(self.dest.exists())
        del self.files['SOURCES.CMAKE']
        self.runtime['tools/lift/cmakelists.txt'] = self.runtime[tree.CMAKE]
        with self.assertRaisesRegex(ValueError, 'ambiguous'):
            tree.publish(self.source, self.dest, self.seal())
        self.assertFalse(self.dest.exists())

    def test_changed_pin_incomplete_inventory_and_traversal(self):
        self.seal()
        with self.assertRaisesRegex(ValueError, 'reviewed digest'):
            tree.publish(self.source, self.dest, '0' * 64)
        for key in ('../other.cpp', 'tools/lift/../../other.hpp', 'tools/lift/whole/MAIN.cpp'):
            self.runtime[key] = 'f' * 64
            with self.assertRaisesRegex(ValueError, 'ambiguous'):
                tree.publish(self.source, self.dest, self.seal())
            del self.runtime[key]
        del self.files['operations/a.cpp']
        with self.assertRaisesRegex(ValueError, 'source set'):
            tree.publish(self.source, self.dest, self.seal())
        self.assertFalse(self.dest.exists())


if __name__ == '__main__':
    unittest.main()
