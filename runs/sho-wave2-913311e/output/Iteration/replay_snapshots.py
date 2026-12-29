"""Replay *artifact digests* in disposable output directories; no tool or pilot execution."""
import argparse
import json
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
from time import perf_counter_ns

sys.path.insert(0, str(Path(__file__).resolve().parent))
from pilot_cache import Pilot, read_json, sha
sys.path.pop(0)

W1_REPORT = "4f76c57934f9d9fea0c135fc0ef5ce61f4f3918ee4c1be5ff8b3be74ffd9aa99"
W1_EMITTER = "849945e2d81b3aece7deccfcc57671cadc56c3544c662cb57e3197bddf7b4c9d"
W2_EMITTER = "55661fbc602e145edfe89058bcc22518d8f3a6e0baf29d8cf0b674ba412110da"
W2_ARTIFACTS = {
    "integer_pilot.hpp": "4af27ce2d4e3f04f68fe01a787174389932fae8eef9e61a9845125b37219f212",
    "integer_pilot_probe.cpp": "9c676d89828722264552ab3c01ee866fb4378f731c028b882baa75ecf36a3d42",
    "coverage.json": "dec590e06eab52dc1bf9802b893e8f250a78532d3dc7dd5663bfaf2866a8b297",
}


def check(path, digest):
    if sha(path.read_bytes()) != digest:
        raise ValueError(f"snapshot changed: {path}")


def observe(cache, expected, emitter_sha):
    check(cache.emitter, emitter_sha)
    cold = cache.plan()
    # Local archival observation only: neither archive originally recorded a planner key.
    receipt = {"key": cold["emit"]["key"], "artifacts": expected}
    stage = cache.emitter.parent / "generated"
    first = cache.publish("emit", stage, receipt)
    repeat = cache.publish("emit", stage, receipt)
    warm = cache.plan()
    if repeat["written"] or warm["emit"]["action"] != "reuse" or warm["object"]["action"] != "blocked":
        raise ValueError("snapshot replay did not produce the expected emission-only result")
    return {"initial": first, "repeat": repeat, "digests": expected, "warm": warm}


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("repo", type=Path)
    ap.add_argument("intemit", type=Path)
    ap.add_argument("scratch", type=Path)
    ap.add_argument("--time", action="store_true", help="nine warm emission-only plans to stderr")
    a = ap.parse_args()
    w0 = a.repo / "runs/sho-wave0-913311e/output"
    w1 = a.repo / "runs/sho-wave1-913311e"
    report = w1 / "checks/compile.json"
    check(report, W1_REPORT)
    archive = read_json(report)
    check(w1 / "checks/x87_pilot.obj", archive["object_sha256"])
    a.scratch.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=a.scratch) as scratch:
        old = Pilot(w1 / "derived/lift/lift_emit.py", w0 / "x87-static-pilot.json",
                    w0 / "x87-registers.json", Path(scratch) / "x87", "x87_pilot", bundled=True,
                    toolchain=report)
        new = Pilot(a.intemit / "lift_emit.py", w1 / "shared/integer-pilot.json", None,
                    Path(scratch) / "integer", "integer_pilot")
        results = {"scope": "pinned artifact replay only, not producer or build provenance",
                   "W1_report_sha256": W1_REPORT, "W1_object_sha256": archive["object_sha256"],
                   "W1": observe(old, archive["generated"], W1_EMITTER),
                   "W2": observe(new, W2_ARTIFACTS, W2_EMITTER)}
        print(json.dumps(results, indent=2, sort_keys=True))
        if a.time:
            for cache in (old, new):
                samples = []
                for _ in range(9):
                    start = perf_counter_ns()
                    cache.plan()
                    samples.append(perf_counter_ns() - start)
                print(cache.stem, "warm_ns", samples, "median", sorted(samples)[4], file=sys.stderr)


if __name__ == "__main__":
    main()
