"""W48 original-listing correspondence. Static records only; no package imports or execution."""
import argparse
from bisect import bisect_left
from collections import Counter
import csv
import gzip
from hashlib import file_digest, sha256
import io
import json
from pathlib import Path
import struct


CAT = '60fe03ebdf93f956979a68cdc789cae4f188cc0eccaaa1f0c198f61f2e90b290'
TRIAL = 'a21f8dc4bcfa0a484965e68a252fc8d9b49373e3744a55bc30691695117405c7'
PACK = '72e30269c57600b33b90ecb6d15264a8b9fad6165614a80f9869ec95fc06d5dd'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
TARGETS = 'c2f91bae144c7dadcb1be139e04ba29f6adb925862e2a506d110d724785af70a'
W45 = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
SITES = '50afa59df0828cb3e28829b9f4a0720a8f43682e48beec0584f023c84229320d'
IDX = 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db'
GZ = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
FUNCS = {'sho-init-913311e':'d60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3',
         'sho-gap-methods-913311e':'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'}
HEADER = 'entry\tranges\trows\tbytes\tops\tnative\tbranch\tret\tstops\n'
KINDS = ('native','branch','ret','stop')


class Rejected(ValueError):
    pass


def need(ok, what):
    if not ok:
        raise Rejected(what)


def digest(b):
    return sha256(b).hexdigest()


def pinned(path, pin):
    b = path.read_bytes()
    need(digest(b) == pin, 'digest: '+str(path))
    return b


def tsv(b):
    return csv.DictReader(io.StringIO(b.decode('ascii')), delimiter='\t')


def text_section(image):
    need(image[:2] == b'MZ', 'DOS signature')
    h, = struct.unpack_from('<I', image, 60)
    need(image[h:h+4] == b'PE\0\0', 'PE signature')
    machine, count = struct.unpack_from('<HH', image, h+4)
    size, = struct.unpack_from('<H', image, h+20)
    opt = h+24
    need(machine == 0x14c and struct.unpack_from('<H',image,opt)[0] == 0x10b, 'PE32 required')
    base, = struct.unpack_from('<I',image,opt+28)
    sections = []
    for n in range(count):
        off = opt + size + 40*n
        if image[off:off+8] == b'.text\0\0\0':
            virt, rva, raw_len, raw = struct.unpack_from('<IIII',image,off+8)
            need(raw + raw_len <= len(image), '.text not file backed')
            sections.append((base+rva, base+rva+min(virt,raw_len),raw))
    need(len(sections) == 1, 'nonunique .text')
    return sections[0]


def geometry(ranges, lengths, lower, upper):
    """Merge sorted point records and the globally disjoint half-open interval inventory."""
    physical = []
    for entry, spans in ranges.items():
        need(entry in lengths and any(a <= entry < z for a,z in spans), 'entry not a tiled start')
        last = None
        for a,z in spans:
            need(type(a) is int and type(z) is int and lower <= a < z <= upper, 'invalid fragment')
            need(last is None or last < a, 'unordered or adjacent fragments')
            physical.append((a,z,entry)); last = z
    physical.sort()
    need(all(lhs[1] <= rhs[0] for lhs,rhs in zip(physical,physical[1:])), 'shared fragment bytes')
    pc_iter = iter(sorted(lengths)); cur = next(pc_iter, None)
    root_of = {}
    for a,z,entry in physical:
        pos = a
        while pos < z:
            need(cur == pos, 'uncovered bytes or stray literal row')
            n = lengths[cur]
            need(type(n) is int and 0 < n <= z-pos, 'row crosses fragment')
            root_of[cur] = entry
            pos += n; cur = next(pc_iter,None)
    need(cur is None, 'unclaimed trailing row')
    return physical, root_of


def original_owners(raw, physical):
    # Adjacent inclusive originals converted to [a,z) before interval intersection.
    starts = [a for a,z,e in physical]; count = 0
    for r in tsv(raw):
        count += 1
        for part in r['inclusive_ranges'].split(';'):
            l,h = part.split('-'); lo,hi = int(l,16), int(h,16)+1
            i = bisect_left(starts,hi)-1
            need(i < 0 or physical[i][1] <= lo, 'observed bytes overlap original owner '+r['entry_va'])
    return count


def selector_count(ops):
    n = 0
    for op, _, args in ops:
        if op in ('LOAD','STORE'):
            need(len(args) > 0 and args[0][:1] == ['space'] and args[0][2] == 0, 'selector shape')
            n += 1
    return n


