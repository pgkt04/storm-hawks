"""Static W6 audit. Run from the trusted repo root. Emits JSON to stdout only.
Strings and raw byte hits in this inventory never authorize a call.
"""
import csv
import gzip
import hashlib
import json
from pathlib import Path
import re
import sys

ROOT = Path.cwd()
W6 = ROOT / 'runs/sho-init-913311e'
EXPORT = W6 / 'export'
IMAGE = ROOT / 'Storm Hawks Sky Race/dev/game/sho.exe'
sys.path[:0] = [str(Path(__file__).resolve().parent), str(ROOT / 'tools/lift/whole'),
                str(ROOT / 'tools/lift/integer'), str(ROOT / 'tools/offline')]
import generate
import emit as integer
import module_flow as flow
from pe_imports import Image

PIN = {
    'image': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'owners': 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3',
    'listing': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    'w6_sites': 'be33506f6d394e3ffdaecf958d3ffe174bc66e99c4ae833b3432c3c345191c20',
}
NAMES = ('GetModuleFileNameA', 'GetModuleHandleA', 'GetCurrentDirectoryA')
# These are annotation-only observations bound to the four input digests above.
# Input names at the original guest addresses identify denied requests, NOT an allowlist.
FLOW = {
    0x40349a: ['EBX := 0 at 0x403461. Callee-saved across earlier 0x403479 string ctor.',
               'Relative to pre-call P=ESP: stdcall 12; DWORDs (0,P+0x70,260). EAX length ignored. Enclosing return at P+0x184; [P+0x70,P+0x174) ends at saved cookie.',
               'Resume: LEA ECX,[ESP+0x64]; PUSH ECX; LEA ECX,[ESP+0x4c]; CALL [0x8a4334] at 0x4034a9. Address equality after legitimate stdcall pop: output P+0x70; separate this=P+0x54.',
               '0x4034c0 -> 0x403200 takes local result and the constructed string. Uses MSVCP80 length, indexing, find_last_not_of, find_last_of, substr. 0x4032a6 points to space; 0x4032ff points to both separators. No object field layout is required here.',
               '0x4034d3 assigns; 0x4034e5 destroys temporary. 0x4034fc/0x40350b end/begin; 0x403529 -> 0x402230 walks bytes, replacing backslash with slash; 0x40353c destroys local; 0x403542 returns original destination in EAX. These remain separately guarded.'],
    0x749eab: ['MOV ESI,[0x8a4104], not a CALL. A single definition reaches 0x749ecb and 0x749ee2; overwritten at 0x749f00 on the failed second-call path. No callable integer or register import granted.'],
    0x749ecb: ['First CALL ESI: 0x749eb3 loads EAX from guest global 0xa6e544. TEST/JZ at 0x749eb8/be skips if zero. stdcall args on taken call path=(non-null unknown module,0xa6e160,256). EAX tested; failure clears first byte at 0x749ed1.'],
    0x749ee2: ['Second CALL ESI: literal PUSH 0 at 0x749ee0; args=(NULL,0xa6e268,256). TEST EAX/JNZ at resume skips to epilogue on nonzero. Failure enters a search/fallback path (getenv PATH already called; strchr, strncpy, _stat64i32).',
               'Both addresses escape into globals; outer caller 0x749ff0 calls helper at 0x74a038; uses 0xa6e268 at 0x74a040/ea and 0xa6e160 at 0x74a0cd/db. No bounded local consumer equivalent to 0x40349a.'],
    0x74f42e: ['stdcall 4: non-null immediate 0x8dec08 at 0x74f429 (kernel32.dll). TEST/JZ; 0x74f43d pushes returned handle for GetProcAddress at 0x74f43e (InterlockedCompareExchange). Result cached 0xa6e478 at 0x74f446, non-resolution fallback at 0x74f44d. Separate indirect use 0x74f4a2. Never fabricate failure to force fallback.'],
    0x79eaa1: ['stdcall 4: non-null immediate 0x986570 at 0x79ea92 (KERNEL32). EAX -> EDI; two GetProcAddress calls at 0x79eaaf/0x79eac0 for GetFileAttributesExA/W. Results stored in 0xa6eac8/0xa6eb90; conditional later CALL EAX at 0x79ead7.'],
    0x79eb52: ['stdcall 4: non-null immediate 0x986570 at 0x79eb43 (KERNEL32). EAX -> EDI; EBX loads GetProcAddress IAT at 0x79eb58. CALL EBX 0x79eb66/73 with same handle and exports as 0x79eaa1. Cached results feed indirect CALL [0xa6eb90] at 0x79eb8b.'],
    0x7a0eef: ['stdcall 12: pushes 260, EBP+0x24, NULL (0x7a0ee4..ed); return value overwritten at 0x7a0ef7. Scan buffer for final backslash, terminate directory, append w9xpopen.exe via strncat at 0x7a0f56; _stat64i32 via indirect 0x7a0f66. Formatting at 0x7a10a8 feeds CreateProcessA at 0x7a1101 on one path. Not the whitelisted string use; refuse even for NULL.'],
}
INDIRECT = {0x749ecb, 0x749ee2}


