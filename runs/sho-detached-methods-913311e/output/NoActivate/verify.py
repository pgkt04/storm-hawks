"""W43: verify detached source as inert text and read-only graph records. No generator imports."""
import argparse
import ast
import csv
import hashlib
import json
import re
from bisect import bisect_right
from collections import Counter, defaultdict
from dataclasses import dataclass
from itertools import groupby
from pathlib import Path
from stat import S_ISREG

INDEX = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
MANIFEST = '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'
SITES = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
CATALOG = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
ROSTER = 'd6d7953a5f91c9f5e80cc80616a5b0dfa9ac5d1840dadf8848bbe21d4d531a0a'
OWNERS = 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
PACKETS = '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed'
TRIAL = '91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
SITE_HEAD = 'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'
LOC_HEAD = 'entry\tend\tpc\tline'
BAND = ('#include "repe_cmpsb.hpp"\n#include "string_step.hpp"\n#include "service.hpp"\n'
        '#include "text_calls.hpp"\nnamespace whole {\n')
DEFAULT = 'default: return stop(pc,"dispatch","unaligned instruction");\n}\n}\n'
HEX = r'0x[0-9a-f]+'
OP = re.compile(r'(op_\w+_[0-9a-f]{16})\(m,(' + HEX + r')((?:,0x[0-9a-f]+u(?:ll)?)*)\)')
SIGNATURE = re.compile(r'^(void|bool) (op_(\w+)_([0-9a-f]{16}))\(Client& m,u32 pc((?:,Word p[0-9]+)*)\) \{\n', re.M)
HELPERS = set('''.fld_m32 .fld_m64 .fld_st .fldz .fst_m32 .fst_m64 .fstp_m32 .fstp_m64 .fstp_st
add bit_and bit_or bit_xor bool_and bool_negate bool_or carry cmp32::mem cmp32::reg equal if less
m.x87.with_memory mul not_equal popcount s s.flag s.invalidate s.keep_unknown s.load s.prior_flag s.put
s.reg s.retire s.set_flag s.store sborrow scarry sext shl sless sse32::mem sse32::reg sub subpiece
u32 xmm_load_scalar xmm_merge_scalar xmm_scalar zext'''.split())


def need(ok, message):
    if not ok:
        raise ValueError(message)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def regular(path):
    need(S_ISREG(path.lstat().st_mode) and path.absolute() == path.resolve(strict=True), f'file alias: {path}')
    return path


def read(path, digest):
    data = regular(path).read_bytes()
    need(sha(data) == digest, f'pin mismatch: {path}')
    return data


def check_file(path, digest):
    with regular(path).open('rb') as stream:
        need(hashlib.file_digest(stream, 'sha256').hexdigest() == digest, f'pin mismatch: {path}')


def table(raw):
    return csv.DictReader(raw.decode('ascii').splitlines(), delimiter='\t')


def intervals(text):
    return [(int(lo, 16), int(hi, 16)+1) for lo, hi in (s.split('-') for s in text.split(';'))]


@dataclass(frozen=True)
class Case:
    entry: int
    end: int
    pc: int
    size: int
    form: str
    ops: list
    target: int | None
    kind: str
    why: str = ''
    selectors: str = ''
    octets: str = ''
    packet_hash: str = ''

    def record(self):
        dst = '' if self.target is None else hex(self.target)
        return f'{self.pc:#x}\t{self.size}\t{len(self.ops)}\t\t{self.form}\t{self.kind}\t{dst}\t{self.why}'


