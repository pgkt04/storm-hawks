"""W41 inert comparison: hash exact allowed ledger and source literal differences.
No generated source is written, compiled, imported, evaluated or run. No runtime grant.
"""
import argparse
import bisect
import hashlib
import json
from pathlib import Path
import re
import struct
import sys

PE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
W38 = '8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26'
W40 = 'b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d'
OWNER = {W38: '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
         W40: 'fba59732862d3031a26971d836b84007f9c4244b866570c7be7ac5946fcd8954'}
EXPORT = {W38: 'runs/sho-script-owners-913311e/', W40: 'runs/sho-backward-methods-913311e/'}
ACTIVE = 'runs/sho-player-method-913311e/'
GEN = 'tools/lift/whole/generate.py'
NPOS = 'tools/lift/whole/npos_cells.py'
HEAD = b'entry\tname\tregistration\tslot\tdestination\tranges\n'
ROW = b'0x43d430\tplayer\t0x88f750\t0x8a4ee8\t0x43d3b0\t0043d3b0-0043d438\n'
LOW, ENTRY, END, HOLD = 0x43d3b0, 0x43d430, 0x43d439, 0x44ff10
CALLS = {0x43d3b4:0x6dfe20, 0x43d3c0:0x43d330, 0x43d3d4:0x6dfe60, 0x43d3f2:0x6d5670,
         0x43d409:0x6e0f80, 0x43d416:0x43d330, 0x43d41d:0x43d0d0}
BRANCHES = {0x43d3be:0x43d3d1, 0x43d3ca:0x43d422, 0x43d3e0:0x43d3fe,
            0x43d3ea:0x43d415, 0x43d3fc:0x43d415, 0x43d434:LOW}
BASE = (LOW, END, 0, 'orphan_0043d3b0')
SPLIT = [(LOW, ENTRY, ENTRY, 'part_0043d3b0'), (ENTRY, END, ENTRY, 'fn_0043d430')]
RAW = {0x687338:0x43d3e8, 0x994348:0x43d3c9, 0x99434c:0x43d3f9, 0x994350:0x43d429,
       0x9956a8:0x44fe40, 0x9956ac:0x44fe6b}


class Refusal(ValueError):
    pass


def need(ok, why):
    if not ok:
        raise Refusal(why)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def digest(path):
    with path.open('rb') as f:
        return hashlib.file_digest(f, 'sha256').hexdigest()


def signed(path, pin):
    data = path.read_bytes()
    need(sha(data) == pin, f'wrong SHA-256: {path}')
    return data


def canonical(obj, sort=False):
    return (json.dumps(obj, indent=2, sort_keys=sort) + '\n').encode()


def select(data):
    need(data in (HEAD, HEAD+ROW), 'only empty or the single exact player proposal is in scope')
    return data != HEAD


def projected_hash(data, changes):
    """Hash a sorted set of disjoint literal patches; never emit the patched source."""
    out = hashlib.sha256()
    view = memoryview(data)
    previous = 0
    for offset, old, new in sorted(changes, key=lambda c: c[0]):
        need(previous <= offset <= len(data) and data.startswith(old, offset), 'overlap or literal mismatch')
        out.update(view[previous:offset])
        out.update(new)
        previous = offset + len(old)
    out.update(view[previous:])
    return out.hexdigest()


def literal(data, old, new):
    need(data.count(old) == 1, 'absent or repeated source literal ' + str(old[:72]))
    return data.index(old), old, new


def inventory(base, files, cat):
    paths = {p.relative_to(base).as_posix():p for p in base.rglob('*')}
    expected = dict(files, **{'generated.json':cat})
    check_inventory(paths,expected)
    for name, p in paths.items():
        need(not p.is_symlink() and not getattr(p, 'is_junction', lambda:False)(), 'linked inventory item')
        if name in expected:
            need(p.is_file() and digest(p) == expected[name], 'unexpected bytes: '+name)
        else:
            need(p.is_dir(), 'missing directory: '+name)


def check_inventory(paths,expected):
    need(set(paths) == expected.keys() | {'operations', 'bands'}, 'inventory mismatch')


