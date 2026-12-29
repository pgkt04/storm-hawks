"""Pinned static property registration evidence. No body or activation authority."""
import argparse
import csv
from collections import Counter, defaultdict
from dataclasses import dataclass
import gzip
import hashlib
import json
from pathlib import Path
import re
import struct

HERE = Path(__file__).resolve().parent
IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
W1 = 'runs/sho-wave1-913311e/output/EngineTypes/'
W6 = 'runs/sho-init-913311e/export/indexed/'
IR = W6 + 'sho.text.jsonl.gz'
W17 = 'runs/sho-shutdown-913311e/export/functions.tsv'
W20 = 'runs/sho-window-contracts-913311e/generated/sites.tsv'
PINS = {IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
        W1+'members.tsv': 'c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397',
        W1+'registry-parents.tsv': 'b791cf9d64a2101e5e3284da9400c8d66fbc0a1e3cf1ba4c511ae8632aa58a5a',
        W1+'dispatch.tsv': '5701f8fc2da3a532c8722fd0dcc84928cc829fa8ec4dc03d82b8190e008608aa',
        W1+'types.tsv': 'ec31ff9a3e5826559cb15f911febc3fa3ea1aca65e0642a1a12296e55d350cc7',
        W1+'slots.tsv': '74905a3d326c64f6b24c5cb517b24e803c51ace5322cf6bb2f85ff0de87c25b5',
        W6+'index.json': 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db',
        IR: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
        IR+'.tsv': '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
        IR+'.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
        W17: '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc',
        W20: '6a1b64dd4dd371c00408546589f69f739f7b305e42ba81b0273b09a074e1a8c7'}
ROLES = ('getter', 'setter')
ADJ, PLAIN = 'pointer_with_adjustment', 'plain_pointer'
HELPERS = {'attribute_registry': 0x68b6a0, 'method_registry': 0x68b710}
META = {'__members__', '__methods__'}


def require(ok, reason, at=0):
    if not ok:
        raise ValueError(f'{reason} at {at:#x}')


def sha(data):
    return hashlib.sha256(data).hexdigest()


def word(n):
    return struct.pack('<I', n)


def u32(data, off=0):
    return struct.unpack_from('<I', data, off)[0]


def rows(path):
    with path.open(encoding='utf8', newline='') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            yield {k: int(v, 16) if k.endswith('_va') and v else v for k, v in row.items()}


