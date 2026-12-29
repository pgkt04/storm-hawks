"""Static direct-edge surface before WinMain. Reads W5 sites.tsv + TableReview slots.tsv. No guest code runs."""
import argparse, bisect, collections, csv, hashlib, json, re, sys

SITES_SHA = "8d2b4eac64d5c39018acab053120ce5ec38c52b862f3644f55f682311d986b98"
ENTRY, CRT_MAIN, WINMAIN = 0x694FAA, 0x694CE9, 0x4014B0
STRING_IMPORT = re.compile(
    r"!(_?str\w+|_?mbs\w+|_?wcs\w+|_?is[a-z]+|_ismbb\w+|_?tolower|_?toupper|atoi|atol|atof|"
    r"mem(chr|cmp|cpy|move|set)(_s)?|_?v?sn?printf(_s)?|sscanf|getenv|_putenv|setlocale|localeconv|"
    r"__getmainargs|_acmdln|_configthreadlocale)$")
# The two import thunks proven by W6 ImportStubs. Their JMP rows carry no import label.
THUNKS = {0x695020: "MSVCR80.dll!memset", 0x695030: "MSVCR80.dll!memcpy"}
STRING_OP = re.compile(r"(CMPS|SCAS|MOVS|STOS|LODS)[BWD](\.|$)")


def load_sites(path):
    raw = open(path, "rb").read()
    if hashlib.sha256(raw).hexdigest() != SITES_SHA:
        raise SystemExit("sites.tsv is not the pinned W5 file")
    return list(csv.DictReader(raw.decode("ascii").splitlines(), delimiter="\t"))


def closure(by_owner, owner_at, roots, barrier):
    """Direct calls/jumps only. Returns {owner: (parent owner, site)}."""
    seen = {}
    queue = collections.deque()
    for root in roots:
        if root not in seen:
            seen[root] = None
            queue.append(root)
    unowned = set()
    while queue:
        owner = queue.popleft()
        for row in by_owner.get(owner, ()):
            if not row["target"]:
                continue
            target = int(row["target"], 16)
            if target == barrier:
                continue
            callee = owner_at(target)
            if callee is None:
                unowned.add((row["va"], target))
            elif callee not in seen:
                seen[callee] = (owner, row["va"])
                queue.append(callee)
    return seen, unowned


def main():
    p = argparse.ArgumentParser()
    p.add_argument("sites"); p.add_argument("slots"); p.add_argument("--tsv")
    a = p.parse_args()
    rows = load_sites(a.sites)
    by_owner = collections.defaultdict(list)
    starts = {}
    for r in rows:
        if r["owner"]:
            owner = int(r["owner"], 16)
            by_owner[owner].append(r)
            starts[int(r["va"], 16)] = owner
    owner_at = starts.get
    slots = list(csv.DictReader(open(a.slots, encoding="ascii"), delimiter="\t"))
    phase = {"boot": [ENTRY, CRT_MAIN]}
    for r in slots:
        target = int(r["target_va"], 16)
        if target:
            phase.setdefault(r["phase"], []).append(target)
    out, summary = [], {}
    for name, roots in phase.items():
        seen, unowned = closure(by_owner, owner_at, roots, WINMAIN)
        imports, ops, indirect = collections.Counter(), collections.Counter(), 0
        for owner in seen:
            for r in by_owner[owner]:
                m = re.fullmatch(r"(?:import|import-value):(.+)", r["reason"])
                target = int(r["target"], 16) if r["target"] else None
                imported = m[1] if m else THUNKS.get(target)
                hit = (imported and STRING_IMPORT.search(imported)) or STRING_OP.match(r["mnemonic"])
                if r["reason"] == "not-near-direct-call":
                    indirect += 1
                if hit:
                    (imports if imported else ops)[imported or r["mnemonic"]] += 1
                    root, path = owner, []
                    while seen[root]:
                        path.append(seen[root][1]); root = seen[root][0]
                    out.append([name, r["va"], hex(owner), r["mnemonic"], r["kind"], imported or "-",
                                len(path), hex(root), path[-1] if path else "-"])
        summary[name] = dict(roots=len(roots), owners=len(seen), string_imports=dict(sorted(imports.items())),
                             string_ops=dict(sorted(ops.items())), unresolved_indirect=indirect,
                             unowned_edges=[[v, hex(t)] for v, t in sorted(unowned)])
    if a.tsv:
        with open(a.tsv, "w", encoding="ascii", newline="\n") as f:
            f.write("phase\tsite\towner\tmnemonic\tkind\timport\tdepth\troot\troot_call\n")
            for r in out:
                f.write("\t".join(map(str, r)) + "\n")
    json.dump(summary, sys.stdout, indent=1); print()


if __name__ == "__main__":
    main()
