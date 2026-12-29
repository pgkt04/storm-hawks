"""W40 EntryName: static registration proof. Never loads candidate code.

--discover writes evidence only beside this checker. Ordinary mode checks an
independently pinned manifest (possibly empty); a match confers no authority.
"""
import argparse
from collections import Counter, defaultdict
import csv
import gzip
from hashlib import sha256
from io import StringIO
import json
from pathlib import Path
import re
from struct import unpack_from
import sys

W1 = 'runs/sho-wave1-913311e/output/'
W13 = 'runs/sho-methods-913311e/'
W22 = 'runs/sho-script-owners-913311e/'
W39 = 'runs/sho-source-labels-913311e/'
LISTING = W22 + 'export/indexed/sho.text.jsonl.gz'
IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
BASE = 0x400000
REG = 0x65a6a0
S = '8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26'
C = '6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64'
I = '808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5'
PINS = {
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    W1+'BindingIndex/bindings_ext.tsv': 'bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8',
    W1+'CrtRoots/table.tsv': 'e687e2809b9ac1431a5c442eb3d17b0fcbefd21796fbdfe64c26dba9e7c3d16f',
    W1+'ApiReach/sites.tsv': 'b313d0ca620b4f226c654c17243918afa2a086c8b17c49c24713626db5195627',
    W13+'proposed.tsv': '01e2e89e5fa53140d91c05e735727f63cd324fa6e1d892e65b498779528ab1e1',
    W13+'checks/trial/verified-owners.json': '6cd0a888d82597b621354321bb849f9c93be9cd54b3c6ddc9260d083df85a4db',
    W13+'checks/trial/evidence-geometry.json': '434925f402dab1f2d5e56561f6dfac4e67657ae4aef99c939c4375e733ab2c11',
    W13+'approved/checks/verified-owners.json': '5151be54ddce1330960c0d33082ed686c070a6e65f508b8f158a45b5a663c6ec',
    W22+'output/BodyProof/holds.tsv': 'fb750b92bc751cbb062e738b46d26b6f8ee8bf74200945dbbd3c46201b1eb783',
    W22+'output/BodyProof/extents.tsv': 'bd7446941a54b19b223b8a5b92eb370f4407ae147353503d336ee8ff1834577e',
    W22+'output/ExposureGate/holds.tsv': '2e1a42d9f1ea51104233e42f7ad57d2cf44ea2d30d085873fcdb88902cdeb149',
    W22+'export/functions.tsv': '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    W22+'export/repair.json': '994e8b02d9edd0d809dff16eacdde0218b1c7a52251a51bc8663ad0605de34b9',
    W22+'proposed.tsv': '7661256bc2bdfaa731b28d04382c5febfb74b61d5c96310f01e250d2afddf2d0',
    W22+'checks/constructors.tsv': 'feee34e698471ac98f2245678c38608aa89af24c9999eb68bf84d7cdc9896500',
    LISTING: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    LISTING+'.tsv': '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
    LISTING+'.registers.tsv': 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489',
    W39+'labels.tsv': '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27',
    W39+'refs.tsv': '5b5c969e4b1a0d89600544903b4471f695bf1e16907e565018e722033d647b73',
}
SCOPE = {0x41fe40, 0x43d430, 0x44ff10, 0x652000, 0x6521a0, 0x815110}
HEADER = b'entry\tname\tregistration\tslot\tdestination\tranges\n'


def need(ok, msg):
    if not ok:
        raise ValueError(msg)


def pinned(path, digest):
    data = path.read_bytes()
    need(sha256(data).hexdigest() == digest, f'bad seal: {path}')
    return data


def rows(data):
    return csv.DictReader(StringIO(data.decode('ascii')), delimiter='\t')


def num(x):
    return int(x, 16)


def collect(sequence, key):
    out = {}
    for r in sequence:
        k = key(r)
        need(k not in out, f'duplicate {k}')
        out[k] = r
    return out


def require_sections(pe):
    off = unpack_from('<I', pe, 60)[0]
    need(pe[off:off+6] == b'PE\0\0L\x01' and unpack_from('<H', pe, off+24)[0] == 267 and
         unpack_from('<I', pe, off+52)[0] == BASE, 'PE32 identity')
    sections = off+24+unpack_from('<H', pe, off+20)[0]
    expected = [(b'.text', 0x4a27f7, 0x1000, 0x4a3000, 0x60000000),
                (b'.rdata', 0x168d02, 0x4a4000, 0x169000, 0x40000000),
                (b'.data', 0x67b24, 0x60d000, 0x47000, 0xc0000000)]
    for n, (name, vs, rva, size, flags) in enumerate(expected):
        p = sections+n*40
        need(pe[p:p+8].rstrip(b'\0') == name and unpack_from('<IIII', pe, p+8) == (vs,rva,size,rva)
             and unpack_from('<I', pe, p+36)[0] & 0xe0000000 == flags, 'section identity')


