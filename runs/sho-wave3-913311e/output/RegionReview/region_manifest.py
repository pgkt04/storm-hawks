"""Compare region manifests and state coverage against explicit denominators.

Reads exported tables and raw image bytes only; nothing is executed.
Exit status: 0 all gates pass, 1 at least one gate failed, 2 malformed input.
"""
import argparse
import csv
import hashlib
import json
import sys
from bisect import bisect_right
from collections import Counter, defaultdict
from pathlib import Path

IMAGE_BASE = 0x400000  # contracted .text mapping: file offset = VA - base
W0_COLUMNS = ('entry_va', 'name', 'thunk', 'name_source', 'body_byte_count', 'inclusive_ranges')
REGION_COLUMNS = ('entry_va', 'class', 'fragments', 'body_bytes', 'covered_bytes', 'hole_bytes', 'whole_rows', 'calls')
INTERVAL_COLUMNS = ('lo', 'hi_exclusive', 'bytes', 'label')
FLOW_COLUMNS = ('site_va', 'op_index', 'insn', 'op', 'source_w0', 'target_va')
CUT_COLUMNS = ('w0_entry', 'call_site', 'callee', 'gap_lo', 'gap_hi_exclusive', 'gap_bytes')
TRIAL_COLUMNS = ('site', 'w0_entry', 'lo', 'end_exclusive', 'verdict', 'owned_after_trial_bytes')
PADDING_AND_TABLES = {'jump_table', 'index_table', 'npad', 'pad_cc', 'pad_cc_inner'}
EXCEPTION_CODE = {'w0_unwind', 'eh_stub', 'cont_unwind'}
KIND_LABEL = {'body': 'w0_body', 'thunk': 'w0_thunk', 'catch': 'w0_catch', 'unwind': 'w0_unwind'}


class Malformed(ValueError):
    pass


def require(ok, message):
    if not ok:
        raise Malformed(message)


def load_table(path, columns):
    """Strict TSV reader: a cut inside a row fails here; a cut between rows cannot."""
    raw = Path(path).read_bytes()
    require(raw.endswith(b'\n'), f'{Path(path).name}: last row unterminated')
    reader = csv.reader(raw.decode('utf-8').splitlines(), delimiter='\t', quoting=csv.QUOTE_NONE)
    header = next(reader)
    missing = [c for c in columns if c not in header]
    require(not missing, f'{Path(path).name}: missing columns {missing}')
    rows = []
    for number, row in enumerate(reader, 2):
        require(len(row) == len(header), f'{Path(path).name}:{number}: {len(row)} fields, expected {len(header)}')
        rows.append(dict(zip(header, row)))
    return rows


def keyed(rows, field, name):
    table = {}
    for row in rows:
        key = int(row[field], 16)
        require(key not in table, f'{name}: duplicate key {key:#x}')
        table[key] = row
    return table


def kind_of(row):
    if row['thunk'] == '1':
        return 'thunk'
    if row['name'].startswith('Unwind@'):
        return 'unwind'
    return 'catch' if row['name'].startswith('Catch') else 'body'


def parse_functions(rows):
    """entry -> (kind, half-open fragments); byte counts must match their ranges."""
    out = {}
    for entry, row in keyed(rows, 'entry_va', 'functions').items():
        spans = []
        for part in row['inclusive_ranges'].split(';'):
            lo, hi = (int(x, 16) for x in part.split('-'))
            require(lo <= hi, f'functions: reversed range at {entry:#x}')
            spans.append((lo, hi + 1))
        size = sum(hi - lo for lo, hi in spans)
        require(size == int(row['body_byte_count']), f'functions: {entry:#x} ranges {size} != declared bytes')
        require(any(lo <= entry < hi for lo, hi in spans), f'functions: {entry:#x} outside its own ranges')
        out[entry] = (kind_of(row), spans)
    return out


def union(spans):
    merged = []
    for lo, hi in sorted(spans):
        if merged and lo <= merged[-1][1]:
            merged[-1][1] = max(merged[-1][1], hi)
        else:
            merged.append([lo, hi])
    return [tuple(x) for x in merged]


