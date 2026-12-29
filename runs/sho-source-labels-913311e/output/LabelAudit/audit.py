"""Private W39 static source navigation. No executable or script material is loaded as code."""
import argparse
from bisect import bisect_right
from collections import Counter
import csv
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys

IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
INDEX = '1309cc1515235ba174efa8a04098c1d3d73418b48c172e5661a59743cfaf034f'
GEN = 'ccfcca3df89eb47d31988ef31caf30e96353e8c1520ed5917278ec50c1dd2899'
OWNERS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
SITES = '8da3aedcff244e4652aa0db7315cbc64e37cea3c9d36fff0afbaeed1202d9d7f'
SWITCHES = 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
W1 = Path('runs/sho-wave1-913311e/output')
W22 = Path('runs/sho-script-owners-913311e/export')
W37 = Path('runs/sho-thread-values-913311e/generated')
INPUTS = {
    'exports': ('BindingIndex/bindings_ext.tsv','bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8'),
    'members': ('EngineTypes/members.tsv','c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397'),
    'slots': ('EngineTypes/slots.tsv','74905a3d326c64f6b24c5cb517b24e803c51ace5322cf6bb2f85ff0de87c25b5'),
    'protocols': ('EngineTypes/protocols.tsv','d8d81e537d9ecb8e067f9ffd91f24beb300e906b88d87ecdbc5042e2d3af9c6c'),
}
LH = b'source\tline\tscope\tname\trole\ttarget\twitness\n'
OH = b'target\tstatus\towner\tband\tline\n'

def need(condition, why):
    if not condition:
        raise ValueError(why)

def checked(path, digest):
    data = path.read_bytes()
    need(hashlib.sha256(data).hexdigest() == digest, f'integrity mismatch: {path}')
    return data

def rows(data):
    return csv.DictReader(io.StringIO(data.decode('ascii'), newline=''), delimiter='\t', quoting=csv.QUOTE_NONE)

def raw_labels(root):
    catalog = {}
    for src, (rel, digest) in INPUTS.items():
        for line, r in enumerate(rows(checked(root / W1 / rel, digest)), 2):
            if src == 'exports':
                ns, name = r['module'], r['member']
                roles = [(r['kind'], 'target_va', 'registration_va'), ('tp_new','tp_new','registration_va')]
            elif src == 'members':
                ns, name = r['map_anchor'], r['name']
                setter = 'setter_diagnostic' if r['setter_evidence'] == 'read_only_diagnostic' else 'setter'
                roles = [('getter','getter_va','getter_literal_va'), (setter,'setter_va','setter_literal_va'), ('method','method_va','methoddef_va')]
            else:
                ns, name = r['type'], r['slot']
                roles = [('slot' if src == 'slots' else 'protocol','target_va','cell_va')]
            for role, tc, wc in roles:
                if r[tc]:
                    va = int(r[tc],16)
                    cells = src,str(line),ns,name,role,hex(va),hex(int(r[wc],16))
                    key = '\t'.join(cells).encode('ascii')
                    need(key not in catalog, 'duplicate raw source key')
                    catalog[key] = va,role
    return catalog

def select(catalog, supplied):
    if supplied is None:
        return list(catalog.values())
    need(supplied.startswith(LH) and supplied.endswith(b'\n') and b'\r' not in supplied, 'invalid labels header or framing')
    previous = None
    result = []
    for i, line in enumerate(supplied[len(LH):].split(b'\n')[:-1], 2):
        need(line in catalog, f'unknown, stale or malformed source label at line {i}')
        source, physical, _, _, role, _, _ = line.split(b'\t')
        key = source, int(physical), role
        need(previous is None or key > previous, f'repeated or unordered source key at line {i}')
        previous = key
        result.append(catalog[line])
    return result

def group_targets(labels):
    kinds = {}
    for va, role in labels:
        data = role == 'type'
        need(va not in kinds or kinds[va] == data, f'mixed type/code at {va:#x}')
        kinds[va] = data
    return kinds

def text_bounds(image):
    pe, = struct.unpack_from('<I', image, 60)
    need(image[:2] == b'MZ' and image[pe:pe+4] == b'PE\0\0', 'image headers')
    nsec, = struct.unpack_from('<H',image,pe+6)
    opt_size, = struct.unpack_from('<H',image,pe+20)
    opt = pe+24
    need(struct.unpack_from('<H',image,opt)[0] == 0x10b,'expected PE32')
    base, = struct.unpack_from('<I',image,opt+28)
    sec = opt+opt_size
    bounds = []
    for pos in range(sec,sec+nsec*40,40):
        if image[pos:pos+8].rstrip(b'\0') == b'.text':
            size, rva = struct.unpack_from('<II',image,pos+8)
            bounds.append((base+rva,base+rva+size))
    need(len(bounds)==1,'missing or duplicate text section')
    return bounds[0]

