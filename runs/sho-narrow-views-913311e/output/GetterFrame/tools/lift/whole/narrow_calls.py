"""Site-local structural certificates for narrow c_str, never lifetime grants.

Only an independently approved and pinned subset may enter the generator.
The reviewed constructor/result paths remain stopped. In particular none of
these literal prefixes would yield an inline string on a normal construction.
"""
from hashlib import sha256
from typing import NamedTuple

import typed_windows

BASE, SLOT, SINK = 0x400000, 0x8a4354, 0x520c80
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUNCTIONS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
HEADER = b'pc\towner\tresume\tslot\tservice\tlea\tdelta\tsink\tcleanup\n'
_TEMPLATE = '?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@'
_STRING = _TEMPLATE + 'std@@'
_IMPORTS = {
    SLOT: 'MSVCP80.dll!?c_str@' + _STRING + 'QBEPBDXZ',
    0x8a4334: 'MSVCP80.dll!??0' + _STRING + 'QAE@PBD@Z',
    0x8a4338: 'MSVCP80.dll!??1' + _STRING + 'QAE@XZ',
    0x8a4470: ('MSVCP80.dll!??$?HDU?$char_traits@D@std@@V?$allocator@D@1@@std@@YA?AV'
               + _TEMPLATE + '0@PBDABV10@@Z'),
}


class View(NamedTuple):
    pc: int
    owner: int
    delta: int               # pre-CALL ESP, not the pending return word
    literal: int

    @property
    def lea(self):
        return self.pc - (4 if self.delta < 128 else 7)

    def line(self):
        pc = self.pc
        return (f'{pc:#x}\t{self.owner:#x}\t{pc+6:#x}\t{SLOT:#x}\tnarrow_view\t'
                f'{self.lea:#x}\t{self.delta:#x}\t{pc+12:#x}\t{pc+17:#x}\n').encode('ascii')


# Named local initialization, no unknown call/escape in its consumer slice,
# same base at normal destruction. These facts are conditional on normal ABI
# returns, not permission to assume any such return or a representation.
VIEWS = (
    View(0x581f89, 0x581df0, 0x50, 0x8a6d5c),  # 581f61 operator+ -> 581fa9
    View(0x58630f, 0x5860a0, 0xe0, 0x8bec38),  # 5861a1 ctor -> 586332
    View(0x586469, 0x5860a0, 0xc4, 0x8bec38),  # 586403 operator+ -> 586484 jmp -> 586332
)
_BY_PC = {v.pc: v for v in VIEWS}
_BANDS = {
    0x400000: '5b7046cf36a41f84095afd38a86959c0c4e936df6fa32313a62bdccc897f9d24',
    0x520000: 'c1f63159bb453fd96865b9f1b33e1dca8518b3eb06366e7cd8fd47a6d11cf13c',
    0x580000: '3bb915c02f9d40594f662cb4097afb5c547f0db0bab20cde503671aab0a8b7c3',
}
# Entire owners, including the sole RET sink and the 5863e8 source-return
# witness. Final instruction, exclusive end, row count, typed SHA, selectors.
_OWNERS = {
    0x40f140: (0x40f1ef, 0x40f1f2, 60,
               'b4905cfdbddec2bd883576ae8c7c4813c28a2f22f393fd0dbfb4bcfc58c2e39b', 11967, 42),
    SINK: (SINK, SINK + 1, 1,
           'c3ca685e90ba27beca7400a2c78ab473e462f74057d9d1b2a48a9962d3ff824a', 240521, 1),
    0x581df0: (0x582048, 0x58204b, 166,
               '3f345208655ebb55b528bd9bff9fde0c7bdd3e89adcb07b957e5443d87a2bf22', 320136, 118),
    0x5860a0: (0x5864d6, 0x5864d9, 253,
               '9e8225738effc837c240acce28ecbeda87bdf0a137d910ae0b5f669b0265add3', 322713, 153),
}


