"""Prove sparse guest TLS triples without collapsing any intervening instruction."""
import csv
import gzip
import json
import re
from hashlib import file_digest, sha256

import thread_view
import tls_shape as tls
import typed_windows


HEADER = b'pc\towner\tindex\tslot\tvector_reg\tindex_reg\tblock_reg\n'
LINE = re.compile(rb'(?:0x(?:0|[1-9a-f][0-9a-f]{0,7})\t){6}0x(?:0|[1-9a-f][0-9a-f]{0,7})\n')
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
SOURCES = {
    'functions.tsv': 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142',
    'indexed/sho.text.jsonl.gz': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    'indexed/sho.text.jsonl.gz.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
}
CENSUS = '8210bfd6149b25a54ee90cf6f958171418200c0b07d9ee45e8ebecf69d55ba10'
BASE = 0x400000
ESP = 16
MAX_ROWS = 7


def _selected(raw, expected):
    if type(raw) is not bytes or sha256(raw).hexdigest() != expected or not raw.startswith(HEADER):
        raise ValueError('sparse TLS approval pin or columns')
    result = []
    for line in raw[len(HEADER):].splitlines(keepends=True):
        if not LINE.fullmatch(line):
            raise ValueError('noncanonical sparse TLS approval')
        row = tuple(int(field, 16) for field in line.split())
        if result and row[0] <= result[-1][0]:
            raise ValueError('duplicate or unordered sparse TLS approval')
        result.append(row)
    return result


def _reg(n):
    return ['register', n, 4]


def _same(value, expected):
    if type(value) is not type(expected):
        return False
    if type(expected) is list:
        return len(value) == len(expected) and all(map(_same, value, expected))
    return value == expected


def _gap(form, ops, raw, widths):
    """Return the sole full GPR written. No partial writes, flags or unseen effects."""
    if form == 'PUSH' and widths == b'\x08' and len(raw) == 1 and 0x50 <= raw[0] <= 0x57:
        saved = ['unique', 267520, 4]
        if _same(ops, [['COPY', saved, [_reg((raw[0]-0x50)*4)]],
                       ['INT_SUB', _reg(ESP), [_reg(ESP), ['const', 4, 4]]],
                       ['STORE', None, [thread_view.RAM, _reg(ESP), saved]]]):
            return ESP
    if widths or len(raw) < 2:
        return None
    dst, src = ((raw[1] >> 3) & 7)*4, (raw[1] & 7)*4
    if dst == ESP:
        return None
    if form == 'MOV' and len(raw) == 2 and raw[0] == 0x8b and raw[1] >= 0xc0:
        if _same(ops, [['COPY', _reg(dst), [_reg(src)]]]):
            return dst
    if (form == 'LEA' and len(raw) == 3 and raw[0] == 0x8d and 0x40 <= raw[1] < 0x80
            and src != ESP and raw[2] < 0x80):
        addr = ['unique', 26112, 4]
        if _same(ops, [['INT_ADD', addr, [_reg(src), ['const', raw[2], 4]]],
                       ['COPY', _reg(dst), [addr]]]):
            return dst
    return None


def _restore(ops, widths):
    # Restore only the original compressed RAM selector of a single LOAD.
    if widths != b'\x04':
        return None
    match ops:
        case [*prefix, ['LOAD', value, [space, via]], copy] if _same(space, thread_view.RAM):
            return [*prefix, ['LOAD', value, [tls.RAM, via]], copy]
    return None


def _clear(lo, hi, imports, denied):
    return not any(a in imports for a in range(lo-3, hi)) and not any(a in denied for a in range(lo, hi))


def prove(window, owner, layout, imports, denied):
    """Closed, ordered (listing row, original bytes, selector bytes) dependency window.

    Only a later definition kills a live value. A register read before its
    definition is not a use of that definition. The slot may overwrite an input.
    Stack-entry provenance and alternate entries are checked separately below.
    """
    if (type(window) is not list or not 4 <= len(window) <= MAX_ROWS or type(owner) is not int or
            not owner or owner in layout.thunks or layout.rows.get(owner, {}).get('thunk') != '0' or
            owner in denied or layout.owner(owner) != owner):
        return None
    for address, size in ((tls.INDEX_VA, 4), (tls.TEB+0x2c, 4), (tls.VECTOR, 4), (tls.BLOCK, tls.BLOCK_BYTES)):
        if not _clear(address, address+size, imports, denied):
            return None
    vector = index = vector_pc = index_pc = next_pc = None
    for pos, item in enumerate(window):
        match item:
            case ([pc, size, form, ops] as row, raw, widths):
                if (type(pc) is not int or type(size) is not int or type(raw) is not bytes or
                        type(widths) is not bytes or type(ops) is not list or not 1 <= size == len(raw) <= 15 or
                        not 0x401000 <= pc < pc+size <= 0x8a37f7 or (pos and pc != next_pc) or
                        not _clear(pc, pc+size, imports, denied) or
                        any(layout.owner(a) != owner for a in range(pc, pc+size))):
                    return None
            case _:
                return None
        next_pc = pc + size
        if pos == len(window)-1:
            if vector is None or index is None or index == vector:
                return None
            block = tls.indexed_slot_load([pc, size, form, _restore(ops, widths)], vector, index)
            if (block is None or block == ESP or vector == 20 or
                    raw != bytes((0x8b, 4 | (block << 1), 0x80 | (index << 1) | (vector >> 2)))):
                return None
            return vector_pc, owner, index_pc, pc, vector, index, block
        if raw in tls.FORMS:
            if vector is not None:
                return None
            vector = tls.vector_load(size, form, _restore(ops, widths), raw)
            if vector is None:
                return None
            vector_pc = pc
        elif (reg := tls.index_load(row)) is not None:
            opcode = b'\xa1' if size == 5 else bytes((0x8b, 5 | (reg << 1)))
            if index is not None or reg == ESP or widths or raw != opcode + tls.INDEX_VA.to_bytes(4, 'little'):
                return None
            index_pc, index = pc, reg
        elif not pos or _gap(form, ops, raw, widths) in (None, vector, index):
            return None
    return None