def classify(row, owners, occupied, policy):
    """Only signed record tags, address membership and diagnostics; no instruction semantics."""
    pc, size, form, ops = row
    tag, _, args = ops[-1]
    dst = args[0][1] if tag in ('CALL', 'BRANCH', 'CBRANCH') and args[0][0] == 'ram' else None
    reason = policy.get(pc)
    if not reason and form == 'CALL':
        if tag == 'CALLIND':
            reason = 'not-near-direct-call'
        elif dst not in owners:
            reason = 'call-unresolved-entry'
        elif dst in policy:
            reason = 'call-offline-boundary'
        elif owners[dst]:
            reason = 'call-thunk'
        else:
            reason = 'call-unowned-resume'
    elif not reason and tag == 'BRANCHIND':
        reason = 'indirect-or-local-branch'
    elif not reason and dst is not None and occupied(dst):
        reason = 'out-of-body-branch'
    if reason:
        return dst, 'stop', reason
    if form == 'RET':
        need(tag == 'RETURN' and size == 1, f'unknown return record: {pc:#x}')
        return None, 'ret', ''
    if dst is not None:
        need(tag in ('BRANCH', 'CBRANCH'), f'unheld call: {pc:#x}')
        return dst, 'branch', ''
    return None, 'native', ''


def select(base, roster, policy):
    owner_data = read(base/'export/functions.tsv', OWNERS)
    records = list(table(owner_data))
    owners = {int(r['entry_va'], 16): r['thunk']=='1' for r in records}
    ranges = sorted(span for r in records for span in intervals(r['inclusive_ranges']))
    starts = [lo for lo, _ in ranges]

    def occupied(pc):
        i = bisect_right(starts, pc)-1
        return i >= 0 and pc < ranges[i][1]

    trial = json.loads(read(base/'trial/index.json', TRIAL))
    need(trial['authorized'] is False and trial['rollback_verified'] is True, 'trial status')
    scopes = {int(r['entry'], 16): intervals(r['ranges']) for r in table(read(roster, ROSTER))}
    selected = set()
    for entry, parts in scopes.items():
        body = trial['bodies'][hex(entry)]
        need(body['complete'] is True and body['contained'] is True and body['ranges'] == [list(x) for x in parts]
             and entry == parts[0][0], f'ineligible entry: {entry:#x}')
        for lo, hi in parts:
            selected.update(range(lo, hi))
    need(not any(occupied(pc) for pc in selected), 'active owner overlap')
    rows, covered = [], set()
    for raw in read(base/'trial/packets.jsonl', PACKETS).splitlines():
        entry, row, selectors, byte_text = json.loads(raw)
        if entry not in scopes:
            continue
        pc, size, form, ops = row
        need(not rows or rows[-1].pc+rows[-1].size <= pc, 'unordered records')
        need(any(a <= pc and pc+size <= b for a,b in scopes[entry]), 'case outside signed range')
        need(len(byte_text) == size*2 and not any(p in policy for p in range(pc+1,pc+size)), 'truncated or interior denial')
        covered.update(range(pc, pc+size))
        rows.append(Case(entry, scopes[entry][-1][1], pc, size, form, ops, *classify(row, owners, occupied, policy),
                         selectors, byte_text, sha(raw)))
    need(covered == selected and len(rows)==3318 and len(scopes)==95, 'incomplete roster')
    return rows, selected


def registered(text, selected, symbols, program):
    blocks = re.findall(r'^\{(0x\w+),(0x\w+),(0x\w+),&(\w+)\},$', text, re.M)
    edges = re.findall(r'^\{(0x\w+),(0x\w+),(0x\w+)(,FrameAction::\w+,\d+,0x\w+,0x\w+)?\},$', text, re.M)
    rules = re.findall(r'^ +\{(0x\w+)u,0x\w+u,Service::\w+\},$', text, re.M)
    positions = sorted(selected)
    need(len(blocks) == program['blocks'] and len(edges) == program['kinds']['call']+program['kinds']['initializer']
         and rules, 'descriptor count')
    for lo, hi, entry, name in blocks:
        left, right = int(lo, 16), int(hi, 16)
        i = bisect_right(positions, left-1)
        need((i == len(positions) or positions[i] >= right) and int(entry, 16) not in selected
             and name in symbols, f'published block: {lo}')
    for a,b,c,spec in edges:
        need(not any(int(x,16) in selected for x in [a,b,c,*re.findall(HEX, spec)]), f'edge references review: {a}')
    need(not any(int(x,16) in selected for x in rules), 'registered storage')
    need(not any(f'orphan_{p:08x}' in symbols for p in selected), 'registered review symbol')
    return {'blocks':len(blocks), 'edges':len(edges), 'storage_rules':len(rules)}


