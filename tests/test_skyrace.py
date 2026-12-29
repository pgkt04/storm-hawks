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
RACE = ['[RACE] beginSolo startspace: 1', '[RACE] Avatar.enterWorld() called in race space', '[RACE] START COUNTDOWN',
        *(f'[RACE] Waypoint reached {target} / 2' for target in (0, 1, 2, 0, 1, 2, 0)),
        '[Race] Player Crossed FinishLine', "[RACE] restorePlayerAndExit: re-entering world fresh for 'Offline'",
        *WORLD[1:], '[RACE] WorldMode re-entered via fresh EnterOfflineWorld']


def verdict(lines, goal, tail=''):
    return skyrace.observe(lines, SPACE, goal, tail)['status']


class Evidence(unittest.TestCase):
    def test_return_requires_every_step_in_order(self):
        full = WORLD + RACE
        self.assertEqual(verdict(full, 'returned'), 'observed')
        for i in range(len(full)):
            self.assertEqual(verdict(full[:i] + full[i + 1:], 'returned'), 'incomplete', full[i])
            if i and full[i] != full[i - 1]:
                self.assertEqual(verdict(full[:i - 1] + [full[i], full[i - 1]] + full[i + 1:], 'returned'),
                                 'incomplete', full[i])
        self.assertEqual(verdict(WORLD + ['[Race] Player Crossed FinishLine'], 'world'), 'incomplete')

    def test_lap_count_must_be_stable_and_supports_both_tracks(self):
        one_lap = [line.replace(' / 2', ' / 1') for line in RACE[:7] + RACE[10:]]
        self.assertEqual(verdict(WORLD + one_lap, 'returned'), 'observed')
        wrong = RACE.copy()
        wrong[4] = wrong[4].replace(' / 2', ' / 1')
        self.assertEqual(verdict(WORLD + wrong, 'finish'), 'incomplete')

    def test_second_race_is_checked_too(self):
        self.assertEqual(verdict(WORLD + RACE + RACE, 'returned'), 'observed')
        self.assertEqual(verdict(WORLD + RACE + RACE[:2], 'returned'), 'incomplete')
        self.assertEqual(verdict(WORLD + RACE + RACE[:2] + RACE[3:], 'returned'), 'incomplete')

    def test_failures_override_earlier_success(self):
        for text in ['Traceback (most recent call last):', "AttributeError: 'NoneType' object has no attribute 'base'",
                     '*** REPEATEDTASK DIED ***', '[RACE] Player Quit', '[EnterOfflineWorld] enterWorld() RAISED: error',
                     '[EnterOfflineWorld] gold FAILED to seed default 0: error', '[RACE] user.teleport FAILED: error',
                     "[RACE] _reload_character_data: 'Offline' not found in player.dat",
                     '[save_character_data] Failed to write player.dat: error', START]:
            self.assertEqual(verdict(WORLD + [text], 'world'), 'fail', text)
        self.assertEqual(skyrace.observe(WORLD, 'cave_track', 'world')['status'], 'fail')

    def test_online_paths_are_refused(self):
        for text in ['ServerConnection::logOnBegin: login', 'ConnectionControl::connect: ',
                     'ResUpdateHandler::download: server', 'BigWorld.connect(',
                     'CTBW RESPONSE: 1 1', 'RESTART LOGIN', "TRANSMIT: createCharacter ({},) {}",
                     'REQUEST TIME TRIAL (online path)', '[RACE] Failed to see self offline, cleanedup anyway',
                     '[EnterOfflineWorld] createEntity returned playerID=1073741823']:
            self.assertEqual(skyrace.observe(WORLD + [text], SPACE, 'world')['errors'][0]['code'], 'online_path', text)
        self.assertEqual(verdict(WORLD + ['[RACE] world_player_id: 1073741824'], 'world'), 'observed')

    def test_ordinary_offline_text_is_not_a_failure(self):
        for text in ["[RACE] restorePlayerAndExit: re-entering world fresh for 'failed'",
                     "[save_character_data] Updated character 'could not' with: {'gold': 5}",
                     'ERROR: The graphics card or drivers may be missing the functions needed for bloom/blur.',
                     'COULD NOT LOG OFF: error', '[Shop] buy failed: not enough gold (have 1, need 2)']:
            self.assertEqual(skyrace.observe(WORLD + [text], SPACE, 'world')['errors'], [], text)

    def test_sessions_are_not_merged(self):
        result = skyrace.observe(WORLD + RACE + WORLD[:2], SPACE, 'returned')
        self.assertEqual((result['status'], result['checkpoints']), ('fail', ['offline', 'spawn']))
        self.assertEqual([row['step'] for row in result['sessions']], ['returned', 'spawn'])
        # A truncating second writer leaves a hole before the first process's later text.
        self.assertEqual(verdict(WORLD[:2] + ['\0' * 9 + WORLD[2]] + WORLD[3:], 'world'), 'incomplete')

    def test_unterminated_line_is_not_a_milestone(self):
        with tempfile.TemporaryDirectory() as base:
            log = Path(base) / 'python.log'
            for text, goal, status in [('\r\n'.join(WORLD), 'world', 'incomplete'),
                                       ('\r\n'.join(WORLD) + '\r\n', 'world', 'observed'),
                                       (START[:-4], 'offline', 'incomplete'),
                                       ('\n'.join(WORLD) + '\nTraceback (most recent call last):', 'world', 'fail')]:
                log.write_bytes(text.encode())
                self.assertEqual(skyrace.report(log, SPACE, goal)['status'], status, text)

    def test_movement_requires_different_positions_in_one_hub_visit(self):
        pos = '[Emote] wave at position=(1.00, 2.00, -3.00) yaw=0.0'
        other = pos.replace('1.00', '1.25')
        for lines in [WORLD + [pos, pos], [pos, other] + WORLD, WORLD + RACE[:2] + [pos, other],
                      WORLD + RACE[:3] + [pos, other], WORLD + [pos] + RACE + [other]]:
            self.assertEqual(verdict(lines, 'movement'), 'incomplete')
        for lines in [WORLD + [pos, other], WORLD + RACE + [pos, other],
                      WORLD + [pos, 'PLAYER POSITION: x=1.00, y=2.00, z=-3.50']]:
            self.assertEqual(verdict(lines, 'movement'), 'observed')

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

    def test_starter_record_uses_one_source_of_gold(self):
        import ast
        data = skyrace.profile_inputs(skyrace.pinned_files(), SPACE, skyrace.ROOT / 'runs/offline' / SPACE)
        player = ast.literal_eval(data['player.dat'].decode('ascii'))
        self.assertEqual(player['name'], player['data']['name'])
        self.assertEqual(player['offline']['gold'], 280)
        self.assertNotIn('gold', player)
        self.assertNotIn('gold', player['data'])

    def test_unexpected_plugin_refused_without_touching_it(self):
        with tempfile.TemporaryDirectory() as folder:
            profile = Path(folder)
            extra = profile / 'input.DlL'
            extra.write_bytes(b'not code')
            with self.assertRaisesRegex(ValueError, 'unexpected DLL'):
                skyrace.check_plugin_directory(profile)
            self.assertEqual(extra.read_bytes(), b'not code')

    def test_profile_save_must_not_alias_another_file(self):
        with tempfile.TemporaryDirectory() as folder:
            work = Path(folder) / 'work'
            work.mkdir()
            save = Path(folder) / 'save'
            save.write_bytes(b"{'name': 'Offline'}\n")
            (work / 'player.dat').hardlink_to(save)
            with self.assertRaisesRegex(ValueError, 'another link'):
                skyrace.validate_profile(work, {'player.dat': save.read_bytes()})

    def test_bad_pinned_identity_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'changed input'):
            skyrace.read_pinned('res/scripts_config.xml', {'res/scripts_config.xml': '0' * 40})

if __name__ == '__main__':
    unittest.main()
