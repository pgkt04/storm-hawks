"""Compile-only adapter for a separately trusted CPython 2.5 on Windows.

  pin      hash a private interpreter directory into a trust record (nothing is launched)
  probe    verify the pinned directory, launch it once and require exact CPython 2.5 properties
  check    validate a compile request without a compiler
  compile  probe, then compile each requested source in its own confined process

Host: CPython 3.12 on Windows, `python -I -B`. No interpreter is searched for, downloaded or defaulted.
Compiled output is only scanned as bytes by the bounded reader below. It is never loaded.
"""
import argparse
import contextlib
import ctypes
import hashlib
import json
import os
import re
import shutil
import struct
import subprocess
import tempfile
import time
import winreg
from ctypes import wintypes as w
from pathlib import Path

HERE = Path(__file__).resolve().parent
WORKER = HERE / 'py25_worker.py'
DENIED = HERE / 'denied_images.json'
MAGIC = bytes.fromhex('b3f20d0a')                       # 62131, "\r\n"
MAX_FILES, MAX_TOTAL, MAX_SOURCE = 5000, 512 << 20, 4 << 20
WALL_SECONDS, CPU_SECONDS, MEMORY = 30, 20, 512 << 20
OS_DLLS = {n + '.dll' for n in ('kernel32 user32 advapi32 shell32 ole32 oleaut32 gdi32 ws2_32 version shlwapi '
                                'msvcrt ntdll bcrypt crypt32 rpcrt4 pathcch').split()}
PY25 = {'version': re.compile(r'2\.5\.\d+\Z'), 'release': 'final', 'build': 'CPython', 'magic': MAGIC.hex(),
        'marshal': '2', 'debug': 'True', 'maxunicode': '65535', 'byteorder': 'little', 'file_modules': '', 'banned': ''}
PY25_FLAGS = ('-E', '-S')                               # 2.5 has no -I, -s or -B
HEX = re.compile(r'[0-9a-f]{64}\Z')
MODULE = re.compile(r'[A-Za-z_]\w*(/[A-Za-z_]\w*)*\Z', re.A)
FILENAME = re.compile(r'[A-Za-z0-9_./\\-]{1,200}\Z')      # a label stored in the code object, never opened
COOKIE = re.compile(rb'coding[:=]\s*[-\w.]+')
DEVICE = re.compile(r'(con|prn|aux|nul|com\d|lpt\d)\Z', re.I)


class Refused(Exception):
    def __init__(self, code, detail=''):
        super().__init__(f'{code}: {detail}' if detail else code)
        self.code = code


def need(ok, code, detail=''):
    if not ok:
        raise Refused(code, detail)


def sha(b):
    return hashlib.sha256(b).hexdigest()


def pretty(value):
    return (json.dumps(value, indent=1, sort_keys=True) + '\n').encode()


def pinned_json(path, digest, what):
    need(bool(HEX.match(digest)), 'bad_digest', what)
    raw = Path(path).read_bytes()
    need(sha(raw) == digest, 'digest_mismatch', what)
    return json.loads(raw)


# ---- interpreter identity ----

def pe_facts(path):
    """(machine, imported DLL names) of a PE file, read as bytes."""
    b = path.read_bytes()
    try:
        need(b[:2] == b'MZ', 'not_pe', path.name)
        pe = struct.unpack_from('<I', b, 60)[0]
        need(b[pe:pe + 4] == b'PE\0\0', 'not_pe', path.name)
        machine, count, optsize = struct.unpack_from('<HH12xH', b, pe + 4)
        opt = pe + 24
        kind = struct.unpack_from('<H', b, opt)[0]
        need(kind in (0x10b, 0x20b), 'not_pe', path.name)
        table = struct.unpack_from('<I', b, opt + (104 if kind == 0x10b else 120))[0]
        sections = [struct.unpack_from('<IIII', b, opt + optsize + 40 * i + 8) for i in range(count)]

        def raw(rva):
            for vsize, va, size, at in sections:
                if va <= rva < va + min(size, vsize or size):
                    return at + rva - va
            raise Refused('not_pe', f'{path.name} rva {rva:#x}')

        names, at = [], raw(table) if table else None
        while at is not None:
            entry = struct.unpack_from('<5I', b, at)
            if not any(entry):
                break
            start = raw(entry[3])
            names.append(b[start:b.index(b'\0', start, start + 260)].decode('ascii').lower())
            at += 20
        return machine, names
    except (struct.error, ValueError) as e:
        raise Refused('not_pe', f'{path.name}: {e}')


