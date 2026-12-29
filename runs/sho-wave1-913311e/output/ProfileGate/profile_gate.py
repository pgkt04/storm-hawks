"""Read-only, pre-run identity/namespace check. Never imports or evaluates package data."""

import argparse
from collections import Counter, defaultdict
import hashlib
import json
import os
from pathlib import Path, PurePosixPath
import stat
import subprocess
import sys
from xml.etree.ElementTree import Element, SubElement, tostring

REV = '913311e027f30ba27b887cb5a66569b8ffe7329d'
DEV = 'Storm Hawks Sky Race/dev'
TREE = '82be3a1d98e918ceb5a532cf98c201507d50f5ac'
SPACES = ('saharr_test_2', 'cave_track')
# SHA-256 of the harness's initialized, renamed first record, including LF.
# Derivation is recorded in result.md. Never parse an existing save.
INITIAL = (500, '83cc7af537f2976b504f4b2bd4a2fe260885fd11b4b32647ea51cc351e4e600e')
CODE = frozenset(('.py', '.pyc', '.pyo', '.pyw', '.pth', '.pyd', '.so', '.dll', '.exe', '.zip', '.egg',
                  '.egg-info', '.bat'))
COPIES = {'SHOConfig.xml': 'res/SHODefaultConfig.xml', 'gui/common.bsd': 'res/gui/common.bsd',
          'entities/client/particles.bpf': 'res/entities/client/particles.bpf'}
SECTIONS = frozenset(('.xml', '.def', '.gui'))
CONFIG = frozenset(('game/paths.xml', 'res/resources.xml', 'big_res_packed/resources.xml',
                    'res/entities/entities.xml', 'res/engine_config.xml', 'res/scripts_config.xml',
                    'res/SHOConfig.xml', 'res/player.dat', *COPIES.values()))
MAX_FILE = 16 << 20


class Blocked(Exception):
    def __init__(self, reason, location):
        self.issue = {'reason': reason, 'location': location}
        super().__init__(reason, location)


def require(ok, reason, location):
    if not ok:
        raise Blocked(reason, location)


def plain(s, directory):
    return (stat.S_ISDIR(s.st_mode) if directory else stat.S_ISREG(s.st_mode)) and not (
        getattr(s, 'st_file_attributes', 0) & stat.FILE_ATTRIBUTE_REPARSE_POINT)


def directory_chain(root, rel):
    path = root
    for part in ('', *PurePosixPath(rel).parts):
        path = path / part
        require(plain(path.lstat(), True), 'redirected_or_not_directory', str(path.relative_to(root)))
    return path


def manifest(repo):
    env = dict(os.environ, GIT_NO_LAZY_FETCH='1', GIT_NO_REPLACE_OBJECTS='1', GIT_TERMINAL_PROMPT='0')

    def git(*args):
        return subprocess.run(['git', '--no-optional-locks', *args], cwd=repo, env=env,
                              stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL,
                              timeout=12, check=True).stdout

    require(git('rev-parse', f'{REV}:{DEV}').strip() == TREE.encode(), 'reference_tree_mismatch', DEV)
    files = {}
    for row in git('ls-tree', '-rz', TREE).split(b'\0'):
        if row:
            info, path = row.split(b'\t', 1)
            mode, kind, oid = info.split()
            require(mode in {b'100644', b'100755'} and kind == b'blob', 'nonregular_reference_entry', DEV)
            files[path.decode('utf-8')] = oid.decode('ascii')
    return files


def namespace(root, names):
    """Check every immediate name/type in expected directories, including empty extra dirs.

    Never descend into unknown names, links or junctions. Non-selected regular files are not opened.
    """
    expected = defaultdict(dict)
    for name in names:
        parts = name.split('/')
        directory = ''
        for i, part in enumerate(parts):
            expected[directory][part] = i + 1 < len(parts)
            directory = '/'.join(parts[:i + 1])
    for directory in sorted(expected, key=lambda d: (d.count('/') + bool(d), d)):
        wanted = expected[directory]
        found = set()
        with os.scandir(root / directory) as scan:
            for entry in scan:
                # Do not place unreviewed file names or bytes in the report.
                require(entry.name in wanted, 'unexpected_overlay_entry', directory or '.')
                require(plain(entry.stat(follow_symlinks=False), wanted[entry.name]),
                        'redirected_or_wrong_type', f'{directory}/{entry.name}'.lstrip('/'))
                found.add(entry.name)
        missing = wanted.keys() - found
        if missing:
            raise Blocked('missing_entry', f'{directory}/{min(missing)}'.lstrip('/'))
    return len(expected)


