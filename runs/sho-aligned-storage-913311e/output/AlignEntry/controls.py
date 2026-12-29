"""Invented byte/metadata negatives only. No guest operation evaluation."""
from pathlib import Path
import json
import runpy
from types import SimpleNamespace

proof = SimpleNamespace(**runpy.run_path(str(Path(__file__).with_name('entry.py'))))
need = proof.need
hx = bytes.fromhex
refusals = []


def reject(label, test, *args):
    try:
        test(*args)
    except ValueError:
        refusals.append(label)
        return
    raise AssertionError(label)


def literal(pre, post):
    result = proof.collar(hx(pre), hx(post))
    need(not isinstance(result, str), 'held')
    return result


before = '6a106818010000'
after = '83c40889442418'
need(literal(before, after) == (5, 280, 'MOV', 4, 'esp'), 'full dword')
need(literal('6a106a7f', '83c40885c0') == (2, 127, 'TEST', 2, 'self'), 'signed byte')
need(literal('6a106a08', '83c4083bc3')[4] == 'ebx', 'preserved comparator')
need(literal(before, '83c4088945d4')[4] == 'ebp', 'full EBP store')
for value in ('6a086a40', '6a206a40', '6a106a00', '6a106a80', '6a106aff', '6a106800000000',
              '6a1068ffffffff', '6a106801000001', '6a1066680300', '6a1050', '6a10906a04'):
    reject('producer:'+value, literal, value, after)
for value in ('83c40485c0', '83c41085c0', '8bf083c40885c0', '83c4083bc1', '83c4083bc2',
              '83c40884c0', '83c4086685c0', '83c40888442408', '83c408894c2408', '83c408894424fc',
              '83c40889442401', '83c40889442400', '83c40889448c08', '83c4088945f8', '83c408ffd0'):
    reject('tail:'+value, literal, before, value)
for value in ('ff1525468a00', 'ff2524468a00', 'ff1524468a', 'ff15bc458a00', 'ffd0'):
    reject('slot:'+value, proof.graph, 0x148, hx(value), 'CALL')

# Reverse paths: branch merge, a self-loop and one matched return. A full kill
# on one predecessor must not hide a partial definition on the other.
a, b, c, d, e = (None, 1), (None, 2), (None, 3), (None, 4), (7, 8)
reverse = {a: [], b: [a], c: [a], d: [b, c, d], e: [d]}
roles = {1: (set(), set()), 2: (set(), {4, 5, 6, 7}), 3: (set(), {4, 5}), 4: (set(), set()), 8: ({4, 5, 6, 7}, set())}
hits = proof.stale(reverse, roles, a)
need([r['byte'] for r in hits] == [6, 7] and all(r['matched_call'] == '0x7' and r['path'] == ['0x1', '0x3', '0x4', '0x8'] for r in hits), 'matched return or merge')
roles[3] = (set(), {4, 5, 6, 7})
need(not proof.stale(reverse, roles, a), 'full kills must terminate dependency')
reg = proof.reg
contact = proof.byte_contacts
need(contact([['tag', reg(4), [reg(4, 1), reg(9, 1)]]]) == ({4, 9}, {4, 5, 6, 7}), 'input must precede output')
need(contact([['tag', reg(4), []], ['tag', None, [reg(5, 1)]]])[0] == set(), 'fresh source')
need(contact([['CBRANCH', None, [proof.const(2)]], ['tag', reg(4), []]])[1] == set(), 'conditional kill')
need(contact([['tag', reg(0x1200, 16), [reg(0x1200, 16)]]])[0] == set(range(0x1200, 0x1210)), 'vector byte coverage')
need(contact([['tag', None, [reg(0x1091, 1), reg(514, 1)]]])[0] == {0x1091, 514}, 'condition byte coverage')


def row(pc):
    return proof.admission(pc, dict(owner=0x140, push=pc-5, size=0x118))


pool = {v: row(v) for v in (0x148, 0x174)}
header = (proof.HEADER+'\n').encode('ascii')
line1, line2 = ((r+'\n').encode('ascii') for r in pool.values())
blob = header+line1+line2
need(proof.approve(blob, pool, b'', {}) == {0x148: proof.SERVICE, 0x174: proof.SERVICE}, 'selection')
need(not proof.approve(header, pool, b'', {}), 'empty diagnostic')
for label, bad in [('duplicate', blob+line2), ('order', header+line2+line1), ('crlf', blob.replace(b'\n', b'\r\n')),
                   ('truncated', blob[:-1]), ('extra LF', blob+b'\n'), ('BOM', b'\xef\xbb\xbf'+blob), ('blank', b'')]:
    reject(label, proof.approve, bad, pool, b'', {})
for col in range(9):
    fields = line1.rstrip(b'\n').split(b'\t')
    fields[col] = b'0x999' if col != 4 else b'c_allocate'
    reject('column:'+str(col), proof.approve, header+b'\t'.join(fields)+b'\n', pool, b'', {})
for pc in sorted(proof.KNOWN_HOLDS):
    line = row(pc)
    reject('external-veto:'+hex(pc), proof.approve, header+(line+'\n').encode(), {pc: line}, b'', {})
sv = b'va\tservice\timport\n0x10\told\tdll!old\n'
need(proof.service_delta(sv, {0x148: proof.SERVICE}) == sv+b'0x148\taligned_allocate\tMSVCR80.dll!_aligned_malloc\n', 'service identity')
reject('service collision', proof.service_delta, sv, {0x10: proof.SERVICE})
reject('duplicate prior service', proof.service_delta, sv+b'0x10\tother\tdll!other\n', {})
print(json.dumps(dict(rejected=len(refusals), controls=refusals, merged_stale_bytes=[6, 7], vector_bytes=16), sort_keys=True))
