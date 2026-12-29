"""Static BigWorld/GUI/Math/Pixie/ResMgr binding recovery for one pinned sho.exe.

Reads the PE as inert bytes; nothing is loaded or executed. Needs Capstone.
Usage: python -I -B bindings_ext.py --image sho.exe --sites script-host-sites.tsv
       --baseline native-bindings.tsv --out OUTDIR
"""
import argparse
import collections
import csv
import hashlib
import json
import pathlib
import re
import struct

import capstone

SHA256 = "9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd"
BASE = 0x400000
PYTYPE_TYPE = 0xA15380
ARG_ERROR = 0x656D60     # formats "%s() expects between %d and %d arguments of types %s"
PARSE_TUPLE = 0x6E7C80   # (args, format, ...)
REGISTRARS = {0x65A6A0: "method", 0x65A6F0: "provider", 0x65A720: "type"}
# Not reached through a registrar. Each needs all listed operand anchors to be present.
DIRECT = [
    # module, member, kind, target, name_va, module_push, name_push, target_push, setter_call, setter
    ("BigWorld", "Entity", "type", 0xA0E808, 0x44CC8F, 0x44CC9E, 0x44CC99, 0x44CCA4, 0x6DF800),
    ("Math", "Vector2", "type", 0xA13508, 0x662D22, 0x662D3B, 0x662D55, 0x662D5C, 0x6E9FA0),
    ("Math", "Vector3", "type", 0xA135C8, 0x662D22, 0x662D6A, 0x662D82, 0x662D89, 0x6E9FA0),
    ("Math", "Vector4", "type", 0xA13688, 0x662D22, 0x662D97, 0x662DA8, 0x662DAF, 0x6E9FA0),
]
# Python 2.5 PyTypeObject offsets, used only for records whose ob_type is PYTYPE_TYPE.
SLOTS = {"basicsize": 0x10, "getattro": 0x48, "setattro": 0x4C, "flags": 0x54,
         "methods": 0x74, "getset": 0x7C, "base": 0x80, "new": 0x9C}
BASETYPE = 0x400


class Image:
    def __init__(self, data):
        self.data = data
        pe = self.raw32(0x3C)
        count, optional = struct.unpack_from("<H", data, pe + 6)[0], struct.unpack_from("<H", data, pe + 20)[0]
        self.sections = []
        for i in range(count):
            at = pe + 24 + optional + 40 * i
            _, rva, size, raw = struct.unpack_from("<4I", data, at + 8)
            self.sections.append((data[at:at + 8].rstrip(b"\0").decode(), BASE + rva, size, raw))
        self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)

    def raw32(self, at):
        return struct.unpack_from("<I", self.data, at)[0]

    def off(self, va):
        for _, start, size, raw in self.sections:
            if start <= va < start + size:
                return raw + va - start
        return None

    def section(self, va):
        return next((n for n, start, size, _ in self.sections if start <= va < start + size), None)

    def u32(self, va):
        return self.raw32(self.off(va))

    def text(self, va):
        if self.section(va) != ".rdata":
            return None
        at = self.off(va)
        end = self.data.find(b"\0", at, at + 300)
        raw = self.data[at:end] if end >= 0 else b""
        return raw.decode("ascii") if raw and all(32 <= c < 127 for c in raw) else None

    def calls(self, target):
        _, start, size, raw = next(s for s in self.sections if s[0] == ".text")
        end, at = raw + size - 5, self.data.find(b"\xe8", raw, raw + size)
        while 0 <= at <= end:
            va = start + at - raw
            if (va + 5 + struct.unpack_from("<i", self.data, at + 1)[0]) & 0xFFFFFFFF == target:
                yield va
            at = self.data.find(b"\xe8", at + 1, raw + size)

    def body(self, va, limit=4096):
        """Forward decode up to the first terminator not jumped over. A reading window, not a CFG."""
        out, far, at = [], va, self.off(va)
        for ins in self.md.disasm(self.data[at:at + limit], va):
            out.append(ins)
            if ins.mnemonic.startswith("j") and ins.op_str.startswith("0x"):
                target = int(ins.op_str, 16)
                if va <= target < va + limit:
                    far = max(far, target)
            if ins.mnemonic in ("ret", "jmp", "int3") and ins.address >= far:
                break
        return out


