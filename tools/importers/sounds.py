"""Copy the supplied sound effect recordings, with their event settings, into one local packet.

SHOsound.fev names the events and SHOsound_bank00.fsb holds their PCM16 waves. Everything
in the event group "music" stays out of the packet.
"""
from pathlib import Path, PurePosixPath
from struct import Struct, error, pack
from tempfile import NamedTemporaryFile

MAGIC = b'SKYSND01'
PROJECT, BANK = 'audio/SHOsound.fev', 'audio/SHOsound_bank00.fsb'

# Mode bits of FSB3 samples. Only signed 16 bit PCM occurs; the 2D/3D pair is repeated by the event.
_PCM16, _LAYOUT, _SPACE = 0x110, {0x20: 1, 0x40: 2}, 0x3000
_SAMPLE = Struct('<H30s5Ii4H16x')
_COUNT = Struct('<I')


def _event(volume, variation, space, layer, definition, once):
    """One simple event of FEV 0x2b: a single layer holding a single sound, no parameters or effects."""
    return pack('<4f3I3f2f6I3fIf5I2fII', volume, 0, 0, variation, 128, 1, 0x180000 | space, 1, 10000, 0, 1, 1,
                *[0]*6, 360, 360, 1, 1, 1, *[0]*5, 1, 1, 0, 1) + pack(
                '<HhhHHHffIIi6I3f5I', layer, -1, -1, 1, 0, definition, 0, 1, 0, once, -1,
                *[0]*6, 1, -1, -1, 2, 2, 0, 0, 1)


_EVENT_BYTES = len(_event(1, 0, 8, 2, 0, 0))
_DEFINITION = pack('<4IfI3f9I', 3, 0, 0, 1, 1, 1, 1, 1, 1, 0, 1, 0, 0, 0, 0, 1, 0, 100)


def _require(ok, message):
    if not ok:
        raise ValueError('sound effects: ' + message)


def _text(value):
    raw = value.encode('ascii') + b'\0'
    return _COUNT.pack(len(raw)) + raw


class _Reader:
    def __init__(self, data):
        self.data, self.at = data, 0

    def take(self, size):
        end = self.at + size
        _require(end <= len(self.data), 'truncated project')
        chunk, self.at = self.data[self.at:end], end
        return chunk

    def number(self):
        return _COUNT.unpack(self.take(4))[0]

    def text(self):
        raw = self.take(self.number())
        _require(raw[-1:] == b'\0' and raw[:-1].isascii() and b'\0' not in raw[:-1], 'invalid name')
        return raw[:-1].decode('ascii')

    def expect(self, value, what):
        _require(self.take(len(value)) == value, 'unsupported ' + what)


def _settings(raw):
    volume, variation = Struct('<f8xf').unpack_from(raw)
    space, layer = raw[24], raw[128]
    definition, once = Struct('<H12xI').unpack_from(raw, 138)
    _require((space, layer) in ((8, 2), (16, 0)) and once in (0, 1) and 0 <= variation <= volume <= 1 and
             raw == _event(volume, variation, space, layer, definition, once), 'unsupported event settings')
    return volume, variation, definition, once


def events(data):
    """Return [(key, volume, variation, once, source path, bank index, milliseconds)] of a project."""
    file = _Reader(data)
    file.expect(b'FEV1' + pack('<I', 0x2b0000), 'project version')
    file.text()
    file.expect(pack('<3I', 1, 256, 32), 'bank list')
    bank = file.text()
    file.expect(_text('master') + pack('<f4I', 1, 0, 0, 0, 1) + _text('music') + pack('<f4I', 1, 0, 0, 0, 0),
                'categories')
    found = []
    for _ in range(file.number()):
        group = file.text()
        file.expect(bytes(8), 'nested group')
        for _ in range(file.number()):
            key = group + '/' + file.text()
            found.append((key, *_settings(file.take(_EVENT_BYTES))))
            file.expect(_text('master'), 'event category')
    definitions = []
    for _ in range(file.number()):
        file.text()
        file.expect(_DEFINITION, 'sound definition')
        path = file.text()
        _require(file.text() == bank, 'sound in another bank')
        definitions.append((path, file.number(), file.number()))
    file.expect(bytes(4), 'trailing section')
    _require(file.at == len(data) and len({row[0] for row in found}) == len(found), 'ambiguous project')
    _require(all(row[3] < len(definitions) for row in found), 'event without a sound')
    return [(key, volume, variation, once, *definitions[index]) for key, volume, variation, index, once in found]


