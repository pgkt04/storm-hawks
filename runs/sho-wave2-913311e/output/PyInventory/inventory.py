"""Join the 106 current .pyc files to their source candidates, as inert bytes.

  python -I -B inventory.py build  --repo REPO --output NEW_MANIFEST.json
  python -I -B inventory.py verify --repo REPO --manifest M --manifest-sha256 HEX
  python -I -B inventory.py select --repo REPO --manifest M --manifest-sha256 HEX
         [--module entities/client/Account.pyc]... [--all-rows]

Nothing is imported, compiled or parsed as code. Reads the repository, writes only the
new manifest. Library use: rows = load(path, sha256); data = read_pair(repo, row).
"""
import argparse
import collections
import dataclasses
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys
from types import MappingProxyType

REVISION = "913311e027f30ba27b887cb5a66569b8ffe7329d"
SOURCE_REVISION = "8c50cf4b7f66793f8f9cbabc1172538b0a606980"
ROOT = "Storm Hawks Sky Race/dev/res"
W0 = "runs/sho-wave0-913311e/output"
W1 = "runs/sho-wave1-913311e"
EXPORT = W1 + "/output/SourceSelect/export"
DERIVED = W1 + "/derived/script/CharacterModel.py.txt"
CHARACTER = "entities/client/Bitcasters/CharacterModel.pyc"
SELECTION = W0 + "/source-selection.tsv"
MODULES = W0 + "/PythonO_modules.json"
EXPORTED = EXPORT + "/manifest.json"
LEDGER = W1 + "/output/CharacterDelta/ledger.json"
COMPARISON = W1 + "/derived/script/comparison.json"
REVIEW = W1 + "/output/ReviewEvidence/evidence.json"
PINS = MappingProxyType({
    SELECTION: "fd4bfcdd09bd15237e55456b9eb99adf286f25f7155fcb522d120efd6fdef33e",
    MODULES: "d69b5cad8637da96ae9383ff52f8a2948bfd1a2bb33f57fe6fe250d85eb471cb",
    EXPORTED: "00765d52e724c65ef68db7978eb17edec2fe0284d9f715607132a0a0bd804a2f",
    LEDGER: "e54e715e430b4d49a4af45b31f6360127d2b811f591d425586ab3a0fabb51933",
    COMPARISON: "63715514a2195747ef13c9cffdcd530fe7fbe627a562182140bf29b414cbb176",
    REVIEW: "c248f59a66e470eb28d0bd379b6ad08ca2f609210b1e07f98d3be62e87e3f90c",
})
MAGIC = bytes.fromhex("b3f20d0a")
STATUS = "NOT_TESTED"
HEURISTIC = ("CONSISTENT_WITH_LINES", "CONSISTENT_LINES_DIFFER")
STALE = "SAME_DEFS_CONTENT_DIFFERS"
ROLES = ("archived_candidate", "archived_stale", "derived_correction")
TSV = ["pyc_relative_to_dev_res", "pyc_sha256", "source_revision", "source_blob",
       "source_sha256", "static_comparison", "bytecode_equivalence"]
CLAIM = ("Hash lineage only. static_comparison is a carried-over heuristic. "
         "No row has been compiled; selected does not mean recovered or equivalent.")


class InventoryError(Exception):
    pass


def require(condition, message):
    if not condition:
        raise InventoryError(message)


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def git_blob(data):
    return hashlib.sha1(b"blob %d\0" % len(data) + data).hexdigest()


@dataclasses.dataclass(frozen=True)
class Snapshot:
    """Every input byte string, plus the path-to-blob trees of the two commits."""
    files: dict    # repo-relative path -> bytes
    trees: dict    # commit -> {path below ROOT: blob ID}
    pins: dict


def git(repo, *args):
    env = {k: v for k, v in os.environ.items() if not k.upper().startswith("GIT_")}
    env.update(GIT_NO_LAZY_FETCH="1", GIT_NO_REPLACE_OBJECTS="1", GIT_OPTIONAL_LOCKS="0",
               GIT_TERMINAL_PROMPT="0", GIT_ALLOW_PROTOCOL="")
    done = subprocess.run(["git", "--literal-pathspecs", "-C", str(repo), *args],
                          capture_output=True, env=env, timeout=60)
    require(done.returncode == 0, f"git {args[0]} failed: "
            + done.stderr.decode("utf-8", "replace").strip())
    return done.stdout