def _selected(raw, expected):
    if sha256(raw).hexdigest() != expected or not raw.startswith(HEADER):
        raise ValueError('unreviewed narrow view manifest')
    known = {v.line(): v for v in VIEWS}
    selected = []
    for line in raw[len(HEADER):].splitlines(keepends=True):
        v = known.get(line)
        if v is None or (selected and v.pc <= selected[-1].pc):
            raise ValueError('unknown, duplicate or unordered narrow view')
        selected.append(v)
    return selected


def _owned(layout, owner):
    end = _OWNERS[owner][1]
    row = layout.rows.get(owner)
    return (row is not None and row['thunk'] == '0' and owner not in layout.thunks and
            row['inclusive_ranges'] == f'{owner:08x}-{end-1:08x}' and
            all(layout.owner(v) == owner for v in range(owner, end)))


def _frame(v, image):
    lea = (b'\x8d\x4c\x24' + bytes([v.delta]) if v.delta < 128 else
           b'\x8d\x8c\x24' + v.delta.to_bytes(4, 'little'))
    caller = (lea + b'\xff\x15\x54\x43\x8a\x00\x50\x68' + v.literal.to_bytes(4, 'little') +
              b'\xe8' + (SINK - v.pc - 17).to_bytes(4, 'little', signed=True) + b'\x83\xc4\x08')
    return image.startswith(caller, v.lea - BASE) and image.startswith(b'\xc3', SINK - BASE)


def collect(export, image, layout, imports, denied, raw, expected):
    selected = _selected(raw, expected)
    if not selected:
        return {}
    widths = (export / 'indexed/sho.text.jsonl.gz.widths').read_bytes()
    if (sha256(image).hexdigest() != IMAGE or sha256(widths).hexdigest() != WIDTHS or
            sha256((export / 'functions.tsv').read_bytes()).hexdigest() != FUNCTIONS):
        raise ValueError('wrong narrow view image or owner/selector provenance')
    for slot, symbol in _IMPORTS.items():
        if [va for va, name in imports.items() if name == symbol] != [slot]:
            raise ValueError('wrong narrow view import identity')
    owners = {SINK}
    for v in selected:
        owners.add(v.owner)
        if v.pc == 0x586469:
            owners.add(0x40f140)
        if not _frame(v, image):
            raise ValueError('wrong narrow view frame')
    windows = []
    for owner in owners:
        last, end, count, graph, start, n = _OWNERS[owner]
        if not _owned(layout, owner) or any(v in denied for v in range(owner, end)):
            raise ValueError('narrow view ownership or checkpoint conflict')
        windows.append((owner, last, count, graph, widths[start:start+n], _BANDS[owner & ~65535]))
    typed_windows.verify(export, windows)
    return {v.pc: (v.owner, v.delta) for v in selected}


def _same(actual, expected):
    # Python equality otherwise admits floats and bools in typed operands.
    if type(actual) is not type(expected):
        return False
    if isinstance(expected, (list, tuple)):
        return len(actual) == len(expected) and all(map(_same, actual, expected))
    return actual == expected


def match(approved, row, owner, image, layout, widths):
    pc, size, form, ops = row
    v = _BY_PC.get(pc)
    if (v is None or not _same(pc, v.pc) or not _same(owner, v.owner) or
            not _same(approved.get(pc), (owner, v.delta)) or not _same(size, 6) or
            form != 'CALL' or widths != b'\x08' or not _owned(layout, owner) or
            not _owned(layout, SINK) or not _frame(v, image)):
        return None
    esp, tmp = ['register', 16, 4], ['unique', 388864, 4]
    expected = [
        ['COPY', tmp, [['ram', SLOT, 4]]],
        ['INT_SUB', esp, [esp, ['const', 4, 4]]],
        ['STORE', None, [['space', 'ram', 0], esp, ['const', pc + 6, 4]]],
        ['CALLIND', None, [tmp]],
    ]
    return 'narrow_view' if _same(ops, expected) else None
