"""Static overlay transport tests. All bytes, registrations and typed records are invented."""
from hashlib import sha256
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift'))
import gap_packets


A, B, HELD = 0x401010, 0x401020, 0x401030
SEEDS = (b'entry\tlimit\tgap\tend\tcells\n'
         b'0x401010\t0x401020\t0x40100a\t0x401032\t0x402000,0x402004\n'
         b'0x401020\t0x401030\t0x40100a\t0x401032\t0x402008\n'
         b'0x401030\t0x401032\t0x40100a\t0x401032\t0x40200c\n')
HEADER = b'entry\tranges\n'
FIRST = b'0x401010\t00401010-00401012;0040101a-0040101a\n'
SECOND = b'0x401020\t00401020-00401021\n'
ROSTER = HEADER + FIRST + SECOND
SPACE = ['space', 'ram', 0]
PTR = ['register', 8, 4]
VALUE = ['unique', 12, 4]
MEMORY = [['LOAD', VALUE, [SPACE, PTR]], ['STORE', None, [SPACE, PTR, VALUE]]]
COPY = [['COPY', PTR, [['const', 17, 4]]]]


def digest(data):
    return sha256(data).hexdigest()


def line(row):
    return (json.dumps(row, separators=(',', ':')) + '\n').encode('ascii')


