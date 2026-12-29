"""Closed W12 stream evidence. Structural byte/record comparisons only; never a grants table."""
import argparse
import gzip
import json
from collections import Counter
from dataclasses import dataclass, replace
from hashlib import sha256
from io import BytesIO
from pathlib import Path
from struct import pack, unpack_from


W6 = 'runs/sho-init-913311e/export/'
W12 = 'runs/sho-effects-913311e/generated/'
IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
PINS = {
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    W6 + 'indexed/sho.text.jsonl.gz': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    W6 + 'functions.tsv': 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3',
    'runs/sho-methods-913311e/export/functions.tsv': '6ad64025814a80a6416749c2a557eb5bca113faadf3cdc3f86beab4ae132e759',
    W12 + 'sites.tsv': '62738a69afb48174ea38128af439b2f31772a0d85388d504dbdc72a9817f0ff0',
    W12 + 'services.tsv': '23acc636ef4f8bb6bd51b22aaba709acabd75e35e65f9a0a8a07921a5be6b0f9',
    W12 + 'vfs_bootstrap_catalog.hpp': '8ff4f2cce3c2c678688e9e146d49bcc323541f2d89e4e8e8fe7ace6ad6ca6520',
}
# Each half-open window is contiguous. Full open, read and block-constructor owners;
# only the named caller, timer and parser windows. Hash all operands, not just mnemonics.
WINDOWS = {
    0x40433d: (0x4043f4, 0x404190, '2bc2ffaaa271f4967f7626306871152e86f32cb508a5baa946b9631a7b2e3fa8'),
    0x418e54: (0x418e57, 0x418d40, '31bc5bf4026c3a2e3f086b32323a762a24730618c29a8cae2da3cc9fe9a30926'),
    0x419bb0: (0x419c53, 0x419bb0, '0c8884db13e13ca5fcbb900c5ce91980aa0b9bf4b0da4f0d7b706bb0ff7d2457'),
    0x419d20: (0x419d29, 0x419d20, 'da2dc5108ab7dd6e2618b0e54313dc7db7c79d922862febe3b320c017086b53c'),
    0x41a010: (0x41a2c1, 0x41a010, '6fd3de8eb3cdb5e9444711b84655a2526b43c848497a5706f912e209316dc11e'),
    0x41a830: (0x41a901, 0x41a830, 'bcce8c820667b60b5d548fe80f2d526a9cd915d6f3eb9cd463b325d4a0fd38a1'),
}
IMPORTS = {'fopen': 0x8a4640, 'fseek': 0x8a464c, 'ftell': 0x8a4610, 'fread': 0x8a463c, 'fclose': 0x8a4644}
# PC: name, arguments in ABI order (P=pre-CALL ESP), enclosing return slot minus P,
# caller cleanup PC/bytes. Shared cleanup also removes other calls' arguments.
CALLS = {
    0x419c0e: ('fopen',  ['c_str', 'rb'],              0x3c, 0x419c14, 8),
    0x41a0e4: ('fseek',  ['EDI', 0, 2],               0x80, 0x41a0fa, 0x1c),
    0x41a0e7: ('ftell',  ['EDI'],                     0x84, 0x41a0fa, 0x1c),
    0x41a0f8: ('fseek',  ['EDI', 0, 0],               0x90, 0x41a0fa, 0x1c),
    0x41a115: ('fclose', ['EDI'],                     0x80, 0x41a122, 0x0c),
    0x41a193: ('fclose', ['EDI'],                     0x80, 0x41a1a0, 0x0c),
    0x41a23e: ('fread',  ['data+EBX', 'width', 1, 'EDI'], 0x84, 0x41a246, 0x10),
    0x41a27a: ('fclose', ['EDI'],                     0x78, 0x41a28e, 4),
}


class Refused(ValueError):
    pass


def require(valid, reason):
    if not valid:
        raise Refused(reason)


def pinned(root, name):
    data = (root / name).read_bytes()
    require(sha256(data).hexdigest() == PINS[name], 'pin: ' + name)
    return data


