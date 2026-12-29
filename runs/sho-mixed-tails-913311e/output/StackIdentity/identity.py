"""Closed static W42/W45 host object + linked-record comparison. No code loading."""
import argparse
import csv
import hashlib
import json
import re
from collections import Counter
from dataclasses import dataclass
from pathlib import Path
from struct import iter_unpack, unpack_from


# Catalog, linker map, linked image, two archived band objects, in that order.
PINS = {
    'sho-gap-methods-913311e': (
        '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7',
        '03cc2734a94e5f4a658573c395ca46db2d8e199ef023feef78fbe3749744c795',
        'd27ed7b6721fbf033d7e2782738fffc73a81fa9d800d83a55496e2cb82ef4f6a',
        '3b77b78ae824d951991e5810a0e6c571635b37d9502bdb4517aa30635f6acc67',
        '975e549b4ae9a87373891860d68e0247d03acda4c8b60a86389534794ae926d5'),
    'sho-machine-fields-913311e': (
        'ce5f5b0ce3ccc0e6afb40fa2515c1b25dec194f6c65b27e3144f2a42da5dcc01',
        '4f7312d313b9f5d8de111b9a6934fb8bf9045e9217dc04910496c8c647d1b7bf',
        '286c46db095f73952211fa89764fe3ab97acb15a690dda895e32b50bc0ef15f9',
        '2db8e3bbc8587c1828620ed73de3de38f246c9c8a4aaa9af344955a94d038c8a',
        '7b89330dbd3e10944710416bca6cc7b06231c1e1c37f1a989b5db7c75c0d5a38')}
MEMBERS = {
    'fn_005e9760': ((136, 64), (120, 56)),
    'orphan_007fa550': ((536, 56), (504, 64))}
# Approved changes, not a source of addresses for labels, calls or vectors.
CHANGES = {
    0x5e9760: 'op_MOV_befc6a1cce19c2f5(m,0x5e9760);',
    0x5e9769: 'op_MOV_e39e715636a997a1(m,0x5e9769);',
    0x5e9770: 'op_MOV_63d1d4bb1f42ebaf(m,0x5e9770);',
    0x7fa999: 'op_MOVAPS_b17f6cbbe47b290b(m,0x7fa999,0x0u);',
    0x7fa99c: 'op_MOVAPS_3b57723b8ba774c7(m,0x7fa99c,0x20u);',
    0x7fa9a0: 'op_MOVAPS_9e814f20a4a8f96a(m,0x7fa9a0,0x40u);',
    0x7fa9a4: 'op_MOVAPS_2bdcc6362a784e2a(m,0x7fa9a4,0x60u);',
    0x7faa30: 'op_MOVAPS_8a0446b0d2af7a25(m,0x7faa30,0x0u);'}


def need(ok, what):
    if not ok:
        raise ValueError(what)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def pinned(path, digest):
    data = path.read_bytes()
    need(sha(data) == digest, f'wrong archive: {path}')
    return data


def number(data, offset, size=4, signed=False):
    need(0 <= offset <= len(data) - size, 'short field')
    return int.from_bytes(data[offset:offset+size], 'little', signed=signed)


