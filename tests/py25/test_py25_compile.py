"""Synthetic controls. python -I -B test_py25_compile.py

The only interpreter launched is a small private copy of the CPython 3.12 running this file. It stands in for a
WRONG compiler (must be rejected) and for the launch mechanics. Nothing here is evidence about CPython 2.5 output.
"""

import contextlib
import io
import json
import shutil
import struct
import sys
import tempfile
import time
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools/py25"))
import py25_compile as p

CONTROL_FLAGS = ("-I", "-S", "-B")
TMP = Path(tempfile.mkdtemp(prefix="py25-test-")).resolve()
HOME = TMP / "home312"
# A separate expectation, private to this test, for launch mechanics only.
CONTROL = {
    **p.PY25,
    "version": "%d.%d.%d" % sys.version_info[:3],
    "build": "absent",
    "magic": "absent",
    "marshal": "4",
    "maxunicode": "1114111",
    "file_modules": None,
}


def setUpModule():
    base = Path(sys.base_prefix)
    HOME.mkdir()
    for f in ("python.exe", "python312.dll", "vcruntime140.dll", "vcruntime140_1.dll"):
        shutil.copyfile(base / f, HOME / f)
    lib = HOME / "Lib"
    shutil.copytree(base / "Lib/encodings", lib / "encodings", ignore=shutil.ignore_patterns("__pycache__"))
    for f in ("os", "codecs", "io", "abc", "stat", "ntpath", "genericpath", "_collections_abc"):
        shutil.copyfile(base / f"Lib/{f}.py", lib / f"{f}.py")


def tearDownModule():
    shutil.rmtree(TMP)


def cli(*args):
    out = io.StringIO()
    with contextlib.redirect_stdout(out):
        code = p.main([str(a) for a in args])
    return code, json.loads(out.getvalue())


def request(root, *sources, **changes):
    root.mkdir()
    rows = []
    for i, text in enumerate(sources):
        (root / f"s{i}.txt").write_bytes(text)
        rows.append(
            {
                "module": f"pkg/m{i}",
                "source": f"s{i}.txt",
                "sha256": p.sha(text),
                "co_filename": f"/pkg/m{i}.py",
                "mtime": 1229384138,
                **changes,
            }
        )
    raw = p.pretty({"schema": 1, "modules": rows})
    (root / "request.json").write_bytes(raw)
    return root / "request.json", p.sha(raw)


def s(b, tag=b"s"):
    return tag + struct.pack("<i", len(b)) + b


def code(filename, consts=(), refs=False):
    """Hand-assembled marshal version 2 record: LOAD_CONST 0; RETURN_VALUE."""
    empty = b"(" + struct.pack("<i", 0)
    return (
        b"c"
        + struct.pack("<4i", 0, 0, 1, 64)
        + s(b"d\0\0S")
        + b"("
        + struct.pack("<i", len(consts))
        + b"".join(consts)
        + empty * 4
        + (b"R" + struct.pack("<i", 0) if refs else s(filename, b"t"))
        + s(b"<module>", b"t")
        + struct.pack("<i", 1)
        + s(b"")
    )


class Base(unittest.TestCase):
    def refused(self, want, fn, *args):
        with self.assertRaises(p.Refused) as c:
            fn(*args)
        self.assertEqual(c.exception.code, want, str(c.exception))

    def dir(self):
        return Path(tempfile.mkdtemp(dir=TMP))


class StaticGate(Base):
    def test_pin_rejects_312_without_launch(self):
        rc, r = cli("pin", "--home", HOME, "--provenance", "control", "--output", self.dir() / "t.json")
        self.assertEqual((rc, r["refused"]), (2, "version_rejected_static"))

    def test_home_rules(self):
        self.refused("home_not_absolute_dir", p.inspect_home, "relative", "python.exe")
        self.refused("bad_exe_name", p.inspect_home, HOME, "..\\python.exe")
        self.refused("bad_exe_name", p.inspect_home, HOME, "python.bat")
        self.refused("exe_missing", p.inspect_home, HOME, "python25.exe")
        game = self.dir() / "Storm-Hawks-Skyrace"
        game.mkdir()
        self.refused("home_in_game_tree", p.inspect_home, game, "python.exe")

    def test_dll_must_be_pinned(self):
        d = self.dir()
        shutil.copyfile(HOME / "python.exe", d / "python.exe")
        self.refused("runtime_dll_unpinned", p.inspect_home, d, "python.exe")

    def test_not_pe_and_packaged_image(self):
        d = self.dir()
        (d / "python.exe").write_bytes(b"@echo off\r\n")
        self.refused("not_pe", p.inspect_home, d, "python.exe")
        body = {"sha256": [p.sha(b"@echo off\r\n")]}
        fake = d.parent / "denied.json"
        fake.write_text(json.dumps(body))
        original, p.DENIED = p.DENIED, fake
        try:
            self.refused("packaged_image", p.inspect_home, d, "python.exe")
        finally:
            p.DENIED = original

    def test_trust_record_detects_change(self):
        d = self.dir() / "h"
        shutil.copytree(HOME, d)
        raw = p.pretty({**p.inspect_home(d, "python.exe"), "provenance": "control"})
        t = self.dir() / "t.json"
        t.write_bytes(raw)
        self.assertEqual(p.load_trust(t, p.sha(raw))["provenance"], "control")
        self.refused("digest_mismatch", p.load_trust, t, "0" * 64)
        (d / "version.dll").write_bytes(b"planted")
        self.refused("not_pe", p.load_trust, t, p.sha(raw))
        (d / "version.dll").unlink()
        (d / "extra.txt").write_bytes(b"x")
        self.refused("home_changed", p.load_trust, t, p.sha(raw))


