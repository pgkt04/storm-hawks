from struct import pack, pack_into
import tempfile
import unittest
from pathlib import Path

from client import package

RVA = 0x1000


def program(modules=('KERNEL32.dll',), *, delayed=(), extra=b''):
    """A one-section PE32 image whose import tables name one ordinal per module."""
    body = bytearray()

    def put(data):
        body.extend(bytes(-len(body) % 4))
        at = RVA+len(body)
        body.extend(data)
        return at

    def entries(names):
        return [(put(name.encode('ascii')+b'\0'), put(pack('<II', 0x80000001, 0))) for name in names]

    rows = b''.join(pack('<5I', thunks, 0, 0, name, thunks) for name, thunks in entries(modules))
    table = put(rows+bytes(20))
    rows = b''.join(pack('<8I', 1, name, 0, thunks, thunks, 0, 0, 0) for name, thunks in entries(delayed))
    delay = put(rows+bytes(32)) if delayed else 0
    put(extra)
    image = bytearray(0x200)
    image[:2] = b'MZ'
    pack_into('<I', image, 60, 0x40)
    pack_into('<4sHHIIIHH', image, 0x40, b'PE\0\0', 0x14c, 1, 0, 0, 0, 224, 0x102)
    pack_into('<H', image, 0x58, 0x10b)
    pack_into('<I', image, 0x58+28, 0x400000)
    pack_into('<II', image, 0x58+56, RVA+len(body), 0x200)
    pack_into('<I', image, 0x58+92, 16)
    pack_into('<II', image, 0x58+96+8, table, 40)
    pack_into('<II', image, 0x58+96+13*8, delay, 64 if delay else 0)
    pack_into('<8sIIII', image, 0x58+224, b'.rdata', len(body), RVA, len(body), 0x200)
    return bytes(image+body)


class PackageImports(unittest.TestCase):
    def refused(self, library, data):
        with self.assertRaisesRegex(ValueError, 'SkyClient.exe depends on.*'+library.replace('.', r'\.')):
            package.imports('SkyClient.exe', data)

    def test_windows_only_program_is_accepted(self):
        data = program(('KERNEL32.dll', 'WINMM.dll'), delayed=('dwmapi.dll',))
        self.assertEqual(package.imports('SkyClient.exe', data), ['dwmapi.dll', 'kernel32.dll', 'winmm.dll'])

    def test_runtime_and_network_libraries_are_refused(self):
        for library in ('python25.dll', 'msvcr71.dll', 'msvcrt.dll', 'vcruntime140.dll', 'msvcp140.dll',
                        'ucrtbase.dll', 'api-ms-win-crt-runtime-l1-1-0.dll', 'ws2_32.dll'):
            with self.subTest(library):
                self.refused(library, program(('KERNEL32.dll', library.upper())))
                self.refused(library, program(delayed=(library,)))

    def test_exported_python_api_is_refused(self):
        data = bytearray(program())
        pack_into('<II', data, 0x58+96, RVA, 40)
        with self.assertRaisesRegex(ValueError, 'SkyGuard.exe exports symbols'):
            package.imports('SkyGuard.exe', bytes(data))

    def test_library_loaded_by_name_is_refused(self):
        self.refused('python25.dll', program(extra=b'\0python25.dll\0'))
        self.refused('msvcr71.dll', program(extra='\0MSVCR71.dll\0'.encode('utf-16-le')))
        # The guard compares loaded module names with these prefixes. They name no file.
        prefixes = b'\0python\0msvcr\0msvcp\0vcruntime\0ucrtbase\0api-ms-win-crt-\0kernel32.dll\0'
        self.assertEqual(package.imports('SkyClient.exe', program(extra=prefixes)), ['kernel32.dll'])

    def test_whole_package_is_checked_and_profiles_are_not_searched(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            for name in (*package.PROGRAMS, 'profile/private.dll'):
                (root/name).parent.mkdir(exist_ok=True)
                (root/name).write_bytes(program())
            self.assertEqual(package.verify(root), dict.fromkeys(package.PROGRAMS, ['kernel32.dll']))
            self.assertEqual(package.leftovers(root), [])
            (root/'app/python25.dll').write_bytes(program())
            self.assertEqual(package.leftovers(root), ['app/python25.dll'])
            nested = root/'app/data'
            nested.mkdir()
            for file in ('script.py', 'external.pyc', 'source.py.txt', 'plugin.pyd'):
                (nested/file).write_bytes(b'not executable')
            self.assertEqual(package.leftovers(root), ['app/data/external.pyc', 'app/data/plugin.pyd',
                                                        'app/data/script.py', 'app/data/source.py.txt', 'app/python25.dll'])
            (root/'app/SkyGuard.exe').write_bytes(program(('python25.dll',)))
            with self.assertRaisesRegex(ValueError, 'SkyGuard.exe'):
                package.verify(root)


if __name__ == '__main__':
    unittest.main()
