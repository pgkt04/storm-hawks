"""Synthetic controls for the light packet."""
import math
import struct
import tempfile
import unittest
import zlib
from pathlib import Path

from tools.importers import lighting, sections
from tools.importers.mesh import IDENTITY

SMOKE = '''<p><system><Actions>
<Source><timeTriggered_>{timed}</timeTriggered_><sleepPeriod_>-1</sleepPeriod_><rate_>5</rate_>
<minimumSize_>.1</minimumSize_><maximumSize_>.3</maximumSize_><randomInitialRotation_>0 1</randomInitialRotation_>
<pPositionSrc><PointVectorGenerator><position_>0 0 0</position_></PointVectorGenerator></pPositionSrc>
<pVelocitySrc><SphereVectorGenerator><centre_>0 1 0</centre_><minRadius_>0</minRadius_><maxRadius_>1</maxRadius_>
</SphereVectorGenerator></pVelocitySrc></Source>
<Sink><maximumAge_>4</maximumAge_></Sink><Force><vector_>0 1 0</vector_></Force>
<Scaler><rate_>1</rate_><size_>9</size_></Scaler>
<TintShader><tints_><Tint><time>0</time><color>1 1 1 1</color></Tint></tints_></TintShader></Actions>
<Renderer><SpriteParticleRenderer><materialFX_>2</materialFX_><frameCount_>5</frameCount_><frameRate_>1</frameRate_>
<textureName_>fx/smoke.tga</textureName_></SpriteParticleRenderer></Renderer></system></p>'''


class Store:
    def __init__(self, **files):
        self.files = files

    def section(self, key):
        return sections.parse(self.files[key].encode('ascii'))

    def read(self, key):
        return self.files.get(key, 'DDS ').encode('ascii')


class Light(unittest.TestCase):
    def test_day_colours_wrap_at_midnight(self):
        keys = [(22, (0, 0, 0)), (6, (255, 51, 0))]
        self.assertEqual(lighting.key_colour(keys, 6), (1, .2, 0))
        for time in (2, 26 % 24):
            self.assertAlmostEqual(lighting.key_colour(keys, time)[0], .5)
        self.assertAlmostEqual(lighting.key_colour(keys, 23)[0], .125)

    def test_sun_rises_in_the_east_and_peaks_at_the_authored_angle(self):
        self.assertAlmostEqual(math.degrees(math.asin(lighting.sun_direction(12, 70)[1])), 70)
        self.assertAlmostEqual(lighting.sun_direction(6, 70)[0], 1)
        self.assertLess(lighting.sun_direction(15.45, 70)[0], 0)
        self.assertAlmostEqual(math.hypot(*lighting.sun_direction(9.3, 70)), 1)

    def test_a_placed_motion_source_stays_still(self):
        with tempfile.TemporaryDirectory() as root:
            store = Store(smoke=SMOKE.format(timed='true'), sand=SMOKE.format(timed='false'))
            textures = lighting._Textures(store, Path(root))
            self.assertEqual(len(lighting._emitter(store, textures, 'smoke', IDENTITY)), 136+4+20)
            self.assertIsNone(lighting._emitter(store, textures, 'sand', IDENTITY))
            self.assertEqual(list(textures.index), ['fx/smoke.dds'])

    def test_scene_signature_covers_texture_and_leading_vertices(self):
        vertices = struct.pack('<560f', *range(560))  # 70 vertices
        mesh = struct.pack('<I', 5)+b'a.dds'+struct.pack('<4I', 0, 0, 70, 3)+vertices+bytes(12)
        data = struct.pack('<8sII', b'SKYSCN01', 1, 1)+mesh+struct.pack('<I12f', 0, *IDENTITY)
        with tempfile.TemporaryDirectory() as root:
            path = Path(root)/'x.scene'
            path.write_bytes(data)
            table, instances = lighting._scene(path)
            self.assertEqual(table, [(zlib.crc32(b'a.dds'+vertices[:64*32]), 70, 3)])
            self.assertEqual(instances, [(0, struct.pack('<12f', *IDENTITY))])
            path.write_bytes(data[:-1])
            with self.assertRaises(ValueError):
                lighting._scene(path)


if __name__ == '__main__':
    unittest.main()
