"""Look up reviewed script bindings in a sealed C++ translation, without running it."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
from hashlib import sha256
import io
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import sitefast


RUNS = Path(__file__).resolve().parents[2] / 'runs'
LABELS = RUNS / 'sho-source-labels-913311e'
USES = RUNS / 'sho-wave1-913311e/output/ApiReach/sites.tsv'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
LABEL_SHA = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
REF_SHA = '5b5c969e4b1a0d89600544903b4471f695bf1e16907e565018e722033d647b73'
USE_SHA = 'b313d0ca620b4f226c654c17243918afa2a086c8b17c49c24713626db5195627'


def checked(path, expected):
    data = path.read_bytes()
    if sha256(data).hexdigest() != expected:
        raise ValueError(f'{path}: SHA-256 mismatch')
    return data


def rows(raw):
    return csv.DictReader(io.StringIO(raw.decode('utf-8')), delimiter='\t')


def read_labels():
    labels = list(rows(checked(LABELS / 'labels.tsv', LABEL_SHA)))
    uses = []
    sources = rows(checked(USES, USE_SHA))
    refs = rows(checked(LABELS / 'refs.tsv', REF_SHA))
    for line, (ref, source) in enumerate(zip(refs, sources, strict=True), 2):
        if int(ref['source_line']) != line:
            raise ValueError('script reference order changed')
        # File names and bytecode coordinates are evidence, never input paths.
        uses.append(dict(source_line=line, export_line=ref['export_line'],
                         name=source['module'] + '.' + source['member'],
                         **{k: source[k] for k in ('script', 'qualified_scope', 'line', 'record_file_offset',
                                                   'member_offset', 'call_offset', 'spelling', 'origin', 'candidate_phases')}))
    return labels, uses


def select(labels, uses, *, name=None, address=None, scope=None):
    """Do not collapse roles sharing a VA or attach a type use to every type member."""
    if scope is not None:
        references = [u for u in uses if u['qualified_scope'] == scope]
        exports = {u['export_line'] for u in references if u['export_line']}
        matches = [row for row in labels if row['source'] == 'exports' and row['line'] in exports]
    else:
        if address is not None:
            target = hex(address)
            matches = [row for row in labels if row['target'] == target]
        else:
            matches = [row for row in labels if row['scope'] + '.' + row['name'] == name]
        exports = {row['line'] for row in matches if row['source'] == 'exports'}
        references = [u for u in uses if u['export_line'] in exports or
                      (not u['export_line'] and u['name'] == name)]
    if not (matches or references):
        raise ValueError('no exact binding or script reference')
    return matches, references


def intervals(source, gaps):
    """Use actual owner ranges: an entry need not be the lowest address."""
    spans, thunks = [], set()
    for row in rows(source):
        entry = int(row['entry_va'], 16)
        if row['thunk'] == '1':
            thunks.add(entry)
        for part in row['inclusive_ranges'].split(';'):
            lo, last = part.split('-')
            spans.append((int(lo, 16), int(last, 16) + 1, entry))
    spans.extend((int(r['start'], 16), int(r['end_exclusive'], 16), None) for r in rows(gaps))
    spans.sort(key=lambda r: r[0])
    end = 0
    for lo, hi, _ in spans:
        if not end <= lo < hi:
            raise ValueError('overlap or empty owner/gap interval')
        end = hi
    return spans, thunks


def case_lines(raw, addresses):
    # One forward pass per requested band. A nearby case is never a substitute.
    pos, line = 0, 1
    for va in addresses:
        token = f'case {va:#x}:'.encode('ascii')
        at = raw.find(token, pos)
        if at < 0 or (at and raw[at-1] != 10) or not (case := sitefast.RECORD.match(raw, at)):
            raise ValueError(f'{va:#x}: missing exact source case')
        line += raw.count(b'\n', pos, at)
        pos = at
        yield va, line, case[4].decode('ascii'), case[5].decode('ascii')


def locate(labels, payload):
    spans, thunks = intervals(payload('functions.tsv'), payload('gaps.tsv'))
    starts = [s[0] for s in spans]
    targets, bands = {}, defaultdict(list)
    for row in labels:
        va = int(row['target'], 16)
        is_type = row['role'] == 'type'
        if va in targets:
            if is_type != (targets[va]['status'] == 'data'):
                raise ValueError(f'{va:#x}: contradictory type and code evidence')
            continue
        i = bisect_right(starts, va) - 1
        owner = spans[i][2] if i >= 0 and va < spans[i][1] else 0
        if is_type:
            if 0x401000 <= va < 0x8a37f7:
                raise ValueError('type record inside code')
            status = 'data'
        elif not 0x401000 <= va < 0x8a37f7:
            status = 'outside'
        elif owner is None:
            status = 'gap'
        else:
            if va == owner:
                status = 'thunk' if va in thunks else 'entry'
            else:
                status = 'interior' if owner else 'unowned'
            bands[f'bands/{va & ~65535:08x}.cpp'].append(va)
        targets[va] = dict(status=status, owner=hex(owner) if owner else '')
    for path, keys in bands.items():
        for va, line, kind, code in case_lines(payload(path), sorted(keys)):
            targets[va].update(band=path, line=line, kind=kind, statement=code)
    return targets


def snapshot(directory, pin):
    index = json.loads(checked(directory / 'INDEX.json', pin))
    root = directory / 'generated'
    catalog = json.loads(checked(root / 'generated.json', index['integrity']['generated/generated.json']))
    if index['input_sha256'] != IMAGE or catalog['inputs']['client'] != IMAGE:
        raise ValueError('different client')
    return lambda path: checked(root / path, catalog['files'][path])


def locations(targets, stream):
    writer = csv.writer(stream, delimiter='\t', lineterminator='\n')
    columns = ('status', 'owner', 'band', 'line')
    writer.writerow(('target', *columns))
    for address, item in sorted(targets.items()):
        writer.writerow([hex(address), *(item.get(k, '') for k in columns)])


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('snapshot', type=Path)
    cli.add_argument('--index-sha256', required=True, help='independently recorded INDEX.json digest')
    command = cli.add_mutually_exclusive_group(required=True)
    command.add_argument('--name', help='exact name, e.g. BigWorld.player or Entity.base')
    command.add_argument('--va', type=lambda s: int(s, 0), help='all aliases at an exact registered address')
    command.add_argument('--scope', help='exact script scope, e.g. EnterOfflineWorld')
    command.add_argument('--locations', action='store_true', help='emit the complete target-to-case TSV')
    cli.add_argument('--uses', action='store_true', help='include each matching script coordinate')
    a = cli.parse_args()
    try:
        payload = snapshot(a.snapshot, a.index_sha256)
        labels, uses = read_labels()
        if a.locations:
            if a.uses:
                cli.error('--uses applies only to a lookup')
            sys.stdout.reconfigure(newline='\n')
            locations(locate(labels, payload), sys.stdout)
            return
        matches, refs = select(labels, uses, name=a.name, address=a.va, scope=a.scope)
        targets = locate(matches, payload) if matches else {}
        references = Counter(u['export_line'] for u in refs if u['export_line'])
        result = dict(evidence='static references only; no activation or runtime observation',
                      snapshot=a.snapshot.as_posix(), index=a.index_sha256, labels=matches,
                      targets={hex(va): t for va, t in sorted(targets.items())},
                      references=len(refs), by_export_line=references,
                      unresolved=[u for u in refs if not u['export_line']])
        if a.uses or a.scope is not None:
            result['uses'] = [u for u in refs if u['export_line']]
        print(json.dumps(result, indent=2))
    except (OSError, KeyError, ValueError) as error:
        cli.error(str(error))


if __name__ == '__main__':
    main()
