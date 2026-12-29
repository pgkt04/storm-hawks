"""Synthetic 2.5 wire fixtures only. Run: python -I -B test_pyc_compare.py"""

from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools/py25"))
import pyc_compare as cmp


def i32(n):
    return struct.pack("<i", n)


def blob(value, tag=b"s"):
    return tag + i32(len(value)) + value


def seq(*items):
    return b"(" + i32(len(items)) + b"".join(items)


def iv(n):
    return b"i" + i32(n)


def srcode(op, arg):
    return bytes((op,)) + struct.pack("<H", arg)


def binary_float(bits):
    return b"g" + struct.pack("<Q", bits)


def text_float(text):
    return b"f" + bytes((len(text),)) + text


def code(
    *,
    args=0,
    nlocals=0,
    stack=1,
    flags=0,
    ops=b"\x64\0\0\x53",
    consts=None,
    names=None,
    varnames=None,
    freevars=None,
    cellvars=None,
    filename=None,
    name=None,
    line=1,
    lines=None,
):
    def use(v, fallback):
        return fallback if v is None else v

    return (
        b"c"
        + struct.pack("<iiii", args, nlocals, stack, flags)
        + blob(ops)
        + use(consts, seq(b"N"))
        + use(names, seq())
        + use(varnames, seq())
        + use(freevars, seq())
        + use(cellvars, seq())
        + use(filename, blob(b"fixture"))
        + use(name, blob(b"<module>"))
        + i32(line)
        + use(lines, blob(b""))
    )


def pyc(root, mtime=7, magic=cmp.MAGIC):
    return magic + struct.pack("<I", mtime) + root


def compare(a, b, limit=32):
    return cmp.compare_bytes(pyc(a), pyc(b), limit)


def nest(c):
    return code(consts=seq(b"N", seq(code(consts=seq(b"N", c)))))


