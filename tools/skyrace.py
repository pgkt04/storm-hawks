"""Offline reference harness. Never launches the original game or imports game modules."""

import argparse
import ast
import hashlib
import json
import os
import re
import sys
import tempfile
import time
from pathlib import Path
from xml.etree import ElementTree

ROOT = Path(__file__).resolve().parents[1]
DEV = ROOT / 'Storm Hawks Sky Race/dev'
TREE = '82be3a1d98e918ceb5a532cf98c201507d50f5ac'
RESOURCE_INDEX = '0058202475625c2ebb5887fc2307f4833f99c1da8f9e55bac93ac1fa8e81ad82'
INITIAL_PILOT = 'b1fee49fad46ac87952048bbd3172df7b28afa28261d6c4032a503a5eaf6179f'
SPACES = ('saharr_test_2', 'cave_track')
KEYS = {'enter': 13, 'escape': 27, **{key: ord(key.upper()) for key in 'wasdbeqit'}}
LOG_LIMIT = 8 << 20
START = 'Offline mode requested. Using space:'
CREATE = '[EnterOfflineWorld] creating entity, entityType='
CONTROL = '[EnterOfflineWorld] controlEntity granted, seeding properties...'
ENTERED = '[EnterOfflineWorld] enterWorld() completed OK'
CHAIN = (
    ('offline', START),
    ('spawn', CREATE),
    ('control', CONTROL),
    ('world', ENTERED),
    ('solo', '[RACE] beginSolo startspace:'),
    ('race_avatar', '[RACE] Avatar.enterWorld() called in race space'),
    ('countdown', '[RACE] START COUNTDOWN'),
    ('finish', '[Race] Player Crossed FinishLine'),
    ('returning', '[RACE] restorePlayerAndExit: re-entering world fresh for '),
    ('return_spawn', CREATE),
    ('return_control', CONTROL),
    ('return_world', ENTERED),
    ('returned', '[RACE] WorldMode re-entered via fresh EnterOfflineWorld'),
)
STEPS = tuple(step for step, _ in CHAIN)
MILESTONES = tuple(marker for _, marker in CHAIN)
SOLO, COUNTDOWN, FINISH = map(STEPS.index, ('solo', 'countdown', 'finish'))
QUIT = '[RACE] Player Quit'
# Python prints on login or server-driven paths. The client's own ServerConnection and ResUpdateHandler
# diagnostics never reach python.log, so a log without these lines is not evidence of no network use.
ONLINE = ('CTBW RESPONSE:', "Client can't connect to the server !!!", 'UNEXPECTED CONNECT PROGRESS VALUE:',
          'RESTART LOGIN', 'TRANSMIT:', 'CREATED AN ACCOUNT FOR:', 'DELETED THE ACCOUNT:', 'ACK RACE PA',
          'PREPARE RACE PA', 'REQUEST TIME TRIAL (online path)', '[RACE] Failed to see self offline')
NATIVE_ONLINE = ('ConnectionControl::connect:', 'ServerConnection::logOnBegin', 'ResUpdateHandler::download',
                 'ResUpdateHandler::install', 'BigWorld.connect(')
# Const.isOnline() treats a player ID below 1 << 30 as server-assigned.
PLAYER_ID = re.compile(r'(?:\[EnterOfflineWorld\] createEntity returned playerID=|\[RACE\] world_player_id: |'
                       r'\[RACE\] new Avatar entity id: )(\d{1,10})$')
# Failure words count only before the first colon; saved names and values can follow it.
FAILURE = re.compile(
    r'Traceback \(most recent call last\):|[\w.]*(?:Error|Exception)(?::|$)|\*\*\* REPEATEDTASK DIED|'
    r'\[(?:RACE|EnterOfflineWorld)\] [^:]*(?i:failed|could not|raised)|'
    r'\[RACE\] (?:_reload_character_data: |restorePlayerAndExit: (?:no character|could not))|'
    r'BWPersonality::EnterOfflineWorld: |Race_Boost\.py::registerRaceItemTrigger: |\[Race_(?:Boost|Crystal)\]\[ERROR\]')
SAVE_FAILURE = re.compile(
    r"\[save_character_data\] (?:Could not|[Ff]ailed|Error|Character ')|"
    r'\[(?:add_gold|save_player_state)\] (?:Error|Player has)|\[(?:OfflineSave|Shop)\] (?:Failed to|WARNING|serialize\()|'
    r'\[Inventory\] click_\w+: failed to (?:persist|serialize|clear)')
