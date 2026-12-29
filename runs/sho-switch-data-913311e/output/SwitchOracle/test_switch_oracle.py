"""Invented static ledgers only; adversarial consumer controls, never a guest program."""
import importlib.util
import io
from hashlib import sha256
import json
from pathlib import Path
import struct
import tempfile
import unittest

HERE = Path(__file__).resolve().parent


def module(path):
    spec = importlib.util.spec_from_file_location(path.stem, path)
    loaded = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(loaded)
    return loaded


O = module(HERE / 'switch_oracle.py')
F = module(HERE.parent / 'SwitchLedger/frontier.py')
ROOT = 0x61802000
CALLER = ROOT + 0x100
PC = ROOT + 5
TABLE = ROOT + 0x180
TARGETS = (0x20, 0x40, 0x50, 0x40, 0x30)


def digest(raw):
    return sha256(raw).hexdigest()


class Graph:
    """A cycle, trap, two merging arms, delayed blocker, decoy RET, separate caller."""
    def __init__(self, targets=TARGETS):
        self.data = bytearray(0x300)
        self.rows = {}
        self.targets = tuple(ROOT + offset for offset in targets)
        self.add(0, bytes((0x83, 0xfb, len(targets)-1)), 'CMP', 'native', ops=10)
        self.add(3, b'\x77\x5b', 'JA', 'branch', target=ROOT + 0x60, ops=3)
        self.add(5, b'\xff\x24\x9d' + struct.pack('<I', TABLE), 'JMP', 'switch', ops=4)
        self.add(12, b'\xc3', 'RET', 'ret')
        self.branch(0x20, 0x20)
        self.add(0x30, b'\xf4', 'HLT', 'stop', reason='instruction:HLT')
        for n in (0x40, 0x50, 0x60):
            self.branch(n, 0x70)
        self.add(0x70, b'\x90', 'NOP', 'stop', reason='instruction:NOP')
        self.add(0x71, b'\xc3', 'RET', 'ret')
        self.add(0x100, b'\xe8' + struct.pack('<i', -0x105), 'CALL', 'call', target=ROOT, owner=CALLER)
        self.add(0x105, b'\xcc', 'INT3', 'stop', reason='instruction:INT3', owner=CALLER)
        struct.pack_into(f'<{len(targets)}I', self.data, TABLE - ROOT, *self.targets)

    def read(self, va, size):
        if not ROOT <= va < va + size <= ROOT + len(self.data):
            raise ValueError('outside invented bytes')
        return bytes(self.data[va-ROOT:va-ROOT+size])

    def read_text(self, va, size):
        return self.read(va, size)

    def add(self, offset, raw, name, kind, *, target=None, reason='', owner=ROOT, ops=1):
        self.data[offset:offset+len(raw)] = raw
        self.rows[ROOT + offset] = [hex(ROOT + offset), str(len(raw)), str(ops), hex(owner), name, kind,
                                    hex(target) if target is not None else '', reason]

    def branch(self, offset, dest):
        self.add(offset, struct.pack('<Bb', 0xeb, dest - offset - 2), 'JMP', 'branch', target=ROOT + dest)

    def sidecar(self):
        prefix = '\t'.join(map(hex, (PC, ROOT, ROOT, ROOT+3, ROOT+0x60, 12, TABLE)))
        return (b'pc\towner\tcmp\tja\tdefault\treg\ttable\ttargets\n' + prefix.encode() + b'\t' +
                ','.join(map(hex, self.targets)).encode() + b'\n')

    def files(self):
        lines = ['va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason']
        lines.extend('\t'.join(self.rows[pc]) for pc in sorted(self.rows))
        return {'switches.tsv': self.sidecar(), 'sites.tsv': ('\n'.join(lines)+'\n').encode(),
                'functions.tsv': b'entry_va\tname\tthunk\tstops\n61802000\tinner\t0\t2\n61802100\touter\t0\t1\n'}

    def model(self):
        ledger = F.Ledger([self.rows[va] for va in sorted(self.rows)], [ROOT, CALLER],
                          switches=F.switch_rows(self.sidecar()), nonthunks={ROOT, CALLER}, pe=self)
        return F.Classifier(ledger, [ROOT, CALLER])


def publish(path, files):
    pins = {name: digest(data) for name, data in files.items()}
    for name, data in files.items():
        (path / name).write_bytes(data)
    (path / 'generated.json').write_text(json.dumps({'files': pins}), encoding='ascii')
    return pins