def registrations(img):
    crt = collections.defaultdict(list)
    for slot in range(0x8A4A48, 0x8A68D0, 4):
        crt[img.u32(slot)].append(slot)
    rows, rejected = [], []
    for registrar, kind in REGISTRARS.items():
        for call in img.calls(registrar):
            end = img.off(call)
            p = img.data[end - 21:end]
            q = p[1:]
            if (q[0], q[5], q[10], q[15]) == (0x68, 0x68, 0x68, 0xB9):
                target, name_va, module_va, _ = (struct.unpack_from("<I", q, i)[0] for i in (1, 6, 11, 16))
                stub, source = call - 20, "literal"
            elif kind == "type" and (p[0], p[5], p[10], p[11], p[16]) == (0xA1, 0x68, 0x50, 0x68, 0xB9):
                name_ptr, target, module_va, _ = (struct.unpack_from("<I", p, i)[0] for i in (1, 6, 12, 17))
                if name_ptr != target + 12:
                    rejected.append((call, "name operand is not target tp_name"))
                    continue
                stub, source, name_va = call - 21, "tp_name", img.u32(name_ptr)
            else:
                rejected.append((call, "unrecognised argument pattern"))
                continue
            slots, name, module = crt.get(stub, []), img.text(name_va), img.text(module_va)
            if len(slots) != 1 or not name or not module:
                rejected.append((call, "missing CRT slot or string"))
                continue
            if kind == "type" and img.u32(target + 4) != PYTYPE_TYPE:
                rejected.append((call, "target is not a PyTypeObject"))
                continue
            rows.append(dict(module=module, member=name, kind=kind, target=target, stub=stub, call=call,
                             registrar=registrar, crt_slot=slots[0], name_source=source))
    return rows, rejected


def direct(img):
    rows = []
    for module, member, kind, target, mod_push, name_push, target_push, call, setter in DIRECT:
        def push(va):
            at = img.off(va)
            return img.raw32(at + 1) if img.data[at] == 0x68 else None
        name = img.text(push(name_push) or 0)
        good = (img.text(push(mod_push) or 0) == module and name and name.rsplit(".", 1)[-1] == member
                and push(target_push) == target and call in set(img.calls(setter))
                and img.u32(target + 4) == PYTYPE_TYPE)
        if not good:
            raise SystemExit("direct registration anchors changed: %s.%s" % (module, member))
        rows.append(dict(module=module, member=member, kind=kind, target=target, stub=mod_push, call=call,
                         registrar=setter, crt_slot=None, name_source="direct_setattr"))
    return rows


def immediate(ins):
    return int(ins.op_str, 16) if re.fullmatch(r"0x[0-9a-f]+", ins.op_str) else \
        int(ins.op_str) if re.fullmatch(r"\d+", ins.op_str) else None


