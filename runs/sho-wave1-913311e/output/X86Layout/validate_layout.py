"""Validate the two W0 pilot slices statically. No guest values, code loading or execution.

python -I -B validate_layout.py --repo REPO --output REPORT.json
Requires Python 3.11+ and Capstone's x86 decoder. Exit 0 is a scoped static result only.
"""
import argparse
from collections import Counter
from copy import deepcopy
from hashlib import file_digest, sha256
from itertools import accumulate
import json
from pathlib import Path
import struct

import capstone as cs
from capstone import x86_const as x86

REV = '913311e027f30ba27b887cb5a66569b8ffe7329d'
EXE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
W0 = Path('runs/sho-wave0-913311e/output')
IDENTITY = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
SLICES = [(0x6027a0, 0x6027a0, 0x6027c3), (0x663370, 0x6634d2, 0x6634f1)]
ST = [f'ST{i}' for i in range(8)]
FIP = 'FPUInstructionPointer'
FP = {'fld', 'fmul', 'faddp', 'fst', 'fstp'}
FLAGS = ('AF', 'CF', 'OF', 'PF', 'SF', 'ZF')
GPRS = {'EAX','ECX','ESP','ESI','EDI'}


class Mismatch(ValueError):
    pass


def require(condition, reason):
    if not condition:
        raise Mismatch(reason)


def digest(b):
    return sha256(b).hexdigest()


def extract(repo, hashes):
    """Hash the pinned file; do not map it. Translate only initialized executable .text."""
    with (repo / EXE).open('rb') as f:
        hashes[EXE.as_posix()] = file_digest(f, 'sha256').hexdigest()
        require(hashes[EXE.as_posix()] == IDENTITY, 'PE identity')
        def take(off, n):
            f.seek(off)
            b = f.read(n)
            require(len(b) == n, 'short PE read')
            return b
        require(take(0, 2) == b'MZ', 'MZ signature')
        pe, = struct.unpack('<I', take(0x3c, 4))
        hdr = take(pe, 24)
        require(hdr[:4] == b'PE\0\0', 'NT signature')
        machine, count = struct.unpack_from('<HH', hdr, 4)
        opt, = struct.unpack_from('<H', hdr, 20)
        h = take(pe + 24, opt)
        base, = struct.unpack_from('<I', h, 28)
        require((machine, h[:2], base) == (0x14c, b'\x0b\x01', 0x400000), 'i386 PE32 base')
        sections = [take(pe + 24 + opt + 40*i, 40) for i in range(count)]
        text, = [s for s in sections if s[:8].rstrip(b'\0') == b'.text']
        virt, rva, raw, fp = struct.unpack_from('<IIII', text, 8)
        require(struct.unpack_from('<I', text, 36)[0] & 0x20000000, 'nonexecutable .text')
        images = {}
        for _, a, b in SLICES:
            lo = a - base - rva
            require(0 <= lo < lo+b-a <= min(raw, virt), 'not file-backed .text')
            images[a] = fp+lo, take(fp+lo, b-a)
        return images


def register_layout(rows):
    # Ghidra x86:LE:32 register-space offsets, NOT guest memory addresses.
    expected = {i*4: (n, 4) for i, n in enumerate(('EAX','ECX','EDX','EBX','ESP','EBP','ESI','EDI'))
                if n in GPRS}
    expected.update({0x200+i: (n, 1) for i,n in ((0,'CF'),(2,'PF'),(6,'ZF'),(7,'SF'),(11,'OF'))})
    expected.update({0x1100+16*i:(n,10) for i,n in enumerate(ST)})
    expected.update({0x284: ('EIP',4), 0x10ac: (FIP,4)})
    got = {}
    for name, address, width in rows:
        space, off = address.split(':')
        off = int(off, 16)
        require(space == 'register' and off not in got, 'register map space/alias')
        got[off] = (name, width)
    require(got == expected, 'register map name/offset/extent')
    return got


def expression(op, *args):
    # Structural equality of local use-def trees, not an arithmetic evaluator.
    if op in {'INT_ADD','INT_CARRY','INT_SCARRY','INT_EQUAL','INT_AND'}:
        args = sorted(args, key=repr)
    return (op, *args)


