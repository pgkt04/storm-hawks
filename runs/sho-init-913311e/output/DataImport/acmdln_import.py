"""Match the one static load of MSVCR80.dll!_acmdln. Inert PE and listing bytes only."""
import argparse
import csv
import hashlib
import json
import re
import struct
import sys
from collections import Counter
from pathlib import Path

MODULE, SYMBOL = 'MSVCR80.dll', '_acmdln'
EAX = ['register', 0, 4]
RAM = ['space', 'ram', 0]
FUNCTIONS_SHA = 'e802a8a0960dc9f8bfb683ed6e2d5f61decf08660b5b3050b47f6c4fd9d1222e'
READ, WRITE, EXECUTE = 0x40000000, 0x80000000, 0x20000000


class Refuse(Exception):
    pass


def require(ok, why):
    if not ok:
        raise Refuse(why)


def section_flags(pe, rva):
    header = struct.unpack_from('<I', pe.data, 60)[0]
    table = header + 24 + struct.unpack_from('<H', pe.data, header + 20)[0]
    flags = [struct.unpack_from('<I', pe.data, table + i * 40 + 36)[0] for i, s in enumerate(pe.sections)
             if s['rva'] <= rva and rva + 4 <= s['rva'] + s['virtual_size']]
    require(len(flags) == 1, 'slot-section')
    return flags[0]


def import_slot(pe):
    """The VA of the only _acmdln entry from any provider."""
    records = pe.imports() + pe.delay_imports()
    named = [r for r in records if r['symbol'] == SYMBOL]
    require(len(named) == 1, 'import-count')
    item = named[0]
    require((item['module'], item['table'], item['kind'], item['bound']) == (MODULE, 'import', 'name', False),
            'import-identity')
    rva = item['iat_rva']
    require(sum(r['iat_rva'] == rva for r in records) == 1, 'shared-slot')
    start, size = pe.dirs[12]
    require(rva % 4 == 0 and start <= rva and rva + 4 <= start + size, 'slot-outside-iat')
    require(section_flags(pe, rva) & (READ | WRITE | EXECUTE) == READ, 'slot-not-read-only')
    return pe.base + rva


def match(rows, pe, owner, ram=RAM):
    """Two adjacent rows: MOV EAX,[slot]; MOV r32,[EAX]. The second proves data, not a function pointer."""
    slot = import_slot(pe)
    require(len(rows) == 2, 'row-count')
    (pc, size, form, ops), (use, use_size, use_form, use_ops) = rows
    require((size, form, ops) == (5, 'MOV', [['COPY', EAX, [['ram', slot, 4]]]]), 'not-direct-eax-load')
    require((use, use_size, use_form) == (pc + 5, 2, 'MOV'), 'no-adjacent-dereference')
    at = pe.offset(pc - pe.base, 7)
    code, word = pe.data[at:at + 7], slot.to_bytes(4, 'little')
    require(code[:5] == b'\xa1' + word, 'load-bytes')
    # Any second literal could be another load or an address-taken slot.
    require([m.start() for m in re.finditer(b'(?s)(?=' + re.escape(word) + b')', pe.data)] == [at + 1],
            'other-slot-reference')
    require(code[5] == 0x8b and code[6] & 0xc7 == 0, 'dereference-bytes')
    require(len(use_ops) == 2 and use_ops[0][1] and use_ops[0][1][0] == 'unique', 'dereference-pcode')
    temporary = use_ops[0][1]
    target = ['register', (code[6] >> 3) * 4, 4]
    require(temporary[2] == 4 and use_ops == [['LOAD', temporary, [ram, EAX]], ['COPY', target, [temporary]]],
            'dereference-pcode')
    owners = {owner(va) for va in range(pc, pc + 7)}
    require(len(owners) == 1 and 0 not in owners, 'owner')
    return {'pc': pc, 'resume': use, 'slot': slot, 'owner': owners.pop(), 'bytes': code[:5].hex(),
            'dereference': code[5:].hex()}


def audit(repo):
    tools = repo / 'tools'
    sys.path[:0] = [str(tools), str(tools / 'offline'), str(tools / 'lift/whole')]
    from generate import Layout
    from ghidra_listing import IMAGE, Listing
    from pe_imports import Image
    data = (repo / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    require(hashlib.sha256(data).hexdigest() == IMAGE, 'client-hash')
    export = repo / 'runs/sho-bringup-913311e/export'
    table = (export / 'functions.tsv').read_bytes()
    require(hashlib.sha256(table).hexdigest() == FUNCTIONS_SHA, 'functions-hash')
    layout = Layout(csv.DictReader(table.decode('utf-8').splitlines(), delimiter='\t'))
    listing, pe = Listing(export / 'indexed'), Image(data)
    ram = ['const', listing.index['ram_id'], 4]
    names = {pe.base + r['iat_rva']: f"{r['module']}!{r['symbol']}" for r in pe.imports()}

    # Controls: every literal A1 load of an IAT slot whose bytes fall in an owned body.
    text = next(s for s in pe.sections if s['name'] == '.text')
    code = memoryview(data)[text['raw']:text['raw'] + text['virtual_size']]
    accepted, refused, symbols, unowned = [], Counter(), Counter(), 0
    for hit in re.finditer(rb'(?s)(?=\xa1(....))', code):
        name = names.get(int.from_bytes(hit[1], 'little'))
        if name is None:
            continue
        pc = pe.base + text['rva'] + hit.start()
        if not layout.owner(pc):
            unowned += 1
            continue
        try:
            rows = []
            for row in listing.instructions(pc, pc + 20):
                rows.append(row)
                if len(rows) == 2:
                    break
            accepted.append({'import': name, **match(rows, pe, layout.owner, ram)})
        except (Refuse, ValueError) as why:
            refused[str(why)[:40]] += 1
            symbols[name] += 1
    require(len(accepted) == 1, 'accepted-count')
    result = accepted[0]
    return {'client_sha256': IMAGE, 'functions_sha256': FUNCTIONS_SHA,
            'match': {k: hex(v) if isinstance(v, int) else v for k, v in result.items()},
            'controls': {'refused': sum(refused.values()), 'reasons': refused, 'imports': len(symbols),
                         'unowned_byte_patterns': unowned}}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('repo', type=Path)
    print(json.dumps(audit(parser.parse_args().repo.resolve()), indent=2))
