"""Synthetic controls. All fixtures are built in a temporary directory; no game file is opened.

python -I -B test_script_policy.py
"""

import copy
import hashlib
import json
import os
import random
import struct
import sys
import tempfile
import unittest
from ast import literal_eval
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools/offline"))
import script_policy as sp  # noqa: E402

POLICY = sp.load_policy(Path(sp.__file__).with_name("script_policy.json"))
ITEM = {
    "prototype_id": 1,
    "colour1": 0,
    "colour2": 255,
    "condition": 0,
    "socketCode": 1,
    "inventoryLocation": 16,
}
LOOK = {
    k: 0
    for k in (
        "eyeColour",
        "skinColour",
        "hairColour1",
        "hairColour2",
        "clothesColour1",
        "clothesColour2",
        "species",
        "gender",
        "hair",
        "class",
        "clothes",
    )
}
GOOD = {
    "name": "A",
    "class": 0,
    "data": LOOK | {"name": "A"},
    "offline": {"gold": 7, "inventory_bag": [ITEM], "inventory_equipped": []},
}
OK_CONFIG = [
    ("save_login_name", 5, bytes.fromhex("4ebb9e")),
    ("login_name", 1, b""),
    ("sound_flag", 1, b"On"),
]
BPF = b"# note\n{'x': {'name': 'x'}}\n"
BSD = b"{'sheets': {}, 'sprites': {'': {'sheet': '', 'tiles': (1, 1), 'rect': (0, 0, 0, 0)}}}"


def rows(*records):
    return b"".join(repr(r).encode() + b"\n" for r in records)


def packed(fields, index=None, tail=b""):
    head, body = struct.pack("<hI", len(fields), 0x10000000), b""
    for i, (_, kind, d) in enumerate(fields):
        body += d
        head += struct.pack("<hI", index[i] if index else i, len(body) | kind << 28)
    return b"EN\xa1b\0" + b"".join(n.encode() + b"\0" for n, *_ in fields) + b"\0" + head + body + tail


def changed(path, value):
    r = copy.deepcopy(GOOD)
    o = r
    for k in path[:-1]:
        o = o[k]
    o[path[-1]] = value
    return r


class Literals(unittest.TestCase):
    def code(self, b, comments=False):
        with self.assertRaises(sp.Reject) as c:
            sp.literal(b, 1000, 4, 50, comments)
        return c.exception.code

    def test_reject(self):
        for b, code in [
            (b"__import__('os')", "not_a_literal"),
            (b"[].append", "trailing_data"),
            (b"1+1", "trailing_data"),
            (b"'a' 'b'", "trailing_data"),
            (b"u'a'", "not_a_literal"),
            (b"r'a'", "not_a_literal"),
            (b"`1`", "not_a_literal"),
            (b"(1)", "parenthesised_scalar"),
            (b"[1 2]", "separator"),
            (b"[,]", "not_a_literal"),
            (b"010", "not_a_literal"),
            (b"0x10", "not_a_literal"),
            (b"1_0", "not_a_literal"),
            (b"1e999", "not_finite"),
            (b"nan", "not_a_literal"),
            (b"9" * 25, "digits"),
            (b"{'a':1,'a':1}", "duplicate_key"),
            (b"{'\\x61':1,'a':2}", "duplicate_key"),
            (b"{1.0:1}", "key_type"),
            (b"{True:1}", "key_type"),
            (b"[[[[[1]]]]]", "depth"),
            (b"[" + b"1," * 60 + b"]", "nodes"),
            (b"'\\q'", "escape"),
            (b"'\\", "escape"),
            (b"'a", "unterminated_string"),
            (b"'\xff'", "raw_byte_in_string"),
            (b"\xef\xbb\xbf1", "not_a_literal"),
            (b"", "not_a_literal"),
            (b" " * 1001, "size"),
            (b"1 # x", "trailing_data"),
            (b"1\0", "nul"),
            (b"1\r", "lone_cr"),
            (b"[1,\r2]", "lone_cr"),
            (b"1\r\r\n", "lone_cr"),
            (b"1\x1a", "trailing_data"),
        ]:
            with self.subTest(b=b[:20]):
                self.assertEqual(self.code(b), code)

    def test_comments_cannot_change_decoding_or_end_text_mode(self):
        self.assertEqual(sp.literal(b"# plain\r\n1 # end", 99, 1, 9, True), 1)
        for b, code in [
            (b"# -*- coding: utf-7 -*-\n1", "coding_comment"),
            (b"1\n#coding=x", "coding_comment"),
            (b"# \x1a\n1", "raw_byte_in_comment"),
            (b"# \xe9\n1", "raw_byte_in_comment"),
            (b"# \0\n1", "nul"),
        ]:
            with self.subTest(b=b):
                self.assertEqual(self.code(b, True), code)

    def test_mutations_never_widen_the_language(self):
        rng, base, taken = random.Random(913311), rows(GOOD)[:-1], 0
        for _ in range(4000):
            b = bytearray(base)
            b[rng.randrange(len(b))] = rng.choice(b"0123456789'\"\\,:(){}[] -.eLx\n\r#")
            try:
                v = sp.literal(bytes(b), 65536, 4, 4096)
            except sp.Reject:
                continue
            taken += 1
            try:
                self.assertEqual(repr(v), repr(literal_eval(bytes(b).decode())))
            except SyntaxError:
                self.assertIn(b"L", b)  # Python 2 long suffix is the one intended difference
        self.assertGreater(taken, 500)