class Linked:
    def __init__(self, root, pins):
        self.build = (root/'build').resolve()
        self.files = json.loads(pinned(root/'generated/generated.json', pins[0]))['files']
        self.parts = {}
        self.symbols = {}
        link = pinned(self.build/'skyrace-offline.map', pins[1])
        for m in re.finditer(rb'^([0-9a-f]{8}) ([0-9a-f]{8}) +\d+ +(whole::(?:fn_005e9760|orphan_007fa550|op_\w+|stop|branch|ret)\([^\r\n]*\)|\S+/generated/bands/(?:005e|007f)0000\.cpp\.obj:\(\.(?:text|rdata|pdata|xdata)\))\r?$', link, re.M):
            a, size, key = int(m[1], 16), int(m[2], 16), m[3].decode('ascii')
            if key.startswith('whole::'):
                need(size == 0 and self.symbols.setdefault(key, a) == a, 'ambiguous symbol')
            else:
                path, sec = key[:-1].split(':(')
                obj = (self.build/path).resolve()
                need(obj.is_relative_to(self.build) and obj.parents[2].name == root.name, 'map path')
                parts = self.parts.setdefault(obj.name, {})
                need(sec not in parts, 'duplicate contribution')
                parts[sec] = (obj, a, size)
        local, public = signature('move_string<4>')
        for label in (rb' +'+re.escape(public.encode()), rb' +\S+:\(\.text\$'+re.escape(local.encode())+rb'\)'):
            addresses = set(re.findall(rb'^([0-9a-f]{8}) [0-9a-f]{8} +\d+'+label+rb'\r?$', link, re.M))
            need(len(addresses) == 1, 'selected COMDAT')
            addr = int(addresses.pop(), 16)
            need(self.symbols.setdefault(public, addr) == addr, 'local COMDAT signature')
        self.buf = b = pinned(self.build/'skyrace-offline.exe', pins[2])
        nt = number(b, 60)
        opt = nt + 24
        need(b[:2] == b'MZ' and b[nt:nt+6] == b'PE\0\0d\x86' and number(b, opt, 2) == 523, 'not PE32+ AMD64')
        self.sec = {}
        for i in range(number(b, nt+6, 2)):
            s, n, rva, raw, start, flags = unpack_from('<8sIIII12xI', b, opt+number(b, nt+20, 2)+40*i)
            name = s.rstrip(b'\0').decode()
            need(name not in self.sec and start+raw <= len(b), 'PE section')
            self.sec[name] = (rva, rva+min(raw, n), start-rva, flags >> 29)
        base, n = unpack_from('<II', b, opt+112+24)
        self.exception = (base, base+n)
        prev = 0
        for begin, end, _ in iter_unpack('<III', self.span('.pdata', base, n)):
            need(prev <= begin < end, 'overlapping exception intervals')
            prev = end

    def span(self, sec, a, size):
        lo, hi, shift, attr = self.sec[sec]
        need(lo <= a <= a+size <= hi and attr == (3 if sec == '.text' else 2), 'PE interval')
        return self.buf[a+shift:a+shift+size]


def signature(name, arity=0):
    if name == 'move_string<4>':
        return ('_ZN5whole11move_stringILj4EQooeqT_Li1EeqT_Li4EEEbRN5pcode7integer7MachineEj',
                'bool whole::move_string<4u>(pcode::integer::Machine&, unsigned int)')
    abi, args = {
        'branch': ('jjjb', 'unsigned int, unsigned int, unsigned int, bool'),
        'ret': ('RNS_6ClientEjhj', 'whole::Client&, unsigned int, unsigned char, unsigned int'),
        'stop': ('jPKcS1_', 'unsigned int, char const*, char const*')
    }.get(name, ('RNS_6ClientEj' + 'y'*arity, 'whole::Client&, unsigned int' + ', unsigned long long'*arity))
    return f'_ZN5whole{len(name)}{name}E{abi}', f'whole::{name}({args})'


@dataclass(frozen=True)
class Piece:
    index: int
    addr: int
    raw: memoryview
    rel: memoryview

    def __post_init__(self):
        prev = 0
        for pos, _, _ in iter_unpack('<IIH', self.rel):
            need(prev <= pos and pos+4 <= len(self.raw), 'COFF relocation ordering')
            prev = pos+4

    def refs(self, start, n):
        need(0 <= start <= start+n <= len(self.raw), 'object interval')
        # The large vector contribution also backs many short literal references.
        lo, hi = 0, len(self.rel)//10
        while lo < hi:
            mid = (lo+hi)//2
            if number(self.rel, mid*10)+4 <= start:
                lo = mid+1
            else:
                hi = mid
        out = {}
        for pos, symbol, typ in iter_unpack('<IIH', self.rel[10*lo:]):
            if pos >= start+n:
                break
            need(start <= pos <= start+n-4, 'cut relocation')
            out[pos-start] = (symbol, typ)
        return out


