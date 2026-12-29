"""Compare whole-program source coverage to the corrected Ghidra export, without executing it."""
import argparse
from collections import Counter
from contextlib import closing, nullcontext
from dataclasses import dataclass
import csv
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys
import zlib

sys.path.insert(0, str(Path(__file__).resolve().parent))
import data_cells
import gap_packets
import switch_table


IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
BASE = 0x400000
TEXT_START, TEXT_END = 0x401000, 0x8a37f7
LISTING = 'sho.text.jsonl.gz'
FUNCTIONS = 'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges'
SITES = 'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'
GAPS = 'start\tend_exclusive\tbytes\tsha256'
DIRECT = {'BRANCH': 'branch', 'CBRANCH': 'branch', 'CALL': 'call'}
REP_STRING = {'MOVSB.REP': 'move_string<1>', 'MOVSD.REP': 'move_string<4>',
              'STOSW.REP': 'store_string<2>', 'STOSD.REP': 'store_string<4>'}
OP_PC = re.compile(r'op_\w+\(m,(0x[0-9a-f]+)[,)]', re.ASCII)
HASH = re.compile('[0-9a-f]{64}')
# Independently confirmed E8 destinations and reaching definitions. No other
# CALL through a guest register is authorized by these records.
NEW_SITES = {'0x401212': ('0x401080', '0x694b89', 'allocate_array'),
             '0x7b2495': ('0x7b2480', '0x694fd8', 'allocate_new'),
             '0x811b82': ('0x811b80', '0x694fd8', 'allocate_new'),
             '0x62317e': ('0x623130', '0x694fd8', 'allocate_new'),
             '0x41f14f': ('0x41f120', '0x694fd8', 'allocate_new')}
SEALS = {pc: (owner, load, slot, reg)
         for owner, load, slot, reg, uses in [(0x401080, 0x40111e, 0x8a46bc, 28, (0x40112e, 0x4011aa)),
                                               (0x72fe10, 0x72fe60, 0x8a4590, 12, (0x72fe70, 0x72fe9c)),
                                               (0x623e00, 0x623e3e, 0x8a46b0, 12, (0x623e4f,))]
         for pc in (load, *uses)}


def header(stream, expected):
    if stream.readline().rstrip('\n') != expected:
        raise ValueError(f'{stream.name}: expected header {expected!r}')


def verify_digest(stream, expected):
    if hashlib.file_digest(stream, 'sha256').hexdigest() != expected:
        raise ValueError(f'{stream.name}: SHA-256 mismatch')


@dataclass(slots=True)
class Function:
    original: str
    owner: str
    instructions: int = 0
    ops: int = 0
    stops: int = 0
    entry_seen: bool = False


def inventory(path):
    """Keep only function metadata and sorted half-open fragments, never an instruction map."""
    functions = {}
    spans = []
    with path.open(encoding='utf-8') as src:
        header(src, FUNCTIONS)
        for line in src:
            original = line.rstrip('\n')
            address, _, _, _, size, ranges = original.split('\t')
            entry = int(address, 16)
            if entry in functions:
                raise ValueError(f'functions.tsv: duplicate entry {address}')
            functions[entry] = Function(original, hex(entry))
            total = 0
            contains_entry = False
            for fragment in ranges.split(';'):
                first, last = fragment.split('-')
                lo, end = int(first, 16), int(last, 16) + 1
                if not TEXT_START <= lo < end <= TEXT_END:
                    raise ValueError(f'functions.tsv: invalid range {fragment}')
                spans.append((lo, end, entry))
                total += end - lo
                contains_entry |= lo <= entry < end
            if not contains_entry or total != int(size):
                raise ValueError(f'functions.tsv: inconsistent body for {address}')
    spans.sort()
    previous = TEXT_START
    for start, end, _ in spans:
        if start < previous:
            raise ValueError(f'functions.tsv: overlapping ownership at {start:#x}')
        previous = end
    return functions, spans


def check_functions(path, functions):
    with path.open(encoding='utf-8') as src:
        header(src, FUNCTIONS + '\tinstructions\tops\tstops')
        for line in src:
            address = line.partition('\t')[0]
            item = functions.pop(int(address, 16), None)
            if item is None:
                raise ValueError(f'functions.tsv: unexpected or duplicate entry {address}')
            if not item.entry_seen:
                raise ValueError(f'function entry not at an instruction start: {address}')
            expected = f'{item.original}\t{item.instructions}\t{item.ops}\t{item.stops}'
            if line.rstrip('\n') != expected:
                raise ValueError(f'functions.tsv: metadata or counts differ for {address}')
    if functions:
        raise ValueError(f'functions.tsv: missing entry {min(functions):#x}')


