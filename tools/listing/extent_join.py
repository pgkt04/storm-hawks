"""Compare W0-schema function exports by exact byte ownership, never by hull size."""

from __future__ import annotations

import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
from dataclasses import dataclass
import gzip
from itertools import groupby
import json
from pathlib import Path
import re
import sys

FUNCTIONS = "entry_va name thunk name_source body_byte_count inclusive_ranges".split()
HYPOTHESES = "site w0_entry lo end_exclusive verdict decoded_instructions owned_after_trial_bytes".split()
CUTS = "w0_entry w0_label call_site callee gap_lo gap_hi_exclusive gap_bytes reached_bytes".split()
FUNCLETS = "va kind w0_entry label stubs".split()
VERDICTS = ("consistent", "incomplete_disassembly", "unproven_limit")
DEFAULT_TEXT = (0x401000, 0x8A37F7)
HEX = re.compile(r"(?:0[xX])?[0-9A-Fa-f]+\Z")
DEC = re.compile(r"[0-9]+\Z")


def number(text, hexadecimal=False):
    if not (HEX if hexadecimal else DEC).fullmatch(text):
        raise ValueError(f"invalid {'hex' if hexadecimal else 'decimal'} number {text!r}")
    return int(text, 16 if hexadecimal else 10)


def table(path, header):
    with path.open(encoding="utf-8-sig", newline="") as f:
        rows = csv.reader(f, delimiter="\t", strict=True)
        if next(rows, None) != header:
            raise ValueError(f"{path}: expected {header!r} header")
        for row in rows:
            if len(row) != len(header):
                raise ValueError(f"{path}:{rows.line_num}: expected {len(header)} fields")
            yield rows.line_num, row


def functions(path, text):
    bodies = {}
    for line, (entry, name, thunk, source, count, fragments) in table(path, FUNCTIONS):
        try:
            va = number(entry, True)
            if va in bodies:
                raise ValueError(f"duplicate entry {va:#x}")
            if not name or not source or thunk not in ("0", "1"):
                raise ValueError("invalid function metadata")
            spans = []
            for item in fragments.split(";"):
                left, right = item.split("-")
                a, b = number(left, True), number(right, True) + 1
                if not text[0] <= a < b <= text[1]:
                    raise ValueError(f"inverted or out-of-bounds range {item}")
                spans.append((a, b))
            spans.sort()
            if any(a < prev_end for (_, prev_end), (a, _) in zip(spans, spans[1:])):
                raise ValueError("overlapping ranges within one record")
            if sum(b - a for a, b in spans) != number(count):
                raise ValueError("body_byte_count differs from sum of inclusive range widths")
            if not any(a <= va < b for a, b in spans):
                raise ValueError("entry not in its own ranges")
            bodies[va] = spans
        except ValueError as exc:
            raise ValueError(f"{path}:{line}: {exc}") from exc
    return bodies


@dataclass(frozen=True)
class Trial:
    site: int
    owner: int
    lo: int
    end: int
    verdict: str
    decoded: int
    owned: int


def trials(path, text):
    result = []
    sites = set()
    for line, (site, entry, lo, hi, verdict, count, owned) in table(path, HYPOTHESES):
        try:
            t = Trial(
                *(number(v, True) for v in (site, entry, lo, hi)), verdict, number(count), number(owned)
            )
            if not text[0] <= t.site < t.lo < t.end <= text[1] or t.site in sites:
                raise ValueError("outside text, empty/reversed interval, or duplicate site")
            width = t.end - t.lo
            if (
                verdict not in VERDICTS
                or t.decoded > width
                or (verdict == "consistent" and not (width <= 15 * t.decoded and t.owned == width))
                or (verdict != "consistent" and t.owned != 0)
            ):
                raise ValueError("inconsistent W2 verdict/counters")
            result.append(t)
            sites.add(t.site)
        except ValueError as exc:
            raise ValueError(f"{path}:{line}: {exc}") from exc
    result.sort(key=lambda t: t.lo)
    if any(t.end > u.lo for t, u in zip(result, result[1:])):
        raise ValueError(f"{path}: overlapping trial gaps would double count evidence")
    return result


