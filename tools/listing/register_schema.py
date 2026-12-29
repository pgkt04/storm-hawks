"""Compile Ghidra register tables into one checked schema; scan P-Code streams with it.

compile  pilots and register tables -> schema.json, registers.json
scan     schema.json + export .jsonl.gz -> per-extent register site report

Inputs are read as data only. Exit status: 0 complete, 1 rejected input,
3 scan finished but some register sites have no place in the schema.
"""
import argparse
import gzip
import hashlib
import json
import re
import sys
import zlib
from pathlib import Path

SCHEMA_FORMAT = "sho-register-schema-1"
SCAN_FORMAT = "sho-register-scan-1"
LANGUAGE = "x86:LE:32:default"
IDENTITY = ("sha256", "ghidra", "language", "compiler")
CPP_TYPES = {1: "u8", 2: "u16", 4: "u32", 8: "u64", 10: "F80"}
SPACES = {"const", "register", "unique", "ram"}
NAME = re.compile(r"[A-Za-z](?:_?[A-Za-z0-9])*_?")
OFFSET = re.compile(r"(?:0x|register:)([0-9A-Fa-f]{1,16})")
LIMIT = 1 << 32


class SchemaError(Exception):
    def __init__(self, code, where, detail):
        super().__init__(f"{code}: {where}: {detail}")
        self.code = code


def need(condition, code, where, detail):
    if not condition:
        raise SchemaError(code, where, detail)


def is_uint(value):
    return type(value) is int and value >= 0


def parse_offset(raw, where):
    """Offsets are integers, '0x1c' or Ghidra's 'register:0000001c' (always hex)."""
    if is_uint(raw):
        return raw
    match = OFFSET.fullmatch(raw) if isinstance(raw, str) else None
    need(match, "bad_offset", where, f"{raw!r} is not an integer, 0x hex or register:hex")
    return int(match[1], 16)


def parse_json(raw, where):
    def unique_keys(pairs):
        result = dict(pairs)
        need(len(result) == len(pairs), "bad_document", where, "repeated object key")
        return result
    try:
        return json.loads(raw, object_pairs_hook=unique_keys)
    except ValueError as error:
        raise SchemaError("bad_document", where, error) from None


class Schema:
    """Named extents forming a forest: any two are disjoint or strictly nested."""

    def __init__(self, tables):
        by_name, by_extent = {}, {}
        for where, rows in tables:
            need(isinstance(rows, list) and rows, "bad_document", where, "register table is not a non-empty list")
            seen = set()
            for row in rows:
                need(isinstance(row, list) and len(row) == 3, "bad_document", where,
                     f"register row {row!r}")
                name, raw, size = row
                need(isinstance(name, str) and NAME.fullmatch(name), "bad_name", where, repr(name))
                need(name not in seen, "duplicate_name", where, name)
                seen.add(name)
                extent = parse_offset(raw, f"{where} {name}"), size
                need(is_uint(size) and size, "bad_size", f"{where} {name}", repr(size))
                need(sum(extent) <= LIMIT, "bad_extent", f"{where} {name}",
                     "past the 32-bit register space")
                need(by_name.setdefault(name, extent) == extent, "conflicting_name", where,
                     f"{name} is {extent} here and {by_name[name]} elsewhere")
                need(by_extent.setdefault(extent, name) == name, "duplicate_extent", where,
                     f"{name} and {by_extent[extent]} are both {extent}")
        self.names = by_extent
        self.parent, open_ = {}, []
        # Wider first at one offset, so a container always precedes its lanes.
        self.order = sorted(by_extent, key=lambda e: (e[0], -e[1]))
        for extent in self.order:
            while open_ and sum(open_[-1]) <= extent[0]:
                open_.pop()
            if open_:
                need(sum(extent) <= sum(open_[-1]), "crossing_extent", "registers",
                     f"{by_extent[extent]} {extent} crosses {by_extent[open_[-1]]} {open_[-1]}")
            self.parent[extent] = open_[-1] if open_ else None
            open_.append(extent)
        self.file_bytes = max(map(sum, self.order))

    def chain(self, extent):
        """Containers of an extent, narrowest first."""
        while (extent := self.parent[extent]) is not None:
            yield extent

    def resolve(self, offset, size):
        """exact: named. part: inside a named register. spans/unmapped: no single home."""
        end = offset + size
        if (offset, size) in self.names:
            return "exact", [(offset, size)]
        touching = [e for e in self.order if e[0] < end and offset < sum(e)]
        inside = [e for e in touching if e[0] <= offset and end <= sum(e)]
        if inside:
            return "part", [min(inside, key=lambda e: e[1])]
        return ("spans" if touching else "unmapped"), [e for e in touching if not self.parent[e]]

    def rows(self):
        lanes = {e: [] for e in self.order}
        for extent in self.order:
            for outer in self.chain(extent):
                lanes[outer].append(self.names[extent])
        result = []
        for extent in self.order:
            outer = list(self.chain(extent))
            root = outer[-1] if outer else extent
            result.append({
                "name": self.names[extent], "offset": extent[0], "size": extent[1],
                "cpp_type": CPP_TYPES.get(extent[1]), "root": self.names[root],
                "root_byte": extent[0] - root[0],
                "aliases": [self.names[e] for e in outer] + lanes[extent]})
        return result

    def table(self):
        """The register table format lift_emit.py reads."""
        return [[self.names[e], f"register:{e[0]:08x}", e[1]] for e in self.order]


