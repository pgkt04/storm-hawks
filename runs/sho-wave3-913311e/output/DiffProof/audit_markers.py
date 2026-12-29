"""Audit region-to-source coverage: regions.tsv + shards versus owned ranges + indexed listing.

Reads only text and gzip JSON; never imports, compiles or runs any audited input.
Exit 0: every check held. Exit 1: findings. Exit 2: the audit itself could not be performed.
"""
import argparse
import bisect
import collections
import csv
import gzip
import hashlib
import json
import os
import re
import sys
from pathlib import Path

BAND = 0x10000
LISTING = 'sho.text.jsonl.gz'
COLUMNS = ('entry_va', 'status', 'reason', 'instructions', 'ops', 'shard')
SOURCES = ('.cpp', '.cc', '.cxx', '.hpp', '.h', '.inc', '.inl')
BLANK = ('', '-')
HEX = re.compile(r'(?:0x)?[0-9a-fA-F]{1,8}\Z')
COUNT = re.compile(r'(?:0|[1-9][0-9]*)\Z')
MARKER = re.compile(r'// guest 0x([1-9a-f][0-9a-f]{0,7})[ \t]*\Z')
MARKERISH = re.compile(r'guest[\s:]*(?:0x)?[0-9a-f]*[0-9][0-9a-f]*', re.I)
RUN = re.compile(r'[^"\'/#\\\n]+')
LABEL = re.compile(r'\b\w+\s*:(?!:)')
RAW = re.compile(r'(?:^|\W)(?:u8|[uUL])?R\Z')
RAW_OPEN = re.compile(r'"([^\s()\\"]{0,16})\(')
NUMBER = re.compile(r'(?:^|[^\w\'])[0-9][\w.\']*\Z')
QUOTED = {'"': re.compile(r'"(?:\\.|[^"\\\n])*"', re.S), "'": re.compile(r"'(?:\\.|[^'\\\n])*'", re.S)}
COMMENT = re.compile(r'//(?:\\\n|[^\n])*')


class Unusable(Exception):
    pass


class Findings:
    def __init__(self, samples):
        self.samples = samples
        self.counts = collections.Counter()
        self.first = collections.defaultdict(list)

    def add(self, kind, **where):
        self.counts[kind] += 1
        if len(self.first[kind]) < self.samples:
            self.first[kind].append({k: hex(v) if k.endswith('va') and v is not None else v
                                     for k, v in where.items()})


def sha256(path):
    with open(path, 'rb') as src:
        return hashlib.file_digest(src, 'sha256').hexdigest()


def table(path, required):
    with open(path, encoding='ascii', newline='') as src:
        reader = csv.reader(src, delimiter='\t', quoting=csv.QUOTE_NONE, strict=True)
        header = next(reader, None)
        if header is None or len(set(header)) != len(header) or not set(required) <= set(header):
            raise Unusable(f'{path}: header must hold unique columns including {required}, got {header}')
        return header, [(reader.line_num, row) for row in reader]


class Ownership:
    """Function identity and half-open fragments, from the independent inventory."""

    def __init__(self, path):
        header, rows = table(path, ('entry_va', 'body_byte_count', 'inclusive_ranges'))
        self.fragments = {}
        spans = []
        for line, row in rows:
            item = dict(zip(header, row, strict=True))
            entry = int(item['entry_va'], 16)
            parts = []
            for text in item['inclusive_ranges'].split(';'):
                low, high = (int(v, 16) for v in text.split('-'))
                if high < low:
                    raise Unusable(f'{path}:{line}: reversed range')
                parts.append((low, high + 1))
            if entry in self.fragments or sum(b - a for a, b in parts) != int(item['body_byte_count']) \
                    or not any(a <= entry < b for a, b in parts):
                raise Unusable(f'{path}:{line}: duplicate or inconsistent function')
            self.fragments[entry] = sorted(parts)
            spans += [(a, b, entry) for a, b in parts]
        spans.sort()
        if not spans or any(x[1] > y[0] for x, y in zip(spans, spans[1:])):
            raise Unusable(f'{path}: empty or overlapping ownership')
        self.spans = spans
        self.starts = [s[0] for s in spans]

    def owner(self, va):
        at = bisect.bisect_right(self.starts, va) - 1
        return self.spans[at][2] if at >= 0 and va < self.spans[at][1] else None