def read_file(repo, name):
    """Read a repository file, refusing links and paths whose on-disk case differs."""
    path = repo / name
    real = path.resolve(strict=True)
    require(str(real) == str(repo / Path(name)), f"path is redirected or miscased: {name}")
    return real.read_bytes()


def names_below(repo, root, suffix):
    found = []
    for folder, _, files in os.walk(repo / root):
        found += [(Path(folder) / f).relative_to(repo).as_posix()
                  for f in files if f.lower().endswith(suffix)]
    return found


def capture(repo):
    repo = Path(repo).resolve(strict=True)
    require(git(repo, "rev-parse", "HEAD").decode().strip() == REVISION, "HEAD is not the pin")
    git(repo, "merge-base", "--is-ancestor", SOURCE_REVISION, REVISION)
    trees = {}
    for commit in (REVISION, SOURCE_REVISION):
        tree = trees[commit] = {}
        for entry in git(repo, "ls-tree", "-r", "-z", "--full-tree", commit, "--", ROOT).split(b"\0"):
            if entry:
                meta, name = entry.split(b"\t", 1)
                mode, kind, blob = meta.decode("ascii").split()
                if kind == "blob" and mode in ("100644", "100755"):
                    tree[name.decode("utf-8")[len(ROOT) + 1:]] = blob
    names = [*PINS, DERIVED, *names_below(repo, ROOT, ".pyc")]
    names += [n for n in names_below(repo, EXPORT, "") if n not in PINS and
              n != EXPORT + "/SHA256SUMS"]
    return Snapshot({n: read_file(repo, n) for n in names}, trees, dict(PINS))


def read_selection(data):
    lines = data.decode("utf-8").splitlines()
    require(lines[0].split("\t") == TSV, "unexpected selection columns")
    rows = {}
    for line in lines[1:]:
        cells = line.split("\t")
        require(len(cells) == len(TSV), "selection row has the wrong field count")
        row = dict(zip(TSV, cells))
        name = row[TSV[0]]
        require(name.casefold() not in {n.casefold() for n in rows}, f"duplicate module: {name}")
        rows[name] = row
    return rows


def replay_edits(source, ledger):
    """Apply the ledger's byte edits. This reproduces the correction, it does not judge it."""
    result, limit = bytearray(source), len(source)
    for edit in sorted(ledger["edits"], key=lambda e: e["byte_start"], reverse=True):
        start, end = edit["byte_start"], edit["byte_end"]
        require(0 <= start <= end <= limit, "ledger edits overlap or leave the file")
        require(source[start:end] == edit["expected"].encode("ascii"), "ledger preimage differs")
        result[start:end] = edit["replacement"].encode("ascii")
        limit = start
    return bytes(result)


