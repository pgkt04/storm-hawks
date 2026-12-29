"""Synthetic fixture for check_local_services.py. No client bytes, names of client functions or generated files."""
from dataclasses import replace
import hashlib
from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import check_local_services as audit

BASE, TEXT = 0x400000, 0x401000
SERVICES = list(audit.ABI)
MAIN, FRAME, ORPHAN, OPEN = 0x401000, 0x401100, 0x401120, 0x401140
SLOT, CALL_AT = {}, {}
IMPORT_STUB = {s: 0x401180 + 16 * i for i, s in enumerate(sorted(audit.STUBBED))}
BOOT, C_STUB, CPP_STUB, FP_STUB = 0x4010a0, 0x4011a0, 0x4011b0, 0x4011c0
INIT, BLOCKED, DATA, EXTRA, PRECISION = BOOT+10, BOOT+15, BOOT+20, BOOT+27, BOOT+32
STARTUP_IMPORTS = {s: (audit.CRT, s) for s in ('_acmdln', '_initterm', '_initterm_e')}
ALL = audit.ABI | STARTUP_IMPORTS | audit.OPTIONAL
CPP_REASON = 'offline:crt.constructor_dispatch'
NEW, ARRAY, EXTRA_MODULE = 0x4011d0, 0x4011e0, PRECISION + 8
LIBRARY_SLOTS = {}
# Only the reviewed caller PCs are fixed. Synthetic thunks, import slots, owners and host records.
LIBRARY_CALLS = {0x401212: 'allocate_array', 0x40349a: 'module_file_name', 0x41f14f: 'allocate_new',
                 0x62317e: 'allocate_new', 0x811b82: 'allocate_new'}
DIRECT = '''void local_call(Client& m, u32 pc, Service service) {
    const u8 length = (service == Service::memory_copy || service == Service::memory_set ||
                       service == Service::allocate_new || service == Service::allocate_array ||
                       service == Service::control_precision) ? 5 : 6;
    Step step(m, pc, length);
    local_call_body(m, step, {pc, length, Site::whole_instruction}, service);
}
'''


def pack(*words):
    return struct.pack(f'<{len(words)}I', *words)


def image(wide, sections, imports=(0, 0)):
    """Minimal PE with named (rva, bytes) sections."""
    optional = bytearray(240 if wide else 224)
    struct.pack_into('<H', optional, 0, 0x20b if wide else 0x10b)
    struct.pack_into('<I', optional, 16, TEXT - BASE)
    struct.pack_into('<Q' if wide else '<I', optional, 24 if wide else 28, 0x140000000 if wide else BASE)
    struct.pack_into('<II', optional, (112 if wide else 96) + 8, *imports)
    out = bytearray(b'MZ'.ljust(0x3c, b'\0') + pack(0x40) + b'PE\0\0' + struct.pack('<HH12xHH', 0, len(sections), len(optional), 0)
                    + optional)
    at = 0x400
    for name, (rva, data) in sections.items():
        out += name.encode().ljust(8, b'\0') + pack(len(data), rva, len(data), at) + bytes(16)
        at += len(data)
    out = out.ljust(0x400, b'\0')
    for _, data in sections.values():
        out += data
    return bytes(out)


def import_section(rva, symbols, slots):
    data = bytearray(0x800)
    at, tables, groups = 0x400, 0x100, {}
    for service, shape in symbols.items():
        groups.setdefault(shape[0], []).append(service)

    def put(raw):
        nonlocal at
        here = at
        data[here:here + len(raw)] = raw
        at += len(raw) + len(raw) % 2
        return rva + here

    for i, (module, names) in enumerate(groups.items()):
        thunks = pack(*[put(b'\0\0' + symbols[s][1].encode() + b'\0') for s in names], 0)
        lookup, table = tables, tables + 0x80
        tables += 0x100
        data[lookup:lookup + len(thunks)] = data[table:table + len(thunks)] = thunks
        data[i * 20:i * 20 + 20] = pack(rva + lookup, 0, 0, put(module.encode() + b'\0'), rva + table)
        slots.update({s: BASE + rva + table + 4 * j for j, s in enumerate(names)})
    data[0x700:0x70c] = pack(0, MAIN, FRAME)
    return bytes(data)


