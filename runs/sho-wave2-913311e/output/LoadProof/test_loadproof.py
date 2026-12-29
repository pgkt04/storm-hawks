"""Adversarial synthetic controls for loadproof.py; optional pinned-input checks.

python -I -B test_loadproof.py [X87_PILOT INTEGER_PILOT IMAGE SAMPLE_GZ]
No concrete evaluation: every case is a hand-written operation list with a literal
expected partition or rejection.
"""
import copy
import gzip
import hashlib
import itertools
import json
import sys
import unittest
from unittest import mock
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import loadproof as lp

INPUTS = []
SHA = ["5d6165061336a39a21f9cdc94fd652b8a06ac41dc5d9055811c4ae472a8b6f8c",
       "375b12ee2155443c03331e52261a9dd3e1dcbeadc42a7165da96a640c4b0e997"]
EAX, ECX, ESP = (("register", n, 4) for n in (0, 4, 16))
AL, AH, CF = ("register", 0, 1), ("register", 1, 1), ("register", 0x200, 1)
A, B, V, W = (("unique", n, 4) for n in (0x100, 0x200, 0x300, 0x400))
c = lambda value, size=4: ("const", value, size)
load = lambda out, at: ("LOAD", out, [at], "ram")
store = lambda at, value: ("STORE", None, [at, value], "ram")
op = lambda name, out, *ins: (name, out, list(ins), None)
add = lambda out, a, b: op("INT_ADD", out, a, b)

# Shape of a memory-source ADD: the same operand read for carry, overflow and sum.
TRIPLE = [add(A, ECX, c(4)), load(V, A), op("INT_CARRY", CF, EAX, V), load(V, A),
          op("INT_SCARRY", ("register", 0x20b, 1), EAX, V), load(V, A), add(EAX, EAX, V)]
# Shape of a memory-destination ADD: flags are taken from a reload after the store.
UPDATE = [load(V, ECX), op("INT_CARRY", CF, V, EAX), load(V, ECX), add(V, V, EAX),
          store(ECX, V), load(W, ECX), op("INT_SLESS", ("register", 0x207, 1), W, c(0)),
          load(W, ECX), op("INT_EQUAL", ("register", 0x206, 1), W, c(0))]