def pinned(path, key):
    with path.open('rb') as src:
        if hashlib.file_digest(src, 'sha256').hexdigest() != PIN[key]:
            raise ValueError(f'unexpected {key} evidence')


def manifest():
    listing = EXPORT / 'indexed/sho.text.jsonl.gz'
    sites = W6 / 'generated/sites.tsv'
    for path, key in ((IMAGE, 'image'), (EXPORT / 'functions.tsv', 'owners'),
                      (listing, 'listing'), (sites, 'w6_sites')):
        pinned(path, key)
    raw = IMAGE.read_bytes()
    pe = Image(raw)
    imports = {pe.base+i['iat_rva']: f"{i['module']}!{i['symbol']}" for i in pe.imports()}
    names = {'KERNEL32.dll!'+n for n in NAMES}
    targets = {slot: name for slot, name in imports.items() if name in names}
    with (EXPORT / 'functions.tsv').open(encoding='utf-8') as src:
        layout = generate.Layout(csv.DictReader(src, delimiter='\t'))
    denied = generate.security_stops(ROOT / 'tools/offline/checkpoints.tsv')
    checked = flow.collect(EXPORT, raw, layout, imports, denied)
    # Independent of the generated import labels: operands of the actual mapped IAT
    # words, including the absence of an exported CWD use. Scan constants too.
    exact = re.compile(rb'\["(?:ram|const)",(' + b'|'.join(str(i).encode() for i in targets) + rb'),')
    rows = {}
    with gzip.open(listing, 'rb') as src:
        for line in src:
            hits = exact.findall(line)
            if hits:
                row = json.loads(line)
                rows[row[0]] = (int(hits[0]), row)
    indirect_rows = dict((pc, json.loads(line)) for pc, line in integer.listing(EXPORT / 'indexed', {pc & ~0xffff for pc in INDIRECT}) if pc in INDIRECT)
    text_lo, text_hi = integer.TEXT
    text_pos = pe.offset(text_lo-pe.base, text_hi-text_lo)
    raw_hits = {}
    for slot in targets:
        needle = slot.to_bytes(4, 'little')
        cursor = text_pos
        while (pos := raw.find(needle, cursor, text_pos+text_hi-text_lo)) >= 0:
            raw_hits[pos-text_pos+text_lo] = {'slot': hex(slot), 'operand_bytes_va': hex(pos-text_pos+text_lo)}
            cursor = pos + 1
    observed, edges = [], []
    owners = {layout.owner(pc) for pc in rows} | {0x401080, 0x4014b0, 0x403570, 0x4038e0,
                                                    0x403f70, 0x404190, 0x4046d0}
    with sites.open(encoding='ascii') as src:
        for rec in csv.DictReader(src, delimiter='\t'):
            pc, size = int(rec['va'], 16), int(rec['size'])
            if rec['kind'] == 'call' and int(rec['target'], 16) in owners:
                edges.append({'owner': rec['owner'], 'pc': rec['va'], 'resume': hex(pc+size), 'callee': rec['target']})
            if pc not in rows and pc not in indirect_rows:
                continue
            slot, row = rows[pc] if pc in rows else (0x8a4104, indirect_rows[pc])
            owner = layout.owner(pc)
            if row[:3] != [pc, size, rec['mnemonic']] or owner != int(rec['owner'], 16):
                raise ValueError('instruction/site disagreement')
            is_call = row[2] == 'CALL'
            observed.append({'api': targets[slot], 'iat': hex(slot), 'owner': hex(owner), 'pc': hex(pc),
                             'kind': row[2], 'encoding': raw[pc-pe.base:pc-pe.base+size].hex(),
                             'fallthrough': hex(pc+size), 'abi_cleanup': (12 if slot == 0x8a4104 else 4) if is_call else None,
                             'w6_stop': rec['reason'], 'is_checked_guest_path_use': flow.match(checked, row, owner, raw),
                             'consumer_evidence': FLOW[pc]})
            if pc in rows:
                hit = raw_hits.get(pc + 2)
                if not hit or hit['slot'] != hex(slot):
                    raise ValueError('slot does not match text encoding')
                hit['listed_pc'] = hex(pc)
    missing = {va: hit for va, hit in raw_hits.items() if 'listed_pc' not in hit}
    with (W6 / 'generated/gaps.tsv').open(encoding='ascii') as src:
        for rec in csv.DictReader(src, delimiter='\t'):
            lo, hi = int(rec['start'], 16), int(rec['end_exclusive'], 16)
            for va, hit in missing.items():
                if lo <= va-2 and va+4 <= hi:
                    if hashlib.sha256(memoryview(raw)[lo-pe.base:hi-pe.base]).hexdigest() != rec['sha256']:
                        raise ValueError('gap byte mismatch')
                    hit['unlisted_span'] = [hex(lo), hex(hi)]
                    hit['candidate_encoding_va'] = hex(va-2) if raw[va-pe.base-2:va-pe.base] == b'\xff\x15' else None
                    hit['owner_at_encoding'] = hex(layout.owner(va-2))
    if (set(rows) | set(indirect_rows) != FLOW.keys() or any('unlisted_span' not in h for h in missing.values())
            or checked.pcs != {int(o['pc'], 16) for o in observed if o['is_checked_guest_path_use']}):
        raise ValueError('unaccounted flow or uncovered slot encoding')
    return {'schema': 1, 'pins': PIN, 'scope': 'Static W6 whole-client sites; not a trace, reachable-path proof, VFS permission or import resolver.',
            'delay_imports': len(pe.delay_imports()), 'iat': {hex(k):v for k,v in targets.items()},
            'checked_for_guest_profile_only': [hex(pc) for pc in sorted(checked.pcs)], 'observed_sites': observed,
            'direct_slot_operands': len(rows), 'indirect_review_only': len(indirect_rows),
            'raw_text_slot_words': [hit for _,hit in sorted(raw_hits.items())],
            'incoming_listed_direct_calls': edges,
            'unchanged_gates': ['No checked GetModuleHandleA or GetCurrentDirectoryA use. Refused named module requests are not made to return NULL; no fake outcomes.',
                                'No IAT value materialization; no taking the process-launch or module-resolution fallback. Raw bytes in listing gaps do not establish an instruction, ABI or permission.',
                                '0x403479 is an earlier separate MSVCP80 ctor stop; 0x4034a9 is a later separate ctor stop. A checked use neither gets past them nor establishes startup progress.']}


if __name__ == '__main__':
    print(json.dumps(manifest(), indent=2))
