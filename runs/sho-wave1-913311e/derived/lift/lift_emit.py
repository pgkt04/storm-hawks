"""Emit C++20 from a Ghidra raw P-Code export (x87-static-pilot format).

Every rule is keyed on a P-Code opcode or an instruction form, never on an
address. Anything without a rule stops generation; nothing is skipped.
"""
import argparse
import hashlib
import json
from pathlib import Path

TYPES = {1: "u8", 4: "u32", 10: "F80"}
FLOATS = {4: "F32", 10: "F80"}
BINARY = {"INT_ADD", "INT_SUB", "INT_AND"}
PREDICATE = {"INT_EQUAL", "INT_SLESS", "INT_CARRY", "INT_SCARRY"}
FLOAT_BINARY = {"FLOAT_ADD", "FLOAT_MULT"}
FALLIBLE = {"LOAD", "STORE", "FLOAT2FLOAT"} | FLOAT_BINARY
TRANSFER = {"CALL", "RETURN"}
INPUTS = {"COPY": 1, "LOAD": 2, "STORE": 3, "FLOAT2FLOAT": 1, "POPCOUNT": 1,
          "CALL": 1, "RETURN": 1} | dict.fromkeys(BINARY | PREDICATE | FLOAT_BINARY, 2)

# Reviewed instruction forms: x87 stack delta (None: not x87) and architectural
# effects absent from the P-Code. An unlisted form stops generation.
X87_GAPS = ("pending-exception and device check", "TOP and tag word",
            "status word and condition codes", "last opcode",
            "data pointer and FP selectors")
POP_GAPS = X87_GAPS + ("popped register visible as ST7",)
FORMS = {
    "MOV": (None, ()), "LEA": (None, ()), "PUSH": (None, ()), "POP": (None, ()),
    "CALL": (None, ()), "RET": (None, ()), "ADD": (None, ("AF",)),
    "FLD": (1, X87_GAPS), "FMUL": (0, X87_GAPS), "FST": (0, X87_GAPS),
    "FADDP": (-1, POP_GAPS), "FSTP": (-1, POP_GAPS),
}


class LiftError(Exception):
    pass


def need(condition, where, message):
    if not condition:
        raise LiftError(f"{where}: {message}")


def varnode(raw):
    if raw is None:
        return None
    space, offset, size = raw
    return space, int(offset, 16), size


