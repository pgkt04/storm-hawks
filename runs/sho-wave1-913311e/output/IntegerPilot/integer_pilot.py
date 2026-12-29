"""Read-only PE/W0 evidence and arithmetic known answers, not a target interpreter."""
import argparse
from collections import Counter
import csv
from hashlib import sha256
import json
from pathlib import Path
from struct import unpack_from

from capstone import CS_ARCH_X86, CS_MODE_32, Cs


IMAGE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
CENSUS = Path('runs/sho-wave0-913311e/output/client-functions.tsv')
IMAGE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
# Inclusive last VA and selected evidence windows (empty = show entire function).
REGIONS = {
    0x44cb90: (0x44ce94, [(0x44ce2a, 0x44ce2a)]),
    0x47eb70: (0x47f0c2, [(0x47ebab, 0x47ebab), (0x47ebbf, 0x47ebbf),
                         (0x47ed0a, 0x47ed0a), (0x47ed42, 0x47ed60),
                         (0x47eda2, 0x47edc9), (0x47ef77, 0x47ef86)]),
    0x62ed00: (0x62ed1e, []),
    0x62ed90: (0x62eda0, []),
}


def require(condition, why):
    if not condition:
        raise ValueError(why)


def hx(value):
    return f'0x{value:08x}'


def pcode_evidence(path, body, decoded, cases):
    raw = path.read_bytes()
    digest = sha256(raw).hexdigest()
    require(digest == '375b12ee2155443c03331e52261a9dd3e1dcbeadc42a7165da96a640c4b0e997',
            'unrecognized Ghidra export')
    export = json.loads(raw)
    unit, = export['units']
    require(export['input']['sha256'] == IMAGE_SHA and unit['sha256'] == sha256(body).hexdigest(),
            'Ghidra unit/image mismatch')
    registers = {(offset, size): name for name, offset, size in export['registers']}
    ops = Counter()
    writes = {}
    loads = []
    sizes = []
    pos = 0
    for ins in unit['instructions']:
        va = int(ins['va'], 16)
        end = pos + ins['bytes']
        require(va == 0x62ed90 + pos and decoded[va].split()[0].upper() == ins['mnemonic']
                and sha256(body[pos:end]).hexdigest() == ins['sha256'], 'Ghidra/PE mismatch ' + hx(va))
        pos = end
        sizes.append(len(ins['ops']))
        writes[hx(va)] = []
        for i, op in enumerate(ins['ops']):
            ops[op['op']] += 1
            out = op['out']
            if out and out[0] == 'register':
                writes[hx(va)].append(registers[tuple(out[1:])])
            if op['op'] == 'LOAD':
                tag, addr = op['inputs']
                loads.append({'va': hx(va), 'op_index': i, 'space': op['space'], 'space_tag_bytes': tag[2],
                              'address_node': addr, 'read_bytes': out[2]})
    require(pos == len(body), 'incomplete Ghidra unit')
    missing = [flag for flag in ('CF', 'PF', 'AF', 'ZF', 'SF', 'OF') if flag not in writes[hx(0x62ed9b)]]
    return {'source': 'shared/integer-pilot.json', 'export_sha256': digest, 'op_counts': dict(ops),
            'ops_per_instruction': sizes, 'register_writes': writes, 'loads': loads,
            'missing_add_status_outputs': missing,
            'cases_requiring_af_set_from_clear': [c['id'] for c in cases if int(c['eflags_masked'], 16) & 16]}


def static_evidence(repo, export_path, cases):
    data = (repo / IMAGE).read_bytes()
    require(sha256(data).hexdigest() == IMAGE_SHA, 'unrecognized client image')
    pe, = unpack_from('<I', data, 60)
    machine, nsec, opt_size = unpack_from('<HH12xH', data, pe + 4)
    require(machine == 0x14c and unpack_from('<H', data, pe + 24)[0] == 0x10b, 'not x86 PE32')
    base, = unpack_from('<I', data, pe + 24 + 28)
    sections = {}
    for i in range(nsec):
        name, size, rva, raw_len, raw = unpack_from('<8s4I', data, pe + 24 + opt_size + i * 40)
        sections[name.rstrip(b'\0').decode('ascii')] = (base + rva, size, raw_len, raw)

    def offset(section, va, n):
        start, vlen, rlen, raw = sections[section]
        require(start <= va and va + n <= start + min(vlen, rlen), 'not in raw section: ' + hx(va))
        return raw + va - start

    start, vlen, rlen, _ = sections['.data']
    require(start + rlen <= 0xa5698c and 0xa56994 <= start + vlen, 'unexpected object mapping')
    index = {}
    with (repo / CENSUS).open(encoding='utf-8', newline='') as f:
        for line, row in enumerate(csv.DictReader(f, delimiter='\t'), 2):
            va = int(row['entry_va'], 16)
            if va in REGIONS:
                index[va] = line, row
    cs = Cs(CS_ARCH_X86, CS_MODE_32)
    regions = {}
    decoded = {}
    for va, (end, windows) in REGIONS.items():
        n = end + 1 - va
        line, row = index[va]
        require(row['inclusive_ranges'] == f'{va:08x}-{end:08x}' and int(row['body_byte_count']) == n,
                'unexpected W0 bounds for ' + hx(va))
        p = offset('.text', va, n)
        body = memoryview(data)[p:p+n]
        evidence = []
        pc = va
        count = 0
        for address, length, op, args in cs.disasm_lite(body, va):
            require(pc == address, 'gap in decode')
            pc += length
            count += 1
            decoded[address] = (op + ' ' + args).rstrip()
            if not windows or any(lo <= address <= hi for lo, hi in windows):
                evidence.append({'va': hx(address), 'length': length, 'asm': decoded[address]})
        require(pc == end + 1, 'partial decode at ' + hx(pc))
        regions[hx(va)] = {'end_inclusive': hx(end), 'file_offset': hx(p), 'bytes': n,
                           'sha256': sha256(body).hexdigest(), 'w0_line': line,
                           'linear_instruction_count': count, 'selected': evidence}
    for va, target in ((0x44ce2a, 0x47eb70), (0x47ed47, 0x62ed00), (0x47edba, 0x62ed90)):
        opcode, rel = unpack_from('<Bi', data, offset('.text', va, 5))
        require(opcode == 0xe8 and va + 5 + rel == target and decoded[va] == f'call {target:#x}',
                'unexpected direct call at ' + hx(va))
    anchors = []
    for insn, va, label in ((0x47ebab, 0x8b0cd0, 'entities/entities.xml'),
                            (0x47ed0a, 0x8b0c68, 'Creating types array')):
        s = label.encode('ascii') + b'\0'
        p = offset('.rdata', va, len(s))
        require(decoded[insn] == f'push {va:#x}' and data.startswith(s, p), 'missing context anchor')
        anchors.append({'push_va': hx(insn), 'string_va': hx(va), 'file_offset': hx(p), 'label': label})
    p = offset('.text', 0x62ed90, 17)
    raw_ir = pcode_evidence(export_path, memoryview(data)[p:p+17], decoded, cases)
    return {'regions': regions, 'anchors': anchors, 'raw_ir': raw_ir, 'data_raw_end_exclusive_va': hx(start + rlen),
            'data_virtual_end_exclusive_va': hx(start + vlen), 'base_slot_file_offset': None}