WAYPOINT = re.compile(r'\[RACE\] Waypoint reached (\d{1,3}) / (\d{1,3})$')
POSITION = re.compile(r'(?:\[Emote\] \w+ at position=\(|PLAYER POSITION: x=)(-?\d+\.\d\d), (?:y=)?(-?\d+\.\d\d), '
                      r'(?:z=)?(-?\d+\.\d\d)(?!\d)')


def require(condition, message):
    if not condition:
        raise ValueError(message)


def pinned_files():
    # The new repository does not inherit the original Git object database.
    # This index contains the original blob IDs for just the supplied data.
    raw = (ROOT / 'runtime/resources.json').read_bytes()
    require(hashlib.sha256(raw).hexdigest() == RESOURCE_INDEX, 'changed resource index')
    index = json.loads(raw)
    require(index['tree'] == TREE, 'wrong resource tree')
    return index['files']


def initial_pilot():
    path = ROOT / 'runtime/initial.dat'
    require(path.resolve() == path and path.is_file(), 'invalid pilot path')
    data = path.read_bytes()
    require(hashlib.sha256(data).hexdigest() == INITIAL_PILOT, 'changed starter pilot')
    return data


def read_pinned(rel, entries):
    file = DEV / rel
    require(rel in entries and file.resolve() == file and file.is_relative_to(DEV), f'unsafe input: {rel}')
    limit = 32 if file.suffix.lower() in {'.dds', '.fsb'} else 16
    require(file.stat().st_size <= limit << 20, f'oversized input: {rel}')
    data = file.read_bytes()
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
    seed = initial_pilot()
    paths = ElementTree.Element('root')
    nodes = ElementTree.SubElement(paths, 'Paths')
    for directory in ('res', 'big_res_packed'):
        node = ElementTree.SubElement(nodes, 'Path')
        node.text = Path(os.path.relpath(DEV / directory, work)).as_posix()
    inputs = {'offline.txt': space.encode('ascii'), 'paths.xml': ElementTree.tostring(paths),
              'player.dat': seed,
              'SHOConfig.xml': read_pinned('res/SHODefaultConfig.xml', entries)}
    for rel in ('gui/common.bsd', 'entities/client/particles.bpf'):
        data = read_pinned('res/' + rel, entries)
        require(type(ast.literal_eval(data.decode('ascii').strip())) is dict, 'non-literal ' + rel)
        inputs[rel] = data
    return inputs


def prepare(work, inputs):
    work.parent.mkdir(parents=True, exist_ok=True)
    if work.exists():
        check_plugin_directory(work)
    else:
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
        info = file.stat()
        require(info.st_nlink == 1, f'profile input has another link: {rel}')
        require(info.st_size <= 1024 * 1024, f'oversized profile input: {rel}')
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


def check_plugin_directory(work):
    with os.scandir(work) as entries:
        for item in entries:
            require(not item.name.lower().endswith('.dll'), 'unexpected DLL in plugin search directory')


def problem(line):
    if line.startswith(ONLINE) or line.startswith(NATIVE_ONLINE):
        return 'online_path'
    if line.startswith(QUIT):
        return 'race_quit'
    if FAILURE.match(line):
        return 'game_error'
    if SAVE_FAILURE.match(line):
        return 'save_error'


