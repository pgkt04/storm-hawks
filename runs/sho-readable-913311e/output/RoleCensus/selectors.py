"""Compute CLI response projections from the pinned, independently joined role census.

All --name and --va fixtures require --uses. --scope includes uses by default.
Only the role, target, use and named-case fields are compared, never kernel bodies.
"""
import argparse
from collections import Counter, defaultdict
import csv
from hashlib import sha256
import io
import json
from pathlib import Path


PINS = {
    'targets.tsv': 'c2f91bae144c7dadcb1be139e04ba29f6adb925862e2a506d110d724785af70a',
    'cases.tsv': '3696217fedd099137d113f62831eab7fd24a7ee0eaba303af1d4fe3fe61ea127',
    'contexts.tsv': '2f5df3a3715adcd96651480627a0cc9646eb807c5e0096d59c1b053d3739d12e',
    'roles.tsv': '3bec7718818d362e7651b4a8754d22fe1e3d8a205b0be7ef9c7a7a3b19289890',
    'queries.json': 'e227c765fcfc97f6e1ac7ca479cc1ec622214bf3286b1a72528940530b38672c',
}
INDEX = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
DOMAINS = ('active', 'methods', 'helpers', 'mixed')
FIELDS = 'scope linked_index runtime_authority observed_gameplay labels targets references uses unresolved'.split()
COORDS = 'domain path va line kind mnemonic reason'.split()


def stable(value):
    return json.dumps(value, sort_keys=True, separators=(',', ':')).encode('ascii')


def sha(data):
    return sha256(data).hexdigest()


def read(name):
    raw = Path(__file__).with_name(name).read_bytes()
    if sha(raw) != PINS[name]:
        raise ValueError('wrong evidence: ' + name)
    if name.endswith('.json'):
        return json.loads(raw)
    return csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t')


def subset(r, keys):
    return {k: r[k] for k in keys}


def projection(received):
    return dict(subset(received, FIELDS), cases=[subset(r, COORDS) for r in received['cases']])


def ids(value):
    return map(int, value.split(',')) if value else ()


class Reverse:
    def __init__(self):
        self.keys = defaultdict(lambda: (set(), set()))
        self.targets = {t['target']: t for t in read('targets.tsv')}
        self.labels, self.uses = {}, {}
        self.cases = defaultdict(list)
        for row in read('roles.tsv'):
            i = int(row['label_line'])
            self.labels[i] = subset(row, 'source line scope name role target witness'.split())
            for key in [('name', row['scope'] + '.' + row['name']), ('va', row['target'])]:
                lab, contexts = self.keys[key]
                lab.add(i)
                contexts.update(ids(row['export_context_lines']))
        for u in read('contexts.tsv'):
            i = int(u['source_line'])
            self.uses[i] = dict(source_line=i, **subset(u, (
                'export_line script qualified_scope line record_file_offset spelling member_offset '
                'call_offset candidate_phases').split()))
            lab, contexts = self.keys['scope', u['qualified_scope']]
            lab.update(ids(u['label_lines']))
            contexts.add(i)
            if not u['export_line']:
                self.keys['name', u['module'] + '.' + u['member']][1].add(i)
        for case in read('cases.tsv'):
            self.cases[case['target']].append(dict(va=case['target'], line=int(case['case_line']),
                **subset(case, ('domain', 'path', 'kind', 'mnemonic', 'reason'))))

    def expected(self, key):
        if key not in self.keys:
            raise ValueError('unknown selector')
        labels, sources = self.keys[key]
        role_rows = [self.labels[i] for i in sorted(labels)]
        references = [self.uses[i] for i in sorted(sources)]
        targets = sorted({r['target'] for r in role_rows}, key=lambda x: int(x, 16))
        cases = [row for t in targets for row in self.cases[t]]
        cases.sort(key=lambda row: (DOMAINS.index(row['domain']), row['path'], row['line']))
        return dict(scope='static source only', linked_index=INDEX, runtime_authority=False,
                    observed_gameplay=False, labels=role_rows, references=len(references),
                    uses=[u for u in references if u['export_line']],
                    unresolved=[u for u in references if not u['export_line']],
                    targets=[self.targets[t] for t in targets], cases=cases)


def generate(index):
    examples = {(q['selector'][0][2:], q['selector'][1]): q for q in read('queries.json')}
    examples.update({('va', '0xa135c8'): None, ('va', '0x43d430'): None, ('name', 'Math.Vector3.tp_new'): None})
    ledger = io.StringIO()
    writer = csv.writer(ledger, delimiter='\t', lineterminator='\n')
    writer.writerow('selector argument modifier labels references unresolved targets cases sha256'.split())
    fixtures = []
    for key in sorted(index.keys):
        kind, value = key
        data = index.expected(key)
        flag = '' if kind == 'scope' else '--uses'
        writer.writerow(['--' + kind, value, flag, len(data['labels']), data['references'],
                         len(data['unresolved']), len(data['targets']), len(data['cases']), sha(stable(data))])
        if key in examples:
            q = examples[key]
            if q is not None:
                labels, contexts = index.keys[key]
                if (sorted(labels), sorted(contexts), data['targets']) != (q['label_lines'], q['context_lines'], q['targets']):
                    raise ValueError('inverse relation differs: ' + value)
            argv = ['--' + kind, value] + ([flag] if flag else [])
            fixtures.append(dict(argv=argv, expected=data))
    if len(fixtures) != len(examples):
        raise ValueError('absent example')
    return {'selectors.tsv': ledger.getvalue().encode('ascii'), 'expected.json': stable(fixtures) + b'\n'}


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--emit', type=Path)
    p.add_argument('--capture', nargs=3, metavar=('KIND', 'ARGUMENT', 'JSON'))
    args = p.parse_args()
    index = Reverse()
    if args.capture:
        kind, value, name = args.capture
        actual = projection(json.loads(Path(name).read_bytes()))
        expected = index.expected((kind, value))
        if stable(expected) != stable(actual):
            raise ValueError('response differs for ' + value)
        print(json.dumps(dict(kind=kind, argument=value, projection_sha256=sha(stable(actual)))))
        return
    artifacts = generate(index)
    if args.emit:
        for name, data in artifacts.items():
            (args.emit / name).write_bytes(data)
    print(json.dumps(dict(selectors=Counter(k[0] for k in index.keys),
                          example_count=len(json.loads(artifacts['expected.json'])),
                          sha256={name: sha(raw) for name, raw in artifacts.items()}), indent=2, sort_keys=True))


if __name__ == '__main__':
    main()