class LiveGate(Base):
    def test_real_312_is_rejected(self):
        self.refused("version_rejected", p.run_worker, HOME / "python.exe", p.PY25, CONTROL_FLAGS)

    def test_renamed_312_passes_static_gate_and_fails_probe(self):
        d = self.dir()
        exe = (HOME / "python.exe").read_bytes()
        self.assertEqual(exe.count(b"python312.dll"), 1)
        shutil.copytree(HOME, d / "h")
        (d / "h/python.exe").write_bytes(exe.replace(b"python312.dll", b"python25.dll\0"))
        (d / "h/python312.dll").rename(d / "h/python25.dll")
        rc, r = cli(
            "pin", "--home", d / "h", "--provenance", "renamed 3.12 control", "--output", d / "t.json"
        )
        self.assertEqual(rc, 0, r)
        rc, probe = cli("probe", "--trust", d / "t.json", "--trust-sha256", r["trust_sha256"])
        self.assertEqual((rc, probe["refused"]), (2, "version_rejected"), probe)
        path, digest = request(d / "r", b"x = 1\n")
        rc, c = cli("pin", "--home", d / "h", "--provenance", "again", "--output", d / "t2.json")
        self.assertEqual(rc, 0, c)
        rc, c = cli(
            "compile",
            "--trust",
            d / "t2.json",
            "--trust-sha256",
            c["trust_sha256"],
            "--request",
            path,
            "--request-sha256",
            digest,
            "--output",
            d / "out",
        )
        self.assertEqual((rc, c["refused"]), (2, "version_rejected"), c)
        self.assertFalse((d / "out").exists() or (d / "out.partial").exists())

    def test_each_probe_field(self):
        good = {**p.PY25, "version": "2.5.4"}
        p.accept(good, p.PY25)
        for v in ("2.4.4", "2.6.0", "2.7.18", "2.50.1", "3.12.4", "2.5.4\n"):
            self.refused("version_rejected", p.accept, {**good, "version": v}, p.PY25)
        self.refused("version_rejected", p.accept, {**good, "magic": "a9f20d0a"}, p.PY25)
        for k, v in (
            ("release", "beta"),
            ("build", "Stackless"),
            ("marshal", "1"),
            ("debug", "False"),
            ("maxunicode", "1114111"),
            ("file_modules", "warnings"),
            ("banned", "_socket"),
        ):
            self.refused("interpreter_rejected", p.accept, {**good, k: v}, p.PY25)