def shapes(img, entry):
    """Argument evidence in the entry window and one level of direct callees."""
    found, seen, queue = [], set(), [(entry, 0)]
    while queue:
        va, depth = queue.pop(0)
        if va in seen or img.section(va) != ".text":
            continue
        seen.add(va)
        ins = img.body(va)
        last = ins[-1] if ins else None
        if last is not None and last.mnemonic == "jmp" and last.op_str.startswith("0x"):
            queue.append((int(last.op_str, 16), depth))  # tail call keeps the same depth
        joins = {x.op_str for x in ins if x.mnemonic.startswith("j")}
        for i, x in enumerate(ins):
            text = img.text(immediate(x) or 0) if x.mnemonic == "push" else None
            if text and re.search(r"expect|argument", text, re.I) and not text.startswith("()"):
                found.append(dict(kind="message", site=x.address, text=text))
            if x.mnemonic != "call" or not x.op_str.startswith("0x"):
                continue
            target = int(x.op_str, 16)
            pushes, j = [], i - 1
            while j >= 0 and hex(ins[j + 1].address) not in joins and \
                    ins[j].mnemonic in ("push", "mov", "lea", "xor", "fstp", "fld"):
                if ins[j].mnemonic == "push":
                    pushes.append(ins[j])
                j -= 1
            if target == ARG_ERROR:
                values = [immediate(p) for p in pushes]
                name = img.text(values[0] or 0) if values else None
                record = dict(kind="types", site=x.address, name=name, min=None, max=None, types=None)
                if len(values) >= 3 and None not in values[1:3] and len(values) >= 3 + values[2]:
                    types = [img.text(v or 0) for v in values[3:3 + values[2]]]
                    if None not in types:
                        record.update(min=values[1], max=values[2], types=types)
                found.append(record)
            elif target == PARSE_TUPLE:
                text = img.text(immediate(pushes[1]) or 0) if len(pushes) > 1 else None
                found.append(dict(kind="format", site=x.address, text=text))
            elif depth == 0:
                queue.append((target, 1))
    return found


def provider_type(img, entry):
    """Sole PyTypeObject pushed by a provider or its direct callees; None if absent or ambiguous."""
    found, queue = set(), [(entry, 0)]
    for va, depth in queue:
        for x in img.body(va):
            value = immediate(x)
            if x.mnemonic == "push" and value and value % 4 == 0 and img.section(value) == ".data" \
                    and value + 16 < 0xA54000 and img.u32(value + 4) == PYTYPE_TYPE and img.text(img.u32(value + 12)):
                found.add((value, img.text(img.u32(value + 12)), x.address))
            if x.mnemonic == "call" and depth == 0 and value and img.section(value) == ".text":
                queue.append((value, 1))
    if len({f[0] for f in found}) != 1:
        return None
    value, name, site = min(found)
    return dict(type=hex(value), tp_name=name, site=hex(site), callable=bool(img.u32(value + 0x40)),
                mapping=bool(img.u32(value + 0x38)))


def signature(row, evidence):
    """One shape per member, only when the evidence names it or sits in its own constructor chain."""
    named = [e for e in evidence if e["kind"] == "types" and e["types"] is not None
             and e["name"] and re.split(r"[.:]", e["name"])[-1] == row["member"]]
    keys = {(e["min"], e["max"], tuple(e["types"])) for e in named}
    if len(keys) == 1:
        low, high, types = keys.pop()
        return dict(source="arg_error_call", site=hex(named[0]["site"]), min=low, max=high, types=list(types))
    # Constructor chains may carry another class label (GUI.Window reports "GUI.Simple: ...").
    messages = [e for e in evidence if e["kind"] == "message" and
                (re.search(r"\b%s(\(\)|:)" % re.escape(row["member"]), e["text"]) or
                 row["kind"] == "type" and re.match(r"(\w+\.)?\w+(\(\))?:? ", e["text"]))]
    if messages:
        return dict(source="message", site=hex(messages[0]["site"]), text=messages[0]["text"])
    return None