class Object:
    def __init__(self, pe, stem, pin):
        self.pe = pe
        parts = pe.parts[stem]
        path = parts['.text'][0]
        b = pinned(path, pin)
        machine, n, _, table, count, opt = unpack_from('<HHIIIH', b)
        need(machine == 0x8664 and not opt, 'object format')
        self.sections = {}
        self.comdat = {}
        buf = memoryview(b)
        for i in range(n):
            key, size, off, rel, nr, flags = unpack_from('<8s8xIII4xH2xI', b, 20+40*i)
            sec = key.rstrip(b'\0').decode()
            if flags & 0x1000 and flags & 0x20 and sec.startswith('/'):
                ptr = table+count*18+int(sec[1:])
                self.comdat[i+1] = b[ptr:b.index(b'\0', ptr)].decode('ascii')
            if sec in parts and not flags & 0x1000:
                p, a, expected = parts[sec]
                need(p == path and expected == size and sec not in self.sections, 'map contribution')
                need(not flags & 0x1000000 and rel+10*nr <= len(b) and off+size <= len(b), 'COFF size')
                self.sections[sec] = Piece(i+1, a, buf[off:off+size], buf[rel:rel+10*nr])
        self.syms = {}
        j = 0
        while j < count:
            tag, val, section, aux = unpack_from('<8sIh3xB', b, table+18*j)
            if tag[:4] == bytes(4):
                ptr = table+count*18+number(tag, 4)
                tag = b[ptr:b.index(b'\0', ptr)]
            self.syms[j] = (tag.rstrip(b'\0').decode('ascii'), val, section)
            j += aux+1
        need(j == count, 'aux count')

    def section_ref(self, ref, sec, typ):
        symbol, kind = ref
        need(kind == typ and self.syms[symbol] == (sec, 0, self.sections[sec].index), 'section relocation')

    def bounds(self, name):
        text, pd, xd = (self.sections[s] for s in ('.text', '.pdata', '.xdata'))
        tag, public = signature(name)
        start = self.pe.symbols[public]
        need([s for s in self.syms.values() if s[0] == tag] == [(tag, start-text.addr, text.index)], 'member origin')
        rows = [(12*i, a, b, x) for i, (a, b, x) in enumerate(iter_unpack('<III', pd.raw)) if a+text.addr == start]
        need(len(rows) == 1, 'unique member unwind entry')
        pos, a, b, x = rows[0]
        refs = pd.refs(pos, 12)
        need(set(refs) == {0, 4, 8}, 'unwind relocations')
        for key in (0, 4, 8):
            self.section_ref(refs[key], '.xdata' if key == 8 else '.text', 3)
        lower, upper = self.pe.exception
        need(lower <= pd.addr+pos <= upper-12 and (pd.addr+pos-lower)%12 == 0, 'exception directory')
        triple = unpack_from('<III', self.pe.span('.pdata', pd.addr+pos, 12))
        need(triple == (start, text.addr+b, xd.addr+x), 'linked member extent')
        unwind = self.pe.span('.rdata', xd.addr+x, 8)
        need(not xd.refs(x, 8) and xd.raw[x:x+8] == unwind, 'linked unwind record')
        return start, text.addr+b, unwind

    def records(self, start, end):
        text = self.sections['.text']
        rd = self.sections['.rdata']
        offset = start-text.addr
        refs = text.refs(offset, end-start)
        raw = text.raw[offset:offset+end-start]
        pe = self.pe.span('.text', start, end-start)
        prev = 0
        out = {}
        for pos, (sym, kind) in sorted(refs.items()):
            need(kind == 4 and prev <= pos and pe[prev:pos] == raw[prev:pos], 'nonreference bytes')
            tag, val, sec = self.syms[sym]
            add = number(raw, pos, signed=True)
            linked = start+pos+4+number(pe, pos, signed=True)
            if sec == 0 or sec in self.comdat:
                if sec:
                    need(self.comdat[sec] == '.text$'+tag, 'wrong COMDAT definition')
                need(not val and not add, 'external addend')
                out[start+pos] = (tag, linked)
            else:
                self.section_ref(refs[pos], '.rdata', 4)
                need(0 <= add < len(rd.raw) and linked == rd.addr+add, 'constant reference')
                out[start+pos] = ('.rdata', linked)
            prev = pos+4
        need(pe[prev:] == raw[prev:], 'nonreference tail')
        return pe, out

    def vector(self, addr, n):
        rd, text = self.sections['.rdata'], self.sections['.text']
        idx = addr-rd.addr
        rel = rd.refs(idx, 4*n)
        need(len(rel) == n and all(k%4 == 0 for k in rel), 'dense vector')
        raw = self.pe.span('.rdata', addr, 4*n)
        result = []
        for k in range(0, 4*n, 4):
            self.section_ref(rel[k], '.text', 4)
            lab = addr+number(raw, k, signed=True)
            need(text.addr+number(rd.raw, idx+k, signed=True) == lab+k+4, 'vector relocation')
            result.append(lab)
        return result

    def constant(self, addr, value):
        rd = self.sections['.rdata']
        i = addr-rd.addr
        expected = value.encode('ascii') + b'\0'
        need(not rd.refs(i, len(expected)) and rd.raw[i:i+len(expected)] == expected == self.pe.span('.rdata', addr, len(expected)), 'refusal literal')


