"""Offline reference harness. Never launches the original game or imports game modules."""

import argparse
import ast
import hashlib
import json
import os
import re
import subprocess
import sys
import tempfile
import time
from pathlib import Path
from xml.etree import ElementTree

ROOT = Path(__file__).resolve().parents[1]
DEV = ROOT / 'Storm Hawks Sky Race/dev'
TREE = '82be3a1d98e918ceb5a532cf98c201507d50f5ac'
SPACES = ('saharr_test_2', 'cave_track')
KEYS = {'enter': 13, 'escape': 27, **{key: ord(key.upper()) for key in 'wasdbeqit'}}
STEPS = ('offline', 'spawn', 'control', 'world', 'solo', 'race_avatar', 'finish', 'returning', 'returned')
MARKERS = (
    '[EnterOfflineWorld] creating entity, entityType=',
    '[EnterOfflineWorld] controlEntity granted, seeding properties...',
    '[EnterOfflineWorld] enterWorld() completed OK',
    '[RACE] beginSolo startspace:',
    '[RACE] Avatar.enterWorld() called in race space',
    '[Race] Player Crossed FinishLine',
    '[RACE] restorePlayerAndExit: re-entering world fresh for ',
    '[EnterOfflineWorld] enterWorld() completed OK',
)
FAILURE = re.compile(r'Traceback \(most recent call last\)|enterWorld\(\) RAISED|\[RACE\] Player Quit|'
                     r'\[(?:RACE|EnterOfflineWorld)\].*(?:failed|could not|cannot re-enter)|'
                     r'Problem finding chosen space|Error setting up start position', re.I)
ONLINE = re.compile(r'ServerConnection::logOnBegin|ConnectionControl::connect|REQUEST TIME TRIAL \(online path\)|'
                    r'ResUpdateHandler::(?:download|install)|BigWorld\.connect\(')


def require(condition, message):
    if not condition:
        raise ValueError(message)


def pinned_files():
    env = dict(os.environ, GIT_NO_LAZY_FETCH='1', GIT_NO_REPLACE_OBJECTS='1', GIT_TERMINAL_PROMPT='0')
    result = subprocess.run(['git', '--no-optional-locks', 'ls-tree', '-rz', TREE], cwd=ROOT,
                            env=env, capture_output=True, timeout=10, check=True)
    entries = {}
    for item in result.stdout.split(b'\0'):
        if item:
            header, path = item.split(b'\t', 1)
            entries[path.decode()] = header.split()[2].decode()
    return entries


def read_pinned(rel, entries):
    file = DEV / rel
    require(file.resolve().is_relative_to(DEV.resolve()) and not file.is_symlink(), f'unsafe input: {rel}')
    require(file.stat().st_size <= 16 << 20, f'oversized input: {rel}')
    data = file.read_bytes()
    digest = hashlib.sha1(b'blob ' + str(len(data)).encode() + b'\0' + data).hexdigest()
    if digest != entries[rel] and rel.endswith(('.xml', '.bsd', '.bpf', '.dat')):
        data = data.replace(b'\r\n', b'\n')
        digest = hashlib.sha1(b'blob ' + str(len(data)).encode() + b'\0' + data).hexdigest()
    require(digest == entries[rel], f'changed input: {rel}')
    return data


def inspect(entries, space):
    scripts = [p for p in entries if p.startswith('res/entities/') and p.endswith('.pyc')]
    require(len(scripts) == 106, 'unexpected script set')
    for name in scripts:
        require(read_pinned(name, entries).startswith(b'\xb3\xf2\r\n'), f'not a Python 2.5 module: {name}')
    for name in entries:
        if name.startswith('game/'):
            read_pinned(name, entries)
    read_pinned(f'res/spaces/{space}/space.settings', entries)
    return {'tree': TREE, 'space': space, 'game_modules': len(scripts), 'proof': 'pinned inputs only',
            'launch_clearance': False, 'network_observation': 'not_run'}


