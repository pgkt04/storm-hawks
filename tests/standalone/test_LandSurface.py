import math
import struct
import unittest

from standalone.assets import terrain


_RED = 'environments/test/red.dds'
_BLUE = 'generic_textures/blue.dds'


def _compressed(codec, width, height, blocks, levels=1):
    fmt = int.from_bytes(codec, 'little')
    return b'DDS ' + struct.pack('<31I', 124, 0xa1007, height, width, len(blocks), 0, levels,
                                 *([0]*11), 32, 4, fmt, 0, 0, 0, 0, 0, 0x401008, 0, 0, 0, 0) + blocks


def _constant(rgb565):
    return _compressed(b'DXT3', 4, 4, b'\xff'*8 + struct.pack('<HHI', rgb565, rgb565, 0))


def _archive(records):
    blob = bytearray(b'eN\xa1B')
    directory = bytearray()
    for name, body in records:
        blob += body
        blob += bytes(-len(body) % 4)
        directory += struct.pack('<6I', len(body), 0, 0, 0, 0, len(name)) + name + bytes(-len(name) % 4)
    return bytes(blob + directory + struct.pack('<I', len(directory)))


def _block(w, h, height_at, weights_at, holes):
    names = [_RED, _BLUE, 'helpers/maps/aid_builder.dds', 'helpers/maps/aid_builder.dds']
    header = struct.pack('<IIIfIIII', 0x101, w, h, 4., 4, 64, w, h).ljust(256,b'\0')
    slots = b''.join(k.encode().ljust(64,b'\0') for k in names)
    coords = [(x-1,z-1) for z in range(h) for x in range(w)]
    heights = struct.pack('<' + 'f'*(w*h), *(height_at(x,z) for x,z in coords))
    weights = b''.join(bytes(weights_at(x,z)) for x,z in coords)
    return header + slots + heights + weights + bytes(w*h*2) + bytes(holes) + bytes(w*h)


class Store(dict):
    def read(self, key):
        if key not in self:
            raise FileNotFoundError(key)
        return self[key]

    def exists(self, key):
        return key in self

    def keys(self, prefix):
        return [k for k in self if k.startswith(prefix + '/')]


class Scene:
    def __init__(self):
        self.meshes, self.placements, self.images = [], [], {}

    def add(self, vertices, indices, texture='', color=0xffffffff):
        self.meshes.append((tuple(vertices), tuple(indices), texture, color))
        return len(self.meshes)-1

    def place(self, index, transform):
        self.placements.append((index, transform))

    def texture(self, key, data):
        self.images[key] = data


def _scene(block, stem='00000000o'):
    store = Store({_RED: _constant(0xf800), _BLUE: _constant(0x001f),
                   f'spaces/demo/{stem}.cdata': _archive([(b'flags', b'\x00'), (b'terrain', block)])})
    scene = Scene()
    return scene, terrain.build(store, scene, 'spaces/demo')


