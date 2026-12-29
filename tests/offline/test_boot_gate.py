"""Offline gate controls. The test varies inquiries and expected evidence, never image bytes."""

from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools/offline"))
import boot_gate as gate


class Controls(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        report = gate.analyze(REPO)
        cls.rows = report["checkpoints"]
        cls.proofs = report["instructions"]
        cls.decoder = gate.capstone.Cs(gate.capstone.CS_ARCH_X86, gate.capstone.CS_MODE_32)
        path, sha = gate.FILES["sho"]
        cls.sho = gate.View("sho", gate.pinned(REPO / path, sha))

    def query(self, *items):
        return gate._classify(self.rows, items)

    def test_no_later_milestone_after_denial(self):
        q = self.query("sho:426650", "sho:42679c", "event:100132e4")
        self.assertEqual([r["decision"] for r in q["decisions"]], ["reached", "gated"])
        self.assertEqual((q["decision"], q["unexamined"]), ("gated", 1))
        self.assertIsNone(q["runtime_reached"])
        self.assertFalse(q["host_dispatch_allowed"])
        self.assertFalse(q["launch_authorized"])

    def test_unsupported_virtual_dispatch_stops_too(self):
        q = self.query("event:10015e93", "event:1001628e")
        self.assertEqual((q["decision"], q["unexamined"]), ("unsupported", 1))
        self.assertEqual(q["decisions"][0]["id"], "plugins.scan_dispatch")

    def test_review_markers_and_interior_addresses_are_not_aliases(self):
        for token in (
            "sho:426651",
            "sho:7cc049",
            "core:1001628e",
            "event:10002efe",
            "sho:100000000",
            "1001628e",
            "sho:0x4z",
            "sho:４２６６５０",
        ):
            with self.subTest(token=token):
                q = self.query(token, "sho:426650")
                self.assertEqual(
                    (q["decision"], q["unexamined"], q["decisions"][0]["id"]), ("unsupported", 1, None)
                )
        self.assertEqual(self.query("event:1001628e")["decision"], "gated")
        self.assertEqual(self.query("core:10002efe")["decision"], "gated")

    def test_both_broadcasts_get_distinct_provenance(self):
        self.assertEqual(self.query("sho:7cc05d")["decisions"][0]["id"], "logger.broadcast")
        self.assertEqual(self.query("sho:48faf7")["decisions"][0]["id"], "discovery.query")
        self.assertEqual(self.proofs["sho:0x7c05b7"]["pushed_literal"]["value"], "message_logger")
        self.assertEqual(self.proofs["sho:0x48c4a7"]["pushed_literal"]["value"], "LoginInterface")
        self.assertEqual(self.query("sho:7b39b8")["decisions"][0]["id"], "shared.sendto")

    def test_teardown_not_an_exemption(self):
        for at in ("sho:7b3e39", "sho:7b3e47", "sho:7b3ea4", "sho:490040", "sho:48ff56", "core:10002fd2"):
            with self.subTest(at=at):
                self.assertEqual(self.query(at)["decision"], "gated")
        self.assertEqual(self.proofs["core:0x10002fd2"]["import_via_thunk"]["identity"], "WSOCK32.dll!#116")

    def test_evidence_disagreements_fail_closed(self):
        bad_assertions = (
            (0x42679C, {"edge": "0x7bfba1"}),
            (0x420441, {"api": "KERNEL32.dll!createprocessa"}),
            (0x82AD9E, {"api": "WS2_32.dll!#19"}),
            (0x7C05B7, {"literal": "LoginInterface"}),
            (0x7BFBCD, {"offset": 0x7BFBCD}),
        )
        for va, assertion in bad_assertions:
            with self.subTest(va=hex(va), assertion=assertion):
                with self.assertRaisesRegex(ValueError, "disagrees with synthetic expectation"):
                    gate.anchor(self.sho, self.decoder, va, [("synthetic expectation", assertion)])
        with self.assertRaisesRegex(ValueError, "no static evidence"):
            gate.anchor(self.sho, self.decoder, 0x7BFBCD, [])
        # Confusing two known inputs refuses at identity check, not after trying to use the file.
        with self.assertRaisesRegex(ValueError, "identity mismatch"):
            gate.pinned(REPO / gate.FILES["event"][0], gate.FILES["sho"][1])


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: python -I -B test_boot_gate.py REPO")
    REPO = Path(sys.argv.pop()).resolve()
    unittest.main(verbosity=2)
