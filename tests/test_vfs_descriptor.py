"""Synthetic, memory-only controls. No Git, checkout file or executable inputs."""

import hashlib
from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import vfs_descriptor as v


MODULE = b'<root><Paths><Path> ../res </Path><Path> ../big_res_packed </Path></Paths></root>'


def pack(children, *, additions=(), dictionary=None):
    # Independent little-endian fixture writer. Children are (name, kind, value).
    def words(fields):
        for name, kind, value in fields:
            yield name
            if kind == 0:
                yield from words(value)

    names = sorted(set(words(children)) | set(additions)) if dictionary is None else dictionary

    def section(fields):
        header = bytearray(struct.pack('<HI', len(fields), 1 << 28))
        values = bytearray()
        for name, kind, value in fields:
            values.extend(section(value) if kind == 0 else value)
            header.extend(struct.pack('<HI', names.index(name), len(values) | (kind << 28)))
        return header + values

    return b'EN\xa1b\0' + b'\0'.join(n.encode('ascii') for n in names) + b'\0\0' + section(children)


def group(name, *children):
    return name, 0, children


def text(name, value):
    return name, 1, value


def asset(value=b'gui/a.png'):
    return (group('system', text('loadingScreen', value)),)


def overwrite(raw, where, replacement):
    return raw[:where] + replacement + raw[where + len(replacement):]


class Provenance(unittest.TestCase):
    def test_regular_blob_listing_is_exact(self):
        rows = [f'100644 blob {p.oid}\t{v.source_name(p)}\0'.encode('ascii') for p in
                (v.RESOURCES[1], v.MODULE, v.RESOURCES[0])]
        good = b''.join(rows)
        v.check_listing(good)
        for label, bad in {
            'symlink': good.replace(b'100644', b'120000', 1),
            'executable': good.replace(b'100644', b'100755', 1),
            'submodule': good.replace(b'100644 blob', b'160000 commit', 1),
            'wrong blob': good.replace(v.MODULE.oid.encode(), v.RESOURCES[0].oid.encode()),
            'profile alias': good.replace(b'/game/paths.xml', b'/profile/paths.xml'),
            'case alias': good.replace(b'/res/resources.xml', b'/res/Resources.xml'),
            'duplicate': rows[0] + good,
            'missing': rows[1] + rows[2],
            'reordered': rows[2] + rows[1] + rows[0],
            'truncated': good[:-1],
        }.items():
            with self.subTest(label=label), self.assertRaises(v.Rejected):
                v.check_listing(bad)

    def test_changed_but_well_formed_bytes_are_not_approved(self):
        good = pack(asset())
        changed = pack(asset(b'gui/b.png'))
        # Both parse completely, same fields, sizes, and harmless reference grammar.
        # Only the reviewed bytes have authority, and shortening is not accepted either.
        self.assertEqual(v.check_packed(good), v.check_packed(changed))
        pin = v.Pin('res', 'resources.xml', 'unused', len(good), hashlib.sha256(good).hexdigest())
        v.check_pin(pin, good)
        for bad in (changed, good[:-1], good + b'\0'):
            with self.subTest(size=len(bad)), self.assertRaises(v.Rejected):
                v.check_pin(pin, bad)


class ModuleDescriptor(unittest.TestCase):
    def test_only_module_root_order_not_guest_aliases(self):
        v.check_paths(MODULE)
        v.check_paths(MODULE.replace(b'<Paths>', b'<Paths>\n<!-- Path precedence is in order of listing. -->\n'))
        for label, bad in {
            'reordered': MODULE.replace(b'../res', b'@@').replace(b'../big_res_packed', b'../res').replace(b'@@', b'../big_res_packed'),
            'profile overlay': MODULE.replace(b'../res', b'../profile'),
            'duplicate': MODULE.replace(b'../big_res_packed', b'../res'),
            'additional root': MODULE.replace(b'</Paths>', b'<Path>../extra</Path></Paths>'),
            'slash repair': MODULE.replace(b'../res', b'..\\res'),
            'entity': MODULE.replace(b'../res', b'&#46;./res'),
            'attribute': MODULE.replace(b'<Paths>', b'<Paths source="other.xml">'),
            'PI': b'<?xml-stylesheet href="other.xml"?>' + MODULE,
            'DTD': b'<!DOCTYPE root []>' + MODULE,
            'comment data': MODULE.replace(b'<Paths>', b'<Paths><!-- other data -->'),
            'NUL': MODULE.replace(b'../res', b'../res\0'),
            'oversized': MODULE + b' ' * v.MAX_FILE,
        }.items():
            with self.subTest(label=label), self.assertRaises(v.Rejected):
                v.check_paths(bad)


