"""Standalone synthetic records and stack snapshots. Does not execute any C++ or guest data."""
import copy
from dataclasses import replace
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
from x87_shapes import Rejected, StackImage, check_address, check_before, check_transition, emit_candidate, validate

PC = 0x1000


def reg(offset, n=4): return ['register', offset, n]
def k(value): return ['const', value, 4]
def tmp(offset, n): return ['unique', offset, n]
def ram(offset, n): return ['ram', offset, n]
def st(i): return reg(0x1100 + 0x10*i, 10)
def op(name, dest, *src): return [name, dest, list(src)]
def cp(dest, src): return op('COPY', dest, src)


def synthetic(name, encoding, width=0, *, prefix=(), pointer=None, absolute=None):
    data = bytes.fromhex(encoding)
    ops = [*prefix, cp(reg(0x10ac), k(PC))]
    hold, value = tmp(0x40, 10), tmp(0xc0, width)
    if name == 'FSTP':
        out = value if absolute is None else ram(absolute, width)
        ops.append(op('FLOAT2FLOAT', out, st(0)))
        if absolute is None:
            ops.append(op('STORE', None, k(417), pointer, value))
        ops.extend(cp(st(i-1), st(i)) for i in range(1, 8))
    else:
        ops.append(cp(hold, st(7)) if name == 'FLD' else op('INT2FLOAT', hold, k(int(name == 'FLD1'))))
        ops.extend(cp(st(i+1), st(i)) for i in reversed(range(7)))
        ops.append(cp(st(0), hold))
        if name == 'FLD':
            src = ram(absolute, width) if absolute is not None else value
            if absolute is None:
                ops.append(op('LOAD', src, k(417), pointer))
            ops.append(op('FLOAT2FLOAT', st(0), src))
    return [PC, len(data), name, ops], data


def fixtures():
    # Non-SIB disp32, direct disp32, SIB with signed disp8 and base/scale/index.
    addr, scaled, ptr = tmp(0x100, 4), tmp(0x110, 4), tmp(0x120, 4)
    indexed = [op('INT_ADD', addr, k(0xfffffffc), reg(24)),
               op('INT_MULT', scaled, reg(4), k(4)), op('INT_ADD', ptr, addr, scaled)]
    return {
        'fldz': synthetic('FLDZ', 'd9 ee'), 'fld1': synthetic('FLD1', 'd9 e8'),
        'fld_m32': synthetic('FLD', 'd9 05 01 20 00 00', 4, absolute=0x2001),
        'fld_m64': synthetic('FLD', 'dd 81 f0 fc ff ff', 8,
                             prefix=[op('INT_ADD', addr, reg(4), k(0xfffffcf0))], pointer=addr),
        'fstp_m32': synthetic('FSTP', 'd9 1c 24', 4, pointer=reg(16)),
        'fstp_m64': synthetic('FSTP', 'dd 5c 8e fc', 8, prefix=indexed, pointer=ptr),
    }


def checked(pair):
    return validate(*pair, ram_id=417)


def image(top, tags, physical):
    return StackImage(top, tags, 0x20 | (top << 11), tuple(physical[(top+i) % 8] for i in range(8)))


