"""Invented structural anti-examples only. Do not execute the modeled instructions."""
import importlib.util
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
spec = importlib.util.spec_from_file_location('normal_witness', HERE / 'tests/lift/verify_normal_frames.py')
v = importlib.util.module_from_spec(spec)
spec.loader.exec_module(v)
checks = []


def expect(name, condition):
    if not condition:
        raise AssertionError(name)
    checks.append(name)


def reject(name, fn, *args):
    try:
        fn(*args)
    except ValueError as exc:
        expect(name, bool(str(exc)))
    else:
        raise AssertionError('accepted ' + name)


# These are data descriptors only. The target is before the synthetic source,
# so interpreting the rel32 as unsigned cannot pass.
p, q = 0x1000180, 0x1000110
raw = bytes.fromhex('e88bffffff')
save = ['STORE', None, [v.RAM, v.ESP, ['const', p + 5, 4]]]
call = ['CALL', None, [['ram', q, 4]]]
graph = [v.DECREMENT, save, call]
expect('signed target and complete call', v.raw_calls(raw, p, q) == {p})
expect('short raw call', not v.raw_calls(raw[:4], p, q))
v.check_call(p, q, raw, graph, b'\x08')
reject('E9 transfer', v.check_call, p, q, b'\xe9' + raw[1:], graph, b'\x08')
reject('return into suffix', v.check_call, p, q, raw, [v.DECREMENT,
       ['STORE', None, [v.RAM, v.ESP, ['const', p + 6, 4]]], call], b'\x08')
reject('premature SAVE', v.check_call, p, q, raw, [save, v.DECREMENT, call], b'\x08')
reject('indirect call', v.check_call, p, q, raw, [*graph[:2], ['CALLIND', None, call[2]]], b'\x08')
reject('wrong call selector', v.check_call, p, q, raw, graph, b'\x04')
reject('wrong call width', v.check_call, p, q, raw, [*graph[:2], ['CALL', None, [['ram', q, 2]]]], b'\x08')
unique = ['unique', 267520, 4]
push = [['COPY', unique, [v.reg(6)]], v.DECREMENT, ['STORE', None, [v.RAM, v.ESP, unique]]]
expect('full predecrement capture', v.check_push(b'\x56', push, b'\x08') == 6)
reject('wrong push source', v.check_push, b'\x53', push, b'\x08')
reject('pushed wrong temporary', v.check_push, b'\x56', [*push[:2],
       ['STORE', None, [v.RAM, v.ESP, ['unique', 267524, 4]]]], b'\x08')
reject('untyped PUSH', v.check_push, b'\x56', push, b'')
lea = [['INT_ADD', ['unique', 30208, 4], [['const', 28, 4], v.ESP]]]
expect('positive disp8', v.stack_disp(bytes.fromhex('8d74241c'), lea) == 28)
expect('negative disp8 held', v.stack_disp(bytes.fromhex('8d7424fc'), lea) is None)
expect('indexed LEA held', v.stack_disp(bytes.fromhex('8d74641c'), lea) is None)
reject('wrong typed displacement', v.stack_disp, bytes.fromhex('8d742420'), lea)

# Bytewise ownership serves as an independent interval oracle, covering a
# vector ending exactly at the matrix, two equal vectors, and one-lane leaks.
voxels = {}
for start in range(8, 129, 4):
    for width in (12, 64):
        voxels[start, width] = frozenset(range(start, start + width))
size = 0
for out in range(8, 129, 4):
    for src in range(8, 129, 4):
        for mat in range(8, 129, 4):
            x, y, z = voxels[out, 12], voxels[src, 12], voxels[mat, 64]
            collision = (min(x | y | z) < 16 or max(x | y | z) >= 128 or
                         (x != y and not x.isdisjoint(y)) or not x.isdisjoint(z) or not y.isdisjoint(z))
            if collision != v.overlaps((out, src, mat), (12, 12, 64), 16, 128):
                raise AssertionError((out, src, mat))
            size += 1
expect('unaligned local', v.overlaps((21, 36, 56), (12, 12, 64), 16, 128))
expect('matrix aliases a vector', v.overlaps((20, 36, 36), (12, 12, 64), 16, 128))
expect('three equal matrices', v.overlaps((20, 20, 20), (64, 64, 64), 16, 128))
expect('equal matrix inputs only', v.overlaps((20, 84, 84), (64, 64, 64), 16, 160))