class Kinds(unittest.TestCase):
    def verdict(self, kind, b):
        r = sp.judge(kind, b, POLICY)
        bad = r if "code" in r else next((x for x in r.get("rows", ()) if "code" in x), {})
        return r["status"], bad.get("code"), bad.get("where")

    def test_accept(self):
        for kind, b in [
            ("player.dat", rows(GOOD)),
            ("player.dat", rows(GOOD).replace(b"\n", b"\r\n")),
            ("offline.txt", b"cave_track"),
            ("offline.txt", b"saharr_test_2\r\n(-165, 0, 365.5)\r\n"),
            ("SHOConfig.xml", packed(OK_CONFIG)),
            ("entities/client/particles.bpf", BPF),
            ("gui/common.bsd", BSD),
        ]:
            with self.subTest(kind=kind):
                self.assertEqual(self.verdict(kind, b), ("accepted", None, None))

    def test_player_conflicts(self):
        other = copy.deepcopy(GOOD) | {"name": "B"}
        for r, code, where in [
            (GOOD | {"gold": 8}, "conflicting_fields", "gold"),
            (GOOD | {"gold": 7.0}, "conflicting_fields", "gold"),
            (GOOD | {"gender": False}, "conflicting_fields", "gender"),
            (GOOD | {"hair": 1, "gold": 8}, "conflicting_fields", "gold,hair"),
            (GOOD | {"gold": 7}, "duplicated_flat_fields", ""),
            (other, "conflicting_fields", "name"),
            (changed(["class"], 1), "conflicting_fields", "class"),
            (changed(["data", "gold"], 9), "conflicting_fields", "gold"),
            (GOOD | {"gold": 8, "zzz": 1}, "conflicting_fields", "gold"),
            (GOOD | {"zzz": 1}, "unknown_field", ""),
            (changed(["data", "gold"], 7), "unknown_field", "data"),
        ]:
            with self.subTest(code=code, where=where):
                self.assertEqual(self.verdict("player.dat", rows(r)), ("rejected", code, where))

    def test_player_bounds(self):
        bag = ["offline", "inventory_bag"]
        for b, code in [
            (rows(changed(["offline", "gold"], -1)), "range"),
            (rows(changed(["offline", "gold"], 1 << 32)), "range"),
            (rows(changed(["offline", "gold"], True)), "type"),
            (rows(changed(["data", "hair"], 1.0)), "type"),
            (rows(changed([*bag, 0, "inventoryLocation"], 15)), "range"),
            (rows(changed([*bag, 0, "prototype_id"], 0)), "enum"),
            (rows(changed(bag, [ITEM, ITEM])), "duplicate_slot"),
            (rows(GOOD, GOOD), "duplicate_name"),
            (rows(GOOD, GOOD | {"gold": 8}), "duplicate_name"),
            (rows(GOOD)[:-1], "unterminated_last_record"),
            (rows(*[GOOD] * 6), "record_count"),
            (b"'A'\n", "type"),
            (b"\n", "not_a_literal"),
            (b"{'name': 'A'}\n", "missing_field"),
        ]:
            with self.subTest(code=code, b=len(b)):
                self.assertEqual(self.verdict("player.dat", b)[:2], ("rejected", code))

    def test_other_kinds(self):
        a, b, c = OK_CONFIG
        for kind, data, code in [
            ("offline.txt", b"", "enum"),
            ("offline.txt", b"\ncave_track", "enum"),
            ("offline.txt", b"cave_track ", "enum"),
            ("offline.txt", b"Cave_Track", "enum"),
            ("offline.txt", b"spaces/cave_track", "enum"),
            ("offline.txt", b"short_track", "enum"),
            ("offline.txt", b"\xef\xbb\xbfcave_track", "enum"),
            ("offline.txt", b"cave_track\r", "lone_cr"),
            ("offline.txt", b'cave_track\nopen("x")', "not_a_literal"),
            ("offline.txt", b"cave_track\n(0, 0, 800)", "outside_space"),
            ("offline.txt", b"cave_track\n(0, 0)", "count"),
            ("offline.txt", b"cave_track\n(0,0,0)\nx", "extra_lines"),
            ("SHOConfig.xml", packed([b, a, c]), "field_order"),
            ("SHOConfig.xml", packed([a, b]), "field_order"),
            ("SHOConfig.xml", packed([a, b, c], [0, 1, 1]), "packed_name_index"),
            ("SHOConfig.xml", packed([a, b, c], [0, 1, -1]), "packed_name_index"),
            ("SHOConfig.xml", packed(OK_CONFIG, tail=b"x"), "packed_trailing"),
            ("SHOConfig.xml", packed(OK_CONFIG)[:-1], "packed_range"),
            ("SHOConfig.xml", packed([a, b, ("sound_flag", 1, b"on")]), "enum"),
            ("SHOConfig.xml", packed([("save_login_name", 4, b"\1"), b, c]), "type"),
            ("SHOConfig.xml", packed([a, b, c, ("sound_flag", 1, b"Off")]), "packed_name_index"),
            ("SHOConfig.xml", b"<root/>", "packed_magic"),
            (
                "entities/client/particles.bpf",
                BPF.replace(b"'name': 'x'", b"'name': 'y'"),
                "conflicting_fields",
            ),
            ("entities/client/particles.bpf", b"#coding: rot13\n" + BPF, "coding_comment"),
            ("gui/common.bsd", BSD.replace(b"'sheet': ''", b"'sheet': 'maps/a'"), "unknown_sheet"),
            ("gui/common.bsd", b"# x\n" + BSD, "not_a_literal"),
        ]:
            with self.subTest(kind=kind, data=data[:30]):
                self.assertEqual(self.verdict(kind, data)[:2], ("rejected", code))