@dataclass(frozen=True)
class Slots:
    frame: int
    spill: int

    def __post_init__(self):
        need(self.frame % 16 == 8 and self.spill in (56, 64) and 56 <= self.spill <= self.pc-8, 'slot overlap')

    @property
    def pc(self):
        return self.frame-20

    @property
    def client(self):
        return self.frame-16

    @property
    def result(self):
        return self.frame-8

    def unwind(self, raw):
        if self.frame <= 128:
            need(raw[:5].hex() == '0104010004' and raw[5] == 2*(self.frame-8)+2 and raw[6:] == bytes(2), 'short unwind')
        else:
            need(raw[:6].hex() == '010702000701' and number(raw, 6, 2)*8 == self.frame, 'long unwind')


class Literal:
    """Match a bounded byte record with separately consumed, typed references."""
    def __init__(self, obj, start, raw, refs):
        self.obj = obj
        self.start = start
        self.data = raw
        self.refs = refs
        self.pos = start
        self.labels = []

    def literal(self, expected):
        off = self.pos-self.start
        need(self.data[off:off+len(expected)] == expected, f'literal {self.pos:#x} expected {expected.hex()}')
        self.pos += len(expected)

    def fixed(self, pattern):
        self.literal(bytes.fromhex(pattern))

    def field(self, value, width=4):
        self.literal(value.to_bytes(width, 'little', signed=value < 0))

    def displaced(self, short, long, value):
        self.fixed(short if value < 128 else long)
        self.field(value, 1 if value < 128 else 4)

    def ref(self, tag):
        need(self.pos in self.refs, 'missing relocation')
        name, addr = self.refs.pop(self.pos)
        need(name == tag, 'wrong relocation symbol')
        self.pos += 4
        return addr

    def relative(self, label, size):
        off = self.pos-self.start
        need(self.pos+size+number(self.data, off, size, True) == label, 'wrong local label')
        self.pos += size

    def call(self, name, arity=0):
        tag, public = signature(name, arity)
        self.fixed('e8')
        addr = self.ref(tag)
        need(addr == self.obj.pe.symbols[public], 'wrong external destination')
        self.labels.append([public, hex(addr)])

    def refusal(self, first, second):
        for pattern, value in (('488d15', first), ('4c8d05', second)):
            self.fixed(pattern)
            addr = self.ref('.rdata')
            self.obj.constant(addr, value)
            self.labels.append([value, hex(addr)])
        self.call('stop')

    def header(self, slots, low, high):
        self.displaced('4883ec', '4881ec', slots.frame)
        self.displaced('48894c24', '48898c24', slots.client)
        self.displaced('895424', '899424', slots.pc)
        self.displaced('8b4424', '8b8424', slots.pc)
        self.fixed('05')
        self.field(-low)
        self.fixed('89c148894c24')
        self.field(slots.spill, 1)
        self.fixed('2d')
        self.field(high-low)
        self.fixed('0f87')
        default = self.pos+4+number(self.data, self.pos-self.start, signed=True)
        self.pos += 4
        self.fixed('488b4c24')
        self.field(slots.spill, 1)
        self.fixed('488d05')
        vector = self.ref('.rdata')
        self.fixed('48630c884801c8ffe0')
        return default, vector

    def default(self, slots):
        self.displaced('8b4c24', '8b8c24', slots.pc)
        self.refusal('dispatch', 'unaligned instruction')
        reload = self.pos
        self.tail(slots)
        return reload

    def tail(self, slots):
        self.displaced('488b4424', '488b8424', slots.result)
        self.displaced('4883c4', '4881c4', slots.frame)
        self.fixed('c3')

    def exit(self, slots, reload, width):
        self.displaced('48894424', '48898424', slots.result)
        self.fixed({1: 'eb', 4: 'e9'}[width])
        self.relative(reload, width)

    def args(self, values):
        need(len(values) <= 5 and values.count(0) <= 1, 'argument family')
        for i, value in enumerate(values[:2]):
            if value:
                self.fixed(('41b8', '41b9')[i])
                self.field(value)
            else:
                self.fixed(('31c04189c0', '31c04189c1')[i])
        if 0 in values[2:]:
            self.fixed('31c0')
        for i, value in enumerate(values[2:]):
            self.fixed('48c74424')
            self.field(32+8*i, 1)
            self.field(value)

    def arm(self, slots, reload, pc, kind, line):
        stmt = line.split(';', 1)[0]
        if kind == 'stop':
            m = re.fullmatch(r'return stop\((0x\w+),"([^"]+)","([^"]+)"\)', stmt)
            need(m and int(m[1], 16) == pc, 'stop syntax')
            self.fixed('b9')
            self.field(pc)
            self.refusal(m[2], m[3])
            return 0
        self.displaced('488b4c24', '488b8c24', slots.client)
        self.fixed('ba')
        self.field(pc)
        if kind == 'ret':
            m = re.fullmatch(r'return ret\(m,(0x\w+),(\d+),(\d+)\)', stmt)
            need(m and int(m[1], 16) == pc, 'ret syntax')
            self.args([int(m[2]), int(m[3])])
            self.call('ret')
            self.exit(slots, reload, 1)
            return 1
        if kind == 'native':
            m = re.fullmatch(r'(op_\w+_\w+)\(m,(0x[0-9a-f]+)((?:,0x[0-9a-f]+u)*)\)', stmt)
            need(m and int(m[2], 16) == pc, 'operation syntax')
            args = [int(v[:-1], 16) for v in m[3].split(',')[1:]]
            self.args(args)
            self.call(m[1], len(args))
            return 0
        m = re.fullmatch(r'return branch\((0x\w+),(0x\w+),(0x\w+),(op_\w+_\w+|move_string<4>)\(m,(0x\w+)\)\)', stmt)
        need(kind == 'branch' and m and int(m[5], 16) == pc, 'branch syntax')
        self.call(m[4])
        if int(m[1], 16):
            self.fixed('4188c14180e101b9')
            self.field(int(m[1], 16))
        else:
            self.fixed('4188c131c04180e10131c9')
        self.fixed('ba')
        self.field(int(m[2], 16))
        self.fixed('41b8')
        self.field(int(m[3], 16))
        self.call('branch')
        self.exit(slots, reload, 4)
        return 4


