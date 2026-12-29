"""Inert PE/W22/W31 data census. No client code/import/registration is invoked."""
import argparse
import bisect
import collections
import csv
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct


EXE = 'Storm Hawks Sky Race/dev/game/sho.exe'
W31 = 'runs/sho-mutex-issuance-913311e'
EXPORT = 'runs/sho-script-owners-913311e/export'
INDEXED = EXPORT + '/indexed/sho.text.jsonl.gz'
SITES = 'd053e327ba28f74669b5f51dfae9dae737e50b19aed8de820e90d3eb7e3180e1'
CATALOG = '029c81860c0fd788566b340f67b2407ef1aa8b8536059db3a0f64402e61c1fb6'
PINS = {
    EXE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    W31 + '/INDEX.json': '0c194ceeb50928dd90d82fbbd665d01ba089f5ef8702a2ec912d8cf1e94aad10',
    W31 + '/checks/constructors.tsv': '6464581b25f65b0f1bc26eb34f8963e7b7b2e4160ac04b43574930c2386d0f16',
    W31 + '/checks/constructors.json': 'f978b306a9b9a011670940d35da2b7ac232a9b5ded8c1dabd9326f17d5c0b684',
    EXPORT + '/functions.tsv': '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    INDEXED: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    INDEXED + '.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
}
STEM = '?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@'
Z, EMPTY, DTOR, CSTR = 0x8a4334, 0x8a43b0, 0x8a4338, 0x8a4354
SLOTS = {Z: '??0' + STEM + 'QAE@PBD@Z', EMPTY: '??0' + STEM + 'QAE@XZ',
         DTOR: '??1' + STEM + 'QAE@XZ', CSTR: '?c_str@' + STEM + 'QBEPBDXZ'}
FIRST, LAST, ATEXIT = 0x8a4a48, 0x8a68d0, 0x694c8c
EXTENT = 0x1c
GLOBAL_HEADER = 'pc owner slot object source length exit registration'


def need(v, why):
    if not v:
        raise ValueError(why)


def u(data):
    return int.from_bytes(data, 'little')


def word(n):
    return struct.pack('<I', n)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def pinned(path, digest):
    with path.open('rb') as f:
        need(hashlib.file_digest(f, 'sha256').hexdigest() == digest, f'bad pin: {path}')


class PE:
    def __init__(self, blob):
        self.blob = blob
        pe = u(blob[60:64]); opt = pe + 24
        need(blob[:2] == b'MZ' and blob[pe:pe+4] == b'PE\0\0', 'not PE')
        machine, count = struct.unpack_from('<HH', blob, pe+4)
        need(machine == 0x14c and u(blob[opt:opt+2]) == 0x10b, 'not i386 PE32')
        self.base = u(blob[opt+28:opt+32]); self.sections = {}
        at = opt + u(blob[pe+20:pe+22]); self.dirs = []
        for i in range(count):
            s = at + 40*i
            name, vs, rva, rs, raw = struct.unpack_from('<8sIIII', blob, s)
            self.sections[name.rstrip(b'\0').decode('ascii')] = (self.base+rva, vs, raw, rs, u(blob[s+36:s+40]))
        for i in range(u(blob[opt+92:opt+96])):
            self.dirs.append(struct.unpack_from('<II', blob, opt+96+8*i))

    def region(self, start, size):
        need(size > 0, 'empty span')
        matches = [(name, s) for name, s in self.sections.items() if s[0] <= start and start+size <= s[0]+s[1]]
        need(len(matches) == 1, f'unmapped/split span at {start:#x}')
        return matches[0]

    def bytes(self, start, n):
        _, (va, _, raw, rs, _) = self.region(start, n)
        i = start-va
        need(i+n <= rs, f'not file bytes: {start:#x}')
        return self.blob[raw+i:raw+i+n]

    def z(self, start):
        name, (va, vs, raw, rs, _) = self.region(start, 1)
        pos, end = raw + start-va, raw + min(vs, rs)
        z = self.blob.find(b'\0', pos, end)
        need(z >= pos, f'no bounded terminator at {start:#x}')
        return self.blob[pos:z]

    def imports(self):
        rva, size = self.dirs[1]; iat_rva, iat_size = self.dirs[12]
        need(self.dirs[11] == self.dirs[13] == (0, 0), 'bound/delayed imports')
        out = {}; terminated = False
        for off in range(0, size, 20):
            oft, stamp, forward, name, ft = struct.unpack('<5I', self.bytes(self.base+rva+off,20))
            if not any((oft, stamp, forward, name, ft)):
                terminated = True; break
            dll = self.z(self.base+name).decode('ascii')
            if dll != 'MSVCP80.dll': continue
            need(oft and ft and not stamp and not forward, 'bound or missing lookup table')
            for j in range(0, iat_size, 4):
                slot = self.base+ft+j
                need(iat_rva <= ft+j <= iat_rva+iat_size-4, 'outside IAT')
                val = u(self.bytes(self.base+oft+j,4))
                need(self.bytes(slot,4) == word(val), 'ILT/IAT disagree')
                if not val: break
                if not (val & (1 << 31)):
                    need(slot not in out, 'duplicate IAT slot')
                    out[slot] = (dll, self.z(self.base+val+2).decode('ascii'))
            else: raise ValueError('unterminated IAT')
        need(terminated, 'missing import directory terminator')
        return out


