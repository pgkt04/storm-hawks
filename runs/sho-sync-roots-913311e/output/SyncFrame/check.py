"""Check staged diff against exact W31 context in memory; never run a guest or compile C++."""
from pathlib import Path
import hashlib
import re

ROOT = Path(__file__).resolve().parent
SOURCE = Path('tools/lift/whole/mutex_create.hpp')


def project(source, patch):
    lines = source.splitlines(keepends=True)
    text = patch.splitlines(keepends=True)
    assert text[:2] == [f'--- a/{SOURCE.as_posix()}\n', f'+++ b/{SOURCE.as_posix()}\n']
    pos = 2
    old_cursor = 0
    projected = []
    while pos < len(text):
        old, n, new, m = map(int, re.fullmatch(r'@@ -(\d+),(\d+) \+(\d+),(\d+) @@\n', text[pos]).groups())
        pos += 1
        assert old - 1 >= old_cursor
        projected.extend(lines[old_cursor:old-1])
        assert new == len(projected) + 1
        before, after = [], []
        while pos < len(text) and not text[pos].startswith('@@ '):
            kind, body = text[pos][0], text[pos][1:]
            assert kind in ' +-'
            if kind != '+':
                before.append(body)
            if kind != '-':
                after.append(body)
            pos += 1
        assert len(before) == n and len(after) == m and lines[old-1:old-1+n] == before
        projected.extend(after)
        old_cursor = old - 1 + n
    return ''.join(projected + lines[old_cursor:])


def admission(text):
    # All branches and static assertions in the pre-argument legacy preflight,
    # stripping diagnostic wording but not operands or short-circuit order.
    return re.findall(r'(?m)^    (?:if|static_assert)\((.*?)\)(?=\s*(?:\n|;))', text.replace('if (', 'if('), re.S)


source = SOURCE.read_text()
patch = ROOT/'mutex_create.patch'
mutex = project(source, patch.read_text())
semaphore = ROOT/'tools/lift/whole/semaphore_create.hpp'
expected = source[:source.index('    if (f.arg(')].replace('mutex_guest::rules', 'Rules')
preflight = mutex[mutex.index('    const auto site = f.site;'):mutex.index('    return *row;')]
assert admission(expected) == admission(preflight)
assert len(admission(expected)) == 7
for text, family, body, arity, predicate in [
    (mutex, 'mutex', 'create', 3, 'f.arg(0) || f.arg(1) || f.arg(2)'),
    (semaphore.read_text(), 'semaphore', 'create_semaphore', 4,
     'f.arg(0) != 0 || f.arg(1) != 0 || f.arg(2) != 0x7fff || f.arg(3) != 0'),
]:
    entry = text.split(f'inline void {family}_create(Client& m, Frame& f) {{')[1]
    clauses = [f'preflight<{family}_guest::rules, {arity}>(m, f)', f'if ({predicate})',
               f'm.mutexes->{body}(m.ram, m.environment.input.thread_id, row.pc, row.save, row.cell)',
               'if (!word)', 'f.set_result(*word)']
    assert all(entry.count(c) == 1 for c in clauses)
    assert [entry.index(c) for c in clauses] == sorted(entry.index(c) for c in clauses)
print('PASS exact diff offsets, W31 preflight predicates and independent issue paths')
for p in (SOURCE, patch, semaphore, ROOT/'tests/lift/whole/test_SyncFrame.cpp', Path(__file__)):
    print(hashlib.sha256(p.read_bytes()).hexdigest(), p.name)