# name: (operations, [(members, width, basis, reload_of_store)])
ONE, SAME, TERM = "single", "same_varnode", "same_term"
GROUPS = {
    "three reads for flags": (TRIPLE, [([1, 3, 5], 4, SAME, None)]),
    "reload after store is separate": (
        UPDATE, [([0, 2], 4, SAME, None), ([5, 7], 4, SAME, 4)]),
    "store elsewhere may alias": (
        [load(V, ECX), store(EAX, c(1)), load(W, ECX)],
        [([0], 4, ONE, None), ([2], 4, ONE, None)]),
    "narrow store to same address is not a whole reload": (
        [load(V, ECX), store(ECX, c(1, 1)), load(W, ECX)],
        [([0], 4, ONE, None), ([2], 4, ONE, None)]),
    "second store hides the first": (
        [store(ECX, EAX), store(EAX, ECX), load(V, ECX)], [([2], 4, ONE, None)]),
    "same temporary, new address": (
        [add(A, ECX, c(4)), load(V, A), add(A, ECX, c(8)), load(W, A)],
        [([1], 4, ONE, None), ([3], 4, ONE, None)]),
    "same temporary rewritten with the same address": (
        [add(A, ECX, c(4)), load(V, A), add(A, c(4), ECX), load(W, A)],
        [([1, 3], 4, TERM, None)]),
    "load replaces its own address": (
        [load(EAX, EAX), load(V, EAX)], [([0], 4, ONE, None), ([1], 4, ONE, None)]),
    "identical rows follow a pointer": (
        [op("COPY", A, ECX), load(A, A), load(A, A)],
        [([1], 4, ONE, None), ([2], 4, ONE, None)]),
    "subtraction and negation": (
        [op("INT_SUB", A, ESP, c(4)), add(B, ESP, c(0xfffffffc)), load(V, A), load(W, B),
         op("INT_2COMP", A, c(4)), add(A, ESP, A), load(V, A), add(A, ESP, c(4)), load(V, A)],
        [([2, 3, 6], 4, TERM, None), ([8], 4, ONE, None)]),
    "joined halves": (
        [op("SUBPIECE", ("unique", 0x500, 2), ECX, c(0)), op("SUBPIECE", ("unique", 0x600, 2), ECX, c(2)),
         op("PIECE", A, ("unique", 0x600, 2), ("unique", 0x500, 2)),
         op("PIECE", B, ("unique", 0x500, 2), ("unique", 0x600, 2)),
         load(V, A), load(W, ECX), load(W, B)],
        [([4, 5], 4, TERM, None), ([6], 4, ONE, None)]),
    "low byte of address changes": (
        [load(V, EAX), op("COPY", AL, c(1, 1)), load(W, EAX)],
        [([0], 4, ONE, None), ([2], 4, ONE, None)]),
    "second byte of address changes": (
        [load(V, EAX), op("COPY", AH, c(1, 1)), load(W, EAX)],
        [([0], 4, ONE, None), ([2], 4, ONE, None)]),
    "byte rewritten with itself": (
        [load(V, EAX), op("COPY", ("unique", 0x500, 1), AH), op("COPY", AH, ("unique", 0x500, 1)),
         load(W, EAX)], [([0, 3], 4, TERM, None)]),
    "adjacent register changes": (
        [load(V, EAX), op("COPY", ("register", 4, 1), c(1, 1)), load(W, EAX)],
        [([0, 2], 4, SAME, None)]),
    "overlapping temporary changes address": (
        [op("COPY", A, ECX), load(V, A), op("COPY", ("unique", 0x103, 1), c(0, 1)), load(W, A)],
        [([1], 4, ONE, None), ([3], 4, ONE, None)]),
    "narrower read of same address": (
        [load(V, ECX), load(("unique", 0x500, 2), ECX), load(("unique", 0x600, 1), ECX)],
        [([0], 4, ONE, None), ([1], 2, ONE, None), ([2], 1, ONE, None)]),
    "overlapping next byte": (
        [load(V, ECX), add(A, ECX, c(1)), load(W, A)],
        [([0], 4, ONE, None), ([2], 4, ONE, None)]),
    "different registers may be equal but are not proven": (
        [load(V, ECX), load(W, EAX)], [([0], 4, ONE, None), ([1], 4, ONE, None)]),
    "different temporaries, one address": (
        [add(A, ESP, c(4)), add(B, c(4), ESP), load(V, A), load(W, B)],
        [([2, 3], 4, TERM, None)]),
    "modular displacement": (
        [add(A, ECX, c(0xffffffff)), add(B, A, c(1)), load(V, B), load(W, ECX)],
        [([2, 3], 4, TERM, None)]),
    "scaled index forms": (
        [op("INT_MULT", A, ECX, c(2)), add(B, ECX, ECX), load(V, A), load(W, B),
         op("INT_MULT", A, c(4), ECX), load(V, A)],
        [([2, 3], 4, TERM, None), ([5], 4, ONE, None)]),
    "truncated widening": (
        [op("INT_ZEXT", ("unique", 0x500, 8), ECX),
         op("SUBPIECE", A, ("unique", 0x500, 8), c(0)),
         op("SUBPIECE", B, ("unique", 0x500, 8), c(4)), load(V, A), load(W, ECX), load(W, B)],
        [([3, 4], 4, TERM, None), ([5], 4, ONE, None)]),
    "pointer chain": (
        [load(A, ESP), load(V, A), load(B, ESP), load(W, B)],
        [([0, 2], 4, SAME, None), ([1, 3], 4, TERM, None)]),
    "user operation may change memory": (
        [load(V, ECX), op("CALLOTHER", None, c(1)), load(W, ECX)],
        [([0], 4, ONE, None), ([2], 4, ONE, None)]),
    "conditional second read": (
        [load(V, ECX), op("CBRANCH", None, c(2), CF), load(W, ECX), op("COPY", EAX, ECX)],
        [([0], 4, ONE, None), ([2], 4, ONE, None)]),
    "loop entry between reads": (
        [load(V, ECX), load(W, ECX), op("CBRANCH", None, c(0xffffffff), CF)],
        [([0], 4, ONE, None), ([1], 4, ONE, None)]),
    "direct memory write": (
        [load(V, ECX), op("COPY", ("ram", 0x1000, 4), EAX), load(W, ECX)],
        [([0], 4, ONE, None), ([2], 4, ONE, None)]),
}