def active(files, program, selected):
    symbols = set(files['link_symbols.txt'].decode('ascii').splitlines())
    result = registered(files['program.cpp'].decode('ascii'), selected, symbols, program)
    for name in ('services.tsv','switches.tsv'):
        data = files[name].decode('ascii').splitlines()[1:]
        need(not any(int(pc,16) in selected for row in data for pc in re.findall(HEX,row)), name+' touches review')
        result[name] = len(data)
    sources = program['sources']
    cmake = 'set(WHOLE_SOURCES\n'+''.join('  "${CMAKE_CURRENT_LIST_DIR}/'+s+'"\n' for s in sources)+')\n'
    need(files['sources.cmake'] == cmake.encode() and not any('review' in s or 'detached' in s for s in sources), 'CMake source set')
    result['sources'] = len(sources)
    # Match only the typed target field, never operands in comments or arbitrary integer constants.
    contacts = []
    ledger = files['sites.tsv']
    keys = {hex(p).encode() for p in selected}
    bands = b'|'.join(sorted({hex(p >> 16).encode() for p in selected}))
    starts = re.finditer(rb'^(?:'+bands+rb')[0-9a-f]{4}(?=\t)',ledger,re.M)
    need(not any(m[0] in keys for m in starts), 'case present in W42')
    for m in re.finditer(rb'\t(0x[0-9a-f]+)\t[^\t\n]*\n', ledger):
        if m[1] in keys:
            line = ledger[ledger.rfind(b'\n',0,m.start())+1:m.end()-1].decode('ascii').split('\t')
            need(len(line)==8 and line[5]=='stop' and line[7], 'incoming authority')
            contacts.append(line)
    need(contacts == [['0x65c100','5','1','0x65c100','JMP','stop','0x65b8c0','out-of-body-branch']], 'baseline contact changed')
    result['held_contacts'] = contacts
    return result


def baseline(args):
    root = args.root.resolve(strict=True)
    gen = args.baseline.absolute()
    need(gen == root/'runs/sho-gap-methods-913311e/generated' and args.roster.absolute() == root/'runs/sho-detached-methods-913311e/inspection.tsv', 'wrong provenance path')
    need((args.baseline_sha,args.baseline_catalog_sha,args.baseline_index_sha,args.roster_sha) == (SITES,CATALOG,INDEX,ROSTER), 'wrong evidence pin')
    catalog = json.loads(read(gen/'generated.json', CATALOG))
    need(catalog['files']['sites.tsv']==SITES and catalog['inputs']['client']==IMAGE and catalog['inputs']['functions']==OWNERS, 'inconsistent catalog')
    checks = read(root/'tools/offline/checkpoints.tsv', catalog['inputs']['policy'])
    policy = {int(r['primary_va'],16):'offline:'+r['id'] for r in table(checks)
              if r['image']=='sho' and r['if_presented'] in ('gated','unsupported')}
    rows, selected = select(gen.parent, args.roster, policy)
    files = {}
    keep = {'program.json','program.cpp','services.tsv','switches.tsv','sites.tsv','link_symbols.txt','sources.cmake'}
    for name, digest in catalog['files'].items():
        if name in keep or name.startswith('operations/'):
            files[name] = read(gen/name, digest)
        else:
            check_file(gen/name, digest)
    program = json.loads(files['program.json'])
    report = active(files, program, selected)
    report['sealed_generated_files'] = len(catalog['files'])
    index = json.loads(read(gen.parent/'INDEX.json', args.baseline_index_sha))
    need(index['integrity']['generated/generated.json']==CATALOG and index['integrity']['generated/sites.tsv']==SITES
         and index['input_sha256']==IMAGE and index['live_clearance'] is False and index['source_audit']['ok'] is True
         and all(program[k]==v for k,v in index['program'].items()), 'index mismatch')
    checked = 0
    for name, digest in index['source_snapshot'].items():
        if not name.endswith(('.cpp','.hpp','.inc','CMakeLists.txt')):
            continue
        need(re.fullmatch(r'(?:tests|tools)/lift/(?:\w+/)*[.\w]+',name) and 'detached' not in name and 'review.cpp' not in name, 'unexpected build input')
        check_file(gen.parent/'source'/name, digest)
        check_file(root/name, digest)
        checked += 1
    need('tools/lift/CMakeLists.txt' in index['source_snapshot'] and checked, 'missing CMake pin')
    report['sealed_build_inputs'] = checked
    source = regular(root/'tools/lift/whole/detached.py').read_bytes()
    tree = ast.parse(source)
    ctors = [x for x in ast.walk(tree) if isinstance(x, ast.Call) and ast.unparse(x.func)=='generate.Compiler']
    need(len(ctors)==1 and not ctors[0].keywords and [ast.unparse(x) for x in ctors[0].args] ==
         ['layout','image','policy','generate.import_names(image)'], 'unapproved binding in compiler construction')
    uses = {ast.unparse(x) for x in ast.walk(tree) if isinstance(x,ast.Attribute) and isinstance(x.value,ast.Name) and x.value.id=='compiler'}
    need(uses == {'compiler.end_band','compiler.close_block','compiler.add','compiler.layout','compiler.effects',
                  'compiler.calls','compiler.kernels','compiler.sites','compiler.kinds','compiler.stops','compiler.used'}, 'compiler capability change')
    report['emitter_sha256'] = sha(source)
    report['generator_sha256'] = catalog['inputs']['compiler']['tools/lift/whole/generate.py']
    for name, digest in catalog['inputs']['compiler'].items():
        if name.startswith('tools/') and name.endswith('.py'):
            check_file(root/name, digest)
    ops = {k:v for k,v in files.items() if k.startswith('operations/')}
    return rows, report, ops