def node(v, regs, index):
    require(isinstance(v, list) and len(v) == 3, 'malformed varnode')
    space, off, width = v
    off = int(off, 16)
    require(type(width) is int and width in (1,4,8,10) and off >= 0, 'varnode extent')
    if space == 'register':
        require(regs.get(off, (None,None))[1] == width, 'register varnode extent')
    elif space == 'const':
        require(off.bit_length() <= 8*width, 'constant outside encoded width')
    elif space in {'unique','ram'}:
        require(off + width <= 1<<32, 'varnode address wrap')
    else:
        raise Mismatch('unknown varnode space')
    key = space, off, width
    if key not in index:
        index[key] = len(index)
    return key


def ir(ins, regs, index):
    """Build local reaching definitions only; no inputs or state carried between instructions."""
    defs, reads, writes, actions, final, locations = {}, set(), set(), [], {}, []
    live_ins = set()
    for row in ins['ops']:
        op = row['op']
        ns = [node(v, regs, index) for v in row['inputs']]
        out = None if row['out'] is None else node(row['out'], regs, index)
        ws = [n[2] for n in ns]
        dest_width = None if out is None else out[2]
        args = []
        for k in ns:
            space, off, width = k
            require(space != 'unique' or k in defs, 'uninitialized unique use')
            if space == 'register':
                val = defs.get(k, regs[off][0])
                if k not in defs:
                    live_ins.add(val)
            elif space == 'unique':
                val = defs[k]
            elif space == 'ram':
                require(op == 'CALL', 'unexpected direct ram operand')
                val = ('target', off)
            else:
                val = off
            args.append(val)
            reads.add(index[k])
        if op in ('LOAD','STORE'):
            require(row.get('space') == 'ram' and ns[0][:2] == ('const',0x1a1) and ws[0] in (4,8)
                    and ws[1] == 4, 'RAM space selector/address width')
            if op == 'LOAD':
                require(len(ns) == 2 and dest_width == 4, 'LOAD width or arity')
                val = ('read',dest_width,args[1])
            else:
                require(len(ns) == 3 and out is None and ws[2] == 4, 'STORE width or arity')
                val = ('write',ws[2],args[1],args[2])
            actions.append(val)
        elif op in ('CALL','RETURN'):
            require(ws == [4] and out is None, 'control width')
            actions.append((op,args[0]))
        elif op == 'COPY':
            require(ws == [dest_width], 'COPY width')
            val = args[0]
        elif op == 'FLOAT2FLOAT':
            require(len(ns) == 1 and (ws[0],dest_width) in ((4,10),(10,4)), 'FP conversion width')
            val = (op,ws[0],dest_width,args[0])
        elif op in ('FLOAT_MULT','FLOAT_ADD','INT_ADD','INT_SUB','INT_AND','INT_CARRY','INT_SCARRY','INT_SLESS','INT_EQUAL','POPCOUNT'):
            if op == 'POPCOUNT':
                valid = ws == [4] and dest_width == 1
            else:
                valid = len(ws) == 2 and ws[0] == ws[1]
                if op in ('INT_CARRY','INT_SCARRY','INT_SLESS','INT_EQUAL'):
                    valid = valid and dest_width == 1
                else:
                    valid = valid and dest_width == ws[0] and (not op.startswith('FLOAT') or ws[0] == 10)
            require(valid, 'operator width/arity')
            val = expression(op,*args)
        else:
            raise Mismatch('unsupported op '+op)
        if out is not None:
            require(out[0] in ('unique','register'), 'unsupported destination')
            defs[out] = val
            writes.add(index[out])
            if out[0] == 'register':
                final[regs[out[1]][0]] = val
        locations.append([op,[index[k] for k in ns],None if out is None else index[out]])
    temps = sorted((off,off+size) for space,off,size in defs if space == 'unique')
    require(all(left[1] <= right[0] for left,right in zip(temps,temps[1:])), 'overlapping unique extents')
    return final, actions, reads, writes, locations, live_ins


