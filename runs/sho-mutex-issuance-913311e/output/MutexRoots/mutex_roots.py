"""Static W31 root proof. No disassembler, generated code or guest execution."""
import argparse
import csv
import gzip
import hashlib
import io
import json
import struct
from pathlib import Path
from typing import NamedTuple

W29 = Path('runs/sho-numeric-abi-913311e')
EXPORT = Path('runs/sho-script-owners-913311e/export')
INDEX = 'c8b9a7b9984fb2e1610e018f74aec72a043f7b26f8507ef1e29850ab5771d109'
SITES = '399daf68fc1c7c8110b3120f9edf27bd8423d8f3d0a6bb98172dc4b9e2ae8bbb'
CATALOG = 'd489b379ce00546dae3168bddfa6fcdd0e27c126bc54d7993a03823d9332548d'
CREATE, CLOSE = 0x8a40fc, 0x8a40f8
NAMES = {CREATE: 'KERNEL32.dll!CreateMutexA', CLOSE: 'KERNEL32.dll!CloseHandle'}
ATEXIT = 0x694c8c
SLOTS = (4, 5, 6, 474, 846, 848, 850, 914, 1171, 1178, 1179, 1184, 1194, 1210, 1213, 1223, 1247)


class Refusal(ValueError):
    pass


def require(condition, reason):
    if not condition:
        raise Refusal(reason)


def sha(raw):
    return hashlib.sha256(raw).hexdigest()


def read(path, expected):
    raw = path.read_bytes()
    require(sha(raw) == expected, f'input seal: {path}')
    return raw


