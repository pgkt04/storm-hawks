"""Static import-surface inventory and fail-closed policy check. Reads bytes only; never resolves a host DLL.

  python -I -B import_policy.py inventory --repo REPO --out DIR
  python -I -B import_policy.py query --repo REPO --importer IMG --module M (--symbol S | --ordinal N)

Exit: 0 every edge has a mapped identity, 1 something is denied or refused, 2 invalid input or policy.
Exit 0 is not permission to run anything: MAPPED and INTERNAL name an obligation, not a host call.
"""
import argparse
import json
import re
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from pe_imports import Image, PEError, sha256  # noqa: E402

DENY, REFUSE, MAPPED, INTERNAL = "DENY", "REFUSE", "MAPPED", "INTERNAL"
MODULE = re.compile(r"[A-Z0-9_+-]+(\.[A-Z0-9_+-]+)*")
FILE_NAME = rb"[\w.%\-]{1,60}\.(?:dll|exe|pyd|ocx|drv|bat|cmd)"
ASCII_FILE = re.compile(rb"(?<![\w.%\-])" + FILE_NAME + rb"(?=\0)", re.I)
WIDE_FILE = re.compile(rb"(?:[\w.%\-]\0){1,60}\.\0(?:d\0l\0l\0|e\0x\0e\0|p\0y\0d\0|o\0c\0x\0)(?=\0\0)", re.I)


class InputError(ValueError):
    """Pinned input or policy is not what it should be."""


def canonical(module):
    """Upper-case module name with an explicit extension, or None when the name is not a plain file name."""
    name = module.upper()
    if not MODULE.fullmatch(name):
        return None
    return name if "." in name else name + ".DLL"


class Policy:
    def __init__(self, raw):
        self.raw = raw
        self.deny_modules, self.deny_symbols, self.mapped = {}, {}, {}
        for group, modules in raw["deny_modules"].items():
            for module in modules:
                self._put(self.deny_modules, module, group)
        for table, source in ((self.deny_symbols, raw["deny_symbols"]), (self.mapped, raw["mapped_symbols"])):
            for module, groups in source.items():
                if canonical(module) != module:
                    raise InputError(f"policy module {module!r} is not canonical")
                for group, symbols in groups.items():
                    for symbol in symbols:
                        self._put(table, (module, symbol), group)
        both = self.deny_symbols.keys() & self.mapped.keys()
        both |= {key for key in self.mapped if key[0] in self.deny_modules}
        if both:
            raise InputError(f"policy both denies and maps {sorted(both)[:3]}")

    @staticmethod
    def _put(table, key, group):
        if key in table:
            raise InputError(f"policy lists {key} twice")
        table[key] = group

    def classify(self, module, symbol, exports, hops=()):
        """Decide one identity. symbol is a name or an int ordinal; exports maps shipped module -> export table."""
        name = canonical(module)
        if name is None or name.startswith(("API-MS-", "EXT-MS-")):
            return self._out(REFUSE, "module_name_not_plain" if name is None else "api_set_provider_unknown", hops)
        if name in self.deny_modules:
            return self._out(DENY, self.deny_modules[name], hops)
        if name in exports:
            return self._shipped(name, symbol, exports, hops)
        if isinstance(symbol, int):
            return self._out(REFUSE, "host_ordinal_unmapped", hops)
        if (name, symbol) in self.deny_symbols:
            return self._out(DENY, self.deny_symbols[name, symbol], hops)
        if (name, symbol) in self.mapped:
            return self._out(MAPPED, self.mapped[name, symbol], hops)
        return self._out(REFUSE, "unknown_symbol" if any(m == name for m, _ in self.mapped) else "unknown_module", hops)

    def _shipped(self, name, symbol, exports, hops):
        table = exports[name]
        ordinal = symbol if isinstance(symbol, int) else table["by_name"].get(symbol)
        entry = table["by_ordinal"].get(ordinal)
        if entry is None:
            return self._out(REFUSE, "shipped_export_missing", hops)
        names = sorted(n for n, o in table["by_name"].items() if o == ordinal)
        # An ordinal or alias must not hide a denied name.
        for candidate in names:
            if (name, candidate) in self.deny_symbols:
                return self._out(DENY, self.deny_symbols[name, candidate], hops, names)
        if "forward" not in entry:
            return self._out(INTERNAL, f"shipped:{name}", hops, names, entry["rva"])
        key = (name, ordinal)
        if key in {tuple(h["from"]) for h in hops}:
            return self._out(REFUSE, "forwarder_cycle", hops, names)
        target, dot, wanted = entry["forward"].rpartition(".")
        if not dot or not target or not wanted:
            return self._out(REFUSE, "forwarder_malformed", hops, names)
        if wanted.startswith("#"):
            if not re.fullmatch(r"#[0-9]{1,5}", wanted) or int(wanted[1:]) > 0xFFFF:
                return self._out(REFUSE, "forwarder_malformed", hops, names)
            wanted = int(wanted[1:])
        # Forwarder strings omit the extension; a dotted module name keeps its own text and still gets .DLL.
        if not target.upper().endswith(".DLL"):
            target += ".dll"
        out = self.classify(target, wanted, exports, (*hops, {"from": key, "to": entry["forward"]}))
        return {**out, "names": names or out["names"]}

    @staticmethod
    def _out(disposition, reason, hops, names=(), rva=None):
        return {"disposition": disposition, "class": reason, "names": list(names), "target_rva": rva,
                "forwarders": [h["to"] for h in hops]}

    def edge(self, record, exports):
        """Decide one import-table record, adding binding uncertainty that the identity alone does not show."""
        if record["kind"] == "module":
            out = self.classify(record["module"], "", exports)
            if out["disposition"] != DENY:
                out = {**out, "disposition": REFUSE, "class": "module_load_without_symbols"}
        else:
            out = self.classify(record["module"], record["symbol"], exports)
        if record["table"] == "delay" and out["disposition"] != DENY:
            # Resolved on first call through a hookable helper, so the static name is not the final target.
            out = {**out, "disposition": REFUSE, "class": "delay_binding_uncertain"}
        name = canonical(record["module"])
        shipped = name in exports
        return {**record, **out, "provider": "shipped" if shipped else "host",
                "host_forwarding": None if shipped else "UNEXAMINED"}


