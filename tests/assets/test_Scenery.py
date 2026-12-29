"""Synthetic controls for the placed-scenery animation packet."""
import struct
import unittest
import zlib
from types import SimpleNamespace

from tools.importers import scenery, sections
from tools.importers.mesh import IDENTITY, compose

FRAMES = ((0, 2, 0), (1, 2, 0), (2, 3, 0), (0, 2, 0))  # the arm; the post never moves
SPIN = 'shaders/spintoface_add.fx'


def _name(text):
    raw = text.encode('ascii')
    return struct.pack('<I', len(raw)) + raw


def _animation():
    header = struct.pack('<f', 3) + _name('wave')*2 + struct.pack('<I', 2)
    for joint, places in (('post', [(0, 0, 0)]*4), ('arm', FRAMES)):
        header += struct.pack('<I', 4) + _name(joint) + bytes(12)
        for keys in ([(1, 1, 1)]*4, places, [(0, 0, 0, 1)]*4):
            header += struct.pack('<I', 4)
            for frame, key in enumerate(keys):
                header += struct.pack(f'<{len(key)+1}f', frame, *key)
        header += bytes(12)  # no time lookup tables
    header += bytes(4)  # one empty stream block
    file = header + bytes(-len(header) & 3)
    directory = struct.pack('<II12x', 0x80000000 | len(header), len(header)) + _name('props/wave.animation')
    directory += bytes(-len(directory) & 3)
    return file + directory + struct.pack('<I', len(directory))


def _primitives():
    vertices = b'xyznuv'.ljust(64, b'\0') + struct.pack('<I', 3)
    for x, y in ((0, 0), (1, 0), (0, 1)):
        vertices += struct.pack('<8f', x, y, 0, 0, 0, 1, x, y)
    indices = b'list'.ljust(64, b'\0') + struct.pack('<2I3H2x4I', 3, 1, 0, 1, 2, 0, 1, 0, 3)
    indices = indices[:78] + indices[80:]  # the index list is not padded before its groups
    payload = directory = b''
    for name, data in (('v', vertices), ('i', indices)):
        payload += data + bytes(-len(data) & 3)
        directory += struct.pack('<I16xI', len(data), len(name)) + name.encode().ljust(4, b'\0')
    return b'eN\xa1B' + payload + directory + struct.pack('<I', len(directory))


def _set(node, fx):
    return (f'<renderSet><node>{node}</node><geometry><vertices>v</vertices><primitive>i</primitive>'
            f'<primitiveGroup>0<material><identifier>{node}</identifier><fx>{fx}</fx></material></primitiveGroup>'
            '</geometry></renderSet>')


def _text(placements):
    rest = '<transform><row0>1 0 0</row0><row1>0 1 0</row1><row2>0 0 1</row2><row3>{}</row3></transform>'
    models = ''.join('<model><resource>props/Sign.model</resource>'
                     + (f'<animation><name>{name}</name><frameRateMultiplier>{rate}</frameRateMultiplier></animation>'
                        if name else '') + '</model>' for name, rate in placements)
    return {
        'props/sign.model': '<root><nodefullVisual>props/sign</nodefullVisual><animation><name>wave</name>'
                            '<frameRate>30</frameRate><nodes>props/wave</nodes></animation></root>',
        'props/sign.visual': '<root><node><identifier>post</identifier>' + rest.format('0 0 0')
                             + '<node><identifier>arm</identifier>' + rest.format('0 2 0') + '</node></node>'
                             + _set('post', 'shaders/lightonly.fx') + _set('arm', SPIN) + '</root>',
        'spaces/fixture/00000000o.chunk': f'<root>{models}</root>'}


class _Store:
    def __init__(self, placements):
        self.text = _text(placements)

    def keys(self, prefix):
        return sorted(k for k in self.text if k.startswith(prefix + '/'))

    def exists(self, key):
        return key.lower() in self.text

    def section(self, key):
        return sections.parse(self.text[key.lower()].encode())

    def read(self, key):
        return {'props/sign.anca': _animation, 'props/sign.primitives': _primitives}[key.lower()]()


def _at(x):
    return (*IDENTITY[:9], float(x), 0., 5.)


def _builder(dyes):
    """One model per entry; a dye repeats both meshes but repaints only the post."""
    cache, meshes, placed = {}, [], []
    for x, dye in enumerate(dyes):
        if ('props/sign.model', dye) not in cache:
            cache['props/sign.model', dye] = [(len(meshes), IDENTITY), (len(meshes)+1, _at(0))]
            meshes += [(f'post{len(dye)}.dds', 0xffffffff, [0.]*24, [0, 1, 2], 2),
                       ('glow.dds', 0xffffffff, [0.]*24, [0, 1, 2], 1)]
        placed.append(('props/sign.model', dye, _at(x)))
    instances = [(m, compose(matrix, world)) for name, dye, world in placed for m, matrix in cache[name, dye]]
    return SimpleNamespace(cache=cache, meshes=meshes, placed=placed, instances=instances)


class SceneryPacket(unittest.TestCase):
    def test_only_the_moving_part_of_animated_placements_is_replaced(self):
        builder = _builder([(), (('post', 'red'),), (), ()])
        data, summary = scenery.pack(_Store([('wave', 1), ('wave', 1), ('', 0), ('wave', .5)]), builder, 'fixture')
        self.assertEqual(summary['models'], {'props/sign.model|wave': 3})
        stamp = zlib.adler32(b''.join(struct.pack('<I12f', i, *m) for i, m in builder.instances))
        self.assertEqual(struct.unpack_from('<8s4I', data), (b'SKYSCY01', 4, 8, stamp, 2))
        pos = 24
        for rate in (30, 15):  # an authored multiplier needs its own clock
            self.assertEqual(struct.unpack_from('<f2I', data, pos), (rate, 4, 1))
            keys = struct.unpack_from('<48f', data, pos+12)
            self.assertEqual([keys[i+9:i+12] for i in range(0, 48, 12)], [tuple(map(float, p)) for p in FRAMES])
            pos += 12 + 48*4
        self.assertEqual(struct.unpack_from('<2I', data, pos), (0, 2))
        pos += 8
        # Both dyes share the arm, the third sign is not animated, and no post is listed.
        for head, copies in (((1, scenery.FACING, 0, 0, 2), ((1, 0), (3, 1))), ((1, scenery.FACING, 1, 0, 1), ((7, 3),))):
            self.assertEqual(struct.unpack_from('<5I', data, pos), head)
            pos += 20
            for instance, x in copies:
                self.assertEqual(struct.unpack_from('<I12f', data, pos), (instance, *_at(x)))
                pos += 52
        self.assertEqual(pos, len(data))

    def test_reject_unknown_clip_and_foreign_scene(self):
        with self.assertRaisesRegex(ValueError, 'absent or ambiguous animation'):
            scenery.pack(_Store([('nod', 1)]), _builder([()]), 'fixture')
        with self.assertRaisesRegex(ValueError, 'does not follow its chunks'):
            scenery.pack(_Store([('wave', 1)]), _builder([(), ()]), 'fixture')


if __name__ == '__main__':
    unittest.main()