REFUSALS = {
    "undefined temporary": ([load(V, A)], "unique read before definition"),
    "partly defined temporary": (
        [op("COPY", ("unique", 0x100, 2), c(0, 2)), load(V, A)], "unique read before definition"),
    "other memory space": ([("LOAD", V, [ECX], "register")], "unsupported LOAD space"),
    "other store space": ([("STORE", None, [ECX, EAX], "io")], "unsupported STORE space"),
    "narrow address": ([load(V, ("register", 4, 2))], "address is not 32-bit"),
    "wide address": ([load(V, c(0, 8))], "address is not 32-bit"),
    "oversized constant": ([add(A, ECX, c(1 << 32))], "constant exceeds its width"),
    "unknown operation": ([op("SEGMENTOP", A, ECX)], "unsupported operation"),
    "copy changes width": ([op("COPY", A, AL)], "inconsistent widths"),
    "sum changes width": ([add(A, ECX, c(1, 1))], "inconsistent widths"),
    "slice leaves operand": ([op("SUBPIECE", AL, ECX, c(4))], "SUBPIECE leaves its operand"),
    "branch leaves operations": ([op("BRANCH", None, c(5))], "relative branch leaves"),
    "load without result": ([("LOAD", None, [ECX], "ram")], "malformed LOAD"),
}

R, E = (lp.READ,), (lp.ELIDE,)
reuse = lambda i: (lp.REUSE, i)
SAFE = [load(V, ECX), op("COPY", EAX, V), load(V, ECX), op("COPY", CF, AL)]
# name: (operations, plan, None if accepted else required reason)
PLANS = {
    "one read, reused twice": (TRIPLE, {1: R, 3: reuse(1), 5: reuse(1)}, None),
    "one read, destination still holds it": (TRIPLE, {1: R, 3: E, 5: E}, None),
    "one read before and one after the store": (
        UPDATE, {0: R, 2: reuse(0), 5: R, 7: reuse(5)}, None),
    "raw count kept": (TRIPLE, {1: R, 3: R, 5: R}, "op 3 LOAD: repeats a proven read"),
    "one repeat kept": (TRIPLE, {1: R, 3: reuse(1), 5: R}, "op 5 LOAD: repeats a proven read"),
    "read moved to last position": (
        TRIPLE, {1: reuse(5), 3: reuse(5), 5: R}, "op 1 LOAD: reuses op 5, not an earlier read"),
    "read moved to middle position": (
        TRIPLE, {1: E, 3: R, 5: reuse(3)}, "op 1 LOAD: unique read before definition"),
    "reuse of a reuse": (
        TRIPLE, {1: R, 3: reuse(1), 5: reuse(3)}, "op 5 LOAD: reuses op 3, not an earlier read"),
    "reuse of a non-load": (TRIPLE, {1: R, 3: reuse(2), 5: reuse(1)}, "not an earlier read"),
    "no read at all": (TRIPLE, {1: E, 3: E, 5: E}, "unique read before definition"),
    "unplanned load": (TRIPLE, {1: R, 3: reuse(1)}, "plan covers ops [1, 3]"),
    "plan names a non-load": (
        TRIPLE, {1: R, 2: E, 3: reuse(1), 5: reuse(1)}, "plan covers ops [1, 2, 3, 5]"),
    "pre-store value after the store": (
        UPDATE, {0: R, 2: reuse(0), 5: reuse(0), 7: reuse(0)}, "op 5 LOAD: value differs"),
    "stale register value after a load": (
        [load(EAX, EAX), load(V, EAX)], {0: R, 1: reuse(0)}, "op 1 LOAD: value differs"),
    "wider value reused for narrow read": (
        [load(V, ECX), load(("unique", 0x500, 2), ECX)], {0: R, 1: reuse(0)}, "at another width"),
    "narrow value reused for wider read": (
        [load(("unique", 0x500, 2), ECX), load(V, ECX)], {0: R, 1: reuse(0)}, "at another width"),
    "neighbouring address": (
        [load(V, ECX), add(A, ECX, c(1)), load(W, A)], {0: R, 2: reuse(0)}, "op 2 LOAD: value differs"),
    "address byte changed": (
        [load(V, EAX), op("COPY", AH, c(1, 1)), load(W, EAX)], {0: R, 2: reuse(0)},
        "op 2 LOAD: value differs"),
    "possible aliasing store": (
        [load(V, ECX), store(EAX, c(1)), load(W, ECX)], {0: R, 2: reuse(0)},
        "op 2 LOAD: value differs"),
    "user operation": (
        [load(V, ECX), op("CALLOTHER", None, c(1)), load(W, ECX)], {0: R, 2: reuse(0)},
        "op 2 LOAD: value differs"),
    "across a conditional edge": (
        [load(V, ECX), op("CBRANCH", None, c(2), CF), load(W, ECX), op("COPY", EAX, ECX)],
        {0: R, 2: reuse(0)}, "op 2 LOAD: value differs"),
    "across a loop entry": (
        [load(V, ECX), load(W, ECX), op("CBRANCH", None, c(0xffffffff), CF)],
        {0: R, 1: reuse(0)}, "op 1 LOAD: value differs"),
    "elided after destination was overwritten": (
        [load(V, ECX), op("COPY", V, EAX), load(V, ECX)], {0: R, 2: E}, "op 2 LOAD: value differs"),
    "elided after one byte was overwritten": (
        [load(V, ECX), op("COPY", ("unique", 0x302, 1), c(0, 1)), load(V, ECX)], {0: R, 2: E},
        "op 2 LOAD: value differs"),
    "reused after destination was overwritten": (
        [load(V, ECX), op("COPY", V, EAX), load(V, ECX)], {0: R, 2: reuse(0)}, None),
    "elided into another destination": (
        [load(V, ECX), op("COPY", W, EAX), load(W, ECX)], {0: R, 2: E}, "op 2 LOAD: value differs"),
    "unknown action": (SAFE, {0: R, 2: ("skip",)}, "unknown planned action"),
}