def checked_bytes(path, label, limit):
    first = path.lstat()
    require(plain(first, False), 'redirected_or_wrong_type', label)
    require(first.st_nlink == 1, 'aliased_file', label)
    require(first.st_size <= limit, 'size_exceeds_bound', label)
    flags = os.O_RDONLY | getattr(os, 'O_BINARY', 0) | getattr(os, 'O_NOFOLLOW', 0) | getattr(os, 'O_NONBLOCK', 0)
    with os.fdopen(os.open(path, flags), 'rb') as fp:
        opened = os.fstat(fp.fileno())
        require(plain(opened, False) and os.path.samestat(first, opened) and opened.st_nlink == 1 and
                first.st_size == opened.st_size, 'file_changed_during_check', label)
        data = fp.read(opened.st_size + 1)
        after = os.fstat(fp.fileno())
        require(len(data) == opened.st_size == after.st_size and opened.st_mtime_ns == after.st_mtime_ns and
                after.st_nlink == 1 and os.path.samestat(after, path.lstat()), 'file_changed_during_check', label)
    return data


def blob_id(data):
    h = hashlib.sha1(usedforsecurity=False)
    h.update(b'blob ' + str(len(data)).encode('ascii') + b'\0')
    h.update(data)
    return h.hexdigest()


def pinned_bytes(root, name, oid):
    data = checked_bytes(root / name, name, MAX_FILE)
    if blob_id(data) == oid:
        return data, False
    # Only permit checkout LF translation on these plain-text formats. Never rewrite input.
    ext = PurePosixPath(name).suffix.lower()
    textual = (ext in {'.py', '.pyw', '.bat', '.egg-info', '.bsd', '.bpf', '.dat', '.def'} or
               (ext in {'.xml', '.gui', '.chunk', '.settings', '.localsettings'} and data.lstrip().startswith(b'<')))
    if textual and b'\x00' not in data and b'\r\n' in data:
        newlines = data.count(b'\r\n')
        if newlines == data.count(b'\n') == data.count(b'\r'):
            canonical = data.replace(b'\r\n', b'\n')
            if blob_id(canonical) == oid:
                return canonical, True
    raise Blocked('content_not_pinned', name)


