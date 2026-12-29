"""Compare two released CPython 2.5 .pyc files as data. Does not load code objects.

CLI: python -I -B pyc_compare.py LEFT RIGHT [--strict] [--max-diffs N]
API: compare_bytes(left, right, max_diffs=32) -> JSON-compatible dict; raises Invalid.
"""

import argparse
from dataclasses import dataclass
import hashlib
from itertools import zip_longest
import json
import re
import sys


MAGIC = b"\xb3\xf2\r\n"
MAX_FILE = 8 << 20
MAX_LOGICAL_BYTES = 32 << 20  # counts repeated reads via string references too
MAX_NODES = 150_000
MAX_DEPTH = 64
MAX_DETAILS = 10000


class Invalid(ValueError):
    """Not a supported, structurally readable input; never report this as a match."""


@dataclass(frozen=True, slots=True)
class Value:
    kind: str
    data: object


@dataclass(frozen=True, slots=True, eq=False)
class Code:
    argcount: int
    nlocals: int
    stacksize: int
    flags: int
    code: bytes
    consts: tuple
    names: tuple
    varnames: tuple
    freevars: tuple
    cellvars: tuple
    filename: bytes
    name: bytes
    firstlineno: int
    lnotab: bytes


# Numbering is 2.5, not host dis/opcode. In particular 104 is BUILD_MAP,
# 105 is LOAD_ATTR, 111/112 are relative jumps and 143 is EXTENDED_ARG.
OP = {
    0: "STOP_CODE",
    1: "POP_TOP",
    2: "ROT_TWO",
    3: "ROT_THREE",
    4: "DUP_TOP",
    5: "ROT_FOUR",
    9: "NOP",
    10: "UNARY_POSITIVE",
    11: "UNARY_NEGATIVE",
    12: "UNARY_NOT",
    13: "UNARY_CONVERT",
    15: "UNARY_INVERT",
    18: "LIST_APPEND",
    19: "BINARY_POWER",
    20: "BINARY_MULTIPLY",
    21: "BINARY_DIVIDE",
    22: "BINARY_MODULO",
    23: "BINARY_ADD",
    24: "BINARY_SUBTRACT",
    25: "BINARY_SUBSCR",
    26: "BINARY_FLOOR_DIVIDE",
    27: "BINARY_TRUE_DIVIDE",
    28: "INPLACE_FLOOR_DIVIDE",
    29: "INPLACE_TRUE_DIVIDE",
    **{30 + i: f"SLICE+{i}" for i in range(4)},
    **{40 + i: f"STORE_SLICE+{i}" for i in range(4)},
    **{50 + i: f"DELETE_SLICE+{i}" for i in range(4)},
    55: "INPLACE_ADD",
    56: "INPLACE_SUBTRACT",
    57: "INPLACE_MULTIPLY",
    58: "INPLACE_DIVIDE",
    59: "INPLACE_MODULO",
    60: "STORE_SUBSCR",
    61: "DELETE_SUBSCR",
    62: "BINARY_LSHIFT",
    63: "BINARY_RSHIFT",
    64: "BINARY_AND",
    65: "BINARY_XOR",
    66: "BINARY_OR",
    67: "INPLACE_POWER",
    68: "GET_ITER",
    70: "PRINT_EXPR",
    71: "PRINT_ITEM",
    72: "PRINT_NEWLINE",
    73: "PRINT_ITEM_TO",
    74: "PRINT_NEWLINE_TO",
    75: "INPLACE_LSHIFT",
    76: "INPLACE_RSHIFT",
    77: "INPLACE_AND",
    78: "INPLACE_XOR",
    79: "INPLACE_OR",
    80: "BREAK_LOOP",
    81: "WITH_CLEANUP",
    82: "LOAD_LOCALS",
    83: "RETURN_VALUE",
    84: "IMPORT_STAR",
    85: "EXEC_STMT",
    86: "YIELD_VALUE",
    87: "POP_BLOCK",
    88: "END_FINALLY",
    89: "BUILD_CLASS",
    90: "STORE_NAME",
    91: "DELETE_NAME",
    92: "UNPACK_SEQUENCE",
    93: "FOR_ITER",
    95: "STORE_ATTR",
    96: "DELETE_ATTR",
    97: "STORE_GLOBAL",
    98: "DELETE_GLOBAL",
    99: "DUP_TOPX",
    100: "LOAD_CONST",
    101: "LOAD_NAME",
    102: "BUILD_TUPLE",
    103: "BUILD_LIST",
    104: "BUILD_MAP",
    105: "LOAD_ATTR",
    106: "COMPARE_OP",
    107: "IMPORT_NAME",
    108: "IMPORT_FROM",
    110: "JUMP_FORWARD",
    111: "JUMP_IF_FALSE",
    112: "JUMP_IF_TRUE",
    113: "JUMP_ABSOLUTE",
    116: "LOAD_GLOBAL",
    119: "CONTINUE_LOOP",
    120: "SETUP_LOOP",
    121: "SETUP_EXCEPT",
    122: "SETUP_FINALLY",
    124: "LOAD_FAST",
    125: "STORE_FAST",
    126: "DELETE_FAST",
    130: "RAISE_VARARGS",
    131: "CALL_FUNCTION",
    132: "MAKE_FUNCTION",
    133: "BUILD_SLICE",
    134: "MAKE_CLOSURE",
    135: "LOAD_CLOSURE",
    136: "LOAD_DEREF",
    137: "STORE_DEREF",
    140: "CALL_FUNCTION_VAR",
    141: "CALL_FUNCTION_KW",
    142: "CALL_FUNCTION_VAR_KW",
    143: "EXTENDED_ARG",
}
RELATIVE = {93, 110, 111, 112, 120, 121, 122}
ABSOLUTE = {113, 119}
NAME_OPS = {90, 91, 95, 96, 97, 98, 101, 105, 107, 108, 116}
LOCAL_OPS = {124, 125, 126}
DEREF_OPS = {135, 136, 137}
FLOAT_TEXT = re.compile(
    rb"[+-]?(?:(?:[0-9]+(?:\.[0-9]*)?|\.[0-9]+)(?:[eE][+-]?[0-9]+)?|inf(?:inity)?|nan)", re.I
)