def snapshot(home):
    """{relative path: [size, sha256]} for every file. Links and junctions are refused."""
    files, total, stack = {}, 0, [home]
    while stack:
        for e in os.scandir(stack.pop()):
            need(not (e.is_symlink() or e.is_junction()), 'link_in_home', e.name)
            if e.is_dir(follow_symlinks=False):
                stack.append(e.path)
                continue
            total += e.stat(follow_symlinks=False).st_size
            need(len(files) < MAX_FILES and total <= MAX_TOTAL, 'home_too_large')
            data = Path(e.path).read_bytes()
            files[Path(e.path).relative_to(home).as_posix()] = [len(data), sha(data)]
    return dict(sorted(files.items()))


def inspect_home(home, exe_name):
    """Static gate. Returns the record body; launches nothing."""
    home = Path(home)
    need(home.is_absolute() and home.is_dir(), 'home_not_absolute_dir', str(home))
    need(home == home.resolve(), 'home_not_canonical', str(home.resolve()))
    need(not any('storm hawks' in p.lower().replace('-', ' ') for p in home.parts), 'home_in_game_tree', str(home))
    need(Path(exe_name).name == exe_name and exe_name.lower().endswith('.exe'), 'bad_exe_name', exe_name)
    files = snapshot(home)
    need(exe_name in files, 'exe_missing', exe_name)
    denied = json.loads(DENIED.read_bytes())['sha256']
    for name, (_, digest) in files.items():
        need(digest not in denied, 'packaged_image', name)
    local = {n.lower(): n for n in files if '/' not in n}
    machine, queue, seen = None, [exe_name], set()
    while queue:
        name = queue.pop()
        if name in seen:
            continue
        seen.add(name)
        m, imports = pe_facts(home / name)
        need(machine in (None, m), 'mixed_machine', name)
        machine = m
        if name == exe_name:
            python = [i for i in imports if re.match(r'python\d+\.dll\Z', i)]
            need(python, 'no_python_dll_import', 'static builds are unsupported')
        for i in imports:
            if i in local:
                queue.append(local[i])
            else:
                need(i in OS_DLLS or i.startswith('api-ms-win-'), 'runtime_dll_unpinned', f'{name} -> {i}')
    need(machine in (0x14c, 0x8664), 'bad_machine', hex(machine))
    return {'schema': 1, 'home': str(home), 'exe': exe_name, 'machine': hex(machine), 'python_dll': python,
            'files': files}


def static_version(record):
    need(record['python_dll'] == ['python25.dll'], 'version_rejected_static', ','.join(record['python_dll']))


def registry_clear():
    """2.5 merges PythonCore\\2.5\\PythonPath into sys.path before any script runs, even with -E."""
    for hive in (winreg.HKEY_LOCAL_MACHINE, winreg.HKEY_CURRENT_USER):
        for view in (winreg.KEY_WOW64_32KEY, winreg.KEY_WOW64_64KEY):
            with contextlib.suppress(FileNotFoundError):
                winreg.OpenKey(hive, r'SOFTWARE\Python\PythonCore\2.5', 0, winreg.KEY_READ | view).Close()
                raise Refused('registered_python25', 'use a host account without a registered 2.5')


def load_trust(path, digest):
    record = pinned_json(path, digest, 'trust record')
    need(record.get('schema') == 1 and str(record.get('provenance', '')).strip(), 'bad_trust_record')
    current = inspect_home(record['home'], record['exe'])
    need({k: v for k, v in record.items() if k != 'provenance'} == current, 'home_changed', record['home'])
    return record


# ---- confined launch ----

class BasicLimits(ctypes.Structure):
    _fields_ = [('ProcessTime', w.LARGE_INTEGER), ('JobTime', w.LARGE_INTEGER), ('Flags', w.DWORD),
                ('MinSet', ctypes.c_size_t), ('MaxSet', ctypes.c_size_t), ('Processes', w.DWORD),
                ('Affinity', ctypes.c_size_t), ('Priority', w.DWORD), ('Scheduling', w.DWORD)]


class Limits(ctypes.Structure):
    _fields_ = [('Basic', BasicLimits), ('Io', ctypes.c_ulonglong * 6), ('ProcessMemory', ctypes.c_size_t),
                ('JobMemory', ctypes.c_size_t), ('PeakProcess', ctypes.c_size_t), ('PeakJob', ctypes.c_size_t)]


