"""Exercise only the new AppContainer client, in its separate test profile."""
from hashlib import sha256
import json
from pathlib import Path
import re
import struct
import subprocess
import sys
import time

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), str(HERE.parent/'tools')]
from prepare import APP, BASE, DLLS, GAME, pinned, require  # noqa: E402
import skyrace  # noqa: E402

LAUNCHER = APP.parent/'SkyRace.exe'
PROFILE = APP.parent/'test-profile'
CHECKS = BASE/'checks'
PRIVATE = APP.parent/'profile/player.dat'


def digest(path):
    return sha256(path.read_bytes()).hexdigest() if path.exists() else None


def run(mode):
    start = time.time_ns()
    completed = subprocess.run([LAUNCHER, '--'+mode], capture_output=True, timeout=190)
    (CHECKS/f'launcher-{mode}.log').write_bytes(completed.stdout+completed.stderr)
    if completed.returncode:
        raise RuntimeError(f'{mode}: see {PROFILE} and {CHECKS}/launcher-{mode}.log')
    require(b'zero network capabilities, no loopback exemption, one-process job, children blocked' in completed.stdout,
            'missing isolation receipt')
    if mode == 'probe':
        text = (PROFILE/'probe.txt').read_text()
        require(text.startswith('2.5.2 ') and 'source_modules=0 native_callback=6.5' in text, 'Python ABI probe failed')
        return text
    for name in ('client', 'python'):
        path = PROFILE/(name+'.log')
        require(path.stat().st_mtime_ns >= start-1_000_000_000, 'stale log')
        (CHECKS/f'{name}-{mode}.log').write_bytes(path.read_bytes())
    session = (CHECKS/f'client-{mode}.log').read_text()
    require('Session complete' in session and 'Private AppContainer;' in session, f'{mode}: client not complete')
    return session


def check_steps(mode, goal):
    result = skyrace.report(CHECKS/f'python-{mode}.log', 'saharr_test_2', goal)
    if mode == 'abandon':
        require([r['code'] for r in result['errors']] == ['race_quit'] and 'finish' not in result['checkpoints'],
                'a forfeit must not be reported as a finish')
    else:
        require(result['status'] == 'observed' and not result['errors'] and not result['gaps'], f'{mode}: {result}')
    (CHECKS/f'observed-{mode}.json').write_text(json.dumps(result, indent=2)+'\n', encoding='ascii')
    return result['checkpoints']


def check_race(track, session):
    script = (CHECKS/f'python-{track}.log').read_text()
    require(('[native] mapped cave_track:' in script) == (track == 'cave'), 'incorrect course')
    checkpoints = check_steps(track, 'returned')
    reached = [int(i) for i in re.findall(r'^\[RACE\] Waypoint reached (\d+)', script, re.M)]
    sequence = [value for i, value in enumerate(reached) if not i or reached[i-1] != value]
    laps = 2 if track == 'race' else 1
    require(sequence == [0, 1, 2]*laps+[0], 'missing waypoint crossing')
    finish, = re.findall(r'Finished \(or gave up\): True  Time: ([0-9.]+)  Crystals: (\d+)  Boosts: (\d+)', script)
    gold, = re.findall(r'^\[add_gold\] [^:]+: (\d+) -> (\d+) \(\+(\d+)\)', script, re.M)
    before, after, credit = map(int, gold)
    require(after-before == credit > 0 and f' gold={after} ' in session.splitlines()[-2], 'reward not persisted')
    require(script.count('[RACE] Crystal collected!') == int(finish[1]) and
            script.count('[RACE] Boost collected!') == int(finish[2]), 'incorrect collectable count')
    return dict(checkpoints=checkpoints, laps=laps, target_sequence=sequence, seconds=float(finish[0]),
                crystals=int(finish[1]), boosts=int(finish[2]), before=before, after=after, credited=credit)


def capture(name):
    path = PROFILE/(name+'.bmp')
    data = path.read_bytes()
    width, height = struct.unpack_from('<ii', data, 18)
    offset = struct.unpack_from('<I', data, 10)[0]
    require(data[:2] == b'BM' and width > 0 and abs(height) > 0 and
            len(data) == width*abs(height)*4+offset, 'invalid framebuffer capture')
    require(len(set(data[offset::101])) > 32, 'flat framebuffer')
    return sha256(data).hexdigest()


def main():
    CHECKS.mkdir(exist_ok=True, parents=True)
    for dll, expected in DLLS.items():
        pinned(APP/dll, expected)
    private = digest(PRIVATE)
    checks = dict(probe=run('probe'))
    smoke = run('smoke')
    checks['movement'] = check_steps('smoke', 'movement')
    for vehicle in ('avatar', 'bike', 'plane'):
        require(f'world saharr_test_2 {vehicle} ' in smoke, 'missing '+vehicle)
    for track in ('race', 'cave'):
        checks[track] = check_race(track, run(track))
        print(track, checks[track], flush=True)
    require(checks['race']['after'] == checks['cave']['before'], 'first reward lost on restart')
    save = digest(PROFILE/'player.dat')
    reload = run('reload')
    checks['reload'] = check_steps('reload', 'world')
    require(f" gold={checks['cave']['after']} " in reload.splitlines()[-2] and save == digest(PROFILE/'player.dat'),
            'balance changed across cold launch')
    require('GAVE UP' in run('abandon'), 'forfeit not observed')
    checks['abandoned'] = check_steps('abandon', 'returned')
    require(digest(PRIVATE) == private, 'test session touched the real pilot')
    checks['captures'] = {name: capture(name) for name in ('menu', 'controls', 'turn', 'walk', 'bike', 'flight',
                          'countdown', 'race', 'result', 'cave-race', 'tunnel', 'cave-result', 'returned', 'abandoned')}
    require(len(set(checks['captures'].values())) == len(checks['captures']), 'duplicate capture')
    loaded = {name for file in CHECKS.glob('python-*.log')
              for name in re.findall(r'^\[module\] (\S+)', file.read_text(), re.M) if name in GAME}
    require(loaded == set(GAME), f'unobserved script imports: {set(GAME)-loaded}')
    checks.update(game_modules=sorted(loaded), user_save_untouched=True, network_observation='not_measured',
                  binaries={p.name: digest(p) for p in [LAUNCHER, *APP.glob('*.exe'), *APP.glob('*.dll')]})
    (CHECKS/'play.json').write_text(json.dumps(checks, sort_keys=True, indent=2)+'\n', encoding='ascii')
    print('Confirmed isolated Python, world, movement, flight, both races, reload, and forfeit.')


if __name__ == '__main__':
    main()