def join_cuts(path, items):
    """Check the entire site-key set; counts alone cannot detect substituted sites."""
    index = {t.site: t for t in items}
    seen = set()
    callees = Counter()
    reached_total = 0
    for line, (owner, _, site, callee, lo, end, size, reached) in table(path, CUTS):
        try:
            site, owner, lo, end, callee = (number(v, True) for v in (site, owner, lo, end, callee))
            size, reached = number(size), number(reached)
            t = index.get(site)
            if (
                not t
                or site in seen
                or (owner, lo, end) != (t.owner, t.lo, t.end)
                or size != end - lo
                or reached > size
            ):
                raise ValueError(f"duplicate, unmatched or inconsistent cut at {site:#x}")
            seen.add(site)
            callees[hex(callee)] += 1
            reached_total += reached
        except ValueError as exc:
            raise ValueError(f"{path}:{line}: {exc}") from exc
    if len(seen) != len(items):
        raise ValueError(f"{path}: {len(items) - len(seen)} hypothesis sites lack matching cuts")
    return dict(joined_sites=len(seen), by_callee=dict(callees), reached_bytes=reached_total)


def funclets(path, old, text):
    roots = {}
    for line, (va, category, is_entry, _, _) in table(path, FUNCLETS):
        point = number(va, True)
        if (
            not text[0] <= point < text[1]
            or point in roots
            or category not in ("unwind", "catch")
            or is_entry not in ("0", "1")
            or (is_entry == "1") != (point in old)
        ):
            raise ValueError(f"{path}:{line}: invalid, duplicate or stale W0 funclet entry")
        roots[point] = category
    return roots


def observe_funclets(roots, part):
    counts = defaultdict(Counter)
    foreign = {}

    def disposition(point, owners):
        if len(owners) > 1:
            return "duplicate"
        return "unowned" if not owners else "self" if point == owners[0] else "foreign"

    for point, category in roots.items():
        before, after = part.states[bisect_right(part.starts, point) - 1]
        x, y = disposition(point, before), disposition(point, after)
        counts[category][f"{x}->{y}"] += 1
        if y == "foreign" and after != before:
            foreign[hex(point)] = hex(after[0])
    return dict(
        roots=len(roots),
        entry_byte_transitions=dict(counts),
        newly_foreign_root_count=len(foreign),
        newly_foreign_root_owners=foreign,
    )


class Ownership:
    """Complete partition at either table's owner-set boundaries. [lo,end) always."""

    def __init__(self, old, new, text):
        events = []
        for side, bodies in enumerate((old, new)):
            for va, spans in bodies.items():
                for a, b in spans:
                    events.extend(((a, False, side, va), (b, True, side, va)))
        # At an equal address remove ending spans before adding adjacent ones.
        events.sort(key=lambda e: (e[0], not e[1]))
        active = (set(), set())
        self.starts, self.states = [], []
        self.limit = text[1]
        if not events or events[0][0] != text[0]:
            self.starts.append(text[0])
            self.states.append(((), ()))
        for addr, changes in groupby(events, key=lambda e: e[0]):
            for _, ending, side, va in changes:
                (active[side].remove if ending else active[side].add)(va)
            if addr < self.limit:
                state = tuple(sorted(active[0])), tuple(sorted(active[1]))
                if not self.states or state != self.states[-1]:
                    self.starts.append(addr)
                    self.states.append(state)
        self.starts.append(self.limit)

    def slices(self, lo, end):
        i = bisect_right(self.starts, lo) - 1
        while lo < end:
            hi = min(end, self.starts[i + 1])
            yield lo, hi, *self.states[i]
            i += 1
            lo = hi

    def instruction(self, lo, end):
        i = bisect_right(self.starts, lo) - 1
        x, y = self.states[i]
        if end <= self.starts[i + 1]:
            return kind(x), kind(y)
        kinds = [kind(x), kind(y)]
        for _, _, before, after in self.slices(self.starts[i + 1], end):
            for side, first, rest in ((0, x, before), (1, y, after)):
                if len(rest) > 1:
                    kinds[side] = "duplicate"
                elif kinds[side] != "duplicate" and rest != first:
                    kinds[side] = "crossing"
        return tuple(kinds)


