"""Static W20 callback receipt. Reads named metadata and PE bytes, never maps or runs them."""
from __future__ import annotations

import argparse
import csv
import gzip
import hashlib
import json
import re
import struct
from collections import Counter
from pathlib import Path


ENTRY, END, CALLER = 0x4012B0, 0x401497, 0x4014B0  # END exclusive
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
INDEX = '87f60946008f9ad6e9f2fcc251bdaae28dd8958ad84f3611c629726fb3ca257e'
FUNCTIONS = '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc'
LIST = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
OFFSETS = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
REGS = 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489'
SITES = '3f725c0ea07e78d91d9de0040440913798b6ce2b4fe3305061aa0457c0b09806'
BAND = 'e1192b31c87e40786c9efd981bb7430a9839c4be9748f729c2640397bf1c8c4d'
GAPS = '2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87'
BODY = 'a6553a25a224311f9ddff68468072de0487f18aff57b736d1dbd396da97ad025'
OPS = 'cdba3874dcbada3b0c4d6c90911661c6b8cf684abc4371f20b31cb970ea4f254'
SELECTORS = '0ae30e5fb302377a35a21ca3a67112ee3eb92a2df58385539099cfa395fba0e1'
TABLE = 'af848828dba463077001d553eb337428f9496a54c6e5300cd714876af080af69'
DEF = 'DefWindowProcA'
DEFAULT_CALLS = (0x4012FD, 0x401318, 0x401358, 0x401399, 0x4013B4, 0x4013F2, 0x40142E, 0x40144D)
IMPORTS = {**dict.fromkeys(DEFAULT_CALLS, DEF), 0x4013D3: 'GetClientRect', 0x4013E1: 'GetDC',
           0x4013E8: 'FillRect', 0x401424: 'PostQuitMessage', 0x40146D: 'SetCursor'}
BOUNDARY = {0x401531: 'RegisterClassA', 0x401585: 'CreateWindowExA', 0x401595: 'ShowWindow',
            0x40159C: 'UpdateWindow', 0x4015C4: 'TranslateMessage', 0x4015CE: 'DispatchMessageA'}
DIRECT_CALLS = {0x4012F4: 0x422120, 0x40130F: 0x422120, 0x40134F: 0x4428D0,
                0x401390: 0x4204C0, 0x40145D: 0x5A74F0, 0x401473: 0x5A74F0}
JUMP_TABLE = (0x401422, 0x401328, 0x401449, 0x401368, 0x4012E9)
RETURNS = (0x40130A, 0x401325, 0x401365, 0x4013A6, 0x4013C1, 0x4013FF, 0x40143B, 0x40145A, 0x401494)
CALLER_WINDOW = (0x4014F2, 0x401650)
CRT_WINDOW = (0x694E0C, 0x694E29)


def need(condition, why):
    if not condition:
        raise ValueError(why)


def digest(blob):
    return hashlib.sha256(blob).hexdigest()


def pin(path, expected):
    with path.open('rb') as h:
        need(hashlib.file_digest(h, 'sha256').hexdigest() == expected, f'hash: {path.name}')


def u32(blob, off=0):
    return struct.unpack_from('<I', blob, off)[0]


