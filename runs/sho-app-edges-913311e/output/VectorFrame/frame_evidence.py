"""Read-only W6/W20 comparisons for the *scope* of the vector frame guard.
No decoding, dataflow execution, imported project modules or guest evaluation.
"""
import argparse
import copy
import csv
import gzip
import hashlib
import json
from pathlib import Path


WINDOWS = {
    # end (inclusive row starts), row count, SHA-256 of original JSONL rows incl. LF
    0x50aaa0: (0x50aacf, 19, '415794a97ce571e929e2158434c155a1112a63a8fc96050b4ca234058992ad75'),
    0x622070: (0x622222, 182, '94ba890eb74e3aac11915540705cfd17960d3e4cb368b6606d2e5195031e42dc'),
    0x7b2800: (0x7b282e, 18, '3bedbf4a45bcf96cb841965292cf45d47f6bce06c43f39f7565e2807a9503318'),
    0x623130: (0x623209, 81, '9308bb3734b1cb357067df237616273c9f1ac95c70bfec9e3d5854d37aa1cf20'),
    0x6234c0: (0x6235e7, 106, 'f98fd5a145f95744a94f3ca1659c898a9d40de6adb79c6712ebf623390f9afe1'),
    0x7b2480: (0x7b24a0, 11, '44b869d4e21da46dd8c9e948fabf0485c75affd488ab9639d3a683cb440fb0ef'),
    0x6237e6: (0x6237e6, 1, 'bad3bf3dd9af91a99842e5c04a7df88f3a65c9b8add482d392bb65d7a8d4083c'),
}
SITE_SHA = '6a1b64dd4dd371c00408546589f69f739f7b305e42ba81b0273b09a074e1a8c7'
STARTUP_SHA = 'eb31ba4df5d9e692f1a852a7bfe540b30d9989a1641f5a895198a3a3c37d8f1a'
INDEX_SHA = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
CALLERS = (0x6231f3, 0x623572)
WRAPPERS = (0x62212f, 0x62214e, 0x6221b1, 0x6221f9, 0x622204)


def need(ok, reason):
    if not ok:
        raise ValueError(reason)


def load_ir(runs):
    src = runs / 'sho-init-913311e/export/indexed/sho.text.jsonl.gz'
    ix = Path(str(src) + '.tsv').read_bytes()
    need(hashlib.sha256(ix).hexdigest() == INDEX_SHA, 'listing index pin')
    result = {}
    with src.open('rb') as f:
        for chunk in csv.DictReader(ix.decode('ascii').splitlines(), delimiter='\t'):
            band = int(chunk['band_va'], 16)
            windows = [a for a in WINDOWS if a >> 16 == band >> 16]
            if not windows:
                continue
            f.seek(int(chunk['file_offset']))
            lines = gzip.decompress(f.read(int(chunk['compressed_bytes']))).splitlines(keepends=True)
            selected = {a: [] for a in windows}
            for line in lines:
                va = int(line[1:line.index(b',')])
                for a in windows:
                    if a <= va <= WINDOWS[a][0]:
                        selected[a].append(line)
            for a, group in selected.items():
                _, count, pin = WINDOWS[a]
                need(len(group) == count and hashlib.sha256(b''.join(group)).hexdigest() == pin,
                     'typed window ' + hex(a))
                for line in group:
                    row = json.loads(line)
                    need(row[0] not in result, 'duplicate va')
                    result[row[0]] = row
    need(len(result) == sum(w[1] for w in WINDOWS.values()), 'missing typed window')
    return result


def load_sites(runs, rows):
    # Also take the complete incoming direct-call census; selecting a few rows
    # from this file alone could not establish that there are only two parents.
    joined, incoming, children = {}, [], []
    digest = hashlib.sha256()
    p = runs / 'sho-window-contracts-913311e/generated/sites.tsv'
    with p.open('rb') as f:
        header = next(f)
        digest.update(header)
        for line in f:
            digest.update(line)
            data = line.rstrip(b'\r\n').split(b'\t')
            if data[6] == b'0x622070' and data[4:6] == [b'CALL', b'call']:
                incoming.append(int(data[0], 16))
            if data[3] == b'0x622070' and data[4:6] == [b'CALL', b'call'] and data[6] in (b'0x7b2800', b'0x50aaa0'):
                children.append(int(data[0], 16))
            a = int(data[0], 16)
            if a in rows:
                r = rows[a]
                need(int(data[1]) == r[1] and int(data[2]) == len(r[3]) and data[4].decode() == r[2],
                     'W20 typed row mismatch ' + hex(a))
                home = next(lo for lo, w in WINDOWS.items() if lo <= a <= w[0])
                expected_owner = 0x6236e0 if home == 0x6237e6 else home
                need(int(data[3], 16) == expected_owner and a not in joined, 'W20 owner/multiplicity ' + hex(a))
                joined[a] = data
    need(digest.hexdigest() == SITE_SHA and len(joined) == len(rows), 'W20 site pin/coverage')
    need(tuple(incoming) == CALLERS and tuple(children) == WRAPPERS, 'direct-edge census')
    return joined