def observe(lines, space, goal, tail=''):
    """Follow one process through CHAIN. `tail` is an unterminated last line, never accepted as a milestone."""
    completed, errors, gaps, sessions = [], [], [], []
    at, laps, samples, moved = -1, 0, 0, False
    targets, stay = [], set()

    def note(rows, code):
        rows.append({'line': number, 'code': code, 'after': sessions[-1]['step'] if sessions else None})

    number = 0
    for number, line in enumerate(lines, 1):
        hole = '\0' in line
        line = line.strip('\0 \t\r\n')
        if hole:  # another writer truncated or overwrote the file
            note(gaps, 'overwritten')
        code = problem(line)
        player = PLAYER_ID.match(line)
        if player and int(player[1]) < 1 << 30:
            code = 'online_path'
        if code:
            note(errors, code)
        if hole:
            continue
        if line.startswith(START):
            if sessions:
                note(errors, 'multiple_sessions')
            if line[len(START):].strip() != space:
                note(errors, 'wrong_space')
            at, samples, moved = 0, 0, False
            completed = ['offline']
            stay.clear()
            sessions.append({'line': number, 'step': 'offline'})
        elif code == 'race_quit' and SOLO <= at <= COUNTDOWN:
            at = FINISH
            sessions[-1]['step'] = 'quit'
        elif line.startswith(MILESTONES):
            again = at == len(CHAIN) - 1 and line.startswith(MILESTONES[SOLO])
            if not again and (at < 0 or at + 1 == len(CHAIN) or not line.startswith(MILESTONES[at + 1])):
                note(gaps, 'out_of_order')
                continue
            at = SOLO if again else at + 1
            if at == SOLO:
                del completed[SOLO:]
                targets.clear()
                laps = 0
            elif at == FINISH and (not laps or targets != [0, 1, 2] * laps + [0]):
                note(gaps, 'finish_without_laps')
            stay.clear()
            sessions[-1]['step'] = STEPS[at]
            if STEPS[at] not in completed:
                completed.append(STEPS[at])
        elif at == COUNTDOWN:
            waypoint = WAYPOINT.match(line)
            if waypoint:
                target, count = map(int, waypoint.groups())
                if count not in (1, 2) or (laps and laps != count):
                    note(gaps, 'inconsistent_laps')
                laps = count
                if targets[-1:] != [target]:
                    targets.append(target)
        elif at >= 0 and STEPS[at] in ('world', 'returned'):
            position = POSITION.match(line)
            if position:
                samples += 1
                stay.add(tuple(map(float, position.groups())))
                moved = moved or len(stay) > 1
    if tail:
        number += 1
        if '\0' in tail:
            note(gaps, 'overwritten')
        code = problem(tail.strip('\0 \t\r'))
        if code:
            note(errors, code)
    found = moved if goal == 'movement' else goal in completed
    return {'goal': goal, 'status': 'fail' if errors else 'observed' if found and not gaps else 'incomplete',
            'checkpoints': completed, 'errors': errors[:10], 'gaps': gaps[:10], 'sessions': sessions[:10],
            'truncated_tail': bool(tail), 'position_samples': samples, 'position_changed': moved,
            'proof': 'log only', 'network_observation': 'not_measured'}


def report(path, space, goal):
    with path.open('rb') as fp:
        data = fp.read(LOG_LIMIT + 1)
    require(len(data) <= LOG_LIMIT, 'log over 8 MiB')
    lines = data.decode('utf-8', 'replace').split('\n')
    return observe(lines, space, goal, tail=lines.pop())


def _log_version(info):
    import stat

    if (not stat.S_ISREG(info.st_mode) or info.st_nlink != 1 or not info.st_ino or
            getattr(info, 'st_file_attributes', 0) & stat.FILE_ATTRIBUTE_REPARSE_POINT):
        raise ValueError('expected a regular, single-link, unredirected session log')
    return (info.st_dev, info.st_ino, getattr(info, 'st_birthtime_ns', None), info.st_mtime_ns, info.st_size)


def _same_input_log(log, version):
    if log.resolve(strict=True) != log or _log_version(log.lstat()) != version:
        raise ValueError('session log changed')