def size(spans):
    return sum(hi - lo for lo, hi in spans)


def intersect(left, right):
    left, right, out, i, j = union(left), union(right), [], 0, 0
    while i < len(left) and j < len(right):
        lo, hi = max(left[i][0], right[j][0]), min(left[i][1], right[j][1])
        if lo < hi:
            out.append((lo, hi))
        if left[i][1] < right[j][1]:
            i += 1
        else:
            j += 1
    return out


def subset_shape(baseline, present, attributes):
    """Describe which baseline keys are absent, by position and by shared attribute."""
    order = sorted(baseline)
    absent = [i for i, key in enumerate(order) if key not in present]
    extra = sorted(set(present) - set(order))
    result = {'missing': len(absent), 'extra': len(extra), 'position': 'none', 'explained_by': [],
              'first_missing': f'{order[absent[0]]:#x}' if absent else None,
              'first_extra': f'{extra[0]:#x}' if extra else None}
    if not absent:
        return result
    contiguous = absent[-1] - absent[0] + 1 == len(absent)
    if len(absent) == len(order):
        result['position'] = 'all'
    elif contiguous and absent[-1] == len(order) - 1:
        result['position'] = 'tail'
    elif contiguous and absent[0] == 0:
        result['position'] = 'head'
    else:
        result['position'] = 'interior-run' if contiguous and len(absent) > 1 else 'scattered'
    keys = {order[i] for i in absent}
    result['explained_by'] = sorted(name for name, members in attributes.items() if members and keys == members)
    return result


def coverage(numerator, denominator):
    """Ratio by interval union. Bytes outside the denominator are an error, not credit."""
    num, den = union(numerator), union(denominator)
    inside = intersect(num, den)
    require(size(den) > 0, 'coverage: empty denominator')
    require(size(inside) == size(num), f'coverage: {size(num) - size(inside)} numerator bytes outside denominator')
    return {'numerator': size(num), 'denominator': size(den), 'percent': round(100 * size(num) / size(den), 4)}


def check_tiling(rows, text):
    spans, cursor = defaultdict(list), text[0]
    for row in rows:
        lo, hi = int(row['lo'], 16), int(row['hi_exclusive'], 16)
        require(hi - lo == int(row['bytes']) and hi > lo, f'intervals: bad size at {lo:#x}')
        if lo != cursor:
            return None, f'break at {cursor:#x}, next row {lo:#x}'
        spans[row['label']].append((lo, hi))
        cursor = hi
    return (spans, 'exact') if cursor == text[1] else (None, f'ends at {cursor:#x}, expected {text[1]:#x}')


def call_ends(flow, fragments, image):
    """Direct and indirect CALLs whose return address is the end of their own fragment."""
    import capstone
    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    ends = {hi: entry for lo, hi, entry in fragments}
    ending, inside, bad = defaultdict(list), Counter(), []
    for row in flow:
        if row['insn'] != 'CALL' or row['op'] not in ('CALL', 'CALLIND') or row['source_w0'] == '-':
            continue
        site, owner = int(row['site_va'], 16), int(row['source_w0'], 16)
        at = site - IMAGE_BASE
        if row['op'] == 'CALL':
            target = int(row['target_va'], 16)
            if image[at] != 0xe8 or (site + 5 + int.from_bytes(image[at+1:at+5], 'little', signed=True)) & 0xffffffff != target:
                bad.append(site)
                continue
            after = site + 5
        else:
            target = None
            if not any(ends.get(site + n) == owner for n in range(2, 9)):
                inside[target] += 1
                continue
            after = site + next(decoder.disasm(image[at:at+15], site)).size
        if ends.get(after) == owner:
            ending[target].append(site)
        else:
            inside[target] += 1
    return ending, inside, bad