class PE:
    def __init__(self, blob):
        self.blob = blob
        nt = u32(blob, 0x3c)
        opt = nt + 24
        need(blob[:2] == b'MZ' and blob[nt:nt+4] == b'PE\0\0' and blob[opt:opt+2] == b'\x0b\x01', 'PE32')
        nsec, size = struct.unpack_from('<H12xH', blob, nt + 6)
        self.base = u32(blob, opt + 28)
        self.sections = []
        for j in range(nsec):
            _, va, rs, fo = struct.unpack_from('<4I', blob, opt + size + 40*j + 8)
            need(fo + rs <= len(blob), 'section extent')
            self.sections.append((self.base + va, fo, rs))
        self.import_rva, self.import_size = struct.unpack_from('<II', blob, opt + 104)

    def offset(self, va, n):
        ranges = [fo + (va - start) for start, fo, size in self.sections if start <= va and va+n <= start+size]
        need(len(ranges) == 1, f'unbacked/ambiguous VA: {va:#x}')
        return ranges[0]

    def data(self, va, n):
        start = self.offset(va, n)
        return self.blob[start:start+n]

    def name(self, va):
        start = self.offset(va, 1)
        end = self.blob.index(b'\0', start, start + 256)
        self.offset(va, end - start + 1)
        return self.blob[start:end].decode('ascii')

    def imports(self):
        found = {}
        # The descriptor directory itself bounds the array. Every name/thunk read
        # is also checked against a single raw section, not a loaded address.
        for k in range(0, self.import_size - 19, 20):
            desc = self.data(self.base + self.import_rva + k, 20)
            if desc == bytes(20):
                return found
            orig, _, _, name, iat = struct.unpack('<5I', desc)
            module = self.name(self.base + name)
            if module.casefold() != 'user32.dll':
                continue
            j = 0
            while (entry := u32(self.data(self.base + (orig or iat) + 4*j, 4))):
                slot = self.base + iat + 4*j
                need(slot not in found, 'duplicate import slot')
                found[slot] = (module, None if entry & 0x80000000 else self.name(self.base + entry + 2))
                j += 1
        raise ValueError('unterminated import descriptors')


def absolute_words(pe, lo, hi):
    """Overlapping LE32 words in all raw sections, including unaligned words."""
    found = []
    # If every candidate has the same high half, use it solely as a prefilter.
    same_half = lo >> 16 == (hi-1) >> 16
    pat = re.compile(rb'(?=(..' + re.escape(struct.pack('<H', lo >> 16)) + rb'))', re.DOTALL) if same_half else None
    for va, off, size in pe.sections:
        region = memoryview(pe.blob)[off:off+size]
        candidates = (m.start() for m in pat.finditer(region)) if pat else range(size-3)
        for i in candidates:
            value = u32(region, i)
            if lo <= value < hi:
                found.append((va+i, value))
    return found


def unlisted_relative_arrivals(pe, path, lo, hi):
    """Bounded opcode/relocation-operand scan; no disassembler, CFG execution, or decoder."""
    pin(path, GAPS)
    hits = []; nbytes = nspans = 0
    with path.open() as h:
        for span in csv.DictReader(h, delimiter='\t'):
            a, b = int(span['start'], 0), int(span['end_exclusive'], 0)
            raw = pe.data(a, b-a)
            need(len(raw) == int(span['bytes']) and digest(raw) == span['sha256'], 'gap bytes')
            nbytes += len(raw); nspans += 1
            for i, op in enumerate(raw):
                va = a+i
                if op in (0xe8,0xe9): length, disp_width = 5, 4
                elif op == 0x0f and pe.data(va+1,1)[0] >> 4 == 8: length, disp_width = 6, 4
                elif op == 0xeb or op >> 4 == 7 or 0xe0 <= op <= 0xe3: length, disp_width = 2, 1
                else: continue
                # Opcode starts in the gap; allow displacement to cross its end
                # rather than concealing an overlapping raw-byte coincidence.
                disp = int.from_bytes(pe.data(va+length-disp_width,disp_width),'little',signed=True)
                dest = (va+length+disp) & 0xffffffff
                if lo <= dest < hi: hits.append((va, dest))
    return nbytes, nspans, hits


def selected(va):
    return any(a <= va < b for a, b in ((ENTRY, END), CALLER_WINDOW, CRT_WINDOW)) or va == 0x4428d0