def expected(i):
    """Independent local effects for the observed x86 forms, normal completion only.

    STn are logical slots. The tested raw-IR representation shifts them, not physical x87 registers.
    """
    m, ops = i.mnemonic, i.operands
    out, events = {}, []
    sp = 'ESP'
    ex = expression
    def reg(op):
        require(op.type == x86.X86_OP_REG, 'expected register')
        return i.reg_name(op.reg).upper()
    def imm(op):
        require(op.type == x86.X86_OP_IMM, 'expected immediate')
        return op.imm
    def addr(op):
        require(op.type == x86.X86_OP_MEM and op.size == 4 and not op.mem.index and not op.mem.segment, 'expected flat base+disp m32')
        r = i.reg_name(op.mem.base).upper()
        return ex('INT_ADD',r,op.mem.disp) if op.mem.disp else r
    def load(a):
        val = ('read',4,a)
        events.append(val)
        return val
    stack = depth = 0
    if m == 'mov':
        out[reg(ops[0])] = reg(ops[1]) if ops[1].type == x86.X86_OP_REG else load(addr(ops[1]))
    elif m == 'lea':
        out[reg(ops[0])] = addr(ops[1])
    elif m in ('push','call'):
        stack = -4
        out[sp] = ex('INT_SUB',sp,4)
        events.append(('write',4,out[sp],reg(ops[0]) if m=='push' else i.address+i.size))
        if m == 'call':
            events.append(('CALL',('target',imm(ops[0]))))
    elif m == 'pop':
        stack = 4
        out[reg(ops[0])] = load(sp)
        out[sp] = ex('INT_ADD',sp,4)
    elif m == 'ret':
        n = imm(ops[0])
        stack = 4+n
        out['EIP'] = load(sp)
        out[sp] = ex('INT_ADD',ex('INT_ADD',sp,4),n)
        events.append(('RETURN',out['EIP']))
    elif m == 'add':
        r, n = reg(ops[0]), imm(ops[1])
        require(r == sp, 'ADD not stack adjustment')
        stack = n
        out[r] = v = ex('INT_ADD',r,n)
        out.update(CF=ex('INT_CARRY',r,n),OF=ex('INT_SCARRY',r,n),SF=ex('INT_SLESS',v,0),ZF=ex('INT_EQUAL',v,0),
                   PF=ex('INT_EQUAL',ex('INT_AND',ex('POPCOUNT',ex('INT_AND',v,255)),1),0))
        # AF is intentionally audited as a representation gap, never assumed preserved.
    elif m in FP:
        out[FIP] = i.address
        if m in ('fld','fmul'):
            val = ('FLOAT2FLOAT',4,10,load(addr(ops[0])))
            if m == 'fld':
                out[ST[0]] = val
                out.update(zip(ST[1:],ST[:-1]))
                depth = 1
            else:
                out[ST[0]] = ex('FLOAT_MULT',ST[0],val)
        elif m == 'faddp':
            require(i.bytes == b'\xde\xc1', 'expected FADDP ST(1),ST(0)')
            out[ST[0]] = ex('FLOAT_ADD',ST[0],ST[1])
            out.update(zip(ST[1:7],ST[2:]))
            depth = -1
        else:
            # Capstone 6 reports READ on these four stores. Verify raw D9 /2,/3 memory forms.
            b = i.bytes
            require(b[0] == 0xd9 and b[1] >> 6 != 3 and (b[1] >> 3 & 7) == (2 if m=='fst' else 3), 'x87 store encoding')
            events.append(('write',4,addr(ops[0]),('FLOAT2FLOAT',10,4,ST[0])))
            if m == 'fstp':
                out.update(zip(ST[:7],ST[1:]))
                depth = -1
    else:
        raise Mismatch('unsupported instruction '+m)
    return out, events, stack, depth


