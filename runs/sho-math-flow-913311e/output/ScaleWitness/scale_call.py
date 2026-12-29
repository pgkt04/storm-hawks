"""One direct scalar-new service binding; no thunk, slot, caller, or size-class grant.

The complete allocator owner (including its refusal arm), its one witnessed
parent call window, and its scalar import thunk are immutable byte/IR records.
This module compares records, never interprets or executes them.
"""
import csv
import gzip
import hashlib
import io
from pathlib import Path

BASE = 0x400000
PARENT, OWNER, PC, THUNK, SLOT = 0x622070, 0x7b2480, 0x7b2495, 0x694fd8, 0x8a4690
SYMBOL = 'MSVCR80.dll!??2@YAPAXI@Z'
IMAGE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUNCTION_SHA = '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc'
INDEX_SHA = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
POLICY_SHA = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
# Exact inline operands, including both branches, both cleanups, exceptional
# calls, direct E8 and import slot. (End PCs below are inclusive row starts.)
WINDOWS = (
    (PARENT, 0x622116, 0x622121, bytes.fromhex('6a0057e8620319008b4e0483c408'),
     5, '5555a96dd5e8dedd6d30d3d99dfdc11bda13ffa8119ff5a0dc6195def5c17bd3', bytes.fromhex('08080804'),
     '4a1c466bbef7120387bb35b05949912ec3a7f4bb08335a18cc7d6b09dec74244'),
    (OWNER, OWNER, 0x7b24d6, bytes.fromhex(
        '8b4c240483ec0c85c9771633c98d148d0000000052e83e2beeff83c40483c40cc3'
        '83c8ff33d2f7f183f80473e08d442410508d4c2404c744241400000000ff15ac468a00'
        '68089d99008d4c240451c744240818009900e8f12aeeff'),
     26, 'd0e206005393bde431bfd37040e4b52ace45ba09d5cff366f13f6d51ea87048c', bytes.fromhex('0408080808040808080408'),
     'db74cdf9cc98efdf47ff43178aa2b17609cdfdc0d485945362963c1bf4627081'),
    (THUNK, THUNK, THUNK, bytes.fromhex('ff2590468a00'),
     1, 'bce4454dc199b665ea0d3ab2549e283fa4e97ae39d74ddbd0cd652b53619afd5', b'',
     '5499e3ae112763d6a01e5fb343b2eaf46a29fc4ab89bae9f53074ee6b301b63c'),
)
EXTENTS = {PARENT: (0x622224, 'FUN_00622070', '0'), OWNER: (0x7b24da, 'FUN_007b2480', '0'),
           THUNK: (0x694fdd, 'operator_new', '1')}


