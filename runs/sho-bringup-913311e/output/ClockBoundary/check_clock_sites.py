"""Static stdcall-cleanup check for clock_boundary.hpp; decodes the pinned listing, executes nothing.

usage: python -I -B check_clock_sites.py REPO
For each function every candidate cleanup is tried. A candidate is contradicted if two paths join
at different ESP, or a RET is reached off the entry ESP or without EBX/EBP/ESI/EDI restored. Paths
stop at calls whose cleanup is unknown (cuts). A sole survivor is a proof. Aliasing assumption: stores through
pointers not derived from ESP do not hit the frame, and undecorated MSVCR80 imports are cdecl.
"""
import csv
import itertools
import sys
from pathlib import Path

REPO = Path(sys.argv[1])
sys.path.insert(0, str(REPO / 'tools'))
from ghidra_listing import Listing  # noqa: E402

LISTING = REPO / 'runs/sho-wave3-913311e/export/indexed'
FUNCTIONS = REPO / 'runs/sho-whole-913311e/generated/functions.tsv'
EAX, ECX, EDX, EBX, ESP, EBP, ESI, EDI = 0, 4, 8, 12, 16, 20, 24, 28
SAVED = (EBX, EBP, ESI, EDI)
# IAT slot: (name, expected cleanup, bytes written through arg0)
SERVICES = {
    0x8a40d4: ('GetSystemTimeAsFileTime', 4, 8), 0x8a404c: ('GetCurrentProcessId', 0, 0),
    0x8a408c: ('GetCurrentThreadId', 0, 0), 0x8a4098: ('GetTickCount', 0, 0),
    0x8a4070: ('QueryPerformanceCounter', 4, 8), 0x8a4074: ('QueryPerformanceFrequency', 4, 8),
}
IMPORTS = REPO / 'runs/sho-wave3-913311e/output/CallFacts/import_effects.tsv'
CDECL_MODULE = 'MSVCR80.dll'
STARTUP_IAT, STARTUP_SITE, STARTUP_BYTES = 0x8a4060, 0x694d01, 0x44
INIT_FUNCTION = 0x695766
INIT_ORDER = [(0x69579b, 0x8a40d4), (0x6957a7, 0x8a404c), (0x6957af, 0x8a408c), (0x6957b7, 0x8a4098), (0x6957c3, 0x8a4070)]
CANDIDATES = (0, 4, 8)
STEP_LIMIT = 20000


class Mismatch(Exception):
    pass


class OutOfScope(Exception):
    pass


def bodies():
    with FUNCTIONS.open(encoding='utf-8') as src:
        return {int(r['entry_va'], 16): [tuple(int(x, 16) for x in part.split('-')) for part in
                                         r['inclusive_ranges'].split(';')]
                for r in csv.DictReader(src, delimiter='\t')}


def cdecl_imports():
    """C runtime imports with undecorated names use cdecl; decorated C++ members stay out of scope."""
    with IMPORTS.open(encoding='utf-8') as src:
        return {int(r['iat_va'], 16) for r in csv.DictReader(src, delimiter='\t')
                if r['module'] == CDECL_MODULE and not r['symbol'].startswith('?')}


def code(listing, ranges):
    return {i[0]: i for lo, hi in ranges for i in listing.instructions(lo, hi + 1)}


def internal_cleanup(listing, functions, target):
    if target not in functions:
        raise OutOfScope(f'internal {target:#x}')
    found = set()
    for _, _, name, ops in code(listing, functions[target]).values():
        if name.startswith('RET'):
            pops = [i[1][1] for op, out, i in ops if op == 'INT_ADD' and out == ['register', ESP, 4]]
            found.add(sum(pops) - 4)
    if len(found) != 1:
        raise OutOfScope(f'ambiguous cleanup {target:#x}')
    return found.pop()


class State:
    def __init__(self, pc, regs, frame):
        self.pc, self.regs, self.frame = pc, regs, frame

    def key(self):
        return self.pc, tuple(sorted(self.regs.items())), tuple(sorted(self.frame.items()))


def step(insn, state, cleanup_of):
    """Return successor PCs; mutate registers and stack slots. Unknown values are None."""
    va, size, _, ops = insn
    regs, frame, temps = state.regs, state.frame, {}

    def value(node):
        space, offset, width = node
        if space == 'const':
            return 'const', offset
        if width != 4:
            return None
        if space == 'register':
            return regs.get(offset)
        if space == 'ram':
            return 'ram', offset
        return temps.get(offset)

    def assign(node, new):
        space, offset, width = node
        if space == 'register' and offset < 32:
            regs.pop(offset & ~3, None)
            if width == 4 and new is not None:
                regs[offset] = new
        elif space == 'unique':
            temps[offset] = new if width == 4 else None

    def forget(start, count):
        for slot in [s for s in frame if s < start + count and start < s + 4]:
            del frame[slot]

    following = [va + size]
    for op, out, inputs in ops:
        if op == 'STORE':
            where = value(inputs[1])
            if where and where[0] == 'stack':
                forget(where[1], inputs[2][2])
                if inputs[2][2] == 4 and value(inputs[2]) is not None:
                    frame[where[1]] = value(inputs[2])
        elif op == 'LOAD':
            where = value(inputs[1])
            assign(out, frame.get(where[1]) if where and where[0] == 'stack' and out[2] == 4 else None)
        elif op in ('INT_ADD', 'INT_SUB') and out[2] == 4:
            a, b = value(inputs[0]), value(inputs[1])
            if op == 'INT_ADD' and a and a[0] == 'const':
                a, b = b, a
            result = None
            if a and b and a[0] == 'stack' and b[0] == 'const':
                delta = (b[1] + 0x80000000) % 0x100000000 - 0x80000000
                result = 'stack', a[1] + (delta if op == 'INT_ADD' else -delta)
            assign(out, result)
        elif op == 'COPY':
            assign(out, value(inputs[0]))
        elif op == 'CBRANCH':
            following.append(inputs[0][1])
        elif op == 'BRANCH':
            following = [inputs[0][1]]
        elif op == 'RETURN':
            if regs.get(ESP) != ('stack', 4) or any(regs.get(r) != ('initial', r) for r in SAVED):
                raise Mismatch(hex(va))
            return []
        elif op in ('CALL', 'CALLIND'):
            target = ('ram', inputs[0][1]) if op == 'CALL' else value(inputs[0])
            if regs.get(ESP, (None,))[0] != 'stack':
                raise Mismatch(hex(va))
            low = regs[ESP][1]
            clean, written = cleanup_of(op, target)
            if written:
                pointer = frame.get(low + 4)
                if pointer and pointer[0] == 'stack':
                    forget(pointer[1], written)
            regs[ESP] = 'stack', low + 4 + clean
            for r in (EAX, ECX, EDX):
                regs.pop(r, None)
        elif out is not None:
            assign(out, None)
    return following


