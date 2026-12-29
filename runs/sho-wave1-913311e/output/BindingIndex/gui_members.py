"""Attribute/method maps for GUI and remaining module-exposed types, using EngineTypes' map decoder.

The peer decoder (type_index.py) is loaded by explicit path and its SHA-256 recorded. Each row is then
re-read from raw image bytes here before it is written. Static only.
Usage: python -I -B gui_members.py --repo REPO --decoder type_index.py --bindings bindings_ext.json --out OUTDIR
"""
import argparse
import collections
import csv
import hashlib
import importlib.util
import json
import pathlib
import re
import struct

EXTRA = {"FootTrigger", "LatencyInfo", "ServerDiscovery", "MouseCursor", "GUIShader"}


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    for name in ("repo", "decoder", "bindings", "out"):
        ap.add_argument("--" + name, required=True, type=pathlib.Path)
    a = ap.parse_args()
    spec = importlib.util.spec_from_file_location("type_index", a.decoder)
    decoder = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(decoder)
    bindings = json.loads(a.bindings.read_text())["bindings"]
    exposed = {b["type"]["tp_name"]: b["module"] + "." + b["member"] for b in bindings if b["kind"] == "type"}
    names = {n for n, m in exposed.items() if m.startswith("GUI.")} | EXTRA
    decoder.FOCUS = re.compile("|".join(map(re.escape, sorted(names))))
    an = decoder.Analysis(a.repo)
    missing = names - set(an.focus)
    if missing:
        raise SystemExit("types not in census: %s" % sorted(missing))
    dispatch, maps = an.dispatch()
    rows, excluded, issues = an.methods(dispatch, maps)
    img = an.img

    def u32(va):
        return struct.unpack_from("<I", img.x, img.ofs(va))[0]

    for r in rows:
        key, call = int(r["key_push_va"], 16), int(r["insert_call_va"], 16)
        at = img.ofs(call)
        good = (img.x[img.ofs(key)] == 0x68 and u32(key + 1) == int(r["name_va"], 16)
                and img.string(int(r["name_va"], 16)) == r["name"] and img.x[at] == 0xE8
                and call + 5 + struct.unpack_from("<i", img.x, at + 1)[0] == int(r["insert_target_va"], 16))
        if r["methoddef_va"]:
            d = int(r["methoddef_va"], 16)
            good = good and (img.string(u32(d)), u32(d + 4)) == (r["native_name"], int(r["method_va"], 16))
        if not good:
            raise SystemExit("raw recheck failed: %s.%s" % (r["map_anchor"], r["name"]))
    a.out.mkdir(parents=True, exist_ok=True)
    fields = ("type script_name name kind getter_va setter_va setter_evidence method_va map_va key_push_va insert_call_va").split()
    with (a.out / "gui_members.tsv").open("w", newline="\n") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(fields)
        for r in rows:
            kind = {"attribute_registry": "attribute", "method_registry": "method"}.get(r["registry_class"], "meta_or_unlabelled")
            w.writerow([r["map_anchor"] or "/".join(sorted(maps[int(r["map_va"], 16)])), exposed.get(r["map_anchor"], ""), r["name"], kind]
                       + [r[k] for k in fields[4:]])
    routed = {r["type"] for r in dispatch if r["map_va"]}
    summary = dict(decoder_sha256=hashlib.sha256(a.decoder.read_bytes()).hexdigest(), types=sorted(names), maps=len(maps), rows=len(rows),
                   kinds=dict(sorted(collections.Counter(r["registry_class"] for r in rows).items())),
                   types_without_map=sorted(names - routed), partial=[list(i) for i in issues], excluded=excluded)
    with (a.out / "gui_members_summary.json").open("w", newline="\n") as f:
        json.dump(summary, f, indent=1)
        f.write("\n")
    print(json.dumps(summary))


if __name__ == "__main__":
    main()
