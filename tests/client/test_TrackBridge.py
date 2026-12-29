"""Custom course lifecycle against a synthetic world. No client modules needed."""

import sys
import unittest
from types import ModuleType, SimpleNamespace
from unittest import mock

from client.bridge import racing

with mock.patch.dict(sys.modules, racing=racing):
    from client.bridge import track


class User:
    def __init__(self, pilot):
        self.pilot = pilot
        self.race = self.stock = object()
        self.instabike = 0

    def setVehicle(self, kind, physics):
        self.pilot.mountType = kind
        self.pilot.ph_name = physics

    def teleport(self, position, direction):
        self.pilot.position = position
        self.pilot.yaw = direction[0]
        self.pilot.teleportSerial += 1


class Pilot:
    def __init__(self):
        self.id, self.spaceID, self.teleportSerial = 1, 1, 0
        self.position, self.yaw = (100., 0., 100.), 1.
        self.ph_name, self.mountType = 'Biped', 0
        self.transforming = self.flying = False
        self.gold, self.boosted = 280, 0
        self.user = User(self)

    def unlock(self):
        self.ph_name = 'Bike'

    def boost(self):
        self.boosted += 1


class Pickup:
    """Reports to the race the way both original pickup scripts do."""
    def __init__(self, world, ref, kind, position):
        self.id, self.spaceID = ref, 1
        self.model = SimpleNamespace(active={})
        method = {'Race_Crystal': 'collect_crystal', 'Race_Boost': 'collect_boost'}[kind]

        def hit(entered, handle):
            if entered:
                getattr(world.player().user.race, method)()
        self.pot = racing.addPot(SimpleNamespace(translation=position), 4., hit)

    def leaveWorld(self):
        racing.delPot(self.pot)