def fixture(precision=False, libraries=False, paths=False):
    abi = audit.ABI | (audit.OPTIONAL if precision else {})
    rva, symbols, slots = 0x2000, ALL, SLOT
    if libraries:
        abi.update(audit.LIBRARIES)
        rva, slots = 0x500000, LIBRARY_SLOTS
        symbols = ALL | {s: abi[s] for s in ('module_file_name', 'allocate_new')}
    if paths:
        assert precision and libraries
        abi.update(audit.PATH_ABI)
        symbols = symbols | audit.PATH_ABI | {'alternate_path': (audit.K32, 'GetFullPathNameA')}
    imports = import_section(rva, symbols, slots)
    key = BASE + rva + 0x720
    if paths:
        imports = imports[:0x720] + b'BW_RES_PATH\0' + imports[0x72c:]
    opening = (b'\x68' + pack(0) + b'\x64\xff\x35' + bytes(4) + bytes.fromhex('8b442410896c24108d6c24102be0535657')
               + b'\x90\x64\xa3' + bytes(4) + b'\xc3')
    closing = bytes.fromhex('8b4df064890d00000000595f5f5e5b8be55d51c3')
    close = OPEN + len(opening)
    rows, code = [], bytearray(b'\xcc') * (max(LIBRARY_CALLS) + 16 - TEXT if libraries else 0x200)
    code[OPEN - TEXT:close + len(closing) - TEXT] = opening + closing

    def emit(va, raw, owner, form, kind, target='', reason='', ops=3):
        code[va - TEXT:va - TEXT + len(raw)] = raw
        rows.append((va, len(raw), ops, owner, form, kind, target, reason))
        return va + len(raw)

    pc = MAIN
    grants = ['pc\towner\tresume\tthunk\tslot\tmodule\tname\tservice\tcall_bytes\tthunk_bytes\n']
    for s in SERVICES:
        CALL_AT[pc] = s
        if s in IMPORT_STUB:
            thunk = IMPORT_STUB[s]
            jump = b'\xff\x25' + pack(slots[s])
            code[thunk - TEXT:thunk - TEXT + 6] = jump
            call = b'\xe8' + struct.pack('<i', thunk - pc - 5)
            grants.append(f'{pc:#x}\t{MAIN:#x}\t{pc+5:#x}\t{thunk:#x}\t{slots[s]:#x}\t{abi[s][0]}\t{abi[s][1]}\t{s}\t{call.hex()}\t{jump.hex()}\n')
            pc = emit(pc, call, MAIN, 'CALL', 'service', hex(thunk))
        else:
            pc = emit(pc, b'\xff\x15' + pack(slots[s]), MAIN, 'CALL', 'service', ops=4)
    main_end = emit(pc, b'\xc3', MAIN, 'RET', 'ret')
    effects = dict(CALL_AT)
    for va, name in ((C_STUB, '_initterm_e'), (CPP_STUB, '_initterm'), (FP_STUB, 'control_precision')):
        code[va-TEXT:va-TEXT+6] = b'\xff\x25' + pack(slots[name])
    emit(BOOT, b'\x68' + pack(BASE + rva + 0x70c), BOOT, 'PUSH', 'native')
    emit(BOOT+5, b'\x68' + pack(BASE + rva + 0x700), BOOT, 'PUSH', 'native')
    emit(INIT, b'\xe8' + pack(C_STUB-INIT-5), BOOT, 'CALL', 'initializer', hex(C_STUB))
    emit(BLOCKED, b'\xe8' + pack(CPP_STUB-BLOCKED-5), BOOT, 'CALL', 'stop', hex(CPP_STUB), CPP_REASON)
    emit(DATA, b'\xa1' + pack(slots['_acmdln']), BOOT, 'MOV', 'data', ops=1)
    emit(DATA+5, b'\x8b\x30', BOOT, 'MOV', 'native', ops=2)
    # A newly owned E8 which the prior evidence did not grant.
    thunk = IMPORT_STUB['memory_copy']
    pc = emit(EXTRA, b'\xe8' + pack(thunk-EXTRA-5), BOOT, 'CALL', 'stop', hex(thunk), 'call-thunk')
    if precision:
        effects[pc] = 'control_precision'
        pc = emit(pc, b'\xe8' + pack(FP_STUB-pc-5), BOOT, 'CALL', 'service', hex(FP_STUB))
        pc = emit(pc, b'\x83\xc4\x0c', BOOT, 'ADD', 'native')
    if libraries:
        for name in ('module_file_name', 'allocate_new'):
            pc = emit(pc, b'\xff\x15' + pack(slots[name]), BOOT, 'CALL', 'stop',
                      reason='import:' + '!'.join(abi[name][:2]), ops=4)
        for dest in (NEW, ARRAY):
            pc = emit(pc, b'\xe8' + pack(dest-pc-5), BOOT, 'CALL', 'stop', hex(dest), 'call-thunk')
    if paths:
        for s in ('canonicalize_path', 'resource_environment', 'alternate_path'):
            pc = emit(pc, b'\xff\x15' + pack(slots[s]), BOOT, 'CALL', 'stop',
                      reason='import:' + '!'.join(symbols[s][:2]), ops=4)
        pc = emit(pc, b'\x8b\x1d' + pack(slots['resource_environment']), BOOT, 'MOV', 'stop',
                  reason='import-value:MSVCR80.dll!getenv', ops=1)
    boot_end = emit(pc, b'\xc3', BOOT, 'RET', 'ret')
    pc = emit(emit(FRAME, b'\x6a\x10', FRAME, 'PUSH', 'native'), b'\x68' + pack(0x402700), FRAME, 'PUSH', 'native')
    sites = []
    for target in (OPEN, MAIN, close):
        sites.append(pc)
        pc = emit(pc, b'\xe8' + struct.pack('<i', target - pc - 5), FRAME, 'CALL', 'call', hex(target))
    frame_end = emit(pc, b'\xc3', FRAME, 'RET', 'ret')
    emit(ORPHAN, b'\xff\x15' + pack(slots['process_id']), 0, 'CALL', 'stop', reason='import:orphan', ops=4)
    # The helper bodies are located by bytes; their instructions add nothing to this fixture.
    spans = [(MAIN, main_end), (BOOT, boot_end), (FRAME, frame_end), (OPEN, close), (close, close + len(closing)), (FP_STUB, FP_STUB+6)]
    functions = '\n'.join(['entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges'] +
                          [f'{a:#x}\tf\t0\tx\t{b - a}\t{a:#x}-{b - 1:#x}' for a, b in spans] +
                          [f'{t:#x}\tstub\t1\tx\t6\t{t:#x}-{t + 5:#x}' for t in (*IMPORT_STUB.values(), C_STUB, CPP_STUB)]) + '\n'
    open_site, plain_site, close_site = sites
    edges = [(INIT, C_STUB, INIT+5, None), (open_site, OPEN, open_site + 5, (1, 16, close - 1, close_site)), (plain_site, MAIN, plain_site + 5, None),
             (close_site, close, close_site + 5, (2, 16, close + len(closing) - 1, open_site))]
    blocks = [(MAIN, main_end, MAIN, 'fn_00401000'), (BOOT, boot_end, BOOT, f'fn_{BOOT:08x}'), (FRAME, frame_end, FRAME, f'fn_{FRAME:08x}'),
              (ORPHAN, ORPHAN + 6, 0, f'orphan_{ORPHAN:08x}')]
    if libraries:
        end = emit(NEW, b'\xff\x25' + pack(slots['allocate_new']), NEW, 'JMP', 'stop', reason='indirect-or-local-branch', ops=1)
        tail = emit(ARRAY, b'\xe9' + struct.pack('<i', NEW-ARRAY-5), ARRAY, 'JMP', 'stop', hex(NEW), 'out-of-body-branch', ops=1)
        for a, b in ((NEW, end), (ARRAY, tail)):
            functions += f'{a:#x}\tstub\t1\tx\t{b-a}\t{a:#x}-{b-1:#x}\n'
            blocks.append((a, b, a, f'fn_{a:08x}'))
        for va, service in LIBRARY_CALLS.items():
            effects[va] = service
            if service == 'module_file_name':
                pc = emit(va, b'\xff\x15' + pack(slots[service]), va, 'CALL', 'service', ops=4)
            else:
                dest = ARRAY if service == 'allocate_array' else NEW
                pc = emit(va, b'\xe8' + struct.pack('<i', dest-va-5), va, 'CALL', 'service', hex(dest))
                if va == 0x62317e:
                    pc = emit(pc, b'\x8b\xf8', va, 'MOV', 'native', ops=1)
                pc = emit(pc, b'\x83\xc4\x04', va, 'ADD', 'native', ops=9)
            end = emit(pc, b'\xc3', va, 'RET', 'ret')
            functions += f'{va:#x}\tf\t0\tx\t{end-va}\t{va:#x}-{end-1:#x}\n'
            blocks.append((va, end, va, f'fn_{va:08x}'))
    if paths:
        for va, home, s in ((0x403739, 0x403570, 'canonicalize_path'), (0x404204, 0x404190, 'resource_environment')):
            if s == 'canonicalize_path':
                emit(va-6, b'\x50', home, 'PUSH', 'native')
                emit(va-5, bytes.fromhex('8d 4c 24 70'), home, 'LEA', 'native')
                emit(va-1, b'\x51', home, 'PUSH', 'native')
            else:
                emit(va-5, b'\x68' + pack(key), home, 'PUSH', 'native')
            effects[va] = s
            pc = emit(va, b'\xff\x15' + pack(slots[s]), home, 'CALL', 'service', ops=4)
            if s == 'canonicalize_path':
                pc = emit(pc, b'\x85\xc0', home, 'TEST', 'native', ops=9)
            else:
                pc = emit(pc, b'\x8b\xf0', home, 'MOV', 'native', ops=1)
                pc = emit(pc, b'\x83\xc4\x04', home, 'ADD', 'native', ops=9)
            end = emit(pc, b'\xc3', home, 'RET', 'ret')
            functions += f'{home:#x}\tf\t0\tx\t{end-home}\t{home:#x}-{end-1:#x}\n'
            blocks.append((home, end, home, f'fn_{home:08x}'))
        blocks.sort()
        rows.sort()
        effects = dict(sorted(effects.items()))
    bands = {}
    for lo, hi, owner, name in blocks:
        band = bands.setdefault(f'bands/{lo & ~0xffff:08x}.cpp', ['#include "service.hpp"\nnamespace whole {\n'])
        band.append(f'Transfer {name}([[maybe_unused]] Client& m,u32 pc) {{\nswitch(pc) {{\n')
        for va, size, ops, _, form, kind, target, reason in rows:
            if lo <= va < hi:
                step = dict(service=lambda: f'local_call(m,{va:#x},Service::{effects[va]});',
                            data=lambda: f'load_command_cell(m,{va:#x});',
                            initializer=lambda: f'return initialize_c(m,{owner:#x},{va:#x},{target},{va+size:#x});',
                            ret=lambda: f'return ret(m,{va:#x},1,0);', native=lambda: f'op_PUSH_0(m,{va:#x});',
                            call=lambda: f'return call(m,{owner:#x},{va:#x},{target},{va + size:#x});',
                            stop=lambda: f'return stop({va:#x},"{form}","{reason}"); // []')[kind]()
                band.append(f'case {va:#x}:\n// guest {va:#x} size={size} ops={ops} kind={kind}\n{step}\n')
        band.append('default: return stop(pc,"dispatch","unaligned instruction");\n}\n}\n')

    def edge(site, target, resume, frame):
        kind = {1: 'open', 2: 'close'}
        extra = f',FrameAction::{kind[frame[0]]},{frame[1]},{frame[2]:#x},{frame[3]:#x}' if frame else ''
        return f'{{{site:#x},{target:#x},{resume:#x}{extra}}},\n'

    program = ('#include "program.hpp"\nnamespace whole {\nstatic constinit const Block blocks[] = {\n'
               + ''.join(f'{{{a:#x},{b:#x},{c:#x},&{n}}},\n' for a, b, c, n in blocks) + '};\n'
               + f'static constinit const std::array<CallEdge,{len(edges)}> edges{{{{\n' + ''.join(edge(*e) for e in edges)
               + '}};\n' + f'static constinit const Program client{{{MAIN:#x},blocks,edges}};\n'
               'const Program& program() { return client; }\n}\n')
    files = {rel: ''.join(band) + '}\n' for rel, band in bands.items()}
    files['program.cpp'] = program
    # Linked stand-in: one host function per block, argument setup as Clang -O0 emits it.
    host, symbols = bytearray(b'\xc3\xc3\xc3'.ljust(16, b'\x90')), {}
    for lo, hi, _, name in blocks:
        symbols[name] = 0x1000 + len(host)
        for va, *_, kind, _, _ in rows:
            if not lo <= va < hi:
                continue
            if kind == 'service':
                n = list(abi).index(effects[va])
                host += b'\xba' + pack(va) + (b'\x41\xb8' + pack(n) if n else b'\x45\x31\xc0')
                host += b'\xe8' + struct.pack('<i', -len(host) - 5)
            elif kind == 'data':
                host += b'\xba' + pack(va)
                host += b'\xe8' + struct.pack('<i', 1-len(host)-5)
            elif kind == 'initializer':
                host += b'\xba' + pack(BOOT) + b'\x41\xb8' + pack(va) + b'\x41\xb9' + pack(C_STUB) + b'\xc7\x44\x24\x20' + pack(va+5)
                host += b'\xe8' + struct.pack('<i', 2-len(host)-5)
        host += b'\xc3'
    records = b''.join(audit.EDGE_RECORD.pack(*e[:3], *(e[3] or (0, 0, 0, 0))) for e in edges)
    table = b''.join(audit.BLOCK_RECORD.pack(*b[:3], 0x140000000 + symbols[b[3]]) for b in blocks)
    program_rva, client_rva = 0x1000 + len(host), 0x3000 + len(records) + len(table)
    host += b'\x48\x8d\x05' + pack(client_rva-program_rva-7) + b'\xc3'
    client_record = struct.pack('<I4xQQQQ', MAIN, 0x140003000+len(records), len(blocks), 0x140003000, len(edges))
    linkmap = ''.join(f'{rva:08x} 00000000     0                 whole::{name}\n' for name, rva in
                      [('local_call(whole::Client&, unsigned int, whole::Service)', 0x1000), ('edges', 0x3000),
                       ('load_command_cell(whole::Client&, unsigned int)', 0x1001), ('client', client_rva), ('program()', program_rva),
                       ('initialize_c(whole::Client&, unsigned int, unsigned int, unsigned int, unsigned int)', 0x1002),
                       ('blocks', 0x3000 + len(records)), *((f'{n}(whole::Client&, unsigned int)', r) for n, r in symbols.items())])
    client = image(False, {'.text': (0x1000, bytes(code)), '.rdata': (rva, imports)}, (rva, 60))
    boolean = {True: 'true', False: 'false'}
    compiled = audit.RUNTIME + list(files)
    objects = [f'CMakeFiles/skyrace-offline.dir/{n}.obj' for n in compiled]
    roots = ['C$:/lift/'] * len(audit.RUNTIME) + ['C$:/out/'] * len(files)
    return audit.Evidence(
        client=client, client_sha256=hashlib.sha256(client).hexdigest(), functions=functions,
        sites=[audit.SITES + '\n'] + ['\t'.join([hex(v), str(n), str(o), hex(w) if w else '', f, k, t, r]) + '\n'
                                    for v, n, o, w, f, k, t, r in rows],
        effects='va\tservice\timport\n' + ''.join(f'{va:#x}\t{s}\t{"!".join(abi[s][:2])}\n' for va, s in effects.items()),
        grants=''.join(grants), headers=list(audit.HEADERS), roots={'runtime': 'C:/lift/', 'generated': 'C:/out/'},
        denied={BLOCKED: CPP_REASON},
        manifest='service\tmodule\tname\tslot\n' + ''.join(f'{s}\t{a[0]}\t{a[1]}\t{slots[s]:#x}\n' for s, a in audit.ABI.items() if s not in audit.STUBBED),
        sources='set(WHOLE_SOURCES\n' + ''.join(f'  "${{CMAKE_CURRENT_LIST_DIR}}/{n}"\n' for n in files) + ')\n',
        cmake='include("${CLIENT_SOURCE}/sources.cmake")\nadd_executable(skyrace-offline ' + ' '.join(audit.RUNTIME)
              + ' ${WHOLE_SOURCES})\n',
        source=files, service_hpp='enum class Service {\n    ' + ', '.join(abi) + '\n};\n',
        service_cpp='Signature signature(u32 pc, Service service) {\n    switch (service) {\n' + ''.join(
            f'    case Service::{s}: return {{{a[2]}, {boolean[a[3]]}, {boolean[a[4]]}}};\n' for s, a in abi.items())
            + '    default: throw 0;\n    }\n}\n' + (DIRECT if libraries else ''),
        ninja=''.join(f'build {o}: CXX {r}{n} || order\n  FLAGS = -O3 -DNDEBUG -O0\n  INCLUDES = -IC:/lift/whole -IC:/out -IC:/lift\n\n' for o, r, n in zip(objects, roots, compiled))
              + f'build skyrace-offline.exe: LINK {" ".join(objects)} | libs\n',
        linked=image(True, {'.text': (0x1000, bytes(host)), '.rdata': (0x3000, records + table + client_record)}), linkmap=linkmap)


