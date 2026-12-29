#!/usr/bin/env python3
"""Export selected script sources from local Git objects as inert .py.txt files.

Only bytes are copied and hashed. Nothing is imported, compiled, parsed as code or
edited. The game tree and the repository are never written to.

  python -I -B export_sources.py export --repo REPO --revision FULL_SHA \
      --root "path/in/repo" --selection TSV --selection-sha256 HEX \
      --expect-consistent N --expect-unverified N --output NEW_DIR
  python -I -B export_sources.py verify ...same arguments... --output EXISTING_DIR
"""
import argparse
import collections
import csv
import hashlib
import io
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

COLUMNS = ["pyc_relative_to_dev_res", "pyc_sha256", "source_revision", "source_blob",
           "source_sha256", "static_comparison", "bytecode_equivalence"]
FOLDERS = {"CONSISTENT_WITH_LINES": "candidates",
           "CONSISTENT_LINES_DIFFER": "candidates",
           "SAME_DEFS_CONTENT_DIFFERS": "unverified"}
# Portable path components: also excludes "..", hidden names, drive letters and ADS.
PATH = re.compile(r"(?:[A-Za-z0-9_][A-Za-z0-9_-]*/)*[A-Za-z0-9_][A-Za-z0-9_-]*\.pyc")
RESERVED = re.compile(r"(?:con|prn|aux|nul|com[0-9]|lpt[0-9])", re.I)
HEX = {n: re.compile(r"[0-9a-f]{%d}" % n) for n in (40, 64)}


class ExportError(Exception):
    pass


def require(condition, message):
    if not condition:
        raise ExportError(message)


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def git(repo, *args, stdin=None):
    env = {k: v for k, v in os.environ.items() if not k.upper().startswith("GIT_")}
    env.update(GIT_NO_LAZY_FETCH="1", GIT_NO_REPLACE_OBJECTS="1", GIT_OPTIONAL_LOCKS="0",
               GIT_TERMINAL_PROMPT="0", GIT_ALLOW_PROTOCOL="")
    done = subprocess.run(["git", "--literal-pathspecs", "-C", str(repo), *args],
                          input=stdin, capture_output=True, env=env, timeout=60)
    require(done.returncode == 0,
            f"git {args[0]} failed: {done.stderr.decode('utf-8', 'replace').strip()}")
    return done.stdout


def read_tree(repo, commit, root):
    """Regular files below root at commit, as {relative path: blob id}."""
    files = {}
    for entry in git(repo, "ls-tree", "-r", "-z", "--full-tree", commit, "--", root).split(b"\0"):
        if entry:
            meta, name = entry.split(b"\t", 1)
            mode, kind, blob = meta.decode("ascii").split()
            if kind == "blob" and mode in ("100644", "100755"):
                files[name.decode("utf-8")[len(root) + 1:]] = blob
    return files


def read_blobs(repo, ids):
    """Raw blobs, without checkout filters or newline conversion. IDs are recomputed."""
    ids = sorted(set(ids))
    stream = io.BytesIO(git(repo, "cat-file", "--batch",
                            stdin="".join(i + "\n" for i in ids).encode("ascii")))
    blobs = {}
    for wanted in ids:
        header = stream.readline().decode("ascii").split()
        require(len(header) == 3 and header[:2] == [wanted, "blob"], f"blob unavailable: {wanted}")
        data = stream.read(int(header[2]))
        require(stream.read(1) == b"\n", f"bad batch framing: {wanted}")
        actual = hashlib.sha1(b"blob %d\0" % len(data) + data).hexdigest()
        require(actual == wanted, f"blob ID mismatch: {wanted}")
        blobs[wanted] = data
    require(not stream.read(1), "extra git batch output")
    return blobs


def read_selection(data):
    reader = csv.DictReader(io.StringIO(data.decode("utf-8"), newline=""), delimiter="\t",
                            quoting=csv.QUOTE_NONE)
    require(reader.fieldnames == COLUMNS, "unexpected selection columns")
    rows = list(reader)
    seen = set()
    for number, row in enumerate(rows, 2):
        require(None not in row and None not in row.values(), f"line {number}: wrong field count")
        path = row["pyc_relative_to_dev_res"]
        require(PATH.fullmatch(path), f"line {number}: unsafe path {path!r}")
        require(not any(RESERVED.fullmatch(p.split(".")[0]) for p in path.split("/")),
                f"line {number}: reserved Windows name {path!r}")
        require(path.casefold() not in seen, f"line {number}: duplicate path {path!r}")
        seen.add(path.casefold())
        for column, size in (("pyc_sha256", 64), ("source_sha256", 64), ("source_blob", 40)):
            require(HEX[size].fullmatch(row[column]), f"line {number}: bad {column}")
        require(re.fullmatch(r"[0-9a-f]{7,40}", row["source_revision"]),
                f"line {number}: bad source_revision")
        require(row["static_comparison"] in FOLDERS, f"line {number}: unknown static_comparison")
        # Any other value would need its own evidence format, so do not relabel it.
        require(row["bytecode_equivalence"] == "NOT_TESTED",
                f"line {number}: unsupported bytecode_equivalence")
    return sorted(rows, key=lambda row: row["pyc_relative_to_dev_res"])


def json_bytes(value):
    return (json.dumps(value, indent=2, sort_keys=True, ensure_ascii=True) + "\n").encode("ascii")


