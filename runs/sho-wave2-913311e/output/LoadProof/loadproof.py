"""Prove which raw P-Code LOADs repeat one data access, and reject wrong merges.

Static term analysis only: no operation is given a concrete guest value, and no
original or generated code runs. Two LOADs of one instruction are equivalent iff
they have the same block, memory epoch, space, address term and width. A STORE,
call, CALLOTHER, direct-memory write or branch edge ends the epoch. "Equal value"
assumes stable, mapped, ordinary RAM; MMIO and concurrent writers are excluded.

  prove PILOT.json... --image EXE [--out FILE]   groups against decoded machine code
  header FILE.hpp PILOT.json...                  h.load sites in emitted C++ text
  scan EXPORT.jsonl.gz [--out FILE]              streaming classification
"""
import argparse
import gzip
import hashlib
import json
import re
import struct
from collections import Counter
from pathlib import Path

BARRIER = {"CALL", "CALLIND", "CALLOTHER"}
JUMP = {"BRANCH", "CBRANCH", "BRANCHIND", "RETURN"}
PURE = set("""COPY PIECE SUBPIECE POPCOUNT LZCOUNT INT_ADD INT_SUB INT_MULT INT_DIV INT_SDIV
INT_REM INT_SREM INT_AND INT_OR INT_XOR INT_NEGATE INT_2COMP INT_LEFT INT_RIGHT INT_SRIGHT
INT_EQUAL INT_NOTEQUAL INT_LESS INT_SLESS INT_LESSEQUAL INT_SLESSEQUAL INT_CARRY INT_SCARRY
INT_SBORROW INT_ZEXT INT_SEXT BOOL_NEGATE BOOL_AND BOOL_OR BOOL_XOR FLOAT_ADD FLOAT_SUB
FLOAT_MULT FLOAT_DIV FLOAT_NEG FLOAT_ABS FLOAT_SQRT FLOAT_EQUAL FLOAT_NOTEQUAL FLOAT_LESS
FLOAT_LESSEQUAL FLOAT_NAN FLOAT2FLOAT INT2FLOAT TRUNC CEIL FLOOR ROUND""".split())
GPR = {n * 4: name for n, name in enumerate("EAX ECX EDX EBX ESP EBP ESI EDI".split())}


class Refused(Exception):
    """The input has no supported proof; never treated as a pass."""


def need(condition, message):
    if not condition:
        raise Refused(message)


# Operation: (name, out | None, inputs, space | None). LOAD/STORE inputs exclude the
# space selector, whose width is neither the address nor the access width.
def pilot_ops(raw):
    ops = []
    for o in raw["ops"]:
        node = lambda v: (v[0], int(v[1], 16), v[2])
        ins, space = [node(v) for v in o["inputs"]], None
        if o["op"] in ("LOAD", "STORE"):
            need(ins and ins[0][0] == "const" and o.get("space"), "malformed memory space")
            ins, space = ins[1:], o["space"]
        ops.append((o["op"], node(o["out"]) if o["out"] else None, ins, space))
    return ops


def export_ops(raw):
    ops = []
    for name, out, ins in raw:
        space = None
        if name in ("LOAD", "STORE"):
            need(ins and ins[0][0] == "space" and ins[0][2] == 0, "malformed memory space")
            space, ins = ins[0][1], ins[1:]
        ops.append((name, tuple(out) if out else None, [tuple(v) for v in ins], space))
    return ops


def overlap(a, b):
    return a[0] == b[0] and a[1] < b[1] + b[2] and b[1] < a[1] + a[2]


def block_starts(ops):
    """Op indices where straight-line reasoning must restart."""
    starts = {0}
    for i, (name, _, ins, _) in enumerate(ops):
        if name in JUMP or name in BARRIER:
            starts.add(i + 1)
        if name in ("BRANCH", "CBRANCH"):
            need(ins, f"op {i}: branch without a target")
            space, offset, size = ins[0]
            if space == "const":  # P-Code-relative
                target = i + offset - ((offset >> (8 * size - 1)) << (8 * size))
                need(0 <= target <= len(ops), f"op {i}: relative branch leaves the instruction")
                starts.add(target)
            else:
                need(space == "ram", f"op {i}: unsupported branch target space")
    return starts


