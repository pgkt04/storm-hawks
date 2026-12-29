"""Bind each local service and typed call edge to client bytes, active C++ statements and linked values.

Static data check, Python 3.12 standard library only. It executes, compiles and imports none of its inputs.
The expected service at a site is derived from the client: FF 15 operand, or E8 through a checked stub path -> import
descriptor name -> ABI table below. generated/services.tsv, the source text and the linked image are then compared with that derivation.
"""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
import io
from dataclasses import dataclass, field
import hashlib
import json
from pathlib import Path
import re
import struct
import sys

CLIENT = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUNCTIONS = 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
GRANTS = '415badd5f107feb9e87897e2436f81b7b35ac714124a42c18d36e740dcf62ef3'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
K32, CRT = 'KERNEL32.dll', 'MSVCR80.dll'
# service: module, import, argument words, cdecl, returns a value. From the documented prototypes.
ABI = {
    'system_filetime': (K32, 'GetSystemTimeAsFileTime', 1, False, False),
    'process_id': (K32, 'GetCurrentProcessId', 0, False, True),
    'thread_id': (K32, 'GetCurrentThreadId', 0, False, True),
    'tick_count': (K32, 'GetTickCount', 0, False, True),
    'performance_counter': (K32, 'QueryPerformanceCounter', 1, False, True),
    'performance_frequency': (K32, 'QueryPerformanceFrequency', 1, False, True),
    'startup_info': (K32, 'GetStartupInfoA', 1, False, False),
    'interlocked_compare_exchange': (K32, 'InterlockedCompareExchange', 3, False, True),
    'interlocked_exchange': (K32, 'InterlockedExchange', 2, False, True),
    'command_line': (K32, 'GetCommandLineA', 0, False, True),
    'string_token': (CRT, 'strtok', 2, True, True),
    'memory_move': (CRT, 'memmove', 3, True, True),
    'lead_byte': (CRT, '_ismbblead', 1, True, True),
    'memory_copy': (CRT, 'memcpy', 3, True, True),
    'memory_set': (CRT, 'memset', 3, True, True),
    'set_app': (CRT, '__set_app_type', 1, True, False),
    'get_fmode': (CRT, '__p__fmode', 0, True, True),
    'get_commode': (CRT, '__p__commode', 0, True, True),
}
STUBBED = {'memory_copy', 'memory_set'}  # pinned site-by-site, not generic six-byte imports
OPTIONAL = {'control_precision': (CRT, '_controlfp_s', 3, True, True)}
# Unlike ABI, these symbols never confer general FF15 permission. Both new forms end at the same CRT slot.
LIBRARIES = {
    'module_file_name': (K32, 'GetModuleFileNameA', 3, False, True),
    'allocate_new': (CRT, '??2@YAPAXI@Z', 1, True, True),
    'allocate_array': (CRT, '??2@YAPAXI@Z', 1, True, True),
}
LIBRARY_CALLS = {0x401212: 'allocate_array', 0x40349a: 'module_file_name', 0x41f14f: 'allocate_new',
                 0x62317e: 'allocate_new', 0x811b82: 'allocate_new'}
# Identifying a slot is not authority to call it. Only these two owned FF15s are grants.
PATH_ABI = {
    'canonicalize_path': ('SHLWAPI.dll', 'PathCanonicalizeA', 2, False, True),
    'resource_environment': (CRT, 'getenv', 1, True, True),
}
PATH_CALLS = {0x403739: ('canonicalize_path', 0x403570), 0x404204: ('resource_environment', 0x404190)}
LDIV_ABI = {'long_divide': (CRT, 'ldiv', 2, True, True)}
# SHA256 of the reviewed sorted little-endian (pc, owner, resume) dword triples.
LDIV_BINDINGS = '1b297400d042d899e6a3f2bd5e66c1df4a1e6e620fc08e1f17e2956e08b5d8ba'
RELEASE_ABI = {'release_new': (CRT, '??3@YAXPAX@Z', 1, True, False),
               'release_array': (CRT, '??_V@YAXPAX@Z', 1, True, False)}
STORAGE_PINS = {
    'lifetime': '94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25',
    'allocation-sites': 'c55a97a12591c753a7f10f009bb14d0368f3d22ef15300eaa53189521048a2f2',
    'release-sites': '8d773db8b6b820ed370499874f21198b3769116254d7bb235dd88d9ff059ff25',
}
# Four raw E8 patterns point to scalar delete in three independently hashed
# gaps. They must remain outside all listed sites, owners and dispatch blocks.
RELEASE_GAPS = {
    (0x41f237, 0x41f260): ('2a48f9ed0ddc94ac0438e7677338198001607e442e78b7c5a16a9f952a809fa4', (0x41f251,)),
    (0x45ce06, 0x45d020): ('c291234587c2e079fd3f5a135acff28c1e5882b4b931fd4c1fd88bd49caadb2c', (0x45cf11,)),
    (0x8a01bd, 0x8a0240): ('d12cb8cacbea7a93991800929e8be4abfd023903ee289cdbca5f5e897fe4a8df', (0x8a01e0, 0x8a0220)),
}
WINDOW_ABI = {'load_cursor': ('USER32.dll', 'LoadCursorA', 2, False, True),
              'register_class': ('USER32.dll', 'RegisterClassA', 1, False, True)}
WINDOW_CALLS = {0x4014fb: 'load_cursor', 0x401531: 'register_class'}
TIMER_ABI = {'period_begin': ('WINMM.dll', 'timeBeginPeriod', 1, False, True),
             'period_end': ('WINMM.dll', 'timeEndPeriod', 1, False, True),
             'time_get': ('WINMM.dll', 'timeGetTime', 0, False, True)}
TIMER_CALLS = {0x4015e8: 'period_begin', 0x4016c4: 'period_end',
               0x42b3c5: 'period_begin', 0x42b3cb: 'time_get'}
# These must also be accounted for, including their active stop statements.
TIMER_REFUSALS = {0x420518: 'time_get', 0x42f327: 'time_get'}
TIMER_PARENTS = {(0x694e24, 0x4014b0, 0x694e29, '0x694ce9'),
                 (0x401600, 0x42b310, 0x401605, '0x4014b0'),
                 (0x42b393, 0x811b80, 0x42b398, '0x42b310')}
# These cdecl services return ST(0), not EAX. The two limits calls in the
# static initializer and every ceil call are deliberately excluded.
FLOAT_ABI = {
    'limits_max': ('MSVCP80.dll', '?max@?$numeric_limits@M@std@@SAMXZ', 0, True, False),
    'limits_epsilon': ('MSVCP80.dll', '?epsilon@?$numeric_limits@M@std@@SAMXZ', 0, True, False),
    'floor_value': (CRT, 'floor', 2, True, False),
    'ceil_value': (CRT, 'ceil', 2, True, False),
}
FLOAT_SLOTS = {0x8a4284: 'limits_max', 0x8a42c8: 'limits_epsilon', 0x8a45ac: 'ceil_value'}
FLOAT_CALLS = {0x4ad0de: (0x4ad090, 'floor_value'), 0x508d5c: (0x508d10, 'floor_value'),
               0x598b77: (0x598680, 'limits_max'), 0x598b81: (0x598680, 'limits_max'),
               0x59ebba: (0x59eba0, 'limits_max'), 0x82058a: (0x81fe60, 'limits_epsilon'),
               0x824b75: (0x824900, 'limits_epsilon')}
FLOOR_GAP = (0x5823e8, 0x582c60)
C_STORAGE_ABI = {'c_allocate': (CRT, 'malloc', 1, True, True),
                 'aligned_allocate': (CRT, '_aligned_malloc', 2, True, True)}
C_STORAGE_SLOTS = {0x8a45bc: 'c_allocate', 0x8a4624: 'aligned_allocate'}
C_STORAGE_PIN = '5a3e48b7bc5e1a9508e312ceaef81362bbdba924db0b35febf93da2a8f165c84'
MUTEX_ABI = {'mutex_create': (K32, 'CreateMutexA', 3, False, True)}
MUTEX_PIN = 'ebd0c7e905f76b926421661039653fe635c0eddae7e7c58d7c9aafd2426d2e64'
SEMAPHORE_ABI = {'semaphore_create': (K32, 'CreateSemaphoreA', 4, False, True)}
SYNC_PIN = '72620b3e36768f735c41cbf772163c88fb5866272fe4e7a67da3a9ab5fa182f2'
THREAD_ABI = {'current_thread': (K32, 'GetCurrentThread', 0, False, True)}
THREAD_PIN = '055598f71787be3d9fe4c4b2e5b77a2ebbeb02a5494f32028f8925b9f65c6d91'
NPOS_PIN = '444c7c8455ee507748b2592ec8fc1ba69fe620ad578bef77750c370bef86b5ba'
MATRIX_PIN = '77979a6cfa862ec8c6a88ece727e24ae5cec34678508c8e29980dd7871096230'
PRODUCT_PIN = 'cbbb4c95609b5adf8d18a7b32778599f2c133afc9cbc0775682a323e0560acb8'
PRODUCT_ABI = {'matrix_product': ('d3dx9_36.dll', 'D3DXMatrixMultiply', 3, False, True),
               'normal_product': ('d3dx9_36.dll', 'D3DXVec3TransformNormal', 3, False, True)}
PRODUCT_THUNKS = {0x696cac: (0x8a495c, 'matrix_product'), 0x696cd6: (0x8a49d8, 'normal_product')}
MATRIX_ABI = {'matrix_translation': ('d3dx9_36.dll', 'D3DXMatrixTranslation', 4, False, True),
              'matrix_scaling': ('d3dx9_36.dll', 'D3DXMatrixScaling', 4, False, True),
              'matrix_transpose': ('d3dx9_36.dll', 'D3DXMatrixTranspose', 2, False, True)}
MATRIX_THUNKS = {0x696cfa: (0x8a49c0, 'matrix_translation'), 0x696d18: (0x8a49ac, 'matrix_scaling'),
                 0x696d0c: (0x8a49b4, 'matrix_transpose')}
C_STORAGE_GAPS = {0x6e33ed, 0x71f302, 0x79c7a2, 0x79c7b3, 0x79c7c2, 0x79cbdb,
                  0x79e709, 0x79f5ba, 0x7a024e, 0x7a0824, 0x5ba910}
MOVE_ABI = {'move_secure': (CRT, 'memmove_s', 4, True, True)}
MOVE_CALLERS = {(0x6237e6, 0x6234c0, 0x6237eb, '0x6236e0'),
                (0x623572, 0x622070, 0x623577, '0x6234c0'),
                (0x62212f, 0x7b2800, 0x622134, '0x622070')}
RESTRICTED = (LIBRARIES.keys() | PATH_ABI.keys() | LDIV_ABI.keys() | RELEASE_ABI.keys() |
              WINDOW_ABI.keys() | TIMER_ABI.keys() | MOVE_ABI.keys() | FLOAT_ABI.keys() | C_STORAGE_ABI.keys() |
              MUTEX_ABI.keys() | SEMAPHORE_ABI.keys() | THREAD_ABI.keys() | MATRIX_ABI.keys() | PRODUCT_ABI.keys())
RUNTIME = ['whole/main.cpp', 'whole/program.cpp', 'whole/image.cpp', 'whole/loader.cpp', 'whole/local_input.cpp', 'whole/service.cpp']
HEADERS = {'guest_command.hpp', 'observed_header_fields.hpp', 'vfs_bootstrap_catalog.hpp'}
SITES = 'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'
SOURCE = re.compile(r'  "\$\{CMAKE_CURRENT_LIST_DIR\}/(bands/[0-9a-f]{4}0000\.cpp|operations/[0-9a-f]\.cpp|program\.cpp|image_data\.cpp)"')
CONTINUE = r'(?=case (?P<next>0x[0-9a-f]+):\n|return \{(?P<owner>0x[0-9a-f]+),(?P<resume>0x[0-9a-f]+)\};\n)'
STATEMENT = re.compile(r'^case (0x[0-9a-f]+):\n// guest \1 size=(?P<size>5|6) ops=(?P<ops>[34]) kind=service\n'
                       r'local_call\(m,\1,Service::(?P<name>[a-z_]+)\);\n' + CONTINUE, re.M)
DATA = re.compile(r'^case (0x[0-9a-f]+):\n// guest \1 size=5 ops=1 kind=data\nload_command_cell\(m,\1\);\n' + CONTINUE, re.M)
NPOS = re.compile(DATA.pattern.replace('load_command_cell', 'load_npos_cell'), re.M)
INIT = re.compile(r'^case (0x[0-9a-f]+):\n// guest \1 size=5 ops=3 kind=initializer\n'
                  r'return initialize_c\(m,(0x[0-9a-f]+),\1,(0x[0-9a-f]+),(0x[0-9a-f]+)\);$', re.M)
