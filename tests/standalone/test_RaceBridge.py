"""Synthetic trigger trajectories and modal input. No client modules needed."""

import unittest
from types import SimpleNamespace

from standalone.bridge import racing
from standalone.bridge.racing import _Pot, _Summary, _pump_pots


class RaceTriggers(unittest.TestCase):
    def setUp(self):
        self.point = SimpleNamespace(position=(-12, 0, 0), id=1, spaceID=1,
                                     teleportSerial=0)
        self.events = []
        self.pots = {}

    def record(self, entered, handle):
        self.events.append((entered, handle))

    def sphere(self, handle, center, callback=None):
        node = SimpleNamespace(translation=center)
        self.pots[handle] = _Pot(node, 1.0, callback or self.record, self.point)
        return node

    def sample(self):
        _pump_pots(self.pots, self.point, lambda: self.point)

    def test_two_spheres_crossed_in_one_step_follow_travel_not_creation_order(self):
        self.sphere(10, (4, 0, 0))
        self.sphere(20, (-4, 0, 0))
        self.point.position = (12, 0, 0)
        self.sample()
        self.assertEqual(self.events, [(True, 20), (False, 20),
                                       (True, 10), (False, 10)])

    def test_handler_can_remove_itself_and_later_trigger_in_same_sweep(self):
        def remove(entered, handle):
            self.record(entered, handle)
            del self.pots[handle]
            del self.pots[2]
        self.sphere(1, (-3, 0, 0), remove)
        self.sphere(2, (3, 0, 0))
        self.point.position = (12, 0, 0)
        self.sample()
        self.assertEqual(self.events, [(True, 1)])

    def test_initial_overlap_and_node_motion_around_stationary_player(self):
        self.point.position = (0, 0, 0)
        node = self.sphere(7, (0, 0, 0))
        self.sample()
        self.sample()
        node.translation = (2, 0, 0)
        self.sample()
        node.translation = (-2, 0, 0)
        self.sample()
        self.assertEqual(self.events, [(True, 7), (False, 7),
                                       (True, 7), (False, 7)])

    def test_parallel_near_miss_does_not_count(self):
        self.sphere(5, (0, 1.01, 0))
        self.point.position = (12, 0, 0)
        self.sample()
        self.assertEqual(self.events, [])

    def test_teleport_and_travel_in_other_space_do_not_cross_a_gate(self):
        self.sphere(9, (0, 0, 0))
        self.point.position = (12, 0, 0)
        self.point.teleportSerial += 1
        self.sample()
        self.point.spaceID = 2
        self.point.position = (-12, 0, 0)
        self.sample()
        self.point.spaceID = 1
        self.sample()
        self.assertEqual(self.events, [])
        self.point.position = (12, 0, 0)
        self.sample()
        self.assertEqual(self.events, [(True, 9), (False, 9)])

    def test_teleport_inside_handler_cancels_remaining_crossings(self):
        def reposition(entered, handle):
            self.record(entered, handle)
            self.point.teleportSerial += 1
            self.point.position = (2, 5, 0)
        self.sphere(1, (-5, 0, 0), reposition)
        self.sphere(2, (5, 0, 0))
        self.point.position = (12, 0, 0)
        self.sample()
        self.assertEqual(self.events, [(True, 1)])


class RaceSettlement(unittest.TestCase):
    def setUp(self):
        self.race = SimpleNamespace(targetWaypoint=-1, laps=1, lapsToFinish=2)
        self.pilot = SimpleNamespace(gold=280)
        self.addCleanup(setattr, racing, '_session', racing._session)
        racing._session = racing._Session(self.race)
        racing._session.player = self.pilot

        def award(pilot, amount):
            pilot.gold += amount
            return pilot.gold
        self.credit = racing.reward_policy(award)

    def settle(self):
        return racing.dialog('summary', position='1st place!', crystals='2', boosts='1',
                             gold='+125', callback=lambda: None)

    def test_forfeit_after_lap_one_earns_neither_placement_nor_pickups(self):
        self.assertEqual(self.settle().text, 'No gold awarded')
        self.credit(self.pilot, 125)
        self.assertEqual(self.pilot.gold, 280)

    def test_finish_pays_once_only_to_the_current_racer(self):
        self.race.laps = 2
        with self.assertRaises(ValueError):
            self.credit(self.pilot, 125)
        self.assertIn('+125 gold', self.settle().text)
        with self.assertRaises(ValueError):
            self.credit(SimpleNamespace(gold=280), 125)
        self.credit(self.pilot, 125)
        self.credit(self.pilot, 125)
        self.assertEqual(self.pilot.gold, 405)


class ResultDismissal(unittest.TestCase):
    def test_nested_and_repeated_accept_invoke_cleanup_only_once(self):
        attempts = []
        def dismiss():
            attempts.append(summary.click_accept())
        summary = _Summary('Finished!', '2', '3', '+60', dismiss)
        self.assertTrue(summary.click_accept())
        self.assertFalse(summary.click_accept())
        self.assertEqual(attempts, [False])


if __name__ == '__main__':
    unittest.main()