class Terms:
    """Hash-consed values. Equal ids imply equal values; different ids imply nothing."""

    def __init__(self):
        self.ids, self.keys = {}, []

    def intern(self, key):
        found = self.ids.setdefault(key, len(self.keys))
        if found == len(self.keys):
            self.keys.append(key)
        return found

    def linear(self, size, constant, terms):
        """constant + sum(coefficient * atom), modulo 2**(8 * size)."""
        mask = (1 << 8 * size) - 1
        kept = tuple(sorted((a, c & mask) for a, c in terms.items() if c & mask))
        return self.intern((size, constant & mask, kept))

    def atom(self, size, *key):
        return self.linear(size, 0, {self.intern((*key, size)): 1})

    def combine(self, size, *parts):
        constant, terms = 0, {}
        for value, factor in parts:
            _, c, ts = self.keys[value]
            constant += c * factor
            for a, k in ts:
                terms[a] = terms.get(a, 0) + k * factor
        return self.linear(size, constant, terms)

    def constant(self, value):
        size, c, terms = self.keys[value]
        return None if terms else c

    def split(self, value):
        size, c, terms = self.keys[value]
        if not terms:
            return [("c", c >> 8 * k & 255) for k in range(size)]
        if c == 0 and len(terms) == 1 and terms[0][1] == 1:
            key = self.keys[terms[0][0]]
            if key[0] == "entry":
                return [("entry", key[1], key[2], key[3] + k) for k in range(size)]
            if key[0] == "bytes":
                return list(key[1])
        return [("part", value, k) for k in range(size)]

    def join(self, parts):
        size, first = len(parts), parts[0]
        if all(p[0] == "c" for p in parts):
            return self.linear(size, sum(p[1] << 8 * k for k, p in enumerate(parts)), {})
        if first[0] == "entry" and all(p == (*first[:3], first[3] + k)
                                       for k, p in enumerate(parts)):
            return self.atom(size, *first)
        if first[0] == "part" and self.keys[first[1]][0] == size and all(
                p == ("part", first[1], k) for k, p in enumerate(parts)):
            return first[1]
        return self.atom(size, "bytes", tuple(parts))


READ, REUSE, ELIDE = "read", "reuse", "elide"