class ShapesTest(unittest.TestCase):
    def test_six_distinct_candidates_and_origins(self):
        origins = {'fldz': (0, 1, None), 'fld1': (0, 1, None), 'fld_m32': (0, 10, 10),
                   'fld_m64': (1, 12, 11), 'fstp_m32': (0, 1, 2), 'fstp_m64': (3, 4, 5)}
        for form, pair in fixtures().items():
            p = checked(pair)
            self.assertEqual((p.form, p.implemented, p.fip_op, p.convert_op, p.memory_op),
                             (form, False, *origins[form]))
            self.assertEqual((p.delta, p.st_read), (-1, 1) if form.startswith('fstp') else (1, 0))

    def test_deleted_reordered_extra_or_miswired_ops_rejected(self):
        for _, (record, encoding) in fixtures().items():
            ops = record[3]
            for i, item in enumerate(ops):
                bads = [ops[:i] + ops[i+1:], ops[:i] + [item, item] + ops[i+1:]]
                if i:
                    bads.append(ops[:i-1] + [item, ops[i-1]] + ops[i+1:])
                # Bump each used byte offset individually: no approximated widths or untracked edges.
                for j in range(-int(item[1] is not None), len(item[2])):
                    bad = copy.deepcopy(item)
                    node = bad[1] if j == -1 else bad[2][j]
                    node[1] += 1
                    bads.append(ops[:i] + [bad] + ops[i+1:])
                for bad in bads:
                    with self.assertRaises(Rejected):
                        checked(([*record[:3], bad], encoding))

    def test_no_alias_no_spurious_effect_no_boolean_width(self):
        r, data = fixtures()['fld_m64']
        bad = copy.deepcopy(r)
        for item in bad[3]:
            for n in [item[1], *item[2]]:
                if n is not None and n[:2] == ['unique', 0xc0]: n[1] = 0x49
        with self.assertRaises(Rejected): checked((bad, data))
        for addr in (-1, True, 0xfffffffb):
            with self.assertRaises(Rejected): checked(([addr, *r[1:]], data))
        lit, encoding = fixtures()['fld1']
        bad = copy.deepcopy(lit); bad[3][1][2][0][1] = True
        with self.assertRaises(Rejected): checked((bad, encoding))
        bad = copy.deepcopy(lit); bad[3][2][2][0][2] = 8
        with self.assertRaises(Rejected): checked((bad, encoding))
        with self.assertRaises(Rejected): checked(([*lit[:3], [*lit[3], cp(reg(0x200, 1), k(0))]], encoding))
        with self.assertRaises(Rejected): validate(lit, encoding, ram_id=1)

    def test_modrm_sib_displacement_bytes_must_match(self):
        r, data = fixtures()['fstp_m64']
        for hexcode in ('d9 5c 8e fc', 'dd 44 8e fc', 'dd 5c 86 fc', 'dd 5c ce fc',
                        'dd 5c 8f fc', 'dd 5c 8e 7c', '64 dd 5c 8e fc', '67 dd 5c 8e fc',
                        'dd 5c 8e', 'dd 5c 8e fc 00', 'dd c0', 'd9 1d fc ff ff ff'):
            changed = bytes.fromhex(hexcode)
            with self.assertRaises(Rejected): checked(([r[0], len(changed), *r[2:]], changed))
        # Truncating the u32 transfer is never a substitute for a page or range check.
        for width, opcode in ((4, 'd9'), (8, 'dd')):
            for name, modrm in (('FLD', '05'), ('FSTP', '1d')):
                good = (1 << 32) - width
                for off in (good, good + 1):
                    pair = synthetic(name, f'{opcode} {modrm} ' + off.to_bytes(4, 'little').hex(),
                                     width, absolute=off)
                    if off == good:
                        p = checked(pair)
                        self.assertEqual(check_address(p, gprs={}, pages={0xfffff000: 3}), good)
                    else:
                        with self.assertRaises(Rejected): checked(pair)
        p = checked((r, data)); good = {4: 0x40000000, 24: 0x1000}
        self.assertEqual(check_address(p, gprs=good, pages={0: 2, 0x1000: 3}), 0xffc)
        for pages in ({0: 2}, {0: 1, 0x1000: 2}, {0: 2, 0x1000: 1}, {0: True, 0x1000: 3}):
            with self.assertRaises(Rejected): check_address(p, gprs=good, pages=pages)
        with self.assertRaises(Rejected): check_address(p, gprs={4: 0, 24: 0}, pages={0xfffff000: 3, 0: 3})
        with self.assertRaises(Rejected): check_address(p, gprs={24: 0x1000}, pages={0: 2, 0x1000: 2})

    def test_addressing_edge_forms(self):
        a, b = tmp(0x100, 4), tmp(0x110, 4)
        # No base; disp32 + index*8. EBP needs disp8=0; direct-register variant is valid.
        indexed = synthetic('FLD', 'dd 04 d5 02 00 00 00', 8,
                            prefix=[op('INT_MULT', a, reg(8), k(8)), op('INT_ADD', b, k(2), a)], pointer=b)
        self.assertEqual(check_address(checked(indexed), gprs={8: 2}, pages={0: 1}), 18)
        with self.assertRaises(Rejected): check_address(checked(indexed), gprs={8: 2}, pages={0: 2})
        base_index = synthetic('FLD', 'd9 44 0e 00', 4,
                               prefix=[op('INT_ADD', a, reg(24), reg(4))], pointer=a)
        self.assertEqual(check_address(checked(base_index), gprs={24: 4096, 4: 17}, pages={4096: 1}), 4113)
        no_base = synthetic('FLD', 'dd 04 4d 00 00 00 00', 8,
                            prefix=[op('INT_MULT', a, reg(4), k(2))], pointer=a)
        self.assertEqual(check_address(checked(no_base), gprs={4: 513}, pages={0: 1}), 1026)
        ebp = synthetic('FLD', 'd9 45 00', 4, pointer=reg(20))
        self.assertEqual(check_address(checked(ebp), gprs={20: 0x6000}, pages={0x6000: 1}), 0x6000)
        sib = synthetic('FLD', 'd9 44 24 80', 4,
                        prefix=[op('INT_ADD', a, k(0xffffff80), reg(16))], pointer=a)
        self.assertEqual(checked(sib).ea.disp, 0xffffff80)
        with self.assertRaises(Rejected): check_address(checked(sib), gprs={16: 127}, pages={0xfffff000: 1})
        self.assertEqual(check_address(checked(sib), gprs={16: 128}, pages={0: 1}), 0)
        with self.assertRaises(Rejected): checked((sib[0], bytes.fromhex('d9 44 64 80')))

    def test_compressed_selector_needs_exact_sidecar(self):
        r, data = fixtures()['fstp_m64']; r = copy.deepcopy(r)
        store = r[3][5]; store[2][0] = ['space', 'ram', 0]
        self.assertEqual(validate(r, data, ram_id=417, selector_widths=b'\x04').form, 'fstp_m64')
        for side in (None, b'', b'\x08', b'\x04\x04'):
            with self.assertRaises(Rejected): validate(r, data, ram_id=417, selector_widths=side)
        for node in (['space', 'other', 0], ['space', 'ram', False], k(417)):
            store[2][0] = node
            with self.assertRaises(Rejected): validate(r, data, ram_id=417, selector_widths=b'\x04')
        for node in (['const', 417, 8], k(416)):
            store[2][0] = node
            with self.assertRaises(Rejected): validate(r, data, ram_id=417)

    def test_all_top_tags_from_physical_model(self):
        ps = [checked(pair) for pair in fixtures().values()]
        physical = tuple(bytes(range(i*10, i*10+10)) for i in range(8))
        one = bytes.fromhex('0000000000000080ff3f')
        neg1_5 = bytes.fromhex('00000000000000c0ffbf')
        for t in range(8):
            for tags in range(256):
                old = image(t, tags, physical)
                for p in ps:
                    push = p.delta > 0
                    affected = (t+7) % 8 if push else t
                    if bool(tags & 1 << affected) == push:
                        with self.assertRaises(Rejected): check_before(p, old)
                        continue
                    new = list(physical); payload = None
                    if push:
                        new[affected] = {'fldz': bytes(10), 'fld1': one, 'fld_m32': neg1_5, 'fld_m64': neg1_5}[p.form]
                        payload = {'fld_m32': 0xbfc00000, 'fld_m64': 0xbff8000000000000}.get(p.form)
                    after = image((t + (7 if push else 1)) % 8, tags ^ (1 << affected), new)
                    raw = after.lanes if push else (*after.lanes[:7], physical[(t+7) % 8])
                    check_transition(p, old, after, source_bits=payload, raw_lanes=raw)

    def test_stale_lanes_are_not_dont_care(self):
        p = checked(fixtures()['fstp_m64'])
        phys = [bytes([i]) * 10 for i in range(8)]
        old = image(7, 0x80, phys); after = image(0, 0, phys)
        raw = [*after.lanes[:7], phys[6]]
        for i in range(8):
            wrong = list(after.lanes); wrong[i] = bytes.fromhex('ff' * 10)
            with self.assertRaises(Rejected): check_transition(p, old, replace(after, lanes=tuple(wrong)), raw_lanes=raw)
            wrong = raw.copy(); wrong[i] = bytes.fromhex('ff' * 10)
            with self.assertRaises(Rejected): check_transition(p, old, after, raw_lanes=wrong)
        for wrong in (replace(after, occupied=128), replace(after, lanes=tuple(raw)), replace(after, fsw=0x3800),
                      replace(after, top=1, fsw=0x800)):
            with self.assertRaises(Rejected): check_transition(p, old, wrong)
        with self.assertRaises(Rejected): check_transition(p, old, after, raw_lanes=after.lanes)
        for wrong in (replace(old, occupied=0x100), replace(old, occupied=True), replace(old, top=8),
                      replace(old, fsw=0), replace(old, lanes=(b'',)*8)):
            with self.assertRaises(Rejected): check_before(p, wrong)

    def test_signed_zero_and_width_and_source_lane(self):
        phys = [b'X'*10] * 8; old = image(0, 0x40, phys)
        for name, sign, inf in (('fld_m32', 1 << 31, 0x7f800000), ('fld_m64', 1 << 63, 0x7ff0000000000000)):
            p = checked(fixtures()[name]); phys2 = phys.copy(); phys2[7] = b'\0'*9 + b'\x80'
            after = image(7, 0xc0, phys2)
            check_transition(p, old, after, source_bits=sign)
            for x in (0, None, True, 1, inf, inf+1, sign*2):
                with self.assertRaises(Rejected): check_transition(p, old, after, source_bits=x)
            wrong = list(after.lanes); wrong[5] = b'\0'*10
            with self.assertRaises(Rejected): check_transition(p, old, replace(after, lanes=wrong), source_bits=sign)

    def test_emitter_preserves_failure_result_and_operand_origins(self):
        emitted = emit_candidate(*fixtures()['fstp_m64'], ram_id=417)
        self.assertEqual(emitted, (
            'constexpr pcode::Insn insn{0x00001000u, 4u};',
            'const pcode::u32 ea = pcode::u32{0xfffffffcu} + static_cast<pcode::u32>(s.reg(24u, 4u)) + '
            'static_cast<pcode::u32>(s.reg(4u, 4u)) * pcode::u32{4u};',
            'return host.fstp_m64(insn, pcode::u16{3u}, pcode::u16{4u}, pcode::u16{5u}, ea);'))
        r, _ = fixtures()['fldz']
        with self.assertRaises(Rejected): emit_candidate(r, bytes.fromhex('d9e8'), ram_id=417)


if __name__ == '__main__':
    if sys.argv[1:] == ['--examples']:
        for form, pair in fixtures().items():
            print('// Synthetic ' + form)
            print(*emit_candidate(*pair, ram_id=417), sep='\n')
    else:
        unittest.main()
