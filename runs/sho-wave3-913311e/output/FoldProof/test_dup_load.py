"""Synthetic controls only: no client bytes. Hand cases, randomized concrete equivalence, guard mutants."""
import importlib.util
import random
import sys
import types
from pathlib import Path

path = Path(__file__).with_name('dup_load.py')
spec = importlib.util.spec_from_file_location('dup_load', path)
dup = importlib.util.module_from_spec(spec)
spec.loader.exec_module(dup)

RAM = ['space', 'ram', 0]
r = lambda o, w=4: ['register', o, w]
u = lambda o, w=4: ['unique', o, w]
c = lambda v, w=4: ['const', v, w]
ld = lambda out, a: ['LOAD', out, [RAM, a]]
st = lambda a, v: ['STORE', None, [RAM, a, v]]
op = lambda code, out, *ins: [code, out, list(ins)]
use = lambda f, v: op('INT_EQUAL', r(f, 1), v, c(0))

# name, mnemonic, ops, whole refusal, [(action, reason)] per LOAD
CASES = [
 ('dup address/width/output', 'ADD', [ld(u(0), r(4)), use(518, u(0)), ld(u(0), r(4))], None, [('first', None), ('drop', None)]),
 ('CMP shape repeats', 'CMP', [ld(u(0), r(4)), use(518, u(0)), ld(u(0), r(4)), use(519, u(0))], None, [('first', None), ('drop', None)]),
 ('TEST shape repeats', 'TEST', [ld(u(0), r(4)), use(518, u(0)), ld(u(8), r(4)), use(519, u(8))], None, [('first', None), ('copy', None)]),
 ('single LOAD then COPY', 'CMP', [ld(u(0), r(4)), op('COPY', u(8), u(0)), use(518, u(8))], None, [('first', None)]),
 ('STORE between', 'SUB', [ld(u(0), r(4)), st(r(8), r(0)), ld(u(0), r(4))], None, [('first', None), ('keep', 'memory_write')]),
 ('direct ram output between', 'SUB', [ld(u(0), r(4)), op('COPY', ['ram', 64, 4], r(0)), ld(u(0), r(4))], None, [('first', None), ('keep', 'memory_write')]),
 ('post-STORE group folds separately', 'ADD', [ld(u(0), r(4)), ld(u(0), r(4)), st(r(4), r(0)), ld(u(0), r(4)), ld(u(0), r(4))], None,
  [('first', None), ('drop', None), ('keep', 'memory_write'), ('drop', None)]),
 ('address overwritten', 'SUB', [ld(u(0), r(4)), op('INT_ADD', r(4), r(4), c(4)), ld(u(0), r(4))], None, [('first', None), ('keep', 'address_written')]),
 ('address low byte overwritten', 'SUB', [ld(u(0), r(4)), op('COPY', r(5, 1), c(4, 1)), ld(u(0), r(4))], None, [('first', None), ('keep', 'address_written')]),
 ('LOAD overwrites its address', 'SUB', [ld(r(4), r(4)), ld(r(4), r(4))], None, [('first', None), ('keep', 'address_written')]),
 ('value overwritten', 'SUB', [ld(u(0), r(4)), op('INT_ADD', u(0), u(0), c(1)), ld(u(0), r(4))], None, [('first', None), ('keep', 'value_overwritten')]),
 ('value high byte overwritten', 'SUB', [ld(u(0), r(4)), op('COPY', u(3, 1), c(1, 1)), ld(u(0), r(4))], None, [('first', None), ('keep', 'value_overwritten')]),
 ('different width', 'SUB', [ld(u(0), r(4)), ld(u(0, 1), r(4))], None, [('first', None), ('first', None)]),
 ('different address varnode', 'SUB', [ld(u(0), r(4)), ld(u(8), r(8))], None, [('first', None), ('first', None)]),
 ('address read from ram', 'SUB', [ld(u(0), ['ram', 64, 4]), ld(u(0), ['ram', 64, 4])], None, [('keep', 'indirect_address')] * 2),
 ('LOCK user op', 'ADD', [op('CALLOTHER', None, c(17)), ld(u(0), r(4)), ld(u(0), r(4))], 'opcode', []),
 ('locked mnemonic', 'ADD.LOCK', [ld(u(0), r(4)), ld(u(0), r(4))], 'mnemonic', []),
 ('not single-read allowlisted', 'CMPSD.REPE', [ld(u(0), r(4)), ld(u(0), r(4))], 'mnemonic', []),
 ('internal branch', 'SUB', [ld(u(0), r(4)), op('CBRANCH', None, c(2), r(518, 1)), ld(u(0), r(4))], 'opcode', []),
 ('unknown opcode', 'SUB', [ld(u(0), r(4)), op('NEW_OP', u(8), u(0)), ld(u(0), r(4))], 'opcode', []),
 ('wrong address space', 'SUB', [['LOAD', u(0), [['space', 'io', 1], r(4)]]] * 2, 'malformed', []),
 ('16-bit address', 'SUB', [ld(u(0), r(4, 2))] * 2, 'malformed', []),
 ('zero width', 'SUB', [ld(u(0, 0), r(4))] * 2, 'malformed', []),
 ('missing output', 'SUB', [ld(None, r(4))] * 2, 'malformed', []),
]