def baseline(a):
    s, c, i = a.baseline_sha, a.baseline_catalog_sha, a.baseline_index_sha
    need(s in OWNER, 'unknown baseline')
    run = 'runs/sho-string-sentinels-913311e' if s == W38 else EXPORT[W40]
    need(a.baseline.resolve()==(a.root/run/'generated').resolve(), 'wrong sealed baseline path')
    if s == W38:
        need((c, i) == ('6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64',
                        '808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5'), 'W38 seals')
    else:
        need((c,i) == ('096d298668de0944f70db195a4cac88372b27d1c7bae4914fd059645b38e3b66',
                       '83192b725c8da3ad34465d1c73b8f8bd74b31e4dbbd6be28651b13cd9639a356'), 'W40 seals')
    index = json.loads(signed(a.baseline.parent/'INDEX.json',i))
    cat = json.loads(signed(a.baseline/'generated.json',c))
    files, inputs = cat['files'], cat['inputs']
    need(index['input_sha256'] == inputs['client'] == PE and inputs['listing'] == LISTING and
         inputs['functions'] == OWNER[s] and files['sites.tsv'] == s and len(files) == 106 and
         not index['live_clearance'] and not index['observed_gameplay'], 'unsealed baseline')
    for key in ['generated.json','program.json','sites.tsv','services.tsv','switches.tsv']:
        need(index['integrity']['generated/'+key] == (c if key == 'generated.json' else files[key]), 'bad index join')
    inventory(a.baseline, files, c)
    export = a.root / EXPORT[s] / 'export'
    old = signed(export/'functions.tsv',OWNER[s])
    need(digest(export/'indexed/sho.text.jsonl.gz') == LISTING and
         digest(a.root/'tools/offline/checkpoints.tsv') == inputs['policy'], 'listing or policy mismatch')
    for name, pin in inputs['compiler'].items():
        need(name.startswith(('tools/', 'runs/sho-')) and '..' not in Path(name).parts, 'input name')
        path = a.baseline.parent/'source'/name if name in (GEN, NPOS) else a.root/name
        need(digest(path) == pin, 'compiler input changed: '+name)
    return cat, old, index['source_snapshot']


def held_observations(root):
    # Keep the raw word, its location, and the protected address in separate domains.
    # No directory parsing, effect attribution or entry selection depends on this.
    image = signed(root/'Storm Hawks Sky Race/dev/game/sho.exe',PE)
    nt = struct.unpack_from('<I',image,60)[0]
    sections = struct.unpack_from('<H',image,nt+6)[0]
    table = nt+24+struct.unpack_from('<H',image,nt+20)[0]
    image_base = struct.unpack_from('<I',image,nt+52)[0]
    need(image_base == 0x400000, 'image base')
    intervals = [struct.unpack_from('<III',image,table+40*i+12) for i in range(sections)]
    observations = []
    rows = {pc:f'{pc:#x}\t2\t4\t\tCALL\tstop\t\tnot-near-direct-call\n'.encode()
            for pc in (0x44fe97,0x44feb1)}
    for cell,word in RAW.items():
        rva = cell-image_base
        width = 5 if cell == 0x687338 else 4
        [offset] = [start+rva-lo for lo,n,start in intervals if lo <= rva and rva+width <= lo+n]
        raw = image[offset:offset+width]
        need(int.from_bytes(raw[:4],'little')==word, 'raw alias mismatch')
        item = {'cell':hex(cell),'file_offset':hex(offset),'original_bytes':raw.hex(),'raw_word':hex(word)}
        if width==5:
            rows[cell] = b'0x687338\t5\t3\t0x686f30\tCALL\tcall\t0x68b710\t\n'
            item['unchanged_ordinary_triple'] = ['0x687338','0x68b710','0x68733d']
        else:
            label = word+image_base
            rows[label] = f'{label:#x}\t4\t3\t\tMOV\tnative\t\t\n'.encode()
            rows[label+12] = f'{label+12:#x}\t5\t3\t\tCALL\tstop\t0x694b8e\tcall-unowned-resume\n'.encode()
            item.update(separate_resolved_va=hex(label), retained_unowned_stop=hex(label+12))
        observations.append(item)
    return observations,rows