def profile_inputs(entries, space, work):
    raw = read_pinned('res/player.dat', entries).splitlines()[0]
    seed = ast.literal_eval(raw.decode('ascii'))
    seed['name'] = seed['data']['name'] = 'Offline'
    paths = ElementTree.Element('root')
    nodes = ElementTree.SubElement(paths, 'Paths')
    for directory in ('res', 'big_res_packed'):
        node = ElementTree.SubElement(nodes, 'Path')
        node.text = Path(os.path.relpath(DEV / directory, work)).as_posix()
    inputs = {'offline.txt': space.encode('ascii'), 'paths.xml': ElementTree.tostring(paths),
              'player.dat': (repr(seed) + '\n').encode('ascii'),
              'SHOConfig.xml': read_pinned('res/SHODefaultConfig.xml', entries)}
    for rel in ('gui/common.bsd', 'entities/client/particles.bpf'):
        data = read_pinned('res/' + rel, entries)
        require(type(ast.literal_eval(data.decode('ascii').strip())) is dict, 'non-literal ' + rel)
        inputs[rel] = data
    return inputs


def prepare(work, inputs):
    work.parent.mkdir(parents=True, exist_ok=True)
    if not work.exists():
        with tempfile.TemporaryDirectory(dir=work.parent) as base:
            staged = Path(base) / 'profile'
            for rel, data in inputs.items():
                dest = staged / rel
                dest.parent.mkdir(parents=True, exist_ok=True)
                dest.write_bytes(data)
            staged.rename(work)
    return validate_profile(work, inputs)


def validate_profile(work, inputs):
    for rel, data in inputs.items():
        file = work / rel
        require(file.is_file() and file.resolve() == file.absolute(), f'missing or redirected profile input: {rel}')
        require(file.stat().st_size <= 1024 * 1024, f'oversized profile input: {rel}')
        actual = file.read_bytes()
        if rel == 'player.dat':
            require(actual.strip(), 'empty player.dat')
            for record in actual.decode('ascii').splitlines():
                try:
                    require(isinstance(ast.literal_eval(record), dict), 'invalid character record')
                except (SyntaxError, ValueError, RecursionError) as error:
                    raise ValueError('non-literal or malformed player.dat; not overwriting') from error
            save = 'initial' if actual == data else 'modified'
        else:
            require(actual == data, f'profile input changed: {rel}; not overwriting')
    return {'profile': str(work), 'save': save}


def observe(lines, space, goal):
    completed = []
    errors = []
    positions = []
    for number, line in enumerate(lines, 1):
        line = line.strip()
        if ONLINE.search(line) or FAILURE.search(line):
            errors.append({'line': number, 'code': 'online_path' if ONLINE.search(line) else 'game_error'})
        if line.startswith('Offline mode requested.'):
            if completed or not re.fullmatch(r'Offline mode requested\. Using space:\s*' + re.escape(space), line):
                errors.append({'line': number, 'code': 'unexpected_session_or_space'})
            else:
                completed.append('offline')
            continue
        if not completed:
            continue
        index = len(completed) - 1
        if index < len(MARKERS) and line.startswith(MARKERS[index]):
            completed.append(STEPS[index + 1])
        if 'world' in completed and 'solo' not in completed:
            pos = re.match(r'\[Emote\] \S+ at position=\((-?\d+\.\d+), (-?\d+\.\d+), (-?\d+\.\d+)\)', line)
            if pos:
                positions.append(tuple(map(float, pos.groups())))
    moved = len(set(positions)) > 1
    found = moved if goal == 'movement' else goal in completed
    return {'goal': goal, 'status': 'fail' if errors else 'observed' if found else 'incomplete',
            'checkpoints': completed, 'errors': errors[:10], 'position_samples': len(positions),
            'position_changed': moved, 'proof': 'log only', 'network_observation': 'not_measured'}


def report(path, space, goal):
    require(path.stat().st_size <= 8 << 20, 'log over 8 MiB')
    with path.open(encoding='utf-8', errors='replace') as fp:
        return observe(fp, space, goal)


