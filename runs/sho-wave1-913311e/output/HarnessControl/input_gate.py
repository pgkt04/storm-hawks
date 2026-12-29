"""Offline-testable input helpers embedded verbatim in harness.patch. No OS input APIs."""

import os
import time
from pathlib import Path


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
    if not 0 < info.st_size <= 8 << 20:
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