class Synthetic(unittest.TestCase):
    def test_groups(self):
        for name, (ops, expected) in GROUPS.items():
            with self.subTest(name):
                found = lp.analyze(ops)["groups"]
                self.assertEqual([(g["members"], g["width"], g["basis"], g["reload_of_store"])
                                  for g in found], expected)
                self.assertTrue(all(g["leader"] == g["members"][0] for g in found))
                self.assertIsNone(lp.check_plan(ops, lp.coalesced(ops)))

    def test_refusals(self):
        for name, (ops, reason) in REFUSALS.items():
            with self.subTest(name), self.assertRaisesRegex(lp.Refused, reason):
                lp.analyze(ops)

    def test_plans(self):
        for name, (ops, plan, reason) in PLANS.items():
            with self.subTest(name):
                result = lp.check_plan(ops, plan)
                if reason is None:
                    self.assertIsNone(result)
                else:
                    self.assertIn(reason, result or "accepted")

    def test_claimed_groups(self):
        good = [(1, [1, 3, 5], 4)]
        self.assertIsNone(lp.check_groups(TRIPLE, good))
        for bad in ([(1, [1, 3], 4)], [(3, [1, 3, 5], 4)], [(1, [1, 3, 5], 2)],
                    [(1, [1, 3, 5], 8)], [(2, [2, 4, 6], 4)], [(0, [0, 2, 4], 4)],
                    [(1, [1], 4), (3, [3], 4), (5, [5], 4)], [(1, [1, 3], 4), (5, [5], 4)],
                    [(1, [1, 5, 3], 4)], good * 2, []):
            with self.subTest(bad=bad):
                self.assertIsNotNone(lp.check_groups(TRIPLE, bad))
        self.assertIsNotNone(lp.check_groups(UPDATE, [(0, [0, 2, 5, 7], 4)]))

    def test_every_short_sequence_and_plan(self):
        """Only the proven partition is accepted, for all fillers between three reads."""
        fillers = [op("COPY", CF, c(0, 1)), op("COPY", AL, c(1, 1)), op("COPY", V, ECX),
                   op("COPY", ECX, EAX), add(EAX, EAX, c(0)), store(ECX, EAX), store(EAX, V),
                   op("CALLOTHER", None, c(1))]
        reads = [load(V, EAX), load(W, EAX), load(V, ECX), load(EAX, EAX),
                 load(("unique", 0x500, 2), EAX)]
        accepted = rejected = 0
        for x, f, y, g, z in itertools.product(reads, fillers, reads, fillers, reads):
            ops = [op("COPY", V, ESP), x, f, y, g, z]
            canonical = lp.coalesced(ops)
            for second, third in itertools.product([R, reuse(1)], [R, reuse(1), reuse(3)]):
                plan = {1: R, 3: second, 5: third}
                ok = lp.check_plan(ops, plan) is None
                self.assertEqual(ok, plan == canonical, (ops, plan))
                accepted, rejected = accepted + ok, rejected + (not ok)
        self.assertEqual((accepted, rejected), (8000, 40000))

    def test_machine_decoder(self):
        for code, expected in {
                "0fb7442404": [("read", 2, {"ESP": 1}, 4)], "034104": [("read", 4, {"ECX": 1}, 4)],
                "8b0c8d00100000": [("read", 4, {"ECX": 4}, 0x1000)],
                "8b0424": [("read", 4, {"ESP": 1}, 0)], "8b0500100000": [("read", 4, {}, 0x1000)],
                "8b44c0fc": [("read", 4, {"EAX": 9}, 0xfffffffc)], "8d4c2408": [], "d956fc":
                [("write", 4, {"ESI": 1}, 0xfffffffc)], "dec1": [], "51":
                [("write", 4, {"ESP": 1}, 0xfffffffc)], "5e": [("read", 4, {"ESP": 1}, 0)]}.items():
            with self.subTest(code):
                self.assertEqual(lp.decode(bytes.fromhex(code)), expected)
        for code in ("014104", "0fb6442404", "d96c2404", "8b4104 00", "830104", "0f", "c20400 00"):
            with self.subTest(code), self.assertRaises(lp.Refused):
                lp.decode(bytes.fromhex(code))

    def test_scan(self):
        rows = [[16, 3, "ADD", [[n, o, ([["space", s, 0]] if s else []) + i]
                                for n, o, i, s in ops]] for ops in (TRIPLE, UPDATE)]
        rows[1][0] = 32
        rows.append([48, 1, "BAD", [["LOAD", list(V), [["space", "io", 0], list(ECX)]]]])
        scan = lp.Scan()
        for row in json.loads(json.dumps(rows)):
            scan.accept(row)
        with self.assertRaises(lp.Refused):
            scan.accept(rows[0])
        report = scan.finish()
        self.assertEqual(report["totals"], {
            "instructions": 3, "raw_loads": 8, "groups": 3, "repeated_loads": 4,
            "groups_reloading_a_store": 1, "instructions_with_direct_reads": 0,
            "refused_instructions": 1, "refused_loads": 1})
        self.assertEqual(report["refused"][0]["example"], "0x30 BAD")


    def test_header(self):
        """Emitted text for the TRIPLE shape at a synthetic address."""
        node = lambda v: [v[0], hex(v[1]), v[2]]
        ops = [{"op": n, "out": o and node(o), "space": s,
                "inputs": ([["const", "0x1a1", 4]] if s else []) + [node(v) for v in i]}
               for n, o, i, s in TRIPLE]
        pilot = {"units": [{"instructions": [{"va": "0x10", "mnemonic": "ADD", "ops": ops}]}]}
        good = """inline constexpr Register<u32, 0x0> EAX{};
inline constexpr Register<u32, 0x4> ECX{};
case 0x10: {  // ADD, 3 bytes
    // 0: INT_ADD
    u32 u_100 = int_add<u32>(get(s, reg::ECX), u32{0x4});
    // 1: LOAD
    u32 o1{};
    if (const Status st = h.load(insn.at(1), u_100, o1); st != Status::ok) return stop(1, st);
    u32 u_300 = o1;
    // 2: INT_CARRY
    set(s, reg::CF, int_carry<u32>(get(s, reg::EAX), u_300));
    // 3: LOAD
    // Repeats op 1.
    u_300 = o1;
    // 4: INT_SCARRY
    set(s, reg::OF, int_scarry<u32>(get(s, reg::EAX), u_300));
    // 5: LOAD
    u_300 = o1;
    // 6: INT_ADD
    set(s, reg::EAX, int_add<u32>(get(s, reg::EAX), u_300));
}
"""
        again = good[good.index("    u32 o1{};"):good.index("    // 2:")]
        with mock.patch.object(lp, "pilots", lambda paths: [(None, None, pilot)]):
            self.assertEqual(lp.check_header(good, []), {"instructions": 1, "reads": 1, "reused": 2})
            for name, old, new in (
                    ("second read", "    u_300 = o1;\n    // 6", again.replace("1", "5") + "    // 6"),
                    ("second read inside a reuse", "    // Repeats op 1.",
                     "    h.load(insn.at(3), u_100, o1);"),
                    ("read at another op", "// 4: INT_SCARRY\n", "// 4: INT_SCARRY\n" + again),
                    ("missing first read", again, "    u32 u_300 = o1;\n"),
                    ("site shifted", "h.load(insn.at(1)", "h.load(insn.at(3)"),
                    ("fault site shifted", "return stop(1, st)", "return stop(3, st)"),
                    ("failure ignored", " return stop(1, st);", ";"),
                    ("narrow read", "u32 o1{};", "u16 o1{};"),
                    ("wide read", "u32 o1{};", "u64 o1{};"),
                    ("wrong address", "insn.at(1), u_100", "insn.at(1), u_300"),
                    ("reuse dropped", "    // Repeats op 1.\n    u_300 = o1;\n", ""),
                    ("reuse of another op", "    // 5: LOAD\n    u_300 = o1;", "    // 5: LOAD\n    u_300 = o3;"),
                    ("reuse altered", "    // 5: LOAD\n    u_300 = o1;", "    // 5: LOAD\n    u_300 = o1 + 1;"),
                    ("reuse to wrong temporary", "    // 5: LOAD\n    u_300", "    // 5: LOAD\n    u_200"),
                    ("held value changed", "    // 4: INT_SCARRY\n", "    // 4: INT_SCARRY\n    o1 = u32{0x0};\n"),
                    ("held value shadowed", "    // 4: INT_SCARRY\n", "    // 4: INT_SCARRY\n    u32 o1{};\n"),
                    ("label removed", "    // 3: LOAD\n", ""),
                    ("other instruction", "case 0x10:", "case 0x11:")):
                with self.subTest(name), self.assertRaises(lp.Refused):
                    self.assertEqual(good.count(old), 1)
                    lp.check_header(good.replace(old, new), [])


