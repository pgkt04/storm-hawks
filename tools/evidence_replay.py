"""Replay a stored bundle of synthetic trials: do profile, game log and network-denial records agree?

Reads files only. Never starts a process, opens a socket or touches the desktop, and never clears a launch.

bundle/plan.json                 run, creation time and the ordered trials that must be present
bundle/<trial>/profile.json      staged profile: file digests plus the profile_gate.py report
bundle/<trial>/session.json      process identity and lifetime, profile digest, log digest and times
bundle/<trial>/denial.jsonl      events from a separate network-denial observer
bundle/<trial>/python.log        raw game log, judged by skyrace.observe

By default, denied target attempts are consistent with the denial policy. With --require-zero-attempts,
exit 0 also requires zero target attempts in every planned trial. The observer's own canaries remain
mandatory and do not count as target attempts. Neither mode establishes what happened on a real system.

Exit: 0 consistent, 1 conflicting or failed, 2 missing, stale or reordered, 3 blocked.
"""

import argparse
from collections import Counter
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import re
import stat
import sys

EXE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
KIND = 'synthetic'  # no recorder for real trials exists, so no other kind can be accepted
POLICY = 'deny_all_including_loopback_and_child_processes'
ROLES = {'profile': 'profile.json', 'session': 'session.json', 'denial': 'denial.jsonl', 'log': 'python.log'}
RECORD_LIMIT = 1 << 20
EXITS = {'invalid': 3, 'conflicting': 1, 'failed': 1, 'stale': 2, 'reordered': 2, 'missing': 2, 'consistent': 0}
SEVERITY = tuple(EXITS)
ONCE = ('begin', 'target', 'exit', 'end')


class Invalid(Exception):
    pass