GOOD = fixture()
CALLS = list(CALL_AT)
MAIN_END = CALLS[-1] + 6 + 1  # six-byte FF15 followed by RET
ID = CALLS[SERVICES.index('process_id')]
OPEN_SITE = FRAME + 7
BAND = 'bands/00400000.cpp'


def swap(value, old, new):
    if isinstance(value, list):
        text = swap(''.join(value), old, new)
        return text.splitlines(keepends=True)
    if value.count(old) != 1:
        raise AssertionError(f'mutation matches {value.count(old)} times: {old!r}')
    return value.replace(old, new)


def edit(name, old, new, base=GOOD):
    return replace(base, **{name: swap(getattr(base, name), old, new)})


def cpp(rel, old, new, base=GOOD):
    return replace(base, source={**base.source, rel: swap(base.source[rel], old, new)})


def pinned(e):
    return replace(e, client_sha256=hashlib.sha256(e.client).hexdigest())


def line(site):
    return next(r for r in GOOD.source['program.cpp'].splitlines(True) if r.startswith(f'{{{site:#x},') and '&' not in r)


def record(site):
    at = GOOD.linked.index(struct.pack('<QQ', site, int(line(site).split(',')[1], 16)))
    return GOOD.linked[at:at + audit.EDGE_RECORD.size]


