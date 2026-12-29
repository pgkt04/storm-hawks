"""Emit C++20 from a Ghidra raw P-Code export (x87 or integer pilot format).

Every rule is keyed on a P-Code opcode or an instruction form, never on an
address. Anything without a rule stops generation; nothing is skipped.
"""
import argparse
import hashlib
import json
from pathlib import Path

WORDS = {1: "u8", 2: "u16", 4: "u32", 8: "u64"}
TYPES = WORDS | {10: "F80"}
FLOATS = {4: "F32", 10: "F80"}
BINARY = {"INT_ADD", "INT_SUB", "INT_AND", "INT_MULT"}
PREDICATE = {"INT_EQUAL", "INT_NOTEQUAL", "INT_SLESS", "INT_CARRY", "INT_SCARRY"}
EXTEND = {"INT_ZEXT", "INT_SEXT"}
# Defined in int_ops.hpp for all WORDS widths; u64 comes from there too.
INT_OPS = EXTEND | {"INT_MULT", "INT_NOTEQUAL", "SUBPIECE"}
FLOAT_BINARY = {"FLOAT_ADD", "FLOAT_MULT"}
FALLIBLE = {"LOAD", "STORE", "FLOAT2FLOAT"} | FLOAT_BINARY
TRANSFER = {"CALL", "RETURN"}
INPUTS = {"COPY": 1, "LOAD": 2, "STORE": 3, "FLOAT2FLOAT": 1, "POPCOUNT": 1,
          "CALL": 1, "RETURN": 1, "SUBPIECE": 2} | dict.fromkeys(EXTEND, 1) | dict.fromkeys(
              BINARY | PREDICATE | FLOAT_BINARY, 2)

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
    "MOVZX": (None, ()), "IMUL": (None, ()),
}
# Forms whose P-Code re-reads one memory operand that the instruction reads once.
REREADS = {"ADD"}
# Flags the architecture leaves undefined and the P-Code leaves unchanged.
UNDEFINED = {"IMUL": ("SF", "ZF", "AF", "PF")}
IMUL_OPS = ["INT_SEXT", "INT_SEXT", "INT_MULT", "SUBPIECE", "SUBPIECE", "INT_SEXT",
            "INT_NOTEQUAL", "COPY"]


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