def validate(pilot, register_rows, images):
    regs = register_layout(register_rows)
    md = cs.Cs(cs.CS_ARCH_X86, cs.CS_MODE_32)
    md.detail = True
    index, result = {}, []
    meta = pilot['input']
    require((meta['sha256'],int(meta['imageBase'],16),meta['language'],meta['compiler']) ==
            (IDENTITY,0x400000,'x86:LE:32:default','windows'), 'pilot target')
    require(len(pilot['units']) == len(SLICES), 'unit count')
    for (fn,a,b), unit in zip(SLICES,pilot['units']):
        file_offset, raw = images[a]
        require((int(unit['function_va'],16),int(unit['start'],16),int(unit['end_exclusive'],16)) == (fn,a,b), 'unit extent')
        require(digest(raw) == unit['sha256'], 'unit byte hash')
        insns = list(md.disasm(raw, a))  # decode the entire slice independently of exported lengths
        require(sum(i.size for i in insns) == b-a and len(insns) == len(unit['instructions']), 'instruction coverage')
        records = []
        for i,w in zip(insns, unit['instructions']):
            try:
                require((i.address,i.size,i.mnemonic.upper()) == (int(w['va'],16),w['bytes'],w['mnemonic']), 'instruction extent/mnemonic')
                require(digest(i.bytes) == w['sha256'], 'instruction byte hash')
                final, ops, rr, ww, sites, live_ins = ir(w,regs,index)
                wanted, actions, esp, d = expected(i)
                require(ops == actions, 'ordered memory/control effects')
                require(final == wanted, 'register/stack use-def roots')
                gp_read,gp_write = ({i.reg_name(r).upper() for r in rs} & GPRS for rs in i.regs_access())
                require(live_ins & GPRS == gp_read and set(final) & GPRS == gp_write, 'decoded GPR read/write sets')
            except Mismatch as err:
                raise Mismatch(f'{i.address:#x}: {err}') from err
            r = {'va': [hex(i.address),hex(i.address+i.size)], 'file_offset': hex(file_offset+i.address-a),
                 'mnemonic': i.mnemonic, 'operands': i.op_str, 'sha256': w['sha256'],
                 'ordered_ir_memory_control': ops, 'ir_register_writes': sorted(final),
                 'ir_register_reads_before_definition': sorted(live_ins),
                 'decoded_gpr_read':sorted(gp_read),'decoded_gpr_write':sorted(gp_write),
                 'ir_read_ids':sorted(rr),'ir_write_ids':sorted(ww),'ir_ops':sites,
                 'normal_esp_delta_instruction_only':esp,'normal_x87_depth_delta_instruction_only':d}
            if i.mnemonic in FP:
                r['fp_gaps'] = ['status_and_exceptions','tags_and_top','environment_beyond_fip']
                if i.mnemonic != 'fld':
                    r['fp_gaps'].append('rounding_control')
                if i.mnemonic in ('fmul','faddp'):
                    r['fp_gaps'].append('precision_control')
            if i.mnemonic in ('fst','fstp'):
                r['capstone_mem_access_mask'] = i.operands[0].access
                r['verified_modrm_reg'] = i.bytes[1] >> 3 & 7
            if i.mnemonic == 'add':
                defined = [n for n in FLAGS if i.eflags & getattr(x86,'X86_EFLAGS_MODIFY_'+n)]
                require(defined == list(FLAGS), 'decoded ADD flag effects')
                r['defined_flag_writes_missing_from_ir'] = sorted(set(defined)-set(final))
                if 'AF' in r['defined_flag_writes_missing_from_ir'] and not (i.operands[1].imm & 15):
                    r['architectural_AF_on_completion'] = 0  # bit 3 cannot carry on addition of a zero low nibble
            records.append(r)
        result.append({'function_va':hex(fn),'va':[hex(a),hex(b)],'file_range':[hex(file_offset),hex(file_offset+b-a)],
                       'sha256':unit['sha256'],'instructions':records})
    # The CALL must compose ONLY with the leaf whose normal RET 4 has been checked.
    caller = result[1]['instructions']
    require([e[-1] for r in caller for e in r['ordered_ir_memory_control'] if e[0]=='CALL'] == [('target',SLICES[0][0])], 'call composition')
    nodes = []
    for space,off,width in index:
        row = {'space':space,'size':width}
        if space == 'const':
            row['unsigned_value'] = hex(off)  # not a memory extent
        else:
            row['extent'] = [hex(off),hex(off+width)]
        if space == 'register':
            row['register'] = regs[off][0]
        nodes.append(row)
    return result,nodes