def need(ok, label):
    if not ok:
        raise ValueError('scaled scalar call: ' + label)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def rows(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


def ownership(table):
    for home, (last, name, thunk) in EXTENTS.items():
        r = table[home]
        need((r['entry_va'], r['name'], r['thunk'], r['body_byte_count'], r['inclusive_ranges']) ==
             (f'{home:08x}', name, thunk, str(last - home + 1), f'{home:08x}-{last:08x}'), 'owner extent')


def material(export, image):
    # Raw file and image-relative offsets coincide for the reviewed PE. Trace
    # the specific descriptor, DLL, paired INT/IAT word and IMAGE_IMPORT_BY_NAME.
    descriptor = bytes.fromhex('0c736000000000000000000016af6000c4444a00')
    need(image[0x606d44:0x606d58] == descriptor and image[0x60af16:0x60af22] == b'MSVCR80.dll\0', 'CRT descriptor')
    delta = SLOT - BASE - 0x4a44c4
    lookup = (0x60ac82).to_bytes(4, 'little')
    need(image[0x60730c+delta:0x607310+delta] == lookup and image[SLOT-BASE:SLOT-BASE+4] == lookup and
         image[0x60ac84:0x60ac91] == b'??2@YAPAXI@Z\0', 'scalar new name')
    directory = export / 'indexed'
    listing = directory / 'sho.text.jsonl.gz'
    index = listing.with_suffix('.gz.tsv').read_bytes()
    need(sha(index) == INDEX_SHA, 'band or selector offset index')
    members = {int(r['band_va'], 16): r for r in rows(index)}
    with listing.open('rb') as stream, listing.with_suffix('.gz.widths').open('rb') as selectors:
        for _, start, last, raw, count, lines_sha, widths, member_sha in WINDOWS:
            need(image[start-BASE:start-BASE+len(raw)] == raw, f'image window {start:#x}')
            member = members[start & ~0xffff]
            stream.seek(int(member['file_offset']))
            packed = stream.read(int(member['compressed_bytes']))
            need(sha(packed) == member_sha, 'immutable compressed rows')
            band = gzip.decompress(packed)
            # The pinned canonical JSONL has one row per line. Slice exact
            # original lines (no JSON reserialization, wildcard IR or lifting).
            begin = band.index(f'\n[{start},'.encode('ascii')) + 1
            end = band.index(b'\n', band.index(f'\n[{last},'.encode('ascii'), begin - 1) + 1) + 1
            block = memoryview(band)[begin:end]
            need(sha(block) == lines_sha and band.count(b'\n', begin, end) == count, f'typed operands {start:#x}')
            # The sidecar carries one selector width per LOAD/STORE in order,
            # not the width of the guest data. Prefix counts on pinned bytes
            # avoid both hard-coded selector offsets and decoding unrelated rows.
            ops = (b'["LOAD",', b'["STORE",')
            offset = int(member['widths_offset']) + sum(band.count(op, 0, begin) for op in ops)
            selectors.seek(offset)
            need(sum(band.count(op, begin, end) for op in ops) == len(widths) and
                 selectors.read(len(widths)) == widths, 'memory selector widths')


def policy(denied):
    for home, (last, _, _) in EXTENTS.items():
        need(not any(va in denied for va in range(home, last + 1)), 'offline gate')


def bind(export, image, layout, imports, denied, stubs):
    """Run only inside generate.emit, after its whole-image and owner-map pins."""
    ownership(layout.rows)
    policy(denied)
    for home, (last, _, thunk) in EXTENTS.items():
        need((home in layout.thunks) == (thunk == '1') and
             all(layout.owner(va) == home for va in range(home, last + 1)), 'overlapping owner or changed thunk')
    need(imports.get(SLOT) == SYMBOL and PC not in stubs, 'slot or duplicate binding')
    material(export, image)
    stubs[PC] = THUNK, 'allocate_new', SYMBOL


def main(root):
    export = root / 'runs/sho-shutdown-913311e/export'
    image = (root / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    functions = (export / 'functions.tsv').read_bytes()
    checkpoints = (root / 'tools/offline/checkpoints.tsv').read_bytes().replace(b'\r\n', b'\n')
    need(sha(image) == IMAGE_SHA and sha(functions) == FUNCTION_SHA and sha(checkpoints) == POLICY_SHA, 'input pins')
    ownership({int(r['entry_va'], 16): r for r in rows(functions) if int(r['entry_va'], 16) in EXTENTS})
    policy({int(r['primary_va'], 16) for r in rows(checkpoints) if r['image'] == 'sho' and
            r['if_presented'] in ('gated', 'unsupported')})
    material(export, image)
    for _, start, _, raw, n, digest, selectors, _ in WINDOWS:
        print(f'{start:#x} bytes={len(raw)} typed_rows={n} sha256={digest} selectors={selectors.hex() or "none"}')
    print(f'1 static call binding: parent 0x622119, owner {OWNER:#x}, call {PC:#x}, target {THUNK:#x}, {SLOT:#x} {SYMBOL}')


if __name__ == '__main__':
    import argparse
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('repo', type=Path)
    main(cli.parse_args().repo)