def trace(ops, terms, plan=None):
    """Terms for every op. `plan` maps LOAD ops to (READ,), (REUSE, op) or (ELIDE,)."""
    starts, state, defined = block_starts(ops), {}, set()
    block = epoch = 0
    rows, results, last_store = [], {}, None

    def read(v):
        space, offset, size = v
        need(size > 0, "zero-width operand")
        if space == "const":
            need(offset < 1 << 8 * size, "constant exceeds its width")
            return terms.linear(size, offset, {})
        if space == "ram":
            return terms.atom(size, "load", block, epoch, "ram", terms.linear(4, offset, {}))
        need(space in ("register", "unique"), f"unsupported operand space {space}")
        spots = [(space, offset + k) for k in range(size)]
        need(space != "unique" or defined.issuperset(spots), "unique read before definition")
        return terms.join([state.get(s) or ("entry", block, *s) for s in spots])

    for i, (name, out, ins, space) in enumerate(ops):
        if i in starts and i:
            state, block, epoch, last_store = {}, i, epoch + 1, None
        try:
            action = (READ,) if name != "LOAD" or plan is None else plan.get(i)
            effect = None
            if name in JUMP or name in BARRIER:
                control = name in ("BRANCH", "CBRANCH", "CALL")
                values = [None if control and k == 0 else read(v) for k, v in enumerate(ins)]
                value = terms.atom(out[2], "opaque", i) if out else None
                effect = (name, ins[0] if control and ins else None)
            else:
                values = [read(v) for v in ins]
                value = None
            if name == "LOAD":
                need(out and len(ins) == 1, "malformed LOAD")
                need(space == "ram", f"unsupported LOAD space {space}")
                need(ins[0][2] == 4, "address is not 32-bit")
                need(action is not None, "LOAD has no planned action")
                if action[0] == READ:
                    value = terms.atom(out[2], "load", block, epoch, space, values[0])
                    results[i] = value
                    effect = ("read", block, epoch, values[0], out[2], last_store)
                elif action[0] == REUSE:
                    need(action[1] in results, f"reuses op {action[1]}, not an earlier read")
                    value = results[action[1]]
                    need(terms.keys[value][0] == out[2], f"reuses op {action[1]} at another width")
                else:
                    need(action[0] == ELIDE, "unknown planned action")
                    value = read(out)
            elif name == "STORE":
                need(out is None and len(ins) == 2, "malformed STORE")
                need(space == "ram", f"unsupported STORE space {space}")
                need(ins[0][2] == 4, "address is not 32-bit")
                effect = ("write", values[0], ins[1][2], values[1])
                epoch, last_store = epoch + 1, (i, values[0], ins[1][2])
            elif value is None and name not in JUMP and name not in BARRIER:
                need(name in PURE and out and ins, f"unsupported operation {name}")
                sizes, n = [v[2] for v in ins], out[2]
                shape = {"COPY": sizes == [n], "INT_ZEXT": len(sizes) == 1 and sizes[0] < n,
                         "INT_SEXT": len(sizes) == 1 and sizes[0] < n,
                         "PIECE": len(sizes) == 2 and sum(sizes) == n,
                         "INT_2COMP": sizes == [n]}
                if name in ("INT_ADD", "INT_SUB", "INT_MULT"):
                    shape[name] = sizes == [n, n]
                need(shape.get(name, True), f"{name} has inconsistent widths")
                if name == "COPY":
                    value = values[0]
                elif name in ("INT_ADD", "INT_SUB"):
                    value = terms.combine(n, (values[0], 1),
                                          (values[1], 1 if name == "INT_ADD" else -1))
                elif name == "INT_2COMP":
                    value = terms.combine(n, (values[0], -1))
                elif name == "INT_MULT" and any(terms.constant(v) is not None for v in values):
                    a, b = map(terms.constant, values)
                    value = terms.combine(n, (values[1], a) if b is None else (values[0], b))
                elif name == "INT_ZEXT":
                    value = terms.join(terms.split(values[0]) + [("c", 0)] * (n - sizes[0]))
                elif name == "SUBPIECE":
                    need(len(ins) == 2 and ins[1][0] == "const", "SUBPIECE offset is not constant")
                    cut = terms.split(values[0])[ins[1][1]:ins[1][1] + n]
                    need(len(cut) == n, "SUBPIECE leaves its operand")
                    value = terms.join(cut)
                elif name == "PIECE":
                    value = terms.join(terms.split(values[1]) + terms.split(values[0]))
                else:
                    value = terms.atom(n, name, *values)
            if out:
                need(out[0] in ("register", "unique", "ram") and out[2] > 0, "unsupported output")
                if out[0] == "ram":
                    address = terms.linear(4, out[1], {})
                    effect = ("write", address, out[2], value)
                    epoch, last_store = epoch + 1, (i, address, out[2])
                else:
                    for k, part in enumerate(terms.split(value)):
                        state[out[0], out[1] + k] = part
                    if out[0] == "unique":
                        defined.update((out[0], out[1] + k) for k in range(out[2]))
        except Refused as error:
            raise Refused(f"op {i} {name}: {error}") from None
        rows.append((tuple(values), value, effect))
    return rows


def syntactic_pairs(ops):
    """Second, weaker method: same address varnode with nothing between that can change it."""
    starts, pairs = block_starts(ops), set()
    for j, (name, out, ins, space) in enumerate(ops):
        if name != "LOAD":
            continue
        for i in range(j - 1, -1, -1):
            if i + 1 in starts:
                break
            other, target, args, where = ops[i]
            if other == "STORE" or other in BARRIER or target and (
                    target[0] == "ram" or overlap(target, ins[0])):
                break
            if other == "LOAD" and args == ins and where == space and target[2] == out[2]:
                pairs.add((i, j))
    return pairs


def describe(terms, value):
    """(register coefficients, displacement), or None if not a sum of entry registers."""
    _, constant, parts = terms.keys[value]
    registers = {}
    for atom, factor in parts:
        key = terms.keys[atom]
        if key[0] != "entry" or key[1] != 0 or key[2] != "register" or key[4] != 4 \
                or key[3] not in GPR:
            return None
        registers[GPR[key[3]]] = factor
    return registers, constant