class Terrain(unittest.TestCase):
    def test_negative_chunk_winding_border_normals_and_hole_strip(self):
        block = _block(6,5, lambda x,z: 17+8*x+12*z, lambda x,z: (255,128,128,0),
                       [0,1,0, 0,1,0])
        scene, summary = _scene(block, 'ffff0001o')
        self.assertEqual(scene.placements, [(0,(1,0,0, 0,1,0, 0,0,1, -12,0,8))])
        vertices, indices, texture, _ = scene.meshes[0]
        self.assertEqual(texture, _RED)
        self.assertEqual(summary['terrain_triangles'], 8)
        self.assertEqual(summary['terrain_holes'], 2)
        for x,y,z,nx,ny,nz,u,v in vertices:
            self.assertEqual(y, 17+2*x+3*z)
            for got, expected in zip((nx,ny,nz), (-2,1,-3)):
                self.assertAlmostEqual(got, expected/math.sqrt(14))
            self.assertAlmostEqual(u, (x-12)/10)
            self.assertAlmostEqual(v, (z+8)/10)
        for i in range(0,len(indices),3):
            a,b,c = (vertices[j] for j in indices[i:i+3])
            self.assertGreater((b[2]-a[2])*(c[0]-a[0]) - (b[0]-a[0])*(c[2]-a[2]), 0)
            xs = (a[0],b[0],c[0])
            self.assertTrue(max(xs) <= 4 or min(xs) >= 8, 'triangle spans an authored hole')

    def test_painted_triangle_diagonal_and_helper_normalization(self):
        # Four corner materials: red--blue, blue--red. The shared main
        # diagonal is pure red, not the purple produced by a bilinear blend.
        red = (191,128,128,127)
        blue = (128,191,128,127)
        block = _block(4,4, lambda x,z: 0, lambda x,z: red if x==z else blue, [0])
        scene, _ = _scene(block)
        vertices, _, tex, _ = scene.meshes[0]
        dds = scene.images[tex]
        if dds[84:88] == b'DXT1':
            w,h,pixels = terrain.decode_dds(dds)
            mw,mh,last = terrain.decode_dds(dds, struct.unpack_from('<I',dds,28)[0]-1)
            self.assertEqual((mw,mh,last[3]), (1,1,255))
        else:
            h,w = struct.unpack_from('<II',dds,12)
            pixels = dds[128:]
        def color(x,z):
            off = (z*w+x)*4
            return tuple(pixels[off:off+4])
        for x,_,z,_,_,_,u,v in vertices:
            rgba = color(int(u*w),int(v*h))
            self.assertGreater(rgba[0 if x == z else 2],245)
        self.assertGreater(color(8,8)[0],245)
        r,g,b,a = color(8,0)
        self.assertTrue(90 < r < 170 and 90 < b < 170)
        self.assertEqual((g,a),(0,255))

    def test_entirely_empty_chunk_stays_a_void(self):
        block = _block(4,4, lambda x,z: 4, lambda x,z: (128,128,128,255), [1])
        scene, result = _scene(block)
        self.assertEqual(result['terrain_holes'],1)
        self.assertFalse(scene.meshes or scene.images or scene.placements)

    def test_inconsistent_extents_and_nonfinite_heights_rejected(self):
        block = _block(4,4, lambda x,z: 0, lambda x,z: (255,128,128,0), [0])
        with self.assertRaisesRegex(ValueError,'plane lengths'):
            _scene(block[:-1])
        nonfinite = _block(4,4, lambda x,z: math.nan if x==z==0 else 0,
                           lambda x,z: (255,128,128,0), [0])
        with self.assertRaisesRegex(ValueError,'nonfinite'):
            _scene(nonfinite)

    def test_dxt3_alpha_and_selected_clipped_mip(self):
        # DXT3 uses four-colour interpolation irrespective of endpoint order;
        # nibbles are stored least significant first, including sub-4x4 mips.
        color = struct.pack('<HHI', 0, 0xffff, 0xffffffff)
        dds = _compressed(b'DXT3', 4,4, b'\xff'*8 + color + b'\xf1'+b'\0'*7 + color, 2)
        w,h,rgb = terrain.decode_dds(dds, 1)
        self.assertEqual((w,h), (2,2))
        self.assertEqual(rgb[:8], bytes((170,170,170,17, 170,170,170,255)))
        with self.assertRaisesRegex(ValueError,'mip extents'):
            terrain.decode_dds(dds[:-1], 1)

    def test_dxt1_cutout_and_dxt5_endpoint_modes(self):
        c = struct.pack('<HHI', 0, 0xffff, 3)
        _,_,rgba = terrain.decode_dds(_compressed(b'DXT1', 1,1,c))
        self.assertEqual(rgba,b'\0'*4)
        for a,b,code,want in ((225,15,2,195), (15,225,6,0), (15,225,7,255)):
            dds = _compressed(b'DXT5',1,1,bytes((a,b))+code.to_bytes(6,'little')+c)
            self.assertEqual(terrain.decode_dds(dds)[2], bytes((170,170,170,want)))


if __name__ == '__main__':
    unittest.main()
