"""Prequalify FpStack::x87_commit against cached raw P-Code, symbolically.

Register contents are opaque labels: COPY moves a label, any other operation
creates a new one. No guest value is computed and nothing is executed.

usage: python -I -B check_shapes.py x87-static-pilot.json coverage.json
"""
import copy
import hashlib
import json
import sys

ST = {("register", 0x1100 + 0x10 * i, 10): i for i in range(8)}
FLOAT = {"FLOAT2FLOAT", "FLOAT_ADD", "FLOAT_MULT"}


class Rejected(Exception):
    pass


def need(condition, message):
    if not condition:
        raise Rejected(message)


def node(raw):
    return raw[0], int(raw[1], 16), raw[2]


def shape(ops):
    """Return (delta, read mask) after proving every commit precondition."""
    cells = {key: f"st{i}" for key, i in ST.items()}
    reads, popped_written = 0, False
    for n, op in enumerate(ops):
        ins = [node(v) for v in op["inputs"]]
        out = node(op["out"]) if op["out"] else None
        for v in (*ins, *([out] if out else [])):
            need(v in ST or not (v[0] == "register" and v[1] < 0x117a and v[1] + v[2] > 0x1100),
                 "partial ST access")
        if op["op"] in FLOAT:
            for v in ins:
                label = cells.get(v, "")
                if label.startswith("st"):
                    reads |= 1 << int(label[2:])
        if out:
            cells[out] = cells.get(ins[0], f"in{ins[0]}") if op["op"] == "COPY" else f"new{n}"
            popped_written |= out == ("register", 0x1100, 10) and op["op"] != "COPY"
    post = [cells[key] for key in ST]
    # Same rule as x87_commit: undeclared registers keep their value when moved.
    fits = [d for d in (-1, 0, 1) if all(
        post[i + d] == f"st{i}" or (d <= 0 and reads >> i & 1)
        for i in range(8) if 0 <= i + d < 8)]
    need(len(fits) == 1, f"no unique stack movement: {fits}")
    delta = fits[0]
    if delta < 0:
        need(post[6] == post[7], "ST7 is not the P-Code copy of the new ST6")
        need(not popped_written, "popped register was changed")
    if delta == 1:
        need(not post[0].startswith("st"), "push without a new value")
    need(delta == 1 or reads & 1, "ST0 is not an operand")
    return delta, reads


def walk(shapes, top, occupied):
    """TOP/tag path of straight-line sites; returns (top, occupied, peak)."""
    peak = occupied.bit_count()
    for delta, reads in shapes:
        present = {i for i in range(8) if occupied >> ((top + i) % 8) & 1}
        need(all(i in present for i in range(8) if reads >> i & 1), "underflow")
        if delta > 0:
            need(7 not in present, "overflow")
            top = (top - 1) % 8
            occupied |= 1 << top
        elif delta < 0:
            occupied &= ~(1 << top)
            top = (top + 1) % 8
        peak = max(peak, occupied.bit_count())
    return top, occupied, peak


def main():
    raw, coverage_raw = (open(p, "rb").read() for p in sys.argv[1:3])
    pilot, coverage = json.loads(raw), coverage_raw.decode()
    units = [[i for i in u["instructions"] if i["mnemonic"].startswith("F")]
             for u in pilot["units"]]
    rows = {i["va"]: shape(i["ops"]) for u in units for i in u}

    listed = {}
    def collect(value):
        if isinstance(value, dict):
            if value.get("x87"):
                listed[int(value["va"], 16)] = (value["x87"]["stack_delta"],
                                                value["x87"]["st_read_mask"])
            for v in value.values():
                collect(v)
        elif isinstance(value, list):
            for v in value:
                collect(v)
    collect(json.loads(coverage))
    need(listed == {int(va, 16): s for va, s in rows.items()}, "shapes differ from coverage.json")

    leaf, case = ([rows[i["va"]] for i in u] for u in units)
    paths = []
    for top in range(8):
        mid = walk(leaf, top, 0)
        need(mid == ((top - 1) % 8, 1 << (top - 1) % 8, 2), "leaf stack effect")
        need(walk(case, *mid[:2])[:2] == (top, 0), "chain stack effect")
        paths.append(top)
    limits = {}
    for free in (1, 2):
        try:
            walk(leaf, 0, (1 << (8 - free)) - 1)
            limits[free] = "fits"
        except Rejected as e:
            limits[free] = str(e)
    need(limits == {1: "overflow", 2: "fits"}, "leaf free-slot requirement")

    fld = next(i for u in units for i in u if i["mnemonic"] == "FLD")["ops"]
    faddp = next(i for u in units for i in u if i["mnemonic"] == "FADDP")["ops"]
    st = lambda i: ["register", hex(0x1100 + 0x10 * i), 10]
    def mutate(ops, change):
        ops = copy.deepcopy(ops)
        change(ops)
        return ops
    first = next(n for n, o in enumerate(faddp) if o["op"] == "FLOAT_ADD")
    controls = {
        "push drops one move": mutate(fld, lambda o: o.pop(5)),
        "push keeps rotated value": mutate(fld, lambda o: o.pop()),
        "pop drops last move": mutate(faddp, lambda o: o.pop()),
        "pop writes ST7": mutate(faddp, lambda o: o.append(
            {"op": "FLOAT2FLOAT", "out": st(7), "inputs": [["unique", "0x1", 4]]})),
        "FADDP ST0,ST0": mutate(faddp, lambda o: o[first].update(out=st(0), inputs=[st(0), st(0)])),
        "undeclared destination": mutate(faddp, lambda o: o[first].update(out=st(4))),
        "partial ST write": mutate(faddp, lambda o: o[first].update(out=["register", "0x1108", 2])),
    }
    rejected = {}
    for name, ops in controls.items():
        try:
            shape(ops)
        except Rejected as e:
            rejected[name] = str(e)
    need(rejected.keys() == controls.keys(), f"accepted: {controls.keys() - rejected.keys()}")
    print(json.dumps({
        "pilot_sha256": hashlib.sha256(raw).hexdigest(),
        "coverage_sha256": hashlib.sha256(coverage_raw).hexdigest(),
        "sites": {va: list(s) for va, s in rows.items()},
        "entry_tops_checked": paths, "leaf_free_slots": limits,
        "rejected_controls": rejected}, indent=1))


if __name__ == "__main__":
    try:
        main()
    except Rejected as e:
        sys.exit(f"REJECTED {e}")