def build(snap):
    """Validate every join and return the manifest's exact bytes."""
    files = snap.files
    for name, pin in snap.pins.items():
        require(sha256(files[name]) == pin, f"evidence hash mismatch: {name}")
    selection = read_selection(files[SELECTION])
    observed = {m["pyc"]: m for m in json.loads(files[MODULES])["modules"]}
    exported = {m["pyc"]["path"][len(ROOT) + 1:]: m for m in json.loads(files[EXPORTED])["modules"]}
    ledger, comparison = json.loads(files[LEDGER]), json.loads(files[COMPARISON])
    docstrings = json.loads(files[REVIEW])["script"]["cached_ignored_docstring_counts"]

    current = {n for n in snap.trees[REVISION] if n.lower().endswith(".pyc")}
    worktree = {n[len(ROOT) + 1:] for n in files if n.startswith(ROOT + "/")}
    for label, names in (("worktree", worktree), ("selection", set(selection)),
                         ("module inventory", set(observed)), ("source export", set(exported))):
        require(names == current, f"{label} module set differs from the pinned tree: "
                f"missing {sorted(current - names)}, extra {sorted(names - current)}")
    require(len(current) == 106, f"expected 106 modules, got {len(current)}")
    require(set(docstrings) <= current, "docstring evidence names an unknown module")
    candidates = {n[len(EXPORT) + 1:] for n in files if n.startswith(EXPORT + "/") and n != EXPORTED}
    require(candidates == {m["export"] for m in exported.values()},
            "candidate file set differs from the source export")

    rows = []
    for name in sorted(current):
        chosen, seen, export = selection[name], observed[name], exported[name]
        compiled, source = files[f"{ROOT}/{name}"], files[f"{EXPORT}/{export['export']}"]
        require(sha256(compiled) == chosen["pyc_sha256"] == seen["sha256"] == export["pyc"]["sha256"],
                f"pyc SHA-256 disagrees: {name}")
        require(git_blob(compiled) == snap.trees[REVISION][name] == seen["git_blob"]
                == export["pyc"]["git_blob"], f"pyc blob disagrees: {name}")
        require(compiled[:4] == MAGIC, f"not Python 2.5 magic 62131: {name}")
        revision = export["source"]["revision"]
        require(revision in snap.trees and revision.startswith(chosen["source_revision"]),
                f"source revision disagrees: {name}")
        require(sha256(source) == chosen["source_sha256"] == export["source"]["sha256"],
                f"source SHA-256 disagrees: {name}")
        require(git_blob(source) == snap.trees[revision].get(name[:-1]) == chosen["source_blob"]
                == export["source"]["git_blob"], f"source blob disagrees: {name}")
        require(chosen["bytecode_equivalence"] == export["bytecode_equivalence"] == STATUS,
                f"unsupported compiler status: {name}")
        verdict = chosen["static_comparison"]
        require(verdict == export["static_comparison"], f"heuristic verdict disagrees: {name}")
        stale = name == CHARACTER
        require(verdict == STALE if stale else verdict in HEURISTIC,
                f"unexpected heuristic verdict: {name}")
        flags = ["STALE_DO_NOT_COMPILE"] if stale else []
        if docstrings.get(name):
            flags.append("DOCSTRING_WHITESPACE_DIFFERS")
        archive = {"step": "git_blob", "path": f"{ROOT}/{name[:-1]}", "revision": revision,
                   "git_blob": git_blob(source), "sha256": sha256(source)}
        row = {
            "module": name,
            "role": "archived_stale" if stale else "archived_candidate",
            "selected": not stale,
            "flags": flags,
            "compiler_status": STATUS,
            "static_comparison": verdict,
            "ignored_docstring_differences": docstrings.get(name, 0),
            "pyc": {"path": f"{ROOT}/{name}", "revision": REVISION, "git_blob": git_blob(compiled),
                    "sha256": sha256(compiled), "size": len(compiled), "magic": MAGIC.hex(),
                    "header_mtime": int.from_bytes(compiled[4:8], "little"),
                    "recorded_co_filename": seen["co_filename"]},
            "candidate": {"path": f"{EXPORT}/{export['export']}", "sha256": sha256(source),
                          "size": len(source)},
            "lineage": [archive],
        }
        rows.append(row)
        if stale:
            for key, data, blob in (("source", source, archive["git_blob"]),
                                    ("new", compiled, row["pyc"]["git_blob"])):
                require((ledger["inputs"][key]["sha256"], ledger["inputs"][key]["blob"])
                        == (sha256(data), blob), f"ledger {key} identity disagrees")
            derived = files[DERIVED]
            require(replay_edits(source, ledger) == derived,
                    "corrected CharacterModel is not the ledger applied to the archive")
            require((comparison["source_sha256"], comparison["target_sha256"],
                     comparison["derived_sha256"], comparison["bytecode_equivalence"])
                    == (sha256(source), sha256(compiled), sha256(derived), STATUS),
                    "CharacterModel comparison describes other inputs or a compiled result")
            require(comparison["derived"]["verdict"] in HEURISTIC, "correction has no heuristic match")
            rows.append({**row, "role": "derived_correction", "selected": True,
                         "flags": ["DERIVED_NOT_ARCHIVED"],
                         "static_comparison": comparison["derived"]["verdict"],
                         "candidate": {"path": DERIVED, "sha256": sha256(derived), "size": len(derived)},
                         "lineage": [archive, {
                             "step": "byte_edits", "ledger": LEDGER, "ledger_sha256": snap.pins[LEDGER],
                             "edits": len(ledger["edits"]), "input_sha256": sha256(source),
                             "output_sha256": sha256(derived)}]})
    document = {"schema": "sho-py-inventory-1", "revision": REVISION, "claim": CLAIM,
                "counts": count(rows), "evidence": dict(snap.pins), "rows": rows}
    check(document)
    return (json.dumps(document, indent=1, sort_keys=True) + "\n").encode("ascii")


def count(rows):
    return {"rows": len(rows), "modules": len({r["module"] for r in rows}),
            "selected": sum(r["selected"] for r in rows),
            "roles": dict(collections.Counter(r["role"] for r in rows)),
            "compiler_status": dict(collections.Counter(r["compiler_status"] for r in rows))}