FUNCTION = re.compile(r'Transfer ((?:fn|part|orphan)_[0-9a-f]{8})\(\[\[maybe_unused\]\] Client& m,u32 pc\) \{\nswitch\(pc\) \{\n')
CALL = re.compile(r'^// guest (0x[0-9a-f]+) size=5 ops=\d+ kind=call\nreturn call\(m,(0x[0-9a-f]+),\1,(0x[0-9a-f]+),(0x[0-9a-f]+)\);$', re.M)
BLOCK = re.compile(r'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&(\w+)\},')
EDGE = re.compile(r'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)(?:,FrameAction::(open|close),(\d+),(0x[0-9a-f]+),(0x[0-9a-f]+))?\},')
RAW_STRING = re.compile(r'(?<![\w"])(?:u8|[uUL])?R"')
# Two adjacent SEH frame helpers, located by shape. Bytes between the register saves and the
# final chain write are not interpreted.
HELPERS = re.compile(rb'\x68.{4}\x64\xff\x35\0{4}\x8b\x44\x24\x10\x89\x6c\x24\x10\x8d\x6c\x24\x10\x2b\xe0\x53\x56\x57'
                     rb'.{0,40}?\x64\xa3\0{4}(\xc3)'
                     rb'(\x8b\x4d\xf0\x64\x89\x0d\0{4}\x59\x5f\x5f\x5e\x5b\x8b\xe5\x5d\x51(\xc3))', re.S)
ACTIONS = {None: 0, 'open': 1, 'close': 2}
EDGE_RECORD = struct.Struct('<QQQI4xQQQ')
BLOCK_RECORD = struct.Struct('<III4xQ')


class Reject(ValueError):
    def __init__(self, code, detail):
        super().__init__(f'{code}: {detail}')
        self.code = code


def need(ok, code, detail):
    if not ok:
        raise Reject(code, detail)


class PE:
    def __init__(self, data):
        self.data = data
        need(data[:2] == b'MZ', 'image', 'no MZ header')
        head = struct.unpack_from('<I', data, 0x3c)[0]
        need(data[head:head + 4] == b'PE\0\0', 'image', 'no PE header')
        count, optional = struct.unpack_from('<H12xH', data, head + 6)
        magic = struct.unpack_from('<H', data, head + 24)[0]
        need(magic in (0x10b, 0x20b), 'image', 'unknown optional header')
        wide = magic == 0x20b
        self.base = struct.unpack_from('<Q' if wide else '<I', data, head + 24 + (24 if wide else 28))[0]
        self.entry = self.base + struct.unpack_from('<I', data, head + 24 + 16)[0]
        self.imports_rva = struct.unpack_from('<I', data, head + 24 + (112 if wide else 96) + 8)[0]
        self.sections = {}
        for at in range(head + 24 + optional, head + 24 + optional + 40 * count, 40):
            name = data[at:at + 8].rstrip(b'\0').decode('ascii')
            self.sections[name] = struct.unpack_from('<4I', data, at + 8)

    def raw(self, rva, size):
        for virtual, start, stored, offset in self.sections.values():
            if start <= rva and rva + size <= start + min(virtual, stored):
                return self.data[offset + rva - start:offset + rva - start + size]
        raise Reject('image', f'RVA {rva:#x} is not backed by {size} file bytes')

    def text(self, name='.text'):
        virtual, start, stored, offset = self.sections[name]
        return start, self.data[offset:offset + min(virtual, stored)]

    def string(self, rva):
        out = bytearray()
        while (c := self.raw(rva + len(out), 1)) != b'\0':
            out += c
        return out.decode('ascii')

    def word(self, rva):
        return struct.unpack('<I', self.raw(rva, 4))[0]

    def imports(self):
        """IAT slot VA -> (module, name) for named imports of a 32-bit image."""
        slots, at = {}, self.imports_rva
        while any(entry := struct.unpack('<5I', self.raw(at, 20))):
            lookup, stamp, _, module, table = entry
            need(lookup and not stamp, 'import', 'bound descriptor or no lookup table')
            index = 0
            while thunk := self.word(lookup + index):
                need(self.word(table + index) == thunk, 'import', 'IAT differs from its lookup table')
                if not thunk >> 31:
                    slots[self.base + table + index] = self.string(module), self.string(thunk + 2)
                index += 4
            at += 20
        return slots


@dataclass
class Evidence:
    client: bytes
    sites: object            # iterable of lines
    functions: str
    effects: str
    sources: str             # sources.cmake
    cmake: str               # CMakeLists.txt
    source: object           # relative path -> C++ text
    service_hpp: str
    service_cpp: str
    manifest: str             # reviewed direct FF15 declaration table
    grants: str               # separately reviewed E8 site table
    roots: dict               # actual runtime and generated directories
    denied: dict = field(default_factory=dict)
    headers: list = field(default_factory=list)  # headers found beside the generated sources
    ninja: str | None = None
    linked: bytes | None = None
    linkmap: str | None = None
    client_sha256: str = CLIENT
    npos: bool = False


def plain(text):
    return re.sub(r'//[^\n]*|/\*.*?\*/', ' ', text, flags=re.S)


def declarations(header, implementation):
    """Service ordinals from the enum; argument, cleanup and result shape must match the ABI table."""
    header, implementation = plain(header), plain(implementation)
    for text in (header, implementation):
        need(not RAW_STRING.search(text) and '\\\n' not in text and
             all(re.fullmatch(r'#(?:pragma once|include ["<][\w./]+[">])', d.strip())
                 for d in re.findall(r'^\s*(?:#|%:).*$', text, re.M)), 'declaration', 'conditional or macro in service declarations')
    found = re.findall(r'enum class Service\s*\{([^}]*)\}', header)
    need(len(found) == 1 and '=' not in found[0], 'declaration', 'ambiguous Service enum')
    names = [n.strip() for n in found[0].split(',') if n.strip()]
    need(len(set(names)) == len(names), 'declaration', 'repeated Service name')
    body = re.findall(r'Signature signature\(u32 pc, Service service\) \{\s*switch \(service\) \{(.*?)default:', implementation, re.S)
    need(len(body) == 1, 'declaration', 'no unique signature switch')
    shape = {}
    for labels, words, cdecl, returns, extra in re.findall(
            r'((?:case Service::\w+:\s*)+)return \{(\d+), (true|false), (true|false)(, true|, false, 2)?\};', body[0]):
        for name in re.findall(r'Service::(\w+)', labels):
            need(name not in shape, 'declaration', f'{name} declared twice')
            need((extra == ', true') == (name in LDIV_ABI), 'declaration', f'{name} wrong EDX result')
            need((extra == ', false, 2') == (name == 'register_class'), 'declaration', f'{name} wrong AX width')
            shape[name] = int(words), cdecl == 'true', returns == 'true'
    required = ABI | {k: v for k, v in OPTIONAL.items() if k in names}
    if 'string_search' in names:  # sealed-register use only, never a generic FF15 manifest/slot
        required['string_search'] = CRT, 'strchr', 2, True, True
    if TIMER_ABI.keys() & set(names):
        required.update(TIMER_ABI)
    if 'mutex_create' in names:
        required.update(MUTEX_ABI)
        need(re.search(r'case Service::mutex_create:\s*mutex_create\(m, frame\);\s*break;', implementation),
             'declaration', 'missing checked anonymous mutex creation')
    if 'semaphore_create' in names:
        required.update(SEMAPHORE_ABI)
        need('mutex_create' in names and re.search(
            r'case Service::semaphore_create:\s*semaphore_create\(m, frame\);\s*break;', implementation),
            'declaration', 'missing checked semaphore creation or shared issuer')
    if 'current_thread' in names:
        required.update(THREAD_ABI)
        need(re.search(r'case Service::current_thread:\s*current_thread\(m, frame\);\s*break;', implementation),
             'declaration', 'missing checked NT thread value')
    if C_STORAGE_ABI.keys() & set(names):
        required.update(C_STORAGE_ABI)
        need(re.search(r'case Service::c_allocate:\s*case Service::aligned_allocate:\s*'
                       r'crt_reserve\(m, frame, service\);\s*break;', implementation),
             'declaration', 'missing checked C allocation service')
    if MOVE_ABI.keys() & set(names):
        required.update(MOVE_ABI)
    if WINDOW_ABI.keys() & set(names):
        required.update(WINDOW_ABI)
        need('unsigned result_width = 4;' in implementation and
             'step.put(0, abi.result_width, frame.result());' in implementation,
             'declaration', 'class registration must publish only the returned atom')
    if PATH_ABI.keys() & set(names):
        required.update(PATH_ABI)
    if LDIV_ABI.keys() & set(names):
        need(re.search(r'bool returns_edx\s*=\s*false;', implementation), 'declaration', 'not single-word by default')
        required.update(LDIV_ABI)
    if RESTRICTED.intersection(names):
        required.update(OPTIONAL | LIBRARIES)
        # The direct entry must save pc+5 only for E8 calls. FF /2 register calls have a separate entry.
        lengths = re.findall(r'void local_call\(Client& m, u32 pc, Service service\) \{\s*'
                             r'const u8 length = \(([^()]*)\) \? 5 : 6;\s*Step step\(m, pc, length\);\s*'
                             r'local_call_body\(m, step, \{pc, length, Site::whole_instruction\}, service\);\s*\}', implementation)
        short = STUBBED | {'control_precision', 'allocate_new', 'allocate_array'}
        if PRODUCT_ABI.keys() & set(names):
            required.update(PRODUCT_ABI)
            short.update(PRODUCT_ABI)
            need(re.search(r'case Service::matrix_product:\s*case Service::normal_product:\s*'
                           r'product_boundary\(m, frame, service\);\s*break;', implementation),
                 'declaration', 'missing checked product case')
        if MATRIX_ABI.keys() & set(names):
            required.update(MATRIX_ABI)
            short.update(MATRIX_ABI)
            need(re.search(r'case Service::matrix_translation:\s*case Service::matrix_scaling:\s*'
                           r'case Service::matrix_transpose:\s*matrix_boundary\(m, frame, service\);\s*break;',
                           implementation), 'declaration', 'missing exact matrix result boundary')
        if FLOAT_ABI.keys() & set(names):
            required.update(FLOAT_ABI)
            short.add('floor_value')
            dispatch = re.findall(r'((?:case Service::\w+:\s*)+)ScalarReturnBoundary::invoke\(m, frame, service, bytes, finish\);\s*return;',
                                  implementation)
            need(len(dispatch) == 1 and sorted(re.findall(r'Service::(\w+)', dispatch[0])) == sorted(FLOAT_ABI) and
                 'm.x87.with_external_return(' in implementation and 'numeric_returns::prepare(frame, service, m)' in implementation,
                 'declaration', 'scalar return must use checked ST0 publication')
        if RELEASE_ABI.keys() & set(names):
            required.update(RELEASE_ABI)
            short.update(RELEASE_ABI)
        need(len(lengths) == 1 and sorted(re.split(r'\s*\|\|\s*', lengths[0])) ==
             sorted('service == Service::' + name for name in short), 'declaration', 'wrong direct call lengths')
    for name, form in shape.items():
        need(name in required and name in names and form == required[name][2:], 'declaration', f'{name} signature differs from its ABI')
    need(shape.keys() == required.keys(), 'declaration', f'missing signatures: {sorted(required.keys() - shape.keys())}')
    return {name: names.index(name) for name in shape}


def declared_slots(manifest, imports):
    lines = manifest.splitlines()
    need(lines and lines[0] == 'service\tmodule\tname\tslot', 'manifest', 'wrong declaration header')
    have = set()
    for row in lines[1:]:
        name, module, symbol, slot = row.split('\t')
        need(name in ABI and name not in STUBBED and name not in have and
             ABI[name][:2] == (module, symbol) == imports.get(int(slot, 16)), 'manifest', f'wrong or duplicate import: {row}')
        have.add(name)
    need(have == ABI.keys() - STUBBED, 'manifest', 'missing direct declaration')


def active_sources(listing, cmake):
    lines = listing.splitlines()
    need(len(lines) > 2 and lines[0] == 'set(WHOLE_SOURCES' and lines[-1] == ')', 'cmake', 'unexpected sources.cmake form')
    found = [SOURCE.fullmatch(line) for line in lines[1:-1]]
    need(all(found), 'cmake', 'commented, foreign or malformed source entry')
    files = [m[1] for m in found]
    need(len(set(files)) == len(files), 'cmake', 'duplicate source')
    code = re.sub(r'#\[(=*)\[.*?\]\1\]|#[^\n]*', ' ', cmake, flags=re.S)
    target = re.findall(r'add_executable\(\s*skyrace-offline\s+([^)]*)\)', code)
    need(len(target) == 1 and target[0].split() == RUNTIME + ['${WHOLE_SOURCES}'], 'cmake', 'client source list differs')
    include = code.find('include("${CLIENT_SOURCE}/sources.cmake")')
    need(0 <= include < code.find('add_executable(skyrace-offline') and code.count('WHOLE_SOURCES') == 1,
         'cmake', 'generated source list is inactive or overridden')
    need(not re.search(r'(target_sources|target_compile_definitions|add_compile_definitions|add_definitions|'
                       r'set_source_files_properties|target_precompile_headers)\(\s*(skyrace-offline|[^)]*-D)', code),
         'cmake', 'extra client source or definition')
    return files