def check_roles(block, entries):
    start, end, owner, symbol = block
    role = 'orphan' if owner == 0 else 'fn' if start == owner else 'part'
    need(start < end and symbol == f'{role}_{start:08x}' and (not owner or owner in entries) and
         (start == owner) == (start in entries) and not start < owner < end, 'wrong block entry/role')


def block_line(block):
    a,z,e,s = block
    return f'{{{a:#x},{z:#x},{e:#x},&{s}}},\n'.encode()


def program_layout(program, symbols, entries):
    decl, rest = program.split(b'static constinit const Block blocks[] = {\n')
    rows, edges = rest.split(b'};\nstatic constinit const std::array<CallEdge,')
    edge_count, rest = edges.split(b'> edges{{\n')
    raw_edges, suffix = rest.split(b'}};\n')
    need(suffix.startswith(b'static constinit const Program client{0x694faa,blocks,edges};\n'), 'entry changed')
    blocks = []
    for line in rows.splitlines(keepends=True):
        start,end,owner,name = line[1:-3].split(b',')
        b = (int(start,16),int(end,16),int(owner,16),name[1:].decode('ascii'))
        need((not blocks or blocks[-1][1] <= b[0]) and block_line(b) == line, 'block order or syntax')
        check_roles(b,entries)
        blocks.append(b)
    names = [b[3].encode() for b in blocks]
    need([b[0] for b in blocks if b[0]==b[2]] == sorted(entries) and BASE in blocks, 'entry domain mismatch')
    need(names == symbols.splitlines()[:len(blocks)] == re.findall(rb'^Transfer (\w+)\(Client&,u32\);$',decl,re.M), 'block symbols')
    return blocks, int(edge_count), raw_edges


SOURCE = re.compile(rb'^Transfer (\w+)\(\[\[maybe_unused\]\] Client& m,u32 pc\) \{\nswitch\(pc\) \{\n|'
                    rb'^case (0x[0-9a-f]+):\n// guest \2 size=(\d+) ops=(\d+) kind=(\w+)\n', re.M)


def cases(base, files, blocks):
    # All generated case domains are ordered by block start, including blocks crossing bands.
    current = None
    count = 0
    for name in sorted(x for x in files if x.startswith('bands/')):
        data = signed(base/name,files[name])
        for match in SOURCE.finditer(data):
            symbol = match[1]
            if symbol is not None:
                need(current is None or next_pc == current[1], 'incomplete block domain')
                current = blocks[count]
                next_pc = current[0]
                need(symbol == current[3].encode() and name == f'bands/{next_pc & ~65535:08x}.cpp', 'source block order')
                count += 1
                continue
            need(current is not None and int(match[2],16) == next_pc, 'noncontiguous case domain')
            next_pc += int(match[3])
            need(next_pc <= current[1], 'case spans a block boundary')
            yield current[2], match
    need(count == len(blocks) and next_pc == current[1], 'incomplete band inventory')


def changed_case(match, kind, target):
    data = match.string
    pc = int(match[2],16)
    resume = pc + int(match[3])
    line = data[match.end():data.index(b'\n',match.end())]
    if kind == b'stop':
        need(pc in CALLS and line.startswith(f'return stop({pc:#x},"CALL","call-unowned-resume"); // '.encode()),
             'stop statement mismatch')
        return [(match.start(5), b'stop', b'call'),
                (match.end(), line, f'return call(m,{ENTRY:#x},{pc:#x},{target:#x},{resume:#x});'.encode())]
    if kind == b'branch':
        need(line.startswith(f'return branch(0x0,{target:#x},{resume:#x},op_'.encode()) and
             line.endswith(f'(m,{pc:#x}));'.encode()), 'branch literal mismatch')
        return [(match.end()+len(b'return branch('),b'0x0',hex(ENTRY).encode())]
    need(kind in (b'native', b'ret'), 'unexpected case class')
    return []


