"""Build and exercise the local compatibility client using only its isolated test pilot."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
import unittest

HERE = Path(__file__).resolve().parent
REPO = HERE.parent
sys.path[:0] = [str(HERE), str(REPO), str(REPO/'tools')]
from build import build, default_cmake  # noqa: E402
from package import leftovers  # noqa: E402
from prepare import APP, BASE, GAME, require  # noqa: E402
from client.bridge import profile  # noqa: E402
import skyrace  # noqa: E402

LAUNCHER = APP.parent/'SkyRace.exe'
PROFILE = APP.parent/'test-profile'
CHECKS = BASE/'checks'
PRIVATE = APP.parent/'profile/player.dat'
CAPTURES = {
    'menu': ('splash', 'paused', 'quit'),
    'ghost': ('leaderboard', 'ghost'),
    'smoke': ('controls', 'turn', 'walk', 'bike', 'deploy', 'flight', 'retract', 'home'),
    'race': ('race', 'result', 'crystal'),
    'cave': ('cave-countdown', 'cave-race', 'tunnel', 'cave-result', 'returned'),
    'reload': (),
    'abandon': ('menu', 'world', 'screenshot', 'mounting', 'debug-render', 'debug-actors', 'debug-race',
                'loading-quit', 'countdown', 'abandoned', 'flight-quit'),
    'features': ('roster', 'creator', 'new-pilot', 'inventory', 'shop', 'community', 'trade',
                 'town-actions', 'wave', 'walking', 'times', 'console', 'kit-saharr', 'kit-walk', 'kit-course',
                 'restored-town'),
    'saved': ('reload-gear', 'kit-drive', 'kit-pickup', 'kit-finish', 'kit-return'),
}


def digest(path):
    return sha256(path.read_bytes()).hexdigest() if path.exists() else None


def stamp(folder, name):
    path = folder/name
    return path.stat().st_mtime_ns if path.exists() else None


def capture(folder, name):
    data = (folder/(name+'.bmp')).read_bytes()
    width, height = struct.unpack_from('<ii', data, 18)
    offset = struct.unpack_from('<I', data, 10)[0]
    require(data[:2] == b'BM' and width > 0 and abs(height) > 0 and
            len(data) == width*abs(height)*4+offset, 'invalid framebuffer capture: '+name)
    require(len(set(data[offset::101])) > 32, 'flat framebuffer: '+name)
    return sha256(data).hexdigest()


def run(mode, captures, folder=PROFILE):
    frames = CAPTURES.get(mode, ())
    files = ['probe.txt'] if mode == 'probe' else ['client.log', 'python.log']
    before = {f: stamp(folder, f) for f in files+[n+'.bmp' for n in frames]}
    completed = subprocess.run([LAUNCHER, '--'+mode], capture_output=True, timeout=190)
    (CHECKS/f'launcher-{mode}.log').write_bytes(completed.stdout+completed.stderr)
    for file in files:
        if stamp(folder, file) != before[file] and (folder/file).is_file():
            (CHECKS/f'{Path(file).stem}-{mode}.log').write_bytes((folder/file).read_bytes())
    require(completed.returncode == 0, f'{mode}: launcher failed; see {folder} and {CHECKS}')
    require(b'zero network capabilities, no loopback exemption, one-process job, children blocked' in completed.stdout,
            'missing isolation receipt')
    for name, old in before.items():
        require(stamp(folder, name) not in (None, old), f'{mode}: missing or stale {name}')
    if mode == 'probe':
        text = (PROFILE/'probe.txt').read_text()
        require(text.startswith('2.5.2 ') and 'source_modules=0 native_callback=6.5' in text and
                'AppContainer=1 capabilities=0 child_processes=disabled job=1' in text and
                'runtime=read-only private_save=writable' in text and 'interpreter=static module_path=empty' in text,
                'Python ABI or confinement probe failed')
        return text
    session = (CHECKS/f'client-{mode}.log').read_text()
    require(session.endswith('Session complete\n') and 'Private AppContainer;' in session, f'{mode}: client not complete')
    captures.update((name, capture(folder, name)) for name in frames)
    print('Passed:', mode, flush=True)
    return session


def check_steps(mode, goal):
    result = skyrace.report(CHECKS/f'python-{mode}.log', 'saharr_test_2', goal)
    (CHECKS/f'observed-{mode}.json').write_text(json.dumps(result, indent=2)+'\n', encoding='ascii')
    observed = result['position_changed'] if goal == 'movement' else goal in result['checkpoints']
    require(not result['gaps'] and observed, f'{mode}: {result}')
    if mode == 'abandon':
        require([r['code'] for r in result['errors']] == ['race_quit']*3 and 'finish' not in result['checkpoints'],
                f'expected three clean forfeits: {result}')
    else:
        require(result['status'] == 'observed' and not result['errors'], f'{mode}: {result}')
    return result['checkpoints']


def pilot():
    record, = profile._characters((PROFILE/'player.dat').read_text(encoding='ascii'))
    return record['offline'].pop('gold'), record


def check_race(track, session, balance, character):
    script = (CHECKS/f'python-{track}.log').read_text()
    require(('[native] mapped cave_track:' in script) == (track == 'cave'), 'incorrect course')
    checkpoints = check_steps(track, 'returned')
    reached = [int(i) for i in re.findall(r'^\[RACE\] Waypoint reached (\d+)', script, re.M)]
    sequence = [value for i, value in enumerate(reached) if not i or reached[i-1] != value]
    laps = 2 if track == 'race' else 1
    require(sequence == [0, 1, 2]*laps+[0], 'missing waypoint crossing')
    finish, = re.findall(r'Finished \(or gave up\): True  Time: ([0-9.]+)  Crystals: (\d+)  Boosts: (\d+)', script)
    seconds, crystals, boosts = float(finish[0]), int(finish[1]), int(finish[2])
    gold, = re.findall(r'^\[add_gold\] [^:]+: (\d+) -> (\d+) \(\+(\d+)\)', script, re.M)
    before, after, credit = map(int, gold)
    require(before == balance and after-before == credit > 0 and f' gold={after} ' in session.splitlines()[-2],
            'reward or starting balance changed')
    require(pilot() == (after, character), 'saved reward, appearance or inventory differs')
    require(script.count('[RACE] Crystal collected!') == crystals and
            script.count('[RACE] Boost collected!') == boosts, 'incorrect collectable count')
    thresholds = (60, 75, 90) if track == 'race' else (45, 60, 75)
    placement = (100, 75, 50, 25)[sum(seconds >= limit for limit in thresholds)]
    require(credit == placement + crystals*10 + boosts*5, 'incorrect placement or pickup payout')
    return dict(checkpoints=checkpoints, laps=laps, target_sequence=sequence, seconds=seconds,
                crystals=crystals, boosts=boosts, before=before, after=after, credited=credit)


def component_tests():
    suite = unittest.defaultTestLoader.discover(str(REPO/'tests/client'))
    for name in ('test_skyrace.py', 'test_input_gate.py', 'test_profile_gate.py'):
        suite.addTests(unittest.TestLoader().discover(str(REPO/'tests'), pattern=name))
    result = unittest.TextTestRunner().run(suite)
    require(result.wasSuccessful() and not result.skipped, 'component checks failed or skipped')
    return result.testsRun


def workshop(frames):
    # This is neither the user's profile nor the cumulative stock time-trial pilot.
    folder = APP.parent/'feature-profile'
    folder.mkdir()  # refuse to claim any pre-existing profile, including a redirected path
    try:
        run('features', frames, folder)
        saved = digest(folder/'player.dat')
        course = digest(folder/'kit-01.map')
        run('saved', frames, folder)
        require(saved and course and saved == digest(folder/'player.dat') and course == digest(folder/'kit-01.map'),
                'playtesting changed a saved pilot or authored course')
        for mode in ('features', 'saved'):
            log = (CHECKS/f'python-{mode}.log').read_text()
            require('Traceback (most recent call last)' not in log and 'REPEATEDTASK DIED' not in log and
                    '[add_gold]' not in log, 'workshop script error or unauthorized prize')
        return dict(pilots=2, pilot_sha256=saved, map_sha256=course, course_completed_without_credit=True)
    finally:
        for mode in ('features', 'saved'):
            for name in CAPTURES[mode]:
                bmp = folder/(name+'.bmp')
                if bmp.is_file():
                    bmp.replace(PROFILE/bmp.name)
        shutil.rmtree(folder)


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--cmake', default=default_cmake())
    cli.add_argument('--refresh', action='store_true', help='regenerate maps, models and textures')
    args = cli.parse_args()
    if not args.cmake or sys.platform != 'win32':
        cli.error('requires Windows, Visual Studio 2022 x86 tools and CMake')
    CHECKS.mkdir(exist_ok=True, parents=True)
    receipt = CHECKS/'play.json'
    receipt.unlink(missing_ok=True)  # a failed run must not leave a passing receipt
    extra = leftovers(APP.parent)
    require(not extra, f'not part of this build, remove by hand from {APP.parent}: {", ".join(extra)}')
    private = digest(PRIVATE)
    checks = dict(python_tests=component_tests(), captures={})
    checks['imports'] = build(args.cmake, args.refresh)
    frames = checks['captures']
    checks['probe'] = run('probe', frames)
    run('menu', frames)
    checks['menu'] = check_steps('menu', 'offline')
    balance, character = pilot()
    smoke = run('smoke', frames)
    checks['movement'] = check_steps('smoke', 'movement')
    for vehicle in ('avatar', 'bike', 'plane'):
        require(f'world saharr_test_2 {vehicle} ' in smoke, 'missing '+vehicle)
    for track in ('race', 'cave'):
        checks[track] = check_race(track, run(track, frames), balance, character)
        balance = checks[track]['after']
        print(track, checks[track], flush=True)
    save = digest(PROFILE/'player.dat')
    reload = run('reload', frames)
    checks['reload'] = check_steps('reload', 'world')
    require(f' gold={balance} ' in reload.splitlines()[-2] and save == digest(PROFILE/'player.dat'),
            'balance changed across cold launch')
    session = run('abandon', frames)
    checks['abandoned'] = check_steps('abandon', 'returned')
    script = (CHECKS/'python-abandon.log').read_text()
    require(script.count('[RACE] WorldMode re-entered via fresh EnterOfflineWorld') == 3 and
            session.count('GAVE UP No gold awarded') == 3 and 'Captured screenshot.bmp' in session and
            '[add_gold]' not in script and '[Race] Player Crossed FinishLine' not in script and
            save == digest(PROFILE/'player.dat'), 'forfeit wrote a reward, lost the pilot or failed to return')
    records = [PROFILE/f'{name}.times' for name in ('saharr', 'cave')]
    bests = [digest(path) for path in records]
    require(all(bests), 'race did not save both recorded paths')
    run('ghost', frames)
    require(bests == [digest(path) for path in records] and save == digest(PROFILE/'player.dat'),
            'abandoning a ghost challenge changed the personal best or the pilot')
    checks['recorded_rivals'] = True
    checks['workshop'] = workshop(frames)
    require(digest(PRIVATE) == private, 'test session touched the real pilot')
    require(len(set(frames.values())) == len(frames), 'duplicate capture')
    loaded = {name for mode in CAPTURES
              for name in re.findall(r'^\[module\] (\S+)', (CHECKS/f'python-{mode}.log').read_text(), re.M) if name in GAME}
    require(loaded == set(GAME), f'unobserved script imports: {set(GAME)-loaded}')
    checks.update(game_modules=sorted(loaded), user_save_untouched=True, network_observation='not_measured',
                  inventory_preserved=True, forfeits=['loading', 'countdown', 'flight'],
                  binaries={p.name: digest(p) for p in [LAUNCHER, *APP.glob('*.exe')]})
    receipt.write_text(json.dumps(checks, sort_keys=True, indent=2)+'\n', encoding='ascii')
    print('Passed isolated client scenarios:', len(frames), 'frames. Receipt:', receipt)


if __name__ == '__main__':
    main()
