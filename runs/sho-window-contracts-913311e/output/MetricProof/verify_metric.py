"""Non-executing witness for one supplied image, not an import recognizer/permission API.

Only literal encodings, typed operand graphs, selector bytes, PE metadata and
owner/site selectors are compared. No input is imported or executed. The only
successful verdict is a static HOLD; this module has no service implementation.
Run: python -I -B verify_metric.py  (optionally --controls for synthetic controls only).
"""
import csv
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys
from typing import NamedTuple

ROOT = Path('C:/Users/z/fun/Storm-Hawks-Skyrace')
W6 = ROOT / 'runs/sho-init-913311e/export/indexed'
W17 = ROOT / 'runs/sho-shutdown-913311e/export'
W18 = ROOT / 'runs/sho-lifetime-913311e'
IMAGE = ROOT / 'Storm Hawks Sky Race/dev/game/sho.exe'
OWNER, LO, BIND, END = 0x4014b0, 0x401531, 0x401540, 0x401590
SLOT, TARGET = 0x8a4850, 'USER32.dll!GetSystemMetrics'
IMAGE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
W17_SHA = '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc'
W18_SHA = '87f60946008f9ad6e9f2fcc251bdaae28dd8958ad84f3611c629726fb3ca257e'
SITES_SHA = '3f725c0ea07e78d91d9de0040440913798b6ce2b4fe3305061aa0457c0b09806'
SERVICES_SHA = 'cf6e21a6ba3e3e200bd248949078d8f307b85642f58e714f5d1bc0d7609551ae'
GAPS_SHA = '2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87'
LIST = 'sho.text.jsonl.gz'
FILES = {LIST: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
         LIST+'.tsv': '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
         LIST+'.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
         LIST+'.registers.tsv': 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489'}
INDEX_SHA = 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db'
BAND_SHA = '5b7046cf36a41f84095afd38a86959c0c4e936df6fa32313a62bdccc897f9d24'
SLICE_SHA = '6191680acca2f6f1ab19b323de24e56a03af0193da71a03de6f4196b201a2d3f'


class Refusal(ValueError):
    pass


def need(condition, label):
    if not condition:
        raise Refusal(label)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def file_seal(path, expected):
    with path.open('rb') as src:
        need(hashlib.file_digest(src, 'sha256').hexdigest() == expected, 'file-seal:' + path.name)


def sealed(path, expected):
    data = path.read_bytes()
    need(digest(data) == expected, 'file-seal:' + path.name)
    return data


def table(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


def r(off, size=4): return ['register', off, size]
def u(off, size=4): return ['unique', off, size]
def c(value, size=4): return ['const', value, size]
def mem(address): return ['ram', address, 4]
def op(key, dst, *inputs): return [key, dst, list(inputs)]


SPACE = ['space', 'ram', 0]  # Placeholder: sidecar supplies original selector width.
EAX, ECX, EDX, EBX, ESP, EBP, ESI, EDI = (r(n) for n in range(0, 32, 4))
CF, PF, ZF, SF, OF = (r(n, 1) for n in (0x200, 0x202, 0x206, 0x207, 0x20b))


def flag_tail(value, width):
    low, pop, parity = u(0x49800, width), u(0x49900, 1), u(0x49a00, 1)
    return [op('INT_SLESS', SF, value, c(0, width)), op('INT_EQUAL', ZF, value, c(0, width)),
            op('INT_AND', low, value, c(255, width)), op('POPCOUNT', pop, low),
            op('INT_AND', parity, pop, c(1, 1)), op('INT_EQUAL', PF, parity, c(0, 1))]


def push(tmp, value):
    t = u(tmp)
    return [op('COPY', t, value), op('INT_SUB', ESP, ESP, c(4)), op('STORE', None, SPACE, ESP, t)]


def call_return(source, resume):
    t = u(0x5ef00)
    return [op('COPY', t, source), op('INT_SUB', ESP, ESP, c(4)),
            op('STORE', None, SPACE, ESP, c(resume)), op('CALLIND', None, t)]


def wire(row):
    # Canonical JSON equality distinguishes true/1 and 4/4.0 (plain Python list equality does not).
    return json.dumps(row, separators=(',', ':'), ensure_ascii=True, allow_nan=False).encode('ascii')


class Observation(NamedTuple):
    code: bytes
    row: bytes
    selector_offset: int
    selectors: bytes
    site: tuple  # owner, kind, target, reason


def grammar():
    """The whole 95-byte, 29-row packet; no wildcard alternatives or ignored operations."""
    rows = {}
    cursor, pc = 251, LO
    def add(h, m, ops, widths='', kind='native', dest='', reason=''):
        nonlocal cursor, pc
        raw, ws = bytes.fromhex(h), bytes.fromhex(widths)
        rows[pc] = Observation(raw, wire([pc, len(raw), m, ops]), cursor, ws,
                               (hex(OWNER), kind, dest, reason))
        cursor += len(ws)
        pc += len(raw)
    add('ff154c488a00', 'CALL', call_return(mem(0x8a484c), 0x401537), '08',
        'stop', reason='import:USER32.dll!RegisterClassA')
    ax, temp = r(0, 2), u(0xa4400, 2)
    add('6685c0', 'TEST', [op('COPY', CF, c(0, 1)), op('COPY', OF, c(0, 1)),
                           op('INT_AND', temp, ax, ax)] + flag_tail(temp, 2))
    add('0f84f0000000', 'JZ', [op('CBRANCH', None, mem(0x401630), ZF)], kind='branch', dest='0x401630')
    add('8b3550488a00', 'MOV', [op('COPY', ESI, mem(SLOT))], kind='stop', reason='import-value:'+TARGET)
    def small(h, value): add(h, 'PUSH', push(0x84b00, c(value)), '08')
    def large(h, value): add(h, 'PUSH', push(0x84f00, c(value)), '08')
    def reg(h, value): add(h, 'PUSH', push(0x41500, value), '08')
    def invoke(resume):
        add('ffd6', 'CALL', call_return(ESI, resume), '08', 'stop', reason='not-near-direct-call')
    small('6a20', 32); invoke(0x40154a)
    small('6a21', 33); add('8bf8', 'MOV', [op('COPY', EDI, EAX)]); invoke(0x401550)
    small('6a04', 4); invoke(0x401554)
    small('6a00', 0); reg('53', EBX); small('6a00', 0); small('6a00', 0)
    add('05e0010000', 'ADD', [op('INT_CARRY', CF, EAX, c(480)), op('INT_SCARRY', OF, EAX, c(480)),
                              op('INT_ADD', EAX, EAX, c(480))] + flag_tail(EAX, 4))
    reg('50', EAX)
    add('a10cd0a000', 'MOV', [op('COPY', EAX, mem(0xa0d00c))])
    base, index, sum_ = u(0x7a00), u(0x7b00), u(0x7d00)
    add('8d943f80020000', 'LEA', [op('INT_ADD', base, c(640), EDI), op('INT_MULT', index, EDI, c(1)),
                                  op('INT_ADD', sum_, base, index), op('COPY', EDX, sum_)])
    reg('52', EDX); large('6800000080', 0x80000000); large('6800000080', 0x80000000)
    large('680000cf00', 0xcf0000); reg('50', EAX); large('684c698a00', 0x8a694c); small('6a00', 0)
    add('ff1548488a00', 'CALL', call_return(mem(0x8a4848), 0x40158b), '08',
        'stop', reason='import:USER32.dll!CreateWindowExA')
    add('8b4d14', 'MOV', [op('INT_ADD', u(0x6600), EBP, c(0x14)), op('LOAD', u(0x17200), SPACE, u(0x6600)),
                           op('COPY', ECX, u(0x17200))], '04')
    add('8bf0', 'MOV', [op('COPY', ESI, EAX)])
    need(pc == END and cursor == 272 and len(rows) == 29, 'incomplete-grammar')
    return rows


def packet(rows, arrivals=()):
    need(not arrivals, 'interior-arrival')
    specs = grammar()
    need(tuple(rows) == tuple(specs), 'site-sequence')
    for pc, spec in specs.items():
        got = rows[pc]
        for field in Observation._fields:
            need(type(getattr(got, field)) is type(getattr(spec, field)) and
                 getattr(got, field) == getattr(spec, field), f'{field}:{pc:#x}')
    return 'closed-static-hold'


class Sections:
    def __init__(self, image):
        self.image = image
        pe, = struct.unpack_from('<I', image, 0x3c)
        need(image[:2] == b'MZ' and image[pe:pe+4] == b'PE\0\0', 'pe-signature')
        machine, n = struct.unpack_from('<HH', image, pe+4)
        osz, = struct.unpack_from('<H', image, pe+20)
        opt = pe+24
        magic, = struct.unpack_from('<H', image, opt)
        self.base, = struct.unpack_from('<I', image, opt+28)
        need((machine, n, magic, self.base) == (0x14c, 5, 0x10b, 0x400000), 'pe-layout')
        self.imp, self.imp_len = struct.unpack_from('<II', image, opt+104)
        self.sections = []
        for i in range(n):
            p = opt+osz+40*i
            vsize, rva, size, raw = struct.unpack_from('<IIII', image, p+8)
            flags, = struct.unpack_from('<I', image, p+36)
            need(raw + size <= len(image), 'section-eof')
            self.sections.append((self.base+rva, min(vsize, size), raw, flags))

    def span(self, va, size, flags=None):
        hits = [(raw+va-base, bits) for base, n, raw, bits in self.sections if base <= va and va+size <= base+n]
        need(len(hits) == 1 and (flags is None or hits[0][1] == flags), 'section-span')
        return hits[0][0]

    def text(self, va, size):
        p = self.span(va, size, 0x60000020)
        return self.image[p:p+size]

    def rva_bytes(self, rva, size):
        p = self.span(self.base+rva, size, 0x40000040)
        return self.image[p:p+size]

    def name(self, rva):
        # Names are bounded to their readonly section; no operating system resolver.
        out = bytearray()
        for i in range(256):
            b = self.rva_bytes(rva+i, 1)[0]
            if not b:
                return out.decode('ascii')
            out.append(b)
        raise Refusal('unterminated-import-name')

    def import_identity(self):
        matched = []
        desc = self.rva_bytes(self.imp, self.imp_len)
        for index, (oft, stamp, chain, dllrva, ft) in enumerate(struct.iter_unpack('<IIIII', desc)):
            if not any((oft, stamp, chain, dllrva, ft)):
                break
            dll = self.name(dllrva)
            if dll != 'USER32.dll':
                continue
            for i in range(1024):
                thunk = int.from_bytes(self.rva_bytes(oft+4*i, 4), 'little')
                if not thunk:
                    break
                if thunk & 0x80000000:
                    continue
                if self.name(thunk+2) == 'GetSystemMetrics':
                    need(int.from_bytes(self.rva_bytes(ft+4*i, 4), 'little') == thunk, 'iat-not-original-name')
                    matched.append((self.imp+20*index, oft, ft, i, thunk, self.base+ft+4*i))
            else:
                raise Refusal('unterminated-user32-thunks')
        else:
            raise Refusal('unterminated-descriptors')
        need(matched == [(0x606d1c, 0x60768c, 0x4a4844, 3, 0x607988, SLOT)], 'user32-slot-identity')
        return matched[0]


def owner(data):
    hits = []
    for row in table(data):
        intervals = [tuple(int(i, 16) for i in span.split('-')) for span in row['inclusive_ranges'].split(';')]
        if any(a < END and b >= LO for a, b in intervals):
            hits.append((row['entry_va'], row['thunk'], row['body_byte_count'], intervals))
    need(hits == [('004014b0','0','557', [(0x4014b0,0x401659), (0x401660,0x4016e2)])], 'overlapping-owner')


def observation_rows(data, widths, pe, sites):
    rows, cursor = {}, 0
    for line in data.splitlines():
        pc = int(line[1:line.index(b',')]); count = line.count(b'["space",')
        if LO <= pc < END:
            record = json.loads(line)
            va, n, form, ops = record
            need(pc == va and pc in sites and pc not in rows, 'ambiguous-site')
            s = sites[pc]
            need((s['size'], s['ops'], s['mnemonic']) == (str(n), str(len(ops)), form), 'site-shape')
            rows[pc] = Observation(pe.text(pc, n), wire(record), cursor, widths[cursor:cursor+count],
                                   tuple(s[k] for k in ('owner','kind','target','reason')))
        cursor += count
    need(cursor == 12850 and set(sites) == set(rows), 'band-selector/site-cover')
    return rows


def known_arrivals(listing, image, pe, gaps):
    # Enumerate represented direct edges (orphan instructions too), PE literal
    # dwords (unaligned too), and bounded literal rel8/rel32 forms in unlisted gaps.
    # Computed jumps, exception unwinds and callbacks do NOT become permitted.
    arrivals = []
    # Full low-address decimal range has the same prefix. Literal filter only selects rows for typed comparison.
    prefix = b'["ram",4199'
    need(str(LO).startswith('4199') and str(END-1).startswith('4199'), 'scan-prefix')
    with gzip.open(listing, 'rb') as lines:
        for line in lines:
            if prefix not in line: continue
            pc, _, _, ops = json.loads(line)
            for k, _, ins in ops:
                if k in ('CALL','BRANCH','CBRANCH') and ins[0][0]=='ram' and LO <= ins[0][1] < END:
                    arrivals.append(('listed-direct', pc, ins[0][1]))
    for m in re.finditer(rb'(?=([\x31-\x8f]\x15\x40\x00))', image):
        arrivals.append(('absolute-word', m.start(), int.from_bytes(m[1], 'little')))
    gaps_seen = size_seen = 0
    for g in table(gaps):
        a, b = int(g['start'], 16), int(g['end_exclusive'], 16)
        n = b-a; gaps_seen += 1; size_seen += n
        p = pe.span(a, n, 0x60000020)
        for i in range(n):
            j, width, first = p+i+1, 1, image[p+i]
            if first in (0xe8,0xe9): width = 4
            elif first == 0x0f and image[j] >> 4 == 8: j += 1; width = 4
            elif not (first == 0xeb or first >> 4 == 7 or 0xe0 <= first <= 0xe3): continue
            target = (a+j-p+width+int.from_bytes(image[j:j+width], 'little', signed=True)) & 0xffffffff
            if LO <= target < END: arrivals.append(('gap-relative', a+i, target))
    need((gaps_seen, size_seen) == (27412, 450402), 'gap-count')
    return arrivals


def inspect():
    img = sealed(IMAGE, IMAGE_SHA); pe = Sections(img); identity = pe.import_identity()
    need(digest(pe.text(LO, END-LO)) == SLICE_SHA, 'slice-seal')
    owner(sealed(W17/'functions.tsv', W17_SHA))
    index = json.loads(sealed(W18/'INDEX.json', W18_SHA))
    need(index['input_sha256'] == IMAGE_SHA and index['integrity']['generated/sites.tsv'] == SITES_SHA
         and index['integrity']['generated/services.tsv'] == SERVICES_SHA, 'w18-cross-reference')
    # Pin the frozen runtime whose holdbacks this receipt describes (read-only data, never imported).
    for path in ('tools/lift/integer/machine.hpp','tools/lift/whole/service.cpp','tools/lift/whole/service.hpp',
                 'tools/lift/whole/program.hpp','tools/lift/whole/text_calls.hpp','tools/lift/integer/emit.py'):
        file_seal(W18/'source'/path, index['source_snapshot'][path])
    for name in (*FILES, 'index.json'):
        file_seal(W17/'indexed'/name, FILES.get(name, INDEX_SHA))
        file_seal(W6/name, FILES.get(name, INDEX_SHA))
    ix = json.loads((W6/'index.json').read_bytes())
    need(ix['sha256'] == IMAGE_SHA and ix['ram_id'] == 417 and ix['artifacts'] == FILES
         and ix['bands']['0x00400000'] == BAND_SHA and ix['language'] == 'x86:LE:32:default', 'w6-cross-reference')
    head = next(table((W6/(LIST+'.tsv')).read_bytes()))
    need(tuple(head.values()) == ('0x00400000','0','440834','19365','59110','76019','7','0','12850'), 'band-span')
    with (W6/LIST).open('rb') as src: band = src.read(440834)
    need(digest(band) == BAND_SHA, 'band-seal')
    w = (W6/(LIST+'.widths')).read_bytes()
    fs = W18/'generated/sites.tsv'; file_seal(fs, SITES_SHA)
    selected, arrivals = {}, []
    with fs.open(encoding='ascii', newline='') as f:
        for s in csv.DictReader(f, delimiter='\t'):
            pc = int(s['va'], 16)
            if LO <= pc < END:
                need(pc not in selected, 'duplicate-w18-site'); selected[pc] = s
            if s['target'] and LO <= int(s['target'], 16) < END: arrivals.append(('w18-target', pc, s['target']))
    services = table(sealed(W18/'generated/services.tsv', SERVICES_SHA))
    need(not any(LO <= int(s['va'], 16) < END or s['import'] == TARGET for s in services), 'unexpected-metric-service')
    rows = observation_rows(gzip.decompress(band), w, pe, selected)
    arrivals += known_arrivals(W6/LIST, img, pe, sealed(W18/'generated/gaps.tsv', GAPS_SHA))
    verdict = packet(rows, arrivals)
    # Report actual producer/use positions, NOT the values produced by any operation.
    touches = []
    for pc, obs in rows.items():
        for ordinal, (_, out, inputs) in enumerate(json.loads(obs.row)[3]):
            for role, nodes in (('write', [out]), ('read', inputs)):
                for node in nodes:
                    if node and node[0]=='register' and node[1]<28 and node[1]+node[2]>24:
                        touches.append([hex(pc), ordinal, role, node[1], node[2]])
    return {'verdict': verdict, 'runtime_permission': False, 'image_sha256': IMAGE_SHA,
            'owner': hex(OWNER), 'descriptor_rva': hex(identity[0]), 'lookup_table_rva': hex(identity[1]),
            'iat_table_rva': hex(identity[2]), 'thunk_index': identity[3], 'hint_name_rva': hex(identity[4]),
            'iat_va': hex(SLOT), 'import': TARGET, 'known_interior_arrivals': arrivals,
            'slice': [hex(LO), hex(END)], 'slice_sha256': SLICE_SHA, 'rows': len(rows),
            'typed_operations': sum(len(json.loads(s.row)[3]) for s in rows.values()),
            'selector_range': [rows[LO].selector_offset, rows[0x40158e].selector_offset],
            'selector_bytes_hex': w[251:272].hex(), 'esi_touches': touches,
            'metric_calls': [{'call': hex(pc), 'resume': hex(pc+2), 'push': hex(pushpc),
                              'index': json.loads(rows[pushpc].row)[3][0][2][0][1], 'prior_metric_calls': crossed,
                              'result': result, 'available_value': None}
                             for pc,pushpc,crossed,result in [
                                 (0x401548,0x401546,[], 'EAX -> EDI at 40154c; width dword pushed 40156d'),
                                 (0x40154e,0x40154a,['0x401548'], 'EAX unused before 401552; call not elidable'),
                                 (0x401552,0x401550,['0x401548','0x40154e'], 'EAX -> height dword pushed 401560')]],
            'last_observable_boundary': '0x401585 CreateWindowExA stays STOP with token still live; 40158e is a conditional normal-return kill only',
            'structural_only': True}


def synthetic_controls():
    # Each negative changes independently authored description data; no guest operation executes.
    results = []
    def rejected(name, rows, arrivals=()):
        try: packet(rows, arrivals)
        except Refusal as e: results.append((name, str(e))); return
        raise ValueError('control accepted: '+name)
    def change(pc, **fix):
        rows = grammar(); rows[pc] = rows[pc]._replace(**fix); return rows
    def mutant(name, pc, mutate):
        row = json.loads(grammar()[pc].row)
        mutate(row[3]); rejected(name, change(pc, row=wire(row)))
    packet(grammar())
    rejected('middle entry directly at second call', grammar(), [('synthetic',0x1000,0x40154e)])
    rejected('middle-of-instruction arrival', grammar(), [('synthetic',0x1000,0x40154f)])
    rejected('foreign owner', change(BIND, site=(hex(OWNER+1),'stop','','import-value:'+TARGET)))
    rejected('IAT import label unchanged but bytes name neighbor slot', change(BIND, code=bytes.fromhex('8b354c488a00')))
    mutant('IAT dword -> word', BIND, lambda ops: ops[0][2][0].__setitem__(2,2))
    mutant('partial ESI definition', BIND, lambda ops: ops[0][1].__setitem__(2,2))
    mutant('partial register CALL read', 0x40154e, lambda ops: ops[0][2][0].__setitem__(2,2))
    mutant('write alias inside ESI between invocations', 0x40154c, lambda ops: ops[0].__setitem__(1,r(25,1)))
    mutant('spill opaque ESI', 0x401554, lambda ops: ops[-1][2].__setitem__(2,ESI))
    mutant('same bytes, different checked continuation', 0x401552, lambda ops: ops[2][2].__setitem__(2,c(0x401550)))
    mutant('invoke different temporary', 0x401548, lambda ops: ops[-1][2].__setitem__(0,u(0x5ef04)))
    mutant('space selector mismatch', 0x401548, lambda ops: ops[2][2][0].__setitem__(1,'other'))
    rejected('selector size is not address width', change(0x401548, selectors=b'\x04'))
    rejected('selector cursor displaced', change(0x401550, selector_offset=255))
    mutant('wrong sole argument', 0x40154a, lambda ops: ops[0][2].__setitem__(0,c(32)))
    mutant('push wrong address width', 0x401546, lambda ops: ops[2][2].__setitem__(1,r(16,2)))
    mutant('lost nonvolatile copy of first result', 0x40154c, lambda ops: ops[0].__setitem__(1,ECX))
    mutant('height consumes EDI instead of third result', 0x40155b, lambda ops: ops[2][2].__setitem__(0,EDI))
    mutant('unexpected carry input', 0x40155b, lambda ops: ops[0][2].__setitem__(0,CF))
    mutant('missing parity writer', 0x40155b, lambda ops: ops.pop())
    mutant('width scale changed', 0x401566, lambda ops: ops[1][2].__setitem__(1,c(2)))
    mutant('wrong register supplying width', 0x40156d, lambda ops: ops[0][2].__setitem__(0,EDI))
    mutant('test full EAX, not low AX', 0x401537, lambda ops: ops[2][2].__setitem__(0,EAX))
    mutant('branch on carry', 0x40153a, lambda ops: ops[0][2].__setitem__(1,CF))
    mutant('bool not typed integer 1', 0x40153a, lambda ops: ops[0][2][1].__setitem__(2,True))
    rejected('consumer STOP silently promoted', change(0x401585, site=(hex(OWNER),'service','','')))
    mutant('kill reads ESI instead of independent EAX', 0x40158e, lambda ops: ops[0][2].__setitem__(0,ESI))
    rows = grammar(); rows.pop(0x40158e); rejected('fabricated kill by truncation', rows)
    return results


if __name__ == '__main__':
    try:
        need(sys.argv[1:] in ([], ['--controls']), 'usage: verify_metric.py [--controls]')
        result = {'synthetic_rejections': synthetic_controls()} if sys.argv[1:] else inspect()
        print(json.dumps(result, indent=2))
    except (OSError, ValueError, KeyError, TypeError, IndexError, struct.error, EOFError) as err:
        print('REFUSE:', err, file=sys.stderr)
        sys.exit(1)