def case_record(match, changes, active, target):
    first = match.start()
    last = match.string.index(b'\n',match.end())+1
    raw = match.string[first:last]
    relative = [(i-first,old,new) for i,old,new in changes]
    pc = int(match[2],16)
    before = sha(raw)
    after = projected_hash(raw,relative) if active and relative else before
    label = BASE[3] if not active else SPLIT[int(pc >= ENTRY)][3]
    return {'pc':hex(pc),'size':int(match[3]),'ops':int(match[4]),'target':None if target is None else hex(target),
            'pre_kind':match[5].decode(),'expected_kind':'call' if active and pc in CALLS else match[5].decode(),
            'expected_symbol':label,'before_case_sha256':before,'expected_case_sha256':after}


def check_inbound(inbound):
    need(inbound == BRANCHES and [pc for pc,t in inbound.items() if t in (LOW,ENTRY)] == [ENTRY+4],
         'foreign, missing, or misdirected inbound edge')


def scan(a, files, blocks, entries, active):
    inbound, additions, prior = {}, {}, {}
    observed, protected = held_observations(a.root)
    case_rows = []
    total, ops, returns, held = 0, 0, [], False
    patches = []
    out = hashlib.sha256()
    band = 'bands/00430000.cpp'
    with (a.baseline/'sites.tsv').open('rb') as f:
        out.update(next(f))
        for line, (owner,match) in zip(f,cases(a.baseline, files, blocks),strict=True):
            va,size,n,own,mnem,kind,t,reason = line[:-1].split(b'\t')
            need((va,size,n,kind) == (match[2],match[3],match[4],match[5]) and int(own or b'0',16) == owner,
                 'ledger case join '+str(va) if va != match[2] else 'ledger stamp or owner mismatch')
            pc = int(va,16)
            target = int(t,16) if t else None
            if pc in protected:
                need(protected.pop(pc) == line, 'held literal row changed')
            if target is not None and LOW <= target < END:
                need(kind == b'branch', 'non-branch inbound')
                inbound[pc] = target
            if kind in (b'call', b'initializer'):
                prior[pc] = target, pc+int(size)
            if pc == HOLD:
                held = not owner
            if LOW <= pc < END:
                total += 1
                ops += int(n)
                need(not own and ((pc in BRANCHES) == (kind == b'branch')), 'unsuitable candidate case')
                if pc == ENTRY:
                    need((total,mnem,size)==(47,b'MOV',b'4'), 'wrapper entry')
                if pc == ENTRY+4:
                    need((mnem,size,target)==(b'JMP',b'5',LOW), 'wrapper jump')
                if kind == b'ret':
                    returns.append(pc)
                edits = changed_case(match,kind,target)
                patches.extend(edits)
                case_rows.append(case_record(match,edits,active,target))
                if kind == b'stop':
                    need((mnem,size,target,reason) == (b'CALL',b'5',CALLS[pc],b'call-unowned-resume') and
                         target in entries and pc+5 < ENTRY, 'wrong call class, callee or continuation')
                    additions[pc] = target, pc+5
                    kind,reason = b'call',b''
                if active:
                    line = b'\t'.join((va,size,n,hex(ENTRY).encode(),mnem,kind,t,reason))+b'\n'
            out.update(line)
    need(held and total == 48 and returns == [0x43d3d0,0x43d414,0x43d42f] and additions.keys()==CALLS.keys(),
         'hold, count, return or call mismatch')
    check_inbound(inbound)
    need(not protected and prior.get(0x687338)==(0x68b710,0x68733d), 'missing preserved row or ordinary edge')
    for line in (a.baseline/'switches.tsv').read_bytes().splitlines()[1:]:
        data = line.split(b'\t')
        need(not any(LOW <= int(t,16) < END for t in [data[4], *data[-1].split(b',')]), 'switch inbound')
    if active:
        raw = signed(a.baseline/band,files[band])
        old = b'Transfer orphan_0043d3b0([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\n'
        tag = b'// FUN_0043d430 (entry 0x43d430)\n'
        guard = b'default: return stop(pc,"dispatch","unaligned instruction");\n}\n}\n'
        patches.append(literal(raw,old,tag+old.replace(BASE[3].encode(),SPLIT[0][3].encode())))
        patches.append(literal(raw,b'case 0x43d430:\n',guard+tag+old.replace(BASE[3].encode(),SPLIT[1][3].encode())+b'case 0x43d430:\n'))
        files[band] = projected_hash(raw,patches)
    files['sites.tsv'] = out.hexdigest()
    need(sum(r['before_case_sha256']!=r['expected_case_sha256'] for r in case_rows)==(13 if active else 0),
         'only seven call and six branch literal bodies may change')
    return prior, additions if active else {}, ops, observed, case_rows