def overlap(a, b):
    return a[0] == b[0] and a[1] < b[1] + b[2] and b[1] < a[1] + a[2]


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
        self.check_form()
        self.check_x87()
        self.saved = self.find_saved()

    def st(self, v):
        name = self.names.get(v[1:]) if v and v[0] == "register" else None
        return int(name[2]) if name and name.startswith("ST") else None

    def check_ops(self):
        live = set()        # uniques readable now, whole and at their written width
        self.uniques = {}   # offset -> widths written there
        self.used = set()   # uniques read at least once
        self.same = {}      # repeated LOAD -> the LOAD that performs the access
        load = None         # (index, output, address) while output still holds that read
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
                    need(v in live, at, "unique read before definition")
                    self.used.add(v)
                elif v[0] == "const":
                    need(v[1] < 1 << 8 * v[2], at, "constant exceeds its width")
                else:
                    need(v[0] == "ram" and op == "CALL", at, "unsupported input space")
            if op in ("LOAD", "STORE"):
                need(space == "ram" and ins[0][0] == "const", at, "unsupported memory space")
                need(ins[1][2] == 4, at, "address is not 32-bit")
                need(out[2] in WORDS if out else ins[2][2] == 4, at, "unsupported access width")
            elif op == "COPY":
                need(out[2] == ins[0][2], at, "width change")
            elif op in BINARY | PREDICATE:
                need(ins[0][2] == ins[1][2] in (WORDS if op in INT_OPS else (1, 4)), at,
                     "operand widths differ")
                need(out[2] == (1 if op in PREDICATE else ins[0][2]), at, "bad result width")
            elif op == "POPCOUNT":
                need(out[2] == 1 and ins[0][2] in (1, 4), at, "bad widths")
            elif op in EXTEND:
                need(out[2] in WORDS and ins[0][2] in WORDS and ins[0][2] < out[2], at,
                     "not a widening")
            elif op == "SUBPIECE":
                need(ins[1][0] == "const", at, "byte offset is not constant")
                need(out[2] in WORDS and ins[0][2] in WORDS and out[2] < ins[0][2], at,
                     "not a narrowing")
                need(ins[1][1] + out[2] <= ins[0][2], at, "slice exceeds its operand")
            elif op == "FLOAT2FLOAT":
                need({out[2], ins[0][2]} == {4, 10}, at, "unsupported conversion")
            elif op in FLOAT_BINARY:
                need([v[2] for v in (*ins, out)] == [10] * 3, at, "unsupported precision")
            elif op in TRANSFER:
                need(i == len(self.ops) - 1, at, "transfer is not last")
                need(ins[0][2] == 4, at, "target is not 32-bit")
            if op in FALLIBLE:
                need(not stored, at, "host effect after a store cannot be rolled back")
            if op == "LOAD" and any(o[0] == "LOAD" for o in self.ops[:i]):
                need(self.mnemonic in REREADS, at, "repeated load needs a reviewed rule")
                need(load and load[1:] == (out, ins[1]), at,
                     "repeated load is not provably the same read")
                self.same[i] = load[0]
            elif op == "LOAD":
                load = i, out, ins[1]
            # A store, or any change to the address or the loaded value (also through an
            # alias), ends reuse. The load itself may overwrite its own address.
            if load and (op in TRANSFER | {"STORE"} or overlap(out, load[2]) or
                         op != "LOAD" and overlap(out, load[1])):
                load = None
            stored |= op == "STORE"
            if out:
                need(out[2] in TYPES, at, "unsupported width")
                if out[0] == "register":
                    need(out[1:] in self.names, at, "unmapped register")
                else:
                    need(out[0] == "unique", at, "unsupported output space")
                    # Temporaries can share storage at other widths. The older value dies,
                    # so reading any part of it later is refused, never reassembled.
                    live = {v for v in live if not overlap(v, out)} | {out}
                    self.uniques.setdefault(out[1], set()).add(out[2])
        self.host = [i for i, o in enumerate(self.ops) if o[0] in FALLIBLE and i not in self.same]

    def check_form(self):
        kinds = [o[0] for o in self.ops]
        need((self.mnemonic == "CALL") == ("CALL" in kinds), self.where, "form/transfer mismatch")
        need((self.mnemonic == "RET") == ("RETURN" in kinds), self.where, "form/transfer mismatch")
        if self.mnemonic == "CALL":
            need(self.ops[-1][2][0][0] == "ram", self.where, "indirect call has no rule")
            pushed = [o[2][2] for o in self.ops if o[0] == "STORE"]
            need(pushed == [("const", self.end, 4)], self.where, "return address mismatch")
        if "AF" in self.gaps:
            need(kinds.count("INT_CARRY") == 1, self.where, "no unique carry for AF operands")
            at = kinds.index("INT_CARRY")
            operands = self.ops[at][2]
            need(operands[0][2] == 4, self.where, "AF rule covers 32-bit adds only")
            need(not any(i > at for i in self.host), self.where, "AF effect cannot be rolled back")
            add = next((i for i, o in enumerate(self.ops) if i > at and
                        o[0] == "INT_ADD" and o[2] == operands), None)
            need(add is not None and not any(
                overlap(self.ops[i][1], v) for i in range(at, add) if i not in self.same
                for v in operands), self.where, "carry operands are not the added operands")
        if self.mnemonic == "MOVZX":
            _, out, ins, _ = self.ops[-1] if self.ops else (None, None, [], None)
            need(kinds[-1:] == ["INT_ZEXT"] and out[0] == "register" and ins[0][2] in (1, 2),
                 self.where, "form does not end in a zero extension to a register")
            need("STORE" not in kinds and not any(o[1][0] == "register" for o in self.ops[:-1]),
                 self.where, "form has another effect")
        if self.mnemonic == "IMUL":
            self.check_imul(kinds)

    def check_imul(self, kinds):
        """Two- and three-operand 32-bit register form: low half, CF = OF = overflow."""
        need(kinds == IMUL_OPS, self.where, "unreviewed multiply shape")
        a, b, product, low, high, wide, differs, copy = self.ops
        wides = [o[1] for o in (a, b, product, wide)]
        need(len(set(wides)) == 4 and all(v[0] == "unique" and v[2] == 8 for v in wides) and
             a[2][0][2] == b[2][0][2] == 4, self.where, "multiply is not 32 by 32 to 64 bits")
        need(product[2] == [a[1], b[1]], self.where, "product does not use both operands")
        need([o[2][0] for o in (low, high)] == [product[1]] * 2 and
             [o[2][1][1] for o in (low, high)] == [0, 4] and low[1][0] == "register" and
             high[1][0] == "unique" and low[1][2] == high[1][2] == 4,
             self.where, "result is not the low half")
        need(wide[2] == [low[1]] and differs[2] == [wide[1], product[1]], self.where,
             "overflow does not compare the result with the product")
        need([self.names.get(v[1:]) for v in (differs[1], *copy[2], copy[1])] ==
             ["CF", "CF", "OF"], self.where, "overflow does not set CF and OF")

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
        last = max(self.host, default=0)
        written = [o[1][1:] for o in self.ops[:last] if o[1] and o[1][0] == "register"]
        spans = list(dict.fromkeys(written))
        need(not any(a != b and a[0] < b[0] + b[1] and b[0] < a[0] + a[1]
                     for a in spans for b in spans), self.where, "aliased rollback registers")
        return spans

    def temporary(self, v):
        """One C++ variable per unique and width; the width is named only on reuse."""
        suffix = f"_{v[2]}" if len(self.uniques[v[1]]) > 1 else ""
        return f"u_{v[1]:x}{suffix}"

    def read(self, v):
        space, offset, size = v
        if space == "register":
            return f"get(s, reg::{self.names[offset, size]})"
        if space == "unique":
            return self.temporary(v)
        return f"{TYPES[size]}{{{offset:#x}}}"

    def emit(self):
        lines = [f"case {self.va:#x}: {{  // {self.mnemonic}, {self.length} bytes"]
        def put(text):
            lines.append("    " + text)
        if self.mnemonic in UNDEFINED:
            put(f"// {', '.join(UNDEFINED[self.mnemonic])}: architecturally undefined; invalidate on retirement.")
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
                kind = "" if out in declared else TYPES[out[2]] + " "
                if kind and out not in self.used:
                    kind = "[[maybe_unused]] " + kind
                declared.add(out)
                put(f"{kind}{self.temporary(out)} = {value};")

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
            elif op in EXTEND:
                assign(out, f"{op.lower()}<{TYPES[out[2]]}>({self.read(ins[0])})")
            elif op == "SUBPIECE":
                assign(out, f"subpiece<{TYPES[out[2]]}, {ins[1][1]}>({self.read(ins[0])})")
            elif i in self.same:
                put(f"// Same architectural read as op {self.same[i]}.")
                assign(out, f"o{self.same[i]}")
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
            if self.mnemonic == "IMUL" and i == len(self.ops) - 1:
                put("h.imul_flags(get(s, reg::CF));")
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


