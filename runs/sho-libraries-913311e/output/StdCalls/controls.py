"""Inert controls for the evidence reader. Neither x86 nor lifted code is run."""
import csv
import gzip
import json
import re
import sys
from collections import deque
from copy import deepcopy
from dataclasses import replace
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from proof_calls import (BY_REASON, FUNCTIONS, IMAGE, LISTING, STARTUP, PINS, CTOR_REASON,
                         indexed, reference_window, select)
from std_calls import (BASE, ECX, ESP, FOUR, RAM, Refuse, View, bindings, c, gen,
                       literal_size, require, stack_ops, tmp, transfer)


def synthetic(pe, slots, literal, *, frame=32, first=8, second=4, pop=32,
              ctor='ctor_z', ending='dtor', opcode=b'\xff\x15', raw_ret=b'\xc3', thunk=False):
    """Standalone *data* fixture: not a PE, not extracted or relocated code."""
    start = gen.integer.TEXT[0]
    image = bytearray(start - BASE)
    rows = []
    def add(raw, name, ops):
        rows.append([BASE+len(image), len(raw), name, ops])
        image.extend(raw)
    def lea(displacement):
        t = tmp(30208)
        add(bytes((0x8d, 0x4c, 0x24, displacement)), 'LEA',
            [['INT_ADD', t, [c(displacement), ESP]], ['COPY', ECX, [t]]])
    def call(name, code):
        slot, = (k for k, v in slots.items() if v == name)
        a = tmp(388864)
        add(code + slot.to_bytes(4, 'little'), 'CALL',
            [['COPY', a, [['ram', slot, 4]]], ['INT_SUB', ESP, [ESP, FOUR]],
             ['STORE', None, [RAM, ESP, c(BASE+len(image)+6)]], ['CALLIND', None, [a]]])
    add(bytes((0x83, 0xec, frame)), 'SUB', stack_ops('SUB', frame))
    add(b'\x68' + literal.to_bytes(4, 'little'), 'PUSH',
        [['COPY', tmp(544512), [c(literal)]], ['INT_SUB', ESP, [ESP, FOUR]], ['STORE', None, [RAM, ESP, tmp(544512)]]])
    lea(first)
    call(ctor, opcode)
    lea(second)
    call(ending, b'\xff\x15')
    add(bytes((0x83, 0xc4, pop)), 'ADD', stack_ops('ADD', pop))
    add(b'\xb8\0\0\0\0', 'MOV', [['COPY', ['register', 0, 4], [c(0)]]])
    ip = ['register', 644, 4]
    add(raw_ret, 'RET', [['LOAD', ip, [RAM, ESP]], ['INT_ADD', ESP, [ESP, FOUR]], ['RETURN', None, [ip]]])
    end = BASE+len(image)
    layout = gen.Layout([dict(entry_va=hex(start), inclusive_ranges=f'{start:x}-{end-1:x}',
                              body_byte_count=end-start, thunk=str(int(thunk)))])
    return View(pe, bytes(image), layout, slots, set()), rows