def ninja_sources(text, files):
    """The configured graph compiles and links exactly the active list."""
    rows = re.findall(r'^build (CMakeFiles/skyrace-offline\.dir/\S+\.obj?): \S+ (\S+)[^\n]*\n((?:  [^\n]*\n)*)', text, re.M)
    tails, roots, includes = Counter(), {}, set()
    for _, path, settings in rows:
        path = path.replace('$:', ':')
        tail = next((name for name in RUNTIME + files if path.endswith('/' + name)), None)
        need(tail is not None, 'ninja', f'foreign source {path}')
        root = path.removesuffix(tail)
        need(roots.setdefault('runtime' if tail in RUNTIME else 'generated', root) == root, 'ninja', f'second source root {root}')
        tails[tail] += 1
        flags = re.search(r'^  FLAGS = (.*)$', settings, re.M)
        need(flags and not re.search(r'(^| )(-D(?!NDEBUG( |$))|-include|-U)', flags[1]) and '  DEFINES' not in settings,
             'ninja', f'preprocessor flag on {tail}')
        include = re.search(r'^  INCLUDES = (.*)$', settings, re.M)
        need(include, 'ninja', f'no include path for {tail}')
        includes.update(include[1].split())
    need(tails == Counter(RUNTIME + files), 'ninja', 'compiled source list differs')
    lift, generated = ('-I' + roots[k].rstrip('/') for k in ('runtime', 'generated'))
    need(includes == {lift, lift + '/whole', generated}, 'ninja', 'foreign or missing include directory')
    link = re.findall(r'^build skyrace-offline\.exe: \S+ ([^|\n]*)', text, re.M)
    need(len(link) == 1 and Counter(link[0].split()) == Counter(r[0] for r in rows), 'ninja', 'linked object list differs')
    return roots


def bodies(text):
    rows = {}
    for line in text.splitlines()[1:]:
        entry, _, thunk, _, _, ranges = line.split('\t')[:6]
        rows[int(entry, 16)] = thunk == '1', [tuple(int(x, 16) for x in r.split('-')) for r in ranges.split(';')]
    return rows


def helpers(pe, functions):
    start, text = pe.text()
    found = list(HELPERS.finditer(text))
    need(len(found) == 1, 'helper', f'{len(found)} frame helper pairs')
    m, base = found[0], pe.base + start
    opening, closing = base + m.start(), base + m.start(2)
    for entry, last in ((opening, base + m.start(1)), (closing, base + m.start(3))):
        need(functions.get(entry) == (False, [(entry, last)]), 'helper', f'{entry:#x} body is not its shape')
    return {opening: ('open', base + m.start(1)), closing: ('close', base + m.start(3))}


@dataclass(frozen=True)
class Startup:
    owner: int
    data: int
    init: int
    helper: int
    blocked: int
    cpp_helper: int
    callbacks: tuple


def startup(pe, imports, functions, near, owner):
    """Find the sole imported data use and the two distinct initializer thunks by identity."""
    start, text = pe.text()
    base = pe.base + start

    def unique(items, label):
        items = list(items)
        need(len(items) == 1, 'startup', f'{len(items)} candidates for {label}')
        return items[0]

    def operand(name, prefix):
        slot = unique((va for va, key in imports.items() if key == (CRT, name)), name)
        code = prefix + struct.pack('<I', slot)
        return base + unique((m.start() for m in re.finditer(re.escape(code), text)), name)

    def thunk(name):
        target = operand(name, b'\xff\x25')
        need(functions.get(target) == (True, [(target, target + 5)]), 'startup', f'not a six-byte thunk: {name}')
        return unique((v for v, t in near.items() if t == target), name), target

    data = operand('_acmdln', b'\xa1')
    need(text[data - base + 5:data - base + 7] == b'\x8b\x30', 'startup', 'missing command dereference')
    init, helper = thunk('_initterm_e')
    blocked, cpp_helper = thunk('_initterm')
    home = owner(init)
    need(home and not functions[home][0] and all(owner(p) == home for v in (init, blocked, data) for p in (v, v+4, v+5))
         and owner(data+6) == home, 'startup', 'initializer or command crosses owner')
    push_end, end, push_begin, begin = struct.unpack('<BIBI', pe.raw(init - pe.base - 10, 10))
    need(push_end == push_begin == 0x68 and end - begin == 12, 'startup', 'C table is not a three-word interval')
    zero, first, second = struct.unpack('<III', pe.raw(begin - pe.base, 12))
    need(not zero and first != second and all(v in functions and not functions[v][0] for v in (first, second)),
         'startup', 'invalid C table entries')
    return Startup(home, data, init, helper, blocked, cpp_helper, (first, second))


def approved_stubs(pe, grants, near, stubs, owner):
    approved = {}
    for row in csv.DictReader(io.StringIO(grants), delimiter='\t'):
        pc, home, resume, thunk, slot = (int(row[k], 16) for k in ('pc', 'owner', 'resume', 'thunk', 'slot'))
        service = row['service']
        code, jump = pe.raw(pc - pe.base, 5), pe.raw(thunk - pe.base, 6)
        need(pc not in approved and home and owner(pc) == owner(pc+4) == owner(resume) == home and resume == pc + 5
             and near.get(pc) == thunk and service in STUBBED and stubs.get(thunk) == (service, row['module']+'!'+row['name'])
             and code.hex() == row['call_bytes'] and jump.hex() == row['thunk_bytes'] and jump == b'\xff\x25' + struct.pack('<I', slot),
             'grant', f'{pc:#x} does not match the reviewed E8 grant')
        approved[pc] = service
    return approved


def precision(pe, imports, functions, near, owner):
    # The export does NOT tag this six-byte body as a thunk. No blanket thunk exception:
    # require a unique FF25 body, a single E8 caller, and the observed cdecl cleanup.
    slots = [s for s, key in imports.items() if key == OPTIONAL['control_precision'][:2]]
    need(len(slots) == 1, 'precision', 'absent or duplicate _controlfp_s slot')
    start, text = pe.text()
    jump = b'\xff\x25' + struct.pack('<I', slots[0])
    targets = [pe.base + start + m.start() for m in re.finditer(re.escape(jump), text)]
    need(len(targets) == 1, 'precision', 'absent or ambiguous _controlfp_s stub')
    target = targets[0]
    sites = [va for va, t in near.items() if t == target]
    need(functions.get(target) == (False, [(target, target + 5)]) and len(sites) == 1,
         'precision', 'unreviewed _controlfp_s body or caller count')
    pc = sites[0]
    need(owner(pc) and owner(pc) == owner(pc+5) and pe.raw(pc - pe.base + 5, 3) == b'\x83\xc4\x0c',
         'precision', 'missing cdecl resume')
    return pc, target


def library_paths(pe, text, functions, imports, near, denied, owner):
    """Recognize E8 -> [E9 ->] FF25 and FF15 separately, even when the import names agree."""
    def slot(name):
        matches = [va for va, key in imports.items() if key == LIBRARIES[name][:2]]
        need(len(matches) == 1, 'library', f'missing or ambiguous slot for {name}')
        return matches[0]

    def target(name):
        targets = {near.get(va) for va, service in LIBRARY_CALLS.items() if service == name}
        need(len(targets) == 1 and None not in targets, 'library', f'wrong E8 callers for {name}')
        return targets.pop()

    module, new = slot('module_file_name'), slot('allocate_new')
    scalar, array = target('allocate_new'), target('allocate_array')
    jump = b'\xff\x25' + struct.pack('<I', new)
    need(functions.get(scalar) == (True, [(scalar, scalar + 5)]) and pe.raw(scalar - pe.base, 6) == jump
         and text.count(jump) == 1, 'library', 'not the unique operator new FF25 thunk')
    need(functions.get(array) == (True, [(array, array + 4)]) and
         pe.raw(array - pe.base, 5) == b'\xe9' + struct.pack('<i', scalar - array - 5),
         'library', 'new[] is not a single tail jump to operator new')
    need(scalar not in denied and array not in denied, 'library', 'allocation path crosses policy')
    for pc, service in LIBRARY_CALLS.items():
        if service == 'module_file_name':
            need(pe.raw(pc - pe.base, 6) == b'\xff\x15' + struct.pack('<I', module), 'library', 'wrong module operand')
            end = pc + 6
        else:
            # One caller saves EAX in EDI before removing the one cdecl argument.
            cleanup = (b'\x8b\xf8' if pc == 0x62317e else b'') + b'\x83\xc4\x04'
            need(pe.raw(pc + 5 - pe.base, len(cleanup)) == cleanup, 'library', f'{pc:#x} wrong cdecl cleanup')
            end = pc + 4 + len(cleanup)
        home = owner(pc)
        need(home and not functions[home][0] and all(owner(v) == home and v not in denied for v in range(pc, end + 1)),
             'library', f'{pc:#x} crosses owner or policy')
    symbol = '!'.join(imports[new])
    slots = {module: ('module_file_name', '!'.join(imports[module])), new: ('allocate_new', symbol)}
    stubs = {scalar: ('allocate_new', symbol), array: ('allocate_array', symbol)}
    # Fusing a reviewed call does not enable dispatch into either thunk.
    jumps = {scalar: (6, '', 'indirect-or-local-branch'), array: (5, hex(scalar), 'out-of-body-branch')}
    return slots, stubs, jumps


def selected_manifest(profile, pin):
    raw = (Path(__file__).resolve().parents[3] / f'runs/sho-{profile}-913311e/approved.tsv').read_bytes()
    need(hashlib.sha256(raw).hexdigest() == pin, 'selection', f'wrong {profile} witnesses')
    return csv.DictReader(raw.decode('ascii').splitlines(), delimiter='\t')


def matrix_sites(pe, functions, owner, denied, imports, near, stubs, jumps, profile, pin, thunks, abi):
    for target, (slot, name) in thunks.items():
        need([v for v, symbol in imports.items() if symbol == abi[name][:2]] == [slot] and
             functions.get(target) == (True, [(target, target+5)]) and target not in denied and
             pe.raw(target-pe.base, 6) == b'\xff\x25' + struct.pack('<I', slot),
             'matrix', f'{target:#x} wrong matrix provider')
        stubs[target] = name, '!'.join(imports[slot])
        jumps[target] = 6, '', 'indirect-or-local-branch'
    permitted = {}
    for row in selected_manifest(profile, pin):
        pc, caller, resume, target, slot = (int(row[k], 16) for k in ('pc', 'owner', 'resume', 'target', 'slot'))
        need(thunks.get(target) == (slot, row['service']) and near.get(pc) == target and
             resume == pc + 5 and all(owner(a) == caller and a not in denied for a in range(pc, resume+1)),
             'matrix', f'{pc:#x} unverified matrix caller')
        permitted[pc] = row['service']
    return permitted


def mutex_sites(pe, owner, denied, imports, slots):
    need([v for v, imp in imports.items() if imp == (K32, 'CreateMutexA')] == [0x8a40fc] and
         imports.get(0x8a40f8) == (K32, 'CloseHandle'), 'mutex', 'unknown import cells')
    slots[0x8a40fc] = 'mutex_create', K32 + '!CreateMutexA'
    result = {}
    for r in selected_manifest('mutex-issuance', MUTEX_PIN):
        pc, root, resume, save, cell, reg, exit_pc, close = (int(r[k], 16) for k in
            ('pc', 'owner', 'resume', 'save', 'cell', 'registration', 'exit', 'close'))
        result[pc] = 'mutex_create'
        exit_push = b'\x68' + struct.pack('<I', exit_pc)
        need(root + 6 == pc and pc + 6 == resume and save in (resume, resume+5) and
             pe.raw(root-pe.base, 12) == bytes.fromhex('6a006a006a00ff15fc408a00') and
             pe.raw(resume-pe.base if save != resume else save+10-pe.base, 5) == exit_push and
             pe.raw(save-pe.base, 5) == b'\xa3' + struct.pack('<I', cell) and
             pe.raw(reg-pe.base, 7) == b'\xe8' + struct.pack('<i', 0x694c8c-reg-5) + b'\x59\xc3' and
             all(owner(v) == root and v not in denied for v in range(root, reg+7)) and
             close == exit_pc+6 and owner(close) == exit_pc and
             pe.raw(exit_pc-pe.base, 12) == b'\xa1' + struct.pack('<I', cell) + bytes.fromhex('50ff15f8408a00'),
             'mutex', f'{pc:#x} unverified mutex caller or publication')
    return result


