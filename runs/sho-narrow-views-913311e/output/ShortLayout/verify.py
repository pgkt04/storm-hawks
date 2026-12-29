"""W33 short-layout verifier. Reads immutable files; never loads or runs game code."""
import argparse
import csv
import gzip
import hashlib
import io
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from witnesses import CSTR, LITERALS, SLOTS, WINDOWS
from operand_checks import certify

SH = {
    'image': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'owners': '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    'graph': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    'bands': '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
    'side': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    'W31_index': '0c194ceeb50928dd90d82fbbd665d01ba089f5ef8702a2ec912d8cf1e94aad10',
    'W31_sites': 'd053e327ba28f74669b5f51dfae9dae737e50b19aed8de820e90d3eb7e3180e1',
    'W31_catalog': '029c81860c0fd788566b340f67b2407ef1aa8b8536059db3a0f64402e61c1fb6',
    'W31_services': 'fa5fa2fb9f50e94c9f7336bc418c41306da3d0739b8585a32422f03e6f26cb88',
    'W32_sites': '0ebbd74db5b9326d58977b69ea75f5b1e0f713a5b8e874b1f10477d54951fb9e',
    'W32_catalog': '4043bf3f03948a8d96c15e45e658a9b506e950857ff73c87f7182c445ee25bf1',
    'W32_approved': '77979a6cfa862ec8c6a88ece727e24ae5cec34678508c8e29980dd7871096230',
    'W32_deltas': '2370cf743967fdbe41f9054cf240d0d6c1717302c638fb3bb8472f42fb727860',
}
HEADER = b'pc\towner\tresume\tslot\tservice\tlea\tdelta\tsink\tcleanup\n'
ROLE_HEADER = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'


def check(ok, what):
    if not ok:
        raise ValueError(what)


def sha(b):
    return hashlib.sha256(b).hexdigest()


def sealed(path, expected):
    data = path.read_bytes()
    check(sha(data) == expected, f'{path.name}: SHA mismatch')
    return data


def selection(data):
    check(data == HEADER, 'HOLD: no getter is authorized by the layout evidence')


class Image:
    def __init__(self, data):
        self.data = data
        pe, = struct.unpack_from('<I', data, 0x3c)
        check(data[:2] == b'MZ' and data[pe:pe+4] == b'PE\0\0', 'bad PE')
        machine, count = struct.unpack_from('<HH', data, pe + 4)
        opt = pe + 24
        osize, = struct.unpack_from('<H', data, pe + 20)
        check(machine == 0x14c and struct.unpack_from('<H', data, opt)[0] == 0x10b, 'not PE32 i386')
        self.base, = struct.unpack_from('<I', data, opt+28)
        self.dir, self.dirsize = struct.unpack_from('<II', data, opt+104)
        self.sections = []
        for i in range(count):
            off = opt + osize + 40*i
            vs, rva, size, raw = struct.unpack_from('<IIII', data, off+8)
            flags, = struct.unpack_from('<I', data, off+36)
            self.sections.append((self.base+rva, min(vs, size), raw, flags, data[off:off+8].strip(b'\0')))

    def mapped(self, va, n):
        found = [(raw+va-base, flags, name) for base, size, raw, flags, name in self.sections if base <= va <= base+size-n]
        check(n > 0 and len(found) == 1, f'not uniquely file-backed: {va:#x}/{n}')
        off, flags, name = found[0]
        check(off+n <= len(self.data), 'short PE section')
        return self.data[off:off+n], flags, name

    def read(self, va, n):
        return self.mapped(va, n)[0]

    def word(self, va):
        return int.from_bytes(self.read(va, 4), 'little')

    def asciiz(self, va):
        out = bytearray()
        for i in range(1024):
            x = self.read(va+i, 1)[0]
            if not x:
                return out.decode('ascii')
            out.append(x)
        raise ValueError('unterminated import metadata')

    def slots(self):
        result = {}
        for off in range(0, self.dirsize, 20):
            d = struct.unpack('<5I', self.read(self.base+self.dir+off, 20))
            if not any(d):
                break
            orig, _, _, dll, thunk = d
            # Inspect only the two named narrow/CRT tables, no import loading.
            module = self.asciiz(self.base+dll)
            if module not in ('MSVCP80.dll', 'MSVCR80.dll'):
                continue
            check(orig and thunk, 'missing original thunk')
            for i in range(4096):
                value = self.word(self.base+orig+4*i)
                if not value:
                    break
                slot = self.base+thunk+4*i
                if slot in SLOTS:
                    check(slot not in result and not value & 0x80000000, 'ambiguous/ordinal member')
                    check(self.word(slot) == value and not self.mapped(slot, 4)[1] & 0x80000000, 'bound/writable IAT')
                    result[slot] = module + '!' + self.asciiz(self.base+value+2)
        check(result == SLOTS, 'wrong narrow import identity')
        return result