def copy(dst, src):
    return ['COPY', dst, [src]]


def use(node):
    return copy(['unique', 400, node[2]], node)


def write(node):
    return copy(node, ['const', 0, node[2]])


def stale(*ops):
    return v.def_use(ops, v.VOLATILE, True)[3] is not None


expect('CL does not clear ECX', stale(write(['register', 4, 1]), use(v.reg(1))))
expect('full ECX before use', not stale(write(v.reg(1)), use(v.reg(1))))
expect('source precedes destination', stale(copy(v.reg(2), v.reg(2))))
expect('XMM7 high lane stale', stale(write(['register', 0x13c0, 4]), use(['register', 0x13c0, 16])))
expect('one XMM lane actually defined', not stale(write(['register', 0x1244, 4]), use(['register', 0x1244, 4])))
expect('status alias', stale(use(['register', 0x10a2, 2])))
expect('flags alias', stale(use(['register', 0x280, 4])))
expect('conditional def not definite', stale(['CBRANCH', None, [['ram', q, 4]]], write(v.reg(1)), use(v.reg(1))))
expect('partial EAX', stale(write(['register', 0, 1])))
expect('EAX result read', v.def_use([use(v.reg(0))], v.VOLATILE, True)[2] == 'read')
expect('EAX full kill', v.def_use([write(v.reg(0))], v.VOLATILE, True)[2] == 'overwrite')
branch = v.Site(p, 2, 1, p - 8, 'JMP', 'branch', q, '')
expect('unconditional only', v.successors(branch, {}) == (q,))
expect('conditional two arms', v.successors(branch._replace(mnemonic='JZ'), {}) == (q, p + 2))
choices = tuple(q + 7 * j for j in range(5))
expect('switch no lexical continuation', v.successors(branch._replace(kind='switch', target=0), {p: choices}) == choices)

# Fabricated PCs are never real service evidence. Assert that an issuer cannot
# authorize a different delta, slot, owner, order or family by repinning bytes.
trial = (hex(p), hex(p - 8), hex(p + 5), hex(v.TARGET), hex(v.SLOT), 'normal_product', '0x14', '0x14', '0x28')
rows = {p: trial}
text = v.encode(rows)
expect('canonical synthetic approval', v.approved(text, rows, None) == rows)
reject('empty scope veto', v.approved, text, {}, None)
reject('wrong argument delta', v.approved, text.replace(b'0x28', b'0x2c'), rows, None)
reject('invented heap aperture', v.approved, text.replace(b'0x14', b'0x0'), rows, None)
reject('bad resume', v.approved, text.replace(hex(p + 5).encode(), hex(p + 4).encode()), rows, None)
reject('slot swap', v.approved, text.replace(hex(v.SLOT).encode(), b'0x8a495c'), rows, None)
reject('padded hex', v.approved, text.replace(b'0x28', b'0x028'), rows, None)
reject('duplicate', v.approved, text + text[len(v.HEADER):], rows, None)
reject('CRLF', v.approved, text.replace(b'\n', b'\r\n'), rows, None)
reject('missing final LF', v.approved, text[:-1], rows, None)
old = f'{p:#x}\t5\t3\t{p - 8:#x}\tCALL\tstop\t{v.TARGET:#x}\tcall-thunk\n'.encode()
new = f'{p:#x}\t5\t3\t{p - 8:#x}\tCALL\tservice\t{v.TARGET:#x}\t\n'.encode()
services = b'va\tservice\timport\n0x2000000\tolder\tlib!F\n'
added = f'{p:#x}\tnormal_product\td3dx9_36.dll!D3DXVec3TransformNormal\n'.encode()
expect('ordered insertion and exact replacement', v.changes(old, services, rows) == {
       'sites.tsv': v.digest(new), 'services.tsv': v.digest(services.replace(b'0x2000000', added + b'0x2000000'))})
reject('foreign stopped call', v.changes, old.replace(b'call-thunk', b'other-stop'), services, rows)
print(json.dumps({'controls': checks, 'checks': len(checks), 'byte_sets': size}, indent=2))