def recovered_imports(text):
    lines = text.splitlines()
    if not lines or lines[0] != "iat_rva\tmodule\tsymbol":
        raise InputError("recovered import list has an unexpected header")
    out, seen = [], set()
    for line in lines[1:]:
        fields = line.split("\t")
        if len(fields) != 3 or not re.fullmatch(r"0x[0-9a-f]+", fields[0]) or not fields[1] or not fields[2]:
            raise InputError(f"bad recovered import row {line!r}")
        rva, module, symbol = int(fields[0], 16), fields[1], fields[2]
        if rva in seen:
            raise InputError(f"recovered IAT slot {rva:#x} listed twice")
        seen.add(rva)
        ordinal = re.fullmatch(r"#([0-9]{1,5})", symbol)
        out.append({"table": "recovered", "module": module, "kind": "ordinal" if ordinal else "name",
                    "symbol": int(ordinal[1]) if ordinal else symbol, "hint": None, "iat_rva": rva, "bound": False})
    return out


def pinned(repo, path, digest):
    data = (repo / path).read_bytes()
    if sha256(data) != digest:
        raise InputError(f"{path}: SHA-256 {sha256(data)} does not match the policy pin")
    return data


def names_in(data, policy, exports, imported):
    """Strings that could feed a run-time lookup. Candidates only: no reference or call is claimed."""
    files = {m[0].decode("latin-1").upper() for m in ASCII_FILE.finditer(data)}
    files |= {m[0].replace(b"\0", b"").decode("latin-1").upper() for m in WIDE_FILE.finditer(data)}
    static = {canonical(r["module"]) for r in imported}
    modules = []
    for name in sorted(files):
        if name in static:
            continue
        if name in policy.deny_modules:
            group = f"DENY:{policy.deny_modules[name]}"
        elif name in exports:
            group = "shipped"
        elif any(m == name for m, _ in policy.mapped):
            group = "mapped_host_module"
        else:
            group = "unknown"
        modules.append({"name": name, "class": group})
    held = {r["symbol"] for r in imported if r["kind"] == "name"}
    symbols = [{"name": s, "class": group} for group, watch in policy.raw["dynamic_name_watch"].items()
               for s in watch if s not in held and b"\0" + s.encode() + b"\0" in data]
    return {"file_names_not_in_import_table": modules, "watched_symbols_not_in_import_table": symbols}