def instructions(data):
    """Yield (byte offset, opcode, effective unsigned argument or None), preserving prefixes."""
    pc, prefix = 0, None
    while pc < len(data):
        op = data[pc]
        if op not in OP:
            raise Invalid(f"unknown 2.5 opcode {op} at co_code+{pc}")
        arg = None
        if op >= 90:
            if len(data) - pc < 3:
                raise Invalid(f"truncated opcode argument at co_code+{pc}")
            arg = (prefix or 0) | data[pc + 1] | (data[pc + 2] << 8)
        elif prefix is not None:
            raise Invalid(f"EXTENDED_ARG on argumentless opcode at co_code+{pc}")
        if op == 143 and (prefix is not None or arg > 0x7FFF):
            raise Invalid(f"unsupported wide EXTENDED_ARG at co_code+{pc}")
        prefix = (arg << 16) if op == 143 else None
        yield pc, op, arg
        pc += 1 if arg is None else 3
    if prefix is not None:
        raise Invalid("dangling EXTENDED_ARG")


def check_code(c):
    if min(c.argcount, c.nlocals, c.stacksize, c.flags, c.firstlineno) < 0:
        raise Invalid("negative code header/firstlineno")
    formal = c.argcount + bool(c.flags & 4) + bool(c.flags & 8)
    if c.nlocals != len(c.varnames) or formal > c.nlocals:
        raise Invalid("inconsistent argument/local table")
    if len(c.lnotab) % 2:
        raise Invalid("odd lnotab length")
    if sum(memoryview(c.lnotab)[::2]) > len(c.code):
        raise Invalid("lnotab address exceeds instruction stream")
    if not c.code:
        raise Invalid("empty instruction stream")
    bounds = bytearray(len(c.code) + 1)
    bounds[-1] = 1  # allow one-past-end block boundary
    jumps = False
    for pc, op, arg in instructions(c.code):
        bounds[pc] = 1
        if op == 100:
            limit = len(c.consts)
        elif op in NAME_OPS:
            limit = len(c.names)
        elif op in LOCAL_OPS:
            limit = c.nlocals
        elif op in DEREF_OPS:
            limit = len(c.freevars) + len(c.cellvars)
        elif op == 106:
            limit = 12
        elif op in RELATIVE or op in ABSOLUTE:
            jumps = True
            continue
        else:
            continue
        if arg >= limit:
            raise Invalid(f"{OP[op]} index {arg} outside table at co_code+{pc}")
    if jumps:
        for pc, op, arg in instructions(c.code):
            if op in RELATIVE:
                dst = pc + 3 + arg
            elif op in ABSOLUTE:
                dst = arg
            else:
                continue
            if dst >= len(bounds) or not bounds[dst]:
                raise Invalid(f"{OP[op]} invalid boundary {dst} at co_code+{pc}")