def lower(pilot_bytes, register_bytes):
    """Return (name, header, probe, report, whether the header needs int_ops.hpp).

    register_bytes None takes the register table from the pilot itself.
    """
    data = json.loads(pilot_bytes)
    table = data["registers"] if register_bytes is None else json.loads(register_bytes)
    names = {(int(where.removeprefix("register:"), 16), size): name for name, where, size in table}
    need(len(set(names.values())) == len(names) == len(table), "registers", "duplicate entry")
    need(all(size in TYPES for _, size in names), "registers", "unsupported width")
    source = data["input"]
    need(source["language"] == "x86:LE:32:default", "input", "unsupported language")
    units = load_units(data, names)
    digest = hashlib.sha256(pilot_bytes).hexdigest()
    items = [i for u in units for i in u["items"]]
    ops = [o for i in items for o in i.ops]
    name = "x87_pilot" if any(i.x87 is not None for i in items) else "integer_pilot"
    extended = (any(size == 8 for _, size in names) or
                any(o[0] in INT_OPS or any(v and v[2] == 8 and v[0] != "const"
                                           for v in (o[1], *o[2])) for o in ops))
    includes = (['#include "int_ops.hpp"', '#include "pcode_runtime.hpp"'] if extended
                else ['#include "pcode_runtime.hpp"'])

    text = [f"// Generated by lift_emit.py from P-Code export sha256 {digest}.",
            f"// Image sha256 {source['sha256']}. Do not edit; private analysis output.",
            "#pragma once", "", *includes, "", f"namespace {name} {{", "",
            "using namespace pcode;", "",
            f"using State = RegisterFile<{max(a + n for a, n in names):#x}>;", "",
            "namespace reg {"]
    text += [f"inline constexpr Register<{TYPES[n]}, {a:#x}> {register}{{}};"
             for (a, n), register in sorted(names.items())]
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
            trace = [{"op": o[0], "category": category(o[0]), "lines": [base + a, base + b - 1]}
                     for o, (a, b) in zip(item.ops, spans)]
            for again, original in item.same.items():
                trace[again].update(category="coalesced_load", same_read_as=original)
            for o in trace:
                totals[o["category"]] = totals.get(o["category"], 0) + 1
            rows.append({"va": f"{item.va:#x}", "bytes": item.length, "mnemonic": item.mnemonic, "ops": trace,
                         "rollback": [names[v] for v in item.saved],
                         "x87": None if item.x87 is None else
                         {"stack_delta": item.x87, "st_read_mask": item.st_read},
                         "host_supplies_omitted": list(item.gaps)})
            if item.mnemonic in UNDEFINED:
                rows[-1]["invalidated_flags"] = list(UNDEFINED[item.mnemonic])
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
             f"}}  // namespace {name}", ""]
    report = {"pilot_sha256": digest,
              "registers_sha256": None if register_bytes is None else
              hashlib.sha256(register_bytes).hexdigest(),
              "image_sha256": source["sha256"],
              "totals": {"regions": len(units), "instructions": len(items),
                         "ops": len(ops), "by_category": totals,
                         "x87_instructions": sum(i.x87 is not None for i in items),
                         "instructions_with_omitted_effects": sum(bool(i.gaps) for i in items)},
              "claim": "generation coverage only; not compiled, executed or compared",
              "regions": regions}
    loads = "".join(f"    Status load(Site, u32 address, {WORDS[n]}& value);\n"
                    for n in sorted({4} | {o[1][2] for o in ops if o[0] == "LOAD"}))
    if any(i.mnemonic == "IMUL" for i in items):
        loads += "    void imul_flags(u8 overflow);\n"
    probe = PROBE.replace("@name", name).replace("@loads", loads)
    return name, "\n".join(text), probe, report, extended


