"""Read-only W6/W9 startup evidence join. No binary access, instruction evaluator or client imports."""
from collections import Counter, defaultdict
import csv
import gzip
import hashlib
import json
from pathlib import Path
import re
import struct
import sys


# Half-open source windows. Include side arms, NOT a proposed execution trace.
WINDOWS = {
    0x694ce9: 0x694d7d,
    0x694ec8: 0x694f3d,
    0x694faa: 0x694fb4,
    0x69557c: 0x6955c1,
    0x695766: 0x6957fa,
}
SERVICES = {  # slot, W9 service, import, pre-call ESP, parameter bytes, ceiling, output (if any)
    0x69579b: (0x8a40d4, 'system_filetime', 'GetSystemTimeAsFileTime', 0x1fffd8, 4, 0x1ffffc, (0x1ffff0, 8)),
    0x6957a7: (0x8a404c, 'process_id', 'GetCurrentProcessId', 0x1fffdc, 0, 0x1ffffc, None),
    0x6957af: (0x8a408c, 'thread_id', 'GetCurrentThreadId', 0x1fffdc, 0, 0x1ffffc, None),
    0x6957b7: (0x8a4098, 'tick_count', 'GetTickCount', 0x1fffdc, 0, 0x1ffffc, None),
    0x6957c3: (0x8a4070, 'performance_counter', 'QueryPerformanceCounter', 0x1fffd8, 4, 0x1ffffc, (0x1fffe8, 8)),
    0x694d01: (0x8a4060, 'startup_info', 'GetStartupInfoA', 0x1fff80, 4, 0x1fff84, (0x1fff94, 68)),
    0x694d27: (0x8a4064, 'interlocked_compare_exchange', 'InterlockedCompareExchange', 0x1fff78, 12, 0x1fff84, (0xa74b14, 4)),
    0x694f2f: (0x8a451c, 'set_app', '__set_app_type', 0x1fff74, 4, 0x1fff78, (0x7ffd9000, 4)),
}
DIRECT = {
    0x694faa: (0x695766, 0x694faf, ''),
    0x694cf0: (0x69557c, 0x694cf5, ',FrameAction::open,88,0x6955c0,0x694ec2'),
    0x694d78: (0x695734, 0x694d7d, ''),
}
STOPS = {0x694d41: 'import:KERNEL32.dll!Sleep', 0x694d57: 'call-thunk',
         0x694f37: 'import:MSVCR80.dll!_encode_pointer'}
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'


def require(ok, detail):
    if not ok:
        raise ValueError(detail)


def pinned(path, expected):
    with path.open('rb') as f:
        got = hashlib.file_digest(f, 'sha256').hexdigest()
    require(got == expected, f'identity: {path}')
    return path


def owner(pc):
    return next((a for a, b in WINDOWS.items() if a <= pc < b), None)


