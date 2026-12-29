"""Synthetic records and private disposable files only. Use unittest discovery with -I -B."""

import os
import tempfile
import unittest
from pathlib import Path

import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import skyrace as gate


class Admission(unittest.TestCase):
    def test_append_after_start_does_not_rejuvenate_old_or_unknown_birth(self):
        ms = 1_000_000
        admitted = []
        for name, born, written in [('old file, new append', 990, 1002), ('unknown', None, 1002),
                                    ('same start millisecond', 1000, 1001), ('fresh', 1001, 1002),
                                    ('future', 1002, 1005), ('reversed', 1003, 1001)]:
            try:
                gate._session_time(1.0004, None if born is None else born * ms, written * ms, 1004 * ms)
            except ValueError:
                continue
            admitted.append(name)
        self.assertEqual(admitted, ['fresh'])

    def test_offline_request_and_failed_or_partial_entry_cannot_authorize(self):
        base = {'goal': 'world', 'status': 'observed', 'errors': [],
                'checkpoints': ['offline', 'spawn', 'control', 'world']}
        cases = {'entry': {}, 'just requested': {'goal': 'offline', 'checkpoints': ['offline']},
                 'partial': {'checkpoints': ['offline', 'spawn']}, 'incomplete': {'status': 'incomplete'},
                 'late failure': {'status': 'fail'}, 'error present': {'errors': [{'code': 'online_path'}]}}
        admitted = []
        for name, change in cases.items():
            try:
                gate._require_input_world(base | change)
            except ValueError:
                continue
            admitted.append(name)
        self.assertEqual(admitted, ['entry'])

    def test_client_click_cannot_wrap_into_negative_message_coordinates(self):
        self.assertEqual(gate._click_position(23, 57, 640, 480), 0x00390017)
        self.assertEqual(gate._click_position(32767, 32767, 40000, 40000), 0x7fff7fff)
        for x, y in [(-1, 0), (0, -1), (32768, 0), (0, 32768), (65536, 0), (0, 65536)]:
            with self.subTest(x=x, y=y), self.assertRaises(ValueError):
                gate._click_position(x, y, 70000, 70000)
        with self.assertRaises(ValueError):
            gate._click_position(640, 0, 640, 480)


class Files(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.log = Path(folder.name) / 'python.log'
        self.log.write_bytes(b'entry\r\n')
        self.paths = [str(self.log)]

    def test_missing_or_other_profiles_open_file_does_not_count(self):
        for paths in ([], [str(self.log.parent / 'other' / 'python.log')]):
            with self.assertRaisesRegex(ValueError, 'no observed open'):
                gate._input_snapshot(self.log, paths)

    def test_hardlink_is_not_a_private_log(self):
        self.log.with_name('alias').hardlink_to(self.log)
        with self.assertRaisesRegex(ValueError, 'regular'):
            gate._input_snapshot(self.log, self.paths)

    def test_empty_oversize_binary_and_partial_final_record_block(self):
        for data in (b'', b'entry\ntruncated', b'entry\x00\n'):
            self.log.write_bytes(data)
            with self.assertRaises(ValueError):
                gate._input_snapshot(self.log, self.paths)
        with self.log.open('wb') as fp:
            fp.truncate((8 << 20) + 1)
        with self.assertRaisesRegex(ValueError, 'over 8 MiB'):
            gate._input_snapshot(self.log, self.paths)

    def test_equal_size_and_timestamp_replacement_still_revokes(self):
        version, _ = gate._input_snapshot(self.log, self.paths)
        before = self.log.stat()
        other = self.log.with_name('next')
        other.write_bytes(b'other\r\n')
        os.utime(other, ns=(before.st_atime_ns, before.st_mtime_ns))
        other.replace(self.log)
        with self.assertRaisesRegex(ValueError, 'changed'):
            gate._same_input_log(self.log, version)

    def test_detached_lines_and_append_before_dispatch(self):
        if getattr(self.log.stat(), 'st_birthtime_ns', None) is None:
            with self.assertRaisesRegex(ValueError, 'created after'):
                gate._input_lines(self.log, 1.0, self.paths)
            return
        version, lines = gate._input_lines(self.log, 1.0, self.paths)
        with lines:
            with self.log.open('ab') as fp:
                fp.write(b'error\n')
            self.assertEqual(list(lines), ['entry\n'])
            with self.assertRaisesRegex(ValueError, 'changed'):
                gate._same_input_log(self.log, version)
