"""Check emitted C++ against the P-Code export. Reads text only; runs no lifted code.

Statements (not comments) are parsed back into P-Code operations and compared
with the export in order. Wrong inputs must stop the generator.
"""
import argparse
import copy
import hashlib
import json
import re
import struct
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).parent))
import lift_emit

SIZE = {"u8": 1, "u32": 4, "F80": 10}
ATOM = r"get\(s, reg::\w+\)|u_[0-9a-f]+|u(?:8|32)\{0x[0-9a-f]+\}"
HOST = re.compile(r"if \(const Status st = h\.(\w+)\(insn\.at\((\d+)\), (.*)\); "
                  r"st != Status::ok\) return stop\((\d+), st\);")


def parse_back(text):
    registers = {m[3]: ("register", int(m[2], 16), SIZE[m[1]]) for m in re.finditer(
        r"Register<(\w+), (0x[0-9a-f]+)> (\w+)\{\};", text)}
    result, extras, frames = {}, {}, {}
    blocks = re.split(r"^    case (0x[0-9a-f]+): \{.*$", text, flags=re.M)
    for va, body in zip(blocks[1::2], blocks[2::2]):
        body = body.split("\n    }\n", 1)[0]
        frames[int(va, 16)] = {
            "insn": [[int(addr, 0), int(width)] for addr, width in re.findall(r"Insn insn\{(\w+), (\d+)\};", body)],
            "saved": re.findall(r"const \w+ saved_(\w+) = get\(s, reg::\1\);", body),
            "restored": re.findall(r"set\(s, reg::(\w+), saved_\1\);", body),
            "aborts": body.count("h.x87_abort("),
            "shape": [int(n, 0) for m in re.finditer(r"X87Shape shape\{(-?\d+), (\w+)\};", body)
                      for n in m.groups()],
            "continuation": [int(n, 16) for n in re.findall(
                r"ExitKind::call, insn\.at\(\d+\), \w+, (\w+),", body)],
        }
        body = re.sub(r"const auto stop = .*?\n        \};\n", "", body, flags=re.S)
        ops, uniques, pending, extra = [], {}, None, []

        def atom(s):
            if s.startswith("get"):
                return registers[s[12:-1]]
            if s.startswith("u_"):
                return ("unique", int(s[2:], 16), uniques[s])
            kind, value = s[:-1].split("{")
            return ("const", int(value, 16), SIZE[kind])

        def target(s):
            m = re.fullmatch(r"set\(s, reg::(\w+), (.*)\);", s)
            if m:
                return registers[m[1]], m[2]
            m = re.fullmatch(r"(?:(u8|u32|F80) )?(u_[0-9a-f]+) = (.*);", s)
            assert m, s
            if m[1]:
                assert m[2] not in uniques, s
                uniques[m[2]] = SIZE[m[1]]
            return ("unique", int(m[2][2:], 16), uniques[m[2]]), m[3]

        for line in filter(None, map(str.strip, body.splitlines())):
            if line.startswith(("//", "constexpr ", "const u32 saved_", "const F80 saved_",
                                "h.", "if (const Status st = h.x87_begin", "return Exit{ExitKind::stopped")):
                if line.startswith("h."):
                    extra.append((len(ops), line.split("(")[0],
                                  [atom(a) for a in re.findall(ATOM, line)]))
                continue
            if re.fullmatch(r"(u32|F32|F80) o\d+\{\};", line):
                continue
            m = HOST.fullmatch(line)
            if m:
                assert int(m[2]) == int(m[4]) == len(ops), line
                args = [atom(a) for a in re.findall(ATOM, m[3])]
                if m[1] == "store":
                    ops.append(("STORE", None, args))
                else:
                    assert m[3].endswith(f", o{m[2]}"), line
                    pending = (m[1].upper(), args)
                continue
            m = re.fullmatch(r"return Exit\{ExitKind::call, insn\.at\(\d+\), (0x\w+), (0x\w+), Status::ok\};", line)
            if m:
                ops.append(("CALL", None, [("ram", int(m[1], 16), 4)]))
                continue
            m = re.fullmatch(rf"return Exit\{{ExitKind::ret, insn\.at\(\d+\), ({ATOM}), 0, Status::ok\}};", line)
            if m:
                ops.append(("RETURN", None, [atom(m[1])]))
                continue
            # Evaluate the source before a first definition becomes visible.
            value = re.sub(r"^(?:set\(s, reg::\w+, |(?:\w+ )?u_\w+ = )", "", line)
            args = [atom(a) for a in re.findall(ATOM, value)]
            out, value = target(line)
            if pending:
                assert re.fullmatch(rf"o{len(ops)}(\.bits)?", value), line
                ops.append((pending[0], out, pending[1]))
                pending = None
            elif re.fullmatch(ATOM, value):
                ops.append(("COPY", out, args))
            else:
                m = re.fullmatch(rf"(\w+)<(\w+)>\((?:{ATOM})(?:, (?:{ATOM}))?\)", value)
                assert m and SIZE[m[2]] == args[0][2], line
                ops.append((m[1].upper(), out, args))
        assert pending is None
        result[int(va, 16)], extras[int(va, 16)] = ops, extra
    return result, extras, frames