def _session_time(started, birth_ns, modified_ns, now_ns):
    # psutil reports epoch seconds as float. Do not authorize ties in the same millisecond.
    if not (birth_ns is not None and 0 < started < now_ns / 1_000_000_000 and
            int(started * 1000) < birth_ns // 1_000_000 and birth_ns <= modified_ns <= now_ns):
        raise ValueError('need a new session log created after process start')


def _input_snapshot(log, open_paths):
    if not log.is_absolute() or log.name != 'python.log' or log.resolve(strict=True) != log:
        raise ValueError('unexpected session log path')
    if not any(Path(path) == log for path in open_paths):
        raise ValueError('target has no observed open session log')
    info = log.lstat()
    version = _log_version(info)
    if not 0 < info.st_size <= LOG_LIMIT:
        raise ValueError('session log empty or over 8 MiB')
    with log.open('rb', buffering=0) as fp:
        if _log_version(os.fstat(fp.fileno())) != version:
            raise ValueError('session log replaced before read')
        data = fp.read(info.st_size + 1)
        if len(data) != info.st_size or _log_version(os.fstat(fp.fileno())) != version:
            raise ValueError('session log changed during read')
    _same_input_log(log, version)
    if not data.endswith(b'\n') or b'\0' in data:
        raise ValueError('incomplete or binary session log')
    return version, data


def _input_lines(log, started, open_paths):
    import io

    version, data = _input_snapshot(log, open_paths)
    _session_time(started, version[2], version[3], time.time_ns())
    return version, io.TextIOWrapper(io.BytesIO(data), encoding='utf-8')


def _require_input_world(evidence):
    if not (evidence.get('goal') == 'world' and evidence.get('status') == 'observed' and
            evidence.get('errors') == [] and 'world' in evidence.get('checkpoints', ())):
        raise ValueError('completed offline world entry required before input')


def _click_position(x, y, width, height):
    if not (0 <= x < width and 0 <= y < height and x <= 0x7fff and y <= 0x7fff):
        raise ValueError('click outside client or signed message coordinates')
    return y << 16 | x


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
        check_plugin_directory(work)
        validate_profile(work, profile_inputs(entries, args.space, work))
        require(not proc.net_connections(kind='inet') and not proc.children(), 'socket or child process present')
        started = proc.create_time()
    except psutil.Error as error:
        raise ValueError(f'cannot validate target: {error}') from error
    hwnd = win32gui.GetForegroundWindow()
    require(hwnd, 'no foreground window')
    owner = win32process.GetWindowThreadProcessId(hwnd)
    require(owner[0] and owner[1] == args.pid, 'target is not foreground')

    def same_target():
        return (proc.is_running() and win32gui.IsWindow(hwnd) and
                win32process.GetWindowThreadProcessId(hwnd) == owner)

    def focus():
        require(same_target() and win32gui.IsWindowVisible(hwnd) and not win32gui.IsIconic(hwnd) and
                win32gui.GetForegroundWindow() == hwnd, 'target changed, hidden or minimized')

    focus()
    rect = win32gui.GetClientRect(hwnd)
    _, _, width, height = rect
    require(width > 0 and height > 0, 'empty client')
    if args.capture:
        x, y = win32gui.ClientToScreen(hwnd, (0, 0))
        image = ImageGrab.grab((x, y, x + width, y + height), all_screens=True)
        focus()
        require(win32gui.GetClientRect(hwnd) == rect and win32gui.ClientToScreen(hwnd, (0, 0)) == (x, y),
                'client moved or resized during capture')
        dest = work / f'frame-{time.time_ns()}.png'
        image.save(dest)
        return {'pid': proc.pid, 'size': [width, height], 'frame': str(dest), 'proof': 'screen rectangle only'}

    log = work / 'python.log'
    try:
        opened = proc.open_files()
    except psutil.Error as error:
        raise ValueError(f'cannot check target log: {error}') from error
    version, lines = _input_lines(log, started, (item.path for item in opened))
    with lines:
        _require_input_world(observe(lines, args.space, 'world'))

    def ready():
        check_plugin_directory(work)
        try:
            require(not proc.net_connections(kind='inet') and not proc.children(), 'socket or child process present')
        except psutil.Error as error:
            raise ValueError(f'cannot confirm target state: {error}') from error
        _same_input_log(log, version)
        require(win32gui.GetClientRect(hwnd) == rect, 'client resized before input')
        focus()

    result = {'pid': proc.pid, 'size': [width, height], 'proof': 'input dispatched, not gameplay acceptance'}
    if args.key:
        vk = KEYS[args.key]
        lp = (win32api.MapVirtualKey(vk, 0) << 16) | 1
        down, up = (win32con.WM_KEYDOWN, vk, lp), (win32con.WM_KEYUP, vk, lp | 0xc0000000)
    else:
        lp = _click_position(*args.click, width, height)
        down, up = (win32con.WM_LBUTTONDOWN, 1, lp), (win32con.WM_LBUTTONUP, 0, lp)
        ready()
        win32gui.PostMessage(hwnd, win32con.WM_MOUSEMOVE, 0, lp)
    ready()
    win32gui.PostMessage(hwnd, *down)
    try:
        time.sleep(args.ms / 1000)
    finally:
        # Only release a dispatched press; losing foreground must not redirect the release.
        if same_target():
            win32gui.PostMessage(hwnd, *up)
    focus()
    return result


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--space', choices=SPACES, default=SPACES[0])
    cmds = cli.add_subparsers(dest='command', required=True)
    cmds.add_parser('check', help='verify pinned script fixtures and map; no execution')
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
    except (OSError, ValueError, ImportError) as exc:
        print(json.dumps({'status': 'blocked', 'reason': str(exc)}))
        sys.exit(3)
