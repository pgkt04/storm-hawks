"""Only invented text; exercise selection, preservation and publication failures."""
from hashlib import sha256
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2]/'tools/py25'))
import candidate_tree as tree
from compare_catalog import Candidate, EvidenceError


class PrivateCandidates(unittest.TestCase):
    def setUp(self):
        tmp = TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name).resolve()
        self.target = self.root/'output'
        self.selected = {}
        for i, folder in enumerate(tree.SOURCES):
            name = f'entity/i{i}'
            data = b'# invented\r\n'+str(i).encode()+b'\x80'
            path = folder+f'input_{i}.py.txt'
            file = self.root/path
            file.parent.mkdir(parents=True, exist_ok=True)
            file.write_bytes(data)
            self.selected[name] = Candidate(name, path, 'never-opened.pyc', {'sha256': sha256(data).hexdigest()},
                                            '2'*64, 177, 'synthetic')

    def test_canonical_module_paths_keep_exact_source_bytes(self):
        report = tree.publish(self.root, self.target, self.selected)
        self.assertEqual(report['compiler_status'], 'NOT_TESTED')
        self.assertEqual(report['files'], 3)
        self.assertFalse(report['runtime_authority'])
        self.assertEqual((self.target/'entity/i2.py.txt').read_bytes(), b'# invented\r\n2\x80')
        self.assertEqual(report, tree.verify(self.target, tree.material(self.root, self.selected)))
        with self.assertRaisesRegex(EvidenceError, 'fresh'):
            tree.publish(self.root, self.target, self.selected)

    def test_no_partial_output_on_changed_last_source(self):
        (self.root/self.selected['entity/i2'].source).write_bytes(b'changed')
        with self.assertRaisesRegex(EvidenceError, 'changed'):
            tree.publish(self.root, self.target, self.selected)
        self.assertFalse(self.target.exists())

    def test_added_missing_or_modified_files_are_refused(self):
        tree.publish(self.root, self.target, self.selected)
        extra = self.target/'unlisted.py.txt'
        extra.write_bytes(b'extra')
        with self.assertRaisesRegex(EvidenceError, 'additional'):
            tree.verify(self.target, tree.material(self.root, self.selected))
        extra.unlink()
        file = self.target/'entity/i0.py.txt'
        file.write_bytes(b'not the selected bytes')
        with self.assertRaisesRegex(EvidenceError, 'different'):
            tree.verify(self.target, tree.material(self.root, self.selected))
        file.unlink()
        with self.assertRaisesRegex(EvidenceError, 'missing'):
            tree.verify(self.target, tree.material(self.root, self.selected))

    def test_report_paths_and_unselected_source_roots_never_open(self):
        for path in ('fake.py.txt', tree.SOURCES[0]+'x.pyc', tree.SOURCES[1]+'../x.py.txt'):
            obj = Candidate('demo', path, 'never-opened.pyc', {}, '1'*64, 1, 'synthetic')
            with self.assertRaises(EvidenceError):
                tree.publish(self.root, self.target, {'demo': obj})
            self.assertFalse(self.target.exists())


if __name__ == '__main__':
    unittest.main()
