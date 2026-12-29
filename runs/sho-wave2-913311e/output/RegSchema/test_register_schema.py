"""Synthetic controls for register_schema.py. Reads no game or pilot data."""
import copy
import gzip
import json
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import register_schema as rs

TABLE = [["AH", "register:00000001", 1], ["EAX", "0x0", 4], ["ST0", 0x1100, 10],
         ["AX", 0, 2], ["AL", "0x0", 1], ["ESP", "register:00000010", 4],
         ["ST1", "0x1110", 10], ["XMM0", "0x1200", 16]]
PILOT = {
    "input": {"sha256": "00" * 32, "ghidra": "test", "language": rs.LANGUAGE, "compiler": "test"},
    "registers": [["EAX", "0x0", 4], ["ESP", "0x10", 4]],
    "units": [{"instructions": [
        {"va": "0x1000", "bytes": 3, "mnemonic": "MOV", "ops": [
            {"op": "LOAD", "out": ["register", "0x0", 4], "space": "ram",
             "inputs": [["const", "0x1a1", 8], ["register", "0x10", 4]]}]},
        {"va": "0x1003", "bytes": 1, "mnemonic": "RET", "ops": [
            {"op": "RETURN", "out": None, "inputs": [["register", "0x0", 4]]}]}]}]}
ROWS = [[0x1000, 3, "MOV", [["LOAD", ["register", 0, 4], [["space", "ram", 0],
                                                          ["register", 16, 4]]]]],
        [0x1003, 1, "RET", [["RETURN", None, [["register", 0, 4]]]]]]


def copy_op(out, *inputs, va=0x2000):
    return [va, 1, "T", [["COPY", out, list(inputs)]]]


class Case(unittest.TestCase):
    def rejects(self, code, call, *args):
        with self.assertRaises(rs.SchemaError) as caught:
            call(*args)
        self.assertEqual(caught.exception.code, code, caught.exception)

    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.dir = Path(folder.name)

    def put(self, name, value):
        path = self.dir / name
        path.write_text(json.dumps(value))
        return path

    def stream(self, rows, name="s.gz"):
        path = self.dir / name
        with gzip.open(path, "wt") as out:
            out.writelines(json.dumps(row) + "\n" for row in rows)
        return path


class Tables(Case):
    def test_alias_extents(self):
        rows = {r["name"]: r for r in rs.Schema([("t", TABLE)]).rows()}
        self.assertEqual(rows["AH"]["aliases"], ["AX", "EAX"])
        self.assertEqual((rows["AH"]["root"], rows["AH"]["root_byte"]), ("EAX", 1))
        self.assertEqual(rows["EAX"]["aliases"], ["AX", "AL", "AH"])
        self.assertEqual(rows["ST0"]["aliases"], [])
        self.assertEqual((rows["ST0"]["cpp_type"], rows["XMM0"]["cpp_type"]), ("F80", None))

    def test_ghidra_offsets_are_hex(self):
        self.assertEqual([rs.parse_offset(v, "t") for v in ("register:00000010", "0x10", 16)],
                         [16] * 3)
        for bad in ("10", "register:0x10", "ram:00000010", "0x", -1, True, 1.0, None):
            self.rejects("bad_offset", rs.parse_offset, bad, "t")

    def test_resolution(self):
        schema = rs.Schema([("t", TABLE)])
        for extent, kind, homes in [
                ((0, 2), "exact", ["AX"]), ((2, 2), "part", ["EAX"]), ((1, 2), "part", ["EAX"]),
                ((0x1200, 8), "part", ["XMM0"]), ((2, 4), "spans", ["EAX"]),
                ((0x1100, 32), "spans", ["ST0", "ST1"]), ((0x1108, 4), "spans", ["ST0"]),
                ((0x110A, 6), "unmapped", []), ((4, 4), "unmapped", [])]:
            got, found = schema.resolve(*extent)
            self.assertEqual((got, [schema.names[e] for e in found]), (kind, homes), extent)

    def test_rejected_tables(self):
        for code, *tables in [
                ("crossing_extent", [["A", 0, 4], ["B", 2, 4]]),
                ("duplicate_extent", [["A", 0, 4], ["B", 0, 4]]),
                ("duplicate_extent", [["A", 0, 4]], [["B", "0x0", 4]]),
                ("duplicate_name", [["A", 0, 4], ["A", 0, 4]]),
                ("conflicting_name", [["A", 0, 4]], [["A", 0, 2]]),
                ("bad_size", [["A", 0, 0]]), ("bad_size", [["A", 0, True]]),
                ("bad_extent", [["A", "0xfffffffe", 4]]),
                ("bad_name", [["A; b", 0, 4]]), ("bad_name", [["_A", 0, 4]]),
                ("bad_document", []), ("bad_document", [["A", 0]])]:
            with self.subTest(code, tables=tables):
                self.rejects(code, rs.Schema, [(str(i), t) for i, t in enumerate(tables)])