def source_rows(directory):
    for path in sorted(directory.glob('*.cpp')):
        if not re.fullmatch(r'[0-9a-f]{4}0000\.cpp', path.name):
            raise ValueError(f'unexpected band name {path.name}')
        base = int(path.stem, 16)
        found = False
        with path.open(encoding='utf-8') as src:
            lines = enumerate(src, 1)
            for number, line in lines:
                if not line.startswith('// guest '):
                    # Function prologues, labels and boundary returns are not guest sites.
                    if ('// guest' in line or '/*' in line or '*/' in line or line.rstrip().endswith('\\')
                            or line.lstrip().startswith(('#if', '#else', '#endif', 'op_', 'return call(',
                                                       'return branch(', 'return table_branch<', 'return ret(', 'return initialize_c(',
                                                       'load_command_cell(', 'load_npos_cell(', 'local_call(', 'text_calls::'))):
                        raise ValueError(f'{path.name}:{number}: unexpected source outside marker')
                    continue
                found = True
                _, statement = next(lines, (0, ''))
                code = statement.partition('//')[0].strip()
                if (not code.endswith(');') or code.count(';') != 1 or '/*' in code or '*/' in code
                        or '// guest' in statement or statement.rstrip().endswith('\\')):
                    raise ValueError(f'{path.name}:{number}: expected one statement immediately after marker')
                yield base, line.rstrip('\n'), code, statement.strip()
        if not found:
            raise ValueError(f'{path.name}: empty band')


