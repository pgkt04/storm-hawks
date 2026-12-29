"""Static readers for the exact same-owner indexed-JMP sidecar, not a target resolver."""
from typing import NamedTuple

HEADER = b'pc\towner\tcmp\tja\tdefault\treg\ttable\ttargets\n'


class Switch(NamedTuple):
    pc: int
    owner: int
    cmp: int
    ja: int
    default: int
    reg: int
    table: int
    targets: tuple[int, ...]

    def statement(self):
        words = ','.join(map(hex, self.targets))
        return f'return table_branch<{words}>(m,{self.pc:#x},{self.owner:#x},{self.reg:#x});'

    def validate(self, lookup):
        guards = ((self.cmp, 3, 'CMP', 'native', ''),
                  (self.ja, self.pc-self.ja, 'JA', 'branch', hex(self.default)),
                  (self.pc, 7, 'JMP', 'switch', ''))
        owner = hex(self.owner)
        for va, size, form, kind, target in guards:
            site = lookup(va)
            if (not site or site['owner'] != owner or site['mnemonic'] != form or site['kind'] != kind or
                    int(site['size']) != size or site['target'] != target or site['reason'] or
                    (va == self.pc and int(site['ops']) != 4)):
                raise ValueError(f'{self.pc:#x}: inconsistent switch guard or site at {va:#x}')
        for dest in (self.default, *self.targets):
            site = lookup(dest)
            if not site or site['owner'] != owner:
                raise ValueError(f'{self.pc:#x}: switch destination {dest:#x} is not a same-owner start')


def _word(value):
    if not 3 <= len(value) <= 10 or not value.startswith('0x'):
        raise ValueError('invalid switch dword')
    number = int(value, 16)
    if hex(number) != value:
        raise ValueError('noncanonical switch dword')
    return number


def parse(raw):
    # Address order and duplicate slots carry meaning. Never sort a malformed
    # input or deduplicate the public table to make a broken binding fit.
    if not raw.startswith(HEADER) or not raw.endswith(b'\n') or b'\r' in raw or raw == HEADER:
        raise ValueError('invalid switches.tsv header or line endings')
    records, guards = {}, set()
    previous = 0
    for line in raw[len(HEADER):-1].decode('ascii').split('\n'):
        row = line.split('\t')
        if len(row) != 8:
            raise ValueError('invalid switches.tsv row')
        s = Switch(*map(_word, row[:7]), tuple(map(_word, row[7].split(','))))
        if (s.pc <= previous or not s.owner or s.ja != s.cmp + 3 or s.pc-s.ja not in (2, 6) or
                s.pc + 7 > 1 << 32 or s.reg not in (0, 4, 8, 12, 20, 24, 28) or not s.table or
                s.table % 4 or not 2 <= len(s.targets) <= 128 or s.table + 4*len(s.targets) > 1 << 32):
            raise ValueError(f'{s.pc:#x}: invalid indexed jump geometry')
        records[s.pc] = s
        guards.update((s.cmp, s.ja, s.pc))
        previous = s.pc
    for s in records.values():
        if any(v in guards or not v for v in (s.default, *s.targets)):
            raise ValueError(f'{s.pc:#x}: invalid switch destination')
    return records