class Reader:
    def __init__(self, data):
        if len(data) > MAX_FILE:
            raise Invalid("file too large")
        if len(data) < 8 or data[:4] != MAGIC:
            raise Invalid("not released CPython 2.5 magic b3f20d0a with 8-byte header")
        self.data = data
        self.pos = 8
        self.refs = []
        self.nodes = self.logical_bytes = self.codes = self.op_bytes = 0

    def take(self, n):
        start = self.pos
        if not 0 <= n <= len(self.data) - start:
            raise Invalid(f"bad field length {n} at file+{start}")
        self.pos += n
        return self.data[start : self.pos]

    def i32(self):
        return int.from_bytes(self.take(4), "little", signed=True)

    def charge(self, size):
        self.logical_bytes += size
        if self.logical_bytes > MAX_LOGICAL_BYTES:
            raise Invalid("logical-byte budget exceeded")

    def float_text(self):
        text = self.take(self.take(1)[0])
        if not FLOAT_TEXT.fullmatch(text):
            raise Invalid("unsupported legacy float spelling")
        return text

    @staticmethod
    def expect(v, kind):
        if v.kind != kind:
            raise Invalid(f"expected {kind}, found {v.kind}")
        return v.data

    def obj(self, depth=0):
        self.nodes += 1
        if depth > MAX_DEPTH or self.nodes > MAX_NODES:
            raise Invalid("object/depth budget exceeded")
        tag = self.take(1)
        if tag in (b"N", b"S", b"."):
            return Value({b"N": "none", b"S": "stop_iteration", b".": "ellipsis"}[tag], None)
        if tag in (b"T", b"F"):
            return Value("bool", tag == b"T")
        if tag == b"i":
            return Value("int", self.i32())
        if tag == b"I":
            return Value("int64_wire", int.from_bytes(self.take(8), "little", signed=True))
        if tag == b"l":
            n = self.i32()
            digits = self.take(2 * abs(n))
            if digits and (
                digits[-2:] == b"\0\0" or any(digits[k] & 0x80 for k in range(1, len(digits), 2))
            ):
                raise Invalid("invalid base-32768 long digits")
            return Value("long", (n < 0, digits))
        if tag == b"g":
            return Value("float64", self.take(8))
        if tag == b"y":
            return Value("complex128", self.take(16))
        if tag == b"f":
            return Value("float_text", self.float_text())
        if tag == b"x":
            return Value("complex_text", (self.float_text(), self.float_text()))
        if tag in (b"s", b"t", b"R", b"u"):
            if tag == b"R":
                idx = self.i32()
                if not 0 <= idx < len(self.refs):
                    raise Invalid("invalid interned string reference")
                raw = self.refs[idx]
            else:
                raw = self.take(self.i32())
                if tag == b"t":
                    self.refs.append(raw)
            self.charge(len(raw))
            if tag == b"u":
                try:
                    raw.decode("utf-8", "surrogatepass")
                except UnicodeDecodeError as exc:
                    raise Invalid("invalid Unicode constant") from exc
            return Value("unicode" if tag == b"u" else "bytes", raw)
        if tag == b"(":
            count = self.i32()
            if not 0 <= count <= min(len(self.data) - self.pos, MAX_NODES - self.nodes):
                raise Invalid("invalid tuple size")
            return Value("tuple", tuple(self.obj(depth + 1) for _ in range(count)))
        if tag == b"c":

            def field(kind):
                return self.expect(self.obj(depth + 1), kind)

            def strings():
                return tuple(self.expect(v, "bytes") for v in field("tuple"))

            c = Code(
                self.i32(),
                self.i32(),
                self.i32(),
                self.i32(),
                field("bytes"),
                field("tuple"),
                strings(),
                strings(),
                strings(),
                strings(),
                field("bytes"),
                field("bytes"),
                self.i32(),
                field("bytes"),
            )
            check_code(c)
            self.codes += 1
            self.op_bytes += len(c.code)
            return Value("code", c)
        raise Invalid(f"unsupported wire tag 0x{tag.hex()} at file+{self.pos - 1}")

    def root(self):
        root = self.expect(self.obj(), "code")
        if self.pos != len(self.data):
            raise Invalid("trailing data after root code")
        return root