class ServiceProof:
    """Cross-check the source label, original import/near-call shape and generated inventory."""
    def __init__(self, export, generated):
        self.export = export
        self.rows = {}
        self.stubs = None
        self.divisions = None
        self.scalars = None
        self.reservations = None
        self.mutexes = None
        self.extra_sync = None
        self.thread_refs = None
        self.matrices = None
        self.products = None
        self.storage = None
        raw = Path(__file__).with_name('whole').joinpath('services.tsv').read_bytes().replace(b'\r\n', b'\n')
        if hashlib.sha256(raw).hexdigest() != '4af12da5c428781439542575db3956e8c22365664fac212b1d520fef85e4b799':
            raise ValueError('unreviewed direct services')
        self.direct = {int(row['slot'], 16): (row['service'], row['module'] + '!' + row['name'])
                       for row in csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t')}
        path = generated / 'services.tsv'
        if path.is_file():
            with path.open(encoding='ascii') as src:
                header(src, 'va\tservice\timport')
                for line in src:
                    address, service, name = line.rstrip('\n').split('\t')
                    if address in self.rows:
                        raise ValueError('duplicate service row')
                    self.rows[address] = service, name

    def near(self, address, owner, target):
        if target in ('0x694fd8', '0x694b89', '0x694fc6', '0x69501a') and address not in NEW_SITES:
            if self.storage is None:
                base = Path(__file__).resolve().parents[2] / 'runs'
                self.storage = {}
                for profile, expected in (
                    ('lifetime', '94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25'),
                    ('allocation-sites', 'c55a97a12591c753a7f10f009bb14d0368f3d22ef15300eaa53189521048a2f2'),
                    ('release-sites', '8d773db8b6b820ed370499874f21198b3769116254d7bb235dd88d9ff059ff25'),
                ):
                    raw = (base / f'sho-{profile}-913311e/approved.tsv').read_bytes()
                    if hashlib.sha256(raw).hexdigest() != expected:
                        raise ValueError('unreviewed C++ storage callers')
                    for r in csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t'):
                        if r['pc'] in self.storage:
                            raise ValueError('duplicate C++ storage caller')
                        self.storage[r['pc']] = r
            evidence = self.storage.pop(address, None)
            if not evidence or (owner, target) != (evidence['owner'], evidence['target']):
                raise ValueError(f'{address}: no matching storage witness')
            service = evidence['service']
            symbol = {'release_new': '??3@YAXPAX@Z', 'release_array': '??_V@YAXPAX@Z'}.get(service, '??2@YAPAXI@Z')
            delta = int(target, 16) - int(address, 16) - 5
            return (service, 'MSVCR80.dll!' + symbol), b'\xe8' + delta.to_bytes(4, 'little', signed=True)
        if address in NEW_SITES:
            home, thunk, name = NEW_SITES[address]
            if (owner, target) != (home, thunk):
                raise ValueError(f'{address}: allocation caller or thunk differs')
            delta = int(target, 16) - int(address, 16) - 5
            return (name, 'MSVCR80.dll!??2@YAPAXI@Z'), b'\xe8' + delta.to_bytes(4, 'little', signed=True)
        if (address, owner, target) == ('0x695748', '0x69573a', '0x6958d6'):
            return ('control_precision', 'MSVCR80.dll!_controlfp_s'), bytes.fromhex('e889010000')
        if self.stubs is None:
            raw = (self.export.parent / 'output/ImportStubs/sites.tsv').read_bytes()
            if hashlib.sha256(raw).hexdigest() != '415badd5f107feb9e87897e2436f81b7b35ac714124a42c18d36e740dcf62ef3':
                raise ValueError('unreviewed memory service ledger')
            self.stubs = {r['pc']: r for r in csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t')}
        item = self.stubs.get(address)
        if not item or (owner, target) != (item['owner'], item['thunk']):
            raise ValueError(f'{address}: not an approved memory service caller')
        return (item['service'], item['module'] + '!' + item['name']), bytes.fromhex(item['call_bytes'])

    def selected_import(self, rows, profile, pin, address, owner, slot, ops):
        if rows is None:
            raw = (Path(__file__).resolve().parents[2] / f'runs/sho-{profile}-913311e/approved.tsv').read_bytes()
            if hashlib.sha256(raw).hexdigest() != pin:
                raise ValueError(f'{profile}: altered selection')
            rows = {r['pc']: r for r in csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t')}
        row = rows.pop(address, None)
        resume = int(address, 16)+6
        tmp, sp = ['unique', 388864, 4], ['register', 16, 4]
        if not owner or not row or (row['owner'], row['resume'], row['slot']) != (owner, hex(resume), hex(slot)) or ops != [
                ['COPY', tmp, [['ram', slot, 4]]], ['INT_SUB', sp, [sp, ['const', 4, 4]]],
                ['STORE', None, [['space', 'ram', 0], sp, ['const', resume, 4]]], ['CALLIND', None, [tmp]]]:
            raise ValueError(f'{address}: invalid {profile} caller')
        return rows, row['service']

    def scalar(self, address, owner, target, size, ops):
        if self.scalars is None:
            raw = (Path(__file__).resolve().parents[2] / 'runs/sho-numeric-abi-913311e/approved.tsv').read_bytes()
            if hashlib.sha256(raw).hexdigest() != 'a12a3568a4d15535e82b725ae31365e1ca1b9a4f34c2281505e0462b017d2ab1':
                raise ValueError('unreviewed scalar return sites')
            self.scalars = {r['pc']: r for r in csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t')}
        row = self.scalars.pop(address, None)
        pc = int(address, 16)
        if not row or (row['owner'], row['target'], row['resume']) != (owner, target, hex(pc + size)):
            raise ValueError(f'{address}: unmatched scalar caller frame')
        sp, tmp = ['register', 16, 4], ['unique', 388864, 4]
        required = [['INT_SUB', sp, [sp, ['const', 4, 4]]],
                    ['STORE', None, [['space', 'ram', 0], sp, ['const', pc+size, 4]]]]
        slot = int(row['slot'], 16)
        if size == 5:
            required.append(['CALL', None, [['ram', 0x69521e, 4]]])
            encoded = b'\xe8' + (0x69521e-pc-5).to_bytes(4, 'little', signed=True)
            symbol = 'MSVCR80.dll!floor'
        else:
            required.insert(0, ['COPY', tmp, [['ram', slot, 4]]])
            required.append(['CALLIND', None, [tmp]])
            encoded = b'\xff\x15' + slot.to_bytes(4, 'little')
            method = {0x8a4284: 'max', 0x8a42c8: 'epsilon'}[slot]
            symbol = f'MSVCP80.dll!?{method}@?$numeric_limits@M@std@@SAMXZ'
        if ops != required:
            raise ValueError(f'{address}: wrong scalar call graph')
        return (row['service'], symbol), encoded

    def division(self, address, owner, ops):
        if self.divisions is None:
            path = Path(__file__).resolve().parents[2] / 'runs/sho-crt-edges-913311e/output/LdivCalls/sites.tsv'
            raw = path.read_bytes()
            if hashlib.sha256(raw).hexdigest() != 'a758ee3380bc8f25b7a3cfe99ddc8dd75daaf5df17ef274d06f2d65b89c769d5':
                raise ValueError('unreviewed two-register call list')
            self.divisions = {r['va']: r['owner'] for r in csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t')}
        tmp, sp = ['unique', 388864, 4], ['register', 16, 4]
        if not owner or self.divisions.pop(address, None) != owner or ops != [
                ['COPY', tmp, [['ram', 0x8a45f0, 4]]], ['INT_SUB', sp, [sp, ['const', 4, 4]]],
                ['STORE', None, [['space', 'ram', 0], sp, ['const', int(address, 16)+6, 4]]],
                ['CALLIND', None, [tmp]]]:
            raise ValueError(f'{address}: unapproved two-register result')
        return 'long_divide', 'MSVCR80.dll!ldiv'

    def matrix(self, address, owner, target, ops):
        if self.matrices is None:
            raw = (Path(__file__).resolve().parents[2] / 'runs/sho-matrix-data-913311e/approved.tsv').read_bytes()
            if hashlib.sha256(raw).hexdigest() != '77979a6cfa862ec8c6a88ece727e24ae5cec34678508c8e29980dd7871096230':
                raise ValueError('unreviewed matrix calls')
            self.matrices = {r['pc']: r for r in csv.DictReader(raw.decode('ascii').splitlines(), delimiter='\t')}
        if target in ('0x696cac', '0x696cd6'):
            if self.products is None:
                raw = (Path(__file__).resolve().parents[2] / 'runs/sho-matrix-product-913311e/approved.tsv').read_bytes()
                if hashlib.sha256(raw).hexdigest() != 'cbbb4c95609b5adf8d18a7b32778599f2c133afc9cbc0775682a323e0560acb8':
                    raise ValueError('unreviewed matrix products')
                self.products = {r['pc']: r for r in csv.DictReader(raw.decode('ascii').splitlines(), delimiter='\t')}
            r = self.products.pop(address, None)
        else:
            r = self.matrices.pop(address, None)
        resume, entry = int(address, 16)+5, int(target, 16)
        sp = ['register', 16, 4]
        if (not r or (r['owner'], r['resume'], r['target']) != (owner, hex(resume), target) or ops != [
                ['INT_SUB', sp, [sp, ['const', 4, 4]]],
                ['STORE', None, [['space', 'ram', 0], sp, ['const', resume, 4]]],
                ['CALL', None, [['ram', entry, 4]]]]):
            raise ValueError(f'{address}: invalid matrix caller')
        method = {0x696cfa: 'MatrixTranslation', 0x696d18: 'MatrixScaling', 0x696d0c: 'MatrixTranspose',
                  0x696cac: 'MatrixMultiply', 0x696cd6: 'Vec3TransformNormal'}[entry]
        return (r['service'], 'd3dx9_36.dll!D3DX' + method), b'\xe8' + (entry-resume).to_bytes(4, 'little', signed=True)

    def consume(self, address, owner, target, size, ops, image):
        if target == '0x69521e' or (size == 6 and ops[0][2] and ops[0][2][0][:2] in
                                   (['ram', 0x8a4284], ['ram', 0x8a42c8], ['ram', 0x8a45ac])):
            expected, encoded = self.scalar(address, owner, target, size, ops)
        elif size == 5 and target in ('0x696cfa', '0x696d18', '0x696d0c', '0x696cac', '0x696cd6'):
            expected, encoded = self.matrix(address, owner, target, ops)
        elif size == 5:
            expected, encoded = self.near(address, owner, target)
        else:
            first = ops[0]
            if (first[0] != 'COPY' or not first[1] or first[1][0] != 'unique' or first[1][2] != 4
                    or len(first[2]) != 1 or first[2][0][0] != 'ram' or first[2][0][2] != 4
                    or ops[-1][2] != [first[1]]):
                raise ValueError(f'{address}: invalid service operand')
            slot = first[2][0][1]
            expected = self.direct.get(slot)
            if (address, owner, slot) in (('0x4015e8', '0x4014b0', 0x8a48d8), ('0x42b3c5', '0x42b310', 0x8a48d8)):
                expected = 'period_begin', 'WINMM.dll!timeBeginPeriod'
            elif (address, owner, slot) == ('0x4016c4', '0x4014b0', 0x8a48dc):
                expected = 'period_end', 'WINMM.dll!timeEndPeriod'
            elif (address, owner, slot) == ('0x42b3cb', '0x42b310', 0x8a48e0):
                expected = 'time_get', 'WINMM.dll!timeGetTime'
            elif (address, owner, slot) == ('0x7b2822', '0x7b2800', 0x8a465c):
                expected = 'move_secure', 'MSVCR80.dll!memmove_s'
            elif (address, owner, slot) == ('0x4014fb', '0x4014b0', 0x8a4844):
                expected = 'load_cursor', 'USER32.dll!LoadCursorA'
            elif (address, owner, slot) == ('0x401531', '0x4014b0', 0x8a484c):
                expected = 'register_class', 'USER32.dll!RegisterClassA'
            elif (address, owner, slot) == ('0x40349a', '0x403420', 0x8a4104):
                expected = 'module_file_name', 'KERNEL32.dll!GetModuleFileNameA'
            elif (address, owner, slot) == ('0x403739', '0x403570', 0x8a4838):
                expected = 'canonicalize_path', 'SHLWAPI.dll!PathCanonicalizeA'
            elif (address, owner, slot) == ('0x404204', '0x404190', 0x8a4688):
                expected = 'resource_environment', 'MSVCR80.dll!getenv'
            elif slot == 0x8a4078:
                self.thread_refs, name = self.selected_import(
                    self.thread_refs, 'thread-values', '055598f71787be3d9fe4c4b2e5b77a2ebbeb02a5494f32028f8925b9f65c6d91',
                    address, owner, slot, ops)
                expected = name, 'KERNEL32.dll!GetCurrentThread'
            elif slot == 0x8a40b0 or (slot == 0x8a40fc and address in ('0x89a356', '0x89a396')):
                self.extra_sync, name = self.selected_import(
                    self.extra_sync, 'sync-roots', '72620b3e36768f735c41cbf772163c88fb5866272fe4e7a67da3a9ab5fa182f2',
                    address, owner, slot, ops)
                expected = name, 'KERNEL32.dll!' + ('CreateSemaphoreA' if slot == 0x8a40b0 else 'CreateMutexA')
            elif slot == 0x8a40fc:
                self.mutexes, name = self.selected_import(
                    self.mutexes, 'mutex-issuance', 'ebd0c7e905f76b926421661039653fe635c0eddae7e7c58d7c9aafd2426d2e64',
                    address, owner, slot, ops)
                expected = name, 'KERNEL32.dll!CreateMutexA'
            elif slot in (0x8a45bc, 0x8a4624):
                self.reservations, name = self.selected_import(
                    self.reservations, 'aligned-storage', '5a3e48b7bc5e1a9508e312ceaef81362bbdba924db0b35febf93da2a8f165c84',
                    address, owner, slot, ops)
                expected = name, 'MSVCR80.dll!' + ('malloc' if slot == 0x8a45bc else '_aligned_malloc')
            elif slot == 0x8a45f0:
                expected = self.division(address, owner, ops)
            encoded = b'\xff\x15' + slot.to_bytes(4, 'little')
        if not expected or self.rows.pop(address, None) != expected:
            raise ValueError(f'{address}: service binding differs from approved site')
        if image is not None:
            image.seek(int(address, 16) - BASE)
            if image.read(size) != encoded:
                raise ValueError(f'{address}: original service call bytes differ')
        return expected[0]


def check_source(source, va, address, size, ops, owner, kind, target, mnemonic, reason, service=None, table=None):
    base, marker, code, statement = next(source, (None, '', '', ''))
    count = len(ops)
    if base != va & ~0xffff:
        raise ValueError(f'{address}: missing or wrong source band')
    if marker != f'// guest {address} size={size} ops={count} kind={kind}':
        raise ValueError(f'{address}: source marker differs')
    if kind == 'stop':
        raw = json.dumps(ops, separators=(',', ':'))
        valid = statement == f'return stop({address},{json.dumps(mnemonic)},{json.dumps(reason)}); // {raw}'
    elif kind == 'ret':
        valid = code.startswith(f'return ret(m,{address},')
    elif kind == 'service':
        valid = service is not None and code == f'local_call(m,{address},Service::{service});'
    elif kind in ('bind', 'invoke'):
        home, load, slot, reg = SEALS[va]
        descriptor = f'text_calls::Definition{{{home:#x},{load:#x},{slot:#x},{reg}}}'
        if kind == 'invoke':
            descriptor = f'text_calls::Use{{{descriptor},{address}}}'
        valid = code == f'text_calls::{kind}(m,{owner},{address},{descriptor});'
    elif kind == 'data':
        valid = code == data_cells.statement(va)
    elif kind == 'initializer':
        valid = code == f'return initialize_c(m,{owner},{address},{target},{va + size:#x});'
    elif kind == 'switch':
        valid = table is not None and table.pc == va and hex(table.owner) == owner and statement == table.statement()
    elif kind == 'branch' and mnemonic == 'CMPSB.REPE':
        valid = code == f'return branch({owner},{address},{va + size:#x},compare_string_byte(m,{address}));'
    elif kind == 'branch' and mnemonic in REP_STRING:
        valid = target == address and code == (
            f'return branch({owner},{address},{va + size:#x},{REP_STRING[mnemonic]}(m,{address}));')
    elif kind == 'call':
        valid = code == f'return call(m,{owner},{address},{target},{va + size:#x});'
    else:
        offset = 0
        if kind == 'branch':
            prefix = f'return branch({owner},{target},{va + size:#x},'
            offset = len(prefix)
            if not code.startswith(prefix) or not code.endswith('));'):
                raise ValueError(f'{address}: branch owner or target differs')
        op = OP_PC.match(code, offset)
        valid = op is not None and op[1] == address
    if not valid:
        raise ValueError(f'{address}: expected {kind} statement with matching PC and transfer operands')


def check_site(sites, address, size, mnemonic, ops, owner, table=None):
    row = sites.readline().rstrip('\n').split('\t')
    if len(row) != 8:
        raise ValueError(f'{address}: missing or malformed sites.tsv row')
    va, width, count, claimed, name, kind, target, reason = row
    if (va != address or width != str(size) or count != str(len(ops)) or name != mnemonic
            or claimed != owner):
        raise ValueError(f'{address}: sites.tsv identity, extent, op count, mnemonic or owner differs')
    if (kind == 'stop' and not reason.strip()) or (kind != 'stop' and reason):
        raise ValueError(f'{address}: only explicit stops must carry a reason')

    # Local P-code branches and computed destinations do not name a static guest PC.
    final = ops[-1][0] if ops else None
    expected = ''
    if final in DIRECT:
        space, destination, _ = ops[-1][2][0]
        if space == 'ram':
            expected = hex(destination)
    if target != expected:
        raise ValueError(f'{address}: sites.tsv static target differs')
    if kind != 'stop':
        if kind in ('bind', 'invoke'):
            if int(address, 16) not in SEALS:
                raise ValueError('unapproved register import')
            home, load, slot, reg = SEALS[int(address, 16)]
            if owner != hex(home) or target:
                raise ValueError('wrong sealed import owner or target')
            if address == hex(load):
                required = 'bind'
                if size != 6 or mnemonic != 'MOV' or ops != [['COPY', ['register', reg, 4], [['ram', slot, 4]]]]:
                    raise ValueError('register import definition mismatch')
            else:
                required = 'invoke'
                if size != 2 or mnemonic != 'CALL' or len(ops) != 4:
                    raise ValueError('register import call extent')
                tmp, sp = ops[0][1], ['register', 16, 4]
                if (not tmp or tmp[0] != 'unique' or tmp[2] != 4 or ops != [
                        ['COPY', tmp, [['register', reg, 4]]], ['INT_SUB', sp, [sp, ['const', 4, 4]]],
                        ['STORE', None, [['space', 'ram', 0], sp, ['const', int(address, 16)+2, 4]]],
                        ['CALLIND', None, [tmp]]]):
                    raise ValueError('register import call shape')
        elif kind == 'data':
            cell = data_cells.CELLS.get(int(address, 16))
            if (not cell or (owner, size, mnemonic) != (hex(cell[0]), 5, 'MOV') or
                    ops != [['COPY', ['register', 0, 4], [['ram', cell[1], 4]]]]):
                raise ValueError('invalid data import')
            required = 'data'
        elif final == 'CALL' and kind == 'initializer':
            if (address, target, owner, size, mnemonic) != ('0x694d78', '0x695734', '0x694ce9', 5, 'CALL'):
                raise ValueError('wrong C initializer call')
            required = 'initializer'
        elif final == 'CALL' and kind == 'service':
            if (size != 5 or mnemonic != 'CALL' or len(ops) != 3 or not owner or
                    target not in ('0x695030', '0x695020', '0x6958d6', '0x694b89', '0x694fd8',
                                   '0x694fc6', '0x69501a', '0x69521e', '0x696cfa', '0x696d18', '0x696d0c',
                                   '0x696cac', '0x696cd6')):
                raise ValueError('wrong local service target')
            required = 'service'
        elif final in DIRECT:
            required = DIRECT[final] if expected else 'stop'
        elif final == 'CALLIND' and kind == 'service':
            if mnemonic != 'CALL' or size != 6 or not owner or len(ops) != 4:
                raise ValueError(f'{address}: invalid typed service')
            required = 'service'
        elif kind == 'switch':
            if (not table or table.pc != int(address, 16) or owner != hex(table.owner) or
                    size != 7 or mnemonic != 'JMP' or target):
                raise ValueError(f'{address}: unattested switch')
            scale, ptr, word = ['unique', 27904, 4], ['unique', 28416, 4], ['unique', 94720, 4]
            expected_ops = [['INT_MULT', scale, [['register', table.reg, 4], ['const', 4, 4]]],
                            ['INT_ADD', ptr, [['const', table.table, 4], scale]],
                            ['LOAD', word, [['space', 'ram', 0], ptr]], ['BRANCHIND', None, [word]]]
            if json.dumps(ops) != json.dumps(expected_ops):
                raise ValueError(f'{address}: switch operands differ')
            required = 'switch'
        elif final in ('BRANCHIND', 'CALLIND'):
            required = 'stop'
        else:
            required = 'ret' if final == 'RETURN' else 'native'
        if kind != required:
            raise ValueError(f'{address}: sites.tsv kind differs from final P-code operation')
    return kind, target, reason


def check_gap(gaps, start, end, image):
    row = gaps.readline().rstrip('\n').split('\t')
    if len(row) != 4 or row[:3] != [hex(start), hex(end), str(end - start)]:
        raise ValueError(f'gaps.tsv: expected exact interval [{start:#x},{end:#x})')
    if not HASH.fullmatch(row[3]):
        raise ValueError(f'gaps.tsv: invalid SHA-256 at {start:#x}')
    if image is not None:
        image.seek(start - BASE)
        if hashlib.sha256(image.read(end - start)).hexdigest() != row[3]:
            raise ValueError(f'gaps.tsv: SHA-256 differs at {start:#x}')


def listing_rows(rows, supplement):
    """Keep old rows in place and insert complete new records only at holes."""
    additions = iter(supplement)
    extra = next(additions, None)
    for line in rows:
        base = json.loads(line)
        while extra is not None and extra[0] < base[0]:
            yield json.loads(extra[1])
            extra = next(additions, None)
        yield base
    if extra is not None:
        raise ValueError('supplement extends beyond listing')


def supplemental_rows(export, manifest, image_path):
    review = manifest.get('supplement')
    if review is None:
        return ()
    pin = '70b600111846cff7e3b1849e49d911413c8178750607f093513853b24e471b38'
    if review['proposal'] != pin or review['packets'] != gap_packets.PACKETS_SHA:
        raise ValueError('unreviewed supplemental listing')
    root = export.parent
    image = image_path or Path(__file__).resolve().parents[2] / 'Storm Hawks Sky Race/dev/game/sho.exe'
    return gap_packets.load(root, (root / 'proposed.tsv').read_bytes(), pin, image.read_bytes())


def audit(export, generated, image_path=None):
    manifest = json.loads((export / 'repair.json').read_bytes())
    if manifest['sha256'] != IMAGE:
        raise ValueError('repair.json: wrong client identity')
    listing = export / 'indexed' / LISTING
    supplement = supplemental_rows(export, manifest, image_path)
    table = export / 'functions.tsv'
    for path, key in ((listing, 'instruction_sha256'), (table, 'functions_sha256')):
        with path.open('rb') as stream:
            verify_digest(stream, manifest[key])
    functions, spans = inventory(table)
    services = ServiceProof(export, generated)
    switch_path = generated / 'switches.tsv'
    switches = {}
    if switch_path.is_file():
        data = switch_path.read_bytes()
        if hashlib.sha256(data).hexdigest() != 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390':
            raise ValueError('unreviewed switch data')
        switches = switch_table.parse(data)
    observed = {}
    required = {a for s in switches.values() for a in (s.cmp, s.ja, s.pc, s.default, *s.targets)}
    tables = sorted(switches.values(), key=lambda s: s.table, reverse=True)
    num_functions = len(functions)
    if not num_functions or num_functions != manifest['internal_entries']:
        raise ValueError('repair.json: function count differs')
    fragments = iter(spans)
    lo, end, entry = next(fragments)
    orphan = Function('', '')
    orphan_bytes = 0
    entry_kinds = Counter()
    kinds = Counter()
    cursor = TEXT_START
    instructions = decoded = operations = empty = bands = gap_count = gap_bytes = stop_ops = 0
    last_band = None
    with (gzip.open(listing, 'rt', encoding='ascii') as rows,
          (generated / 'sites.tsv').open(encoding='utf-8') as sites,
          (generated / 'gaps.tsv').open(encoding='ascii') as gaps,
          closing(source_rows(generated / 'bands')) as source,
          image_path.open('rb') if image_path is not None else nullcontext() as image):
        header(sites, SITES)
        header(gaps, GAPS)
        if image is not None:
            verify_digest(image, IMAGE)
        for va, size, mnemonic, ops in listing_rows(rows, supplement):
            if (type(va) is not int or type(size) is not int or not 1 <= size <= 15
                    or not cursor <= va <= TEXT_END - size or not isinstance(mnemonic, str)
                    or not isinstance(ops, list)):
                raise ValueError(f'{LISTING}:{instructions + 1}: invalid or overlapping instruction')
            address = hex(va)
            for op in ops:
                if (not isinstance(op, list) or len(op) != 3 or not isinstance(op[0], str)
                        or not isinstance(op[2], list)):
                    raise ValueError(f'{address}: malformed P-code operation')
            if cursor < va:
                check_gap(gaps, cursor, va, image)
                while tables and tables[-1].table < va:
                    table = tables.pop()
                    raw = struct.pack(f'<{len(table.targets)}I', *table.targets)
                    if table.table < cursor or table.table + len(raw) > va:
                        raise ValueError('switch data overlaps a listed instruction')
                    if image is not None:
                        image.seek(table.table - BASE)
                        if image.read(len(raw)) != raw:
                            raise ValueError('switch data differs from image')
                gap_count += 1
                gap_bytes += va - cursor
            cursor = va + size
            while va >= end:
                lo, end, entry = next(fragments, (TEXT_END, TEXT_END, None))
            if va < lo:
                if cursor > lo:
                    raise ValueError(f'{address}: instruction crosses into function body')
                item = orphan
                orphan_bytes += size
            else:
                if cursor > end:
                    raise ValueError(f'{address}: instruction crosses function boundary')
                item = functions[entry]
            rule = switches.get(va)
            kind, target, reason = check_site(sites, address, size, mnemonic, ops, item.owner, rule)
            if va in required:
                observed[va] = dict(owner=item.owner, size=size, mnemonic=mnemonic, ops=len(ops),
                                    kind=kind, target=target, reason=reason)
            destination = item.owner or '0x0'
            if (kind == 'branch' and mnemonic == 'JMP' and target and int(target, 16) in functions):
                destination = target
            if kind == 'data' and image is not None:
                image.seek(va - BASE)
                if image.read(5) != b'\xa1' + struct.pack('<I', data_cells.CELLS[va][1]):
                    raise ValueError(f'{address}: original data load differs')
            service = services.consume(address, item.owner, target, size, ops, image) if kind == 'service' else None
            check_source(source, va, address, size, ops, destination, kind, target, mnemonic, reason, service, rule)
            if va == entry:
                item.entry_seen = True
                entry_kinds[kind] += 1
            item.instructions += 1
            item.ops += len(ops)
            if kind == 'stop':
                item.stops += 1
                stop_ops += len(ops)
            kinds[kind] += 1
            instructions += 1
            decoded += size
            operations += len(ops)
            empty += not ops
            if va >> 16 != last_band:
                last_band = va >> 16
                bands += 1
        if cursor < TEXT_END:
            check_gap(gaps, cursor, TEXT_END, image)
            gap_count += 1
            gap_bytes += TEXT_END - cursor
        if sites.readline() or gaps.readline() or next(source, None) is not None:
            raise ValueError('extra sites.tsv, gaps.tsv or source rows')
    totals = dict(instructions=instructions, decoded_bytes=decoded, ops=operations, empty_ops=empty, bands=bands)
    if totals != manifest['export']:
        raise ValueError('repair.json: decoded totals differ')
    if tables or kinds['switch'] != len(switches):
        raise ValueError('missing switch or data extent')
    for table in switches.values():
        table.validate(observed.get)
    if kinds['bind'] + kinds['invoke'] not in (0, len(SEALS)):
        raise ValueError('incomplete register import group')
    if any((services.rows, services.divisions, services.storage, services.scalars, services.reservations,
            services.mutexes, services.extra_sync, services.thread_refs, services.matrices, services.products)):
        raise ValueError('unmatched service declaration')
    check_functions(generated / 'functions.tsv', functions)
    return dict(ok=True, export=totals, functions=num_functions, entry_kinds=entry_kinds, kinds=kinds,
                stops=kinds['stop'], stopped_ops=stop_ops,
                orphans=dict(instructions=orphan.instructions, decoded_bytes=orphan_bytes,
                             ops=orphan.ops, stops=orphan.stops),
                gaps=dict(intervals=gap_count, bytes=gap_bytes, sha256_checked=image_path is not None))


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('export', type=Path, help='corrected export directory containing repair.json')
    parser.add_argument('generated', type=Path, help='generated directory containing sites.tsv and bands/')
    parser.add_argument('--image', type=Path, help='also verify gap digests against the pinned image as data')
    args = parser.parse_args(argv)
    try:
        report = audit(args.export, args.generated, args.image)
    except (OSError, EOFError, zlib.error, ValueError, KeyError, IndexError, TypeError) as exc:
        report = dict(ok=False, error=str(exc))
    report['scope'] = 'Static instruction, source marker/statement, ownership, transfer and gap coverage; not semantic equivalence.'
    report['cli'] = 'audit_whole.py EXPORT GENERATED [--image IMAGE]'
    print(json.dumps(report, sort_keys=True))
    return 0 if report['ok'] else 1


if __name__ == '__main__':
    sys.exit(main())