def compare(functions, regions, intervals, flow, cuts, trials, selected, facts, image):
    """Return (gates, report, per-entry rows). A gate is (name, passed, detail)."""
    gates, report = [], {}
    gate = lambda name, ok, detail: gates.append({'gate': name, 'pass': bool(ok), 'detail': detail})
    w0 = parse_functions(functions)
    w2 = keyed(regions, 'entry_va', 'regions')
    kinds = Counter(kind for kind, _ in w0.values())
    cut_by_site = keyed(cuts, 'call_site', 'cuts')
    trial_by_site = keyed(trials, 'site', 'trials')
    cut_entries = {int(r['w0_entry'], 16) for r in cuts}
    attributes = {f'kind={k}': {e for e, (x, _) in w0.items() if x == k} for k in KIND_LABEL}
    attributes['multiple_fragments'] = {e for e, (_, s) in w0.items() if len(s) > 1}
    attributes['cut_after_call'] = cut_entries

    # Independent totals are needed: two files cut at the same row still agree.
    gate('w0_rows_match_census', len(w0) == facts['census_internal'], [len(w0), facts['census_internal']])
    gate('w0_kinds_match_coverage', {KIND_LABEL[k]: n for k, n in kinds.items()} == facts['w0_records'], dict(kinds))
    shape = subset_shape(w0, w2, attributes)
    gate('region_keys_equal_w0', not shape['missing'] and not shape['extra'], shape)
    wrong = [f'{e:#x}' for e in sorted(w0.keys() & w2.keys())
             if (int(w2[e]['fragments']), int(w2[e]['body_bytes'])) != (len(w0[e][1]), size(w0[e][1]))]
    gate('region_extents_equal_w0', not wrong, {'different': len(wrong), 'first': wrong[:3]})
    holes = sum(int(r['hole_bytes']) or int(r['covered_bytes']) != int(r['body_bytes']) for r in w2.values())
    gate('regions_have_no_unlisted_bytes', not holes, {'regions_with_holes': holes})

    fragments = sorted((lo, hi, e) for e, (_, spans) in w0.items() for lo, hi in spans)
    overlaps = sum(a[1] > b[0] for a, b in zip(fragments, fragments[1:]))
    gate('w0_fragments_disjoint', not overlaps, {'fragments': len(fragments), 'overlaps': overlaps})
    text = facts['text']
    labels, detail = check_tiling(intervals, text)
    gate('intervals_tile_text', labels is not None, detail)

    ops = Counter(r['op'] for r in flow)
    gate('flow_ops_match_summary', ops == Counter(facts['op_sites']), dict(sorted(ops.items())))
    starts = [f[0] for f in fragments]

    def owner(va):
        i = bisect_right(starts, va) - 1
        return fragments[i][2] if i >= 0 and va < fragments[i][1] else None

    misowned = sum(owner(int(r['site_va'], 16)) != (None if r['source_w0'] == '-' else int(r['source_w0'], 16)) for r in flow)
    gate('flow_owner_matches_w0', not misowned, {'sites': len(flow), 'different': misowned})
    calls, other = Counter(), defaultdict(list)
    for r in flow:
        if r['op'] in ('CALL', 'CALLIND') and r['source_w0'] != '-':
            if r['insn'] == 'CALL':
                calls[int(r['source_w0'], 16)] += 1
            else:
                other[int(r['source_w0'], 16)].append(f"{r['site_va']}:{r['insn']}")
    differ = [f'{e:#x}' for e in sorted(w2) if calls[e] != int(w2[e]['calls'])]
    gate('call_instructions_match_regions', not differ, {'w0_owned': sum(calls.values()), 'different': len(differ), 'first': differ[:3]})
    report['non_call_instructions_with_call_ops'] = {f'{e:#x}': v for e, v in sorted(other.items())}
    owned = Counter('w0' if r['source_w0'] != '-' else 'unowned' for r in flow if r['op'] in ('CALL', 'CALLIND'))
    report['call_op_sites'] = dict(owned)

    # Fragments that stop at a CALL are only as long as the no-return assumption.
    ending, inside, bad = call_ends(flow, fragments, image)
    gate('direct_calls_match_image', not bad, {'different': len(bad), 'first': [f'{v:#x}' for v in bad[:3]]})
    cut_callees = {int(r['callee'].split()[0], 16) for r in cuts}
    ending_sites = {s for t in cut_callees for s in ending.get(t, ())}
    gate('cut_rows_equal_fragment_ends', ending_sites == set(cut_by_site),
         {'fragment_ends': len(ending_sites), 'cut_rows': len(cut_by_site)})
    gate('trial_rows_equal_cut_rows', set(trial_by_site) == set(cut_by_site), {'trials': len(trial_by_site)})
    report['fragment_ends_at_call'] = [
        {'callee': 'indirect' if t is None else f'{t:#x}', 'ends_fragment': len(s), 'continues': inside[t],
         'in_cut_table': t in cut_callees} for t, s in sorted(ending.items(), key=lambda x: -len(x[1]))]
    report['cut_callee_calls_outside_w0'] = sum(
        r['op'] == 'CALL' and r['source_w0'] == '-' and int(r['target_va'], 16) in cut_callees for r in flow)
    trial_state = defaultdict(Counter)
    for r in trials:
        c = trial_state[r['verdict']]
        c['sites'] += 1
        c['gap_bytes'] += int(r['end_exclusive'], 16) - int(r['lo'], 16)
        c['owned_after_trial_bytes'] += int(r['owned_after_trial_bytes'])
    report['conditional_extent'] = {'entries': len(cut_entries), 'entries_percent': round(100 * len(cut_entries) / len(w0), 4),
                                    'by_verdict': {k: dict(v) for k, v in sorted(trial_state.items())}}

    declared = {e for e, r in w2.items() if r['class'] != 'blocked'}
    emitted, partial = defaultdict(list), []
    for r in selected:
        emitted[int(r['function'], 16)].append((int(r['start'], 16), int(r['end_exclusive'], 16)))
    for e, spans in emitted.items():
        require(e in w0, f'selection: {e:#x} is not a W0 entry')
        coverage(spans, w0[e][1])
        if size(union(spans)) != size(w0[e][1]):
            partial.append(f'{e:#x}')
    gate('selection_equals_unblocked_regions', set(emitted) == declared, subset_shape(declared, emitted, {}))
    gate('selection_contains_whole_bodies', not partial, {'partial': partial})
    report['selected_with_conditional_extent'] = len(set(emitted) & cut_entries)
    report['region_classes'] = dict(Counter(r['class'] for r in w2.values()))

    w0_spans = [f[:2] for f in fragments]
    if labels is not None:
        w0_labels = union(s for k in KIND_LABEL.values() for s in labels[k])
        gate('w0_bytes_equal_interval_labels', w0_labels == union(w0_spans), [size(w0_labels), size(union(w0_spans))])
        everything = [tuple(text)]
        code = [s for k, v in labels.items() if k not in PADDING_AND_TABLES for s in v]
        ordinary = [s for k, v in labels.items() if k not in PADDING_AND_TABLES | EXCEPTION_CODE for s in v]
        tiers = {'T0_text': size(everything), 'T1_minus_padding_and_tables': size(code), 'T2_minus_compiler_exception_code': size(ordinary)}
        gate('tiers_recomputed', all(facts['tiers'][k] == v for k, v in tiers.items()), tiers)
        chosen = [s for spans in emitted.values() for s in spans]
        table = []
        for name, den in (('T0_text', everything), ('T1_minus_padding_and_tables', code),
                          ('T2_minus_compiler_exception_code', ordinary), ('W0_bodies_only', w0_spans)):
            for label, num in (('W0_bodies', w0_spans), ('W2_selected', chosen)):
                inside = coverage(intersect(num, den), den)
                table.append({'numerator': label, 'denominator': name, 'in_scope_bytes': inside['numerator'],
                              'denominator_bytes': inside['denominator'], 'percent': inside['percent'],
                              'numerator_total_bytes': size(union(num))})
        report['coverage'] = table

    gaps, verdicts = Counter(), defaultdict(Counter)
    for site, r in cut_by_site.items():
        gaps[int(r['w0_entry'], 16)] += int(r['gap_bytes'])
        verdicts[int(r['w0_entry'], 16)][trial_by_site[site]['verdict'] if site in trial_by_site else 'missing'] += 1
    rows = [[f'{e:08x}', kind, len(spans), size(spans), w2[e]['class'] if e in w2 else 'missing', calls[e], len(other[e]) if e in other else 0,
             sum(verdicts[e].values()), gaps[e], ';'.join(f'{k}={v}' for k, v in sorted(verdicts[e].items())) or '-',
             'conditional' if e in cut_entries else 'as_exported', size(union(emitted[e])) if e in emitted else 0]
            for e, (kind, spans) in sorted(w0.items())]
    return gates, report, rows


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--w0', type=Path, required=True, help='wave 0 output directory')
    p.add_argument('--w2', type=Path, required=True, help='wave 2 run directory')
    p.add_argument('--image', type=Path, required=True)
    p.add_argument('--selection', type=Path, help='coverage.json of emitted regions; default derived/regions/selected')
    p.add_argument('--out', type=Path, required=True)
    a = p.parse_args(argv)
    d = a.w2 / 'derived'
    paths = {'functions': a.w0/'client-functions.tsv', 'census': a.w0/'client-census.json', 'regions': d/'inventory/regions.tsv',
             'flow': d/'inventory/flow_sites.tsv', 'flow_summary': d/'inventory/flow_summary.json', 'intervals': d/'coverage/intervals.tsv',
             'coverage': d/'coverage/coverage.json', 'cuts': d/'coverage/cut_ranges.tsv', 'trials': a.w2/'checks/return-hypothesis.tsv',
             'selection': a.selection or d/'regions/selected/coverage.json', 'image': a.image}
    try:
        js = {k: json.loads(paths[k].read_bytes()) for k in ('census', 'flow_summary', 'coverage', 'selection')}
        digests = {k: hashlib.sha256(v.read_bytes()).hexdigest() for k, v in paths.items()}
        require(digests['image'] == js['census']['sha256'] == js['coverage']['inputs']['sho.exe'] == js['selection']['image_sha256'],
                'image digest differs between inputs')
        require(digests['functions'] == js['flow_summary']['w0_sha256'] == js['coverage']['inputs']['client-functions.tsv'],
                'functions digest differs from the one W2 recorded')
        facts = {'census_internal': js['census']['functionStats']['internal'], 'op_sites': js['flow_summary']['op_sites'],
                 'text': tuple(int(x, 16) for x in js['coverage']['text_half_open']), 'tiers': js['coverage']['tiers'],
                 'w0_records': js['coverage']['entries']['w0_records']}
        gates, report, rows = compare(
            load_table(paths['functions'], W0_COLUMNS), load_table(paths['regions'], REGION_COLUMNS),
            load_table(paths['intervals'], INTERVAL_COLUMNS), load_table(paths['flow'], FLOW_COLUMNS),
            load_table(paths['cuts'], CUT_COLUMNS), load_table(paths['trials'], TRIAL_COLUMNS),
            js['selection']['regions'], facts, paths['image'].read_bytes())
    except (Malformed, KeyError, OSError, ValueError) as error:
        print(f'MALFORMED: {type(error).__name__}: {error}', file=sys.stderr)
        return 2
    a.out.mkdir(parents=True, exist_ok=True)
    with (a.out/'manifest.tsv').open('w', encoding='utf-8', newline='') as f:
        w = csv.writer(f, delimiter='\t', lineterminator='\n')
        w.writerow(('entry_va', 'kind', 'fragments', 'body_bytes', 'w2_class', 'call_instructions', 'other_call_op_sites', 'cut_sites',
                    'cut_gap_bytes', 'trial_verdicts', 'extent', 'selected_bytes'))
        w.writerows(rows)
    result = {'gates': gates, 'report': report, 'input_sha256': digests}
    (a.out/'report.json').write_text(json.dumps(result, indent=1) + '\n', encoding='utf-8', newline='\n')
    for g in gates:
        print('PASS' if g['pass'] else 'FAIL', g['gate'], json.dumps(g['detail']))
    return 0 if all(g['pass'] for g in gates) else 1


if __name__ == '__main__':
    sys.exit(main())