def inventory():
    pcs = {}
    for name, owner, start, code in WINDOWS:
        pc = start
        for tok in code.split():
            check(pc not in pcs, f'overlapping evidence at {pc:#x}')
            b = bytes.fromhex(tok)
            pcs[pc] = name, owner, b
            pc += len(b)
    return pcs


def owners(data, ids):
    out = {}
    for r in csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t'):
        a = int(r['entry_va'], 16)
        if a in ids:
            check(a not in out, 'duplicate owner')
            out[a] = [tuple(int(k, 16) for k in v.split('-')) for v in r['inclusive_ranges'].split(';')]
    check(set(out) == ids, 'missing active owner')
    return out


# Extra W22 rows only for a bounded straight-line provenance proof. The scope ends
# at the last relevant observation; this does not certify any normal return.
CONTIG = ((0x405370,0x405465),(0x813160,0x8131b0))
PREFIX = {
    0x405370: (0x4053a5, ('6aff','68b5b98200','50','83ec58','53','56','57','50'), 0x74),
    0x813160: (0x8131a9, ('6aff','68a6c28800','50','81ecb4000000','53','55','56','57','50'), 0xd4),
}


def continuity(graph, roles, image):
    audit = []
    for lo,hi in CONTIG:
        owned = []
        p = lo
        while p < hi:
            row = graph[p][0]
            check(roles[p][3] == hex(lo) and int(roles[p][1])==row[1] and roles[p][4]==row[2], 'provenance owner/width')
            check(not any(op[0] in ('CBRANCH','BRANCHIND','BRANCH','RETURN') for op in row[3]), 'not straight on ordinary returns')
            owned.append(row)
            p += row[1]
        check(p==hi, 'split provenance interval')
        first_arg, prefix, depth = PREFIX[lo]
        changes = [image.read(pc,n).hex() for pc,n,_,ops in owned if pc<first_arg and any(o and o[:2]==['register',16] for _,o,_ in ops)]
        check(tuple(changes)==prefix, 'different frame geometry')
        # A checked stack-shape identity, not a normal-return/lifetime assumption.
        disp = depth + 4
        load = b'\x8b\x74\x24'+bytes([disp]) if disp < 128 else b'\x8b\xb4\x24'+disp.to_bytes(4,'little')
        check(first_arg in graph and image.read(first_arg,graph[first_arg][0][1]) == load, 'wrong formal receiver slot')
        writes = [pc for pc,n,m,ops in owned if any(o and o[0]=='register' and o[1]<28 and o[1]+o[2]>24 for _,o,_ in ops)]
        check(writes==[first_arg], 'ESI has another definition')
        audit.append(dict(owner=hex(lo), end_exclusive=hex(hi), first_arg_load=hex(first_arg), esp_prefix=changes,
                          frame_depth=hex(depth), esi_writes=[hex(a) for a in writes], rows=len(owned),
                          qualification='explicit client ESI definitions only, normal ABI returns from calls not assumed successful'))
    return audit