@dataclass(frozen=True)
class Kernel:
    form: str
    result: str
    size: int
    argc: int
    decl: str
    body: str
    witness: str = ''


def approved_kernels(files, forms):
    """Ordinary W42 Step reference bodies. Exclude header, TLS, callback and service shapes."""
    allowed = {}
    prefix = None
    for text in files.values():
        text = text.decode('ascii')
        head = text[:text.index('namespace whole {\n')+len('namespace whole {\n')]
        need(prefix is None or prefix == head, 'W42 kernel prologue')
        prefix = head
        for m in SIGNATURE.finditer(text):
            result, name, form, token, params = m.groups()
            if form not in forms:
                continue
            body = text[m.start():text.index('\n}\n',m.end())+3]
            size = re.match(r'    Step s\(m,pc,(\d+)\);\n',text[m.end():m.end()+30])
            helpers = set(re.findall(r'([.a-zA-Z_0-9:]+)(?:<[^;()\n]*>)?\(',body[len(m[0]):]))
            if not size or helpers-HELPERS or 'exception_list_address' in body:
                continue
            need(name not in allowed, 'kernel collision')
            allowed[name] = Kernel(form,result,int(size[1]),params.count(','),m[0][:-3]+';\n',body)
    return prefix, allowed


def skeleton(body):
    # No changes to operators, order, masks, widths, SSA temporaries, helpers, literals or effects.
    # Only slots and the Step length have an independent signed field witness below.
    return re.sub(r'(?<=s\.reg\()\d+|(?<=s\.put\()\d+|(?<=m\.xmm\[)\d+|(?<=Step s\(m,pc,)\d+|(?<=\bp)\d+',
                  '@', body[body.index('\n')+1:])