def indexed(intervals):
    ordered = sorted(intervals)
    prev = -1
    for lo,hi,_ in ordered:
        need(prev <= lo < hi,'overlapping or empty indexed intervals')
        prev = hi
    return [v[0] for v in ordered], ordered

def lookup(index, target):
    starts, intervals = index
    i = bisect_right(starts,target)-1
    if i >= 0 and target < intervals[i][1]:
        return intervals[i][2]
    return None

def owner_maps(old, new):
    original = old.splitlines()
    current = new.splitlines()
    need(len(original) == len(current) and all(a == b.rsplit(b'\t',3)[0] for a,b in zip(original,current)), 'W37 functions do not project exactly onto W22')
    entries, ranges = {}, []
    for r in rows(old):
        va = int(r['entry_va'],16)
        need(va not in entries and r['thunk'] in ('0','1'),'bad owner/thunk record')
        entries[va] = r['thunk']=='1'
        total = 0
        for raw in r['inclusive_ranges'].split(';'):
            a,b = (int(x,16) for x in raw.split('-'))
            ranges.append((a,b+1,va))
            total += b-a+1
        need(total == int(r['body_byte_count']), 'W22 range length disagrees')
    index = indexed(ranges)
    need(all(lookup(index,e) == e for e in entries),'entry outside its own range')
    return entries,index

def site_matches(sites, keys, expected_n):
    # Sweep sorted target keys once; keep neither an instruction index nor any guest operations.
    matches = {}
    stream = io.BytesIO(sites)
    need(stream.readline().startswith(b'va\tsize\tops\towner\t'), 'sites header')
    j = 0
    end = -1
    n = 0
    for row in stream:
        start,size,_,owner,_ = row.split(b'\t',4)
        va = int(start,16)
        need(end <= va,'overlapping or unsorted sites')
        end = va+int(size)
        need(va < end,'empty site')
        n += 1
        while j < len(keys) and keys[j] < end:
            t = keys[j]
            if va <= t:
                matches[t] = (va, int(owner,16) if owner else None)
            j += 1
    need(n == expected_n,'sites-index row count')
    return matches

BLOCK = re.compile(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&((fn|part|orphan)_([0-9a-f]{8}))\},')

def dispatch_blocks(data, entries):
    # The generated Block array is a second source of native block names and owner keys.
    header = b'static constinit const Block blocks[] = {\n'
    start = data.index(header)+len(header)
    end = data.index(b'\n};\n',start)
    spans, functions = [], set()
    for raw in data[start:end].splitlines():
        match = BLOCK.fullmatch(raw)
        need(match is not None,'bad generated dispatch block')
        lo,hi,owner = (int(s,16) for s in match.groups()[:3])
        symbol,kind,first = match.groups()[3:]
        need(lo == int(first,16) and (lo == owner) == (kind == b'fn') and (owner == 0) == (kind == b'orphan'), 'wrong block identity')
        need(not owner or owner in entries, 'unknown block owner')
        if kind == b'fn':
            functions.add(lo)
        spans.append((lo,hi,(owner or None,symbol)))
    need(functions == entries.keys(), 'W22 and generated dispatch entries disagree')
    return indexed(spans)

ENTRY_COMMENT = re.compile(rb'// [^\r\n]+ \(entry (0x[0-9a-f]+)\)')
DECL = re.compile(rb'Transfer (fn|part|orphan)_([0-9a-f]{8})\(')
CASE = re.compile(rb'case (0x[0-9a-f]+):')

def source_cases(data, targets, band_base):
    # Only declarations, source annotations and whole-line case labels are examined.
    found = {}
    annotated = active = None
    fn = symbol = None
    in_pc_switch = False
    for line_no, raw in enumerate(io.BytesIO(data),1):
        if raw.startswith(b'// '):
            m = ENTRY_COMMENT.fullmatch(raw.rstrip(b'\n\r'))
            if m:
                annotated = int(m[1],16)
        elif raw.startswith(b'Transfer '):
            in_pc_switch = False
            m = DECL.match(raw)
            active = annotated if m and m[1] != b'orphan' else None
            fn = m[1] if m else None
            symbol = fn + b'_' + m[2] if m else None
            if fn == b'fn':
                need(active == int(m[2],16), 'entry/name mismatch')
            annotated = None
        elif raw.rstrip(b'\n\r') == b'switch(pc) {':
            in_pc_switch = fn is not None
        elif raw.startswith(b'default:'):
            in_pc_switch = False
        elif raw.startswith(b'case '):
            m = CASE.fullmatch(raw.rstrip(b'\n\r'))
            if not m:
                continue
            va = int(m[1],16)
            if va in targets:
                need((va & ~0xffff) == band_base and va not in found and in_pc_switch,'wrong band, duplicate or unbound case')
                need((active,symbol) == targets[va] and (fn == b'orphan') == (active is None),'case owner or selected block disagrees')
                found[va] = line_no
    need(set(found) == targets.keys(),'missing exact case')
    return found