def node_fault(node):
    """Error code for a malformed varnode, else None. Runs once per node of the stream."""
    if type(node) is not list or len(node) != 3:
        return "bad_node"
    space, offset, size = node
    if type(space) is not str or space not in SPACES:
        return "unknown_space"
    if type(offset) is not int or type(size) is not int or not 0 <= offset < 1 << 64 or size < 1:
        return "bad_node"
    return "bad_extent" if space == "register" and offset + size > LIMIT else None


def op_fault(op):
    if type(op) is not list or len(op) != 3 or type(op[0]) is not str or type(op[2]) is not list:
        return "bad_op"
    name, out, inputs = op
    if name == "LOAD" or name == "STORE":
        space = inputs[0] if inputs else None
        if (type(space) is not list or len(space) != 3 or space[0] != "space"
                or type(space[1]) is not str or type(space[2]) is not int or space[2]):
            return "bad_space_operand"
        if space[1] == "register":
            # The register is chosen at run time, so no static extent describes it.
            return "indirect_register"
        if space[1] != "ram":
            return "unknown_space"
        inputs = inputs[1:]
    for node in inputs:
        if fault := node_fault(node):
            return fault
    if out is not None:
        return node_fault(out) or ("bad_node" if out[0] == "const" else None)
    return None


def check_row(row, where):
    """Validate one [va, byte_count, mnemonic, ops] export row."""
    need(isinstance(row, list) and len(row) == 4, "bad_row", where, "expected four fields")
    va, count, mnemonic, ops = row
    need(is_uint(va) and is_uint(count) and 1 <= count <= 15 and va + count <= LIMIT,
         "bad_row", where, f"address {va!r}, length {count!r}")
    need(isinstance(mnemonic, str) and mnemonic and isinstance(ops, list), "bad_row", where,
         "mnemonic or op list")
    for index, op in enumerate(ops):
        if fault := op_fault(op):
            raise SchemaError(fault, f"{where} {va:#x} op {index}", repr(op)[:200])


def pilot_rows(document, where):
    """Rewrite a pilot's instructions as export rows."""
    def node(raw, at):
        need(isinstance(raw, list) and len(raw) == 3, "bad_node", at, repr(raw))
        return [raw[0], parse_offset(raw[1], at), raw[2]]

    result = []
    try:
        for unit in document["units"]:
            for insn in unit["instructions"]:
                va, ops = parse_offset(insn["va"], where), []
                for index, op in enumerate(insn["ops"]):
                    at = f"{where} {va:#x} op {index}"
                    inputs = [node(v, at) for v in op["inputs"]]
                    if op["op"] in ("LOAD", "STORE"):
                        need(inputs and inputs[0][0] == "const", "bad_space_operand", at,
                             "address-space identifier missing")
                        inputs[0] = ["space", op["space"], 0]
                    ops.append([op["op"], op["out"] and node(op["out"], at), inputs])
                result.append([va, insn["bytes"], insn["mnemonic"], ops])
    except (KeyError, TypeError) as error:
        raise SchemaError("bad_document", where, f"pilot structure: {error!r}") from None
    need(result, "bad_document", where, "no instructions")
    return sorted(result, key=lambda row: row[0])


