"""Static W50 receipt reconstruction. Only reads data; no recovered code is run."""
import argparse
import csv
import gzip
import hashlib
import io
import json
from collections import defaultdict, deque
from pathlib import Path
from struct import unpack_from, iter_unpack

IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
INDEX = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
BASE = '8ecde7830d5c7b319ad4a191b42809d14646f779f936ea81207f24bc3b601da2'
EXPORT = 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db'
FRONTIERS = '8105b8435b88743375897c4f9fa9c427b789829cef2fab853e4bfd551a3a2d88'
HEADER = 'pc owner cmp ja default load source_reg index_reg limit table remap targets selectors roots'.replace(' ', '\t')
NAMES = ['CMP', 'JA', 'MOVZX', 'JMP']
COUNTS = {0x6e76d6:84, 0x6e98c1:4, 0x6f1b10:317, 0x7090e5:1}


def require(ok, reason):
    if not ok:
        raise ValueError(reason)


def sha(raw):
    return hashlib.sha256(raw).hexdigest()


def pinned(path, digest):
    raw = path.read_bytes()
    require(sha(raw) == digest, f'digest mismatch {path}')
    return raw


def unique(pairs):
    out = dict(pairs)
    require(len(out) == len(pairs), 'duplicate JSON key')
    return out


def document(path, digest):
    return json.loads(pinned(path, digest), object_pairs_hook=unique)