def thread_sites(pe, owner, denied, imports, near, slots, refusals):
    row, = selected_manifest('thread-values', THREAD_PIN)
    pc, entry, resume, slot = (int(row[k], 16) for k in ('pc', 'owner', 'resume', 'slot'))
    need((pc, entry, resume, slot) == (0x626a39, 0x626a30, 0x626a3f, 0x8a4078) and
         [a for a, name in imports.items() if name == THREAD_ABI['current_thread'][:2]] == [slot] and
         imports.get(slot+4) == (K32, 'SetThreadAffinityMask') and
         pe.raw(entry-pe.base, 22) == bytes.fromhex('83ec28535556576a01ff1578408a0050ff157c408a00') and
         all(owner(a) == entry and a not in denied for a in range(entry, resume+7)) and
         not owner(0x6269e1) and pe.raw(0x6269e1-pe.base, 6) == bytes.fromhex('8b3578408a00'),
         'thread', 'changed NT thread-value origin or observer')
    for edge, caller in ((0x626b33, 0x626b20), (0x626b74, 0x626b50)):
        need(near.get(edge) == entry and owner(edge) == caller and owner(edge+5) == caller,
             'thread', f'{edge:#x} wrong thread-value parent')
    slots[slot] = 'current_thread', K32 + '!GetCurrentThread'
    refusals[0x6269e1] = 'MOV', 1, 'import-value:KERNEL32.dll!GetCurrentThread'
    for name, addresses in (('SetThreadAffinityMask', (0x626a40,)), ('InterlockedIncrement', (0x74f4b6,)),
                            ('InterlockedDecrement', (0x74f581, 0x74f640, 0x74f781, 0x74f88e)),
                            ('WaitForSingleObject', (0x74f4c6,)), ('SetEvent', (0x74f58f, 0x74f64e, 0x74f78f, 0x74f89c))):
        for va in addresses:
            raw = pe.raw(va-pe.base, 6)
            need(raw[:2] == b'\xff\x15' and imports.get(int.from_bytes(raw[2:], 'little')) == (K32, name),
                 'thread', f'{va:#x} wrong thread refusal')
            refusals[va] = 'CALL', 4, 'import:KERNEL32.dll!' + name
    return {pc: 'current_thread'}


def sync_sites(pe, owner, denied, imports, slots):
    need([v for v, imp in imports.items() if imp == (K32, 'CreateSemaphoreA')] == [0x8a40b0],
         'sync', 'wrong semaphore import')
    slots[0x8a40b0] = 'semaphore_create', K32 + '!CreateSemaphoreA'
    result = {}
    for r in selected_manifest('sync-roots', SYNC_PIN):
        pc, root, resume, slot, save, cell, reg, exit_pc, close = (int(r[k], 16) for k in
            ('pc', 'owner', 'resume', 'slot', 'save', 'cell', 'registration', 'exit', 'close'))
        sem = slot == 0x8a40b0
        args = bytes.fromhex('6a0068ff7f00006a006a00' if sem else '6a006a006a00')
        setup = args + b'\xff\x15' + struct.pack('<I', slot) + b'\x68' + struct.pack('<I', exit_pc)
        setup += b'\xa3' + struct.pack('<I', cell)
        if not sem:
            setup += b'\xc6\x05' + struct.pack('<I', cell + 4) + b'\x00'
        setup += b'\xe8' + struct.pack('<i', 0x694c8c-reg-5) + b'\x59\xc3'
        # The long shutdown shape tests a separate list, with a still-held delete
        # on the nonempty arm. Only its zero arm directly reaches the close.
        prefix = b''
        if not sem:
            head = struct.pack('<I', cell-8)
            prefix = (b'\xa1' + head + bytes.fromhex('85c0741e568d9b000000008b3050e8') +
                      struct.pack('<i', 0x69501a-exit_pc-24) + bytes.fromhex('83c40485f68bc6a3') +
                      head + bytes.fromhex('75ea5e'))
        cleanup = prefix + b'\xa1' + struct.pack('<I', cell) + bytes.fromhex('50ff15f8408a00c3')
        need(slot in (0x8a40b0, 0x8a40fc) and slots[slot][0] == r['service'] and
             pc == root + len(args) and resume == pc+6 and save == resume+5 and reg+7 == root+len(setup) and
             close+7 == exit_pc+len(cleanup) and pe.raw(root-pe.base, len(setup)) == setup and
             pe.raw(exit_pc-pe.base, len(cleanup)) == cleanup and
             all(owner(v) == root and v not in denied for v in range(root, reg+7)) and
             all(owner(v) == exit_pc and v not in denied for v in range(exit_pc, close+7)),
             'sync', f'{pc:#x} wrong creation, publication or exit route')
        result[pc] = r['service']
    return result


def c_storage_sites(pe, owner, denied, imports, slots):
    for slot, name in C_STORAGE_SLOTS.items():
        need([v for v, imp in imports.items() if imp == C_STORAGE_ABI[name][:2]] == [slot],
             'storage', 'missing or ambiguous C allocator')
        slots[slot] = name, '!'.join(imports[slot])
    result = {}
    for row in selected_manifest('aligned-storage', C_STORAGE_PIN):
        pc, home, resume, slot, push, size, cleanup = (int(row[k], 16) for k in
            ('pc', 'owner', 'resume', 'slot', 'push', 'size', 'cleanup'))
        aligned = slot == 0x8a4624
        start = push - 2 if aligned else push
        need(pc not in result and C_STORAGE_SLOTS.get(slot) == row['service'] and
             row['alignment'] == ('0x10' if aligned else '') and resume == cleanup == pc + 6 and
             pc - push in (2, 5) and 0 < size <= 16 << 20 and
             all(owner(v) == home and v not in denied for v in range(start, cleanup + 4)),
             'storage', f'{pc:#x} wrong C reservation window')
        raw = pe.raw(push-pe.base, pc-push)
        need(raw[0] == (0x6a if len(raw) == 2 else 0x68) and int.from_bytes(raw[1:], 'little', signed=True) == size and
             (not aligned or pe.raw(start-pe.base, 2) == b'\x6a\x10') and
             pe.raw(pc-pe.base, 9) == b'\xff\x15' + struct.pack('<I', slot) + bytes((0x83, 0xc4, 8 if aligned else 4)),
             'storage', f'{pc:#x} wrong C allocation size, alignment or cleanup')
        result[pc] = row['service']
    return result


def storage_manifest():
    for profile, pin in STORAGE_PINS.items():
        yield from selected_manifest(profile, pin)


def storage_sites(pe, functions, imports, denied, near, owner, stubs, jumps):
    # Derive providers independently, starting with the export and original IAT.
    for name, abi in RELEASE_ABI.items():
        slots = [slot for slot, who in imports.items() if who == abi[:2]]
        need(len(slots) == 1, 'storage', 'ambiguous delete slot')
        code = b'\xff\x25' + struct.pack('<I', slots[0])
        entries = [pc for pc, (thunk, spans) in functions.items() if thunk and spans == [(pc, pc + 5)]
                   and pe.raw(pc - pe.base, 6) == code]
        need(len(entries) == 1 and entries[0] not in denied, 'storage', 'unverified delete thunk')
        stubs[entries[0]] = (name, '!'.join(abi[:2]))
        jumps[entries[0]] = (6, '', 'indirect-or-local-branch')
    approved = {}
    for r in storage_manifest():
        pc, home, resume, target, slot, push, cleanup = (int(r[k], 16) for k in
            ('pc', 'owner', 'resume', 'target', 'slot', 'push', 'cleanup'))
        name = r['service']
        need(pc not in approved and near.get(pc) == target and resume == pc + 5 and
             stubs.get(target) == (name, '!'.join(imports[slot])) and not functions[home][0] and
             all(owner(v) == home and v not in denied for v in range(push, cleanup + 3)),
             'storage', f'{pc:#x} wrong provider or owner')
        need(pe.raw(cleanup - pe.base, 3) == b'\x83\xc4\x04', 'storage', f'{pc:#x} wrong cleanup')
        prefix = pe.raw(push - pe.base, pc - push)
        if name in RELEASE_ABI:
            need(not r['size'] and prefix in (b'\x50', b'\x51', b'\x53\x2b\xe8'), 'storage', 'delete operand')
            if pc not in (0x403b0a, 0x605e7b, 0x62236c):
                need(name == 'release_new' and prefix == b'\x50' and cleanup == resume and
                     pe.raw(pc - pe.base - 8, 7) == b'\x8b\x43\x04\x85\xc0\x74\x09' and
                     all(owner(a) == home and a not in denied for a in range(pc-8, pc+9)),
                     'storage', 'unverified null guard or join')
        else:
            width = 1 if prefix[0] == 0x6a else 4
            need(prefix[0] in (0x6a, 0x68) and int.from_bytes(prefix[1:1+width], 'little', signed=True)
                 == int(r['size'], 16) > 0, 'storage', 'wrong size immediate')
            gap = prefix[1+width:]
            if pc in (0x62350f, 0x68b5d2):
                need((pc, home, prefix) in ((0x62350f, 0x6234c0, bytes.fromhex('6800020000 83c701')),
                                            (0x68b5d2, 0x68b550, bytes.fromhex('6a28 894620'))),
                     'storage', 'wrong non-stack allocation window')
            elif gap:
                need(len(gap) >= 4 and gap[0] in (0xc6, 0xc7, 0x88, 0x89) and gap[2] == 0x24 and
                     gap[1] & 0xc7 in (0x44, 0x84) and (gap[0] < 0xc6 or not gap[1] & 56),
                     'storage', 'not a fixed stack MOV')
                end = 3 + (1 if gap[1] >> 6 == 1 else 4)
                need(len(gap) == end + {0xc6: 1, 0xc7: 4}.get(gap[0], 0) and
                     int.from_bytes(gap[3:end], 'little', signed=True) >= 4, 'storage', 'argument overlap')
        approved[pc] = name
    # This single variable request is not an immediate and has no StorageRule.
    # The outer call has two caller-cleaned words, the inner E8 only one.
    for start, home, last, thunk, window in (
            (0x622116, 0x622070, 0x622224, False, '6a00 57 e862031900 8b4e04 83c408 8be8'),
            (0x7b2480, 0x7b2480, 0x7b24da, False,
             '8b4c2404 83ec0c 85c9 7716 33c9 8d148d00000000 52 e83e2beeff 83c404 83c40c c3 '
             '83c8ff 33d2 f7f1 83f804 73e0 8d442410 50 8d4c2404 c744241400000000 ff15ac468a00 '
             '68089d9900 8d4c2404 51 c744240818009900 e8f12aeeff'),
            (0x694fd8, 0x694fd8, 0x694fdd, True, 'ff2590468a00')):
        expected = bytes.fromhex(window)
        need(functions.get(home) == (thunk, [(home, last)]) and
             all(owner(v) == home and v not in denied for v in range(start, start + len(expected))) and
             pe.raw(start - pe.base, len(expected)) == expected,
             'capacity', f'{start:#x} wrong bytes, owner or policy')
    need(near.get(0x622119) == 0x7b2480 and near.get(0x7b2495) == 0x694fd8 and
         imports.get(0x8a4690) == LIBRARIES['allocate_new'][:2] and
         stubs.get(0x694fd8) == ('allocate_new', '!'.join(imports[0x8a4690])) and 0x7b2495 not in approved,
         'capacity', 'wrong parent, provider or duplicate storage grant')
    approved[0x7b2495] = 'allocate_new'
    return approved


def linked_storage(linked, ordinals):
    rules = {0x41f14f: (0x31138, 'allocate_new'), 0x62317e: (0x200, 'allocate_new'),
             0x811b82: (0x30, 'allocate_new')}
    for r in storage_manifest():
        rules[int(r['pc'], 16)] = (int(r['size'] or '0', 16), r['service'])
    data = b''.join(struct.pack('<III', pc, size, ordinals[name]) for pc, (size, name) in sorted(rules.items()))
    pe = PE(linked)
    virtual, _, stored, offset = pe.sections['.rdata']
    need(linked.count(data, offset, offset + min(virtual, stored)) == 1, 'storage', 'wrong linked rule table')
    # Independently corroborated (wrapper, initializer, object) triples. A
    # mixed-and-matched pair cannot witness the second scalar publication.
    start = linked.find(struct.pack('<III', 0x439830, 0x88f720, 0xa55788), offset, offset + min(virtual, stored))
    end = start + 146 * 12
    need(start >= offset and end <= offset + min(virtual, stored) and
         hashlib.sha256(memoryview(linked)[start:end]).hexdigest() ==
         '73c4d930b0f64e2160f5023fcbc098b1034bc4fe1fe9937a0b05d2dca6c398d7',
         'storage', 'wrong paired constructor witnesses')
    return len(rules)


def window_sites(pe, imports, functions, denied, owner, near):
    need(functions.get(0x4014b0) == (False, [(0x4014b0, 0x401659), (0x401660, 0x4016e2)]) and
         functions.get(0x4012b0) == (False, [(0x4012b0, 0x401496)]) and
         near.get(0x694e24) == 0x4014b0 and near.get(0x4014e2) == 0x401080 and
         pe.raw(0x694e1b-pe.base, 9) == bytes.fromhex('50566a006800004000') and
         pe.raw(0x8a694c-pe.base, 4) == b'App\0', 'window', 'changed class/caller identity')
    need(all(owner(v) == 0x4014b0 and v not in denied for v in range(0x4014b0, 0x401540)) and
         hashlib.sha256(pe.raw(0x4014f2-pe.base, 0x4e)).hexdigest() ==
         '7328f83d01f87c2430974e307c4f57f213ee1ca1895fe193ffd3208cf6bea43a', 'window', 'changed setup')
    need(hashlib.sha256(pe.raw(0x676000, 0x2b78)).hexdigest() ==
         'f96419c7ce6f22b2d40f8debc5d1b119c1a4a47ee4cfba4803e069ec941e2193', 'window', 'resource identity')
    slots = {}
    for pc, name in WINDOW_CALLS.items():
        slot = int.from_bytes(pe.raw(pc + 2 - pe.base, 4), 'little')
        need(pe.raw(pc - pe.base, 2) == b'\xff\x15' and imports.get(slot) == WINDOW_ABI[name][:2],
             'window', 'wrong direct window import')
        slots[slot] = name, '!'.join(imports[slot])
    return slots


