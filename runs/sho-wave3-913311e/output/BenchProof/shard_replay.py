"""Data-only proposal: deterministic W2 selection shards and exact local replay.

No filesystem access. A trusted controller must pin the plan's inputs and the
accepted receipt digest separately from the files being checked. File names
are logical relative names, not an invitation to resolve paths from a receipt.
"""
from hashlib import sha256
import json
import re

BAND = 65536
START, END = 0x401000, 0x8a37f7
SCHEMA = 'w2-selected-shards/1'


def digest(data):
    return sha256(data).hexdigest()


def encoded(value):
    return (json.dumps(value, sort_keys=True, separators=(',', ':'), allow_nan=False) + '\n').encode('ascii')


def fingerprint(value):
    return digest(encoded(value))


def check_digest(value):
    if not isinstance(value, str) or not re.fullmatch('[a-f0-9]{64}', value):
        raise ValueError('expected a lowercase SHA-256 identity')
    return value


def plan(regions, members, context, selection):
    """Plan *whole*, single-interval W2 candidates. Never split an instruction.

    Region tuple = (entry, exclusive end, instruction count, op count, unit digest).
    members maps aligned VA -> digest binding gzip member and local widths.
    context identifies shared dependencies; selection binds upstream evidence.
    """
    check_digest(context)
    check_digest(selection)
    groups = {}
    prev_end = START
    for start, end, rows, ops, unit in sorted(regions, key=lambda x: x[0]):
        if any(type(n) is not int for n in (start, end, rows, ops)) or not (
                prev_end <= start < end <= END and 0 < rows <= end-start <= 15*rows and ops >= rows):
            raise ValueError('unordered, duplicated, overlapping or invalid selected range')
        prev_end = end
        base = start // BAND * BAND
        groups.setdefault(base, []).append({'start': start, 'end': end, 'instructions': rows,
                                            'ops': ops, 'unit_sha256': check_digest(unit)})
    if not groups:
        raise ValueError('empty selection')
    shards = []
    for base, spans in groups.items():
        # Even when a straddling last instruction starts in the previous member,
        # conservatively include the high band. It does not own this region.
        deps = {}
        for va in range(base, spans[-1]['end'], BAND):
            if va not in members:
                raise ValueError('missing source band')
            deps[f'{va:08x}'] = check_digest(members[va])
        stem = f'selected_{base:08x}'
        info = {'owner': f'{base:08x}', 'dependencies': deps, 'regions': spans,
                'outputs': [stem + ext for ext in ('.cpp', '.coverage.json', '.units.json')]}
        shards.append({**info, 'key': fingerprint([SCHEMA, context, info])})
    return {'schema': SCHEMA, 'context': context, 'selection': selection, 'shards': shards}


def receipt(current, files):
    """Call on independently accepted fresh output, not as a trust-on-read step."""
    names = [name for s in current['shards'] for name in s['outputs']]
    if len(set(name.casefold() for name in names)) != len(names) or set(names) != files.keys():
        raise ValueError('output collision, missing or unclaimed artifact')
    if any(type(data) is not bytes or not data for data in files.values()):
        raise ValueError('empty or non-byte artifact')
    return encoded({'plan_sha256': fingerprint(current),
                    'files': {name: digest(data) for name, data in files.items()}})


def verify(current, files, record, trusted_record_sha256):
    """Return only exact matches. current must be rebuilt from trusted inputs."""
    if type(record) is not bytes or digest(record) != check_digest(trusted_record_sha256):
        raise ValueError('untrusted receipt')
    if receipt(current, files) != record:
        raise ValueError('plan or output drift')
    return True