def resources(dev, files, spaces):
    directories = namespace(dev, files)
    configs = CONFIG.union(f'res/spaces/{s}/space.settings' for s in spaces)
    require(configs <= files.keys(), 'missing_reference_config', DEV)
    maps = tuple(f'res/spaces/{s}/' for s in spaces)
    groups, sections, map_members, magic, counts = Counter(), Counter(), Counter(), Counter(), Counter()
    header_seconds = {'compared': 0, 'equal': 0, 'zero_header': 0}
    copies = {}
    for name, oid in sorted(files.items()):
        ext = PurePosixPath(name).suffix.lower()
        map_member = name.startswith(maps)
        if not map_member and ext not in CODE and ext not in SECTIONS and name not in configs:
            continue
        data, translated = pinned_bytes(dev, name, oid)
        counts['files'] += 1
        counts['canonical_bytes'] += len(data)
        counts['text_crlf_normalized'] += int(translated)
        if ext in CODE:
            groups[name.split('/', 1)[0] + ':' + ext] += 1
        if ext in SECTIONS:
            sections[ext] += 1
        if map_member:
            map_members[name.split('/')[2]] += 1
        if ext == '.pyc':
            magic[data[:4].hex()] += 1
            if name[:-1] in files and data.startswith(b'\xb3\xf2\r\n') and len(data) >= 8:
                seconds = int.from_bytes(data[4:8], 'little')
                header_seconds['compared'] += 1
                header_seconds['equal'] += int(seconds == (dev / name[:-1]).lstat().st_mtime_ns // 10**9)
                header_seconds['zero_header'] += int(seconds == 0)
        if name in COPIES.values():
            copies[name] = data
    pairs = sorted(n for n in files if n.endswith('.py') and n + 'c' in files)
    solo = sorted(n for n in files if n.endswith('.py') and n + 'c' not in files)
    primary = {n.removeprefix('res/') for n in files if n.startswith('res/')}
    secondary = {n.removeprefix('big_res_packed/') for n in files if n.startswith('big_res_packed/')}
    return ({'status': 'static_match', 'namespace_files': len(files), 'namespace_dirs_including_dev': directories,
             'pinned_content': dict(counts), 'contents_not_hashed': len(files) - counts['files'],
             'code_candidate_counts': dict(groups), 'section_file_counts': dict(sections),
             'selected_map_files': dict(map_members), 'pyc_first_four_bytes': dict(magic),
             'paired_source_names': pairs, 'source_only_names': solo,
             'py25_paired_header_seconds_vs_worktree_source_mtime': header_seconds,
             'resource_relative_name_overlaps': len(primary & secondary), 'loaded_form': 'unknown'}, copies)


def expected_profile(dev, work, space, copies):
    root = Element('root')
    paths = SubElement(root, 'Paths')
    for sub in ('res', 'big_res_packed'):
        SubElement(paths, 'Path').text = Path(os.path.relpath(dev / sub, work)).as_posix()
    return {'offline.txt': space.encode('ascii'), 'paths.xml': tostring(root),
            **{name: copies[source] for name, source in COPIES.items()}}


def profile(work, values, initial):
    namespace(work, (*values, 'player.dat'))
    # Do not open an existing save with a different size; never parse, truncate or reseed it.
    path = work / 'player.dat'
    meta = path.lstat()
    require(plain(meta, False) and meta.st_nlink == 1, 'save_redirected_or_aliased', 'player.dat')
    require(meta.st_size == initial[0], 'noninitial_save_preserved', 'player.dat')
    save = checked_bytes(path, 'player.dat', initial[0])
    require(hashlib.sha256(save).hexdigest() == initial[1], 'noninitial_save_preserved', 'player.dat')
    for name, expected in values.items():
        require(checked_bytes(work / name, name, len(expected)) == expected, 'profile_content_changed', name)
    return {'status': 'static_match', 'save': 'pinned_synthetic_initial', 'profile_files': len(values) + 1}


def error_row(e):
    if isinstance(e, Blocked):
        issue = e.issue
    elif isinstance(e, OSError):
        issue = {'reason': type(e).__name__, 'errno': e.errno}
    else:
        issue = {'reason': type(e).__name__}
    return {'status': 'blocked', 'issue': issue}


def audit(repo, spaces):
    result = {'schema': 1, 'revision': REV, 'dev_tree': TREE, 'status': 'blocked', 'profiles': {},
              'scope': 'dev namespace, selected code/config/section and map contents, pristine profile identity only',
              'save_action': 'none', 'launch_clearance': False, 'network_observation': 'not_run'}
    try:
        require(repo.absolute() == repo.resolve(strict=True), 'redirected_repo', '.')
        dev = directory_chain(repo, DEV)
        result['resources'], copies = resources(dev, manifest(repo), spaces)
    except (Blocked, OSError, subprocess.SubprocessError) as e:
        result['resources'] = error_row(e)
        return result
    for space in spaces:
        try:
            work = directory_chain(repo, 'runs/offline/' + space)
            result['profiles'][space] = profile(work, expected_profile(dev, work, space, copies), INITIAL)
        except (Blocked, OSError) as e:
            result['profiles'][space] = error_row(e)
    if all(v['status'] == 'static_match' for v in result['profiles'].values()):
        result['status'] = 'static_match'
    return result


def emit(result, repo, destination):
    text = json.dumps(result, indent=2, sort_keys=True) + '\n'
    if destination == '-':
        sys.stdout.write(text)
    else:
        path = Path(destination).absolute()
        require(path.parent == path.parent.resolve(strict=True) and not path.is_relative_to(repo.resolve()),
                'report_destination_must_be_outside_repo_and_unredirected', 'output')
        # Never overwrite any existing report, save or other file, including linked files.
        with path.open('x', encoding='utf-8', newline='\n') as f:
            f.write(text)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', type=Path, required=True)
    parser.add_argument('--space', choices=(*SPACES, 'both'), default='both')
    parser.add_argument('--output', required=True, help='a new JSON file outside repo, or - for stdout')
    args = parser.parse_args()
    repo = args.repo.absolute()
    result = audit(repo, SPACES if args.space == 'both' else (args.space,))
    try:
        emit(result, repo, args.output)
    except (OSError, Blocked) as e:
        print(json.dumps(error_row(e)), file=sys.stderr)
        return 3
    return 0 if result['status'] == 'static_match' else 3


if __name__ == '__main__':
    sys.exit(main())
