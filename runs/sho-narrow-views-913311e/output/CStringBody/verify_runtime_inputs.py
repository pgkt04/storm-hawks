"""Reproduce the antecedents of the narrow value-boundary review; never run client code."""
import argparse
import hashlib
import json
from pathlib import Path

W31 = 'sho-mutex-issuance-913311e'
W32 = 'sho-matrix-data-913311e'
INDEX = '0c194ceeb50928dd90d82fbbd665d01ba089f5ef8702a2ec912d8cf1e94aad10'
CAT = '029c81860c0fd788566b340f67b2407ef1aa8b8536059db3a0f64402e61c1fb6'
SITES = 'd053e327ba28f74669b5f51dfae9dae737e50b19aed8de820e90d3eb7e3180e1'
CSTR = 'MSVCP80.dll!?c_str@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEPBDXZ'
HEADER = 'pc\towner\tresume\tslot\tservice\tlea\tdelta\tsink\tcleanup'
SOURCES = ('guest_memory.hpp', 'integer/call_policy.hpp', 'integer/machine.hpp', 'whole/program.cpp',
           'whole/program.hpp', 'whole/service.hpp', 'whole/service.cpp')


def require(condition, message):
    if not condition:
        raise ValueError(message)


def digest(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def checked(path, want):
    got = digest(path)
    require(got == want, f'not pinned: {path}: {got}')
    return got


def rows(data, header):
    text = data.decode('ascii')
    lines = text.split('\n')
    require(lines[-1] == '' and lines[0] == header and '\r' not in text, 'invalid table header or line ending')
    width = len(header.split('\t'))
    result = [line.split('\t') for line in lines[1:-1]]
    require(all(len(line) == width for line in result), 'invalid row width')
    return result


def address(s):
    n = int(s, 16)
    require(n in range(1 << 32) and hex(n) == s, f'noncanonical guest number {s!r}')
    return n


def expected(data):
    # This verifies the rule *projection* and exact return width, not the
    # independent static certificate for its owner, producer, LEA or sink.
    result = {}
    end = 0
    for pc, owner, resume, slot, service, lea, delta, sink, cleanup in rows(data, HEADER):
        p, o, r, s, l, d, k, c = map(address, (pc, owner, resume, slot, lea, delta, sink, cleanup))
        require(p and p >= end and o <= l < p and r == p + 6 and r < k < c and s == 0x8a4354 and
                service == 'narrow_view' and d % 4 == 0 and d + 28 < 1 << 32, 'invalid projected permit')
        result[p] = d
        end = r
    return result


def catalog(path, catalog_sha=None, sites_sha=None):
    cat = path / 'generated.json'
    if catalog_sha is not None:
        checked(cat, catalog_sha)
    files = json.loads(cat.read_bytes())['files']
    if sites_sha is not None:
        require(files['sites.tsv'] == sites_sha, 'wrong catalog sites binding')
    checked(path / 'sites.tsv', files['sites.tsv'])
    effects = path / 'services.tsv'
    checked(effects, files['services.tsv'])
    result = {}
    for pc, name, imp in rows(effects.read_bytes(), 'va\tservice\timport'):
        p = address(pc)
        require(p not in result and name and imp, 'duplicate or incomplete direct effect')
        result[p] = (name, imp)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, required=True)
    parser.add_argument('--baseline', type=Path, required=True)
    parser.add_argument('--baseline-sha', required=True)
    parser.add_argument('--baseline-catalog-sha', required=True)
    parser.add_argument('--approved', type=Path)
    parser.add_argument('--approved-sha')
    parser.add_argument('--post', type=Path)
    args = parser.parse_args()
    runs = (args.root / 'runs').resolve()
    prior = runs / W31
    require(args.baseline.resolve() in (prior / 'generated', runs / W32 / 'generated'), 'unrecognized baseline path')
    checked(prior / 'INDEX.json', INDEX)
    manifest = json.loads((prior / 'INDEX.json').read_bytes())
    pins = {}
    for source in SOURCES:
        rel = 'tools/lift/' + source
        pins[rel] = checked(prior / 'source' / rel, manifest['source_snapshot'][rel])
    # W31 anchors the observations about Step, GuestMemory, Frame and retire.
    # An explicitly pinned W32 may add matrix effects but not a lifetime issuer.
    if args.baseline.resolve() == prior / 'generated':
        require(args.baseline_sha == SITES and args.baseline_catalog_sha == CAT, 'wrong W31 identity')
        base = orig = catalog(args.baseline, CAT, SITES)
    else:
        orig = catalog(prior / 'generated', CAT, SITES)
        base = catalog(args.baseline, args.baseline_catalog_sha, args.baseline_sha)
        require(all(base.get(p) == effect for p, effect in orig.items()), 'predecessor effect changed')
        require(all(name.startswith('matrix_') for p, (name, _) in base.items() if p not in orig),
                'non-matrix predecessor extension')
    require(len(orig) == 1953, 'unexpected W31 direct effect count')
    msvcp = sorted((hex(p), name, imp) for p, (name, imp) in base.items() if imp.lower().startswith('msvcp80.dll!'))
    require(all('?$basic_string@D' not in imp and name != 'narrow_view' for name, imp in base.values()),
            'baseline directly models narrow string member or view')
    require(bool(args.approved) == bool(args.approved_sha) and (not args.post or args.approved),
            'provide --approved and --approved-sha together; required for --post')
    approved = None
    if args.approved:
        checked(args.approved, args.approved_sha)
        approved = expected(args.approved.read_bytes())
        require(not approved.keys() & base.keys(), 'permit would replace a predecessor direct effect')
    if args.post:
        post = catalog(args.post)
        projected = {p: (name, imp) for p, (name, imp) in post.items()
                     if name == 'narrow_view' or '?$basic_string@D' in imp}
        require(projected == {p: ('narrow_view', CSTR) for p in approved},
                'unexpected post narrow member or wrong narrow target')
    print(json.dumps({'W31_index': INDEX, 'W31_source': pins, 'W31_direct': len(orig),
                      'baseline_sites': args.baseline_sha, 'baseline_catalog': args.baseline_catalog_sha,
                      'baseline_direct': len(base), 'baseline_msvcp80_direct': msvcp,
                      'approved_projection_count': None if approved is None else len(approved),
                      'post_narrow_effects_checked': bool(args.post),
                      'scope': 'Pinned inputs and direct-effect catalog only; not a lifetime, pointer identity, or execution proof.'},
                     indent=2))


if __name__ == '__main__':
    main()
