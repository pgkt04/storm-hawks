"""W39 field-name evidence: pinned tables plus inert PE bytes. No guest code is run."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
from dataclasses import dataclass
from hashlib import sha256
from io import BytesIO
import json
from pathlib import Path
from struct import pack, unpack_from
import sys


IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
W1 = 'runs/sho-wave1-913311e/output/EngineTypes/'
W22 = 'runs/sho-script-owners-913311e/output/PropertyRoots/'
OWNERS = 'runs/sho-script-owners-913311e/export/functions.tsv'
W37 = 'runs/sho-thread-values-913311e/generated/'
LOCATION_PIN = '185ca3c937f6293521ec198af12a0c037d0f008f45e6aef4518cb1950187586a'
PINS = {
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    W1 + 'members.tsv': 'c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397',
    W1 + 'types.tsv': 'ec31ff9a3e5826559cb15f911febc3fa3ea1aca65e0642a1a12296e55d350cc7',
    W1 + 'dispatch.tsv': '5701f8fc2da3a532c8722fd0dcc84928cc829fa8ec4dc03d82b8190e008608aa',
    W22 + 'maps.tsv': '26286144ec3aa1038c64b3775829acc88af311ab2093fd04fe46cc89945263ba',
    W22 + 'anchors.tsv': 'a5a858031c9d6aec792c4ca7301155bbee0a32cd989a092a4d4079dfb2cf54ab',
    W22 + 'refusals.tsv': 'd02880f1ed1b0b41c299580bf1f44baf320b71e28261e205e2228259a9e00610',
    OWNERS: '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    W37+'generated.json': 'ccfcca3df89eb47d31988ef31caf30e96353e8c1520ed5917278ec50c1dd2899',
}
LABEL_HEADER = 'source line scope name role target witness'.split()
HOLD_HEADER = LABEL_HEADER + ['reason']
NO_METHOD_HEADER = 'source line scope name registry_class omitted_role reason'.split()
TEXT = frozenset({'.text'})
DATA = frozenset({'.data', '.rdata'})
@dataclass(frozen=True)
class Symbols:
    string_iat: int
    method_creator: int
    attribute_list: int
    method_list: int
    diag_type_cell: int


SHO = Symbols(0x8a4334, 0x6f94a0, 0x68b6a0, 0x68b710, 0xa16b7c)
ADJUSTED = 'pointer_with_adjustment'
PLAIN = 'plain_pointer'


class Invalid(ValueError):
    pass


def require(ok, message):
    if not ok:
        raise Invalid(message)


def seal(raw, digest, context):
    require(sha256(raw).hexdigest() == digest, 'SHA-256 mismatch: ' + context)
    return raw


def pinned(root, path):
    return seal((root / path).read_bytes(), PINS[path], path)


def parse_tsv(raw):
    require(raw.endswith(b'\n') and b'\r' not in raw, 'noncanonical input line endings')
    header, *body = raw[:-1].decode('ascii').split('\n')
    fields = header.split('\t')
    require(len(fields) == len(set(fields)), 'duplicate input column')
    for line, row in enumerate(body, 2):
        cells = row.split('\t')
        require(len(cells) == len(fields), f'input field count, line {line}')
        yield line, dict(zip(fields, cells))


def output_table(header, records):
    lines = ['\t'.join(header)]
    for row in records:
        require(len(row) == len(header) and all(x and x.isascii() and x.isprintable() and '/' not in x and '\\' not in x for x in row), 'invalid output cell')
        lines.append('\t'.join(row))
    return ('\n'.join(lines) + '\n').encode('ascii')


def a(row, field):
    return int(row[field], 16)


def u32(value):
    return pack('<I', value)


def rel32(at, target):
    return b'\xe8' + pack('<i', target - at - 5)


class Image:
    def __init__(self, raw, sections):
        self.raw = raw
        self.sections = sections

    @classmethod
    def pe32(cls, raw):
        h, = unpack_from('<I', raw, 60)
        require(raw[:2] == b'MZ' and raw[h:h+6] == b'PE\0\x00L\x01', 'not x86 PE')
        n, = unpack_from('<H', raw, h + 6)
        opt = h + 24
        require(raw[opt:opt+2] == b'\x0b\x01', 'not PE32')
        size, = unpack_from('<H', raw, h + 20)
        base, = unpack_from('<I', raw, opt + 28)
        sections = []
        for i in range(n):
            p = opt + size + 40*i
            vs, rva, rs, off = unpack_from('<IIII', raw, p+8)
            require(off+rs <= len(raw), 'section outside PE file')
            sections.append((raw[p:p+8].rstrip(b'\0').decode('ascii'), base+rva, min(vs, rs), off))
        return cls(raw, sections)

    def span(self, addr, n, allowed):
        hits = [(off+addr-start, size-(addr-start)) for name, start, size, off in self.sections
                if name in allowed and start <= addr and 0 < n <= size-(addr-start)]
        require(len(hits) == 1, f'not unique file-backed span {addr:#x}+{n} in {sorted(allowed)}')
        return hits[0]

    def get(self, addr, n, allowed):
        off, _ = self.span(addr, n, allowed)
        return self.raw[off:off+n]

    def exact(self, addr, wanted, allowed, context):
        require(self.get(addr, len(wanted), allowed) == wanted, f'{context} at {addr:#x}')

    def text(self, addr, wanted, context):
        self.exact(addr, wanted, TEXT, context)

    def string(self, addr):
        off, left = self.span(addr, 1, DATA)
        end = self.raw.find(b'\0', off, off+left)
        require(end > off, f'no nonempty NUL-terminated string at {addr:#x}')
        return self.raw[off:end].decode('ascii')

    def call(self, at, target, context):
        self.text(at, rel32(at, target), context)


def check_scope(im, scope, map_row, typ, selectors):
    mp, ty, nameptr = a(map_row, 'map_va'), a(typ, 'type_va'), a(typ, 'name_va')
    require(map_row['map_anchor'] == typ['type'] == scope, 'map/type spelling mismatch')
    im.exact(ty+12, u32(nameptr), DATA, 'tp_name cell')
    require(im.string(nameptr) == scope, 'tp_name spelling')
    require(selectors, 'no own-map type selector')
    for row in selectors:
        require(row['type'] == scope and a(row, 'type_va') == ty and a(row, 'map_va') == mp, 'wrong type/map association')
        op = row['operation']
        require(op in ('get','set'), 'unknown selector direction')
        cell = ty + (0x48 if op == 'get' else 0x4c)
        require(cell == a(row, 'slot_cell_va'), 'type selector cell identity')
        im.exact(cell, u32(a(row,'wrapper_va')), DATA, 'type selector wrapper')
        im.text(a(row,'map_load_va'), b'\xb9' + u32(mp), 'selector map literal')
    init, ctor = a(map_row,'initializer_va'), a(map_row,'constructor_va')
    im.exact(a(map_row,'crt_cell_va'), u32(init), DATA, 'CRT cell')
    im.text(init, b'\xb9'+u32(mp), 'initializer map literal')
    im.call(init+5, ctor, 'initializer-to-constructor reference')


def check_key(im, r, m, symbols=SHO):
    mp, writer = a(r,'map_va'), a(r,'writer_va')
    nameptr, push, ctor = a(r,'name_va'), a(r,'key_push_va'), a(r,'key_ctor_call_va')
    receiver, insert = a(r,'map_load_va'), a(r,'insert_call_va')
    require((r['map_anchor'], mp, r['pair_kind'], a(r,'insert_target_va')) ==
            (m['map_anchor'], a(m,'map_va'), m['pair_kind'], a(m,'insert_va')), 'map/kernel identity')
    require(writer <= push < ctor < receiver < insert, 'registration field order')
    im.call(a(r,'writer_call_va'), writer, 'constructor-to-writer reference')
    require(im.string(nameptr) == r['name'], 'key spelling')
    im.text(push, b'\x68'+u32(nameptr), 'key literal')
    # Record-address witness directly after the key literal, relative to the pre-constructor frame.
    keyref = im.get(push+5, 4, TEXT)
    require(keyref[:3] == b'\x8d\x4c\x24', 'string key record address')
    im.text(ctor, b'\xff\x15'+u32(symbols.string_iat), 'key constructor IAT literal')
    im.text(receiver, b'\xb9'+u32(mp), 'writer map identity')
    im.call(insert, a(m,'insert_va'), 'insertion reference')
    kind = r['registry_class']
    if kind == 'no_duplicate_name_witness':
        require(not r['name_helper_call_va'], 'unexpected duplicate-list witness')
    else:
        require(kind in ('attribute_registry','method_registry'), 'unknown name list class')
        at = a(r,'name_helper_call_va')
        require(at > insert, 'name list outside registration')
        im.text(at-10, b'\x68'+u32(nameptr)+b'\xb9'+u32(mp+40), 'name list key and separate list receiver')
        im.call(at, symbols.attribute_list if kind=='attribute_registry' else symbols.method_list, 'name list helper')
    return keyref[3]


def check_pair(im, r, key_disp):
    kind = r['pair_kind']
    require(kind in (ADJUSTED, PLAIN), 'unsupported pair layout')
    adjusted = kind == ADJUSTED
    # These W22 record layouts are offsets into the insertion record, NOT members of a live receiver.
    first, step = (32, 8) if adjusted else (28, 4)
    ctor, mapload = a(r,'key_ctor_call_va'), a(r,'map_load_va')
    literals, copies = [], bytearray()
    for index, role in enumerate(('getter','setter')):
        target, lit, store = (a(r,role+suffix) for suffix in ('_va','_literal_va','_pair_store_va'))
        require(a(r,'writer_va') <= lit < ctor < store < mapload, 'pair witness order')
        literal = im.get(lit, 5, TEXT)
        require(0xb8 <= literal[0] <= 0xbf and literal[1:] == u32(target), role+' target literal')
        im.span(target, 1, TEXT)  # Span is necessary evidence only. Deliberately no owner or entry inference.
        store_bytes = im.get(store, 4, TEXT)
        require(store_bytes[0] == 0x89 and store_bytes[1]&0xc7 == 0x44 and store_bytes[2] == 0x24 and
                store_bytes[3] == key_disp-4+first+index*step, role+' record field store')
        src, saved = literal[0]-0xb8, (store_bytes[1]>>3)&7
        require(saved in (3,5,6,7), role+' non-preserved record source')
        if adjusted:
            copies.extend((0x8b, 0xc0+8*saved+src))
        else:
            require(src == saved, 'plain record register mismatch')
        literals.append((role,target,lit))
    if adjusted:
        lo = max(l[2]+5 for l in literals)
        # Compare the paired literal-copy byte string in the narrow, registered prefix.
        # W22 separately fixes its field identity in the anchored/refused receipt tuple.
        require(0 < ctor-lo <= 64 and im.get(lo,ctor-lo,TEXT).count(copies) == 1, 'adjusted record literal copies')
    return literals


def setter_role(im, r, symbols=SHO):
    start = a(r,'setter_va')
    prefix = im.get(start,14,TEXT)
    diag = None
    if (prefix[:2] == b'\x8b\x41' and prefix[2] in (4,8) and
            prefix[3:] == b'\x8b\x48\x0c\x8b\x15'+u32(symbols.diag_type_cell)+b'\x51\x68'):
        ptr = int.from_bytes(im.get(start+14,4,TEXT),'little')
        message = im.string(ptr)
        if message.startswith('Sorry, ') and message.endswith(' in %s is read-only'):
            diag = ptr
    if r['setter_evidence'] == 'not_established':
        require(diag is None and not r['diagnostic_va'], 'unexpected diagnostic witness')
        return 'setter'
    require(r['setter_evidence'] == 'read_only_diagnostic' and diag == a(r,'diagnostic_va'), 'missing exact diagnostic witness')
    return 'setter_diagnostic'


def method(im, r, symbols=SHO):
    fields = ('method_creator_call_va','methoddef_va','native_name','method_flags','method_va')
    if r['registry_class'] != 'method_registry':
        require(not any(r[k] for k in fields), 'non-method row has descriptor evidence')
        return None
    require(all(r[k] for k in fields), 'incomplete method evidence')
    getter, maker, desc, dest = (a(r,k) for k in ('getter_va','method_creator_call_va','methoddef_va','method_va'))
    # In both W1 wrapper shapes the documented creator call immediately follows the descriptor literal.
    prefix_size = maker-5-getter
    prefixes = (bytes.fromhex('6a0051'), bytes.fromhex('85c974148d41046a0050'))
    require(prefix_size in {len(x) for x in prefixes} and im.get(getter,prefix_size,TEXT) in prefixes, 'getter-to-method creator prefix')
    im.text(maker-5, b'\x68'+u32(desc), 'descriptor reference, not function entry')
    im.call(maker, symbols.method_creator, 'descriptor creator reference')
    data = im.get(desc,16,DATA)
    nameptr, callback, flags = unpack_from('<III',data)
    require(im.string(nameptr) == r['native_name'], 'native descriptor spelling')
    require(callback == dest and flags == a(r,'method_flags'), 'method descriptor target/flags')
    im.span(dest,1,TEXT)
    return 'method', dest, desc


def historical(root):
    # These are frozen W22 registration-role receipts, NOT active C++ ownership evidence.
    receipts = {}
    for file, default in [('anchors.tsv','w22_corroborated'), ('refusals.tsv',None)]:
        for _, r in parse_tsv(pinned(root,W22+file)):
            key = (a(r,'entry'), r['role'], a(r,'witness'), a(r,'owner'))
            reason = default or r['reason']
            require(key not in receipts and reason in ('w22_corroborated','existing_owner','missing_map_role_selector'), 'ambiguous W22 receipt')
            receipts[key] = (reason, None if default else (a(r,'map_va'),r['name']))
    return receipts


def consume(receipts, target, role, witness, writer, map_va, name):
    key = (target,role,witness,writer)
    require(key in receipts, 'unmatched W22 exact writer/role/target/literal tuple')
    reason, identity = receipts[key]
    require(identity is None or identity == (map_va,name), 'W22 refusal map/key identity')
    del receipts[key]
    return reason


def label(line, r, role, target, witness):
    return ('members', str(line), r['map_anchor'], r['name'], role, hex(target), hex(witness))


def derive(root):
    im = Image.pe32(pinned(root,IMAGE))
    maps = {a(v,'map_va'): v for _,v in parse_tsv(pinned(root,W22+'maps.tsv'))}
    types = {v['type']: v for _,v in parse_tsv(pinned(root,W1+'types.tsv'))}
    selectors = defaultdict(list)
    for _, r in parse_tsv(pinned(root,W1+'dispatch.tsv')):
        if r['map_va']:
            selectors[r['type'],a(r,'map_va')].append(r)
    for mp,m in maps.items():
        scope = m['map_anchor']
        check_scope(im, scope, m, types[scope], selectors[scope,mp])
    receipts = historical(root)
    labels, held, no_method, members = [], [], [], list(parse_tsv(pinned(root,W1+'members.tsv')))
    historical_counts, writer_calls = Counter(), defaultdict(set)
    for line, r in members:
        try:
            mp, writer = a(r,'map_va'), a(r,'writer_va')
            writer_calls[mp].add((a(r,'writer_call_va'),writer))
            kd = check_key(im, r, maps[mp])
            emitted = []
            for role,target,lit in check_pair(im, r, kd):
                reason = consume(receipts,target,role,lit,writer,mp,r['name'])
                historical_counts[reason] += 1
                row = label(line,r,setter_role(im,r) if role=='setter' else role,target,lit)
                if reason == 'missing_map_role_selector':
                    held.append((*row,reason))
                emitted.append(row)
            bound = method(im,r)
            if bound is not None:
                emitted.append(label(line,r,*bound))
            else:
                no_method.append(('members',str(line),r['map_anchor'],r['name'],r['registry_class'],'method','no_methoddef_or_native_method_target'))
            labels.extend(sorted(emitted, key=lambda v:v[4]))
        except (Invalid,KeyError) as e:
            raise Invalid(f'members:{line} {r["map_anchor"]}.{r["name"]}: {e}') from e
    require(not receipts and writer_calls.keys() == maps.keys(), 'unmatched W22 maps/role receipts')
    for mp, calls in writer_calls.items():
        ctor = a(maps[mp],'constructor_va')
        require(len(calls)==len({w for _,w in calls}), 'writer assigned multiple constructor references')
        for i,(site,writer) in enumerate(sorted(calls)):
            require(site == ctor+80+5*i, 'writer reference outside evidenced constructor chain')
    counts = Counter(row[4] for row in labels)
    stats = (f'{len(members)} member keys; {len(maps)} maps; {sum(map(len,writer_calls.values()))} writer references; '
             f'{len(labels)} labels on {len({r[5] for r in labels})} distinct targets; roles {dict(sorted(counts.items()))}; '
             f'W22 accessors {dict(sorted(historical_counts.items()))}; {len(held)} selector holds retained as registration literals only')
    return output_table(LABEL_HEADER, labels), output_table(HOLD_HEADER, held), output_table(NO_METHOD_HEADER,no_method), stats


def same(expected, actual):
    require(expected == actual, 'verification failed: not the exact canonical member projection')


def create(path, data):
    with path.open('xb') as f:
        f.write(data)


def coverage(root, labels, held, location_path, sample_lines):
    # This projection uses the reviewed W39 navigation receipt. Do not derive or promote a target by proximity.
    loc = {a(v,'target'):v for _,v in parse_tsv(seal(location_path.read_bytes(),LOCATION_PIN,'W39 locations'))}
    manifest = json.loads(pinned(root,W37+'generated.json'))['files']
    def generated(path):
        return seal((root/W37/path).read_bytes(),manifest[path],path)
    gaps = [(a(v,'start'),a(v,'end_exclusive')) for _,v in parse_tsv(generated('gaps.tsv'))]
    entries, spans = {}, []
    for _,v in parse_tsv(pinned(root,OWNERS)):
        t = a(v,'entry_va')
        entries[t] = 'thunk' if v['thunk']=='1' else 'entry'
        for interval in v['inclusive_ranges'].split(';'):
            lo,hi = (int(x,16) for x in interval.split('-'))
            spans.append((lo,hi+1))
    spans.sort()
    def index(intervals):
        require(all(start < end for start,end in intervals) and all(r[1] <= s[0] for r,s in zip(intervals,intervals[1:])), 'ambiguous interval set')
        return [r[0] for r in intervals]
    gstarts, ostarts = index(gaps), index(spans)
    def containing(intervals,starts,t):
        i = bisect_right(starts,t)-1
        return intervals[i] if i>=0 and t<intervals[i][1] else None
    labels_by_role, uniques = Counter(),defaultdict(set)
    held_status = Counter(loc[a(v,'target')]['status'] for _,v in parse_tsv(held))
    samples, cases, seen_lines = [],defaultdict(dict),set()
    for _,v in parse_tsv(labels):
        t,line = a(v,'target'),int(v['line']); site = loc[t]
        gap, owner = containing(gaps,gstarts,t), containing(spans,ostarts,t)
        status = entries.get(t) or ('interior' if owner else 'gap' if gap else 'unowned')
        require(status == site['status'] and (site['owner']==hex(t) if t in entries else not site['owner']), 'W22 exact ownership vs W39 receipt')
        require((not site['band'] and not site['line']) if gap else bool(site['band'] and site['line']), 'gap/case location mismatch')
        labels_by_role[v['role'],status] += 1
        uniques[v['role'],status].add(t)
        if line in sample_lines:
            seen_lines.add(line)
            if not gap:
                cases[site['band']][int(site['line'])] = (t,status)
            destination = f"[{hex(gap[0])},{hex(gap[1])})" if gap else f"{site['band']}:{site['line']}"
            samples.append(f"members:{line} {v['scope']}.{v['name']} {v['role']} {v['witness']} -> {hex(t)} {status} {destination}")
    require(seen_lines==set(sample_lines), 'unknown requested member source line')
    for band, chosen in cases.items():
        block, confirmed = b'',set()
        for n, row in enumerate(BytesIO(generated(band)),1):
            if row.startswith(b'Transfer '):
                block = row.split(b'(',1)[0].split(b' ')[-1]
            if n in chosen:
                t,status = chosen[n]
                require(row.rstrip(b'\r\n')==f'case {t:#x}:'.encode('ascii'), 'case line mismatch')
                require(block==f'fn_{t:08x}'.encode() if status=='entry' else block.startswith(b'orphan_'), 'wrong C++ case block')
            if n-1 in chosen:
                t,_ = chosen[n-1]
                require(row.startswith(f'// guest {t:#x} size='.encode('ascii')), 'case marker mismatch')
                confirmed.add(n-1)
                if confirmed==chosen.keys():
                    break
        require(confirmed==chosen.keys(), 'missing selected case/marker')
    print('role / W37 status: records, distinct targets')
    for key,count in sorted(labels_by_role.items()):
        print(*key,count,len(uniques[key]))
    print('held-selector statuses:',dict(held_status))
    for row in samples:
        print(row)


def controls():
    # Entirely invented byte/metadata fixture. No PE, source table, instruction engine or target file used.
    symbols = Symbols(0x4310,0x1930,0x1910,0x1920,0x4320)
    raw = bytearray(0x1400)
    sections = [('.text',0x1000,0x1000,0), ('.data',0x4000,0x400,0x1000)]
    im = Image(raw,sections)
    def put(addr, value):
        off, _ = im.span(addr,len(value),TEXT|DATA)
        raw[off:off+len(value)] = value
    def pointer(addr,value):
        put(addr,u32(value))
    put(0x4300,b'PaperType\0'); put(0x4340,b'rotateAlias\0'); put(0x4360,b'nativeSpindle\0')
    put(0x4380,b'Sorry, the demo attribute in %s is read-only\0')
    pointer(0x400c,0x4300); pointer(0x4048,0x1800); put(0x1810,b'\xb9'+u32(0x6550))
    pointer(0x41c0,0x1010); put(0x1010,b'\xb9'+u32(0x6550)+rel32(0x1015,0x1100))
    put(0x1150,rel32(0x1150,0x1200)); put(0x1220,b'\x68'+u32(0x4340)+bytes.fromhex('8d4c2420'))
    put(0x1205,b'\xb8'+u32(0x1550)); put(0x120d,b'\xba'+u32(0x1500)); put(0x1230,bytes.fromhex('8bfa8be8'))
    put(0x1240,b'\xff\x15'+u32(symbols.string_iat)); put(0x1246,bytes.fromhex('897c243c')); put(0x124e,bytes.fromhex('896c2444'))
    put(0x1260,b'\xb9'+u32(0x6550)); put(0x1268,rel32(0x1268,0x1888))
    put(0x1276,b'\x68'+u32(0x4340)+b'\xb9'+u32(0x6578)+rel32(0x1280,symbols.method_list))
    put(0x1500,bytes.fromhex('6a005168')+u32(0x4180)+rel32(0x1508,symbols.method_creator))
    put(0x1550,bytes.fromhex('8b41088b480c8b15')+u32(symbols.diag_type_cell)+b'\x51\x68'+u32(0x4380))
    put(0x4180,u32(0x4360)+u32(0x1610)+u32(3)+u32(0))
    m = dict(map_anchor='PaperType',map_va='0x6550',pair_kind=ADJUSTED,crt_cell_va='0x41c0',
             initializer_va='0x1010',constructor_va='0x1100',insert_va='0x1888')
    t = dict(type='PaperType',type_va='0x4000',name_va='0x4300')
    sel = dict(type='PaperType',type_va='0x4000',map_va='0x6550',operation='get',slot_cell_va='0x4048',
               wrapper_va='0x1800',map_load_va='0x1810')
    r = dict(map_anchor='PaperType',name='rotateAlias',map_va='0x6550',pair_kind=ADJUSTED,writer_va='0x1200',
             writer_call_va='0x1150',key_push_va='0x1220',key_ctor_call_va='0x1240',name_va='0x4340',
             map_load_va='0x1260',insert_call_va='0x1268',insert_target_va='0x1888',registry_class='method_registry',
             name_helper_call_va='0x1280',getter_literal_va='0x120d',setter_literal_va='0x1205',getter_va='0x1500',
             setter_va='0x1550',getter_pair_store_va='0x1246',setter_pair_store_va='0x124e',
             setter_evidence='read_only_diagnostic',diagnostic_va='0x4380',method_creator_call_va='0x1508',
             methoddef_va='0x4180',method_va='0x1610',method_flags='0x3',native_name='nativeSpindle')
    def scope(trow=t, path=sel, mrow=m):
        return check_scope(im,'PaperType',mrow,trow,[path])
    def key(row=r):
        return check_key(im,row,m,symbols)
    def pair(row=r,disp=32):
        return check_pair(im,row,disp)
    def diag(row=r):
        return setter_role(im,row,symbols)
    def bound(row=r):
        return method(im,row,symbols)
    scope(); require(key()==32, 'synthetic key record mismatch')
    require(pair()==[('getter',0x1500,0x120d),('setter',0x1550,0x1205)],'synthetic accessor aliases')
    require(diag()=='setter_diagnostic' and diag(dict(r,setter_va='0x1640',setter_evidence='not_established',diagnostic_va=''))=='setter','synthetic setter roles')
    require(bound()==('method',0x1610,0x4180),'synthetic descriptor alias')
    passing=[]
    def reject(name, action):
        try:
            action()
        except Invalid:
            passing.append(name)
        else:
            raise Invalid('negative unexpectedly accepted: '+name)
    reject('shortened key',lambda:key(dict(r,name='rotate')))
    reject('suffix pointer',lambda:key(dict(r,name='Alias',name_va='0x4346')))
    reject('wrong map anchor',lambda:key(dict(r,map_anchor='LiveClass')))
    reject('unrelated initializer',lambda:scope(mrow=dict(m,initializer_va='0x1015')))
    reject('scope agrees only textually',lambda:scope(trow=dict(t,type_va='0x4004')))
    reject('wrong type member cell',lambda:scope(path=dict(sel,operation='set')))
    reject('missing own-map scope witness',lambda:check_scope(im,'PaperType',m,t,[]))
    reject('wrong name-list class',lambda:key(dict(r,registry_class='attribute_registry')))
    reject('insertion retarget',lambda:key(dict(r,insert_target_va='0x1889')))
    reject('wrong constructor writer site',lambda:key(dict(r,writer_call_va='0x1151')))
    reject('getter taken from setter',lambda:pair(dict(r,getter_va=r['setter_va'])))
    reject('changed witness offcut',lambda:pair(dict(r,getter_literal_va='0x120e')))
    reject('whole getter falsely sourced from setter',lambda:pair(dict(r,getter_va=r['setter_va'],getter_literal_va=r['setter_literal_va'],getter_pair_store_va=r['setter_pair_store_va'])))
    reject('paired store targets wrong key record',lambda:pair(disp=36))
    reject('wrong pair layout',lambda:pair(dict(r,pair_kind=PLAIN)))
    put(0x1230,bytes.fromhex('8bda8be8')); reject('incorrect adjusted carrier pair',pair);put(0x1230,bytes.fromhex('8bfa8be8'))
    reject('lost read-only role',lambda:diag(dict(r,setter_evidence='not_established',diagnostic_va='')))
    reject('diagnostic points to native name',lambda:diag(dict(r,diagnostic_va='0x4360')))
    put(0x4380,b'Other: demonstration diagnostic\0');reject('non-read-only message',diag)
    reject('callback instead of getter',lambda:bound(dict(r,getter_va=r['method_va'])))
    reject('method target is registration getter',lambda:bound(dict(r,method_va=r['getter_va'])))
    reject('method witness is target cell not descriptor',lambda:bound(dict(r,methoddef_va='0x4184')))
    reject('native spelling normalized to public alias',lambda:bound(dict(r,native_name=r['name'])))
    reject('method flags mismatch',lambda:bound(dict(r,method_flags='0x1')))
    reject('other creator reference',lambda:bound(dict(r,method_creator_call_va='0x1509')))
    reject('non-method attached to descriptor',lambda:bound(dict(r,registry_class='attribute_registry')))
    reject('method record missing native target',lambda:bound(dict(r,method_va='')))
    absent = dict(r,registry_class='attribute_registry',method_va='',method_flags='',methoddef_va='',native_name='',method_creator_call_va='')
    require(bound(absent) is None,'invented optional method absence')
    reject('partial method fields on non-method record',lambda:bound(dict(absent,methoddef_va='0x4180')))
    put(0x4184,u32(0x4180)); reject('data treated as method code',lambda:bound(dict(r,method_va='0x4180')))
    # Independent plain record: literals are in preserved registers and address different record fields.
    put(0x1205,b'\xbb'+u32(0x1550)); put(0x120d,b'\xbf'+u32(0x1500))
    put(0x1246,bytes.fromhex('897c2438')); put(0x124e,bytes.fromhex('895c243c')); plain = dict(r,pair_kind=PLAIN)
    require(pair(plain)==[('getter',0x1500,0x120d),('setter',0x1550,0x1205)],'synthetic plain record')
    put(0x124e,bytes.fromhex('8974243c')); reject('plain role register substitution',lambda:pair(plain))
    reject('section tail straddle',lambda:im.get(0x43ff,2,DATA))
    # Same numeric target, same role, different key/registration evidence. Holding one must not hold the other.
    hit = (0x1710,'setter',0x1340,0x1300); hold = (0x1710,'setter',0x1350,0x1300)
    receipts = {hit:('w22_corroborated',None),hold:('missing_map_role_selector',(0x6570,'reserved'))}
    reject('refusal borrowed by another key',lambda:consume(receipts,*hold,0x6570,'other'))
    require(consume(receipts,*hold,0x6570,'reserved')=='missing_map_role_selector','synthetic hold')
    reject('duplicate exact role receipt',lambda:consume(receipts,*hold,0x6570,'reserved'))
    require(consume(receipts,*hit,0x6580,'independent')=='w22_corroborated' and not receipts,'synthetic separate alias')
    records=[label(n,r,'method',0x1610,0x4180) for n in (12,30)]
    wire=output_table(LABEL_HEADER,records)
    reject('canonical alias removed',lambda:same(wire,output_table(LABEL_HEADER,records[:1])))
    reject('line indexes renumbered',lambda:same(wire,wire.replace(b'\t30\t',b'\t13\t')))
    reject('space-padded pointer',lambda:same(wire,wire.replace(b'0x1610',b'0x001610')))
    reject('CRLF output',lambda:same(wire,wire.replace(b'\n',b'\r\n')))
    reject('stale input pin',lambda:seal(b'new',sha256(b'old').hexdigest(),'invented'))
    print(f'{len(passing)} invented negative controls rejected: '+', '.join(passing))


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root', type=Path, default=Path('.'))
    ap.add_argument('--emit', type=Path, metavar='NEW_PATH')
    ap.add_argument('--verify', type=Path, metavar='LABELS_PATH')
    ap.add_argument('--emit-held', type=Path, metavar='NEW_PATH')
    ap.add_argument('--emit-no-method', type=Path, metavar='NEW_PATH', help='physical source records lacking a descriptor-backed method label')
    ap.add_argument('--locations', type=Path, help='optional sealed W39 locations receipt; verify per-role W22/W37 coverage')
    ap.add_argument('--sample-lines', nargs='*', type=int, default=[], metavar='MEMBER_LINE', help='with --locations, check selected case/marker lines in sealed W37 bands')
    ap.add_argument('--controls-only', action='store_true', help='use only invented in-memory byte/metadata fixtures')
    args = ap.parse_args()
    try:
        if args.controls_only:
            require(not (args.emit or args.verify or args.emit_held or args.emit_no_method or args.locations or args.sample_lines), 'controls-only does not accept real evidence arguments')
            controls()
            return 0
        require(args.locations or not args.sample_lines, 'sample-lines needs --locations')
        labels, held, no_method, stats = derive(args.root)
        if args.locations:
            coverage(args.root,labels,held,args.locations,args.sample_lines)
        if args.verify:
            same(labels,args.verify.read_bytes())
        if args.emit:
            create(args.emit,labels)
        if args.emit_held:
            create(args.emit_held,held)
        if args.emit_no_method:
            create(args.emit_no_method,no_method)
        print(stats)
        print('labels SHA-256',sha256(labels).hexdigest())
        print('held-selector subset SHA-256',sha256(held).hexdigest())
        print('no descriptor-backed method subset SHA-256',sha256(no_method).hexdigest())
        return 0
    except (OSError,ValueError,KeyError) as e:
        print('check_members:',e,file=sys.stderr)
        return 1


if __name__ == '__main__':
    sys.exit(main())