def load_tool(directory, name):
    path = directory / f'{name}.py'
    spec = importlib.util.spec_from_file_location(name, path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module, hashlib.sha256(path.read_bytes()).hexdigest()


# Record shapes. Every key is required and no other key is allowed.

def integer(value):
    return type(value) is int and 0 <= value < 1 << 63


def matches(pattern):
    compiled = re.compile(pattern)
    return lambda value: isinstance(value, str) and compiled.fullmatch(value) is not None


def among(*values):
    return lambda value: isinstance(value, str) and value in values


def shaped(spec):
    return lambda value: isinstance(value, dict) and value.keys() == spec.keys() and all(
        test(value[key]) for key, test in spec.items())


digest = matches('[0-9a-f]{64}')
run_id = matches('[0-9a-f]{32}')
name = matches('[a-z][a-z0-9_-]{0,63}')
source = shaped({'name': name, 'pid': integer})
record = {'schema': lambda value: type(value) is int and value == 1, 'run': run_id, 'trial': name}

PROFILE = shaped({**record, 'space': name, 'staged_ns': integer, 'audit': lambda value: isinstance(value, dict),
                  'files': lambda value: isinstance(value, dict) and all(map(digest, value.values()))})
SESSION = shaped({**record, 'recorder': source, 'pid': integer, 'started_ns': integer, 'ended_ns': integer,
                  'image_sha256': digest, 'profile_sha256': digest,
                  'log': shaped({'born_ns': integer, 'modified_ns': integer, 'size': integer, 'sha256': digest})})
verdict = among('denied', 'allowed')
EVENTS = {
    event: shaped({'seq': integer, 'event': among(event), 'time_ns': integer, **fields}) for event, fields in {
        'begin': {**record, 'observer': source, 'policy': among(POLICY)},
        'canary': {'result': verdict},  # the observer's own connection, showing that denial is live
        'target': {'pid': integer, 'started_ns': integer},
        'attempt': {'call': matches('[a-z_]{1,32}'), 'result': verdict},
        'child': {'pid': integer},
        'exit': {'pid': integer, 'ended_ns': integer},
        'end': {'attempts': integer, 'dropped': integer},
    }.items()}


def strict_json(data):
    def unique(pairs):
        row = dict(pairs)
        if len(row) != len(pairs):
            raise Invalid('duplicate_key')
        return row

    def constant(_):
        raise Invalid('not_json')

    try:
        return json.loads(data.decode('utf-8'), object_pairs_hook=unique, parse_constant=constant)
    except (ValueError, RecursionError) as error:
        raise Invalid('not_json') from error


def parse(data, shape):
    value = strict_json(data)
    if not shape(value):
        raise Invalid('unsupported_shape')
    return value


def parse_events(data):
    """Returns the events in file order, and whether the last line was cut."""
    lines = data.split(b'\n')
    tail = lines.pop()
    rows = []
    for line in lines:
        row = strict_json(line)
        kind = row.get('event') if isinstance(row, dict) else None
        if not isinstance(kind, str) or kind not in EVENTS or not EVENTS[kind](row):
            raise Invalid('unsupported_shape')
        rows.append(row)
    return rows, bool(tail)


def plain(path, directory=False):
    info = path.lstat()
    kind = stat.S_ISDIR if directory else stat.S_ISREG
    if (not kind(info.st_mode) or getattr(info, 'st_file_attributes', 0) & stat.FILE_ATTRIBUTE_REPARSE_POINT or
            not directory and info.st_nlink != 1):
        raise Invalid('redirected_or_wrong_type')


def read(path, limit):
    plain(path)
    with path.open('rb') as fp:
        data = fp.read(limit + 1)
    if len(data) > limit:
        raise Invalid('oversized')
    return data


class Trial:
    def __init__(self, plan, index):
        self.id, self.space, self.goal = plan['id'], plan['space'], plan['goal']
        self.index = index
        self.findings = []
        self.inputs = {}
        self.records = {}
        self.summary = {}

    def note(self, kind, role, code, **detail):
        self.findings.append({'class': kind, 'role': role, 'code': code, **detail})

    def load(self, root, log_limit):
        folder = root / self.id
        try:
            plain(folder, directory=True)
        except FileNotFoundError:
            self.note('missing', 'trial', 'no_trial_directory')
            return
        except (Invalid, OSError) as error:
            self.note('invalid', 'trial', reason(error))
            return
        for entry in sorted(set(os.listdir(folder)) - set(ROLES.values())):
            self.note('conflicting', 'trial', 'unexpected_entry', name=entry)
        parsers = {'profile': lambda data: parse(data, PROFILE), 'session': lambda data: parse(data, SESSION),
                   'denial': parse_events, 'log': lambda data: data}
        for role, file in ROLES.items():
            try:
                data = read(folder / file, log_limit if role in ('log', 'denial') else RECORD_LIMIT)
                self.inputs[role] = hashlib.sha256(data).hexdigest()
                if data:
                    self.records[role] = parsers[role](data)
                else:
                    self.note('missing', role, 'empty')
            except FileNotFoundError:
                self.note('missing', role, 'no_file')
            except (Invalid, OSError) as error:
                self.note('invalid', role, reason(error))

    def result(self):
        # Findings carry no wall-clock or absolute path, and their order does not depend on check order.
        rows = sorted(self.findings, key=lambda row: (SEVERITY.index(row['class']), json.dumps(row, sort_keys=True)))
        return {'trial': self.id, 'space': self.space, 'goal': self.goal, 'findings': rows,
                'class': rows[0]['class'] if rows else 'consistent', 'inputs': self.inputs, **self.summary}


def reason(error):
    return str(error) if isinstance(error, Invalid) else type(error).__name__


def drop_foreign(trial, plan, order):
    """A record that belongs to another run or trial is reported once and not joined to this one."""
    denial = trial.records.get('denial')
    heads = {'profile': trial.records.get('profile'), 'session': trial.records.get('session'),
             'denial': next((row for row in denial[0] if row['event'] == 'begin'), None) if denial else None}
    for role, head in heads.items():
        if not head or (head['run'], head['trial']) == (plan['run'], trial.id):
            continue
        if head['run'] != plan['run']:
            trial.note('stale', role, 'other_run')
        elif head['trial'] not in order:
            trial.note('conflicting', role, 'unknown_trial')
        else:
            foreign_trial(trial, role, order[head['trial']])
        del trial.records[role]


def foreign_trial(trial, role, index):
    if index < trial.index:
        trial.note('stale', role, 'earlier_trial')
    else:
        trial.note('reordered', role, 'later_trial')


def drop_foreign_log(trial, owners):
    session, actual = trial.records.get('session'), trial.inputs.get('log')
    if 'log' not in trial.records or not session:
        return
    if (actual, len(trial.records['log'])) == (session['log']['sha256'], session['log']['size']):
        return
    if actual in owners and actual != session['log']['sha256']:
        foreign_trial(trial, 'log', owners[actual])
        del trial.records['log']
    else:
        trial.note('conflicting', 'log', 'digest_mismatch')


def check_profile(trial, plan, gate, first):
    row = trial.records.get('profile')
    if not row:
        return
    if row['staged_ns'] < plan['created_ns']:
        trial.note('stale', 'profile', 'staged_before_plan')
    if row['space'] != trial.space:
        trial.note('conflicting', 'profile', 'space_mismatch')
    audit = row['audit']
    if (audit.get('revision'), audit.get('dev_tree')) != (gate.REV, gate.TREE):
        trial.note('stale', 'profile', 'other_revision')
    profiles = audit.get('profiles')
    pristine = {'status': 'static_match', 'save': 'pinned_synthetic_initial', 'profile_files': 6}
    if not (audit.get('schema') == 1 and audit.get('status') == 'static_match' and isinstance(profiles, dict) and
            profiles.get(trial.space) == pristine):
        trial.note('conflicting', 'profile', 'not_verified')
    if audit.get('launch_clearance') is not False or audit.get('network_observation') != 'not_run':
        trial.note('conflicting', 'profile', 'claims_beyond_static_audit')

    # Two profile files and the save have content that follows from the pinned gate alone.
    root = Path(gate.__file__).absolute().parents[1]
    values = gate.expected_profile(root / gate.DEV, root / 'runs/offline' / trial.space, trial.space,
                                   dict.fromkeys(gate.COPIES.values(), b''))
    known = {file: hashlib.sha256(values[file]).hexdigest() for file in ('offline.txt', 'paths.xml')}
    known['player.dat'] = gate.INITIAL[1]
    names, files = values.keys() | known.keys(), row['files']
    for file in sorted(names - files.keys()):
        trial.note('missing', 'profile', 'file_not_listed', name=file)
    for file in sorted(files.keys() - names):
        trial.note('conflicting', 'profile', 'unexpected_file', name=file)
    for file in sorted(files.keys() & names):
        if files[file] != known.get(file, files[file]):
            trial.note('conflicting', 'profile', 'content_mismatch', name=file)
        elif file not in known and first.setdefault(file, files[file]) != files[file]:
            trial.note('conflicting', 'profile', 'changed_between_trials', name=file)


def check_session(trial, seen, past):
    row, profile = trial.records.get('session'), trial.records.get('profile')
    if not row:
        return
    identity = row['pid'], row['started_ns']
    if identity in seen:
        trial.note('stale', 'session', 'process_reused_from_earlier_trial')
        return
    seen.add(identity)
    started, ended, log = row['started_ns'], row['ended_ns'], row['log']
    if row['image_sha256'] != EXE:
        trial.note('conflicting', 'session', 'wrong_image')
    if ended <= started:
        trial.note('conflicting', 'session', 'ends_before_start')
    if profile:
        if row['profile_sha256'] != trial.inputs['profile']:
            trial.note('conflicting', 'session', 'profile_digest_mismatch')
        if profile['staged_ns'] >= started:
            trial.note('reordered', 'profile', 'staged_after_start')
    if log['born_ns'] <= started:
        trial.note('stale', 'log', 'created_before_start')
    if log['modified_ns'] < log['born_ns'] or log['modified_ns'] > ended:
        trial.note('conflicting', 'log', 'written_outside_session')

    # `past` is the latest start and end among earlier planned trials.
    if past and started <= past[0]:
        trial.note('reordered', 'session', 'ran_before_earlier_trial')
    elif past and started < past[1]:
        trial.note('conflicting', 'session', 'overlaps_earlier_trial')
    elif past and profile and profile['staged_ns'] < past[1]:
        trial.note('stale', 'profile', 'staged_before_earlier_trial_ended')
    past[:] = [max(started, *past[:1]), max(ended, *past[1:])] if past else [started, ended]


def check_denial(trial):
    if 'denial' not in trial.records:
        return
    rows, cut = trial.records['denial']
    session = trial.records.get('session')

    def note(kind, code, **detail):
        trial.note(kind, 'denial', code, **detail)

    if cut:
        note('missing', 'cut_last_line')
    numbers = [row['seq'] for row in rows]
    if len(set(numbers)) != len(numbers):
        note('conflicting', 'repeated_sequence')
    if numbers != sorted(numbers):
        note('reordered', 'sequence_out_of_order')
    if numbers and len(set(numbers)) != max(numbers) + 1:
        note('missing', 'sequence_gap')
    rows = sorted(rows, key=lambda row: row['seq'])
    if any(b['time_ns'] < a['time_ns'] for a, b in zip(rows, rows[1:])):
        note('reordered', 'time_goes_back')

    attempts = [row for row in rows if row['event'] == 'attempt']
    trial.summary['denied_attempts'] = dict(Counter(row['call'] for row in attempts if row['result'] == 'denied'))
    for row in rows:
        if row.get('result') == 'allowed':
            note('conflicting', 'network_allowed' if row['event'] == 'attempt' else 'denial_not_effective',
                 seq=row['seq'])

    counts = Counter(row['event'] for row in rows)
    if counts['child']:
        note('conflicting', 'child_process_started')
    for event in ONCE:
        if counts[event] != 1:
            note('conflicting' if counts[event] else 'missing',
                 f'repeated_{event}' if counts[event] else f'no_{event}')
    if any(counts[event] != 1 for event in ONCE):
        return
    at = {row['event']: i for i, row in enumerate(rows) if row['event'] in ONCE}
    begin, target, left, end = (rows[at[event]] for event in ONCE)
    if not 0 == at['begin'] < at['target'] < at['exit'] < at['end'] == len(rows) - 1:
        note('reordered', 'events_out_of_order')
        return
    if end['dropped']:
        note('missing', 'events_dropped')
    if end['attempts'] != len(attempts):
        note('missing' if end['attempts'] > len(attempts) else 'conflicting', 'attempt_count_mismatch')
    if target['pid'] != left['pid']:
        note('conflicting', 'exit_of_other_process')
    started, ended = target['started_ns'], left['ended_ns']
    if target['time_ns'] < started or left['time_ns'] < ended:
        note('conflicting', 'observed_before_it_happened')
    if begin['time_ns'] >= started:
        note('missing', 'not_armed_before_start')
    live = [i for i, row in enumerate(rows) if row['event'] == 'canary' and row['result'] == 'denied']
    if not any(i < at['target'] and rows[i]['time_ns'] < started for i in live):
        note('missing', 'no_canary_before_start')
    if not any(i > at['exit'] for i in live):
        note('missing', 'no_canary_after_exit')
    if any(not started <= row['time_ns'] <= ended for row in attempts):
        note('conflicting', 'attempt_outside_session')

    if not session:
        return
    if (target['pid'], started, ended) != (session['pid'], session['started_ns'], session['ended_ns']):
        if end['time_ns'] < session['started_ns']:
            note('stale', 'ended_before_session')
        else:
            note('conflicting', 'session_mismatch')
    observer, recorder = begin['observer'], session['recorder']
    if observer['name'] == recorder['name'] or observer['pid'] in (recorder['pid'], session['pid']):
        note('conflicting', 'observer_not_independent')


def check_log(trial, skyrace):
    if 'log' not in trial.records:
        return
    lines = trial.records['log'].decode('utf-8', 'replace').split('\n')
    tail = lines.pop()
    seen = skyrace.observe(lines, trial.space, trial.goal, tail=tail)
    trial.summary['log'] = {'status': seen['status'], 'checkpoints': seen['checkpoints']}
    before = len(trial.findings)

    def note(kind, code, **detail):
        trial.note(kind, 'log', code, **detail)

    if tail:
        note('missing', 'cut_last_line')
    kinds = {'multiple_sessions': 'stale', 'online_path': 'conflicting', 'wrong_space': 'conflicting'}
    for row in seen['errors']:
        note(kinds.get(row['code'], 'failed'), row['code'], line=row['line'])
    codes = {}
    for row in seen['gaps']:
        codes.setdefault(row['code'], row['line'])

    goal = 'world' if trial.goal == 'movement' else trial.goal
    if 'out_of_order' in codes or goal not in seen['checkpoints']:
        lacking, ordered = compare_steps(lines, skyrace, skyrace.STEPS.index(goal), 'out_of_order' in codes)
        if lacking:
            note('missing', 'milestone_missing', markers=sorted(lacking.elements()))
        if 'out_of_order' in codes and not ordered:
            note('reordered', 'milestones_out_of_order', line=codes['out_of_order'])
    if 'overwritten' in codes:
        note('missing', 'overwritten', line=codes['overwritten'])
    if 'inconsistent_laps' in codes:
        note('conflicting', 'inconsistent_laps', line=codes['inconsistent_laps'])
    if 'finish_without_laps' in codes:
        line = codes['finish_without_laps']
        note(lap_problem(lines[:line], skyrace), 'waypoints_incomplete_or_out_of_order', line=line)
    if seen['status'] != 'observed' and len(trial.findings) == before:
        note('missing', 'goal_not_reached')


def compare_steps(lines, skyrace, last, gap):
    """Markers absent from the log, and whether those absences alone explain it."""
    chain, solo = skyrace.MILESTONES, skyrace.SOLO
    known = tuple(dict.fromkeys(chain))
    clean = (line.strip('\0 \t\r\n') for line in lines if '\0' not in line)
    markers = [marker for line in clean for marker in known if line.startswith(marker)]
    counts = Counter(markers)
    race_only = [i for i in range(solo, len(chain)) if chain.count(chain[i]) == 1 and counts[chain[i]]]
    if gap and race_only:
        last = max(last, race_only[-1])
    races = max((counts[chain[i]] for i in race_only), default=0)
    expected = chain + chain[solo:] * (races - 2) + chain[solo:last + 1] if races > 1 else chain[:last + 1]
    rest = iter(expected)
    return Counter(expected) - counts, all(marker in rest for marker in markers)


def lap_problem(lines, skyrace):
    targets, laps = Counter(), 0
    for line in reversed(lines):
        line = line.strip('\0 \t\r\n')
        if line.startswith(skyrace.MILESTONES[skyrace.COUNTDOWN]):
            break
        waypoint = skyrace.WAYPOINT.match(line)
        if waypoint:
            targets[int(waypoint[1])] += 1
            laps = max(laps, int(waypoint[2]))
    complete = laps in (1, 2) and not Counter([0, 1, 2] * laps + [0]) - targets
    return 'reordered' if complete else 'missing'


def replay(root, tools, *, require_zero_attempts=False):
    skyrace, parser_sha = load_tool(tools, 'skyrace')
    gate, gate_sha = load_tool(tools, 'profile_gate')
    # Agreement still allows blocked attempts; `denied_attempts` counts them so nobody reads it as no attempts.
    result = {'schema': 1, 'kind': KIND, 'launch_clearance': False, 'network_observation': 'supplied_records_only',
              'proof': 'agreement between supplied synthetic records, not their truth',
              'tools': {'evidence_replay': hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),
                        'skyrace': parser_sha, 'profile_gate': gate_sha}}
    if require_zero_attempts:
        result['network_requirement'] = 'zero_recorded_target_attempts'
    item = shaped({'id': name, 'space': among(*skyrace.SPACES), 'goal': among(*skyrace.STEPS, 'movement')})
    shape = shaped({'schema': record['schema'], 'kind': among(KIND), 'run': run_id, 'created_ns': integer,
                    'trials': lambda value: isinstance(value, list) and 0 < len(value) <= 64 and all(map(item, value))})
    try:
        plain(root, directory=True)
        data = read(root / 'plan.json', RECORD_LIMIT)
        plan = parse(data, shape)
        order = {row['id']: i for i, row in enumerate(plan['trials'])}
        if len(order) != len(plan['trials']):
            raise Invalid('repeated_trial')
        entries = os.listdir(root)
    except (Invalid, OSError) as error:
        return {**result, 'status': 'invalid', 'plan_problem': reason(error)}

    trials = [Trial(row, i) for i, row in enumerate(plan['trials'])]
    owners, first, seen, past = {}, {}, set(), []
    for trial in trials:
        trial.load(root, skyrace.LOG_LIMIT)
        drop_foreign(trial, plan, order)
        if 'session' in trial.records:
            owners.setdefault(trial.records['session']['log']['sha256'], trial.index)
    for trial in trials:
        drop_foreign_log(trial, owners)
        check_profile(trial, plan, gate, first)
        check_session(trial, seen, past)
        check_denial(trial)
        check_log(trial, skyrace)
        if require_zero_attempts and not trial.findings:
            # Only judge an agreed trial. Its observer stream is complete, its footer matches,
            # and allowed attempts have already been ruled out: every target attempt was denied.
            count = sum(trial.summary['denied_attempts'].values())
            if count:
                trial.note('failed', 'denial', 'target_attempts_recorded', count=count)
    rows = [trial.result() for trial in trials]
    # Evidence outside the plan would otherwise let a bad trial go unreported.
    unplanned = sorted(set(entries) - order.keys() - {'plan.json'})
    classes = [row['class'] for row in rows] + ['conflicting'] * bool(unplanned)
    return {**result, 'status': min(classes, key=SEVERITY.index), 'run': plan['run'],
            'plan_sha256': hashlib.sha256(data).hexdigest(), 'classes': dict(Counter(row['class'] for row in rows)),
            'denied_attempts': sum(sum(row.get('denied_attempts', {}).values()) for row in rows),
            'unplanned_entries': unplanned, 'trials': rows}


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('bundle', type=Path)
    parser.add_argument('--tools', type=Path, default=Path(__file__).resolve().parent,
                        help='directory with the trusted skyrace.py and profile_gate.py')
    parser.add_argument('--require-zero-attempts', action='store_true',
                        help='fail even on denied target attempts; observer canaries are still required')
    args = parser.parse_args()
    result = replay(args.bundle.absolute(), args.tools.resolve(), require_zero_attempts=args.require_zero_attempts)
    sys.stdout.write(json.dumps(result, indent=2, sort_keys=True) + '\n')
    return EXITS[result['status']]


if __name__ == '__main__':
    sys.exit(main())