def graph_rows(source, membership, side, pcs):
    with source.open('rb') as stream:
        check(hashlib.file_digest(stream, 'sha256').hexdigest() == SH['graph'], 'unsealed graph')
        out = {}
        need = {a & ~0xffff for a in pcs}
        for row in csv.DictReader(io.StringIO(membership.decode('ascii')), delimiter='\t'):
            base = int(row['band_va'], 16)
            if base not in need:
                continue
            stream.seek(int(row['file_offset']))
            body = gzip.decompress(stream.read(int(row['compressed_bytes'])))
            pos = origin = int(row['widths_offset'])
            for line in body.splitlines():
                a = int(line[1:line.index(b',')])
                end = pos + line.count(b'["space",')
                if a in pcs or any(lo <= a < hi for lo,hi in CONTIG):
                    check(a not in out, 'duplicate graph PC')
                    out[a] = json.loads(line), side[pos:end], line
                pos = end
            check(pos-origin == int(row['widths_bytes']), 'selector-side correspondence')
    check(pcs.keys() <= out.keys(), 'missing witnessed graph row')
    return out


def read_roles(path, expected, wanted):
    roles, getters = {}, {}
    target = ('import:'+CSTR).encode()
    h = hashlib.sha256()
    with path.open('rb') as f:
        header = f.readline()
        check(header == ROLE_HEADER, 'site columns')
        h.update(header)
        for line in f:
            h.update(line)
            pc = int(line[:line.index(b'\t')], 16)
            if pc in wanted or target in line:
                r = line.removesuffix(b'\n').decode('ascii').split('\t')
                check(len(r) == 8, 'site row columns')
                if pc in wanted:
                    check(pc not in roles, 'duplicate site')
                    roles[pc] = r
                if r[-1] == target.decode():
                    check(pc not in getters and r[5] == 'stop', 'changed getter refusal')
                    getters[pc] = r
    check(h.hexdigest() == expected and roles.keys() == wanted.keys(), 'sites digest/coverage')
    return roles, getters


def validate_row(graph, row, owner, code, expected, spans):
    """Check literal width, operands' owning interval and dispatch role. No guest execution."""
    pc, size, mnemonic, ops = graph
    check(code == expected and size == len(code), f'byte or width mismatch at {pc:#x}')
    check(any(lo <= pc <= pc+size-1 <= hi for lo, hi in spans), f'split instruction {pc:#x}')
    check((int(row[0], 16), int(row[1]), int(row[2]), row[3], row[4]) ==
          (pc, size, len(ops), hex(owner), mnemonic), f'site/graph disagreement at {pc:#x}')
    targets = [v[2][0][1] for v in ops if v[0] in ('BRANCH','CBRANCH','CALL') and v[2][0][0] == 'ram']
    if targets:
        check(targets == [int(row[6], 16)], f'graph/lift target at {pc:#x}')
    if code[:2] == b'\xff\x15':
        slot = int.from_bytes(code[2:], 'little')
        check(slot in SLOTS, f'unknown member at {pc:#x}')
        expected_role = ['service','',''] if (pc,slot)==(0x403fe3,0x8a46bc) else ['stop','','import:'+SLOTS[slot]]
        check(row[5:] == expected_role, f'import role at {pc:#x}')
    elif row[7].startswith('import-value:'):
        slot = int.from_bytes(code[-4:], 'little')
        check(slot in SLOTS and row[5:] == ['stop', '', 'import-value:'+SLOTS[slot]], f'import value at {pc:#x}')


def catalog(path, expected=None):
    data = path.read_bytes()
    if expected is not None:
        check(sha(data) == expected, 'catalog digest')
    c = json.loads(data)
    check(all(c['inputs'][k] == SH[v] for k,v in [('client','image'),('functions','owners'),('listing','graph')]), 'catalog image/map/listing')
    return sha(data), c['files']['sites.tsv']


