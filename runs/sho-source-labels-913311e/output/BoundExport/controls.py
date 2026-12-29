"""All bytes, VAs and names below are invented (no private inputs are read)."""
from pathlib import Path
import struct
import sys

# -I intentionally removes the current directory; admit only the trusted sibling.
sys.path.insert(0, str(Path(__file__).resolve().parent))
from check_exports import Image, Layout, Section, render, witness_layout


B, T, R, D = 0x10000, 0x12000, 0x18000, 0x1d000
A, Q = T + 0x300, T + 0x400
INIT = {'method': (0x11, T + 0x611), 'provider': (0x13, T + 0x633), 'type': (0x17, T + 0x655)}
METHOD, PROVIDER, TYPE = T + 0x700, T + 0x750, T + 0x780
L = Layout(R, R + 6*4, {METHOD: 'method', PROVIDER: 'provider', TYPE: 'type'}, D + 0x1000,
           T + 0x810, T + 0x840, T + 0x850, (A, Q))


def word(n):
    return struct.pack('<I', n)


def push(n):
    return b'\x68' + word(n)


def call(addr, dest):
    return b'\xe8' + word((dest-addr-5) & 0xffffffff)


class Example:
    def __init__(self):
        self.raw = bytearray(0xe800)
        self.image = Image(self.raw, B, [Section('.text', T, 0x1000, 0x1000, T-B),
                                        Section('.rdata', R, 0x1800, 0x1800, R-B),
                                        Section('.data', D, 0x2000, 0x1800, D-B)])
        self.strings = {}
        self.tail = R + 0x300
        self.types = {}
        self.exports = []
        self.v = {}
        self.put(T+0x800, push(L.crt_end) + push(L.crt_start))
        for i, (fn, role) in enumerate(L.registrars.items()):
            off, impl = INIT[role]
            desc = R + 0xc0 + i*8
            self.put(fn+off, b'\xc7\x06' + word(desc))
            self.put(desc+4, word(impl))

        # Two different names expose exactly the same unaligned method target.
        self.reg(0, 'turn', T+0xb13, METHOD)
        self.reg(1, 'spin', T+0xb13, METHOD)
        self.reg(2, 'contents', T+0xbe0, PROVIDER)
        self.type_at(D+0x100, 'HiddenWheel', T+0xc10)
        self.reg(3, 'Wheel', D+0x100, TYPE)
        self.type_at(D+0x200, 'Spindle', T+0xc20)
        self.reg(4, 'Spindle', D+0x200, TYPE, indirect=True)
        self.type_at(D+0x300, 'Handle', 0)
        self.put(A, push(self.text('Loom')) + call(A+5, L.module_literal_helper)
                 + push(D+0x300) + push(self.text('Handle')) + b'\x50' + call(A+21, L.direct_attribute))
        self.row('Loom', 'Handle', 'type', D+0x300, A, L.direct_attribute, 0, 'direct_setattr')
        self.qualified()

    def put(self, address, data):
        start = address - B
        assert 0 <= start <= len(self.raw)-len(data)
        self.raw[start:start+len(data)] = data

    def text(self, name):
        if name not in self.strings:
            self.strings[name] = self.tail
            data = name.encode('ascii') + b'\0'
            self.put(self.tail, data)
            self.tail += len(data)
        return self.strings[name]

    def type_at(self, addr, spelling, new):
        name = self.text(spelling)
        for off, val in ((4, L.type_marker), (12, name), (0x9c, new)):
            self.put(addr+off, word(val))
        self.types[addr] = dict(type=spelling, name_va=hex(name), tp_new=hex(new) if new else '')

    def row(self, scope, name, role, tgt, reg, registrar, slot, source):
        typ = self.types.get(tgt, {})
        self.exports.append((len(self.exports)+2, dict(module=scope, member=name, kind=role, target_va=hex(tgt),
                            registration_va=hex(reg), registrar_va=hex(registrar), crt_slot_va=hex(slot) if slot else '',
                            name_source=source, tp_new=typ.get('tp_new', ''),
                            tp_name=typ.get('type', 'NotATypeWitness' if role == 'provider' else ''))))

    def reg(self, i, name, tgt, registrar, indirect=False):
        addr = T + 0x100 + i*32
        slot = L.crt_start+i*4
        self.put(slot, word(addr))
        prefix = b'\xa1' + word(tgt+12) + push(tgt) + b'\x50' if indirect else push(tgt) + push(self.text(name))
        prefix += push(self.text('Loom')) + b'\xb9' + word(D+0x1c00+i*16)  # deliberately zero-fill
        self.put(addr, prefix + call(addr+len(prefix), registrar))
        self.row('Loom', name, L.registrars[registrar], tgt, addr, registrar, slot,
                 'tp_name' if indirect else 'literal')

    def qualified(self):
        c = bytearray(push(self.text('Grid')) + call(Q+5, L.module_literal_helper) + b'\x8b\x3d' + word(R+0x80))
        self.put(R+0x80, word(self.text('strrchr')-2-B))
        for i, name in enumerate(('Axis', 'Edge', 'Vertex')):
            last = i == 2
            typ = D + 0x400 + i*0x100
            qname = self.text('Grid.'+name)
            self.type_at(typ, 'Grid.'+name, T+0xd10+i*0x10)
            c += b'\x83\x05' + word(typ) + b'\x01\x6a\x2e' + push(qname)
            c += (b'\x8b\xf0' if not i else b'') + b'\xff\xd7\x83\xc4' + (b'\x0c' if not i else b'\x14')
            c += b'\x85\xc0\x74' + (b'\x15' if last else b'\x05') + b'\x83\xc0\x01'
            if last:
                c += push(typ) + b'\x50\x56'
                c += call(Q+len(c), L.direct_object) + b'\x83\xc4\x0c\x5f\x5e\xc3'
            else:
                c += b'\xeb\x05'
            self.v[name+'_fallback_name'] = Q+len(c)+1
            c += b'\xb8' + word(qname)
            self.v[name+'_fallback_target'] = Q+len(c)+1
            c += push(typ) + b'\x50\x56'
            self.v[name+'_setter_edge'] = Q+len(c)
            c += call(Q+len(c), L.direct_object)
            if last:
                c += b'\x83\xc4\x0c\x5f\x5e\xc3'
            self.row('Grid', name, 'type', typ, Q, L.direct_object, 0, 'direct_setattr')
        self.put(Q, c)

    def run(self):
        witness_layout(self.image, L, T+0x800, INIT)
        return render(self.image, L, self.exports, self.types)

    def field(self, member, key, new):
        next(r for _, r in self.exports if r['member'] == member)[key] = new


