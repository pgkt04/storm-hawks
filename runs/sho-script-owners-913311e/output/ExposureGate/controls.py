"""In-memory, invented metadata controls for exposure.py. No client files are read."""
import hashlib
from importlib.util import module_from_spec, spec_from_file_location
from pathlib import Path
from types import SimpleNamespace

spec = spec_from_file_location('exposure', Path(__file__).with_name('exposure.py'))
e = module_from_spec(spec)
spec.loader.exec_module(e)


def reject(label, fn, *args):
    try:
        fn(*args)
    except ValueError as exc:
        if label not in str(exc):
            raise
        return
    raise AssertionError('not rejected: '+label)


def main():
    a, b, dst, witness = 0x600000, 0x600010, 0x700000, 0x720000
    sources = {a: {(witness, dst, 'getter')}, b: {(witness+16, dst, 'protocol')}}
    manifest = (e.ROOT_HEADER + '0x600000\t0x600006\tgetter\t0x720000\t0x700000\n'
                '0x600010\t0x600011\tprotocol\t0x720010\t0x700000\n').encode('ascii')
    spans = e.proposal(manifest, sources)
    assert spans == {a: a+6, b: b+1}
    reject('non-W1', e.proposal, manifest.replace(b'getter', b'setter'), sources)
    reject('non-W1', e.proposal, manifest.replace(b'0x720010', b'0x720000'), sources)
    reject('overlap', e.proposal, manifest.replace(b'0x600006', b'0x600011'), sources)
    reject('noncanonical', e.proposal, manifest.replace(b'0x600010', b'0x0600010'), sources)
    reject('header or LF', e.proposal, manifest[:-1], sources)

    # Only the first operand is a witness. One interior and one extra entry match remain.
    raw = b'\xfe'+a.to_bytes(4, 'little')+b'\xaa'+(a+2).to_bytes(4, 'little')+a.to_bytes(4, 'little')
    image = SimpleNamespace(raw=raw, sections={'test': (witness, len(raw), 0)})
    one = {a: a+6}
    extra = e.PE.aliases(image, one, sources, e.lookup(one))
    assert extra[a] == [['test', '0x720006', '0x600002'], ['test', '0x72000a', '0x600000']]
    reject('missing W1', e.PE.aliases, image, spans, sources, e.lookup(spans))

    # Existing A -> B -> C -> B; C alone has sensitive endpoints. D cannot reach them.
    reverse = {2: {1: (10, 2), 3: (30, 2)}, 3: {2: (20, 3)}, 4: {5: (50, 4)}}
    labels = ('service', 'handler', 'checkpoint', 'checkpoint-callee', 'bind', 'invoke', 'installer', 'stopped-transfer')
    routes = e.closures(reverse, {role: {3: ['terminal', role]} for role in labels})
    for role in labels:
        assert routes[role][1] == [['0xa', '0x2'], ['0x14', '0x3'], ['terminal', role]]
        assert 4 not in routes[role] and 5 not in routes[role]
    assert e.clear_closures({5}, reverse)['0x5']['owners'] == ['0x4', '0x5']

    # The second proposed interval is skipped; it must neither gain an owner nor a link.
    row = ('00700000', 'original', '0', 'DEFAULT', '1', '00700000-00700000')
    fresh = ('00600000', 'fresh', '0', 'DEFAULT', '6', '00600000-00600005')
    plan_rows = {a: (5, 3, 'CALL', 'stop', dst, 'call-unowned-resume'),
                 a+5: (1, 2, 'RET', 'ret', 0, ''), b: (1, 2, 'RET', 'ret', 0, '')}
    header = e.SITE_HEADER.encode('ascii')
    same = b'0x600010\t1\t2\t\tRET\tret\t\t\n0x700000\t1\t2\t0x700000\tRET\tret\t\t\n'
    old = header+b'0x600000\t5\t3\t\tCALL\tstop\t0x700000\tcall-unowned-resume\n0x600005\t1\t2\t\tRET\tret\t\t\n'+same
    new = header+b'0x600000\t5\t3\t0x600000\tCALL\tcall\t0x700000\t\n0x600005\t1\t2\t0x600000\tRET\tret\t\t\n'+same
    def ledger(sites, first_owner):
        data = e.Ledger.__new__(e.Ledger)
        data.sites = sites; data.func = {dst: row}; data.services = {}
        data.pins = {name: 'unchanged' for name in (*e.FIXED, 'services.tsv')}
        data.pins['sites.tsv'] = e.sha(sites)
        data.program = SimpleNamespace(storage='stable', suffix='stable', edges={},
                                       blocks=[(a, a+6, first_owner), (b, b+1, 0), (dst, dst+1, dst)])
        return data
    before, after = ledger(old, 0), ledger(new, a)
    exported = {dst: row, a: fresh}
    facts, changes, calls, counts = e.accepted_plan(before, exported, spans, plan_rows)
    assert facts['skipped_entries'] == ['0x600010'] and counts == {a: (2, 5, 0)}
    delta = b'va\tsize\towner\n0x600000\t5\t0x600000\n0x600005\t1\t0x600000\n'
    assert facts['expected_owner_delta_sha256'] == hashlib.sha256(delta).hexdigest()
    none, no_changes, no_links, _ = e.accepted_plan(before, before.func, spans, plan_rows)
    assert none['added_sites'] == 0 and not no_changes and not no_links
    reject('unproposed', e.accepted_plan, before, exported, {}, plan_rows)
    reject('changed/removed', e.accepted_plan, before, {a: fresh}, spans, plan_rows)
    reject('fresh thunk', e.accepted_plan, before, {dst: row, a: (*fresh[:2], '1', *fresh[3:])}, spans, plan_rows)
    pins = {'proposed': e.sha(manifest), 'sites': e.sha(old)}
    receipt = dict(status='PASS_OWNER_METADATA_ONLY', authorization='none', sha256=pins,
                   baseline_layout_sha256=e.LAYOUT, listed_sites=4, **facts)
    reject('sha256', e.verify_receipt, receipt, facts, {**pins, 'sites': e.sha(new)}, 4)
    reject('skipped_entries', e.verify_receipt, {**receipt, 'skipped_entries': []}, facts, pins, 4)
    reject('expected_owner_delta_sha256', e.verify_receipt, {**receipt, 'expected_owner_delta_sha256': e.sha(b'')}, facts, pins, 4)
    e.compare_sites(before, after, changes)
    reject('site delta', e.compare_sites, before, ledger(new.replace(b'\tCALL\tcall', b'\tCALL\tservice'), a), changes)
    reject('site delta', e.compare_sites, before, ledger(new.replace(b'0x600010\t1\t2\t\t', b'0x600010\t1\t2\t0x600010\t'), a), changes)
    reject('dispatch', e.compare_sites, before, ledger(new, 0), changes)
    reject('explicit baseline', e.check_later, before, before, e.sha(new))
    reject('owner map', e.check_later, before, after, e.sha(new))
    drift = ledger(old.replace(b'0x600010', b'0x600011'), 0)
    reject('changed listing', e.check_later, before, drift, e.sha(drift.sites))
    reject('unexpected/missing', e.compare_tables, before, after, calls)
    after.program.edges[a] = (dst, a+5, '')
    assert e.compare_tables(before, after, calls)['added_calls'] == [['0x600000', '0x700000', '0x600005']]
    after.program.edges[a] = (dst, a+6, '')
    reject('wrong target', e.compare_tables, before, after, calls)
    after.program.edges[a] = (dst, a+5, ',FrameAction::open,1,0x1,0x2')
    reject('new frame', e.compare_tables, before, after, calls)
    after.program.edges[a] = (dst, a+5, '')
    after.program.edges[b] = (dst, b+1, '')
    reject('unexpected/missing', e.compare_tables, before, after, calls)
    del after.program.edges[b]
    after.services[a] = ('test', 'synthetic!binding')
    reject('new service', e.compare_tables, before, after, calls)
    print('synthetic exposure controls passed; authorization none')


if __name__ == '__main__':
    main()