def root_pattern(zslot, empty):
    return re.compile(rb'(?:\x68(?P<src>.{4}))?\xb9(?P<obj>.{4})\xff\x15(?P<iat>' +
                      re.escape(word(zslot)) + b'|' + re.escape(word(empty)) +
                      rb')\x68(?P<exit>.{4})\xe8(?P<rel>.{4})\x59\xc3', re.S)


def root_fields(owner, match, zslot, empty, registrar):
    src = match['src']; slot = u(match['iat']); obj = u(match['obj']); exit_va = u(match['exit'])
    need((slot == zslot and src is not None) or (slot == empty and src is None), 'wrong overload versus push')
    pc = owner + (10 if src is not None else 5); registration = pc + 11
    dest = registration+5+int.from_bytes(match['rel'], 'little', signed=True)
    need(dest == registrar, 'not the registration wrapper')
    return pc, owner, slot, obj, u(src) if src is not None else None, exit_va, registration


def pair_exit(raw, obj, slot):
    need(raw == b'\xb9' + word(obj) + b'\xff\x25' + word(slot), 'wrong receiver or destructor tail')


def disjoint(spans):
    end = 0
    for start, size in sorted(spans):
        need(size > 0 and start >= end and start+size <= 2**32, 'overlapping/wrapping span')
        end = start + size


def data_object(pe, obj):
    name, (va, _, _, rs, rights) = pe.region(obj, EXTENT)
    need(name == '.data' and rights >> 29 == 6 and obj % 4 == 0, 'receiver not aligned writable nonexec data')
    if obj >= va+rs: return 'virtual-zero-tail'
    need(obj+EXTENT <= va+rs, 'object straddles raw/virtual boundary')
    return 'file-backed-zero' if not any(pe.bytes(obj,EXTENT)) else 'file-backed-nonzero'


def source_length(pe, src):
    if src is None: return 0
    name, (_, _, _, _, rights) = pe.region(src, 1)
    need(name == '.rdata' and rights >> 29 == 2, 'source not readonly data')
    return len(pe.z(src))


def hx(n):
    return '' if n is None else hex(n)


def tsv(head, rows):
    buf = io.StringIO(newline=''); w = csv.writer(buf, delimiter='\t', lineterminator='\n'); w.writerow(head.split())
    for row in rows: w.writerow([hx(x) if type(x) is int else x for x in row])
    return buf.getvalue().encode('ascii')


def read_owners(file):
    by_entry = {}
    for row in csv.DictReader(file, delimiter='\t'):
        entry = int(row['entry_va'], 16); runs = []
        for part in row['inclusive_ranges'].split(';'):
            lo, hi = map(lambda x: int(x, 16), part.split('-'))
            runs.append((lo,hi))
        by_entry[entry] = runs
    return by_entry