def analyze(ops):
    """Equivalence groups of one instruction, leader first."""
    terms = Terms()
    rows = trace(ops, terms)
    groups = {}
    for i, (_, value, effect) in enumerate(rows):
        if ops[i][0] == "LOAD":
            groups.setdefault(value, []).append(i)
    weak, result = syntactic_pairs(ops), []
    strong = {(i, j) for g in groups.values() for i in g for j in g if i < j}
    assert weak <= strong, "varnode proof exceeds term proof"
    for members in groups.values():
        _, _, _, address, width, store = rows[members[0]][2]
        result.append({
            "leader": members[0], "members": members, "width": width,
            "address": describe(terms, address),
            "basis": "single" if len(members) == 1 else "same_varnode" if all(
                (members[0], j) in weak for j in members[1:]) else "same_term",
            # The LOAD re-reads exactly what this STORE wrote; not a repeat of an earlier read.
            "reload_of_store": store[0] if store and store[1:] == (address, width) else None})
    writes = [{"op": i, "width": e[2], "address": describe(terms, e[1])}
              for i, (_, _, e) in enumerate(rows) if e and e[0] == "write"]
    direct = [i for i, (name, _, ins, _) in enumerate(ops)
              if name not in ("BRANCH", "CBRANCH", "CALL") and any(v[0] == "ram" for v in ins)]
    return {"groups": result, "writes": writes, "direct_reads": direct}


def coalesced(ops):
    """The one accepted full plan: read at each leader, reuse that value elsewhere."""
    return {j: (READ,) if j == g["leader"] else (REUSE, g["leader"])
            for g in analyze(ops)["groups"] for j in g["members"]}


def check_plan(ops, plan):
    """None if `plan` performs exactly one read per group at its first position.

    Otherwise the reason. Wrong values, order, widths, extra and missing reads all fail.
    """
    loads = {i for i, o in enumerate(ops) if o[0] == "LOAD"}
    if set(plan) != loads:
        return f"plan covers ops {sorted(plan)}, LOADs are {sorted(loads)}"
    terms = Terms()
    before = trace(ops, terms)
    try:
        after = trace(ops, terms, plan)
    except Refused as error:
        return str(error)
    seen = set()
    for i, (a, b) in enumerate(zip(before, after)):
        if a[:2] != b[:2]:
            return f"op {i} {ops[i][0]}: value differs from the raw sequence"
        if ops[i][0] != "LOAD":
            if a[2] != b[2]:
                return f"op {i} {ops[i][0]}: effect differs from the raw sequence"
        elif (b[2] is not None) != (a[1] not in seen):
            return f"op {i} LOAD: " + ("repeats a proven read" if b[2] else "first read is missing")
        else:
            seen.add(a[1])
    return None


def check_groups(ops, claimed):
    """Compare another tool's [(leader, [members], width)] with the proven partition."""
    proven = {(g["leader"], tuple(g["members"]), g["width"]) for g in analyze(ops)["groups"]}
    claimed = [(a, tuple(b), c) for a, b, c in claimed]
    if len(claimed) != len(set(claimed)) or set(claimed) != proven:
        return f"claimed {sorted(claimed)}, proven {sorted(proven)}"
    return None


# --- Architectural side: decoded from machine code, independent of Ghidra. ---