# Literal answers: argument slot, record-array base, address, ADD status bits.
# These are specified independently of the decoder. No target or lifted code is run.
ANSWERS = [
    ('zero',         0x00000000, 0x10304050, 0x10304050, 0x004),
    ('unit',         0x00000001, 0x10304050, 0x10304154, 0x000),
    ('same_low16',   0x55550001, 0x10304050, 0x10304154, 0x000),
    ('sign_bit_16',  0x00008000, 0x10000000, 0x10820000, 0x004),
    ('max_index',    0x0000ffff, 0x10000000, 0x1103fefc, 0x004),
    ('wrap_to_zero', 0x00000001, 0xfffffefc, 0x00000000, 0x055),
    ('signed_cross', 0x00000001, 0x7ffffffc, 0x80000100, 0x894),
    ('carry_only_vs_overflow', 0x0000ffff, 0xff000000, 0x0003fefc, 0x005),
    ('mixed_bytes',  0x12348001, 0x13579bdf, 0x13d99ce3, 0x010),
]


def fixture():
    cases = []
    for name, slot, base, result, flags in ANSWERS:
        index = slot % 65536
        delta = (index << 8) + (index << 2)
        carry, address = divmod(base + delta, 1 << 32)
        bits = (carry, (address % 256).bit_count() % 2 == 0, base % 16 + delta % 16 >= 16,
                address == 0, address >= 2**31, base < 2**31 <= base + delta)
        mask = sum(int(v) << k for v, k in zip(bits, (0, 2, 4, 6, 7, 11)))
        require((address, mask) == (result, flags), 'literal KAT disagrees with arithmetic: ' + name)
        cases.append({'id': name, 'slot32': hx(slot), 'base32': hx(base), 'eax': hx(result),
                      'eflags_masked': hx(flags)})
    return {
        'scope': 'synthetic flat LE32 leaf-entry state; address arithmetic only, no result dereference',
        'entry': {'eip': hx(0x62ed90), 'esp': hx(0x12fff8), 'ecx': hx(0xa56988), 'eax': 'slot32',
                  'edx': hx(0x33333333), 'ebx': hx(0x44444444), 'ebp': hx(0x55555555),
                  'esi': hx(0x66666666), 'edi': hx(0x77777777), 'eflags': hx(0x202)},
        'memory_u32le': {hx(0x12fff8): hx(0x47edbf), hx(0x12fffc): 'slot32',
                         hx(0xa56988): hx(0xdeadbeef), hx(0xa5698c): 'base32'},
        'architectural_data_reads_va_bits': [[hx(0x12fffc), 16], [hx(0xa5698c), 32], [hx(0x12fff8), 32]],
        'expected': {'eip': hx(0x47edbf), 'esp': hx(0x130000), 'eax': 'per case',
                     'other_gprs': 'unchanged', 'data_writes': [], 'eflags_mask': hx(0x8d5),
                     'flag_order_low_to_high': ['CF', 'PF', 'AF', 'ZF', 'SF', 'OF'],
                     'other_flags': 'unchanged'},
        'cases': cases,
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('repo', type=Path)
    parser.add_argument('integer_pilot_export', type=Path)
    parser.add_argument('output_json', type=Path)
    args = parser.parse_args()
    answers = fixture()
    evidence = static_evidence(args.repo, args.integer_pilot_export, answers['cases'])
    result = {'revision': '913311e027f30ba27b887cb5a66569b8ffe7329d', 'image': IMAGE.as_posix(),
              'sha256': IMAGE_SHA, 'w0': CENSUS.as_posix(), 'static': evidence,
              'known_answers': answers, 'execution': 'NOT_RUN', 'lowering_parity': 'NOT_TESTED'}
    args.output_json.write_bytes((json.dumps(result, indent=2) + '\n').encode('utf-8'))
    print(f"{len(result['static']['regions'])} bounded regions, {len(ANSWERS)} arithmetic answers; no target execution")


if __name__ == '__main__':
    main()