def read_listing(directory):
    path = directory / 'sho.text.jsonl.gz'
    offsets = directory / (path.name + '.tsv')
    widths = directory / (path.name + '.widths')
    registers = directory / (path.name + '.registers.tsv')
    for p, expected in ((path, LIST), (offsets, OFFSETS), (widths, WIDTHS), (registers, REGS)):
        pin(p, expected)
    with registers.open() as h:
        names = {(int(r['offset'], 0), int(r['bytes'])):r['name'] for r in csv.DictReader(h, delimiter='\t')}
    need([names[(k, 4)] for k in range(0, 32, 4)] == 'EAX ECX EDX EBX ESP EBP ESI EDI'.split(), 'register ids')
    rows, refs, global_writes = {}, [], []
    sha = hashlib.sha256()
    ws = bytearray()
    all_widths = widths.read_bytes()
    # Numeral fragments are solely a prefilter. Parse/check all operands in every
    # candidate, including non-control references, and both input/output positions.
    # Same-length decimal bounds have a common prefix for every intervening value.
    lo, hi = str(ENTRY), str(END - 1)
    j = 0
    while j < min(len(lo), len(hi)) and lo[j] == hi[j]:
        j += 1
    prefix = lo[:j].encode() if len(lo) == len(hi) else b''
    global_flag = 0xa53ed1
    flag_token = str(global_flag).encode()
    line_count = 0
    with path.open('rb') as compressed, offsets.open() as meta:
        for band in csv.DictReader(meta, delimiter='\t'):
            w0 = cur = int(band['widths_offset'])
            compressed.seek(int(band['file_offset']))
            data = gzip.decompress(compressed.read(int(band['compressed_bytes'])))
            lines = data.splitlines(keepends=True)
            need(len(lines) == int(band['instructions']), 'band instruction count')
            line_count += len(lines)
            for line in lines:
                va = int(line[1:line.index(b',')]); count = line.count(b'["space",')
                start = cur; cur += count
                if not selected(va) and prefix not in line and flag_token not in line:
                    continue
                a, size, mnemonic, ops = json.loads(line)
                if selected(a):
                    selectors = all_widths[start:cur]
                    need(count == sum(op in ('STORE', 'LOAD') and ii[0] == ['space', 'ram', 0] for op, _, ii in ops), 'space join')
                    need(a not in rows, 'duplicate instruction')
                    rows[a] = size, mnemonic, ops, selectors
                    if ENTRY <= a < END:
                        sha.update(line); ws.extend(selectors)
                for op, out, inputs in ops:
                    if out and out[:2] == ['ram', global_flag]:
                        global_writes.append((a, op, out, inputs))
                    if ENTRY <= a < END:
                        continue
                    for node in ([out] if out is not None else []) + inputs:
                        if node[0] in ('ram', 'const') and ENTRY <= node[1] < END:
                            refs.append((a, op, node))
            need(cur == w0 + int(band['widths_bytes']), 'selector span')
    need(line_count == 1422697 and sha.hexdigest() == OPS and digest(ws) == SELECTORS, 'body listing/width digest')
    need(refs == [(0x40151d, 'COPY', ['const', ENTRY, 4])], 'external typed references')
    need(global_writes == [(0x40164c, 'COPY', ['ram', global_flag, 1], [['const', 1, 1]])], 'direct flag writes')
    return rows, refs, ws


def read_sites(path):
    pin(path, SITES)
    rows, outside, win_in = {}, [], []
    with path.open('rb') as h:
        need(h.readline().split() == b'va size ops owner mnemonic kind target reason'.split(), 'sites header')
        for line in h:
            raw = line.rstrip(b'\r\n').split(b'\t'); va = int(raw[0], 16)
            if raw[6]:
                dst = int(raw[6], 16)
                if ENTRY <= dst < END and not ENTRY <= va < END: outside.append(va)
                if dst == CALLER: win_in.append(va)
            if selected(va):
                size, nops, owner = int(raw[1]), int(raw[2]), int(raw[3], 16)
                rows[va] = (size, nops, owner, raw[4].decode(), raw[5].decode(), int(raw[6],16) if raw[6] else None, raw[7].decode())
    need(not outside and win_in == [0x694e24], 'W18 inbound edges')
    return rows


