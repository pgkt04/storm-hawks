"""Static producer checks. No emission, guest operations, startup, or generated input edits."""
import argparse
from copy import deepcopy
import csv
import json
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import audit


def signature(pc, slot):
    tmp = ['unique', 388864, 4]
    stack = ['register', 16, 4]
    return [pc, 6, 'CALL', [
        ['COPY', tmp, [['ram', slot, 4]]],
        ['INT_SUB', stack, [stack, ['const', 4, 4]]],
        ['STORE', None, [['space', 'ram', 0], stack, ['const', pc+6, 4]]],
        ['CALLIND', None, [tmp]],
    ]]


def fixture(entry, lo, hi, thunk=0):
    # Real parser, artificial inclusive range.
    return audit.Owners((f'entry_va\tthunk\tinclusive_ranges\n{entry:08x}\t{thunk}\t{lo:08x}-{hi:08x}\n').encode())


def controls(root, matcher):
    from emit import Refuse
    refusals, positives = [], []
    owner = 0x401200
    export = root/audit.W22
    for aligned in (False, True):
        pc = owner+31
        service, slot, symbol, align = (('aligned_allocate', 0x8a4624, 'MSVCR80.dll!_aligned_malloc', '0x10')
                                     if aligned else ('c_allocate', 0x8a45bc, 'MSVCR80.dll!malloc', ''))
        prefix = b'\x6a\x10' if aligned else b''
        code = prefix+b'\x6a\x30\xff\x15'+slot.to_bytes(4, 'little')+b'\x83\xc4'+bytes([8 if aligned else 4])+b'\x85\xc0'
        start = pc-2-len(prefix)
        image = bytes(start-audit.BASE)+code
        layout = fixture(owner, owner, pc+10)
        sites = {pc: (owner, slot, service)}
        row = signature(pc, slot)
        ledger = f'{pc:#x}\t{owner:#x}\t{pc+6:#x}\t{slot:#x}\t{service}\t{pc-2:#x}\t0x30\t{align}\t{pc+6:#x}\n'
        fields = ledger[:-1].split('\t')
        def record(**updates):
            changed = dict(zip(matcher.HEADER.split('\t'), fields))
            changed.update(updates)
            return ('\t'.join(changed.values())+'\n').encode()
        header = (matcher.HEADER+'\n').encode()
        data = header+record()
        name = service+':'
        def check_match(why, *, graph=row, origin=owner, binary=image, widths=b'\x08', allowed=sites, spans=layout):
            result = matcher.match(allowed, graph, origin, binary, spans, widths)
            if why == 'exact':
                audit.need(result == service, 'lost exact '+service)
                positives.append(name+why)
            else:
                audit.need(result is None, 'accepted '+name+why)
                refusals.append(name+why)
        check_match('exact')
        check_match('no permit', allowed={})
        check_match('wrong service', allowed={pc: (owner, slot, 'release_new')})
        check_match('wrong owner', origin=owner+1)
        check_match('thunk', spans=fixture(owner, owner, pc+10, 1))
        check_match('unowned resume', spans=fixture(owner, owner, pc+5))
        check_match('tail-jump', binary=image.replace(b'\xff\x15', b'\xff\x25'))
        check_match('selector 4', widths=b'\x04')
        check_match('missing selector', widths=b'')
        check_match('extra selector', widths=b'\x08\x08')
        check_match('integer-like width', widths=bytearray(b'\x08'))
        for why, path, value in [
                ('foreign pc', (0,), pc+1), ('wrong length', (1,), 5), ('noninteger length', (1,), 6.0),
                ('form', (2,), 'JMP'), ('missing op', (3,), row[3][1:]), ('surplus op', (3,), row[3]+[row[3][0]]),
                ('alias tmp', (3, 0, 1, 1), 1234), ('import alias', (3, 0, 2, 0, 1), slot+4),
                ('narrow load', (3, 0, 2, 0, 2), 1), ('stack adjustment', (3, 1, 2, 1, 1), 8),
                ('selector bool', (3, 2, 2, 0, 2), False), ('selector space', (3, 2, 2, 0, 1), 'register'),
                ('destination register', (3, 2, 2, 1, 1), 12), ('wrong resume', (3, 2, 2, 2, 1), pc+5),
                ('partial return', (3, 2, 2, 2, 2), 2), ('other target', (3, 3, 2, 0), ['register', 0, 4])]:
            graph = deepcopy(row)
            node = graph
            for k in path[:-1]:
                node = node[k]
            node[path[-1]] = value
            check_match(why, graph=graph)
        def reject(why, reason, *, blob=data, sha=None, binary=image, spans=layout, deny=(), provider=symbol):
            try:
                matcher.collect(export, binary, spans, {slot:provider}, deny, blob, sha or audit.digest(blob))
            except Refuse as exc:
                audit.need(str(exc) == reason, f'{why}: wrong refusal {exc}')
                refusals.append(name+why)
            else:
                raise ValueError('accepted '+name+why)
        reject('wrong permit pin', 'unreviewed CRT reservations', sha='0'*64)
        reject('empty production permit', 'CRT reservation ledger', blob=header)
        reject('crlf', 'CRT reservation ledger', blob=data.replace(b'\n', b'\r\n'))
        reject('missing final LF', 'CRT reservation ledger', blob=data[:-1])
        reject('column shift', 'CRT reservation row', blob=data[:-1]+b'\t\n')
        reject('release service', 'CRT reservation row', blob=header+record(service='release_new'))
        reject('duplicate', 'CRT reservation identity', blob=data+record())
        reject('not ascending', 'CRT reservation identity', blob=data+record(pc=hex(pc-1), resume=hex(pc+5), cleanup=hex(pc+5)))
        reject('padding', 'CRT reservation identity', blob=header+record(size='0x030'))
        reject('slot substitute', 'CRT reservation identity', blob=header+record(slot=hex(slot+4)))
        reject('misnamed CRT', 'CRT reservation identity', provider='MSVCR80.dll!free')
        reject('alignment drift', 'CRT reservation identity', blob=header+record(alignment='0x20'))
        reject('delayed cleanup', 'CRT reservation identity', blob=header+record(cleanup=hex(pc+8)))
        reject('zero', 'CRT literal', blob=header+record(size='0x0'))
        reject('negative imm8', 'CRT literal', blob=header+record(size='0x80'))
        reject('oversized', 'CRT literal', blob=header+record(size='0x1000001', push=hex(pc-5)))
        reject('intervening byte', 'CRT literal', blob=header+record(push=hex(pc-3)))
        reject('different literal', 'CRT reservation bytes', blob=header+record(size='0x31'))
        reject('far call', 'CRT reservation bytes', binary=image.replace(b'\xff\x15', b'\xff\x1d'))
        reject('wrong cdecl', 'CRT reservation bytes', binary=image[:-3]+b'\x0c\x85\xc0')
        reject('partial result', 'CRT result', binary=image[:-2]+b'\x84\xc0')
        reject('stale compare', 'CRT result', binary=image[:-2]+b'\x3b\xc1')
        reject('foreign store', 'CRT result', binary=image[:-2]+(b'\x89\x46\x0c' if aligned else b'\x89\x44\x24\x04'))
        reject('short owner', 'CRT reservation window', spans=fixture(owner, owner, pc+9))
        reject('interior entry', 'CRT reservation window', spans=fixture(pc, owner, pc+10), blob=header+record(owner=hex(pc)))
        for pos in range(start, pc+11):
            reject(f'denied byte {pos-start}', 'CRT reservation window', deny={pos})
        if aligned:
            reject('missing alignment push', 'CRT reservation bytes', binary=image.replace(b'\x6a\x10', b'\x90\x90'))
            reject('negative stack spill', 'CRT result', binary=image[:-2]+b'\x89\x44\x24\xfc')
    return dict(exact=positives, rejected=len(refusals), reasons=refusals)