K = ctypes.WinDLL('kernel32', use_last_error=True)
K.CreateJobObjectW.restype = w.HANDLE
K.CreateJobObjectW.argtypes = [w.LPVOID, w.LPCWSTR]
K.SetInformationJobObject.argtypes = [w.HANDLE, ctypes.c_int, w.LPVOID, w.DWORD]
K.AssignProcessToJobObject.argtypes = [w.HANDLE, w.HANDLE]
K.CloseHandle.argtypes = [w.HANDLE]
RESUME = ctypes.WinDLL('ntdll').NtResumeProcess
RESUME.argtypes, RESUME.restype = [w.HANDLE], ctypes.c_long


def new_job():
    job = K.CreateJobObjectW(None, None)
    need(job, 'job_failed')
    lim = Limits()
    lim.Basic.ProcessTime = CPU_SECONDS * 10_000_000
    lim.Basic.Processes = 1
    lim.ProcessMemory = MEMORY
    # process time | one process | process memory | die on unhandled exception | kill on close
    lim.Basic.Flags = 0x2 | 0x8 | 0x100 | 0x400 | 0x2000
    ui = w.DWORD(0xff)
    if not (K.SetInformationJobObject(job, 9, ctypes.byref(lim), ctypes.sizeof(lim))
            and K.SetInformationJobObject(job, 4, ctypes.byref(ui), ctypes.sizeof(ui))):
        K.CloseHandle(job)
        raise Refused('job_failed', str(ctypes.get_last_error()))
    return job


def launch(exe, flags, script, args, cwd):
    """Run one process, suspended until it is inside the job. Returns (stdout lines, stderr text)."""
    system = Path(os.environ['SystemRoot'])
    env = {'SystemRoot': str(system), 'PATH': str(system / 'System32'), 'TEMP': str(cwd), 'TMP': str(cwd)}
    job = new_job()
    K.SetErrorMode(0x8003)                              # inherited: no loader or crash dialogs
    try:
        p = subprocess.Popen([str(exe), *flags, str(script), *args], executable=str(exe), cwd=cwd, env=env,
                             stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                             creationflags=0x4 | subprocess.CREATE_NO_WINDOW)
        try:
            need(K.AssignProcessToJobObject(job, int(p._handle)), 'job_failed', str(ctypes.get_last_error()))
            need(RESUME(int(p._handle)) == 0, 'job_failed', 'resume')
            out, err = p.communicate(timeout=WALL_SECONDS)
        except subprocess.TimeoutExpired:
            raise Refused('timeout')
        finally:
            if p.poll() is None:
                p.kill()
                p.communicate()
    finally:
        K.CloseHandle(job)
    err = err.decode('ascii', 'backslashreplace')[:4000]
    need(p.returncode == 0, 'launch_failed', f'exit {p.returncode & 0xffffffff:#x} {err[-300:]}')
    return out.decode('ascii', 'strict').splitlines(), err


def fields(lines, keys):
    pairs = [line.partition('=')[::2] for line in lines]
    need([k for k, _ in pairs] == keys, 'bad_worker_output', repr(lines)[:300])
    return dict(pairs)


def accept(facts, expected):
    for k, want in expected.items():
        ok = want.match(facts[k]) if isinstance(want, re.Pattern) else facts[k] == want
        need(ok, 'version_rejected' if k in ('version', 'magic') else 'interpreter_rejected', f'{k}={facts[k]!r}')


def run_worker(exe, expected, flags, source=None, filename=None):
    """Probe, and compile when source is given. The identity gate is applied to every launch."""
    with tempfile.TemporaryDirectory(prefix='py25-') as tmp:
        tmp = Path(tmp).resolve()
        shutil.copyfile(WORKER, tmp / 'worker.py')
        args = ['probe']
        if source is not None:
            (tmp / 'source.bin').write_bytes(source)
            args = ['compile', 'source.bin', 'code.bin', filename]
        lines, err = launch(exe, flags, tmp / 'worker.py', args, tmp)
        facts = fields(lines[:len(expected)], list(expected))
        accept(facts, expected)
        if source is None:
            fields(lines[len(expected):], ['end'])
            return facts, None, None, err
        rest = lines[len(expected):]
        if rest[:1] == ['status=syntax_error']:
            return facts, fields(rest, ['status', 'line', 'end']), None, err
        result = fields(rest, ['status', 'bytes', 'end'])
        need(result['status'] == 'compiled', 'bad_worker_output', result['status'])
        need({p.name for p in tmp.iterdir()} == {'worker.py', 'source.bin', 'code.bin'}, 'unexpected_files')
        payload = (tmp / 'code.bin').read_bytes()
        need(len(payload) == int(result['bytes']), 'short_output')
        return facts, result, payload, err