def load(repo, policy):
    images = {}
    for name, pin in policy.raw["images"].items():
        images[name] = Image(pinned(repo, pin["path"], pin["sha256"]))
    exports = {}
    for name, image in images.items():
        table = image.exports()
        if table:
            exports[canonical(name)] = table
    return images, exports


def survey(repo, policy):
    images, exports = load(repo, policy)
    edges, report = [], {}
    for name, image in images.items():
        pin = policy.raw["images"][name]
        disk = image.imports() + image.delay_imports()
        views = [("disk", disk, image.data)]
        extra = {}
        if "recovered" in pin:
            r = pin["recovered"]
            rows = recovered_imports(pinned(repo, r["imports"], r["imports_sha256"]).decode("ascii"))
            views.append(("recovered", rows, pinned(repo, r["image"], r["image_sha256"])))
            have = {(canonical(x["module"]), x["symbol"]) for x in rows}
            extra["packer_only_imports"] = sorted(
                f"{x['module']}!{x['symbol']}" for x in disk if (canonical(x["module"]), x["symbol"]) not in have)
        for view, records, _ in views:
            edges += [{"image": name, "view": view, "iat_va": image.base + r["iat_rva"], **policy.edge(r, exports)}
                      for r in records]
        records = [r for _, rows, _ in views for r in rows]
        dynamic = sorted({f"{r['module'].upper()}!{r['symbol']}" for r in records
                          if policy.deny_symbols.get((canonical(r["module"]), r["symbol"])) == "plugin_dynamic_load"})
        table = exports.get(canonical(name))
        forwards = {} if not table else {str(o): e["forward"] for o, e in table["by_ordinal"].items() if "forward" in e}
        report[name] = {
            "sha256": pin["sha256"], "image_base": image.base, "characteristics": image.characteristics,
            "disk_import_records": len(disk), "recovered_import_records": len(records) - len(disk),
            "delay_directory": list(image.dirs[13]),
            "delay_visibility": "packed_original_directory_not_examined" if "recovered" in pin else "directory_examined",
            "bound_imports": image.bound_modules(), "tls_callbacks": image.tls_callbacks(),
            "export_names": len(table["by_name"]) if table else 0, "export_forwarders": forwards,
            "side_by_side_assemblies": sorted({m.decode() for m in re.findall(
                rb"<assemblyIdentity[^>]*?\bname=[\"']([\w.\-]+)[\"']", image.data)}),
            "static_surface_is_lower_bound": bool(dynamic), "dynamic_lookup_imports": dynamic,
            "dynamic_name_candidates": {view: names_in(data, policy, exports, records) for view, _, data in views},
            **extra}
    reach, queue = set(), [canonical(policy.raw["root_image"])]
    while queue:
        name = queue.pop()
        if name not in reach:
            reach.add(name)
            queue += [canonical(e["module"]) for e in edges
                      if canonical(e["image"]) == name and canonical(e["module"]) in map(canonical, images)]
    for name in images:
        report[name]["in_static_closure"] = canonical(name) in reach
    return edges, report


def label(policy, edge):
    """Readable name. Winsock ordinal names are annotations and never affect the decision."""
    if edge["kind"] != "ordinal":
        return edge["symbol"]
    if edge["names"]:
        return "|".join(edge["names"])
    note = policy.raw["ordinal_annotations"].get(canonical(edge["module"]) or "", {}).get(str(edge["symbol"]))
    return f"{note}?" if note else ""