def kind(owners):
    return "duplicate" if len(owners) > 1 else "whole" if owners else "unowned"


def ratio(n, d):
    return {"numerator": n, "denominator": d, "ratio": n / d if d else None}


def compare(old, new, text, partition):
    snapshots = [
        dict(
            entries=len(bodies),
            ranges=sum(map(len, bodies.values())),
            union_bytes=0,
            duplicate_owner_bytes=0,
            excess_owner_bytes=0,
        )
        for bodies in (old, new)
    ]
    added = Counter()
    lost = Counter()
    gap = Counter()
    gained_union = lost_union = 0
    for a, b, before, after in partition.slices(*text):
        width = b - a
        for s, owners in zip(snapshots, (before, after)):
            if owners:
                s["union_bytes"] += width
                if len(owners) > 1:
                    s["duplicate_owner_bytes"] += width
                    s["excess_owner_bytes"] += width * (len(owners) - 1)
        if before == after:
            continue
        if before and not after:
            lost_union += width
        if after and not before:
            gained_union += width
            if len(after) > 1:
                category = "duplicate_new_owners"
            elif (spans := old.get(after[0])) is None:
                category = "new_entry"
            elif a < spans[0][0]:
                category = "before_old_body"
            elif a >= spans[-1][1]:
                category = "after_old_body"
            else:
                category = "interior_old_gap"
            gap[category] += width
        for entry in before:
            if entry not in after:
                lost[entry] += width
        for entry in after:
            if entry not in before:
                added[entry] += width
    baseline, updated = (s["union_bytes"] for s in snapshots)
    for s in snapshots:
        s["text_coverage"] = ratio(s["union_bytes"], text[1] - text[0])
    retained = len(old.keys() & new.keys())
    delta = dict(
        retained_entries=retained,
        missing_entries=len(old) - retained,
        new_entries=len(new) - retained,
        retained_entry_ratio=ratio(retained, len(old)),
        entries_gaining_own_bytes=len(added),
        entries_losing_own_bytes=len(lost),
        entries_losing_bytes_despite_nonnegative_net=sum(added[k] >= v for k, v in lost.items()),
        gained_owner_assignments_bytes=sum(added.values()),
        lost_owner_assignments_bytes=sum(lost.values()),
        gained_union_bytes=gained_union,
        lost_union_bytes=lost_union,
        net_union_bytes=updated - baseline,
        gained_union_origin_bytes=dict(sorted(gap.items())),
        net_vs_old_union=ratio(updated - baseline, baseline),
        net_vs_text=ratio(updated - baseline, text[1] - text[0]),
    )
    faults = [
        f"{label}_duplicate_ownership"
        for s, label in zip(snapshots, ("old", "new"))
        if s["duplicate_owner_bytes"]
    ]
    if delta["missing_entries"]:
        faults.append("missing_old_entry")
    if lost:
        faults.append("old_owner_lost_bytes")
    return dict(old=snapshots[0], new=snapshots[1], delta=delta), (added, lost), faults