def cases(data, name):
    head = 'Transfer '+name+'([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\n'
    text = data.decode('ascii')
    need(text.count(head) == 1, 'unique member in band')
    lo = text.index(head)+len(head)
    hi = text.index('\n}', lo)
    rows = text[lo:hi].splitlines()
    need(rows.pop() == 'default: return stop(pc,"dispatch","unaligned instruction");' and len(rows)%3 == 0, 'default source')
    table = {}
    last = -1
    for i in range(0, len(rows), 3):
        m = re.fullmatch(r'// guest (0x[0-9a-f]+) size=(\d+) ops=(\d+) kind=(\w+)', rows[i+1])
        need(m and rows[i] == 'case '+m[1]+':', 'source label')
        pc = int(m[1], 16)
        need(last < pc and rows[i+2].count(';') == 1, 'case sequence')
        table[pc] = [m[4], rows[i+2], int(m[2]), int(m[3])]
        last = pc
    return table


def labels(vector, pcs, first, default):
    need(len(vector) == pcs[-1]-pcs[0]+1 and vector[0] == first, 'first label/domain')
    choices = dict(zip(pcs, [vector[k-pcs[0]] for k in pcs]))
    need(all(a < b for a, b in zip(choices.values(), [*list(choices.values())[1:], default])), 'aliased case')
    need(all(addr == choices.get(k, default) for k, addr in enumerate(vector, pcs[0])), 'default alias')
    return choices