def refs_in(pe, targets):
    """All unaligned absolute u32 matches in section-backed initialized bytes, not just code xrefs."""
    # Search for the high half before inspecting the four-byte value. Lookahead includes overlaps.
    hi = sorted({word(x)[2:] for x in targets})
    pattern = re.compile(b'(?=(' + b'|'.join(re.escape(x) for x in hi) + b'))')
    for name, (va, vs, raw, rs, _) in pe.sections.items():
        for m in pattern.finditer(pe.blob, raw+2, raw+min(vs, rs)):
            i = m.start()-2; target = u(pe.blob[i:i+4])
            if target in targets: yield va+i-raw, target, name


def typed_immediate(role, ops, addr):
    const = ['const', addr, 4]
    if role in ('this-address','result-address'):
        dst = 4 if role == 'this-address' else 0
        return ops == [['COPY', ['register', dst, 4], [const]]]
    if role != 'push-address' or len(ops) != 3: return False
    tmp = ops[0][1]; sp = ['register', 16, 4]
    return (tmp and tmp[0] == 'unique' and tmp[2] == 4 and ops == [
        ['COPY', tmp, [const]], ['INT_SUB', sp, [sp, ['const', 4, 4]]],
        ['STORE', None, [['space', 'ram', 0], sp, tmp]]])


def touches_ecx(ops):
    return any(space == 'register' and addr < 8 and 4 < addr+width
               for _, out, ins in ops for space, addr, width in ([out] if out else []) + ins)


def memory_operands(row, bases):
    """Direct RAM varnodes with interval intersection, including accesses *starting before* the object."""
    found = set()
    for tag, out, ins in row[3]:
        for mode, nodes in [('write', [out] if out else []), ('read', ins)]:
            for space, addr, width in nodes:
                if space != 'ram' or tag in ('BRANCH', 'CBRANCH', 'CALL', 'RETURN'): continue
                i = bisect.bisect_right(bases, addr-EXTENT)
                while i < len(bases) and bases[i] < addr+width:
                    found.add((bases[i], addr, width, mode)); i += 1
    return found


