"""Negative controls for inventory.py. Changes are made to in-memory copies or temp files.

python -I -B test_inventory.py REPO
"""

import copy
import dataclasses
import json
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools/py25"))
import inventory as inv

ACCOUNT = "entities/client/Account.pyc"
AVATAR = "entities/client/Avatar.pyc"
PYC = f"{inv.ROOT}/{ACCOUNT}"
TEXT = f"{inv.EXPORT}/candidates/entities/client/%s.py.txt"
STALE = f"{inv.EXPORT}/unverified/entities/client/Bitcasters/CharacterModel.py.txt"


class Joins(unittest.TestCase):
    def rejects(self, message, changes, drop=()):
        """Re-pin the changed evidence, so the join itself has to catch the fault."""
        files = {k: v for k, v in {**SNAP.files, **changes}.items() if k not in drop}
        pins = {k: inv.sha256(files[k]) for k in SNAP.pins}
        with self.assertRaisesRegex(inv.InventoryError, message):
            inv.build(dataclasses.replace(SNAP, files=files, pins=pins))

    def edited(self, name, change):
        value = json.loads(SNAP.files[name])
        change(value)
        return {name: json.dumps(value).encode()}

    def tsv(self, *swaps):
        data = SNAP.files[inv.SELECTION]
        for old, new in swaps:
            self.assertIn(old.encode(), data)
            data = data.replace(old.encode(), new.encode())
        return {inv.SELECTION: data}

    def test_unpinned_evidence_change(self):
        for name in SNAP.pins:
            files = {**SNAP.files, name: SNAP.files[name] + b"\n"}
            with self.subTest(name), self.assertRaisesRegex(inv.InventoryError, "evidence hash mismatch"):
                inv.build(dataclasses.replace(SNAP, files=files))

    def test_module_set(self):
        self.rejects("worktree module set.*missing.*Account", {}, drop=[PYC])
        self.rejects("worktree module set.*extra.*Added", {f"{inv.ROOT}/entities/client/Added.pyc": b""})
        line = next(row for row in SNAP.files[inv.SELECTION].splitlines(True) if row.startswith(ACCOUNT.encode()))
        self.rejects("selection module set", {inv.SELECTION: SNAP.files[inv.SELECTION].replace(line, b"")})
        self.rejects("duplicate module", {inv.SELECTION: SNAP.files[inv.SELECTION] + line})
        self.rejects(
            "duplicate module",
            {inv.SELECTION: SNAP.files[inv.SELECTION] + line.replace(b"Account", b"ACCOUNT")},
        )

    def test_candidate_set(self):
        self.rejects("candidate file set", {}, drop=[TEXT % "Account"])
        self.rejects("candidate file set", {TEXT % "Added": b""})

    def test_changed_pyc(self):
        old = SNAP.files[PYC]
        new = old[:-1] + bytes([old[-1] ^ 1])
        self.rejects("pyc SHA-256 disagrees", {PYC: new})
        # Every recorded identity follows the change; only the Git tree still disagrees.
        swap = (inv.sha256(old), inv.sha256(new)), (inv.git_blob(old), inv.git_blob(new))
        changes = {PYC: new}
        for name in (inv.SELECTION, inv.MODULES, inv.EXPORTED):
            data = SNAP.files[name]
            for a, b in swap:
                data = data.replace(a.encode(), b.encode())
            changes[name] = data
        self.rejects("pyc blob disagrees", changes)

    def test_wrong_magic_even_if_git_agrees(self):
        old = SNAP.files[PYC]
        new = bytes.fromhex("03f30d0a") + old[4:]
        files = {**SNAP.files, PYC: new}
        for name in (inv.SELECTION, inv.MODULES, inv.EXPORTED):
            for a, b in ((inv.sha256(old), inv.sha256(new)), (inv.git_blob(old), inv.git_blob(new))):
                files[name] = files[name].replace(a.encode(), b.encode())
        trees = copy.deepcopy(SNAP.trees)
        trees[inv.REVISION][ACCOUNT] = inv.git_blob(new)
        pins = {k: inv.sha256(files[k]) for k in SNAP.pins}
        with self.assertRaisesRegex(inv.InventoryError, "magic 62131"):
            inv.build(inv.Snapshot(files, trees, pins))

    def test_swapped_candidates(self):
        a, b = TEXT % "Account", TEXT % "Avatar"
        swapped = {a: SNAP.files[b], b: SNAP.files[a]}
        self.rejects("source SHA-256 disagrees", swapped)
        # Records for both modules follow the swap, so only the source commit's paths disagree.
        ids = [(f(SNAP.files[a]), f(SNAP.files[b])) for f in (inv.sha256, inv.git_blob)]
        for name in (inv.SELECTION, inv.EXPORTED):
            data = SNAP.files[name]
            for x, y in ids:
                data = (
                    data.replace(x.encode(), b"#").replace(y.encode(), x.encode()).replace(b"#", y.encode())
                )
            swapped[name] = data
        self.rejects("source blob disagrees", swapped)

    def test_invented_compiler_result(self):
        for word in ("PASSED", "FAILED", ""):
            self.rejects("unsupported compiler status", self.tsv(("NOT_TESTED", word)))
        self.rejects(
            "compiled result",
            self.edited(inv.COMPARISON, lambda c: c.update(bytecode_equivalence="PASSED")),
        )

    def test_stale_module_relabelled(self):
        def relabel(document):
            for module in document["modules"]:
                if module["static_comparison"] == inv.STALE:
                    module["static_comparison"] = inv.HEURISTIC[0]

        self.rejects(
            "unexpected heuristic verdict",
            {**self.tsv((inv.STALE, inv.HEURISTIC[0])), **self.edited(inv.EXPORTED, relabel)},
        )
        self.rejects("heuristic verdict disagrees", self.tsv((inv.STALE, inv.HEURISTIC[0])))

    def test_correction_lineage(self):
        derived = SNAP.files[inv.DERIVED]
        self.rejects("not the ledger applied", {inv.DERIVED: SNAP.files[STALE]})
        self.rejects("not the ledger applied", {inv.DERIVED: derived.replace(b"0.1", b"0.2")})
        self.rejects("not the ledger applied", self.edited(inv.LEDGER, lambda d: d["edits"].pop()))
        self.rejects(
            "preimage",
            self.edited(
                inv.LEDGER, lambda d: d["edits"][0].update(byte_start=d["edits"][0]["byte_start"] + 1)
            ),
        )
        self.rejects("overlap", self.edited(inv.LEDGER, lambda d: d["edits"].append(d["edits"][0])))
        self.rejects(
            "ledger new identity",
            self.edited(inv.LEDGER, lambda d: d["inputs"].update(new=d["inputs"]["old"])),
        )
        self.rejects(
            "describes other inputs",
            self.edited(inv.COMPARISON, lambda c: c.update(derived_sha256=c["source_sha256"])),
        )
        self.rejects(
            "no heuristic match", self.edited(inv.COMPARISON, lambda c: c.update(derived=c["archive"]))
        )