STEP = f'local_call(m,{ID:#x},Service::process_id);'
FORGED = STEP.replace('process_id', 'thread_id')
SITE = f'{ID:#x}\t6\t4\t{MAIN:#x}\tCALL\tservice\t\t\n'
STUB = f'{ORPHAN:#x}\t6\t4\t\tCALL\tstop\t\timport:orphan\n'
OPEN_LINE, PLAIN_LINE = line(OPEN_SITE), line(OPEN_SITE + 5)


def row(site):
    return next(r for r in GOOD.sites if r.startswith(f'{site:#x}\t'))


CLOSE_ROW = row(OPEN_SITE + 10)
OPEN_RECORD = record(OPEN_SITE)
SETUP = b'\xba' + pack(ID) + b'\x41\xb8'
FP = fixture(precision=True)
FMODE = CALLS[SERVICES.index('get_fmode')]
STUB_PC = CALLS[SERVICES.index('memory_copy')]
INIT_RECORD = record(INIT)
CASES = {
    'incomplete graph': (lambda: replace(GOOD, ninja=None), 'link'),
    'unlinked evidence': (lambda: replace(GOOD, linked=None), 'link'),
    'missing map': (lambda: replace(GOOD, linkmap=None), 'link'),
    'uniformly stale generated tree': (lambda: replace(GOOD, ninja=GOOD.ninja.replace(':/out/', ':/old/').replace(':/out ', ':/old ')), 'ninja'),
    'unselected generated program': (lambda: cpp('program.cpp', 'return client;', 'return other;'), 'program'),
    'inactive linked program': (lambda: edit('linked', b'\x48\x8d\x05', b'\x48\x8d\x0d'), 'linked-program'),
    'linked span truncates C edge': (lambda: edit('linked', struct.pack('<QQ', 0x140003000, 4), struct.pack('<QQ', 0x140003000, 3)), 'linked-program'),
    'missing direct slot declaration': (lambda: edit('manifest', f'set_app\tMSVCR80.dll\t__set_app_type\t{SLOT["set_app"]:#x}\n', ''), 'manifest'),
    'wrong CRT slot identity': (lambda: edit('manifest', hex(SLOT['get_fmode']), hex(SLOT['get_commode'])), 'manifest'),
    'getters swapped in source': (lambda: cpp(BAND, 'Service::get_fmode', 'Service::get_commode'), 'service-identity'),
    'set_app invented result': (lambda: edit('service_cpp', 'set_app: return {1, true, false}', 'set_app: return {1, true, true}'), 'declaration'),
    'get_commode absent': (lambda: edit('service_hpp', ', get_commode', ''), 'declaration'),
    'getters swapped at link': (lambda: edit('linked', b'\xba' + pack(FMODE) + b'\x41\xb8' + pack(SERVICES.index('get_fmode')),
                                             b'\xba' + pack(FMODE) + b'\x41\xb8' + pack(SERVICES.index('get_commode'))), 'linked-service'),
    'false offline reason': (lambda: edit('sites', SITE, SITE.replace('service\t\t', 'stop\t\toffline:fake')), 'service-missing'),
    'grant names different thunk': (lambda: edit('grants', hex(IMPORT_STUB['memory_copy']), hex(IMPORT_STUB['memory_set'])), 'grant'),
    'grant omits approved call': (lambda: edit('grants', GOOD.grants.splitlines(True)[1], ''), 'service-scope'),
    'grant duplicates approved call': (lambda: replace(GOOD, grants=GOOD.grants + GOOD.grants.splitlines(True)[1]), 'grant'),
    'unreviewed owned E8 used as service': (lambda: edit('sites', row(EXTRA), row(EXTRA).replace('stop', 'service').replace('call-thunk', '')), 'service-scope'),
    'unreviewed owned E8 not stopped in source': (lambda: cpp(BAND, f'return stop({EXTRA:#x}', f'return call_other({EXTRA:#x}'), 'startup-stop'),
    'E8 ledger retargeted': (lambda: edit('sites', row(STUB_PC), row(STUB_PC).replace(hex(IMPORT_STUB['memory_copy']), hex(IMPORT_STUB['memory_set']))), 'sites'),
    'precision caller wrong cleanup': (lambda: pinned(edit('client', b'\x83\xc4\x0c', b'\x83\xc4\x08', FP)), 'precision'),
    'precision caller missing signature': (lambda: edit('service_cpp', '    case Service::control_precision: return {3, true, true};\n', '', FP), 'declaration'),
    'precision E8 wrong service': (lambda: cpp(BAND, 'Service::control_precision', 'Service::memory_set', FP), 'service-identity'),
    'precision service not linked': (lambda: edit('linked', b'\xba' + pack(PRECISION), b'\xba' + pack(PRECISION+1), FP), 'linked-service'),
    'wrong command import operand': (lambda: pinned(edit('client', b'\xa1'+pack(SLOT['_acmdln']), b'\xa1'+pack(SLOT['set_app']))), 'startup'),
    'wrong command dereference': (lambda: pinned(edit('client', b'\x8b\x30', b'\x8b\x38')), 'startup'),
    'data site promoted to service': (lambda: edit('sites', row(DATA), row(DATA).replace('data', 'service')), 'startup-site'),
    'ordinary load instead of typed import': (lambda: cpp(BAND, 'load_command_cell(m,', 'op_MOV(m,'), 'startup-statement'),
    'command load in wrong linked case': (lambda: edit('linked', b'\xba'+pack(DATA), b'\xba'+pack(DATA+5)), 'linked-startup'),
    'C table has duplicate callback': (lambda: pinned(edit('client', pack(0, MAIN, FRAME), pack(0, MAIN, MAIN))), 'startup'),
    'C call tagged ordinary': (lambda: edit('sites', row(INIT), row(INIT).replace('initializer', 'call')), 'startup-site'),
    'C++ initializer promoted': (lambda: edit('sites', row(BLOCKED), row(BLOCKED).replace('stop', 'initializer').replace(CPP_REASON, '')), 'startup-site'),
    'C++ checkpoint omitted': (lambda: replace(GOOD, denied={}), 'startup-policy'),
    'C++ checkpoint stop reclassified': (lambda: edit('sites', CPP_REASON, 'call-thunk'), 'startup-site'),
    'C++ initializer stop lost': (lambda: cpp(BAND, f'return stop({BLOCKED:#x}', f'return other({BLOCKED:#x}'), 'startup-stop'),
    'C initializer wrong helper': (lambda: cpp(BAND, f'{INIT:#x},{C_STUB:#x}', f'{INIT:#x},{CPP_STUB:#x}'), 'startup-statement'),
    'C initializer missing edge': (lambda: cpp('program.cpp', line(INIT), ''), 'edge-missing'),
    'C initializer linked to C++ helper': (lambda: edit('linked', b'\x41\xb9'+pack(C_STUB), b'\x41\xb9'+pack(CPP_STUB)), 'linked-startup'),
    'C initializer linked wrong resume': (lambda: edit('linked', b'\xc7\x44\x24\x20'+pack(INIT+5), b'\xc7\x44\x24\x20'+pack(INIT+6)), 'linked-startup'),
    'C linked edge points elsewhere': (lambda: edit('linked', INIT_RECORD, INIT_RECORD[:8]+pack(CPP_STUB)+INIT_RECORD[12:]), 'linked-edge'),
    'statement names another service': (lambda: cpp(BAND, STEP, FORGED), 'service-identity'),
    'statement and ledger agree on a forgery': (lambda: edit(
        'effects', f'{ID:#x}\tprocess_id\tKERNEL32.dll!GetCurrentProcessId', f'{ID:#x}\tthread_id\tKERNEL32.dll!GetCurrentThreadId',
        cpp(BAND, STEP, FORGED)), 'service-ledger'),
    'ledger label only': (lambda: edit('effects', '\tprocess_id\t', '\tthread_id\t'), 'service-ledger'),
    'service at a return': (lambda: edit('sites', f'\tRET\tret\t\t\n{FRAME:#x}', f'\tCALL\tservice\t\t\n{FRAME:#x}'), 'service-forged'),
    'orphan promoted to service': (lambda: edit('sites', STUB, STUB.replace('stop\t\timport:orphan', 'service\t\t')), 'service-scope'),
    'policy site used as service': (lambda: replace(GOOD, denied={**GOOD.denied, ID: 'offline:blocked'}), 'service-scope'),
    'eligible site stopped': (lambda: edit('sites', SITE, SITE.replace('service\t\t', 'stop\t\tx')), 'service-missing'),
    'statement commented out': (lambda: cpp(BAND, STEP, '// ' + STEP), 'statement'),
    'statement in a dead region': (lambda: cpp(BAND, STEP, '#if 0\n' + STEP + '\n#endif'), 'statement'),
    'extra effect in the same case': (lambda: cpp(BAND, STEP, STEP + '\n' + FORGED), 'statement'),
    'statement macro': (lambda: cpp(BAND, 'namespace whole {', '#define process_id thread_id\nnamespace whole {'), 'statement'),
    'source dropped from CMake': (lambda: edit('sources', '  "${CMAKE_CURRENT_LIST_DIR}/bands/00400000.cpp"\n', ''), 'service-missing'),
    'source commented in CMake': (lambda: edit('sources', '  "${CMAKE_CURRENT_LIST_DIR}/bands', '  # "${CMAKE_CURRENT_LIST_DIR}/bands'), 'cmake'),
    'inactive include': (lambda: edit('cmake', 'include(', '# include('), 'cmake'),
    'overridden source list': (lambda: edit('cmake', 'add_executable', 'set(WHOLE_SOURCES other.cpp)\nadd_executable'), 'cmake'),
    'target macro': (lambda: replace(GOOD, cmake=GOOD.cmake + 'target_compile_definitions(skyrace-offline PRIVATE process_id=thread_id)\n'), 'cmake'),
    'object absent from build': (lambda: edit('ninja', f'{BAND}.obj {"CMakeFiles/skyrace-offline.dir/program.cpp.obj"} |',
                                             'CMakeFiles/skyrace-offline.dir/program.cpp.obj |'), 'ninja'),
    'object built from another tree': (lambda: edit('ninja', f' C$:/out/{BAND} ', f' C$:/old/{BAND} '), 'ninja'),
    'macro in build flags': (lambda: replace(GOOD, ninja=GOOD.ninja.replace('-O0', '-O0 -Dprocess_id=thread_id')), 'ninja'),
    'foreign include directory': (lambda: replace(GOOD, ninja=GOOD.ninja.replace('-IC:/lift/whole', '-IC:/other -IC:/lift/whole')), 'ninja'),
    'header beside generated source': (lambda: replace(GOOD, headers=['bands/service.hpp']), 'cmake'),
    'service row omitted everywhere': (lambda: edit('sites', SITE, '', edit(
        'effects', f'{ID:#x}\tprocess_id\tKERNEL32.dll!GetCurrentProcessId\n', '', cpp(BAND, STEP, f'op_NOP(m,{ID:#x});'))), 'service-scope'),
    'service row inside a body omitted': (lambda: edit('sites', row(CALLS[-1]), '', edit(
        'sites', row(CALLS[-2]), row(CALLS[-2]).replace('service', 'stop')[:-1] + 'offline:x\n')), 'service-missing'),
    'stub service renamed': (lambda: cpp(BAND, 'Service::memory_set', 'Service::memory_copy'), 'service-identity'),
    'stub leads elsewhere': (lambda: pinned(edit('client', b'\xff\x25' + pack(SLOT['memory_set']), b'\xff\x25' + pack(SLOT['memory_move']))), 'import'),
    'stub service left as a stop': (lambda: edit('sites', row(CALLS[-1]), row(CALLS[-1]).replace('service', 'stop')[:-1] + 'call-thunk\n'), 'service-missing'),
    'both helper calls omitted': (lambda: edit('sites', f'{OPEN_SITE:#x}\t5\t3\t{FRAME:#x}\tCALL\tcall\t{OPEN:#x}\t\n', '', edit(
        'sites', CLOSE_ROW, '')), 'edge-missing'),
    'dispatch block names another owner': (lambda: cpp('program.cpp', f',{MAIN:#x},&fn_00401000', f',{FRAME:#x},&fn_00401000'), 'statement'),
    'edge lost its type': (lambda: cpp('program.cpp', OPEN_LINE, OPEN_LINE.split(',Frame')[0] + '},\n'), 'edge-missing'),
    'typed edge removed': (lambda: cpp('program.cpp', OPEN_LINE, ''), 'edge-missing'),
    'typed edge has wrong action': (lambda: cpp('program.cpp', 'FrameAction::open', 'FrameAction::close'), 'edge-type'),
    'typed edge has wrong size': (lambda: cpp('program.cpp', OPEN_LINE, OPEN_LINE.replace(',16,', ',20,')), 'edge-type'),
    'typed edge has wrong partner': (lambda: cpp('program.cpp', OPEN_LINE, OPEN_LINE.replace(hex(OPEN_SITE + 10) + '}', hex(OPEN_SITE + 5) + '}')), 'edge-type'),
    'ordinary edge gains a type': (lambda: cpp('program.cpp', PLAIN_LINE, PLAIN_LINE.replace('},', ',FrameAction::open,16,0x1,0x2},')), 'edge-type'),
    'edge retargeted': (lambda: cpp('program.cpp', PLAIN_LINE, PLAIN_LINE.replace(hex(MAIN), hex(FRAME))), 'edge-forged'),
    'edge for no call': (lambda: cpp('program.cpp', PLAIN_LINE, PLAIN_LINE + f'{{{ORPHAN:#x},{MAIN:#x},{ORPHAN + 5:#x}}},\n'), 'edge-forged'),
    'helper call stopped': (lambda: edit('sites', f'CALL\tcall\t{OPEN:#x}\t', f'CALL\tstop\t{OPEN:#x}\tx'), 'edge-missing'),
    'call target differs from bytes': (lambda: edit('sites', f'CALL\tcall\t{MAIN:#x}\t', f'CALL\tcall\t{FRAME:#x}\t'), 'edge-target'),
    'active call statement missing': (lambda: cpp(BAND, f'return call(m,{FRAME:#x},{OPEN_SITE + 5:#x}', f'return stop(m,{FRAME:#x},{OPEN_SITE + 5:#x}'), 'edge-missing'),
    'cleanup convention forged': (lambda: edit('service_cpp', 'case Service::string_token: return {2, true', 'case Service::string_token: return {2, false'), 'declaration'),
    'service without a reviewed ABI': (lambda: edit('service_cpp', '    default:', '    case Service::string_length: return {1, true, true};\n    default:'), 'declaration'),
    'service called but not declared': (lambda: edit('service_cpp', '    case Service::lead_byte: return {1, true, true};\n', ''), 'declaration'),
    'enum order differs from link': (lambda: edit('service_hpp', 'process_id, thread_id', 'thread_id, process_id'), 'linked-service'),
    'import name absent': (lambda: pinned(edit('client', b'GetTickCount\0', b'GetTickCounx\0')), 'manifest'),
    'client operand differs': (lambda: pinned(edit('client', pack(SLOT['tick_count']) + b'\xff', pack(SLOT['thread_id']) + b'\xff')), 'service-ledger'),
    'client pin': (lambda: replace(GOOD, client=GOOD.client + b'\0'), 'image'),
    'linked service immediate': (lambda: edit('linked', SETUP + pack(SERVICES.index('process_id')), SETUP + pack(SERVICES.index('thread_id'))), 'linked-service'),
    'linked service site': (lambda: edit('linked', SETUP, b'\xba' + pack(ID + 1) + b'\x41\xb8'), 'linked-service'),
    'linked call removed': (lambda: edit('linked', SETUP + pack(SERVICES.index('process_id')) + b'\xe8', SETUP + pack(SERVICES.index('process_id')) + b'\x90'), 'linked-service'),
    'linked edge lost its type': (lambda: edit('linked', OPEN_RECORD, OPEN_RECORD[:24] + bytes(32)), 'linked-edge'),
    'linked block runs another body': (lambda: edit('linked', pack(MAIN, MAIN_END, MAIN, 0) + struct.pack('<Q', 0x140001010),
                                                   pack(MAIN, MAIN_END, MAIN, 0) + struct.pack('<Q', 0x140001000)), 'linked-block'),
}


