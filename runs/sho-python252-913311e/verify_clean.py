"""Read-only second check of the 106-module clean compile. No historical interpreter needed."""
from collections import Counter
from hashlib import sha256
from pathlib import Path
import json
import sys

ROOT = Path(__file__).resolve().parent
REPO = ROOT.parents[1]
TOOLS = REPO/'tools/py25'
sys.path.insert(0, str(TOOLS))


def require(value, subject):
    if not value:
        raise ValueError(subject)


require(sha256((TOOLS/'py_drift.py').read_bytes()).hexdigest() ==
        'e18ac216bd3e0f9ca332e5d3187e4ebe4ea95b93bc65ab0f47f9b0700265fb0b', 'different independent reader')
require(sha256((TOOLS/'compare_catalog.py').read_bytes()).hexdigest() ==
        'b5ca84b932fbae23f95426eec024d2acf1d577228b01d20400f3fdd1490f17b4', 'different selection logic')
import py_drift as wire  # noqa: E402
import compare_catalog as catalog  # noqa: E402


REQUEST = '9d6392fc428ff3d5a9cc170cea404fbaeb69d06ebd4fa159048108425b1e4e36'
FINAL = '0dee6cb72e9406ea437974afa02ba1e4c1df40d6931295e53b9262d0387cc412'
CLEAN = '661d841280c820d12e41d240ebbedfc899b23857d601bab6f3486a01d79341d1'
TRUST = '3f62dfe3ce2462214d311263d0cf88b6eab33f7cd02672a7962a8186f68c7e7a'
SOURCES = ROOT/'verified'
REBUILD = ROOT/'recompiled'


def compare(left, right, tallies):
    require(type(left) is type(right), 'different record kinds')
    if isinstance(left, wire.Code):
        require(left.instructions == right.instructions, 'different instruction stream')
        require((left.flags, left.name, left.names, left.locals) ==
                (right.flags, right.name, right.names, right.locals), 'name, local or flag mismatch')
        tallies['code_objects'] += 1
        tallies['instruction_bytes'] += len(left.instructions)
        tallies['first_line_changes'] += left.line != right.line
        compare(left.consts, right.consts, tallies)
    elif isinstance(left, tuple):
        for a, b in zip(left, right, strict=True):
            compare(a, b, tallies)
    else:
        require(left == right, 'typed constant mismatch')
        tallies['literal_slots'] += 1


def main():
    baseline = catalog.load_catalog(REPO)
    final = catalog.pinned_json(SOURCES, 'report.json', FINAL)
    rebuilt = catalog.pinned_json(REBUILD, 'report.json', CLEAN)
    trust = catalog.read_trust(ROOT/'trust.json', TRUST)
    require(rebuilt['request_sha256'] == final['request_sha256'] == REQUEST and
            rebuilt['trust_sha256'] == final['trust_sha256'] == TRUST and
            rebuilt['machine'] == trust['machine'] == '0x14c' and rebuilt['provenance'] == trust['provenance'] and
            rebuilt['worker_sha256'] == final['worker_sha256'] == catalog.sha((TOOLS/'py25_worker.py').read_bytes()) and
            rebuilt['probe'] == {**catalog.PROBE, 'version': '2.5.2'}, 'different compiler, inputs or probe')
    request = catalog.pinned_json(SOURCES, 'request.json', REQUEST)
    inputs, compiled, reviewed = [catalog.by_module(rr, lambda row: row['module']) for rr in
                                  (request['modules'], rebuilt['modules'], final['rows'])]
    require(inputs.keys() == compiled.keys() == reviewed.keys() == baseline.keys(), 'incomplete or different module set')
    expected = {'report.json', *(c.artifact for c in baseline.values())}
    require(catalog.artifact_index(REBUILD, expected) == expected, 'missing recompiled output')
    counts, types = Counter(), Counter()
    for name, c in baseline.items():
        source = 'sources/'+name+'.py.txt'
        raw = catalog.read_file(SOURCES, source, catalog.MAX_SOURCE)
        entry, output, result = inputs[name], compiled[name], reviewed[name]
        require(entry == dict(c.request, source=source, sha256=catalog.sha(raw)) and
                all(output[k] == v for k, v in entry.items()), 'request no longer agrees: '+name)
        text = raw.replace(b'\r\n', b'\n').replace(b'\r', b'\n')
        if not text.endswith(b'\n'):
            text += b'\n'
        require(output['status'] == 'compiled' and not output['stderr'] and output['output'] == c.artifact and
                output['compiled_text_sha256'] == catalog.sha(text), 'bad compiler row: '+name)
        data = catalog.read_file(REBUILD, c.artifact, catalog.MAX_PYC)
        require(data == catalog.read_file(SOURCES, 'compiled/'+c.artifact, catalog.MAX_PYC) and
                result['artifact_sha256'] == output['output_sha256'] == catalog.sha(data), 'different rebuild: '+name)
        _, original = catalog.source_inputs(REPO, c)
        require(data[:8] == original[:8], 'different timestamp or magic: '+name)
        first, second = wire.Records(original), wire.Records(data)
        local = Counter()
        compare(first.read(), second.read(), local)
        require(local['code_objects'] == result['code_objects'] == output['code_objects'] and
                local['instruction_bytes'] == result['instruction_bytes'], 'count mismatch: '+name)
        require((data == original) == (result['status'] == 'IDENTICAL'), 'strict identity discrepancy: '+name)
        counts.update(local)
        types[result['status']] += 1
    print(json.dumps(dict(verified=len(inputs), clean_rebuild_matches=len(compiled), original_statuses=types,
                          independent_reader=counts, runtime_tested=False), sort_keys=True, indent=2))


if __name__ == '__main__':
    main()