class Manifest(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.folder = Path(folder.name).resolve()

    def write(self, data):
        path = self.folder / "m.json"
        path.write_bytes(data)
        return path, inv.sha256(data)

    def rejects(self, message, change):
        document = json.loads(DATA)
        change({(r["module"], r["role"]): r for r in document["rows"]}, document)
        document["counts"] = inv.count(document["rows"])
        with self.assertRaisesRegex(inv.InventoryError, message):
            inv.load(*self.write(json.dumps(document).encode()))

    def test_repinned_tampering(self):
        stale, fixed = [(inv.CHARACTER, r) for r in ("archived_stale", "derived_correction")]
        plain = (ACCOUNT, "archived_candidate")
        self.rejects("exactly one selected", lambda r, d: r[stale].update(selected=True))
        self.rejects("exactly one selected", lambda r, d: r[fixed].update(selected=False))
        self.rejects(
            "role and selection",
            lambda r, d: (r[stale].update(selected=True), r[fixed].update(selected=False)),
        )
        self.rejects("compiler status", lambda r, d: r[plain].update(compiler_status="PASSED"))
        self.rejects("compiler status", lambda r, d: r[fixed].update(compiler_status="PASSED"))
        self.rejects("derivation flag", lambda r, d: r[fixed].update(flags=[]))
        self.rejects("lineage steps", lambda r, d: r[fixed]["lineage"].pop())
        self.rejects("lineage is broken", lambda r, d: r[fixed]["lineage"][1].update(input_sha256="0" * 64))
        self.rejects("end of its lineage", lambda r, d: r[plain].update(candidate=r[fixed]["candidate"]))
        self.rejects("wrong role", lambda r, d: r[plain].update(role="derived_correction"))
        self.rejects("not 107 rows", lambda r, d: d["rows"].remove(r[plain]))

    def test_wrong_pin(self):
        path, digest = self.write(DATA)
        with self.assertRaisesRegex(inv.InventoryError, "manifest hash mismatch"):
            inv.load(path, digest[::-1])

    def test_rows_are_read_only_and_correction_is_separate(self):
        rows = inv.load(*self.write(DATA))
        with self.assertRaises(TypeError):
            rows[0]["pyc"]["sha256"] = "0"
        with self.assertRaises(TypeError):
            rows[0]["lineage"][0]["sha256"] = "0"
        self.assertEqual([r["role"] for r in inv.select(rows, [inv.CHARACTER])], ["derived_correction"])
        self.assertEqual(
            {r["role"] for r in inv.select(rows, [inv.CHARACTER], True)},
            {"archived_stale", "derived_correction"},
        )
        with self.assertRaisesRegex(inv.InventoryError, "unknown module"):
            inv.select(rows, ["entities/client/BWPersonalityOG.pyc"])

    def test_late_file_change(self):
        row = next(r for r in inv.load(*self.write(DATA)) if r["module"] == ACCOUNT)
        for key in ("pyc", "candidate"):
            path = self.folder / row[key]["path"]
            path.parent.mkdir(parents=True)
            path.write_bytes(SNAP.files[row[key]["path"]])
        inv.read_pair(self.folder, row)
        path.write_bytes(path.read_bytes() + b"\n")
        with self.assertRaisesRegex(inv.InventoryError, "candidate changed"):
            inv.read_pair(self.folder, row)
        path.rename(path.with_name("ACCOUNT.py.txt"))
        with self.assertRaises((inv.InventoryError, FileNotFoundError)):
            inv.read_pair(self.folder, row)

    def test_build_is_repeatable(self):
        self.assertEqual(inv.build(inv.capture(REPO)), DATA)


if __name__ == "__main__":
    REPO = Path(sys.argv.pop(1))
    SNAP = inv.capture(REPO)
    DATA = inv.build(SNAP)
    unittest.main()