class PackedDescriptor(unittest.TestCase):
    def test_all_typed_leaves_including_valid_repeated_font(self):
        fields = (group('system', group('consoleFonts', text('font', b'system_small.font'),
                                        text('font', b'system_large.font')),
                        text('scriptsConfigXML', b'scripts_config.xml'), text('loadingScreen', b'gui/a.png')),
                  group('environment', text('defaultEditorSpace', b'helpers/spaces/pe'),
                        text('footprintThreshold', b'0.031'), ('terrainTextureSpacing', 2, b'\x04')))
        self.assertEqual(v.check_packed(pack(fields)),
                         v.Coverage(names=9, sections=4, references=4, directories=1, decimals=1, integers=1))

    def test_unknown_or_indirect_content(self):
        cases = [asset(ref) for ref in (b'gui/../b.png', b'/gui/b.png', b'gui//b.png', b'gui\\b.png',
                                        b'C:/gui/b.png', b'https://gui/b.png', b'gui/b.png\0', b'gui/b.png ',
                                        b'gui/b.py', b'gui/b.dll', b'gui/b.pem', b'system/plugins/x.xml',
                                        b'elsewhere/ok.png', b'gui/%2e.png', b'gui/\xff.png', b'<script/>', b'')]
        cases += [
            (group('system', text('unknown', b'gui/a.png')),),
            (group('unreviewed', text('loadingScreen', b'gui/a.png')),),
            (group('system', ('loadingScreen', 5, b'gui/a.png')),),
            (group('system', ('loadingScreen', 2, b'\x04')),),
            (group('system', text('fontRoot', b'helpers/scripts/')),),
            (group('system', text('scriptsConfigXML', b'other.xml')),),
            (group('environment', text('footprintThreshold', b'nan')),),
            (group('environment', ('chunkParticleStagger', 2, b'\x01\x00')),),
            (group('environment', text('chunkParticleStagger', b'gui/a.png')),),
            (group('system', text('loadingScreen', b'gui/a.png'), text('loadingScreen', b'gui/b.png')),),
            (group('system', group('consoleFonts', *[text('font', b'system_small.font')] * 5)),),
            (group('system', group('consoleFonts', group('system', text('loadingScreen', b'gui/a.png')))),),
        ]
        for i, fields in enumerate(cases):
            with self.subTest(case=i), self.assertRaises(v.Rejected):
                v.check_packed(pack(fields))

    def test_complete_framing_even_in_nested_sections(self):
        good = pack(asset())
        root = good.index(b'\0\0', 5) + 2
        nested = root + 12
        two = pack((group('system', text('loadingScreen', b'gui/a.png'), text('textureDetailLevels', b'maps/b.xml')),))
        second_end = two.index(b'\0\0', 5) + 2 + 12 + 14
        bad = {
            'wrong version': overwrite(good, 4, b'\x01'),
            'unterminated name': b'EN\xa1b\0' + b'a' * 33,
            'illegal name': good.replace(b'loadingScreen', b'loading/creen'),
            'unsorted dictionary': pack(asset(), dictionary=['system', 'loadingScreen']),
            'duplicate dictionary name': pack(asset(), dictionary=['loadingScreen', 'loadingScreen', 'system']),
            'trailing unused dictionary name': pack(asset(), additions=('unused',)),
            'missing child header': good[:root + 10],
            'too many children': overwrite(good, root, b'\xff\xff'),
            'hidden own value': overwrite(good, root + 2, struct.pack('<I', 0x10000001)),
            'nonempty group claimed as text': overwrite(good, root + 11, b'\x10'),
            'invalid name index': overwrite(good, nested + 6, b'\xff\xff'),
            'zero-length child': overwrite(good, nested + 8, struct.pack('<I', 1 << 28)),
            'backward extent': overwrite(two, second_end, struct.pack('<I', 0x10000001)),
            'child runs past parent': overwrite(good, nested + 8, struct.pack('<I', 0x1fffffff)),
            'nested tail inside root extent': overwrite(good, root + 8, struct.pack('<I', len(good) - nested + 1)) + b'X',
            'root tail': good + b'X',
            'last byte missing': good[:-1],
            'oversized object': good + b'\0' * v.MAX_FILE,
        }
        for label, blob in bad.items():
            with self.subTest(label=label), self.assertRaises(v.Rejected):
                v.check_packed(blob)


if __name__ == '__main__':
    unittest.main()
