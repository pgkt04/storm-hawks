"""Synthetic, local-only controls for the actor prep stage."""
import struct
import unittest

from tools.importers import actors, animation, mesh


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
        header, stream = animation.extract(_cache(), 'stride.animation')
        moving, _ = animation.channels(header, stream, 0, 3, True)
        self.assertEqual({key[3:6] for key in moving['root']}, {(0, 0, 0)})
        self.assertEqual([key[3:6] for key in moving['hand']], [(0, 2, 0), (1, 2, 0), (2, 3, 0), (0, 2, 0)])
        travelling, _ = animation.channels(header, stream, 2, 3, False)
        self.assertEqual([tuple(key[3:6]) for key in travelling['root']], [(0, 0, 4), (0, 0, 6)])
        self.assertEqual(len(travelling['hand']), 2)

    def test_corrupt_packets_rejected_before_joint_access(self):
        header, stream = animation.extract(_cache(), 'stride.animation')
        for damaged in (stream[:-1], bytes((255,)) + stream[1:],
                        stream[:11].tobytes() + b'\xff' + stream[12:]):
            with self.assertRaises(ValueError):
                animation.channels(header, damaged, 0, 3, True)
        with self.assertRaises(ValueError):
            animation.extract(_cache()[:-4] + b'\xff'*4, 'stride.animation')

    def test_joint_transform_survives_decomposition_even_when_mirrored(self):
        for scale in ((1, 1, 1), (2, .5, 3), (-1, 1, 1)):
            for turn in ((0, 0, 0, 1), (1, 0, 0, 0), (.5, -.5, .5, .5), (.1, .7, -.1, .7)):
                rows = animation.matrix((*scale, 4, 5, 6, *turn))
                for got, expected in zip(animation.matrix(animation.decompose(rows)), rows):
                    self.assertAlmostEqual(got, expected)
        with self.assertRaises(ValueError):
            animation.decompose((1, 0, 0, .5, 1, 0, 0, 0, 1, 0, 0, 0))

    def test_hardpoint_inverse_carries_a_child_onto_the_posed_joint(self):
        bind = mesh.IDENTITY[:9] + (0, 1.85, .04)
        posed = animation.matrix((1, 1, 1, .1, 1.75, .36, 0, 1, 0, 1))
        seat = mesh.compose(animation._inverse(bind), posed)
        # A strand 10 cm in front of the bind point turns to the rider's right.
        tip = mesh.compose(mesh.IDENTITY[:9] + (0, 1.85, .14), seat)
        for coord, expected in zip(tip[9:], (.2, 1.75, .36)):
            self.assertAlmostEqual(coord, expected)

    def test_catalogue_trim_keeps_slot_and_metal_per_body_part(self):
        source = ("ITEM_MAP = {10: {'clothes_setting': 0}, 1: {'clothes_setting': 2, "
                  "'gloves': {'hand_L': 'silver'}, 'shirt': {'breast': 'gold'}}}\nCLOTHES_DESC = ()")
        self.assertEqual(actors._catalogue(source), {10: [], 1: [('hand_L', 'gloves', 'silver'),
                                                                 ('breast', 'shirt', 'gold')]})

    def test_opaque_dyes_resample_smaller_mask_and_preserve_black_regions(self):
        dyes = ((200, 175, 117), (50, 150, 255), (0, 30, 255))
        for mask, rgb in ((0xf800, dyes[0]), (0x07e0, dyes[1]), (0x001f, dyes[2]), (0, (255,)*3)):
            _, data = actors._paint(_dds(0xffff), _dds(mask, 2), dyes)
            self.assertEqual(data[128:], bytes((*rgb, 255)) * 16)
