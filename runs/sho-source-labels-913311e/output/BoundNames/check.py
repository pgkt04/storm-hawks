"""Static export registration witnesses. No execution, disassembly or private imports."""
import argparse
import collections
import csv
import hashlib
import struct
from pathlib import Path

W1 = Path('runs/sho-wave1-913311e/output')
PE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
PINS = {
    Path('runs/sho-script-owners-913311e/export/functions.tsv'): '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    PE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    W1/'BindingIndex/bindings_ext.tsv': 'bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8',
    W1/'EngineTypes/types.tsv': 'ec31ff9a3e5826559cb15f911febc3fa3ea1aca65e0642a1a12296e55d350cc7',
}
BASE = 0x400000
TEXT = 0x401000
CONST = 0x8a4000
DATA = 0xa0d000
END = 0xa54000
ROLES = {0x65a6a0: 'method', 0x65a6f0: 'provider', 0x65a720: 'type'}
HEADER = b'source\tline\tscope\tname\trole\ttarget\twitness\n'


def check(ok, message):
    if not ok:
        raise ValueError(message)


def pin(root, path):
    buf = (root/path).read_bytes()
    check(hashlib.sha256(buf).hexdigest() == PINS[path], f'wrong pin: {path}')
    return buf


def table(buf):
    lines = buf.decode('ascii').splitlines()
    reader = csv.DictReader(lines, delimiter='\t', quoting=csv.QUOTE_NONE)
    for n, row in enumerate(reader, 2):
        check(reader.line_num == n and None not in row and None not in row.values(), f'table line {n}')
        yield n, row


def u32(p, a):
    check(TEXT <= a <= END-4, f'non-raw dword {a:#x}')
    return struct.unpack_from('<I', p, a-BASE)[0]


def match(p, a, b):
    check(TEXT <= a <= END-len(b) and p.startswith(b, a-BASE), f'literal {a:#x}')


def word(x):
    return struct.pack('<I', x)


def name(p, a):
    check(CONST <= a < DATA, f'non-constant string {a:#x}')
    i = a-BASE
    j = p.find(b'\0', i, DATA-BASE)
    check(j > i, f'missing name {a:#x}')
    text = p[i:j].decode('ascii')
    check(text.isprintable() and not set('/\\:').intersection(text), f'unsafe name {a:#x}')
    return text


def rel(p, a):
    match(p, a, b'\xe8')
    return (a+5+u32(p, a+1)) & 0xffffffff


def layout(p):
    h = struct.unpack_from('<I', p, 60)[0]
    check(p[h:h+6] == b'PE\0\0L\x01' and p[h+24:h+26] == b'\x0b\x01'
          and p[h+52:h+56] == word(BASE), 'PE32 base')
    sec = h+24+struct.unpack_from('<H', p, h+20)[0]
    for n, (kind, start, stop) in enumerate(((b'.text', TEXT, CONST), (b'.rdata', CONST, DATA), (b'.data', DATA, END))):
        key, size, rva, raw, off = struct.unpack_from('<8sIIII', p, sec+40*n)
        check(key.rstrip(b'\0') == kind and rva == off == start-BASE and raw == stop-start
              and off+raw <= len(p), f'raw map {kind}')
        if kind == b'.data':
            return start+size


def registrar_links(p):
    # Registrar constants -> vtable init cells. Different consumers, even for identical spellings.
    for reg, off, vt, init in ((0x65a6a0, 49, 0x8cabd8, 0x6564c0),
                               (0x65a6f0, 25, 0x8cabe0, 0x657380),
                               (0x65a720, 25, 0x8cabe8, 0x6573e0)):
        match(p, reg+off, b'\xc7\x06'+word(vt))
        match(p, vt, word(0x65a750)+word(init))
    match(p, 0x65a6d7, bytes.fromhex('89 4e 08 c7 46 0c 01 00 00 00'))
    match(p, 0x6564c0, bytes.fromhex('68 f5 03 00 00 6a 00 8d 41 04 8b 49 24 6a 00 50 51'))
    check(rel(p, 0x6564d1) == 0x6e9610, 'method initializer')
    match(p, 0x657380, bytes.fromhex('56 8b f1 8b 46 0c 57 ff d0'))
    match(p, 0x6573ed, bytes.fromhex('8b 4e 0c 51 8b f8'))
    check(rel(p, 0x6573f3) == 0x6da5c0, 'type initializer')