def cursor_transport(source):
    band = source('bands/00400000.cpp')
    call = re.findall(r'^case 0x401527:\n// guest 0x401527 size=3 ops=3 kind=native\n'
                      r'(op_MOV_([0-9a-f])[0-9a-f]{15})\(m,0x401527,[^\n]*\);$', band, re.M)
    need(len(call) == 1, 'window', 'missing cursor field store')
    name, shard = call[0]
    body = source(f'operations/{shard}.cpp')
    start = body.find('void ' + name + '(')
    end = body.find('\n}', start)
    need(start >= 0 and end > start, 'window', 'cursor store kernel absent')
    kernel = body[start:end]
    order = ['window_store::validate(m,s,pc);', 's.store(', 's.retire();', 'm.window->field_stored=true;']
    need(all(kernel.count(op) == 1 for op in order) and
         [kernel.index(op) for op in order] == sorted(kernel.index(op) for op in order),
         'window', 'cursor receipt not tied to store retirement')


def path_slots(pe, functions, imports, denied, owner, base, text):
    slots = {}
    for pc, (service, home) in PATH_CALLS.items():
        key = PATH_ABI[service][:2]
        matches = [slot for slot, identity in imports.items() if identity == key]
        need(len(matches) == 1, 'path', f'{pc:#x} missing or duplicate {key}')
        slot, = matches
        need(pe.raw(pc - pe.base, 6) == b'\xff\x15' + struct.pack('<I', slot), 'path', f'{pc:#x} wrong direct import')
        # Independent call-site witnesses, not an evaluator of argument values.
        if service == 'canonicalize_path':
            lo, after = pc - 6, bytes.fromhex('85 c0')
            need(pe.raw(lo - pe.base, 6) == bytes.fromhex('50 8d 4c 24 70 51'), 'path', f'{pc:#x} wrong argument setup')
        else:
            lo, after = pc - 5, bytes.fromhex('8b f0 83 c4 04')
            push = pe.raw(lo - pe.base, 5)
            literal = int.from_bytes(push[1:], 'little')
            need(push[0] == 0x68 and pe.raw(literal - pe.base, 12) == b'BW_RES_PATH\0',
                 'path', f'{pc:#x} wrong environment key')
        hi = pc + 6 + len(after)
        need(home in functions and not functions[home][0] and
             all(owner(va) == home and va not in denied for va in range(lo, hi)),
             'path', f'{pc:#x} crosses owner or policy')
        need(pe.raw(pc + 6 - pe.base, len(after)) == after, 'path', f'{pc:#x} wrong call continuation')
        slots[slot] = service, '!'.join(key)
    # Track the two nearby non-service forms as refusals, not as service declarations.
    full_key = K32, 'GetFullPathNameA'
    full = [slot for slot, key in imports.items() if key == full_key]
    need(len(full) == 1, 'path', 'missing or duplicate alternate path import')
    env, = (slot for slot, (name, _) in slots.items() if name == 'resource_environment')
    refusals = {}
    for opcode, slot, form, ops, reason in ((b'\xff\x15', full[0], 'CALL', 4, 'import:' + '!'.join(full_key)),
                                            (b'\x8b\x1d', env, 'MOV', 1, 'import-value:' + slots[env][1])):
        for hit in re.finditer(re.escape(opcode + struct.pack('<I', slot)), text):
            refusals[base + hit.start()] = form, ops, reason
    return slots, refusals


def ldiv_sites(base, text, functions, imports, denied, owner):
    """Independently bind each two-word import site, not the IAT as a whole."""
    name = 'long_divide'
    key = LDIV_ABI[name][:2]
    matches = [slot for slot, identity in imports.items() if identity == key]
    need(matches == [0x8a45f0], 'ldiv', 'missing, moved or duplicate CRT ldiv slot')
    slot, = matches
    call = b'\xff\x15' + struct.pack('<I', slot)
    # Two pushes, immediate EAX/EDX reads, then caller cleanup. In the second
    # form the cleanup also covers four outstanding words of a prior call.
    windows = {
        bytes.fromhex('681df3010051') + call + bytes.fromhex('69d2a741000069c0140b000083c408'),
        bytes.fromhex('681df3010050') + call + bytes.fromhex('69c0140b000069d2a741000083c418'),
    }
    approved = {}
    seal = hashlib.sha256()
    for hit in re.finditer(re.escape(call), text):
        offset = hit.start()
        pc = base + offset
        need(offset >= 6 and text[offset-6:offset+21] in windows, 'ldiv', f'{pc:#x} invalid call window')
        home = owner(pc)
        need(home in functions and not functions[home][0] and
             all(owner(va) == home and va not in denied for va in range(pc-6, pc+21)),
             'ldiv', f'{pc:#x} crosses owner or policy')
        seal.update(struct.pack('<III', pc, home, pc+6))
        approved[pc] = name
    need(seal.hexdigest() == LDIV_BINDINGS, 'ldiv', 'unreviewed caller set')
    return {slot: (name, '!'.join(key))}, approved


def timer_sites(pe, imports, functions, denied, owner, base, text):
    # All occurrences of each *operand*, not just the currently granted calls.
    slots = {}
    for name, slot in (('period_begin', 0x8a48d8), ('period_end', 0x8a48dc), ('time_get', 0x8a48e0)):
        symbol = TIMER_ABI[name][:2]
        need([va for va, key in imports.items() if key == symbol] == [slot], 'timer', 'wrong or duplicate import')
        operand = struct.pack('<I', slot)
        pcs = {pc for pc, service in (TIMER_CALLS | TIMER_REFUSALS).items() if service == name}
        hits = {base + m.start() - 2 for m in re.finditer(re.escape(operand), text)}
        need(hits == pcs and all(pe.raw(pc - pe.base, 6) == b'\xff\x15' + operand for pc in pcs),
             'timer', f'{name} changed import use')
        slots[slot] = name, '!'.join(symbol)
    # Bind argument setup, neighboring import and first result use, including the two refusals.
    for home, first, limit, pin in (
        (0x4014b0, 0x4015e6, 0x401605, '49c3132fc0bd0106fc210cb925c883d1f5d31ef47d1a622e1d43a58989c1b937'),
        (0x4014b0, 0x4016c2, 0x4016e3, 'b647119fb3a9b464c55d1681127c4cc8f8027f52973b391f9433c7fadee27a30'),
        (0x420510, 0x420510, 0x420527, '7fd2809603fc06ec7888090abb127c44be8f0fd7529f53ee84952128338e65be'),
        (0x42b310, 0x42b3b3, 0x42b3f2, '6522e3946e7147ae0a486fb0f9132b1ee77b716819dcb05042130e08e590d087'),
        (0x42f170, 0x42f31e, 0x42f344, 'eee1b641e914ec2ac759b426f02083ff431dc833c1beaa1b82e3592009d679e5'),
    ):
        need(home in functions and not functions[home][0] and
             all(owner(va) == home and va not in denied for va in range(first, limit)) and
             hashlib.sha256(pe.raw(first - pe.base, limit - first)).hexdigest() == pin,
             'timer', f'{first:#x} wrong bytes, owner or policy')
    for pc, target, resume, home in TIMER_PARENTS:
        need(all(owner(v) == int(home, 16) and v not in denied for v in range(pc, resume + 1)) and
             pe.raw(pc - pe.base, 5) == b'\xe8' + struct.pack('<i', target - resume),
             'timer', f'{pc:#x} wrong direct caller')
    return slots


def npos_sites(pe, imports, denied):
    symbol = '?npos@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@2IB'
    need([a for a, name in imports.items() if name == ('MSVCP80.dll', symbol)] == [0x8a434c],
         'npos', 'wrong narrow sentinel slot')
    loads = {}
    for row in selected_manifest('string-sentinels', NPOS_PIN):
        pc, owner, following, slot, reg = (int(row[k], 16) for k in ('pc', 'owner', 'resume', 'slot', 'reg'))
        need(following == pc+5 and slot == 0x8a434c and reg == 0 and
             pe.raw(pc-pe.base, 7) == bytes.fromhex('a14c438a008b08') and
             all(a not in denied for a in range(pc, following+2)), 'npos', f'{pc:#x} changed load pair')
        loads[pc] = owner
    return loads