def rows(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


def dword(data, offset):
    return struct.unpack_from('<I', data, offset)[0]


def le(n):
    return struct.pack('<I', n)


def imports(image):
    # This sealed PE has identity file offsets for .text and .rdata only.
    nt = dword(image, 60)
    opt = nt + 24
    require(image[nt:nt+6] == b'PE\0\0\x4c\x01' and image[opt:opt+2] == b'\x0b\x01'
            and dword(image, opt+28) == 0x400000, 'PE32')
    sections = opt + int.from_bytes(image[nt+20:nt+22], 'little')
    for i, bounds in enumerate(((0x4a27f7, 0x1000, 0x4a3000, 0x1000),
                                (0x168d02, 0x4a4000, 0x169000, 0x4a4000),
                                (0x67b24, 0x60d000, 0x47000, 0x60d000))):
        offset = sections + 40*i
        require(struct.unpack_from('<4I', image, offset+8) == bounds, 'section bounds')
    require(dword(image, offset+36) & 0xc0000000 == 0xc0000000, 'data permissions')

    def string(i):
        require(0x4a4000 <= i < 0x60cd02, 'import RVA')
        return image[i:image.index(0, i, 0x60cd02)].decode('ascii')

    names = {}
    p = dword(image, opt+104)
    while image[p:p+20] != bytes(20):
        lookup, _, _, library, iat = struct.unpack_from('<5I', image, p)
        dll = string(library)
        for offset in range(0, 0x169000, 4):
            name = dword(image, lookup+offset)
            if not name:
                break
            if name < 0x80000000:
                label = dll + '!' + string(name+2)
                slot = 0x400000 + iat + offset
                if slot in NAMES or label in NAMES.values():
                    require(dword(image, iat+offset) == name and slot not in names, 'ILT/IAT disagreement')
                    names[slot] = label
        p += 20
    require(names == NAMES, 'named imports')


def typed_rows(export, wanted):
    index = export / 'indexed'
    listing = read(index/'sho.text.jsonl.gz', 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a')
    side = read(index/'sho.text.jsonl.gz.widths', 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f')
    table = read(index/'sho.text.jsonl.gz.tsv', '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665')
    bands = {va & ~65535 for va in wanted}
    out = {}
    for member in rows(table):
        if int(member['band_va'], 16) not in bands:
            continue
        i = int(member['file_offset'])
        pos = int(member['widths_offset'])
        data = gzip.decompress(listing[i:i+int(member['compressed_bytes'])])
        for line in data.splitlines():
            pc = int(line[1:line.index(b',')])
            end = pos + line.count(b'["space",')
            if pc in wanted:
                require(pc not in out, 'duplicate IR PC')
                out[pc] = line, side[pos:end]
            pos = end
        require(pos == int(member['widths_offset']) + int(member['widths_bytes']), 'selector consumption')
    return out


# Exact typed DAGs, including concrete def-use identity and original selector widths.
def node(tag, n, width=4):
    return [tag, n, width]


def const(n, width=4):
    return node('const', n, width)


def ram(n, width=4):
    return node('ram', n, width)


def temp(n):
    return node('unique', n)


def copy(dst, src):
    return ['COPY', dst, [src]]


EAX, ECX, ESP, IP = (node('register', i) for i in (0, 4, 16, 644))
SPACE = node('space', 'ram', 0)
UP = ['INT_ADD', ESP, [ESP, const(4)]]
DOWN = ['INT_SUB', ESP, [ESP, const(4)]]
POP = [copy(temp(541440), const(0)), ['LOAD', temp(541440), [SPACE, ESP]], UP, copy(ECX, temp(541440))]
RET = [['LOAD', IP, [SPACE, ESP]], UP, ['RETURN', None, [IP]]]


def stack(src):
    return [DOWN, ['STORE', None, [SPACE, ESP, src]]]


def push(src, tmp):
    return [copy(temp(tmp), src), *stack(temp(tmp))]


def indirect(pc, slot):
    t = temp(388864)
    return [copy(t, ram(slot)), *stack(const(pc+6)), ['CALLIND', None, [t]]]


def direct(pc, target):
    return [*stack(const(pc+5)), ['CALL', None, [ram(target)]]]


class Rule(NamedTuple):
    pc: int
    owner: int
    resume: int
    slot: int
    service: str
    save: int
    cell: int
    registration: int
    exit: int
    close: int


def projection(rules):
    def row(fields):
        return '\t'.join(hex(n) if isinstance(n, int) else n for n in fields) + '\n'
    return (row(Rule._fields) + ''.join(map(row, rules))).encode('ascii')


def approve(data, digest, universe):
    require(sha(data) == digest, 'approval seal')
    lines = data.splitlines(keepends=True)
    require(lines and lines[0] == projection([]), 'approval header/count')
    allowed = {projection([r]).splitlines(keepends=True)[1]: r for r in universe}
    require(all(line in allowed for line in lines[1:]), 'unproven record')
    rules = [allowed[line] for line in lines[1:]]
    require(all(a.pc < b.pc for a, b in zip(rules, rules[1:])), 'approval order or duplicate')
    return rules


def store_cell(raw):
    require(len(raw) == 5 and raw[0] == 0xa3, 'not absolute full EAX save')
    cell = dword(raw, 1)
    require(cell % 4 == 0 and 0xa0d000 <= cell <= 0xa74b24-4, 'aligned .data')
    return cell


def exact(observed, pc, length, mnemonic, graph, widths):
    line = json.dumps([pc, length, mnemonic, graph], separators=(',', ':')).encode('ascii')
    require(observed == (line, widths), f'typed graph/selector {pc:#x}')


class Proof:
    def __init__(self, image, export, entries):
        self.image = image
        self.ends = {}
        fields = read(export/'functions.tsv', '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226')
        intervals = []
        for f in rows(fields):
            start = int(f['entry_va'], 16)
            for bounds in f['inclusive_ranges'].split(';'):
                a, b = (int(x, 16) for x in bounds.split('-'))
                intervals.append((a, b, start))
            if start in entries:
                require(start not in self.ends and start == a and f['thunk'] == '0'
                        and int(f['body_byte_count']) == b-a+1 and ';' not in f['inclusive_ranges'], 'owner shape')
                if start == ATEXIT:
                    require(f['name'] == '_atexit', 'registration identity')
                self.ends[start] = b+1
        require(self.ends.keys() == entries, 'missing owner')
        wanted = {pc for a, end in self.ends.items() for pc in range(a, end)}
        for lo, hi, start in intervals:
            if hi >= ATEXIT and lo < 0x8a37f7:
                require(all(start == a or lo >= end or hi < a for a, end in self.ends.items()),
                        'overlapping function ownership')
        self.ir = typed_rows(export, wanted)
        self.sites = {}

    def at(self, pc, size):
        return self.image[pc-0x400000:pc-0x400000+size]

    def check(self, pc, raw, mnemonic, graph, widths=b'', kind='native', target='', reason=''):
        end = pc + len(raw)
        require(self.start <= pc < end <= self.ends[self.start] and self.at(pc, len(raw)) == raw,
                f'bytes/owner {pc:#x}')
        exact(self.ir.get(pc), pc, len(raw), mnemonic, graph, widths)
        self.sites[pc] = '\t'.join((hex(pc), str(len(raw)), str(len(graph)), hex(self.start), mnemonic,
                                    kind, target, reason)).encode('ascii')
        return end

    def call(self, pc, slot):
        return self.check(pc, b'\xff\x15'+le(slot), 'CALL', indirect(pc, slot), b'\x08',
                          'stop', '', 'import:'+NAMES[slot])

    def rel(self, pc, target):
        return self.check(pc, b'\xe8'+struct.pack('<i', target-pc-5), 'CALL', direct(pc, target),
                          b'\x08', 'call', hex(target))

    def ret(self, pc):
        require(self.check(pc, b'\xc3', 'RET', RET, b'\x08', 'ret') == self.ends[self.start], 'owner end')

    def registration(self):
        self.start = ATEXIT
        graph = [['INT_ADD', temp(30208), [const(4), ESP]], ['LOAD', temp(94720), [SPACE, temp(30208)]],
                 *push(temp(94720), 267520)]
        pc = self.check(ATEXIT, b'\xff\x74\x24\x04', 'PUSH', graph, b'\x04\x08')
        pc = self.rel(pc, 0x694bed)
        require(self.at(pc, 6) == bytes.fromhex('f7d81bc0f7d8'), 'registration arithmetic bytes')
        self.check(pc+6, b'\x59', 'POP', POP, b'\x08')
        require(self.at(pc+7, 1) == b'\x48', 'registration suffix')
        self.ret(pc+8)

    def root(self, owner, slot_index):
        self.start = owner
        pc = owner
        for _ in range(3):
            pc = self.check(pc, b'\x6a\0', 'PUSH', push(const(0), 543488), b'\x08')
        resume = self.call(pc, CREATE)
        first_save = self.at(resume, 1) == b'\xa3'
        save = resume if first_save else resume+5
        cell = store_cell(self.at(save, 5))
        if cell < 0xa54000:
            require(self.at(cell, 4) == bytes(4), 'nonzero file-backed .data')
        self.check(save, b'\xa3'+le(cell), 'MOV', [copy(ram(cell), EAX)])
        if first_save:
            self.check(save+5, b'\xb8'+le(256), 'MOV', [copy(EAX, const(256))])
        arg = save+10 if first_save else resume
        exit_va = dword(self.at(arg, 5), 1)
        self.check(arg, b'\x68'+le(exit_va), 'PUSH', push(const(exit_va), 544512), b'\x08')
        pos = max(save, arg)+5
        pos = self.check(pos, b'\xc6\x05'+le(cell+4)+b'\0', 'MOV', [copy(ram(cell+4, 1), const(0, 1))])
        if first_save:
            for offset in (8, 12):
                pos = self.check(pos, b'\xa3'+le(cell+offset), 'MOV', [copy(ram(cell+offset), EAX)])
        elif pos+7 != self.ends[owner]:
            for offset, value in ((8, 256), (12, 1024)):
                pos = self.check(pos, b'\xc7\x05'+le(cell+offset)+le(value), 'MOV',
                                 [copy(ram(cell+offset), const(value))])
        pop = self.rel(pos, ATEXIT)
        self.ret(self.check(pop, b'\x59', 'POP', POP, b'\x08'))
        self.start = exit_va
        if slot_index in (1641, 1643):
            self.check(exit_va, b'\xa1'+le(cell-8), 'MOV', [copy(EAX, ram(cell-8))])
            require(self.at(exit_va+5, 4) == b'\x85\xc0\x74\x1e', 'excluded exit branch')
            self.call(exit_va+45, CLOSE)
            return None
        load_end = self.check(exit_va, b'\xa1'+le(cell), 'MOV', [copy(EAX, ram(cell))])
        close = self.check(load_end, b'\x50', 'PUSH', push(EAX, 267520), b'\x08')
        after = self.call(close, CLOSE)
        if after+1 != self.ends[exit_va]:
            # Extra guarded cleanup is not granted. Pin both branch paths' stack shape.
            suffix = (b'\xa1'+le(cell-12)+bytes.fromhex('85c0740950e8')+struct.pack('<i', 0x694fc6-after-15)
                      +bytes.fromhex('83c404')+b''.join(b'\xc7\x05'+le(cell-k)+le(0) for k in (12, 8, 4)))
            require(self.at(after, len(suffix)) == suffix, 'guarded exit suffix')
            after += len(suffix)
        self.ret(after)
        return Rule(pc, owner, resume, CREATE, 'mutex_create', save, cell, pos, exit_va, close)


def derive(root):
    sealed = root / W29
    index = json.loads(read(sealed/'INDEX.json', INDEX))
    image = read(root/'Storm Hawks Sky Race/dev/game/sho.exe', index['input_sha256'])
    imports(image)
    ctors = read(sealed/'checks/constructors.tsv', 'edb83d815bf4efc87eb76cc0a75d89235817769f695157d1542bf7da72518ebe')
    slots = {i: value for i, (value,) in enumerate(struct.iter_unpack('<I', image[0x4a4a48:0x4a68d0])) if value}
    require(len(slots) == len(set(slots.values())) == 1301, 'constructor census')
    candidates = {}
    entries = {ATEXIT}
    for r in rows(ctors):
        i, owner = int(r['slot_index']), int(r['root'], 16)
        require(slots.pop(i) == owner and int(r['slot_va'], 16) == 0x8a4a48+4*i, 'constructor table')
        if r['first_effect'] == 'import:'+NAMES[CREATE]:
            require(r['class'] == 'blocked-certain' and r['first_site'] == hex(owner+6)
                    and r['first_owner'] == hex(owner) and r['first_mnemonic'] == 'CALL', 'first stop')
            candidates[i] = owner
            entries.add(owner)
            resume = owner+12-0x400000
            entries.add(dword(image, resume + (11 if image[resume] == 0xa3 else 1)))
    require(not slots and tuple(candidates) == (*SLOTS, 1641, 1643) and len(entries) == 39, 'root census')
    proof = Proof(image, root/EXPORT, entries)
    proof.registration()
    accepted = [rule for i, owner in candidates.items() if (rule := proof.root(owner, i)) is not None]
    require(len(accepted) == 17 and len({r.cell for r in accepted}) == 17
            and sorted(accepted) == accepted, 'root order or aliases')
    proof.sites[0x694bff] = b'0x694bff\t6\t1\t0x694bed\tMOV\tstop\t\timport-value:MSVCR80.dll!_decode_pointer'
    proof.sites[0x694da1] = b'0x694da1\t5\t3\t0x694ce9\tCALL\tstop\t0x69572e\toffline:crt.constructor_dispatch'
    string_ctor = b'import:MSVCP80.dll!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@'
    proof.sites[0x88e82a] = b'0x88e82a\t6\t4\t0x88e820\tCALL\tstop\t\t'+string_ctor+b'PBD@Z'
    proof.sites[0x88e845] = b'0x88e845\t6\t4\t0x88e840\tCALL\tstop\t\t'+string_ctor+b'XZ'
    return accepted, proof.sites


def generated(folder, sites_sha=None, catalog_sha=None):
    catalog = folder/'generated.json'
    files = json.loads(read(catalog, catalog_sha) if catalog_sha else catalog.read_bytes())['files']
    require(not sites_sha or sites_sha == files['sites.tsv'], 'catalog site seal')
    sites = read(folder/'sites.tsv', files['sites.tsv'])
    services = read(folder/'services.tsv', files['services.tsv'])
    return sites, services


def baseline(sites, services, expected):
    require(b'mutex_create' not in services and b'!CreateMutexA' not in services, 'prior grant')
    require(sites.count(b'\timport:KERNEL32.dll!CreateMutexA\n') == 37
            and sites.count(b'\timport-value:KERNEL32.dll!CreateMutexA\n') == 2, 'create role census')
    # Check exact site identity, not arbitrary substring presence. Seals bind the full tables.
    remaining = dict(expected)
    for line in io.BytesIO(sites):
        if line.startswith((b'0x88', b'0x89', b'0x8a', b'0x694')):
            pc = int(line[:line.index(b'\t')], 16)
            if pc in expected:
                require(remaining.pop(pc, None) == line[:-1], f'baseline site {pc:#x}')
    require(not remaining, 'missing baseline sites')


def post(folder, sites, services, expected, approved):
    after, manifest = generated(folder)
    changed = {expected[r.pc]+b'\n': expected[r.pc].split(b'\tstop\t')[0]+b'\tservice\t\t\n' for r in approved}
    stream = io.BytesIO(after)
    for before in io.BytesIO(sites):
        require(stream.readline() == changed.get(before, before), 'unexpected post-site delta')
    require(not stream.read(1), 'extra post site')
    header, *prior = services.splitlines(keepends=True)
    added = [f'{r.pc:#x}\tmutex_create\t{NAMES[CREATE]}\n'.encode('ascii') for r in approved]
    require(manifest == header+b''.join(sorted(prior+added, key=lambda line: int(line.split(b'\t', 1)[0], 16))),
            'post-service table')
    return sha(after)


def controls():
    rejected = []

    def reject(label, fn, *args):
        try:
            fn(*args)
        except Refusal:
            rejected.append(label)
        else:
            raise Refusal('negative accepted: '+label)

    a = Rule(0x1016, 0x1010, 0x101c, 0x3000, 'mutex_create', 0x1021, 0x4010, 0x1030, 0x2010, 0x2016)
    b = Rule(*(v+256 if isinstance(v, int) else v for v in a))._replace(slot=a.slot)
    for subset in ([], [a], [b], [a, b]):
        payload = projection(subset)
        require(approve(payload, sha(payload), [a, b]) == subset, 'synthetic approval')
    for label, raw in [('missing header', b''), ('blank line', projection([])+b'\n'),
                       ('duplicate', projection([a, a])), ('unsorted', projection([b, a])),
                       ('CRLF', projection([a]).replace(b'\n', b'\r\n')), ('truncated', projection([a])[:-1]),
                       ('zero padded', projection([a]).replace(b'0x1016', b'0x01016'))]:
        reject(label, approve, raw, sha(raw), [a, b])
    reject('digest', approve, projection([a]), '0'*64, [a])
    for i, field in enumerate(a._fields):
        value = a[i]+1 if isinstance(a[i], int) else 'other'
        raw = projection([a._replace(**{field: value})])
        reject('wrong '+field, approve, raw, sha(raw), [a, b])
    for name, value in [('partial', b'\xa2'+le(0xa20100)), ('misaligned', b'\xa3'+le(0xa20101)),
                        ('outside', b'\xa3'+le(0x3000))]:
        reject(name, store_cell, value)
    for name, graph, bad in [('slot', indirect(a.pc, a.slot), indirect(a.pc, a.slot+4)),
                             ('return', indirect(a.pc, a.slot), indirect(a.pc+1, a.slot)),
                             ('narrow null', push(const(0), 1), push(const(0, 1), 1)),
                             ('nonzero', push(const(0), 1), push(const(1), 1)),
                             ('callee', direct(a.registration, 8192), direct(a.registration, 8193)),
                             ('reordered', indirect(a.pc, a.slot), list(reversed(indirect(a.pc, a.slot)))),
                             ('def-use', push(EAX, 10), [copy(temp(11), EAX), *stack(temp(10))])]:
        tag, size = ('PUSH', 2) if graph[0][1] in (temp(1), temp(10)) else ('CALL', 5 if len(graph)==3 else 6)
        line = json.dumps([a.pc, size, tag, graph], separators=(',', ':')).encode('ascii')
        exact((line, b'\x08'), a.pc, size, tag, graph, b'\x08')
        reject(name, exact, (line, b'\x08'), a.pc, size, tag, bad, b'\x08')
        reject(name+' selector', exact, (line, b'\x04'), a.pc, size, tag, graph, b'\x08')
    return rejected


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--root', type=Path, required=True)
    cli.add_argument('--baseline', type=Path, required=True)
    cli.add_argument('--baseline-sha', required=True)
    cli.add_argument('--baseline-catalog-sha', required=True)
    mode = cli.add_mutually_exclusive_group(required=True)
    mode.add_argument('--propose', type=Path)
    mode.add_argument('--approved', type=Path)
    cli.add_argument('--approved-sha')
    cli.add_argument('--post', type=Path)
    args = cli.parse_args()
    require(bool(args.approved) == bool(args.approved_sha) and (args.approved or not args.post), 'approval options')
    negatives = controls()
    universe, expected = derive(args.root)
    frozen = args.root/W29/'generated'
    original = generated(frozen, SITES, CATALOG)
    baseline(*original, expected)
    base = args.root/args.baseline
    if base.resolve() == frozen.resolve():
        require((args.baseline_sha, args.baseline_catalog_sha) == (SITES, CATALOG), 'W29 seal')
        current = original
    else:
        del original
        current = generated(base, args.baseline_sha, args.baseline_catalog_sha)
        baseline(*current, expected)
    proposal = projection(universe)
    result = dict(roots=len(universe), slots=SLOTS, excluded=[1641, 1643], sites=len(expected),
                  proposal_sha=sha(proposal), baseline_sha=args.baseline_sha, baseline_catalog_sha=args.baseline_catalog_sha,
                  imports={hex(k): v for k,v in NAMES.items()}, negative_controls=negatives)
    if args.propose:
        args.propose.write_bytes(proposal)
    else:
        approved = approve(args.approved.read_bytes(), args.approved_sha, universe)
        result.update(approved_sha=args.approved_sha, approved=len(approved))
        if args.post:
            result['post_sha'] = post(args.root/args.post, *current, expected, approved)
    print(json.dumps(result, sort_keys=True, indent=2))


if __name__ == '__main__':
    main()