def window(pc):
    return next((lo for lo, (hi, _, _) in WINDOWS.items() if lo <= pc < hi), None)


def imports(raw):
    # The pinned PE32 .text and .rdata sections have equal RVAs and file offsets.
    pe, = unpack_from('<I', raw, 60)
    require(raw[pe:pe+6] == b'PE\0\0L\x01' and unpack_from('<H', raw, pe+20) == (224,)
            and unpack_from('<I', raw, pe+52) == (0x400000,), 'PE32')
    sections = [unpack_from('<8sIIII', raw, pe + 248 + 40*i) for i in range(2)]
    require(sections == [(b'.text\0\0\0', 0x4a27f7, 0x1000, 0x4a3000, 0x1000),
                         (b'.rdata\0\0', 0x168d02, 0x4a4000, 0x169000, 0x4a4000)], 'sections')
    start, size = unpack_from('<II', raw, pe+128)
    tables = []
    for offset in range(start, start+size, 20):
        oft, _, _, name, ft = unpack_from('<IIIII', raw, offset)
        if raw.startswith(b'MSVCR80.dll\0', name):
            tables.append((oft, ft))
    require(len(tables) == 1, 'crt-descriptor')
    oft, ft = tables[0]
    for name, slot in IMPORTS.items():
        rva = slot - 0x400000
        name_rva, = unpack_from('<I', raw, oft + rva - ft)
        require(ft <= rva and unpack_from('<I', raw, rva) == (name_rva,)
                and raw.startswith(name.encode() + b'\0', name_rva + 2), 'import-name')
    for offset, target in ((0x4a7e78, 0x419df0), (0x4a7e84, 0x41a010),
                           (0x4a7e98, 0x419bb0), (0x4a7fb8, 0x41aab0)):
        require(unpack_from('<I', raw, offset) == (target,), 'vtable')
    require(raw.startswith(b'paths.xml\0', 0x4a6c38) and raw.startswith(b'rb\0', 0x4a7744), 'literals')


@dataclass(frozen=True)
class Evidence:
    rows: dict
    code: dict
    sites: dict
    service_pcs: set
    outside: list
    family: list


def load(root):
    raw = pinned(root, IMAGE)
    imports(raw)
    catalog = pinned(root, W12 + 'vfs_bootstrap_catalog.hpp')
    require(catalog.count(b'std::array<std::uint8_t, 281> game_data{') == 1
            and catalog.count(b'module_paths_xml{detail::game_data};') == 1, 'module-size')
    for file in (k for k in PINS if k.endswith('/functions.tsv')):
        owners = {int(s[0], 16): s[-1] for s in (line.split(b'\t') for line in pinned(root, file).splitlines()[1:])}
        for lo, (hi, owner, _) in WINDOWS.items():
            require(any(int(a, 16) <= lo < hi <= int(b, 16)+1 for a, b in
                        (interval.split(b'-') for interval in owners[owner].split(b';'))), 'ownership')
    # Only two pinned gzip members contain these records.
    listing = pinned(root, W6 + 'indexed/sho.text.jsonl.gz')
    rows, code = {}, {}
    for line in gzip.decompress(listing[:440834+522894]).splitlines():
        pc = int(line[1:line.index(b',')])
        if window(pc) is not None:
            require(pc not in rows, 'duplicate-listing')
            rows[pc] = json.loads(line)
            code[pc] = raw[pc-0x400000:pc-0x400000+rows[pc][1]]
    services = set()
    names = tuple(b'MSVCR80.dll!' + name.encode() for name in IMPORTS)
    for line in pinned(root, W12 + 'services.tsv').splitlines()[1:]:
        require(not line.endswith(names), 'registered-family')
        services.add(int(line.split(b'\t', 1)[0], 16))
    sites, outside, family = {}, [], []
    table = BytesIO(pinned(root, W12 + 'sites.tsv'))
    require(table.readline().split() == b'va size ops owner mnemonic kind target reason'.split(), 'site-schema')
    for line in table:
        if b'MSVCR80.dll!' in line and line.rstrip(b'\r\n').endswith(names):
            family.append(line.decode().rstrip('\r\n').split('\t'))
        # Exact PC membership; inspect the target column even for outside callers.
        if not (line.startswith((b'0x404', b'0x418', b'0x419', b'0x41a')) or
                b'\t0x41a' in line or b'\t0x419' in line):
            continue
        parts = line.decode().rstrip('\r\n').split('\t')
        pc = int(parts[0], 16)
        if pc in rows:
            require(pc not in sites, 'duplicate-site')
            sites[pc] = parts
        if parts[6]:
            target = int(parts[6], 16)
            for lo in (0x419bb0, 0x41a010):
                if lo < target < WINDOWS[lo][0] and parts[3] != hex(lo):
                    outside.append(parts)
    return Evidence(rows, code, sites, services, outside, family)