def listing(w6):
    export = w6 / 'export'
    functions = pinned(export / 'functions.tsv', 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3')
    with functions.open(encoding='utf-8') as f:
        ranges = {int(r['entry_va'], 16): r['inclusive_ranges'].split(';')[0]
                  for r in csv.DictReader(f, delimiter='\t') if r['thunk'] == '0' and int(r['entry_va'], 16) in WINDOWS}
    stream = pinned(export / 'indexed/sho.text.jsonl.gz', 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a')
    index = pinned(stream.with_suffix('.gz.tsv'), '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665')
    with index.open() as f:
        band, = (r for r in csv.DictReader(f, delimiter='\t') if int(r['band_va'], 16) == 0x690000)
    rows = {}
    with stream.open('rb') as f:
        f.seek(int(band['file_offset']))
        lines = gzip.decompress(f.read(int(band['compressed_bytes']))).splitlines()
    require(len(lines) == int(band['instructions']), 'indexed member')
    for line in lines:
        pc = int(line[1:line.index(b',')])
        if owner(pc):
            require(pc not in rows, 'duplicate instruction')
            rows[pc] = json.loads(line)
    for a, b in WINDOWS.items():
        lo, hi = (int(s, 16) for s in ranges[a].split('-'))
        require(a == lo and b <= hi + 1, f'owner {a:x}')
        cursor = a
        for pc, size, _, _ in rows.values():
            if a <= pc < b:
                require(pc == cursor and 1 <= size <= 15, f'gap or overlap {pc:x}')
                cursor += size
        require(cursor == b, f'extent {a:x}')
    return rows


def sites(path):
    # Filter before parsing; the full ledger is separately authenticated.
    with path.open('rb') as f:
        header = next(f).decode().strip().split('\t')
        selected = (line.decode() for line in f if line.startswith((b'0x694', b'0x695')))
        return {int(r['va'], 16): r for r in csv.DictReader(selected, fieldnames=header, delimiter='\t')
                if owner(int(r['va'], 16))}


def snapshot(w9):
    g = w9 / 'generated'
    meta = pinned(g / 'generated.json', '826768a0f48765d1cb8114d3d881c599c7634cd16248ad056c3c4e19e600f26c')
    files = json.loads(meta.read_bytes())['files']
    for name in ('sites.tsv', 'services.tsv', 'program.cpp', 'image_data.cpp', 'image_data.json',
                 'bands/00690000.cpp', 'observed_header_fields.hpp', 'guest_command.hpp', 'vfs_bootstrap_catalog.hpp',
                 *(f'operations/{n:x}.cpp' for n in range(16))):
        pinned(g / name, files[name])
    require(files['sites.tsv'] == '6f6c986db0c7b4bdf11b35db8a252070791fe011e0a70ec79895a06b1ccffacd', 'W9 ledger')
    source = w9 / 'source/tools/lift'
    digest = hashlib.sha256()
    for path in sorted(source.rglob('*'), key=lambda p: p.relative_to(source).as_posix().lower()):
        if path.suffix in {'.hpp', '.cpp'}:
            digest.update(path.relative_to(source).as_posix().encode() + b'\0' + hashlib.sha256(path.read_bytes()).digest())
    require(digest.hexdigest() == 'ed97b1088a2ae4e782af9b4c66d43fee2fe5136bf6f075bfcf8bd2e303b17e55', 'W9 runtime snapshot')
    return digest.hexdigest()


def control(rows, ledger, g):
    program = (g / 'program.cpp').read_text()
    band = (g / 'bands/00690000.cpp').read_text()
    statements = {int(a, 16): line for a, line in re.findall(r'^case (0x69[0-9a-f]+):\n// guest [^\n]+\n([^\n]+)', band, re.M)}
    require('Program client{0x694faa,blocks,edges}' in program, 'entry')
    blocks = {}
    for a, b in WINDOWS.items():
        last, = re.findall(rf'^\{{{a:#x},(0x[0-9a-f]+),{a:#x},&fn_{a:08x}\}},$', program, re.M)
        blocks[a] = int(last, 16)
        require(blocks[a] >= b, f'dispatch extent {a:x}')
    require('{0x694ec2,0x6955c1,0x694ec7,FrameAction::close,88,0x6955d4,0x694cf0},' in program, 'partner')
    with (g / 'services.tsv').open() as f:
        imports = {int(r['va'], 16): (r['service'], r['import']) for r in csv.DictReader(f, delimiter='\t')
                   if owner(int(r['va'], 16))}
    require(imports.keys() == SERVICES.keys(), 'services')
    require({a: r['reason'] for a, r in ledger.items() if r['kind'] == 'stop'} == STOPS, 'stop set')
    require({a for a, r in ledger.items() if r['kind'] in ('call', 'initializer')} == DIRECT.keys(), 'direct set')
    esp = ['register', 16, 4]
    ram = ['space', 'ram', 0]
    four = ['const', 4, 4]
    pred = defaultdict(list)
    kernels = {}
    operands = {}
    for pc, n, mnemonic, ops in rows.values():
        r, src = ledger[pc], statements[pc]
        kind, resume = r['kind'], pc + n
        require((r['owner'], r['mnemonic'], int(r['size']), int(r['ops'])) ==
                (hex(owner(pc)), mnemonic, n, len(ops)), f'listing join {pc:x}')
        if kind in ('native', 'branch'):
            key, = re.findall(rf'(op_{mnemonic}_[a-f0-9]{{16}})\(m,{pc:#x}[,)]', src)
            kernels[pc] = key
            operands[pc] = tuple(int(x, 16) for x in re.findall(r',0x([0-9a-f]+)u', src))
        if kind == 'branch':
            target = int(r['target'], 16)
            jump = mnemonic == 'JMP'
            require(ops[-1][0] == ('BRANCH' if jump else 'CBRANCH') and ops[-1][2][0] == ['ram', target, 4], f'branch {pc:x}')
            # Side exits may leave the selected prefix without leaving the owner's block.
            destination, = (a for a, b in blocks.items() if a <= target < b)
            require(target in statements and (jump or destination == owner(pc)), f'branch target {pc:x}')
            dispatch = destination if jump else owner(pc)
            require(src == f'return branch({dispatch:#x},{target:#x},{resume:#x},{kernels[pc]}(m,{pc:#x}));', f'branch owner {pc:x}')
            if target in rows:
                require(owner(target) == dispatch, f'branch transfer {pc:x}')
                pred[target].append(pc)
            if jump:
                continue
        elif kind in ('service', 'call', 'initializer'):
            frame = [['INT_SUB', esp, [esp, four]], ['STORE', None, [ram, esp, ['const', resume, 4]]]]
            if kind == 'service':
                slot, service, name, *_ = SERVICES[pc]
                dll = 'MSVCR80' if service == 'set_app' else 'KERNEL32'
                require(imports[pc] == (service, f'{dll}.dll!{name}'), f'service ledger {pc:x}')
                tmp = ops[0][1]
                require(tmp[0] == 'unique' and tmp[2] == 4 and n == 6 and ops ==
                        [['COPY', tmp, [['ram', slot, 4]]], *frame, ['CALLIND', None, [tmp]]], f'import frame {pc:x}')
                require(src == f'local_call(m,{pc:#x},Service::{service});', f'service statement {pc:x}')
            else:
                target, expected, suffix = DIRECT[pc]
                require(n == 5 and resume == expected and r['target'] == hex(target) and
                        ops == [*frame, ['CALL', None, [['ram', target, 4]]]], f'call frame {pc:x}')
                edge = f'{{{pc:#x},{target:#x},{resume:#x}{suffix}}},'
                require(program.count(edge) == 1, f'authorized edge {pc:x}')
                fn = 'initialize_c' if pc == 0x694d78 else 'call'
                require(src == f'return {fn}(m,{owner(pc):#x},{pc:#x},{target:#x},{resume:#x});', f'call binding {pc:x}')
        elif kind == 'ret':
            ip = ['register', 644, 4]
            require(n == 1 and ops == [['LOAD', ip, [ram, esp]], ['INT_ADD', esp, [esp, four]], ['RETURN', None, [ip]]]
                    and src == f'return ret(m,{pc:#x},1,0);', f'plain return {pc:x}')
            continue
        elif kind == 'stop':
            require(src.startswith(f'return stop({pc:#x},"CALL","{STOPS[pc]}");'), f'stop binding {pc:x}')
            continue
        else:
            require(kind == 'native', f'unknown control kind {pc:x}')
        if resume in rows:
            require(owner(resume) == owner(pc), f'fallthrough owner {pc:x}')
            pred[resume].append(pc)
    return kernels, pred, operands


def memory_forms(pc, body, operands, mnemonic):
    # Inventory checked access forms from the immutable C++ text. The displacement
    # is a literal binding, not the result of evaluating a guest EA or register.
    accesses = re.findall(r's\.(load|store)\((s\.reg\(16,4\)|t0|p0),(\d+)[,)]', body)
    require(len(accesses) == body.count('s.load(') + body.count('s.store('), f'unknown memory form {pc:x}')
    for access, arg, width in accesses:
        if arg == 's.reg(16,4)':
            require(width == '4' and operands[-1] == 4 and
                    (mnemonic == 'PUSH' if access == 'store' else mnemonic in ('POP', 'LEAVE')), f'stack access {pc:x}')
            yield 'implicit stack'
            continue
        disp = operands[0]
        if 'HeaderStep ' in body or pc in (0x694eff, 0x694f0a):
            require(access == 'load' and width in ('2', '4') and 0x400000 <= disp < 0x401000, f'header {pc:x}')
            yield 'typed header' if 'HeaderStep ' in body else 'unmapped PE32+ arm'
            continue
        require(width == '4', f'nonword {pc:x}')
        if arg == 'p0':
            require(0xa0d000 <= disp <= 0xa74b24 - 4, f'non-data operand {pc:x}')
            yield 'RW image data'
        elif 'const Word t0=add(s.reg(20,4),p0,32);' in body:
            # Saved EBP anchors: 1ffff8 (ordinary) or 1ffffc (open helper and CRT).
            radius = 16 if owner(pc) == 0x695766 else 28
            require(2**32 - radius <= disp <= 2**32 - 4 and not disp % 4, f'frame displacement {pc:x}')
            yield 'frame relative'
        elif 'const Word t0=add(p0,s.reg(16,4),32);' in body:
            require(owner(pc) == 0x69557c and disp == 16, f'open helper displacement {pc:x}')
            yield 'open frame argument'
        elif 'const Word t0=add(exception_list_address,p0,32);' in body:
            require(disp == 0 or (disp == 24 and access == 'load'), f'TIB displacement {pc:x}')
            yield 'TIB'
        else:
            require(pc == 0x694d1b and 'const Word t0=add(s.reg(0,4),p0,32);' in body and
                    access == 'load' and disp == 4, f'unproved base {pc:x}')
            yield 'TIB Self + StackBase offset'


def operation_checks(g, rows, kernels, pred, operands):
    # Backward source def-use only. No register values or branch outcomes.
    bodies = {}
    wanted = set(kernels.values())
    for n in range(16):
        text = (g / f'operations/{n:x}.cpp').read_text()
        for name, body in re.findall(r'^(?:void|bool) (op_\w+)\([^\n]+\) \{(.*?)\n\}', text, re.M | re.S):
            if name in wanted:
                require(name not in bodies, 'duplicate operation')
                bodies[name] = body
    require(bodies.keys() == wanted, 'missing operation')
    def reaching(pc, flag, seen):
        require(pc not in seen and pred[pc], f'unproved flag {flag} at {pc:x}')
        result = set()
        for prev in pred[pc]:
            require(prev in kernels, f'flag crosses service/call {prev:x}')
            effects = re.findall(rf's\.(set_flag|invalidate|keep_unknown)\({flag}[,)]', bodies[kernels[prev]])
            if effects:
                require(effects[-1] == 'set_flag', f'unknown flag after {prev:x}')
                result.add(prev)
            else:
                result.update(reaching(prev, flag, seen | {pc}))
        return result
    reads, rmw, headers = {}, [], []
    memory = Counter()
    for pc, key in kernels.items():
        body = bodies[key]
        require(f'Step s(m,pc,{rows[pc][1]});' in body and body.count('s.retire();') == 1, f'operation width {pc:x}')
        if 'HeaderStep ' in body:
            headers.append(hex(pc))
        if rows[pc][2] == 'JMP':
            require('return true;' in body, f'unconditional branch {pc:x}')
        for off, width in re.findall(r's\.(?:reg|put)\((\d+),(\d+)[,)]', body):
            require(1 <= int(width) <= 4 and int(off) + int(width) <= 32, f'register width {pc:x}')
        require(body.count('s.store(') <= 1, f'multiple stores {pc:x}')
        memory.update(memory_forms(pc, body, operands[pc], rows[pc][2]))
        if 's.load(' in body.partition('s.store(')[2]:
            addr, width = re.search(r's\.store\((\w+),(\d+),', body).groups()
            loads = re.findall(r's\.load\((\w+),(\d+)\)', body)
            require(loads == [(addr, width)] * 2 and f'const Word {addr}=' in body, f'forwarding {pc:x}')
            rmw.append(hex(pc))
        for read in re.finditer(r's\.flag\((\d+)\)', body):
            flag = read[1]
            local = re.findall(rf's\.(set_flag|invalidate|keep_unknown)\({flag}[,)]', body[:read.start()])
            if local:
                require(local[-1] == 'set_flag', f'intra-operation flag {pc:x}')
                sources = {pc}
            else:
                sources = reaching(pc, flag, set())
            reads.setdefault(hex(pc), {})[flag] = list(map(hex, sorted(sources)))
    return {'unique_operations': len(wanted), 'checked_flag_definitions': reads,
            'same_word_store_forwarding': rmw, 'header_steps': headers, 'native_access_forms': memory}


def image_checks(g, checks, headers):
    binding = json.loads(pinned(checks / 'header-bindings.json', 'ecc0bd2ef18e4a4eb3d9ab8b7d774fe8c773674bb120e00ccbc71a0c78f79c64').read_bytes())
    require(binding['ok'] and headers == [r['site'] for r in binding['reads']], 'header steps')
    require([r['site'] for r in binding['unlowered_header_reads']] == ['0x694eff', '0x694f0a'], 'header exclusions')
    require(next(r['value'] for r in binding['reads'] if r['site'] == '0x694ee8') == '0x10b', 'PE32')
    bind = json.loads(pinned(checks / 'service-bindings.json', 'c146527775c9c025c1294077d74ad43075f94ac4a47d1310a4552aaeec90a683').read_bytes())
    require(bind['ok'] and bind['cpp_stopped'] == '0x694da1' and bind['callbacks'] == ['0x694ec8', '0x6958aa'], 'policy binding')
    metadata = json.loads((g / 'image_data.json').read_bytes())
    require(metadata['image_sha256'] == IMAGE and metadata['iat']['bytes'] == 0xa48, 'image identity')
    src = (g / 'image_data.cpp').read_text()
    pages = {int(a, 16): (rights, prefix) for a, rights, prefix in
             re.findall(r'^    \{0x([\da-f]+), Rights::(\w+), (.+)\},$', src, re.M)}
    require(len(pages) == metadata['pages'] and 0x400000 not in pages, 'image pages')
    for base, (rights, prefix) in pages.items():
        require(0x8a4000 <= base < 0xa79000 and not base % 4096, f'page {base:x}')
        require(rights == ('read_write' if 0xa0d000 <= base <= 0xa75000 else 'read'), f'rights {base:x}')
        require(prefix in ('{}', f'prefix(page_{base:x})'), f'page binding {base:x}')
    for base in (0x8a4000, 0x8a6000, 0xa14000, 0xa6b000, 0xa74000, 0xa75000):
        require(base in pages, f'missing page {base:x}')
    require(pages[0xa6b000][1] == pages[0xa74000][1] == '{}', 'zero tail for index, lock, state')
    for base, offset, expected in [(0x8a6000, 0x8d4, struct.pack('<III', 0, 0x694ec8, 0x6958aa)),
                                   (0x8a6000, 0x8e8, bytes(4)), (0xa75000, 0, bytes(60) + b'\1' + bytes(43))]:
        require(pages[base][1] != '{}', 'initialized page')
        start = src.index(f'constexpr pcode::u8 page_{base:x}[] =')
        data = bytes.fromhex(''.join(re.findall(r'\\x([0-9a-fA-F]{2})', src[start:src.index(';', start)])))
        require(len(data) <= 4096 and data.ljust(4096, b'\0')[offset:offset+len(expected)] == expected,
                f'page data {base + offset:x}')


def frames():
    # Independent half-open interval obligations from manually reviewed frame layouts.
    top = 0x200000
    entry = top - 12
    relocated = entry - (28 + 88)
    ceiling = top - (36 + 88)
    require(relocated + 4 == ceiling == 0x1fff84, 'open and close geometry')
    init_args = ceiling - 8
    held = init_args - 4
    require(held == 0x1fff78 and held + 12 == ceiling, 'C table frame')
    out = {}
    for pc, (_, name, _, pointer, size, bound, output) in SERVICES.items():
        require(0x100004 <= pointer <= pointer + size <= bound <= top, f'frame {pc:x}')
        require(bound == (held if pc == 0x694f2f else ceiling if owner(pc) == 0x694ce9 else top - 4), 'ceiling')
        if output:
            a, n = output
            require(a + n <= pointer - 4 or pointer + size <= a, f'pending or args overlap {pc:x}')
            require((0x100000 <= a and a + n <= top - 4) or (0xa0d000 <= a and a + n <= 0xa74b24)
                    or (0x7ffd9000 <= a and a + n <= 0x7ffd900c), f'output {pc:x}')
        out[hex(pc)] = {'service': name, 'pending': hex(pointer - 4), 'pre_call': hex(pointer),
                        'argument_bytes': size, 'ceiling': hex(bound),
                        'write': [hex(output[0]), hex(sum(output))] if output else None}
    return out


def audit(root):
    w6 = root / 'runs/sho-init-913311e'
    w9 = root / 'runs/sho-precision-913311e'
    g = w9 / 'generated'
    identity = snapshot(w9)
    rows = listing(w6)
    old = sites(pinned(w6 / 'generated/sites.tsv', 'be33506f6d394e3ffdaecf958d3ffe174bc66e99c4ae833b3432c3c345191c20'))
    ledger = sites(g / 'sites.tsv')
    require(old == ledger and rows.keys() == ledger.keys(), 'W6/W9 window disagreement')
    kernels, pred, operands = control(rows, ledger, g)
    details = operation_checks(g, rows, kernels, pred, operands)
    image_checks(g, w9 / 'checks', details['header_steps'])
    return {'scope': 'static window join and source obligations only; side arms included, no execution or reachability claim',
            'runtime_sha256': identity, 'instructions': len(rows), 'kinds': Counter(r['kind'] for r in ledger.values()),
            'explicit_stops': {hex(k): v for k, v in STOPS.items()}, 'service_layouts': frames(), **details}


if __name__ == '__main__':
    print(json.dumps(audit(Path(sys.argv[1])), indent=2))
