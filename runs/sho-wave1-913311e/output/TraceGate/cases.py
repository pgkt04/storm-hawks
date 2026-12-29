"""Compare python.log checkers on synthetic logs rendered from the shipped print formats.

usage: python -I -B cases.py PRINT_FORMATS.json OUT.json NAME=skyrace.py [NAME=skyrace.py ...]
The last checker named is the proposal: exit 1 if any of its verdicts or format checks is wrong.
Nothing from the game is imported or run. Two cases write scratch files with ordinary Python handles to
show what two writers on one path leave behind.
"""
import importlib.util
import json
import re
import sys
import tempfile
from pathlib import Path

SPACE = 'saharr_test_2'
OFFLINE = 1 << 30

# Printed by the shipped scripts on paths the checker does not judge: appearance, UI, shop dialogue, config, exit.
UNJUDGED = (
    '[PATCH]', '[Avatar] refreshEquipment:', 'Const:: ERROR:', "WARNING: component didn't fit:", 'ERROR OPENING COMMON.BSD:',
    'Slider broke:', 'cycle detected:', 'bogus parent:', "can't make:", '[Inventory] click_icon: refreshEquipment()',
    '[Inventory] click_shirt: refreshEquipment()', '[Inventory] updateInventory:', 'NO NAME', 'COULD NOT SAVE CONFIG',
    'COULD NOT READ CONFIG', '[Shop] load slot=', '[Shop] build_stock', '[Shop] failed to deserialize',
    '[Shop] inventory.update()', '[Shop] shop.update()', '[Shop] sell failed:', '[Shop] buy failed:', '[Emote]',
    'ERROR: The graphics card', 'COULD NOT LOG OFF:', '[Vendor][WARN]', 'ERROR BOOST', '[DEBUG]',
    '[EnterOfflineWorld] %s was MISSING')
FAILISH = re.compile(r"fail|error|could not|can't|died|raised|warn|missing|not found|broke|bogus|cycle|no name|not ready|"
                     r'unexpected|cannot', re.I)


def enter(player):
    yield "[EnterOfflineWorld] creating entity, entityType='Avatar' startPosition=(-165, 0, 365)"
    yield f'[EnterOfflineWorld] createEntity returned playerID={player}'
    yield '[EnterOfflineWorld] controlEntity granted, seeding properties...'
    yield '[EnterOfflineWorld] gold already present: 0'
    yield '[EnterOfflineWorld] no equipped item saved -- staying unequipped'
    yield '[EnterOfflineWorld] inventory was MISSING -- seeded default: {}'
    yield '[EnterOfflineWorld] calling enterWorld()...'
    yield 'PLAYERAVATAR ENTERWORLD'
    yield f'AVATAR ENTERWORLD: {player}'
    yield "[PATCH] Loaded appearance data from player.dat: {'eyeColour': 1}"
    yield '[EnterOfflineWorld] enterWorld() completed OK'


def world():
    return ['Creating Config file', f'Offline mode requested. Using space:  {SPACE}', *enter(OFFLINE + 1),
            "[Vendor] spawned at (-165, 0, 365)"]


def race(player=OFFLINE + 9, end=True):
    pots = [f'[RACE] Waypoint reached {t} / 2' for t in (0, 1, 1, 2, 0, 1, 2, 0)]
    return ['[RACE] beginSolo startspace: 3', f'[RACE] world_player_id: {OFFLINE + 1}',
            '[RACE] spawning new Avatar in fresh space: saharr_test_2', '[RACE] mapped geometry for saharr_test_2',
            f'[RACE] new Avatar entity id: {player}', '[RACE] controlEntity TRUE', f'AVATAR ENTERWORLD: {player}',
            '[RACE] Avatar.enterWorld() called in race space', '[RACE] prepare() confirm teleport (1, 2, 3) (0, 0, 0)',
            '[RACE] START COUNTDOWN', *pots, '[RACE] doneRace called on RaceInfo ID: 77',
            '[Race] Player Crossed FinishLine' if end else '[RACE] Player Quit',
            '[RACE] done race, calling showResultsScreen', '[save_character_data] player.dat updated successfully',
            '[DEBUG - RACE] postcleanup (suppose to trigger after window is cleared)',
            "[RACE] restorePlayerAndExit: re-entering world fresh for 'Offline'",
            '[RACE] BigWorld.player(None) OK -- cleared before re-entry', *enter(OFFLINE + 20),
            '[RACE] WorldMode re-entered via fresh EnterOfflineWorld']