def type_facts(img, va, names):
    f = {k: img.u32(va + o) for k, o in SLOTS.items()}
    base = f["base"]
    chain = []
    while base and len(chain) < 12:
        chain.append(img.text(img.u32(base + 12)))
        base = img.u32(base + SLOTS["base"])
    return dict(tp_name=img.text(img.u32(va + 12)), basicsize=f["basicsize"], tp_new=hex(f["new"]) if f["new"] else None,
                getattro=hex(f["getattro"]), setattro=hex(f["setattro"]), static_methods=bool(f["methods"]),
                static_getset=bool(f["getset"]), subclassable=bool(f["flags"] & BASETYPE), base_chain=chain)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    for name in ("image", "sites", "baseline", "out"):
        ap.add_argument("--" + name, required=True, type=pathlib.Path)
    a = ap.parse_args()
    data = a.image.read_bytes()
    if hashlib.sha256(data).hexdigest() != SHA256:
        raise SystemExit("image SHA-256 mismatch")
    img = Image(data)
    rows, rejected = registrations(img)
    rows += direct(img)
    rows.sort(key=lambda r: (r["module"], r["member"], r["stub"]))
    names = collections.Counter((r["module"], r["member"]) for r in rows)

    with a.sites.open(newline="") as f:
        sites = collections.Counter((r["module"], r["attribute"]) for r in csv.DictReader(f, delimiter="\t"))
    with a.baseline.open(newline="") as f:
        base = {(r["module"], r["member"]): int(r["candidate_target_va"], 16) for r in csv.DictReader(f, delimiter="\t")}

    out = []
    for r in rows:
        key = (r["module"], r["member"])
        entry = r["target"]
        rec = dict(module=r["module"], member=r["member"], kind=r["kind"], target=hex(entry),
                   registration=hex(r["stub"]), call=hex(r["call"]), registrar=hex(r["registrar"]),
                   crt_slot=hex(r["crt_slot"]) if r["crt_slot"] else None, name_source=r["name_source"],
                   direct_script_sites=sites.get(key, 0), in_wave0=key in base)
        if r["kind"] == "type":
            rec["type"] = type_facts(img, entry, names)
            entry = int(rec["type"]["tp_new"], 16) if rec["type"]["tp_new"] else None
        if r["kind"] == "provider":
            rec["provides"] = provider_type(img, entry)
        elif entry:
            evidence = shapes(img, entry)
            rec["signature"] = signature(r, evidence)
            rec["parse_formats"] = sorted({(e["text"]) for e in evidence if e["kind"] == "format" and e["text"]})
        out.append(rec)

    keys = {(r["module"], r["member"]) for r in rows}
    unresolved = sorted("%s.%s" % k for k in sites if k not in keys)
    mism = sorted("%s.%s" % k for k, v in base.items()
                  if not any((r["module"], r["member"]) == k and r["target"] == v for r in rows))
    summary = dict(
        image_sha256=SHA256, registrar_call_sites=len(rows) - len(DIRECT) + len(rejected), rejected=[(hex(c), w) for c, w in rejected],
        rows=len(rows), distinct_members=len(keys), duplicate_members=["%s.%s" % k for k, n in names.items() if n > 1],
        by_module_kind={"%s/%s" % k: n for k, n in sorted(collections.Counter((r["module"], r["kind"]) for r in rows).items())},
        script_pairs=len(sites), script_pairs_resolved=len(set(sites) & keys),
        script_sites=sum(sites.values()), script_sites_resolved=sum(n for k, n in sites.items() if k in keys),
        script_unresolved=unresolved, wave0_rows=len(base), wave0_rows_not_reproduced=mism,
        with_signature=sum(1 for r in out if r.get("signature")),
        with_signature_or_format=sum(1 for r in out if r.get("signature") or r.get("parse_formats")))
    a.out.mkdir(parents=True, exist_ok=True)
    with (a.out / "bindings_ext.json").open("w", newline="\n") as f:
        json.dump(dict(summary=summary, bindings=out), f, indent=1)
        f.write("\n")
    with (a.out / "bindings_ext.tsv").open("w", newline="\n") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow("module member kind target_va registration_va registrar_va crt_slot_va name_source tp_name base tp_new "
                   "arg_min arg_max arg_types arg_message parse_formats direct_script_sites in_wave0".split())
        for r in out:
            t, s = r.get("type") or r.get("provides") or {}, r.get("signature") or {}
            w.writerow([r["module"], r["member"], r["kind"], r["target"], r["registration"], r["registrar"], r["crt_slot"] or "",
                        r["name_source"], t.get("tp_name", ""), (t.get("base_chain") or [""])[0], t.get("tp_new") or "",
                        s.get("min", ""), s.get("max", ""), ",".join(s.get("types", [])), s.get("text", ""),
                        "|".join(r.get("parse_formats", [])), r["direct_script_sites"], int(r["in_wave0"])])
    print(json.dumps(summary, indent=1))


if __name__ == "__main__":
    main()