def verify(root):
    runs = root/'runs'; w6 = runs/'sho-init-913311e/export/indexed'; w18 = runs/'sho-lifetime-913311e'
    img = (root/'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes(); need(digest(img) == IMAGE, 'image hash')
    pe = PE(img); imp = pe.imports(); pin(w18/'INDEX.json', INDEX); idx = json.loads((w18/'INDEX.json').read_bytes())
    functions = runs/'sho-shutdown-913311e/export/functions.tsv'; pin(functions, FUNCTIONS)
    with functions.open() as h:
        found = [r for r in csv.DictReader(h, delimiter='\t') if int(r['entry_va'], 16) == ENTRY]
    need(len(found) == 1, 'owner cardinality'); owner = found[0]
    need((owner['name'], owner['thunk'], owner['name_source'], int(owner['body_byte_count']), owner['inclusive_ranges']) ==
         ('FUN_004012b0', '0', 'DEFAULT', END-ENTRY, f'{ENTRY:08x}-{END-1:08x}'), 'owner and extent')
    need(digest(pe.data(ENTRY, END-ENTRY)) == BODY, 'body bytes')
    locations = [m.start() for m in re.finditer(re.escape(struct.pack('<I', ENTRY)), img)]
    need(locations == [pe.offset(0x40151d + 3, 4)], 'raw entry pointer')
    aliases = absolute_words(pe, ENTRY, END)
    need(aliases == [(0x401498 + 4*i,v) for i,v in enumerate(JUMP_TABLE)] +
         [(0x401520,ENTRY), (0x8df415,0x401400)], 'absolute section words')
    nbytes, nspans, gap_arrivals = unlisted_relative_arrivals(pe,w18/'generated/gaps.tsv',ENTRY,END)
    need((nbytes,nspans,gap_arrivals) == (450402,27412,[]), 'relative gap candidates')
    ir, refs, widths = read_listing(w6); sites = read_sites(w18/'generated/sites.tsv')
    body = [a for a in sorted(ir) if ENTRY <= a < END]
    need(len(body) == 180 and sum(len(ir[a][2]) for a in body) == 762, 'instruction/op count')
    need(all(a+ir[a][0] == b for a,b in zip(body, body[1:]+[END])), 'body continuity')
    for a, (size, mnemonic, ops, _) in ir.items():
        sr = sites[a]
        need((sr[0], sr[1], sr[3]) == (size, len(ops), mnemonic), f'listing/sites join {a:#x}')
        if ENTRY <= a < END:
            need(sr[2] == ENTRY, 'owner join')
            if sr[4] == 'branch':
                need(sr[5] in body and ops[-1][0] == 'CBRANCH' and ops[-1][2][0] == ['ram', sr[5], 4], 'branch target')
    def exact(a, hexbytes):
        raw = bytes.fromhex(hexbytes)
        need(pe.data(a, len(raw)) == raw, f'byte selector {a:#x}')
    def typed(a, opcode, dest, args):
        need([opcode, dest, args] in ir[a][2], f'typed {opcode} {a:#x}')
    def reg(off): return ['register',off,4]
    def const(value): return ['const',value&0xffffffff,4]
    def displacement_store(a, base, displacement, source):
        ops = ir[a][2]; need([x[0] for x in ops] == ['INT_ADD','COPY','STORE'] and ir[a][3] == b'\x04', 'store shape/selector')
        addr, value = ops[0][1], ops[1][1]
        typed(a,'INT_ADD',addr,[reg(base),const(displacement)]); typed(a,'COPY',value,[source]); typed(a,'STORE',None,[['space','ram',0],addr,value])
    def forwarded(a, skip_store=False):
        # The 4013b4 default call has a flag write between PUSHes and CALL.
        last = a-7 if skip_store else a
        exact(last-4, '53 57 56 55')
        for p,r in zip(range(last-4,last), (12,28,24,20)):
            need(ir[p][1] == 'PUSH' and ir[p][2][0][2] == [reg(r)] and ir[p][3] == b'\x08', 'forwarded callback arguments')
    # Frame evidence: compare bytes and register/selector joins; no register file
    # or guest stack is constructed. Slot offsets below are from the ABI layout.
    exact(ENTRY, '83 ec 10 53 8b 5c 24 24 55 8b 6c 24 1c 56 8b 74 24 24 83 fe 0f 57 8b 7c 24 2c')
    for a,disp,regid in ((0x4012b4,0x24,12),(0x4012b9,0x1c,20),(0x4012be,0x24,24),(0x4012c6,0x2c,28)):
        ops = ir[a][2]; need([x[0] for x in ops] == ['INT_ADD','LOAD','COPY'] and ir[a][3] == b'\x04', 'stack arg load')
        addr, value = ops[0][1], ops[1][1]; typed(a,'INT_ADD',addr,[const(disp),reg(16)]); typed(a,'LOAD',value,[['space','ram',0],addr]); typed(a,'COPY',reg(regid),[value])
    # WNDCLASSA base pointer, value, struct member and IAT consumer, versus a call edge.
    exact(0x401512,'8d 4d c8 51'); exact(0x40151d,'c7 45 cc b0 12 40 00')
    displacement_store(0x40151d,20,-0x34,const(ENTRY))
    need(ir[0x401512][2][0][2] == [reg(20),const(-0x38)] and ir[0x401512][2][-1][1] == reg(4) and ir[0x401515][2][0][2] == [reg(4)], 'WNDCLASS base')
    all_imports = {**IMPORTS, **BOUNDARY}
    for a, name in all_imports.items():
        need(pe.data(a, 2) == b'\xff\x15' and ir[a][0] == 6, 'absolute import CALL')
        slot = u32(pe.data(a+2,4)); proc = f'import:USER32.dll!{name}'
        need(imp[slot] == ('USER32.dll',name) and sites[a][4:] == ('stop',None,proc), f'import name/STOP {a:#x}')
        ops = ir[a][2]; temp = ops[0][1]
        typed(a,'COPY',temp,[['ram',slot,4]]); typed(a,'CALLIND',None,[temp]); typed(a,'STORE',None,[['space','ram',0],reg(16),const(a+6)])
        if a in DEFAULT_CALLS: forwarded(a, a==0x4013b4)
    for a,dest in DIRECT_CALLS.items():
        need(sites[a][4:6] == ('call',dest), 'direct call identity'); typed(a,'CALL',None,[['ram',dest,4]])
    need({a for a in body if sites[a][4] == 'call'} == set(DIRECT_CALLS), 'outbound call set')
    need({a for a in body if sites[a][4] == 'stop'} == set(IMPORTS) | {0x4012e2,0x401486}, 'callback stops')
    need(tuple(a for a in body if sites[a][4] == 'ret') == RETURNS, 'return set')
    need(0x401400 not in body and ir[0x4013ff][0] == 3, 'unaligned data alias into RET immediate')
    exact(0x4012a1,'c3' + ' cc'*14)  # predecessor is RET followed by unlisted padding
    for a in RETURNS:
        exact(a,'c2 10 00'); exact(a-3,'83 c4 10'); ops = ir[a][2]
        need([x[0] for x in ops] == ['LOAD','INT_ADD','INT_ADD','RETURN'] and ir[a][3] == b'\x08', 'RET shape')
        typed(a,'INT_ADD',reg(16),[reg(16),const(16)])
        if a != RETURNS[-1]: exact(a-7,'5f 5e 5d 5b')
    exact(0x401488,'5f 5e 5d b8 01 00 00 00 5b')
    # Numeric selectors are facts about the image, not an authorized jump table.
    exact(0x4012d6,'8d 46 fe 83 f8 04'); exact(0x4012e2,'ff 24 85 98 14 40 00')
    table = pe.data(0x401498,20); need(digest(table) == TABLE and struct.unpack('<5I', table) == JUMP_TABLE, 'switch data')
    need(ir[0x4012e2][2][-1][0] == 'BRANCHIND' and sites[0x4012e2][6] == 'indirect-or-local-branch', 'indirect switch STOP')
    exact(0x401402,'83 fe 20 74 56 83 fe 24 74 32 81 fe 12 01 00 00 75 35')
    exact(0x40143e,'b8 64 00 00 00 89 43 18 89 43 1c'); typed(0x40143e,'COPY',reg(0),[const(100)])
    for a,disp in ((0x401443,24),(0x401446,28)): displacement_store(a,12,disp,reg(0))
    exact(0x40146b,'6a 00'); exact(0x401478,'8b 80 a8 00 00 00 8b 08 8b 51 30 6a 01 50 ff d2')
    need(ir[0x401486][2][0][2] == [reg(8)] and sites[0x401486][6] == 'not-near-direct-call', 'nested indirect call STOP')
    exact(0x4428d0,'c2 08 00'); exact(0x40164c,'c6 05 d1 3e a5 00 01'); exact(0x4013c4,'80 3d d1 3e a5 00 00')
    # Verify emitted refusal text as data. No inclusion or evaluation of generated code.
    band = w18/'generated/bands/00400000.cpp'; pin(band,BAND); text = band.read_text(encoding='ascii')
    for a in (*IMPORTS, *BOUNDARY, 0x4012e2, 0x401486, 0x4015a2, 0x4015b4, 0x4015e0):
        size, nops, _, mn, kind, _, reason = sites[a]; need(kind == 'stop', 'nonstop emitted case')
        expected = f'case {a:#x}:\n// guest {a:#x} size={size} ops={nops} kind=stop\nreturn stop({a:#x},"{mn}","{reason}");'
        need(text.count(expected) == 1, 'generated stop case')
    # Existing authority is only the two sealed CRT initializer entries, not the
    # newly identified window proc. No service binding covers its code/imports.
    for p in ('generated/services.tsv','checks/service-bindings.json'): pin(w18/p,idx['integrity'][p])
    with (w18/'generated/services.tsv').open() as h:
        service_sites = {int(r['va'],0) for r in csv.DictReader(h, delimiter='\t')}
    need(not service_sites.intersection(body) and not service_sites.intersection(BOUNDARY), 'unexpected local service')
    sealed = json.loads((w18/'checks/service-bindings.json').read_bytes())
    need(sealed['ok'] and not idx['live_clearance'] and sealed['callbacks'] == ['0x694ec8','0x6958aa'] and sealed['cpp_stopped'] == '0x694da1', 'sealed prior authority')
    # Independent CRT/frame cross-check. Do not assume either incoming branch.
    exact(0x694e0c,'f6 45 c4 01 74 06 0f b7 45 c8 eb 03 6a 0a 58 50 56 6a 00 68 00 00 40 00 e8 87 c6 d6 ff')
    need(sites[0x694e24][2:6] == (0x694ce9,'CALL','call',CALLER), 'WinMain caller')
    return {'owner': owner, 'extent_hex': [hex(ENTRY), hex(END)], 'image_sha256': IMAGE, 'body_sha256': BODY,
            'instructions':len(body), 'ops':762, 'listing_body_sha256':OPS, 'ram_selector_bytes':dict(Counter(widths)),
            'selectors_sha256':SELECTORS, 'entry_literal_file_offsets':list(map(hex,locations)), 'external_typed_refs':refs,
            'inbound_direct_edges':[], 'raw_section_word_aliases':[[hex(a),hex(v)] for a,v in aliases],
            'gap_bytes_scanned':nbytes, 'gap_spans':nspans, 'relative_gap_candidates':gap_arrivals,
            'switch_table_sha256':TABLE, 'numeric_table_words_only':list(map(hex,JUMP_TABLE)),
            'imports_stopped_by_site':{hex(a):n for a,n in sorted(IMPORTS.items())},
            'outgoing_direct_sites':{hex(a):hex(d) for a,d in DIRECT_CALLS.items()}, 'indirect_stops':['0x4012e2','0x401486'],
            'ret_16_sites':list(map(hex,RETURNS)), 'service_bindings_in_proc':[], 'prior_callback_ids':sealed['callbacks'],
            'cpp_stopped':sealed['cpp_stopped'], 'creation_site':'0x401585','creation_result':None, 'authorizes_callback':False,
            'scope':'Static original-image/typed-operand/owner/selector/site joins only; no client operations evaluated.'}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('root',type=Path,help='project root holding only named inputs used above')
    print(json.dumps(verify(parser.parse_args().root), indent=2))
