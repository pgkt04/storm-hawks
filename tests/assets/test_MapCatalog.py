import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace

from tools.importers.mesh import compose
from tools.importers.world import catalog, write_catalog

UNIT = (1., 0., 0., 0., 1., 0., 0., 0., 1., 0., 0., 0.)


def _at(x, y, z):
    return (*UNIT[:9], float(x), float(y), float(z))


def _builder():
    # One two-part prop placed twice, the same prop dyed once, then a terrain tile.
    cache = {('props/power sign.model', ()): [(0, UNIT), (1, _at(0, 2, 0))],
             ('props/power sign.model', (('face', 'go left'),)): [(2, UNIT)]}
    placed = [('props/power sign.model', (), _at(10, 0, 5)),
              ('props/power sign.model', (('face', 'go left'),), _at(1, 1, 1)),
              ('props/power sign.model', (), _at(-10, .1, 5))]
    instances = [(mesh, compose(matrix, world)) for name, dyes, world in placed
                 for mesh, matrix in cache[name, dyes]]
    instances.append((3, _at(-100, 0, 300)))
    return SimpleNamespace(cache=cache, placed=placed, instances=instances, meshes=[None]*4)


class MapCatalog(unittest.TestCase):
    def test_groups_model_parts_and_terrain(self):
        self.assertEqual(catalog(_builder(), 'fixture').split('\n'), [
            'SKYCAT01', 'space fixture', 'scene 4 6', 'models 3',
            'model 2 0 props/power sign.model',
            'part 0 1 0 0 0 1 0 0 0 1 0 0 0', 'part 1 1 0 0 0 1 0 0 0 1 0 2 0',
            'model 1 0 props/power sign.model|face=go left', 'part 2 1 0 0 0 1 0 0 0 1 0 0 0',
            'model 1 1 terrain/fixture/-100 300', 'part 3 1 0 0 0 1 0 0 0 1 0 0 0',
            'placements 4', 'place 0 1 0 0 0 1 0 0 0 1 10 0 5', 'place 1 1 0 0 0 1 0 0 0 1 1 1 1',
            'place 0 1 0 0 0 1 0 0 0 1 -10 0.100000001 5', 'place 2 1 0 0 0 1 0 0 0 1 -100 0 300', 'end', ''])

    def test_reject_scene_with_different_instance_order(self):
        builder = _builder()
        builder.instances.reverse()
        with self.assertRaisesRegex(ValueError, 'do not match placement'):
            catalog(builder, 'fixture')

    def test_replace_existing_catalog_without_leftovers(self):
        with tempfile.TemporaryDirectory() as folder:
            target = Path(folder)/'fixture.catalog'
            target.write_text('old')
            self.assertEqual(write_catalog(_builder(), folder, 'fixture')['placements'], 4)
            self.assertEqual(target.read_text(), catalog(_builder(), 'fixture'))
            self.assertEqual([p.name for p in Path(folder).iterdir()], [target.name])