def summarize(edges):
    blocked = [e for e in edges if e["disposition"] in (DENY, REFUSE)]
    by = Counter((e["image"], e["view"], e["disposition"], e["class"]) for e in edges)
    return {
        "verdict": "BLOCKED" if blocked else "IDENTITIES_MAPPED", "launch_clearance": False, "host_calls_granted": 0,
        "edges": len(edges), "dispositions": dict(sorted(Counter(e["disposition"] for e in edges).items())),
        "ordinal_edges": sum(e["kind"] == "ordinal" for e in edges),
        "delay_edges": sum(e["table"] == "delay" for e in edges),
        "forwarded_edges": sum(bool(e["forwarders"]) for e in edges),
        "host_edges_with_unexamined_forwarding": sum(e["host_forwarding"] == "UNEXAMINED" for e in edges),
        "by_image": [dict(zip(("image", "view", "disposition", "class", "count"), (*key, n)))
                     for key, n in sorted(by.items())]}


def write_inventory(policy, edges, report, out):
    out.mkdir(parents=True, exist_ok=True)
    summary = summarize(edges)
    (out / "inventory.json").write_text(
        json.dumps({"schema": 1, "summary": summary, "images": report}, indent=1) + "\n", encoding="utf-8", newline="\n")
    head = "image view table iat_va module kind selector name provider disposition class forwarders target_rva".split()
    rows = ["\t".join(head)]
    for e in edges:
        selector = f"#{e['symbol']}" if e["kind"] == "ordinal" else e["symbol"]
        rva = "" if e["target_rva"] is None else f"{e['target_rva']:#x}"
        rows.append("\t".join([e["image"], e["view"], e["table"], f"{e['iat_va']:#010x}", e["module"], e["kind"],
                               selector, label(policy, e), e["provider"], e["disposition"], e["class"],
                               ">".join(e["forwarders"]), rva]))
    (out / "sites.tsv").write_text("\n".join(rows) + "\n", encoding="utf-8", newline="\n")
    return summary


def query(policy, edges, importer, module, symbol):
    """A request is only as good as a pinned static edge that carries it."""
    want = canonical(module)
    hits = [e for e in edges if canonical(e["image"]) == canonical(importer) and want is not None
            and canonical(e["module"]) == want and e["symbol"] == symbol and e["kind"] != "module"]
    if hits:
        worst = min(hits, key=lambda e: (DENY, REFUSE, MAPPED, INTERNAL).index(e["disposition"]))
        return {"disposition": worst["disposition"], "class": worst["class"], "host_call_granted": False,
                "sites": [f"{e['view']}:{e['iat_va']:#010x}" for e in hits]}
    verdict = policy.classify(module, symbol, {})
    if verdict["disposition"] == DENY:
        return {"disposition": DENY, "class": verdict["class"], "host_call_granted": False, "sites": []}
    return {"disposition": REFUSE, "class": "no_pinned_static_edge", "host_call_granted": False, "sites": []}


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--policy", type=Path, default=Path(__file__).resolve().parent / "policy.json")
    sub = parser.add_subparsers(dest="command", required=True)
    inv = sub.add_parser("inventory")
    inv.add_argument("--repo", type=Path, required=True)
    inv.add_argument("--out", type=Path, required=True)
    ask = sub.add_parser("query")
    ask.add_argument("--repo", type=Path, required=True)
    ask.add_argument("--importer", required=True)
    ask.add_argument("--module", required=True)
    pick = ask.add_mutually_exclusive_group(required=True)
    pick.add_argument("--symbol")
    pick.add_argument("--ordinal", type=int)
    args = parser.parse_args(argv)
    try:
        policy = Policy(json.loads(args.policy.read_text(encoding="utf-8")))
        edges, report = survey(args.repo, policy)
        if args.command == "inventory":
            result = write_inventory(policy, edges, report, args.out)
            blocked = result["verdict"] == "BLOCKED"
        else:
            symbol = args.symbol if args.ordinal is None else args.ordinal
            result = query(policy, edges, args.importer, args.module, symbol)
            blocked = result["disposition"] in (DENY, REFUSE)
    except (InputError, PEError, OSError, KeyError, ValueError) as error:
        print(json.dumps({"verdict": "INVALID", "error": f"{type(error).__name__}: {error}"}))
        return 2
    print(json.dumps(result, indent=1))
    return int(blocked)


if __name__ == "__main__":
    sys.exit(main())