def build(args):
    """Validate every input and return {output path: exact bytes}."""
    require(HEX[40].fullmatch(args.revision), "--revision must be a full lowercase commit ID")
    root = args.root.strip("/")
    selection = args.selection.read_bytes()
    require(sha256(selection) == args.selection_sha256, "selection file hash mismatch")
    rows = read_selection(selection)

    def commit_id(name):
        return git(args.repo, "rev-parse", "--verify", "--end-of-options",
                   name + "^{commit}").decode("ascii").strip()

    require(commit_id(args.revision) == args.revision, "pinned revision mismatch")
    current = read_tree(args.repo, args.revision, root)
    listed = {row["pyc_relative_to_dev_res"] for row in rows}
    present = {path for path in current if path.lower().endswith(".pyc")}
    require(listed == present, f"module set mismatch: missing from selection "
            f"{sorted(present - listed)}, not in revision {sorted(listed - present)}")

    commits, trees = {}, {}
    for short in sorted({row["source_revision"] for row in rows}):
        full = commit_id(short)
        require(full.startswith(short), f"source revision mismatch: {short}")
        git(args.repo, "merge-base", "--is-ancestor", full, args.revision)
        commits[short] = full
        trees[short] = read_tree(args.repo, full, root)

    blobs = read_blobs(args.repo, [row["source_blob"] for row in rows]
                       + [current[path] for path in listed])
    output, modules, counts = {}, [], collections.Counter()
    for row in rows:
        pyc = row["pyc_relative_to_dev_res"]
        source = pyc[:-1]
        blob = row["source_blob"]
        require(trees[row["source_revision"]].get(source) == blob,
                f"source blob is not at its recorded path and revision: {source}")
        data = blobs[blob]
        require(sha256(data) == row["source_sha256"], f"source SHA-256 mismatch: {source}")
        compiled = blobs[current[pyc]]
        require(sha256(compiled) == row["pyc_sha256"], f"pyc SHA-256 mismatch: {pyc}")
        folder = FOLDERS[row["static_comparison"]]
        name = f"{folder}/{source}.txt"
        output[name] = data
        counts[folder] += 1
        modules.append({
            "export": name,
            "classification": "consistent_candidate" if folder == "candidates" else "unverified",
            "static_comparison": row["static_comparison"],
            "bytecode_equivalence": row["bytecode_equivalence"],
            "source": {"path": f"{root}/{source}", "revision": commits[row["source_revision"]],
                       "git_blob": blob, "sha256": row["source_sha256"], "size": len(data),
                       "decompiler_header": data.startswith(b"# uncompyle6 version "),
                       "sibling_blob_at_pinned_revision": current.get(source)},
            "pyc": {"path": f"{root}/{pyc}", "revision": args.revision,
                    "git_blob": current[pyc], "sha256": row["pyc_sha256"], "size": len(compiled)},
        })
    require(counts["candidates"] == args.expect_consistent,
            f"expected {args.expect_consistent} consistent candidates, got {counts['candidates']}")
    require(counts["unverified"] == args.expect_unverified,
            f"expected {args.expect_unverified} unverified, got {counts['unverified']}")
    output["manifest.json"] = json_bytes({
        "schema": 1,
        "pinned_revision": args.revision,
        "root": root,
        "selection_sha256": args.selection_sha256,
        "counts": {"modules": len(rows), "consistent_candidates": counts["candidates"],
                   "unverified": counts["unverified"]},
        "claim": "Exact archived bytes. static_comparison is carried over from the selection "
                 "file and was not recomputed. Bytecode equivalence was not tested.",
        "modules": modules,
    })
    output["SHA256SUMS"] = "".join(
        f"{sha256(output[name])}  {name}\n" for name in sorted(output)).encode("ascii")
    return output


def export(files, target):
    require(not os.path.lexists(target), "output already exists; choose a new directory")
    target.parent.mkdir(parents=True, exist_ok=True)
    staging = Path(tempfile.mkdtemp(prefix=".export-", dir=target.parent))
    try:
        for name, data in files.items():
            path = staging / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(data)
        staging.rename(target)
    except BaseException:
        shutil.rmtree(staging, ignore_errors=True)
        raise


def verify(files, target):
    require(target.is_dir() and not target.is_symlink(), "output is not a directory")
    found = set()
    for path in target.rglob("*"):
        name = path.relative_to(target).as_posix()
        require(not path.is_symlink(), f"unexpected symlink: {name}")
        if not path.is_dir():
            found.add(name)
    require(found == set(files), f"file set differs: missing {sorted(set(files) - found)}, "
            f"extra {sorted(found - set(files))}")
    for name, data in files.items():
        require((target / name).read_bytes() == data, f"content differs: {name}")


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("action", choices=("export", "verify"))
    parser.add_argument("--repo", type=Path, required=True)
    parser.add_argument("--revision", required=True)
    parser.add_argument("--root", required=True)
    parser.add_argument("--selection", type=Path, required=True)
    parser.add_argument("--selection-sha256", required=True)
    parser.add_argument("--expect-consistent", type=int, required=True)
    parser.add_argument("--expect-unverified", type=int, required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    try:
        repo, target = args.repo.resolve(), args.output.resolve()
        require(target != repo and repo not in target.parents, "output must be outside the repository")
        files = build(args)
        (export if args.action == "export" else verify)(files, args.output)
    except (ExportError, OSError, UnicodeError, csv.Error, subprocess.TimeoutExpired) as error:
        print(f"error: {error}", file=sys.stderr)
        return 1
    print(json.dumps({"action": args.action, "files": len(files),
                      "manifest_sha256": sha256(files["manifest.json"])}))
    return 0


if __name__ == "__main__":
    sys.exit(main())