def generate(pilot_bytes, register_bytes):
    """Header text and coverage report, as check_lift.py compares them."""
    _, header, _, report, _ = lower(pilot_bytes, register_bytes)
    return header, report


PROBE = """\
// Generated by lift_emit.py. Compile only, never link: the host is declared, not
// implemented, so this instantiates and type-checks every emitted region.
#include "@name.hpp"

using namespace pcode;

struct DeclaredHost {
@loads    Status store(Site, u32 address, u32 value);
    Status float2float(Site, F32 value, F80& result);
    Status float2float(Site, F80 value, F32& result);
    Status float_add(Site, F80 a, F80 b, F80& result);
    Status float_mult(Site, F80 a, F80 b, F80& result);
    Status x87_begin(Site, X87Shape, const @name::State&);
    void x87_commit(Site, X87Shape, @name::State&);
    void x87_abort(Site);
    void add_adjust_flag(Site, u32 a, u32 b);
};

template Exit @name::run<DeclaredHost>(@name::State&, DeclaredHost&, u32);
"""


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("pilot", type=Path)
    parser.add_argument("registers", type=Path, help="register table; '-' uses the pilot's own")
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    try:
        name, header, probe, report, extended = lower(
            args.pilot.read_bytes(),
            None if str(args.registers) == "-" else args.registers.read_bytes())
    except LiftError as error:
        raise SystemExit(f"lift_emit: {error}")
    args.output.mkdir(parents=True, exist_ok=True)
    files = {f"{name}.hpp": header.encode(), f"{name}_probe.cpp": probe.encode(),
             "coverage.json": (json.dumps(report, indent=1) + "\n").encode()}
    for file, content in files.items():
        path = args.output / file
        if not path.exists() or path.read_bytes() != content:
            path.write_bytes(content)
    print(json.dumps(report["totals"]))


if __name__ == "__main__":
    main()