class Instruction:
    def __init__(self, raw, names):
        self.va = int(raw["va"], 16)
        self.length = raw["bytes"]
        self.end = self.va + self.length
        self.mnemonic = raw["mnemonic"]
        self.names = names
        self.ops = [(o["op"], varnode(o["out"]), [varnode(v) for v in o["inputs"]],
                     o.get("space")) for o in raw["ops"]]
        self.where = f"{self.va:#x} {self.mnemonic}"
        need(1 <= self.length <= 15, self.where, "bad instruction length")
        need(self.mnemonic in FORMS, self.where, "no reviewed form")
        self.x87, self.gaps = FORMS[self.mnemonic]
        self.check_ops()
        self.check_x87()
        self.saved = self.find_saved()

    def st(self, v):
        name = self.names.get(v[1:]) if v and v[0] == "register" else None
        return int(name[2]) if name and name.startswith("ST") else None

    def check_ops(self):
        defined = {}
        stored = False
        for i, (op, out, ins, space) in enumerate(self.ops):
            at = f"{self.where} op {i} {op}"
            need(op in INPUTS, at, "no emission rule")
            need(len(ins) == INPUTS[op], at, "wrong input count")
            need((out is None) == (op in TRANSFER | {"STORE"}), at, "unexpected output shape")
            for v in ins:
                if v[0] == "register":
                    need(v[1:] in self.names, at, "unmapped register")
                elif v[0] == "unique":
                    need(defined.get(v[1]) == v[2], at, "unique read before definition")
                elif v[0] == "const":
                    need(v[1] < 1 << 8 * v[2], at, "constant exceeds its width")
                else:
                    need(v[0] == "ram" and op == "CALL", at, "unsupported input space")
            if op in ("LOAD", "STORE"):
                need(space == "ram" and ins[0][0] == "const", at, "unsupported memory space")
                need(ins[1][2] == 4, at, "address is not 32-bit")
                need((out or ins[-1])[2] == 4, at, "unsupported access width")
            elif op == "COPY":
                need(out[2] == ins[0][2], at, "width change")
            elif op in BINARY | PREDICATE:
                need(ins[0][2] == ins[1][2] in (1, 4), at, "operand widths differ")
                need(out[2] == (1 if op in PREDICATE else ins[0][2]), at, "bad result width")
            elif op == "POPCOUNT":
                need(out[2] == 1 and ins[0][2] in (1, 4), at, "bad widths")
            elif op == "FLOAT2FLOAT":
                need({out[2], ins[0][2]} == {4, 10}, at, "unsupported conversion")
            elif op in FLOAT_BINARY:
                need([v[2] for v in (*ins, out)] == [10] * 3, at, "unsupported precision")
            elif op in TRANSFER:
                need(i == len(self.ops) - 1, at, "transfer is not last")
                need(ins[0][2] == 4, at, "target is not 32-bit")
            if op in FALLIBLE:
                need(not stored, at, "host effect after a store cannot be rolled back")
            stored |= op == "STORE"
            if out:
                need(out[2] in TYPES, at, "unsupported width")
                if out[0] == "register":
                    need(out[1:] in self.names, at, "unmapped register")
                else:
                    need(out[0] == "unique", at, "unsupported output space")
                    need(defined.get(out[1], out[2]) == out[2], at, "unique changes width")
                    need(not any(a != out[1] and a < out[1] + out[2] and out[1] < a + n
                                 for a, n in defined.items()), at, "overlapping uniques")
                    defined[out[1]] = out[2]
        kinds = [o[0] for o in self.ops]
        # Raw P-Code can repeat the one read of a memory operand; no rule merges them yet.
        need(kinds.count("LOAD") <= 1, self.where, "repeated load needs a reviewed rule")
        need((self.mnemonic == "CALL") == ("CALL" in kinds), self.where, "form/transfer mismatch")
        need((self.mnemonic == "RET") == ("RETURN" in kinds), self.where, "form/transfer mismatch")
        if self.mnemonic == "CALL":
            need(self.ops[-1][2][0][0] == "ram", self.where, "indirect call has no rule")
            pushed = [o[2][2] for o in self.ops if o[0] == "STORE"]
            need(pushed == [("const", self.end, 4)], self.where, "return address mismatch")
        if "AF" in self.gaps:
            need(kinds.count("INT_CARRY") == 1, self.where, "no unique carry for AF operands")
            at = kinds.index("INT_CARRY")
            need(self.ops[at][2][0][2] == 4, self.where, "AF rule covers 32-bit adds only")
            need(not FALLIBLE & set(kinds[at:]), self.where, "AF effect cannot be rolled back")

    def check_x87(self):
        """Derive the stack shape from the copies and compare it with the form."""
        writes_ip = any(o[1] and o[1][0] == "register" and
                        self.names[o[1][1:]] == "FPUInstructionPointer" for o in self.ops)
        touches = any(self.st(v) is not None for _, out, ins, _ in self.ops for v in (out, *ins))
        need(writes_ip == (self.x87 is not None), self.where, "x87 form/pointer mismatch")
        need(writes_ip or not touches, self.where, "x87 state outside an x87 form")
        self.st_read = 0
        if not writes_ip:
            return
        moves = [(self.st(o[1]), self.st(o[2][0]), i) for i, o in enumerate(self.ops)
                 if o[0] == "COPY" and TYPES[o[1][2]] == "F80"]
        pairs = [m[:2] for m in moves]
        push = [(None, 7)] + [(i, i - 1) for i in range(7, 0, -1)] + [(0, None)]
        pop = [(i, i + 1) for i in range(7)]
        delta = {(): 0, tuple(push): 1, tuple(pop): -1}.get(tuple(pairs))
        need(delta == self.x87, self.where, "x87 stack copies do not match the form")
        if delta == 1:
            first, last = self.ops[moves[0][2]][1], self.ops[moves[-1][2]][2][0]
            need(first == last, self.where, "push does not rotate through one temporary")
        moved = False
        for op, _, ins, _ in self.ops:
            if op in FLOAT_BINARY | {"FLOAT2FLOAT"}:
                for index in filter(lambda n: n is not None, map(self.st, ins)):
                    need(not moved, self.where, "x87 operand read after the stack moved")
                    self.st_read |= 1 << index
            moved |= op == "COPY" and self.st(ins[0]) is not None

    def find_saved(self):
        """Registers written before the last host effect that can refuse."""
        last = max((i for i, o in enumerate(self.ops) if o[0] in FALLIBLE), default=0)
        written = [o[1][1:] for o in self.ops[:last] if o[1] and o[1][0] == "register"]
        spans = list(dict.fromkeys(written))
        need(not any(a != b and a[0] < b[0] + b[1] and b[0] < a[0] + a[1]
                     for a in spans for b in spans), self.where, "aliased rollback registers")
        return spans

    def read(self, v):
        space, offset, size = v
        if space == "register":
            return f"get(s, reg::{self.names[offset, size]})"
        if space == "unique":
            return f"u_{offset:x}"
        return f"{TYPES[size]}{{{offset:#x}}}"

    def emit(self):
        lines = [f"case {self.va:#x}: {{  // {self.mnemonic}, {self.length} bytes"]
        put = lambda text: lines.append("    " + text)
        kinds = {o[0] for o in self.ops}
        if self.gaps or kinds & (FALLIBLE | TRANSFER):
            put(f"constexpr Insn insn{{{self.va:#x}, {self.length}}};")
        for v in self.saved:
            name = self.names[v]
            put(f"const {TYPES[v[1]]} saved_{name} = get(s, reg::{name});")
        if kinds & FALLIBLE:
            put("const auto stop = [&](u16 op, Status status) {")
            for v in self.saved:
                put(f"    set(s, reg::{self.names[v]}, saved_{self.names[v]});")
            if self.x87 is not None:
                put("    h.x87_abort(insn.at(op));")
            put("    return Exit{ExitKind::stopped, insn.at(op), 0, 0, status};")
            put("};")
        if self.x87 is not None:
            put(f"constexpr X87Shape shape{{{self.x87}, {self.st_read:#x}}};")
            put("if (const Status st = h.x87_begin(insn.at(Site::whole_instruction), shape, s);"
                " st != Status::ok)")
            put("    return Exit{ExitKind::stopped, insn.at(Site::whole_instruction), 0, 0, st};")
        spans, declared = [], set()

        def assign(out, value):
            if out[0] == "register":
                put(f"set(s, reg::{self.names[out[1:]]}, {value});")
            else:
                kind = "" if out[1] in declared else TYPES[out[2]] + " "
                declared.add(out[1])
                put(f"{kind}u_{out[1]:x} = {value};")

        for i, (op, out, ins, _) in enumerate(self.ops):
            first = len(lines)
            put(f"// {i}: {op}")
            if op == "INT_CARRY" and "AF" in self.gaps:
                put(f"h.add_adjust_flag(insn.at({i}), {self.read(ins[0])}, {self.read(ins[1])});")
            if op == "COPY":
                assign(out, self.read(ins[0]))
            elif op in BINARY | PREDICATE | {"POPCOUNT"}:
                args = ", ".join(map(self.read, ins))
                assign(out, f"{op.lower()}<{TYPES[ins[0][2]]}>({args})")
            elif op == "STORE":
                put(f"if (const Status st = h.store(insn.at({i}), {self.read(ins[1])}, "
                    f"{self.read(ins[2])}); st != Status::ok) return stop({i}, st);")
            elif op in FALLIBLE:
                if op == "LOAD":
                    kind, args, result = TYPES[out[2]], self.read(ins[1]), f"o{i}"
                else:
                    kind = FLOATS[out[2]]
                    args = ", ".join(f"F32{{{self.read(v)}}}" if v[2] == 4 else self.read(v)
                                     for v in ins)
                    result = f"o{i}.bits" if out[2] == 4 else f"o{i}"
                put(f"{kind} o{i}{{}};")
                put(f"if (const Status st = h.{op.lower()}(insn.at({i}), {args}, o{i}); "
                    f"st != Status::ok) return stop({i}, st);")
                assign(out, result)
            elif op == "CALL":
                put(f"return Exit{{ExitKind::call, insn.at({i}), {ins[0][1]:#x}, "
                    f"{self.end:#x}, Status::ok}};")
            elif op == "RETURN":
                put(f"return Exit{{ExitKind::ret, insn.at({i}), {self.read(ins[0])}, 0, "
                    "Status::ok};")
            spans.append((first, len(lines)))
        if self.x87 is not None:
            put("h.x87_commit(insn.at(Site::whole_instruction), shape, s);")
        lines.append("}")
        self.transfers = bool(self.ops) and self.ops[-1][0] in TRANSFER
        return lines, spans