def text(lines):
    return ('\r\n'.join(lines) + '\r\n').encode()


def without(lines, start):
    kept = [line for line in lines if not line.startswith(start)]
    assert len(kept) < len(lines), start
    return kept


def two_processes(path):
    """An older process keeps its offset while a second BWPersonality import reopens the path with 'w'."""
    lines = world() + race()
    middle = lines.index('[RACE] beginSolo startspace: 3')
    with open(path, 'wb', buffering=0) as old:
        old.write(text(lines[:middle]))
        with open(path, 'wb', buffering=0) as new:
            new.write(text(world()[:5]))
        old.write(text(lines[middle:]))
    return path.read_bytes()


def native_banner(path):
    """The client's own fopen(python.log, 'a') buffer reaches the file after the script log is complete."""
    with open(path, 'ab') as native:
        native.write(b'\r\n/' + b'-' * 78 + b'\\\r\nBigWorld Release Client (compiled at 00:00:00 Jan 1 2000) starting on now\r\n')
        with open(path, 'wb') as script:
            script.write(text(world()))
    return path.read_bytes()


def cases(scratch):
    full = world() + race()
    swap = list(full)
    a, b = swap.index('[RACE] START COUNTDOWN'), swap.index('[RACE] Avatar.enterWorld() called in race space')
    swap[a], swap[b] = swap[b], swap[a]
    emote = '[Emote] wave at position=({}, 0.00, 365.00) yaw=0.000 pitch=0.000 roll=0.000'
    one, two = emote.format('-165.00'), emote.format('-160.00')
    # name, bytes, goal, right verdict, why
    yield 'complete', text(full), 'returned', 'observed', 'every shipped milestone in order'
    yield 'second_race', text(full + race()), 'returned', 'observed', 'legal repeat'
    yield 'native_banner', native_banner(scratch / 'banner.log'), 'world', 'observed', 'banner is not a session'
    yield 'reordered_race', text(swap), 'returned', 'incomplete', 'countdown before race entry'
    yield 'finish_without_race', text(world() + ['[Race] Player Crossed FinishLine']), 'world', 'incomplete', 'stray milestone'
    yield 'no_countdown', text(without(full, '[RACE] START COUNTDOWN')), 'finish', 'incomplete', 'missing step'
    yield 'no_waypoints', text(without(full, '[RACE] Waypoint')), 'finish', 'incomplete', 'finish without laps'
    yield 'one_lap_short', text([x for i, x in enumerate(full) if i != full.index('[RACE] Waypoint reached 2 / 2')]), \
        'finish', 'incomplete', 'missing waypoint'
    yield 'return_not_reentered', text(full[:-1]), 'returned', 'incomplete', 'EnterOfflineWorld had not returned'
    last = len(full) - 1 - full[::-1].index('[EnterOfflineWorld] controlEntity granted, seeding properties...')
    yield 'return_without_control', text(full[:last] + full[last + 1:]), 'returned', 'incomplete', 'missing step'
    yield 'cut_mid_line', text(world())[:-2] + b'\r\nOffline mode requested. Usi', 'world', 'observed', \
        'partial line is no evidence either way'
    yield 'cut_in_start', b'Offline mode requested. Using space:  saharr', 'offline', 'incomplete', 'buffered tail, not a wrong map'
    yield 'cut_in_milestone', text(world()[:-2]) + b'[EnterOfflineWorld] enterWorld() completed OK', 'world', 'incomplete', \
        'unterminated last line'
    yield 'login_response', text(world() + ['CTBW RESPONSE: 1 1']), 'world', 'fail', 'connection callback'
    yield 'login_restart', text(world() + ['RESTART LOGIN']), 'world', 'fail', 'left offline flow'
    yield 'server_request', text(world() + ["TRANSMIT: createCharacter ({},) {}"]), 'world', 'fail', 'server request'
    yield 'online_trial', text(world() + ['REQUEST TIME TRIAL (online path)']), 'world', 'fail', 'online branch'
    yield 'online_player_id', text([x.replace(str(OFFLINE + 1), '4021') for x in world()]), 'world', 'fail', 'isOnline() is true'
    yield 'online_finish', text(full[:-20] + ['[RACE] Failed to see self offline, cleanedup anyway']), 'finish', 'fail', 'online branch'
    yield 'traceback', text(world() + ['Traceback (most recent call last):']), 'world', 'fail', 'script error'
    yield 'bare_exception', text(world() + ["AttributeError: 'NoneType' object has no attribute 'base'"]), 'world', 'fail', \
        'PyErr_Print without a traceback'
    yield 'task_died', text(world() + ['*** REPEATEDTASK DIED ***']), 'world', 'fail', 'repeating task removed'
    yield 'save_failed', text(full[:-14] + ['[save_character_data] Failed to write player.dat: x'] + full[-14:]), 'returned', \
        'fail', 'gold not kept'
    yield 'quit', text(world() + race(end=False)), 'returned', 'fail', 'forfeit is not a finish'
    yield 'wrong_space', text(world()).replace(SPACE.encode(), b'cave_track'), 'world', 'fail', 'other map'
    yield 'two_sessions', text(full + world()), 'returned', 'fail', 'concatenated runs'
    yield 'split_across_sessions', text(world() + world()[:2] + race()), 'finish', 'fail', 'steps from two runs'
    yield 'second_writer_hole', two_processes(scratch / 'hole.log'), 'finish', 'incomplete', 'second process truncated the file'
    yield 'name_failed', text([x.replace("'Offline'", "'failed'") for x in full]), 'returned', 'observed', 'saved name, not an error'
    yield 'moved', text(world() + [one, two]), 'movement', 'observed', 'two places, one visit'
    yield 'respawn_is_not_movement', text(world() + [one] + race() + [two]), 'movement', 'incomplete', 'positions span a respawn'


