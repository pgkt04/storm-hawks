"""Check integer pilot generation. Reads and generates text; compiles and runs nothing.

Statements (not comments) are parsed back into P-Code operations and compared
with the export. Deliberately wrong statements must be noticed, wrong or
unproved exports must be refused, and W1 x87 output must not change.
"""
import argparse
import contextlib
import copy
import io
import json
from pathlib import Path
import re
import sys

sys.path.insert(0, str(Path(__file__).parent))
import lift_emit

SIZE = {"u8": 1, "u16": 2, "u32": 4, "u64": 8}
ATOM = r"get\(s, reg::\w+\)|u_[0-9a-f]+(?:_\d)?|o\d+|u(?:8|16|32|64)\{0x[0-9a-f]+\}"


def parse(header):
    """Return {va: operations}; each LOAD carries the op index of the access it uses."""
    registers = {name: ("register", int(offset, 16), SIZE[kind]) for kind, offset, name in
                 re.findall(r"Register<(\w+), (0x[0-9a-f]+)> (\w+)\{\};", header)}
    result, hooks = {}, []
    parts = re.split(r"^    case (0x[0-9a-f]+): \{.*$", header, flags=re.M)
    for va, body in zip(parts[1::2], parts[2::2]):
        body = body.split("\n    }\n", 1)[0]
        body = re.sub(r"const auto stop = .*?\n        \};\n", "", body, flags=re.S)
        ops, widths, reads = [], {}, {}

        def atom(text):
            if text.startswith("get"):
                return registers[text[12:-1]]
            if text.startswith("u_"):
                return "unique", int(text[2:].split("_")[0], 16), widths[text]
            kind, value = text[:-1].split("{")
            return "const", int(value, 16), SIZE[kind]

        for line in filter(None, map(str.strip, body.splitlines())):
            if line.startswith("//") or re.fullmatch(r"constexpr Insn insn\{\w+, \d+\};", line):
                continue
            if m := re.fullmatch(r"(u\d+) o(\d+)\{\};", line):
                assert int(m[2]) == len(ops), line
                reads[f"o{m[2]}"] = [m[1], None]
            elif m := re.fullmatch(rf"if \(const Status st = h\.load\(insn\.at\((\d+)\), ({ATOM}), "
                                   r"(o\d+)\); st != Status::ok\) return stop\((\d+), st\);", line):
                assert int(m[1]) == int(m[4]) == len(ops) == int(m[3][1:]), line
                reads[m[3]][1] = atom(m[2])
            elif m := re.fullmatch(rf"h\.add_adjust_flag\(insn\.at\((\d+)\), ({ATOM}), ({ATOM})\);", line):
                hooks.append((int(va, 16), int(m[1]), len(ops), atom(m[2]), atom(m[3])))
            elif line == 'h.imul_flags(get(s, reg::CF));':
                hooks.append((int(va, 16), len(ops), 'imul_flags'))
            elif m := re.fullmatch(rf"return Exit\{{ExitKind::ret, insn\.at\((\d+)\), ({ATOM}), 0, "
                                   r"Status::ok\};", line):
                assert int(m[1]) == len(ops), line
                ops.append(("RETURN", None, [atom(m[2])], None))
            else:
                m = re.fullmatch(r"(?:set\(s, reg::(\w+), (.*)\)|(?:(\[\[maybe_unused\]\] )?(u\d+) )?"
                                 r"(u_\w+) = (.*));", line)
                assert m, line
                value = m[2] or m[6]
                args = re.findall(ATOM, value)
                source = None
                if value in reads:
                    kind, address = reads[value]
                    assert address, line
                    op, ins, width, source = "LOAD", [address], SIZE[kind], int(value[1:])
                elif re.fullmatch(ATOM, value):
                    op, ins = "COPY", [atom(value)]
                    width = ins[0][2]
                else:
                    f = re.fullmatch(rf"(\w+)<(\w+)(?:, (\d+))?>\((?:{ATOM})(?:, (?:{ATOM}))?\)", value)
                    assert f, line
                    op, ins, width = f[1].upper(), [atom(a) for a in args], SIZE[f[2]]
                    if op == "SUBPIECE":
                        ins.append(("const", int(f[3]), 4))
                    elif op not in ("INT_ZEXT", "INT_SEXT"):
                        assert width == ins[0][2], line
                        if op in lift_emit.PREDICATE | {"POPCOUNT"}:
                            width = 1
                if m[1]:
                    out = registers[m[1]]
                else:
                    if m[4]:
                        assert m[5] not in widths, line
                        widths[m[5]] = SIZE[m[4]]
                    out = "unique", int(m[5][2:].split("_")[0], 16), widths[m[5]]
                assert out[2] == width, line
                ops.append((op, out, ins, source))
        result[int(va, 16)] = ops
    return result, hooks