def load_units(data, names):
    units = []
    for raw in data["units"]:
        start, end = int(raw["start"], 16), int(raw["end_exclusive"], 16)
        items = [Instruction(i, names) for i in raw["instructions"]]
        where = f"region {start:#x}"
        need(items and items[0].va == start and items[-1].end == end, where, "bounds mismatch")
        need(all(a.end == b.va for a, b in zip(items, items[1:])), where, "gap or overlap")
        need(all(end <= u["start"] or u["end"] <= start for u in units), where, "regions overlap")
        units.append({"start": start, "end": end, "function": int(raw["function_va"], 16),
                      "sha256": raw["sha256"], "items": items})
    need(units, "input", "no regions")
    return units


def category(op):
    if op in ("LOAD", "STORE"):
        return "host_memory"
    if op in FALLIBLE:
        return "host_float"
    return "transfer" if op in TRANSFER else "emitted_exact"


def generate(pilot_bytes, register_bytes):
    data = json.loads(pilot_bytes)
    names = {(int(where.removeprefix("register:"), 16), size): name
             for name, where, size in json.loads(register_bytes)}
    need(len(set(names.values())) == len(names), "registers", "duplicate name")
    source = data["input"]
    need(source["language"] == "x86:LE:32:default", "input", "unsupported language")
    units = load_units(data, names)
    digest = hashlib.sha256(pilot_bytes).hexdigest()

    text = [f"// Generated by lift_emit.py from P-Code export sha256 {digest}.",
            f"// Image sha256 {source['sha256']}. Do not edit; private analysis output.",
            "#pragma once", "", '#include "pcode_runtime.hpp"', "", "namespace x87_pilot {", "",
            "using namespace pcode;", "",
            f"using State = RegisterFile<{max(a + n for a, n in names):#x}>;", "",
            "namespace reg {"]
    text += [f"inline constexpr Register<{TYPES[n]}, {a:#x}> {name}{{}};"
             for (a, n), name in sorted(names.items())]
    text += ["}  // namespace reg", ""]
    regions, totals = [], {}
    for u in units:
        text += [f"// Region [{u['start']:#x}, {u['end']:#x}) of function {u['function']:#x},",
                 f"// code sha256 {u['sha256']}.", "template <Host<State> H>",
                 f"Exit region_{u['start']:08x}(State& s, H& h, u32 entry) {{",
                 "    switch (entry) {"]
        rows = []
        for item in u["items"]:
            body, spans = item.emit()
            base = len(text) + 1
            text += ["    " + line for line in body]
            if not item.transfers:
                text.append("    [[fallthrough]];" if item is not u["items"][-1] else
                            f"    return Exit{{ExitKind::fallthrough, Site{{{item.va:#x}, "
                            f"{item.length}, Site::whole_instruction}}, {u['end']:#x}, 0, "
                            "Status::ok};")
            ops = [{"op": o[0], "category": category(o[0]), "lines": [base + a, base + b - 1]}
                   for o, (a, b) in zip(item.ops, spans)]
            for o in ops:
                totals[o["category"]] = totals.get(o["category"], 0) + 1
            rows.append({"va": f"{item.va:#x}", "bytes": item.length, "mnemonic": item.mnemonic, "ops": ops,
                         "rollback": [names[v] for v in item.saved],
                         "x87": None if item.x87 is None else
                         {"stack_delta": item.x87, "st_read_mask": item.st_read},
                         "host_supplies_omitted": list(item.gaps)})
        text += ["    default:",
                 "        return Exit{ExitKind::not_entry, Site{entry, 0, Site::whole_instruction},"
                 " entry, 0, Status::ok};", "    }", "}", ""]
        regions.append({"function": f"{u['function']:#x}", "start": f"{u['start']:#x}",
                        "end_exclusive": f"{u['end']:#x}", "sha256": u["sha256"],
                        "instructions": rows})
    text += ["[[nodiscard]] constexpr bool is_entry(u32 va) noexcept {", "    switch (va) {"]
    text += [f"    case {i.va:#x}:" for u in units for i in u["items"]]
    text += ["        return true;", "    default:", "        return false;", "    }", "}", "",
             "// Runs one region from any emitted instruction to its next transfer.",
             "template <Host<State> H>", "Exit enter(State& s, H& h, u32 va) {"]
    text += [f"    if (va - {u['start']:#x}u < {u['end'] - u['start']:#x}u) "
             f"return region_{u['start']:08x}(s, h, va);" for u in units]
    text += ["    return Exit{ExitKind::not_entry, Site{va, 0, Site::whole_instruction}, va, 0,"
             " Status::ok};", "}", "",
             "// Follows guest transfers while their target is emitted. Return targets come",
             "// from guest memory; host call structure is never assumed.",
             "template <Host<State> H>", "Exit run(State& s, H& h, u32 va) {",
             "    Exit e = enter(s, h, va);",
             "    while ((e.kind == ExitKind::call || e.kind == ExitKind::ret ||",
             "            e.kind == ExitKind::fallthrough) && is_entry(e.target))",
             "        e = enter(s, h, e.target);", "    return e;", "}", "",
             "}  // namespace x87_pilot", ""]
    items = [i for u in units for i in u["items"]]
    report = {"pilot_sha256": digest,
              "registers_sha256": hashlib.sha256(register_bytes).hexdigest(),
              "image_sha256": source["sha256"],
              "totals": {"regions": len(units), "instructions": len(items),
                         "ops": sum(len(i.ops) for i in items), "by_category": totals,
                         "x87_instructions": sum(i.x87 is not None for i in items),
                         "instructions_with_omitted_effects": sum(bool(i.gaps) for i in items)},
              "claim": "generation coverage only; not compiled, executed or compared",
              "regions": regions}
    return "\n".join(text), report