def member(pe, root, name, slots, pin, paired_mode):
    band = 'bands/'+name[-8:-4]+'0000.cpp'
    table = cases(pinned(root/'generated'/band, pe.files[band]), name)
    pcs = list(table)
    obj = Object(pe, Path(band).name+'.obj', pin)
    start, end, unwind = obj.bounds(name)
    slots.unwind(unwind)
    raw, refs = obj.records(start, end)
    ref_count = len(refs)
    cur = Literal(obj, start, raw, refs)
    default, address = cur.header(slots, pcs[0], pcs[-1])
    vector = obj.vector(address, pcs[-1]-pcs[0]+1)
    arms = labels(vector, pcs, cur.pos, default)
    body = cur.pos
    cur.pos = default
    reload = cur.default(slots)
    need(cur.pos == end, 'noncanonical common tail')
    default_labels, cur.labels = cur.labels, []
    cur.pos = body
    rows = {}
    for pc, (kind, line, size, ops) in table.items():
        need(cur.pos == arms[pc], 'case boundary')
        width = cur.arm(slots, reload, pc, kind, line)
        rows[hex(pc)] = {'start': hex(arms[pc]), 'end': hex(cur.pos), 'kind': kind, 'exit_width': width,
                         'labels': cur.labels, 'source': line, 'size': size, 'ops': ops}
        if paired_mode:
            rows[hex(pc)]['raw_sha256'] = sha(memoryview(raw)[arms[pc]-start:cur.pos-start])
        cur.labels = []
    need(cur.pos == default and not refs, 'unconsumed bytes or relocations')
    return dict(start=hex(start), end=hex(end), bytes=len(raw), text_sha256=sha(raw), text_refs=ref_count,
                unwind=unwind.hex(), frame=slots.frame, pc=slots.pc, client=slots.client, result=slots.result,
                spill=slots.spill, vector=hex(address), domain=len(vector), holes=len(vector)-len(arms),
                default=hex(default), default_labels=default_labels, reload=hex(reload),
                kinds=dict(Counter(rec['kind'] for rec in rows.values())), arms=rows)



def native_shape(line):
    return tuple(bool(int(x, 16)) for x in re.findall(r',0x([0-9a-f]+)u', line))