def signatures(root, matcher, aligned):
    # Reconcile the two independently proposed pools one at a time. These are graph signatures, not authorizations.
    image = audit.read(root/'Storm Hawks Sky Race/dev/game/sho.exe', audit.CLIENT)
    layout = audit.Owners(audit.read(root/audit.W22/'functions.tsv', audit.FUNCTIONS))
    imports, _ = audit.imports(image)
    policy = (root/'tools/offline/checkpoints.tsv').read_bytes().replace(b'\r\n', b'\n')
    audit.need(audit.digest(policy) == audit.POLICY, 'policy mismatch')
    deny = {int(row['primary_va'], 16) for row in csv.DictReader(policy.decode().splitlines(), delimiter='\t')
            if row['image'] == 'sho' and row['if_presented'] in ('gated', 'unsupported')}
    result = {}
    for family, path, pin in (
            ('c_allocate', HERE/'proposed.tsv', 'a629a08d53bf04ba444ab2687ca2d8571e827469c6075d0b6b27c358da7328ff'),
            ('aligned_allocate', aligned, 'c924b37a8d8b355aae0146b9ec7d70504c455291b129840b4cc0543764024ef8')):
        data = audit.read(path, pin)
        rules = matcher.collect(root/audit.W22, image, layout, imports, deny, data, pin)
        for pc, (owner, slot, service) in rules.items():
            audit.need(matcher.match(rules, signature(pc, slot), owner, image, layout, b'\x08') == service == family,
                       'signature mismatch')
        result[family] = dict(proposal=pin, graph_count=len(rules))
    return result


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', type=Path, default=Path.cwd())
    parser.add_argument('--aligned-proposal', type=Path)
    args = parser.parse_args()
    root = args.repo.resolve()
    sys.path[:0] = [str(HERE/'tools/lift/whole'), str(root/'tools/lift/whole'), str(root/'tools/lift/integer')]
    import crt_calls
    report = controls(root, crt_calls)
    if args.aligned_proposal:
        report['local_signatures'] = signatures(root, crt_calls, args.aligned_proposal)
    sys.stdout.buffer.write((json.dumps(report, indent=2, sort_keys=True)+'\n').encode())
