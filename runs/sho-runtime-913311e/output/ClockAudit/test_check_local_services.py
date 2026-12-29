"""Synthetic fixture for check_local_services.py. No client bytes, names of client functions or generated files."""
from dataclasses import replace
import hashlib
from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check_local_services as audit

BASE, TEXT = 0x400000, 0x401000
SERVICES = list(audit.ABI)
MAIN, FRAME, ORPHAN, OPEN = 0x401000, 0x401100, 0x401120, 0x401140
SLOT, CALL_AT = {}, {}
IMPORT_STUB = {s: 0x401180 + 16 * i for i, s in enumerate(sorted(audit.STUBBED))}


def pack(*words):
    return struct.pack(f'<{len(words)}I', *words)


def image(wide, sections, imports=(0, 0)):
    """Minimal PE with named (rva, bytes) sections."""
    optional = bytearray(240 if wide else 224)
    struct.pack_into('<H', optional, 0, 0x20b if wide else 0x10b)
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


def import_section(rva):
    data = bytearray(0x800)
    at, tables, groups = 0x400, 0x100, {}
    for service in SERVICES:
        groups.setdefault(audit.ABI[service][0], []).append(service)

    def put(raw):
        nonlocal at
        here = at
        data[here:here + len(raw)] = raw
        at += len(raw) + len(raw) % 2
        return rva + here

    for i, (module, names) in enumerate(groups.items()):
        thunks = pack(*[put(b'\0\0' + audit.ABI[s][1].encode() + b'\0') for s in names], 0)
        lookup, table = tables, tables + 0x80
        tables += 0x100
        data[lookup:lookup + len(thunks)] = data[table:table + len(thunks)] = thunks
        data[i * 20:i * 20 + 20] = pack(rva + lookup, 0, 0, put(module.encode() + b'\0'), rva + table)
        SLOT.update({s: BASE + rva + table + 4 * j for j, s in enumerate(names)})
    return bytes(data)