def digest(data):
    return hashlib.sha256(data).hexdigest()


def short(v):
    if isinstance(v, bytes):
        if len(v) <= 48:
            return {"hex": v.hex()}
        return {"bytes": len(v), "sha256": digest(v)}
    if isinstance(v, tuple):
        return [short(x) for x in v]
    return v


def inst_info(inst):
    if inst is None:
        return None
    off, op, arg = inst
    return {"offset": off, "opcode": op, "mnemonic": OP[op], "arg": arg}


class Differences:
    def __init__(self, limit):
        if not 0 <= limit <= MAX_DETAILS:
            raise Invalid(f"max_diffs must be 0..{MAX_DETAILS}")
        self.limit = limit
        self.counts = dict(semantic=0, location=0, header=0)
        self.details = {k: [] for k in self.counts}
        self.scopes = {}
        self.scope_names = {}
        self.paired_codes = 0

    def add(self, channel, scope, field, left, right):
        self.counts[channel] += 1
        if scope is not None:
            entry = self.scopes.setdefault(scope, {})
            entry[channel] = entry.get(channel, 0) + 1
        if len(self.details[channel]) < self.limit:
            self.details[channel].append({"path": field, "left": short(left), "right": short(right)})

    def values(self, a, b, path, scope):
        if a.kind != b.kind:
            self.add("semantic", scope, path + ".type", a.kind, b.kind)
        elif a.kind == "code":
            self.code(a.data, b.data, path)
        elif a.kind == "tuple":
            self.seq(a.data, b.data, path, scope, self.values)
        elif a.data != b.data:
            self.add("semantic", scope, path + "." + a.kind, a.data, b.data)

    def seq(self, a, b, path, scope, visit=None):
        if len(a) != len(b):
            self.add("semantic", scope, path + ".length", len(a), len(b))
        for i, (left, right) in enumerate(zip(a, b)):
            if visit is not None:
                visit(left, right, f"{path}[{i}]", scope)
            elif left != right:
                self.add("semantic", scope, f"{path}[{i}]", left, right)

    def code(self, a, b, path):
        self.paired_codes += 1
        for name in (
            "argcount",
            "nlocals",
            "stacksize",
            "flags",
            "name",
            "filename",
            "firstlineno",
            "lnotab",
        ):
            left, right = getattr(a, name), getattr(b, name)
            if left != right:
                channel = "location" if name in ("filename", "firstlineno", "lnotab") else "semantic"
                self.add(channel, path, path + ".co_" + name, left, right)
        for name in ("names", "varnames", "freevars", "cellvars"):
            self.seq(getattr(a, name), getattr(b, name), path + ".co_" + name, path)
        if a.code != b.code:
            for i, (left, right) in enumerate(zip_longest(instructions(a.code), instructions(b.code))):
                if left is None or right is None or left[1:] != right[1:]:
                    self.add(
                        "semantic",
                        path,
                        f"{path}.co_code.instruction[{i}]",
                        inst_info(left),
                        inst_info(right),
                    )
        self.seq(a.consts, b.consts, path + ".co_consts", path, self.values)
        if path in self.scopes:

            def label(name):
                return name.decode("ascii", "backslashreplace") if len(name) <= 96 else short(name)

            self.scope_names[path] = [label(a.name), label(b.name)]