Origin = collections.namedtuple('Origin', 'module member kind target registration registrar slot source')


def stub(p, slot, v, delta, reg, data_end):
    check(u32(p, slot) == v and rel(p, v+delta) == reg, 'root or call')
    if delta == 20:
        match(p, v, b'\x68')
        match(p, v+5, b'\x68')
        target = u32(p, v+1)
        spelling = u32(p, v+6)
        source = 'literal'
    else:
        check(delta == 21 and ROLES[reg] == 'type', 'indirect non-type')
        match(p, v, b'\xa1')
        match(p, v+5, b'\x68')
        match(p, v+10, b'\x50')
        target = u32(p, v+6)
        check(u32(p, v+1) == target+12, 'indirect name cell')
        spelling = u32(p, target+12)
        source = 'tp_name'
    match(p, v+delta-10, b'\x68')
    match(p, v+delta-5, b'\xb9')
    check(END <= u32(p, v+delta-4) < data_end, 'registration object')
    return Origin(name(p, u32(p, v+delta-9)), name(p, spelling), ROLES[reg], target, v, reg, slot, source)


def crt(p, data_end):
    lo, hi = 0x8a4a48, 0x8a68d0
    match(p, 0x694d97, b'\x68'+word(hi)+b'\x68'+word(lo))
    check(not u32(p, lo) and not u32(p, hi), 'CRT bounds')
    for slot in range(lo+4, hi, 4):
        v = u32(p, slot)
        if not v:
            continue
        check(TEXT <= v <= CONST-26, 'CRT pointer')
        for delta in (20, 21):
            if p[v+delta-BASE] == 0xe8:
                reg = rel(p, v+delta)
                if reg in ROLES:
                    yield stub(p, slot, v, delta, reg, data_end)


def direct(p):
    entity, vectors = 0x44cc8f, 0x662d22
    for v in (entity, vectors):
        match(p, v, b'\x68')
        check(rel(p, v+5) == 0x6f63a0, 'direct module reference')
    match(p, entity+10, b'\x68')
    match(p, entity+15, b'\x68')
    match(p, entity+20, b'\x50')
    check(rel(p, entity+21) == 0x6df800, 'direct entity set')
    yield Origin(name(p, u32(p, entity+1)), name(p, u32(p, entity+16)), 'type',
                 u32(p, entity+11), entity, 0x6df800, None, 'direct_setattr')
    module = name(p, u32(p, vectors+1))
    match(p, vectors+10, b'\x8b\x3d'+word(0x8a4608))
    check(name(p, BASE+u32(p, 0x8a4608)+2) == 'strrchr', 'suffix helper')
    for i, a in enumerate((0x662d32, 0x662d61, 0x662d8e)):
        target, sp = u32(p, a+2), u32(p, a+10)
        match(p, a, b'\x83\x05'+word(target)+b'\x01\x6a.\x68'+word(sp))
        check(u32(p, target+12) == sp, 'qualified type name cell')
        prefix, dot, member = name(p, sp).rpartition('.')
        check(prefix == module and dot and member, 'qualified member')
        middle = bytes.fromhex('8b f0 ff d7 83 c4 0c' if i == 0 else 'ff d7 83 c4 14')
        middle += bytes.fromhex('85 c0 74 15 83 c0 01' if i == 2 else '85 c0 74 05 83 c0 01 eb 05 b8')
        if i != 2:
            middle += word(sp)
        match(p, a+14, middle)
        tail = b'\x68'+word(target)+b'\x50\x56'
        sites = [a+14+len(middle)]
        if i == 2:
            match(p, 0x662dba, b'\xb8'+word(sp))
            sites.append(0x662dbf)
        for site in sites:
            match(p, site, tail)
            check(rel(p, site+7) == 0x6e9fa0, 'direct vector set')
        yield Origin(module, member, 'type', target, vectors, 0x6e9fa0, None, 'direct_setattr')


