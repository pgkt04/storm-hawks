"""Two saved pilots exchanging phrases and signed trades (no client or host)."""

import importlib.util
from pathlib import Path
import sys
import types
import unittest
from unittest import mock

ROOT = Path(__file__).resolve().parents[2]
BRIDGE = ROOT/'client/bridge'
A, B, C = ['%04x' % ord(c) for c in 'ABC']


def item(slot, prototype):
    return {'inventoryLocation': slot, 'socketCode': 1, 'prototype_id': prototype,
            'colour1': 0, 'colour2': 255, 'condition': 7}


class Host(types.ModuleType):
    def __init__(self):
        super().__init__('skyhost')
        self.files = {'social.dat': '', 'player.dat': '\n'.join(
            repr({'name': name, 'data': {'hair': 1}, 'offline': {
                'gold': gold, 'inventory_equipped': [item(0, 3)], 'inventory_bag': bag}})
            for name, gold, bag in (('A', 5, [item(16, 10), item(17, 11)]),
                                    ('B', 6, [item(16, 20)]), ('C', 7, [])))}
        self.fail = None        # (file, how many writes to it still succeed)

    def read_save(self, name):
        return self.files[name]

    def write_save(self, name, text):
        if self.fail and self.fail[0] == name:
            if not self.fail[1]:
                raise RuntimeError('disk full')
            self.fail = name, self.fail[1] - 1
        self.files[name] = text


def bridge(name):
    spec = importlib.util.spec_from_file_location(name, BRIDGE/(name + '.py'))
    module = importlib.util.module_from_spec(spec)
    sys.modules[name] = module
    spec.loader.exec_module(module)
    return module


