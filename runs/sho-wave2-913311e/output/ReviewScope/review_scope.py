"""Static counterexamples on pinned Wave 0/1 inputs. No execution, import or deserialization of client code."""
import argparse
import csv
import hashlib
import itertools
import json
from pathlib import Path
import struct

REV = '913311e027f30ba27b887cb5a66569b8ffe7329d'
DEV = Path('Storm Hawks Sky Race/dev')
W0 = Path('runs/sho-wave0-913311e/output')
W1 = Path('runs/sho-wave1-913311e')
PINS = {
    DEV / 'game/sho.exe': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    W0 / 'client-functions.tsv': 'fd7169dc8e9902630a3d7d3ed33da440c6f628df919a948af23188f9ee600247',
    W0 / 'source-selection.tsv': 'fd4bfcdd09bd15237e55456b9eb99adf286f25f7155fcb522d120efd6fdef33e',
    W1 / 'checks/pristine-profiles.json': '2be6d76412f81450ee49d36f9610fa319f189cfc05c0a09d6b5c421eea4432c8',
    W1 / 'derived/script/comparison.json': '63715514a2195747ef13c9cffdcd530fe7fbe627a562182140bf29b414cbb176',
}


def require(condition, claim):
    if not condition:
        raise ValueError(claim)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def tsv(data):
    return csv.DictReader(data.decode('utf-8').splitlines(), delimiter='\t')


class Image:
    """PE32 virtual-to-file translation for the pinned image, using only backed logical bytes."""
    def __init__(self, data):
        self.data = data
        pe, = struct.unpack_from('<I', data, 60)
        signature, machine, count = struct.unpack_from('<4sHH', data, pe)
        opt = pe + 24
        require((signature, machine) == (b'PE\0\0', 0x14c) and struct.unpack_from('<H', data, opt)[0] == 0x10b, 'PE32/i386')
        self.base, = struct.unpack_from('<I', data, opt + 28)
        self.import_rva, self.import_size = struct.unpack_from('<II', data, opt + 104)
        table = opt + struct.unpack_from('<H', data, pe + 20)[0]
        self.sections = {}
        for idx in range(count):
            name, size, rva, raw, offset = struct.unpack_from('<8sIIII', data, table + idx * 40)
            self.sections[name.rstrip(b'\0')] = (self.base + rva, size, raw, offset)

    def unpack(self, va, fmt):
        for lo, size, raw, offset in self.sections.values():
            if lo <= va and va + struct.calcsize('<' + fmt) <= lo + min(size, raw):
                return struct.unpack_from('<' + fmt, self.data, offset + va - lo)
        raise ValueError(f'unbacked VA {va:#x}')

    def direct(self, va):
        opcode, disp = self.unpack(va, 'Bi')
        require(opcode == 0xe8, f'expected direct call at {va:#x}')
        return va + 5 + disp


def coverage(img, functions):
    lo, size, raw, _ = img.sections[b'.text']
    exact, hull, guessed = (bytearray(size) for _ in range(3))
    entries = set()
    splits = fragments = wrong_endpoints = 0
    for row in tsv(functions):
        entry = int(row['entry_va'], 16) - lo
        body_size = int(row['body_byte_count'])
        require(entry not in entries, 'duplicate W0 entry')
        entries.add(entry)
        spans = []
        for interval in row['inclusive_ranges'].split(';'):
            left, right = interval.split('-')
            a, b = int(left, 16) - lo, int(right, 16) - lo + 1
            require(0 <= a < b <= size and exact.find(1, a, b) == -1, 'non-text or overlapping span')
            exact[a:b] = b'\1' * (b-a)
            spans.append((a, b))
        require(any(a <= entry < b for a, b in spans), 'entry outside body')
        require(sum(b-a for a, b in spans) == body_size, 'fragment total mismatch')
        fragments += len(spans)
        splits += len(spans) > 1
        start, end = min(a for a, _ in spans), max(b for _, b in spans)
        hull[start:end] = b'\1' * (end-start)
        wrong_endpoints += entry != start or entry + body_size != end
        stop = min(entry + body_size, size)
        guessed[entry:stop] = b'\1' * (stop-entry)
    targets = set(img.unpack(0x8a4a48, f'{(0x8a68d0 - 0x8a4a48)//4}I')) - {0}
    require(all(lo <= x < lo+size for x in targets), 'non-text CRT target')
    missed = {x for x in targets if not exact[x-lo]}
    gap = 0x47847f
    require(hull[gap-lo] and not any(exact[gap-lo:gap-lo+5]) and img.direct(gap) == 0x4203f0, 'relaunch call gap')
    require(raw > size and hull.count(1) > exact.count(1) and missed, 'denominator controls did not discriminate')
    # Counting missing/extra bytes separately catches cancellation in aggregate totals.
    intersection = stop = 0
    while (start := guessed.find(1, stop)) != -1:
        stop = guessed.find(0, start)
        if stop == -1:
            stop = size
        intersection += exact.count(1, start, stop)
    return {
        'text_half_open': [hex(lo), hex(lo+size)], 'text_bytes': size, 'raw_excess': raw-size,
        'entries': len(entries), 'split_bodies': splits, 'fragments': fragments,
        'w0_bytes': exact.count(1), 'w0_unowned_bytes': exact.count(0),
        'hull_extra_bytes': hull.count(1) - exact.count(1),
        'entry_plus_size_wrong_endpoints': wrong_endpoints,
        'entry_plus_size_union_extra': guessed.count(1) - intersection,
        'entry_plus_size_union_omitted': exact.count(1) - intersection,
        'crt_nonzero_distinct': len(targets), 'crt_outside_w0': len(missed),
        'crt_wrongly_covered_by_hull': sum(hull[x-lo] for x in missed),
        'gap_direct_call': [hex(gap), hex(img.direct(gap))],
    }