def waves(data):
    """Return [(name, rate, channels, PCM16 view)] of an FSB3 bank."""
    _require(data[:4] == b'FSB3' and len(data) >= 24, 'unsupported bank')
    count, headers, size, version, flags = Struct('<5I').unpack_from(data, 4)
    table, start = 24 + count*_SAMPLE.size, 24 + headers
    # The headers are padded so that the waves begin on a 32 byte boundary.
    _require(version == 0x30001 and flags == 0 and start == table + -table % 32 and start + size == len(data) and
             not any(data[table:start]), 'unsupported bank layout')
    view, found = memoryview(data), []
    for index in range(count):
        length, name, frames, stored, first, last, mode, rate, _, _, _, channels = _SAMPLE.unpack_from(
            data, 24 + index*_SAMPLE.size)
        name = name.split(b'\0')[0].decode('ascii')
        _require(length == _SAMPLE.size and mode & ~_SPACE & ~0x60 == _PCM16 and
                 _LAYOUT.get(mode & 0x60) == channels, f'{name} is not plain PCM16')
        used = frames*channels*2
        _require(0 < used <= stored <= len(data) - start and first == 0 and last == frames-1 and
                 8000 <= rate <= 48000, f'invalid extent of {name}')
        found.append((name, rate, channels, view[start:start+used]))
        start += stored
    _require(start == len(data), 'unexplained bank data')
    return found


def effects(project, bank):
    """Yield (key, once, volume, variation, rate, channels, PCM16) of every event outside "music"."""
    recordings = waves(bank)
    for key, volume, variation, once, path, index, milliseconds in events(project):
        music = key.startswith('music/')
        _require(path.startswith('../music/') == music, f'{key} mixes music and effects')
        if music:
            continue
        _require(index < len(recordings), f'{key} has no recording')
        name, rate, channels, pcm = recordings[index]
        _require(name == PurePosixPath(path).name and len(pcm)//(2*channels)*1000//rate == milliseconds,
                 f'{key} disagrees with the bank')
        yield key, once, volume, variation, rate, channels, pcm


def packet(project, bank):
    """SKYSND01, count, then per event: name, once, volume, variation, rate, channels, frames, PCM16."""
    rows = []
    try:
        for key, once, volume, variation, rate, channels, pcm in effects(project, bank):
            name = key.encode('ascii')
            rows += (_COUNT.pack(len(name)), name, pack('<I2f3I', once, volume, variation, rate, channels,
                                                        len(pcm)//(2*channels)), pcm)
    except (error, UnicodeDecodeError) as problem:
        raise ValueError('sound effects: damaged input') from problem
    return b''.join((MAGIC, _COUNT.pack(len(rows)//4), *rows))


def prepare(store, data):
    """Write data/sounds.bank from the two pinned audio files."""
    content = packet(store.read(PROJECT), store.read(BANK))
    path = Path(data)/'sounds.bank'
    # Stage beside the target: a private temp directory's ACL would survive the
    # rename and deny the AppContainer.
    stream = NamedTemporaryFile(dir=path.parent, delete=False)
    staged = Path(stream.name)
    try:
        with stream:
            stream.write(content)
        staged.replace(path)
    finally:
        staged.unlink(missing_ok=True)
    return dict(sounds=path.name, events=_COUNT.unpack_from(content, len(MAGIC))[0], bytes=len(content))