def derive(pe, sites, functions, denied, imports, grants, ordinals, cells):
    """Expected services and call edges from client bytes plus instruction boundaries."""
    names = {a[:2]: s for s, a in ABI.items()}
    slots = {va: (names[key], '!'.join(key)) for va, key in imports.items() if key in names}
    need(len(slots) == len(names) == len({s for s, _ in slots.values()}), 'import', 'service import absent or duplicated')
    special = helpers(pe, functions)
    start, text = pe.text()
    base = pe.base + start
    stubs = {}
    for va, (thunk, spans) in functions.items():
        code = text[va - base:va - base + 6]
        slot = int.from_bytes(code[2:], 'little')
        if code[:2] == b'\xff\x25' and slots.get(slot, ('',))[0] in STUBBED:
            need(thunk and spans == [(va, va + 5)], 'import', f'{va:#x} is not a plain import stub')
            stubs[va] = slots[slot]
    need(Counter(s for s, _ in stubs.values()) == Counter(STUBBED), 'import', 'missing or ambiguous import stub')
    spans = sorted((a, b, entry) for entry, (_, ranges) in functions.items() for a, b in ranges)
    starts = [a for a, _, _ in spans]

    def home_at(pc):
        a, b, home = spans[bisect_right(starts, pc) - 1]
        return home if a <= pc <= b else 0

    near = {base + m.start(): (base + m.start() + 5 + int.from_bytes(m[1], 'little', signed=True)) & 0xffffffff
            for m in re.finditer(rb'(?=\xe8(.{4}))', text, re.S)}
    boot = startup(pe, imports, functions, near, home_at)
    approved = approved_stubs(pe, grants, near, stubs, home_at)
    if 'control_precision' in ordinals:
        pc, target = precision(pe, imports, functions, near, home_at)
        approved[pc] = 'control_precision'
        stubs[target] = ('control_precision', CRT + '!_controlfp_s')
    need(denied.get(boot.blocked) == 'offline:crt.constructor_dispatch', 'startup-policy', 'C++ dispatch policy absent')
    startup_sites = {boot.init: ('CALL', 'initializer', 5, 3, hex(boot.helper)),
                     boot.blocked: ('CALL', 'stop', 5, 3, hex(boot.cpp_helper)),
                     boot.data: ('MOV', 'data', 5, 1, ''), boot.data+5: ('MOV', 'native', 2, 2, '')}
    observations = {p: (owner, form, width, ops) for pc, owner in cells.items()
                    for p, form, width, ops in ((pc, 'data', 5, 1), (pc+5, 'native', 2, 2))}
    stops = {}
    slots = {va: s for va, s in slots.items() if s[0] not in STUBBED}
    library_stubs, jumps = {}, {}
    if 'module_file_name' in ordinals:
        extra, library_stubs, jumps = library_paths(pe, text, functions, imports, near, denied, home_at)
        slots.update(extra)
        if 'release_new' in ordinals:
            approved.update(storage_sites(pe, functions, imports, denied, near, home_at, library_stubs, jumps))
        stubs.update(library_stubs)
        approved.update(LIBRARY_CALLS)
    if 'c_allocate' in ordinals:
        approved.update(c_storage_sites(pe, home_at, denied, imports, slots))
    if 'mutex_create' in ordinals:
        approved.update(mutex_sites(pe, home_at, denied, imports, slots))
    if 'semaphore_create' in ordinals:
        approved.update(sync_sites(pe, home_at, denied, imports, slots))
    for profile, pin, thunks, abi in (('matrix-data', MATRIX_PIN, MATRIX_THUNKS, MATRIX_ABI),
                                      ('matrix-product', PRODUCT_PIN, PRODUCT_THUNKS, PRODUCT_ABI)):
        if abi.keys() & ordinals.keys():
            approved.update(matrix_sites(pe, functions, home_at, denied, imports, near, stubs, jumps,
                                         profile, pin, thunks, abi))
    if 'floor_value' in ordinals:
        for slot, name in (FLOAT_SLOTS | {0x8a45f8: 'floor_value'}).items():
            need([a for a, symbol in imports.items() if symbol == FLOAT_ABI[name][:2]] == [slot],
                 'scalar', 'missing or ambiguous numeric import')
            if name != 'floor_value':
                slots[slot] = name, '!'.join(imports[slot])
        need(functions.get(0x69521e) == (True, [(0x69521e, 0x695223)]) and
             pe.raw(0x69521e-pe.base, 6) == bytes.fromhex('ff25f8458a00'), 'scalar', 'wrong floor thunk')
        stubs[0x69521e] = 'floor_value', CRT + '!floor'
        jumps[0x69521e] = (6, '', 'indirect-or-local-branch')
        for pc, (caller, name) in FLOAT_CALLS.items():
            need(home_at(pc) == caller and pc not in approved and pc not in denied, 'scalar', 'wrong numeric caller')
            approved[pc] = name
    if 'period_begin' in ordinals:
        slots.update(timer_sites(pe, imports, functions, denied, home_at, base, text))
        approved.update(TIMER_CALLS)
    if 'move_secure' in ordinals:
        slot = 0x8a465c
        operand = struct.pack('<I', slot)
        need(imports.get(slot) == MOVE_ABI['move_secure'][:2] and text.count(operand) == 128 and
             text.count(b'\xff\x15' + operand) == 118 and home_at(0x7b2822) == 0x7b2800 and
             functions[0x7b2800] == (False, [(0x7b2800, 0x7b2830)]) and
             hashlib.sha256(pe.raw(0x7b2800 - pe.base, 49)).hexdigest() ==
             'b6e6803f3b374b7cf9feb6634b7b54a59a964b8fd42389387ca68edfac73bfd6',
             'move', 'changed forward helper or slot census')
        slots[slot] = 'move_secure', '!'.join(imports[slot])
        approved[0x7b2822] = 'move_secure'
    if 'load_cursor' in ordinals:
        slots.update(window_sites(pe, imports, functions, denied, home_at, near))
        approved.update(WINDOW_CALLS)
    path_imports, refusals, path_stops = {}, {}, {}
    if 'canonicalize_path' in ordinals:
        path_imports, refusals = path_slots(pe, functions, imports, denied, home_at, base, text)
        slots.update(path_imports)
        approved.update((va, name) for va, (name, _) in PATH_CALLS.items())
    if 'current_thread' in ordinals:
        approved.update(thread_sites(pe, home_at, denied, imports, near, slots, refusals))
    if 'long_divide' in ordinals:
        extra, reviewed = ldiv_sites(base, text, functions, imports, denied, home_at)
        slots.update(extra)
        approved.update(reviewed)
    services, edges, frames, pending = {}, [], {}, None
    lines = iter(sites)
    need(next(lines).rstrip('\n') == SITES, 'sites', 'unexpected header')
    last, end = [None, None], base
    direct, framed = set(), set()
    release_gaps = set()
    floor_gap = False
    capacity_entries = set()

    def within(va, home):
        return home and any(a <= va <= b for a, b in functions[int(home, 16)][1])

    def settle(following, owner):
        va, size, kind, reason, home, service = pending
        caller = home_at(va)
        need(home == (hex(caller) if caller else '') and home_at(va+size-1) == caller,
             'service-scope', f'{va:#x} ownership differs')
        eligible = caller and caller == home_at(va+size) and not functions[caller][0]
        restricted = size == 5 or service[0] in RESTRICTED
        if service[0] in TIMER_ABI:
            need(size == 6 and eligible and home == owner and following == va + size,
                 'timer', f'{va:#x} missing direct same-owner continuation')
        if va in denied or not eligible or (restricted and approved.get(va) != service[0]):
            need(kind == 'stop' and reason, 'service-scope', f'{va:#x} must stop')
            if service[0] in RESTRICTED:
                why = 'call-thunk' if size == 5 else 'import:' + service[1]
                need(reason == denied.get(va, why), 'service-scope', f'{va:#x} wrong refusal')
            stops[va] = (caller, size, reason, 'CALL', size - 2)
        else:
            need(kind == 'service' and not reason, 'service-missing', f'{va:#x} should be {service[0]}')
            need(home == owner and following == va + size, 'service-scope', f'{va:#x} is missing its same-owner resume')
            services[va] = *service, caller, size

    for line in lines:
        address, size, ops, owner, form, kind, target, reason = line.rstrip('\n').split('\t')
        va, size = int(address, 16), int(size)
        need(end <= va, 'sites', f'{address} overlaps or repeats')
        if end < va and (end, va) in RELEASE_GAPS:
            release_gaps.add((end, va))
        if (end, va) == FLOOR_GAP:
            floor_gap = True
        end = va + size
        if pending:
            settle(va, owner)
            pending = None
        code = text[va - base:end - base]
        if va in refusals:
            expect_form, expect_ops, why = refusals.pop(va)
            home = home_at(va)
            need((size, form, ops, kind, target, reason) == (6, expect_form, str(expect_ops), 'stop', '', denied.get(va, why))
                 and owner == (hex(home) if home else '') and home_at(va+5) == home, 'path-stop', f'{address} wrong refusal')
            stops[va] = home, size, reason, form, expect_ops
            path_stops[hex(va)] = reason
        elif va in observations:
            root, identity, width, count = observations.pop(va)
            need((owner, form, kind, size, int(ops), target, reason) == (hex(root), 'MOV', identity, width, count, '', '')
                 and home_at(va) == home_at(end-1) == root, 'npos', f'{address} changed load or separate dereference')
        elif va in startup_sites:
            need((form, kind, size, int(ops), target) == startup_sites.pop(va) and owner == hex(boot.owner)
                 and reason == denied.get(va, '') and (va == boot.blocked or va not in denied),
                 'startup-site', f'bad startup classification at {va:#x}')
            if va == boot.blocked:
                stops[va] = (boot.owner, size, reason, 'CALL', 3)
        elif va in jumps:
            need((size, target, reason) == jumps.pop(va) and (owner, form, kind, ops) == (hex(va), 'JMP', 'stop', '1'),
                 'library', f'{address} allocation stub is not a stop')
            stops[va] = (va, size, reason, 'JMP', 1)
        else:
            need(kind not in ('initializer', 'data'), 'startup-site', f'unexpected {kind} at {va:#x}')
        service = None
        if form == 'CALL' and code[:2] == b'\xff\x15' and size == 6:
            service = slots.get(int.from_bytes(code[2:], 'little'))
        elif form == 'CALL' and code[:1] == b'\xe8' and size == 5:
            service = stubs.get((end + int.from_bytes(code[1:], 'little', signed=True)) & 0xffffffff)
        if service:
            need(int(ops) == size - 2 and target == (hex(near[va]) if size == 5 else ''), 'sites', f'{address} shape or target')
            direct.add(va)
            pending = va, size, kind, reason, owner, service
        need(kind != 'service' or pending, 'service-forged', f'{address} is not a direct service import call')
        goal = int(target, 16) if target else None
        if goal is not None and (0x7b2480 < goal < 0x7b24db or 0x622116 <= goal < 0x622124):
            capacity_entries.add((va, owner, form, kind, goal))
        if kind in ('call', 'initializer'):
            need(form == 'CALL' and size == 5 and code[:1] == b'\xe8' and owner and
                 (end + int.from_bytes(code[1:], 'little', signed=True)) & 0xffffffff == goal,
                 'edge-target', f'{address} does not call {target}')
            need(within(va, owner), 'edge-target', f'{address} is outside {owner}')
            edges.append((va, goal, end, owner))
        if goal in special:
            need(kind == 'call', 'edge-missing', f'{address} reaches a frame helper as {kind}')
            framed.add(va)
            action = special[goal][0]
            size_word = None
            if action == 'open':
                need(None not in last and [r[2] for r in last] == ['PUSH', 'PUSH'] and last[0][3] == last[1][3] == owner
                     and last[0][1] == last[1][0] and last[1][1] == va and code_at(text, base, last[1])[:1] == b'\x68',
                     'edge-type', f'{address} has no constant frame operands')
                raw = code_at(text, base, last[0])
                need(raw[:1] == b'\x6a' and len(raw) == 2 or raw[:1] == b'\x68' and len(raw) == 5,
                     'edge-type', f'{address} frame size is not constant')
                size_word = int.from_bytes(raw[1:], 'little', signed=True)
            pair = frames.setdefault(owner, {})
            need(action not in pair, 'edge-type', f'{owner} has two {action} calls')
            pair[action] = va, size_word
        last = [last[1], (va, end, form, owner)]
    if pending:
        settle(None, '')
    # The site list is itself a claim. A raw encoding it omits may only lie outside every function body,
    # where dispatch has no block; those are reported, not accepted as services.
    if 'period_begin' in ordinals:
        need(all(edge in edges and edge[0] not in framed for edge in TIMER_PARENTS),
             'timer', 'missing ordinary parent edge')
        need(TIMER_REFUSALS.keys() <= stops.keys() and TIMER_REFUSALS.keys() <= direct,
             'timer', 'missing direct tick refusal')
    raw, moves = set(), set()
    c_storage, creates, semaphores = set(), set(), set()
    for slot in slots:
        calls = (base + m.start() for m in re.finditer(re.escape(b'\xff\x15' + struct.pack('<I', slot)), text))
        for va in calls:
            need(slot not in path_imports or va in direct, 'service-missing', f'{va:#x} missing path call or refusal')
            if slots[slot][0] == 'move_secure':
                moves.add(va)
            if slot in C_STORAGE_SLOTS:
                c_storage.add(va)
            if slot == 0x8a40fc:
                creates.add(va)
            elif slot == 0x8a40b0:
                semaphores.add(va)
            raw.add(va)
    if 'current_thread' in ordinals:
        need(0x6269e1 in stops and (0x626b33, 0x626a30, 0x626b38, '0x626b20') in edges and
             (0x626b74, 0x626a30, 0x626b79, '0x626b50') in edges, 'thread', 'thread cut or shadow parents differ')
    need(not startup_sites, 'startup-site', f'missing startup sites {list(startup_sites)}')
    need(not observations, 'npos', 'missing pointer load or consumer')
    need(not jumps, 'library', 'missing allocation stub stops')
    need(approved == {va: row[0] for va, row in services.items() if row[3] == 5 or row[0] in RESTRICTED},
         'grant', 'site-restricted services differ')
    # The pinned image also contains an unlisted ownerless FullPath byte pattern. It is not a site.
    need(all(not home_at(va) for va in refusals), 'path-stop', 'missing owned path refusal')
    raw |= {va for va, target in near.items() if target in stubs}
    unlisted = sorted(raw - direct)
    excluded = set()
    if 'matrix_product' in ordinals:
        listed = Counter(t for pc, t in near.items() if t in PRODUCT_THUNKS and pc in direct)
        missing = {pc: near[pc] for pc in unlisted if near.get(pc) in PRODUCT_THUNKS}
        need(listed == {0x696cac: 210, 0x696cd6: 83} and missing == {0x81f6f7: 0x696cac, 0x65bbee: 0x696cd6},
             'matrix', 'wrong product thunk census')
    if 'matrix_translation' in ordinals:
        listed = Counter(t for pc, t in near.items() if t in MATRIX_THUNKS and pc in direct)
        missing = {pc: near[pc] for pc in unlisted if near.get(pc) in MATRIX_THUNKS}
        need(listed == {0x696cfa: 21, 0x696d18: 14, 0x696d0c: 8} and
             missing == {0x6600de: 0x696d18, 0x6601be: 0x696cfa}, 'matrix', 'wrong original thunk census')
    if 'mutex_create' in ordinals:
        detached = {pc-6 for pc in creates if pc in services}
        if 'semaphore_create' in ordinals:
            detached.update(pc-11 for pc in semaphores if pc in services)
            need(len(semaphores) == 8 and semaphores <= direct and semaphores & services.keys() == {0x89725b, 0x89728b}
                 and {0x89a356, 0x89a396} <= services.keys(), 'sync', 'wrong semaphore or deferred mutex set')
        else:
            need({0x89a356, 0x89a396} <= stops.keys(), 'mutex', 'missing deferred refusals')
        need(len(creates) == 37 and creates <= direct and not any(target in detached for _, target, _, _ in edges),
             'mutex', 'changed root entry or call')
    if 'c_allocate' in ordinals:
        need(len(c_storage & direct) == 182 and c_storage - direct == C_STORAGE_GAPS,
             'storage', 'wrong listed or unlisted C allocation callers')
    if 'floor_value' in ordinals:
        a, b = FLOOR_GAP
        hits = {pc for pc, target in near.items() if target == 0x69521e}
        need(floor_gap and hashlib.sha256(pe.raw(a-pe.base, b-a)).hexdigest() ==
             'ab43d474a1c4473f0e63377d48d7fa177c73b09ab6197bf4aec3b7ca7e354743' and
             not any(home_at(v) for v in range(a, b)) and len(hits) == 106 and
             hits - direct == {0x5824f3, 0x582511}, 'scalar', 'floor gap or listed call drift')
        need({0x898cb1, 0x898cba, 0x4312f0, 0x4d278b, 0x6c7a2f} <= stops.keys(),
             'scalar', 'held numeric call missing')
    if 'move_secure' in ordinals:
        need(all(edge in edges and edge[0] not in framed for edge in MOVE_CALLERS), 'move', 'unbound parent chain')
        need(moves - direct == {0x45cf47, 0x7c11c7} and len(moves & direct) == 116 and
             moves & services.keys() == {0x7b2822} and 0x50aac3 in stops and 0x7b288a in stops,
             'move', 'wrong listed transfer, unexpected grant or missing refusal')
    if 'release_new' in ordinals:
        need(capacity_entries == {(0x622102, '0x622070', 'JNC', 'branch', 0x622116),
                                  (0x7b2489, '0x7b2480', 'JA', 'branch', 0x7b24a1),
                                  (0x7b24ab, '0x7b2480', 'JNC', 'branch', 0x7b248d)},
             'capacity', 'unreviewed transfer into size setup')
        # The ordinary parent edge must also survive source and linked-table verification.
        need((0x622119, 0x7b2480, 0x62211e, '0x622070') in edges and 0x622119 not in framed,
             'capacity', 'missing ordinary parent call')
        need(release_gaps == RELEASE_GAPS.keys(), 'storage-gap', 'changed instruction boundaries')
        for (lo, hi), (pin, addresses) in RELEASE_GAPS.items():
            need(hashlib.sha256(pe.raw(lo - pe.base, hi-lo)).hexdigest() == pin and
                 all(not home_at(v) for v in range(lo, hi)), 'storage-gap', 'changed or claimed bytes')
            for pc in addresses:
                need(lo <= pc <= hi-5 and near.get(pc) == 0x694fc6 and pc in unlisted,
                     'storage-gap', 'missing or promoted delete pattern')
                excluded.add(pc)
    for va in unlisted:
        need(not home_at(va) and (near.get(va) not in library_stubs or va in excluded),
             'service-missing', f'{va:#x} calls a service import but is not a listed site')
    raw = {va for va, target in near.items() if target in special}
    need(raw == framed, 'edge-missing', f'unlisted helper calls {[hex(v) for v in sorted(raw ^ framed)][:4]}')
    typed = {}
    for owner, pair in frames.items():
        need(pair.keys() == {'open', 'close'}, 'edge-missing', f'{owner} frame pair is incomplete')
        (a, locals_), (b, _) = pair['open'], pair['close']
        need(locals_ >= 8 and locals_ % 4 == 0, 'edge-type', f'{owner} frame size')
        returns = {name: ret for name, ret in special.values()}
        typed[a] = 'open', locals_, returns['open'], b
        typed[b] = 'close', locals_, returns['close'], a
    unhandled = {hex(va): stops[va][2] for va in sorted(direct - services.keys())}
    unhandled.update((hex(va), 'undecoded bytes') for va in unlisted)
    unhandled.update(path_stops)
    unhandled.update((hex(va), 'undecoded bytes') for va in refusals)
    return services, edges, typed, unhandled, boot, stops