def check_append(rows, start, local, expected_call):
    # Exact typed operands, no symbolic/numeric execution. Selection by PC or
    # mnemonic alone would fail to distinguish end vs begin, or 1 vs a register.
    def n(s, a, width=4):
        return [s, a, width]

    reg = lambda a: n('register', a)
    uniq = lambda a: n('unique', a)
    const = lambda a: n('const', a)
    ram = n('space', 'ram', 0)
    esp, esi, eax, ecx = map(reg, (16, 24, 0, 4))
    addr, stack, read, saved, imm = map(uniq, (0x6600, 0x7600, 0x17200, 0x41500, 0x84b00))
    sub_esp = ['INT_SUB', esp, [esp, const(4)]]

    def push(source, temp):
        return [['COPY', temp, [source]], sub_esp, ['STORE', None, [ram, esp, temp]]]

    block = [
        (3, 'MOV', [['INT_ADD', addr, [esi, const(8)]], ['LOAD', read, [ram, addr]], ['COPY', eax, [read]]]),
        (4, 'LEA', [['INT_ADD', stack, [const(local), esp]], ['COPY', ecx, [stack]]]),
        (1, 'PUSH', push(ecx, saved)), (2, 'PUSH', push(const(1), imm)), (1, 'PUSH', push(eax, saved)),
        (2, 'MOV', [['COPY', ecx, [esi]]]),
        (5, 'CALL', [sub_esp, ['STORE', None, [ram, esp, const(expected_call + 5)]],
                     ['CALL', None, [n('ram', 0x622070)]]]),
    ]
    pc = start
    for width, op, ir in block:
        need(rows.get(pc) == [pc, width, op, ir], 'append-only parent operand ' + hex(pc))
        pc += width
    need(pc == expected_call + 5, 'append-only parent extent')


def envelope(rows, sites):
    # On the nonempty forward arm no additional control transition may
    # consume a policy debit. All three runs are contiguous instruction rows.
    paths = [(0x7b249a, 0x7b24a0), (0x62211e, 0x62212f), (0x7b2800, 0x7b2821)]
    pieces = []
    for first, last in paths:
        pcs = sorted(a for a in rows if first <= a <= last)
        need(pcs[0] == first and pcs[-1] == last and all(a + rows[a][1] == b for a, b in zip(pcs, pcs[1:])),
             'noncontiguous retirement window')
        pieces.append(pcs)
    pcs = pieces[0] + pieces[1] + pieces[2]
    need([len(p) for p in pieces] == [3, 9, 13] and
         [(a, sites[a][5]) for a in pcs if sites[a][5] != b'native'] ==
         [(0x7b24a0, b'ret'), (0x62212f, b'call'), (0x7b281c, b'branch')], 'receipt stamps')
    need(sites[0x7b2495][5:7] == [b'service', b'0x694fd8'] and
         sites[0x6237e6][3:7] == [b'0x6236e0', b'CALL', b'call', b'0x6234c0'], 'producer/outer edge')
    # Require exact PUSH source nodes on BOTH import shapes, including the
    # one permanently refused. Do not run a subtraction, shift, branch or copy.
    for call, offsets in ((0x7b2822, (0, 4, 0, 8)), (0x50aac3, (4, 8, 4, 24))):
        for a, offset in zip(range(call - 4, call), offsets):
            need(rows[a] == [a, 1, 'PUSH', [
                ['COPY', ['unique', 0x41500, 4], [['register', offset, 4]]],
                ['INT_SUB', ['register', 16, 4], [['register', 16, 4], ['const', 4, 4]]],
                ['STORE', None, [['space', 'ram', 0], ['register', 16, 4], ['unique', 0x41500, 4]]]]],
                'reviewed push identity ' + hex(a))
    # Both sides of each direct conditional are included. Treat calls as
    # returning, except for the stipulated stopped row. No state/branch value
    # is inferred. The whole 6234c0 owner is in WINDOWS above.
    def walk(blocked):
        seen, fringe = set(), [0x6234c0]
        while fringe:
            pc = fringe.pop()
            if not 0x6234c0 <= pc <= 0x6235e7 or pc in seen or pc == blocked:
                continue
            seen.add(pc)
            _, width, _, ir = rows[pc]
            op, _, args = ir[-1]
            if op in ('BRANCH', 'CBRANCH'):
                need(args[0][0] == 'ram', 'nonabsolute owner transfer')
                fringe.append(args[0][1])
            if op not in ('BRANCH', 'RETURN'):
                need(op not in ('BRANCHIND', 'CALLIND'), 'unreviewed owner edge')
                fringe.append(pc + width)
        return seen
    need(0x623572 in walk(None) and 0x623572 not in walk(0x62350f), 'frozen allocation predecessor')