def classify(va, data, bounds, hit, owner, in_gap, entries):
    if data or not bounds[0] <= va < bounds[1]:
        need(not bounds[0] <= va < bounds[1] and hit is None and owner is None and not in_gap, 'type or outside overlaps text evidence')
        return ('data' if data else 'outside'),None,False
    if hit is None:
        need(in_gap and owner is None,'missing site is not a proved unowned gap')
        return 'gap',None,False
    start, site_owner = hit
    need(not in_gap and owner == site_owner, 'W22 range and W37 site owner/gap disagree')
    exact = start == va
    if va in entries:
        need(exact and owner == va, 'entry is not an exact self-owned instruction')
        return ('thunk' if entries[va] else 'entry'),owner,True
    return ('unowned' if owner is None else 'interior'),owner,exact

def run(root, gen, index_sha, labels_path):
    need(index_sha == INDEX and gen.resolve() == (root/W37).resolve(),'only the pinned W37 generated baseline and INDEX are accepted')
    index = json.loads(checked(gen.parent/'INDEX.json',index_sha))
    integrity = index['integrity']
    need(index['export'] == W22.as_posix() and index['input_sha256'] == IMAGE and integrity['generated/generated.json'] == GEN,'wrong W37 provenance')
    manifest = json.loads(checked(gen/'generated.json',GEN))
    hashes = manifest['files']
    need(manifest['inputs']['client']==IMAGE and manifest['inputs']['functions']==OWNERS and hashes['sites.tsv']==SITES and hashes['switches.tsv']==SWITCHES, 'generated provenance')
    si = json.loads(checked(gen.parent/'checks/sites-index.json',integrity['checks/sites-index.json']))
    need(si['sites_sha256']==SITES and si['switches_sha256']==SWITCHES,'wrong site index')
    checked(gen/'switches.tsv',SWITCHES)
    bounds = text_bounds(checked(root/'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE))
    labels = select(raw_labels(root), labels_path.read_bytes() if labels_path else None)
    kinds = group_targets(labels)
    keys = sorted(kinds)
    entries,owners = owner_maps(checked(root/W22/'functions.tsv',OWNERS),checked(gen/'functions.tsv',hashes['functions.tsv']))
    blocks = dispatch_blocks(checked(gen/'program.cpp',hashes['program.cpp']),entries)
    gaps = indexed((int(r['start'],16),int(r['end_exclusive'],16),True) for r in rows(checked(gen/'gaps.tsv',hashes['gaps.tsv'])))
    sites = site_matches(checked(gen/'sites.tsv',SITES),keys,si['rows'])
    classified, bands = {}, {}
    for va in keys:
        status,owner,exact = classify(va,kinds[va],bounds,sites.get(va),lookup(owners,va),lookup(gaps,va),entries)
        block = lookup(blocks,va)
        need((block is not None) == (va in sites) and (block is None or block[0] == owner), 'generated dispatch block and site disagree')
        classified[va] = status,owner
        if exact:
            bands.setdefault(va & ~0xffff,{})[va] = block
    lines = {}
    for base, targets in bands.items():
        path = f'bands/{base:08x}.cpp'
        hits = source_cases(checked(gen/path,hashes[path]),targets,base)
        lines.update({va:(path,str(no)) for va,no in hits.items()})
    result = bytearray(OH)
    for va,(status,owner) in classified.items():
        fields = (hex(va),status,'' if owner is None else hex(owner),*lines.get(va,('','')))
        result.extend(('\t'.join(fields)+'\n').encode('ascii'))
    print(json.dumps({'mode':'selected' if labels_path else 'raw candidates','labels':len(labels),'distinct':len(keys),'multi_label_targets':sum(n>1 for n in Counter(va for va,_ in labels).values()),'status':dict(Counter(s for s,_ in classified.values())),'exact_cases':len(lines),'bands_read':len(bands),'sha256':hashlib.sha256(result).hexdigest()},sort_keys=True))
    return result

def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root',required=True,type=Path)
    ap.add_argument('--baseline',required=True,type=Path)
    ap.add_argument('--baseline-index-sha',required=True)
    ap.add_argument('--labels',type=Path)
    ap.add_argument('--emit',type=Path)
    ap.add_argument('--verify',type=Path)
    a = ap.parse_args()
    result = run(a.root,a.root/a.baseline,a.baseline_index_sha,a.labels)
    if a.verify:
        need(a.verify.read_bytes()==result,'locations byte mismatch')
    if a.emit:
        with a.emit.open('xb') as f:
            f.write(result)

if __name__=='__main__':
    try:
        main()
    except (ValueError,OSError,KeyError) as err:
        sys.exit(str(err))
