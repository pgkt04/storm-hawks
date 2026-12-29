"""Independent W17/W18 capacity-call receipt. Raw identities only; no lift imports or evaluation."""
from collections import Counter
from dataclasses import dataclass, replace
import csv
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys

BASE, PARENT, BODY, THUNK = 0x400000, 0x622070, 0x7b2480, 0x694fd8
SITE, ENTRY, RESUME = 0x7b2495, 0x622119, 0x62211e
CALL_SET = '1e11e2fd2e50408d66cc30f85d5c58ae31b2ee19188ebddc1f1a8b2eb740bd31'
PINS = {
    'client': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'functions': '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc',
    'jsonl': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    'widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    'sites': '3f725c0ea07e78d91d9de0040440913798b6ce2b4fe3305061aa0457c0b09806',
    'rules': '94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25',
    'startup': 'c4353d3b3d26cb825224e089fe09922aec5bbab0d784633b34c74dc7f1fac0dc',
    'policy': '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc',
}


class Refused(ValueError):
    pass


def require(ok, why):
    if not ok:
        raise Refused(why)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def table(raw):
    return csv.DictReader(io.StringIO(raw.decode('utf-8')), delimiter='\t')


@dataclass(frozen=True)
class Seal:
    end: int
    count: int
    image: str
    ir: str
    selectors: str


# Exact half-open extents. The first three are complete bodies; the remaining
# rows corroborate the parent setup, both upstream callers and the next helper.
WINDOWS = {
    BODY: Seal(0x7b24db, 26,
               'fe7bcd05e10e8f8be231d6d4fc850babbc2807a39fb8e32afd984b6106a9d3f9',
               'd0e206005393bde431bfd37040e4b52ace45ba09d5cff366f13f6d51ea87048c', '0408080808040808080408'),
    THUNK: Seal(0x694fde, 1,
                'a0c047267bb8eb496babc8818901b695dbe8fca4cd64fb33046b0d3da30bf17a',
                'bce4454dc199b665ea0d3ab2549e283fa4e97ae39d74ddbd0cd652b53619afd5', ''),
    PARENT: Seal(0x622225, 182,
                 'f27afa19adad9e871b2463765cfa3e5ea676c773ab2b236aab455d365676d9f7',
                 '94ba890eb74e3aac11915540705cfd17960d3e4cb368b6606d2e5195031e42dc',
                 '040808040404080404040804080404080808040408080808080808080408040808080404080804080804040808080404'
                 '0408080808040808080804040404040404040408080808080808080808080808080808040804080808080808080808'),
    0x622116: Seal(0x622124, 5,
                   'ebc9b1bd6ac9fee783a0efccd5f927ba984b47cdbc018ab3c8a3cda3bc490d89',
                   '5555a96dd5e8dedd6d30d3d99dfdc11bda13ffa8119ff5a0dc6195def5c17bd3', '08080804'),
    0x6231e6: Seal(0x6231f8, 7,
                   '2594fe75e13d3914121ed7ab72de7c8024298a736ff361b4d585b0ef62d42ccf',
                   '8a8aa79361a3703e2ef68f1fd36ba4508c450b280894cc99597a85b53ad94dcd', '0408080808'),
    0x623565: Seal(0x623577, 7,
                   '1ddb7ccea7891691f0794bd582d7629700c0974a1c8e6d90a5126ac5a54c0de4',
                   '7b282463a9e064bd252c9e021e6e99f155c1bc10678d1e52e5cd4a2c1db61d4e', '0408080808'),
    0x7b2800: Seal(0x7b2831, 18,
                   'b6e6803f3b374b7cf9feb6634b7b54a59a964b8fd42389387ca68edfac73bfd6',
                   '3bedbf4a45bcf96cb841965292cf45d47f6bce06c43f39f7565e2807a9503318', '0404040808080808080808'),
}


def guarded(va):
    return BODY <= va < WINDOWS[BODY].end or PARENT <= va < WINDOWS[PARENT].end


def check_window(start, raw, lines, selectors):
    expected = WINDOWS[start]
    require(len(raw) == expected.end - start and sha(raw) == expected.image, 'image window')
    require(len(lines) == expected.count and sha(b''.join(lines)) == expected.ir, 'typed rows')
    require(selectors.hex() == expected.selectors, 'selector window')


def direct(pc, dest):
    sp = ['register', 16, 4]
    return [pc, 5, 'CALL', [
        ['INT_SUB', sp, [sp, ['const', 4, 4]]],
        ['STORE', None, [['space', 'ram', 0], sp, ['const', pc + 5, 4]]],
        ['CALL', None, [['ram', dest, 4]]]]]


