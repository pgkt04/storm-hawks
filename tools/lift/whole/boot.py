"""Strictly bounded x87 templates and image overlays for the guest-only client."""
import csv
import hashlib
import io
import json
from pathlib import Path

import thread_view
import tls_shape
import x87_shapes
from emit import BASE, TEXT, Refuse, constant, require


COMMANDS = Path(__file__).resolve().parents[3] / 'runs/sho-bringup-913311e/output/CommandLine'
DEFAULT_SPACE = 'saharr_test_2'
PROFILES = {
    DEFAULT_SPACE: '42213179e318a8b39c4c6a09930e5292ce3ebe7e768ab447ef8ae5cedfb16001',
    'cave_track': '405ef4c2bb2ddc249515283bb89df394c1dab908edd2fd687aa256e28fb41eda',
}
WIDTH_SHA = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
X87 = frozenset({'FLDZ', 'FLD1', 'FLD', 'FSTP', 'FST', 'FILD'})


def command_header(space):
    require(space in PROFILES, 'unapproved command profile')
    raw = (COMMANDS / (space + '.json')).read_bytes()
    require(hashlib.sha256(raw).hexdigest() == PROFILES[space], 'untrusted command fixture')
    plan = json.loads(raw)
    require(plan['fixture'] == 'runs/offline/' + space and plan['launch_clearance'] is False, 'profile mismatch')
    page = plan['page']
    require(plan['winmain_tail'] == '' and len(plan['argv']) == 1 and not plan['environment'], 'command input')
    prefix = bytes.fromhex(page['initial_hex'])
    text = ['#pragma once', '#include "command_guard.hpp"', 'namespace whole::command_fixture {',
            f'inline constexpr auto profile = command_guard::Profile::{space};',
            f'inline constexpr std::array<std::uint8_t,{len(prefix)}> prefix{{']
    for row in range(0, len(prefix), 16):
        text.append('    ' + ', '.join(f'{b:#04x}' for b in prefix[row:row+16]) + ',')
    return ('\n'.join(text + ['};', '}'])+'\n').encode('ascii')


def tls_sites(path, layout):
    raw = path.read_bytes()
    require(hashlib.sha256(raw).hexdigest() == '8210bfd6149b25a54ee90cf6f958171418200c0b07d9ee45e8ebecf69d55ba10',
            'untrusted TLS census')
    result = {}
    for item in csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t'):
        if '-' in (item['w5_owner'], item['adjacent_slot_load'], item['adjacent_index_load']):
            continue
        vector, index, slot = (int(item[k], 16) for k in ('vector_load', 'adjacent_index_load', 'adjacent_slot_load'))
        registers = tuple(tls_shape.REGS.index(item[k]) * 4 for k in ('destination', 'index_reg', 'block_reg'))
        for pc, operation in ((vector, 'vector'), (index, 'index'), (slot, 'slot')):
            require(pc not in result and layout.owner(pc) == int(item['w5_owner'], 16), 'TLS ownership changed')
            result[pc] = operation, registers
    return result


def tls_ops(row, image, widths, site):
    va, size, form, ops = row
    operation, (vector, index, block) = site
    if operation == 'index':
        require(not widths and tls_shape.index_load(row) == index, 'unconfirmed TLS index')
        return [f's.put({index},4,tls_index(s,pc));', 's.retire();']
    require(widths == b'\x04', 'unconfirmed TLS memory selector')
    restored = [[code, out, [tls_shape.RAM, *args[1:]] if code == 'LOAD' and args and args[0] == thread_view.RAM
                 else args] for code, out, args in ops]
    if operation == 'vector':
        field = thread_view.thread_operand(size, form, ops)
        require(field and field.field == thread_view.Field.TLS_VECTOR and field.action == 'read' and
                tls_shape.vector_load(size, form, restored, image[va-BASE:va-BASE+size]) == vector,
                'unconfirmed TLS vector')
        return [f's.put({vector},4,tls_vector(s,pc));', 's.retire();']
    require(operation == 'slot' and tls_shape.indexed_slot_load([va, size, form, restored], vector, index) == block,
            'unconfirmed TLS slot')
    return [f's.put({block},4,tls_block(s,pc,s.reg({vector},4),s.reg({index},4)));', 's.retire();']


def scalar_ops(row, image, widths):
    va, size, form, _ = row
    if form in ('FST', 'FILD'):
        require(type(va) is int and type(size) is int and 2 <= size <= 15 and
                TEXT[0] <= va and va + size <= TEXT[1] and type(image) is bytes, 'x87-memory-extent')
    try:
        plan = x87_shapes.validate(row, image[va-BASE:va-BASE+size], ram_id=x87_shapes.RAM_ID,
                                   selector_widths=widths)
    except x87_shapes.Rejected as error:
        raise Refuse('x87:' + str(error)) from error
    args = [f'Insn{{pc,{size}}}', str(plan.fip_op), str(plan.convert_op)]
    if plan.ea:
        ea = plan.ea
        terms = [constant(ea.disp)]
        if ea.base is not None:
            terms.append(f's.reg({ea.base},4)')
        if ea.index is not None:
            terms.append(f's.reg({ea.index},4)*{ea.scale}')
        args.extend([str(plan.memory_op), 'u32(' + '+'.join(terms) + ')'])
    return [f'const Status status=m.x87.with_memory(m.ram).{plan.form}({",".join(args)});',
            'if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};', 's.retire();']