def observe_trials(items, partition, old):
    """Each gap byte is exactly one of expected-only, unowned, wrong-only or ambiguous."""
    by_verdict = {}
    records = []
    for t in items:
        if t.owner not in old or any(
            before != (t.owner,) for _, _, before, _ in partition.slices(t.site, t.lo)
        ):
            raise ValueError(
                f"trial {t.site:#x}: baseline owner does not contain entire site-to-gap interval"
            )
        row = dict(expected_only=0, unowned=0, wrong_only=0, ambiguous=0)
        for a, b, before, after in partition.slices(t.lo, t.end):
            if before:
                raise ValueError(f"trial {t.site:#x}: its claimed baseline gap is already owned at {a:#x}")
            k = (
                "ambiguous"
                if len(after) > 1
                else "unowned"
                if not after
                else "expected_only"
                if after[0] == t.owner
                else "wrong_only"
            )
            row[k] += b - a
        status = (
            "ambiguous"
            if row["ambiguous"]
            else "wrong_owner"
            if row["wrong_only"]
            else "absent"
            if not row["expected_only"]
            else "partial"
            if row["unowned"]
            else "full"
        )
        row["status"] = status
        records.append(row)
        s = by_verdict.setdefault(
            t.verdict,
            dict(
                sites=0,
                trial_decoded_instructions=0,
                trial_owned_bytes=0,
                gap_bytes=0,
                expected_only=0,
                unowned=0,
                wrong_only=0,
                ambiguous=0,
                sites_by_ownership=Counter(),
                trial_instructions_in_full_consistent_gaps=0,
            ),
        )
        s["sites"] += 1
        s["gap_bytes"] += t.end - t.lo
        s["trial_decoded_instructions"] += t.decoded
        s["trial_owned_bytes"] += t.owned
        s["sites_by_ownership"][status] += 1
        for k in ("expected_only", "unowned", "wrong_only", "ambiguous"):
            s[k] += row[k]
        if t.verdict == "consistent" and status == "full":
            s["trial_instructions_in_full_consistent_gaps"] += t.decoded
    return by_verdict, records


def extents(path):
    """Extent evidence only; no decoding, emulation, or inference from a function byte count."""
    if path.suffix.lower() == ".tsv":
        for line, (va, width) in table(path, ["va", "bytes"]):
            try:
                yield number(va, True), number(width)
            except ValueError as exc:
                raise ValueError(f"{path}:{line}: {exc}") from exc
    else:
        opener = gzip.open if path.suffix.lower() == ".gz" else open
        with opener(path, "rb") as f:
            yield from json_extents(f, path)


def json_extents(stream, source):
    for line, raw in enumerate(stream, 1):
        try:
            row = json.loads(raw)
        except ValueError as exc:
            raise ValueError(f"{source}:{line}: invalid JSON") from exc
        if (
            not isinstance(row, list)
            or len(row) != 4
            or type(row[0]) is not int
            or type(row[1]) is not int
            or not isinstance(row[2], str)
            or not isinstance(row[3], list)
        ):
            raise ValueError(f"{source}:{line}: expected [integer VA,integer width,mnemonic,ops]")
        yield row[0], row[1]


def valid_extents(stream, source, text):
    cursor, limit = text
    for a, width in stream:
        b = a + width
        if not (cursor <= a < b <= limit and 1 <= width <= 15):
            raise ValueError(f"{source}: invalid, overlapping, unsorted or out-of-text instruction at {a:#x}")
        cursor = b
        yield a, width


def paired_extents(stream, prior, stats):
    if prior is None:
        for a, width in stream:
            yield a, width, None
        return
    prev = next(prior, None)
    for a, width in stream:
        while prev is not None and prev[0] < a:
            stats["old_only"] += 1
            stats["old_only_bytes"] += prev[1]
            prev = next(prior, None)
        if prev is not None and prev[0] == a:
            state = "unchanged_extent" if prev[1] == width else "resized_at_same_start"
            if state == "resized_at_same_start":
                stats["old_resized_bytes"] += prev[1]
                stats["new_resized_bytes"] += width
            prev = next(prior, None)
        else:
            state = "new_only"
            stats["new_only_bytes"] += width
        stats[state] += 1
        yield a, width, state
    while prev is not None:
        stats["old_only"] += 1
        stats["old_only_bytes"] += prev[1]
        prev = next(prior, None)


