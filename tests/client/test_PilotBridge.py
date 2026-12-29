"""Synthetic rosters for the pilot bridge; no client, host or real save."""

import copy
import sys
import types
import unittest
from unittest import mock

from client.bridge import pilots, profile

SHIRT = {'inventoryLocation': 0, 'socketCode': 1, 'prototype_id': 14, 'colour1': 9, 'colour2': 200, 'condition': 3}


def record(name, equipped=(), **extra):
    look = dict(pilots._DEFAULT, name=name, hair=1, skinColour=40)
    return dict({'name': name, 'class': 2, 'data': look, 'offline': {
        'gold': 410, 'inventory_equipped': list(equipped),
        'inventory_bag': [dict(SHIRT, inventoryLocation=16)]}}, **extra)


class Scene:
    selected = None


class Selection:
    """The parts of the recovered CharSelection mode used by the bridge."""
    def __init__(self, scene):
        self.layer = types.SimpleNamespace(scene=scene, selected=0, click_char=self.click)

    def click(self, index):
        self.layer.selected = index
        self.layer.scene.selected = self.layer.chardata[index]

    def _load_and_apply(self, index):
        self.layer.chardata = profile._characters(sys.modules['skyhost'].read_save('player.dat'))
        self.click(index)


def overlay(look, equipped):
    look['item'] = 0
    for node in equipped:
        look.update(item=node['prototype_id'], clothes=0, clothesColour1=node['colour1'],
                    clothesColour2=node['colour2'])
    return look


