import contextlib
import copy
import hashlib
import io
import json
import os
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import evidence_replay as replay
import profile_gate as gate
import skyrace

HERE = Path(__file__).resolve().parent
TOOLS = HERE.parent / 'tools'

SPACE = 'saharr_test_2'
RUN = '0123456789abcdef' * 2
SECOND = 10 ** 9
WORLD = [f'{skyrace.START}  {SPACE}', skyrace.CREATE + "'Avatar' startPosition=(-165, 0, 365)", skyrace.CONTROL,
         skyrace.ENTERED]
RACE = ['[RACE] beginSolo startspace: 1', '[RACE] Avatar.enterWorld() called in race space', '[RACE] START COUNTDOWN',
        *(f'[RACE] Waypoint reached {target} / 1' for target in (0, 1, 2, 0)), '[Race] Player Crossed FinishLine',
        "[RACE] restorePlayerAndExit: re-entering world fresh for 'Offline'", *WORLD[1:],
        '[RACE] WorldMode re-entered via fresh EnterOfflineWorld']
FULL = WORLD + RACE


def sha(data):
    return hashlib.sha256(data).hexdigest()


def encoded(row):
    return json.dumps(row).encode()


def fixture(count=3):
    """Agreeing trials, one minute apart. Log text is made up from the parser's own markers."""
    root = Path(gate.__file__).resolve().parents[1]
    values = gate.expected_profile(root / gate.DEV, root / 'runs/offline' / SPACE, SPACE,
                                   {source: source.encode() for source in gate.COPIES.values()})
    files = {**{file: sha(data) for file, data in values.items()}, 'player.dat': gate.INITIAL[1]}
    audit = {'schema': 1, 'revision': gate.REV, 'dev_tree': gate.TREE, 'status': 'static_match',
             'launch_clearance': False, 'network_observation': 'not_run', 'profiles': {
                 SPACE: {'status': 'static_match', 'save': 'pinned_synthetic_initial', 'profile_files': 6}}}
    trials = {}
    for i in range(count):
        head = {'schema': 1, 'run': RUN, 'trial': f't{i + 1}'}
        base, pid = (1000 + 60 * i) * SECOND, 500 + i
        start, end = base + 10 * SECOND, base + 40 * SECOND
        events = [
            {'event': 'begin', 'time_ns': base + 2 * SECOND, **head, 'observer': {'name': 'observer', 'pid': 90},
             'policy': replay.POLICY},
            {'event': 'canary', 'time_ns': base + 3 * SECOND, 'result': 'denied'},
            {'event': 'target', 'time_ns': start + 1, 'pid': pid, 'started_ns': start},
            {'event': 'attempt', 'time_ns': start + SECOND, 'call': 'sendto', 'result': 'denied'},
            {'event': 'attempt', 'time_ns': start + 2 * SECOND, 'call': 'bind', 'result': 'denied'},
            {'event': 'exit', 'time_ns': end + 1, 'pid': pid, 'ended_ns': end},
            {'event': 'canary', 'time_ns': end + SECOND, 'result': 'denied'},
            {'event': 'end', 'time_ns': end + 2 * SECOND, 'attempts': 2, 'dropped': 0}]
        trials[head['trial']] = {
            'profile': {**head, 'space': SPACE, 'staged_ns': base, 'files': dict(files), 'audit': copy.deepcopy(audit)},
            'session': {**head, 'recorder': {'name': 'harness', 'pid': 80}, 'pid': pid, 'started_ns': start,
                        'ended_ns': end, 'image_sha256': replay.EXE,
                        'log': {'born_ns': start + SECOND, 'modified_ns': end}},
            'denial': [{'seq': seq, **row} for seq, row in enumerate(events)],
            'log': FULL.copy()}
    plan = {'schema': 1, 'kind': 'synthetic', 'run': RUN, 'created_ns': 999 * SECOND,
            'trials': [{'id': key, 'space': SPACE, 'goal': 'returned'} for key in trials]}
    return plan, trials