def read_pilot(path):
    raw = path.read_bytes()
    document = parse_json(raw, path.name)
    identity = document.get("input") if isinstance(document, dict) else None
    need(isinstance(identity, dict) and all(isinstance(identity.get(k), str) for k in IDENTITY),
         "bad_document", path.name, "input identity missing")
    need(identity["language"] == LANGUAGE, "wrong_language", path.name, identity["language"])
    return (document, pilot_rows(document, path.name), {k: identity[k] for k in IDENTITY},
            hashlib.sha256(raw).hexdigest())


class Scan:
    def __init__(self, schema):
        self.schema = schema
        self.sites = {}  # (offset, size) -> [reads, writes, first VA]
        self.instructions = self.ops = 0
        self.first = self.end = None

    def accept(self, row, where):
        check_row(row, where)
        va, count, _, ops = row
        need(self.end is None or va >= self.end, "bad_order", where,
             f"{va:#x} is not after the previous instruction")
        if self.first is None:
            self.first = va
        self.end = va + count
        self.instructions += 1
        self.ops += len(ops)
        sites = self.sites
        for _, out, inputs in ops:
            for space, offset, size in inputs:
                if space == "register":
                    if (site := sites.get((offset, size))) is None:
                        site = sites[offset, size] = [0, 0, va]
                    site[0] += 1
            if out is not None and out[0] == "register":
                if (site := sites.get((out[1], out[2]))) is None:
                    site = sites[out[1], out[2]] = [0, 0, va]
                site[1] += 1

    def finish(self):
        names, extents = self.schema.names, []
        totals = {k: {"extents": 0, "sites": 0} for k in ("exact", "part", "spans", "unmapped")}
        for (offset, size), (reads, writes, first) in sorted(self.sites.items()):
            kind, homes = self.schema.resolve(offset, size)
            totals[kind]["extents"] += 1
            totals[kind]["sites"] += reads + writes
            row = {"offset": offset, "size": size, "resolution": kind,
                   "registers": [names[e] for e in homes], "cpp_type": CPP_TYPES.get(size),
                   "reads": reads, "writes": writes, "first_va": first}
            if kind == "part":
                row["register_byte"] = offset - homes[0][0]
            extents.append(row)
        placed = not totals["spans"]["extents"] and not totals["unmapped"]["extents"]
        return {
            "format": SCAN_FORMAT, "status": "complete" if placed else "incomplete",
            "instructions": self.instructions, "ops": self.ops,
            "first_va": self.first, "end_va": self.end, "totals": totals, "extents": extents,
            "registers_without_exact_sites": [names[e] for e in self.schema.order
                                              if e not in self.sites]}


def compile_schema(pilots, tables):
    """Return the schema document and register table for one program."""
    loaded = [(path, *read_pilot(path)) for path in pilots]
    need(loaded, "bad_document", "compile", "at least one pilot is required")
    identity = loaded[0][3]
    sources, named = [], []
    for path, document, _, other, digest in loaded:
        need(other == identity, "input_mismatch", path.name, f"{other} differs from {identity}")
        sources.append({"file": path.name, "sha256": digest})
        if "registers" in document:
            named.append((path.name, document["registers"]))
    for path in tables:
        raw = path.read_bytes()
        named.append((path.name, parse_json(raw, path.name)))
        sources.append({"file": path.name, "sha256": hashlib.sha256(raw).hexdigest()})
    need(named, "bad_document", "compile", "no register table")
    schema = Schema(named)
    for source, (path, document, rows, _, _) in zip(sources, loaded):
        # A pilot that carries a table must be covered by that table alone.
        own = Schema([(path.name, document["registers"])]) if "registers" in document else schema
        scan = Scan(own)
        for row in rows:
            scan.accept(row, path.name)
        for extent in sorted(scan.sites):
            kind, _ = own.resolve(*extent)
            need(kind == "exact", "unresolved_register", path.name,
                 f"{extent} at {scan.sites[extent][2]:#x} is {kind}")
        source.update(instructions=scan.instructions, ops=scan.ops,
                      register_sites=sum(r + w for r, w, _ in scan.sites.values()))
    return {"format": SCHEMA_FORMAT, "input": identity, "sources": sources,
            "file_bytes": schema.file_bytes, "registers": schema.rows()}, schema.table()