class GapPackets(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        (self.root / 'trial').mkdir()
        self.image = bytearray(0x2010)
        self.image[0x1010:0x1013] = b'abc'
        self.image[0x101a] = ord('d')
        self.image[0x1020:0x1022] = b'ef'
        self.image[0x1030:0x1032] = b'gh'
        self.image[0x2000:] = b''.join(x.to_bytes(4, 'little') for x in (A, A, B, HELD))
        self.packets = [[A, [A, 2, 'MOV', MEMORY], '0804', '6162'],
                        [A, [A + 2, 1, 'MOV', COPY], '', '63'],
                        [A, [A + 10, 1, 'MOV', COPY], '', '64'],
                        [B, [B, 2, 'MOV', COPY], '', '6566'],
                        [HELD, [HELD, 2, 'MOV', COPY], '', '6768']]
        self.bodies = {
            hex(A): dict(complete=True, contained=True, ranges=[[A, A + 3], [A + 10, A + 11]]),
            hex(B): dict(complete=True, contained=True, ranges=[[B, B + 2]]),
            hex(HELD): dict(complete=False, contained=False, ranges=[[HELD, HELD + 2], [HELD + 5, HELD + 7]]),
        }

    def load(self, raw=ROSTER, *, focus=None, seeds=SEEDS, expected=None, metadata=None, pins=None):
        # Reseal each mutation unless intentionally testing stale authority. No real files or keys.
        packets = b''.join(map(line, self.packets))
        image = bytes(self.image)
        gaps = digest(b'invented predecessor gaps')
        index = dict(authorized=False, rollback_verified=True, bodies=self.bodies, held={},
                     image=digest(image), packets=digest(packets), seeds=digest(seeds), gaps=gaps,
                     rows=len(self.packets))
        if metadata:
            index.update(metadata)
        encoded = (json.dumps(index, sort_keys=True, indent=2) + '\n').encode('ascii')
        (self.root / 'seeds.tsv').write_bytes(seeds)
        (self.root / 'trial/packets.jsonl').write_bytes(packets)
        (self.root / 'trial/index.json').write_bytes(encoded)
        seals = dict(IMAGE_SHA=digest(image), SEEDS_SHA=digest(seeds), INDEX_SHA=digest(encoded),
                     PACKETS_SHA=digest(packets), GAPS_SHA=gaps)
        if pins:
            seals.update(pins)
        with patch.multiple(gap_packets, **seals):
            return gap_packets.load(self.root, raw, digest(raw) if expected is None else expected, image, focus=focus)

    def test_split_body_and_width_order_survive_projection(self):
        first = ((A, line([A, 2, 'MOV', MEMORY]), b'\x08\x04'),
                 (A + 2, line([A + 2, 1, 'MOV', COPY]), b''),
                 (A + 10, line([A + 10, 1, 'MOV', COPY]), b''))
        second = ((B, line([B, 2, 'MOV', COPY]), b''),)
        self.assertEqual(self.load(), first + second)
        self.assertEqual(self.load(focus=A), first)
        self.assertEqual(self.load(HEADER + SECOND), second)
        self.assertEqual(self.load(HEADER + SECOND, focus=A), ())
        self.assertEqual(self.load(focus=A + 2), ())
        self.assertEqual(self.load(focus=HELD), ())
        self.assertEqual(self.load(HEADER), ())

    def test_no_implicit_roster_or_delegated_trial_authority(self):
        with self.assertRaises(ValueError):
            self.load(HEADER + FIRST, expected=digest(ROSTER))
        for name in ('IMAGE_SHA', 'PACKETS_SHA', 'SEEDS_SHA', 'INDEX_SHA', 'GAPS_SHA'):
            with self.subTest(name=name), self.assertRaises(ValueError):
                self.load(pins={name: '0' * 64})
        for key, bad in [('authorized', True), ('rollback_verified', False), ('rollback_verified', 1),
                         ('rows', 4), ('image', '1' * 64), ('seeds', '2' * 64),
                         ('packets', '3' * 64), ('gaps', '4' * 64)]:
            with self.subTest(key=key, bad=bad), self.assertRaises(ValueError):
                self.load(metadata={key: bad})

    def test_stream_seal_is_checked_even_with_empty_output(self):
        # Metadata and expected packet digest still agree. Only the on-disk stream has changed.
        before = digest(b''.join(map(line, self.packets)))
        self.packets[1][1][2] = 'ADD'
        with self.assertRaises(ValueError):
            self.load(HEADER, pins={'PACKETS_SHA': before}, metadata={'packets': before})

    def test_index_flags_do_not_override_geometry_or_missing_evidence(self):
        body = self.bodies[hex(A)]
        for changed in (dict(complete=False), dict(complete=1), dict(contained=False),
                        dict(ranges=[[A, A + 2], [A + 2, A + 3], [A + 10, A + 11]]),
                        dict(ranges=[[A, A + 3], [A + 10, B + 1]])):
            self.bodies[hex(A)] = {**body, **changed}
            with self.subTest(changed=changed), self.assertRaises(ValueError):
                self.load()
        self.bodies[hex(A)] = body
        self.bodies[hex(HELD)].update(complete=True, contained=True)
        with self.assertRaises(ValueError):
            self.load(HEADER)

    def test_exact_canonical_roster_and_whole_bodies_only(self):
        for raw in (b'', ROSTER[:-1], ROSTER.replace(b'\n', b'\r\n'), ROSTER + b'\n', ROSTER + b'\xff\n',
                    HEADER + SECOND + FIRST, ROSTER + SECOND, ROSTER.replace(b'0x40', b'0x040'),
                    ROSTER.replace(b'1a', b'1A'), ROSTER.replace(b'00401012', b'00401011'),
                    ROSTER.replace(b';0040101a-0040101a', b''), ROSTER.replace(b'00401012;0040101a-', b''),
                    HEADER + b'0x401030\t00401030-00401031\n',
                    HEADER + b'0x401030\t00401030-00401031;00401035-00401036\n'):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                self.load(raw, focus=B)

    def test_focus_does_not_hide_bad_cells_or_off_roster_bytes(self):
        for offset in (0x2004, 0x200c, 0x101a, 0x1031):
            self.image[offset] ^= 1
            with self.subTest(offset=offset), self.assertRaises(ValueError):
                self.load(HEADER + SECOND, focus=B)
            self.image[offset] ^= 1
        for seeds in (SEEDS.replace(b'0x402004', b'0x402010'), SEEDS.replace(b'0x402004', b'0x402000'),
                      SEEDS.replace(b'\t0x401020\t', b'\t0x401012\t'), SEEDS.replace(b'\n', b'\r\n')):
            with self.subTest(seeds=seeds), self.assertRaises(ValueError):
                self.load(seeds=seeds, focus=B)

    def test_packet_join_rejects_lost_repeated_and_misowned_rows(self):
        rows = self.packets
        for changed in (rows[1:], rows[:1] + rows[2:], rows[:2] + rows[3:], rows[:1] + rows,
                        rows[:1] + [[B, *rows[1][1:]]] + rows[2:], [rows[1], rows[0], *rows[2:]]):
            with self.subTest(changed=changed[:2]), self.assertRaises(ValueError):
                self.packets = changed
                self.load()

    def test_selector_position_count_shape_and_range_are_binding(self):
        for widths in ('', '04', '040404', '0004', '0904'):
            self.packets[0][2] = widths
            with self.subTest(widths=widths), self.assertRaises(ValueError):
                self.load()
        self.packets[0][2] = '0804'
        for inputs in ([PTR, SPACE], [['space', 'ram', 4], PTR], [['space', 'other', 0], PTR],
                       [SPACE, ['register', 8, True]]):
            self.packets[0][1][3] = [['LOAD', VALUE, inputs], MEMORY[1]]
            with self.subTest(inputs=inputs), self.assertRaises(ValueError):
                self.load()


if __name__ == '__main__':
    unittest.main()
