"""Invented byte and metadata controls only. Run with python -I -B."""
from copy import deepcopy
from hashlib import sha256
from pathlib import Path
from struct import pack_into
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import table_install as t

checks = 0


def check(value, label):
    global checks
    if not value:
        raise AssertionError(label)
    checks += 1


def denied(fn, *args):
    try:
        fn(*args)
    except ValueError:
        check(True, 'refused')
        return
    raise AssertionError(f'{fn.__name__}: unexpectedly accepted')


# Deliberately different section RVAs and file offsets, plus raw tail padding.
raw = bytearray(0x600)
raw[:2] = b'MZ'
pack_into('<I', raw, 60, 0x80)
pack_into('<4sHH', raw, 0x80, b'PE\0\0', 0x14c, 2)
pack_into('<H', raw, 0x94, 224)
pack_into('<H', raw, 0x98, 0x10b)
pack_into('<I', raw, 0xb4, 0x110000)
pack_into('<8s4I12xI', raw, 0x178, b'.text', 0x200, 0x1000, 0x200, 0x200, 0x60000020)
pack_into('<8s4I12xI', raw, 0x1a0, b'.rdata', 0x120, 0x2000, 0x200, 0x400, 0x40000040)
base, entry = 0x112010, 0x111000
p, q, a, b = (entry + 16*i for i in range(1, 5))
pack_into('<III', raw, 0x410, p, entry, q)
imm = base.to_bytes(4, 'little')
head = b'\xc7\x06' + imm
field = b'\xc7\x46\x0c' + imm
raw[0x200:0x203] = b'\x55\x8b\xec'
raw[0x230:0x236] = raw[0x240:0x246] = head
image = t.Image(raw)
check(image.word(base+4) == entry and image.code(a, 6) == head, 'file/RVA translation')
for addr in (base+1, 0x111ffc, 0x112120):
    denied(image.word, addr)
for flags in (0xc0000040, 0x60000040, 0x40000080, 0x40000000):
    denied(t.section_bounds, 20, 64, flags)
changed = raw.copy()
pack_into('<I', changed, 0x1ac, 0x1100)
denied(t.Image, changed)

value = ['unique', 80, 4]
reg = ['register', 24, 4]
addr = ['unique', 100, 4]
ram = ['space', 'ram', 0]
copy = ['COPY', value, [['const', base, 4]]]
graph = [copy, ['STORE', None, [ram, reg, value]]]
with_field = [['INT_ADD', addr, [reg, ['const', 12, 4]]], copy, ['STORE', None, [ram, addr, value]]]
check(t.typed_store(head, base, graph) == ('esi', 0), 'head')
check(t.typed_store(field, base, with_field) == ('esi', 12), 'disp8')
check(t.typed_store(b'\xc7\x86\x0c\x00\x00\x00'+imm, base, with_field) == ('esi', 12), 'disp32')
for prefix in ('c70e', 'c7c6', 'c74500', 'c70424', 'c7048e', 'c70500001000', 'c746fc', 'c74607', '66c706', 'c6460c'):
    check(t.typed_store(bytes.fromhex(prefix)+imm, base, graph) is None, prefix)
check(t.typed_store(head, base+4, graph) is None, 'wrong immediate')
for i, j, v in ((0, 2, [reg, ['const', 16, 4]]), (0, 1, value), (1, 2, [['const', base, 2]]),
                (1, 2, [['const', base+4, 4]]), (2, 2, [ram, reg, value]), (2, 2, [ram, addr, addr]),
                (2, 2, [['space', 'other', 0], addr, value]), (2, 1, reg)):
    bad = deepcopy(with_field)
    bad[i][j] = v
    check(t.typed_store(field, base, bad) is None, 'wrong literal or disconnected STORE')
for bad in (graph[::-1], graph + graph[:1], graph[1:]):
    check(t.typed_store(head, base, bad) is None, 'extra/reordered/missing operands')

sites = {x: t.Site(6, 2, x, b'MOV', b'native', b'', b'', '') for x in (p, q, a, b)}
sites[entry] = t.Site(1, 3, None, b'PUSH', b'native', b'', b'', 'after-pad')
spans = [(x, x+6, x) for x in (p, q, a, b)]
entries = {p, q, a, b}
group = [dict(entry=hex(x), cell=hex(base+4*i), listing='listed', mnemonic=sites[x].mnemonic.decode(),
              boundary='after-pad', status='anchored' if x == entry else 'known', known='2', distinct='2')
         for i, x in enumerate((p, entry, q))]
stores = [dict(source=hex(x), owner=hex(x), destination='esi+0x0', rank='0') for x in (a, b)]


def result(owners=entries, refs=None, listing=sites, records=group):
    env = (image, listing, owners, spans, {base: [a, b]} if refs is None else refs, {a: graph, b: graph})
    return t.classify(base, base+12, records, stores, env)[0]


check(result() == '', 'two matching owners and peers')
for va in (p, q, a, b):
    check(bool(result(owners=entries-{va})), 'missing/nonvoting owner')
check(bool(result(refs={base:[a]})), 'missing installer')
check(bool(result(refs={base:[a,b], base+4:[entry]})), 'interior reference')
check(bool(result(listing={k:v for k,v in sites.items() if k != q})), 'gap neighbor')
check(bool(result(listing=sites | {q: sites[q]._replace(owner=p)})), 'interior peer')
check(bool(result(listing=sites | {a: sites[a]._replace(kind=b'stop')})), 'stopped installer')
for off in (0x40c, 0x41c):
    pack_into('<I', raw, off, p)
    check(result().startswith('text-'), 'neighbor extends run')
    pack_into('<I', raw, off, 0)
check(not t.peer_count([p, p], 2, 1), 'duplicate target')
check(t.votes([(a,p,'esi',0), (b,p,'edi',0), (b,q,'esi',4)], 0) == 1, 'duplicate and split votes')
check(t.strict_majorities([p,q],[p,q,entry]), 'both strict majorities')
check(not t.strict_majorities([p,q],[p,q,entry,entry]), 'cell tie')
check(not t.strict_majorities([p,p,q],[p,p,q,a,b]), 'distinct tie')
check(t.looks_like_text(0x414243) and t.looks_like_text(0x410042) and not t.looks_like_text(entry), 'ASCII/UTF16 ambiguity')

header = t.HEADER + b'\n'
row = b'0x110\t0x118\t0x210\t0x200\t0x220\n'
manifest = header + row
pin = lambda data: sha256(data).hexdigest()
check(t.proposed(header, pin(header)) == {}, 'empty proposal')
parsed = t.proposed(manifest, pin(manifest))
check(parsed == {0x110:(0x118,0x210,0x200,0x220)}, 'exact proposal')
t.subset(parsed, {0x110:(0x210,0x200,0x220)})
for bad in (manifest[:-1], manifest.replace(b'\n', b'\r\n'), manifest.upper(), manifest + row,
            header + row.replace(b'0x110',b'0x0110'), header + row.replace(b'0x118', b'0x110'),
            header + row.replace(b'0x210',b'0x211'), header + row.replace(b'0x210',b'0x220'),
            manifest + row.replace(b'0x110',b'0x114'), header + row.replace(b'0x210\t',b'')):
    denied(t.proposed, bad, pin(bad))
denied(t.proposed, manifest, pin(header))
for wrong in ((0x214,0x200,0x220), (0x210,0x204,0x220), (0x210,0x200,0x224)):
    denied(t.subset, parsed, {0x110:wrong})
denied(t.subset, parsed, {})
print(f'PASS {checks} static fixture checks; no execution authority')