def load_schema(raw, where):
    document = parse_json(raw, where)
    need(isinstance(document, dict) and document.get("format") == SCHEMA_FORMAT,
         "bad_document", where, "not a compiled schema")
    try:
        table = [[r["name"], r["offset"], r["size"]] for r in document["registers"]]
    except (KeyError, TypeError) as error:
        raise SchemaError("bad_document", where, f"schema structure: {error!r}") from None
    schema = Schema([(where, table)])
    need(document["registers"] == schema.rows() and document.get("file_bytes") == schema.file_bytes,
         "altered_schema", where, "derived fields do not match the registers")
    return document, schema


def scan_stream(schema_path, stream, pilots=()):
    raw = schema_path.read_bytes()
    document, schema = load_schema(raw, schema_path.name)
    wanted = {}
    for path in pilots:
        _, rows, identity, _ = read_pilot(path)
        need(identity == document["input"], "input_mismatch", path.name,
             "pilot and schema describe different programs")
        wanted.update((row[0], row) for row in rows)
    expected, scan = len(wanted), Scan(schema)
    line = 0
    try:
        with gzip.open(stream, "rb") as lines:
            for line, text in enumerate(lines, 1):
                where = f"{stream.name}:{line}"
                try:
                    row = json.loads(text)
                except ValueError as error:
                    raise SchemaError("bad_row", where, error) from None
                scan.accept(row, where)
                if wanted and (pilot := wanted.pop(row[0], None)) is not None:
                    need(row == pilot, "pilot_mismatch", where, f"{row[0]:#x} differs from pilot")
    except (EOFError, gzip.BadGzipFile, zlib.error) as error:
        raise SchemaError("bad_stream", f"{stream.name} after line {line}", error) from None
    need(scan.instructions, "bad_stream", stream.name, "no instructions")
    need(not wanted, "pilot_missing", stream.name,
         f"{len(wanted)} pilot instructions absent, first {min(wanted, default=0):#x}")
    with stream.open("rb") as file:
        digest = hashlib.file_digest(file, "sha256").hexdigest()
    return {**scan.finish(), "schema_sha256": hashlib.sha256(raw).hexdigest(),
            "stream_sha256": digest, "pilot_instructions_matched": expected}


def write_json(path, value):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes((json.dumps(value, indent=1) + "\n").encode())


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    commands = parser.add_subparsers(dest="command", required=True)
    build = commands.add_parser("compile")
    build.add_argument("--pilot", type=Path, action="append", required=True)
    build.add_argument("--registers", type=Path, action="append", default=[],
                       help="[name, offset, size] rows; may be repeated")
    build.add_argument("--out", type=Path, required=True, help="output directory")
    walk = commands.add_parser("scan")
    walk.add_argument("schema", type=Path)
    walk.add_argument("stream", type=Path)
    walk.add_argument("--pilot", type=Path, action="append", default=[],
                      help="require these pilot instructions, unchanged, in the stream")
    walk.add_argument("--out", type=Path, required=True, help="report file")
    args = parser.parse_args()
    try:
        if args.command == "compile":
            document, table = compile_schema(args.pilot, args.registers)
            write_json(args.out / "schema.json", document)
            write_json(args.out / "registers.json", table)
            print(json.dumps({"registers": len(table), "file_bytes": document["file_bytes"]}))
            return 0
        report = scan_stream(args.schema, args.stream, args.pilot)
    except SchemaError as error:
        print(f"register_schema: {error}", file=sys.stderr)
        return 1
    write_json(args.out, report)
    print(json.dumps({k: report[k] for k in ("status", "instructions", "ops", "totals")}))
    return 0 if report["status"] == "complete" else 3


if __name__ == "__main__":
    sys.exit(main())