def check_call(pc, dest, row, selectors, raw):
    require(row == direct(pc, dest) and selectors == b'\x08', 'direct call identity')
    require(raw == b'\xe8' + struct.pack('<i', dest - pc - 5), 'direct call bytes')


def listing(path, widths):
    # Stream every selector in original order, independently of member offsets.
    # A reference filter only reduces JSON parsing; every direct ram reference
    # into either range has one of the decimal prefixes below, even mid-row.
    saved, references = {}, {}
    cursor = 0
    with gzip.open(path, 'rb') as stream:
        for number, line in enumerate(stream, 1):
            lo = cursor
            cursor += line.count(b'["space",')
            if (not line.startswith((b'[643', b'[8070', b'[8071', b'[6901')) and
                    b'["ram",643' not in line and b'["ram",8070' not in line):
                continue
            pc = int(line[1:line.index(b',')])
            selected = any(start <= pc < seal.end for start, seal in WINDOWS.items())
            if b'["ram",643' in line or b'["ram",8070' in line:
                row = json.loads(line)
                for op, out, inputs in row[3]:
                    for node in [out, *inputs]:
                        if not node or node[0] != 'ram' or not guarded(node[1]):
                            continue
                        require(op in ('CALL', 'BRANCH', 'CBRANCH') and out is None and
                                node == inputs[0] and node[2] == 4 and pc not in references,
                                'unexpected ram reference')
                        references[pc] = node[1]
                        selected = True
            if selected:
                require(pc not in saved, 'duplicate listing PC')
                saved[pc] = line, widths[lo:cursor]
    require(number == 1422697 and cursor == len(widths) == 920218, 'listing coverage')
    return saved, references


@dataclass(frozen=True)
class Site:
    pc: int
    size: int
    ops: int
    owner: int
    form: str
    kind: str
    target: int
    reason: str


def fields(line):
    pc, n, ops, owner, form, kind, target, why = line.rstrip(b'\r\n').split(b'\t')
    return Site(int(pc, 16), int(n), int(ops), int(owner or b'0', 16), form.decode(), kind.decode(),
                int(target or b'0', 16), why.decode())