def reg(n):
    return ['register', n, 4]


def const(n):
    return ['const', n, 4]


ESP = reg(16)
RAM = ['space', 'ram', 0]
DOWN = ['INT_SUB', ESP, [ESP, const(4)]]


def indirect(e, pc, source, encoded):
    temporary = ['unique', 388864, 4]
    expect = [['COPY', temporary, [source]], DOWN,
              ['STORE', None, [RAM, ESP, const(pc + len(encoded))]], ['CALLIND', None, [temporary]]]
    require(e.code[pc] == encoded, 'call-encoding')
    require(e.rows[pc] == [pc, len(encoded), 'CALL', expect], 'call-shape')


def push(e, pc, source, encoded):
    tmp = ['unique', 267520 if source[0] == 'register' else (543488 if len(encoded) == 2 else 544512), 4]
    require(e.code[pc] == encoded and e.rows[pc] == [pc, len(encoded), 'PUSH', [
        ['COPY', tmp, [source]], DOWN, ['STORE', None, [RAM, ESP, tmp]]]], 'push-source')


def touches(rows, off, start, end):
    # Overlap includes partial-width and unaligned register references, not just exact offset hits.
    result = []
    for pc, _, _, ops in rows.values():
        if not start <= pc < end:
            continue
        for _, out, inputs in ops:
            for node in [out, *inputs]:
                if node is not None and node[0] == 'register' and node[1] < off+4 and node[1]+node[2] > off:
                    require(node == reg(off), 'partial-register')
                    if not result or result[-1] != pc:
                        result.append(pc)
    return result