def main():
    records = Example().run().splitlines()
    assert records[0] == b'source\tline\tscope\tname\trole\ttarget\twitness'
    expected = '''exports 2 Loom turn method 0x12b13 0x12100
exports 3 Loom spin method 0x12b13 0x12120
exports 4 Loom contents provider 0x12be0 0x12140
exports 5 Loom Wheel tp_new 0x12c10 0x12160
exports 5 Loom Wheel type 0x1d100 0x12160
exports 6 Loom Spindle tp_new 0x12c20 0x12180
exports 6 Loom Spindle type 0x1d200 0x12180
exports 7 Loom Handle type 0x1d300 0x12300
exports 8 Grid Axis tp_new 0x12d10 0x12400
exports 8 Grid Axis type 0x1d400 0x12400
exports 9 Grid Edge tp_new 0x12d20 0x12400
exports 9 Grid Edge type 0x1d500 0x12400
exports 10 Grid Vertex tp_new 0x12d30 0x12400
exports 10 Grid Vertex type 0x1d600 0x12400'''
    assert records[1:] == expected.encode('ascii').replace(b' ', b'\t').splitlines()

    cases = [
        ('CRT bounds swapped', 'bounds literals', lambda f: f.put(T+0x801, word(L.crt_start))),
        ('provider descriptor points at method init', 'provider init descriptor',
         lambda f: f.put(R+0xcc, word(INIT['method'][1]))),
        ('CRT at adjacent cell', 'no exact PE', lambda f: f.field('turn', 'crt_slot_va', hex(R+4))),
        ('duplicate CRT root', 'non-unique regular', lambda f: f.put(R+20, word(T+0x100))),
        ('non-CRT root claimed as CRT', 'unexpectedly in CRT', lambda f: f.put(R+20, word(A))),
        ('changed method target', 'no exact PE', lambda f: f.put(T+0x101, word(T+0xb14))),
        ('type anchor used as constructor target', 'tp_new does not match',
         lambda f: f.field('Wheel', 'tp_new', hex(D+0x100))),
        ('renamed alias', 'no exact PE', lambda f: f.field('Wheel', 'member', 'HiddenWheel')),
        ('alias silently removed', 'missing from TSV', lambda f: f.exports.pop(1)),
        ('all records at one direct anchor removed', 'missing from TSV', lambda f: f.exports.pop(5)),
        ('literal type relabeled tp_name', 'no exact PE', lambda f: f.field('Wheel', 'name_source', 'tp_name')),
        ('off-by-four indirect cell', 'wrong tp_name cell', lambda f: f.put(T+0x181, word(D+0x200+16))),
        ('false type marker', 'type marker at', lambda f: f.put(D+0x104, word(L.type_marker+4))),
        ('tp_new PE/W1 mismatch', 'W1 type record', lambda f: f.put(D+0x19c, word(T+0xc11))),
        ('provider reclassified method', 'no exact PE', lambda f: f.field('contents', 'kind', 'method')),
        ('provider-derived constructor invented', 'tp_new does not match', lambda f: f.field('contents', 'tp_new', hex(T+0xc10))),
        ('constructor inferred for null cell', 'tp_new does not match', lambda f: f.field('Handle', 'tp_new', hex(T+0xc10))),
        ('type table key points into other spelling', 'W1 type record', lambda f: f.types[D+0x300].update(name_va=hex(f.text('Loom')))),
        ('direct target corrupted', 'no exact PE', lambda f: f.put(A+11, word(D+0x100))),
        ('direct module changed', 'no exact PE', lambda f: f.put(A+1, word(f.text('Grid')))),
        ('qualified spelling with same suffix, wrong module', 'inconsistent module', lambda f: f.put(f.text('Grid.Axis'), b'Fake.Axis\0')),
        ('qualified helper not strrchr', 'qualified-name helper', lambda f: f.put(R+0x80, word(f.text('Loom')-2-B))),
        ('qualifier unrelated to type', 'qualified type name pointer', lambda f: f.put(D+0x40c, word(f.text('Grid.Edge')))),
        ('interior of fallback spelling', 'qualified fallback spelling mismatch',
         lambda f: f.put(f.v['Edge_fallback_name'], word(f.text('Grid.Edge')+5))),
        ('secondary final arm wrong target', 'qualified setter target', lambda f: f.put(f.v['Vertex_fallback_target'], word(D+0x500))),
        ('secondary final arm wrong setter', 'signature mismatch', lambda f: f.put(f.v['Vertex_setter_edge'], call(f.v['Vertex_setter_edge'], L.direct_attribute))),
        ('virtual-only target used as type record', 'outside .data', lambda f: f.put(T+0x161, word(D+0x1c00))),
    ]
    for name, expected_error, change in cases:
        f = Example()
        change(f)
        try:
            f.run()
        except ValueError as e:
            if expected_error not in str(e):
                raise AssertionError(f'{name}: unexpected rejection: {e}') from e
        else:
            raise AssertionError(f'{name}: false acceptance')
    print(f'PASS exact synthetic labels and {len(cases)} independent single-defect refusals; no private inputs')


if __name__ == '__main__':
    main()