def frozen_successor(w31, baseline):
    # The W32 table is NOT W33 approval. Pin its bytes independently of user input.
    table = sealed(baseline.parent/'approved.tsv', SH['W32_approved'])
    sealed(baseline.parent/'deltas.tsv', SH['W32_deltas'])
    values = list(csv.DictReader(io.StringIO(table.decode('ascii')), delimiter='\t'))
    expected = {r['pc']:(r['owner'],r['target']) for r in values}
    check(len(values)==len(expected)==8 and all(r['service'] in ('matrix_translation','matrix_scaling','matrix_transpose') for r in values), 'W32 issue set')
    diff = set()
    with (w31/'generated/sites.tsv').open('rb') as a, (baseline/'sites.tsv').open('rb') as b:
        for older,newer in zip(a,b,strict=True):
            if older == newer:
                continue
            old = older.removesuffix(b'\n').decode('ascii').split('\t')
            new = newer.removesuffix(b'\n').decode('ascii').split('\t')
            pc = old[0]
            check(pc in expected and pc not in diff and (old[3],old[6])==expected[pc] and old[1:3]==['5','3'] and old[4:] == ['CALL','stop',old[6],'call-thunk'] and new==[*old[:5],'service',old[6],''], 'nonmatrix W32 site difference')
            diff.add(pc)
    check(diff==expected.keys(), 'incomplete W32 delta')
    return sorted(diff)


def unchanged_files(root, expected_catalog):
    manifest = json.loads(sealed(root/'generated.json', expected_catalog))['files']
    for name,digest in manifest.items():
        p = root/name
        with p.open('rb') as f:
            check(hashlib.file_digest(f,'sha256').hexdigest() == digest, f'changed emitted file: {name}')
    return len(manifest)

