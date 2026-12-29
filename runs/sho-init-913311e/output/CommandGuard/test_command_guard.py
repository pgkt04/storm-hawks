"""Isolated synthetic guard probes. No guest file or profile reads."""
import hashlib
import json
from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import command_guard as guard


CAVE = 'cave_track'
SAHARR = 'saharr_test_2'
MODULE = r'C:\Storm Hawks Sky Race\dev\game\sho.exe'


def encode(plan):
    return json.dumps(plan, sort_keys=True).encode('ascii')


class CommandGuardTests(unittest.TestCase):
    def setUp(self):
        self.plan, self.prefix = guard._fixture(CAVE)

    def reject(self, data, space=CAVE):
        with self.assertRaises(ValueError):
            guard.validate_command_plan(data, space=space)

    def test_literal_guest_storage(self):
        # Captured independent CommandLine prefix digests; verify fields as LE32 guest pointers.
        for name, digest in (
            (CAVE, 'acd5b4aa310b1f125c47927b07e8d2a2620063e9eca4a1c15056a26c60a4619e'),
            (SAHARR, 'bf4852aa045910081b52c80dd4d68ffdd2c0fb2a1fa0823b8147a40739cd0d10'),
        ):
            plan, _ = guard._fixture(name)
            raw = guard.validate_command_plan(encode(plan), space=name)
            self.assertEqual(hashlib.sha256(raw).hexdigest(), digest)
            self.assertEqual(struct.unpack_from('<4I', raw), (0x300010, 0x30003B, 0, 0))
            self.assertEqual(raw[16:].decode('ascii').split('\0'), [
                f'"{MODULE}"', MODULE, MODULE, 'C:\\runs\\offline\\' + name, '',
            ])
            self.assertEqual(raw[0x3A], 0)
            self.reject(encode(plan), SAHARR if name == CAVE else CAVE)

    def test_never_accept_a_rebased_or_aliased_cwd(self):
        for cwd in (r'C:\runs\offline\..\etc', r'\\server\share', r'\\?\C:\runs\offline\cave_track',
                    r'\\.\pipe\p', r'\runs\offline\cave_track', 'C:relative', r'C:\runs\offline\CAVE_TRACK',
                    'C:/runs/offline/cave_track', 'C:\\runs\\offline\\cave_track.', 'cave_track\0x',
                    'cave_track:alt', r'%USERPROFILE%\runs', r'C:\runs\offline\saharr_test_2'):
            with self.subTest(cwd=cwd):
                self.plan['cwd'] = cwd
                self.plan['page']['initial_hex'] = (self.prefix[:0x8D] + cwd.encode() + b'\0').hex()
                self.reject(encode(self.plan))
        for space in ('../cave_track', 'CAVE_TRACK', r'\\server\share', None):
            self.reject(encode(guard._fixture(CAVE)[0]), space)

    def test_no_extra_inputs_or_renames(self):
        roots = self.plan['resource_roots']
        for key, value in (
            ('module', 'skyrace-offline.exe'), ('module', MODULE.replace('sho.exe', 'SHO.EXE')),
            ('module_xml', self.plan['cwd'] + r'\paths.xml'), ('fixture', 'runs/offline/../cave_track'),
            ('command', MODULE), ('command', f'"{MODULE}" --res remote'),
            ('command', f'"{MODULE}"\0-r x'), ('argv', [MODULE, '-r', r'\\server\share']),
            ('environment', ['BW_RES_PATH=C:\\local']), ('winmain_tail', ' '),
            ('profile_overlay', True), ('resource_roots', roots[::-1]),
            ('resource_roots', roots + [self.plan['cwd']]),
            ('resource_roots', [roots[0] + 'ources', roots[1]]),
            ('resource_roots', [roots[0], roots[1].replace('packed', 'local')]),
            ('host_files', []), ('launch_clearance', True), ('observed_execution', True),
            ('image_sha256', '0' * 64), ('status', 'observed'),
        ):
            with self.subTest(key=key, value=value):
                self.reject(encode({**self.plan, key: value}))

    def test_serialized_memory_and_abi(self):
        page = self.plan['page']
        for offset in range(len(self.prefix)):
            changed = bytearray(self.prefix)
            changed[offset] ^= 1
            page['initial_hex'] = changed.hex()
            with self.subTest(offset=offset):
                self.reject(encode(self.plan))
        page['initial_hex'] = self.prefix.hex()
        for key, value in (('base', 0x8A4000), ('rights', 'read'), ('rest', 'host'),
                           ('size', 8192), ('initial_hex', self.prefix.hex() + '00'),
                           ('initial_hex', self.prefix[:-1].hex()), ('host_path', None)):
            self.reject(encode({**self.plan, 'page': {**page, key: value}}))
        for table in (page['addresses'], self.plan['requires_typed_data_read_not_iat_write'],
                      self.plan['getmainargs_expected_outputs_only']):
            for key, value in table.items():
                with self.subTest(key=key):
                    table[key] = value + 4 if isinstance(value, int) else value[::-1]
                    self.reject(encode(self.plan))
                    table[key] = value

    def test_strict_json_boundary(self):
        raw = encode(self.plan)
        for data in (raw + b'{}', b'[]', b'\xff', b'[' * 1500 + b']' * 1500,
                     raw + b' ' * (guard.MAX_JSON + 1 - len(raw)),
                     raw.replace(b'"schema": 1', b'"schema": true'),
                     raw.replace(b'"launch_clearance": false', b'"launch_clearance": 0'),
                     raw.replace(b'"schema": 1', b'"schema": 1.0'),
                     raw.replace(b'"schema": 1', b'"schema": NaN'),
                     raw.replace(b'"argv": [', b'"argv": [], "argv": [', 1),
                     raw.replace(b'"rest":', b'"r\\u0065st": "file", "rest":'),
                     raw.replace(b'"environment": [], ', b'')):
            with self.subTest(data=data[:32]):
                self.reject(data)
        self.plan['getmainargs_expected_outputs_only']['argc'][1] = True
        self.reject(encode(self.plan))


if __name__ == '__main__':
    unittest.main()