def compare(before, after, paired_mode):
    need(list(before['arms']) == list(after['arms']), 'changed case domain')
    changed = []
    witnesses = {}
    for key, old in before['arms'].items():
        if old['kind'] == 'native' and int(key, 16) not in CHANGES:
            witnesses.setdefault(native_shape(old['source']), key)
    for key, old in before['arms'].items():
        new = after['arms'][key]
        pc = int(key, 16)
        need(old['size'] == new['size'] and old['exit_width'] == new['exit_width'], 'case width changed')
        if pc in CHANGES:
            need(old['source'] != new['source'] == CHANGES[pc] and new['kind'] == 'native', 'unapproved edit')
            shape = native_shape(new['source'])
            need(shape in witnesses, 'no unchanged native form')
            if paired_mode:
                new['prior_witness'] = witnesses[shape]
            changed.append(pc)
        else:
            need(all(old[k] == new[k] for k in ('kind', 'source', 'ops')) and
                 [r[0] for r in old['labels']] == [r[0] for r in new['labels']], 'unplanned arm change')
    return changed


def archive(root, paired_mode):
    receipts = {}
    for version, (run, pins) in enumerate(PINS.items()):
        path = root/'runs'/run
        pe = Linked(path, pins)
        receipts[run] = {name: member(pe, path, name, Slots(*frames[version]), pins[i+3], paired_mode)
                         for i, (name, frames) in enumerate(MEMBERS.items())}
    old, new = receipts.values()
    changed = [pc for name in MEMBERS for pc in compare(old[name], new[name], paired_mode)]
    need(sorted(changed) == sorted(CHANGES), 'incomplete changes')
    return {'members': receipts, 'changed': list(map(hex, changed)), 'authority': False}



def paired(receipts, ledger):
    # Compare independently measured evidence only; no peer code or checks imported.
    raw = pinned(ledger, 'e947df39d158972fae0e44529940c4776c3cf02377fcc9a2156d918ad4f8fb6b')
    rows = iter(csv.DictReader(raw.decode('ascii').splitlines(), delimiter='\t'))
    old, new = receipts['members'].values()
    counts = Counter()
    for name in MEMBERS:
        for key, left in old[name]['arms'].items():
            right = new[name]['arms'][key]
            record = next(rows)
            projection = 'changed:'+right['prior_witness'] if 'prior_witness' in right else 'unchanged'
            need((record['member'], record['pc'], record['projection']) == (name, key, projection), 'peer projection')
            counts[projection] += 1
            for prefix, arm in [('w42_', left), ('w45_', right)]:
                size = int(arm['end'], 16)-int(arm['start'], 16)
                fields = dict(rva=arm['start'], size=size, refs=len(arm['labels']),
                              exit_width=arm['exit_width'], raw_sha256=arm['raw_sha256'])
                for field, value in fields.items():
                    need(record[prefix+field] == str(value), f'peer {key} {prefix+field}')
    need(next(rows, None) is None, 'peer surplus rows')
    return {'peer': 'FrameSlots', 'ledger_sha256': sha(raw), 'rows': sum(counts.values()), 'projection': counts}