def labels(rows, sites):
    envelope(rows, sites)
    check_append(rows, 0x6231e6, 16, CALLERS[0])
    check_append(rows, 0x623565, 20, CALLERS[1])
    for va in WRAPPERS:
        target = 0x50aaa0 if va == 0x622204 else 0x7b2800
        need(rows[va][3][-1] == ['CALL', None, [['ram', target, 4]]] and
             rows[va][3][-2] == ['STORE', None, [['space', 'ram', 0], ['register', 16, 4], ['const', va + 5, 4]]] and
             sites[va][5:7] == [b'call', hex(target).encode()], 'wrapper edge ' + hex(va))
    for va in (0x7b2822, 0x50aac3):
        need(sites[va][5:] == [b'stop', b'', b'import:MSVCR80.dll!memmove_s'], 'W20 secure-move stop')
    need(sites[0x62216d][5:] == [b'stop', b'0x694fc6', b'call-thunk'], 'unapproved scalar release')
    need(sites[0x62350f][5:] == [b'stop', b'0x694fd8', b'call-thunk'], 'earlier allocation stop')
    # In the fresh constructor the register-zero producer precedes all three
    # stores. Distinguish this from proving any call ever ran in the application.
    ebx = ['register', 12, 4]
    need(['INT_XOR', ebx, [ebx, ebx]] in rows[0x62315c][3], 'zero producer')
    for pc, offset in ((0x62315e, 4), (0x623161, 8), (0x623164, 12)):
        need(rows[pc][3] == [
            ['INT_ADD', ['unique', 0x6600, 4], [['register', 24, 4], ['const', offset, 4]]],
            ['COPY', ['unique', 0xa300, 4], [ebx]],
            ['STORE', None, [['space', 'ram', 0], ['unique', 0x6600, 4], ['unique', 0xa300, 4]]]],
            'fresh storage descriptor ' + hex(pc))


def controls(rows, sites):
    mutations = ((0x6231e6, lambda r: r[3][0][2][1].__setitem__(1, 4)),
                 (0x62356d, lambda r: r[3][0][2][0].__setitem__(1, 2)),
                 (0x6231f1, lambda r: r[3][0][2][0].__setitem__(1, 20)),
                 (0x6221f9, lambda r: r[3][-2][2][-1].__setitem__(1, 0x622209)),
                 (0x622204, lambda r: r[3][-1][2][0].__setitem__(1, 0x7b2800)),
                 (0x623161, lambda r: r[3][1][2][0].__setitem__(1, 0)),
                 (0x50aac2, lambda r: r[3][0][2][0].__setitem__(1, 8)),
                 (0x7b281e, lambda r: r[3][0][2][0].__setitem__(1, 4)),
                 (0x7b249a, lambda r: r.__setitem__(1, 2)),
                 (0x6234fc, lambda r: r[3][-1][2][0].__setitem__(1, 0x623565)))
    for va, mutate in mutations:
        altered = dict(rows)
        altered[va] = copy.deepcopy(rows[va])
        mutate(altered[va])
        try:
            labels(altered, sites)
        except ValueError:
            continue
        raise ValueError('accepted a changed typed operand at ' + hex(va))
    print(f'negative controls: {len(mutations)}/{len(mutations)} operand, resume, extent and branch substitutions rejected')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, required=True)
    parser.add_argument('--controls', action='store_true')
    args = parser.parse_args()
    runs = args.root / 'runs'
    rows = load_ir(runs)
    sites = load_sites(runs, rows)
    labels(rows, sites)
    startup = (runs / 'sho-window-contracts-913311e/checks/startup.json').read_bytes()
    need(hashlib.sha256(startup).hexdigest() == STARTUP_SHA, 'startup pin')
    app = next(r for r in json.loads(startup)['native_review'] if r['name'] == 'app')
    report = {r['va']: r['pending_resumes'][-1] for r in app['first_stops'] if r['va'] in ('0x7b2822', '0x50aac3')}
    need(app['review_only'] is True and report == {'0x7b2822': '0x6221b6', '0x50aac3': '0x622209'}, 'graph alternatives')
    print(f'{len(rows)} W6 typed rows joined to W20 size/op-count/mnemonic/owner; {len(WINDOWS)} window pins')
    print('incoming 6231f3,623572: both push [ESI+8], literal 1, address of local, ECX=ESI')
    print('W20 edges: 62212f/14e/1b1/1f9 -> 7b2800; 622204 -> 50aaa0; release 62216d stopped')
    print('app graph tops 6221b6/622209 are review-only; no nonempty tail or live allocation observed')
    print('receipt extent: 3 + 9 + 13 = 25 row retires; only 7b24a0 RET / 62212f CALL debit shadow budget')
    print('62350f stop dominates 623572 within sealed 6234c0; no cold grant or 50aac3 activation')
    if args.controls:
        controls(rows, sites)


if __name__ == '__main__':
    main()