class AvatarFrames:
    """Read a pinned 2.5 file's framing only. Record nested indexes without creating Python code objects."""
    def __init__(self, data):
        self.data = data
        self.pos = 8
        self.interned = []
        self.records = []
        require(data[:4] == b'\xb3\xf2\r\n' and data[8:9] == b'c', '2.5 header and root code tag')
        self.field(())
        require(self.pos == len(data), 'trailing file data')

    def take(self, length):
        start = self.pos
        require(0 <= length <= len(self.data) - start, 'bad field length')
        self.pos += length
        return self.data[start:self.pos]

    def word(self):
        return int.from_bytes(self.take(4), 'little', signed=True)

    def field(self, path):
        start = self.pos
        tag = self.take(1)
        if tag == b'c':
            self.take(16)  # argument count, locals, stack, flags
            code = self.field(path)
            require(isinstance(code, bytes), 'unframed instruction bytes')
            self.field(path)  # constants; only here are nested code records expected
            for _ in range(5):  # names, varnames, freevars, cellvars, filename
                self.field(path)
            name = self.field(path)
            line = self.word()
            self.field(path)  # line table
            self.records.append((name, path, start, line, digest(code)))
        elif tag == b'(':
            count = self.word()
            require(0 <= count <= len(self.data)-self.pos, 'bad tuple count')
            for i in range(count):
                self.field(path + (i,))
        elif tag in (b's', b't', b'u'):
            value = self.take(self.word())
            if tag == b't':
                self.interned.append(value)
            return value
        elif tag == b'R':
            idx = self.word()
            require(0 <= idx < len(self.interned), 'bad string reference')
            return self.interned[idx]
        elif tag in (b'i', b'g'):
            self.take(4 if tag == b'i' else 8)
        elif tag not in (b'N', b'F', b'T'):
            raise ValueError(f'unhandled pinned file tag {tag!r} at {start:#x}')


def scripts(read, selection, comparison):
    rows = list(tsv(selection))
    require(len({r['pyc_relative_to_dev_res'] for r in rows}) == len(rows) and
            all(r['bytecode_equivalence'] == 'NOT_TESTED' for r in rows), 'W0 selection evidence changed')
    require(comparison['derived']['distance'] == 0 and comparison['bytecode_equivalence'] == 'NOT_TESTED',
            'W1 heuristic/compile split changed')
    row = next(r for r in rows if r['pyc_relative_to_dev_res'] == 'entities/client/Avatar.pyc')
    frames = AvatarFrames(read(DEV / 'res/entities/client/Avatar.pyc', row['pyc_sha256']))
    source = read(W1 / 'output/SourceSelect/export/candidates/entities/client/Avatar.py.txt', row['source_sha256'])
    declarations = [n for n, line in enumerate(source.splitlines(), 1) if line.lstrip().startswith(b'def unlock(')]
    parent, = [p for name, p, *_ in frames.records if name == b'Avatar']
    records = [r for r in frames.records if r[0] == b'unlock' and r[1][:-1] == parent]
    require(len(records) == 2 and [r[3] for r in records] == declarations, 'duplicate declaration paths')
    # Drop one summary only, never alter any source or bytecode. The final value wins on a name-key join.
    dropped = records[1:]
    def by_name(items):
        return {r[0]: r[1:] for r in items}
    def by_path(items):
        return {r[1]: r[2:] for r in items}
    require(by_name(records) == by_name(dropped) and by_path(records) != by_path(dropped), 'missed collapse control')
    return {
        'selection_rows_not_tested': len(rows), 'derived_distance_zero_compile': comparison['bytecode_equivalence'],
        'Avatar_static': row['static_comparison'], 'Avatar_records': len(frames.records),
        'Avatar.unlock': [{'const_path': p, 'offset': hex(start), 'line': line, 'code_sha256': sha}
                          for _, p, start, line, sha in records],
        'drop_first_summary_name_join_equal': by_name(records) == by_name(dropped),
        'drop_first_summary_path_join_equal': by_path(records) == by_path(dropped),
    }