class Compile(Case):
    def test_order_does_not_matter(self):
        pilot = self.put("p.json", PILOT)
        first = rs.compile_schema([pilot], [self.put("t.json", TABLE)])
        second = rs.compile_schema([pilot], [self.put("t.json", TABLE[::-1])])
        self.assertEqual(first[0]["registers"], second[0]["registers"])
        self.assertEqual(first[1], second[1])

    def test_rejected_pilots(self):
        def change(edit):
            value = copy.deepcopy(PILOT)
            edit(value)
            return value
        insn = lambda p: p["units"][0]["instructions"][0]
        for code, edit in [
                ("unresolved_register", lambda p: p["registers"].pop()),
                ("unresolved_register", lambda p: insn(p)["ops"][0]["out"].__setitem__(2, 2)),
                ("wrong_language", lambda p: p["input"].update(language="x86:LE:64:default")),
                ("indirect_register", lambda p: insn(p)["ops"][0].update(space="register")),
                ("bad_document", lambda p: insn(p)["ops"][0].pop("space")),
                ("bad_order", lambda p: insn(p).update(bytes=4))]:
            with self.subTest(code):
                self.rejects(code, rs.compile_schema, [self.put("p.json", change(edit))], [])
        # A wider table elsewhere must not hide a hole in the pilot's own table.
        hole = self.put("p.json", change(lambda p: p["registers"].pop()))
        self.rejects("unresolved_register", rs.compile_schema, [hole], [self.put("t.json", TABLE)])
        other = self.put("q.json", change(lambda p: p["input"].update(sha256="11" * 32)))
        self.rejects("input_mismatch", rs.compile_schema, [self.put("p.json", PILOT), other], [])


class Stream(Case):
    def setUp(self):
        super().setUp()
        self.pilot = self.put("p.json", PILOT)
        document, _ = rs.compile_schema([self.pilot], [self.put("t.json", TABLE)])
        self.schema = self.put("schema.json", document)

    def scan(self, rows, pilots=()):
        return rs.scan_stream(self.schema, self.stream(rows), pilots)

    def test_pilot_rows_match_export_rows(self):
        self.assertEqual(rs.pilot_rows(PILOT, "p"), ROWS)
        report = self.scan(ROWS, [self.pilot])
        self.assertEqual((report["status"], report["pilot_instructions_matched"]), ("complete", 2))
        sites = {tuple(e["registers"]): (e["reads"], e["writes"]) for e in report["extents"]}
        self.assertEqual(sites, {("EAX",): (1, 1), ("ESP",): (1, 0)})
        changed = copy.deepcopy(ROWS)
        changed[0][3][0][1][1] = 16
        self.rejects("pilot_mismatch", self.scan, changed, [self.pilot])
        self.rejects("pilot_missing", self.scan, ROWS[:1], [self.pilot])

    def test_gaps_are_reported_not_dropped(self):
        report = self.scan([copy_op(["register", 2, 2], ["register", 0x1100, 32]),
                            copy_op(["register", 0x300, 4], ["register", 0x300, 4], va=0x2001)])
        self.assertEqual(report["status"], "incomplete")
        self.assertEqual({k: v["sites"] for k, v in report["totals"].items()},
                         {"exact": 0, "part": 1, "spans": 1, "unmapped": 2})
        part = report["extents"][0]
        self.assertEqual((part["registers"], part["register_byte"]), (["EAX"], 2))

    def test_rejected_streams(self):
        good = ["register", 0, 4]
        load = lambda space: [0x2000, 1, "T", [["LOAD", good, [space, good]]]]
        for code, rows in [
                ("bad_order", ROWS[::-1]), ("bad_order", [ROWS[0], copy_op(good, va=0x1002)]),
                ("bad_row", [ROWS[0][:3]]), ("bad_row", [[0x1000, 16, "T", []]]),
                ("bad_op", [[0x1000, 1, "T", [["COPY", good]]]]),
                ("bad_node", [copy_op(["register", "0x0", 4])]), ("bad_node", [copy_op(["register", 0, True])]),
                ("bad_node", [copy_op(["const", 0, 4])]), ("bad_node", [copy_op(["register", -1, 4])]),
                ("unknown_space", [copy_op(["stack", 0, 4])]), ("unknown_space", [load(["space", "io", 0])]),
                ("bad_space_operand", [load(["const", 0x1A1, 4])]),
                ("indirect_register", [load(["space", "register", 0])]),
                ("bad_extent", [copy_op(["register", 0xFFFFFFFE, 4])]), ("bad_stream", [])]:
            with self.subTest(code, rows=rows):
                self.rejects(code, self.scan, rows)

    def test_damaged_files(self):
        path = self.stream(ROWS)
        path.write_bytes(path.read_bytes()[:-9])
        self.rejects("bad_stream", rs.scan_stream, self.schema, path)
        path.write_bytes(b"[1]\n")
        self.rejects("bad_stream", rs.scan_stream, self.schema, path)
        document = json.loads(self.schema.read_bytes())
        document["registers"][0]["root_byte"] = 1
        self.rejects("altered_schema", rs.scan_stream, self.put("bad.json", document), path)
        repeated = self.dir / "repeated.json"
        repeated.write_text('{"format": 1, "format": 2}')
        self.rejects("bad_document", rs.scan_stream, repeated, path)


if __name__ == "__main__":
    unittest.main()