# ---- inert output check ----

def scan_code(b):
    """Walk one marshal version 2 value as bytes. Returns the co_filename of every code object, in order."""
    names, refs, at, nodes = [], [], 0, 0

    def take(n):
        nonlocal at
        need(0 <= n <= len(b) - at, 'bad_marshal', f'length {n} at {at}')
        at += n
        return b[at - n:at]

    def i32():
        return struct.unpack('<i', take(4))[0]

    def value(depth):
        nonlocal nodes
        nodes += 1
        need(depth < 60 and nodes < 500_000, 'bad_marshal', 'bounds')
        t = take(1)
        if t in (b'N', b'T', b'F', b'.', b'S'):
            return None
        if t == b'i':
            return take(4) and None
        if t in (b'I', b'g'):
            return take(8) and None
        if t == b'y':
            return take(16) and None
        if t == b'l':
            return take(2 * abs(i32())) and None
        if t == b'u':
            return take(i32()) and None
        if t in (b's', b't'):
            s = take(i32())
            if t == b't':
                refs.append(s)
            return s
        if t == b'R':
            n = i32()
            need(0 <= n < len(refs), 'bad_marshal', 'reference')
            return refs[n]
        if t == b'(':
            n = i32()
            need(0 <= n <= len(b) - at, 'bad_marshal', 'tuple')
            for _ in range(n):
                value(depth + 1)
            return None
        need(t == b'c', 'bad_marshal', f'type {t!r} at {at - 1}')
        slot = len(names)
        names.append(None)
        take(16)
        parts = [value(depth + 1) for _ in range(8)]    # code consts names varnames freevars cellvars filename name
        take(4)
        need(isinstance(value(depth + 1), bytes) and isinstance(parts[0], bytes) and isinstance(parts[6], bytes),
             'bad_marshal', 'code fields')
        names[slot] = parts[6]

    need(b[:1] == b'c', 'bad_marshal', 'top level is not code')
    value(0)
    need(at == len(b), 'bad_marshal', f'{len(b) - at} trailing bytes')
    return names


# ---- requests ----

def load_request(path, digest):
    """Validate everything up front. Returns [(entry, normalized source bytes)]."""
    data = pinned_json(path, digest, 'request')
    need(data.get('schema') == 1 and isinstance(data.get('modules'), list) and data['modules'], 'bad_request')
    base, seen, out = Path(path).resolve().parent, set(), []
    for e in data['modules']:
        need(isinstance(e, dict) and set(e) == {'module', 'source', 'sha256', 'co_filename', 'mtime'}, 'bad_request')
        name = e['module']
        need(isinstance(name, str) and MODULE.match(name) and not any(DEVICE.match(p) for p in name.split('/')),
             'bad_module_name', repr(name))
        need(name.lower() not in seen, 'duplicate_module', name)
        seen.add(name.lower())
        need(isinstance(e['co_filename'], str) and FILENAME.match(e['co_filename']), 'bad_co_filename', name)
        need(type(e['mtime']) is int and 0 <= e['mtime'] < 1 << 32, 'bad_mtime', name)
        src = base / e['source']
        need(src.stat().st_size <= MAX_SOURCE, 'source_too_large', name)
        raw = src.read_bytes()
        need(sha(raw) == e['sha256'], 'source_changed', name)
        text = raw.replace(b'\r\n', b'\n').replace(b'\r', b'\n')
        need(text.isascii() and b'\0' not in text, 'source_not_ascii', name)
        # A declared codec would make the compiler import a codec module.
        need(not any(COOKIE.search(line) for line in text.split(b'\n', 2)[:2]), 'coding_declaration', name)
        out.append((e, text if text.endswith(b'\n') else text + b'\n'))
    return out


def assemble(entry, payload):
    """Standard 2.5 .pyc bytes and code object count for a scanned payload."""
    names = scan_code(payload)
    need(set(names) == {entry['co_filename'].encode()}, 'wrong_co_filename', entry['module'])
    return MAGIC + struct.pack('<I', entry['mtime']) + payload, len(names)