def word(pe, va):
    return unpack_from('<I', pe, va-BASE)[0]


def rel(pe, va, opcode):
    need(pe[va-BASE] == opcode, f'wrong transfer byte {va:#x}')
    return va+5+unpack_from('<i', pe, va+1-BASE)[0]


def literal(pe, va, expected):
    value = expected.encode('ascii') + b'\0'
    need(0x8a4000 <= va <= 0xa0cd02-len(value) and pe.startswith(value, va-BASE), 'bad name literal')


def windows(data, wanted):
    # Find every LE32 word, including offcuts and overlaps. Return file offsets,
    # never inferred virtual addresses in headers, padding, .tls or resources.
    hits = defaultdict(list)
    for high in {v >> 16 for v in wanted}:
        key = high.to_bytes(2, 'little')
        at = data.find(key, 2)
        while at != -1:
            value = unpack_from('<I', data, at-2)[0]
            if value in wanted:
                hits[value].append(at-2)
            at = data.find(key, at+1)
    return hits


def run(pe, cell):
    def points(a):
        return 0x8a4000 <= a <= 0xa0cd02-4 and 0x401000 <= word(pe, a) < 0x8a37f7
    a = b = cell
    while points(a-4):
        a -= 4
    while points(b):
        b += 4
    need(0x8a4004 <= a <= cell < b <= 0xa0cd02-4, 'incomplete run delimiters')
    return [hex(a), hex(b), (b-a)//4]


def history(root, get, spans):
    def clear(a, b):
        need(not any(a < hi and lo < b for lo, hi in spans), f'prior range intersects {a:#x}-{b:#x}')
    trial = json.loads(get(W13+'checks/trial/verified-owners.json'))
    final = json.loads(get(W13+'approved/checks/verified-owners.json'))
    geometry = json.loads(get(W13+'checks/trial/evidence-geometry.json'))['records']
    repair = json.loads(get(W22+'export/repair.json'))
    review = repair['method_review']
    held = {k: v['hold'] for k,v in geometry.items() if v['hold']}
    need(set(trial['added_entries']) == set(geometry) == {r['entry'] for r in rows(get(W13+'proposed.tsv'))}
         and len(geometry) == 66 and set(final['added_entries']) == set(geometry)-set(held)
         and set(held) == set(final['skipped_entries']) == {'0x417800','0x41fe50'} and held == review['held']
         and not review['dispatch_authorized'] and not repair['script_review']['dispatch_authorized']
         and trial['sha256']['new'] == review['trial_map'] and final['sha256']['new'] == repair['shutdown_review']['prior_map']
         and repair['functions_sha256'] == PINS[W22+'export/functions.tsv'], 'W13/W22 history')
    for path, report, count in [('export/functions.tsv',trial,34120),('approved/export/functions.tsv',final,34118)]:
        physical = rows(pinned(root/(W13+path),report['sha256']['new']))
        entries = set()
        for item in physical:
            entries.add(hex(num(item['entry_va'])))
            for span in item['inclusive_ranges'].split(';'):
                a,b = map(num,span.split('-'))
                clear(a,b+1)
        need(len(entries) == count and entries.intersection(geometry) == set(report['added_entries']), 'physical W13 owners')
    for v in geometry.values():
        for block in v['components']:
            clear(num(block['start']), num(block['end_exclusive']))
    for path, count in [('proposed.tsv',37), ('output/BodyProof/holds.tsv',443),
                        ('output/BodyProof/extents.tsv',245), ('output/ExposureGate/holds.tsv',643)]:
        table = list(rows(get(W22+path)))
        need(len(table) == count, 'W22 count')
        for r in table:
            a = num(r['entry'])
            clear(a, num(r['end_exclusive']) if 'end_exclusive' in r else a+1)
    old = collect(rows(get(W22+'export/functions.tsv')), lambda r: num(r['entry_va']))
    need(len(old) == 34243 and all(num(k) not in old for k in held), 'retained W13 holds')
    for r in old.values():
        for extent in r['inclusive_ranges'].split(';'):
            a, b = map(num, extent.split('-'))
            clear(a, b+1)
    return old, held


def indexed(get, pcs):
    blob = get(LISTING)
    bands = {a & ~65535 for a in pcs}
    result = {}
    for row in rows(get(LISTING+'.tsv')):
        if num(row['band_va']) not in bands:
            continue
        pos = int(row['file_offset'])
        for line in gzip.decompress(blob[pos:pos+int(row['compressed_bytes'])]).splitlines():
            a = int(line[1:line.index(b',')])
            if a in pcs:
                need(a not in result, 'duplicate typed start')
                result[a] = json.loads(line)[1:]
    need(result.keys() == pcs, 'missing typed rows')
    return result


def registration(pe, entry, binding):
    root = num(binding['registration_va'])
    slot = num(binding['crt_slot_va'])
    start = root-BASE
    need(pe[start:start+36:5] == bytes.fromhex('68 68 68 b9 e8 68 e8 59') and pe[start+36] == 0xc3,
         'initializer shape')
    target, name, module, obj, cleanup = (word(pe, root+i) for i in (1,6,11,16,26))
    need(target == entry and word(pe, slot) == root and slot%4 == 0 and 0x8a4a48 < slot < 0x8a68d0,
         'wrong CRT root or operand')
    literal(pe, name, binding['member'])
    literal(pe, module, binding['module'])
    need(rel(pe, root+20, 0xe8) == REG and rel(pe, root+30, 0xe8) == 0x694c8c, 'wrong registrar/atexit')
    need(obj%4 == 0 and 0xa54000 <= obj <= 0xa74b24-44 and pe[cleanup-BASE] == 0xb9 and
         word(pe, cleanup+1) == obj and rel(pe, cleanup+5, 0xe9) == 0x657370, 'unpaired zero-fill record')
    return root, slot, name, module, obj, cleanup


def typed_root(typed, entry, root, name, module, obj, cleanup):
    sp = ['register',16,4]
    tmp = ['unique',544512,4]
    dec = ['INT_SUB',sp,[sp,['const',4,4]]]
    def store(value):
        return ['STORE',None,[['space','ram',0],sp,value]]
    for offset, value in ((0,entry),(5,name),(10,module),(25,cleanup)):
        need(typed[root+offset] == [5,'PUSH',[
            ['COPY',tmp,[['const',value,4]]], dec, store(tmp)]], 'wrong typed literal')
    for a in (root+15, cleanup):
        need(typed[a] == [5,'MOV',[['COPY',['register',4,4],[['const',obj,4]]]]], 'wrong typed record')
    for a, target in ((root+20,REG),(root+30,0x694c8c)):
        need(typed[a] == [5,'CALL',[dec, store(['const',a+5,4]), ['CALL',None,[['ram',target,4]]]]],
             'wrong typed registrar')
    need(typed[cleanup+5] == [5,'JMP',[['BRANCH',None,[['ram',0x657370,4]]]]], 'wrong typed teardown')


def select(scope, sites, pe):
    found = {}
    for line, binding in scope.items():
        entry = num(binding['target_va'])
        if binding['module'] != 'BigWorld' or entry not in sites or sites[entry][3]:
            continue
        data = pe[entry-BASE:entry-BASE+9]
        if data[0] != 0x8b or data[1] & 0xc7 != 0x44 or data[2:5] != b'\x24\x08\xe9':
            continue
        dest = rel(pe, entry+4, 0xe9)
        if dest >= entry or dest not in sites or sites[dest][3]:
            continue
        need(entry not in found and sites[entry][1:7] == ['4','3','','MOV','native',''] and
             sites[entry+4][1:7] == ['5','1','','JMP','branch',hex(dest)], 'ambiguous entry or listing')
        found[entry] = (line, dest)
    need(found.keys() == SCOPE, 'W39 method scope drift')
    return found


def body(sites, entry, dest):
    # Connected static listing closure, not matched-return or runtime permission.
    reached = set()
    todo = [entry]
    while todo:
        a = todo.pop()
        if a in reached:
            continue
        need(dest <= a < entry+9 and a in sites, 'unlisted successor')
        _, width, _, owner, op, kind, target, reason = sites[a]
        need(not owner and kind in ('branch','native','stop','ret'), 'owner or kind')
        reached.add(a)
        if kind == 'branch':
            todo.append(num(target))
        if kind == 'stop':
            need(op == 'CALL' and reason in ('call-unowned-resume','not-near-direct-call'), 'unresolved transfer')
        if op not in ('JMP','RET'):
            todo.append(a+int(width))
    need(reached == {a for a in sites if dest <= a < entry+9}, 'disconnected listed row')
    spans = []
    for a in sorted(reached):
        end = a+int(sites[a][1])-1
        if spans and a == spans[-1][1]+1:
            spans[-1][1] = end
        else:
            need(not spans or spans[-1][1] < a, 'overlap')
            spans.append([a,end])
    return reached, ';'.join(f'{a:08x}-{b:08x}' for a,b in spans)


def script(line, binding, sources, refs):
    direct, dynamic = [], []
    for n, site in sources.items():
        matches = (site['module'],site['member']) == (binding['module'],binding['member'])
        need(matches == (refs[n]['export_line'] == str(line)), 'script line mismatch')
        if not matches:
            continue
        for source, field in [('extended_target_va','target_va'), ('W0_candidate_va','target_va'),
                              ('registration_va','registration_va'), ('W0_registrar_va','registrar_va'),
                              ('extended_kind','kind'), ('W0_role','kind'), ('tp_new','tp_new')]:
            need(site[source] == binding[field], 'script role mismatch')
        if site['origin'] == 'W0' and site['spelling'] == binding['module']+'.'+binding['member']:
            direct.append(n)
        else:
            need(site['origin'] == 'dynamic_import' and site['spelling'] == '__import__().'+binding['member'],
                 'unconfirmed script spelling')
            dynamic.append(n)
    need(len(direct) == int(binding['direct_script_sites']), 'direct count mismatch')
    return {'direct_lines':direct, 'dynamic_lines':dynamic}


def direct_fields(pe, methods):
    # Unaligned, raw, complete initialized text fields, including unlisted bytes.
    # These are literal comparisons; they need not correspond to instructions.
    expected = {num(m['registration_va'])+20 for m in methods.values()}
    forbidden = SCOPE | {0x6564c0}
    for m in methods.values():
        if num(m['target_va']) in SCOPE:
            reg = num(m['registration_va'])
            forbidden.update([reg,word(pe,reg+26)])
    actual, helpers = set(), set()
    for match in re.compile(b'[\xe8\xe9]').finditer(pe,0x1000,0x4a37f3):
        at = match.start()
        dst = BASE+at+5+unpack_from('<i',pe,at+1)[0]
        need(dst not in forbidden, 'alternate raw relative ingress')
        if dst in (REG,0x6e9610):
            need(pe[at] == 0xe8, 'alternate jump')
            (actual if dst == REG else helpers).add(at+BASE)
    need(actual == expected, 'alternate method installer')
    prefix = pe[0x2564c0:0x2564d1]
    need([a for a in helpers if pe[a-BASE-len(prefix):a-BASE] == prefix] == [0x6564d1], 'alternate init prefix')
    return helpers


def census(raw, methods, helpers):
    # Retain just the candidate bands, method starts and registrar callsites.
    # No source spelling can cause a new row to be decoded or selected.
    wanted = {r['target_va'].encode() for r in methods.values()}
    wanted.update(hex(a).encode() for a in helpers)
    bands = {hex(e >> 12).encode() for e in SCOPE} | {b'0x651',b'0x656',b'0x65a',b'0x687',b'0x694',b'0x696'}
    for r in methods.values():
        if num(r['target_va']) in SCOPE:
            bands.add(r['registration_va'].encode()[:5])
    bands.update([b'0x89c',b'0x89d',b'0x8a1',b'0x8a3'])
    calls, sites = set(), {}
    pos = raw.index(b'\n')+1
    while pos < len(raw):
        stop = raw.index(b'\n', pos)
        if raw[pos:pos+5] in bands or raw[pos:pos+8] in wanted or raw.endswith(b'\t0x65a6a0\t',pos,stop):
            row = raw[pos:stop].decode('ascii').split('\t')
            a = num(row[0])
            sites[a] = row
            if row[6] == hex(REG):
                need(row[4:6] == ['CALL','call'] and num(row[3])+20 == a, 'wrong registrar call role')
                calls.add(a)
        pos = stop+1
    need(len(calls) == len(methods) == 136 and calls == {num(m['registration_va'])+20 for m in methods.values()},
         'unpaired method registrar calls')
    return sites


def check_family(pe, sites, get):
    # Compare the pinned registrar and W1 descriptor layouts as inert bytes.
    # The descriptor's second word is in an unlisted gap; never use as a target.
    need(pe[REG-BASE:REG-BASE+71] == bytes.fromhex(
        '565733ff578bf1e834feffff8b44240c8b4c24148946248b442410897e10897e14897e18897e1c897e20'
        '8946288946045fc706d8ab8c00894e08c7460c010000008bc65ec20c00'), 'method definition bytes')
    need(unpack_from('<6I', pe, 0x8cabd8-BASE) == (0x65a750,0x6564c0,0x65a750,0x657380,0x65a750,0x6573e0)
         and pe[0x2564c0:0x2564da] == bytes.fromhex('68f50300006a008d41048b49246a005051e83a31090083c414c3')
         and not any(0x6564b6 <= a < 0x656560 for a in sites), 'descriptor layout/gap')
    need(sites[0x694bff][5] == 'stop' and sites[0x694bff][7].startswith('import-value:'), 'blocked constructor')
    need(b'0x10ac\t4\tFPUInstructionPointer' in get(LISTING+'.registers.tsv').splitlines(), 'FIP identity')


def current_roles(root, pe, sites, helpers):
    current = root/'runs/sho-string-sentinels-913311e'
    check = json.loads(pinned(current/'checks/constructors.json',
        'a69b71536af0ae25bc3e142c6edb3616821aa3b98cf43266911e42d567a8fb5d'))
    gate = check['dispatch_gate']
    need(check['authorized'] is False and check['sites_sha256'] == S and check['image'] == PINS[IMAGE]
         and gate == {'site':'0x694da1','reason':'offline:crt.constructor_dispatch'}
         and sites[num(gate['site'])][5:] == ['stop','0x69572e',gate['reason']], 'W38 constructor gate')
    roots = collect(rows(pinned(current/'checks/constructors.tsv',
        '1bc9c2fb905f3882a0844921eae3138371b02c566f200457705d0052a85e295e')), lambda r:num(r['slot_va']))
    need(len(roots) == check['roots'] == 1301, 'W38 constructor roots')
    statuses = {hex(a):sites[a][5] if a in sites else 'gap' for a in sorted(helpers)}
    need(Counter(statuses.values()) == {'call':8,'stop':49,'gap':3}, 'helper field census')
    gaps = {0x696532} | (helpers-sites.keys())
    gap_rows = {}
    for row in rows(pinned(current/'generated/gaps.tsv',
            '2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87')):
        lo,hi = num(row['start']),num(row['end_exclusive'])
        for a in gaps:
            if lo <= a and a+(4 if a==0x696532 else 5) <= hi:
                need(sha256(pe[lo-BASE:hi-BASE]).hexdigest() == row['sha256'], 'gap seal')
                gap_rows[hex(a)] = row
    need(len(gap_rows)==len(gaps), 'outside listed gaps')
    return roots,dict(dispatch_gate=gate,helper_fields=statuses,gaps=gap_rows)


def spellings(pe, metadata, methods, sites):
    suffixes = {}
    for e,(n,_,reg,_,name,module,*_) in metadata.items():
        b = methods[n]
        candidates = set()
        for field,ptr in [('member',name),('module',module)]:
            text = b[field].encode('ascii')+b'\0'
            alts = [m.start()+BASE for m in re.compile(re.escape(text)).finditer(pe,0x4a4000,0x60cd02)
                    if m.start()+BASE != ptr]
            if alts:
                suffixes[b[field]] = list(map(hex,alts))
                if field == 'member':
                    need(not windows(pe,set(alts)), 'referenced alternate member spelling')
        for m in methods.values():
            a = num(m['registration_va'])
            p,q = word(pe,a+6),word(pe,a+11)
            if pe.startswith(b['member'].encode()+b'\0',p-BASE) and pe.startswith(b['module'].encode()+b'\0',q-BASE):
                candidates.add(a)
        need(candidates == {reg} and sites[reg][4]=='PUSH', 'alternate registered spelling')
    return suffixes


def anchored(e, root, offsets):
    need(offsets == [root+1-BASE], f'unexpected entry anchors for {e:#x}')


def aliases(pe, hits, lo, hi, except_va, sites):
    evidence = []
    for value in range(lo, hi):
        if value == except_va:
            continue
        for pos in hits.get(value, ()):
            item = {'value':hex(value), 'file':hex(pos), 'listed_start':value in sites}
            if 0x4a4000 <= pos <= 0x60cd02-4 and pos%4 == 0:
                item['aligned_rdata_run'] = run(pe, pos+BASE)
                start, count = unpack_from('<II', pe, 0x592e60)
                if start <= pos+BASE < start+4*count:
                    item['rva_array_index'] = (pos+BASE-start)//4
                    item['rva_plus_image_base'] = hex(value+BASE)
            evidence.append(item)
    return evidence


def derive(root, base):
    def get(path):
        return pinned(root/path, PINS[path])
    pe = get(IMAGE)
    require_sections(pe)
    all_bindings = dict(enumerate(rows(get(W1+'BindingIndex/bindings_ext.tsv')),2))
    methods = {n:r for n,r in all_bindings.items() if r['kind'] == 'method'}
    labels = list(rows(get(W39+'labels.tsv')))
    exports = collect((r for r in labels if r['source']=='exports' and r['role']=='method'), lambda r:int(r['line']))
    need(exports.keys() == methods.keys(), 'W39 method identity')
    for n, m in methods.items():
        label = exports[n]
        need([label[k] for k in ('scope','name','target','witness')] ==
             [m[k] for k in ('module','member','target_va','registration_va')] and
             m['registrar_va'] == hex(REG) and m['name_source'] == 'literal' and m['in_wave0'] == '1', 'W1/W39 mismatch')
    sources = dict(enumerate(rows(get(W1+'ApiReach/sites.tsv')),2))
    refs = collect(rows(get(W39+'refs.tsv')), lambda r:int(r['source_line']))
    need(sources.keys() == refs.keys() and len(refs) == 426, 'source identity')
    constructors = collect(rows(get(W22+'checks/constructors.tsv')), lambda r:num(r['slot_va']))
    crt = collect(rows(get(W1+'CrtRoots/table.tsv')), lambda r:num(r['slot_va']))
    need(list(crt) == list(range(0x8a4a48,0x8a68d0,4)) and not word(pe,0x8a68d0), 'CRT fences')
    for cell,row in crt.items():
        need(word(pe, cell) == num(row['target_va']) and num(row['slot_fileoff']) == cell-BASE, 'CRT table drift')
    helpers = direct_fields(pe,methods)
    sites = census(base, methods, helpers)
    current, family = current_roles(root,pe,sites,helpers)
    check_family(pe, sites, get)
    selected = select(methods, sites, pe)
    metadata, watched, pcs, spans = {}, set(), set(), []
    for entry,(n,dest) in sorted(selected.items()):
        binding = methods[n]
        reg,slot,name,module,obj,cleanup = registration(pe, entry, binding)
        need(num(crt[slot]['target_va']) == reg and num(crt[slot]['target_fileoff']) == reg-BASE and
             [k for k,v in crt.items() if num(v['target_va']) == reg] == [slot], 'nonunique CRT root')
        ctor = constructors[slot]
        need(all(current[slot][key] == ctor[key] for key in ('slot_index','root','class','first_site','call_path')),
             'W38 creator differs from historical record')
        need(num(ctor['root']) == reg and ctor['class'] == 'blocked-after-optional' and
             ctor['call_path'] == f'{reg+30:#x}>0x694c90' and ctor['first_site'] == '0x694bff', 'ctor evidence')
        lo, hi = dest, entry+9
        while pe[lo-BASE-1] == 0xcc:
            lo -= 1
        while pe[hi-BASE] == 0xcc:
            hi += 1
        need(dest-lo <= 15 and hi-entry-9 <= 15, 'outer fence')
        need([r for r in labels if lo <= num(r['target']) < hi] == [exports[n]], 'alias label')
        need([m for m in methods.values() if m['registration_va'] == hex(reg) or m['crt_slot_va'] == hex(slot)] == [binding],
             'duplicate registration')
        spans.append((lo,hi))
        reached, ranges = body(sites,entry,dest)
        pcs.update(reached)
        pcs.update(reg+k for k in (0,5,10,15,20,25,30,35,36))
        pcs.update((cleanup,cleanup+5))
        for first,end in ((lo,hi),(reg,reg+37),(cleanup,cleanup+10),(obj,obj+44),(name,name+len(binding['member'])+1)):
            watched.update(range(first,end))
        metadata[entry] = (n,dest,reg,slot,name,module,obj,cleanup,lo,hi,ranges,reached)
    family['additional_spellings'] = spellings(pe,metadata,methods,sites)
    old, held = history(root, get, spans)
    pcs.update((0x65a6d1,0x65a6d7,0x65a6da))
    typed = indexed(get, pcs)
    for a,witness in [(0x65a6d1,['const',0x8cabd8,4]),(0x65a6d7,['register',4,4]),(0x65a6da,['const',1,4])]:
        size,op,records = typed[a]
        need(op=='MOV' and records[-2]==['COPY',['unique',41728,4],[witness]] and
             records[-1][0]=='STORE' and records[-1][2][-1]==['unique',41728,4], 'method record field')
    for a,(size,op,records) in typed.items():
        need(sites[a][1:3] == [str(size),str(len(records))] and sites[a][4] == op, 'listing/site mismatch')
    hits = windows(pe,watched)
    proposed, details, owned = {}, {}, {}
    for entry, (n,dest,reg,slot,name,module,obj,cleanup,lo,hi,ranges,reached) in metadata.items():
        binding = methods[n]
        for a,length in ((reg,37),(cleanup,10),(REG,71)):
            need(old[a]['inclusive_ranges'] == f'{a:08x}-{a+length-1:08x}' and old[a]['thunk'] == '0', 'owner mismatch')
            need(all(sites[pc][3] == hex(a) for pc in sites if a <= pc < a+length), 'root owner')
        need(sites[cleanup+5][5:7] == ['branch','0x657370'] and sites[reg+30][5:7] == ['call','0x694c8c'],
             'teardown role')
        typed_root(typed,entry,reg,name,module,obj,cleanup)
        anchored(entry,reg,hits[entry])
        for value,expected in ((reg,[slot]),(name,[reg+6]),(obj,[reg+16,cleanup+1]),(cleanup,[reg+26])):
            need(hits[value] == [a-BASE for a in sorted(expected)], 'alternate literal')
        need(not any(hits.get(a) for a in range(obj+1,obj+44)), 'alternate record field')
        extra = aliases(pe,hits,lo,hi,entry,sites)
        root_extra = aliases(pe,hits,reg+1,reg+37,None,sites)
        root_extra += aliases(pe,hits,cleanup+1,cleanup+10,None,sites)
        root_extra += aliases(pe,hits,name+1,name+len(binding['member'])+1,None,sites)
        fip = []
        indirect = []
        for a in sorted(reached):
            if sites[a][7] == 'not-near-direct-call':
                indirect.append(hex(a))
            for op in typed[a][2]:
                if op[1] == ['register',4268,4]:
                    need(op == ['COPY',['register',4268,4],[['const',a,4]]] and op == typed[a][2][0]
                         and typed[a][1] in ('FLD','FSTP'), 'unexpected self metadata')
                    fip.append(hex(a))
        row = f"{entry:#x}\t{binding['member']}\t{reg:#x}\t{slot:#x}\t{dest:#x}\t{ranges}\n".encode('ascii')
        blocked = bool(extra or root_extra or indirect)
        details[hex(entry)] = dict(row=row.decode().rstrip(), export_line=n, script=script(n,binding,sources,refs),
            module=hex(module), name=hex(name), object=hex(obj), cleanup=hex(cleanup), slot_index=(slot-0x8a4a48)//4,
            definition_fields=[hex(obj+i) for i in (4,8,12,16)], root_bytes=pe[reg-BASE:reg-BASE+37].hex(),
            object_literals=[hex(pos+BASE) for pos in hits[obj]], entry_literal=hex(reg+1),
            root_literal=hex(slot), name_literal=hex(reg+6), cleanup_literal=hex(reg+26),
            constructor_class=constructors[slot]['class'], constructor_cut=constructors[slot]['first_site'],
            fence_inclusive_exclusive=[hex(lo),hex(hi)], sites=len(reached), body_aliases=extra,
            root_aliases=root_extra, indirect_stops=indirect, fip_metadata=fip,
            status='hold' if blocked else 'metadata-ceiling')
        if not blocked:
            proposed[entry] = row
            owned[entry] = reached
    evidence = dict(authorization='none', pins=PINS, baseline={'sites':S,'catalog':C,'index':I},
                    method_calls=len(methods), crt_cells=len(crt), raw_windows=len(pe)-3,
                    historical_holds=held, methods=details)
    return proposed, evidence, owned, old, sites, family


def subset(data, choices):
    need(data.startswith(HEADER), 'bad approval header')
    lines = data[len(HEADER):].splitlines(keepends=True)
    index = {v:k for k,v in choices.items()}
    need(all(line in index for line in lines), 'not an exact eligible row')
    selected = [index[line] for line in lines]
    need(selected == sorted(set(selected)), 'repeated or unordered approval')
    return selected


def postcheck(args, selected, choices, old, owned, sites, base):
    actual = pinned(args.owners,args.owners_sha)
    need(actual.startswith(b'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges\n')
         and actual.endswith(b'\n') and b'\r' not in actual and b'\n\n' not in actual, 'owner encoding')
    table = collect(rows(actual), lambda r:num(r['entry_va']))
    need(list(table) == sorted(set(old)|set(selected)) and all(table[a] == r for a,r in old.items()), 'prior owner change')
    expected = sha256()
    pos = 0
    updates = sorted((pc,a) for a in selected for pc in owned[a])
    for a in selected:
        need(table[a] == dict(entry_va=f'{a:08x}',name=f'FUN_{a:08x}',thunk='0',name_source='DEFAULT',
                              body_byte_count=str(sum(int(sites[pc][1]) for pc in owned[a])),
                              inclusive_ranges=choices[a].decode().rstrip().split('\t')[-1]), 'bad joined body')
    for pc, a in updates:
        row = sites[pc].copy()
        at = base.index(('\t'.join(row)+'\n').encode(), pos)
        expected.update(memoryview(base)[pos:at])
        pos = base.index(b'\n',at)+1
        row[3] = hex(a)
        if row[7] == 'call-unowned-resume':
            row[5],row[7] = 'call',''
        expected.update(('\t'.join(row)+'\n').encode())
    expected.update(memoryview(base)[pos:])
    pinned(args.post/'sites.tsv',expected.hexdigest())
    return expected.hexdigest()


def controls():
    a = b'0x20\tred\t0x30\t0x40\t0x10\t00000010-00000028\n'
    b = b'0x70\tblue\t0x80\t0x90\t0x60\t00000060-00000078\n'
    choices = {32:a,112:b}
    need(subset(HEADER,choices)==[] and subset(HEADER+b,choices)==[112] and
         subset(HEADER+a+b,choices)==[32,112], 'proper subsets')
    bad = [a,HEADER+a+a,HEADER+b+a,HEADER+a[:-1],HEADER+a.replace(b'red',b'blue'),
           HEADER+a.replace(b'0x30',b'0x40'),HEADER+a.replace(b'0x20',b'0x10'),
           HEADER+a.replace(b'00000010',b'00000011'),HEADER+a.replace(b'\n',b'\r\n')]
    for value in bad:
        try:
            subset(value,choices)
        except ValueError:
            continue
        raise ValueError('unsafe approval accepted')
    for offset in range(4):
        need(windows(b'X'*offset+b'\x01'*5,{0x01010101})[0x01010101] == [offset,offset+1], 'lost overlap')
    for positions in ([],[7],[5,7]):
        try:
            anchored(0x20, BASE+4, positions)
        except ValueError:
            continue
        raise ValueError('bad literal accepted')
    print('invented: 3 subsets, 9 rejected manifests, 4 overlapping phases, 3 rejected anchors')


def main():
    p = argparse.ArgumentParser(description=__doc__,allow_abbrev=False)
    for flag in ('root','baseline','approved','post','owners'):
        p.add_argument('--'+flag,type=Path)
    for flag in ('baseline-sha','baseline-catalog-sha','baseline-index-sha','approved-sha','owners-sha'):
        p.add_argument('--'+flag)
    p.add_argument('--discover',action='store_true')
    p.add_argument('--controls',action='store_true')
    a = p.parse_args()
    if a.controls:
        need(len(sys.argv)==2, 'standalone controls only')
        return controls()
    need(a.root and a.baseline and (a.baseline_sha,a.baseline_catalog_sha,a.baseline_index_sha)==(S,C,I), 'baseline pins')
    post = (a.post,a.owners,a.owners_sha)
    if a.discover:
        need(a.approved is None and a.approved_sha is None and not any(post), 'discovery cannot approve')
    else:
        need(a.approved and a.approved_sha and (all(post) or all(x is None for x in post)), 'incomplete approval/post')
    pinned(a.baseline.parent/'INDEX.json',I)
    pinned(a.baseline/'generated.json',C)
    base = pinned(a.baseline/'sites.tsv',S)
    choices,evidence,owned,old,sites,family = derive(a.root,base)
    proposal = HEADER+b''.join(choices.values())
    summary = dict(authorization='none',ceiling_sha=sha256(proposal).hexdigest(),
                   methods={a:r['status'] for a,r in evidence['methods'].items()})
    if a.discover:
        out = Path(__file__).parent
        for path,content in [('proposed.tsv',proposal),('evidence.json',(json.dumps(evidence,indent=2,sort_keys=True)+'\n').encode('ascii'))]:
            if (out/path).exists():
                need((out/path).read_bytes()==content,'existing evidence mismatch')
            else:
                with (out/path).open('xb') as f:
                    f.write(content)
        summary['family'] = family
    else:
        selected = subset(pinned(a.approved,a.approved_sha),choices)
        summary['matched'] = list(map(hex,selected))
        if a.post:
            summary['post_sites'] = postcheck(a,selected,choices,old,owned,sites,base)
    print(json.dumps(summary,sort_keys=True))


if __name__ == '__main__':
    try:
        main()
    except (ValueError,OSError,KeyError,IndexError) as exc:
        sys.exit('REFUSED: '+str(exc))
