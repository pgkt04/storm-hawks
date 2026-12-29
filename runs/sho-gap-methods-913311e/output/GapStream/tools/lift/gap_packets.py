"""Read a caller-sealed subset of the rollback-only W42 static listing.

Nothing here creates an owner, resolves a control transfer or grants an effect.
The caller, not the trial, supplies the independent approval digest.
"""
from hashlib import sha256
import json
from pathlib import Path
from typing import NamedTuple


BASE = 0x400000  # This pinned PE's raw bytes mirror the VAs used below at VA - BASE.
IMAGE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
INDEX_SHA = '91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a'
SEEDS_SHA = '77b4dcdec2d24f6ce6af7f0ea3e14d5faf2c14579158f0778c26548f0bd2460f'
PACKETS_SHA = '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed'
GAPS_SHA = '2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87'


class _Seed(NamedTuple):
    limit: int
    gap: int
    end: int


def _require(condition, message):
    if not condition:
        raise ValueError('gap packets: ' + message)


def _pin(data, expected, name):
    _require(type(data) is bytes and type(expected) is str and
             sha256(data).hexdigest() == expected, 'wrong ' + name + ' seal')


def _ascii_lf(raw):
    _require(raw.isascii() and raw.endswith(b'\n') and b'\r' not in raw,
             'expected ASCII with LF terminators')


def _table(raw, header):
    _ascii_lf(raw)
    lines = raw.split(b'\n')
    _require(lines[0] == header, 'wrong table header')
    for line in lines[1:-1]:
        yield line.split(b'\t')


def _address(text):
    addr = int(text, 16)
    _require(0 <= addr <= 0xffffffff and hex(addr).encode('ascii') == text,
             'noncanonical address')
    return addr


def _seeds(raw, image):
    seeds, cells = {}, set()
    previous = None
    for fields in _table(raw, b'entry\tlimit\tgap\tend\tcells'):
        _require(len(fields) == 5, 'wrong seed columns')
        owner, limit, gap, end = map(_address, fields[:4])
        _require(BASE <= gap <= owner < limit <= end <= BASE + len(image), 'seed bounds')
        if previous is not None:
            _require(previous.limit <= owner and
                     ((previous.gap == gap and previous.end == end and previous.limit == owner) or
                      (previous.end <= gap and previous.limit == previous.end)), 'seed order or limit')
        prior_cell = -1
        for token in fields[4].split(b','):
            cell = _address(token)
            _require(cell > prior_cell and cell not in cells and cell % 4 == 0 and
                     BASE <= cell <= BASE + len(image) - 4 and
                     image.startswith(owner.to_bytes(4, 'little'), cell - BASE), 'seed cell identity')
            prior_cell = cell
            cells.add(cell)
        previous = seeds[owner] = _Seed(limit, gap, end)
    _require(previous is not None and previous.limit == previous.end, 'missing or truncated seeds')
    return seeds


def _distinct_keys(items):
    obj = {}
    for key, value in items:
        _require(key not in obj, 'duplicate index key')
        obj[key] = value
    return obj


def _uint(value, top):
    return type(value) is int and 0 <= value <= top


def _array(value, size):
    return type(value) is list and len(value) == size


def _index(raw, seeds, image_end):
    _ascii_lf(raw)
    idx = json.loads(raw, object_pairs_hook=_distinct_keys)
    _require(type(idx) is dict and idx.keys() == {'authorized', 'bodies', 'gaps', 'held', 'image',
             'packets', 'rollback_verified', 'rows', 'seeds'}, 'index schema')
    _require(idx['authorized'] is False and idx['rollback_verified'] is True and idx['held'] == {} and
             idx['image'] == IMAGE_SHA and idx['seeds'] == SEEDS_SHA and idx['packets'] == PACKETS_SHA and
             idx['gaps'] == GAPS_SHA and _uint(idx['rows'], 0xffffffff), 'index metadata')
    bodies = idx['bodies']
    _require(type(bodies) is dict and bodies.keys() == {hex(owner) for owner in seeds}, 'index owner set')
    intervals = []
    for owner, seed in seeds.items():
        body = bodies[hex(owner)]
        _require(type(body) is dict and body.keys() == {'complete', 'contained', 'ranges'} and
                 type(body['complete']) is bool and type(body['contained']) is bool, 'body metadata')
        ranges = body['ranges']
        _require(type(ranges) is list and ranges, 'missing body geometry')
        previous = owner - 1
        for span in ranges:
            _require(_array(span, 2) and all(_uint(n, 0xffffffff) for n in span), 'range schema')
            start, end = span
            _require(previous < start < end <= image_end, 'overlapping, adjacent or unordered ranges')
            previous = end
            intervals.append((start, end))
        _require(ranges[0][0] == owner and
                 body['contained'] is (ranges[-1][1] <= seed.limit), 'entry or containment mismatch')
    intervals.sort()
    _require(all(intervals[i-1][1] <= intervals[i][0] for i in range(1, len(intervals))),
             'overlapping trial bodies')
    return bodies, idx['rows']