class Pinned(unittest.TestCase):
    def setUp(self):
        if not INPUTS:
            self.skipTest("no pinned inputs given")
        self.x87, self.integer = (json.loads(Path(p).read_bytes()) for p in INPUTS[:2])

    def test_inputs_and_groups(self):
        for path, digest in zip(INPUTS, SHA):
            self.assertEqual(hashlib.sha256(Path(path).read_bytes()).hexdigest(), digest)
        first, second = lp.prove(INPUTS[:2], INPUTS[2])["inputs"]
        self.assertEqual(first["totals"], {"instructions": 25, "ops": 156, "raw_loads": 13,
                         "architectural_reads": 13, "repeated_loads": 0, "writes": 6})
        self.assertEqual(second["totals"], {"instructions": 4, "ops": 28, "raw_loads": 5,
                         "architectural_reads": 3, "repeated_loads": 2, "writes": 0})
        rows = lambda report: [(r["va"], g["members"], g["width"], g["address"], g["basis"])
                               for r in report["instructions"] for g in r["groups"]]
        self.assertEqual(rows(second), [
            ("0x62ed90", [1], 2, ({"ESP": 1}, 4), "single"),
            ("0x62ed9b", [1, 3, 5], 4, ({"ECX": 1}, 4), "same_varnode"),
            ("0x62ed9e", [0], 4, ({"ESP": 1}, 0), "single")])
        self.assertEqual(rows(first), [(va, [at], 4, ({base: 1}, disp), "single")
                                       for va, at, base, disp in (
            ("0x6027a0", 1, "ESP", 4), ("0x6027a4", 11, "EAX", 12), ("0x6027a7", 2, "ECX", 12),
            ("0x6027aa", 11, "EAX", 8), ("0x6027ad", 2, "ECX", 8), ("0x6027b2", 11, "EAX", 4),
            ("0x6027b5", 2, "ECX", 4), ("0x6027ba", 10, "EAX", 0), ("0x6027bc", 1, "ECX", 0),
            ("0x6027c0", 0, "ESP", 0), ("0x6634e9", 1, "ESP", 0), ("0x6634ea", 1, "ESP", 0),
            ("0x6634ee", 0, "ESP", 0))])

    def test_mutated_pilot_disagrees_with_machine_code(self):
        read = lp.image_reader(INPUTS[2], self.integer["input"]["sha256"])
        rows = {i["va"]: i for u in self.x87["units"] + self.integer["units"]
                for i in u["instructions"]}

        def attempt(va, change):
            raw = copy.deepcopy(rows[va])
            change(raw["ops"])
            return lp.match_machine(lp.pilot_ops(raw), read(int(va, 16), raw["bytes"]))

        def put(op, place, value):
            def change(ops):
                target = ops[op]
                for key in place[:-1]:
                    target = target[key]
                target[place[-1]] = value
            return change

        extra = {"op": "STORE", "out": None, "space": "ram",
                 "inputs": [["const", "0x1a1", 4], ["register", "0x10", 4], ["register", "0x0", 4]]}
        address = {"op": "INT_ADD", "out": ["unique", "0x6600", 4],
                   "inputs": [["register", "0x4", 4], ["const", "0x8", 4]]}
        for va in ("0x62ed90", "0x62ed9b", "0x62ed9e", "0x6027a4", "0x6634e6"):
            attempt(va, lambda ops: None)
        for name, va, change in (
                ("displacement", "0x62ed9b", put(0, ["inputs", 1, 1], "0x8")),
                ("base register", "0x62ed9b", put(0, ["inputs", 0, 1], "0x0")),
                ("one repeat narrowed", "0x62ed9b", put(3, ["out", 2], 2)),
                ("one repeat at another address", "0x62ed9b", put(5, ["inputs", 1], ["register", "0x4", 4])),
                ("store between repeats", "0x62ed9b", lambda ops: ops.insert(3, extra)),
                ("address changed between repeats", "0x62ed9b", lambda ops: ops.insert(3, address)),
                ("stack read widened", "0x62ed90", lambda ops: (put(1, ["out", 2], 4)(ops),
                                                                ops.__setitem__(2, {**ops[2], "op": "COPY",
                                                                "inputs": [["unique", "0x17100", 4]]}))),
                ("return read after increment", "0x62ed9e", lambda ops: ops.insert(2, ops.pop(0))),
                ("lane", "0x6027a4", put(0, ["inputs", 1, 1], "0x8")),
                ("write lane", "0x6634e6", put(0, ["inputs", 1, 1], "0x8")),
                ("lost write", "0x6634e6", lambda ops: ops.pop(3))):
            with self.subTest(name), self.assertRaisesRegex(lp.Refused, "P-Code accesses"):
                attempt(va, change)

    def test_export_format_matches_pilots(self):
        rows = [json.loads(line) for line in gzip.open(INPUTS[3], "rt", encoding="utf-8")]
        pilot = {int(i["va"], 16): lp.pilot_ops(i) for u in self.x87["units"] + self.integer["units"]
                 for i in u["instructions"]}
        self.assertEqual({r[0]: lp.export_ops(r[3]) for r in rows}, pilot)


if __name__ == "__main__":
    INPUTS = sys.argv[1:]
    if len(INPUTS) not in (0, 4):
        raise SystemExit(__doc__)
    unittest.main(argv=sys.argv[:1])
