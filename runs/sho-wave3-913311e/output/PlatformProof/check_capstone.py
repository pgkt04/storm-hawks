"""Recheck sites.tsv against image bytes with Capstone; shares no code or listing data with checkpoint_join.py."""
import csv
from pathlib import Path
import sys

from capstone import CS_ARCH_X86, CS_GRP_CALL, CS_GRP_INT, CS_GRP_JUMP, CS_GRP_RET, CS_MODE_32, Cs
from capstone.x86 import X86_OP_IMM

image = Path(sys.argv[1]).read_bytes()
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True
FLOW = {CS_GRP_CALL, CS_GRP_JUMP, CS_GRP_RET, CS_GRP_INT}
walked = targets = bad = 0
with open(sys.argv[2], encoding='utf-8', newline='') as f:
    for r in csv.DictReader(f, delimiter='\t'):
        if r['flow_relation'] not in ('exact', 'next_contiguous'):
            continue
        va = int(r['site'].split(':')[1], 16)
        for steps, ins in enumerate(md.disasm(image[va - 0x400000:va - 0x400000 + 4096], va)):
            if FLOW & set(ins.groups):
                break
        walked += 1
        ok = (f'{ins.address:08x}', str(steps)) == (r['flow_site'], r['steps'])
        if ins.operands and ins.operands[0].type == X86_OP_IMM and not CS_GRP_RET in ins.groups:
            targets += 1
            ok = ok and f'{ins.operands[0].imm & 0xffffffff:08x}' in r['targets'].split(',')
        else:
            ok = ok and r['targets'] == '-'
        if not ok:
            bad += 1
            print('MISMATCH', r['site'], r['flow_site'], r['steps'], r['targets'], f'{ins.address:08x}', steps, ins.mnemonic, ins.op_str)
print(f'walked={walked} direct_targets={targets} mismatches={bad}')
sys.exit(bool(bad))