def check(e):
    require(not e.outside, 'incoming-interior')
    require(all(line[5] == 'stop' for line in e.family), 'family-grant')
    require(not e.service_pcs.intersection(set(CALLS) | {0x404371, 0x4043ab, 0x41a0bf, 0x41a0d9}), 'service-grant')
    require(e.sites.keys() == e.rows.keys(), 'site-cover')
    for pc, (_, size, mnemonic, ops) in e.rows.items():
        require(e.sites[pc][:5] == [hex(pc), str(size), str(len(ops)), hex(WINDOWS[window(pc)][1]), mnemonic], 'site-join')
    for pc, (name, _, _, cleanup, removed) in CALLS.items():
        slot = IMPORTS[name]
        if name == 'fseek':
            indirect(e, pc, reg(24), b'\xff\xd6')
            why = 'not-near-direct-call'
        else:
            indirect(e, pc, ['ram', slot, 4], b'\xff\x15' + pack('<I', slot))
            why = 'import:MSVCR80.dll!' + name
        require(e.sites[pc][5:] == ['stop', '', why], 'stop-reason')
        require(e.code[cleanup] == bytes((0x83, 0xc4, removed)) and
                e.rows[cleanup][3][2] == ['INT_ADD', ESP, [ESP, const(removed)]], 'cleanup')
    for pc, off, code in ((0x404371, 0, b'\xff\xd0'), (0x4043ab, 8, b'\xff\xd2'),
                          (0x41a0bf, 0, b'\xff\xd0'), (0x41a2a7, 0, b'\xff\xd0')):
        indirect(e, pc, reg(off), code)
        require(e.sites[pc][5:] == ['stop', '', 'not-near-direct-call'], 'indirect-grant')
    require(e.code[0x41a0d9] == b'\x8b\x35\x4c\x46\x8a\x00' and
            e.rows[0x41a0d9][3] == [['COPY', reg(24), [['ram', IMPORTS['fseek'], 4]]]] and
            e.sites[0x41a0d9][5:] == ['stop', '', 'import-value:MSVCR80.dll!fseek'], 'seek-definition')
    for pc in (0x41a0e3, 0x41a0e6, 0x41a0f3, 0x41a114, 0x41a192, 0x41a232, 0x41a279, 0x41a841):
        push(e, pc, reg(28), b'\x57')
    for pc in (0x419c0d, 0x41a235, 0x41a23d):
        push(e, pc, reg(0), b'\x50')
    for pc in (0x419bfa, 0x41a840):
        push(e, pc, reg(24), b'\x56')
    for pc, literal in ((0x41a0df, 2), (0x41a0e1, 0), (0x41a0ed, 0), (0x41a0f1, 0), (0x41a233, 1)):
        push(e, pc, const(literal), bytes((0x6a, literal)))
    for pc, pointer in ((0x40433d, 0x8a6c38), (0x41a0b7, 0x8a7744)):
        push(e, pc, const(pointer), b'\x68' + pack('<I', pointer))
    for pc, dst, src in ((0x419c1b, 24, 0), (0x419c33, 0, 24), (0x41a0c3, 28, 0),
                         (0x41a0ef, 20, 0), (0x41a161, 24, 0), (0x41a244, 20, 0)):
        require(e.rows[pc][3] == [['COPY', reg(dst), [reg(src)]]], 'carrier-copy')
    for pc, off, source in ((0x41a0f4, 0x30, 20), (0x41a169, 0x2c, 24),
                            (0x41a181, 0x24, 0), (0x41a236, 0x2c, 0)):
        ptr, tmp = ['unique', 30208, 4], ['unique', 41728, 4]
        require(e.rows[pc][3] == [['INT_ADD', ptr, [const(off), ESP]], ['COPY', tmp, [reg(source)]],
                                   ['STORE', None, [RAM, ptr, tmp]]], 'stack-store')
    # Exact collars around the signed chunk selection, destination source,
    # read outcome and back edge. No substitution of register or memory values.
    for pc, literal in ((0x41a173, '8b4608'), (0x41a1fe, '33db'), (0x41a200, '395c2414'),
                        (0x41a204, 'bd01000000'), (0x41a209, '7e4c'), (0x41a20b, 'c744241c00000200'),
                        (0x41a213, '8b442414'), (0x41a217, '2bc3'), (0x41a219, '89442420'),
                        (0x41a21d, '3d00000200'), (0x41a222, '8d44241c'), (0x41a226, '7f04'),
                        (0x41a228, '8d442420'), (0x41a22c, '8b00'), (0x41a22e, '8b542424'),
                        (0x41a23a, '8d0413'), (0x41a249, '85ed'), (0x41a24b, '740a'),
                        (0x41a24d, '035c2420'), (0x41a251, '3b5c2414'), (0x41a255, '7cbc'),
                        (0x41a260, '85ed'), (0x41a262, '7515')):
        require(e.code[pc].hex() == literal, 'read-collar')
    for off, lo, hi, expected in (
        (24, 0x419c1b, 0x419c41, [0x419c1b, 0x419c2b, 0x419c33]),
        (24, 0x41a0d9, 0x41a161, [0x41a0d9, 0x41a0e4, 0x41a0f8]),
        (28, 0x41a0c3, 0x41a280, [0x41a0c3, 0x41a0ca, 0x41a0d2, 0x41a0e3, 0x41a0e6, 0x41a0f3,
                                  0x41a114, 0x41a192, 0x41a199, 0x41a1a3, 0x41a232, 0x41a279])):
        require(touches(e.rows, off, lo, hi) == expected, 'register-footprint')
    # No unreviewed insertions in either the def/use interval or the interval between
    # the last ESI call and the two positive-branch full replacements of ESI.
    require([pc for pc, row in e.rows.items() if 0x41a0d9 <= pc < 0x41a161 and row[2] == 'CALL'] ==
            [0x41a0e4, 0x41a0e7, 0x41a0f8, 0x41a103, 0x41a10f, 0x41a115, 0x41a132, 0x41a15c], 'call-boundaries')
    require(e.sites[0x41a15c][5:] == ['call', '0x41a830', ''] and
            e.sites[0x41a132][5:] == ['stop', '0x694fd8', 'call-thunk'] and
            e.sites[0x41a88f][5:] == ['stop', '0x694b89', 'call-thunk'] and
            e.sites[0x419d20][5:] == ['stop', '', 'instruction:RDTSC'], 'barriers')
    for lo, (hi, _, digest) in WINDOWS.items():
        group = [row for pc, row in e.rows.items() if lo <= pc < hi]
        require(group[0][0] == lo and [r[0]+r[1] for r in group] == [r[0] for r in group[1:]]+[hi], 'gap')
        require(sha256(json.dumps(group, separators=(',', ':')).encode()).hexdigest() == digest, 'window-ir')
    exact_sites = ''.join('\t'.join(line)+'\n' for pc, line in e.sites.items() if window(pc) in (0x419bb0, 0x41a010))
    require(sha256(exact_sites.encode()).hexdigest() == 'cf287c24796889a25de6ea1b2c99b8627c76b6887d8fba16d7bc260922aa6470', 'owner-sites')


