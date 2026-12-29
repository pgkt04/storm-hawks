"""Synthetic relocated call and hostile controls. No client file is opened."""
import sys
import unittest
from dataclasses import replace
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import mainargs_site as site

RAM_ID = 77
C = site.Contract(entry=0x10000, end=0x1004b, register=0x10100, destructor=0x10200, exit_thunk=0x10300,
                  exit_slot=0x20004, slot=0x20000, argc=0x31000, argv=0x31008, envp=0x31004, result=0x3100c,
                  startup=0x31010, wildcard=0x31100, newmode=0x31104, table=0x20100)
REG = {n: ['register', v, w] for n, v, w in (
    ('a', 0, 4), ('c', 4, 4), ('s', 16, 4), ('ret', 644, 4), ('CF', 512, 1), ('PF', 514, 1),
    ('ZF', 518, 1), ('SF', 519, 1), ('OF', 523, 1))}


def n(text):
    """Independent P-Code notation: register name, #const, @ram, or uN:width."""
    if text == 'M':
        return ['const', RAM_ID, 4]
    if text in REG:
        return REG[text]
    value, _, width = text[1:].partition(':')
    return [{'#': 'const', '@': 'ram', 'u': 'unique'}[text[0]], int(value, 0), int(width or 4)]


def ir(*lines):
    out = []
    for line in lines:
        name, target, *inputs = line.split()
        out.append([name, None if target == '-' else n(target), [n(v) for v in inputs]])
    return out


def put(value):
    return ir('INT_SUB s s #4', f'STORE - M s {value}')


def flags(value):
    return ir(f'INT_SLESS SF {value} #0', f'INT_EQUAL ZF {value} #0', f'INT_AND u900 {value} #255',
              'POPCOUNT u901:1 u900', 'INT_AND u902:1 u901:1 #1:1', 'INT_EQUAL PF u902:1 #0:1')


def le(value):
    return (value & 0xffffffff).to_bytes(4, 'little')


def call_rows(c=C, order=None, cleanup=20, code=8, mode=None, wildcard=None):
    """Assemble bytes and rows together; hostile options keep the two in agreement."""
    order = order or (c.envp, c.argv, c.argc)
    mode, wildcard = mode or c.newmode, wildcard or c.wildcard
    rows, code_bytes, pc = [], b'', c.entry

    def add(raw, name, ops):
        nonlocal code_bytes, pc
        rows.append([pc, len(raw), name, ops])
        code_bytes += raw
        pc += len(raw)

    def immediate(value):
        add(b'\x68' + le(value), 'PUSH', ir(f'COPY u5 #{value}') + put('u5'))

    def call(target):
        add(b'\xe8' + le(target - pc - 5), 'CALL', put(f'#{pc + 5}') + ir(f'CALL - @{target}'))
    immediate(c.destructor)
    call(c.register)
    add(b'\xa1' + le(mode), 'MOV', ir(f'COPY a @{mode}'))
    add(b'\xc7\x04\x24' + le(c.startup), 'MOV', ir(f'COPY u6 #{c.startup}', 'STORE - M s u6'))
    add(b'\xff\x35' + le(wildcard), 'PUSH', ir(f'COPY u7 @{wildcard}') + put('u7'))
    add(b'\xa3' + le(c.startup), 'MOV', ir(f'COPY @{c.startup} a'))
    for value in order:
        immediate(value)
    add(b'\xff\x15' + le(c.slot), 'CALL', ir(f'COPY u8 @{c.slot}') + put(f'#{pc + 6}') + ir('CALLIND - u8'))
    add(b'\x83\xc4' + bytes([cleanup]), 'ADD',
        ir(f'INT_CARRY CF s #{cleanup}', f'INT_SCARRY OF s #{cleanup}', f'INT_ADD s s #{cleanup}') + flags('s'))
    add(b'\x85\xc0', 'TEST', ir('COPY CF #0:1', 'COPY OF #0:1', 'INT_AND u9 a a') + flags('u9'))
    add(b'\xa3' + le(c.result), 'MOV', ir(f'COPY @{c.result} a'))
    add(b'\x7d\x08', 'JGE', ir('INT_EQUAL u1:1 OF SF', f'CBRANCH - @{pc + 10} u1:1'))
    add(b'\x6a' + bytes([code]), 'PUSH', ir(f'COPY u2 #{code}') + put('u2'))
    call(c.exit_thunk)
    add(b'\x59', 'POP', ir('COPY u3 #0', 'LOAD u3 M s', 'INT_ADD s s #4', 'COPY c u3'))
    add(b'\xc3', 'RET', ir('LOAD ret M s', 'INT_ADD s s #4', 'RETURN - ret'))
    return tuple(rows), code_bytes


def fixture(**changes):
    rows, code = call_rows(**changes)
    text = bytearray(0x1000)
    text[:len(code)] = code
    text[0x300:0x306] = b'\xff\x25' + le(C.exit_slot)
    constants = bytearray(0x1000)
    constants[0x104:0x108] = le(C.entry)
    sections = (site.Section(0x10000, 0x11000, 0x11000, 0x60000020, bytes(text)),
                site.Section(0x20000, 0x21000, 0x21000, 0x40000040, bytes(constants)),
                site.Section(0x30000, 0x32000, 0x31000, 0xc0000040, bytes(0x1000)))
    imports = {C.slot: ('MSVCR80.dll', '__getmainargs', 'import', 'name', False),
               C.exit_slot: ('MSVCR80.dll', '_amsg_exit', 'import', 'name', False)}
    kinds = ['native'] * 18
    kinds[1], kinds[9], kinds[13], kinds[15], kinds[17] = 'call', 'stop', 'branch', 'stop', 'ret'
    targets = {1: hex(C.register), 13: hex(C.end - 1), 15: hex(C.exit_thunk)}
    reasons = {9: 'import:MSVCR80.dll!__getmainargs', 15: 'call-thunk'}
    sites = tuple({'va': hex(r[0]), 'size': str(r[1]), 'owner': hex(C.entry), 'kind': kinds[i],
                   'target': targets.get(i, ''), 'reason': reasons.get(i, '')} for i, r in enumerate(rows))
    return site.Evidence(sections, imports, (0x20000, 0x20008), ((C.entry, C.end),),
                         ((C.exit_thunk, C.exit_thunk + 6),), rows, rows, RAM_ID, sites)