class GraphControls(unittest.TestCase):
    def test_merge_keeps_required_blocker_but_not_duplicate_paths(self):
        graph = Graph()
        model = graph.model()
        r = model.classify(ROOT)
        self.assertEqual(model.node(PC).next, graph.targets)
        self.assertEqual(r['label'], 'blocked-unless-error')
        self.assertEqual(r['stops'], {ROOT + 0x30: 'never-return', ROOT + 0x70: 'required'})
        self.assertEqual(r['required'], {ROOT + 0x70})
        self.assertEqual(r['site'], ROOT + 0x70)
        self.assertNotIn(PC + 7, model.bodies[ROOT].nodes)
        self.assertNotIn(CALLER + 5, model.classify(CALLER)['stops'])
        bound = O.startup_bound(graph.rows.__getitem__, ROOT, set(), O.vectors(graph.sidecar()))
        self.assertEqual(bound, {ROOT + n for n in (0, 3, 5, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70)})

    def test_one_distinct_late_arm_enables_structural_resume(self):
        g = Graph((0x20, 0x40, 0x40, 0x30, 0x50))
        g.add(0x50, b'\xc3', 'RET', 'ret')
        model = g.model()
        r = model.classify(ROOT)
        self.assertEqual((r['label'], r['required']), ('open-path', frozenset()))
        self.assertEqual(r['stops'], {ROOT+0x30: 'never-return', ROOT+0x70: 'optional'})
        self.assertIn(CALLER + 5, model.classify(CALLER)['stops'])
        self.assertEqual(model.node(PC).next[-1], ROOT+0x50)

    def test_all_cycles_and_decoy_ret_cannot_prove_return(self):
        g = Graph((0x20, 0x40, 0x20))
        g.branch(0x40, 0x50)
        g.branch(0x50, 0x40)
        g.branch(0x60, 0x20)
        model = g.model()
        self.assertEqual(model.classify(ROOT)['label'], 'never-returns')
        self.assertEqual(model.classify(CALLER)['stops'], {})
        self.assertNotIn(ROOT, model.returns)
        self.assertNotIn(CALLER, model.clean)
        self.assertNotIn(PC + 7, model.bodies[ROOT].nodes)

    def test_default_is_not_an_extra_switch_successor(self):
        g = Graph((0x20, 0x20))
        g.add(0x60, b'\xc3', 'RET', 'ret')
        model = g.model()
        self.assertEqual(model.classify(ROOT)['label'], 'closed')
        self.assertEqual(model.node(PC).next, (ROOT+0x20, ROOT+0x20))
        self.assertIn(ROOT+0x60, model.node(ROOT+3).next)

    def test_all_origins_reject_even_one_foreign_or_interior_destination(self):
        for bad in (1, 3, 5, 0x41, 0x100, 0x180):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                Graph((0x20, bad, 0x40)).model()
        for bad in (0x40, 0x60):
            g = Graph()
            g.rows[ROOT+bad][3] = hex(CALLER)
            with self.subTest(foreign=bad), self.assertRaises(ValueError):
                g.model()

    def test_changed_guard_entry_from_a_dead_row(self):
        for target in (3, 5):
            g = Graph()
            g.branch(0x19, target)
            with self.subTest(target=target), self.assertRaises(ValueError):
                g.model()

    def test_permuted_targets_are_not_interchangeable(self):
        g = Graph()
        g.targets = tuple(reversed(g.targets))
        with self.assertRaises(ValueError):
            g.model()
        gaps = f'start\tend_exclusive\n{TABLE:#x}\t{TABLE + 4*len(g.targets):#x}\n'.encode()
        with self.assertRaisesRegex(ValueError, 'reordered'):
            O.check_tables(O.vectors(g.sidecar()), gaps, g.read(TABLE, len(g.targets)*4))

    def test_noncanonical_or_stale_sidecars(self):
        data = Graph().sidecar()
        header, row = data.split(b'\n', 1)
        for change in (header + b'\n', data + row, data[:-1], data + b'\n', data.replace(b'\n', b'\r\n'),
                       data.replace(b'0xc\t', b'0x0c\t'), data.replace(b'0xc\t', b'0x10\t'),
                       data.replace(b'0x61802180', b'0x61802182'), data.replace(b',', b',,'),
                       data.replace(b'targets', b'target'), data.replace(b',', b';'), data[:-1] + b',\n'):
            for parse in (O.vectors, F.switch_rows):
                with self.subTest(change=change, parser=parse.__name__), self.assertRaises(ValueError):
                    parse(change)

    def test_changed_unrelated_row_or_published_grant_even_with_fresh_catalog(self):
        g = Graph()
        files = g.files()
        original = {k: digest(v) for k, v in files.items()}
        for name, replacement in (
                ('sites.tsv', files['sites.tsv'].replace(b'instruction:INT3', b'changed-reason')),
                ('switches.tsv', Graph((0x20, 0x50, 0x40, 0x40, 0x30)).sidecar()),
                ('switches.tsv', files['switches.tsv'][:-1])):
            with self.subTest(name=name), tempfile.TemporaryDirectory(dir=HERE) as d:
                path = Path(d)
                publish(path, {**files, name: replacement})
                with self.assertRaises(ValueError):
                    F.load(path, original['sites.tsv'], switches_sha=original['switches.tsv'], pe=g)
                with self.assertRaises(ValueError):
                    O.check_post(path, original)

    def test_startup_consumer_sees_every_distinct_stop_but_no_phantom_resume(self):
        startup = module(Path('tools/lift/startup.py').resolve())
        graph = Graph()
        files = graph.files()
        sidecar = startup.switch_table.parse(files['switches.tsv'])
        lookup = startup.index_sites(io.BytesIO(files['sites.tsv']), sidecar)
        r = startup.walk(lookup, {}, 100, 4, root=CALLER)
        self.assertFalse(r['truncated'])
        self.assertEqual({int(v['va'], 16) for v in r['first_stops']}, {ROOT+0x30, ROOT+0x70})
        self.assertEqual(r['states'], 10)
        graph.add(0x50, b'\xc3', 'RET', 'ret')
        lookup = startup.index_sites(io.BytesIO(graph.files()['sites.tsv']), sidecar)
        r = startup.walk(lookup, {}, 100, 4, root=CALLER)
        self.assertEqual({int(v['va'], 16) for v in r['first_stops']}, {ROOT+0x30, ROOT+0x70, CALLER+5})

    def test_universal_denial_rejects_cycle_return_or_reentry(self):
        g = Graph((0x40, 0x50, 0x40))
        g.add(0x60, b'\xff\x24\x85\x00\x88\x99\x11', 'JMP', 'stop', ops=4,
              reason='indirect-or-local-branch')
        g.branch(0x40, 0x50)
        g.branch(0x50, 0x60)
        vs = O.vectors(g.sidecar())
        cut = O.denial_cut(g.rows.__getitem__, PC, vs)
        self.assertEqual(cut['edges'], {hex(ROOT+n): [hex(ROOT+n+16)] for n in (0x40, 0x50)} |
                         {hex(ROOT+0x60): []})
        for dst in (0x40, 0x50, 5, 3, 0):
            g.branch(0x50, dst)
            with self.subTest(dest=dst), self.assertRaises(ValueError):
                O.denial_cut(g.rows.__getitem__, PC, vs)
        g.add(0x50, b'\xc3', 'RET', 'ret')
        with self.assertRaises(ValueError):
            O.denial_cut(g.rows.__getitem__, PC, vs)

    def test_check_reports_preserves_scope_and_rejects_ambiguous_authority(self):
        checks = {'constructors.json': b'{"sites_sha256":"before","authorized":false}',
                  'startup.json': json.dumps({'scope': O.SCOPE_32, 'frontier': {'states': 2}}).encode()}
        startup = json.dumps({'scope': O.SCOPE_34, 'frontier': {'states': 2}}).encode()
        expected = {'sites.tsv': 'after', 'switches.tsv': 'grant'}
        receipt = b'{"switches_sha256":"grant","sites_sha256":"after","authorized":false}'
        with tempfile.TemporaryDirectory(dir=HERE) as d:
            post = Path(d)
            (post / 'constructors.json').write_bytes(receipt)
            (post / 'startup.json').write_bytes(startup)
            O.compare_reports(checks, expected, post)
            for changed in (checks['startup.json'], b'{"frontier":{"states":2}}',
                            b'{"scope":"grant","frontier":{"states":2}}',
                            b'{"authorized":true,' + startup[1:], b'{"scope":"grant",' + startup[1:]):
                (post / 'startup.json').write_bytes(changed)
                with self.subTest(record=changed), self.assertRaises(ValueError):
                    O.compare_reports(checks, expected, post)
            (post / 'startup.json').write_bytes(startup)
            (post / 'constructors.json').write_bytes(receipt.replace(b'false', b'0'))
            with self.assertRaises(ValueError):
                O.compare_reports(checks, expected, post)

    def test_positive_ledger_projection_and_counterfeit_post(self):
        g = Graph()
        files = g.files()
        before = files['sites.tsv'].replace(b'\tJMP\tswitch\t\t\n', b'\tJMP\tstop\t\tindirect-or-local-branch\n')
        owners = files['functions.tsv'].replace(b'inner\t0\t2', b'inner\t0\t3')
        entries, expected = O.projection(O.Index(before), owners, O.vectors(g.sidecar()))
        self.assertEqual(entries, {ROOT, CALLER})
        expected['switches.tsv'] = digest(g.sidecar())
        with tempfile.TemporaryDirectory(dir=HERE) as d:
            d = Path(d)
            publish(d, files)
            O.check_post(d, expected)
            ledger, _, _ = F.load(d, expected['sites.tsv'], switches_sha=expected['switches.tsv'], pe=g)
            self.assertEqual(F.Classifier(ledger, [ROOT]).classify(ROOT)['required'], {ROOT+0x70})
            for name, changed in (('functions.tsv', owners), ('sites.tsv', before),
                                  ('sites.tsv', files['sites.tsv'].replace(b'\t7\t4\t', b'\t7\t5\t'))):
                publish(d, {**files, name: changed})
                with self.subTest(name=name), self.assertRaises(ValueError):
                    O.check_post(d, expected)


if __name__ == '__main__':
    unittest.main()