def drive(args, work, entries):
    import psutil
    import win32api
    import win32con
    import win32gui
    import win32process
    from PIL import ImageGrab

    try:
        proc = psutil.Process(args.pid)
        require(Path(proc.exe()).resolve() == (DEV / 'game/sho.exe').resolve(), 'wrong process image')
        require(Path(proc.cwd()).resolve() == work.resolve(), 'wrong working directory')
        read_pinned('game/sho.exe', entries)
        validate_profile(work, profile_inputs(entries, args.space, work))
        require(not proc.net_connections(kind='inet') and not proc.children(), 'socket or child process present')
        started = proc.create_time()
    except psutil.Error as error:
        raise ValueError(f'cannot validate target: {error}') from error
    hwnd = win32gui.GetForegroundWindow()
    require(hwnd and win32process.GetWindowThreadProcessId(hwnd)[1] == args.pid, 'target is not foreground')
    require(not win32gui.IsIconic(hwnd), 'target minimized')
    log = work / 'python.log'
    if args.key or args.click:
        require(log.stat().st_mtime >= started and report(log, args.space, 'offline')['status'] == 'observed',
                'current offline log evidence required before input')

    def focus():
        require(proc.is_running() and win32gui.GetForegroundWindow() == hwnd and
                win32process.GetWindowThreadProcessId(hwnd)[1] == args.pid, 'target changed')

    focus()
    _, _, width, height = win32gui.GetClientRect(hwnd)
    result = {'pid': proc.pid, 'size': [width, height], 'proof': 'input dispatched, not gameplay acceptance'}
    if args.key:
        vk = KEYS[args.key]
        lp = (win32api.MapVirtualKey(vk, 0) << 16) | 1
        down, up = (win32con.WM_KEYDOWN, vk, lp), (win32con.WM_KEYUP, vk, lp | 0xc0000000)
    elif args.click:
        x, y = args.click
        require(0 <= x < width and 0 <= y < height, 'click outside client')
        lp = y << 16 | x
        down, up = (win32con.WM_LBUTTONDOWN, 1, lp), (win32con.WM_LBUTTONUP, 0, lp)
        win32gui.PostMessage(hwnd, win32con.WM_MOUSEMOVE, 0, lp)
    else:
        x, y = win32gui.ClientToScreen(hwnd, (0, 0))
        image = ImageGrab.grab((x, y, x + width, y + height), all_screens=True)
        focus()
        dest = work / f'frame-{time.time_ns()}.png'
        image.save(dest)
        return {'pid': proc.pid, 'size': [width, height], 'frame': str(dest), 'proof': 'visible client rectangle'}
    focus()
    win32gui.PostMessage(hwnd, *down)
    try:
        time.sleep(args.ms / 1000)
    finally:
        if proc.is_running() and win32gui.IsWindow(hwnd) and win32process.GetWindowThreadProcessId(hwnd)[1] == args.pid:
            win32gui.PostMessage(hwnd, *up)
    focus()
    return result


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--space', choices=SPACES, default=SPACES[0])
    cmds = cli.add_subparsers(dest='command', required=True)
    cmds.add_parser('check', help='verify pinned scripts, client and map; no execution')
    cmds.add_parser('prepare', help='prepare a local profile, preserving existing saves')
    evidence = cmds.add_parser('report', help='evaluate ordered markers from an existing python.log')
    evidence.add_argument('log', type=Path)
    evidence.add_argument('--expect', choices=STEPS + ('movement',), default='world')
    live = cmds.add_parser('drive', help='capture or direct an already-running foreground window; never launch')
    live.add_argument('--pid', type=int, required=True)
    live.add_argument('--ms', type=int, default=80)
    action = live.add_mutually_exclusive_group(required=True)
    action.add_argument('--key', choices=KEYS)
    action.add_argument('--click', type=int, nargs=2, metavar=('X', 'Y'))
    action.add_argument('--capture', action='store_true')
    args = cli.parse_args()
    work = ROOT / 'runs/offline' / args.space
    if args.command == 'report':
        result = report(args.log, args.space, args.expect)
    else:
        entries = pinned_files()
        require(work.resolve() == work.absolute(), 'profile directory redirected')
        if args.command == 'drive':
            require(1 <= args.ms <= 5000 and args.pid > 0, 'invalid duration or PID')
            result = drive(args, work, entries)
        else:
            result = inspect(entries, args.space)
            if args.command == 'prepare':
                result.update(prepare(work, profile_inputs(entries, args.space, work)))
    print(json.dumps(result))
    return {'fail': 1, 'incomplete': 2}.get(result.get('status'), 0)


if __name__ == '__main__':
    try:
        sys.exit(main())
    except (OSError, ValueError, subprocess.SubprocessError, ImportError) as exc:
        print(json.dumps({'status': 'blocked', 'reason': str(exc)}))
        sys.exit(3)
