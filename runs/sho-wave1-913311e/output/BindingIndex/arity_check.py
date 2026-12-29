"""Compare recovered native argument counts with literal call arity in the selected Python 2 sources.

Parses only (lib2to3, so Python <= 3.12); never imports or evaluates game text.
Usage: python -I -B arity_check.py --repo REPO --selection source-selection.tsv
       --bindings bindings_ext.json --out arity_check.json
"""
import argparse
import collections
import csv
import hashlib
import json
import os
import pathlib
import subprocess
import warnings

warnings.simplefilter("ignore")
from lib2to3 import pygram, pytree  # noqa: E402
from lib2to3.pgen2 import driver  # noqa: E402

MODULES = {"BigWorld", "GUI", "Math", "Pixie", "ResMgr"}


def format_range(text):
    low, count, depth = None, 0, 0
    for ch in text.split(":")[0].split(";")[0]:
        if ch == "(":
            count += depth == 0
            depth += 1
        elif ch == ")":
            depth -= 1
        elif ch == "|":
            low = count
        elif ch.isalpha() and depth == 0:
            count += 1
    return (count if low is None else low), count


def native_range(row):
    s = row.get("signature") or {}
    if s.get("source") == "arg_error_call":
        return s["min"], s["max"], "types"
    if len(row.get("parse_formats") or []) == 1:
        return (*format_range(row["parse_formats"][0]), "format")
    if "no arguments" in s.get("text", "").lower():
        return 0, 0, "message"
    return None


def arity(trailer, syms):
    inner = trailer.children[1:-1]
    if not inner:
        return 0
    parts = [p for p in (inner[0].children if inner[0].type == syms.arglist else inner) if str(p).strip() != ","]
    return None if any(str(p).strip().startswith("*") for p in parts) else len(parts)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    for name in ("repo", "selection", "bindings", "out"):
        ap.add_argument("--" + name, required=True, type=pathlib.Path)
    a = ap.parse_args()
    syms = pygram.python_symbols
    parser = driver.Driver(pygram.python_grammar, convert=pytree.convert)
    bindings = {(b["module"], b["member"]): b for b in json.loads(a.bindings.read_text())["bindings"]}
    env = dict(os.environ, GIT_NO_LAZY_FETCH="1")
    calls, starred, files = collections.defaultdict(list), 0, 0
    with a.selection.open(newline="") as f:
        for r in csv.DictReader(f, delimiter="\t"):
            blob = subprocess.run(["git", "-C", str(a.repo), "cat-file", "blob", r["source_blob"]],
                                  capture_output=True, check=True, env=env).stdout
            if hashlib.sha256(blob).hexdigest() != r["source_sha256"]:
                raise SystemExit("source hash mismatch: " + r["pyc_relative_to_dev_res"])
            files += 1
            for node in parser.parse_string(blob.decode("latin-1").replace("\r\n", "\n") + "\n").pre_order():
                c = node.children
                if node.type != syms.power or len(c) < 3 or str(c[0]).strip() not in MODULES:
                    continue
                if str(c[1].children[0]) != "." or c[2].type != syms.trailer or str(c[2].children[0]) != "(":
                    continue
                count = arity(c[2], syms)
                if count is None:
                    starred += 1
                    continue
                calls[str(c[0]).strip(), str(c[1].children[1])].append(
                    (count, r["pyc_relative_to_dev_res"], node.get_lineno()))
    rows, bad = [], []
    for key, sites in sorted(calls.items()):
        native = native_range(bindings[key]) if key in bindings else None
        rows.append(dict(member=".".join(key), native=native, counts=sorted(collections.Counter(s[0] for s in sites).items())))
        if native:
            bad += [dict(member=".".join(key), native=native, site=s) for s in sites if not native[0] <= s[0] <= native[1]]
    compared = [r for r in rows if r["native"]]
    result = dict(files=files, compared_members=len(compared), starred_calls_excluded=starred,
                  compared_calls=sum(n for r in compared for _, n in r["counts"]), mismatches=bad, members=rows)
    with a.out.open("w", newline="\n") as f:
        json.dump(result, f, indent=1)
        f.write("\n")
    print({k: v for k, v in result.items() if k != "members"})


if __name__ == "__main__":
    main()
