"""Static metadata only: invented packet, literal data signature, no guest program or IR execution."""
from copy import deepcopy
from hashlib import sha256
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import npos_cells as cells


OWNER = cells.BASE + 17
PC = OWNER + 1
SLOT, OTHER = 0x8a434c, 0x8a4258
TAG = b'\xa1' + SLOT.to_bytes(4, 'little')
DATA = b'<' + TAG + b'xyz>'
END = OWNER + len(DATA)


class Layout:
    def __init__(self):
        self.rows = {OWNER: {'thunk': '0', 'inclusive_ranges': f'{OWNER:08x}-{END-1:08x}'}}
        self.thunks = set()
        self.owners = dict.fromkeys(range(OWNER, END), OWNER)

    def owner(self, pc):
        return self.owners.get(pc, 0)


class NposMatcher(unittest.TestCase):
    def setUp(self):
        # Replace only the matcher's packet map for this test. The approval parser
        # never recognizes this artificial PC, even while the fixture is installed.
        self.addCleanup(setattr, cells, 'PACKETS', cells.PACKETS)
        packet = cells.Packet(OWNER, END, PC+5, END, 3, sha256(DATA).hexdigest(), 'f'*64, b'\x04')
        cells.PACKETS = {PC: packet}
        self.layout = Layout()
        self.image = bytearray(OWNER-cells.BASE) + DATA
        self.row = [PC, 5, 'MOV', [['COPY', ['register', 0, 4], [['ram', SLOT, 4]]]]]
        self.approved = {PC: (OWNER, SLOT, 0)}

    def match(self, row=None, owner=OWNER, widths=b''):
        return cells.match(self.approved, self.row if row is None else row, owner, self.image, self.layout, widths)

    def test_signature_does_not_authorize_a_site_or_register(self):
        self.assertIs(self.match(), True)
        for bad in ((OWNER, OTHER, 0), (OWNER, SLOT, 4), (OWNER, SLOT, False), (OWNER+1, SLOT, 0),
                    (float(OWNER), SLOT, 0), [OWNER, SLOT, 0]):
            self.approved[PC] = bad
            self.assertIs(self.match(), False, bad)
        self.approved.clear()
        self.assertIs(self.match(), False)

    def test_no_selector_or_fused_dereference(self):
        self.assertIs(self.match(), True)
        for widths in (b'\x00', b'\x04', b'\x08', b'\x04\x08', bytearray()):
            self.assertIs(self.match(widths=widths), False, widths)
        combined = deepcopy(self.row)
        combined[3].append(['LOAD', ['unique', 8, 4], [['space', 'ram', 0], ['register', 0, 4]]])
        self.assertIs(self.match(combined), False)
        self.assertIs(self.match(combined, widths=b'\x04'), False)

    def test_exact_typed_pointer_load(self):
        self.assertIs(self.match(), True)
        for path, bad in [((0,), float(PC)), ((1,), 5.0), ((1,), 6), ((2,), 'CALL'),
                          ((3,0,0), 'LOAD'), ((3,0,1,0), 'unique'), ((3,0,1,1), False), ((3,0,1,1), 4),
                          ((3,0,1,2), 2), ((3,0,2,0,0), 'const'), ((3,0,2,0,1), OTHER),
                          ((3,0,2,0,1), SLOT+1), ((3,0,2,0,2), 4.0), ((3,0,2,0,2), 1)]:
            edited = node = deepcopy(self.row)
            for i in path[:-1]:
                node = node[i]
            node[path[-1]] = bad
            self.assertIs(self.match(edited), False, (path, bad))

    def test_whole_window_bytes_and_ownership(self):
        self.assertIs(self.match(), True)
        for va in range(OWNER, END):
            self.image[va-cells.BASE] ^= 1
            self.assertIs(self.match(), False, hex(va))
            self.image[va-cells.BASE] ^= 1
            self.layout.owners[va] = OWNER+32
            self.assertIs(self.match(), False, hex(va))
            self.layout.owners[va] = OWNER
        for bad in (OWNER+1, float(OWNER)):
            self.assertIs(self.match(owner=bad), False)
        self.layout.thunks.add(OWNER)
        self.assertIs(self.match(), False)
        self.layout.thunks.clear()
        self.layout.rows[OWNER]['thunk'] = '1'
        self.assertIs(self.match(), False)
        self.layout.rows[OWNER]['thunk'] = '0'
        self.layout.rows[OWNER]['inclusive_ranges'] = f'{OWNER:08x}-{END:08x}'
        self.assertIs(self.match(), False)


class NposSelection(unittest.TestCase):
    def test_repinning_cannot_widen_the_reviewed_roster(self):
        app = b'0x401751\t0x401750\t0x401756\t0x8a434c\t0x0\n'
        peer = b'0x4017c1\t0x4017c0\t0x4017c6\t0x8a434c\t0x0\n'
        held = b'0x401774\t0x401750\t0x40177a\t0x8a434c\t0x8\n'
        wide = b'0x4de72a\t0x4de630\t0x4de730\t0x8a4258\t0x4\n'

        def selected(body):
            raw = cells.HEADER + body
            return cells._selected(raw, sha256(raw).hexdigest())

        self.assertEqual(selected(peer), [0x4017c1])
        self.assertEqual(selected(app+peer), [0x401751, 0x4017c1])
        for body in (app+app, peer+app, held, app+held+peer, app+wide, app.rstrip(), app+b'\n',
                     app.replace(b'\n', b'\r\n'), app.replace(b'0x401751', b'0x0401751'),
                     app.replace(b'0x401750', b'0x4017c0'), app.replace(b'0x401756', b'0x401758'),
                     app.replace(b'0x8a434c', b'0x8a4258'), app.replace(b'0x0', b'0x4')):
            with self.assertRaises(ValueError, msg=body):
                selected(body)
        with self.assertRaises(ValueError):
            cells._selected(cells.HEADER+app, sha256(cells.HEADER+peer).hexdigest())

    def test_provider_alias_and_neighbor_identity(self):
        symbol = '?npos@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@2IB'
        narrow = 'MSVCP80.dll!' + symbol
        wrong = 'MSVCR80.dll!' + symbol
        names = {SLOT: narrow, SLOT-4: 'other!before', SLOT+4: 'other!after'}
        self.assertTrue(cells._import(SLOT, names))
        for replacement in ({SLOT: wrong}, {SLOT: narrow[:-1]+'A'}, {OTHER: narrow}, {OTHER: wrong},
                            {SLOT-3: 'other!a'}, {SLOT+3: 'other!b'}):
            self.assertFalse(cells._import(SLOT, names | replacement))


if __name__ == '__main__':
    unittest.main()