def decode(code):
    """[(kind, width, {register: factor}, displacement)] for the pilot encodings only."""
    esp = lambda kind, disp: (kind, 4, {"ESP": 1}, disp & 0xffffffff)
    op, at = code[0], 1
    if op == 0x0f:
        need(len(code) > 1 and code[1] == 0xb7, "undecoded 0F opcode")
        op, at = 0x0fb7, 2
    if 0x50 <= op <= 0x57 or op == 0xe8:
        need(len(code) == (1 if op != 0xe8 else 5), "bad length")
        return [esp("write", -4)]
    if 0x58 <= op <= 0x5f or op in (0xc2, 0xc3):
        need(len(code) == (3 if op == 0xc2 else 1), "bad length")
        return [esp("read", 0)]
    immediate = {0x69: 4, 0x83: 1}.get(op, 0)
    need(op in (0x0fb7, 0x69, 0x03, 0x8b, 0x8d, 0x83, 0xd8, 0xd9, 0xde), f"undecoded opcode {op:#x}")
    need(at < len(code), "missing ModRM")
    mod, reg, rm = code[at] >> 6, code[at] >> 3 & 7, code[at] & 7
    at += 1
    names, registers, disp = list(GPR.values()), {}, 0
    if mod != 3:
        base, size = rm, {0: 0, 1: 1, 2: 4}[mod]
        if rm == 4:
            sib, at = code[at], at + 1
            base = sib & 7
            if sib >> 3 & 7 != 4:
                registers[names[sib >> 3 & 7]] = 1 << (sib >> 6)
        if mod == 0 and base == 5:
            base, size = None, 4
        if base is not None:
            registers[names[base]] = registers.get(names[base], 0) + 1
        disp = int.from_bytes(code[at:at + size], "little", signed=True) & 0xffffffff
        at += size
    need(at + immediate == len(code), "length mismatch")
    if op == 0x83:
        need(reg == 0, "undecoded 83 group")
    if mod == 3:
        need(op != 0x8d and (op not in (0xd8, 0xd9, 0xde) or (op, reg) in ((0xd9, 0), (0xde, 0))),
             "undecoded register form")
        return []
    if op == 0x8d:
        return []
    need(op not in (0x83, 0xde), "undecoded memory form")
    need(op != 0xd9 or reg in (0, 2, 3), "undecoded D9 form")
    kind = "write" if op == 0xd9 and reg in (2, 3) else "read"
    return [(kind, 2 if op == 0x0fb7 else 4, registers, disp)]


def match_machine(ops, code):
    """Groups and writes, provided they equal the accesses decoded from `code`."""
    found, machine = analyze(ops), decode(code)
    need(not found["direct_reads"], "direct memory operand")
    lifted = [(kind, e["width"], *(e["address"] or (None, None)))
              for kind, entries in (("read", found["groups"]), ("write", found["writes"]))
              for e in entries]
    need(lifted == machine, f"P-Code accesses {lifted}, machine code {machine}")
    problem = check_plan(ops, coalesced(ops))
    need(problem is None, problem)
    return found


def image_reader(path, sha256):
    data = Path(path).read_bytes()
    need(hashlib.sha256(data).hexdigest() == sha256, "image SHA-256 differs from the pilot's")
    pe, = struct.unpack_from("<I", data, 0x3c)
    need(data[pe:pe + 6] == b"PE\0\0\x4c\x01", "not PE32/i386")
    count, optional = struct.unpack_from("<H", data, pe + 6)[0], struct.unpack_from("<H", data, pe + 20)[0]
    base, = struct.unpack_from("<I", data, pe + 24 + 28)
    sections = [struct.unpack_from("<IIII", data, pe + 24 + optional + 40 * k + 8) for k in range(count)]

    def read(va, size):
        for virtual, rva, raw, offset in sections:
            start = va - base - rva
            if 0 <= start and start + size <= min(virtual, raw):
                return data[offset + start:offset + start + size]
        raise Refused(f"{va:#x} is not file-backed")
    return read


def pilots(paths):
    for path in paths:
        raw = Path(path).read_bytes()
        yield path, hashlib.sha256(raw).hexdigest(), json.loads(raw)


