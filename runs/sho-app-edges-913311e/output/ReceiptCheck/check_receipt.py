"""Independent W20 static window evidence. Never import, compile or run input code.

--controls changes individual fields in the already authenticated, inert evidence in
memory; the same structural checks as the positive review must reject each change.
Run from the project root, or pass --root. Output is JSON on stdout.
"""
import argparse
import csv
import gzip
import hashlib
import io
import json
import re
import struct
from dataclasses import dataclass, replace
from pathlib import Path


W6 = 'runs/sho-init-913311e/export/indexed/sho.text.jsonl.gz'
W17 = 'runs/sho-shutdown-913311e/export/functions.tsv'
W20 = 'runs/sho-window-contracts-913311e'
IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
PINS = {
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    W17: '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc',
    W6: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    W6 + '.tsv': '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
    W6 + '.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    W20 + '/INDEX.json': '287953566e07e0acb30d3f7885dfba909a0d9a49a8e5db771d99e2962338304e',
}
CURSOR, CLASS, FIELD = 0x4014fb, 0x401531, 0x401527
SERVICE = {CURSOR: (0x8a4844, 'USER32.dll!LoadCursorA', 'load_cursor'),
           CLASS: (0x8a484c, 'USER32.dll!RegisterClassA', 'register_class')}
DIRECT = {0x694e24: (0x694ce9, 0x4014b0), 0x4014e2: (0x4014b0, 0x401080)}
RETS = (0x401287, 0x4012a1)
# Record offset (bytes), source varnode class and identity. Never guest values.
FIELDS = {0x401503: (8, 'register', 4), 0x401506: (12, 'register', 4),
          0x401509: (20, 'register', 4), 0x40150c: (28, 'register', 4),
          0x40150f: (32, 'register', 4), 0x401516: (0, 'const', 3),
          0x40151d: (4, 'const', 0x4012b0), 0x401524: (16, 'register', 12),
          FIELD: (24, 'register', 0), 0x40152a: (36, 'const', 0x8a694c)}
WINOWNER, CALLBACK = 0x4014b0, 0x4012b0
PREFIX_LO, PREFIX_HI = 0x4014e7, 0x401540
SOURCES = ('whole/program.cpp', 'whole/program.hpp', 'whole/window_services.hpp',
           'whole/window_store.hpp', 'whole/window_caller.hpp', 'whole/service.cpp',
           'whole/class_window_frame.hpp', 'whole/class_window.hpp', 'whole/cursor_resource.hpp',
           'whole/main.cpp', 'integer/machine.hpp', 'integer/call_policy.hpp')


class Rejected(ValueError):
    pass


def require(ok, label):
    if not ok:
        raise Rejected(label)


def sha(b):
    return hashlib.sha256(b).hexdigest()


def digest(path):
    with path.open('rb') as f:
        return hashlib.file_digest(f, 'sha256').hexdigest()