class MainArgs(unittest.TestCase):
    def refuse(self, evidence, reason):
        with self.assertRaisesRegex(site.Refuse, reason):
            site.match(evidence, C)

    def test_relocated_call(self):
        got = site.match(fixture(), C)
        self.assertEqual((got['site'], got['resume'], got['arguments_at'], got['return_at'], got['cleanup']),
                         (0x10030, 0x10036, -20, -24, 20))
        self.assertEqual(got['authorization'], 'none')

    def test_coherent_wrong_calls(self):
        self.refuse(fixture(order=(C.argv, C.envp, C.argc)), 'argument order')
        self.refuse(fixture(order=(C.argc, C.argv, C.envp)), 'argument order')
        self.refuse(fixture(wildcard=C.newmode), 'argument order')
        self.refuse(fixture(mode=C.wildcard), 'startup word')
        self.refuse(fixture(cleanup=16), 'cleanup')
        self.refuse(fixture(cleanup=24), 'cleanup')
        self.refuse(fixture(code=9), 'negative result')

    def test_every_body_bit(self):
        got = site.flips(fixture(), C)
        self.assertEqual(got['stale_listing_refused'], 600)
        self.assertGreater(got['agreeing_listing_refused'], 0)

    def test_every_pcode_operation_is_needed(self):
        e = fixture()
        for i, row in enumerate(e.rows):
            for j in range(len(row[3])):
                changed = [row[0], row[1], row[2], row[3][:j] + row[3][j + 1:]]
                self.refuse(replace(e, rows=e.rows[:i] + (changed,) + e.rows[i + 1:]), 'P-Code')

    def test_extent(self):
        e = fixture()
        self.refuse(replace(e, spans=((C.entry, C.end - 1),)), 'owner extent')
        self.refuse(replace(e, spans=((C.entry, C.entry + 5), (C.entry + 5, C.end))), 'owner extent')
        self.refuse(replace(e, rows=e.rows[:-1]), 'listing extent')
        self.refuse(replace(e, rows=e.rows[1:]), 'listing gap')

    def test_new_encoded_references(self):
        e = fixture()
        for name, va in site.cells(C).items():
            with self.subTest(name):
                # A second listed writer, a wide neighbour that overlaps, and bytes no owner lists.
                writer = [0x10400, 5, 'MOV', ir(f'COPY @{va} a')]
                self.refuse(replace(e, references=e.references + (writer,)), 'readers or writers')
                wide = [0x10400, 8, 'MOVAPS', ir(f'COPY @{va - 12}:16 u1:16')]
                self.refuse(replace(e, references=e.references + (wide,)), 'partial')
                for offset in range(4):
                    self.refuse(site.patched(e, 0x10801, le(va + offset)), 'unexplained')
        self.refuse(site.patched(e, 0x20801, le(C.entry)), 'extra slot or entry')
        self.refuse(site.patched(e, 0x10801, le(C.slot)), 'extra slot or entry')
        direct = [0x10400, 5, 'CALL', ir(f'CALL - @{C.entry}')]
        self.refuse(replace(e, references=e.references + (direct,)), 'direct callback')

    def test_import_identity(self):
        e = fixture()
        good = e.imports[C.slot]
        for bad in (('OTHER.dll',) + good[1:], good[:1] + ('__wgetmainargs',) + good[2:],
                    good[:2] + ('delay',) + good[3:], good[:3] + ('ordinal', False), good[:4] + (True,)):
            self.refuse(replace(e, imports={**e.imports, C.slot: bad}), 'import identity')
        self.refuse(replace(e, imports={**e.imports, 0x20008: good}), 'duplicate import')
        self.refuse(replace(e, iat=(0x20004, 0x20008)), 'slot outside IAT')
        text, constants, data = e.sections
        self.refuse(replace(e, sections=(text, replace(constants, flags=0xc0000040), data)), 'IAT rights')
        self.refuse(site.patched(e, C.exit_thunk + 1, b'\x15'), 'exit thunk')
        self.refuse(site.patched(e, C.table, b'\x01'), 'initializer table')

    def test_cells_must_be_zero_fill_and_writable(self):
        e = fixture()
        text, constants, data = e.sections
        backed = replace(data, raw_end=0x32000, raw=bytes(0x2000))
        self.refuse(replace(e, sections=(text, constants, backed)), 'zero-fill')
        self.refuse(replace(e, sections=(text, constants, replace(data, flags=0x40000040))), 'rights')

    def test_generated_grants_are_refused(self):
        e = fixture()
        for i, kind in ((9, 'service'), (9, 'native'), (15, 'call')):
            rows = list(e.sites)
            rows[i] = {**rows[i], 'kind': kind}
            self.refuse(replace(e, sites=tuple(rows)), 'generated row')
        self.refuse(replace(e, sites=e.sites[:-1]), 'site count')


if __name__ == '__main__':
    unittest.main()