def code_at(text, base, row):
    return text[row[0] - base:row[1] - base]


def program_tables(text, edges, typed, entry):
    need(text.endswith('}};\n' + f'static constinit const Program client{{{entry:#x},blocks,edges}};\n'
                       'const Program& program() { return client; }\n}\n'), 'program', 'inactive dispatch or edge table')
    declared = re.findall(r'^static constinit const std::array<CallEdge,(\d+)> edges\{\{$', text, re.M)
    need(len(declared) == 1, 'program', 'no unique edge table')
    head, tail = text.split(f'std::array<CallEdge,{declared[0]}> edges{{{{\n')
    rows = tail.split('}};\n')[0].splitlines()
    have = {}
    for row in rows:
        m = EDGE.fullmatch(row)
        need(m, 'program', f'malformed edge {row[:80]}')
        site = int(m[1], 16)
        need(site not in have, 'edge-forged', f'{m[1]} listed twice')
        have[site] = (int(m[2], 16), int(m[3], 16), (m[4], int(m[5]), int(m[6], 16), int(m[7], 16)) if m[4] else None)
    want = {site: (target, resume, typed.get(site)) for site, target, resume, _ in edges}
    if have != want:
        site = min(s for s in have.keys() | want.keys() if have.get(s) != want.get(s))
        code = ('edge-missing' if site not in have else 'edge-forged' if site not in want or have[site][:2] != want[site][:2]
                else 'edge-missing' if have[site][2] is None else 'edge-type')
        raise Reject(code, f'{site:#x} have {have.get(site)} want {want.get(site)}')
    need(int(declared[0]) == len(rows) and list(have) == sorted(have), 'program', 'edge count or order')
    section = head.split('static constinit const Block blocks[] = {\n')
    need(len(section) == 2, 'program', 'no unique block table')
    blocks = []
    for row in section[1].split('};\n')[0].splitlines():
        m = BLOCK.fullmatch(row)
        need(m, 'program', f'malformed block {row[:80]}')
        blocks.append((int(m[1], 16), int(m[2], 16), int(m[3], 16), m[4]))
    need(blocks and blocks[-1][0] < blocks[-1][1] and all(a[0] < a[1] <= b[0] for a, b in zip(blocks, blocks[1:])),
         'program', 'unsorted or overlapping blocks')
    return blocks, have


def bind_statements(files, source, services, edges, blocks, boot, stops, cells=()):
    """Every expected effect is one live statement in the block that dispatch selects for its PC."""
    starts = [b[0] for b in blocks]
    found, calls, where = {}, {}, {}
    pending = defaultdict(list)
    for va in stops:
        pending[f'bands/{va & ~0xffff:08x}.cpp'].append(va)

    def bind(va, index, home):
        at = text.rfind('\nTransfer ', 0, index) + 1
        function = FUNCTION.match(text, at)
        need(function and text.find('\n}\n', at, index) < 0, 'statement', f'{va:#x} is outside a block')
        lo, hi, owner, symbol = blocks[bisect_right(starts, va) - 1]
        need(lo <= va < hi and owner == home and symbol == function[1] and int(rel[6:14], 16) == va & ~0xffff,
             'statement', f'{va:#x} is not in its dispatched block')
        need(va not in where, 'statement', f'duplicate {va:#x}')
        where[va] = rel, symbol

    def resume(m, va, size, owner):
        need(int(m['next'] or m['resume'], 16) == va + size and (not m['owner'] or int(m['owner'], 16) == owner),
             'statement', f'{va:#x} does not continue at its resume address')

    for rel in files:
        text = source(rel)
        need('/*' not in text and '\\\n' not in text and '??/' not in text and not RAW_STRING.search(text)
             and all(re.fullmatch(r'#include "[\w.]+"', d.strip()) for d in re.findall(r'^\s*(?:#|%:).*$', text, re.M)),
             'statement', f'{rel} can hide or replace statements')
        matches = list(STATEMENT.finditer(text)) if rel.startswith('bands/') else []
        need(text.count('local_call') == len(matches), 'statement', f'{rel} has a local_call outside a service site')
        for m in matches:
            va, name = int(m[1], 16), m['name']
            need(va in services and va not in found, 'service-forged', f'{rel} {m[1]} is not an expected service')
            need(name == services[va][0], 'service-identity', f'{m[1]} calls {name}, import is {services[va][1]}')
            owner, size = services[va][2:]
            need(int(m['size']) == size and int(m['ops']) == size - 2, 'statement', f'{va:#x} wrong service shape')
            bind(va, m.start(), owner)
            resume(m, va, size, owner)
            found[va] = name
        if 'load_npos_cell' in text:
            uses = list(NPOS.finditer(text))
            need(rel.startswith('bands/') and len(uses) == text.count('load_npos_cell'), 'npos', 'unmarked cell use')
            for m in uses:
                va = int(m[1], 16)
                need(va in cells, 'npos', f'{va:#x} unauthorized npos address')
                bind(va, m.start(), cells[va])
                resume(m, va, 5, cells[va])
        for marker, pattern in (('load_command_cell', DATA), ('initialize_c', INIT)):
            if marker not in text:
                continue
            uses = list(pattern.finditer(text))
            need(rel.startswith('bands/') and len(uses) == text.count(marker) == 1, 'startup-statement', f'{rel}: {marker}')
            m = uses[0]
            va = int(m[1], 16)
            if pattern is DATA:
                need(va == boot.data, 'startup-statement', 'command data at wrong PC')
                resume(m, va, 5, boot.owner)
            else:
                need(tuple(int(x, 16) for x in m.groups()) == (boot.init, boot.owner, boot.helper, boot.init+5),
                     'startup-statement', 'wrong C initializer arguments')
                calls[m[1]] = boot.helper, boot.init+5, m[2]
            bind(va, m.start(), boot.owner)
        for va in pending.pop(rel, ()):
            home, size, reason, form, ops = stops[va]
            step = (f'\ncase {va:#x}:\n// guest {va:#x} size={size} ops={ops} kind=stop\n'
                    f'return stop({va:#x},"{form}",{json.dumps(reason)}); // ')
            at = text.find(step)
            need(at >= 0, 'startup-stop', f'{va:#x} missing stop')
            bind(va, at, home)
        if rel.startswith('bands/'):
            statements = CALL.findall(text)
            need(text.count('\nreturn call(') == len(statements), 'statement', f'{rel} has an unlisted guest call')
            for site, owner, target, continuation in statements:
                need(site not in calls, 'edge-forged', f'{site} called twice')
                calls[site] = int(target, 16), int(continuation, 16), owner
    lost = services.keys() - found.keys()
    need(not lost, 'service-missing', f'no active statement at {[hex(v) for v in sorted(lost)][:4]}')
    need(not pending, 'startup-stop', f'no stop sources for {sorted(pending)}')
    need(boot.data in where and boot.init in where, 'startup-statement', 'missing command load or initializer')
    need(all(pc in where for pc in cells), 'npos', 'missing reviewed npos load')
    want = {hex(site): (target, resume, owner) for site, target, resume, owner in edges}
    need(calls == want, 'edge-missing', 'active guest calls differ from the edge table')
    return where