def fixture():
    imports = import_section(0x2000)
    opening = (b'\x68' + pack(0) + b'\x64\xff\x35' + bytes(4) + bytes.fromhex('8b442410896c24108d6c24102be0535657')
               + b'\x90\x64\xa3' + bytes(4) + b'\xc3')
    closing = bytes.fromhex('8b4df064890d00000000595f5f5e5b8be55d51c3')
    close = OPEN + len(opening)
    rows, code = [], bytearray(b'\xcc' * 0x200)
    code[OPEN - TEXT:close + len(closing) - TEXT] = opening + closing

    def emit(va, raw, owner, form, kind, target='', reason='', ops=3):
        code[va - TEXT:va - TEXT + len(raw)] = raw
        rows.append((va, len(raw), ops, owner, form, kind, target, reason))
        return va + len(raw)

    pc = MAIN
    for s in SERVICES:
        CALL_AT[pc] = s
        if s in IMPORT_STUB:
            code[IMPORT_STUB[s] - TEXT:IMPORT_STUB[s] - TEXT + 6] = b'\xff\x25' + pack(SLOT[s])
            pc = emit(pc, b'\xe8' + struct.pack('<i', IMPORT_STUB[s] - pc - 5), MAIN, 'CALL', 'service', hex(IMPORT_STUB[s]))
        else:
            pc = emit(pc, b'\xff\x15' + pack(SLOT[s]), MAIN, 'CALL', 'service', ops=4)
    main_end = emit(pc, b'\xc3', MAIN, 'RET', 'ret')
    pc = emit(emit(FRAME, b'\x6a\x10', FRAME, 'PUSH', 'native'), b'\x68' + pack(0x402700), FRAME, 'PUSH', 'native')
    sites = []
    for target in (OPEN, MAIN, close):
        sites.append(pc)
        pc = emit(pc, b'\xe8' + struct.pack('<i', target - pc - 5), FRAME, 'CALL', 'call', hex(target))
    frame_end = emit(pc, b'\xc3', FRAME, 'RET', 'ret')
    emit(ORPHAN, b'\xff\x15' + pack(SLOT['process_id']), 0, 'CALL', 'stop', reason='import:orphan', ops=4)
    # The helper bodies are located by bytes; their instructions add nothing to this fixture.
    spans = [(MAIN, main_end), (FRAME, frame_end), (OPEN, close), (close, close + len(closing))]
    functions = '\n'.join(['entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges'] +
                          [f'{a:#x}\tf\t0\tx\t{b - a}\t{a:#x}-{b - 1:#x}' for a, b in spans] +
                          [f'{t:#x}\tstub\t1\tx\t6\t{t:#x}-{t + 5:#x}' for t in IMPORT_STUB.values()]) + '\n'
    open_site, plain_site, close_site = sites
    edges = [(open_site, OPEN, open_site + 5, (1, 16, close - 1, close_site)), (plain_site, MAIN, plain_site + 5, None),
             (close_site, close, close_site + 5, (2, 16, close + len(closing) - 1, open_site))]
    blocks = [(MAIN, main_end, MAIN, 'fn_00401000'), (FRAME, frame_end, FRAME, f'fn_{FRAME:08x}'),
              (ORPHAN, ORPHAN + 6, 0, f'orphan_{ORPHAN:08x}')]
    band = ['#include "service.hpp"\nnamespace whole {\n']
    for lo, hi, owner, name in blocks:
        band.append(f'Transfer {name}([[maybe_unused]] Client& m,u32 pc) {{\nswitch(pc) {{\n')
        for va, size, ops, _, form, kind, target, reason in rows:
            if lo <= va < hi:
                step = dict(service=lambda: f'local_call(m,{va:#x},Service::{CALL_AT[va]});',
                            ret=lambda: f'return ret(m,{va:#x},1,0);', native=lambda: f'op_PUSH_0(m,{va:#x});',
                            call=lambda: f'return call(m,{owner:#x},{va:#x},{target},{va + size:#x});',
                            stop=lambda: f'return stop({va:#x},"{form}","{reason}"); // []')[kind]()
                band.append(f'case {va:#x}:\n// guest {va:#x} size={size} ops={ops} kind={kind}\n{step}\n')
        band.append('default: return stop(pc,"dispatch","unaligned instruction");\n}\n}\n')
    band.append('}\n')

    def edge(site, target, resume, frame):
        kind = {1: 'open', 2: 'close'}
        extra = f',FrameAction::{kind[frame[0]]},{frame[1]},{frame[2]:#x},{frame[3]:#x}' if frame else ''
        return f'{{{site:#x},{target:#x},{resume:#x}{extra}}},\n'

    program = ('#include "program.hpp"\nnamespace whole {\nstatic constinit const Block blocks[] = {\n'
               + ''.join(f'{{{a:#x},{b:#x},{c:#x},&{n}}},\n' for a, b, c, n in blocks) + '};\n'
               + f'static constinit const std::array<CallEdge,{len(edges)}> edges{{{{\n' + ''.join(edge(*e) for e in edges)
               + '}};\n}\n')
    files = {'bands/00400000.cpp': ''.join(band), 'program.cpp': program}
    # Linked stand-in: one host function per block, argument setup as Clang -O0 emits it.
    host, symbols = bytearray(b'\xc3'.ljust(16, b'\x90')), {}
    for lo, hi, _, name in blocks:
        symbols[name] = 0x1000 + len(host)
        for va, *_, kind, _, _ in rows:
            if lo <= va < hi and kind == 'service':
                n = SERVICES.index(CALL_AT[va])
                host += b'\xba' + pack(va) + (b'\x41\xb8' + pack(n) if n else b'\x45\x31\xc0')
                host += b'\xe8' + struct.pack('<i', -len(host) - 5)
        host += b'\xc3'
    records = b''.join(audit.EDGE_RECORD.pack(*e[:3], *(e[3] or (0, 0, 0, 0))) for e in edges)
    table = b''.join(audit.BLOCK_RECORD.pack(*b[:3], 0x140000000 + symbols[b[3]]) for b in blocks)
    linkmap = ''.join(f'{rva:08x} 00000000     0                 whole::{name}\n' for name, rva in
                      [('local_call(whole::Client&, unsigned int, whole::Service)', 0x1000), ('edges', 0x3000),
                       ('blocks', 0x3000 + len(records)), *((f'{n}(whole::Client&, unsigned int)', r) for n, r in symbols.items())])
    client = image(False, {'.text': (0x1000, bytes(code)), '.rdata': (0x2000, imports)}, (0x2000, 60))
    boolean = {True: 'true', False: 'false'}
    compiled = audit.RUNTIME + list(files)
    objects = [f'CMakeFiles/skyrace-offline.dir/{n}.obj' for n in compiled]
    roots = ['C$:/lift/'] * len(audit.RUNTIME) + ['C$:/out/'] * len(files)
    return audit.Evidence(
        client=client, client_sha256=hashlib.sha256(client).hexdigest(), functions=functions,
        sites=[audit.SITES + '\n'] + ['\t'.join([hex(v), str(n), str(o), hex(w) if w else '', f, k, t, r]) + '\n'
                                    for v, n, o, w, f, k, t, r in rows],
        effects='va\tservice\timport\n' + ''.join(f'{va:#x}\t{s}\t{"!".join(audit.ABI[s][:2])}\n'
                                                 for va, s in CALL_AT.items()),
        sources='set(WHOLE_SOURCES\n' + ''.join(f'  "${{CMAKE_CURRENT_LIST_DIR}}/{n}"\n' for n in files) + ')\n',
        cmake='include("${CLIENT_SOURCE}/sources.cmake")\nadd_executable(skyrace-offline ' + ' '.join(audit.RUNTIME)
              + ' ${WHOLE_SOURCES})\n',
        source=files, service_hpp='enum class Service {\n    ' + ', '.join(SERVICES) + '\n};\n',
        service_cpp='Signature signature(u32 pc, Service service) {\n    switch (service) {\n' + ''.join(
            f'    case Service::{s}: return {{{a[2]}, {boolean[a[3]]}, {boolean[a[4]]}}};\n' for s, a in audit.ABI.items())
            + '    default: throw 0;\n    }\n}\n',
        ninja=''.join(f'build {o}: CXX {r}{n} || order\n  FLAGS = -O3 -DNDEBUG -O0\n  INCLUDES = -IC:/lift/whole -IC:/lift\n\n' for o, r, n in zip(objects, roots, compiled))
              + f'build skyrace-offline.exe: LINK {" ".join(objects)} | libs\n',
        linked=image(True, {'.text': (0x1000, bytes(host)), '.rdata': (0x3000, records + table)}), linkmap=linkmap)