class SocialBridge(unittest.TestCase):
    def setUp(self):
        patch = mock.patch.dict(sys.modules)
        patch.start()
        self.addCleanup(patch.stop)
        self.host = sys.modules['skyhost'] = Host()
        self.state = types.SimpleNamespace(player=None)
        sys.modules['compat'] = types.SimpleNamespace(state=self.state)
        sys.modules['racing'] = types.SimpleNamespace(info=lambda: {'gates': [], 'result': ''})
        for name in ('Bitcasters', 'Bitcasters.mode'):
            sys.modules[name] = types.ModuleType(name)
            sys.modules[name].__path__ = []
        sys.modules['Bitcasters'].mode = sys.modules['Bitcasters.mode']
        from ledger_fixture import MODULES
        sys.modules.update(MODULES)
        sys.modules['Util'] = types.SimpleNamespace(WHISPER=0, YELL=1, FRIENDS=2)
        chat = sys.modules['Bitcasters.mode.chat'] = types.ModuleType('Bitcasters.mode.chat')
        sys.modules['Bitcasters.mode'].chat = chat
        chat.__root__ = ('Hello', 'Bye!', 'Yes', 'No', 'OK', 'Thanks', 'More >')
        chat.More = ('Friends >',)
        chat.Friends = ('Hi', 'Hi again', 'Welcome!')
        self.profile = bridge('profile')
        self.wardrobe = bridge('wardrobe')
        # Colour names come from ShopMode, which these rules do not depend on.
        self.wardrobe.describe = lambda thing: [str(thing.prototype)] + [''] * 9
        self.social = bridge('social')

    def enter(self, name):
        account = self.wardrobe.Ledger().account(name)
        self.state.player = types.SimpleNamespace(
            name=name, gold=account.gold, inventory=account.inventory,
            equipped=self.wardrobe.serialize({0: account.inventory[0]}), transforming=False)

    def do(self, *parts):
        return self.social.command(list(parts))

    def ok(self, *parts):
        self.assertEqual(self.do(*parts), '')

    def bags(self):
        return {p['name']: {n['inventoryLocation']: n['prototype_id']
                            for n in p['offline']['inventory_bag']}
                for p in self.profile.characters()}

    def trades(self):
        return [row[1:6] for row in self.social.query(['trades']) if row[0] == 'trade']

    def offer(self, give='16', get='16'):
        self.enter('A')
        self.ok('offer', B, give, get)
        self.enter('B')
        return self.trades()[0][0]

    def test_messages_reach_only_their_audience_at_next_login(self):
        self.enter('A')
        self.assertIn('friends', self.do('say', 'friends', '0'))
        self.ok('friend', B)
        self.ok('say', 'friends', '6.0.2')
        self.ok('say', 'to', C, '1')
        self.assertEqual([row[1:] for row in self.social.query(['log'])],
                         [['You (to friends)', 'Welcome!', '0'], ['You (to C)', 'Bye!', '0']])
        self.enter('B')
        self.assertEqual(self.social.query([]), [['B', '1', '0', '0', '']])
        self.assertEqual(self.social.query(['log']), [['1', 'A (to friends)', 'Welcome!', '1']])
        self.ok('read')
        self.assertEqual(self.social.query([])[0][1], '0')
        self.enter('C')
        self.assertEqual(self.social.query(['log'])[0][1:], ['A (to you)', 'Bye!', '1'])
        for path in ('6', '6.0', '9', '', '6.0.2.0', '-1'):
            self.assertEqual(self.do('say', 'town', path), 'Unknown phrase.')

    def test_trade_moves_once_and_only_after_both_sign(self):
        before = self.bags()
        ident = self.offer('16,17', '16')
        self.assertEqual(self.bags(), before)
        self.enter('A')
        self.assertIn('other pilot', self.do('accept', ident))
        self.enter('B')
        self.ok('accept', ident)
        after = {'A': {16: 20}, 'B': {16: 10, 17: 11}, 'C': {}}
        self.assertEqual(self.bags(), after)
        self.assertEqual({k: v.prototype for k, v in self.state.player.inventory.items()},
                         {0: 3, 16: 10, 17: 11})
        self.assertEqual(self.do('accept', ident), 'That offer has already been closed.')
        self.assertEqual(self.bags(), after)
        self.assertEqual([p['offline']['gold'] for p in self.profile.characters()], [5, 6, 7])
        self.enter('A')
        self.assertEqual(self.social.query([]), [['A', '0', '0', '1', '']])

    def test_crash_after_exchange_cannot_run_it_again(self):
        ident = self.offer('16', '')
        self.host.fail = 'social.dat', 1        # journal written, completion lost
        self.assertIn('disk full', self.do('accept', ident))
        self.host.fail = None
        self.assertEqual(self.bags()['B'], {16: 20, 17: 10})
        # The giver acquires an identical item in the very same slot.
        ledger = self.wardrobe.Ledger()
        ledger.account('A').inventory[16] = ledger.account('B').inventory[17]
        ledger.save()
        self.assertEqual(self.trades()[0][4], 'done')
        self.assertTrue(self.do('accept', ident))
        self.assertEqual(self.bags(), {'A': {16: 10, 17: 11}, 'B': {16: 20, 17: 10}, 'C': {}})

    def test_failure_before_exchange_voids_the_offer(self):
        before = self.bags()
        ident = self.offer()
        self.host.fail = 'player.dat', 0
        self.assertIn('disk full', self.do('accept', ident))
        self.host.fail = None
        self.assertEqual(self.bags(), before)
        self.assertEqual({k: v.prototype for k, v in self.state.player.inventory.items()}, {0: 3, 16: 20})
        self.assertEqual(self.trades()[0][4], 'void')
        self.assertTrue(self.do('accept', ident))
        self.assertEqual(self.bags(), before)

    def test_changed_goods_make_an_offer_stale(self):
        ident = self.offer()
        ledger = self.wardrobe.Ledger()
        ledger.account('A').inventory[16].condition = 8
        ledger.save()
        before = self.bags()
        self.assertIn('no longer in the bag', self.do('accept', ident))
        self.assertEqual(self.bags(), before)
        self.assertEqual(self.trades()[0][4], 'open')
        self.ok('decline', ident)

    def test_counter_offer_voids_the_first_signature(self):
        first = self.offer()
        self.ok('offer', A, '16', '17', first)
        self.assertEqual([t[4] for t in self.trades()], ['open', 'countered'])
        self.enter('A')
        second = self.trades()[0]
        self.assertEqual(second[1:3], ['in', B])
        self.ok('accept', second[0])
        self.assertEqual(self.bags(), {'A': {16: 10, 17: 20}, 'B': {16: 11}, 'C': {}})

    def test_worn_gear_and_malformed_requests_are_refused(self):
        self.enter('A')
        for parts in (('offer', B, '0', ''), ('offer', B, '', ''), ('offer', A, '16', ''),
                      ('offer', B, '16,16', ''), ('offer', B, '16,016', ''), ('offer', B, '16', '99'), ('offer', 'zz', '16', ''),
                      ('offer', B), ('accept', '1'), ('friend', A), ('eval', '1'), ()):
            with self.subTest(parts=parts):
                self.assertTrue(self.do(*parts))
        self.assertEqual(self.host.files['social.dat'], '')

    def test_damaged_log_is_kept_until_the_player_replaces_it(self):
        self.offer()
        good = self.host.files['social.dat']
        for bad in (good[:-1], good.replace("'open'", "'settling'"), good.replace("'version': 1", "'version': 2"),
                    good.replace("'prototype_id': 10", "'prototype_id': 101"), '[]', '7',
                    good.replace("'mail': []", "'mail': [{'id': 1}]")):
            self.host.files['social.dat'] = bad
            with self.subTest(bad=bad[:60]):
                self.assertIn('could not be read', self.social.query([])[0][4])
                self.assertEqual(self.social.query(['log']), [])
                self.assertIn('could not be read', self.do('say', 'town', '0'))
                self.assertEqual(self.host.files['social.dat'], bad)
        self.ok('reset')
        self.assertEqual(self.social.query([]), [['B', '0', '0', '0', '']])
        self.assertTrue(self.do('reset'))


if __name__ == '__main__':
    unittest.main()
