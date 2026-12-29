from struct import pack
import tempfile
import unittest
from pathlib import Path

from tools.importers import sounds


def _text(value):
    return pack('<I', len(value)+1) + value.encode('ascii') + b'\0'


def _bank(rows):
    """rows: (file name, rate, channels, PCM16 bytes[, mode bits])."""
    headers = waves = b''
    for name, rate, channels, pcm, *extra in rows:
        stored = pcm + bytes(-len(pcm) % 32 + 32)
        frames = len(pcm)//(2*channels)
        mode = 0x2110 | (0x20 if channels == 1 else 0x40) | sum(extra)
        headers += pack('<H30s6I4H16x', 80, name.encode('ascii'), frames, len(stored), 0, frames-1, mode, rate,
                        255, 128, 128, channels)
        waves += stored
    headers += bytes(-(24+len(headers)) % 32)
    return b'FSB3' + pack('<5I', len(rows), len(headers), len(waves), 0x30001, 0) + headers + waves


# An event as SHOsound.fev stores it. The varying fields are volume, variation, 2D/3D, sound and one-shot.
_PLAIN = ('0000803f 00000000 00000000 00000000 80000000 01000000 08001800 0000803f 00401c46 00000000 0000803f 0000803f'
          '00000000 00000000 00000000 00000000 00000000 00000000 0000b443 0000b443 0000803f 01000000 0000803f 00000000'
          '00000000 00000000 00000000 00000000 0000803f 0000803f 00000000 01000000 0200ffff ffff0100 00000000 00000000'
          '0000803f 00000000 00000000 ffffffff 00000000 00000000 00000000 00000000 00000000 00000000 0000803f 000080bf'
          '000080bf 02000000 02000000 00000000 00000000 01000000')
_SOUND = ('03000000 00000000 00000000 01000000 0000803f 01000000 0000803f 0000803f 0000803f 00000000 01000000 00000000'
          '00000000 00000000 00000000 01000000 00000000 64000000')


def _event(sound, once, volume=1., variation=0., placed=False):
    raw = bytearray.fromhex(_PLAIN)
    raw[:4], raw[12:16] = pack('<f', volume), pack('<f', variation)
    raw[138:140], raw[152:156] = pack('<H', sound), pack('<I', once)
    if placed:
        raw[24], raw[128] = 16, 0
    return bytes(raw)


def _project(groups, definitions):
    data = b'FEV1' + pack('<I', 0x2b0000) + _text('fixture') + pack('<3I', 1, 256, 32) + _text('waves')
    data += _text('master') + pack('<f4I', 1, 0, 0, 0, 1) + _text('music') + pack('<f4I', 1, 0, 0, 0, 0)
    data += pack('<I', len(groups))
    for name, rows in groups:
        data += _text(name) + bytes(8) + pack('<I', len(rows))
        data += b''.join(_text(event) + raw + _text('master') for event, raw in rows)
    data += pack('<I', len(definitions))
    for path, index, milliseconds in definitions:
        data += _text(path) + bytes.fromhex(_SOUND) + _text(path) + _text('waves') + pack('<2I', index, milliseconds)
    return data + bytes(4)


STEP, ENGINE, SONG = bytes(range(1, 89))*5, bytes(range(1, 177))*2, b'\x55\x44'*4410
BANK = _bank([('song.wav', 44100, 1, SONG), ('engine.wav', 44100, 2, ENGINE), ('step.wav', 22050, 1, STEP)])
PROJECT = _project(
    [('effects', [('running', _event(1, 0)), ('footstep', _event(0, 1, .5, .25, placed=True))]),
     ('music', [('town', _event(2, 0))])],
    [('../some one/step.wav', 2, 9), ('../effects/engine.wav', 1, 1), ('../music/song.wav', 0, 100)])


class Store:
    def __init__(self, project=PROJECT, bank=BANK):
        self.files = {'audio/SHOsound.fev': project, 'audio/SHOsound_bank00.fsb': bank}

    def read(self, key):
        return self.files[key]


class Sounds(unittest.TestCase):
    def test_packet_holds_every_effect_and_no_music(self):
        with tempfile.TemporaryDirectory() as folder:
            detail = sounds.prepare(Store(), folder)
            files = list(Path(folder).iterdir())
            self.assertEqual([path.name for path in files], ['sounds.bank'])
            content = files[0].read_bytes()
        expected = b'SKYSND01' + pack('<I', 2)
        expected += pack('<I', 15) + b'effects/running' + pack('<I2f3I', 0, 1, 0, 44100, 2, 88) + ENGINE
        expected += pack('<I', 16) + b'effects/footstep' + pack('<I2f3I', 1, .5, .25, 22050, 1, 220) + STEP
        self.assertEqual(content, expected)
        self.assertEqual(detail, {'sounds': 'sounds.bank', 'events': 2, 'bytes': len(expected)})

    def rejects(self, message, project=PROJECT, bank=BANK):
        with self.assertRaisesRegex(ValueError, message):
            sounds.packet(project, bank)

    def test_compressed_or_8_bit_waves_are_not_treated_as_pcm(self):
        for bits in (0x200, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x8):
            with self.subTest(hex(bits)):
                self.rejects('not plain PCM16', _project([('effects', [('a', _event(0, 1))])], [('../e/a.wav', 0, 10)]),
                             _bank([('a.wav', 22050, 1, STEP, bits)]))

    def test_event_with_unknown_settings_is_refused(self):
        for offset in (4, 20, 40, 124, 132, 144, 200):
            raw = bytearray(_event(0, 1))
            raw[offset] ^= 1
            with self.subTest(offset):
                self.rejects('unsupported event settings',
                             _project([('effects', [('a', bytes(raw))])], [('../e/a.wav', 0, 9)]))

    def test_project_must_agree_with_bank(self):
        def one(group, path, index, milliseconds):
            return _project([(group, [('a', _event(0, 1))])], [(path, index, milliseconds)])
        self.rejects('disagrees', one('effects', '../e/engine.wav', 2, 9))
        self.rejects('disagrees', one('effects', '../e/step.wav', 2, 10))
        self.rejects('no recording', one('effects', '../e/step.wav', 3, 9))
        self.rejects('mixes music', one('effects', '../music/song.wav', 0, 100))
        self.rejects('without a sound', _project([('effects', [('a', _event(1, 1))])], [('../e/step.wav', 2, 9)]))

    def test_damaged_files_leave_the_previous_packet(self):
        with tempfile.TemporaryDirectory() as folder:
            target = Path(folder)/'sounds.bank'
            target.write_bytes(b'previous')
            for project, bank in ((PROJECT[:-1], BANK), (PROJECT[:300], BANK), (PROJECT + b'\0', BANK),
                                  (PROJECT, BANK[:-1]), (PROJECT, BANK[:60]), (PROJECT, b'FSB4' + BANK[4:])):
                with self.assertRaises(ValueError):
                    sounds.prepare(Store(project, bank), folder)
            self.assertEqual([path.read_bytes() for path in Path(folder).iterdir()], [b'previous'])


if __name__ == '__main__':
    unittest.main()