def check(document):
    """Rules that hold for any manifest, including one re-pinned by its consumer."""
    require(document["schema"] == "sho-py-inventory-1" and document["revision"] == REVISION,
            "unsupported manifest")
    rows = document["rows"]
    require(document["counts"] == count(rows), "manifest counts disagree with its rows")
    require((len(rows), document["counts"]["modules"]) == (107, 106), "manifest is not 107 rows, 106 modules")
    selected = collections.Counter(r["module"] for r in rows if r["selected"])
    require(len(selected) == 106 and set(selected.values()) == {1}, "need exactly one selected row per module")
    for row in rows:
        name, lineage = row["module"], row["lineage"]
        require(row["compiler_status"] == STATUS, f"compiler status is not {STATUS}: {name}")
        require(row["role"] in ROLES and row["selected"] == (row["role"] != "archived_stale"),
                f"role and selection disagree: {name}")
        require((row["role"] == "archived_candidate") == (name != CHARACTER), f"wrong role: {name}")
        derived = row["role"] == "derived_correction"
        require(("DERIVED_NOT_ARCHIVED" in row["flags"]) == derived, f"derivation flag is wrong: {name}")
        require([s["step"] for s in lineage] == ["git_blob"] + ["byte_edits"] * derived,
                f"lineage steps are wrong: {name}")
        end = lineage[0]["sha256"]
        if derived:
            require(lineage[1]["input_sha256"] == end, f"lineage is broken: {name}")
            end = lineage[1]["output_sha256"]
        require(row["candidate"]["sha256"] == end, f"candidate is not the end of its lineage: {name}")


def freeze(value):
    if isinstance(value, dict):
        return MappingProxyType({k: freeze(v) for k, v in value.items()})
    return tuple(map(freeze, value)) if isinstance(value, list) else value


def load(path, digest):
    """Return the manifest's rows as nested read-only values."""
    require(re.fullmatch(r"[0-9a-f]{64}", digest), "manifest SHA-256 must be 64 lowercase hex digits")
    data = Path(path).read_bytes()
    require(sha256(data) == digest, "manifest hash mismatch")
    document = json.loads(data)
    check(document)
    return freeze(document["rows"])


def read_pair(repo, row):
    """Return (pyc bytes, candidate bytes), rehashed at the time of use."""
    repo, pair = Path(repo).resolve(strict=True), []
    for key in ("pyc", "candidate"):
        data = read_file(repo, row[key]["path"])
        require(sha256(data) == row[key]["sha256"], f"{key} changed since the manifest: {row['module']}")
        pair.append(data)
    return tuple(pair)


def select(rows, modules=(), all_rows=False):
    unknown = set(modules) - {r["module"] for r in rows}
    require(not unknown, f"unknown module: {sorted(unknown)}")
    return [r for r in rows if (all_rows or r["selected"]) and (not modules or r["module"] in modules)]


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("action", choices=("build", "verify", "select"))
    parser.add_argument("--repo", type=Path, required=True)
    parser.add_argument("--output", type=Path)
    parser.add_argument("--manifest", type=Path)
    parser.add_argument("--manifest-sha256")
    parser.add_argument("--module", action="append", default=[])
    parser.add_argument("--all-rows", action="store_true")
    args = parser.parse_args()
    if args.action == "build":
        if not args.output:
            parser.error("build needs --output")
    elif not (args.manifest and args.manifest_sha256):
        parser.error(f"{args.action} needs --manifest and --manifest-sha256")
    try:
        if args.action == "build":
            target = args.output.resolve()
            require(args.repo.resolve() not in target.parents, "output must be outside the repository")
            data = build(capture(args.repo))
            with target.open("xb") as handle:
                handle.write(data)
            target.chmod(0o444)
            result = {"manifest_sha256": sha256(data), "counts": json.loads(data)["counts"]}
        else:
            rows = load(args.manifest, args.manifest_sha256)
            if args.action == "verify":
                data = build(capture(args.repo))
                require(sha256(data) == args.manifest_sha256, "manifest does not match a fresh build")
                result = {"verified": True, "manifest_sha256": args.manifest_sha256}
            else:
                picked = select(rows, args.module, args.all_rows)
                for row in picked:
                    read_pair(args.repo, row)
                result = {"compiler_status": STATUS, "rows": picked}
    except (InventoryError, OSError, ValueError, KeyError, subprocess.TimeoutExpired) as error:
        print(f"error: {type(error).__name__}: {error}", file=sys.stderr)
        return 2
    print(json.dumps(result, indent=1, sort_keys=True, default=dict))
    return 0


if __name__ == "__main__":
    sys.exit(main())