def edge_fields(line,pc,target,resume):
    parts = line[1:-3].split(b',')
    need(line.startswith(b'{') and line.endswith(b'},\n') and parts[:3] ==
         [hex(v).encode() for v in (pc,target,resume)], 'edge order, site, callee or continuation')
    if len(parts) != 3:
        need(len(parts)==7 and parts[3] in (b'FrameAction::open',b'FrameAction::close'), 'unknown frame')
        need(pc != 0x687338, 'held record must remain ordinary')
        return True
    return False


def project_program(files, data, symbols, count, edges, prior, added, entries):
    need(count == len(prior), 'wrong edge count')
    pos = data.index(edges)
    frames = []
    old_targets = set()
    offsets = []
    for line,(pc,(target,resume)) in zip(edges.splitlines(keepends=True),prior.items(),strict=True):
        if edge_fields(line,pc,target,resume):
            frames.append(line)
        else:
            old_targets.add(target)
        offsets.append(pos)
        pos += len(line)
    need(len(frames)==16 and set(CALLS.values()) <= old_targets, 'frame or ordinary target domain')
    if added:
        offsets.append(pos)
        old_pcs = list(prior)
        for b in SPLIT:
            check_roles(b, entries | {ENTRY})
        names = [b[3].encode() for b in SPLIT]
        old = BASE[3].encode()
        need(not any(n in data or n in symbols for n in names), 'preexisting new symbol')
        files['link_symbols.txt'] = projected_hash(symbols,[literal(symbols,old,b'\n'.join(names))])
        changes = [literal(data,block_line(BASE),b''.join(map(block_line,SPLIT))),
                   literal(data,b'Transfer '+old+b'(Client&,u32);\n',
                           b''.join(b'Transfer '+n+b'(Client&,u32);\n' for n in names)),
                   literal(data,f'array<CallEdge,{count}>'.encode(),f'array<CallEdge,{count+len(added)}>'.encode())]
        for pc,(target,resume) in added.items():
            need(pc not in prior and target == CALLS[pc] and resume == pc+5, 'unexpected new edge')
            changes.append((offsets[bisect.bisect_left(old_pcs,pc)], b'',f'{{{pc:#x},{target:#x},{resume:#x}}},\n'.encode()))
        files['program.cpp'] = projected_hash(data,changes)
    return sha(b''.join(frames))


def owner_rows(old,functions):
    owner_lines = old.splitlines(keepends=True)
    function_lines = functions.splitlines(keepends=True)
    need([x.rsplit(b'\t',3)[0]+b'\n' for x in function_lines] == owner_lines, 'unjoined owners')
    entries = [int(x[:8],16) for x in owner_lines[1:]]
    need(entries == sorted(set(entries)) and not set(entries).intersection((LOW,ENTRY,HOLD)), 'owner domain')
    for row in owner_lines[1:]:
        if int(row[:8],16) in CALLS.values():
            need(row.split(b'\t')[2] == b'0', 'thunk callee')
    return set(entries),owner_lines,function_lines


def owner_delta(lines, row):
    index = bisect.bisect_left(lines,row,lo=1)
    lines.insert(index,row)
    return sha(b''.join(lines))


def unchanged_catalog(a, inp):
    need(a.generator_sha in (None,inp['compiler'][GEN]), 'unreviewed generator in empty post')
    return inp