def proof(root, baseline, baseline_sha, catalog_sha, approved, approved_sha, post):
    w31 = root/'runs/sho-mutex-issuance-913311e'
    index = json.loads(sealed(w31/'INDEX.json', SH['W31_index']))
    check(index['integrity']['generated/generated.json'] == SH['W31_catalog'] and index['integrity']['generated/sites.tsv'] == SH['W31_sites'], 'W31 index files')
    x22 = root/'runs/sho-script-owners-913311e/export'
    listing = x22/'indexed/sho.text.jsonl.gz'
    image = Image(sealed(root/'Storm Hawks Sky Race/dev/game/sho.exe', SH['image']))
    slots = image.slots()
    pcs = inventory()
    active = owners(sealed(x22/'functions.tsv', SH['owners']), {row[1] for row in pcs.values()})
    g = graph_rows(listing, sealed(Path(str(listing)+'.tsv'), SH['bands']), sealed(Path(str(listing)+'.widths'), SH['side']), pcs)
    selection(sealed(approved, approved_sha))
    refcat = catalog(w31/'generated/generated.json', SH['W31_catalog'])
    check(refcat[1] == SH['W31_sites'], 'W31 pair')
    w31_roles, w31_getters = read_roles(w31/'generated/sites.tsv', SH['W31_sites'], g)
    services = sealed(w31/'generated/services.tsv', SH['W31_services'])
    check(services.splitlines().count(b'0x403fe3\tstring_token\tMSVCR80.dll!strtok')==1, 'existing token service')
    chains = continuity(g, w31_roles, image)
    certify(g)
    refpair = (SH['W31_catalog'], SH['W31_sites'])
    pair = catalog(baseline/'generated.json', catalog_sha)
    check(pair == (catalog_sha, baseline_sha), 'baseline catalog/sites split')
    matrix_only = None
    if pair != refpair:
        w32 = root/'runs/sho-matrix-data-913311e'
        check(pair==(SH['W32_catalog'],SH['W32_sites']) and baseline.resolve() == (w32/'generated').resolve(), 'not the explicitly frozen W32 baseline')
        matrix_only = frozen_successor(w31, baseline)
    if baseline.resolve() != (w31/'generated').resolve():
        check(read_roles(baseline/'sites.tsv', baseline_sha, g) == (w31_roles, w31_getters), 'baseline changes layout slice')
    post_files = None
    if post:
        postpair = catalog(post/'generated.json', catalog_sha)
        check(postpair==pair, 'HOLD: post generation is not identical to baseline')
        post_files = unchanged_files(post,catalog_sha)
    else:
        postpair = None

    getter_bytes = bytes.fromhex('ff1554438a00')
    check(len(w31_getters) == 801 and sum(not row[3] for row in w31_getters.values()) == 7, 'getter tally')
    check(all(image.read(a, 6) == getter_bytes and t[4:7] == ['CALL','stop',''] for a,t in w31_getters.items()), 'getter identity')
    out = []
    for name, owner, start, tokens in WINDOWS:
        end = start
        gh, sh = hashlib.sha256(), hashlib.sha256()
        parts = []
        for token in tokens.split():
            b = bytes.fromhex(token)
            row, selectors, line = g[end]
            code, flags, section = image.mapped(end, len(b))
            check(section == b'.text' and flags & 0x20000000 and not flags & 0x80000000, 'not immutable text')
            validate_row(row, w31_roles[end], owner, code, b, active[owner])
            accesses = [(op[0], (op[1] if op[0]=='LOAD' else op[2][-1])[-1]) for op in row[3] if op[0] in ('LOAD','STORE')]
            desc = [hex(end), token, row[2], w31_roles[end][5]]
            if accesses:
                desc.append(','.join(mode+str(width) for mode,width in accesses))
            if w31_roles[end][6] or w31_roles[end][7]:
                desc.extend(w31_roles[end][6:])
            parts.append(desc)
            gh.update(line+b'\n')
            sh.update(selectors)
            end += len(b)
        out.append(dict(id=name, owner=hex(owner), start=hex(start), end=hex(end), rows=parts, graph_sha256=gh.hexdigest(), selector_bytes_sha256=sh.hexdigest()))
    for a,z in LITERALS.items():
        data, flags, section = image.mapped(a,len(z))
        check(data == z and section == b'.rdata' and not flags & 0xa0000000, f'literal {a:#x}')
    return {'decision':'HOLD_ALL', 'approved_rows':0, 'getter_stops':801, 'getter_stops_without_owner':7, 'operand_chains_checked':True, 'receiver_continuity':chains,
            'pins':SH, 'baseline_catalog_sites':pair, 'post_catalog_sites':postpair, 'approved_sha256':approved_sha,
            'frozen_W32_matrix_only_pcs':matrix_only, 'unchanged_post_manifest_files_verified':post_files,
            'narrow_slots':{hex(a):s for a,s in sorted(slots.items())}, 'literals':{hex(a):z[:-1].decode('ascii') for a,z in LITERALS.items()}, 'witnesses':out,
            'not_proved':['numeric c_str result equals selected address', 'callee never writes, throws or clobbers other state', 'NUL at logical length for every representation', 'capacity or growth', 'valid live object from a 28-byte pattern', 'any original-site permission']}


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root', type=Path, required=True)
    p.add_argument('--baseline', type=Path, required=True)
    p.add_argument('--baseline-sha', required=True)
    p.add_argument('--baseline-catalog-sha', required=True)
    p.add_argument('--approved', type=Path, required=True)
    p.add_argument('--approved-sha', required=True)
    p.add_argument('--post', type=Path)
    a = p.parse_args()
    try:
        print(json.dumps(proof(a.root, a.baseline, a.baseline_sha, a.baseline_catalog_sha, a.approved, a.approved_sha, a.post), sort_keys=True, indent=2))
    except (ValueError, KeyError, OSError, struct.error) as e:
        p.exit(1, f'ShortLayout refused: {e}\n')


if __name__ == '__main__':
    main()
