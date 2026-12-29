"""Gear transactions against synthetic pilots and a two-shirt catalogue."""
import sys
import unittest
from types import SimpleNamespace
from unittest import mock

from client.bridge import profile, racing


class Point(tuple):
    def __sub__(self, other):
        return Point(a-b for a, b in zip(self, other))

    def length(self):
        return sum(x*x for x in self)**.5


def node(slot, prototype=62, colours=(26, 205)):
    return {'inventoryLocation': slot, 'socketCode': 1, 'prototype_id': prototype,
            'colour1': colours[0], 'colour2': colours[1], 'condition': 0}


def pilot(name, gold, worn=(), bag=()):
    return {'name': name, 'class': 2, 'data': {'name': name, 'hair': 1, 'clothes': 1},
            'offline': {'gold': gold, 'inventory_equipped': list(worn), 'inventory_bag': list(bag)}}


class Goods(SimpleNamespace):
    def cost(self):
        return self.price


class Wardrobe(unittest.TestCase):
    def setUp(self):
        self.saves = []
        self.host = SimpleNamespace(read_save=lambda key: self.disk, write_save=self.write)
        modules = {'profile': profile, 'racing': racing, 'skyhost': self.host}
        patch = mock.patch.dict(sys.modules, modules)
        patch.start()
        self.addCleanup(patch.stop)
        from ledger_fixture import MODULES
        sys.modules.update(MODULES)
        self.state = SimpleNamespace(player=None, entities={})
        sys.modules['compat'] = SimpleNamespace(state=self.state)
        sys.modules.pop('client.bridge.wardrobe', None)
        from importlib import import_module
        self.gear = import_module('client.bridge.wardrobe')
        self.stock = {0: Goods(id=62, price=1960, colours=[102, 179]), 1: Goods(id=38, price=1080, colours=[0, 51])}
        self.gear._shop = lambda: SimpleNamespace(build_stock_from_items_map=lambda *a, **k: self.stock)

    def write(self, key, text):
        self.saves.append(text)
        self.disk = text

    def enter(self, *records):
        self.disk = ''.join(repr(r)+'\n' for r in records)
        account = self.gear.Ledger().account(records[0]['name'])
        self.refreshed = []
        player = SimpleNamespace(name=records[0]['name'], gold=account.gold, inventory=account.inventory,
                                 equipped=records[0]['offline']['inventory_equipped'], spaceID=1,
                                 position=Point((0, 0, 0)), transforming=False, mountType=0)
        player.refreshEquipment = lambda: self.refreshed.append(player.equipped)
        npc = SimpleNamespace(id=9, spaceID=1, position=Point((6, 0, 8)), vendorType=0,
                              name_for_shop_gui=lambda: 'Endo')
        self.state.player, self.state.entities = player, {9: npc}
        return player, npc

    def saved(self, index=0):
        return profile._characters(self.disk)[index]['offline']

    def consistent(self, player):
        saved = self.saved()
        self.assertEqual(player.gold, saved['gold'])
        self.assertEqual(player.equipped, saved['inventory_equipped'])
        self.assertEqual(sorted(k for k in player.inventory if k),
                         sorted(n['inventoryLocation'] for n in saved['inventory_bag']))

    def test_equip_swaps_and_unequip_returns_to_the_bag(self):
        other = pilot('Other', 7, bag=[node(40, 5)])
        player, _ = self.enter(pilot('A', 10, [node(0, 1)], [node(17, 62)]), other)
        self.assertEqual(self.gear.command(['equip', '17']), '')
        self.assertEqual((player.equipped, self.saved()['inventory_bag']), ([node(0, 62)], [node(17, 1)]))
        self.consistent(player)
        self.assertEqual(self.gear.command(['unequip']), '')
        self.assertEqual((player.equipped, player.inventory[16].prototype), ([], 62))
        self.assertEqual(self.refreshed, [[node(0, 62)], []])
        self.consistent(player)
        self.assertEqual(self.saved(1), other['offline'])
        self.assertTrue(self.gear.command(['unequip']))

    def test_buy_and_sell_at_half_price(self):
        player, _ = self.enter(pilot('A', 2000, [node(0, 1)]))
        self.assertEqual(self.gear.command(['buy', '9', '0', '62']), '')
        self.assertEqual(self.saved()['inventory_bag'], [node(16, 62, (102, 179))])
        self.assertEqual(player.gold, 40)
        self.assertIn('1960', self.gear.command(['buy', '9', '0', '62']))
        self.assertEqual(self.gear.command(['sell', '9', '16']), '')
        self.assertEqual((player.gold, self.saved()['inventory_bag']), (1020, []))
        self.assertTrue(self.gear.command(['sell', '9', '16']))
        self.assertTrue(self.gear.command(['sell', '9', '0']))
        self.assertEqual(self.refreshed, [])
        self.consistent(player)

    def test_refusals_leave_the_save_untouched(self):
        full = [node(slot) for slot in range(16, 256)]
        player, npc = self.enter(pilot('A', 5000, [node(0)], full))
        for request in (['buy', '9', '0', '62'], ['unequip'], ['buy', '9', '0', '38'], ['buy', '8', '0', '62']):
            with self.subTest(request=request):
                self.assertTrue(self.gear.command(request))
        npc.position = Point((6, 0, 8.1))
        self.assertTrue(self.gear.command(['sell', '9', '16']))
        self.assertIsNone(self.gear.vendor())
        npc.position = Point((6, 0, 8))
        self.assertIs(self.gear.vendor(0), npc)
        self.assertIsNone(self.gear.vendor(1))
        player.mountType = 1
        self.assertTrue(self.gear.command(['sell', '9', '16']))
        self.assertIsNone(self.gear.vendor())
        player.mountType, player.gold = 0, 2147483647
        self.disk = self.disk.replace("'gold': 5000", "'gold': 2147483647")
        self.assertTrue(self.gear.command(['sell', '9', '16']))
        self.assertEqual((self.saves, len(player.inventory)), ([], 241))

    def test_failed_write_changes_nothing_live(self):
        player, _ = self.enter(pilot('A', 5000, bag=[node(16)]))
        def fail(key, text):
            raise RuntimeError('disk full')
        self.host.write_save = fail
        with mock.patch('traceback.print_exc'):
            self.assertTrue(self.gear.command(['equip', '16']))
        self.assertEqual((player.equipped, sorted(player.inventory), self.refreshed), ([], [16], []))

    def test_two_pilot_transfer_is_one_write(self):
        player, _ = self.enter(pilot('A', 1), pilot('B', 2, bag=[node(20, 12)]))
        ledger = self.gear.Ledger()
        a, b = ledger.account('A'), ledger.account('B')
        a.inventory[self.gear.free_slot(a.inventory)] = b.inventory.pop(20)
        ledger.commit()
        self.assertEqual((self.saved(0)['inventory_bag'], self.saved(1)['inventory_bag']), ([node(16, 12)], []))
        self.assertEqual((len(self.saves), player.inventory[16].prototype), (1, 12))

    def test_packed_items_reject_malformed_input(self):
        item = self.gear.unpack([node(0, 12)])
        self.assertEqual(self.gear.pack(item), [node(0, 12)])
        for bad in ([], [node(16)], [node(0, 101)], [node(0), node(0)], [dict(node(0), socketCode=2)], None):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                self.gear.unpack(bad)

    def test_worn_item_covers_the_base_outfit(self):
        look = {'clothes': 1, 'clothesColour1': 3, 'clothesColour2': 4}
        self.assertEqual(self.gear.overlay(dict(look), []), dict(look, item=0))
        self.assertEqual(self.gear.overlay(dict(look), [node(0, 38, (77, 88))]),
                         {'clothes': 2, 'clothesColour1': 77, 'clothesColour2': 88, 'item': 38})


if __name__ == '__main__':
    unittest.main()