def check_cases(m):
    bad = []
    for name, mn, ops, why, want in CASES:
        got_why, ds = m.decide(mn, ops)
        if (got_why, [(d.action, d.reason) for d in ds]) != (why, want):
            bad.append((name, got_why, ds))
        if why and m.fold(mn, ops) != ops:
            bad.append((name, 'refused input changed'))
    return bad


def run(ops, seed):
    """Tiny concrete machine for random synthetic ops: 32 bytes of register/unique, 256-byte memory."""
    rng = random.Random(seed)
    state = {s: bytearray(rng.randrange(256) for _ in range(32)) for s in ('register', 'unique')}
    mem = bytearray(rng.randrange(256) for _ in range(256))

    def at(space, off, w, value=None):
        buf = mem if space == 'ram' else state[space]
        idx = [(off + k) % len(buf) for k in range(w)]
        if value is None:
            return int.from_bytes(bytes(buf[k] for k in idx), 'little')
        for k, b in zip(idx, (value % (1 << 8 * w)).to_bytes(w, 'little')):
            buf[k] = b

    get = lambda v: v[1] if v[0] == 'const' else at(*v)
    for code, out, ins in ops:
        if code == 'LOAD':
            at(*out, at('ram', get(ins[1]), out[2]))
        elif code == 'STORE':
            at('ram', get(ins[1]), ins[2][2], get(ins[2]))
        else:
            at(*out, get(ins[0]) if code == 'COPY' else get(ins[0]) + get(ins[1]))
    return state, mem


def rand_ops(rng):
    reg = lambda w=None: [rng.choice(('register', 'unique')), rng.randrange(0, 9), w or rng.choice((1, 2, 4))]
    addrs = [reg(4), reg(4), c(rng.randrange(256))]
    outs = [reg(), reg()]
    ops = []
    for _ in range(rng.randrange(2, 9)):
        k = rng.random()
        if k < .6: ops.append(ld(rng.choice(outs), rng.choice(addrs)))
        elif k < .7: ops.append(st(rng.choice(addrs), reg()))
        elif k < .75: ops.append(op('COPY', ['ram', rng.randrange(250), 4], reg(4)))
        else:
            o = reg()
            ops.append(op('INT_ADD', o, reg(o[2]), c(rng.randrange(1, 9), o[2])))
    return ops


def fuzz(m, n):
    rng, removed, wrong = random.Random(913311), 0, 0
    for i in range(n):
        ops = rand_ops(rng)
        new = m.fold('SUB', ops)
        fewer = sum(o[0] == 'LOAD' for o in ops) - sum(o[0] == 'LOAD' for o in new)
        removed += fewer
        wrong += bool(fewer) and run(ops, i) != run(new, i)
    return removed, wrong


# Each mutant removes one guard and must be caught by both suites unless noted.
MUTANTS = {
 'no memory-write barrier': ("            live.clear()\n", "            pass\n"),
 'no direct-ram write barrier': ("if code == 'STORE' or (out is not None and out[0] == 'ram'):", "if code == 'STORE':"),
 'no address kill': ("if overlaps(out, v[1]) or overlaps(out, k[0])]", "if overlaps(out, v[1])]"),
 'no value kill': ("if overlaps(out, v[1]) or overlaps(out, k[0])]", "if overlaps(out, k[0])]"),
 'exact-offset overlap': ("a[1] < b[1] + b[2] and b[1] < a[1] + a[2]", "a[1] == b[1]"),
 'LOAD own-address ignored': ("            if overlaps(out, key[0]):\n", "            if False:\n"),
 'width ignored': ("key = (tuple(ins[1]), out[2])", "key = (tuple(ins[1]), 0)"),
}


def main():
    bad = check_cases(dup)
    removed, wrong = fuzz(dup, 40000)
    print(f'cases={len(CASES)} failed={len(bad)} fuzz=40000 loads_removed={removed} mismatches={wrong}')
    for b in bad: print('  ', b)
    ok = not bad and removed > 0 and wrong == 0
    text = path.read_text(encoding='utf-8')
    for name, (old, new) in MUTANTS.items():
        assert text.count(old) == 1, name
        m = types.ModuleType('mutant')
        exec(compile(text.replace(old, new), name, 'exec'), m.__dict__)  # our own source, edited in memory
        failed, (_, wrong) = len(check_cases(m)), fuzz(m, 8000)
        print(f'mutant {name!r}: cases_failed={failed} fuzz_mismatches={wrong}')
        ok &= failed > 0 and wrong > 0
    print('PASS' if ok else 'FAIL')
    return not ok


if __name__ == '__main__':
    sys.exit(main())
