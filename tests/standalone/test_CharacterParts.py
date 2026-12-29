"""Synthetic, local-only controls for the actor prep stage."""
import struct
import unittest

from standalone.assets import actors, mesh


def _name(text):
    raw = text.encode('ascii')
    return struct.pack('<I', len(raw)) + raw


def _cache():
    # One root-motion track and one joint. The joint reuses its initial scale
    # and rotation, but has two explicit positions in the streamed block.
    header = struct.pack('<f', 3) + _name('stride') * 2 + struct.pack('<II', 2, 4)
    header += _name('root') + bytes(12)
    for keys in ([(1, 1, 1)]*4, [(0, 0, t*2) for t in range(4)], [(0, 0, 0, 1)]*4):
        header += struct.pack('<I', 4)
        for frame, key in enumerate(keys):
            header += struct.pack('<f' + 'f'*len(key), frame, *key)
    header += struct.pack('<I4I', 4, 0, 1, 2, 3) * 3
    header += struct.pack('<I', 5) + _name('hand')
    header += struct.pack('<10f', 1, 1, 1, 0, 2, 0, 0, 0, 0, 1)
    packet = bytes((0, 0, 128, 3, 0, 0, 132, 3, 0, 0, 136, 9))
    packet += bytes((129, 129, 129, 141, 129, 1, 1, 141, 129, 129, 129, 141))
    packet += struct.pack('<6f', 1, 2, 0, 2, 3, 0)
    stream = struct.pack('<I', len(packet)//4) + packet
    header += struct.pack('<I', len(stream))
    file = header + stream
    directory = struct.pack('<II12x', 0x80000000 | len(file), len(header)) + _name('stride.animation')
    directory += bytes(-len(directory) & 3)
    return file + bytes(-len(file) & 3) + directory + struct.pack('<I', len(directory))


def _dds(bits, width=4):
    header = [124, 0x81007, 4, width, 16, 0, 1] + [0]*11
    header += [32, 4, int.from_bytes(b'DXT3', 'little')] + [0]*5 + [0x1000] + [0]*4
    return b'DDS ' + struct.pack('<31I', *header) + struct.pack('<QHHI', 0, bits, bits, 0)


class ActorPreparation(unittest.TestCase):
    def test_in_place_gait_retains_limb_motion_not_master_travel(self):
        header, stream = actors._clip(_cache(), 'stride.animation')
        moving = actors._channels(header, stream, 2, True)
        self.assertEqual(moving['root'][9:], (0, 0, 0))
        self.assertEqual(moving['hand'][9:], (2, 3, 0))
        self.assertEqual(actors._channels(header, stream, 2, False)['root'][9:], (0, 0, 4))
        self.assertEqual(actors._channels(header, stream, 3, True)['hand'][9:], (0, 2, 0))

    def test_corrupt_packets_rejected_before_joint_access(self):
        header, stream = actors._clip(_cache(), 'stride.animation')
        for damaged in (stream[:-1], bytes((255,)) + stream[1:],
                        stream[:11].tobytes() + b'\xff' + stream[12:]):
            with self.assertRaises(ValueError):
                actors._channels(header, damaged, 2, True)
        with self.assertRaises(ValueError):
            actors._clip(_cache()[:-4] + b'\xff'*4, 'stride.animation')

    def test_hair_uses_inverse_child_anchor_and_posed_orientation(self):
        bind = mesh.IDENTITY[:9] + (0, 1.85, .04)
        posed = actors._matrix((1, 1, 1, .1, 1.75, .36, 0, 1, 0, 1))
        local = actors._align(bind, posed)
        # A strand 10 cm in front of the bind point turns to the rider's right.
        tip = mesh.compose(mesh.IDENTITY[:9] + (0, 1.85, .14), local)
        for coord, expected in zip(tip[9:], (.2, 1.75, .36)):
            self.assertAlmostEqual(coord, expected)

    def test_selected_shirt_keeps_nested_metal_slots_separate(self):
        source = ("ITEM_MAP = {10: {'clothes_setting': 0}, 1: {'clothes_setting': 2, "
                  "'gloves': {}, 'shirt': {'breast': 'gold'}}, 11: {'clothes_setting': 1}}\n"
                  "CLOTHES_DESC = {}")
        selected = actors._shirt_record(source, 1)
        self.assertEqual(selected['clothes_setting'], 2)
        self.assertEqual(selected['shirt'], {'breast': 'gold'})
        with self.assertRaises(ValueError):
            actors._shirt_record(source, 2)

    def test_opaque_dyes_resample_smaller_mask_and_preserve_black_regions(self):
        dyes = ((200, 175, 117), (50, 150, 255), (0, 30, 255))
        for mask, rgb in ((0xf800, dyes[0]), (0x07e0, dyes[1]), (0x001f, dyes[2]), (0, (255,)*3)):
            _, data = actors._paint(_dds(0xffff), _dds(mask, 2), dyes)
            self.assertEqual(data[128:], bytes((*rgb, 255)) * 16)