class LocalServices(unittest.TestCase):
    def run_check(self, e, **profile):
        return audit.check(replace(e, source=e.source.__getitem__), **profile)

    def test_multiple_word_signature_is_only_legal_for_ldiv(self):
        mixed = GOOD.service_cpp.replace('return {2, true, true};', 'return {2, true, true, true};', 1)
        with self.assertRaisesRegex(audit.Reject, 'EDX result'):
            audit.declarations(GOOD.service_hpp, mixed)

    def test_only_class_registration_can_publish_a_partial_accumulator(self):
        altered = edit('service_cpp', 'string_token: return {2, true, true}',
                       'string_token: return {2, true, true, false, 2}')
        with self.assertRaisesRegex(audit.Reject, 'AX width'):
            self.run_check(altered)

    def test_accepts_consistent_evidence(self):
        report = self.run_check(GOOD)
        self.assertEqual((report['services'], report['edges'], report['typed_edges']), (len(SERVICES), 4, 2))
        self.assertEqual(report['linked']['startup_calls'], [hex(INIT), hex(DATA)])
        self.assertEqual(report['callbacks'], [hex(MAIN), hex(FRAME)])
        self.assertEqual((report['linked']['service_calls'], report['linked']['typed_edges']), (len(SERVICES), 2))

    def test_bad_continuation_in_band_after_direct_call(self):
        source = {'bands/00400000.cpp': '// guest 0x401000 size=5 ops=3 kind=call\n'
                  'return call(m,0x401000,0x401000,0x410000,0x401005);\n',
                  'bands/00410000.cpp': 'Transfer fn_00410000([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\n'
                  'case 0x410000:\n// guest 0x410000 size=6 ops=4 kind=service\n'
                  'local_call(m,0x410000,Service::process_id);\ncase 0x410007:\n'}
        services = {0x410000: ('process_id', 'KERNEL32.dll!GetCurrentProcessId', 0x410000, 6)}
        blocks = [(0x410000, 0x410008, 0x410000, 'fn_00410000')]
        with self.assertRaisesRegex(audit.Reject, 'does not continue at its resume'):
            audit.bind_statements(source, source.__getitem__, services, [], blocks, None, {})

    def test_reports_calls_outside_every_body(self):
        report = self.run_check(edit('sites', STUB, ''))
        self.assertEqual((report['services'], report['not_services']),
                         (len(SERVICES), {hex(ORPHAN): 'undecoded bytes', hex(EXTRA): 'call-thunk'}))

    def test_accepts_precision_only_when_declared(self):
        report = self.run_check(FP)
        self.assertEqual(report['by_service']['control_precision'], 1)
        self.assertEqual(report['linked']['service_calls'], len(SERVICES)+1)

    def test_site_restricted_libraries(self):
        e = fixture(precision=True, libraries=True)
        report = self.run_check(e)
        self.assertEqual(report['linked']['service_calls'], len(SERVICES) + 6)
        self.assertEqual({k: report['by_service'][k] for k in audit.LIBRARIES},
                         {'allocate_new': 3, 'allocate_array': 1, 'module_file_name': 1})

        def site(va):
            return next(r for r in e.sites if r.startswith(f'{va:#x}\t'))

        # Same module IAT, direct operator new IAT, same scalar thunk, same array thunk.
        for delta in (0, 6, 12, 17):
            va = EXTRA_MODULE + delta
            line = site(va)
            self.assertIn(hex(va), report['not_services'])
            promote = line.rsplit('\t', 1)[0].replace('\tstop\t', '\tservice\t') + '\t\n'
            with self.subTest(unreviewed=hex(va)), self.assertRaisesRegex(audit.Reject, 'service-scope'):
                self.run_check(edit('sites', line, promote, e))

        def change(old, new):
            return pinned(edit('client', old, new, e))

        def rel(pc, target):
            return struct.pack('<i', target - pc - 5)

        jump = b'\xff\x25' + pack(LIBRARY_SLOTS['allocate_new'])
        module = b'\xff\x15' + pack(LIBRARY_SLOTS['module_file_name']) + b'\xc3'
        cases = {
            'wrong module import': (lambda: change(module, b'\xff\x15' + pack(LIBRARY_SLOTS['allocate_new']) + b'\xc3'), 'library'),
            'wrong operator symbol': (lambda: change(b'??2@YAPAXI@Z', b'??3@YAPAXI@Z'), 'library'),
            'wrong FF25 slot': (lambda: change(jump, b'\xff\x25' + pack(LIBRARY_SLOTS['module_file_name'])), 'library'),
            'tail jump moved': (lambda: change(b'\xe9' + rel(ARRAY, NEW), b'\xe9' + rel(ARRAY, NEW+1)), 'library'),
            'array bypasses tail': (lambda: change(b'\xe8' + rel(0x401212, ARRAY), b'\xe8' + rel(0x401212, NEW)), 'library'),
            'wrong caller cleanup': (lambda: change(b'\x8b\xf8\x83\xc4\x04', b'\x8b\xf8\x83\xc4\x08'), 'library'),
            'array policy': (lambda: replace(e, denied=e.denied | {ARRAY: 'offline:deny'}), 'library'),
            'module policy': (lambda: replace(e, denied=e.denied | {0x40349a: 'offline:deny'}), 'library'),
            'module cdecl': (lambda: edit('service_cpp', 'module_file_name: return {3, false', 'module_file_name: return {3, true', e), 'declaration'),
            'array lost return': (lambda: edit('service_cpp', 'allocate_array: return {1, true, true}', 'allocate_array: return {1, true, false}', e), 'declaration'),
            'array length six': (lambda: edit('service_cpp', 'service == Service::allocate_array ||', '', e), 'declaration'),
            'missing stub': (lambda: edit('sites', site(NEW), '', e), 'library'),
            'missing unapproved call': (lambda: edit('sites', site(EXTRA_MODULE + 12), '', e), 'service-missing'),
            'stub active': (lambda: cpp(BAND, f'return stop({ARRAY:#x},', f'return other({ARRAY:#x},', e), 'startup-stop'),
            'allocation ledger conflated': (lambda: edit('effects', '\tallocate_array\t', '\tallocate_new\t', e), 'service-ledger'),
            'array calls scalar': (lambda: cpp(BAND, 'Service::allocate_array', 'Service::allocate_new', e), 'service-identity'),
            'allocation ordinals swapped': (lambda: edit('service_hpp', 'allocate_new, allocate_array', 'allocate_array, allocate_new', e), 'linked-service'),
        }
        for name, (mutate, code) in cases.items():
            with self.subTest(name), self.assertRaisesRegex(audit.Reject, '^' + code + ':'):
                self.run_check(mutate())

    def test_path_bindings(self):
        with self.assertRaisesRegex(audit.Reject, '^declaration: both path services are required'):
            self.run_check(fixture(precision=True, libraries=True), require_paths=True)
        e = fixture(precision=True, libraries=True, paths=True)
        report = self.run_check(e, require_paths=True)
        a, b = 0x403739, 0x404204
        self.assertEqual((report['services'], report['linked']['service_calls']), (len(SERVICES)+8,) * 2)
        self.assertEqual((report['by_service']['canonicalize_path'], report['by_service']['resource_environment']), (1, 1))

        def site(va):
            return next(r for r in e.sites if r.startswith(f'{va:#x}\t'))

        # Other callers, even owned six-byte calls using the very same IAT cell, cannot be promoted.
        extra = EXTRA_MODULE + 22
        for delta, code in ((0, 'service-scope'), (6, 'service-scope'), (12, 'path-stop'), (18, 'path-stop')):
            row = site(extra + delta)
            promote = row.rsplit('\t', 1)[0].replace('\tstop\t', '\tservice\t') + '\t\n'
            with self.subTest(extra=delta), self.assertRaisesRegex(audit.Reject, '^' + code + ':'):
                self.run_check(edit('sites', row, promote, e))

        def change(old, new):
            return pinned(edit('client', old, new, e))

        def call(s):
            return b'\xff\x15' + pack(LIBRARY_SLOTS[s])

        env_call = b'\xba' + pack(b) + b'\x41\xb8'
        cases = {
            'wrong path operand': (lambda: change(call('canonicalize_path') + b'\x85\xc0', call('alternate_path') + b'\x85\xc0'), 'path'),
            'different environment key': (lambda: change(b'BW_RES_PATH\0', b'BW_RES_SIZE\0'), 'path'),
            'wrong cleanup': (lambda: change(call('resource_environment') + b'\x8b\xf0\x83\xc4\x04', call('resource_environment') + b'\x8b\xf0\x83\xc4\x08'), 'path'),
            'callee cleanup forged': (lambda: edit('service_cpp', 'canonicalize_path: return {2, false', 'canonicalize_path: return {2, true', e), 'declaration'),
            'result discarded': (lambda: edit('service_cpp', 'resource_environment: return {1, true, true}', 'resource_environment: return {1, true, false}', e), 'declaration'),
            'only half declared': (lambda: edit('service_hpp', ', resource_environment\n', '\n', e), 'declaration'),
            'short call': (lambda: edit('service_cpp', 'service == Service::control_precision)', 'service == Service::control_precision || service == Service::canonicalize_path)', e), 'declaration'),
            'policy at resume': (lambda: replace(e, denied=e.denied | {a+6: 'offline:deny'}), 'path'),
            'wrong site owner': (lambda: edit('sites', site(b), site(b).replace('0x404190', '0x403570'), e), 'service-scope'),
            'sibling omitted': (lambda: edit('sites', site(extra+6), '', e), 'service-missing'),
            'alternate omitted': (lambda: edit('sites', site(extra+12), '', e), 'path-stop'),
            'register load native': (lambda: edit('sites', site(extra+18), site(extra+18).replace('stop', 'native'), e), 'path-stop'),
            'register load active': (lambda: cpp(BAND, f'return stop({extra+18:#x},', f'return other({extra+18:#x},', e), 'startup-stop'),
            'resume omitted': (lambda: edit('sites', site(b+6), '', e), 'service-scope'),
            'ledger substitution': (lambda: edit('effects', '\tresource_environment\t', '\tcanonicalize_path\t', e), 'service-ledger'),
            'source substitution': (lambda: cpp(BAND, 'Service::resource_environment', 'Service::canonicalize_path', e), 'service-identity'),
            'linked PC substitution': (lambda: edit('linked', env_call, b'\xba' + pack(b+1) + b'\x41\xb8', e), 'linked-service'),
            'linked ordinal substitution': (lambda: edit('service_hpp', 'canonicalize_path, resource_environment', 'resource_environment, canonicalize_path', e), 'linked-service'),
        }
        for name, (mutate, code) in cases.items():
            with self.subTest(name), self.assertRaisesRegex(audit.Reject, '^' + code + ':'):
                self.run_check(mutate())

    def test_rejects_each_forgery(self):
        for name, (mutate, code) in CASES.items():
            with self.subTest(name):
                with self.assertRaises(audit.Reject) as caught:
                    self.run_check(mutate())
                self.assertEqual(caught.exception.code, code, str(caught.exception))


if __name__ == '__main__':
    unittest.main()