def main(args):
    root = args.root.resolve(); baseline = (args.baseline or root/W31/'generated').resolve()
    need(args.baseline_sha == SITES and args.baseline_catalog_sha == CATALOG, 'W31 pins required')
    for rel, digest in PINS.items():
        pinned(root/rel, digest)
    pinned(baseline/'sites.tsv', SITES); pinned(baseline/'generated.json', CATALOG)
    sealed = json.loads((root/W31/'INDEX.json').read_text('utf8'))
    crt_json = W31 + '/checks/constructors.json'
    need(sealed['integrity']['checks/constructors.json'] == PINS[crt_json], 'root evidence pin disagreement')
    crt = json.loads((root/crt_json).read_text('utf8'))
    need(crt['authorized'] is False and crt['dispatch_gate']['site'] == '0x694da1' and crt['dispatch_gate']['reason'] == 'offline:crt.constructor_dispatch', 'dispatch gate changed')
    pe = PE((root/EXE).read_bytes()); imports = pe.imports()
    for slot, name in SLOTS.items():
        need(imports.get(slot) == ('MSVCP80.dll', name) and list(imports.values()).count(('MSVCP80.dll', name)) == 1, f'import mismatch {slot:#x}')
    need(pe.region(Z,4)[1][4] >> 29 == 2, 'IAT not readonly')
    with (root/EXPORT/'functions.tsv').open(encoding='ascii') as f: owners = read_owners(f)
    with (root/W31/'checks/constructors.tsv').open(encoding='ascii') as f:
        previous = {int(row['slot_va'],16):row for row in csv.DictReader(f, delimiter='\t')}
    need(pe.bytes(FIRST,4) == pe.bytes(LAST,4) == b'\0'*4, 'root table sentinels')
    root_table = {a:u(pe.bytes(a,4)) for a in range(FIRST+4,LAST,4) if u(pe.bytes(a,4))}
    need(set(previous) == set(root_table) and len(set(root_table.values())) == len(root_table) == crt['roots'] == 1301, 'table mismatch')
    for table, owner in root_table.items():
        prev = previous[table]; need(int(prev['root'],16) == owner and int(prev['slot_index']) == (table-FIRST)//4, 'root/index changed')
    reverse = {v:k for k,v in root_table.items()}; text, vs, raw, rs, flags = pe.sections['.text']
    need(vs <= rs and flags >> 29 == 3, 'invalid text bounds')
    pairs = []; origins = []; spans = []; site_checks = {}; exact = set(); pc_info = {}; unique_exits = set()
    def check(pc, width, owner, op, kind, target='', reason=''):
        site_checks[pc] = (width, hx(owner), op, kind, target, reason)
    for m in root_pattern(Z,EMPTY).finditer(pe.blob, raw, raw+vs):
        o = text + m.start()-raw
        pc, owner, slot, obj, src, ep, reg = root_fields(o,m,Z,EMPTY,ATEXIT)
        need(owner in reverse and owner not in exact and ep not in unique_exits, 'non-root, duplicate owner or closure')
        n = source_length(pe,src); storage = data_object(pe,obj); table = reverse[owner]; prev = previous[table]
        need(owners.get(owner) == [(owner,reg+6)] and owners.get(ep) == [(ep,ep+10)], 'inexact W22 extent')
        pair_exit(pe.bytes(ep,11),obj,DTOR); site_reason = 'import:'+'!'.join(imports[slot]); exact.add(owner); unique_exits.add(ep)
        need(prev['class'] == 'blocked-certain' and int(prev['first_site'],16) == pc and int(prev['first_owner'],16) == owner and prev['first_effect'] == site_reason, 'W31 boundary disagreement')
        if src is not None: check(owner,5,owner,'PUSH','native')
        check(pc-5,5,owner,'MOV','native'); check(pc,6,owner,'CALL','stop',reason=site_reason); check(pc+6,5,owner,'PUSH','native')
        check(reg,5,owner,'CALL','call',hex(ATEXIT)); check(reg+5,1,owner,'POP','native'); check(reg+6,1,owner,'RET','ret')
        check(ep,5,ep,'MOV','native'); check(ep+5,6,ep,'JMP','stop',reason='indirect-or-local-branch')
        origins.append((pc,owner,slot,obj,src,n,ep,reg)); spans.append((obj,EXTENT)); pc_info[obj] = (pc,owner,ep)
        pairs.append((pc,table,(table-FIRST)//4,owner,pe.bytes(owner,reg+7-owner).hex(),obj,obj+EXTENT,storage,ep,ep+5,DTOR,pe.bytes(ep,11).hex(),prev['class']))
    need(len(origins) == 47, 'simple-root census changed'); disjoint(spans); bases = sorted(pc_info)
    rejected = []; exclusions = collections.Counter()
    for table, o in root_table.items():
        if o in exact: continue
        prev = previous[table]; first = prev['first_effect']; fo = prev['first_owner']
        if first in ('import:'+'!'.join(imports[k]) for k in (Z,EMPTY)):
            why = 'same-owner-not-exact' if fo == hex(o) else 'callee-first-not-root-direct'
        else: why = 'different-first-effect-or-closed'
        exclusions[why] += 1; rejected.append((table,o,why,prev['class'],prev['first_site'],fo,first))
    # Bind original typed extent (array constructor and destructor import identities, exact element increment).
    witnesses = {0x44c87c:'8b0d38438a008b15b0438a005152558d78046a1c578928e898892400',
                 0x695247:'8b45e43b45107d138b75088bceff551403750c897508',
                 0x8a32a0:'a138438a00506a046a1c680004a700e8951edfffc3',
                 0x8a32c0:'a138438a00506a036a1c687004a700e8751edfffc3'}
    for pc,s in witnesses.items(): need(pe.bytes(pc,len(s)//2).hex() == s, f'stride witness {pc:#x}')
    # All exact address operands anywhere in mapped file bytes; by-object intersection is checked independently in p-code.
    interior = {b+j:b for b in bases for j in range(EXTENT)}; raw_refs = list(refs_in(pe, interior))
    need(all(sec == '.text' for _,_,sec in raw_refs), 'new address materialization outside text')
    at_imm = {pc:target for pc,target,_ in raw_refs}; need(len(at_imm) == len(raw_refs), 'duplicate raw operand')
    refs = {}; pcode_rows = {}; direct = collections.defaultdict(set); nrows = 0
    # Filter byte lines by numeric RAM/const nodes, before JSON decoding. Direct spans starting out-of-object are not skipped.
    node = re.compile(rb'\["(ram|const)",(\d+),(\d+)\]')
    with gzip.open(root/INDEXED,'rb') as f:
        for line in f:
            nrows += 1
            if b'["ram",' not in line and b'["const",' not in line: continue
            matches = []
            for typ, a, w in node.findall(line):
                addr, width = int(a), int(w)
                if addr in interior or (typ == b'ram' and addr < bases[-1]+EXTENT and bases[0] < addr+width and
                      (i:=bisect.bisect_right(bases, addr-EXTENT)) < len(bases) and bases[i] < addr+width): matches.append((typ,addr,width))
            if not matches: continue
            row = json.loads(line); pc, size, mnemonic, ops = row; fields = memory_operands(row,bases); direct[pc].update(fields)
            for typ,addr,width in set(matches):
                if addr not in interior: continue
                b = interior[addr]; blob = pe.bytes(pc,size); imm_at = [v for v in range(pc,pc+size-3) if at_imm.get(v) == addr]
                need(len(imm_at) == 1, f'ambiguous p-code/operand {pc:#x}')
                if typ == b'ram':
                    need((b,addr,width,'read') in fields or (b,addr,width,'write') in fields, 'non-field RAM operand')
                    role = 'direct-field'
                else:
                    role = {0x68:'push-address',0xb9:'this-address',0xb8:'result-address'}.get(blob[0])
                    need(role and size == 5 and blob[1:] == word(addr) and width == 4 and addr == b and
                         typed_immediate(role, ops, addr), 'unexpected address form')
                need(pc not in refs, 'multiple object operands in one instruction'); refs[pc] = (b,addr,role,imm_at[0],size,mnemonic); pcode_rows[pc] = sha(line)
    need(nrows == 1422697 and set(at_imm) == {x[3] for x in refs.values()}, 'raw/p-code coverage mismatch')
    need(all(pc in refs for pc,ff in direct.items() if ff), 'new crossing field access')
    # Read the sealed site table once; bind widths and roles, and collect exact lexical successors (never path simulation).
    check(0x694c90,5,ATEXIT,'CALL','call','0x694bed'); check(0x694bff,6,0x694bed,'MOV','stop',reason='import-value:MSVCR80.dll!_decode_pointer')
    check(0x694da1,5,0x694ce9,'CALL','stop','0x69572e','offline:crt.constructor_dispatch')
    check(0x694ca3,5,0x694c9e,'CALL','call',hex(ATEXIT))
    check(0x401600,5,0x4014b0,'CALL','call','0x42b310')
    plus_slot = 0x8a4350
    need(imports[plus_slot] == ('MSVCP80.dll', '??$?HDU?$char_traits@D@std@@V?$allocator@D@1@@std@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@ABV10@0@Z'), 'wrong operator overload')
    check(0x4054b1,6,0x405370,'CALL','stop',reason='import:'+'!'.join(imports[plus_slot]))
    check(0x657d6e,6,None,'CALL','stop',reason='import:'+'!'.join(imports[CSTR]))
    check(0x657d7a,5,None,'CALL','stop','0x6ea200','call-unowned-resume')
    check(0x44c893,5,0x44c810,'CALL','call','0x695230')
    getters = {pc for pc,ref in refs.items() if ref[2] == 'result-address'}
    getter_edges = []; ingress = collections.defaultdict(list); checked = set(); refs_site = {}; flows = {}; pending = []; ref_windows = collections.defaultdict(list)
    # Include offcuts, not just addresses that are starts of indexed instructions.
    interiors = {a for _,o,_,_,_,_,ep,r in origins for start,end in ((o,r+6),(ep,ep+10)) for a in range(start+1,end+1)}
    direct_rejections = []; by_owner = {hex(o):o for o in reverse if o not in exact}
    ctor_reason = {'import:'+'!'.join(imports[s]):s for s in (Z,EMPTY)}
    with (baseline/'sites.tsv').open(encoding='ascii') as f:
        f.readline()
        for line in f:
            addr, width, _, owner, op, kind, target, reason = line.rstrip('\r\n').split('\t'); pc = int(addr,16); size = int(width)
            if reason in ctor_reason and owner in by_owner:
                slot = ctor_reason[reason]; owner_int = by_owner[owner]
                need(kind == 'stop' and op == 'CALL' and pe.bytes(pc,size) == b'\xff\x15'+word(slot) and
                     any(lo <= pc and pc+size-1 <= hi for lo,hi in owners[owner_int]), 'direct rejection binding')
                direct_rejections.append((pc,owner_int,reverse[owner_int],slot,previous[reverse[owner_int]]['first_site'],reason))
            if pc in site_checks:
                need((size,owner,op,kind,target,reason) == site_checks[pc], f'W31 row changed at {pc:#x}'); checked.add(pc)
            if target and int(target, 16) in getters: getter_edges.append((pc,int(target,16),kind))
            if target and int(target, 16) in interiors: ingress[int(target,16)].append((pc,kind))
            if pc in refs:
                b,a,role,_,w,m = refs[pc]; need((size,op) == (w,m), 'W22/W31 instruction disagrees'); refs_site[pc] = owner
                if role != 'direct-field': pending.append((pc,owner))
            after = []
            for start,o in pending:
                w = ref_windows[start]; expected = w[-1][0]+w[-1][1] if w else start
                if pc != expected or owner != o:
                    flows[start] = ('owner-or-gap', None,'','',''); continue
                w.append((pc,size,op)); need(len(w) <= 40, 'unreviewed long def-use window')
                if kind != 'native': flows[start] = (kind,pc,op,target,reason)
                else: after.append((start,o))
            pending = after
    need(checked == set(site_checks) and set(refs_site) == set(refs) and not pending, 'missing site/window')
    need(not getter_edges, 'new explicit edge to address getter')
    positions = sorted(refs); cover = collections.defaultdict(set)
    for owner, ranges in owners.items():
        for lo, hi in ranges:
            i = bisect.bisect_left(positions,lo)
            while i < len(positions) and positions[i] <= hi:
                pc = positions[i]; need(pc+refs[pc][4]-1 <= hi, 'owner splits operand instruction'); cover[pc].add(hex(owner)); i += 1
    for pc in positions:
        need(cover[pc] == ({refs_site[pc]} if refs_site[pc] else set()), f'non-unique or inconsistent use owner at {pc:#x}')
    # Syntactic def-use scrutiny: no propagation through a call, indirect branch, join or stack alias.
    mid = {p for start, window in ref_windows.items() if refs[start][2] == 'this-address' for p,_,_ in window[1:-1]}
    scanned = set(); touches = set()
    if mid:
        with gzip.open(root/INDEXED,'rb') as f:
            for line in f:
                p = int(line[1:line.index(b',')]);
                if p not in mid: continue
                scanned.add(p)
                if touches_ecx(json.loads(line)[3]): touches.add(p)
    need(scanned == mid, 'missing ECX def-use instructions')
    need(not ingress, 'new explicit incoming edge to interior of constructor/exit')
    material = []; fields = []; classes = collections.Counter(); per_object = collections.defaultdict(collections.Counter); barrier_counts = collections.Counter()
    for pc,(b,a,role,imm_at,size,op) in sorted(refs.items()):
        if role == 'direct-field':
            for obj, addr, width, mode in sorted(direct[pc]):
                fields.append((pc,refs_site[pc],obj,addr,addr-obj,width,mode,op,pe.bytes(pc,size).hex(),pcode_rows[pc]))
                per_object[obj][mode] += 1
            continue
        kind,end,endop,target,reason = flows[pc]; window = ref_windows[pc]
        leaf = kind+':'+endop; barrier_counts[leaf] += 1
        if role == 'result-address':
            need(end == pc+5 and endop == 'RET' and pe.bytes(end,1) == b'\xc3', 'unexpected return-shaped bytes')
            need(refs_site[pc] == '' and pc not in owners, 'address return gained an owner; review required')
        matclass = 'ctor-this' if pc == pc_info[b][0]-5 else 'exit-this' if pc == pc_info[b][2] else role
        classes[matclass] += 1; per_object[b][matclass] += 1
        intervening = ';'.join(hex(p) for p,_,_ in window[1:-1] if p in touches) if role == 'this-address' else ''
        material.append((pc,refs_site[pc],b,matclass,imm_at,pe.bytes(pc,size).hex(),pcode_rows[pc],intervening,kind,end,endop,target,reason,
                         ';'.join(f'{p:#x}:{pe.bytes(p,n).hex()}' for p,n,_ in window)))
    pointers = list(refs_in(pe,getters)); by_getter = collections.Counter(target for _,target,sec in pointers)
    need(by_getter == {g:1 for g in getters} and all(sec == '.rdata' for _,_,sec in pointers), 'unexpected getter references')
    outputs = {
        'globals.tsv':tsv(GLOBAL_HEADER, sorted(origins)),
        'pairs.tsv':tsv('pc table_slot slot_index owner root_bytes object end_exclusive image_storage exit tail_jmp dtor_slot exit_bytes boundary',sorted(pairs)),
        'field_accesses.tsv':tsv('pc owner object address offset bytes mode instruction encoding indexed_line_sha256',fields),
        'address_uses.tsv':tsv('pc owner object role operand_va encoding indexed_line_sha256 before_barrier_ecx_mentions barrier_kind barrier_pc barrier_op barrier_target barrier_reason lexical_window',material),
        'return_aliases.tsv':tsv('data_va section getter owner object terminal_ret direct_site_edges',((at,sec,target,refs_site[target],refs[target][0],target+5,'none') for at,target,sec in sorted(pointers))),
        'exclusions.tsv':tsv('table_slot root exclusion w31_class first_site first_owner first_effect',rejected),
        'excluded_direct_calls.tsv':tsv('pc owner table_slot slot first_site reason',direct_rejections),
        'lifetimes.tsv':tsv('object ctor_pc exit direct_reads direct_writes ctor_this exit_this other_this push_address result_address closed',
             ((b,pc_info[b][0],pc_info[b][2],*(per_object[b][x] for x in ('read','write','ctor-this','exit-this','this-address','push-address','result-address')),'no') for b in bases))}
    summary = {'schema':1,'pins':{**PINS,'baseline/sites.tsv':SITES,'baseline/generated.json':CATALOG},'evidence_sha256':{k:sha(v) for k,v in outputs.items()},
        'extent':EXTENT,'stride_witnesses':{hex(pc):s for pc,s in witnesses.items()},'import_bindings':{hex(s):'!'.join(imports[s]) for s in SLOTS},
        'roots':len(root_table),'empty_interior_table_slots':(LAST-FIRST)//4-1-len(root_table),'exact':len(origins),'by_slot':dict(collections.Counter(hex(r[2]) for r in origins)),
        'excluded':dict(exclusions),'excluded_direct_ctor_pcs':len(direct_rejections),'excluded_direct_ctor_owners':len({r[1] for r in direct_rejections}),
        'conditional_only':True,'direct_absolute_field_count':len(fields),'address_only':dict(classes),'first_lexical_barriers':dict(barrier_counts),
        'intervening_ecx_touch_pcs':sorted(map(hex,touches)), 'unowned_reference_pcs':sum(not refs_site[p] for p in positions),
        'closed_lifetimes':0,'global_data_grants':0,'static_address_getters':len(getters),'getter_literal_refs':len(pointers),'explicit_transfer_into_pair_interiors':0,
        'pair_does_not_prove':'initializer dispatch, normal ctor return, registrar return, callback invocation, representation, field values, termination in the object, or alias exclusivity'}
    outputs['evidence.json'] = (json.dumps(summary,indent=2,sort_keys=True)+'\n').encode('ascii')
    out = args.artifacts.resolve()
    for name, data in outputs.items():
        if args.emit: (out/name).write_bytes(data)
        else: need((out/name).read_bytes() == data, f'changed result: {name}')
    print(f'{len(origins)} exact; {len(rejected)} excluded; {len(fields)} direct field references; {sum(classes.values())} address uses; zero closed lifetimes/grants')


if __name__ == '__main__':
    a = argparse.ArgumentParser(description=__doc__); a.add_argument('--root',type=Path,required=True)
    a.add_argument('--baseline',type=Path); a.add_argument('--baseline-sha',default=SITES); a.add_argument('--baseline-catalog-sha',default=CATALOG)
    a.add_argument('--artifacts',type=Path,default=Path(__file__).resolve().parent); a.add_argument('--emit',action='store_true',help='write evidence; default compares without writing')
    main(a.parse_args())