class Files(unittest.TestCase):
    def setUp(self):
        t = tempfile.TemporaryDirectory()
        self.addCleanup(t.cleanup)
        self.base = Path(t.name).resolve()
        self.dev, self.work = self.base / "dev", self.base / "profile"
        self.policy = json.loads(json.dumps(POLICY))
        self.code = {
            "res/entities/client/A.pyc": sp.MAGIC25 + b"\1\0\0\0N",
            "res/entities/client/A.py": b"x = 1\n",
            "res/entities/client/B.pyc": sp.MAGIC25 + b"\2\0\0\0N",
            "big_res_packed/entities/common/Lib/c.pyc": sp.MAGIC25 + b"\3\0\0\0N",
        }
        for rel, b in {**self.code, "res/SHOConfig.xml": packed(OK_CONFIG)}.items():
            self.put(self.dev, rel, b)
        self.policy["inputs"]["res/SHOConfig.xml"]["sha256"] = hashlib.sha256(packed(OK_CONFIG)).hexdigest()
        self.policy["code"] = {k: hashlib.sha256(v).hexdigest() for k, v in self.code.items()}
        self.policy["ambiguities"] = sp.ambiguities(self.code)
        for rel, b in {
            "SHOConfig.xml": packed(OK_CONFIG),
            "entities/client/particles.bpf": BPF,
            "gui/common.bsd": BSD,
            "offline.txt": b"cave_track",
            "player.dat": rows(GOOD),
            "paths.xml": self.paths("../dev/res", "../dev/big_res_packed"),
        }.items():
            self.put(self.work, rel, b)

    @staticmethod
    def put(root, rel, b):
        p = root / rel
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_bytes(b)

    @staticmethod
    def paths(*names):
        return ("<root><Paths>" + "".join(f"<Path>{n}</Path>" for n in names) + "</Paths></root>").encode()

    def profile(self):
        return sp.guarded(sp.profile, self.work, self.dev, self.policy)

    def modules(self, select="bytecode"):
        return sp.guarded(sp.modules, self.dev, self.policy, select)

    def test_profile_accepts_and_never_writes(self):
        before = {p: (p.read_bytes(), p.stat().st_mtime_ns) for p in self.base.rglob("*") if p.is_file()}
        self.assertEqual(self.profile()["status"], "accepted")
        self.assertEqual(self.modules()["status"], "static_match")
        self.assertEqual(
            before, {p: (p.read_bytes(), p.stat().st_mtime_ns) for p in self.base.rglob("*") if p.is_file()}
        )

    def test_config_conflict_between_profile_and_resource_copy(self):
        self.put(self.work, "SHOConfig.xml", packed([*OK_CONFIG[:2], ("sound_flag", 1, b"Off")]))
        r = self.profile()
        self.assertEqual(
            (r["status"], r["files"]["SHOConfig.xml"]["code"], r["files"]["SHOConfig.xml"]["where"]),
            ("rejected", "conflicting_fields", "sound_flag"),
        )

    def test_paths(self):
        a, b = "../dev/res", "../dev/big_res_packed"
        for names, code in [
            ((b, a), "path_order"),
            ((a,), "missing_path"),
            ((a, a), "duplicate_path"),
            ((a, b, a), "duplicate_path"),
            (("../dev/./res", b), "path_alias"),
            (("../dev/x/../res", b), "path_alias"),
            (("../dev/res/", b), "path_alias"),
            (((self.dev / "res").as_posix(), b), "path_alias"),
            (("..", b), "path_outside_pinned_roots"),
            ((".", a, b), "path_outside_pinned_roots"),
            (("../dev/res:x", b), "path_outside_pinned_roots"),
            ((" ../dev/res ", b), "path_outside_pinned_roots"),
            (("&#46;./dev/res", b), "paths_form"),
        ]:
            with self.subTest(names=names):
                self.put(self.work, "paths.xml", self.paths(*names))
                self.assertEqual(self.profile()["files"]["paths.xml"].get("code"), code)
        for raw in (
            b"<!DOCTYPE root>" + self.paths(a, b),
            self.paths(a, b).replace(b"<Path>", b'<Path a="1">'),
            self.paths(a, b) + b"\n<!-- -->",
        ):
            self.put(self.work, "paths.xml", raw)
            self.assertEqual(self.profile()["files"]["paths.xml"].get("code"), "paths_form")

    @unittest.skipUnless(os.name == "nt", "case folding is a Windows rule")
    def test_windows_spelling_aliases(self):
        for name in ("../dev/RES", "..\\dev\\res"):
            self.put(self.work, "paths.xml", self.paths(name, "../dev/big_res_packed"))
            self.assertEqual(self.profile()["files"]["paths.xml"].get("code"), "path_alias")
        os.rename(self.work / "player.dat", self.work / "Player.dat")
        self.assertEqual(self.profile()["code"], "unexpected_profile_entry")

    def test_profile_links_and_extras(self):
        self.put(self.work, "BWPersonality.py", b"")
        self.assertEqual(self.profile()["code"], "unexpected_profile_entry")
        (self.work / "BWPersonality.py").unlink()
        (self.work / "plugins").mkdir()
        self.assertEqual(self.profile()["code"], "unexpected_profile_entry")
        (self.work / "plugins").rmdir()
        os.link(self.work / "player.dat", self.base / "other")
        self.assertEqual(self.profile()["code"], "hard_linked")
        (self.work / "player.dat").unlink()
        self.assertEqual(self.profile()["code"], "missing_or_unreadable")

    @unittest.skipUnless(os.name == "nt", "junctions")
    def test_junctions(self):
        import _winapi

        _winapi.CreateJunction(str(self.work), str(self.base / "alias"))
        self.addCleanup(os.rmdir, self.base / "alias")
        self.assertEqual(
            sp.guarded(sp.profile, self.base / "alias", self.dev, self.policy)["code"],
            "redirected_or_wrong_type",
        )
        real = self.dev / "res/entities/client"
        os.rename(real, self.base / "client")
        _winapi.CreateJunction(str(self.base / "client"), str(real))
        self.addCleanup(os.rmdir, real)
        self.assertEqual(self.modules()["code"], "redirected_or_wrong_type")

    def test_form_is_never_chosen_from_timestamps(self):
        r = self.modules(None)
        self.assertEqual(
            (r["status"], r["selection"], r["ambiguities"]["source_and_bytecode"]),
            ("ambiguous", None, ["A"]),
        )
        os.utime(
            self.dev / "res/entities/client/A.py", (1, 1)
        )  # now equal to the header, so stock 2.5 would use A.pyc
        r = self.modules(None)
        self.assertEqual(
            (r["status"], r["paired_bytecode_older_or_newer_than_source"], r["loaded_form"]),
            ("ambiguous", 0, "unknown"),
        )

    def test_module_changes(self):
        c = "res/entities/client/"
        for rel in (
            c + "B.py",
            c + "A.pyo",
            c + "a.pyw",
            c + "B/__init__.pyc",
            "big_res_packed/entities/client/A.pyc",
            "big_res_packed/entities/common/DLLs/A.pyd",
            c + "site.pth",
        ):
            with self.subTest(rel=rel):
                self.put(self.dev, rel, b"")
                self.assertEqual(self.modules()["code"], "unpinned_code_file")
                (self.dev / rel).unlink()
        for rel, b, code in [
            (c + "A.py", b"x = 2\n", "content_not_pinned"),
            (c + "B.pyc", self.code[c + "A.pyc"], "content_not_pinned"),
            (c + "A.py", b"x = 1\r\n", None),
            (c + "A.py", b"x = 1\r\r\n", "content_not_pinned"),
        ]:
            with self.subTest(rel=rel, b=b):
                old = (self.dev / rel).read_bytes()
                self.put(self.dev, rel, b)
                self.assertEqual(self.modules().get("code"), code)
                self.put(self.dev, rel, old)
        (self.dev / c / "A.py").unlink()
        self.assertEqual(self.modules()["code"], "missing_or_unreadable")

    def test_ambiguity_kinds(self):
        c, lib = "res/entities/client/", "big_res_packed/entities/common/Lib/"
        got = sp.ambiguities(
            [
                c + "A.py",
                c + "A.pyc",
                c + "User.pyc",
                lib + "user.pyc",
                c + "P.pyc",
                c + "P/__init__.pyc",
                c + "copy.pyc",
                lib + "copy.pyc",
                c + "old.py",
                lib + "w.pyc",
                lib + "w.pyw",
                c + "n.txt",
            ]
        )
        self.assertEqual(
            got,
            {
                "source_and_bytecode": ["A"],
                "source_only": ["old"],
                "several_candidates": ["P", "copy", "w"],
                "case_only": [["User", "user"]],
            },
        )

    def test_policy_pin(self):
        p = self.base / "policy.json"
        p.write_bytes(
            Path(sp.__file__)
            .with_name("script_policy.json")
            .read_bytes()
            .replace(b"4294967295", b"4294967296")
        )
        with self.assertRaises(sp.Blocked) as c:
            sp.load_policy(p)
        self.assertEqual(c.exception.code, "policy_not_pinned")


if __name__ == "__main__":
    unittest.main()