def controls(pilot, regs, images):
    # Mutate inert JSON copies; run exactly the production checks, requiring the intended failure.
    def change(rows, path, value):
        for k in path[:-1]: rows = rows[k]
        rows[path[-1]] = value
    cases = [
        ('instruction_boundary', 0,0, ['bytes'], 3, 'instruction extent/mnemonic'),
        ('wrong_byte_digest', 0,1, ['sha256'], '0'*64, 'instruction byte hash'),
        ('ST7_starts_in_padding', 0,1,['ops',3,'out',1], '0x116f', 'register varnode extent'),
        ('FLD_wrong_lane_same_width', 0,1,['ops',0,'inputs',1,1], '0x8', 'ordered memory/control effects'),
        ('RET_drops_cleanup', 0,12,['ops',2,'inputs',1,1], '0x0', 'register/stack use-def roots'),
        ('FSTP_loses_pop_preserves_store', 1,7, ['ops'], pilot['units'][1]['instructions'][7]['ops'][:4], 'register/stack use-def roots'),
        ('wrong_direct_callee', 1,3,['ops',2,'inputs',0,1], '0x6027a4', 'ordered memory/control effects'),
        ('extraneous_unused_GPR_input', 0,0, ['ops'], [
            {'op':'COPY','out':['unique','0x2000',4],'inputs':[['register','0x18',4]]},
            *pilot['units'][0]['instructions'][0]['ops']], 'decoded GPR read/write sets'),
    ]
    result = []
    for label,u,i,path,value,reason in cases:
        copy = deepcopy(pilot)
        row = copy['units'][u]['instructions'][i]
        change(row,path,value)
        try:
            validate(copy,regs,images)
        except Mismatch as err:
            require(str(err)==row['va']+': '+reason, f'{label}: wrong rejection: {err}')
            result.append({'control':label,'result':'REJECTED','reason':str(err)})
        else:
            raise Mismatch(label+': accepted negative control')
    return result


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--repo', type=Path, required=True)
    p.add_argument('--output', type=Path, required=True)
    args = p.parse_args()
    hashes = {}
    out = {'schema':'w0-x86-layout-v1','revision':REV,'capstone':cs.__version__,'inputs':hashes,
           'expected_exe_sha256':IDENTITY,'execution':'NOT_RUN','equivalence':'NOT_ESTABLISHED'}
    def document(name):
        path = W0/name
        data = (args.repo/path).read_bytes()
        hashes[path.as_posix()] = digest(data)
        return json.loads(data)
    try:
        images = extract(args.repo, hashes)
        pilot, regs = document('x87-static-pilot.json'), document('x87-registers.json')
        units,nodes = validate(pilot,regs,images)
        negative = controls(pilot,regs,images)
    except (KeyError, IndexError, OSError, TypeError, ValueError, struct.error) as err:
        out.update(static_layout='REJECTED',reason=str(err))
    else:
        ins = [i for u in units for i in u['instructions']]
        leaf = units[0]['instructions']
        fp_heights = list(accumulate(i['normal_x87_depth_delta_instruction_only'] for i in leaf))
        out.update(static_layout='VERIFIED_FOR_PINNED_SLICES', instruction_count=len(ins),
                   pcode_op_counts=dict(Counter(op for i in ins for op,_,_ in i['ir_ops'])),
                   varnodes=nodes,units=units,negative_controls=negative,
                   conventions={'extents':'half-open; register and unique offsets are not guest memory; unique defs are instruction-local',
                   'ir_ops':'[opcode, input varnode ids, output id or null]; const selector on LOAD/STORE identifies ram, not a read or data width',
                   'ram_target':'direct CALL code reference, not a read from the target dword',
                   'read_write_ids':'syntactic operand roles, not architectural live-ins or memory dirty sets',
                   'normal':'valid mapped flat memory, sufficient x87 stack capacity, normal completion only'},
                   abi={'leaf':{'entry_arg_pointer':'[ESP+4] -> EAX','second_operand_pointer':'ECX','return':'logical ST0',
                   'return_target':'[entry ESP]','esp_delta':sum(i['normal_esp_delta_instruction_only'] for i in units[0]['instructions']),
                   'depth_delta':fp_heights[-1], 'peak_extra_logical_slots':max(fp_heights),
                   'prototype':'UNKNOWN: compatible with callee-clean thiscall-like use'},
                   'interior_case':{'base':'S = ESP at 0x6634d2; not a normal function entry',
                   'call':'ECX=ESI, pushed pointer S+8 at S-4, return 0x6634de at S-8; callee RET 4 restores S',
                   'writes':'m32 [ESI + 0,4,8,12] in that order; final store pops',
                   'outer_return':'ESI restored from [S], EDI from [S+4], EIP from [S+0x18], final ESP S+0x20',
                   'combined_depth_delta':sum(i['normal_x87_depth_delta_instruction_only'] for i in ins),
                   'combined_esp_delta':sum(i['normal_esp_delta_instruction_only'] for i in ins)}},
                   open_obligations=['x87 precision, rounding, exceptions, TOP/tags, status, environment beyond explicit FIP',
                   'ADD ESP,0x10 must clear AF; the raw IR does not write it. Fetch/fall-through and CALL/RETURN need explicit control-flow treatment',
                   'segmentation, address mapping, invalid stack/memory and fault ordering; real live-in state and source prototype',
                   'generated code and numeric/native parity not validated'])
    args.output.write_text(json.dumps(out,indent=2)+'\n',encoding='utf-8',newline='\n')
    print(out['static_layout'],out.get('reason',''))
    return int(out['static_layout']=='REJECTED')


if __name__ == '__main__':
    raise SystemExit(main())
