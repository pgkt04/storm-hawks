import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import skyrace


SPACE = 'saharr_test_2'
START = 'Offline mode requested. Using space:  saharr_test_2'
WORLD = [START, "[EnterOfflineWorld] creating entity, entityType='Avatar' startPosition=(-165, 0, 365)",
         '[EnterOfflineWorld] controlEntity granted, seeding properties...', '[EnterOfflineWorld] enterWorld() completed OK']
RACE = ['[RACE] beginSolo startspace: 1', '[RACE] Avatar.enterWorld() called in race space',
        '[Race] Player Crossed FinishLine', "[RACE] restorePlayerAndExit: re-entering world fresh for 'Offline'", WORLD[-1]]


class Evidence(unittest.TestCase):
    def test_return_requires_ordered_world_race_and_second_entry(self):
        self.assertEqual(skyrace.observe(WORLD + RACE, SPACE, 'returned')['status'], 'observed')
        for removed in range(len(WORLD + RACE)):
            lines = WORLD + RACE
            del lines[removed]
            self.assertNotEqual(skyrace.observe(lines, SPACE, 'returned')['status'], 'observed')
        self.assertEqual(skyrace.observe(WORLD[:1] + WORLD[:0:-1], SPACE, 'world')['status'], 'incomplete')

    def test_failures_override_earlier_success(self):
        for text in ['Traceback (most recent call last):', '[RACE] Player Quit', 'ConnectionControl::connect: ',
                     'REQUEST TIME TRIAL (online path)', '[EnterOfflineWorld] enterWorld() RAISED: error',
                     'ResUpdateHandler::download: server', START]:
            self.assertEqual(skyrace.observe(WORLD + [text], SPACE, 'world')['status'], 'fail')
        self.assertEqual(skyrace.observe(WORLD, 'cave_track', 'world')['status'], 'fail')

    def test_movement_requires_different_world_positions(self):
        pos = '[Emote] wave at position=(1.00, 2.00, -3.00) yaw=0.0'
        other = pos.replace('1.00', '1.25')
        for lines in [WORLD + [pos, pos], [pos, other] + WORLD, WORLD + RACE + [pos, other]]:
            self.assertEqual(skyrace.observe(lines, SPACE, 'movement')['status'], 'incomplete')
        self.assertEqual(skyrace.observe(WORLD + [pos, other], SPACE, 'movement')['status'], 'observed')

    def test_profile_is_reusable_and_never_overwrites_local_data(self):
        entries = skyrace.pinned_files()
        with tempfile.TemporaryDirectory() as base:
            profile = Path(base) / 'profile'
            inputs = skyrace.profile_inputs(entries, SPACE, profile)
            skyrace.prepare(profile, inputs)
            self.assertEqual((profile / 'offline.txt').read_bytes(), SPACE.encode())
            self.assertFalse(list(profile.rglob('*.exe')) + list(profile.rglob('*.dll')))
            save = profile / 'player.dat'
            save.write_bytes(b"{'name': 'Custom'}\n")
            self.assertEqual(skyrace.prepare(profile, inputs)['save'], 'modified')
            self.assertEqual(save.read_bytes(), b"{'name': 'Custom'}\n")
            save.write_bytes(b"dict(name='Not a literal')\n")
            with self.assertRaisesRegex(ValueError, 'non-literal'):
                skyrace.prepare(profile, inputs)
            save.write_bytes(inputs['player.dat'])
            (profile / 'offline.txt').write_bytes(b'saharr_test_2\n(1,2,3)')
            with self.assertRaisesRegex(ValueError, 'offline.txt'):
                skyrace.prepare(profile, inputs)

    def test_bad_pinned_identity_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'changed input'):
            skyrace.read_pinned('game/sho.exe', {'game/sho.exe': '0' * 40})


if __name__ == '__main__':
    unittest.main()