def linked_values(image, linkmap, services, ordinals, where, edges, blocks, boot, entry, cells):
    """Decode call immediates, edge records and block pointers from the linked file."""
    pe = PE(image)

    def symbol(name):
        rows = set(re.findall(rf'^([0-9a-f]{{8}}) [0-9a-f]{{8}} +\d+ +whole::{name}$', linkmap, re.M))
        need(len(rows) == 1, 'link', f'no unique whole::{name}')
        return int(rows.pop(), 16)

    callee = symbol(r'local_call\(whole::Client&, unsigned int, whole::Service\)')
    data_call = symbol(r'load_command_cell\(whole::Client&, unsigned int\)')
    init_call = symbol(r'initialize_c\(whole::Client&, unsigned int, unsigned int, unsigned int, unsigned int\)')
    boundaries = {callee, data_call, init_call}
    npos_call = None
    if cells:
        npos_call = symbol(r'load_npos_cell\(whole::Client&, unsigned int\)')
        boundaries.add(npos_call)
        table = b''.join(struct.pack('<III', pc, 0x8a434c, 0) for pc in cells)
        need(pe.raw(symbol('npos_guest::rules'), len(table)) == table, 'npos', 'linked pointer rules differ')
    need(len(boundaries) == 3 + bool(cells), 'link', 'runtime symbol alias')
    functions = {int(rva, 16): name for rva, name in
                 re.findall(r'^([0-9a-f]{8}) [0-9a-f]{8} +\d+ +whole::((?:fn|part|orphan)_[0-9a-f]{8})\(', linkmap, re.M)}
    addresses = sorted(functions)
    start, text = pe.text()
    seen, startup_calls, npos_calls = {}, set(), set()
    need(all(start <= x < start+len(text) for x in boundaries), 'link', 'callee outside .text')
    for m in re.finditer(rb'(?=\xe8(.{4}))', text, re.S):
        at = m.start()
        destination = start + at + 5 + int.from_bytes(m[1], 'little', signed=True)
        if destination not in boundaries:
            continue
        index = bisect_right(addresses, start + at) - 1
        if destination == npos_call:
            pc = int.from_bytes(text[at-4:at], 'little')
            need(at >= 5 and text[at-5] == 0xba and pc in cells and pc not in npos_calls and index >= 0
                 and functions[addresses[index]] == where[pc][1], 'npos', f'{pc:#x} wrong linked caller')
            npos_calls.add(pc)
            continue
        if destination != callee:
            if destination == data_call:
                pc = boot.data
                setup = b'\xba' + struct.pack('<I', pc)
            else:
                pc = boot.init
                setup = struct.pack('<BI2sI2sI4sI', 0xba, boot.owner, b'\x41\xb8', pc, b'\x41\xb9', boot.helper,
                                    b'\xc7\x44\x24\x20', pc+5)
            need(pc not in startup_calls and text[at-len(setup):at] == setup and index >= 0 and
                 functions[addresses[index]] == where[pc][1], 'linked-startup', f'{pc:#x} wrong arguments, block or count')
            startup_calls.add(pc)
            continue
        # Clang -O0, Win64: MOV EDX,pc; MOV R8D,service (or XOR R8D,R8D); CALL local_call.
        if text[at - 6:at - 4] == b'\x41\xb8' and text[at - 11:at - 10] == b'\xba':
            pc, service = int.from_bytes(text[at - 10:at - 6], 'little'), int.from_bytes(text[at - 4:at], 'little')
        elif text[at - 3:at] == b'\x45\x31\xc0' and text[at - 8:at - 7] == b'\xba':
            pc, service = int.from_bytes(text[at - 7:at - 3], 'little'), 0
        else:
            raise Reject('linked-service', f'undecoded local_call at RVA {start + at:#x}')
        need(pc in services and pc not in seen, 'linked-service', f'unexpected service call for {pc:#x}')
        need(service == ordinals[services[pc][0]], 'linked-service', f'{pc:#x} passes service {service}')
        need(index >= 0 and functions[addresses[index]] == where[pc][1], 'linked-service', f'{pc:#x} is in another block')
        seen[pc] = service
    need(seen.keys() == services.keys(), 'linked-service', 'a service call is absent from the linked file')
    need(startup_calls == {boot.data, boot.init}, 'linked-startup', 'missing command load or initializer')
    need(npos_calls == cells.keys(), 'npos', 'missing linked pointer load')
    program, client = symbol(r'program\(\)'), symbol('client')
    edges_rva, blocks_rva = symbol('edges'), symbol('blocks')
    need(pe.raw(program, 8) == b'\x48\x8d\x05' + struct.pack('<i', client - program - 7) + b'\xc3' and
         struct.unpack('<I4xQQQQ', pe.raw(client, 40)) ==
         (entry, pe.base + blocks_rva, len(blocks), pe.base + edges_rva, len(edges)),
         'linked-program', 'program() or active client spans differ')
    if 'matrix_product' in ordinals:
        table = pe.raw(symbol('product_detail::rules'), 3 * 20)
        need(hashlib.sha256(table).hexdigest() == '8eb6aaafc5fd18a262d01fc76f60dce0ddd25eb1c5548933606228ff057c7977',
             'linked-matrix', 'wrong live product placements')
    if 'matrix_translation' in ordinals:
        table = pe.raw(symbol('matrix_detail::rules'), 8 * 16)
        need(hashlib.sha256(table).hexdigest() == '27c3ec6624354824c1b69e921db18233d4a79f061921e21eb364d51561563659',
             'linked-matrix', 'matrix rule order, service or frame displacement differs')
    if 'mutex_create' in ordinals:
        issuers = {'mutex_create': list(selected_manifest('mutex-issuance', MUTEX_PIN))}
        if 'semaphore_create' in ordinals:
            issuers['semaphore_create'] = []
            for row in selected_manifest('sync-roots', SYNC_PIN):
                issuers[row['service']].append(row)
        for family, records in issuers.items():
            permit = b''.join(struct.pack('<III', int(r['pc'], 16), int(r['save'], 16), int(r['cell'], 16))
                              for r in records)
            need(pe.raw(symbol(family.removesuffix('_create') + '_guest::rules'), len(permit)) == permit,
                 'linked-sync', f'{family} permit differs')
    if 'c_allocate' in ordinals:
        permit = b''.join(struct.pack('<III', int(r['pc'], 16), int(r['size'], 16), int(r['alignment'] or '0', 16))
                          for r in selected_manifest('aligned-storage', C_STORAGE_PIN))
        need(pe.raw(symbol('crt_reserve_detail::rules'), len(permit)) == permit,
             'linked-storage', 'wrong active C allocator table')
    data = pe.raw(edges_rva, EDGE_RECORD.size * len(edges))
    for (site, (target, resume, frame)), record in zip(edges.items(), EDGE_RECORD.iter_unpack(data)):
        action, locals_, back, partner = frame or (None, 0, 0, 0)
        need(record == (site, target, resume, ACTIONS[action], locals_, back, partner), 'linked-edge', f'{site:#x} {record}')
    data = pe.raw(blocks_rva, BLOCK_RECORD.size * len(blocks))
    for (lo, hi, owner, name), record in zip(blocks, BLOCK_RECORD.iter_unpack(data)):
        need(record[:3] == (lo, hi, owner) and functions.get(record[3] - pe.base) == name, 'linked-block', f'{lo:#x}')
    return dict(service_calls=len(seen), startup_calls=sorted(map(hex, startup_calls)), edges=len(edges),
                npos_loads=list(map(hex, sorted(npos_calls))),
                typed_edges=sum(e[2] is not None for e in edges.values()),
                blocks=len(blocks), sha256=hashlib.sha256(image).hexdigest())


def check(e, *, require_paths=False):
    need(hashlib.sha256(e.client).hexdigest() == e.client_sha256, 'image', 'client differs from its pin')
    pe, functions = PE(e.client), bodies(e.functions)
    need(e.ninja and e.linked and e.linkmap, 'link', 'complete Ninja graph, linked image and map are mandatory')
    ordinals = declarations(e.service_hpp, e.service_cpp)
    need(not require_paths or PATH_ABI.keys() <= ordinals.keys(), 'declaration', 'both path services are required')
    imports = pe.imports()
    declared_slots(e.manifest, imports)
    files = active_sources(e.sources, e.cmake)
    need(set(e.headers) == HEADERS, 'cmake', f'unexpected or missing generated headers {set(e.headers) ^ HEADERS}')
    cells = npos_sites(pe, imports, e.denied) if e.npos else {}
    services, edges, typed, unhandled, boot, stops = derive(pe, e.sites, functions, e.denied, imports, e.grants, ordinals, cells)
    rows = ['va\tservice\timport'] + [f'{va:#x}\t{s}\t{name}' for va, (s, name, *_) in services.items()]
    listed = e.effects.splitlines()
    if listed != rows:
        extra = sorted(set(listed) ^ set(rows))
        raise Reject('service-ledger', f'services.tsv differs: {extra[:2]}')
    need('program.cpp' in files, 'cmake', 'edge table is not compiled')
    blocks, table = program_tables(e.source('program.cpp'), edges, typed, pe.entry)
    if 'release_new' in ordinals:
        starts = [b[0] for b in blocks]
        for lo, hi in RELEASE_GAPS:
            i = bisect_right(starts, lo)
            need((not i or blocks[i-1][1] <= lo) and (i == len(blocks) or starts[i] >= hi),
                 'storage-gap', 'dispatch block enters unlisted delete region')
    if 'load_cursor' in ordinals:
        need(not any(target == 0x4012b0 for _, target, _, _ in edges), 'window', 'procedure is not a call grant')
        cursor_transport(e.source)
    where = bind_statements(files, e.source, services, edges, blocks, boot, stops, cells)
    roots = ninja_sources(e.ninja, files)
    need(roots == e.roots, 'ninja', f'configured source directories differ: {roots}')
    linked = linked_values(e.linked, e.linkmap, services, ordinals, where, table, blocks, boot, pe.entry, cells)
    if 'release_new' in ordinals:
        linked['literal_and_release_rules'] = linked_storage(e.linked, ordinals)
    return dict(ok=True, services=len(services), by_service=dict(sorted(Counter(s for s, *_ in services.values()).items())),
                not_services=unhandled, active_sources=len(files), service_sources=len({where[pc][0] for pc in services}),
                data=hex(boot.data), initializer=hex(boot.init), helper=hex(boot.helper), cpp_stopped=hex(boot.blocked),
                callbacks=list(map(hex, boot.callbacks)), edges=len(table), typed_edges=len(typed), build_roots=roots, linked=linked)


def main():
    cli = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    cli.add_argument('--client', type=Path, required=True, help='pinned client image, read as data')
    cli.add_argument('--generated', type=Path, required=True)
    cli.add_argument('--lift', type=Path, required=True, help='directory holding CMakeLists.txt and whole/')
    cli.add_argument('--policy', type=Path, required=True, help='checkpoints.tsv; its gated sites may never become services')
    cli.add_argument('--build', type=Path, required=True, help='completed Ninja build, linked file and map')
    cli.add_argument('--evidence', type=Path, required=True, help='reviewed method export and import grants root')
    cli.add_argument('--require-path-services', action='store_true', help='reject older profiles without both reviewed path services')
    cli.add_argument('--require-timer-services', action='store_true', help='require the restricted timer profile')
    a = cli.parse_args()

    def text(path):
        return path.read_text(encoding='utf-8')

    try:
        def pinned(path, expected):
            data = path.read_bytes()
            need(hashlib.sha256(data).hexdigest() == expected, 'pin', f'unreviewed input: {path}')
            return data.decode('utf-8')

        policy = pinned(a.policy, POLICY)
        rows = csv.DictReader(io.StringIO(policy), delimiter='\t')
        denied = {int(r['primary_va'], 16): 'offline:' + r['id'] for r in rows
                  if r['image'] == 'sho' and r['if_presented'] in ('gated', 'unsupported')}
        grants = pinned(a.evidence / 'output/ImportStubs/sites.tsv', GRANTS)
        functions = pinned(a.evidence / 'export/functions.tsv', FUNCTIONS)
        need(bodies(functions) == bodies(text(a.generated / 'functions.tsv')), 'pin', 'generated function map differs')
        roots = dict(runtime=a.lift.resolve().as_posix()+'/', generated=a.generated.resolve().as_posix()+'/')
        headers = [p.relative_to(a.generated).as_posix() for p in a.generated.rglob('*.h*')]
        with (a.generated / 'sites.tsv').open(encoding='ascii') as sites:
            report = check(Evidence(
                a.client.read_bytes(), sites, functions, text(a.generated / 'services.tsv'),
                text(a.generated / 'sources.cmake'), text(a.lift / 'CMakeLists.txt'), lambda rel: text(a.generated / rel),
                text(a.lift / 'whole/service.hpp'), text(a.lift / 'whole/service.cpp'), text(a.lift / 'whole/services.tsv'),
                grants, roots, denied, headers, ninja=text(a.build / 'build.ninja'),
                npos=(a.lift / 'whole/npos_sites.hpp').is_file(),
                linked=(a.build / 'skyrace-offline.exe').read_bytes(), linkmap=text(a.build / 'skyrace-offline.map')),
                require_paths=a.require_path_services)
        counts = report['by_service']
        need(counts['memory_copy'] == 257 and counts['memory_set'] == 414 and
             sum(counts[s] for s in ABI.keys() - STUBBED) == 58, 'coverage', 'W6 exact service totals differ')
        if 'canonicalize_path' in counts:
            expected = 737 + (167 if 'long_divide' in counts else 0)
            if 'release_new' in counts:
                expected += 40 + 951 + 7
                need(tuple(counts[n] for n in ('allocate_new', 'allocate_array', 'release_new', 'release_array'))
                     == (989, 3, 9, 1), 'coverage', 'wrong allocation or release totals')
            if 'move_secure' in counts:
                expected += 1
                need(counts['move_secure'] == 1, 'coverage', 'wrong checked move count')
            if 'matrix_product' in counts:
                expected += 3
                need(counts['matrix_product'] == 3 and not counts.get('normal_product'), 'coverage', 'wrong product set')
            if 'matrix_translation' in counts:
                expected += 8
                need(tuple(counts[k] for k in MATRIX_ABI) == (4, 2, 2), 'coverage', 'wrong selected matrix counts')
            if 'current_thread' in counts:
                expected += 1
                need(counts['current_thread'] == 1, 'coverage', 'unexpected current thread site')
            if 'mutex_create' in counts:
                extended = 'semaphore_create' in counts
                expected += 21 if extended else 17
                need(counts['mutex_create'] == (19 if extended else 17) and
                     counts.get('semaphore_create', 0) == (2 if extended else 0),
                     'coverage', 'unexpected synchronization caller group')
            if 'c_allocate' in counts:
                expected += 20
                need((counts['c_allocate'], counts['aligned_allocate']) == (6, 14),
                     'coverage', 'unexpected scoped C allocations')
            if 'floor_value' in counts:
                expected += len(FLOAT_CALLS)
                need({name: counts.get(name, 0) for name in FLOAT_ABI} ==
                     {'floor_value': 2, 'limits_max': 3, 'limits_epsilon': 2, 'ceil_value': 0},
                     'coverage', 'unexpected scalar return sites')
            if 'period_begin' in counts:
                expected += len(TIMER_CALLS)
                need({name: counts.get(name) for name in TIMER_ABI} == Counter(TIMER_CALLS.values()),
                     'coverage', 'wrong timer counts')
            if 'load_cursor' in counts:
                expected += len(WINDOW_CALLS)
                need(all(counts.get(name) == 1 for name in WINDOW_ABI), 'coverage', 'window preparation sites')
            need(report['services'] == expected and report['linked']['service_calls'] == expected and
                 all(counts.get(name) == 1 for name in PATH_ABI), 'coverage', 'wrong site-restricted service totals')
        need(not a.require_timer_services or TIMER_ABI.keys() <= counts.keys(),
             'coverage', 'restricted timer profile required')
    except (Reject, OSError, ValueError, KeyError, IndexError, struct.error) as why:
        report = dict(ok=False, error=f'{type(why).__name__}: {why}')
    report['scope'] = 'Static identity and binding only; not runtime behavior or service semantics.'
    print(json.dumps(report, indent=2))
    return 0 if report['ok'] else 1


if __name__ == '__main__':
    sys.exit(main())