def listing_counts(stream, source, text, partition, items, records, prior=None):
    j = 0
    total = nbytes = 0
    actual = Counter()
    in_consistent_expected = Counter()
    old_stream = None if prior is None else valid_extents(extents(prior), prior, text)
    patterns = Counter()
    transitions = Counter()
    newly_whole_bytes = listed_gained_bytes = 0
    for rec in records:
        rec.update(
            listed_gap_instructions=0,
            listed_gap_bytes=0,
            listed_expected_instructions=0,
            listed_expected_bytes=0,
            listed_boundary_crossers=0,
        )
    for a, width, state in paired_extents(valid_extents(stream, source, text), old_stream, actual):
        b = a + width
        total += 1
        nbytes += width
        before, after = partition.instruction(a, b)
        k = f"{before}->{after}"
        patterns[k] += 1
        transitions[k] += width
        if before != "whole" and after == "whole":
            newly_whole_bytes += width
            # Credit just previously unowned bytes, not the old prefix of a newly whole instruction.
            listed_gained_bytes += (
                width
                if before == "unowned"
                else sum(hi - lo for lo, hi, owners, _ in partition.slices(a, b) if not owners)
            )
        while j < len(items) and items[j].end <= a:
            j += 1
        i = j
        while i < len(items) and items[i].lo < b:
            t = items[i]
            rec = records[i]
            if t.lo <= a and b <= t.end:
                rec["listed_gap_instructions"] += 1
                rec["listed_gap_bytes"] += width
                if after == "whole" and partition.states[bisect_right(partition.starts, a) - 1][1] == (
                    t.owner,
                ):
                    rec["listed_expected_instructions"] += 1
                    rec["listed_expected_bytes"] += width
                    if state is not None and t.verdict == "consistent":
                        in_consistent_expected[state] += 1
            else:
                rec["listed_boundary_crossers"] += 1
            i += 1
    matched = sum(
        t.verdict == "consistent"
        and rec["status"] == "full"
        and not rec["listed_boundary_crossers"]
        and rec["listed_expected_bytes"] == t.end - t.lo
        and rec["listed_expected_instructions"] == t.decoded
        for t, rec in zip(items, records)
    )
    extent_delta = None
    if prior is not None:
        extent_delta = {
            key: actual[key]
            for key in (
                "old_only",
                "new_only",
                "unchanged_extent",
                "resized_at_same_start",
                "old_only_bytes",
                "new_only_bytes",
                "old_resized_bytes",
                "new_resized_bytes",
            )
        }
        extent_delta.update(
            old_instructions=actual["old_only"]
            + actual["unchanged_extent"]
            + actual["resized_at_same_start"],
            net_instructions=actual["new_only"] - actual["old_only"],
            added_exact_extents=actual["new_only"] + actual["resized_at_same_start"],
            removed_exact_extents=actual["old_only"] + actual["resized_at_same_start"],
            net_listed_bytes=actual["new_only_bytes"]
            + actual["new_resized_bytes"]
            - actual["old_only_bytes"]
            - actual["old_resized_bytes"],
            in_consistent_expected_owner=dict(in_consistent_expected),
        )
    return dict(
        listed_instructions=total,
        listed_bytes=nbytes,
        observed_extent_delta=extent_delta,
        old_to_new_ownership_count=dict(sorted(patterns.items())),
        old_to_new_ownership_bytes=dict(sorted(transitions.items())),
        newly_wholly_owned_instructions=sum(
            n for k, n in patterns.items() if not k.startswith("whole->") and k.endswith("->whole")
        ),
        newly_wholly_owned_instruction_bytes=newly_whole_bytes,
        gained_union_bytes_in_whole_unique_instructions=listed_gained_bytes,
        listed_instructions_wholly_in_expected_owner_and_gap=sum(
            r["listed_expected_instructions"] for r in records
        ),
        listed_bytes_wholly_in_expected_owner_and_gap=sum(r["listed_expected_bytes"] for r in records),
        full_consistent_gaps_matching_listing_width_and_count=matched,
    )