def compare_bytes(left, right, max_diffs=32):
    """Compare supported compiled-object fields; no behavior/VM-equivalence claim."""
    differences = Differences(max_diffs)

    def parse(data, side):
        try:
            r = Reader(data)
            c = r.root()
        except Invalid as exc:
            raise Invalid(f"{side}: {exc}") from exc
        return c, {
            "sha256": digest(data),
            "size": len(data),
            "magic": MAGIC.hex(),
            "header_mtime": int.from_bytes(data[4:8], "little"),
            "code_objects": r.codes,
            "opcode_bytes": r.op_bytes,
        }

    a, la = parse(left, "left")
    identical = left == right
    if identical:
        # Identity never bypasses validation: the complete left object was checked above.
        rb = la.copy()
        differences.paired_codes = la["code_objects"]
    else:
        b, rb = parse(right, "right")
        if la["header_mtime"] != rb["header_mtime"]:
            differences.add("header", None, "header.mtime", la["header_mtime"], rb["header_mtime"])
        differences.code(a, b, "root")
    counts = differences.counts
    verdict = (
        "SEMANTIC_DIFFERENCE"
        if counts["semantic"]
        else "METADATA_ONLY"
        if counts["header"] or counts["location"]
        else "IDENTICAL"
        if identical
        else "REPRESENTATION_ONLY"
    )
    return {
        "schema": "py25-pair/1",
        "verdict": verdict,
        "semantic_equal": not counts["semantic"],
        "byte_identical": identical,
        "left": la,
        "right": rb,
        "paired_code_objects": differences.paired_codes,
        "counts": counts,
        "scope_counts": differences.scopes,
        "scope_names": differences.scope_names,
        "details": differences.details,
        "omitted": {k: n - len(differences.details[k]) for k, n in counts.items()},
    }


def read_bounded(path):
    with open(path, "rb") as f:
        data = f.read(MAX_FILE + 1)
    if len(data) > MAX_FILE:
        raise Invalid(f"{path}: file too large")
    return data


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("left")
    ap.add_argument("right")
    ap.add_argument(
        "--strict", action="store_true", help="require exact .pyc bytes including metadata/wire form"
    )
    ap.add_argument(
        "--max-diffs", type=int, default=32, help="per-channel detail cap; counts are never capped"
    )
    args = ap.parse_args(argv)
    try:
        result = compare_bytes(read_bounded(args.left), read_bounded(args.right), args.max_diffs)
    except (OSError, Invalid) as exc:
        print(json.dumps({"schema": "py25-pair/1", "verdict": "INVALID_OR_UNSUPPORTED", "error": str(exc)}))
        return 2
    print(json.dumps(result, separators=(",", ":")))
    return 0 if result["byte_identical" if args.strict else "semantic_equal"] else 1


if __name__ == "__main__":
    sys.exit(main())