class Reference:
    """Instruction starts, lengths and op counts for selected bands only."""

    def __init__(self, directory):
        self.file = directory / LISTING
        index = json.loads((directory / 'index.json').read_bytes())
        offsets = directory / (LISTING + '.tsv')
        for path in (self.file, offsets):
            if sha256(path) != index['artifacts'][path.name]:
                raise Unusable(f'{path}: digest differs from index.json')
        header, rows = table(offsets, ('band_va', 'file_offset', 'compressed_bytes', 'instructions', 'ops'))
        self.bands = {int(row[0], 16): dict(zip(header, row, strict=True)) for _, row in rows}
        self.hashes = index['bands']
        self.loaded = {}

    def band(self, base):
        if base not in self.loaded:
            row = self.bands.get(base)
            if row is None:
                raise Unusable(f'listing has no band {base:#x}')
            with self.file.open('rb') as src:
                src.seek(int(row['file_offset']))
                data = src.read(int(row['compressed_bytes']))
            if hashlib.sha256(data).hexdigest() != self.hashes[row['band_va']]:
                raise Unusable(f'listing band {base:#x} digest differs')
            found = [json.loads(line) for line in gzip.decompress(data).splitlines()]
            vas = [r[0] for r in found]
            if (len(found) != int(row['instructions']) or sum(len(r[3]) for r in found) != int(row['ops'])
                    or any(a >= b for a, b in zip(vas, vas[1:]))):
                raise Unusable(f'listing band {base:#x} is unsorted or miscounted')
            self.loaded[base] = (vas, [(r[1], len(r[3])) for r in found])
        return self.loaded[base]

    def body(self, fragments):
        """Return ({va: ops}, first untiled VA or None)."""
        found = {}
        hole = None
        for start, end in fragments:
            cursor = start
            for base in range(start // BAND * BAND, end, BAND):
                vas, facts = self.band(base)
                for at in range(bisect.bisect_left(vas, start), bisect.bisect_left(vas, end)):
                    va, (size, ops) = vas[at], facts[at]
                    if hole is None and (va != cursor or va + size > end):
                        hole = min(cursor, va)
                    cursor = va + size
                    found[va] = ops
            if hole is None and cursor != end:
                hole = cursor
        return found, hole


def scan(text):
    """Lex just enough C++ to tell live marker lines from dead or damaged text.

    Returns (markers, problems): markers are [va, line, has_statement]; problems are (kind, line, detail).
    """
    markers, problems = [], []
    pos = depth = conditional = 0
    size = len(text)
    last = ''
    pending = []
    fresh = True          # only whitespace so far on this physical line

    counted, row = 0, 1

    def line(at):
        nonlocal counted, row
        row += text.count('\n', counted, at)
        counted = at
        return row

    def close():
        if markers:
            code = LABEL.sub('', ''.join(pending))
            markers[-1][2] = ';' in code and re.search(r'\w', code) is not None
        pending.clear()

    while pos < size:
        char = text[pos]
        if char == '\n':
            pos += 1
            fresh = True
            continue
        if text.startswith('//', pos):
            comment = COMMENT.match(text, pos).group()
            strict = MARKER.match(comment)
            if strict and fresh:
                close()
                va = int(strict[1], 16)
                markers.append([va, line(pos), False])
                if conditional:
                    problems.append(('conditional_marker', line(pos), hex(va)))
                if depth <= 0:
                    problems.append(('marker_outside_body', line(pos), hex(va)))
            elif strict or MARKERISH.search(comment):
                problems.append(('malformed_marker', line(pos), comment[:80]))
            pos += len(comment)
            continue
        if text.startswith('/*', pos):
            end = text.find('*/', pos + 2)
            if MARKERISH.search(text, pos, size if end < 0 else end):
                problems.append(('dead_marker', line(pos), 'inside block comment'))
            if end < 0:
                problems.append(('truncated_shard', line(pos), 'unterminated block comment'))
                return finish(markers, problems, close)
            pos = end + 2
            continue
        if char == '#' and fresh:
            end = pos
            while True:
                end = text.find('\n', end)
                if end < 0:
                    end = size
                    break
                if text[end - 1] != '\\':
                    break
                end += 1
            directive = text[pos + 1:end].split('//')[0].strip()
            if re.match(r'if(?:def|ndef)?\b', directive):
                conditional += 1
            elif re.match(r'endif\b', directive):
                conditional -= 1
            if 'guest 0x' in text[pos:end]:
                problems.append(('malformed_marker', line(pos), 'inside directive'))
            pos = end
            continue
        if char in '"\'':
            before = text[max(0, pos - 80):pos]
            if char == "'" and NUMBER.search(before):
                pos += 1
                continue
            if char == '"' and RAW.search(before):
                head = RAW_OPEN.match(text, pos)
                end = text.find(')' + head[1] + '"', head.end()) if head else -1
                stop = end + len(head[1]) + 2 if end >= 0 else -1
            else:
                body = QUOTED[char].match(text, pos)
                stop = body.end() if body else -1
            if stop < 0:
                problems.append(('truncated_shard', line(pos), 'unterminated literal'))
                return finish(markers, problems, close)
            if '// guest 0x' in text[pos:stop]:
                problems.append(('dead_marker', line(pos), 'inside literal'))
            pending.append('0')
            last, fresh, pos = char, False, stop
            continue
        found = RUN.match(text, pos)
        code = found.group() if found else char
        pos += len(code)
        if not code.isspace():
            fresh = False
            last = code.rstrip()[-1]
            pending.append(code)
            depth += sum(map(code.count, '{([')) - sum(map(code.count, '})]'))
            if depth < 0:
                problems.append(('unbalanced_shard', line(pos), 'closes more than it opens'))
                depth = 0
    if depth or conditional:
        problems.append(('truncated_shard', line(size), f'{depth} open brackets, {conditional} open conditionals'))
    elif last and last not in '};':
        problems.append(('truncated_shard', line(size), f'ends after {last!r}'))
    if size and text[-1] != '\n':
        problems.append(('truncated_shard', line(size), 'no final newline'))
    return finish(markers, problems, close)


def finish(markers, problems, close):
    close()
    return markers, problems


def audit(args):
    found = Findings(args.samples)
    emitted, omitted = set(args.emitted), set(args.omitted)
    if emitted & omitted:
        raise Unusable('a status cannot be both emitted and omitted')
    owned = Ownership(args.functions)
    reference = Reference(args.listing)
    header, lines = table(args.regions, COLUMNS)
    if not args.shards.is_dir():
        raise Unusable(f'{args.shards}: not a directory')
    with os.scandir(args.shards) as entries:
        present = {e.name for e in entries if e.is_file(follow_symlinks=False)}
        nested = sorted(e.name for e in os.scandir(args.shards) if e.is_dir(follow_symlinks=False))
    for name in nested:
        found.add('unscanned_directory', shard=name)

    statuses = collections.Counter()
    claims = {}
    unverified = with_claim = 0
    totals = collections.Counter()
    for number, row in lines:
        if len(row) != len(header):
            found.add('malformed_row', line=number, detail=f'{len(row)} of {len(header)} fields')
            continue
        item = dict(zip(header, row))
        if not HEX.match(item['entry_va']):
            found.add('malformed_row', line=number, detail='entry_va is not hex')
            continue
        entry = int(item['entry_va'], 16)
        status = item['status']
        statuses[status] += 1
        if entry in claims:
            found.add('duplicate_region', entry_va=entry, line=number)
            continue
        claims[entry] = (None, None)
        if entry not in owned.fragments:
            found.add('unknown_region', entry_va=entry, line=number)
            continue
        live = status in emitted
        if not live and status not in omitted:
            found.add('unknown_status', entry_va=entry, line=number, detail=status)
            continue
        counts = []
        for name in ('instructions', 'ops'):
            if COUNT.match(item[name]):
                counts.append(int(item[name]))
            elif live or item[name] not in BLANK:
                found.add('malformed_count', entry_va=entry, line=number, detail=f'{name}={item[name]!r}')
                counts.append(None)
            else:
                counts.append(None)
        if live:
            if item['shard'] in BLANK:
                found.add('emitted_without_shard', entry_va=entry, line=number)
            elif re.search(r'[\\/:]', item['shard']) or item['shard'] in ('.', '..'):
                found.add('unsafe_shard_name', entry_va=entry, line=number, detail=item['shard'])
            elif item['shard'] not in present:
                found.add('missing_shard', entry_va=entry, line=number, detail=item['shard'])
            claims[entry] = (item['shard'], counts)
        else:
            if item['shard'] not in BLANK:
                found.add('omitted_with_shard', entry_va=entry, line=number, detail=item['shard'])
            if item['reason'].strip() in BLANK:
                found.add('omitted_without_reason', entry_va=entry, line=number)
            if args.check_omitted and any(c is not None for c in counts):
                body, _ = reference.body(owned.fragments[entry])
                for name, claim, fact in zip(('instructions', 'ops'), counts, (len(body), sum(body.values()))):
                    if claim is not None and claim != fact:
                        found.add('omitted_count_mismatch', entry_va=entry, detail=f'{name} {claim} != {fact}')
                with_claim += 1
            else:
                unverified += 1

    absent = sorted(set(owned.fragments) - set(claims))
    if not args.subset:
        for entry in absent:
            found.add('missing_region', entry_va=entry)

    expected = {}
    regions = {}
    for entry, (shard, counts) in sorted((e, c) for e, c in claims.items() if c[0] is not None):
        body, hole = reference.body(owned.fragments[entry])
        if hole is not None or entry not in body:
            found.add('incomplete_reference', entry_va=entry, hole_va=entry if hole is None else hole)
        for name, claim, fact in zip(('instructions', 'ops'), counts, (len(body), sum(body.values()))):
            if claim is not None and claim != fact:
                found.add('count_mismatch', entry_va=entry, detail=f'{name} {claim} != {fact}')
            totals['claimed_' + name] += claim or 0
            totals['reference_' + name] += fact
        regions[entry] = body
        for va in body:
            expected[va] = shard

    seen = {}
    runs = collections.Counter()
    descents = markers_total = 0
    digests = {}
    named = {shard for shard, _ in claims.values() if shard is not None}
    unlisted = []
    for name in sorted(present, key=lambda n: (n not in named, n)):
        if not name.lower().endswith(SOURCES) and name not in named:
            continue
        data = (args.shards / name).read_bytes()
        digests[name] = hashlib.sha256(data).hexdigest()
        try:
            text = data.decode('utf-8').replace('\r\n', '\n')
        except UnicodeDecodeError as error:
            found.add('undecodable_shard', shard=name, detail=str(error)[:120])
            continue
        if '\0' in text:
            found.add('truncated_shard', shard=name, detail='NUL bytes')
        markers, problems = scan(text)
        for kind, line, detail in problems:
            found.add(kind, shard=name, line=line, detail=detail)
        if name not in named:
            unlisted.append(name)
            if markers:
                found.add('unlisted_shard_with_markers', shard=name, detail=len(markers))
        elif not markers:
            found.add('empty_shard', shard=name)
        markers_total += len(markers)
        previous = None
        for va, line, statement in markers:
            owner = owned.owner(va)
            if previous is None or owner != previous[0]:
                runs[owner] += 1
            elif va < previous[1]:
                descents += 1
            previous = (owner, va)
            if va in seen:
                found.add('duplicate_marker', guest_va=va, shard=name, line=line, detail='first in %s:%d' % seen[va])
                continue
            seen[va] = (name, line)
            where = expected.get(va)
            if where is None:
                if owner is None:
                    kind = 'unowned_marker'
                elif owner in regions:
                    kind = 'mid_instruction_marker'
                else:
                    kind = 'marker_for_unemitted_region'
                found.add(kind, guest_va=va, owner_va=owner, shard=name, line=line)
            elif where != name:
                found.add('wrong_shard', guest_va=va, owner_va=owner, shard=name, line=line, detail=f'manifest: {where}')
            elif not statement and regions[owner][va]:
                totals['markers_without_statement'] += 1
                if args.require_statement:
                    found.add('marker_without_statement', guest_va=va, shard=name, line=line)

    covered = 0
    for entry, body in regions.items():
        gone = [va for va in sorted(body) if va not in seen]
        if gone:
            found.add('missing_markers', entry_va=entry, first_va=gone[0], detail=f'{len(gone)} of {len(body)}')
            totals['missing_markers'] += len(gone)
        elif body:
            covered += 1
    if not regions:
        found.add('nothing_emitted')
    for name, want, fact in (('emitted', args.expect_emitted, len(regions)),
                             ('instructions', args.expect_instructions, totals['reference_instructions'])):
        if want is not None and want != fact:
            found.add('expectation_mismatch', detail=f'{name} {want} != {fact}')

    return {
        'ok': not found.counts,
        'inputs': {'regions': sha256(args.regions), 'functions': sha256(args.functions),
                   'listing': sha256(args.listing / LISTING), 'shards': digests},
        'regions': {'inventory': len(owned.fragments), 'manifest_rows': len(lines), 'statuses': dict(sorted(statuses.items())),
                    'emitted': len(regions), 'fully_marked': covered, 'absent_from_manifest': len(absent)},
        'accounting': {'claimed_instructions': totals['claimed_instructions'], 'reference_instructions': totals['reference_instructions'],
                       'markers': markers_total, 'distinct_markers': len(seen), 'missing_markers': totals['missing_markers'],
                       'claimed_ops': totals['claimed_ops'], 'reference_ops': totals['reference_ops']},
        'not_enforced': {'markers_without_statement': totals['markers_without_statement'],
                         'regions_split_across_runs': sum(n > 1 for o, n in runs.items() if o is not None),
                         'descending_markers': descents, 'sources_not_in_manifest': unlisted,
                         'omitted_rows_counts_checked': with_claim, 'omitted_rows_counts_unchecked': unverified,
                         'extra_columns': [c for c in header if c not in COLUMNS]},
        'finding_counts': dict(sorted(found.counts.items())), 'findings': dict(sorted(found.first.items()))}


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('regions', type=Path, help='regions.tsv')
    parser.add_argument('shards', type=Path, help='flat directory holding the emitted sources')
    parser.add_argument('--functions', type=Path, required=True, help='W0 client-functions.tsv')
    parser.add_argument('--listing', type=Path, required=True, help='W2 export/indexed directory')
    parser.add_argument('--emitted', action='append', required=True, metavar='STATUS')
    parser.add_argument('--omitted', action='append', default=[], metavar='STATUS')
    parser.add_argument('--subset', action='store_true', help='permit inventory functions absent from the manifest')
    parser.add_argument('--check-omitted', action='store_true', help='also verify counts on omitted rows (reads more bands)')
    parser.add_argument('--require-statement', action='store_true',
                        help='fail when an instruction with P-Code has no statement after its marker')
    parser.add_argument('--expect-emitted', type=int)
    parser.add_argument('--expect-instructions', type=int)
    parser.add_argument('--samples', type=int, default=5, help='examples kept per finding kind')
    args = parser.parse_args(argv)
    try:
        report = audit(args)
    except (Unusable, OSError, ValueError, KeyError) as error:
        print(json.dumps({'ok': False, 'unusable': f'{type(error).__name__}: {error}'}))
        return 2
    print(json.dumps(report, indent=1))
    return 0 if report['ok'] else 1


if __name__ == '__main__':
    sys.exit(main())