def controls():
    for file, expected in PINS.items():
        require(gen.hash_file(file) == expected, 'input drift')
    pe = gen.Image(IMAGE.read_bytes())
    records = pe.imports() + pe.delay_imports()
    slots = bindings(pe, records)
    with FUNCTIONS.open(encoding='ascii') as f:
        layout = gen.Layout(csv.DictReader(f, delimiter='\t'))
    selected, targets, _ = select(set(), set())
    actual = View(pe, pe.data, layout, slots, targets)
    win, = (item for item in json.loads(STARTUP.read_bytes())['native_review'] if item['name'] == 'winmain')
    wanted = {int(s['va'], 16) for s in win['first_stops'] if s['reason'] == CTOR_REASON}
    near = {int(r, 16)-5 for s in win['first_stops'] if s['reason'] == CTOR_REASON for r in s['pending_resumes']}
    prior, literals, failures = deque(maxlen=4), [], []
    def deny(label, fn, *args):
        try:
            fn(*args)
        except Refuse:
            failures.append(label)
        else:
            raise AssertionError('accepted mutation: ' + label)
    with gzip.open(LISTING, 'rb') as f:
        for line in f:
            pc = int(line[1:line.index(b',')])
            if pc in wanted:
                old = [json.loads(x) for x in prior]
                rows = (old if old[-1][2] == 'PUSH' else old[-2:]) + [json.loads(line)]
                setup = actual.setup(rows)
                literals.append((setup['length'], int(setup['literal'], 16)))
                for i, row in enumerate(rows):
                    altered = deepcopy(rows)
                    altered[i][3].append(['COPY', ECX, [ESP]])
                    deny(f'{pc:x}:extra-effect-{i}', actual.setup, altered)
                deny(f'{pc:x}:branch-to-call', replace(actual, targets={pc}).setup, rows)
                if len(rows) == 5:
                    for i, event in enumerate(('extent', 'this', 'spill')):
                        altered = deepcopy(rows)
                        altered[i][3][0][2][0] = c(0)
                        deny(f'{pc:x}:{event}', actual.setup, altered)
            if pc in near:
                row = json.loads(line)
                owner = layout.owner(pc)
                transfer(*row, owner, pe.data)
                row[3][-1][2][0][1] += 1
                deny(f'{pc:x}:near-target', transfer, *row, owner, pe.data)
                near.remove(pc)
            if pc > max(wanted):
                break
            prior.append(line)
    require(not near and len(literals) == len(wanted) == 3 and sorted(n for n, _ in literals) == [0, 0, 4],
            'WinMain examples')
    witnessed = set()
    for site, row, previous, following in indexed(selected):
        key = BY_REASON.get(site.reason)
        if key in witnessed or key not in ('eq_ref', 'plus_z'):
            continue
        group = reference_window(key, row, previous, following)
        try:
            actual.reference_use(group)
        except Refuse:
            continue
        witnessed.add(key)
        for label, index in (('wrong-eax', 2), ('overwritten-arg', -3), ('changed-cleanup', -1)):
            different = deepcopy(group)
            different[index][3][0][2][0] = c(0)
            deny(key + ':' + label, actual.reference_use, different)
        deny(key + ':cross-abi', actual.closed, group)
        if len(witnessed) == 2:
            break
    require(witnessed == {'eq_ref', 'plus_z'}, 'no direct ctor reference witness')
    slot, = (s for s, k in slots.items() if k == 'ctor_z')
    item, = (r for r in records if r['iat_rva'] + BASE == slot)
    rest = [r for r in records if r is not item]
    for field, value in (('module', 'MSVCP90.dll'), ('kind', 'ordinal'), ('table', 'delay'), ('bound', True),
                         ('symbol', item['symbol'].replace('PBD@Z', 'PBDI@Z')), ('iat_rva', item['iat_rva']+1)):
        deny('slot-' + field, bindings, pe, rest + [dict(item, **{field: value})])
    deny('duplicate-name', bindings, pe, records + [item])
    deny('shared-slot', bindings, pe, records + [dict(item, symbol='different')])
    for section in ('.text', '.data'):
        rva, = (s['rva'] for s in pe.sections if s['name'] == section)
        deny('literal-' + section, literal_size, pe, BASE+rva)
    deny('zeroed-iat', literal_size, pe, slot)
    ro, = (s for s in pe.sections if s['name'] == '.rdata')
    start = pe.offset(sum(pe.dirs[12]))
    long = re.compile(b'[^\0]{256}').search(pe.data, start, ro['raw'] + ro['virtual_size'])
    require(long is not None, 'no unterminated control')
    deny('scan-limit', literal_size, pe, BASE + ro['rva'] + long.start() - ro['raw'])
    fixture = (pe, slots, max(literals)[1])
    view, rows = synthetic(*fixture)
    require(view.closed(rows)['length'] == 4, 'closed positive')
    for label, kwargs in {
            'ctor-thunk': dict(thunk=True), 'wrong-cleanup': dict(pop=36), 'overrun': dict(frame=28, pop=28),
            'argument-alias': dict(first=0), 'misaligned': dict(first=6), 'other-object': dict(second=8),
            'absolute-jump': dict(opcode=b'\xff\x25'), 'ret-immediate': dict(raw_ret=b'\xc2\x04\x00'),
            'copy-overload': dict(ctor='ctor_copy'), 'default-overload': dict(ctor='ctor_empty'),
            'reference-return': dict(ending='plus_eq_z'), 'pointer-return': dict(ending='c_str'),
            'cdecl': dict(ending='_putenv'), 'hidden-sret': dict(ending='plus_z'), 'double-construct': dict(ending='ctor_z')
    }.items():
        other, sample = synthetic(*fixture, **kwargs)
        deny(label, other.closed, sample)
    deny('extra-basic-block', replace(view, targets={rows[5][0]}).closed, rows)
    deny('target-inside-instruction', replace(view, targets={rows[2][0]+1}).closed, rows)
    deny('no-destruction', view.closed, rows[:4]+rows[6:])
    for label, pos, op, field, value in (
            ('extra-source', 1, 0, 2, [c(0)]), ('wrong-this-register', 2, 1, 1, ['register', 8, 4]),
            ('call-slot', 3, 0, 2, [['ram', slot+4, 4]]), ('call-semantics', 3, 3, 0, 'BRANCHIND'),
            ('esp-word', 3, 1, 2, [ESP, c(8)]), ('wrong-resume', 3, 2, 2, [RAM, ESP, c(rows[4][0]+1)]),
            ('target-temp', 3, 3, 2, [tmp(388868)]), ('cleanup-flags', 6, 0, 0, 'INT_LESS'),
            ('eax-escape', 7, 0, 2, [ECX]), ('stack-pop', 8, 1, 2, [ESP, c(8)])):
        altered = deepcopy(rows)
        altered[pos][3][op][field] = value
        deny(label, view.closed, altered)
    return {'positive_winmain_prefixes': len(literals), 'synthetic_closed': 1,
            'mutations_refused': len(failures), 'controls': failures}


if __name__ == '__main__':
    print(json.dumps(controls(), indent=2))