def post_inputs(a, inp, snapshot, owner):
    # Existing authority and translator sources must stay byte-identical, except for
    # the independently supplied producer digest and exactly one npos digest field.
    compiler = inp['compiler'].copy()
    producer = signed(a.root/GEN,a.generator_sha)
    compiler[GEN] = a.generator_sha
    npos = (a.root/NPOS).read_bytes()
    need(npos.count(owner.encode()) == 1 and sha(npos.replace(owner.encode(),OWNER[W40].encode())) ==
         compiler[NPOS] == snapshot[NPOS], 'npos changed beyond pin')
    compiler[NPOS] = sha(npos)
    old = EXPORT[W40]
    keys = [k for k in compiler if k.startswith((old+'export/indexed/',old+'output/'))]
    need(len(keys) == 6, 'indexed and evidence sidecar roster')
    for key in keys:
        name = ACTIVE+key[len(old):]
        compiler[name] = compiler.pop(key)
        need(digest(a.root/name) == compiler[name], 'changed sidecar '+name)
    need(digest(a.root/ACTIVE/'export/indexed/sho.text.jsonl.gz') == LISTING and
         digest(a.root/ACTIVE/'export/functions.tsv') == owner and owner.encode() in producer, 'active export')
    for name in ('proposed.tsv','checks/preflight.json','checks/verified-owners.json'):
        key = ACTIVE+name
        pin = digest(a.root/key)
        need(pin.encode() in producer and (name != 'proposed.tsv' or pin == a.approved_sha), 'receipt not pinned: '+key)
        compiler[key] = pin
    # Normalize only these metadata edits to the sealed producer. The new path
    # constant must be distinct from all preexisting identifiers.
    prior = signed(a.baseline.parent/'source'/GEN,inp['compiler'][GEN])
    [var] = re.findall(rb"^([A-Z][A-Z_0-9]*) = REPO / 'runs/sho-player-method-913311e'$",producer,re.M)
    need(re.search(rb'\b'+var+rb'\b',prior) is None,'producer path name collision')
    delta = [literal(producer,var+b" = REPO / 'runs/sho-player-method-913311e'\n",b''),
             literal(producer,b"EXPORT = "+var+b" / 'export'\n",b"EXPORT = BACKWARD / 'export'\n"),
             literal(producer,owner.encode(),OWNER[W40].encode())]
    for name in ('proposed.tsv','checks/preflight.json','checks/verified-owners.json'):
        line = b'    '+var+f" / '{name}': '{compiler[ACTIVE+name]}',\n".encode()
        delta.append(literal(producer,line,b''))
    need(projected_hash(producer,delta) == inp['compiler'][GEN], 'producer changed beyond ownership evidence')
    return {**inp, 'compiler':compiler, 'functions':owner}