def prove(paths, image):
    report = {"claim": "static value equivalence under stable ordinary RAM; not executed", "inputs": []}
    for path, digest, data in pilots(paths):
        read, rows, totals = image_reader(image, data["input"]["sha256"]), [], Counter()
        for unit in data["units"]:
            at = int(unit["start"], 16)
            for raw in unit["instructions"]:
                va, size = int(raw["va"], 16), raw["bytes"]
                where = f"{va:#x} {raw['mnemonic']}"
                need(va == at, f"{where}: gap or overlap")
                at += size
                code = read(va, size)
                need(hashlib.sha256(code).hexdigest() == raw["sha256"], f"{where}: byte hash differs")
                try:
                    ops = pilot_ops(raw)
                    found = match_machine(ops, code)
                except Refused as error:
                    raise Refused(f"{where}: {error}") from None
                loads = sum(o[0] == "LOAD" for o in ops)
                totals.update(instructions=1, ops=len(ops), raw_loads=loads,
                              architectural_reads=len(found["groups"]),
                              repeated_loads=loads - len(found["groups"]),
                              writes=len(found["writes"]))
                if found["groups"]:
                    rows.append({"va": f"{va:#x}", "mnemonic": raw["mnemonic"],
                                 "groups": found["groups"]})
            need(at == int(unit["end_exclusive"], 16), f"{unit['start']}: region end differs")
        report["inputs"].append({"file": Path(path).name, "sha256": digest,
                                 "totals": dict(totals), "instructions": rows})
    return report


CASE = re.compile(r"^\s*case (0x[0-9a-f]+): \{", re.M)
REGISTER = re.compile(r"Register<(\w+), (0x[0-9a-f]+)> (\w+)\{\};")
WORDS = {1: "u8", 2: "u16", 4: "u32", 8: "u64"}
WIDTHS = {**{name: n for n, name in WORDS.items()}, "F80": 10}


def check_header(text, paths):
    """Check every load site and reuse in emitted text. Text only; nothing is compiled."""
    cases, registers = {}, {}
    for kind, offset, name in REGISTER.findall(text):
        need(kind in WIDTHS, f"register {name}: unknown type")
        registers[int(offset, 16), WIDTHS[kind]] = name
    marks = list(CASE.finditer(text))
    for mark, after in zip(marks, marks[1:] + [None]):
        va = int(mark[1], 16)
        need(va not in cases, f"{va:#x}: emitted twice")
        cases[va] = text[mark.end():after.start() if after else len(text)]

    def temporary(v):  # a width suffix is allowed where one offset holds several widths
        return rf"u_{v[1]:x}(?:_{v[2]})?"

    def operand(v):
        if v[0] == "const":
            return re.escape(f"{WORDS[v[2]]}{{{v[1]:#x}}}")
        return temporary(v) if v[0] == "unique" else re.escape(
            f"get(s, reg::{registers.get(v[1:], '?')})")

    checked = Counter()
    for _, _, data in pilots(paths):
        for raw in (i for u in data["units"] for i in u["instructions"]):
            va, ops = int(raw["va"], 16), pilot_ops(raw)
            where = f"{va:#x} {raw['mnemonic']}"
            need(va in cases, f"{where}: not emitted")
            parts = re.split(r"^\s*// (\d+): (\w+)\s*$", cases.pop(va), flags=re.M)
            labels = [(int(n), name) for n, name in zip(parts[1::3], parts[2::3])]
            need(labels == [(i, o[0]) for i, o in enumerate(ops)], f"{where}: op labels differ")
            need("h.load" not in parts[0], f"{where}: load outside an op")
            leader = {i: g["leader"] for g in analyze(ops)["groups"] for i in g["members"]}
            for i, ((name, out, ins, _), body) in enumerate(zip(ops, parts[3::3])):
                at = f"{where} op {i}"
                if name != "LOAD":
                    need("h.load" not in body, f"{at}: load at an op that is not a LOAD")
                    for held in set(leader.values()):
                        need(not re.search(rf"\bo{held}\s*(?:=(?!=)|\{{)", body),
                             f"{at}: changes the value held for op {held}")
                    continue
                need(out[2] in WORDS, f"{at}: unsupported load width")
                first, word = leader[i], WORDS[out[2]]
                store = rf"(?:{word} )?{temporary(out)} = o{first};" if out[0] == "unique" else \
                    re.escape(f"set(s, reg::{registers.get(out[1:], '?')}, o{first});")
                expected = [store]
                if first == i:
                    expected = [rf"{word} o{i}\{{\}};",
                                rf"if \(const Status st = h\.load\(insn\.at\({i}\), {operand(ins[0])}, "
                                rf"o{i}\); st != Status::ok\) return stop\({i}, st\);", store]
                lines = [line.strip() for line in body.splitlines()]
                lines = [line for line in lines if line and not line.startswith("//")]
                need(len(lines) == len(expected), f"{at}: {len(lines)} statements, "
                     f"{len(expected)} expected for " + ("a read" if first == i else f"reuse of op {first}"))
                for line, pattern in zip(lines, expected):
                    need(re.fullmatch(pattern, line), f"{at}: unexpected statement {line!r}")
                checked["reads" if first == i else "reused"] += 1
            checked["instructions"] += 1
    need(not cases, f"cases without a pilot instruction: {[hex(v) for v in cases]}")
    return dict(checked)