def rows(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


class Text:
    def __init__(self, image):
        h, = unpack_from('<I', image, 60)
        require(image[:2] == b'MZ' and image[h:h+4] == b'PE\0\0', 'PE signatures')
        arch, sections = unpack_from('<HH', image, h+4)
        opt, = unpack_from('<H', image, h+20)
        magic, = unpack_from('<H', image, h+24)
        require((h, arch, sections, opt, magic) == (264, 0x14c, 5, 224, 0x10b), 'PE32 header')
        base, alignment, file_alignment = unpack_from('<III', image, h+52)
        require((base, alignment, file_alignment) == (0x400000, 4096, 4096), 'base/alignment')
        head = h+24+opt
        spans = [unpack_from('<8sIIII', image, head+i*40) for i in range(sections)]
        name, size, rva, raw_size, raw = spans[0]
        require(spans[0] == (b'.text\0\0\0', 4859895, 4096, 4861952, 4096), 'text geometry')
        require(raw+raw_size <= len(image) and size <= raw_size, 'raw extent')
        require(all(n != name and o >= raw+raw_size and v >= rva+size for n, _, v, _, o in spans[1:]), 'ambiguous section')
        self.start, self.end, self.raw = base+rva, base+rva+size, raw
        self.image = image

    def offset(self, va):
        return va-self.start+self.raw

    def read(self, a, b):
        require(self.start <= a < b <= self.end, 'outside logical .text')
        return self.image[self.offset(a):self.offset(b)]


def physical(text, gen, files, cuts):
    # Match every site gap against the native .text extent and the packed unlisted view.
    def asset(name):
        return pinned(gen/name, files[name])
    gaps = iter(rows(asset('gaps.tsv')))
    packed = asset('unlisted.bin')
    sites = io.BytesIO(asset('sites.tsv'))
    require(sites.readline().split() == b'va size ops owner mnemonic kind target reason'.split(), 'site header')
    cursor, pos = text.start, 0
    window = deque(maxlen=4)
    runs, holes = {}, []
    endpoints = {s.encode('ascii') for s in cuts}
    labels = {s.encode('ascii') for group in cuts.values() for _,entry in group for s in entry['path'][-4:]}
    mnemonics = {}
    for line in sites:
        va, size, _ = line.split(b'\t', 2)
        a = int(va, 16)
        if a != cursor:
            g = next(gaps)
            b = text.read(cursor, a)
            require((g['start'], g['end_exclusive'], g['bytes'], g['sha256']) == (hex(cursor), hex(a), str(len(b)), sha(b)), 'site gap disagreement')
            require(packed[pos:pos+len(b)] == b, 'packed gap disagreement')
            holes.append((cursor, a, pos))
            pos += len(b)
        cursor = a+int(size)
        window.append(line)
        if va in labels:
            mnemonics[va.decode('ascii')] = line.split(b'\t',5)[4].decode('ascii')
        if va in endpoints:
            seq = [s.decode('ascii').rstrip('\r\n').split('\t') for s in window]
            if [s[4] for s in seq] == NAMES:
                require(a not in runs, 'duplicate sequence')
                runs[a] = seq
    require(cursor == text.end and pos == len(packed) and next(gaps, None) is None, 'remaining unlisted bytes')
    require(runs.keys() == COUNTS.keys(), 'missing/unexpected physical pattern at a cut')
    for va, group in cuts.items():
        for root, entry in group:
            path = entry['path']
            require(path[0] == root and path[-1] == va, 'frontier label identity')
            suffix = [mnemonics[x] for x in path[-4:]]
            require((suffix == NAMES) == (int(va,16) in runs), 'path and physical suffix disagreement')
    return runs, holes


def contacts(group, seq):
    labels = [s[0] for s in seq]
    roots = set()
    for root, entry in group:
        require(entry['path'][0] == root and entry['path'][-4:] == labels, 'noncanonical path suffix')
        require(entry['cause'] == 'emitted-stop' and entry['destination'] is None, 'not an explicit cut')
        require([entry[k] for k in 'va size ops owner mnemonic kind target reason'.split()] == seq[-1], 'cut/site disagreement')
        roots.add(int(root, 16))
    require(len(roots) == len(group), 'duplicate root at cut')
    return sorted(roots)


def original(folder, runs):
    manifest = document(folder/'index.json', EXPORT)
    require((manifest['sha256'], manifest['language'], manifest['ram_id']) == (IMAGE, 'x86:LE:32:default', 417), 'listing identity')
    def asset(suffix):
        name = 'sho.text.jsonl.gz'+suffix
        return pinned(folder/name, manifest['artifacts'][name])
    data = asset('')
    widths = asset('.widths')
    names = {(int(r['offset'],16), int(r['bytes'])):r['name'] for r in rows(asset('.registers.tsv'))}
    for off, reg in enumerate('EAX ECX EDX EBX ESP EBP ESI EDI'.split()):
        require(names[off*4,4] == reg, 'register family')
    for off, reg in [(512,'CF'),(514,'PF'),(518,'ZF'),(519,'SF'),(523,'OF')]:
        require(names[off,1] == reg, 'flag alias')
    addresses = {int(s[0],16) for seq in runs.values() for s in seq}
    result = {}
    for band in rows(asset('.tsv')):
        base = int(band['band_va'],16)
        if not any(a & ~65535 == base for a in addresses):
            continue
        start = int(band['file_offset'])
        member = data[start:start+int(band['compressed_bytes'])]
        require(sha(member) == manifest['bands'][band['band_va']], 'compressed band')
        pos = int(band['widths_offset'])
        end = pos+int(band['widths_bytes'])
        for line in gzip.decompress(member).splitlines():
            va = int(line[1:line.index(b',')])
            count = line.count(b'["space",')
            if va in addresses:
                require(va not in result, 'duplicate listing address')
                result[va] = (line, pos, widths[pos:pos+count])
            pos += count
        require(pos == end, 'space selector cursor')
    require(result.keys() == addresses, 'incomplete listing')
    return result


def byte_fields(raw, delta):
    # Literal field consistency only. delta is the distance between two existing labels.
    cmp, ja, load, jump = raw
    if len(cmp) == 3:
        require(cmp[0] == 0x83 and 0xf8 <= cmp[1] <= 0xff and 0 < cmp[2] <= 127, 'imm8 compare')
        source, limit = cmp[1] & 7, cmp[2]
    else:
        require(len(cmp) == 5 and cmp[0] == 0x3d, 'accumulator compare')
        source, limit = 0, int.from_bytes(cmp[1:], 'little', signed=True)
        require(0 < limit <= 255, 'literal bound')
    require((len(ja) == 2 and ja[:1] == b'\x77') or (len(ja) == 6 and ja[:2] == b'\x0f\x87'), 'JA width')
    require(int.from_bytes(ja[1 if len(ja)==2 else 2:], 'little', signed=True) == delta, 'JA default label')
    require(len(load) == 7 and load[:2] == b'\x0f\xb6' and load[2]&0xc7 == 0x80 | source and source != 4, 'byte load fields')
    index = (load[2] >> 3) & 7
    require(len(jump) == 7 and jump[:3] == bytes([0xff, 0x24, 0x85 | (index << 3)]) and index != 4, 'dword SIB fields')
    return source*4, index*4, limit, int.from_bytes(jump[3:], 'little'), int.from_bytes(load[3:], 'little')


def typed(source, index, limit, table, remap, default, short):
    # Fixed, ordered operand topology of these two original export forms, not a P-Code evaluator.
    def r(offset, size=4): return ['register',offset,size]
    def u(offset, size=4): return ['unique',offset,size]
    def c(value, size=4): return ['const',value,size]
    x = u(400128) if short else r(source)
    y = u(400640 if short else 396800)
    space = ['space','ram',0]
    cmp = [['COPY',x,[r(source)]]] if short else []
    cmp.extend([
        ['INT_LESS',r(512,1),[x,c(limit)]], ['INT_SBORROW',r(523,1),[x,c(limit)]],
        ['INT_SUB',y,[x,c(limit)]], ['INT_SLESS',r(519,1),[y,c(0)]],
        ['INT_EQUAL',r(518,1),[y,c(0)]], ['INT_AND',u(301056),[y,c(255)]],
        ['POPCOUNT',u(301312,1),[u(301056)]], ['INT_AND',u(301568,1),[u(301312,1),c(1,1)]],
        ['INT_EQUAL',r(514,1),[u(301568,1),c(0,1)]]])
    ja = [['BOOL_OR',u(98048,1),[r(512,1),r(518,1)]], ['BOOL_NEGATE',u(98560,1),[u(98048,1)]],
          ['CBRANCH',None,[['ram',default,4],u(98560,1)]]]
    load = [['INT_ADD',u(26624),[r(source),c(remap)]], ['LOAD',u(94208,1),[space,u(26624)]],
            ['INT_ZEXT',r(index),[u(94208,1)]]]
    jump = [['INT_MULT',u(27904),[r(index),c(4)]], ['INT_ADD',u(28416),[c(table),u(27904)]],
            ['LOAD',u(94720),[space,u(28416)]], ['BRANCHIND',None,[u(94720)]]]
    return [cmp, ja, load, jump]


def exact_listing(witness, site, ops, selector):
    line, pos, widths = witness
    expect = [int(site[0],16), int(site[1]), site[4], ops]
    require(line == json.dumps(expect, separators=(',',':')).encode('ascii') and int(site[2]) == len(ops), 'typed listing disagreement')
    require(widths == (b'\x04' if selector else b''), 'raw RAM selector width')
    return pos if selector else None


def literals(text, holes, limit, table, remap):
    end = remap+limit+1
    require(table % 4 == 0 and table < remap and (remap-table)%4 == 0, 'dword geometry')
    match = [(a,b,p) for a,b,p in holes if a <= table and end <= b]
    require(len(match) == 1, 'literal slices not in one unlisted span')
    a,b,p = match[0]
    targets = [v for v, in iter_unpack('<I',text.read(table, remap))]
    selectors = text.read(remap,end)
    return targets, selectors, [hex(a),hex(b),p+table-a,p+remap-a,p+end-a]


def joined(seq):
    return ','.join(map(hex,seq))


def derive(text, seq, roots, listing, holes):
    starts = [int(row[0],16) for row in seq]
    cmp, ja, load, pc = starts
    owner = int(seq[3][3],16)
    default = int(seq[1][6],16)
    require([s[5:] for s in seq] == [['native','',''], ['branch',hex(default),''], ['native','',''], ['stop','','indirect-or-local-branch']], 'incorrect site classes')
    require(all(s[3] == hex(owner) for s in seq), 'owner mismatch')
    ends = [a+int(s[1]) for a,s in zip(starts,seq)]
    require(ends[:-1] == starts[1:], 'nonadjacent labels')
    raw = [text.read(a,b) for a,b in zip(starts,ends)]
    fields = byte_fields(raw, default-load)
    ops = typed(*fields, default, len(raw[0]) == 3)
    positions = [exact_listing(listing[a],s,o,i>=2) for i,(a,s,o) in enumerate(zip(starts,seq,ops))]
    targets, selectors, extent = literals(text, holes, *fields[2:])
    row = [*map(hex,(pc, owner, cmp, ja, default, load, *fields)), joined(targets), selectors.hex(), joined(roots)]
    evidence = dict(pc=hex(pc), code_file_offset=hex(text.offset(cmp)), raw=[b.hex() for b in raw],
                    widths_offsets=positions[2:], gap_and_packed_offsets=extent, table_file_offset=hex(text.offset(fields[3])),
                    remap_file_offset=hex(text.offset(fields[4])), words=len(targets), distinct_words=len(set(targets)),
                    selector_bytes=len(selectors), roots=len(roots), row_sha256=sha(('\t'.join(row)+'\n').encode('ascii')))
    return '\t'.join(row), evidence


def check_post(base, post, catalog, receipt):
    def scope(obj):
        return json.dumps({k:v for k,v in obj.items() if k!='files'}, sort_keys=True)
    require(scope(catalog) == scope(base), 'post scope change')
    files = catalog['files']
    expected = dict(base['files'])
    expected['remaps.tsv'] = sha(receipt)
    expected['query.py'] = sha((post/'query.py').read_bytes())
    require(files == expected and expected['query.py'] != base['files']['query.py'], 'post catalog delta')
    require(pinned(post/'remaps.tsv',files['remaps.tsv']) == receipt, 'noncanonical receipt')
    for name in ('frontiers.json','gaps.tsv'):
        pinned(post/name,base['files'][name])


def main():
    parser = argparse.ArgumentParser()
    for key in ['root','baseline','snapshot','post','out']:
        parser.add_argument('--'+key, type=Path, required=key not in ('post','out'))
    for key in ['baseline','snapshot','post']:
        parser.add_argument('--'+key+'-sha', required=key!='post')
    args = parser.parse_args()
    require((args.post is None) == (args.post_sha is None), 'post requires paired digest')
    require((args.baseline_sha,args.snapshot_sha) == (BASE,INDEX), 'wrong baseline or snapshot')
    root = args.root
    baseline = root/args.baseline/'review'
    snapshot = root/args.snapshot
    base = document(baseline/'catalog.json', BASE)
    require(base['linked_index'] == INDEX and base['files']['frontiers.json'] == FRONTIERS and not base['runtime_authority'] and not base['observed_gameplay'], 'baseline scope')
    front = document(baseline/'frontiers.json', FRONTIERS)
    require(front['linked_index'] == INDEX and front['observed_gameplay'] is False, 'cut provenance')
    cuts = defaultdict(list)
    for root_label, group in front['roots'].items():
        for entry in group['first_stops']:
            cuts[entry['va']].append((root_label,entry))
    require(sum(map(len,cuts.values())) == 7357 and len(cuts) == 1161, 'frontier totals')
    index = document(snapshot/'INDEX.json', INDEX)
    require(index['input_sha256'] == IMAGE and index['export'] == 'runs/sho-gap-methods-913311e/export', 'snapshot provenance')
    gen = snapshot/'generated'
    meta = document(gen/'generated.json', index['integrity']['generated/generated.json'])
    require(meta['inputs']['client'] == IMAGE and meta['files']['sites.tsv'] == index['integrity']['generated/sites.tsv'], 'generated identity')
    require(base['files']['gaps.tsv'] == meta['files']['gaps.tsv'], 'baseline gap provenance')
    pinned(baseline/'gaps.tsv',meta['files']['gaps.tsv'])
    text = Text(pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE))
    runs, holes = physical(text,gen,meta['files'],cuts)
    listing = original(root/index['export']/'indexed',runs)
    lines, evidence = [HEADER], []
    for pc, seq in sorted(runs.items()):
        roots = contacts(cuts[hex(pc)],seq)
        require(len(roots) == COUNTS[pc], 'named root count')
        line, detail = derive(text,seq,roots,listing,holes)
        lines.append(line)
        evidence.append(detail)
    receipt = ('\n'.join(lines)+'\n').encode('ascii')
    if args.post:
        post = root/args.post/'review'
        check_post(base,post,document(post/'catalog.json', args.post_sha),receipt)
    if args.out:
        (args.out/'remaps.tsv').write_bytes(receipt)
    print(json.dumps(dict(post=args.post_sha, bytes=len(receipt), sha256=sha(receipt), gaps=len(holes), rows=evidence),indent=2))


if __name__ == '__main__':
    main()