def type_link(p, types, o, row):
    v = o.target
    check(DATA <= v <= END-160 and v in types, 'type record')
    match(p, v, word(1)+word(0xa15380)+word(0))
    t = types[v]
    sp, base, new = u32(p, v+12), u32(p, v+128), u32(p, v+156)
    check(name(p, sp) == t['type'] == row['tp_name'] and sp == int(t['name_va'], 16), 'internal name')
    check(base == int(t['base_va'] or '0', 16) and (name(p, u32(p, base+12)) if base else '') == row['base'], 'base type')
    check(new == int(t['tp_new'] or '0', 16) and row['tp_new'] == (hex(new) if new else ''), 'tp_new mismatch')
    check(not new or TEXT <= new < CONST, 'tp_new section')
    return new


def render(rows):
    out = bytearray(HEADER)
    for line, o, new in rows:
        entries = [(o.kind, o.target)]
        if new:
            check(o.kind == 'type', 'constructor not on type')
            entries.append(('tp_new', new))
        for role, addr in sorted(entries):
            out.extend(f'exports\t{line}\t{o.module}\t{o.member}\t{role}\t{addr:#x}\t{o.registration:#x}\n'.encode('ascii'))
    return bytes(out)


def derive(root):
    p = pin(root, PE)
    data_end = layout(p)
    registrar_links(p)
    types = {}
    for _, t in table(pin(root, W1/'EngineTypes/types.tsv')):
        key = int(t['type_va'], 16)
        check(key not in types, 'duplicate type VA')
        types[key] = t
    evidence = list(crt(p, data_end)) + list(direct(p))
    remaining = set(evidence)
    check(len(remaining) == len(evidence) == 242, 'origin inventory')
    rows = []
    for n, r in table(pin(root, W1/'BindingIndex/bindings_ext.tsv')):
        o = Origin(r['module'], r['member'], r['kind'], int(r['target_va'], 16), int(r['registration_va'], 16),
                   int(r['registrar_va'], 16), int(r['crt_slot_va'], 16) if r['crt_slot_va'] else None, r['name_source'])
        check(o in remaining, f'unmatched export line {n}: {o}')
        remaining.remove(o)
        if o.kind == 'type':
            new = type_link(p, types, o, r)
        else:
            check(TEXT <= o.target < CONST and not r['tp_new'], f'code line {n}')
            new = 0
        rows.append((n, o, new))
    check(not remaining, 'missing exports')
    return render(rows)


def verify(expected, actual):
    check(actual == expected, 'labels differ')


def owners(root, records):
    source = Path('runs/sho-script-owners-913311e/export/functions.tsv')
    entries = {int(r['entry_va'], 16): r['thunk'] for _, r in table(pin(root, source))}
    totals = collections.defaultdict(set)
    aliases = collections.defaultdict(list)
    for _, line, module, member, role, target, _ in records:
        v = int(target, 16)
        label = f'{line.decode()}:{module.decode()}.{member.decode()}'
        if role == b'type':
            check(v not in entries, 'data/entry collision')
            continue
        state = {'0': 'entry', '1': 'thunk', None: 'not-entry'}[entries.get(v)]
        totals[role.decode(), state].add(v)
        aliases[v].append(label)
        if state != 'entry':
            print(state, hex(v), label)
    for k, vs in sorted(totals.items()):
        print(*k, len(vs), 'distinct')
    for v, labels in aliases.items():
        if len(labels) > 1:
            print('shared', hex(v), *labels)