def load_packets(blob, image, section):
    lo,hi,raw = section
    packets = {}; widths = Counter(); previous = -1
    for line in io.BytesIO(blob):
        row, tape, code = json.loads(line)
        pc,n,_,ops = row
        need(previous < pc and lo <= pc < pc+n <= hi, 'unsorted, duplicated, or outside .text')
        previous = pc
        off = raw + pc - lo
        need(bytes(image[off:off+n]).hex() == code, 'PE bytes at '+hex(pc))
        w = bytes.fromhex(tape)
        need(len(w) == selector_count(ops) and all(0 < x <= 8 for x in w), 'bad selector tape at '+hex(pc))
        widths.update(w); packets[pc] = (row,w)
    return packets,widths


def match_band(data, widths, packets, selected):
    # The sealed original compact JSONL emits exactly one ["space",...] record per
    # LOAD/STORE selector. Count those literal tags even in rows before the selected PC.
    # Reconcile with the independent opcode-tag counts and the signed member byte count.
    consumed = 0; seen = set(); prev_end = 0
    for raw in io.BytesIO(data):
        cut = raw.index(b','); pc = int(raw[1:cut]); n = int(raw[cut+1:raw.index(b',',cut+1)])
        need(n > 0 and pc >= prev_end, 'overlapping or unordered indexed rows'); prev_end = pc+n
        nw = raw.count(b'["space",')
        need(nw == raw.count(b'["LOAD",') + raw.count(b'["STORE",'), 'unmatched indexed selector')
        if pc in packets:
            row,w = packets[pc]
            need((json.dumps(row,separators=(',',':'))+'\n').encode('ascii') == raw, 'original literal listing fields at '+hex(pc))
            need(widths[consumed:consumed+nw] == w, 'width correspondence at '+hex(pc))
            seen.add(pc)
        consumed += nw
    need(consumed == len(widths), 'unconsumed original widths')
    need(seen == selected, 'incomplete selected band coverage')


def original_tapes(root, packets, physical):
    original = None; owner_counts = {}
    for name, fpin in FUNCS.items():
        export = root/'runs'/name/'export'; indexed = export/'indexed'
        owner_counts[name] = original_owners(pinned(export/'functions.tsv',fpin),physical)
        idx = json.loads(pinned(indexed/'index.json',IDX)); art = idx['artifacts']
        need((idx['sha256'],art['sho.text.jsonl.gz'],art['sho.text.jsonl.gz.widths']) == (IMAGE,GZ,WIDTHS), 'original tape authority')
        # Authenticate each historical export; decompress the shared content once only.
        if original is not None:
            for file in ('sho.text.jsonl.gz','sho.text.jsonl.gz.widths','sho.text.jsonl.gz.tsv'):
                with (indexed/file).open('rb') as f:
                    need(file_digest(f,'sha256').hexdigest() == art[file], 'second original tape differs: '+file)
            continue
        blob = pinned(indexed/'sho.text.jsonl.gz',GZ)
        tapes = pinned(indexed/'sho.text.jsonl.gz.widths',WIDTHS)
        tab = pinned(indexed/'sho.text.jsonl.gz.tsv',art['sho.text.jsonl.gz.tsv'])
        by_band = {}
        for pc in packets:
            by_band.setdefault(pc & ~65535,set()).add(pc)
        count = 0; offset = woffset = 0; covered = set()
        for rec in tsv(tab):
            band = int(rec['band_va'],16); length = int(rec['compressed_bytes']); wl = int(rec['widths_bytes'])
            need(offset == int(rec['file_offset']) and woffset == int(rec['widths_offset']), 'band offset mismatch')
            if band in by_band:
                need(band not in covered, 'duplicate member'); covered.add(band)
                member = gzip.decompress(blob[offset:offset+length]); count += member.count(b'\n')
                need(member.count(b'\n') == int(rec['instructions']), 'member row count')
                match_band(member,tapes[woffset:woffset+wl],packets,by_band[band])
            offset += length; woffset += wl
        need((offset,woffset,covered) == (len(blob),len(tapes),set(by_band)), 'member coverage')
        original = dict(bands=len(covered), indexed_rows_examined=count)
    return {**original,'owner_census':owner_counts}