def windows(img, profiles):
    require(profiles['revision'] == REV and profiles['status'] == 'static_match' and
            profiles['network_observation'] == 'not_run' and profiles['launch_clearance'] is False,
            'profile identity must not imply launch clearance')
    descriptors = []
    for i in range(0, img.import_size-19, 20):
        lookup, _, _, name, iat = img.unpack(img.base + img.import_rva + i, '5I')
        if not name:
            break
        if img.unpack(img.base + name, '11s')[0].lower() == b'ws2_32.dll\0':
            descriptors.append((img.base + lookup, img.base + iat))
    (lookup, iat), = descriptors
    refs = []
    for site, expected in [(0x7bfbcd, 115), (0x7b39b8, 20), (0x7b3ea4, 3)]:
        target = img.direct(site)
        opcode, slot = img.unpack(target, '2sI')
        off = slot - iat
        require(opcode == b'\xff\x25' and off >= 0 and off % 4 == 0, 'missing import bridge')
        require(all(img.unpack(lookup+j, 'I')[0] for j in range(0, off, 4)), 'premature thunk terminator')
        require(img.unpack(slot, 'I') == img.unpack(lookup+off, 'I') == (0x80000000 | expected,), 'ordinal identity')
        refs.append({'call': hex(site), 'jump_thunk': hex(target), 'iat': hex(slot), 'WS2_32_ordinal': expected})
    require(img.unpack(0x7cc049, 'BI') == (0x68, 20018), 'logger port immediate')
    calls = {hex(site): hex(img.direct(site)) for site in
             (0x42679c, 0x4267b3, 0x43eff0, 0x43ef3c, 0x7c24f8, 0x7c2193, 0x7c05f8, 0x7cc05d, 0x7cbd68)}
    # Logical counterexamples only: one potential event per phase. No sockets or guest execution.
    traces = list(itertools.product(('none', 'blocked', 'sent'), repeat=3))
    clean = ('none',) * 3
    observations = {
        'no_successful_send': [t for t in traces if 'sent' not in t],
        'no_attempt_seen_in_middle_phase': [t for t in traces if t[1] == 'none'],
        'both_weak_claims': [t for t in traces if 'sent' not in t and t[1] == 'none'],
        'zero_attempts_all_phases': [t for t in traces if all(e == 'none' for e in t)],
    }
    require(('blocked', 'none', 'none') in observations['both_weak_claims'] and
            ('none', 'none', 'blocked') in observations['both_weak_claims'] and
            observations['zero_attempts_all_phases'] == [clean], 'temporal counterexamples')
    return {'profile_status': profiles['status'], 'network_observation': profiles['network_observation'],
            'static_sites_not_execution_order': calls, 'port_immediate': 20018, 'ordinal_references': refs,
            'synthetic_phases': ['startup', 'middle', 'teardown'], 'synthetic_histories': len(traces),
            'synthetic_false_clears': {k: len(v)-1 for k, v in observations.items()}}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('repo', type=Path)
    args = parser.parse_args()
    inputs = {}
    def read(path, expected=None):
        data = (args.repo / path).read_bytes()
        sha = digest(data)
        require(sha == (expected or PINS[path]), f'changed evidence: {path}')
        inputs[path.as_posix()] = sha
        return data
    img = Image(read(DEV / 'game/sho.exe'))
    data = {
        'revision': REV, 'sha256': inputs,
        'coverage': coverage(img, read(W0 / 'client-functions.tsv')),
        'scripts': scripts(read, read(W0 / 'source-selection.tsv'), json.loads(read(W1 / 'derived/script/comparison.json'))),
        'windows': windows(img, json.loads(read(W1 / 'checks/pristine-profiles.json'))),
        'launch_clearance': False, 'compiler_equivalence': 'NOT_TESTED', 'runtime': 'NOT_RUN',
    }
    print(json.dumps(data, indent=2, sort_keys=True))


if __name__ == '__main__':
    main()