def publish(out, files, report):
    """Write everything beside the target, then rename, so a partial run never looks complete."""
    partial = out.with_name(out.name + '.partial')
    partial.mkdir(parents=True)                         # a stale partial directory is an error
    for name, data in files.items():
        (partial / name).parent.mkdir(parents=True, exist_ok=True)
        (partial / name).write_bytes(data)
    (partial / 'report.json').write_bytes(pretty(report))
    partial.rename(out)


def compile_all(args):
    started = time.perf_counter()
    items = load_request(args.request, args.request_sha256)
    out = Path(args.output)
    need(not out.exists(), 'output_exists', str(out))
    record = load_trust(args.trust, args.trust_sha256)
    static_version(record)
    registry_clear()
    exe = Path(record['home']) / record['exe']
    facts, *_ = run_worker(exe, PY25, PY25_FLAGS)
    rows, files = [], {}
    for e, text in items:
        t = time.perf_counter()
        _, result, payload, err = run_worker(exe, PY25, PY25_FLAGS, text, e['co_filename'])
        row = {**e, 'compiled_text_sha256': sha(text), 'status': result['status'], 'stderr': err}
        if payload is None:
            row['line'] = int(result['line'])
        else:
            pyc, count = assemble(e, payload)
            files[e['module'] + '.pyc.bin'] = pyc
            row.update(output=e['module'] + '.pyc.bin', output_sha256=sha(pyc), code_objects=count)
        row['milliseconds'] = round((time.perf_counter() - t) * 1000, 1)
        rows.append(row)
    need(snapshot(Path(record['home'])) == record['files'], 'home_changed', 'during compilation')
    report = {'schema': 1, 'trust_sha256': args.trust_sha256, 'request_sha256': args.request_sha256,
              'worker_sha256': sha(WORKER.read_bytes()), 'machine': record['machine'], 'probe': facts,
              'provenance': record['provenance'], 'modules': rows, 'bytecode_equivalence': 'NOT_TESTED',
              'seconds': round(time.perf_counter() - started, 3)}
    publish(out, files, report)
    failed = sum(r['status'] != 'compiled' for r in rows)
    return {'compiled': len(rows) - failed, 'syntax_errors': failed, 'output': str(out)}, int(failed > 0)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='command', required=True)
    p = sub.add_parser('pin')
    p.add_argument('--home', required=True)
    p.add_argument('--exe', default='python.exe')
    p.add_argument('--provenance', required=True, help='where this interpreter came from and who trusts it')
    p.add_argument('--output', required=True)
    for name in ('probe', 'compile'):
        p = sub.add_parser(name)
        p.add_argument('--trust', required=True)
        p.add_argument('--trust-sha256', required=True)
    for p in (p, sub.add_parser('check')):
        p.add_argument('--request', required=True)
        p.add_argument('--request-sha256', required=True)
    sub.choices['compile'].add_argument('--output', required=True, help='new directory')
    args = ap.parse_args(argv)
    code = 0
    try:
        if args.command == 'pin':
            need(args.provenance.strip(), 'no_provenance')
            record = inspect_home(args.home, args.exe)
            static_version(record)
            raw = pretty({**record, 'provenance': args.provenance.strip()})
            with open(args.output, 'xb') as f:
                f.write(raw)
            result = {'trust': args.output, 'trust_sha256': sha(raw), 'files': len(record['files'])}
        elif args.command == 'probe':
            record = load_trust(args.trust, args.trust_sha256)
            static_version(record)
            registry_clear()
            result, _, _, err = run_worker(Path(record['home']) / record['exe'], PY25, PY25_FLAGS)
            need(snapshot(Path(record['home'])) == record['files'], 'home_changed', 'during probe')
            result['stderr'] = err
        elif args.command == 'check':
            result = {'modules': len(load_request(args.request, args.request_sha256)), 'compiled': 0}
        else:
            result, code = compile_all(args)
    except Refused as e:
        result, code = {'refused': e.code, 'detail': str(e)}, 2
    except (OSError, KeyError, TypeError, ValueError) as e:
        result, code = {'refused': 'bad_input', 'detail': f'{type(e).__name__}: {e}'}, 2
    print(json.dumps(result, indent=1))
    return code


if __name__ == '__main__':
    raise SystemExit(main())