class CustomCourse(unittest.TestCase):
    def setUp(self):
        self.now = 0.
        self.pilot = pilot = Pilot()
        world = ModuleType('BigWorld')
        world.time = lambda: self.now
        world.player = lambda: pilot
        world.entities = self.entities = {}
        self.callbacks = {}

        def create(kind, space, vehicle, position, ypr, properties):
            ref = 100 + len(self.entities)
            self.entities[ref] = Pickup(world, ref, kind, position)
            return ref
        world.createEntity = create
        stubs = dict(BigWorld=world, racing=racing,
                     Physics=SimpleNamespace(attach=lambda who, name: setattr(who, 'ph_name', name)),
                     Sound=SimpleNamespace(PlayEffect=lambda name: None),
                     compat=SimpleNamespace(state=SimpleNamespace(callbacks=self.callbacks)))
        patch = mock.patch.dict(sys.modules, stubs)
        patch.start()
        self.addCleanup(patch.stop)
        for name, value in dict(_pots={}, _course=None, _session=None, _request=None,
                                _feedback=('', 0.)).items():
            patch = mock.patch.object(racing, name, value)
            patch.start()
            self.addCleanup(patch.stop)

    def play(self, laps=1, circuit=1, plane=0, pickups='',
             gates='0,0,0,5;50,0,0,5;50,0,50,5;'):
        return track.command(['custom', 'Loop', str(laps), str(circuit), str(plane),
                              '-20,0,0,0.5', gates, pickups])

    def wait(self, seconds):
        self.now += seconds
        racing.tick(seconds)

    def ride(self, *points):
        for x, z in points:
            self.pilot.position = (float(x), 0., float(z))
            self.wait(.5)

    def go(self):
        self.wait(1.5)
        self.assertEqual(self.pilot.ph_name, 'Dummy')
        self.wait(1.5)
        self.assertEqual(self.pilot.ph_name, 'Bike')

    def test_circuit_counts_ordered_laps_and_returns_the_pilot_without_gold(self):
        self.assertEqual(self.play(laps=2), '')
        self.assertEqual((self.pilot.position, self.pilot.yaw), ((-20., 0., 0.), .5))
        self.go()
        self.ride((-20, 50), (50, 50), (90, 50), (90, 0), (50, 0), (90, -20), (-20, -20))
        self.assertEqual(racing.info()['target'], 0, 'skipped the start gate')
        lap = (0, 0), (50, 0), (50, 50), (0, 50)
        self.ride(*lap)
        self.assertEqual(racing.info()['laps'], 1)
        self.ride(*lap)
        self.assertEqual(racing.info()['laps'], 2)
        self.assertFalse(racing.controls_locked())
        self.ride((0, 0))
        self.assertTrue(racing.controls_locked())
        elapsed = racing.info()['elapsed']
        self.assertAlmostEqual(elapsed, 8.)
        self.wait(2)
        self.assertIn('no gold', racing.info()['result'])
        credit = racing.reward_policy(lambda who, amount: self.fail('paid a custom course'))
        self.assertEqual(credit(self.pilot, 100), 280)
        self.assertTrue(racing.accept())
        self.assertEqual(track.query([])[0][:3], ['1', '1', '8.000'])
        self.assertEqual(track.command(['stop']), '')
        self.assertEqual((self.pilot.position, self.pilot.yaw, self.pilot.ph_name),
                         ((100., 0., 100.), 1., 'Biped'))
        self.assertIs(self.pilot.user.race, self.pilot.user.stock)
        self.assertEqual((racing._pots, self.entities, racing.info()['custom']), ({}, {}, 0))

    def test_sprint_ends_at_its_last_gate(self):
        self.play(laps=5, circuit=0)
        self.go()
        self.ride((0, 0), (50, 0))
        self.assertFalse(racing.controls_locked())
        self.ride((50, 50))
        self.assertEqual(racing.info()['message'], 'FINISH!')

    def test_forfeit_is_not_a_completion(self):
        self.play()
        self.assertTrue(racing.abandon())
        self.wait(2)
        self.assertEqual(racing.info()['message'], 'GAVE UP')
        self.assertEqual(track.query([])[0][1], '0')

    def test_free_ride_pickups_fill_holders_that_spend_once(self):
        self.play(gates='', pickups='0,30,0,0,0;4,60,0,0,0;')
        self.assertEqual(self.pilot.ph_name, 'Biped')
        self.ride((30, 0), (60, 0))
        info = racing.info()
        self.assertEqual((info['crystals'], info['boosts'], info['held'], info['gates']), (1, 1, 1, []))
        self.assertNotEqual(track.command(['crystal', '0']), '')
        self.pilot.unlock()
        self.assertEqual(track.command(['crystal', '0']), '')
        self.assertNotEqual(track.command(['crystal', '0']), '')
        self.assertEqual(self.pilot.boosted, 1)
        self.assertEqual(racing.info()['crystals'], 1)

    def test_retry_replaces_every_trigger_and_resets_progress(self):
        self.play(pickups='0,30,0,0,0;')
        self.go()
        self.ride((0, 0), (30, 0))
        self.assertEqual(track.command(['retry']), '')
        info = racing.info()
        self.assertEqual((info['target'], info['crystals'], info['held'], info['custom']),
                         (0, 0, 0, track.COUNTDOWN))
        self.assertEqual((len(self.entities), len(racing._pots)), (1, 1))

    def test_leaving_mid_transform_settles_it_before_changing_vehicle(self):
        self.play()
        self.go()
        self.pilot.transforming = True

        def finishTransform():
            self.assertEqual(self.pilot.ph_name, 'Bike')
            self.pilot.transforming = False
        self.callbacks[7] = (self.now + .5, finishTransform)
        self.assertEqual(track.command(['park']), '')
        self.assertEqual((self.callbacks, self.pilot.ph_name), ({}, 'Dummy'))

    def test_home_repeats_no_gate(self):
        self.play()
        self.go()
        self.ride((0, 0), (20, 0))
        self.assertTrue(racing.recover())
        self.assertEqual(self.pilot.position, (0., 0., 0.))
        self.wait(.1)
        self.assertEqual(racing.info()['target'], 1)

    def test_invalid_courses_leave_the_pilot_in_town(self):
        for gates in ('0,0,0,1;5,0,0,9;', '0,nan,0,9;5,0,0,9;', '986,0,0,9;5,0,0,9;',
                      '0,0,9;5,0,0,9;', '0,0,0,9;' * 65):
            self.assertIn('cannot be played', self.play(gates=gates))
        self.assertIn('cannot be played', self.play(laps=21))
        self.assertIn('cannot be played', self.play(pickups='5,0,0,0,0;'))
        self.assertEqual((racing.info()['custom'], self.pilot.position), (0, (100., 0., 100.)))


if __name__ == '__main__':
    unittest.main()