class Controls(unittest.TestCase):
    def semantic(self, a, b, expected_path, nested=False):
        if nested:
            a, b = nest(a), nest(b)
        r = compare(a, b)
        self.assertEqual(r["verdict"], "SEMANTIC_DIFFERENCE")
        self.assertFalse(r["semantic_equal"])
        self.assertFalse(r["byte_identical"])
        self.assertEqual(r["counts"]["location"], 0)
        self.assertTrue(any(d["path"].endswith(expected_path) for d in r["details"]["semantic"]), r)
        return r

    def test_equal_and_metadata_channels(self):
        original = nest(code())
        a = pyc(original)
        r = cmp.compare_bytes(a, a)
        self.assertEqual(r["verdict"], "IDENTICAL")
        self.assertTrue(r["byte_identical"])
        self.assertEqual(r["paired_code_objects"], 3)
        self.assertFalse(any(r["counts"].values()))
        m = pyc(nest(code(filename=blob(b"new.py"), line=37, lines=blob(b"\x03\x01"))), mtime=9)
        r = cmp.compare_bytes(a, m)
        self.assertEqual(r["verdict"], "METADATA_ONLY")
        self.assertTrue(r["semantic_equal"])
        self.assertFalse(r["byte_identical"])
        self.assertEqual(r["counts"], dict(semantic=0, location=3, header=1))
        self.assertEqual(
            {d["path"].split(".")[-1] for d in r["details"]["location"]},
            {"co_filename", "co_firstlineno", "co_lnotab"},
        )
        self.assertEqual(
            cmp.compare_bytes(a, pyc(original, mtime=0))["counts"], dict(semantic=0, location=0, header=1)
        )

    def test_typed_nested_literals(self):
        # Includes Python-3 equality collisions, int/long erasure, repr(NaN) collisions,
        # signed zero, arbitrary bytes (not display text), and kind/normalization traps.
        for name, a, b, suffix in [
            ("none-ellipsis", b"N", b".", ".type"),
            ("true-int", b"T", iv(1), ".type"),
            ("false-int", b"F", iv(0), ".type"),
            ("long-int", b"l" + i32(1) + b"\x01\x00", iv(1), ".type"),
            ("wide-wire-int", b"I" + struct.pack("<q", 1), iv(1), ".type"),
            ("positive-negative-long", b"l" + i32(1) + b"\x02\x00", b"l" + i32(-1) + b"\x02\x00", ".long"),
            ("long-high-digit", b"l" + i32(2) + b"\0\0\1\0", b"l" + i32(2) + b"\0\0\2\0", ".long"),
            ("bytes-unicode", blob(b"x"), blob(b"x", b"u"), ".type"),
            ("doc-whitespace", blob(b"one\n two"), blob(b"one\ntwo"), ".bytes"),
            ("nul", blob(b"a\0b"), blob(b"ab"), ".bytes"),
            ("unicode-form", blob(b"\xc3\xa9", b"u"), blob(b"e\xcc\x81", b"u"), ".unicode"),
            ("positive-negative-zero", binary_float(0), binary_float(1 << 63), ".float64"),
            ("NaN-payload", binary_float(0x7FF8000000000001), binary_float(0x7FF8000000000002), ".float64"),
            ("float-complex", binary_float(0), b"y" + bytes(16), ".type"),
            ("complex-imaginary-sign", b"y" + bytes(16), b"y" + bytes(15) + b"\x80", ".complex128"),
            ("text-float-sign", text_float(b"0"), text_float(b"-0"), ".float_text"),
            ("text-complex", b"x\x011\x012", b"x\x011\x013", ".complex_text"),
            (
                "same-numeric-distinct-text-encoding",
                text_float(b"1"),
                binary_float(0x3FF0000000000000),
                ".type",
            ),
            ("stop-none", b"S", b"N", ".type"),
        ]:
            with self.subTest(case=name):
                self.semantic(code(consts=seq(seq(a))), code(consts=seq(seq(b))), suffix, nested=True)

    def test_ordered_vectors_and_code_signature(self):
        v = seq(blob(b"a"), blob(b"b"))
        w = seq(blob(b"b"), blob(b"a"))
        for field in ("names", "varnames", "freevars", "cellvars"):
            opts = {"nlocals": 2} if field == "varnames" else {}
            with self.subTest(field=field):
                self.semantic(
                    code(**opts, **{field: v}),
                    code(**opts, **{field: w}),
                    "co_" + field + "[0]",
                    nested=True,
                )
        for a, b, path in [
            (
                code(nlocals=1, varnames=seq(blob(b"x"))),
                code(args=1, nlocals=1, varnames=seq(blob(b"x"))),
                "co_argcount",
            ),
            (code(), code(nlocals=1, varnames=seq(blob(b"x"))), "co_nlocals"),
            (code(), code(stack=2), "co_stacksize"),
            (code(flags=0x40), code(flags=0x2040), "co_flags"),
            (code(), code(name=blob(b"f")), "co_name"),
            (code(consts=seq(iv(2), iv(1))), code(consts=seq(iv(1), iv(2))), "co_consts[0].int"),
            (code(consts=seq(b"N")), code(consts=seq(b"N", iv(9))), "co_consts.length"),
            (code(consts=seq(iv(7))), code(consts=seq(code())), ".type"),
        ]:
            self.semantic(a, b, path, nested=True)

    def test_opcodes_operands_and_order(self):
        base = srcode(100, 0) + srcode(100, 1)
        self.semantic(
            code(consts=seq(iv(1), iv(2)), ops=base + b"\x17\x53"),
            code(consts=seq(iv(1), iv(2)), ops=base + b"\x18\x53"),
            "instruction[2]",
            nested=True,
        )
        opts = {"consts": seq(b"N", iv(7), iv(8)), "names": seq(blob(b"callee")), "stack": 3}

        def call(a, b):
            return srcode(116, 0) + srcode(100, a) + srcode(100, b) + srcode(131, 2) + b"\x53"

        r = self.semantic(
            code(**opts, ops=call(1, 2)), code(**opts, ops=call(2, 1)), "instruction[1]", nested=True
        )
        self.assertEqual(r["counts"]["semantic"], 2)
        d = r["details"]["semantic"][0]
        self.assertEqual(list(r["scope_names"].values()), [["<module>", "<module>"]])
        self.assertEqual(
            (d["left"]["opcode"], d["left"]["offset"], d["left"]["arg"], d["right"]["arg"]), (100, 3, 1, 2)
        )
        r = self.semantic(
            code(ops=srcode(110, 0) + b"\x09\x53"), code(ops=srcode(110, 1) + b"\x09\x53"), "instruction[0]"
        )
        self.assertEqual(r["counts"]["semantic"], 1)
        consts = seq(iv(1), iv(2))
        stmt1 = srcode(100, 0) + b"\x01"
        stmt2 = srcode(100, 1) + b"\x01"
        self.semantic(
            code(consts=consts, ops=stmt1 + stmt2 + base[:3] + b"\x53"),
            code(consts=consts, ops=stmt2 + stmt1 + base[:3] + b"\x53"),
            "instruction[0]",
        )
        x = srcode(143, 1) + srcode(102, 5) + b"\x53"
        y = srcode(143, 1) + srcode(102, 6) + b"\x53"
        r = self.semantic(code(ops=x), code(ops=y), "instruction[1]")
        self.assertEqual(r["details"]["semantic"][0]["left"]["arg"], 65541)

    def test_serialization_form_is_not_literal_type(self):
        a = code(consts=seq(blob(b"x", b"t"), b"R" + i32(0)))
        b = code(consts=seq(blob(b"x"), blob(b"x")))
        r = compare(a, b)
        self.assertEqual(r["verdict"], "REPRESENTATION_ONLY")
        self.assertTrue(r["semantic_equal"])
        self.assertFalse(r["byte_identical"])

    def test_report_cap_cannot_hide_failure(self):
        a = code(consts=seq(*[iv(i) for i in range(6)]))
        b = code(consts=seq(*[iv(i + 1) for i in range(6)]))
        for cap in (0, 1, 2):
            r = compare(a, b, cap)
            self.assertFalse(r["semantic_equal"])
            self.assertEqual(r["counts"]["semantic"], 6)
            self.assertEqual(r["omitted"]["semantic"], 6 - cap)
            self.assertEqual(r["scope_counts"]["root"]["semantic"], 6)

    def test_legacy_magics_fail_closed(self):
        for version, magic in [
            ("2.4", 62061),
            ("earlier 2.5 format", 62121),
            ("2.6", 62161),
            ("2.7", 62211),
        ]:
            with self.subTest(version=version), self.assertRaisesRegex(cmp.Invalid, "magic"):
                cmp.compare_bytes(pyc(code(), magic=struct.pack("<H", magic) + b"\r\n"), pyc(code()))

    def test_reject_invalid_before_comparison_even_on_identical_input(self):
        ref = b"R" + i32(0)
        nested = b"N"
        for _ in range(cmp.MAX_DEPTH + 1):
            nested = seq(nested)
        for desc, a in [
            ("empty", b""),
            ("partial-header", cmp.MAGIC + b"\0"),
            ("root-type", pyc(b"N")),
            ("trailing", pyc(code()) + b"!"),
            ("truncated", pyc(code())[:-1]),
            ("negative-length", pyc(code(consts=b"(" + i32(-1)))),
            ("oversize-count", pyc(code(consts=b"(" + i32(cmp.MAX_NODES + 1)))),
            ("depth", pyc(code(consts=nested))),
            ("null-in-constant", pyc(code(consts=seq(b"0")))),
            ("unknown-tag", pyc(code(consts=seq(b"@")))),
            ("reference", pyc(code(consts=seq(ref)))),
            ("long-digit", pyc(code(consts=seq(b"l" + i32(1) + b"\0\x80")))),
            ("long-leading-zero", pyc(code(consts=seq(b"l" + i32(1) + b"\0\0")))),
            ("float-text", pyc(code(consts=seq(text_float(b"1_0"))))),
            ("unicode", pyc(code(consts=seq(blob(b"\xff", b"u"))))),
            ("lnotab", pyc(code(lines=blob(b"\0")))),
            ("lnotab-outside-code", pyc(code(lines=blob(b"\xff\x01")))),
            ("bad-names", pyc(code(names=seq(iv(1))))),
            ("filename", pyc(code(filename=blob(b"x", b"u")))),
            ("negative-args", pyc(code(args=-1))),
            ("over-args", pyc(code(args=1))),
            ("locals", pyc(code(nlocals=1))),
            ("truncated-op", pyc(code(ops=b"\x64\0"))),
            ("unknown-op", pyc(code(ops=b"\xff\0\0"))),
            ("constant-index", pyc(code(ops=srcode(100, 1)))),
            ("name-index", pyc(code(ops=srcode(105, 0)))),
            ("fast-index", pyc(code(ops=srcode(124, 0)))),
            ("closure-index", pyc(code(ops=srcode(136, 0)))),
            ("jump-interior", pyc(code(ops=srcode(113, 1) + b"\x53"))),
            ("jump-outside", pyc(code(ops=srcode(110, 15)))),
            ("dangling-ext", pyc(code(ops=srcode(143, 0)))),
            ("ext-on-no-arg", pyc(code(ops=srcode(143, 0) + b"\x53"))),
            ("ext-overflow", pyc(code(ops=srcode(143, 0x8000) + srcode(102, 0)))),
        ]:
            with self.subTest(case=desc), self.assertRaises(cmp.Invalid):
                cmp.compare_bytes(a, a)


if __name__ == "__main__":
    unittest.main(verbosity=2)