def expected(data):
    """The export, with every LOAD of one instruction attributed to its first access."""
    result, hooks = {}, []
    for insn in (i for u in data["units"] for i in u["instructions"]):
        va, rows, first = int(insn["va"], 16), [], None
        for i, o in enumerate(insn["ops"]):
            ins = [lift_emit.varnode(v) for v in o["inputs"]]
            if o["op"] == "LOAD":
                ins, first = ins[1:], i if first is None else first
            if o["op"] == "INT_CARRY":
                hooks.append((va, i, i, *ins))
            rows.append((o["op"], lift_emit.varnode(o["out"]), ins,
                         first if o["op"] == "LOAD" else None))
        if insn['mnemonic'] == 'IMUL':
            hooks.append((va, len(rows), 'imul_flags'))
        result[va] = rows
    return result, hooks


WRONG_TEXT = [  # one deliberate wrong emission each
    ('h.imul_flags(get(s, reg::CF));', ''),
    ("int_zext<u32>", "int_sext<u32>"),
    ("u16 o1{}", "u32 o1{}"),
    ("int_mult<u64>(u_76700, u_76800)", "int_mult<u64>(u_76700, u_76700)"),
    ("subpiece<u32, 0>", "subpiece<u32, 4>"),
    ("int_notequal<u64>", "int_equal<u64>"),
    ("u32{0x104}", "u32{0x105}"),
    ("add_adjust_flag(insn.at(2), get(s, reg::EAX)", "add_adjust_flag(insn.at(2), get(s, reg::ECX)"),
    ("        u_17200 = o1;\n", ""),
]


def cases(data):
    """(name, expected refusal or None if it must generate, changed export)."""
    movzx, imul, add = 0x62ED90, 0x62ED95, 0x62ED9B

    def case(name, refusal, va, change, registers=()):
        changed = copy.deepcopy(data)
        changed["registers"] += registers
        insn = next(i for u in changed["units"] for i in u["instructions"] if int(i["va"], 16) == va)
        change(insn["ops"], insn)
        return name, refusal, changed

    def op(kind, out, *ins, **extra):
        return {"op": kind, "out": out, "inputs": list(ins), **extra}

    def u(offset, size):
        return ["unique", hex(offset), size]

    def r(offset, size):
        return ["register", hex(offset), size]

    def c(value, size):
        return ["const", hex(value), size]
    unproved = "not provably the same read"
    return [
        case("store between repeated loads", "cannot be rolled back", add, lambda o, _: o.insert(
            3, op("STORE", None, c(0x1A1, 4), r(0x10, 4), r(0, 4), space="ram"))),
        case("address recomputed between loads", unproved, add, lambda o, _: o.insert(3, o[0])),
        case("address changed through an alias", unproved, add, lambda o, _: (
            [o[i]["inputs"].__setitem__(1, r(4, 4)) for i in (1, 3, 5)],
            o.insert(3, op("COPY", r(5, 1), c(1, 1)))), [["CH", "0x5", 1]]),
        case("loaded value changed between loads", unproved, add, lambda o, _: o.insert(
            3, op("COPY", u(0x17200, 4), c(5, 4)))),
        case("load overwrites its own address", unproved, add, lambda o, _: o.__setitem__(
            slice(None), json.loads(json.dumps(o).replace("0x17200", "0x6600")))),
        case("second load from another address", unproved, add,
             lambda o, _: o[3]["inputs"].__setitem__(1, r(0x10, 4))),
        case("second load at another width", unproved, add, lambda o, _: o[3].update(out=u(0x17200, 2))),
        case("repeated load in an unreviewed form", "needs a reviewed rule", movzx,
             lambda o, _: o.insert(2, o[1])),
        case("carry on other operands", "not the added operands", add,
             lambda o, _: o[2]["inputs"].__setitem__(0, r(4, 4))),
        case("partial read of a temporary", "read before definition", add,
             lambda o, _: o[9]["inputs"].__setitem__(0, u(0x17200, 1))),
        case("read of a temporary overwritten at another width", "read before definition", add,
             lambda o, _: o.insert(2, op("COPY", u(0x17202, 1), c(1, 1)))),
        case("temporary reused at another width", None, add,
             lambda o, _: (o[10].update(out=u(0x49800, 1)), o[11]["inputs"].__setitem__(0, u(0x49800, 1)))),
        case("80-bit integer load", "unsupported access width", movzx, lambda o, _: o[1].update(out=u(0x17100, 10))),
        case("extension that does not widen", "not a widening", movzx, lambda o, _: (
            o[1].update(out=u(0x17100, 4)), o[2]["inputs"].__setitem__(0, u(0x17100, 4)))),
        case("MOVZX with a sign extension", "does not end in a zero extension", movzx,
             lambda o, _: o[2].update(op="INT_SEXT")),
        case("slice past its operand", "exceeds its operand", imul,
             lambda o, _: o[4]["inputs"].__setitem__(1, c(5, 4))),
        case("variable slice offset", "not constant", imul,
             lambda o, _: o[4]["inputs"].__setitem__(1, r(0, 4))),
        case("multiply keeping the high half", "not the low half", imul,
             lambda o, _: (o[3]["inputs"].__setitem__(1, c(4, 4)), o[4]["inputs"].__setitem__(1, c(0, 4)))),
        case("unsigned multiply", "unreviewed multiply shape", imul, lambda o, _: o[0].update(op="INT_ZEXT")),
        case("multiply without OF", "unreviewed multiply shape", imul, lambda o, _: o.pop()),
        case("multiply writing OF then CF", "does not set CF and OF", imul, lambda o, _: (
            o[6].update(out=r(0x20B, 1)), o[7].update(out=r(0x200, 1), inputs=[r(0x20B, 1)]))),
        case("overflow against an operand", "does not compare the result", imul,
             lambda o, _: o[6]["inputs"].__setitem__(1, u(0x76700, 8))),
        case("unlisted form", "no reviewed form", imul, lambda _, i: i.update(mnemonic="MUL")),
        case("unlisted opcode", "no emission rule", imul, lambda o, _: o[2].update(op="INT_DIV")),
    ]