def receipt(e):
    return {
        'status': 'matched-closed', 'grants': [], 'input_sha256': PINS,
        'windows': {hex(lo): {'end_exclusive': hex(hi), 'owner': hex(owner), 'ir_sha256': digest,
                              'rows': sum(lo <= pc < hi for pc in e.rows)} for lo, (hi, owner, digest) in WINDOWS.items()},
        'W12_family_stops_by_reason': dict(sorted(Counter(s[7] for s in e.family).items())),
        'outside_direct_targets_into_open_or_read_interior': e.outside,
        'stream_calls': [{'pc': hex(pc), 'name': name, 'slot': hex(IMPORTS[name]), 'bytes': e.code[pc].hex(),
                          'owner': e.sites[pc][3], 'resume': hex(pc + len(e.code[pc])), 'abi': 'cdecl',
                          'args': args, 'callee_pop': 0, 'return_slot_minus_P': hex(extent),
                          'cleanup_pc': hex(cleanup), 'cleanup_bytes': hex(removed), 'denial': e.sites[pc][7]}
                         for pc, (name, args, extent, cleanup, removed) in CALLS.items()],
        'binding': {'ESI_definition': '0x41a0d9', 'uses': ['0x41a0e4', '0x41a0f8'],
                    'interposed': '0x41a0e7', 'callee_saves_ESI_EDI': ['0x41a840', '0x41a841'],
                    'positive_branch_replacements': ['0x41a161', '0x41a165']},
        'module_bytes': 281, 'first_read_only': ['data', 281, 1, 'EDI'],
        'unproven': ['reachability', 'dynamic receiver and string', 'exact live carrier and frame',
                     'barrier preservation', 'guest block origin, nonaliasing and lifetime']}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('root', type=Path)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument('--negative', action='store_true')
    mode.add_argument('--denials', action='store_true')
    args = parser.parse_args()
    evidence = load(args.root)
    check(evidence)
    if args.denials:
        # The two ESI calls do not name an import in W12. Other register users
        # are out of scope; do not infer a target from a register name alone.
        print('va\towner\tmnemonic\trole\tkind\treason')
        records = evidence.family + [evidence.sites[pc] for pc in (0x41a0e4, 0x41a0f8)]
        for site in sorted(records, key=lambda row: int(row[0], 16)):
            pc = int(site[0], 16)
            role = CALLS[pc][0] if pc in CALLS else ('ESI-definition' if pc == 0x41a0d9 else 'outside')
            print(site[0], site[3], site[4], role, site[5], site[7], sep='\t')
    elif args.negative:
        print('case\trefusal')
        for name, expected, changed in negatives(evidence):
            try:
                check(changed)
            except Refused as exc:
                require(str(exc) == expected, name + ': ' + str(exc))
                print(name, exc, sep='\t')
            else:
                raise Refused('accepted mutation: ' + name)
    else:
        print(json.dumps(receipt(evidence), indent=2))