def formats(checker, catalogue):
    prints = [' '.join(row['literals']) for row in catalogue['prints'] if row['literals']]
    missing = [m for m in (*checker.MILESTONES, checker.QUIT, *checker.ONLINE)
               if not any(p.startswith(m.strip()) for p in prints) and not m.startswith('ConnectionControl')]
    # %s before the first colon is a property name; elsewhere it is free text.
    unreviewed = [p for p in prints if FAILISH.search(p) and not p.startswith(UNJUDGED) and
                  not checker.problem(p.replace('%s FAILED', 'gold FAILED'))]
    hits = [p for p in prints if checker.problem(p.replace('%s FAILED', 'gold FAILED'))]
    quiet = [p for p in hits if not FAILISH.search(p)]
    return {'prints_with_text': len(prints), 'markers_missing_from_bytecode': missing,
            'failure_text_not_reviewed': unreviewed, 'classified_formats': len(hits), 'classified_without_failure_word': quiet}


def load(path, name):
    spec = importlib.util.spec_from_file_location('checker_' + name, path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def main():
    catalogue = json.loads(Path(sys.argv[1]).read_text('utf-8'))
    checkers = {name: load(path, name) for name, path in (arg.split('=', 1) for arg in sys.argv[3:])}
    rows = []
    with tempfile.TemporaryDirectory() as base:
        log = Path(base) / 'python.log'
        for name, data, goal, right, why in cases(Path(base)):
            log.write_bytes(data)
            row = {'case': name, 'goal': goal, 'right': right, 'why': why}
            for label, checker in checkers.items():
                try:
                    result = checker.report(log, SPACE, goal)
                    row[label] = {'status': result['status'],
                                  'codes': sorted({r['code'] for r in result['errors'] + result.get('gaps', [])})}
                except ValueError as error:  # goal unknown to an older checker
                    row[label] = {'status': 'refused', 'codes': [str(error)]}
            rows.append(row)
    wrong = {label: [row['case'] for row in rows if row[label]['status'] != row['right']] for label in checkers}
    proposal = list(checkers)[-1]
    fmt = formats(checkers[proposal], catalogue)
    Path(sys.argv[2]).write_text(json.dumps({'wrong': wrong, 'formats': fmt, 'cases': rows}, indent=1) + '\n', 'utf-8', newline='\n')
    print(json.dumps({'cases': len(rows), 'wrong': wrong, 'formats': fmt}, indent=1))
    return bool(wrong[proposal] or fmt['markers_missing_from_bytecode'] or fmt['failure_text_not_reviewed'])


if __name__ == '__main__':
    sys.exit(main())