def verify(a):
    active = select(signed(a.approved,a.approved_sha))
    if a.post is not None and active:
        need(a.baseline_sha == W40 and a.generator_sha,'active generated post requires sealed W40 and producer SHA')
        need(a.post.resolve() == (a.root/ACTIVE/'generated').resolve() and
             a.owners.resolve() == (a.root/ACTIVE/'export/functions.tsv').resolve(),'active post paths')
    elif a.post is not None:
        need(a.baseline_sha == W40 and a.post.resolve()==a.baseline.resolve() and
             a.owners.resolve()==(a.root/EXPORT[W40]/'export/functions.tsv').resolve(),
             'empty post must be the signed unchanged W40 precursor')
    cat, old, snapshot = baseline(a)
    base, files = a.baseline, cat['files'].copy()
    entries, owner_lines, function_lines = owner_rows(old,signed(base/'functions.tsv',files['functions.tsv']))
    data = signed(base/'program.cpp',files['program.cpp'])
    symbols = signed(base/'link_symbols.txt',files['link_symbols.txt'])
    blocks,count,edges = program_layout(data,symbols,entries)
    helpers = []
    for name,pin in files.items():
        if name.startswith('operations/'):
            helpers.extend(re.findall(rb'^\w+ (op_\w+)\(Client&',signed(base/name,pin),re.M))
    need(len(helpers) == len(set(helpers)) == 7853 and sorted(helpers) == symbols.splitlines()[len(blocks):],
         'operation helper symbols')
    prior,added,ops,observed,case_rows = scan(a,files,blocks,entries,active)
    frames = project_program(files,data,symbols,count,edges,prior,added,entries)
    stats = json.loads(signed(base/'program.json',files['program.json']))
    need(stats['blocks'] == len(blocks) and stats['functions'] == len(entries) and
         stats['kinds']['call'] + stats['kinds']['initializer'] == count and
         stats['verified_frame_edges'] == 16 and stats['instructions'] == 1422697 and ops == 206, 'program counts')
    owner = OWNER[a.baseline_sha]
    if active:
        row = b'0043d430\tFUN_0043d430\t0\tDEFAULT\t137\t0043d3b0-0043d438'
        owner = owner_delta(owner_lines,row+b'\n')
        files['functions.tsv'] = owner_delta(function_lines,row+f'\t48\t{ops}\t0\n'.encode())
        stats['functions'] += 1
        stats['blocks'] += 1
        stats['orphan_instructions'] -= 48
        stats['kinds']['call'] += len(added)
        stats['kinds']['stop'] -= len(added)
        stats['stops']['call-unowned-resume'] -= len(added)
        files['program.json'] = sha(canonical(stats))
    changed = {name:v for name,v in files.items() if cat['files'][name] != v}
    need(len(changed) == (6 if active else 0), 'unexpected output delta')
    result = {'mode':'static forecast only', 'authority':False, 'cancelCallback':'held 0x44ff10',
              'approved_sha256':a.approved_sha, 'baseline_index':a.baseline_index_sha,
              'baseline_catalog':a.baseline_catalog_sha, 'baseline_sites':a.baseline_sha,
              'projected_sites':files['sites.tsv'], 'projected_owners':owner,
              'projected_functions':files['functions.tsv'], 'catalog_outputs':len(files),
              'changed_outputs':changed,'unchanged_outputs':len(files)-len(changed),
              'frames_sha256':frames,'changed_sites':48 if active else 0,
              'cases_checked':stats['instructions'],'functions':stats['functions'],'blocks':stats['blocks'],
              'orphans':stats['orphan_instructions'], 'edges':count+len(added),
              'inserted_triples':[[hex(pc),hex(t),hex(q)] for pc,(t,q) in added.items()],
              'inbound_targets':{hex(p):hex(t) for p,t in BRANCHES.items()},
              'foreign_direct_or_switch_into_player':0,
              'source_cases':case_rows,
              'preserved_raw_observations':observed,'held_not_near_direct_stops':['0x44fe97','0x44feb1'],
              'partition':[[hex(x),hex(z),hex(e),s,n] for (x,z,e,s),n in
                           (zip(SPLIT,(46,2)) if active else [(BASE,48)])]}
    if a.post is not None:
        need(a.owners_sha == owner and digest(a.owners) == owner,'post owner seal')
        inp = post_inputs(a,cat['inputs'],snapshot,owner) if active else unchanged_catalog(a,cat['inputs'])
        expected = sha(canonical({**cat,'files':files,'inputs':inp},True))
        inventory(a.post,files,expected)
        if active:
            for name,pin in snapshot.items():
                if name.startswith('tools/lift/') and name not in (GEN,NPOS):
                    if name in ('tools/lift/whole/check_local_services.py','tools/lift/whole/check_seals.py',
                                'tools/lift/whole/seal_snapshot.py'):
                        prior=signed(base.parent/'source'/name,pin)
                        if name.endswith('/seal_snapshot.py'):
                            old_line=b"             'tools/listing/owner_overlay.py', 'tools/listing/script_owners.py', 'tools/listing/backward.py',\n"
                            change=literal(prior,old_line,old_line+b"             'tools/listing/player_method.py',\n")
                        else:
                            change=literal(prior,OWNER[W40].encode(),owner.encode())
                        pin=projected_hash(prior,[change])
                    need(digest(a.root/name) == pin, 'changed lift source '+name)
        result.update(mode='verified static generated post',post_catalog=expected,compiler_inputs=len(inp['compiler']))
    return result


