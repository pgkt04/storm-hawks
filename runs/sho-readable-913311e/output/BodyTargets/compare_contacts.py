"""Cross-check KernelAtlas's published data, never its verifier or other code."""
import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path
import re


def require(condition, message):
    if not condition:
        raise ValueError(message)


def pin(path, digest):
    raw = path.read_bytes()
    require(hashlib.sha256(raw).hexdigest() == digest, 'byte identity: ' + path.name)
    return raw


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root', type=Path, required=True)
    ap.add_argument('--peer', type=Path, required=True)
    a = ap.parse_args(); ours = Path(__file__).parent
    local = pin(ours/'kernels.tsv', 'b6a9a9aecc8cb3916248b45f6dda9c0d0fa13aea7e046aef151ff812c99305d4')
    dest = {d: {} for d in ('active', 'methods', 'helpers', 'mixed')}
    for row in local.decode('ascii').splitlines()[1:]:
        domain, sym, path, start, end = row.split('\t'); dest[domain][sym] = (path, int(start), int(end))
    native = a.root/'runs/sho-native-fields-913311e'; manifest = json.loads(pin(native/'source-manifest.json', 'ffe6b1b37a86064cd09a48f2a82e5b552b313a392e6a6b7a8b9f2adcb9d7ecdc'))['files']
    inputs = {'active': [(k, native/k, v) for k,v in sorted(manifest.items()) if re.fullmatch(r'generated/(?:operations/[0-9a-f]|bands/[0-9a-f]{8})\.cpp', k)]}
    for domain, src, digest in [
        ('methods','sho-detached-methods-913311e','416da58062838a59720ebb1438dcd727e1251e9a4e5e0666b8fd4640c44e5cb6'),
        ('helpers','sho-motion-helpers-913311e','b1f8d0386ee21e665ac8f4f65ade6109173ec12423640d0f06dcddae3004f089'),
        ('mixed','sho-mixed-tails-913311e','6dff0a00ab08330530465851603b578343fbfa9c7440f1e27e1e9840278634fa')]:
        inputs[domain] = [(f'review/{domain}/review.cpp', a.root/'runs'/src/'sources/review.cpp', digest)]
    name = re.compile(rb'\b(op_\w+)\('); formal = re.compile(rb'\bp(\d+)\b')
    definitions = {}; prototype_counts = Counter(); call_counts = Counter(); first = {}
    for domain, sources in inputs.items():
        groups = {}
        for sym, (path, start, end) in dest[domain].items():
            groups.setdefault(path, []).append((sym,start,end))
        for path, physical, digest in sources:
            lines = pin(physical, digest).splitlines(keepends=True)
            for sym, start, end in groups.get(path, []):
                span = lines[start-1:end]; declared = list(formal.findall(span[0])); refs = [[] for _ in declared]
                for n, raw in enumerate(span[1:], start+1):
                    for m in formal.finditer(raw):
                        refs[int(m[1])].append(f'{n}:{m.start()+1}')
                definitions[domain,sym] = (path,str(start),str(end),hashlib.sha256(b''.join(span)).hexdigest(),
                                           str(len(refs)),';'.join(','.join(col) for col in refs))
            declarations = {}
            for n, line in enumerate(lines, 1):
                if line.startswith((b'void op_', b'bool op_')) and line.endswith(b';\n'):
                    sym = name.search(line)[1].decode('ascii'); declarations[sym] = n; prototype_counts[domain,sym] += 1
                elif line.startswith((b'op_', b'return branch(')):
                    m = name.search(line)
                    if m:
                        sym = m[1].decode('ascii'); key = (domain,sym); call_counts[key] += 1
                        if key not in first:
                            va = lines[n-3].strip().removeprefix(b'case ').removesuffix(b':').decode('ascii')
                            first[key] = f'{path}:{declarations[sym]}:{n-2}:{va}:' + line.rstrip(b'\n').decode('ascii')
    require(local == (a.peer/'kernels.tsv').read_bytes(), 'independent coordinate TSV disagreement')
    peer = (a.peer/'contacts.tsv').read_bytes(); seen = set(); counts = Counter(); refs = Counter(); operands = Counter()
    for row in peer.decode('ascii').splitlines()[1:]:
        domain, sym, path, start, end, body, arity, positions, nd, nc, contact_digest, earliest = row.split('\t')
        key = (domain,sym); require(key not in seen and key in definitions, 'contact receipt identity'); seen.add(key)
        require(definitions[key] == (path,start,end,body,arity,positions), f'physical body or operand reference differs: {key}')
        require((int(nd),int(nc),earliest) == (prototype_counts[key],call_counts[key],first[key]), f'physical call/declaration differs: {key}')
        counts[domain] += int(nc); operands[domain] += int(nc)*int(arity)
        refs[domain] += sum(bool(x) for group in positions.split(';') for x in group.split(','))
    require(seen == definitions.keys() == call_counts.keys(), 'contact inventory disagreement')
    return {'check':'KernelAtlas: OK','kernel_rows':len(seen),'index_bytes_identical':True,
            'contacts_file_sha256':hashlib.sha256(peer).hexdigest(),'matched_contacts_by_domain':counts,
            'matched_word_actuals':operands,'matched_formal_use_token_coordinates':refs,
            'checked_per_symbol':['physical path, signature line, inclusive end','exact definition bytes','arity',
                 'ordered lists of every formal token line and column','declaration and call counts',
                 'first call path, prototype/case lines, VA and entire statement'],
            'scope':'comparison of published data with independent literal source projections; no peer code or guest execution'}

if __name__ == '__main__':
    print(json.dumps(main(),sort_keys=True,indent=2))