def negatives(e):
    # Replace inert metadata in memory only. No file mutations or use as a program.
    def change(bucket, pc, *path, value):
        def nested(seq, indices):
            if not indices:
                return value
            copy = list(seq)
            copy[indices[0]] = nested(seq[indices[0]], indices[1:])
            return copy
        mapping = getattr(e, bucket)
        return replace(e, **{bucket: {**mapping, pc: nested(mapping[pc], path)}})

    for pc in CALLS:
        yield f'{pc:x}:other-call-form', 'call-encoding', change('code', pc, value=b'\xff\xd0')
        yield f'{pc:x}:wrong-resume', 'call-shape', change('rows', pc, 3, 2, 2, 2, 1, value=0)
    for pc in (0x41a0df, 0x41a0e1, 0x41a0f3, 0x41a233, 0x41a235, 0x41a23d, 0x41a279, 0x41a840, 0x41a841):
        yield f'{pc:x}:argument-or-save', 'push-source', change('rows', pc, 3, 0, 2, 0, value=reg(4))
    for pc in (0x41a0f4, 0x41a181, 0x41a236):
        yield f'{pc:x}:store-over-argument', 'stack-store', change('rows', pc, 3, 0, 2, 0, value=const(0))
    for pc in (0x41a0fa, 0x41a122, 0x41a1a0, 0x41a246, 0x41a28e):
        yield f'{pc:x}:wrong-pop', 'cleanup', change('rows', pc, 3, 2, 2, 1, value=const(0))
    yield 'interior-branch', 'incoming-interior', replace(e, outside=[['foreign', '0x41a0f8']])
    yield 'service-added', 'service-grant', replace(e, service_pcs=e.service_pcs | {0x41a0e4})
    yield 'wrong-owner', 'site-join', change('sites', 0x41a0e4, 3, value='0x419bb0')
    yield 'rewritten-seek', 'seek-definition', change('rows', 0x41a0d9, 3, 0, 2, 0, 1, value=IMPORTS['fclose'])
    yield 'renamed-ftell', 'stop-reason', change('sites', 0x41a0e7, 7, value='import:MSVCR80.dll!fclose')
    yield 'partial-SI-overlap', 'partial-register', change('rows', 0x41a0fd, 3, 0, 1, value=['register', 25, 1])
    yield 'partial-DI-overlap', 'partial-register', change('rows', 0x41a1f4, 3, 1, 2, 0, value=['register', 28, 2])
    yield 'ESI-leak', 'register-footprint', change('rows', 0x41a0fd, 3, 2, 2, 0, value=reg(24))
    yield 'EDI-leak', 'register-footprint', change('rows', 0x41a0fd, 3, 2, 2, 0, value=reg(28))
    for pc in (0x41a173, 0x41a20b, 0x41a226, 0x41a22e, 0x41a23a, 0x41a24d, 0x41a255, 0x41a262):
        yield f'{pc:x}:changed-collar', 'read-collar', change('code', pc, value=b'')
    yield 'changed-loop', 'window-ir', change('rows', 0x41a255, 3, -1, 2, 0, 1, value=0x41a23e)
    yield 'changed-destination', 'window-ir', change('rows', 0x41a23a, 3, 0, 2, 0, value=reg(16))
    yield 'constructor-redirected', 'barriers', change('sites', 0x41a15c, 6, value='0x41a010')
    yield 'cleanup-thunk-enabled', 'owner-sites', change('sites', 0x41a10f, 5, value='service')


if __name__ == '__main__':
    main()
