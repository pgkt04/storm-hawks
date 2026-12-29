"""W50 static receipt: file fields and literal labels only. No imported project code."""
import argparse
import csv
import gzip
from hashlib import sha256
import io
import json
from pathlib import Path
import re
import struct

BASE = '8ecde7830d5c7b319ad4a191b42809d14646f779f936ea81207f24bc3b601da2'
INDEX = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
BANDS = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
HEADER = 'pc owner cmp ja default load source_reg index_reg limit table remap targets selectors roots'.split()


def need(ok, label):
    if not ok:
        raise ValueError(label)


def digest(data):
    return sha256(data).hexdigest()


def signed(path, h):
    data = path.read_bytes()
    need(digest(data) == h, str(path))
    return data


def unique(pairs):
    d = dict(pairs)
    need(len(d) == len(pairs), 'repeated key')
    return d


def parse(data):
    return json.loads(data, object_pairs_hook=unique)


def rows(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


def tile(ranges, spans):
    pieces = iter(sorted(spans))
    for start, end in ranges:
        while start < end:
            a, z = next(pieces, (0, 0))
            need(a == start and a < z <= end, 'owner interval mismatch')
            start = z
    need(next(pieces, None) is None, 'stray interval')


def address_labels(targets, default, starts, owner):
    need(targets and len(set(targets)) == len(targets), 'repeated or missing word')
    for va in [*targets, default]:
        need(starts.get(va) == owner, 'no matching owned label')


def not_mapped(start, end, pages):
    need(0 <= start < end <= 2**32, 'invalid span')
    need(all(end <= p or p + 4096 <= start for p in pages), 'guest page alias')


def guest_pages(meta, cpp):
    need(meta['page_size'] == 4096 and digest(cpp) == meta['source_sha256'], 'image source')
    section_pages = []
    for s in meta['sections']:
        a = int(s['va'], 16)
        size = s['virtual_size'] + s['page_padding_bytes']
        need(not a % 4096 and not size % 4096 and s['page_padding_bytes'] < 4096, 'section padding')
        section_pages.extend((p, s['rights']) for p in range(a, a + size, 4096))
    text = cpp.decode('ascii')
    need(text.count('constexpr Page records[] = {\n') == 1 and 'pages() noexcept { return records; }' in text, 'image records')
    table = text.split('constexpr Page records[] = {\n')[1].split('\n};')[0]
    actual = []
    for row in table.splitlines():
        m = re.fullmatch(r'    \{0x([0-9a-f]+), Rights::(read(?:_write)?), (?:prefix\(page_\1\)|\{\})\},', row)
        need(m, 'page syntax')
        actual.append((int(m[1], 16), m[2]))
    pages = {p for p, _ in actual}
    need(actual == section_pages and len(pages) == len(actual) == meta['pages'] == 469, 'image geometry')
    return pages


def restore(gap_data, pool, raw, owners):
    pe = struct.unpack_from('<I', raw, 60)[0]
    opt = pe + 24
    section = opt + struct.unpack_from('<H', raw, opt - 4)[0]
    name, size, rva, disk_size, pos = struct.unpack_from('<8sIIII', raw, section)
    need(raw[pe:pe+4] == b'PE\0\0' and name == b'.text\0\0\0' and size <= disk_size, 'section')
    base = struct.unpack_from('<I', raw, opt + 28)[0] + rva
    cursor = 0
    last = base
    gaps = []
    for row in rows(gap_data):
        a, z = int(row['start'], 16), int(row['end_exclusive'], 16)
        n = int(row['bytes'])
        need(last <= a < z <= base + size and z-a == n, 'gap bounds')
        part = pool[cursor:cursor+n]
        need(digest(part) == row['sha256'] and part == raw[pos+a-base:pos+z-base], 'restoration')
        gaps.append((a, z, cursor))
        cursor += n
        last = z
    need(cursor == len(pool), 'gap tail')
    all_spans = sorted([(a,z) for a,z,_ in gaps] + owners)
    need(all(x[1] <= y[0] for x, y in zip(all_spans, all_spans[1:])), 'gap/owner overlap')
    return gaps, pos-base


def suffixes(frontiers, site_data):
    cuts = [(root, cut) for root, item in frontiers['roots'].items() for cut in item['first_stops']]
    need(len(cuts) == 7357 and not frontiers['runtime_authority'], 'frontier count')
    tail = {va.encode() for _, cut in cuts for va in cut['path'][-4:]}
    by_va = {}
    for line in io.BytesIO(site_data):
        if line.partition(b'\t')[0] in tail:
            fields = line.decode().rstrip('\n').split('\t')
            need(fields[0] not in by_va, 'site duplicate')
            by_va[fields[0]] = fields
    groups = {}
    for root, cut in cuts:
        seq = cut['path'][-4:]
        need(seq[-1] == cut['va'] and cut['path'][0] == root, 'cut endpoints')
        sites = [by_va[x] for x in seq]
        if [s[4] for s in sites] != ['CMP','JA','MOVZX','JMP']:
            continue
        need([s[5] for s in sites] == ['native','branch','native','stop'], 'cut type')
        need(len({s[3] for s in sites}) == 1 and cut['owner'] == sites[-1][3], 'cut owner')
        need(cut['cause'] == 'emitted-stop' and cut['destination'] is None and
             sites[-1] == [cut[k] for k in 'va size ops owner mnemonic kind target reason'.split()] and
             sites[-1][6:] == ['', 'indirect-or-local-branch'], 'cut fields')
        need(all(int(s[0],16)+int(s[1]) == int(t[0],16) for s,t in zip(sites,sites[1:])), 'nonadjacent suffix')
        group = groups.setdefault(tuple(seq), [])
        need(root not in group, 'duplicate cut')
        group.append(root)
    need(len(groups) == 4 and sum(map(len,groups.values())) == 406, 'unexpected coverage')
    return [(seq, sorted(roots,key=lambda x:int(x,16)), by_va[seq[-1]][3])
            for seq,roots in sorted(groups.items(), key=lambda kv:int(kv[0][-1],16))]


def fields(four):
    cmp, ja, load, jmp = [item[3] for item in four]
    src, literal = load[0][2]
    idx = load[2][1]
    need(src[0::2] == idx[0::2] == ['register',4] and literal[0::2] == ['const',4], 'register fields')
    need(load[1][0] == 'LOAD' and load[1][1][2] == 1 and load[2][0] == 'INT_ZEXT', 'load fields')
    need(jmp[0][2] == [idx,['const',4,4]] and jmp[1][2][0][0::2] == ['const',4] and
         jmp[-1][0] == 'BRANCHIND' and ja[-1][2][0][0::2] == ['ram',4], 'jump fields')
    if cmp[0][0] == 'COPY':
        need(cmp[0][2] == [src] and cmp[0][1] == cmp[1][2][0], 'compare copy')
        cmp = cmp[1:]
    else:
        need(cmp[0][2][0] == src, 'compare register')
    limit = cmp[0][2][1]
    need(limit[0::2] == ['const',4] and limit[1] > 0, 'compare field')
    return src[1], idx[1], limit[1], jmp[1][2][0][1], literal[1], ja[-1][2][0][1]


def check_ops(seq, owner, ops, four, values, generated):
    src, idx, limit, table, remap, default = values
    cmp, ja, load, pc = seq
    expected = [rf'(op_CMP_[0-9a-f]{{16}})\(m,{cmp},{limit:#x}u,0x0u,0xffu,0x1u\);',
                rf'return branch\({owner},{default:#x},{load},(op_JA_[0-9a-f]{{16}})\(m,{ja}\)\);',
                rf'(op_MOVZX_[0-9a-f]{{16}})\(m,{load},{remap:#x}u\);']
    locations = []
    for i, regex in enumerate(expected):
        m = re.fullmatch(regex,ops[seq[i]])
        need(m, 'operation call '+seq[i])
        symbol = m[1]
        unit = 'operations/'+symbol.split('_')[-1][0]+'.cpp'
        code = generated(unit).decode('ascii')
        token = ('bool ' if i==1 else 'void ')+symbol+'('
        need(code.count(token) == 1, 'operation symbol')
        line = code.count('\n',0,code.index(token))+1
        body = code.split(token)[1].split('\n}')[0]
        need(f'Step s(m,pc,{four[i][1]});' in body, 'instruction width')
        if i == 0:
            need(f's.reg({src},4)' in body and 'p0,32' in body, 'compare source')
        elif i == 1:
            need('bool_or(s.flag(512),s.flag(518))' in body and 'bool_negate(t0)' in body, 'ja source')
        else:
            need(body == f'''Client& m,u32 pc,Word p0) {{
    Step s(m,pc,7);
    [[maybe_unused]] const Word t0=add(s.reg({src},4),p0,32);
    [[maybe_unused]] const Word t1=s.load(t0,1);
    s.put({idx},4,zext(t1,8,32));
    s.retire();''', 'one-byte source')
        locations.append(f'{unit}:{line}:{symbol}')
    stop = f'return stop({pc},"JMP","indirect-or-local-branch"); // '
    need(ops[pc] == stop+json.dumps(four[-1][3],separators=(',',':')), 'physical stop')
    return locations


def verify_receipt(actual, expected):
    need(actual == expected, 'remaps bytes differ')


def controls():
    tile([(4,9)],[(4,6),(6,9)])
    address_labels([4,6],6,{4:1,6:1},1)
    not_mapped(4096,8192,{0,8192})
    receipt = b'pc\ttargets\tselectors\n0x1\t0x4,0x6\t00fe\n'
    fields = ['0x4','2','0','0x4','SITE','native','','']
    band = [dict(zip('va size ops owner mnemonic kind target reason line'.split(),fields+['3']))]
    cpp = ['Transfer fn_00000004([[maybe_unused]] Client& m,u32 pc) {','switch(pc) {',
           'case 0x4:', '// guest 0x4 size=2 ops=0 kind=native', 'operation;']
    def fixture(body, symbol):
        return source_labels('0x4',[(4,6)],[(4,6,symbol)],{4:[4,2,'SITE',[]]},band,body,{'0x4':fields})
    fixture(cpp,'fn_00000004')
    retained = [{'pc':'0x10','table':'0x20','targets':'0x40,0x50'}]
    no_grant(retained,('0x18',),0x28,0x40)
    tests = {'hole':lambda:tile([(4,9)],[(4,6),(7,9)]),
             'overlap':lambda:tile([(4,9)],[(4,7),(6,9)]),
             'cross_range':lambda:tile([(4,7),(9,10)],[(4,10)]),
             'interior':lambda:address_labels([5],4,{4:1},1),
             'other_owner':lambda:address_labels([4,6],4,{4:1,6:2},1),
             'default':lambda:address_labels([4],6,{4:1},1),
             'duplicate':lambda:address_labels([4,4],4,{4:1},1),
             'page_start':lambda:not_mapped(8192,8193,{8192}),
             'page_tail':lambda:not_mapped(4095,4097,{0}),
             'page_inside':lambda:not_mapped(4095,8193,{4096}),
             'case_alias':lambda:fixture([*cpp[:2],'case 0x5:',*cpp[3:]],'fn_00000004'),
             'block_alias':lambda:fixture(cpp,'part_00000004'),
             'changed_kind':lambda:fixture([*cpp[:3],cpp[3].replace('native','stop'),cpp[4]],'fn_00000004'),
             'retained_site':lambda:no_grant(retained,('0x10',),0x28,0x40),
             'retained_overlap':lambda:no_grant(retained,('0x18',),0x24,0x40),
             'word_order':lambda:verify_receipt(receipt.replace(b'0x4,0x6',b'0x6,0x4'),receipt),
             'short_selectors':lambda:verify_receipt(receipt.replace(b'00fe',b'fe'),receipt)}
    for label, test in tests.items():
        try:
            test()
        except ValueError:
            continue
        raise ValueError('failed control: '+label)
    return list(tests)


def no_grant(tables, seq, start, end):
    for row in tables:
        a = int(row['table'],16)
        z = a + 4*len(row['targets'].split(','))
        need(row['pc'] not in seq and (end <= a or z <= start), 'retained grant')
def owner_ranges(record):
    spans = []
    for interval in record['inclusive_ranges'].split(';'):
        a, z = (int(x,16) for x in interval.split('-'))
        need(a <= z, 'owner range')
        spans.append((a,z+1))
    need(sum(z-a for a,z in spans) == int(record['body_byte_count']), 'owner bytes')
    return spans


def get_blocks(data):
    block_rows = data.decode('ascii').split('static constinit const Block blocks[] = {\n')[1].split('\n};')[0]
    by_owner = {}
    for line in block_rows.splitlines():
        a,z,owner,symbol = line[1:-2].split(',')
        by_owner.setdefault(owner,[]).append((int(a,16),int(z,16),symbol[1:]))
    return by_owner


def source_labels(owner, spans, blocks, original, band, cpp, site_rows):
    tile(spans, [(a,z) for a,z,_ in blocks])
    ops = {}
    locations = {}
    labels = {}
    span_rows = [s for s in band if s['owner'] == owner]
    tile(spans,[(int(s['va'],16),int(s['va'],16)+int(s['size'])) for s in span_rows])
    tile(spans,[(a,a+r[1]) for a,r in original.items() if any(start<=a<end for start,end in spans)])
    for s in span_rows:
        va, line = s['va'], int(s['line'])
        a = int(va,16)
        size = int(s['size'])
        row = original[a]
        need([a,size,s['mnemonic'],int(s['ops'])] == [row[0],row[1],row[2],len(row[3])], 'original fields')
        need(site_rows[va] == list(s.values())[:-1], 'review line join')
        need(cpp[line-1] == 'case '+va+':' and cpp[line] ==
             f"// guest {va} size={size} ops={s['ops']} kind={s['kind']}", 'case metadata')
        labels[a] = int(owner,16)
        locations[va] = line
        ops[va] = cpp[line+1]
    for a,z,symbol in blocks:
        key = ('fn_' if a == int(owner,16) else 'part_')+f'{a:08x}'
        need(symbol == key, 'wrong dispatch label')
        line = locations[hex(a)]
        need(cpp[line-3:line-1] == [f'Transfer {key}([[maybe_unused]] Client& m,u32 pc) {{','switch(pc) {'], 'physical dispatch')
        physical = [s for s in span_rows if a <= int(s['va'],16) < z]
        tile([(a,z)],[(int(s['va'],16),int(s['va'],16)+int(s['size'])) for s in physical])
        need([int(s['line']) for s in physical] == sorted(int(s['line']) for s in physical), 'case order')
    return labels, ops, locations


def run(args):
    need(args.baseline_sha == BASE and args.snapshot_sha == INDEX, 'control pins')
    root = args.root
    snapshot = root / args.snapshot
    base = root / args.baseline
    post = root / args.post if args.post else None
    need((post is None) == (args.post_sha is None), 'post and post-sha must be paired')
    ix = parse(signed(snapshot/'INDEX.json', INDEX))
    gen = parse(signed(snapshot/'generated/generated.json',ix['integrity']['generated/generated.json']))
    cat = parse(signed(base/'review/catalog.json', BASE))
    manifest = parse(signed(base/'source-manifest.json',cat['source_manifest']))
    need(cat['linked_index'] == manifest['snapshot_index_sha256'] == INDEX and
         not any((ix['live_clearance'],ix['observed_gameplay'],manifest['live_clearance'],cat['runtime_authority'])), 'scope')
    if post:
        candidate = parse(signed(post/'review/catalog.json',args.post_sha))
        mutable = {'query.py','remaps.tsv'}
        need({**candidate,'files':cat['files']} == cat and set(candidate['files']) == set(cat['files']) | {'remaps.tsv'}, 'catalog shape')
        need({k for k,v in candidate['files'].items() if cat['files'].get(k) != v} == mutable, 'catalog delta')
        signed(post/'source-manifest.json',cat['source_manifest'])
        signed(post/'review/query.py',candidate['files']['query.py'])
    checked = set()
    def source(key):
        h = manifest['files'][key]
        data = signed(base/key,h)
        if post and key not in checked:
            signed(post/key,h)
        checked.add(key)
        return data
    def generated(key):
        h = gen['files'][key]
        name = 'generated/'+key
        if name in manifest['files']:
            need(manifest['files'][name] == h,'generated linkage')
            if name not in checked:
                source(name)
        return signed(snapshot/name,h)
    def review(key):
        h = cat['files'][key]
        data = signed(base/'review'/key,h)
        if post:
            signed(post/'review'/key,h)
        return data
    owner_data = generated('functions.tsv')
    gap_data = generated('gaps.tsv')
    switches = generated('switches.tsv')
    for key,data in [('functions.tsv',owner_data),('gaps.tsv',gap_data),('switches.tsv',switches)]:
        need(review(key) == data, 'review '+key)
    site_data = generated('sites.tsv')
    groups = suffixes(parse(review('frontiers.json')), site_data)
    selected = {owner for _,_,owner in groups}
    cuts = {seq[-1].encode() for seq,_,_ in groups}
    for row in io.BytesIO(review('contacts.tsv')):
        need(row.split(b'\t',2)[1] not in cuts, 'retained contact at stop')
    need(len(selected)==4, 'owner count')
    records = {hex(int(r['entry_va'],16)):r for r in rows(owner_data) if hex(int(r['entry_va'],16)) in selected}
    export = root / ix['export']
    fmt = gen['inputs']
    original_owners = signed(export/'functions.tsv',fmt['functions'])
    initial_owners = signed(root/'runs/sho-init-913311e/export/functions.tsv','d60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3')
    for data in (original_owners,initial_owners):
        found = set()
        for row in rows(data):
            owner = hex(int(row['entry_va'],16))
            if owner in selected:
                need(owner not in found and row.items() <= records[owner].items(), 'original ranges')
                found.add(owner)
        need(found == selected, 'missing original owner')
    pool = generated('unlisted.bin')
    raw = signed(root/'Storm Hawks Sky Race/dev/game/sho.exe',ix['input_sha256'])
    spans = [span for row in rows(owner_data) for span in owner_ranges(row)]
    gaps, delta = restore(gap_data,pool,raw,spans)
    image = parse(generated('image_data.json'))
    need(image['image_sha256'] == fmt['client'] == ix['input_sha256'], 'image linkage')
    pages = guest_pages(image, generated('image_data.cpp'))
    witnesses = {}
    for key,terms in {
        'tools/lift/whole/image.cpp':['for (const auto& page : image_detail::pages())','staged.map_page(setup, page.va, page.rights, page.initial, first)'],
        'tools/lift/integer/machine.hpp':['machine.ram.load(site, where, result)','throw Fault{Stop::memory, site.va, status};','case 1: return read<u8>(u32(where));'],
        'tools/lift/guest_memory.hpp':['static constexpr u32 page_size = 4096;','return transfer<Access::load>(site, address, out);','in_mutex_band(address) ? denied : unmapped;', 'auto status = locate(address, needed, first,']}.items():
        text = source(key).decode()
        witnesses[key] = [text.count('\n',0,text.index(term))+1 for term in terms]
    observed = generated('observed_header_fields.hpp').decode()
    retained = list(rows(switches)) + list(rows(review('mixed/tables.tsv')))
    held = [(int(r['va'],16),int(r['va'],16)+int(r['size'])) for kind in ('mixed','helpers','methods') for r in rows(review(kind+'/sites.tsv'))]
    blocks = get_blocks(generated('program.cpp'))
    original = signed(export/'indexed/sho.text.jsonl.gz',fmt['listing'])
    band_map = {int(r['band_va'],16):r for r in rows(signed(export/'indexed/sho.text.jsonl.gz.tsv',BANDS))}
    needed_sites = {}
    owner_tokens = {x.encode() for x in selected}
    for line in io.BytesIO(site_data):
        cols = line.split(b'\t',4)
        if cols[3] in owner_tokens:
            row = line.decode().rstrip('\n').split('\t')
            need(row[0] not in needed_sites, 'repeated site')
            needed_sites[row[0]] = row
    evidence = []
    receipt = ['\t'.join(HEADER)]
    current = None
    for seq, roots, owner in groups:
        cmp,ja,load,pc = seq
        number = int(owner,16)
        band_va = number & ~65535
        if current != band_va:
            current = band_va
            desc = band_map[band_va]
            pos = int(desc['file_offset'])
            listing = gzip.decompress(original[pos:pos+int(desc['compressed_bytes'])])
            original_sites = {r[0]:r for r in map(json.loads, listing.splitlines())}
            need(len(original_sites) == int(desc['instructions']), 'band count')
            stem = f'bands/{band_va:08x}'
            band = list(rows(review(stem+'.tsv')))
            cpp = generated(stem+'.cpp').decode().splitlines()
        spans = owner_ranges(records[owner])
        labels, ops, locations = source_labels(owner,spans,blocks[owner],original_sites,band,cpp,needed_sites)
        need(len(labels) == int(records[owner]['instructions']), 'owner count')
        four = [original_sites[int(x,16)] for x in seq]
        values = fields(four)
        src,idx,limit,table,remap,default = values
        need(needed_sites[ja][6] == hex(default), 'default disagreement')
        units = check_ops(seq,owner,ops,four,values,generated)
        need(load+'u,' not in observed, 'header exception')
        end = remap+limit+1
        need(table<remap and table%4 == remap%4 == 0, 'table alignment')
        [(a,z,offset)] = [g for g in gaps if g[0] <= table and end <= g[1]]
        not_mapped(a,z,pages)
        need(all(right <= table or end <= left for left,right in held), 'held coverage')
        no_grant(retained,seq,table,end)
        data = pool[offset+table-a:offset+end-a]
        words = [v for v, in struct.iter_unpack('<I',data[:remap-table])]
        selectors = data[remap-table:]
        need(len(selectors)==limit+1 and data == raw[delta+table:delta+end], 'literal bytes')
        address_labels(words,default,labels,number)
        addrs = ','.join(map(hex,words))
        receipt.append('\t'.join([pc,owner,cmp,ja,hex(default),load,*map(hex,(src,idx,limit,table,remap)),addrs,selectors.hex(),','.join(roots)]))
        evidence.append(dict(pc=pc,owner=owner,roots=len(roots),ranges=records[owner]['inclusive_ranges'],instructions=len(labels),blocks=blocks[owner],
                             cases={x:locations[x] for x in seq},unit=stem+'.cpp',operations=units,default=hex(default),
                             table=hex(table),remap=hex(remap),gap=[hex(a),hex(z)],gap_offset=offset,gap_sha256=digest(pool[offset:offset+z-a]),
                             raw_offset=delta+table,packed_offset=offset+table-a,page=hex(table & ~4095),
                             targets=list(map(hex,words)),target_lines=[locations[hex(x)] for x in words],selectors=selectors.hex(),
                             mapped=False,retained=False,physical_stop=True))
    expected = ('\n'.join(receipt)+'\n').encode('ascii')
    if post:
        verify_receipt(signed(post/'review/remaps.tsv',candidate['files']['remaps.tsv']),expected)
    if args.receipt:
        args.receipt.write_bytes(expected)
    return dict(index=INDEX,baseline=BASE,post=args.post_sha,controls=controls(),review_only=True,runtime_authority=False,
                confirmed_instructions=len(needed_sites),guest_pages=len(pages),page_range=[hex(min(pages)),hex(max(pages)+4096)],
                guest_sources=witnesses,gap_count=len(gaps),restored_bytes=len(pool),retained_tables=len(retained),retained_cut_contacts=0,
                receipt_sha256=digest(expected),receipt_bytes=len(expected),records=evidence)


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    for arg in ('root','baseline','snapshot','post','receipt'):
        parser.add_argument('--'+arg,type=Path,required=arg not in ('post','receipt'))
    for arg in ('baseline','snapshot','post'):
        parser.add_argument('--'+arg+'-sha',required=arg!='post')
    print(json.dumps(run(parser.parse_args()),indent=2))