class Confinement(Base):
    """Launch mechanics under 3.12."""

    def control(self, source, filename="/pkg/m0.py"):
        facts, *_ = p.run_worker(
            HOME / "python.exe", {**CONTROL, "file_modules": p.re.compile("")}, CONTROL_FLAGS
        )
        return p.run_worker(
            HOME / "python.exe",
            {**CONTROL, "file_modules": facts["file_modules"]},
            CONTROL_FLAGS,
            source,
            filename,
        )

    def test_source_is_compiled_not_executed(self):
        marker = self.dir() / "ran"
        source = f'open({str(marker)!r}, "w").close()\nraise SystemExit(9)\n'.encode()
        _, result, payload, _ = self.control(source)
        self.assertEqual(result["status"], "compiled")
        self.assertIn(b"/pkg/m0.py", payload)
        self.assertFalse(marker.exists())
        exec(compile(source.replace(b"raise SystemExit(9)", b""), "positive control", "exec"))
        self.assertTrue(marker.exists())

    def test_backslash_label_survives_the_command_line(self):
        name = "entities/client\\Bitcasters\\m0.py"
        self.assertIn(name.encode(), self.control(b"x = 1\n", name)[2])

    def test_syntax_error_is_reported(self):
        _, result, payload, _ = self.control(b"x = 1\ny = = 2\n")
        self.assertEqual((result["status"], result["line"], payload), ("syntax_error", "2", None))

    def script(self, text):
        d = self.dir()
        (d / "s.py").write_text(text)
        return p.launch(HOME / "python.exe", CONTROL_FLAGS, d / "s.py", [], d)[0]

    def test_child_process_blocked(self):
        text = (
            'import nt, sys\ntry:\n nt.spawnv(0, sys.executable, [sys.executable, "-S", "-c", "0"])\n'
            ' print("spawned")\nexcept OSError as e:\n print("blocked")\n'
        )
        self.assertEqual(self.script(text), ["blocked"])

    def test_environment_is_minimal(self):
        out = self.script('import nt\nprint(",".join(sorted(k for k in nt.environ)))\n')
        self.assertEqual(set(out[0].upper().split(",")), {"PATH", "SYSTEMROOT", "TEMP", "TMP"})

    def test_memory_and_time_limits(self):
        self.refused("launch_failed", self.script, "x = bytearray(1 << 30)\n")
        original, p.WALL_SECONDS = p.WALL_SECONDS, 1
        try:
            t = time.monotonic()
            self.refused("timeout", self.script, "while True: pass\n")
            self.assertLess(time.monotonic() - t, 5)
        finally:
            p.WALL_SECONDS = original


class Requests(Base):
    def test_accepts_and_normalizes(self):
        path, digest = request(self.dir() / "r", b"a = 1\r\nb = 2", b"c = 3\n")
        self.assertEqual([t for _, t in p.load_request(path, digest)], [b"a = 1\nb = 2\n", b"c = 3\n"])
        self.assertEqual(
            cli("check", "--request", path, "--request-sha256", digest), (0, {"modules": 2, "compiled": 0})
        )

    def test_refusals(self):
        ok = b"x = 1\n"
        for want, args, changes in (
            ("source_not_ascii", (b'x = "\xc3\xa9"\n',), {}),
            ("source_not_ascii", (b"x\0\n",), {}),
            ("coding_declaration", (b"# -*- coding: rot13 -*-\n",), {}),
            ("coding_declaration", (b"#\r# vim: set fileencoding=x :\n",), {}),
            ("bad_module_name", (ok,), {"module": "../m"}),
            ("bad_module_name", (ok,), {"module": "a/NUL"}),
            ("bad_module_name", (ok,), {"module": "C:/m"}),
            ("duplicate_module", (ok, ok), {"module": "pkg/M"}),
            ("bad_co_filename", (ok,), {"co_filename": "a b"}),
            ("bad_mtime", (ok,), {"mtime": -1}),
            ("bad_mtime", (ok,), {"mtime": True}),
            ("source_changed", (ok,), {"sha256": "0" * 64}),
            ("bad_request", (ok,), {"command": "x"}),
            ("bad_request", (), {}),
        ):
            with self.subTest(want=want, changes=changes, args=args):
                self.refused(want, p.load_request, *request(self.dir() / "r", *args, **changes))
        path, _ = request(self.dir() / "r", ok)
        self.refused("digest_mismatch", p.load_request, path, "0" * 64)


class Output(Base):
    entry = {"module": "pkg/m0", "co_filename": "/pkg/m0.py", "mtime": 1229384138}

    def test_header_and_nested_names(self):
        inner = code(b"/pkg/m0.py", (b"N",))
        pyc, count = p.assemble(
            self.entry,
            code(b"/pkg/m0.py", (inner, b"g" + bytes(8), b"l" + struct.pack("<i2H", -2, 1, 2)), True),
        )
        self.assertEqual((pyc[:8].hex(), count), ("b3f20d0acae94649", 2))

    def test_damaged_output(self):
        good = code(b"/pkg/m0.py", (b"N",))
        for cut in range(len(good)):
            self.refused("bad_marshal", p.scan_code, good[:cut])
        self.refused("bad_marshal", p.scan_code, good + b"N")
        self.refused("bad_marshal", p.scan_code, b"\xe3" + good[1:])
        self.refused(
            "wrong_co_filename", p.assemble, self.entry, code(b"/pkg/m0.py", (code(b"/other.py", (b"N",)),))
        )

    def test_publish_is_all_or_nothing(self):
        d = self.dir()
        p.publish(d / "out", {"pkg/m0.pyc.bin": b"data"}, {"a": 1})
        self.assertEqual((d / "out/pkg/m0.pyc.bin").read_bytes(), b"data")
        (d / "two.partial").mkdir()
        with self.assertRaises(FileExistsError):
            p.publish(d / "two", {}, {})
        self.assertFalse((d / "two").exists())


if __name__ == "__main__":
    unittest.main()