def check_frames(data, names, extras, frames):
    """Check what surrounds the operations: identity, rollback, hooks, continuation."""
    host = {"LOAD", "STORE", "FLOAT2FLOAT", "FLOAT_ADD", "FLOAT_MULT"}
    for insn in (i for u in data["units"] for i in u["instructions"]):
        va, ops = int(insn["va"], 16), insn["ops"]
        frame, hooks = frames[va], extras[va]
        needs_site = any(o["op"] in host | {"INT_CARRY", "CALL", "RETURN"} for o in ops)
        assert frame["insn"] == ([[va, insn["bytes"]]] if needs_site else []), insn["va"]
        written, need_restore = [], []
        for o in ops:
            if o["op"] in host:
                need_restore = list(written)
            if o["out"] and o["out"][0] == "register":
                name = names[int(o["out"][1], 16), o["out"][2]]
                written += [name] if name not in written else []
        assert frame["saved"] == frame["restored"] == need_restore, insn["va"]
        calls = any(o["op"] == "CALL" for o in ops)
        assert frame["continuation"] == ([va + insn["bytes"]] if calls else []), insn["va"]
        if insn["mnemonic"].startswith("F"):
            delta = {"FLD": 1, "FADDP": -1, "FSTP": -1}.get(insn["mnemonic"], 0)
            reads = {"FLD": 0, "FADDP": 3}.get(insn["mnemonic"], 1)
            assert frame["shape"] == [delta, reads] and frame["aborts"] == 1, insn["va"]
            assert hooks == [(len(ops), "h.x87_commit", [])], insn["va"]
        else:
            assert not frame["shape"] and not frame["aborts"], insn["va"]
            carry = [(i, "h.add_adjust_flag", [lift_emit.varnode(v) for v in o["inputs"]])
                     for i, o in enumerate(ops) if o["op"] == "INT_CARRY"]
            assert hooks == carry, insn["va"]


def expected(data):
    rows = {}
    for unit in data["units"]:
        for insn in unit["instructions"]:
            rows[int(insn["va"], 16)] = [
                (o["op"], lift_emit.varnode(o["out"]),
                 [lift_emit.varnode(v) for v in o["inputs"]][o["op"] in ("LOAD", "STORE"):])
                for o in insn["ops"]]
    return rows


