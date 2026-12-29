"""Small offline controls for whole_status.py. All modified material is synthetic and in memory."""

from io import BytesIO
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import whole_status as status


def controls():
    rejected = []

    def reject(label, reason, fn, *args):
        try:
            fn(*args)
        except ValueError as error:
            if reason not in str(error):
                raise AssertionError(f'{label}: wrong refusal {error}') from error
            rejected.append(label)
        else:
            raise AssertionError(f'accepted {label}')

    reject('duplicate_json_key', 'duplicate JSON', status.load, b'{"stops":1,"stops":0}')
    reject('nonfinite_count', 'non-integer', status.load, b'{"stops":NaN}')
    reject('traversal_in_generation_receipt', 'generation file set', status.generated_files, Path('.'),
           {**dict.fromkeys(status.GENERATED), '../outside.cpp': 'a' * 64})
    reject('missing_generation_member', 'generation file set', status.generated_files, Path('.'),
           dict.fromkeys(status.GENERATED - {'sites.tsv'}))

    rows = (status.SITE_HEADER + b'0x401000\t1\t0\t0x401000\tNOP\tnative\t\t\n'
            b'0x401001\t2\t3\t0x401000\tCALL\tstop\t\timport:test\n')
    counts = {b'0x401000': [3, 2, 3, 1]}

    def tally(data, owners=counts):
        return status.recount(BytesIO(data), owners, {b'0x401001'}, iter([(0x401003, status.TEXT_END)]))

    measured, affected, reasons, sites = tally(rows)
    if (measured['stops'], measured['stopped_ops'], affected, reasons) != (1, 3, 1, {'import:test': 1}):
        raise AssertionError('incorrect explicit stop census')
    reject('missing_reason', 'unnamed stop', tally, rows.replace(b'import:test', b''))
    reject('invented_kind', 'invalid site', tally, rows.replace(b'stop', b'unknown'))
    reject('changed_function_ops', 'function counts', tally, rows, {b'0x401000': [3, 2, 4, 1]})
    reject('all_stops_removed', 'no explicit stop', tally, rows.replace(b'stop\t\timport:test', b'native\t\t'),
           {b'0x401000': [3, 2, 3, 0]})
    reject('shifted_gap', 'gap and site', tally, rows.replace(b'0x401001', b'0x401002'))
    gap = b'start\tend_exclusive\tbytes\tsha256\n0x401000\t0x401002\t2\t' + status.sha(b'AB').encode() + b'\n'
    image = bytes(status.TEXT_BEGIN - status.IMAGE_BASE) + b'AB'
    reject('changed_unlisted_bytes', 'unlisted bytes', list,
           status.gap_ranges(BytesIO(gap), BytesIO(b'AC'), image))
    reject('extra_unlisted_bytes', 'extra unlisted', list,
           status.gap_ranges(BytesIO(gap), BytesIO(b'ABC'), image))

    stop = dict(sites[0x401001], cause='emitted-stop', steps=1, rank=1, destination=None,
                pending_resumes=[], checkpoint=None)
    frontier = dict(states=2, max_states=10, max_depth=4, truncated=False, cut_edges={}, first_stops=[stop])
    start = dict(frontier=frontier, entry_va=status.ENTRY, native_review=[], scope=status.START_SCOPE,
                 checkpoint_review=[], script_review=[])
    reject('stale_frontier', 'stale startup', status.check_stops, start, [],
           {0x401001: dict(sites[0x401001], reason='different')})
    reject('empty_frontier', 'missing or incomplete', status.startup_points,
           dict(start, frontier=dict(frontier, first_stops=[])), [])
    reject('injected_launch', 'unexpected startup', status.startup_points,
           dict(start, trusted_launch_observations=1), [])
    reject('review_as_runtime', 'review root', status.startup_points,
           dict(start, native_review=[dict(name='test', entry=status.ENTRY, states=2, truncated=False,
                                           first_stops=[stop], stop_count=1, review_only=False)]), [])

    function = b'001000 0 0 whole::fn_00694faa()\n'
    operation = b'002000 0 0 whole::op_synthetic()\n'
    wanted = {status.ENTRY.encode()}
    linked = status.map_counts(BytesIO(function*2 + operation), wanted)
    reject('ambiguous_symbol', 'conflicting link', status.map_counts,
           BytesIO(function + function.replace(b'001000', b'003000') + operation), wanted)
    reject('same_count_different_function', 'link function', status.map_counts,
           BytesIO(function.replace(b'694faa', b'694fab') + operation), wanted)
    stats = dict(functions=1, blocks=1, instruction_bodies=1, entry=status.ENTRY)
    actual = dict(bytes=4, sha256=status.sha(b'ABCD'))
    receipt = dict(linked, **actual, imports={'synthetic.dll': ['example']}, scope=status.LINK_SCOPE)
    status.check_link(receipt, stats, linked, actual)
    for label, change in [('different_same_size_executable', dict(sha256=status.sha(b'ABCE'))),
                          ('size_mismatch', dict(bytes=5)), ('boolean_not_count', dict(functions=True)),
                          ('link_launch_claim', dict(launch_clearance=True)), ('wrong_rva', dict(entry_symbol_rva='0x0'))]:
        reject(label, 'link receipt', status.check_link, dict(receipt, **change), stats, linked, actual)
    reject('operation_count', 'link map counts', status.check_link, receipt, dict(stats, instruction_bodies=2),
           linked, actual)

    current = dict(schema=status.SCHEMA, status=status.BLOCKED, **status.NO_LAUNCH,
                   link=actual, counts=measured, inputs=status.PINS)
    snapshot = status.record(current)
    pin = snapshot['replay_sha256']
    verified = status.verify(status.load(status.encoded(snapshot)), pin, current)
    if not verified['replay_verified'] or verified['launch_clearance']:
        raise AssertionError('wrong static replay result')
    changed = dict(current, inputs=dict(status.PINS, client='a' * 64))
    reject('changed_client', 'replay drift', status.verify, snapshot, pin, changed)
    reject('recomputed_untrusted_record', 'untrusted replay', status.verify, status.record(changed), pin, changed)
    reject('edited_record', 'untrusted replay', status.verify, dict(snapshot, record=changed), pin, current)
    reject('missing_pin', 'pin required', status.verify, snapshot, None, current)
    reject('extra_record_keys', 'replay drift', status.verify, dict(snapshot, observed=True), pin, current)
    for field, value in [('launch_clearance', True), ('trusted_launch_observations', 1), ('runtime', 'observed')]:
        reject(field, 'launch evidence', status.record, dict(current, **{field: value}))
    return dict(kind='synthetic_static_controls', rejected=len(rejected), cases=rejected, launch_clearance=False)


if __name__ == '__main__':
    print(json.dumps(controls(), indent=2))
