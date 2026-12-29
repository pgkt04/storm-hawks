"""Exact typed service recognition. A label by itself grants nothing."""
import csv
import hashlib
import io
import json
from pathlib import Path

import emit as integer

SERVICES = Path(__file__).with_name('services.tsv')
EXPECTED = '4af12da5c428781439542575db3956e8c22365664fac212b1d520fef85e4b799'
RESTRICTED = {'set_app': (0x694ec8, 0x694f2f), 'get_fmode': (0x694ec8, 0x694f49),
              'get_commode': (0x694ec8, 0x694f57), 'lead_byte': (0x694ce9, 0x694e51)}


def table(imports):
    raw = SERVICES.read_bytes().replace(b'\r\n', b'\n')
    if hashlib.sha256(raw).hexdigest() != EXPECTED:
        raise ValueError('unreviewed service list')
    approved = {}
    for row in csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t'):
        name = row['module'] + '!' + row['name']
        slot = int(row['slot'], 16)
        if imports.get(slot) != name or slot in approved:
            raise ValueError('unconfirmed or duplicate service slot')
        approved[slot] = row['service']
    return approved


THUNKS_SHA = '415badd5f107feb9e87897e2436f81b7b35ac714124a42c18d36e740dcf62ef3'
COMMAND_SLOT = 0x8a453c


def memory_sites(path, image, layout, imports):
    records = path.read_bytes()
    if hashlib.sha256(records).hexdigest() != THUNKS_SHA:
        raise ValueError('unexpected call-to-thunk evidence')
    decisions = {}
    for row in csv.DictReader(io.StringIO(records.decode('ascii')), delimiter='\t'):
        pc, owner, resume, target, slot = (int(row[k], 16) for k in ('pc', 'owner', 'resume', 'thunk', 'slot'))
        name = row['name']
        if (name not in ('memcpy', 'memset') or imports.get(slot) != 'MSVCR80.dll!' + name
                or pc in decisions or pc + 5 != resume or layout.owner(pc) != owner
                or not owner or owner in layout.thunks or layout.owner(resume) != owner
                or target not in layout.thunks or layout.rows[target]['name'] != name
                or integer.bounds(layout.rows[target]) != [(target, target + 6)]):
            raise ValueError('unsupported thunk site')
        offset = target - integer.BASE
        if image[offset:offset+6] != b'\xff\x25' + slot.to_bytes(4, 'little'):
            raise ValueError('thunk mismatch')
        decisions[pc] = (target, row['service'], imports[slot])
    return decisions


def command_load(path, image, layout, imports):
    raw = path.read_bytes()
    if hashlib.sha256(raw).hexdigest() != '5fbbac63051dd94bb6a52c1219eae2da3fb4242c5e8638e4f8f758e71443c7cf':
        raise ValueError('untrusted command-line observation')
    item = json.loads(raw)['match']
    pc = int(item['pc'], 16)
    start = pc - integer.BASE
    if (int(item['slot'], 16) != COMMAND_SLOT or imports.get(COMMAND_SLOT) != 'MSVCR80.dll!_acmdln'
            or image[start:start+7] != b'\xa1' + COMMAND_SLOT.to_bytes(4, 'little') + b'\x8b\x30'
            or any(layout.owner(va) != int(item['owner'], 16) for va in range(pc,pc+7))):
        raise ValueError('unexpected CRT data load')
    return pc


def allocation_sites(path, image, layout, imports):
    # The reviewed windows include size provenance, first uses, cleanup and
    # both provider bodies. Do not promote any other callers of the same DLL.
    raw = path.read_bytes()
    if hashlib.sha256(raw).hexdigest() != '8c41f876ca55641ae609ad5bfd7c4ff32a58210874103e20dddfee46ce233b43':
        raise ValueError('unreviewed allocation windows')
    evidence = json.loads(raw)
    record = evidence['import']
    thunk, array, slot = (int(record[k], 16) for k in ('thunk', 'new[] stub', 'slot'))
    symbol = 'MSVCR80.dll!' + record['symbol']
    a, b = thunk - integer.BASE, array - integer.BASE
    if (imports.get(slot) != symbol or thunk not in layout.thunks or
            integer.bounds(layout.rows[thunk]) != [(thunk, thunk+6)] or
            integer.bounds(layout.rows[array]) != [(array, array+5)] or
            image[a:a+6] != b'\xff\x25' + slot.to_bytes(4, 'little') or
            image[b:b+5] != b'\xe9' + (thunk-array-5).to_bytes(4, 'little', signed=True)):
        raise ValueError('allocation provider differs')
    result = {}
    for item in evidence['sites']:
        pc, owner, resume = (int(item[k], 16) for k in ('pc', 'owner', 'resume'))
        if (owner in layout.thunks or resume != pc+5 or not owner or
                any(layout.owner(v) != owner for v in range(pc, resume+1))):
            raise ValueError('changed allocation caller')
        is_array = item['operation'] == 'new[]'
        result[pc] = (array if is_array else thunk, 'allocate_array' if is_array else 'allocate_new', symbol)
    return result