def evaluate(
    old,
    new,
    text,
    items=None,
    listing=None,
    policy="monotone",
    roots=None,
    prior=None,
    require_listed_gains=False,
):
    if not old:
        raise ValueError("baseline contains no function records")
    part = Ownership(old, new, text)
    result, changes, faults = compare(old, new, text, part)
    result["funclets"] = None if roots is None else observe_funclets(roots, part)
    if roots is not None and result["funclets"]["newly_foreign_root_count"]:
        faults.append("new_foreign_ownership_of_independent_funclet_root")
    records = []
    consistent = {}
    if items is not None:
        by_verdict, records = observe_trials(items, part, old)
        consistent = by_verdict.get("consistent", {})
        credit = consistent.get("expected_only", 0)
        result["hypotheses"] = dict(
            sites=len(items),
            distinct_owners=len({t.owner for t in items}),
            by_verdict=by_verdict,
            consistent_byte_recall=ratio(credit, consistent.get("gap_bytes", 0)),
            consistent_share_of_gained_union=ratio(credit, result["delta"]["gained_union_bytes"]),
            gained_union_outside_unique_expected_consistent_bytes=result["delta"]["gained_union_bytes"]
            - credit,
        )
    else:
        result["hypotheses"] = None
    if (prior is not None or require_listed_gains) and listing is None:
        raise ValueError("--old-instructions and --require-listed-gains require --instructions")
    result["listing"] = (
        None
        if listing is None
        else listing_counts(extents(listing), listing, text, part, items or (), records, prior)
    )
    if listing is not None:
        coverage = result["listing"]
        gains = result["delta"]["gained_union_bytes"]
        listed = coverage["gained_union_bytes_in_whole_unique_instructions"]
        coverage["unsubstantiated_gained_union_bytes"] = gains - listed
        coverage["whole_instruction_coverage_of_gained_union"] = ratio(listed, gains)
        if require_listed_gains and listed != gains:
            faults.append("newly_owned_bytes_without_whole_unique_listed_instructions")
    result["require_listed_gains"] = require_listed_gains
    if policy == "w2-exact":
        if not consistent:
            raise ValueError("w2-exact requires at least one consistent W2 hypothesis")
        if any(s["wrong_only"] for s in by_verdict.values()):
            faults.append("w2_gap_owner_mismatch")
        if result["delta"]["new_entries"]:
            faults.append("unexpected_new_entries")
        if consistent["sites_by_ownership"]["full"] != consistent["sites"]:
            faults.append("consistent_gaps_not_all_fully_restored")
        if result["hypotheses"]["gained_union_outside_unique_expected_consistent_bytes"]:
            faults.append("gained_bytes_not_in_approved_owner_and_gap")
        if (
            listing is not None
            and result["listing"]["full_consistent_gaps_matching_listing_width_and_count"]
            != consistent["sites"]
        ):
            faults.append("listing_does_not_support_all_consistent_extents_and_counts")
    result.update(
        text_half_open_hex=[hex(v) for v in text], policy=policy, passed=not faults, violations=faults
    )
    return result, part, changes, records