def _roster(raw, bodies):
    selected = set()
    previous = -1
    for fields in _table(raw, b'entry\tranges'):
        _require(len(fields) == 2, 'wrong roster columns')
        owner = _address(fields[0])
        body = bodies.get(hex(owner))
        _require(owner > previous and body is not None and body['complete'] and body['contained'],
                 'unordered, duplicate, unknown or held entry')
        spelling = ';'.join(f'{start:08x}-{end-1:08x}' for start, end in body['ranges'])
        _require(fields[1] == spelling.encode('ascii'), 'roster must contain the exact full body')
        previous = owner
        selected.add(owner)
    return selected


def _label(value):
    return type(value) is str and bool(value) and value.isascii() and value.isprintable()


def _node(node, *, output=False):
    _require(_array(node, 3), 'varnode shape')
    kind, offset, size = node
    _require(kind in ('register', 'unique', 'ram', 'const') and not (output and kind == 'const') and
             _uint(offset, 0xffffffffffffffff) and _uint(size, 0x7fffffff) and size > 0, 'varnode fields')


def _typed(row, widths):
    _require(_label(row[2]) and type(row[3]) is list, 'instruction labels or operations')
    count = 0
    for op in row[3]:
        _require(_array(op, 3) and _label(op[0]) and type(op[2]) is list, 'operation shape')
        name, out, inputs = op
        if out is not None:
            _node(out, output=True)
        if name in ('LOAD', 'STORE'):
            _require(len(inputs) == (2 if name == 'LOAD' else 3) and (out is None) == (name == 'STORE'),
                     'memory operation shape')
            token = inputs[0]
            _require(_array(token, 3) and token[:2] == ['space', 'ram'] and _uint(token[2], 0),
                     'memory space operand')
            count += 1
            for node in inputs[1:]:
                _node(node)
        else:
            for node in inputs:
                _node(node)
    _require(len(widths) == count and all(1 <= w <= 8 for w in widths), 'selector count or size')


def _hex_bytes(text):
    _require(type(text) is str, 'expected hex string')
    blob = bytes.fromhex(text)
    _require(blob.hex() == text, 'noncanonical hex string')
    return blob


def _packets(src, seeds, bodies, count, selected, image, focus):
    result = []
    observed = {owner: [] for owner in seeds}
    digest = sha256()
    previous = BASE
    rows = 0
    for raw in src:
        digest.update(raw)
        _ascii_lf(raw)
        packet = json.loads(raw)
        _require(_array(packet, 4), 'packet shape')
        owner, row, widths, data = packet
        _require(_uint(owner, 0xffffffff) and owner in seeds and _array(row, 4), 'packet owner or listing row')
        pc, size = row[:2]
        _require(_uint(pc, 0xffffffff) and _uint(size, 15) and size > 0 and
                 max(owner, previous) <= pc and pc + size <= seeds[owner].limit, 'packet order or bounds')
        end = previous = pc + size
        data = _hex_bytes(data)
        _require(len(data) == size and image.startswith(data, pc - BASE), 'packet bytes differ from PE')
        widths = _hex_bytes(widths)
        _typed(row, widths)
        spans = observed[owner]
        if spans and spans[-1][1] == pc:
            spans[-1][1] = end
        else:
            spans.append([pc, end])
        if owner in selected and (focus is None or owner == focus):
            line = json.dumps(row, separators=(',', ':')).encode('ascii') + b'\n'
            result.append((pc, line, widths))
        rows += 1
    _require(digest.hexdigest() == PACKETS_SHA and rows == count, 'packet stream seal or count')
    for owner, spans in observed.items():
        body = bodies[hex(owner)]
        ranges = body['ranges']
        if body['complete']:
            _require(spans == ranges, 'incomplete or excess packet coverage')
        else:
            # In particular, 0x721040 has an island beyond the seed window. It is
            # evidence only; the retained prefix must never become a selectable body.
            limit = seeds[owner].limit
            inside = [[start, min(end, limit)] for start, end in ranges if start < limit]
            _require(spans == inside, 'held prefix differs from trial geometry')
    return tuple(result)


def load(directory: Path, raw: bytes, expected: str, image: bytes, *, focus=None) -> tuple:
    """Return immutable (pc, canonical listing line with LF, selector bytes) rows.

    Check the entire signed transport even for a header-only or focused roster.
    The roster's inclusive endpoints are not the trial's half-open endpoints.
    A focus narrows output only; it does not select an owner absent from raw.
    """
    _pin(raw, expected, 'roster')
    _pin(image, IMAGE_SHA, 'PE')
    _require(focus is None or _uint(focus, 0xffffffff), 'invalid focus')
    trial = directory / 'trial'
    try:
        seed_raw = (directory / 'seeds.tsv').read_bytes()
        _pin(seed_raw, SEEDS_SHA, 'seeds')
        seeds = _seeds(seed_raw, image)
        index_raw = (trial / 'index.json').read_bytes()
        _pin(index_raw, INDEX_SHA, 'index')
        bodies, count = _index(index_raw, seeds, BASE + len(image))
        selected = _roster(raw, bodies)
        with (trial / 'packets.jsonl').open('rb') as src:
            return _packets(src, seeds, bodies, count, selected, image, focus)
    except OSError as exc:
        raise ValueError('gap packets: unreadable evidence file') from exc