def controls():
    """Invented host-format fields only. No archive reads and no execution of byte data."""
    failed = {}

    def reject(name, fn, *args):
        try:
            fn(*args)
        except ValueError as err:
            failed[name] = str(err)
            return
        raise AssertionError('accepted '+name)

    slots = Slots(104, 56)
    slots.unwind(bytes.fromhex('0104010004c20000'))
    reject('misaligned allocation', Slots, 112, 56)
    reject('spill touches pc', Slots, 88, 64)
    reject('spill touches outgoing args', Slots, 104, 48)
    reject('unwind size', slots.unwind, bytes.fromhex('0104010004d20000'))
    reject('unwind length', slots.unwind, bytes.fromhex('0107010004c20000'))
    reject('wide unwind size', Slots(152, 64).unwind, bytes.fromhex('0107020007011200'))
    # Invented frame 104; labels 0x1000..0x1100. Default displacement 0x200.
    head = bytes.fromhex('4883ec68 48894c2458 89542454 8b442454 0500f0ffff 89c1 48894c2438 '
                         '2d00010000 0f8700020000 488b4c2438 488d0500000000 48630c884801c8ffe0')
    ref = head.index(bytes.fromhex('488d05'))+3

    def check_header(data, tag='.rdata'):
        cur = Literal(None, 0, data, {ref: (tag, 0x7000)})
        need(cur.header(slots, 0x1000, 0x1100) == (552, 0x7000) and cur.pos == len(data), 'header binding')

    check_header(head)
    for title, pos in [('frame', 3), ('client', 8), ('pc store', 12), ('pc load', 16), ('minimum', 18),
                       ('spill store', 28), ('maximum', 30), ('default', 36), ('spill load', 44), ('tail', 60)]:
        altered = bytearray(head)
        altered[pos] ^= 1
        reject(title, check_header, altered)
    reject('vector symbol', check_header, head, '.text')

    def exit_record(data, width=4):
        cur = Literal(None, 0x100, bytes.fromhex(data), {})
        cur.exit(slots, 0x120, width)
        need(cur.pos == 0x100+len(cur.data), 'extra bytes')

    exit_record('4889442460e916000000')
    exit_record('4889442460eb19', 1)
    Literal(None, 0, bytes.fromhex('488b4424604883c468c3'), {}).tail(slots)
    reject('wrong result reload', Literal(None, 0, bytes.fromhex('488b4424584883c468c3'), {}).tail, slots)
    reject('wrong frame restoration', Literal(None, 0, bytes.fromhex('488b4424604883c478c3'), {}).tail, slots)
    reject('wrong exit terminator', Literal(None, 0, bytes.fromhex('488b4424604883c468c2'), {}).tail, slots)
    reject('result store', exit_record, '4889442458e916000000')
    reject('one byte past reload', exit_record, '4889442460e917000000')
    reject('one byte before reload', exit_record, '4889442460eb18', 1)
    reject('different width same label', exit_record, '4889442460eb19')
    reject('extra arm bytes', exit_record, '4889442460e91600000000')
    reject('foreign stack argument', Literal(None, 0, bytes.fromhex('41b80100000041b90200000048c744243803000000'), {}).args, [1, 2, 3])
    reject('surplus argument', Literal(None, 0, b'', {}).args, [1]*6)
    keys = [10, 12, 14]
    labels([21, 48, 26, 48, 32], keys, 21, 48)
    for title, data in [('aliased cases', [21, 48, 21, 48, 32]), ('swapped cases', [21, 48, 32, 48, 26]),
                        ('wrong hole', [21, 48, 26, 32, 32]), ('short vector', [21, 48, 26, 48]),
                        ('leading gap', [22, 48, 26, 48, 32])]:
        reject(title, labels, data, keys, 21, 48)
    rel = memoryview(bytes.fromhex('02000000 07000000 0400'))
    sample = Piece(1, 0x1234, memoryview(bytes(10)), rel)
    need(sample.refs(2, 4) == {0: (7, 4)}, 'positive relocation')
    reject('relocation cut left', sample.refs, 3, 5)
    reject('relocation cut right', sample.refs, 1, 4)
    reject('wrong external name', Literal(None, 0, bytes(4), {0: ('wrong', 17)}).ref, 'right')
    reject('missing external reference', Literal(None, 0, bytes(4), {}).ref, 'right')
    return {'rejected': failed, 'count': len(failed)}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, default=Path('.'))
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument('--controls', action='store_true')
    mode.add_argument('--peer-ledger', type=Path)
    opts = parser.parse_args()
    result = controls() if opts.controls else archive(opts.root, bool(opts.peer_ledger))
    if opts.peer_ledger:
        result = paired(result, opts.peer_ledger)
    print(json.dumps(result, indent=2))