def details(dest, part, old, new, changes, items, records):
    dest.mkdir(parents=True, exist_ok=True)

    def save(name, header, rows):
        with (dest / name).open("w", encoding="utf-8", newline="") as f:
            w = csv.writer(f, delimiter="\t", lineterminator="\n")
            w.writerow(header)
            w.writerows(rows)

    added, lost = changes

    def entry_deltas():
        for x in sorted(added.keys() | lost.keys()):
            old_bytes = sum(b - a for a, b in old.get(x, ()))
            net = added[x] - lost[x]
            yield (
                hex(x),
                int(x in old),
                int(x in new),
                old_bytes,
                old_bytes + net,
                added[x],
                lost[x],
                net,
                net / old_bytes if old_bytes else "",
            )

    save(
        "entry-deltas.tsv",
        (
            "entry",
            "old_entry",
            "new_entry",
            "old_bytes",
            "new_bytes",
            "gained_bytes",
            "lost_bytes",
            "net_bytes",
            "net_over_old",
        ),
        entry_deltas(),
    )

    def owners(v):
        return ";".join(map(hex, v))

    save(
        "ownership.tsv",
        ("lo", "end_exclusive", "old_owners", "new_owners"),
        (
            (hex(a), hex(b), owners(x), owners(y))
            for a, b, x, y in part.slices(part.starts[0], part.limit)
            if x != y or len(x) > 1 or len(y) > 1
        ),
    )
    fields = list(records[0]) if records else []
    save(
        "hypotheses.tsv",
        HYPOTHESES + fields,
        (
            (
                hex(t.site),
                hex(t.owner),
                hex(t.lo),
                hex(t.end),
                t.verdict,
                t.decoded,
                t.owned,
                *(rec[k] for k in fields),
            )
            for t, rec in zip(items or (), records)
        ),
    )


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("old", type=Path)
    p.add_argument("new", type=Path)
    p.add_argument(
        "--text",
        nargs=2,
        metavar=("HEX_LO", "HEX_END"),
        default=list(map(hex, DEFAULT_TEXT)),
        help="half-open text VA bounds, default 401000 8a37f7",
    )
    p.add_argument("--hypotheses", type=Path, help="W2 return-hypothesis.tsv")
    p.add_argument(
        "--cuts", type=Path, help="independent W2 cut_ranges.tsv; require exact by-site/entry/gap join"
    )
    p.add_argument(
        "--funclets",
        type=Path,
        help="W2 funclets.tsv; reject newly capturing an independent root byte under another entry",
    )
    p.add_argument(
        "--instructions",
        type=Path,
        help="observed post-repair instruction extents: W2-format JSONL[.gz] or va(hex)/bytes(decimal) TSV",
    )
    p.add_argument(
        "--old-instructions",
        type=Path,
        help="optional matching-scope baseline listing; distinguish new starts, removed starts and resized instructions from ownership changes",
    )
    p.add_argument(
        "--require-listed-gains",
        action="store_true",
        help="require each newly owned union byte to lie in a whole, uniquely owned instruction of the supplied new listing",
    )
    p.add_argument("--policy", choices=("monotone", "w2-exact"), default="monotone")
    p.add_argument("--details", type=Path, help="directory for full entry, owner and site TSV reports")
    args = p.parse_args()
    try:
        text = tuple(number(v, True) for v in args.text)
        if not 0 <= text[0] < text[1] <= 1 << 32:
            raise ValueError("expected nonempty PE32 address range")
        old = functions(args.old, text)
        new = functions(args.new, text)
        items = None if args.hypotheses is None else trials(args.hypotheses, text)
        if args.cuts is not None and items is None:
            raise ValueError("--cuts requires --hypotheses")
        cut_check = None if args.cuts is None else join_cuts(args.cuts, items)
        roots = None if args.funclets is None else funclets(args.funclets, old, text)
        result, part, changes, records = evaluate(
            old,
            new,
            text,
            items,
            args.instructions,
            args.policy,
            roots,
            args.old_instructions,
            args.require_listed_gains,
        )
        result["cut_join"] = cut_check
        if args.details is not None:
            inputs = {
                x.resolve()
                for x in (
                    args.old,
                    args.new,
                    args.hypotheses,
                    args.cuts,
                    args.funclets,
                    args.instructions,
                    args.old_instructions,
                )
                if x is not None
            }
            if any(
                (args.details / name).resolve() in inputs
                for name in ("entry-deltas.tsv", "ownership.tsv", "hypotheses.tsv")
            ):
                raise ValueError("--details would overwrite an input")
            details(args.details, part, old, new, changes, items, records)
        print(json.dumps(result, indent=2, sort_keys=True, allow_nan=False))
        return 0 if result["passed"] else 1
    except (OSError, ValueError, EOFError, csv.Error) as exc:
        print(f"extent_join: {exc}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())