def with_witnesses(source, approved):
    """A new ID needs a W42 whole-body template, exact content ID and typed site binding."""
    changed = [m for m in SIGNATURE.finditer(source) if m[2] not in approved]
    if not changed:
        return approved
    templates = {}
    forms = {m[3] for m in changed}
    for name in sorted(approved):
        kernel = approved[name]
        if kernel.form in forms:
            templates.setdefault((kernel.form,kernel.result,skeleton(kernel.body)),name)
    all_kernels = dict(approved)
    for m in changed:
        result, name, form, token, params = m.groups()
        need(name not in all_kernels and result=='void', f'duplicate or unexpected branch kernel: {name}')
        body = source[m.start():source.index('\n}\n',m.end())+3]
        witness = templates.get((form,result,skeleton(body)))
        need(witness, f'no W42 whole-body structural witness: {name}')
        size = int(re.match(r'    Step s\(m,pc,(\d+)\);\n',body[len(m[0]):])[1])
        argc = params.count(',')
        need(params == ''.join(f',Word p{i}' for i in range(argc)), 'noncanonical signature')
        payload = body.split('\n',2)[2][4:-3]
        need(sha(f'{size}:Step:{payload}'.encode())[:16] == token, f'content identity: {name}')
        all_kernels[name] = Kernel(form,result,size,argc,m[0][:-3]+';\n',body,witness)
    return all_kernels


def typed_witness(case, kernel, values):
    """Textual slot projection only. No decoding, operation replay, values computed or guest state."""
    need(case.packet_hash and case.octets and len(case.octets)==case.size*2, 'unsigned operation')
    body = kernel.body.split('\n',1)[1]
    inputs = [n for _,_,ins in case.ops for n in ins]
    outputs = [out for _,out,_ in case.ops if out]
    addresses = [(n,w) for t,n,w in inputs if t=='register' and n<32]
    # Nested two-register address spellings list the base before the scaled index.
    if [op for op,_,_ in case.ops[:2]]==['INT_MULT','INT_ADD'] and len(addresses)==2:
        addresses.reverse()
    stated = [(int(n),int(w)) for n,w in re.findall(r's\.reg\((\d+),(\d+)\)',body)]
    stores = [(int(n),int(w)) for n,w in re.findall(r's\.put\((\d+),(\d+),',body)]
    vectors = [4608+16*int(n) for n in re.findall(r'm\.xmm\[(\d+)\]',body)]
    need(stated==addresses and stores==[(n,w) for t,n,w in outputs if t=='register' and n<32]
         and vectors==[n for t,n,w in inputs if t=='register' and n>=4608], f'typed register slots: {case.pc:#x}')
    flags = [n for t,n,w in outputs if t=='register' and 512<=n<=523]
    need([int(n) for n in re.findall(r's\.set_flag\((\d+),',body) if n!='516']==flags, 'flag record positions')
    memory = [op for op,_,_ in case.ops if op in ('LOAD','STORE')]
    need(case.selectors=='04'*len(memory) and memory==['LOAD']*(body.count('s.load(')+body.count('.fld_m32('))+
         ['STORE']*body.count('s.store('), 'typed selector correspondence')
    constants = [n for t,n,w in inputs if t=='const']
    if '.fld_m32(' in body:
        # The zero displacement is explicit in this W42 template, not a new guest operand.
        need(constants==[4,case.pc] and 'u32(p0+s.reg(' in body and '*4)' in body and values==['0x0u'], 'x87 literal positions')
        return
    references = []
    for line in body.splitlines():
        params = [int(s) for s in re.findall(r'\bp(\d+)\b',line)]
        if 's.set_flag(516,' in line:
            need(references and params==[references[-1]]*2, 'auxiliary flag slot identity')
        else:
            references.extend(params)
    ordered = list(dict.fromkeys(constants))
    need(values==[hex(v)+'u' for v in ordered] and references==[ordered.index(v) for v in constants], 'literal slot identity')


def validate_operation(expr, case, allowed):
    m = OP.fullmatch(expr)
    need(m and m[1] in allowed and m[2] == hex(case.pc), f'unapproved operation: {case.pc:#x} {expr}')
    kernel = allowed[m[1]]
    values = m[3].split(',')[1:]
    need((case.form,case.size,len(values)) == (kernel.form,kernel.size,kernel.argc)
         and kernel.result == ('bool' if case.kind=='branch' else 'void'), f'operation type: {case.pc:#x}')
    literals = {0}
    for _,_,operands in case.ops:
        literals.update(value for tag,value,width in operands if tag in ('ram','const'))
    permitted = {hex(n)+('ull' if n>0xffffffff else 'u') for n in literals}
    need(len(set(values))==len(values) and permitted.issuperset(values), f'operation literal: {case.pc:#x} {values}')
    if kernel.witness:
        typed_witness(case, kernel, values)
    return m[1]


