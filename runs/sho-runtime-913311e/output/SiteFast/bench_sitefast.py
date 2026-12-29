"""Bounded source-only microbenchmark. No game code, recompilation or file writes."""
import argparse
import json
from pathlib import Path
from statistics import median
import sys
from time import perf_counter_ns

sys.path.insert(0, str(Path(__file__).resolve().parent))
from sitefast import Inspector


def measure(method, addresses, passes):
    for va in addresses:  # one untimed warm-up pass over the same addresses
        method(va)
    samples = []
    for _ in range(5):
        start = perf_counter_ns()
        for _ in range(passes):
            for va in addresses:
                method(va)
        samples.append(round((perf_counter_ns()-start)/(passes * len(addresses) * 1000), 2))
    return dict(addresses=list(map(hex, addresses)), calls_per_batch=passes*len(addresses),
                us_per_call_batches=samples, median_us_per_call=median(samples))


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('generated', type=Path)
    cli.add_argument('sidecar', type=Path)
    a = cli.parse_args()
    start = perf_counter_ns()
    i = Inspector(a.generated, a.sidecar)
    opened_ms = round((perf_counter_ns()-start)/1e6, 2)
    # <=8 neighboring byte VAs; <=16 widely spaced exact page starts (no scan for examples).
    first = i.starts[0]
    near = tuple(range(first, min(first+8, i.blocks[0][1])))
    last_page = len(i.starts)-1
    wide = sorted({i.starts[j*last_page//15] for j in range(16)})
    print(json.dumps(dict(python=sys.version.split()[0], platform=sys.platform,
                          scope='One reused inspector; elapsed method calls incl I/O + validation, no CLI/JSON formatting. '
                                'Five warm batches. Open measured separately; no OS cache eviction.',
                          strict_open_ms=opened_ms, sparse_pages=len(i.starts),
                          near_explain=measure(i.explain, near, 32), wide_explain=measure(i.explain, wide, 8),
                          wide_preview_limit8=measure(lambda v: i.preview(v, limit=8), wide, 4)), indent=2))


if __name__ == '__main__':
    main()
