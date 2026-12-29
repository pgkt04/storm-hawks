"""Isolated cache tests. Contents are inert sentinels, not C++, objects or emitter code."""
import contextlib
from dataclasses import replace
import io
import json
import os
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
from pilot_cache import Pilot, canonical, main, sha
sys.path.pop(0)

SCRATCH = None


def snapshot(folder):
    return {p.name: (sha(p.read_bytes()), p.stat().st_mtime_ns, p.stat().st_ino)
            for p in folder.iterdir()}


class CacheTests(unittest.TestCase):
    def setUp(self):
        td = tempfile.TemporaryDirectory(dir=SCRATCH)
        self.addCleanup(td.cleanup)
        self.root = Path(td.name)
        self.stage = self.root / "stage"
        self.stage.mkdir()
        self.out = self.root / "published"
        self.cache = Pilot(self.root / "emitter", self.root / "pilot.json", None, self.out,
                           "sample", toolchain=self.root / "profile.json")
        self.cache.emitter.write_bytes(b"emitter revision A")
        self.image = sha(b"synthetic image")
        self.pilot = {"input": {"sha256": self.image}, "registers": ["reg"], "ops": [1, 2]}
        self.cache.pilot.write_bytes(canonical(self.pilot))
        self.profile = {"compiler": "synthetic-id", "compiler_sha256": sha(b"compiler A"),
                        "environment_sha256": sha(b"SDK A"), "options": ["-DX", "-UX", "-c"]}
        self.cache.toolchain.write_bytes(canonical(self.profile))
        self.runtime = self.root / "pcode_runtime.hpp"
        self.runtime.write_bytes(b"runtime A")
        (self.root / "int_ops.hpp").write_bytes(b'#include "pcode_runtime.hpp"\nops A')
        (self.stage / "sample.hpp").write_bytes(b'#include "../int_ops.hpp"\nbody A')
        (self.stage / "sample_probe.cpp").write_bytes(b'#include "sample.hpp"\nprobe A')
        (self.stage / "sample.obj").write_bytes(b"synthetic artifact A")
        self.info = {"pilot_sha256": sha(self.cache.pilot.read_bytes()),
                     "registers_sha256": None, "image_sha256": self.image}
        (self.stage / "coverage.json").write_bytes(canonical(self.info))

    def receipt(self, step):
        job = self.cache.plan()[step]
        return {"key": job["key"], "artifacts": {name: sha((self.stage / name).read_bytes())
                                                for name in job["outputs"]}}

    def publish(self, step):
        return self.cache.publish(step, self.stage, self.receipt(step))

    def prime(self):
        self.publish("emit")
        self.publish("object")
        self.actions("reuse", "reuse")

    def actions(self, emit, obj):
        p = self.cache.plan()
        self.assertEqual((p["emit"]["action"], p["object"]["action"]), (emit, obj))
        return p

    def test_cold_then_identical_no_write_including_records(self):
        self.actions("rebuild", "defer")
        self.assertFalse(self.out.exists())
        self.prime()
        for p in self.out.iterdir():
            os.utime(p, (1000000000, 1000000000))
        before = snapshot(self.out)
        for step in ("emit", "object"):
            self.assertEqual(self.publish(step)["written"], [])
        self.assertEqual(snapshot(self.out), before)

    def test_stale_body_same_size_same_timestamp_is_not_a_hit(self):
        self.prime()
        body = self.out / "sample.hpp"
        old = body.stat()
        body.write_bytes(body.read_bytes().replace(b"body A", b"body B"))
        os.utime(body, ns=(old.st_atime_ns, old.st_mtime_ns))
        p = self.actions("rebuild", "defer")
        self.assertIn("stale: sample.hpp", p["emit"]["reasons"])
        self.assertEqual(self.publish("emit")["written"], [body.name])
        self.actions("reuse", "reuse")

    def test_each_missing_output_and_changed_object(self):
        self.prime()
        for step, actions in [("emit", ("rebuild", "defer")), ("object", ("reuse", "rebuild"))]:
            for name in self.cache.plan()[step]["outputs"]:
                with self.subTest(name=name):
                    (self.out / name).unlink()
                    self.assertIn("missing: " + name, self.actions(*actions)[step]["reasons"])
                    self.assertEqual(self.publish(step)["written"], [name])
        (self.out / "sample.obj").write_bytes(b"stale artifact")
        self.actions("reuse", "rebuild")

    def test_compiler_identity_binary_environment_and_ordered_options(self):
        self.prime()
        for k, value in [("compiler", "other target"), ("compiler_sha256", sha(b"compiler B")),
                         ("environment_sha256", sha(b"SDK B")), ("options", ["-UX", "-DX", "-c"])]:
            with self.subTest(changed=k):
                self.cache.toolchain.write_bytes(canonical({**self.profile, k: value}))
                result = self.actions("reuse", "rebuild")
                self.assertEqual(result["object"]["reasons"], ["dependency: " + k])
        self.cache.toolchain.write_bytes(canonical({**self.profile, "unknown_flag": "changed"}))
        with self.assertRaisesRegex(ValueError, "expected only compiler"):
            self.cache.plan()
        self.cache.toolchain.write_bytes(canonical({"compiler": "name only"}))
        self.actions("reuse", "blocked")

    def test_external_runtime_and_declared_transitive_headers(self):
        self.prime()
        old = self.receipt("object")
        self.runtime.write_bytes(b"runtime B")
        self.actions("reuse", "rebuild")
        with self.assertRaisesRegex(ValueError, "stale producer key"):
            self.cache.publish("object", self.stage, old)
        self.runtime.write_bytes(b'#include "flags.hpp"')
        with self.assertRaisesRegex(ValueError, "undeclared local include"):
            self.cache.plan()
        self.cache = replace(self.cache, headers=("flags.hpp",))
        with self.assertRaises(FileNotFoundError):
            self.cache.plan()
        flags = self.root / "flags.hpp"
        flags.write_bytes(b"flags A")
        self.publish("object")
        flags.write_bytes(b"flags B")
        self.actions("reuse", "rebuild")

    def test_w1_bundled_runtime_and_external_registers(self):
        regs = self.root / "registers"
        regs.write_bytes(b"external A")
        self.cache = replace(self.cache, bundled=True, registers=regs)
        self.info["registers_sha256"] = sha(regs.read_bytes())
        (self.stage / "coverage.json").write_bytes(canonical(self.info))
        (self.stage / "sample.hpp").write_bytes(b'#include "pcode_runtime.hpp"\nbody A')
        (self.stage / "pcode_runtime.hpp").write_bytes(self.runtime.read_bytes())
        self.prime()
        self.runtime.write_bytes(b"runtime B")
        self.actions("rebuild", "defer")
        with self.assertRaisesRegex(ValueError, "staged runtime"):
            self.publish("emit")
        (self.stage / "pcode_runtime.hpp").write_bytes(self.runtime.read_bytes())
        self.publish("emit")
        self.actions("reuse", "rebuild")
        regs.write_bytes(b"external B")
        self.actions("rebuild", "defer")

    def test_input_changes_and_old_receipt_are_not_admissible(self):
        self.prime()
        old = self.receipt("emit")
        self.cache.pilot.write_bytes(canonical({**self.pilot, "ops": [2, 1]}))
        self.actions("rebuild", "defer")
        with self.assertRaisesRegex(ValueError, "stale producer key"):
            self.cache.publish("emit", self.stage, old)
        with self.assertRaisesRegex(ValueError, "coverage does not identify"):
            self.publish("emit")

    def test_generator_change_but_identical_code_spares_object(self):
        self.prime()
        self.cache.emitter.write_bytes(b"emitter revision B")
        self.actions("rebuild", "defer")
        self.assertEqual(self.publish("emit")["written"], [".pilot-emit.json"])
        self.actions("reuse", "reuse")
        self.cache = replace(self.cache, emit_options=("--labels",))
        self.actions("rebuild", "defer")
        (self.stage / "coverage.json").write_bytes(canonical({**self.info, "label": "new"}))
        self.publish("emit")
        self.actions("reuse", "reuse")
        self.cache.emitter.write_bytes(b"emitter revision C")
        (self.stage / "sample.hpp").write_bytes(b"changed body")
        self.publish("emit")
        self.actions("reuse", "rebuild")

    def test_same_key_conflicting_body_refused_even_with_new_digest(self):
        self.prime()
        before = snapshot(self.out)
        (self.stage / "sample.hpp").write_bytes(b"unexplained different body")
        with self.assertRaisesRegex(ValueError, "conflicting emission"):
            self.publish("emit")
        self.assertEqual(snapshot(self.out), before)

    def test_validation_precedes_any_write(self):
        self.prime()
        before = snapshot(self.out)
        (self.stage / "sample.hpp").write_bytes(b"changed body")
        receipt = self.receipt("emit")
        (self.stage / "sample_probe.cpp").write_bytes(b"late edit")
        with self.assertRaisesRegex(ValueError, "stale or empty"):
            self.cache.publish("emit", self.stage, receipt)
        del receipt["artifacts"]["sample_probe.cpp"]
        with self.assertRaisesRegex(ValueError, "exactly"):
            self.cache.publish("emit", self.stage, receipt)
        self.assertEqual(snapshot(self.out), before)

    def test_unknown_or_corrupt_cache_never_blessed_implicitly(self):
        self.prime()
        (self.out / ".pilot-object.json").write_bytes(b"{")
        self.actions("reuse", "rebuild")
        (self.out / ".pilot-emit.json").unlink()
        self.actions("rebuild", "defer")

    def test_cli_plan_publish_and_fail_closed_exit_codes(self):
        args = [str(self.cache.emitter), str(self.cache.pilot), "-", str(self.out),
                "--stem", "sample", "--toolchain", str(self.cache.toolchain)]
        with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()):
            self.assertEqual(main(["plan", *args]), 1)
            for step in ("emit", "object"):
                path = self.root / "receipt.json"
                path.write_bytes(canonical(self.receipt(step)))
                self.assertEqual(main(["publish-" + step, *args, "--from-dir", str(self.stage),
                                       "--receipt", str(path)]), 0)
            self.assertEqual(main(["plan", *args]), 0)
            self.runtime.unlink()
            self.assertEqual(main(["plan", *args]), 2)


if __name__ == "__main__":
    SCRATCH = Path(sys.argv.pop(1))
    SCRATCH.mkdir(parents=True, exist_ok=True)
    unittest.main()
