"""Synthetic ls-tree records only. No subprocess or external fixtures."""

import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(__file__))
from vfs_assets import PREFIX, emit, gate_name, inventory


def row(name, root=b'res', mode=b'100644 blob'):
    return mode + b' ' + b'a' * 40 + b'\t' + PREFIX.encode('ascii') + root + b'/' + name + b'\0'


class AssetNames(unittest.TestCase):
    def test_sorted_and_both_origins_preserved(self):
        records = (row(b'version.xml', b'big_res_packed') + row(b'resources.xml', b'big_res_packed')
                   + row(b'SHOConfig.xml') + row(b'resources.xml') + row(b'engine_config.xml'))
        keys, report = inventory(records)
        self.assertEqual(keys, [('res', 'engine_config.xml'), ('res', 'resources.xml'),
                                ('big_res_packed', 'resources.xml'), ('res', 'SHOConfig.xml'),
                                ('big_res_packed', 'version.xml')])
        self.assertEqual(report['shared'], ['resources.xml'])
        self.assertEqual(report['distinct_names'], 4)
        self.assertTrue(all('VfsApproval::unchecked' in line for line in emit(keys)))

    def test_metadata_not_authority(self):
        names = [b'player.dat', b'gui/common.bsd', b'entities/client/particles.bpf',
                 b'scripts_config.xml', b'entities/common/Lib/example.txt', b'plugins/data.xml',
                 b'shaders/formats/default.xml', b'key.privkey', b'key.pubkey', b'test.py',
                 b'payload.pyc', b'plugin.dll', b'program.exe', b'command.bat', b'objects.so',
                 b'particles/track.fsb', b'particles/track.fev', b'a.au', b'a.mp3', b'a.wav',
                 b'a.ogg', b'a.mid', b'a.mp4', b'a.avi', b'gui/art.dds', b'gui/art.png',
                 b'art.gif', b'art.jpg', b'mesh.primitives', b'mesh.visual', b'mesh.model',
                 b'gui/bad.xml.py', b'gui/bad.py.xml', b'gui/bad.xml\t.png', b'gui/\xff.xml']
        keys, report = inventory(b''.join(row(n) for n in names) + row(b'gui/loading.gui'))
        self.assertEqual(keys, [('res', 'gui/loading.gui')])
        counts = report['counts']['res']
        self.assertEqual(counts['outside_w5_name_policy'] + counts['outside_metadata_families'], len(names))

    def test_executable_symlink_submodule_are_not_data(self):
        records = b''.join(row(b'resources.xml', mode=mode) for mode in
                            (b'100755 blob', b'120000 blob', b'160000 commit', b'040000 tree'))
        keys, report = inventory(records)
        self.assertFalse(keys)
        self.assertEqual(report['counts']['res']['not_plain_blob'], 4)

    def test_duplicate_or_case_alias_fails_whole_table(self):
        records = row(b'particles/Sample.xml') + row(b'engine_config.xml')
        for bad in (row(b'particles/Sample.xml'), row(b'particles/sAmple.xml'),
                    row(b'particles/sample.xml', b'big_res_packed')):
            with self.assertRaises(ValueError):
                inventory(records + bad)

    def test_wrong_roots_or_bad_framing(self):
        good = row(b'resources.xml')
        for bad in (b'', good[:-1], good + b'\0', b'missing-tab\0', good + row(b'', b'res'),
                    row(b'resources.xml', b'profile'), good.replace(b'Storm ', b'Other '),
                    good.replace(b'100644', b'garbage'), good.replace(b'a' * 40, b'0' * 39)):
            with self.assertRaises(ValueError):
                inventory(bad)

    def test_gate_byte_boundary(self):
        longest = b'abc/' + b'x' * 251 + b'.xml'
        self.assertTrue(gate_name(longest))
        self.assertFalse(gate_name(b'a' + longest))
        self.assertFalse(gate_name(b'x' * 252 + b'.xml'))
        self.assertTrue(gate_name(b'a b/D-e_f9.XML'))
        for name in (b'', b'.xml', b'../a.xml', b'/a.xml', b'c:/a.xml', b'\\\\x\\a.xml', b'c:a.xml',
                     b'x.xml:ads', b'a//b.xml', b'x.y/b.xml', b'.hidden.xml', b'a. .xml',
                     b'x.xml\0suffix', b' a.xml', b'a .xml', b'a /x.xml', b'a.xml ', b'a\nb.xml',
                     b'x\x7f.xml', b'\xc3\xa9.xml', b'NUL.xml', b'CoM0/a.xml', b'lpt9.XML', b'aux/a.xml',
                     b'res/a.xml', b'PrOfIle/a.xml', b'BIG_RES_PACKED/a.xml', b'plugins/x.xml',
                     b'x/server/y.xml', b'Network/x.xml', b'dyn/y.xml', b'updater/y.xml'):
            self.assertFalse(gate_name(name), name)

    def test_world_cell_shapes(self):
        names = [b'spaces/a/abcd0099o.chunk', b'helpers/spaces/a/00Nm0012i.cdata',
                 b'spaces/b/space.settings', b'spaces/a/notcell.chunk', b'spaces/a/demo.py.cdata']
        keys, _ = inventory(b''.join(row(n) for n in names))
        self.assertEqual([name.encode('ascii') for _, name in keys], sorted(names[:3]))


if __name__ == '__main__':
    unittest.main()
