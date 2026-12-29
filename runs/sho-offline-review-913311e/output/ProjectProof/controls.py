"""Invented in-memory source manifests, static labels and graph envelopes only."""
import json
from pathlib import Path
import sys

# Import only this verifier. Neither publication nor any game scripts are on sys.path.
sys.path.insert(0, str(Path(__file__).parent.resolve()))
import verify as v


rejected = {}


def reject(label, fn, *args):
    try:
        fn(*args)
    except ValueError as error:
        rejected[label] = str(error)
    else:
        raise AssertionError('accepted '+label)


def publication():
    oldcat = dict(runtime_authority=False, files={'query.py': 'former', 'invented.tsv': 'record'})
    original = {v.MAN: 'ledger', v.CAT: v.sha(v.catalog_bytes(oldcat)), 'tools/alpha.cpp': 'alpha',
                'review/query.py': 'former', 'review/invented.tsv': 'record'}
    new = v.project(original, oldcat, 'new', 'labels')
    change = v.delta(original, new)
    v.require(change['identical'] == 3 and new['review/query.py'] == 'new' and
              new['review/frontiers.json'] == 'labels', 'bad invented projection')
    for label, key, val in [('extra input', 'review/active/extra.cpp', 'record'),
                            ('compiler drift', 'tools/alpha.cpp', 'beta'),
                            ('source receipt drift', v.MAN, 'new ledger'),
                            ('missing graph', 'review/frontiers.json', None),
                            ('stale reader', 'review/query.py', 'former'),
                            ('stale catalog', v.CAT, original[v.CAT]),
                            ('withdrawn legacy table', 'review/invented.tsv', None),
                            ('moved active role', 'review/invented.tsv', 'changed')]:
        mutated = new.copy()
        if val is None:
            del mutated[key]
        else:
            mutated[key] = val
        reject(label, v.delta, original, mutated)
    for label, cat, reader, graph in [('new grant', dict(oldcat, runtime_authority=True), 'new', 'labels'),
                                       ('other reader', oldcat, 'unreviewed', 'labels'),
                                       ('other graph', oldcat, 'new', 'unreviewed')]:
        resealed = v.project(original, cat, reader, graph)
        v.delta(original, resealed)
        reject(label, v.exact, resealed, new)
    return change


def clients():
    cmake = 'include("${CLIENT_SOURCE}/sources.cmake")\nadd_executable(skyrace-offline a.cpp ${WHOLE_SOURCES})'
    term = '"${CMAKE_CURRENT_LIST_DIR}/b.cpp"'
    cm = 'set(WHOLE_SOURCES\n'+term+'\n)'
    names = {'tools/lift/a.cpp', 'generated/b.cpp', 'tests/other.cpp', 'review/example.cpp'}
    result = v.units(cmake, cm, names)
    v.require(result == {'tools/lift/a.cpp', 'generated/b.cpp'}, 'invented CMake selection')
    reject('missing generated list', v.units, cmake.replace('${WHOLE_SOURCES}', ''), cm, names)
    reject('review input', v.units, cmake.replace('a.cpp', 'a.cpp ../../review/example.cpp'), cm, names)
    reject('duplicate generated unit', v.units, cmake, cm.replace(term, term+'\n'+term), names)
    reject('unselected generated unit', v.units, cmake, cm, names | {'generated/c.cpp'})
    reject('extra generated path', v.units, cmake, cm.replace('b.cpp', '../review/example.cpp'), names)
    return sorted(result)


def selection():
    def item(kind, owner='', active='', methods=''):
        return dict(status=kind, owner=owner, active=active, methods=methods, helpers='', mixed='')
    labels = ['0x10', '0x10', '0x20', '0x30', '0x40']
    locators = {'0x10': item('entry', '0x10', '1'), '0x20': item('unowned', active='2'),
                '0x30': item('gap', methods='4'), '0x40': item('data')}
    entries = {'0x10', '0x50'}
    roots = v.eligible(labels, entries, locators)
    v.require(roots == {'0x10'}, 'alias handling or unnamed root')
    reject('unknown locator', v.eligible, labels[:-1], entries, locators)
    reject('unnamed grant', v.eligible, labels + ['0x50'], entries, locators)
    for va, label in [('0x20', 'unowned'), ('0x30', 'gap'), ('0x40', 'type-data')]:
        reject(label+' promoted', v.eligible, labels, entries, {**locators, va: item('entry', va, '1')})
    reject('detached and active', v.eligible, labels, entries, {**locators, '0x20': item('unowned', '', '1', '2')})
    reject('owner mismatch', v.eligible, labels, entries, {**locators, '0x10': item('entry', '0x50', '1')})
    reject('missing active line', v.eligible, labels, entries, {**locators, '0x10': item('entry', '0x10')})
    return roots


def graphs(roots):
    cut = dict(rank=1, path=['0x10', '0x11'], steps=1, va='0x11', pending_resumes=[])
    report = dict(max_depth=32, max_states=2000, states=2, truncated=False, cut_edges={}, first_stops=[cut])
    obj = dict(scope='named-static-frontiers', schema=1, linked_index=v.I45, runtime_authority=False,
               observed_gameplay=False, roots={'0x10': report})
    raw = v.compact(obj)
    result = v.frontier(raw, roots)
    v.require(result == dict(cuts=1, states=2, truncated=0), 'invented envelope totals')
    for label, bad in [('terminal CRLF', raw[:-1]+b'\r\n'), ('two terminal LFs', raw+b'\n'),
                       ('duplicate schema', b'{"schema":1,'+raw[1:]), ('missing LF', raw[:-1])]:
        reject(label, v.frontier, bad, roots)
    for k, value in [('schema', True), ('runtime_authority', 0), ('observed_gameplay', True),
                     ('linked_index', 'other'), ('extra', 'unreviewed'), ('roots', {'0x20': report})]:
        reject('changed '+k, v.frontier, v.compact({**obj, k: value}), roots)
    for k, value in [('states', 2001), ('max_depth', 33), ('max_states', 3000), ('truncated', True),
                     ('cut_edges', {'depth': 1}), ('first_stops', [dict(cut, path=['0x11', '0x10'])])]:
        mutated = dict(obj, roots={'0x10': {**report, k: value}})
        reject('changed report '+k, v.frontier, v.compact(mutated), roots)
    return result


if __name__ == '__main__':
    positives = dict(delta=publication(), client_units=clients())
    roots = selection()
    positives.update(roots=sorted(roots), envelope=graphs(roots))
    print(json.dumps(dict(accepted=positives, adverse=len(rejected), rejected=rejected), indent=2, sort_keys=True))
