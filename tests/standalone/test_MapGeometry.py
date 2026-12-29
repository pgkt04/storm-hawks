import unittest
from types import SimpleNamespace

from standalone.assets.sections import parse
from standalone.assets.world import build


def _placements(chunks):
    files = {'spaces/fixture/' + key: value for key, value in chunks.items()}
    store = SimpleNamespace(
        keys=lambda prefix: sorted(k for k in files if k.startswith(prefix + '/')),
        section=lambda key: parse(files[key].encode('utf-8')),
    )
    placed = []

    def record(resource, transform, *, dyes=None):
        placed.append((resource, transform, dyes))

    build(store, SimpleNamespace(model=record), 'fixture')
    return placed


class WorldPlacement(unittest.TestCase):
    def test_indoor_rotation_and_overlapping_cells(self):
        placed = _placements({
            'fffe0003o.chunk': '''<chunk>
                <transform>1 0 0 0 1 0 0 0 1 -200 0 300</transform>
                <overlapper>00ab0000i</overlapper>
                <model><resource>props/sign.model</resource>
                    <transform>1 0 0 0 1 0 0 0 1 90 4 2</transform>
                    <dye><name>face</name><tint>go right</tint></dye>
                </model></chunk>''',
            'ffff0003o.chunk': '''<chunk>
                <transform>1 0 0 0 1 0 0 0 1 -100 0 300</transform>
                <overlapper>00ab0000i</overlapper></chunk>''',
            '00ab0000i.chunk': '''<chunk>
                <transform>0 0 -1 0 1 0 1 0 0 -100 7 300</transform>
                <model><resource>props/sign.model</resource>
                    <transform>2 0 0 0 3 0 0 0 0.5 3 4 5</transform>
                    <dye><name>face</name><tint>go left</tint></dye>
                </model></chunk>''',
            '00ab0001i.chunk': '''<chunk>
                <transform>1 0 0 0 1 0 0 0 1 -85 7 305</transform>
                <model><resource>props/shell.model</resource>
                    <transform>1 0 0 0 1 0 0 0 1 0 0 0</transform>
                </model></chunk>''',
            'ffff0003o.cdata': 'terrain is not a model document',
        })
        self.assertCountEqual(placed, [
            ('props/sign.model', (1, 0, 0, 0, 1, 0, 0, 0, 1, -110, 4, 302),
             {'face': 'go right'}),
            ('props/sign.model', (0, 0, -2, 0, 3, 0, .5, 0, 0, -95, 11, 297),
             {'face': 'go left'}),
            ('props/shell.model', (1, 0, 0, 0, 1, 0, 0, 0, 1, -85, 7, 305), None),
        ])

    def test_reject_malformed_or_unbounded_model(self):
        for last, key in [('nan', 'a.model'), ('1e999', 'a.model'), ('0 1', 'a.model'),
                          ('', 'a.model'), ('0', '../outside.model')]:
            with self.subTest(last=last, key=key), self.assertRaisesRegex(ValueError, '00000000o.chunk'):
                _placements({'00000000o.chunk': f'''<chunk>
                    <transform>1 0 0 0 1 0 0 0 1 0 0 0</transform>
                    <model><resource>{key}</resource>
                        <transform>1 0 0 0 1 0 0 0 1 0 0 {last}</transform>
                    </model></chunk>'''})