def inventory(sites, image):
    records, refs, prefixes = {}, {}, {}
    with sites.open('rb') as f:
        require(next(f).rstrip() == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason', 'sites header')
        older = previous = None
        for number, line in enumerate(f, 1):
            if (b'0x622' in line or b'0x7b24' in line or
                    line.startswith((b'0x694fd8', b'0x6231', b'0x6235', b'0x6214', b'0x7b28'))):
                s = fields(line)
                records[s.pc] = s
                if guarded(s.target):
                    refs[s.pc] = s.target
                if s.target == BODY:
                    a, b = fields(older), fields(previous)
                    require(a.pc + a.size == b.pc and b.pc + b.size == s.pc, 'preceding boundaries')
                    prefixes[s.pc] = ' '.join(image[x.pc-BASE:x.pc-BASE+x.size].hex() for x in (a, b))
            older, previous = previous, line
    require(number == 1422697, 'site coverage')
    return records, refs, prefixes


def check_entries(refs, records):
    ordinary = []
    for pc, goal in sorted(refs.items()):
        s = records.get(pc)
        require(s and s.target == goal, 'target agreement')
        if goal == BODY:
            require(s.kind == 'call' and s.form == 'CALL' and s.owner and s.size == 5 and not s.reason,
                    'not an ordinary call')
            ordinary.append((pc, s.owner, pc + 5))
    require(len(ordinary) == 560 and len({b for _, b, _ in ordinary}) == 560 and
            sha(b''.join(struct.pack('<III', *x) for x in ordinary)) == CALL_SET, 'parent set')
    require((ENTRY, PARENT, RESUME) in ordinary, 'missing selected parent')
    interior = {pc: dst for pc, dst in refs.items() if BODY < dst < WINDOWS[BODY].end or 0x622116 <= dst < 0x622124}
    require(interior == {0x7b2489: 0x7b24a1, 0x7b24ab: 0x7b248d, 0x622102: 0x622116}, 'interior transfer')
    require({pc: dst for pc, dst in refs.items() if PARENT <= dst < WINDOWS[PARENT].end and
             records[pc].owner != PARENT} == {0x6231f3: PARENT, 0x623572: PARENT}, 'upstream caller')
    return ordinary


def check_edges(rows, refs, image, records):
    for pc, (line, selectors) in rows.items():
        row = json.loads(line)
        s = records[pc]
        require((s.pc, s.size, s.form, s.ops) == (row[0], row[1], row[2], len(row[3])), 'site mismatch')
        if s.form == 'CALL' and (pc == SITE or s.target in (BODY, PARENT)):
            check_call(pc, s.target, row, selectors, image[pc-BASE:pc-BASE+s.size])
    for start in (PARENT, BODY, THUNK):
        end = WINDOWS[start].end
        window = [s for pc, s in records.items() if start <= pc < end]
        require(window[0].pc == start and len(window) == WINDOWS[start].count and
                all(s.owner == start and s.pc + s.size == to for s, to in
                    zip(window, [k.pc for k in window[1:]] + [end])), 'extent or fallthrough')
    require(records[0x7b247a].pc + records[0x7b247a].size < BODY and
            records[0x622062].pc + records[0x622062].size < PARENT, 'entry adjacency')
    require({pc for pc, s in records.items() if s.owner == BODY and s.kind == 'stop'} ==
            {SITE, 0x7b24a6, 0x7b24be, 0x7b24d6}, 'allocator stops')
    require(records[SITE].target == THUNK and records[SITE].reason == 'call-thunk' and
            records[THUNK].reason == 'indirect-or-local-branch' and
            records[0x7b24a6].reason == 'instruction:DIV' and records[0x62350f].reason == 'call-thunk' and
            records[0x6214bc].kind == 'stop' and records[0x62216d].reason == 'call-thunk' and
            records[0x7b2822].reason == 'import:MSVCR80.dll!memmove_s', 'prior stops')
    require([pc for pc, s in records.items() if s.owner == BODY and s.kind == 'ret'] == [0x7b24a0], 'return site')
    require(records[0x622114].pc + records[0x622114].size == 0x622116 and
            records[0x622114].kind == records[0x7b248b].kind == records[0x7b2494].kind == 'native' and
            records[0x7b24ab].kind == records[0x7b2489].kind == records[0x622102].kind == 'branch', 'join sites')
    return check_entries(refs, records)


def context(functions, policy, startup, rules, image):
    owners = {int(r['entry_va'], 16): r for r in table(functions)}
    denied = {int(r['primary_va'], 16) for r in table(policy) if r['image'] == 'sho' and
              r['if_presented'] in ('gated', 'unsupported')}
    for start in (PARENT, BODY, THUNK):
        end = WINDOWS[start].end
        meta = owners[start]
        require(meta['inclusive_ranges'] == f'{start:08x}-{end-1:08x}' and meta['thunk'] == str(int(start == THUNK))
                and int(meta['body_byte_count']) == end-start and denied.isdisjoint(range(start, end)), 'scope')
    for first in (BODY, PARENT):
        # A literal VA anywhere in the file, including unaligned bytes, would
        # require a separate review. This is not a scan for computed addresses.
        end = WINDOWS[first].end
        for page in range(first >> 8, ((end - 1) >> 8) + 1):
            suffix = re.escape(page.to_bytes(3, 'little'))
            for m in re.finditer(rb'(?=(.' + suffix + rb'))', image, re.S):
                require(not first <= int.from_bytes(m[1], 'little') < end, 'absolute pointer')
    require(image[0x4a4690:0x4a4694] == image[0x6074d8:0x6074dc] == bytes.fromhex('82ac6000') and
            image[0x60ac84:0x60ac91] == b'??2@YAPAXI@Z\0' and image[0x60af16:0x60af22] == b'MSVCR80.dll\0' and
            image[0x606d44:0x606d58] == bytes.fromhex('0c736000000000000000000016af6000c4444a00'), 'import identity')
    require(all(int(r['pc'], 16) != SITE for r in table(rules)), 'unexpected literal rule')
    app, = (r for r in json.loads(startup)['native_review'] if r['name'] == 'app')
    expected = ['0x42f1a2', '0x6233f5', '0x623376', '0x6231f8', '0x62211e']
    require({s['va']: s['pending_resumes'] for s in app['first_stops'] if s['owner'] == hex(BODY)} ==
            {'0x7b2495': expected, '0x7b24a6': expected}, 'review chain')
    return expected


def controls(rows, records, refs, image):
    # Corrupt static evidence, never execute the corresponding operation.
    failures = Counter()

    def reject(label, check, *args):
        try:
            check(*args)
        except Refused as exc:
            require(str(exc) == label, 'wrong rejection: ' + str(exc))
            failures[label] += 1
        else:
            raise Refused('accepted negative: ' + label)

    for start in (0x622116, BODY, THUNK):
        raw, lines, widths = window(start, rows, image)
        for i, b in enumerate(raw):
            reject('image window', check_window, start, raw[:i]+bytes([b ^ 1])+raw[i+1:], lines, widths)
        for i, b in enumerate(widths):
            reject('selector window', check_window, start, raw, lines, widths[:i]+bytes([b ^ 12])+widths[i+1:])
        reject('selector window', check_window, start, raw, lines, widths + b'\x04')
        for i, line in enumerate(lines):
            altered = lines.copy()
            doc = json.loads(line)
            node = doc[3][-1][2][-1]
            node[2] += 1
            altered[i] = json.dumps(doc, separators=(',', ':')).encode('ascii') + b'\n'
            reject('typed rows', check_window, start, raw, altered, widths)
    for pc in (ENTRY, SITE):
        line, w = rows[pc]
        dst = records[pc].target
        raw = image[pc-BASE:pc+5-BASE]
        for index in (0, 1, 2):
            bad = json.loads(line)
            bad[3][index][2][-1][1] += 1
            reject('direct call identity', check_call, pc, dst, bad, w, raw)
        reject('direct call identity', check_call, pc, dst, json.loads(line), b'\x04', raw)
        reject('direct call bytes', check_call, pc, dst, json.loads(line), w, b'\xe9' + raw[1:])
    for dest in (0x622118, ENTRY, RESUME, 0x7b248d, 0x7b2494, SITE, 0x7b2496, 0x7b249a, 0x7b24a6):
        rogue = Site(0x410000, 5, 1, 0x410000, 'JMP', 'branch', dest, '')
        reject('interior transfer', check_entries, refs | {rogue.pc: dest}, records | {rogue.pc: rogue})
    reject('parent set', check_entries, refs, records | {ENTRY: replace(records[ENTRY], owner=PARENT + 1)})
    reject('not an ordinary call', check_entries, refs, records | {ENTRY: replace(records[ENTRY], kind='stop')})
    reject('parent set', check_entries, {pc: goal for pc, goal in refs.items() if pc != ENTRY}, records)
    return failures


def window(start, rows, image):
    end = WINDOWS[start].end
    selected = [pair for pc, pair in rows.items() if start <= pc < end]
    return image[start-BASE:end-BASE], [line for line, _ in selected], b''.join(w for _, w in selected)


def main(root):
    w17 = root / 'runs/sho-shutdown-913311e/export'
    w18 = root / 'runs/sho-lifetime-913311e'
    listing_file = w17 / 'indexed/sho.text.jsonl.gz'
    sites = w18 / 'generated/sites.tsv'
    for key, path in [('jsonl', listing_file), ('sites', sites)]:
        with path.open('rb') as f:
            require(hashlib.file_digest(f, 'sha256').hexdigest() == PINS[key], key)

    def pinned(name, path):
        raw = path.read_bytes()
        if name == 'policy':
            raw = raw.replace(b'\r\n', b'\n')
        require(sha(raw) == PINS[name], name)
        return raw

    image = pinned('client', root / 'Storm Hawks Sky Race/dev/game/sho.exe')
    chain = context(pinned('functions', w17 / 'functions.tsv'), pinned('policy', root / 'tools/offline/checkpoints.tsv'),
                    pinned('startup', w18 / 'checks/startup.json'), pinned('rules', w18 / 'approved.tsv'), image)
    rows, refs = listing(listing_file, pinned('widths', listing_file.with_suffix('.gz.widths')))
    records, targets, prefixes = inventory(sites, image)
    require(refs == targets, 'independent static target sets')
    for start in WINDOWS:
        check_window(start, *window(start, rows, image))
    ordinary = check_edges(rows, refs, image, records)
    negatives = controls(rows, records, refs, image)
    print(json.dumps(dict(scope='Pinned static identities only. No execution or reachability assertion.',
                          pins=PINS, windows={hex(pc): vars(seal) for pc, seal in WINDOWS.items()},
                          listing_rows=1422697, width_bytes=920218, direct_calls=len(ordinary),
                          direct_call_sha256=CALL_SET, app_pending_resumes=chain,
                          other_references={hex(pc): hex(dst) for pc, dst in refs.items() if dst != BODY},
                          last_two_encodings=dict(Counter(prefixes.values())),
                          negative_controls=negatives, negatives_rejected=sum(negatives.values()),
                          direct_parents=[dict(pc=hex(pc), owner=hex(owner), resume=hex(resume),
                                               preceding_two=prefixes[pc]) for pc, owner, resume in ordinary]), indent=2))


if __name__ == '__main__':
    main(Path(sys.argv[1]))