def mutations(data):
    """One wrong export per rejection rule: (name, changed export)."""
    def make(name, change):
        d = copy.deepcopy(data)
        change({int(i["va"], 16): i for u in d["units"] for i in u["instructions"]}, d)
        return name, d

    def swap(ops, a, b):
        ops[a], ops[b] = ops[b], ops[a]
    return [
        make("unknown opcode", lambda i, d: i[0x6027A7]["ops"][4].update(op="FLOAT_DIV")),
        make("unreviewed form", lambda i, d: i[0x6027A7].update(mnemonic="FMULP")),
        make("dropped instruction", lambda i, d: d["units"][0]["instructions"].pop(4)),
        make("region end moved", lambda i, d: d["units"][1].update(end_exclusive="0x6634f2")),
        make("unmapped register", lambda i, d: i[0x6634D7]["ops"][0].update(out=["register", "0x14", 4])),
        make("narrow partial register", lambda i, d: i[0x6634D7]["ops"][0]["inputs"][0].__setitem__(2, 1)),
        make("unique read before write", lambda i, d: i[0x6027A0]["ops"].pop(0)),
        make("dropped stack copy", lambda i, d: i[0x6027A4]["ops"].pop(5)),
        make("reordered stack copies", lambda i, d: swap(i[0x6027A4]["ops"], 5, 6)),
        make("FSTP without pop", lambda i, d: i[0x6634E6].update(ops=i[0x6634E6]["ops"][:4])),
        make("FST popping", lambda i, d: i[0x6634DE]["ops"].extend(i[0x6634E6]["ops"][4:])),
        make("operand read after pop", lambda i, d: i[0x6027B0]["ops"].append(i[0x6027B0]["ops"].pop(1))),
        make("wrong return address", lambda i, d: i[0x6634D9]["ops"][1]["inputs"].__setitem__(2, ["const", "0x6634df", 4])),
        make("indirect call", lambda i, d: i[0x6634D9]["ops"][2].update(inputs=[["register", "0x0", 4]])),
        make("segment space", lambda i, d: i[0x6027A0]["ops"][1].update(space="register")),
        make("oversized constant", lambda i, d: i[0x6634EB]["ops"][8]["inputs"].__setitem__(1, ["const", "0x101", 1])),
        make("second store", lambda i, d: i[0x6634D6]["ops"].append(i[0x6634D6]["ops"][2])),
        make("repeated load", lambda i, d: i[0x6027A0]["ops"].insert(1, i[0x6027A0]["ops"][1])),
        make("double x87 load width", lambda i, d: i[0x6027BA]["ops"][10]["out"].__setitem__(2, 8)),
    ]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("pilot", type=Path)
    parser.add_argument("registers", type=Path)
    parser.add_argument("generated", type=Path)
    parser.add_argument("--image", type=Path, help="PE file; checks code hashes")
    args = parser.parse_args()
    pilot, registers = args.pilot.read_bytes(), args.registers.read_bytes()
    data = json.loads(pilot)
    text = (args.generated / "x87_pilot.hpp").read_text()
    again, report = lift_emit.generate(pilot, registers)
    assert text == again, "generated file differs from a fresh generation"
    assert json.loads((args.generated / "coverage.json").read_text()) == report
    assert [(row["va"], row["bytes"]) for region in report["regions"] for row in region["instructions"]] == [
        (insn["va"], insn["bytes"]) for unit in data["units"] for insn in unit["instructions"]]

    want = expected(data)
    names = {(int(where.split(":")[1], 16), size): name
             for name, where, size in json.loads(registers)}

    def compare(source):
        got, extras, frames = parse_back(source)
        assert list(got) == list(want) and got == want, "emitted statements differ from P-Code"
        check_frames(data, names, extras, frames)
    compare(text)

    # The comparison itself must notice a wrong emission.
    edits = [("reg::ST2, get(s, reg::ST1)", "reg::ST2, get(s, reg::ST0)"),
             ("float_mult(insn.at(4), get(s, reg::ST0), u_b1500",
              "float_mult(insn.at(4), u_b1500, get(s, reg::ST0)"),
             ("int_sub<u32>", "int_add<u32>"),
             ("add_adjust_flag(insn.at(0), get(s, reg::ESP), u32{0x10})",
              "add_adjust_flag(insn.at(0), get(s, reg::ESP), u32{0x14})"),
             ("int_carry<u32>(get(s, reg::ESP), u32{0x10})",
              "int_carry<u32>(get(s, reg::ESP), u32{0x14})"),
             ("            set(s, reg::ST3, saved_ST3);\n", ""),
             ("X87Shape shape{-1, 0x3}", "X87Shape shape{0, 0x3}"),
             ("0x6027a0, 0x6634de, Status::ok", "0x6027a0, 0x6634e0, Status::ok"),
             ("        h.x87_commit(insn.at(Site::whole_instruction), shape, s);\n", "")]
    for old, new in edits:
        assert old in text, old
        try:
            compare(text.replace(old, new, 1))
        except AssertionError:
            continue
        raise SystemExit(f"undetected wrong emission: {old}")

    rejected = {}
    for name, changed in mutations(data):
        try:
            lift_emit.generate(json.dumps(changed).encode(), registers)
        except lift_emit.LiftError as error:
            rejected[name] = str(error)
        else:
            raise AssertionError(f"accepted wrong input: {name}")

    image_checked = False
    if args.image:
        raw = args.image.read_bytes()
        assert hashlib.sha256(raw).hexdigest() == data["input"]["sha256"]
        pe = struct.unpack_from("<I", raw, 0x3C)[0]
        count, optional = struct.unpack_from("<H12xH", raw, pe + 6)
        base = struct.unpack_from("<I", raw, pe + 52)[0]
        table = [struct.unpack_from("<IIII", raw, pe + 24 + optional + 40 * i + 8) for i in range(count)]

        def code(va, size):
            for _, rva, length, offset in table:
                if rva <= va - base and va - base + size <= rva + length:
                    return raw[offset + va - base - rva:][:size]
            raise AssertionError(hex(va))
        for unit in data["units"]:
            start, end = int(unit["start"], 16), int(unit["end_exclusive"], 16)
            assert hashlib.sha256(code(start, end - start)).hexdigest() == unit["sha256"]
            for i in unit["instructions"]:
                assert hashlib.sha256(code(int(i["va"], 16), i["bytes"])).hexdigest() == i["sha256"]
        image_checked = True
    print(json.dumps({"instructions": len(want), "ops_round_tripped": sum(map(len, want.values())),
                      "wrong_emissions_detected": len(edits), "wrong_inputs_rejected": rejected,
                      "image_hashes_checked": image_checked}, indent=1))


if __name__ == "__main__":
    main()
