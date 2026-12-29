"""Data-only controls on pinned W0/W2 range claims. Writes no replacement TSV."""
from bisect import bisect_left
from collections import Counter, defaultdict
import argparse
import csv
import gzip
import io
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import extent_join as ej


def require(ok, message):
    if not ok:
        raise ValueError(message)


def project(old, items, roots, mode):
    adds = defaultdict(list)
    starts = sorted(roots)
    for t in items:
        if t.verdict != 'consistent' and mode != 'all_trials':
            continue
        owner = t.owner; a = t.lo
        if mode == 'split_at_metadata_roots':
            for root in starts[bisect_left(starts, a):bisect_left(starts, t.end)]:
                if a < root:
                    adds[owner].append((a, root))
                a, owner = root, root
        adds[owner].append((a, t.end))
    new = old.copy()
    for owner, extra in adds.items():
        spans = []
        for a, b in sorted((*old.get(owner, ()), *extra)):
            if spans and spans[-1][1] == a:
                spans[-1] = (spans[-1][0], b)
            else:
                require(not spans or spans[-1][1]<a, 'projection overlaps existing range')
                spans.append((a,b))
        new[owner] = spans
    return new


def brief(r):
    h = r['hypotheses']; d = r['delta']
    return dict(policy=r['policy'], passed=r['passed'], violations=r['violations'], new_entries=d['new_entries'],
                union_bytes=r['new']['union_bytes'], gained_union_bytes=d['gained_union_bytes'], lost_union_bytes=d['lost_union_bytes'],
                net_vs_old_union=d['net_vs_old_union'], net_vs_text=d['net_vs_text'],
                entries_gaining_own_bytes=d['entries_gaining_own_bytes'], gained_union_origin_bytes=d['gained_union_origin_bytes'],
                lost_owner_assignments_bytes=d['lost_owner_assignments_bytes'], duplicate_bytes=r['new']['duplicate_owner_bytes'],
                by_verdict=h['by_verdict'], consistent_byte_recall=h['consistent_byte_recall'],
                foreign_root_count=r['funclets']['newly_foreign_root_count'], root_transitions=r['funclets']['entry_byte_transitions'])


def one_band(gz, idx, band, part, items):
    with idx.open(encoding='utf-8', newline='') as f:
        matches = [r for r in csv.DictReader(f, delimiter='\t') if int(r['band_va'],16) == band]
    require(len(matches)==1, 'band must have one index record')
    row = matches[0]
    offset, size = (int(row[k]) for k in ('file_offset', 'compressed_bytes'))
    require(offset>=0 and size>0, 'bad gzip member bounds')
    with gz.open('rb') as f:
        f.seek(offset); member = f.read(size)
    require(len(member)==size, 'truncated gzip member')
    eligible = [t for t in items if band <= t.lo < t.end <= band+65536]
    # Use W0 on both sides. The real sample is pre-repair, not an updated listing.
    _, records = ej.observe_trials(eligible, part, {t.owner for t in items})
    def stream(f):
        for a, width in ej.json_extents(f, gz):
            require(band<=a<band+65536, 'row start does not match band')
            yield a, width
    with gzip.GzipFile(fileobj=io.BytesIO(member)) as f:
        summary = ej.listing_counts(stream(f), gz, ej.DEFAULT_TEXT, part, eligible, records)
    require((summary['listed_instructions'],summary['listed_bytes']) ==
            (int(row['instructions']), int(row['decoded_bytes'])), 'measured band counters disagree with index')
    by_verdict = {}
    for t, r in zip(eligible, records):
        s = by_verdict.setdefault(t.verdict, Counter()); s['sites'] += 1
        s['trial_decoded_instructions'] += t.decoded
        for k in ('listed_gap_instructions', 'listed_gap_bytes', 'listed_boundary_crossers'):
            s[k] += r[k]
    return dict(band=hex(band), complete_gaps_only=True, compressed_member_bytes=size,
                counted_instructions=summary['listed_instructions'], counted_bytes=summary['listed_bytes'],
                identity_ownership=summary['old_to_new_ownership_count'], prior_listing_by_trial_verdict=by_verdict)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('functions', type=Path); p.add_argument('hypotheses', type=Path)
    p.add_argument('cuts', type=Path); p.add_argument('funclets', type=Path)
    p.add_argument('--sample-gzip', type=Path); p.add_argument('--band-index', type=Path)
    p.add_argument('--band', default='0x400000')
    a = p.parse_args(); text = ej.DEFAULT_TEXT
    old = ej.functions(a.functions, text); items = ej.trials(a.hypotheses, text)
    cuts = ej.join_cuts(a.cuts, items); roots = ej.funclets(a.funclets, old, text)
    require(cuts['joined_sites']==3954 and cuts['by_callee']=={'0x694fc6':3954}, 'not retained W2 cut population')
    require(len(old)==31886 and len(roots)==16230, 'not retained W0 and W2 root populations')
    r, part, _, _ = ej.evaluate(old, old, text, items, policy='w2-exact', roots=roots)
    require(r['violations']==['consistent_gaps_not_all_fully_restored'], 'W0 identity should refuse historical recovery')
    require(r['old']['union_bytes']==3957655 and r['old']['ranges']==35585, 'W0 baseline counters differ')
    out = dict(source='W0/W2 historical controls; all non-identity updates below are interval models, not actual exports',
               identity=brief(r), cut_join=cuts)
    require(bool(a.sample_gzip)==bool(a.band_index), 'provide --sample-gzip and --band-index together')
    if a.sample_gzip:
        out['bounded_pre_repair_listing'] = one_band(a.sample_gzip, a.band_index, ej.number(a.band, True), part, items)
    for mode, policy in [('consistent_to_caller', 'w2-exact'), ('split_at_metadata_roots', 'monotone'), ('all_trials', 'w2-exact')]:
        new = project(old, items, roots, mode)
        r, _, _, _ = ej.evaluate(old, new, text, items, policy=policy, roots=roots)
        out[mode] = brief(r); h = r['hypotheses']; s = h['by_verdict']['consistent']
        if mode == 'consistent_to_caller':
            require(r['violations']==['new_foreign_ownership_of_independent_funclet_root'] and
                    r['funclets']['newly_foreign_root_count']==287 and s['sites_by_ownership']=={'full':3905} and
                    s['trial_instructions_in_full_consistent_gaps']==12122 and r['delta']['gained_union_bytes']==31473,
                    'blind W2 assignment must satisfy byte target but fail external root ownership')
        elif mode == 'split_at_metadata_roots':
            require(r['passed'] and r['delta']['new_entries']==287 and s['sites_by_ownership']=={'full':3618,'wrong_owner':287}
                    and s['expected_only']==28890 and s['wrong_only']==2583 and r['delta']['gained_union_bytes']==31473,
                    'split control must preserve old ownership at identical gross gain')
        else:
            require(not r['passed'] and 'gained_bytes_not_in_approved_owner_and_gap' in r['violations'] and
                    h['gained_union_outside_unique_expected_consistent_bytes']==6117 and r['delta']['gained_union_bytes']==37590,
                    'negative/incomplete trials must not count as confirmed')
    print(json.dumps(out, indent=2, sort_keys=True, allow_nan=False))


if __name__ == '__main__':
    try:
        main()
    except (ValueError, OSError, EOFError, csv.Error) as exc:
        sys.exit(f'w2_controls: {exc}')