class Scan:
    """Shared-scan consumer: accept(decoded_row) per instruction, then finish()."""

    def __init__(self):
        self.totals, self.refused, self.kinds = Counter(), {}, {}
        self.previous = -1

    def accept(self, row):
        va, _, mnemonic, raw = row
        need(va > self.previous, f"{va:#x}: not in ascending order")
        self.previous = va
        totals = self.totals
        totals["instructions"] += 1
        loads = sum(o[0] == "LOAD" for o in raw)
        if not loads:
            return
        totals["raw_loads"] += loads
        try:
            found = analyze(export_ops(raw))
        except Refused as error:
            totals["refused_instructions"] += 1
            totals["refused_loads"] += loads
            entry = self.refused.setdefault(re.sub(r"^op \d+ ", "", str(error)),
                                            [0, f"{va:#x} {mnemonic}"])
            entry[0] += 1
            return
        shape = tuple((tuple(g["members"]), g["width"], g["basis"], g["reload_of_store"])
                      for g in found["groups"])
        totals["groups"] += len(shape)
        totals["repeated_loads"] += loads - len(shape)
        totals["groups_reloading_a_store"] += sum(g[3] is not None for g in shape)
        totals["instructions_with_direct_reads"] += bool(found["direct_reads"])
        if loads > 1:
            self.kinds.setdefault((mnemonic, shape), [0, f"{va:#x}"])[0] += 1

    def finish(self, limit=200):
        need(self.totals["raw_loads"] == self.totals["groups"] + self.totals["repeated_loads"]
             + self.totals["refused_loads"], "LOAD totals do not reconcile")
        order = lambda item: (-item[1][0], item[1][1])
        ranked = sorted(self.kinds.items(), key=order)
        return {"claim": "static value equivalence under stable ordinary RAM; "
                         "groups are not decoded architectural operands",
                "totals": dict(self.totals),
                "refused": [{"reason": reason, "instructions": n, "example": example}
                            for reason, (n, example) in sorted(self.refused.items(), key=order)],
                "multi_load_shapes": len(ranked),
                "shapes": [{"mnemonic": m, "count": n, "example": va,
                            "groups": [{"members": g[0], "width": g[1], "basis": g[2],
                                        "reload_of_store": g[3]} for g in shape]}
                           for (m, shape), (n, va) in ranked[:limit]]}


def scan(path, limit):
    consumer = Scan()
    with gzip.open(path, "rt", encoding="utf-8") as lines:
        for line in lines:
            consumer.accept(json.loads(line))
    return consumer.finish(limit)


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    commands = parser.add_subparsers(dest="command", required=True)
    one = commands.add_parser("prove")
    one.add_argument("pilots", nargs="+")
    one.add_argument("--image", required=True)
    two = commands.add_parser("header")
    two.add_argument("header")
    two.add_argument("pilots", nargs="+")
    three = commands.add_parser("scan")
    three.add_argument("export")
    three.add_argument("--shapes", type=int, default=200)
    for command in (one, three):
        command.add_argument("--out", type=Path)
    args = parser.parse_args()
    try:
        if args.command == "prove":
            report = prove(args.pilots, args.image)
            summary = [{"file": r["file"], **r["totals"]} for r in report["inputs"]]
        elif args.command == "header":
            report = summary = check_header(Path(args.header).read_text(encoding="utf-8"), args.pilots)
        else:
            report = scan(args.export, args.shapes)
            summary = report["totals"]
    except Refused as error:
        raise SystemExit(f"loadproof: REFUSED {error}")
    if getattr(args, "out", None):
        args.out.write_text(json.dumps(report, indent=1) + "\n", encoding="utf-8")
    print(json.dumps(summary))


if __name__ == "__main__":
    main()