class PilotBridge(unittest.TestCase):
    def setUp(self):
        self.disk = ''
        host = types.ModuleType('skyhost')
        self.archive = ''
        host.read_save = lambda name: self.archive if name == 'hangar.dat' else self.disk
        host.write_save = self.write
        world = types.ModuleType('compat')
        world.state = types.SimpleNamespace(player=None, queued=False, menu=Scene(), pilot=None, time=0.)
        world.BW = types.SimpleNamespace(
            CharSelection=types.SimpleNamespace(CharSelection=Selection),
            storage=lambda: types.SimpleNamespace(mode=self.mode),
            _build_starting_wardrobe=lambda data: [dict(
                SHIRT, prototype_id=data['clothes']+1, colour1=data['clothesColour1'],
                colour2=data['clothesColour2'], condition=0)])
        gear = types.ModuleType('wardrobe')
        gear.overlay = overlay
        patch = mock.patch.dict(sys.modules, skyhost=host, compat=world, wardrobe=gear, profile=profile)
        patch.start()
        self.addCleanup(patch.stop)
        self.addCleanup(pilots.command, ['cancel'])
        self.state = world.state
        self.mode = Selection(world.state.menu)

    def write(self, name, text):
        if name == 'hangar.dat':
            self.archive = text
        else:
            self.disk = text

    def load(self, *records):
        self.disk = ''.join(repr(r)+'\n' for r in records)
        self.mode._load_and_apply(0)

    def run_all(self, *commands):
        for command in commands:
            self.assertEqual(pilots.command(command.split('|')), '', command)

    def test_new_pilot_is_dressed_selected_and_leaves_others_untouched(self):
        self.load(record("O'Brien", [SHIRT]))
        before = self.disk
        self.run_all('new', 'set|gender|0|clothes|2|clothesColour1|17')
        self.assertEqual(self.disk, before)
        self.assertEqual(pilots.appearance()['clothes'], 2)
        self.run_all('save| Piper ')
        self.assertTrue(self.disk.startswith(before))
        saved = profile._characters(self.disk)[1]
        self.assertEqual((saved['name'], saved['gender'], saved['offline']['gold']), ('Piper', 0, 0))
        worn, = saved['offline']['inventory_equipped']
        self.assertEqual((worn['prototype_id'], worn['colour1']), (3, 17))
        self.assertEqual(self.state.menu.selected['name'], 'Piper')
        self.assertEqual(pilots.query([])[0][:3], ['status', '', '1'])

    def test_refused_names_keep_the_draft_and_the_file(self):
        self.load(record('Rider'))
        before = self.disk
        self.run_all('new', 'set|hair|2')
        for name in ('', '   ', 'rIDER', 'x'*16, 'tab\there', 'a"b'):
            with self.subTest(name=name):
                self.assertNotEqual(pilots.command(['save', name]), '')
                self.assertEqual(self.disk, before)
                self.assertEqual(pilots.appearance()['hair'], 2)

    def test_customizing_changes_only_that_appearance(self):
        # An outer field, as rewritten by the original delete path, wins on load.
        original = record('Two', skinColour=40)
        self.load(record('One'), original, record('Three', [SHIRT]))
        lines = self.disk.split('\n')
        self.run_all('select|1', 'edit', 'set|skinColour|99|clothes|1', 'save')
        after = self.disk.split('\n')
        self.assertEqual((after[0], after[2]), (lines[0], lines[2]))
        changed = profile.literal(after[1])
        self.assertEqual((changed['skinColour'], changed['data']['skinColour']), (99, 99))
        expected = copy.deepcopy(original)
        expected['skinColour'] = expected['data']['skinColour'] = 99
        expected['data']['clothes'] = 1
        self.assertEqual(changed, expected)

    def test_worn_item_covers_but_never_rewrites_the_base_outfit(self):
        self.load(record('Rider', [SHIRT]))
        self.run_all('edit', 'set|eyeColour|3')
        self.assertNotEqual(pilots.command(['set', 'clothesColour1', '5']), '')
        self.assertEqual((pilots.appearance()['item'], pilots.appearance()['clothesColour1']), (14, 9))
        self.run_all('save')
        saved = profile._characters(self.disk)[0]
        self.assertEqual((saved['clothesColour1'], saved['eyeColour']), (128, 3))
        self.assertEqual(saved['offline']['inventory_equipped'], [SHIRT])

    def test_cancel_and_leaving_the_menu_drop_the_draft(self):
        self.load(record('Rider'))
        self.run_all('edit', 'set|skinColour|200', 'cancel')
        self.assertEqual(pilots.appearance()['skinColour'], 40)
        self.run_all('edit', 'set|skinColour|200')
        scene = self.state.menu = Scene()
        self.mode = Selection(scene)
        self.assertEqual(pilots.query([]), [])
        self.mode._load_and_apply(0)
        self.assertEqual(pilots.appearance()['skinColour'], 40)
        self.assertNotEqual(pilots.command(['save']), '')

    def test_full_or_larger_roster_is_listed_but_not_extended(self):
        self.load(*(record('P%d' % i) for i in range(7)))
        before = self.disk
        self.assertEqual(len(pilots.query([])), 8)
        self.assertNotEqual(pilots.command(['new']), '')
        self.assertEqual(self.disk, before)

    def test_archive_is_reversible_and_reserves_the_identity(self):
        self.load(record('Ash', [SHIRT]), record('Sky'))
        self.assertTrue(pilots.command(['archive', 'Sky']))
        self.run_all('archive|Ash')
        self.assertEqual(pilots.query(['archived']), [['Ash']])
        self.assertTrue(pilots.command(['archive', 'Sky']))
        self.run_all('new')
        self.assertTrue(pilots.command(['save', 'ASH']))
        self.run_all('cancel', 'restore|Ash')
        self.assertEqual(pilots.query(['archived']), [])
        self.assertEqual(profile._characters(self.disk)[1]['offline']['inventory_equipped'], [SHIRT])
        self.assertEqual(self.state.menu.selected['name'], 'Ash')

    def test_failed_write_keeps_the_draft(self):
        self.load(record('Rider'))

        def refuse(name, text):
            raise RuntimeError('disk full')
        self.run_all('new', 'set|hair|2')
        sys.modules['skyhost'].write_save = refuse
        with mock.patch('builtins.print'):
            self.assertNotEqual(pilots.command(['save', 'Nova']), '')
        self.assertEqual(pilots.appearance()['hair'], 2)
        sys.modules['skyhost'].write_save = self.write
        self.run_all('save|Nova')

    def test_world_uses_the_live_model_and_blocks_editing(self):
        self.load(record('Rider'))
        model = types.SimpleNamespace(gender=0, hair=2, clothes=1, clothesColour1=9, clothesColour2=200)
        self.state.player = types.SimpleNamespace(cm=model, equipped=[SHIRT])
        look = pilots.appearance()
        self.assertEqual((look['gender'], look['hair'], look['clothes'], look['item']), (0, 2, 1, 14))
        self.assertEqual(look['eyeColour'], 128)
        self.assertNotEqual(pilots.command(['new']), '')
        self.state.player = types.SimpleNamespace(gender=0)
        self.assertEqual((pilots.appearance()['gender'], pilots.appearance()['item']), (0, 0))

    def test_preview_follows_the_draft_gender_and_turntable(self):
        self.load(record('Rider'))
        motion = types.ModuleType('actors')
        motion.preview = lambda gender: (('female', 'male')[gender], .5)
        with mock.patch.dict(sys.modules, actors=motion):
            self.run_all('edit', 'set|gender|0', 'turn|90')
            yaw, clip, phase = pilots.preview()
            self.assertAlmostEqual(yaw, 4.71238898)
            self.assertEqual((clip, phase), ('female', .5))
            self.run_all('cancel')
            self.assertAlmostEqual(pilots.preview()[0], 3.14159265)


if __name__ == '__main__':
    unittest.main()