def tsv(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


class Image:
    def __init__(self, data):
        self.data = data
        nt, = struct.unpack_from('<I', data, 0x3c)
        opt = nt + 24
        magic, = struct.unpack_from('<H', data, opt)
        machine, n = struct.unpack_from('<HH', data, nt + 4)
        require(data[nt:nt+4] == b'PE\0\0' and (machine, magic) == (0x14c, 0x10b), 'PE32')
        self.base, = struct.unpack_from('<I', data, opt + 28)
        require(self.base == 0x400000, 'image base')
        table = opt + struct.unpack_from('<H', data, nt + 20)[0]
        self.sections = []
        for i in range(n):
            h = table + 40*i
            vs, rva, stored, offset = struct.unpack_from('<4I', data, h + 8)
            self.sections.append((self.base + rva, min(vs, stored), offset))
        imp_rva, imp_bytes, rsrc_rva, rsrc_bytes = struct.unpack_from('<4I', data, opt + 104)
        require((rsrc_rva, rsrc_bytes) == (0x676000, 0x2b78) and
                sha(self.at(self.base + rsrc_rva, rsrc_bytes)) ==
                'f96419c7ce6f22b2d40f8debc5d1b119c1a4a47ee4cfba4803e069ec941e2193', 'cursor resource directory')
        self.imports = {}
        for disp in range(0, imp_bytes - 19, 20):
            ilt, _, _, dll, iat = struct.unpack('<5I', self.at(self.base + imp_rva + disp, 20))
            if not iat:
                break
            module = self.string(dll)
            for pos in range(0, 65536, 4):
                hint, = struct.unpack('<I', self.at(self.base + ilt + pos, 4))
                if not hint:
                    break
                if not hint >> 31:
                    slot = self.base + iat + pos
                    require(slot not in self.imports, 'duplicate import slot')
                    self.imports[slot] = (module + '!' + self.string(hint + 2), ilt + pos, hint)

    def at(self, va, n):
        matches = [off + va - begin for begin, size, off in self.sections
                   if begin <= va <= begin + size - n]
        require(len(matches) == 1, 'ambiguous/unbacked PE extent')
        p, = matches
        return self.data[p:p+n]

    def string(self, rva):
        va = self.base + rva
        for begin, size, off in self.sections:
            if begin <= va < begin + size:
                p = off + va - begin
                return self.data[p:self.data.index(b'\0', p, off+size)].decode('ascii')
        raise Rejected('unbacked import name')


@dataclass(frozen=True)
class Site:
    pc: int
    raw: bytes
    size: int
    mnemonic: str
    ops: list
    index: int
    widths: bytes
    owner: int
    kind: str
    target: str
    reason: str
    statement: str


def record_rows(root, focus):
    rows = {}
    widths = (root / (W6 + '.widths')).read_bytes()
    bands = {p & ~0xffff for p in focus}
    with (root / W6).open('rb') as f:
        for r in tsv((root / (W6 + '.tsv')).read_bytes()):
            if int(r['band_va'], 16) not in bands:
                continue
            f.seek(int(r['file_offset']))
            start = i = int(r['widths_offset'])
            for line in gzip.decompress(f.read(int(r['compressed_bytes']))).splitlines():
                # Lossless indexed JSONL has no spaces; find the PC before decoding.
                # Count structural varnodes (not op quantities) up to the selected row.
                j = i + line.count(b'["space",')
                pc = int(line[1:line.index(b',')])
                if pc in focus:
                    ab, n, mn, ops = json.loads(line)
                    require(ab == pc and pc not in rows, 'duplicate typed PC')
                    rows[pc] = (n, mn, ops, i, widths[i:j])
                i = j
            require(i == start + int(r['widths_bytes']), 'band selector alignment')
    require(set(rows) == focus, 'missing typed row')
    return rows


def case(t, pc):
    marker = re.findall(rf'^case {pc:#x}:\n// guest {pc:#x} size=(\d+) ops=(\d+) kind=(\w+)\n([^\n]+)\n(?=case |default:|\}})', t, re.M)
    require(len(marker) == 1, 'unique generated case ' + hex(pc))
    n, ops, kind, statement = marker[0]
    return int(n), int(ops), kind, statement.split(' //', 1)[0]


def compact(text):
    return re.sub(r'\s+', '', re.sub(r'//[^\n]*|/\*.*?\*/', '', text, flags=re.S))


def kernel(t, name):
    hit = re.findall(r'^(?:void|bool) ' + re.escape(name) + r'\(Client& m,u32 pc(?:,Word p\d+)*\) \{\n(.*?)^\}', t, re.M | re.S)
    require(len(hit) == 1, 'unique emitted operation ' + name)
    return compact(hit[0])


def call_args(s):
    m = re.fullmatch(r'(op_\w+_([0-9a-f])[0-9a-f]{15})\(m,(0x[0-9a-f]+)((?:,0x[0-9a-f]+u)*)\);', s.statement)
    require(m and int(m[3], 16) == s.pc, 'emitted site arguments')
    return m[1], m[2], [int(p, 16) for p in re.findall(r'(0x[0-9a-f]+)u', m[4])]


def v(space, n, size=4):
    return [space, n, size]


ESP, EBP, RAM = v('register', 16), v('register', 20), ['space', 'ram', 0]
SUB = ['INT_SUB', ESP, [ESP, v('const', 4)]]


def check_transfer(s, imports):
    pc = s.pc
    if pc in RETS:
        require((s.owner, s.kind, s.size, s.raw, s.widths, s.mnemonic) ==
                (0x401080, 'ret', 1, b'\xc3', b'\x08', 'RET'), 'RET encoding')
        ip = v('register', 644)
        require(s.ops == [['LOAD', ip, [RAM, ESP]], ['INT_ADD', ESP, [ESP, v('const', 4)]],
                          ['RETURN', None, [ip]]], 'typed RET')
        require(s.statement == f'return ret(m,{pc:#x},1,0);', 'emitted RET')
        return
    resume = pc + s.size
    stack = ['STORE', None, [RAM, ESP, v('const', resume)]]
    require((s.mnemonic, s.widths) == ('CALL', b'\x08'), 'call selector')
    if pc in DIRECT:
        owner, target = DIRECT[pc]
        require((s.owner, s.size, s.kind, s.target, s.raw) == (owner, 5, 'call', hex(target),
                b'\xe8' + struct.pack('<i', target - resume)), 'direct edge')
        require(s.ops == [SUB, stack, ['CALL', None, [v('ram', target)]]], 'typed direct edge')
        require(s.statement == f'return call(m,{owner:#x},{pc:#x},{target:#x},{resume:#x});', 'emitted direct edge')
        return
    slot, external, service = SERVICE[pc]
    require((s.owner, s.kind, s.size, s.raw, imports[slot][0]) ==
            (WINOWNER, 'service', 6, b'\xff\x15' + struct.pack('<I', slot), external), 'window call encoding/import')
    temp = v('unique', 388864)
    require(s.ops == [['COPY', temp, [v('ram', slot)]], SUB, stack, ['CALLIND', None, [temp]]], 'typed FF15')
    require(s.statement == f'local_call(m,{pc:#x},Service::{service});', 'emitted FF15')


def check_store(s, body):
    field, mode, val = FIELDS[s.pc]
    disp = field - 0x38
    # ModR/M 01 rrr 101 is EBP+disp8. These are operand encodings, not address evaluation.
    encoded = (bytes((0x89, 0x45 | ((val // 4) << 3))) if mode == 'register' else b'\xc7\x45')
    encoded += struct.pack('b', disp) + (struct.pack('<I', val) if mode == 'const' else b'')
    require((s.size, s.raw, s.widths, s.owner, s.kind, s.mnemonic) ==
            (len(encoded), encoded, b'\x04', WINOWNER, 'native', 'MOV'), 'field encoding/selector')
    off = disp & 0xffffffff
    addr, data = v('unique', 26112), v('unique', 41728)
    require(s.ops == [['INT_ADD', addr, [EBP, v('const', off)]], ['COPY', data, [v(mode, val)]],
                     ['STORE', None, [RAM, addr, data]]], 'typed field address/source/store')
    _, _, args = call_args(s)
    require(args == [off] + ([val] if mode == 'const' else []), 'emitted field constants')
    want = [f'Steps(m,pc,{len(encoded)});']
    if s.pc == FIELD:
        want.append('window_store::validate(m,s,pc);')
    want += ['[[maybe_unused]]constWordt0=add(s.reg(20,4),p0,32);',
             '[[maybe_unused]]constWordt1=' + (f's.reg({val},4);' if mode == 'register' else 'p1;'),
             's.store(t0,4,t1);', 's.retire();']
    if s.pc == FIELD:
        want.append('m.window->field_stored=true;')
    # Equal body, not substring order: checks exact dataflow, one write, one retire and no extra effects.
    require(body == ''.join(want), 'emitted field address/source/publication')


def check_tests(s, body):
    width = 2 if s.pc == 0x401537 else 4
    require((s.raw, s.mnemonic, s.widths, s.size) ==
            ((b'\x66' if width == 2 else b'') + b'\x85\xc0', 'TEST', b'', 3 if width == 2 else 2), 'TEST encoding')
    reg = v('register', 0, width)
    require(s.ops[2][0] == 'INT_AND' and s.ops[2][2] == [reg, reg] and s.ops[2][1][2] == width and
            s.ops[4] == ['INT_EQUAL', v('register', 518, 1), [s.ops[2][1], v('const', 0, width)]], 'typed TEST operands')
    require(f't2=bit_and(s.reg(0,{width}),s.reg(0,{width}),{width*8});' in body and
            f's.set_flag(518,equal(t2,p0,{width*8}));' in body and body.count('s.reg(') == 2 and
            call_args(s)[2] == [0, 255, 1], 'emitted TEST operands')


def in_order(text, *tokens):
    i = 0
    for token in tokens:
        p = text.find(token, i)
        if p < 0:
            return False
        i = p + len(token)
    return True


def source_checks(src):
    # W20-specific checkpoints, intentionally named as such. Installations with changed
    # lifecycle policies need a separate review. Full source hash is checked at ingest.
    t = {k: compact(vv) for k, vv in src.items()}
    ret = t['whole/program.cpp'].split('Transferret(Client&m,', 1)[-1].split('constautoheld=', 1)[0]
    require(in_order(ret, 'if(!m.init)', 'Stepstep(m,pc,length);', '(pc!=0x401287&&pc!=0x4012a1)',
                     'cleanup||length!=1||m.policy.depth()!=2||m.callers[1]!=0x4014b0',
                     'm.policy.direct_frame(0x4014e2,0x401080,0x4014e7,slot,4)',
                     'constautoresult=u32(step.reg(0,4));', 'constautonext=step.ret(cleanup);',
                     'm.window->command=WindowState::CommandReturn{slot,result,m.policy.remaining()};', 'returnnext;'), 'retire before command receipt')
    g = t['whole/window_services.hpp']
    for clause in ('!w||!w->command||w->cursor||!w->cursors.bound_to(m.ram)',
                   'w->command->slot!=f.stack_pointer()', '!w->command->result||step.reg(0,4)!=w->command->result||step.flag(518)',
                   '!w||!w->command||!w->cursor||!w->field_stored||w->registered',
                   'Word{w->command->slot}+4!=f.stack_pointer()', 'w->classes.prepare(m,f,step,0x4014b0,*w->cursor)'):
        require(clause in g, 'window frame/result/receipt guard')
    require(g.count('w->command->stamp!=m.policy.remaining()') == 2, 'both consumers check policy stamp')
    store = t['whole/window_store.hpp']
    for clause in ('pc!=0x401527', '!w||!w->command||!w->cursor||w->field_stored||w->registered',
                   'w->command->stamp!=m.policy.remaining()', '!w->cursors.bound_to(m.ram)',
                   '!w->cursors.owns(*w->cursor,module,u32(step.reg(0,4)))',
                   'step.reg(esp,4)!=Word{w->command->slot}+4', 'step.reg(20,4)!=Word{w->command->slot}+0x5c0',
                   'step.reg(4,4)+0x38!=step.reg(20,4)', 'step.reg(12,4)!=module'):
        require(clause in store, 'cursor store live guard')
    caller = t['whole/window_caller.hpp']
    for clause in ('policy.depth()!=1||caller!=0x694ce9', 'policy.direct_frame(0x694e24,0x4014b0,0x694e29,slot,n)',
                   'returnroom(16)&&!room(17);', 'f.site.length!=6', 'f.has_result()||f.has_high_result()',
                   'm.init||m.init_frame.depth()', 'p=s-args;', 'f.stack_pointer()!=p||!m.policy.fits_service(p,args)',
                   'f.arg(0)!=instance||f.arg(1)!=0x3ea', 'f.get32(p-8)!=0x401501', 'f.arg(0)!=b-0x38'):
        require(clause in caller, 'outer call/geometry')
    prep = t['whole/class_window_frame.hpp']; defs = t['whole/class_window.hpp']
    require(in_order(prep, '!cursors_.bound_to(m.ram)', 'f.arg(0)!=record', 'step.reg(0,4)!=load_origin.word()',
                     'returnprepare_record(m.ram,site,record,load_origin);') and
            in_order(defs, 'd[0]!=3||d[1]!=procedure||d[2]||d[3]||d[4]!=module||d[5]||d[7]||d[8]',
                     'd[9]!=name_va', 'load_origin.group()!=group||!cursors_.owns(load_origin,d[4],d[6])',
                     'owned!=name_bytes||!ram.is_read_only(name_va)', 'Procedure::supplied_window_procedure'), 'class fields/opaque procedure')
    service = t['whole/service.cpp']; common = service.split('voidlocal_call_body', 1)[-1]
    require(in_order(service, 'unsignedresult_width=4;', 'caseService::register_class:return{1,false,true,false,2};',
                     'caseService::load_cursor:', 'return{2,false,true};'), 'AX ABI')
    require(in_order(common, 'm.policy.fits_service(pointer,bytes)', 'm.ram.check_word_store(site,pointer-4)',
                     'step.store(pointer-4,4,pc+length);', 'Frameframe(m,m.environment,site);',
                     'stage_external_clobbers(step);', 'if(!abi.cdecl)step.put(esp,4,pointer+bytes);',
                     'step.put(0,abi.result_width,frame.result());', 'step.retire();', 'm.forget_external_fp();'), 'common retirement/clobber order')
    require('caseService::load_cursor:{autocursor=window_services::load(m,frame,step);frame.set_result(cursor.word());finish();m.window->cursor.emplace(cursor);return;}' in common, 'cursor publication order')
    require('caseService::register_class:{autopending=window_services::prepare(m,frame,step);frame.set_result(pending.word());finish();autocommitted=m.window->classes.commit(std::move(pending));m.window->registered.emplace(std::get<class_window::Atom>(committed));return;}' in common, 'class publication order')
    machine = t['integer/machine.hpp']; policy = t['integer/call_policy.hpp']
    require('next.gpr_known&=~gpr_mask(0,12);' in machine and 'next.gpr_known|=gpr_mask(off,size);' in machine and
            'for(constunsignedoff:{512u,514u,516u,518u,519u,523u})step.invalidate(off);' in t['whole/program.hpp'], 'undefined volatile bytes and flags')
    require('constexprWordremaining()constnoexcept{returnbudget_;}' in policy and policy.count('--budget_') == 2 and
            in_order(machine, 'constautoresult=machine.policy.ret(load(pointer,4),pointer,cleanup,site.va,release);',
                     'if(result.status!=CallStatus::ok)throw', 'retire();', 'return{machine.callers[machine.policy.depth()],u32(result.pc)};'), 'policy vs instruction retirement')
    require(in_order(t['whole/main.cpp'], 'Transfernext{guest.entry,guest.entry};', 'machine.window.emplace(machine.ram,',
                     'for(;;)next=dispatch(guest,machine,next);', 'catch(constBlocked&', 'return1;'), 'entry-only execution/terminal refusals')


def target_census(rows):
    incoming, forbidden, resumes = [], [], []
    for pc, kind, target, n, owner in rows:
        if target is not None:
            if PREFIX_LO <= target < PREFIX_HI:
                incoming.append((pc, target, kind))
            if CALLBACK <= target < 0x401497 and owner != CALLBACK and kind in ('call', 'branch', 'initializer'):
                forbidden.append((pc, target))
        if kind == 'call' and PREFIX_LO <= pc + n < PREFIX_HI:
            resumes.append((pc, pc+n))
    require(not incoming and not forbidden and resumes == [(0x4014e2, 0x4014e7)], 'prefix targets/callback grant/return resumes')


def typed_references(root):
    # Find external literal inputs in all W6 members, not just admitted W20 edges.
    # Both intervals have identical leading decimal digits in compact JSONL. A
    # cheap byte filter only selects rows to parse; final interval tests are exact.
    spans = ((PREFIX_LO, PREFIX_HI), (CALLBACK, 0x401497))
    decimal = [str(x) for a, b in spans for x in (a, b-1)]
    require(all(len(s) == len(decimal[0]) for s in decimal), 'decimal candidate interval')
    prefix = ''.join(c for i, c in enumerate(decimal[0]) if all(s[:i+1] == decimal[0][:i+1] for s in decimal))
    filter_ = re.compile(rb'\["(?:ram|const)",' + prefix.encode() + rb'[0-9]{' + str(len(decimal[0])-len(prefix)).encode() + rb'},')
    refs = set()
    with (root / W6).open('rb') as f:
        for band in tsv((root / (W6 + '.tsv')).read_bytes()):
            f.seek(int(band['file_offset']))
            data = gzip.decompress(f.read(int(band['compressed_bytes'])))
            last = -1
            for m in filter_.finditer(data):
                if m.start() < last:
                    continue
                first = data.rfind(b'\n', 0, m.start()) + 1
                last = data.index(b'\n', m.end())
                pc, _, _, ops = json.loads(data[first:last])
                for op, _, inputs in ops:
                    for space, value, width in inputs:
                        if space in ('const', 'ram') and any(a <= value < b and not a <= pc < b for a, b in spans):
                            refs.add((pc, op, space, value, width))
    require(refs == {(0x4014e2, 'STORE', 'const', PREFIX_LO, 4), (0x40151d, 'COPY', 'const', CALLBACK, 4)},
            'external typed references')
    return [[hex(p), op, space, hex(v), w] for p, op, space, v, w in sorted(refs)]


def controls(sites, kernels, src, imports):
    out = []
    def rejected(label, run, expected):
        try:
            run()
        except Rejected as e:
            require(str(e) == expected, label + ': wrong rejection: ' + str(e))
            out.append({'mutation': label, 'rejected_by': expected})
        else:
            raise Rejected('undetected: ' + label)
    def changed(t, old, new):
        require(t.count(old) == 1, 'ambiguous mutation anchor ' + old)
        return t.replace(old, new)
    s = sites[FIELD]; b = kernels[FIELD]
    for key, bad, why in [('raw', b'\x89\x45\xdc', 'field encoding/selector'), ('widths', b'\x08', 'field encoding/selector'),
                          ('owner', 0x401080, 'field encoding/selector'),
                          ('statement', changed(s.statement, '0xffffffe0u', '0xffffffdcu'), 'emitted field constants')]:
        rejected('field ' + key, lambda: check_store(replace(s, **{key: bad}), b), why)
    ops = [*s.ops[:1], ['COPY', s.ops[1][1], [v('register', 8)]], s.ops[2]]
    rejected('IR source EDX', lambda: check_store(replace(s, ops=ops), b), 'typed field address/source/store')
    for name, old, new in [('field base', 's.reg(20,4)', 's.reg(16,4)'), ('cursor source', 's.reg(0,4)', 's.reg(4,4)'),
                           ('partial write', 's.store(t0,4,t1);', 's.store(t0,2,t1);'),
                           ('store wrong term', 's.store(t0,4,t1);', 's.store(t1,4,t0);'),
                           ('early receipt', 's.retire();m.window->field_stored=true;', 'm.window->field_stored=true;s.retire();'),
                           ('missing guard', 'window_store::validate(m,s,pc);', ''),
                           ('wrong Step size', 'Steps(m,pc,3);', 'Steps(m,pc,6);')]:
        rejected(name, lambda: check_store(s, changed(b, old, new)), 'emitted field address/source/publication')
    q = sites[CURSOR]
    rejected('other import slot', lambda: check_transfer(replace(q, raw=sites[CLASS].raw), imports), 'window call encoding/import')
    rejected('wrong return literal in typed call', lambda: check_transfer(replace(q, ops=q.ops[:2] + [sites[CLASS].ops[2], q.ops[3]]), imports), 'typed FF15')
    rejected('RET size 3', lambda: check_transfer(replace(sites[RETS[0]], size=3), imports), 'RET encoding')
    rejected('RET cleanup 4', lambda: check_transfer(replace(sites[RETS[1]], statement='return ret(m,0x4012a1,1,4);'), imports), 'emitted RET')
    ax = sites[0x401537]
    rejected('consume all EAX bytes', lambda: check_tests(ax, kernels[ax.pc].replace('s.reg(0,2)', 's.reg(0,4)')), 'emitted TEST operands')
    for name, fn, old, new, why in [
        ('mint command before RET', 'whole/program.cpp', 'const auto next = step.ret(cleanup);\n        m.window->command = WindowState::CommandReturn{slot, result, m.policy.remaining()};', 'm.window->command = WindowState::CommandReturn{slot, result, m.policy.remaining()};\n        const auto next = step.ret(cleanup);', 'retire before command receipt'),
        ('zero command result accepted', 'whole/window_services.hpp', '!w->command->result || ', '', 'window frame/result/receipt guard'),
        ('no store witness', 'whole/window_services.hpp', '!w->field_stored || ', '', 'window frame/result/receipt guard'),
        ('cursor published before finish', 'whole/service.cpp', 'finish();\n        m.window->cursor.emplace(cursor);', 'm.window->cursor.emplace(cursor);\n        finish();', 'cursor publication order'),
        ('commit before finish', 'whole/service.cpp', 'finish();\n        auto committed = m.window->classes.commit(std::move(pending));', 'auto committed = m.window->classes.commit(std::move(pending));\n        finish();', 'class publication order'),
        ('DWORD class ABI', 'whole/service.cpp', 'return {1, false, true, false, 2};', 'return {1, false, true, false, 4};', 'AX ABI'),
        ('forget only AX before class return', 'integer/machine.hpp', 'next.gpr_known &= ~gpr_mask(0, 12);', 'next.gpr_known &= ~gpr_mask(0, 2);', 'undefined volatile bytes and flags'),
    ]:
        rejected(name, lambda: source_checks(src | {fn: changed(src[fn], old, new)}), why)
    for label, edge in [('target in MOV interior', (0x401548, 'branch', FIELD + 1, 2, WINOWNER)),
                        ('granted callback', (CLASS, 'call', CALLBACK, 6, WINOWNER))]:
        rejected(label, lambda: target_census([(0x4014e2, 'call', 0x401080, 5, WINOWNER), edge]), 'prefix targets/callback grant/return resumes')
    return out


PUSHES = {0x4014f5: ('68ea030000', v('const', 1002)), 0x4014fa: ('53', v('register', 12)),
          0x401515: ('51', v('register', 4))}
BRANCHES = (0x4014ec, 0x40153a)
TESTS = (0x4014ea, 0x401537)
NATIVE = set(FIELDS) | set(PUSHES) | set(TESTS) | {0x4014e7, 0x4014f2, 0x401501, 0x401512}


def check_argument(s, body):
    _, _, params = call_args(s)
    if s.pc in PUSHES:
        code, operand = PUSHES[s.pc]
        tmp = v('unique', 544512 if operand[0] == 'const' else 267520)
        require(s.raw.hex() == code and s.mnemonic == 'PUSH' and s.widths == b'\x08' and
                s.ops == [['COPY', tmp, [operand]], SUB, ['STORE', None, [RAM, ESP, tmp]]], 'typed argument push')
        if operand[0] == 'const':
            src, amount, args = 'p0', 'p1', [operand[1], 4]
        else:
            src, amount, args = f's.reg({operand[1]},4)', 'p0', [4]
        require(params == args and body == f'Steps(m,pc,{s.size});[[maybe_unused]]constWordt0={src};' +
                f's.put(16,4,sub(s.reg(16,4),{amount},32));s.store(s.reg(16,4),4,t0);s.retire();', 'emitted argument push')
    elif s.pc == 0x4014f2:
        addr, data = v('unique', 26112), v('unique', 94720)
        require((s.raw.hex(), s.widths, params) == ('8b5d08', b'\x04', [8]) and
                s.ops == [['INT_ADD', addr, [EBP, v('const', 8)]], ['LOAD', data, [RAM, addr]],
                          ['COPY', v('register', 12), [data]]] and
                body == 'Steps(m,pc,3);[[maybe_unused]]constWordt0=add(s.reg(20,4),p0,32);[[maybe_unused]]constWordt1=s.load(t0,4);s.put(12,4,t1);s.retire();', 'module argument definition')
    elif s.pc == 0x401512:
        addr, param = v('unique', 26112), 0xffffffc8
        require((s.raw.hex(), s.widths, params) == ('8d4dc8', b'', [param]) and
                s.ops == [['INT_ADD', addr, [EBP, v('const', param)]], ['COPY', v('register', 4), [addr]]] and
                body == 'Steps(m,pc,3);[[maybe_unused]]constWordt0=add(s.reg(20,4),p0,32);s.put(4,4,t0);s.retire();', 'record argument definition')
    elif s.pc == 0x401501:
        ecx = v('register', 4)
        require(s.raw == b'\x33\xc9' and s.ops[2] == ['INT_XOR', ecx, [ecx, ecx]] and s.widths == b'' and
                's.put(4,4,Word{0});' in body and body.index('s.put(4,4,Word{0});') < body.index('s.reg(') and
                params == [0, 255, 1], 'fresh ECX independent of external clobbers')
    elif s.pc == 0x4014e7:
        require(s.raw == b'\x83\xc4\x04' and s.ops[2] == ['INT_ADD', ESP, [ESP, v('const', 4)]] and
                's.put(16,4,add(s.reg(16,4),p0,32));' in body and params == [4, 0, 255, 1], 'cdecl cleanup')
    else:
        raise Rejected('unclassified argument site')


def check_branch(s, shards):
    name = re.fullmatch(rf'return branch\(0x4014b0,0x401630,{s.pc+6:#x},(op_JZ_([0-9a-f])[0-9a-f]{{15}})\(m,{s.pc:#x}\)\);', s.statement)
    require(name and s.kind == 'branch' and s.size == 6 and s.widths == b'' and s.owner == WINOWNER and
            s.target == '0x401630' and s.ops == [['CBRANCH', None, [v('ram', 0x401630), v('register', 518, 1)]]] and
            s.raw == b'\x0f\x84' + struct.pack('<i', 0x401630 - (s.pc + 6)), 'ZF branch destinations')
    require(kernel(shards(name[2]), name[1]) == 'Steps(m,pc,6);constbooltaken=s.flag(518)!=0;s.retire();returntaken;', 'generated ZF branch')


def audit(root, run_controls):
    hashes = {}
    def pinned(rel, wanted):
        got = digest(root / rel)
        require(got == wanted, 'input identity ' + rel)
        hashes[rel] = got
    for rel, wanted in PINS.items():
        pinned(rel, wanted)
    run = root / W20
    index = json.loads((run / 'INDEX.json').read_bytes())
    require(index['observed_gameplay'] is False and index['live_clearance'] is False, 'snapshot clearance')
    for rel in ('generated/sites.tsv', 'generated/services.tsv', 'generated/generated.json'):
        pinned(W20 + '/' + rel, index['integrity'][rel])
    gen_sha = json.loads((run / 'generated/generated.json').read_bytes())['files']
    src = {}
    for name in SOURCES:
        key = 'tools/lift/' + name
        pinned(W20 + '/source/' + key, index['source_snapshot'][key])
        src[name] = (run / 'source' / key).read_text(encoding='utf-8')
    source_checks(src)
    pe = Image((root / IMAGE).read_bytes())
    require(pe.at(0x8a694c, 4) == b'App\0', 'class name data')
    fixed_stops = {0x694da1, 0x694ddc, 0x694f37, 0x40485d, 0x4016e7}
    focus = set(DIRECT) | set(RETS) | set(SERVICE) | set(NATIVE) | set(BRANCHES) | fixed_stops
    selected, win_edges, command_rets = {}, [], []
    count = 0
    def scanned():
        nonlocal count
        with (run / 'generated/sites.tsv').open('rb') as f:
            require(next(f).split() == b'va size ops owner mnemonic kind target reason'.split(), 'site table header')
            for line in f:
                count += 1
                va, size, ops, owner, mnemonic, kind, target, reason = line.rstrip(b'\r\n').split(b'\t')
                pc = int(va, 16)
                if owner == b'0x401080' and mnemonic == b'RET':
                    command_rets.append(pc)
                if pc in focus or (owner in (b'0x4012b0', b'0x4014b0') and kind in (b'stop', b'service', b'bind', b'invoke')):
                    require(pc not in selected, 'duplicate site')
                    selected[pc] = (int(size), int(ops), int(owner, 16), mnemonic.decode(), kind.decode(), target.decode(), reason.decode())
                if kind in (b'branch', b'call', b'initializer') or target:
                    dest = int(target, 16) if target else None
                    own = int(owner or b'0', 16)
                    if dest is not None and WINOWNER <= dest < PREFIX_HI and own != WINOWNER:
                        win_edges.append((pc, dest, kind))
                    yield pc, kind.decode(), dest, int(size), own
    target_census(scanned())
    require(count == 1422697 and win_edges == [(0x694e24, WINOWNER, b'call')] and tuple(command_rets) == RETS, 'W20 entries and command returns')
    require(focus <= selected.keys(), 'all requested ledger sites')
    focus = set(selected)
    owners = {}
    needed_owners = {val[2] for val in selected.values()}
    for r in tsv((root / W17).read_bytes()):
        entry = int(r['entry_va'], 16)
        if entry in needed_owners:
            require(r['thunk'] == '0', 'thunk owner')
            owners[entry] = [tuple(int(w, 16) for w in seg.split('-')) for seg in r['inclusive_ranges'].split(';')]
    listing = record_rows(root, focus)
    cache = {}
    def generated(rel):
        if rel not in cache:
            buf = (run / 'generated' / rel).read_bytes()
            got = sha(buf)
            require(got == gen_sha[rel], 'sealed generated file ' + rel)
            hashes[W20 + '/generated/' + rel] = got
            cache[rel] = buf.decode('ascii').replace('\r\n', '\n')
        return cache[rel]
    def shard(ch):
        return generated('operations/' + ch + '.cpp')
    sites = {}
    for pc, (n, nops, owner, mnemonic, kind, target, reason) in selected.items():
        size, mn, ops, i, widths = listing[pc]
        require((size, mn, len(ops)) == (n, mnemonic, nops), 'ledger/listing ' + hex(pc))
        require(any(lo <= pc and pc + n - 1 <= hi for lo, hi in owners[owner]), 'instruction straddles owner')
        gn, go, gk, cmd = case(generated(f'bands/{pc & ~0xffff:08x}.cpp'), pc)
        require((gn, go, gk) == (n, nops, kind), 'generated marker ' + hex(pc))
        sites[pc] = Site(pc, pe.at(pc, n), n, mn, ops, i, widths, owner, kind, target, reason, cmd)
    program = generated('program.cpp')
    table = re.search(r'std::array<CallEdge,(\d+)> edges\{\{\n(.*?)^\}\};', program, re.S | re.M)
    require(table is not None, 'typed direct edge table')
    edges = []
    for l in table[2].splitlines():
        m = re.fullmatch(r'\{(0x[\da-f]+),(0x[\da-f]+),(0x[\da-f]+)((?:,[^}]+)?)\},', l)
        require(m is not None, 'unparsed policy edge')
        p, target, resume = (int(x, 16) for x in m.groups()[:3])
        if (WINOWNER <= target < PREFIX_HI or PREFIX_LO <= resume < PREFIX_HI or CALLBACK <= target < 0x401497 or p in SERVICE):
            edges.append((p, target, resume, m[4]))
    require(len(table[2].splitlines()) == int(table[1]) and edges ==
            [(0x4014e2, 0x401080, PREFIX_LO, ''), (0x694e24, WINOWNER, 0x694e29, '')], 'generated direct edge/return scope')
    expected = [(hex(pc), service, external) for pc, (_, external, service) in SERVICE.items()]
    seen = [(r['va'], r['service'], r['import']) for r in tsv((run / 'generated/services.tsv').read_bytes())
            if r['import'].startswith('USER32.') or r['service'] in {x[1] for x in expected}]
    require(seen == expected, 'exact user32 service admissions')
    for p in (*DIRECT, *RETS, *SERVICE):
        check_transfer(sites[p], pe.imports)
    k = {}
    for p in NATIVE:
        s = sites[p]
        name, ch, _ = call_args(s)
        k[p] = kernel(shard(ch), name)
        if p in FIELDS:
            check_store(s, k[p])
        elif p in TESTS:
            check_tests(s, k[p])
        else:
            check_argument(s, k[p])
    for p in BRANCHES:
        check_branch(sites[p], shard)
    prefix = sorted(p for p in sites if PREFIX_LO <= p < PREFIX_HI)
    require(prefix[0] == PREFIX_LO and all(p + sites[p].size == q for p, q in zip(prefix, prefix[1:] + [PREFIX_HI])) and
            all(sites[p].owner == WINOWNER for p in prefix), 'prefix boundary/fallthrough')
    stopped = {p: s for p, s in sites.items() if s.kind == 'stop'}
    require(fixed_stops <= stopped.keys() and
            {s.pc for s in sites.values() if s.owner in (CALLBACK, WINOWNER) and s.kind in ('service','bind','invoke')} == set(SERVICE), 'refusal scope')
    for s in stopped.values():
        require(s.statement == f'return stop({s.pc:#x},"{s.mnemonic}","{s.reason}");', 'generated refusal')
    require(stopped[0x401540].reason == 'import-value:USER32.dll!GetSystemMetrics' and
            stopped[0x401585].reason == 'import:USER32.dll!CreateWindowExA' and
            stopped[0x4015ce].reason == 'import:USER32.dll!DispatchMessageA' and
            stopped[0x694da1].reason == 'offline:crt.constructor_dispatch', 'preserve specific hard stops')
    return {'scope': 'W20 static PE/typed row/width/owner/generated statement/source joins only. No guest or linked code executed. No inferred path arrival, host action or callback.',
            'status': 'matched', 'scanned_sites': count, 'direct_policy_edges': int(table[1]),
            'input_sha256': hashes, 'checked_source_hashes_from': 'W20 INDEX.source_snapshot',
            'command_returns': [hex(x) for x in command_rets], 'prefix': [hex(PREFIX_LO), hex(PREFIX_HI)],
            'all_external_typed_references_into_postcommand_or_callback': typed_references(root),
            'permitted_outer_edges': [[hex(p), hex(t), hex(r)] for p, t, r, _ in edges],
            'imports': [{'pc': hex(pc), 'iat_va': hex(slot), 'name': external, 'ilt_rva': hex(pe.imports[slot][1]),
                         'hint_name_rva': hex(pe.imports[slot][2])} for pc, (slot, external, _) in SERVICE.items()],
            'sites': [{'pc': hex(p), 'owner': hex(sites[p].owner), 'raw': sites[p].raw.hex(), 'bytes': sites[p].size,
                       'typed_ops': len(sites[p].ops), 'selector_start': sites[p].index, 'selectors': sites[p].widths.hex(),
                       'generated': sites[p].statement, **({'field_offset': FIELDS[p][0], 'kernel_sha256_compact': sha(k[p].encode())} if p in FIELDS else {})}
                      for p in sorted(set(RETS) | set(DIRECT) | set(prefix))],
            'blocked': {hex(p): s.reason for p, s in sorted(stopped.items())},
            'controls': controls(sites, k, src, pe.imports) if run_controls else []}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, default=Path.cwd())
    parser.add_argument('--controls', action='store_true')
    options = parser.parse_args()
    print(json.dumps(audit(options.root, options.controls), indent=2))