def controls():
    rejected = []
    source = b'fn_0000000f\npart_00000008\n'
    records = b'{0x11,0x33,0x16},\n{0x22,0x44,0x27},\n'
    original = {0x11:(0x33,0x16),0x22:(0x44,0x27)}
    inventory_names = {'bands','operations','domain.tsv'}
    for label,fn,args in [
        ('duplicate proposal',select,(HEAD+ROW+ROW,)), ('cancelCallback',select,(HEAD+ROW.replace(b'player',b'cancelCallback'),)),
        ('extra field',select,(HEAD+ROW[:-1]+b'\textra\n',)), ('CRLF',select,(HEAD.replace(b'\n',b'\r\n'),)),
        ('reversed roles',check_roles,((10,14,14,'fn_0000000a'),{14})),
        ('hidden entry',check_roles,((10,19,14,'part_0000000a'),{14})),
        ('missing owner',check_roles,((10,14,14,'part_0000000a'),{15})),
        ('foreign direct edge',check_inbound,({1:2},)),
        ('missing symbol',literal,(source,b'fn_00000008',b'new')),
        ('extra output',check_inventory,(inventory_names|{'extra.tsv'},{'domain.tsv':None})),
        ('missing output',check_inventory,(inventory_names-{'domain.tsv'},{'domain.tsv':None})),
        ('altered guard',literal,(b'guard = changed',b'guard = intact',b'keep')),
        ('reordered edges',edge_fields,(records.splitlines(keepends=True)[1],0x11,0x33,0x16)),
        ('foreign resume',edge_fields,(records.splitlines(keepends=True)[1],0x22,0x44,0x17)),
        ('invalid frame',edge_fields,(b'{0x11,0x33,0x16,FrameAction::invented,1,2,3},\n',0x11,0x33,0x16)),
        ('edge count',project_program,({},records,source,3,records,original,{},set())),
        ('overlapping edits',projected_hash,(b'abc',[(0,b'ab',b'd'),(1,b'b',b'f')])),
        ('wrong old literal',projected_hash,(b'abc',[(1,b'a',b'c')])),
        ('non-unique literal',literal,(b'ababc',b'ab',b'c'))]:
        try:
            fn(*args)
        except Refusal:
            rejected.append(label)
        else:
            raise Refusal('failed adverse control: '+label)
    need(not select(HEAD) and select(HEAD+ROW),'scope controls')
    check_inventory(inventory_names,{'domain.tsv':None})
    need(not edge_fields(records.splitlines(keepends=True)[0],0x11,0x33,0x16),'ordinary edge control')
    need(projected_hash(b'abc',[(1,b'',b'd'),(1,b'',b'e')])==sha(b'adebc'), 'stable ordered edge insertions')
    check_roles((10,14,14,'part_0000000a'),{14})
    check_roles((14,17,14,'fn_0000000e'),{14})
    need(projected_hash(b'abc',[(1,b'b',b'x')]) == sha(b'axc'), 'literal positive control')
    return {'authority':False,'rejected':rejected}


def cli():
    p = argparse.ArgumentParser(description=__doc__)
    if sys.argv[1:] == ['--controls']:
        return controls()
    for key in ('root','baseline','approved'):
        p.add_argument('--'+key,type=Path,required=True)
    for key in ('baseline-sha','baseline-catalog-sha','baseline-index-sha','approved-sha'):
        p.add_argument('--'+key,required=True)
    p.add_argument('--post',type=Path)
    p.add_argument('--owners',type=Path)
    p.add_argument('--owners-sha')
    p.add_argument('--generator-sha')
    a = p.parse_args()
    need((a.post is not None)==(a.owners is not None)==(a.owners_sha is not None) and
         (not a.generator_sha or a.post is not None), 'post arguments must be grouped')
    return verify(a)


if __name__ == '__main__':
    try:
        print(json.dumps(cli(),sort_keys=True,indent=2))
    except (OSError, ValueError, KeyError, IndexError, TypeError) as error:
        sys.exit('HOLD: '+str(error))