class PE:
    def __init__(self, data):
        self.data = data
        pe = u32(data, 60)
        opt = pe + 24
        require(data[:2] == b'MZ' and data[pe:pe+6] == b'PE\0\0L\x01' and data[opt:opt+2] == b'\x0b\x01', 'PE32 i386')
        self.base = u32(data, opt + 28)
        require(self.base == 0x400000, 'preferred base')
        table = opt + struct.unpack_from('<H', data, pe+20)[0]
        self.sections = {}
        for i in range(struct.unpack_from('<H', data, pe+6)[0]):
            off = table + i*40
            name = data[off:off+8].rstrip(b'\0').decode('ascii')
            size, rva, raw, ptr = struct.unpack_from('<4I', data, off+8)
            self.sections[name] = (self.base+rva, size, raw, ptr, u32(data, off+36))
        for n, flags in [('.text', 0x60000020), ('.rdata', 0x40000040), ('.data', 0xc0000040)]:
            require(self.sections[n][-1] == flags, 'section permissions')
        # Name-bearing import descriptor and original IAT cells, not loaded bindings.
        off = self.base + u32(data, opt+104)
        for i in range(u32(data, opt+108)//20):
            orig, _, _, name, first = struct.unpack('<5I', self.read(off+20*i, 20, '.rdata'))
            if first == 0x4a423c:
                require(self.read(self.base+name, 12, '.rdata') == b'MSVCP80.dll\0', 'string descriptor')
                for j, prefix, suffix in [(0, b'??0', b'PBD@Z'), (4, b'??1', b'XZ'), (8, b'??0', b'ABV01@@Z')]:
                    slot = 0x8a4334+j
                    sym = self.read(slot, 4, '.rdata')
                    require(sym == self.read(orig + slot - first, 4, '.rdata'), 'IAT mismatch', slot)
                    expected = prefix + b'?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@' + suffix + b'\0'
                    require(self.read(self.base+u32(sym)+2, len(expected), '.rdata') == expected, 'string symbol', slot)
                break
        else:
            raise ValueError('missing string imports')

    def read(self, va, length, section='.text'):
        start, size, raw, ptr, _ = self.sections[section]
        delta = va-start
        require(0 <= delta and length > 0 and delta+length <= min(raw, size), 'not file-backed '+section, va)
        return self.data[ptr+delta:ptr+delta+length]

    def registry(self, va):
        start, size, _, _, _ = self.sections['.data']
        require(va % 4 == 0 and start <= va and va + 0x54 <= start + size, 'registry storage', va)

    def target(self, va):
        raw = self.read(va, 5)
        require(raw[0] == 232, 'not direct CALL', va)
        return va+5+struct.unpack_from('<i', raw, 1)[0]


@dataclass(slots=True)
class Site:
    va: int
    owner: int
    raw: bytes
    mnemonic: str
    target: int
    count: int
    ops: list | None = None


def listed(repo, pe, owners, roots):
    spans = {}
    for f in rows(repo/W17):
        o = f['entry_va']
        ranges = [tuple(int(v, 16) for v in pair.split('-')) for pair in f['inclusive_ranges'].split(';')]
        if o in owners:
            require(o == ranges[0][0] and f['thunk'] == '0', 'owner not regular', o)
        spans[o] = ranges
    require(owners <= spans.keys(), 'missing W17 owner')
    sites, bodies = {}, defaultdict(list)
    digest = hashlib.sha256()
    with (repo/W20).open('rb') as stream:
        header = stream.readline()
        digest.update(header)
        require(header.rstrip() == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason', 'W20 schema')
        for line in stream:
            digest.update(line)
            va, size, count, owner, mn, _, target, _ = line.split(b'\t', 7)
            o, v = int(owner or b'0', 16), int(va, 16)
            if o not in owners and v not in roots:
                continue
            require(v not in sites, 'duplicate site', v)
            sites[v] = Site(v, o, pe.read(v, int(size)), mn.decode(), int(target or b'0', 16), int(count))
            if o in owners:
                bodies[o].append(v)
    require(digest.hexdigest() == PINS[W20], 'W20 pin')
    require(roots <= sites.keys(), 'missing W20 root')
    for o in owners:
        seq = iter(bodies[o])
        for lo, hi in spans[o]:
            pos = lo
            while pos <= hi:
                require(next(seq, None) == pos, 'W17/W20 disagreement', pos)
                pos += len(sites[pos].raw)
            require(pos == hi+1, 'partial W17 owner', hi)
        require(next(seq, None) is None, 'W20 excess', o)
    # Compare only root starts, never infer or inspect any candidate extent.
    occupied = iter(sorted((lo, hi, o) for o, rs in spans.items() for lo, hi in rs))
    lo, hi, owner = next(occupied)
    for va in sorted(roots):
        while hi < va:
            lo, hi, owner = next(occupied, (1 << 32, 1 << 32, 0))
        expect = owner if lo <= va else 0
        require(sites[va].owner == expect and expect in (0, va), 'owner conflict', va)
    return sites, bodies


def join_ir(repo, sites):
    index = json.loads((repo/(W6+'index.json')).read_bytes())
    require(index['sha256'] == PINS[IMAGE] and index['language'] == 'x86:LE:32:default', 'W6 identity')
    wanted = {v & ~65535 for v in sites}
    widths = (repo/(IR+'.widths')).read_bytes()
    with (repo/IR).open('rb') as src:
        for r in rows(repo/(IR+'.tsv')):
            band = r['band_va']
            if band not in wanted:
                continue
            src.seek(int(r['file_offset']))
            compressed = src.read(int(r['compressed_bytes']))
            require(sha(compressed) == index['bands'][f'0x{band:08x}'], 'band pin', band)
            offset = int(r['widths_offset'])
            limit = offset + int(r['widths_bytes'])
            for line in gzip.decompress(compressed).splitlines():
                va = int(line[1:line.index(b',')])
                n = line.count(b'["space",')
                if va in sites:
                    v, size, mn, ops = json.loads(line)
                    s = sites[va]
                    require(v == va and va & ~65535 == band and size == len(s.raw) and mn == s.mnemonic and
                            s.ops is None and s.count == len(ops), 'W6/W20 record mismatch', va)
                    spaces = [inputs[0] for tag, _, inputs in ops if tag in ('LOAD', 'STORE')]
                    require(len(spaces) == n and all(q == RAM for q in spaces) and offset+n <= limit and
                            all(w in (4, 8) for w in widths[offset:offset+n]), 'W6 width metadata', va)
                    s.ops = ops
                offset += n
            require(offset == limit, 'band widths', band)
    require(all(s.ops is not None for s in sites.values()), 'missing IR')


RAM = ['space', 'ram', 0]


def reg(i):
    return ['register', i*4, 4]


def const(value):
    return ['const', value, 4]


def addr(value):
    return ['ram', value, 4]


def exact(s, mnemonic, raw):
    require(s.mnemonic == mnemonic and s.raw == raw and s.ops, 'expected '+mnemonic, s.va)


def move(s, dst, src, raw):
    exact(s, 'MOV', raw)
    require(s.ops == [['COPY', reg(dst), [src]]], 'MOV IR', s.va)


def literal(s, dst, value):
    move(s, dst, const(value), bytes([184+dst])+word(value))


def zero(s, dst):
    exact(s, 'XOR', bytes([51, 192+9*dst]))
    require(['INT_XOR', reg(dst), [reg(dst), reg(dst)]] in s.ops, 'adjustment source IR', s.va)


def push(s, value, immediate=True):
    exact(s, 'PUSH', b'\x68'+word(value) if immediate else bytes([80+value]))
    op, tmp, inputs = s.ops[0]
    require(op == 'COPY' and inputs == [const(value) if immediate else reg(value)] and
            s.ops[-1] == ['STORE', None, [RAM, reg(4), tmp]], 'PUSH IR', s.va)


def call(s, target, indirect=False):
    if indirect:
        exact(s, 'CALL', b'\xff\x15'+word(target))
        tag, tmp, src = s.ops[0]
        require(tag == 'COPY' and src == [addr(target)] and s.ops[-1] == ['CALLIND', None, [tmp]], 'import IR', s.va)
    else:
        exact(s, 'CALL', b'\xe8'+struct.pack('<i', target-s.va-5))
        require(s.target == target and s.ops[-1] == ['CALL', None, [addr(target)]], 'direct call IR', s.va)


def stack(s, mode, register, offset):
    # Exact register/displacement shape and operand identities, not operand evaluation.
    code = {'load': 139, 'store': 137, 'lea': 141}[mode]
    disp = bytes([offset]) if offset < 128 else word(offset)
    exact(s, 'LEA' if mode == 'lea' else 'MOV', bytes([code, (64 if offset < 128 else 128)+8*register+4, 36])+disp)
    tag, tmp, inputs = s.ops[0]
    require(tag == 'INT_ADD' and inputs == [const(offset), reg(4)], 'stack address IR', s.va)
    if mode == 'lea':
        expected = [['COPY', reg(register), [tmp]]]
    elif mode == 'store':
        value = s.ops[1][1]
        expected = [['COPY', value, [reg(register)]], ['STORE', None, [RAM, tmp, value]]]
    else:
        value = s.ops[1][1]
        expected = [['LOAD', value, [RAM, tmp]], ['COPY', reg(register), [value]]]
    require(s.ops[1:] == expected, 'stack '+mode+' IR', s.va)


def shapes(sites, bodies, owner, expected, mask_push=True):
    seq = [sites[a] for a in bodies[owner]]
    # Normalize E8 displacements and, outside insert itself, PUSH imm32.
    raw = b''.join(s.raw[:1] if len(s.raw) == 5 and (s.raw[0] == 232 or (mask_push and s.raw[0] == 104)) else s.raw for s in seq)
    require(sha(raw) == expected, 'registration kernel shape', owner)


def field_ref(s, mode, base, offset, carrier):
    # The kernel and role selector independently witness the same field widths.
    opcode = {'load':139,'lea':141,'store':137}[mode]
    exact(s,'LEA' if mode == 'lea' else 'MOV',bytes([opcode,64+8*carrier+base,offset]))
    tmp, val = s.ops[0][1], s.ops[1][1]
    if mode == 'load':
        tail = [['LOAD',val,[RAM,tmp]],['COPY',reg(carrier),[val]]]
    elif mode == 'store':
        tail = [['COPY',val,[reg(carrier)]],['STORE',None,[RAM,tmp,val]]]
    else:
        tail = [['COPY',reg(carrier),[tmp]]]
    require(s.ops == [['INT_ADD',tmp,[reg(base),const(offset)]],*tail], 'field IR '+mode, s.va)


def check_cell(pe, va, target):
    require(0x8a4ec8 <= va <= 0x8a68cc and va % 4 == 0 and pe.read(va, 4, '.rdata') == word(target), 'CRT cell', va)


def registration(pe, sites, bodies, p, members):
    m, init, ctor = p['map_va'], p['initializer_va'], p['constructor_va']
    cell = p['crt_cell_va']
    pe.registry(m)
    check_cell(pe,cell,init)
    require(p['name_registry_va'] == m+40 and all(t['map_anchor'] == p['map_anchor'] for t in members), 'map identity', m)
    literal(sites[init], 1, m)
    call(sites[init+5], ctor)
    require(sites[init+10].mnemonic == 'PUSH' and sites[init+10].raw[0] == 104, 'initializer cleanup', init)
    call(sites[init+15], 0x694c8c)
    require(bodies[init] == [init+x for x in (0,5,10,15,20,21)] and pe.read(init+20,2) == b'\x59\xc3', 'initializer shape', init)
    require(p['metadata_constructor_call_va'] == ctor+70 and pe.read(ctor+36, 18).hex() == '8bf18974240c8d44240b508d4c240f518bce' and
            pe.read(ctor+59,11).hex() == '8d4e28c744241800000000' and pe.read(ctor+75,5).hex() == 'c644241801', 'constructor layout', ctor)
    call(sites[ctor+70], 0x68b550)
    writers = sorted({(r['writer_call_va'], r['writer_va']) for r in members})
    require(len(writers) == int(p['observed_writer_count']) == len({w for _,w in writers}), 'writer count', ctor)
    for i, (at, writer) in enumerate(writers):
        require(at == ctor+80+5*i and sites[at].owner == ctor, 'writer caller', at)
        call(sites[at], writer)
    tail = ctor + 80 + len(writers)*5
    if p['parent_link_call_va']:
        require(p['parent_link_call_va'] == tail+10 and p['parent_name_registry_va'] == p['parent_map_va']+40, 'parent', tail)
        push(sites[tail], p['parent_name_registry_va'])
        literal(sites[tail+5], 1, m+40)
        call(sites[tail+10], 0x68a900)
        tail += 15
    require(pe.read(tail,19).hex() == '8bc68b4c241064890d00000000595e83c414c3' and bodies[ctor][-1] == tail+18, 'constructor end', tail)
    kinds = {r['pair_kind'] for r in members}
    keys = {r['insert_target_va'] for r in members}
    require(len(kinds) == len(keys) == 1 and kinds <= {ADJ, PLAIN}, 'map kernel consistency', m)
    adjusted = kinds == {ADJ}
    base = pe.target(ctor+54)
    call(sites[ctor+54], base)
    shapes(sites, bodies, base, 'aab92e3d2be25bbc088f79855cd06157b80e9a7207cf796420a98ebc40befed9')
    call(sites[base+54], 0x6bd6d0 if adjusted else 0x6903b0)
    insert, = keys
    shapes(sites, bodies, insert, '6d3cd57799042ffa2a2392ab626b243944f3f070c3aff9bfb5f32e679223b3f6', False)
    stack(sites[insert+0x16a], 'load', 3, 48)
    push(sites[insert+0x230], 3, False)
    push(sites[insert+0x231], 1, False)
    push(sites[insert+0x235], 7, False)
    node = pe.target(insert+0x238)
    call(sites[insert+0x238], node)
    shapes(sites, bodies, node, 'ccb76013e01b3fa69de3b72e11f0b2e85c4b70b515f6c564681a0af043ec3d7a' if adjusted else 'a96f3e1dcc9cc162f0c42ad64b558daa43008a3862b559559f4d5b20bd0d8330')
    exact(sites[node+43], 'PUSH', b'\x6a\x38' if adjusted else b'\x6a\x2c')
    call(sites[node+45], 0x694fd8)
    field_ref(sites[node+86],'load',5,16,2)
    push(sites[node+89],2,False)
    field_ref(sites[node+90],'lea',6,8,0)
    push(sites[node+93],0,False)
    copy = pe.target(node+94)
    call(sites[node+94], copy)
    shapes(sites, bodies, copy, '7610580fd1ba901743b9e3b72aab6e3d66ced0ef201ea7797e9f1e8ab26f6b59' if adjusted else '5553cf1ac2524e5ffdee934ed7ae9510a7bd8dfd90f631c5605a099146104ff9')
    call(sites[copy+66], 0x8a433c, True)
    if adjusted:
        field_ref(sites[copy+72],'load',7,32,2)
        field_ref(sites[copy+75],'lea',7,32,0)
        field_ref(sites[copy+78],'lea',6,32,1)
        initial = sites[copy+81]
        exact(initial,'MOV',b'\x89\x11')
        tmp = initial.ops[0][1]
        require(initial.ops == [['COPY',tmp,[reg(2)]],['STORE',None,[RAM,reg(1),tmp]]], 'first pointer store', initial.va)
        for i,carrier in enumerate((2,2,0)):
            field_ref(sites[copy+83+6*i],'load',0,4+4*i,carrier)
            field_ref(sites[copy+86+6*i],'store',1,4+4*i,carrier)
    else:
        for i in range(2):
            field_ref(sites[copy+72+6*i],'load',7,28+4*i,i)
            field_ref(sites[copy+75+6*i],'store',6,28+4*i,i)
    return base, insert, node, copy


def validate_key(pe, r):
    name, va = r['name'], r['name_va']
    require(re.fullmatch('[a-zA-Z_][a-zA-Z_0-9]*', name) and pe.read(va, len(name)+1, '.rdata') == name.encode('ascii')+b'\0', 'member key', va)
    if name in META:
        require(r['registry_class'] == 'no_duplicate_name_witness' and not r['name_helper_call_va'], 'metadata key', va)
    else:
        require(r['registry_class'] in HELPERS and r['name_helper_call_va'], 'missing name registration', va)


def prefix(sites, pre, r, first, inherited):
    key = r['key_push_va']
    push(sites[key], r['name_va'])
    key_slot = sites[key+5].raw[-1] - 4
    require(16 <= key_slot <= 84 and key_slot % 4 == 0, 'key slot', key)
    stack(sites[key+5], 'lea', 1, key_slot+4)
    get, put = r['getter_literal_va'], r['setter_literal_va']
    adjusted = r['pair_kind'] == ADJ
    get_zero, put_zero = r['get_adjustment_source_va'], r['set_adjustment_source_va']
    require(r['getter_va'] != r['setter_va'] and get != put, 'role collision', get)
    if not adjusted:
        require(r['pair_kind'] == PLAIN and not any((get_zero, put_zero, r['get_this_adjustment'], r['set_this_adjustment'])), 'plain with adjustment', get)
        require(pre == [key, key+5, get, put], 'plain prefix', key)
        g, p = sites[get].raw[0]-184, sites[put].raw[0]-184
        require((g,p) in ((6,7), (7,3)), 'plain carrier pair', key)
        literal(sites[get], g, r['getter_va'])
        literal(sites[put], p, r['setter_va'])
        return key_slot, (g,p), None
    require(r['get_this_adjustment'] == r['set_this_adjustment'] == '0' and get_zero and put_zero, 'adjustment provenance', key)
    zero(sites[put_zero], 1)
    literal(sites[put], 0, r['setter_va'])
    literal(sites[get], 2, r['getter_va'])
    # Both MOVs precede the nonvolatile carrier copies, and the ECX zero
    # witness precedes either its spill or its preserved-register copy.
    require(set(pre[:3]) == {put_zero, put, get} and put < get, 'adjusted prefix', key)
    if first:
        require(get_zero == key+9, 'first getter bias', get)
    else:
        require(get_zero == inherited, 'foreign or stale bias', get)
    spilled = sites[get_zero].raw == b'\x33\xff'
    zero(sites[get_zero], 7 if spilled else 6)
    if not spilled:
        tail = pre[3:]
        require(len(tail) == 5+int(first) and tail[1:3] == [key,key+5] and (not first or tail[3] == get_zero), 'direct bias layout', get)
        move(sites[tail[0]], 5, reg(1), b'\x8b\xe9')
        move(sites[tail[-2]], 7, reg(2), b'\x8b\xfa')
        move(sites[tail[-1]], 3, reg(0), b'\x8b\xd8')
        return key_slot, (7,6,3,5), get_zero
    require(not first and key_slot >= 36 and len(pre) == 8, 'spill layout', get)
    rest = pre[3:]
    spill, = [v for v in rest if sites[v].raw == b'\x89\x4c\x24\x20']
    require(spill < key, 'late adjustment spill', spill)
    stack(sites[spill], 'store', 1, 32)
    first_copy, second_copy = [a for a in rest if a not in (key,key+5,spill)]
    move(sites[first_copy], 3, reg(2), b'\x8b\xda')
    move(sites[second_copy], 5, reg(0), b'\x8b\xe8')
    return key_slot, (3,7,5,2), get_zero


def pair_stores(sites, seq, r, key_slot, carriers):
    plain = len(carriers) == 2
    spilled = carriers == (3,7,5,2)
    expected = len(carriers) + int(spilled)
    stores = seq[:expected]
    if spilled:
        reload, = [a for a in stores if sites[a].raw == b'\x8b\x54\x24\x20']
        stack(sites[reload], 'load', 2, 32)
        require(reload != stores[-1], 'late spill reload', reload)
        stores = [v for v in stores if v != reload]
    require(stores[0] == r['getter_pair_store_va'] and stores[1 if plain else 2] == r['setter_pair_store_va'], 'wrong role store', stores[0])
    for i, (a, src) in enumerate(zip(stores, carriers, strict=True)):
        stack(sites[a], 'store', src, key_slot+(28 if plain else 32)+4*i)
    return seq[expected:]


def state_displacement(s):
    require(s.mnemonic == 'MOV' and s.raw[0] in (137,199) and s.raw[2] == 36 and s.raw[1] & 199 in (68,132), 'state slot', s.va)
    wide = s.raw[1] & 128
    disp = u32(s.raw,3) if wide else s.raw[3]
    require(len(s.raw) == (7 if wide else 4) + (4 if s.raw[0] == 199 else 0), 'state MOV', s.va)
    return disp


def args(sites, seq, r, key_slot, inherited, first):
    # Compare static argument-pack layouts; no instruction stepping. Both
    # pointer arguments and the map ECX literal must be present before E8.
    m = r['map_load_va']
    literal(sites[m], 1, r['map_va'])
    rebase = [v for v in seq if sites[v].raw == b'\x33\xff']
    state, = [v for v in seq if sites[v].raw[0] in (137,199)]
    body = [v for v in seq if v not in rebase and v != state]
    require(len(body) == 5 and body[-1] == m, 'map argument shape', m)
    a, b, c, d, _ = body
    adjacent = sites[b].mnemonic == 'LEA'
    second, push1 = (b,c) if adjacent else (c,b)
    first_reg, second_reg = sites[push1].raw[0]-80, sites[d].raw[0]-80
    require((first_reg, second_reg) in ((0,1), (1,2), (2,0)), 'argument registers', a)
    stack(sites[a], 'lea', first_reg, key_slot)
    push(sites[push1], first_reg, False)
    scratch = sites[second].raw[-1] - (0 if adjacent else 4)
    require(scratch in (12,16,20) and scratch+8 <= key_slot, 'result overlap', second)
    stack(sites[second], 'lea', second_reg, scratch+(0 if adjacent else 4))
    push(sites[d], second_reg, False)
    if rebase:
        require(first and inherited and len(rebase) == 1 and d < rebase[0] < m, 'bias rotation', m)
        inherited = rebase[0]
        zero(sites[inherited], 7)
    disp = state_displacement(sites[state])
    slot = disp - (8 if state > d else 4 if state > push1 else 0)
    require(slot >= key_slot + (48 if inherited else 36), 'pair overlaps state', state)
    if first and inherited:
        require(m < state, 'initial state position', state)
        stack(sites[state], 'store', 7 if rebase else 6, disp)
    else:
        require(sites[state].raw[0] == 199 and sites[state].raw[1] in (68,132), 'state immediate', state)
    call(sites[r['insert_call_va']], r['insert_target_va'])
    return inherited, slot


def footer(sites, tail, r, key_slot, inherited, state_slot):
    require(len(tail) in (2,3), 'dtor preparation', tail[0])
    if len(tail) == 3:
        require(sites[tail[0]].raw in (b'\x83\xce\xff',b'\x83\xcb\xff') and
                (not inherited or sites[inherited].raw == b'\x33\xff'), 'bias clobber', tail[0])
        tail = tail[1:]
    lea, = [v for v in tail if sites[v].mnemonic == 'LEA']
    stack(sites[lea], 'lea', 1, key_slot)
    state, = [v for v in tail if v != lea]
    require(state_displacement(sites[state]) == state_slot, 'inconsistent state slot', state)
    if sites[state].raw[0] == 137:
        require(sites[state].raw[1] in (92,116,180), 'unexpected state register', state)
    else:
        require(sites[state].raw[-4:] == b'\xff'*4, 'dtor state', state)


def writer(pe, sites, body, members):
    o = body[0]
    idx = {v:i for i,v in enumerate(body)}
    ordered = sorted(members, key=lambda t:t['insert_call_va'])
    expected = {t[k] for t in ordered for k in ('key_ctor_call_va','insert_call_va','name_helper_call_va') if t[k]}
    require(all(sites[v].mnemonic in {'MOV','PUSH','POP','XOR','OR','AND','ADD','SUB','LEA','CALL','RET'} for v in body), 'writer control transfer', o)
    require([v for v in body if sites[v].mnemonic == 'RET'] == [body[-1]] and sites[body[-1]].raw == b'\xc3', 'writer return', o)
    cursor = bias = slot = None
    for i, r in enumerate(ordered):
        validate_key(pe,r)
        start = min(r['getter_literal_va'],r['setter_literal_va'],r['key_push_va'],r['set_adjustment_source_va'] or 1 << 32)
        ctor, insert = r['key_ctor_call_va'], r['insert_call_va']
        require(r['writer_va'] == o and (start == cursor if i else 32 <= start-o <= 48) and start < ctor < insert, 'writer row boundary', start)
        pre = body[idx[start]:idx[ctor]]
        key_slot, carriers, new_bias = prefix(sites, pre, r, i == 0, bias)
        call(sites[ctor], 0x8a4334, True)
        after = pair_stores(sites, body[idx[ctor]+1:idx[insert]], r, key_slot, carriers)
        bias, new_slot = args(sites, after, r, key_slot, new_bias, i == 0)
        require(slot in (None,new_slot), 'writer state changed', insert)
        slot = new_slot
        begin = idx[insert]+1
        end = next(j for j in range(begin,begin+4) if sites[body[j]].mnemonic == 'CALL')
        footer(sites, body[begin:end], r, key_slot, bias, slot)
        dtor = body[end]
        call(sites[dtor], 0x8a4338, True)
        expected.add(dtor)
        cursor = dtor+6
        if r['name_helper_call_va']:
            require(r['name_helper_call_va'] == cursor+10, 'detached registry', cursor)
            push(sites[cursor], r['name_va'])
            literal(sites[cursor+5], 1, r['map_va']+40)
            call(sites[cursor+10], HELPERS[r['registry_class']])
            cursor += 15
    require({v for v in body if sites[v].mnemonic == 'CALL'} == expected and cursor in idx and 18 <= body[-1]-cursor+1 <= 23, 'writer closure', o)


def selector(sites, d, adjusted):
    m, op = d['map_va'],d['operation']
    cycle = [d[k] for k in ('map_load_va','lookup_call_va','sentinel_cmp_va','node_field_load_va','indirect_call_va')]
    require(cycle == sorted(set(cycle)) and cycle[-1]-cycle[0] < 112 and
            all(sites[v].owner == d['target_va'] for v in cycle), 'selector owner', m)
    load, lookup, cmp, field, indirect = (sites[v] for v in cycle)
    literal(load, 1, m)
    call(lookup, 0x55a070)
    exact(cmp, 'CMP', b'\x3b\x05'+word(m+8))
    require(cmp.ops[0][0] == 'COPY' and cmp.ops[0][2] == [addr(m+8)], 'sentinel IR', cmp.va)
    off = ({'get':40, 'set':48} if adjusted else {'get':36, 'set':40})[op]
    dst = 0 if op == 'set' and not adjusted else 2
    require(d['node_field_offset'] == hex(off), 'selector offset', field.va)
    field_ref(field,'load',0,off,dst)
    exact(indirect, 'CALL', bytes([255,208+dst]))
    tag, tmp, src = indirect.ops[0]
    require(tag == 'COPY' and src == [reg(dst)] and indirect.ops[-1] == ['CALLIND',None,[tmp]], 'selector register', indirect.va)
    return m, op


def corroborate(pe, sites, d, type_rows, slots):
    type_va, op = d['type_va'], d['operation']
    record = type_rows[type_va]
    name = d['type'].encode('ascii')+b'\0'
    cell, wrapper = d['slot_cell_va'], d['wrapper_va']
    key = 'tp_'+op+'attro'
    require(record['focus'] == '1' and record['type'] == d['type'] and int(record[key],16) == wrapper and
            pe.read(type_va+12,4,'.data') == word(record['name_va']) and pe.read(record['name_va'],len(name),'.rdata') == name, 'type identity', type_va)
    match = slots[cell]
    require(match['type_va'] == type_va and match['slot'] == key and match['target_va'] == wrapper and
            cell == type_va + (72 if op == 'get' else 76) and pe.read(cell,4,'.data') == word(wrapper), 'wrapper cell', cell)
    first = sites[d['first_transfer_va']]
    require(first.owner == wrapper and not d['tail_target_va'], 'wrapper owner', first.va)
    if d['route'] == 'direct':
        call(first,d['target_va'])
    else:
        require(d['route'] == 'vtable', 'unresolved wrapper route', first.va)
        exact(first, 'CALL', b'\xff\xd0')
        offset = int(d['vtable_slot_offset'],16)
        vt_cell = d['vtable_cell_va']
        require(vt_cell == d['vtable_va'] + offset and pe.read(vt_cell,4,'.rdata') == word(d['target_va']), 'stored selector', vt_cell)
        if op == 'get':
            field_ref(sites[first.va-7],'load',0,offset,0)
        else:
            field_ref(sites[first.va-(4 if pe.read(first.va-1,1)==b'\x52' else 3)],'load',6,offset,0)
    # Corroboration is of stored metadata and wrapper shape only, never a live vptr.
    key_ctor = sites[d['map_load_va']-16]
    require(key_ctor.owner == d['target_va'], 'selector key owner', key_ctor.va)
    call(key_ctor,0x8a4334,True)


def ledger(members, sites, consumers):
    anchors, refusals = [], []
    for r in members:
        for role in ROLES:
            a, v, o = r[role+'_va'], r[role+'_literal_va'], r['writer_va']
            require(sites[v].owner == o and sites[v].mnemonic == 'MOV' and sites[v].raw[1:] == word(a), 'unbound literal', v)
            require(a != r['method_creator_call_va'] and a != r['insert_call_va'], 'helper confusion', a)
            anchor = a, v, o, role
            if sites[a].owner:
                reason = 'existing_owner'
            elif (r['map_va'], role[:3]) not in consumers:
                reason = 'missing_map_role_selector'
            else:
                anchors.append(anchor)
                continue
            refusals.append((*anchor,r['map_va'],r['name'],reason))
    require(len(set(anchors)) == len(anchors), 'duplicate anchor')
    return sorted(anchors), sorted(refusals)


def table(header, data):
    return (header+'\n'+''.join('\t'.join(hex(v) if isinstance(v,int) else v for v in row)+'\n' for row in data)).encode('ascii')


def derive(repo):
    for path, digest in PINS.items():
        if path not in (IMAGE, W20):
            with (repo/path).open('rb') as stream:
                require(hashlib.file_digest(stream, 'sha256').hexdigest() == digest, 'pin '+path)
    raw = (repo/IMAGE).read_bytes()
    require(sha(raw) == PINS[IMAGE], 'image pin')
    pe = PE(raw)
    members = list(rows(repo/(W1+'members.tsv')))
    parents = list(rows(repo/(W1+'registry-parents.tsv')))
    # No selector credit for the four paths through ownerless tail adjustors.
    dispatch = [r for r in rows(repo/(W1+'dispatch.tsv')) if r['map_va'] and not r['tail_target_va']]
    type_rows = {t['type_va']:t for t in rows(repo/(W1+'types.tsv'))}
    slots = {t['cell_va']:t for t in rows(repo/(W1+'slots.tsv'))}
    by_map, by_writer = defaultdict(list), defaultdict(list)
    for r in members:
        by_map[r['map_va']].append(r)
        by_writer[r['writer_va']].append(r)
    require(len(members) == len({(r['name'],r['map_va']) for r in members}) == 520, 'key uniqueness')
    require(len(parents) == len(by_map) == 48 and {p['map_va'] for p in parents} == by_map.keys(), 'registration coverage')
    for field in ('initializer_va','crt_cell_va','constructor_va','name_registry_va'):
        require(len({p[field] for p in parents}) == len(parents), 'duplicate '+field)
    for field in ('key_push_va','insert_call_va','key_ctor_call_va'):
        require(len({r[field] for r in members}) == len(members), 'duplicate '+field)
    for field in ('_literal_va','_pair_store_va'):
        require(len({r[k+field] for k in ROLES for r in members}) == 2*len(members), 'duplicate '+field)
    getters, setters = ({r[k+'_va'] for r in members} for k in ROLES)
    require(getters.isdisjoint(setters), 'inconsistent root roles')
    roots = getters | setters
    owners = set(by_writer) | {p[k] for k in ('initializer_va','constructor_va') for p in parents}
    owners.update(d[k] for d in dispatch for k in ('target_va','wrapper_va'))
    for p in parents:
        insert = by_map[p['map_va']][0]['insert_target_va']
        node = pe.target(insert+0x238)
        owners.update((pe.target(p['constructor_va']+54),insert,node,pe.target(node+94)))
    require(owners.isdisjoint(roots), 'control/root collision')
    sites, bodies = listed(repo,pe,owners,roots)
    join_ir(repo,sites)
    maps = []
    for p in parents:
        m = p['map_va']
        records = by_map[m]
        require({t['name'] for t in records if t['registry_class'] == 'no_duplicate_name_witness'} == META, 'metadata keys', m)
        chain = registration(pe,sites,bodies,p,records)
        maps.append((m,p['map_anchor'],p['crt_cell_va'],p['initializer_va'],p['constructor_va'],*chain,records[0]['pair_kind']))
    require(all(len(set(col)) == len(maps) for col in list(zip(*maps))[5:9]), 'ambiguous kernel mapping')
    for o, batch in by_writer.items():
        require(len({r['map_va'] for r in batch}) == 1, 'mixed writer', o)
        writer(pe,sites,bodies[o],batch)
    consumers = set()
    for d in dispatch:
        corroborate(pe,sites,d,type_rows,slots)
        consumers.add(selector(sites,d,by_map[d['map_va']][0]['pair_kind'] == ADJ))
    anchors, refusals = ledger(members,sites,consumers)
    header = 'entry\trole\twitness\towner'
    outputs = {
        'anchors.tsv': table(header, ((a,k,v,o) for a,v,o,k in anchors)),
        'refusals.tsv': table(header+'\tmap_va\tname\treason', ((a,k,v,o,*rest) for a,v,o,k,*rest in refusals)),
        'maps.tsv': table('map_va\tmap_anchor\tcrt_cell_va\tinitializer_va\tconstructor_va\tbase_ctor_va\tinsert_va\tnode_va\tcopy_va\tpair_kind', sorted(maps)),
    }
    stats = {'members':len(members),'writers':len(by_writer),'maps':len(maps),'IR_sites':len(sites),
             'typed_slots':len(dispatch), 'selectors':len({d['node_field_load_va'] for d in dispatch}), 'map_roles':len(consumers),
             'roots':len({a for a,_,_,_ in anchors}), 'anchors':len(anchors), 'roles':Counter(t[-1] for t in anchors),
             'refusals':Counter(r[-1] for r in refusals),'sha256':{k:sha(v) for k,v in outputs.items()}}
    return outputs, stats, set(anchors)


def project(blob, anchors):
    # A mixed manifest's property columns must be a subset, not a new root
    # source. Neither protocol tuples nor any end_exclusive are attested.
    require(blob.endswith(b'\n') and b'\r' not in blob, 'proposal framing')
    head, *lines = blob[:-1].decode('ascii').split('\n')
    require(head == 'entry\tend_exclusive\trole\twitness\towner', 'proposal header')
    prev, checked = 0, 0
    for line in lines:
        entry,end,role,witness,owner = line.split('\t')
        values = [entry,end,witness,owner]
        a,_,v,o = numbers = [int(t,16) for t in values]
        require(all(0 < n <= 0xffffffff and hex(n)==s for n,s in zip(numbers,values)) and a>prev, 'noncanonical proposal', a)
        prev = a
        if role == 'protocol':
            require(not any(t[0] == a for t in anchors), 'relabeled property', a)
        else:
            require(role in ROLES and (a,v,o,role) in anchors, 'not property evidence', a)
            checked += 1
    return checked


def controls():
    # Fabricated records only. No original instructions, targets or operation evaluation.
    def site(va, raw, mnemonic, ops, target=0):
        return Site(va,0x700,raw,mnemonic,target,len(ops),ops)
    g = site(0x712,b'\xbf'+word(0x400),'MOV',[['COPY',reg(7),[const(0x400)]]])
    p = site(0x717,b'\xbb'+word(0x500),'MOV',[['COPY',reg(3),[const(0x500)]]])
    literal(g,7,0x400)
    literal(p,3,0x500)
    def store(v, source, offset):
        ad, val = ['unique',900,4],['unique',920,4]
        return site(v,bytes([137,68+source*8,36,offset]),'MOV',[
            ['INT_ADD',ad,[const(offset),reg(4)]],['COPY',val,[reg(source)]],['STORE',None,[RAM,ad,val]]])
    slots = {0x720:store(0x720,7,52), 0x724:store(0x724,3,56)}
    r = {'getter_pair_store_va':0x720,'setter_pair_store_va':0x724}
    pair_stores(slots,list(slots),r,24,(7,3))
    c = site(0x740,b'\xe8'+word(0x1bb),'CALL',[['CALL',None,[addr(0x900)]]],0x900)
    call(c,0x900)
    bias = site(0x760,b'\x33\xf6','XOR',[['INT_XOR',reg(6),[reg(6),reg(6)]]])
    zero(bias,6)
    head = b'entry\tend_exclusive\trole\twitness\towner\n'
    data = b'0x400\t0x403\tgetter\t0x712\t0x700\n'
    permitted = {(0x400,0x712,0x700,'getter')}
    require(project(head+data,permitted) == 1, 'synthetic projection')
    # Minimal fabricated section checks use the same file-span reader.
    synthetic = PE.__new__(PE)
    synthetic.data = word(0x600)+b'Sample\0'
    synthetic.sections = {'.rdata':(0x8a5000,24,11,0,0x40000040)}
    check_cell(synthetic,0x8a5000,0x600)
    key = {'name':'Sample','name_va':0x8a5004,'registry_class':'attribute_registry','name_helper_call_va':0x760}
    validate_key(synthetic,key)
    entry = dict(key,getter_va=0x400,setter_va=0x500,getter_literal_va=g.va,setter_literal_va=p.va,
                 writer_va=0x700,map_va=0x200,method_creator_call_va=0x710,insert_call_va=0x740)
    refs = {g.va:g,p.va:p,0x400:Site(0x400,0,b'', '', 0,0),0x500:Site(0x500,0,b'', '', 0,0)}
    admit, held = ledger([entry],refs,{(0x200,'get')})
    require(set(admit) == permitted and [row[-1] for row in held] == ['missing_map_role_selector'], 'missing consumer not held')
    refs[0x500].owner = 0x500
    admit, held = ledger([entry],refs,{(0x200,'get'),(0x200,'set')})
    require(set(admit) == permitted and [row[-1] for row in held] == ['existing_owner'], 'owned alias not held')
    tests = [lambda:literal(g,7,0x500), lambda:literal(site(0x712,g.raw,'MOV',p.ops),7,0x400),
             lambda:zero(bias,7), lambda:call(c,0x901),
             lambda:call(site(c.va,c.raw,'CALL',[['CALL',None,[addr(0x901)]]],0x900),0x900),
             lambda:pair_stores(slots,list(slots),r,24,(3,7)),
             lambda:pair_stores(slots,list(slots),r,28,(7,3)),
             lambda:pair_stores(slots,list(slots),dict(r,getter_pair_store_va=0x724),24,(7,3)),
             lambda:stack(site(0x720,slots[0x720].raw,'MOV',slots[0x724].ops),'store',7,52),
             lambda:check_cell(synthetic,0x8a5000,0x601), lambda:check_cell(synthetic,0x8a5001,0x600),
             lambda:validate_key(synthetic,dict(key,name='Sampl')),
             lambda:validate_key(synthetic,dict(key,name='sample')),
             lambda:validate_key(synthetic,dict(key,name_va=0x8a5005)),
             lambda:validate_key(synthetic,dict(key,name_helper_call_va='')),
             lambda:ledger([dict(entry,writer_va=0x705)],refs,set()),
             lambda:ledger([dict(entry,method_creator_call_va=0x400)],refs,set()),
             lambda:ledger([dict(entry,getter_literal_va=p.va)],refs,set()),
             lambda:ledger([entry,entry],refs,{(0x200,'get')})]
    for bad in [data+data, data.replace(b'getter',b'setter'), data.replace(b'getter',b'protocol'),
                data.replace(b'0x712',b'0x717'), data.replace(b'0x712',b'0x740'),
                data.replace(b'0x700',b'0x701'), data.replace(b'0x400',b'0x0400')]:
        tests.append(lambda bad=bad:project(head+bad,permitted))
    for i,test in enumerate(tests):
        try:
            test()
        except ValueError:
            continue
        raise ValueError(f'synthetic refusal {i} unexpectedly accepted')
    return len(tests)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo',type=Path,default=Path.cwd())
    parser.add_argument('--check',action='store_true',help='compare regenerated evidence to disk instead of writing')
    parser.add_argument('--proposed',type=Path)
    parser.add_argument('--proposal-sha256')
    parser.add_argument('--controls-only',action='store_true')
    args = parser.parse_args()
    if bool(args.proposed) != bool(args.proposal_sha256) or args.controls_only and (args.check or args.proposed):
        parser.error('use --controls-only alone, or provide both proposal options')
    negatives = controls()
    if args.controls_only:
        print('synthetic refusals:',negatives)
        return
    outputs, stats, anchors = derive(args.repo)
    stats['synthetic_refusals'] = negatives
    if args.proposed:
        blob = args.proposed.read_bytes()
        require(sha(blob) == args.proposal_sha256, 'proposal digest')
        stats['property_witnesses_checked'] = project(blob,anchors)
    for name, data in outputs.items():
        if args.check or args.proposed:
            require((HERE/name).read_bytes() == data, 'evidence drift: '+name)
        else:
            (HERE/name).write_bytes(data)
    print(json.dumps(stats,sort_keys=True))


if __name__ == '__main__':
    main()