PROBE = """\
// Generated by lift_emit.py. Compile only, never link: the host is declared, not
// implemented, so this instantiates and type-checks every emitted region.
#include "x87_pilot.hpp"

using namespace pcode;

struct DeclaredHost {
    Status load(Site, u32 address, u32& value);
    Status store(Site, u32 address, u32 value);
    Status float2float(Site, F32 value, F80& result);
    Status float2float(Site, F80 value, F32& result);
    Status float_add(Site, F80 a, F80 b, F80& result);
    Status float_mult(Site, F80 a, F80 b, F80& result);
    Status x87_begin(Site, X87Shape, const x87_pilot::State&);
    void x87_commit(Site, X87Shape, x87_pilot::State&);
    void x87_abort(Site);
    void add_adjust_flag(Site, u32 a, u32 b);
};

template Exit x87_pilot::run<DeclaredHost>(x87_pilot::State&, DeclaredHost&, u32);
"""


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("pilot", type=Path)
    parser.add_argument("registers", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    try:
        header, report = generate(args.pilot.read_bytes(), args.registers.read_bytes())
    except LiftError as error:
        raise SystemExit(f"lift_emit: {error}")
    args.output.mkdir(parents=True, exist_ok=True)
    runtime = Path(__file__).with_name("pcode_runtime.hpp").read_bytes()
    for name, content in (("x87_pilot.hpp", header.encode()), ("pcode_runtime.hpp", runtime),
                          ("x87_pilot_probe.cpp", PROBE.encode()),
                          ("coverage.json", (json.dumps(report, indent=1) + "\n").encode())):
        path = args.output / name
        if not path.exists() or path.read_bytes() != content:
            path.write_bytes(content)
    print(json.dumps(report["totals"]))


if __name__ == "__main__":
    main()