def precision_sites(path, image, layout, imports):
    raw = path.read_bytes()
    if hashlib.sha256(raw).hexdigest() != 'a9828b4856ef5f70b74dd7773f0f9561cca028aee0310cb664053e91cbfe3e2c':
        raise ValueError('unreviewed precision or failure path')
    match = json.loads(raw)['match']
    begin, end = (int(match['body'][k], 16) for k in ('entry', 'end'))
    if integer.bounds(layout.rows[begin]) != [(begin, end)]:
        raise ValueError('precision caller extent differs')
    approved, terminal = {}, {}
    for key, symbol in (('control', '_controlfp_s'), ('failure', '_invoke_watson')):
        pc, thunk, slot = (int(match[key][k], 16) for k in ('pc', 'thunk', 'slot'))
        external = 'MSVCR80.dll!' + symbol
        offset = thunk - integer.BASE
        if (layout.owner(pc) != begin or layout.owner(pc + 5) != begin or imports.get(slot) != external
                or integer.bounds(layout.rows[thunk]) != [(thunk, thunk + 6)]
                or image[offset:offset+6] != b'\xff\x25' + slot.to_bytes(4, 'little')):
            raise ValueError('unexpected precision thunk')
        if key == 'control':
            approved[pc] = thunk, 'control_precision', external
        else:
            terminal[thunk] = 'import-noreturn:' + external
    return approved, terminal


def initializer(image, owner, edge, imports, layout):
    # _initterm_e only. _initterm and its independent guarded dispatch stay blocked.
    if edge != (0x694d78, 0x695734, 0x694d7d):
        return False
    pc, thunk, resume = edge
    slot = 0x8a4534
    start = thunk - integer.BASE
    table = 0x8a68d4 - integer.BASE
    if (owner != 0x694ce9 or layout.owner(resume) != owner or thunk not in layout.thunks
            or imports.get(slot) != 'MSVCR80.dll!_initterm_e' or layout.owner(pc) != owner
            or image[start:start+6] != b'\xff\x25' + slot.to_bytes(4, 'little')):
        return False
    entries = [int.from_bytes(image[pos:pos+4], 'little') for pos in range(table, table + 12, 4)]
    return entries == [0, 0x694ec8, 0x6958aa] and all(
        v in layout.rows and v not in layout.thunks for v in entries[1:])


def match(image, instruction, layout, approved):
    pc, width, form, ops = instruction
    if form != 'CALL' or width != 6 or len(ops) != 4:
        return None
    offset = pc - integer.BASE
    if image[offset:offset + 2] != b'\xff\x15':
        return None
    slot = int.from_bytes(image[offset + 2:offset + 6], 'little')
    if slot not in approved:
        return None
    owner = layout.owner(pc)
    if not owner or owner in layout.thunks or layout.owner(pc + width) != owner:
        return None
    if approved[slot] in RESTRICTED and (owner, pc) != RESTRICTED[approved[slot]]:
        return None
    tmp = ops[0][1]
    if not tmp or tmp[0] != 'unique' or tmp[2] != 4:
        return None
    expected = [['COPY', tmp, [['ram', slot, 4]]], ['INT_SUB', integer.ESP, [integer.ESP, integer.FOUR]],
                ['STORE', None, [integer.RAM, integer.ESP, ['const', pc+width, 4]]], ['CALLIND', None, [tmp]]]
    return approved[slot] if ops == expected else None