def _bands(export, image, layout, candidates):
    """The nine still-owned census entries and their owners fit single listing bands."""
    listing = export / 'indexed/sho.text.jsonl.gz'
    index = listing.with_suffix('.gz.tsv').read_bytes()
    if sha256(index).hexdigest() != typed_windows.INDEX:
        raise ValueError('wrong sparse TLS band index')
    selectors = listing.with_suffix('.gz.widths').read_bytes()
    with listing.open('rb') as stream:
        for member in csv.DictReader(index.decode('ascii').splitlines(), delimiter='\t'):
            band = int(member['band_va'], 16)
            wanted = {pc: owner for pc, owner in candidates.items() if pc & ~65535 == band}
            if not wanted:
                continue
            for owner in wanted.values():
                spans = layout.rows[owner]['inclusive_ranges'].split(';')
                if any(int(a, 16) & ~65535 != band for span in spans for a in span.split('-')):
                    raise ValueError('sparse TLS owner crosses a band')
            stream.seek(int(member['file_offset']))
            cursor = int(member['widths_offset'])
            rows, targets = {}, set()
            for line in gzip.decompress(stream.read(int(member['compressed_bytes']))).splitlines():
                pc = int(line[1:line.index(b',')])
                end = cursor + line.count(b'["space",')
                if b'BRANCH"' in line or b'"CALL"' in line:
                    for code, _, args in json.loads(line)[3]:
                        if code in ('BRANCH', 'CBRANCH', 'CALL') and args[0][0] == 'ram':
                            targets.add(args[0][1])
                if any(abs(pc-va) <= 15*MAX_ROWS for va in wanted):
                    row = json.loads(line)
                    rows[pc] = row, image[pc-BASE:pc-BASE+row[1]], selectors[cursor:end]
                cursor = end
            if cursor != int(member['widths_offset']) + int(member['widths_bytes']):
                raise ValueError('sparse TLS selector drift')
            yield wanted, rows, targets


def _prefix(owner, first, rows, targets, imports, denied):
    # Only entry prologues may save GPRs. The sole permitted earlier instruction
    # is itself an exact single-byte PUSH. The entry stack is call-policy bounded;
    # each PUSH is still separately retired and subject to normal RAM faults.
    if first == owner:
        return True
    if first != owner+1 or owner not in rows or first in targets or not _clear(owner, first, imports, denied):
        return False
    (_, _, form, ops), raw, widths = rows[owner]
    return _gap(form, ops, raw, widths) == ESP


def discover(export, image, layout, imports, denied):
    """Recover evidence, not permissions. Never reconsider existing triples or orphans."""
    if type(image) is not bytes or sha256(image).hexdigest() != IMAGE:
        raise ValueError('wrong sparse TLS image')
    for name, pin in SOURCES.items():
        with (export / name).open('rb') as source:
            if file_digest(source, 'sha256').hexdigest() != pin:
                raise ValueError('wrong sparse TLS input: ' + name)
    census = (export.parent / 'output/TlsShape/operands.tsv').read_bytes()
    if sha256(census).hexdigest() != CENSUS:
        raise ValueError('wrong sparse TLS census')
    candidates = {int(r['vector_load'], 16): int(r['w5_owner'], 16)
                  for r in csv.DictReader(census.decode('ascii').splitlines(), delimiter='\t')
                  if r['w5_owner'] != '-' and r['adjacent_slot_load'] == r['adjacent_index_load'] == '-'}
    found = {}
    for wanted, rows, targets in _bands(export, image, layout, candidates):
        for vector, owner in wanted.items():
            for first, (head, _, _) in rows.items():
                if first != vector and not (0 < vector-first <= 15*MAX_ROWS and tls.index_load(head) is not None):
                    continue
                window = []
                pc = first
                while pc in rows and len(window) < MAX_ROWS:
                    if window and pc in targets:
                        break
                    window.append(rows[pc])
                    if pc > vector and rows[pc][0][2] == 'MOV' and rows[pc][2] == b'\x04':
                        proof = prove(window, owner, layout, imports, denied)
                        if proof and proof[0] == vector:
                            if any(item[0][2] == 'PUSH' for item in window) and not _prefix(
                                    owner, first, rows, targets, imports, denied):
                                break
                            if vector in found:
                                raise ValueError('ambiguous sparse TLS triple')
                            found[vector] = proof
                        break
                    pc += rows[pc][0][1]
    return found


def collect(export, image, layout, imports, denied, raw, expected):
    selected = _selected(raw, expected)
    found = discover(export, image, layout, imports, denied)
    result = {}
    for record in selected:
        vector, _, index, slot, *regs = record
        if found.get(vector) != record:
            raise ValueError('unconfirmed sparse TLS dependency')
        for pc, operation in ((vector, 'vector'), (index, 'index'), (slot, 'slot')):
            if pc in result:
                raise ValueError('overlapping sparse TLS triples')
            result[pc] = operation, tuple(regs)
    return result