def without_target_attempts(trial):
    rows = trial['denial']
    rows[:] = [row for row in rows if row['event'] != 'attempt']
    rows[-1]['attempts'] = 0
    for seq, row in enumerate(rows):
        row['seq'] = seq


def seal(trials):
    """Files as written by consistent recorders."""
    out = {}
    for key, row in trials.items():
        log = ('\n'.join(row['log']) + row.get('ending', '\n')).encode()
        profile = encoded(row['profile'])
        session = {**row['session'], 'profile_sha256': sha(profile),
                   'log': {**row['session']['log'], 'size': len(log), 'sha256': sha(log)}}
        out[key] = {'profile.json': profile, 'session.json': encoded(session), 'python.log': log,
                    'denial.jsonl': b''.join(encoded(event) + b'\n' for event in row['denial'])}
    return out


class Replay(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.base = Path(temporary.name).resolve()
        self.count = 0

    def write(self, plan, files):
        self.count += 1
        root = self.base / str(self.count)
        root.mkdir()
        (root / 'plan.json').write_bytes(plan if isinstance(plan, bytes) else encoded(plan))
        for trial, rows in files.items():
            (root / trial).mkdir()
            for file, data in rows.items():
                (root / trial / file).write_bytes(data)
        return root

    def judge(self, edit=None, after=None, count=3, *, require_zero_attempts=False):
        """`edit` changes what happened; `after` changes the stored files behind the recorders' backs."""
        plan, trials = fixture(count)
        if edit:
            edit(plan, trials)
        files = seal(trials)
        if after:
            after(files)
        return replay.replay(self.write(plan, files), TOOLS, require_zero_attempts=require_zero_attempts)

    def expect(self, kind, code, edit=None, after=None, trial='t2', role=None):
        result = self.judge(edit, after)
        row = next(row for row in result['trials'] if row['trial'] == trial)
        found = [(item['class'], item['code']) for item in row['findings'] if role in (None, item['role'])]
        self.assertIn((kind, code), found)
        self.assertEqual(row['class'], kind, row['findings'])
        self.assertNotEqual(result['status'], 'consistent')
        return result

    def test_agreeing_trials_are_consistent_but_never_clear_a_launch(self):
        result = self.judge()
        self.assertEqual((result['status'], result['classes']), ('consistent', {'consistent': 3}))
        self.assertIs(result['launch_clearance'], False)
        self.assertEqual(result['trials'][0]['denied_attempts'], {'sendto': 1, 'bind': 1})
        self.assertEqual(result['denied_attempts'], 6)

    def test_zero_attempts_applies_to_every_trial_not_the_observer_canaries(self):
        def mixed(_, trials):
            without_target_attempts(trials['t1'])
            without_target_attempts(trials['t3'])

        self.assertEqual(self.judge(mixed)['status'], 'consistent')
        result = self.judge(mixed, require_zero_attempts=True)
        self.assertEqual(result['network_requirement'], 'zero_recorded_target_attempts')
        self.assertEqual((result['status'], result['classes']), ('failed', {'consistent': 2, 'failed': 1}))
        self.assertEqual(result['trials'][1]['findings'], [
            {'class': 'failed', 'role': 'denial', 'code': 'target_attempts_recorded', 'count': 2}])
        self.assertEqual(result['trials'][1]['denied_attempts'], {'sendto': 1, 'bind': 1})

    def test_zero_denied_count_is_not_evidence_of_no_attempts(self):
        def all_allowed(_, trials):
            for row in trials['t1']['denial']:
                if row['event'] == 'attempt':
                    row['result'] = 'allowed'

        result = self.judge(all_allowed, count=1, require_zero_attempts=True)
        self.assertEqual((result['status'], result['denied_attempts']), ('conflicting', 0))
        self.assertIn('network_allowed', [f['code'] for f in result['trials'][0]['findings']])

    def test_zero_attempts_still_requires_complete_independent_agreement(self):
        def check(change, status, code, *, after=None):
            def edit(plan, trials):
                trial = trials['t1']
                without_target_attempts(trial)
                if change:
                    change(trial)
            result = self.judge(edit, after, count=1, require_zero_attempts=True)
            self.assertEqual((result['status'], result['denied_attempts']), (status, 0), code)
            self.assertIn(code, [f['code'] for f in result['trials'][0]['findings']])

        for index, code in ((1, 'no_canary_before_start'), (-2, 'no_canary_after_exit')):
            check(lambda t: t['denial'].pop(index), 'missing', code)
        check(lambda t: t['denial'][-1].update(attempts=1), 'missing', 'attempt_count_mismatch')
        check(lambda t: t['denial'][-1].update(dropped=1), 'missing', 'events_dropped')
        check(lambda t: t['denial'][0].update(observer=t['session']['recorder']),
              'conflicting', 'observer_not_independent')
        check(lambda t: t['denial'][0].update(run='f' * 32), 'stale', 'other_run')
        check(None, 'missing', 'no_file', after=lambda files: files['t1'].pop('denial.jsonl'))
        check(None, 'invalid', 'unsupported_shape', after=lambda files: files['t1'].update({'denial.jsonl': b'{}\n'}))
        check(None, 'missing', 'no_file', after=lambda files: files['t1'].pop('python.log'))

    def test_only_synthetic_well_formed_plans_are_read(self):
        def real(plan, _):
            plan['kind'] = 'recorded'

        def twice(plan, _):
            plan['trials'].append(plan['trials'][0])

        def outside(plan, _):
            plan['trials'][0]['id'] = '../t1'

        for edit in (real, twice, outside):
            self.assertEqual(self.judge(edit)['status'], 'invalid', edit.__name__)
        for data in (b'', b'{"schema":1,"schema":1}', b'[' * 100_000, b'NaN', b'\xff'):
            self.assertEqual(replay.replay(self.write(data, {}), TOOLS)['status'], 'invalid', data[:30])

    def test_missing_evidence(self):
        for file in replay.ROLES.values():
            self.expect('missing', 'no_file', after=lambda files, file=file: files['t2'].pop(file))
            self.expect('missing', 'empty', after=lambda files, file=file: files['t2'].update({file: b''}))
        self.expect('missing', 'no_trial_directory', after=lambda files: files.pop('t2'))

        def log(change):
            return lambda _, trials: change(trials['t2']['log'])

        for i in range(len(FULL)):
            result = self.expect('missing', 'waypoints_incomplete_or_out_of_order' if 'Waypoint' in FULL[i] else
                               'milestone_missing', log(lambda lines, i=i: lines.pop(i)))
            self.assertEqual(result['classes'], {'consistent': 2, 'missing': 1}, FULL[i])
        self.expect('missing', 'overwritten', log(lambda lines: lines.insert(3, '\0' * 9 + 'text')))

        # A complete first race must not hide a step absent from the second one, or make it look reordered.
        for i in range(len(RACE) - 1):
            if 'Waypoint' not in RACE[i]:
                self.expect('missing', 'milestone_missing',
                            log(lambda lines, i=i: lines.extend(RACE[:i] + RACE[i + 1:])))

        def goal(plan, value, trials, lines):
            plan['trials'][1]['goal'] = value
            trials['t2']['log'] = lines
        self.expect('missing', 'goal_not_reached', lambda plan, trials: goal(plan, 'movement', trials, WORLD))
        # A gap after the goal is still a gap, and still one of absence rather than order.
        self.expect('missing', 'milestone_missing',
                    lambda plan, trials: goal(plan, 'world', trials, [row for row in FULL if 'COUNTDOWN' not in row]))
        self.expect('missing', 'cut_last_line', lambda _, trials: trials['t2'].update(ending='\npartial'), role='log')
        self.expect('missing', 'file_not_listed', lambda _, trials: trials['t2']['profile']['files'].pop('paths.xml'))

        def cut(files):
            files['t2']['denial.jsonl'] = files['t2']['denial.jsonl'][:-1]
        self.expect('missing', 'cut_last_line', after=cut)

    def test_denial_record_must_cover_the_whole_session(self):
        def denial(change):
            def edit(_, trials):
                rows = trials['t2']['denial']
                change(rows)
                for seq, row in enumerate(rows):
                    row['seq'] = seq
            return edit

        for i, code in ((0, 'no_begin'), (1, 'no_canary_before_start'), (2, 'no_target'), (3, 'attempt_count_mismatch'),
                        (5, 'no_exit'), (6, 'no_canary_after_exit'), (7, 'no_end')):
            self.expect('missing', code, denial(lambda rows, i=i: rows.pop(i)))
        self.expect('missing', 'events_dropped', denial(lambda rows: rows[7].update(dropped=1)))
        self.expect('missing', 'sequence_gap', lambda _, trials: trials['t2']['denial'].pop(3))

        def late(rows):
            for i in (0, 1):
                rows[i]['time_ns'] = rows[2]['started_ns']
        self.expect('missing', 'not_armed_before_start', denial(late))
        self.expect('missing', 'no_canary_before_start',
                    denial(lambda rows: rows[1].update(time_ns=rows[2]['started_ns'])))

    def test_stale_evidence(self):
        def copy_file(file):
            return lambda files: files['t2'].update({file: files['t1'][file]})

        for role in ('profile', 'session', 'denial'):
            self.expect('stale', 'earlier_trial', after=copy_file(replay.ROLES[role]), role=role)

        def distinct(_, trials):
            for i, row in enumerate(trials.values()):
                row['log'].insert(0, f'note {i}')
        self.expect('stale', 'earlier_trial', distinct, copy_file('python.log'), role='log')

        def other_run(_, trials):
            trials['t2']['denial'][0]['run'] = 'f' * 32
        self.expect('stale', 'other_run', other_run)

        def relabelled(_, trials):  # one session presented as two trials
            for role in ('profile', 'session'):
                trials['t2'][role] = {**copy.deepcopy(trials['t1'][role]), 'trial': 't2'}
            trials['t2']['denial'] = copy.deepcopy(trials['t1']['denial'])
            trials['t2']['denial'][0]['trial'] = 't2'
        self.expect('stale', 'process_reused_from_earlier_trial', relabelled)

        def staged(value):
            return lambda _, trials: trials['t2']['profile'].update(staged_ns=value * SECOND)
        self.expect('stale', 'staged_before_plan', staged(998))
        self.expect('stale', 'staged_before_earlier_trial_ended', staged(1030))

        def old_log(_, trials):
            trials['t2']['session']['log']['born_ns'] = trials['t2']['session']['started_ns']
        self.expect('stale', 'created_before_start', old_log)
        self.expect('stale', 'multiple_sessions', lambda _, trials: trials['t2'].update(log=WORLD + FULL))
        self.expect('stale', 'other_revision',
                    lambda _, trials: trials['t2']['profile']['audit'].update(revision='0' * 40))

        def old_denial(_, trials):
            head = {key: trials['t2']['denial'][0][key] for key in ('run', 'trial')}
            trials['t2']['denial'] = copy.deepcopy(trials['t1']['denial'])
            trials['t2']['denial'][0].update(head)
        self.expect('stale', 'ended_before_session', old_denial)

    def test_reordered_evidence(self):
        plain = [i for i in range(len(FULL) - 1) if FULL[i] != FULL[i + 1]]
        for i in plain:
            def swap(_, trials, i=i):
                log = trials['t2']['log']
                log[i], log[i + 1] = log[i + 1], log[i]
            result = self.judge(swap)
            row = result['trials'][1]
            # Swapping the last waypoint past the finish loses it from the race.
            self.assertIn(row['class'], ('reordered', 'missing') if 'Waypoint' in FULL[i] + FULL[i + 1] else
                          ('reordered',), (FULL[i], row['findings']))
            self.assertEqual(result['trials'][0]['class'], 'consistent')

        def middle(_, trials):
            log = trials['t2']['log']
            log[8], log[9] = log[9], log[8]
        self.expect('reordered', 'waypoints_incomplete_or_out_of_order', middle)

        def events(i, j):
            def edit(_, trials):
                rows = trials['t2']['denial']
                rows[i], rows[j] = rows[j], rows[i]
            return edit
        self.expect('reordered', 'sequence_out_of_order', events(3, 4))

        def renumbered(_, trials):
            events(5, 6)(_, trials)
            for seq, row in enumerate(trials['t2']['denial']):
                row['seq'] = seq
        self.expect('reordered', 'time_goes_back', renumbered)

        def early_exit(_, trials):  # sequence and time agree, but the events cannot happen in this order
            rows = trials['t2']['denial']
            for key in ('seq', 'time_ns'):
                rows[2][key], rows[5][key] = rows[5][key], rows[2][key]
            rows[2], rows[5] = rows[5], rows[2]
        self.expect('reordered', 'events_out_of_order', early_exit)

        def both(_, trials):
            log = trials['t2']['log']
            log[5], log[6] = log[6], log[5]
            log.pop()
        rows = self.expect('reordered', 'milestones_out_of_order', both)['trials'][1]['findings']
        self.assertIn('milestone_missing', [row['code'] for row in rows])

        def staged_late(_, trials):
            trials['t2']['profile']['staged_ns'] = trials['t2']['session']['started_ns']
        self.expect('reordered', 'staged_after_start', staged_late)
        self.expect('reordered', 'later_trial',
                    after=lambda files: files['t2'].update({'denial.jsonl': files['t3']['denial.jsonl']}))

        def plan_order(plan, _):
            plan['trials'][0], plan['trials'][1] = plan['trials'][1], plan['trials'][0]
        self.expect('reordered', 'ran_before_earlier_trial', plan_order, trial='t1')

    def test_conflicting_evidence(self):
        def update(role, **values):
            return lambda _, trials: trials['t2'][role].update(values)

        def event(i, **values):
            return lambda _, trials: trials['t2']['denial'][i].update(values)

        def append(line):
            return lambda _, trials: trials['t2']['log'].append(line)

        def file(key, value):
            return lambda _, trials: trials['t2']['profile']['files'].update({key: value})

        cases = {
            'network_allowed': event(3, result='allowed'),
            'denial_not_effective': event(1, result='allowed'),
            'repeated_sequence': event(4, seq=3),
            'session_mismatch': lambda _, trials: [trials['t2']['denial'][i].update(pid=7) for i in (2, 5)],
            'exit_of_other_process': event(5, pid=7),
            'observed_before_it_happened': event(2, time_ns=1070 * SECOND - 1),
            'attempt_outside_session': event(4, time_ns=1100 * SECOND + 1),
            'child_process_started': lambda _, trials: trials['t2']['denial'].__setitem__(
                4, {'seq': 4, 'event': 'child', 'time_ns': 1072 * SECOND, 'pid': 9}),
            'ends_before_start': update('session', ended_ns=1070 * SECOND),
            'written_outside_session': lambda _, trials: trials['t2']['session']['log'].update(
                modified_ns=1100 * SECOND + 1),
            'attempt_count_mismatch': event(7, attempts=1),
            'observer_not_independent': event(0, observer={'name': 'harness', 'pid': 90}),
            'online_path': append('CTBW RESPONSE: 1 1'),
            'wrong_space': lambda _, trials: trials['t2']['log'].__setitem__(0, f'{skyrace.START}  cave_track'),
            'inconsistent_laps': lambda _, trials: trials['t2']['log'].insert(8, '[RACE] Waypoint reached 0 / 2'),
            'wrong_image': update('session', image_sha256='0' * 64),
            'space_mismatch': update('profile', space='cave_track'),
            'content_mismatch': file('player.dat', '0' * 64),
            'changed_between_trials': file('SHOConfig.xml', '0' * 64),
            'unexpected_file': file('extra.dll', '0' * 64),
            'unknown_trial': update('session', trial='other'),
            'claims_beyond_static_audit': lambda _, trials: trials['t2']['profile']['audit'].update(
                launch_clearance=True),
            'not_verified': lambda _, trials: trials['t2']['profile']['audit'].update(status='blocked'),
            'overlaps_earlier_trial': lambda _, trials: trials['t1']['session'].update(ended_ns=1075 * SECOND),
        }
        for code, edit in cases.items():
            with self.subTest(code):
                self.expect('conflicting', code, edit)

        def tampered(files):
            files['t2']['python.log'] += b'late text\n'
        self.expect('conflicting', 'digest_mismatch', after=tampered)

        def restaged(files):
            files['t2']['profile.json'] += b' '
        self.expect('conflicting', 'profile_digest_mismatch', after=restaged)
        self.expect('conflicting', 'unexpected_entry', after=lambda files: files['t2'].update({'note.txt': b'x'}))

    def test_game_failure_is_not_reported_as_an_evidence_problem(self):
        self.expect('failed', 'game_error',
                    lambda _, trials: trials['t2']['log'].append('Traceback (most recent call last):'))

    def test_unplanned_trial_cannot_be_hidden(self):
        result = self.judge(lambda plan, _: plan['trials'].pop())
        self.assertEqual((result['status'], result['unplanned_entries']), ('conflicting', ['t3']))

    def test_malformed_or_linked_records_block(self):
        for file in ('profile.json', 'session.json', 'denial.jsonl'):
            for data in (b'{}\n', b'[]\n', b'{"event":[]}\n', b'\n', b'\xff\n'):
                self.expect('invalid', 'not_json' if data in (b'\n', b'\xff\n') else 'unsupported_shape',
                            after=lambda files: files['t2'].update({file: data}))
        self.expect('invalid', 'unsupported_shape', lambda _, trials: trials['t2']['session'].update(pid=True))
        self.expect('invalid', 'unsupported_shape', lambda _, trials: trials['t2']['denial'][3].update(result='lost'))
        self.expect('invalid', 'unsupported_shape', lambda _, trials: trials['t2']['session'].update(note='x'))
        self.expect('invalid', 'duplicate_key', after=lambda files: files['t2'].update(
            {'session.json': files['t2']['session.json'].replace(b'{', b'{"schema": 1, ', 1)}))
        self.expect('invalid', 'oversized',
                    after=lambda files: files['t2'].update({'session.json': b' ' * (replay.RECORD_LIMIT + 1)}))
        plan, trials = fixture()
        root = self.write(plan, seal(trials))
        os.link(root / 't2/python.log', self.base / 'second-name')
        self.assertEqual(replay.replay(root, TOOLS)['trials'][1]['findings'][0]['code'], 'redirected_or_wrong_type')
        files = seal(trials)
        del files['t2']
        root = self.write(plan, files)
        (root / 't2').write_bytes(b'not a directory')
        self.assertEqual(replay.replay(root, TOOLS)['trials'][1]['class'], 'invalid')

    def test_report_is_repeatable_and_exit_code_follows_status(self):
        def run(root, *flags):
            out = io.StringIO()
            with mock.patch.object(sys, 'argv', ['evidence_replay.py', str(root), '--tools', str(TOOLS), *flags]), \
                    contextlib.redirect_stdout(out):
                return replay.main(), out.getvalue()

        plan, trials = fixture()
        files = seal(trials)
        backwards = {key: dict(reversed(rows.items())) for key, rows in reversed(files.items())}
        first = run(self.write(plan, files))
        self.assertEqual(first, run(self.write(plan, backwards)))
        self.assertEqual(first[0], 0)
        self.assertNotIn(self.base.name, first[1])
        self.assertEqual(run(self.write(plan, files), '--require-zero-attempts')[0], 1)
        for trial in trials.values():
            without_target_attempts(trial)
        code, output = run(self.write(plan, seal(trials)), '--require-zero-attempts')
        report = json.loads(output)
        self.assertEqual((code, report['status'], report['denied_attempts']), (0, 'consistent', 0))
        self.assertEqual(report['network_observation'], 'supplied_records_only')
        self.assertIs(report['launch_clearance'], False)
        for change, code in ((lambda: files['t2'].update({'python.log': b'x\n'}), 1),
                             (lambda: files.pop('t2'), 2), (lambda: plan.update(kind='recorded'), 3)):
            change()
            self.assertEqual(run(self.write(plan, files))[0], code)


if __name__ == '__main__':
    unittest.main()