def balanced(listing, functions, cdecl, entry, cleanup):
    """False if contradicted; also the services used, RET arrivals and out-of-scope cut-offs."""
    text = code(listing, functions[entry])
    used, cuts, returns, depth = set(), set(), 0, {}

    def cleanup_of(op, target):
        if op == 'CALL':
            return internal_cleanup(listing, functions, target[1]), 0
        if target and target[0] == 'ram' and target[1] in SERVICES:
            used.add(target[1])
            return cleanup[target[1]], SERVICES[target[1]][2]
        if target and target[0] == 'ram' and target[1] in cdecl:
            return 0, 0
        raise OutOfScope('import ' + (hex(target[1]) if target else 'unresolved'))

    start = {r: ('initial', r) for r in SAVED} | {ESP: ('stack', 0)}
    pending, seen = [State(entry, start, {})], set()
    while pending:
        state = pending.pop()
        if state.key() in seen:
            continue
        seen.add(state.key())
        if depth.setdefault(state.pc, state.regs.get(ESP)) != state.regs.get(ESP):
            return False, used, returns, cuts
        if len(seen) > STEP_LIMIT:
            raise RuntimeError('state limit')
        try:
            targets = step(text[state.pc], state, cleanup_of)
        except OutOfScope as cut:
            cuts.add(f'{state.pc:#x} {cut}')
            continue
        except Mismatch:
            return False, used, returns, cuts
        returns += not targets
        pending += [State(t, dict(state.regs), dict(state.frame)) for t in targets]
    return True, used, returns, cuts


def main():
    listing, functions, cdecl = Listing(LISTING), bodies(), cdecl_imports()
    entries = [int(a, 16) for a in sys.argv[2:]] or DEFAULT
    proven, failed = {}, False
    for entry in entries:
        expected = {k: v[1] for k, v in SERVICES.items()}
        ok, used, returns, cuts = balanced(listing, functions, cdecl, entry, expected)
        names = sorted(used)
        survivors = []
        for choice in itertools.product(CANDIDATES, repeat=len(names)):
            trial = expected | dict(zip(names, choice))
            if any(k in proven and trial[k] != proven[k] for k in names):
                continue
            if balanced(listing, functions, cdecl, entry, trial)[0]:
                survivors.append(choice)
        print(f'{entry:#x} expected={"OK" if ok else "FAIL"} returns={returns} cuts={sorted(cuts)}')
        print('   ', [SERVICES[k][0] for k in names], 'survivors:', survivors)
        failed |= not ok
        if len(survivors) == 1:
            proven.update(zip(names, survivors[0]))
    for slot, (name, expected, _) in SERVICES.items():
        print(f'{name}: {"proved " + str(proven[slot]) if slot in proven else "not isolated"} (expected {expected})')
        failed |= slot in proven and proven[slot] != expected

    text = code(listing, functions[INIT_FUNCTION])
    order = [(va, i[0][1]) for va in sorted(text) if text[va][2] == 'CALL'
             for op, _, i in text[va][3] if op == 'COPY' and i[0][0] == 'ram']
    order_ok = order == INIT_ORDER
    print('initializer order FILETIME, process, thread, tick, counter:', 'OK' if order_ok else 'FAIL')

    # The SEH frame restores ESP from EBP, so this site shows its argument, not its cleanup.
    window = list(listing.instructions(0x694cfa, 0x694d07))
    call = window[-1]
    pushes = [i for i in window if i[2] == 'PUSH']
    startup_ok = (call[0] == STARTUP_SITE and len(pushes) == 1 and
                  any(op == 'COPY' and i[0][:2] == ['ram', STARTUP_IAT] for op, _, i in call[3]) and
                  any(op == 'INT_ADD' and i == [['register', EBP, 4], ['const', 0xffffff98, 4]]
                      for op, _, i in window[1][3]))
    print('GetStartupInfoA: one argument, EBP-0x68:', 'OK' if startup_ok else 'FAIL')
    return 1 if failed or not order_ok or not startup_ok else 0


# Ordered so that single-service functions constrain the multi-service ones.
DEFAULT = [0x77fc00, 0x7808b0, 0x77d3b0, 0x77fc40, 0x45de30, 0x74f810, 0x7b3730, 0x695766]

if __name__ == '__main__':
    sys.exit(main())