def self_test():
    # Invented static fields; no private data, decoding, execution or guest state.
    p = bytearray(END-BASE)
    slot, v = CONST+48, TEXT+32
    raw, module, internal = CONST+256, CONST+384, CONST+512
    target, ctor = DATA+512, TEXT+512
    reg, obj = next(k for k, role in ROLES.items() if role == 'type'), END+16

    def put(a, s):
        p[a-BASE:a-BASE+len(s)] = s

    put(module, b'Example\0')
    put(raw, b'Public\0')
    put(internal, b'Inside\0')
    put(slot, word(v))
    put(target, word(1)+word(0xa15380)+word(0)+word(internal))
    put(target+156, word(ctor))
    put(v, b'\xa1'+word(target+12)+b'\x68'+word(target)+b'\x50\x68'+word(module)
        +b'\xb9'+word(obj)+b'\xe8'+word(reg-v-26))
    load = lambda: stub(p, slot, v, 21, reg, END+32)
    typ = load()
    check(typ == Origin('Example', 'Inside', 'type', target, v, reg, slot, 'tp_name'), 'synthetic indirect')
    types = {target: dict(type='Inside', name_va=hex(internal), base_va='', tp_new=hex(ctor))}
    row = dict(tp_name='Inside', base='', tp_new=hex(ctor))
    link = lambda: type_link(p, types, typ, row)
    check(link() == ctor, 'synthetic type')
    failures = 0

    def reject(fn):
        nonlocal failures
        try:
            fn()
        except ValueError:
            failures += 1
        else:
            raise AssertionError('accepted corruption')

    def damage(fn, a):
        p[a-BASE] ^= 1
        reject(fn)
        p[a-BASE] ^= 1

    for a in (slot, v, v+1, v+5, v+6, v+10, v+11, v+16, v+20, v+21, v+22):
        damage(load, a)
    for a in (target+4, target+12, target+156, internal):
        damage(link, a)
    reject(lambda: type_link(p, types, typ, dict(row, tp_new='')))
    reject(lambda: type_link(p, types, typ, dict(row, tp_name='Public')))
    put(v, b'\x68'+word(target)+b'\x68'+word(raw)+b'\x68'+word(module)
        +b'\xb9'+word(obj)+b'\xe8'+word(reg-v-25))
    public = stub(p, slot, v, 20, reg, END+32)
    check(public.member == 'Public' and public.target == target, 'public alias')
    put(raw, b'a/b\0')
    reject(lambda: stub(p, slot, v, 20, reg, END+32))
    put(target+156, word(0))
    types[target]['tp_new'] = ''
    reject(link)
    row['tp_new'] = ''
    check(not link(), 'null constructor')
    one = public._replace(kind='method', target=ctor)
    two = one._replace(member='Other', registration=v+64)
    provider = one._replace(kind='provider', member='Value', registration=v+128)
    reject(lambda: render([(2, provider, ctor)]))
    sample = render([(2, one, 0), (3, two, 0), (4, provider, 0), (5, typ, ctor)])
    h, a, b, c, d, e = sample.splitlines(keepends=True)
    check(b'\ttp_new\t' in d and b'\ttype\t' in e and a != b, 'role order and aliases')
    verify(sample, sample)
    for wrong in (h+a+c+d+e, h+b+a+c+d+e, h+a+b+c+e+d, sample+b, sample[:-1],
                  sample.replace(b'\n', b'\r\n'), sample.replace(b'provider', b'method'),
                  sample.replace(b'\t2\t', b'\t02\t'), sample.replace(b'Public', b'Inside'),
                  sample.replace(hex(ctor).encode(), hex(ctor+1).encode())):
        reject(lambda: verify(sample, wrong))
    print(f'{failures} synthetic negatives rejected')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, required=True)
    parser.add_argument('--emit', type=Path)
    parser.add_argument('--verify', type=Path)
    parser.add_argument('--owners', action='store_true', help='also report W22 exact-entry coverage')
    parser.add_argument('--self-test', action='store_true', help='also check invented fixtures')
    args = parser.parse_args()
    if args.self_test:
        self_test()
    data = derive(args.root)
    records = [line.split(b'\t') for line in data.splitlines()[1:]]
    if args.owners:
        owners(args.root, records)
    if args.verify:
        verify(data, args.verify.read_bytes())
    if args.emit:
        with args.emit.open('xb') as f:
            f.write(data)
    print(len(records), 'labels;', len({r[5] for r in records}), 'targets;', hashlib.sha256(data).hexdigest())
    print(collections.Counter(r[4].decode() for r in records))


if __name__ == '__main__':
    main()