def run_cli(*arguments):
    saved, sys.argv = sys.argv, ["lift_emit.py", *map(str, arguments)]
    try:
        with contextlib.redirect_stdout(io.StringIO()):
            lift_emit.main()
    finally:
        sys.argv = saved


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("integer_pilot", type=Path)
    parser.add_argument("x87_pilot", type=Path)
    parser.add_argument("x87_registers", type=Path)
    parser.add_argument("w1_generated", type=Path, help="W1 derived/lift/generated")
    parser.add_argument("output", type=Path, help="directory for the integer files")
    args = parser.parse_args()

    raw = args.integer_pilot.read_bytes()
    data = json.loads(raw)
    name, header, probe, report, extended = lift_emit.lower(raw, None)
    assert name == "integer_pilot" and extended
    want = expected(data)
    assert parse(header) == want, "emitted statements differ from the P-Code"
    lines = header.split("\n")
    for region in report["regions"]:
        for row in region["instructions"]:
            for i, o in enumerate(row["ops"]):
                first, last = o["lines"]
                assert lines[first - 1].strip() == f"// {i}: {o['op']}", (row["va"], i)
                calls = "\n".join(lines[first - 1:last]).count("h.load(")
                assert calls == (o["category"] == "host_memory"), (row["va"], i)

    for old, new in WRONG_TEXT:
        assert old in header, old
        try:
            same = parse(header.replace(old, new, 1)) == want
        except (AssertionError, KeyError):
            same = False
        assert not same, f"undetected wrong emission: {old}"

    refused, accepted = {}, []
    for case, refusal, changed in cases(data):
        try:
            _, text, *_ = lift_emit.lower(json.dumps(changed).encode(), None)
        except lift_emit.LiftError as error:
            assert refusal and refusal in str(error), f"{case}: {error}"
            refused[case] = str(error)
        else:
            assert refusal is None, f"accepted: {case}"
            assert parse(text) == expected(changed), case
            accepted.append(case)

    x87 = lift_emit.lower(args.x87_pilot.read_bytes(), args.x87_registers.read_bytes())
    assert x87[0] == "x87_pilot" and not x87[4]
    for file, text in (("x87_pilot.hpp", x87[1]), ("x87_pilot_probe.cpp", x87[2]),
                       ("coverage.json", json.dumps(x87[3], indent=1) + "\n")):
        assert (args.w1_generated / file).read_bytes() == text.encode(), f"W1 {file} changed"

    run_cli(args.integer_pilot, "-", args.output)
    files = {f"{name}.hpp": header, f"{name}_probe.cpp": probe,
             "coverage.json": json.dumps(report, indent=1) + "\n"}
    before = {}
    for file, text in files.items():
        assert (args.output / file).read_bytes() == text.encode(), file
        before[file] = (args.output / file).stat().st_mtime_ns
    run_cli(args.integer_pilot, "-", args.output)
    assert before == {f: (args.output / f).stat().st_mtime_ns for f in files}, "warm run wrote"

    print(json.dumps({"totals": report["totals"], "ops_round_tripped": sum(map(len, want[0].values())),
                      "wrong_emissions_detected": len(WRONG_TEXT), "exports_refused": refused,
                      "exports_accepted": accepted, "w1_x87_files_byte_identical": 3,
                      "warm_run_writes": 0}, indent=1))


if __name__ == "__main__":
    main()