def check_statement(text, case, allowed):
    pc, size = case.pc, case.size
    if case.kind == 'stop':
        need(case.why, 'empty stop')
        raw = json.dumps(case.ops, separators=(',',':'))
        need(text == f'return stop({pc:#x},{json.dumps(case.form)},{json.dumps(case.why)}); // {raw}', f'stop mismatch: {pc:#x}')
    elif case.kind == 'ret':
        need(text == f'return ret(m,{pc:#x},{size},0);', f'ret mismatch: {pc:#x}')
    elif case.kind == 'branch':
        prefix = f'return branch(0x0,{case.target:#x},{pc+size:#x},'
        need(text.startswith(prefix) and text.endswith(');'), f'branch envelope: {pc:#x}')
        expr = text[len(prefix):-2]
        if case.form == 'MOVSD.REP':
            need(case.target==pc and expr == f'move_string<4>(m,{pc:#x})', 'repeat transfer')
        else:
            return validate_operation(expr, case, allowed)
    else:
        need(case.kind == 'native' and text.endswith(';'), f'unapproved case: {pc:#x}')
        return validate_operation(text[:-1], case, allowed)


def check_text(source, cases, prefix, allowed):
    """Consume every byte including headers, declarations, block epilogues and sorted kernel groups."""
    offset, line = 0, 1
    def take(s):
        nonlocal offset, line
        need(source.startswith(s, offset), f'source grammar at line {line}: expected {s[:72]!r}')
        offset += len(s)
        line += s.count('\n')
    locations = [LOC_HEAD]
    used, blocks, band_count = set(), 0, 0
    witnesses = defaultdict(list)
    kernel_sites = 0
    block_starts = []
    for _, stream in groupby(cases, key=lambda c:c.pc>>16):
        band_count += 1
        take(BAND)
        declared = []
        while (m:= re.compile(r'(?:void|bool) (op_\w+)\(').match(source,offset)):
            need(m[1] in allowed, f'unknown kernel declaration: {m[1]}')
            declared.append(m[1])
            take(allowed[m[1]].decl)
        local = set()
        group = list(stream)
        count = 0
        for i,case in enumerate(group):
            if count==0:
                blocks += 1
                block_starts.append({'entry':hex(case.entry),'pc':hex(case.pc)})
                take(f'Transfer orphan_{case.pc:08x}([[maybe_unused]] Client& m,u32 pc) {{\nswitch(pc) {{\n')
            locations.append(f'{case.entry:#x}\t{case.end:#x}\t{case.pc:#x}\t{line}')
            take(f'case {case.pc:#x}:\n// guest {case.pc:#x} size={case.size} ops={len(case.ops)} kind={case.kind}\n')
            statement = source[offset:source.index('\n',offset)]
            name = check_statement(statement, case, allowed)
            if name:
                local.add(name)
                kernel_sites += 1
                kernel = allowed[name]
                if kernel.witness:
                    witnesses[name].append({'pc':hex(case.pc),'widths':case.selectors,'packet_sha256':case.packet_hash,
                                            'body_sha256':sha(kernel.body.encode()),'template':kernel.witness})
            take(statement+'\n')
            count += 1
            end = case.pc+case.size
            if (count==512 or i+1==len(group) or group[i+1].entry!=case.entry or group[i+1].pc!=end):
                if case.kind=='native':
                    take(f'return {{0x0,{end:#x}}};\n')
                block_starts[-1]['end'] = hex(end)
                take(DEFAULT)
                count = 0
        take('}\n')
        need(declared == sorted(local), 'declarations not exactly the used kernels')
        used.update(local)
    groups = defaultdict(list)
    for name in sorted(used):
        groups[name[-16]].append(name)
    for key in sorted(groups):
        take(prefix)
        for name in groups[key]:
            take(allowed[name].body)
        take('}\n')
    need(offset == len(source), f'extra source at line {line}')
    return ('\n'.join(locations)+'\n').encode(), {'kernels':len(used),'blocks':blocks,'bands':band_count,'lines':line-1,
                  'kernel_sites':kernel_sites,'exact_W42':len(used)-len(witnesses),'new':witnesses,'block_starts':block_starts}