GOOD = fixture()
CALLS = list(CALL_AT)
MAIN_END = CALLS[-1] + 6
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
CASES = {
    'statement names another service': (lambda: cpp(BAND, STEP, FORGED), 'service-identity'),
    'statement and ledger agree on a forgery': (lambda: edit(
        'effects', f'{ID:#x}\tprocess_id\tKERNEL32.dll!GetCurrentProcessId', f'{ID:#x}\tthread_id\tKERNEL32.dll!GetCurrentThreadId',
        cpp(BAND, STEP, FORGED)), 'service-ledger'),
    'ledger label only': (lambda: edit('effects', '\tprocess_id\t', '\tthread_id\t'), 'service-ledger'),
    'service at a return': (lambda: edit('sites', f'\tRET\tret\t\t\n{FRAME:#x}', f'\tCALL\tservice\t\t\n{FRAME:#x}'), 'service-forged'),
    'orphan promoted to service': (lambda: edit('sites', STUB, STUB.replace('stop\t\timport:orphan', 'service\t\t')), 'service-scope'),
    'policy site used as service': (lambda: replace(GOOD, denied={ID}), 'service-scope'),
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
    'service called but not declared': (lambda: edit('service_cpp', '    case Service::lead_byte: return {1, true, true};\n', ''), 'service-forged'),
    'enum order differs from link': (lambda: edit('service_hpp', 'process_id, thread_id', 'thread_id, process_id'), 'linked-service'),
    'import name absent': (lambda: pinned(edit('client', b'GetTickCount\0', b'GetTickCounx\0')), 'import'),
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
    def run_check(self, e):
        return audit.check(replace(e, source=e.source.__getitem__))

    def test_accepts_consistent_evidence(self):
        report = self.run_check(GOOD)
        self.assertEqual((report['services'], report['edges'], report['typed_edges']), (len(SERVICES), 3, 2))
        self.assertEqual((report['linked']['service_calls'], report['linked']['typed_edges']), (len(SERVICES), 2))

    def test_reports_calls_outside_every_body(self):
        report = self.run_check(edit('sites', STUB, ''))
        self.assertEqual((report['services'], report['not_services']), (len(SERVICES), {hex(ORPHAN): 'undecoded bytes'}))

    def test_rejects_each_forgery(self):
        for name, (mutate, code) in CASES.items():
            with self.subTest(name), self.assertRaises(audit.Reject) as caught:
                self.run_check(mutate())
            with self.subTest(name + ' reason'):
                self.assertEqual(caught.exception.code, code, str(caught.exception))


if __name__ == '__main__':
    unittest.main()