def active_sites(w45, review, files, packets, names):
    sites = {}; kcounts = Counter(); stops = Counter(); widths = {pc:x[0][1] for pc,x in packets.items()}
    with (w45/'generated/sites.tsv').open('rb') as f:
        header = f.readline(); source_digest = sha256(header)
        need(header == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n', 'W45 sites header')
        for raw in f:
            source_digest.update(raw)
            va = int(raw[:raw.index(b'\t')],16)
            if va in packets:
                fields = raw.decode('ascii').rstrip('\n').split('\t'); _,n,ops,owner,mn,k,t,why = fields
                row = packets[va][0]
                need((int(n),int(ops),owner,mn) == (widths[va],len(row[3]),'',row[2]), 'W45 site fields')
                need(va not in sites and k in KINDS and (mn != 'CALL' or k == 'stop'), 'duplicate, enabled call, or new case kind')
                need((k == 'stop') == bool(why), 'reason mismatch')
                sites[va] = fields; kcounts[k] += 1
                if k == 'stop': stops[mn+':'+why] += 1
    need(source_digest.hexdigest() == SITES,'W45 sites digest')
    need(sites.keys() == packets.keys(), 'missing active site')
    pending = set(sites)
    for band in sorted({pc & ~65535 for pc in sites}):
        key = 'bands/%08x.tsv'%band
        for raw in io.BytesIO(pinned(review/key,files[key])):
            va = raw.split(b'\t',1)[0]
            if va == b'va': continue
            pc = int(va,16)
            if pc in sites:
                *site, line = raw.decode('ascii').rstrip('\n').split('\t')
                need(pc in pending and site == sites[pc] and int(line) > 0,'W47 physical case correspondence')
                pending.remove(pc)
                if pc in names:
                    need(line == names[pc], 'W47 target line mismatch')
    need(not pending, 'missing W47 cases')
    return sites,kcounts,stops


def atlas(ranges, root_of, packets, sites):
    rows = {e:Counter() for e in ranges}
    for pc,e in root_of.items():
        row = packets[pc][0]; counts = rows[e]
        counts['rows'] += 1; counts['bytes'] += row[1]; counts['ops'] += len(row[3]); counts[sites[pc][5]] += 1
    lines = [HEADER]
    for entry,ct in sorted(rows.items()):
        spans = ranges[entry]
        need(ct['bytes'] == sum(z-a for a,z in spans) and ct['rows'] == sum(ct[k] for k in KINDS), 'bad extent totals')
        values = [ct[k] for k in ('rows','bytes','ops',*KINDS)]
        lines.append('\t'.join([hex(entry),';'.join('%08x-%08x'%(a,z-1) for a,z in spans),*map(str,values)])+'\n')
    return ''.join(lines).encode('ascii')


def provenance_ledger(physical, packets, image, section):
    """Commit the physical order and each fragment's exact, already matched literal subset."""
    header = 'entry\tfirst\tend_exclusive\tpe_offset\trows\tbytes\tops\tselectors\tir_sha256\twidths_sha256\tbytes_sha256\n'
    out = [header]; total = [sha256(),sha256(),sha256()]; ir_bytes = 0
    for lo,hi,e in physical:
        off = section[2] + lo - section[0]; raw = memoryview(image)[off:off+hi-lo]
        local = [sha256(),sha256()]; nrows = nops = nw = 0; pc = lo
        while pc < hi:
            row,w = packets[pc]; line = (json.dumps(row,separators=(',',':'))+'\n').encode('ascii')
            for h,x in zip(local,(line,w)): h.update(x)
            total[0].update(line); total[1].update(w); ir_bytes += len(line)
            nrows += 1; nops += len(row[3]); nw += len(w); pc += row[1]
        total[2].update(raw)
        out.append('\t'.join(map(str,[hex(e),hex(lo),hex(hi),hex(off),nrows,hi-lo,nops,nw,
                                    local[0].hexdigest(),local[1].hexdigest(),digest(raw)]))+'\n')
    ledger = ''.join(out).encode('ascii')
    return ledger,dict(ir_jsonl_bytes=ir_bytes,ir_jsonl_sha256=total[0].hexdigest(),
                       width_stream_sha256=total[1].hexdigest(),pe_subset_sha256=total[2].hexdigest(),ledger_sha256=digest(ledger))


def published(expected, actual, declared):
    need(declared == digest(actual) and actual == expected,'published extent TSV differs')


def emit_if_changed(path, data):
    if not path.exists() or path.read_bytes() != data:
        path.write_bytes(data)


def controls():
    results = []
    def reject(name, func, *args):
        try: func(*args)
        except Rejected: results.append(name)
        else: raise Rejected('negative control accepted: '+name)
    spans = {15:[[10,12],[15,17]],20:[[20,21]]}; lens = {10:2,15:1,16:1,20:1}
    phys,roots = geometry(spans,lens,0,30)
    need(roots[10] == roots[15] == 15 and 12 not in roots,'synthetic reverse split')
    reject('gap in tile',geometry,spans,{k:v for k,v in lens.items() if k != 16},0,30)
    reject('cross-end tile',geometry,spans,{**lens,10:3},0,30)
    reject('gap-bridging row',geometry,spans,{**lens,12:3},0,30)
    reject('shared byte',geometry,{**spans,16:[[16,17]]},lens,0,30)
    reject('entry inside literal row',geometry,{11:spans[15],20:spans[20]},lens,0,30)
    reject('trailing row',geometry,spans,{**lens,25:1},0,30)
    reject('original owner collision',original_owners,b'entry_va\tinclusive_ranges\n01\t00000008-0000000a\n',phys)
    need(original_owners(b'entry_va\tinclusive_ranges\n01\t0000000c-0000000e\n',phys)==1,'split hole not owned by extent')
    row0 = [1,1,'A',[['LOAD',None,[['space','fake',0]]]]]
    row1 = [2,1,'B',[['STORE',None,[['space','fake',0]]],['LOAD',None,[['space','fake',0]]]]]
    member = b''.join((json.dumps(r,separators=(',',':'))+'\n').encode('ascii') for r in (row0,row1))
    p = {2:(row1,b'\x02\x08')}; match_band(member,b'\x04\x02\x08',p,{2})
    reject('width reordered',match_band,member,b'\x04\x08\x02',p,{2})
    reject('suffix selector missing',match_band,member,b'\x04\x02',p,{2})
    reject('literal operand drift',match_band,member.replace(b'fake',b'other'),b'\x04\x02\x08',p,{2})
    reject('missing original PC',match_band,member,b'\x04\x02\x08',p,{2,3})
    sample_packets = {pc:([pc,n,'L',[]],b'') for pc,n in lens.items()}
    sample_sites = {pc:['','','','','',k] for pc,k in zip(lens,('native','stop','branch','ret'))}
    table = atlas(spans,roots,sample_packets,sample_sites)
    expected = (HEADER+'0xf\t0000000a-0000000b;0000000f-00000010\t3\t4\t0\t1\t1\t0\t1\n'
                 +'0x14\t00000014-00000014\t1\t1\t0\t0\t0\t1\t0\n').encode('ascii')
    published(expected,table,digest(table))
    wrong = table.replace(b'00000010',b'00000011')
    reject('repinned inclusive endpoint drift',published,table,wrong,digest(wrong))
    wrong = table.replace(b'\t0\t1\n',b'\t1\t0\n',1)
    reject('repinned stop recategorization',published,table,wrong,digest(wrong))
    # A fabricated file with a non-identity RVA/raw section mapping. These are
    # arbitrary marker bytes, not an executable instruction stream.
    fake = bytearray(512); fake[:2] = b'MZ'; struct.pack_into('<I',fake,60,64)
    h = 64; fake[h:h+4] = b'PE\0\0'; struct.pack_into('<HH',fake,h+4,0x14c,1)
    struct.pack_into('<H',fake,h+20,96); opt = h+24
    struct.pack_into('<H',fake,opt,0x10b); struct.pack_into('<I',fake,opt+28,0x10000)
    s = opt + 96; fake[s:s+8] = b'.text\0\0\0'; struct.pack_into('<IIII',fake,s+8,9,0x9000,16,400)
    fake[406:409] = b'XYZ'; section = text_section(fake)
    need(section == (0x19000,0x19009,400),'nonidentity synthetic PE mapping')
    proto = (json.dumps([[0x19006,3,'marker',[]],'','58595a'])+'\n').encode('ascii')
    load_packets(proto,fake,section)
    reject('wrong PE literal byte',load_packets,proto.replace(b'58595a',b'58595b'),fake,section)
    reject('raw padding beyond virtual section',load_packets,proto.replace(str(0x19006).encode(),str(0x19007).encode()),fake,section)
    struct.pack_into('<I',fake,s+20,509)
    reject('unbacked PE section',text_section,fake)
    return results


def verify(a):
    root = a.root.resolve(); base = root/a.baseline; trial = root/a.trial; review = base/'review'
    need(a.baseline_sha == CAT and a.trial_sha == TRIAL, 'unexpected proof roots')
    cat = json.loads(pinned(review/'catalog.json',CAT)); f = cat['files']; idx = json.loads(pinned(trial/'index.json',TRIAL))
    w45 = root/'runs/sho-machine-fields-913311e'; active = json.loads(pinned(w45/'INDEX.json',W45))
    need(cat['linked_index'] == W45 and active['integrity']['generated/sites.tsv'] == SITES and active['input_sha256'] == IMAGE, 'W45 provenance')
    need(cat['runtime_authority'] is False and cat['observed_gameplay'] is False and active['live_clearance'] is False, 'non-active map required')
    need(idx['authorized'] is False and idx['read_only'] is True and idx['held'] == {} and idx['schema'] == 1, 'trial status')
    need((f['targets.tsv'],idx['catalog'],idx['packets'],idx['image'],idx['targets']) == (TARGETS,CAT,PACK,IMAGE,TARGETS),'trial chain')
    names = {}; allnames = set()
    for r in tsv(pinned(review/'targets.tsv',TARGETS)):
        e = int(r['target'],16); need(e not in allnames,'duplicate target'); allnames.add(e)
        if r['status'] == 'unowned':
            need(r['owner'] == '' and int(r['active']) > 0,'target is not unowned active case'); names[e] = r['active']
    ranges = {int(k,16):v for k,v in idx['ranges'].items()}
    need(ranges.keys() == names.keys(),'unowned target census')
    image = pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE); section = text_section(image)
    packets,selectors = load_packets(pinned(trial/'packets.jsonl',PACK),image,section)
    need(len(packets) == idx['rows'],'packet count')
    physical, attribution = geometry(ranges,{pc:row[1] for pc,(row,w) in packets.items()},*section[:2])
    provenance = original_tapes(root,packets,physical)
    sites,kinds,stops = active_sites(w45,review,f,packets,names)
    data = atlas(ranges,attribution,packets,sites)
    ledger,components = provenance_ledger(physical,packets,image,section)
    exceptions = [r for r in tsv(data) if len(ranges[int(r['entry'],16)]) != 1 or ranges[int(r['entry'],16)][0][0] != int(r['entry'],16)]
    summary = dict(roots=len(ranges),fragments=len(physical),total_named=len(allnames),packets=len(packets),bytes=sum(z-a for a,z,e in physical),
                   ops=sum(len(row[3]) for row,w in packets.values()),selectors=sum(selectors.values()),width_histogram=dict(selectors),
                   cases=dict(kinds),refusals=dict(stops),exceptional=exceptions,orphans_sha256=digest(data),orphans_bytes=len(data),
                   table_header=HEADER.rstrip(),controls=controls(),**provenance,**components)
    if a.post is not None:
        dest = root/a.post/'review'; post = json.loads(pinned(dest/'catalog.json',a.post_sha))
        need(post['runtime_authority'] is False and post['observed_gameplay'] is False and post['linked_index'] == W45,'post lost authority cut')
        published(data,(dest/'orphans.tsv').read_bytes(),post['files']['orphans.tsv'])
        summary['post_catalog'] = a.post_sha
    if a.emit:
        need(a.post is None,'no emitting in post mode'); path = Path(__file__).resolve().parent
        emit_if_changed(path/'orphans.tsv',data)
        emit_if_changed(path/'fragments.tsv',ledger)
        emit_if_changed(path/'evidence.json',(json.dumps(summary,indent=2,sort_keys=True)+'\n').encode('ascii'))
    return summary


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root',type=Path,required=True); p.add_argument('--baseline',type=Path,required=True)
    p.add_argument('--baseline-sha',required=True); p.add_argument('--trial',type=Path,required=True); p.add_argument('--trial-sha',required=True)
    p.add_argument('--post',type=Path); p.add_argument('--post-sha'); p.add_argument('--emit',action='store_true')
    a = p.parse_args()
    if (a.post is None) != (a.post_sha is None): p.error('--post and --post-sha must be supplied together')
    print(json.dumps(verify(a),sort_keys=True))