def unique_pairs(pairs):
    result = dict(pairs)
    need(len(pairs) == len(result), 'duplicate JSON key')
    return result


def bundle(files, rows, prefix, allowed, index):
    need(set(files)=={'manifest.json','review.cpp','sites.tsv','locations.tsv'}, 'extra or missing file')
    expected_sites = ('\n'.join([SITE_HEAD,*(r.record() for r in rows)])+'\n').encode()
    need(files['sites.tsv']==expected_sites, 'unexpected owner, reason, target, kind or site identity')
    source = files['review.cpp'].decode('ascii')
    locs, report = check_text(source, rows, prefix, with_witnesses(source,allowed))
    need(files['locations.tsv']==locs, 'source map differs')
    pins = {k:sha(v) for k,v in files.items()}
    expected = dict(schema=1,scope='detached-source-only',runtime_authority=False,linked=False,predecessor_index=index,
                    roster=ROSTER,trial=PACKETS,owners=OWNERS,files={k:v for k,v in pins.items() if k!='manifest.json'},
                    entries=len({r.entry for r in rows}),rows=len(rows),kinds=Counter(r.kind for r in rows),
                    stops=Counter(r.why for r in rows if r.why),kernels=report['kernels'])
    manifest = json.loads(files['manifest.json'].decode('ascii'), object_pairs_hook=unique_pairs)
    need(json.dumps(manifest,sort_keys=True)==json.dumps(expected,sort_keys=True),'incorrect manifest or authority')
    return dict(report,files=pins)


def run(args):
    rows, verified, operations = baseline(args)
    approved_prefix, approved = approved_kernels(operations, {r.form for r in rows})
    pcs = {r.pc for r in rows}
    calls = [r for r in rows if r.form=='CALL']
    need(all(r.kind=='stop' for r in calls), 'activated CALL')
    report = dict(runtime_authority=False, linked=False, baseline=verified, index=args.baseline_index_sha,
                  catalog=CATALOG, sites=SITES, roster=ROSTER, trial=PACKETS, owners=OWNERS,
                  entries=len({r.entry for r in rows}), rows=len(rows), bytes=sum(r.size for r in rows),
                  ops=sum(len(r.ops) for r in rows), kinds=Counter(r.kind for r in rows),
                  stops=Counter(r.why for r in rows if r.why), call_holds=Counter(r.why for r in calls),
                  zero_owner_branch_targets_outside_view=[[hex(r.pc),hex(r.target)] for r in rows
                                                        if r.kind=='branch' and r.target not in pcs])
    if args.post is not None:
        need(args.post.absolute() == args.roster.absolute().parent/'sources' and args.post.resolve(strict=True)==args.post.absolute(), 'not canonical detached output')
        children = list(args.post.iterdir())
        need({p.name for p in children}=={'review.cpp','sites.tsv','locations.tsv','manifest.json'},'unexpected detached contents')
        files = {p.name:regular(p).read_bytes() for p in children}
        report['post'] = bundle(files,rows,approved_prefix,approved,args.baseline_index_sha)
        need(report['post']['files']['manifest.json']==MANIFEST, 'source differs from sealed W43 bundle')
    return report


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--root',type=Path,default=Path('.'))
    for name in ('baseline','roster'):
        cli.add_argument('--'+name,type=Path,required=True)
    for name in ('baseline-sha','baseline-catalog-sha','baseline-index-sha','roster-sha'):
        cli.add_argument('--'+name,required=True)
    cli.add_argument('--post',type=Path)
    try:
        print(json.dumps(run(cli.parse_args()),indent=2,sort_keys=True))
    except (OSError,ValueError,KeyError,TypeError,IndexError) as exc:
        cli.exit(1, f'Inert source refused: {exc}\n')
