"""Verify the two CRT arrays and recovery scope from inert, pinned evidence. Python 3.10+."""
import argparse
from bisect import bisect_left
from collections import Counter, defaultdict
import csv
import gzip
from hashlib import sha256
import json
from pathlib import Path
import struct

IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
GZ = 'sho.text.jsonl.gz'
BASE = 0x400000
TABLE = 0x8a4a48
PHASES = [('C', 0x8a68d4, 0x8a68e0, 2), ('C++', TABLE, 0x8a68d0, 1301)]
PINS = {
    'wave3': ('d965f63dfb9c6eb93283b077f582240ae50d845d8a3a96c2cefdf9eab9b40d62',
              'e340bc38f9365eaf7c36f22e82daf9087bb686f8992fc500b2ef3ee746ee7ab6'),
    'bringup': ('e802a8a0960dc9f8bfb683ed6e2d5f61decf08660b5b3050b47f6c4fd9d1222e',
                '87ada2d5afdd7a49ee16db03969c08181fc8996d96db2f3b7edae0c3202a9265'),
}


def require(ok, reason):
    if not ok:
        raise ValueError(reason)


def pinned(data, digest):
    require(sha256(data).hexdigest() == digest, 'digest mismatch: ' + digest)
    return data


def rows(path, digest):
    data = pinned(path.read_bytes(), digest)
    return csv.DictReader(data.decode('utf-8').splitlines(), delimiter='\t')


def slots(data):
    result = {}
    for phase, lo, hi, n in PHASES:
        words = struct.unpack_from('<%dI' % ((hi-lo)//4), data, lo-TABLE)
        targets = [x for x in words if x]
        require(len(targets) == n and len(set(targets)) == n, 'null/duplicate target')
        result[phase] = list(zip(range(lo, hi, 4), words))
    require([v for _, v in result['C']] == [0, 0x694ec8, 0x6958aa], 'C order')
    return result


def tables(repo, w1):
    # Only .text and .rdata slices with file offset = VA - preferred base.
    with (repo / 'Storm Hawks Sky Race/dev/game/sho.exe').open('rb') as src:
        src.seek(60)
        nt, = struct.unpack('<I', src.read(4))
        require(nt < 4096, 'header offset')
        src.seek(nt)
        h = src.read(24)
        require(h[:6] == b'PE\0\0L\x01', 'PE32')
        opt = src.read(struct.unpack_from('<H', h, 20)[0])
        require(struct.unpack_from('<I', opt, 28)[0] == BASE, 'base')
        for name, rva, size in ((b'.text', 0x1000, 0x4a3000), (b'.rdata', 0x4a4000, 0x169000)):
            sec = src.read(40)
            require(sec[:8].rstrip(b'\0') == name and struct.unpack_from('<III', sec, 12) == (rva, size, rva), 'mapping')
        for (_, lo, hi, _), (call, thunk, iat) in zip(PHASES, [(0x694d78, 0x695734, 0x8a4534), (0x694da1, 0x69572e, 0x8a4538)]):
            src.seek(call-10-BASE)
            require(src.read(17) == struct.pack('<BIBIBiBB', 0x68, hi, 0x68, lo, 0xe8, thunk-call-5, 0x59, 0x59), 'bounds/call')
            src.seek(thunk-BASE)
            require(src.read(6) == struct.pack('<BBI', 0xff, 0x25, iat), 'IAT thunk')
        src.seek(TABLE-BASE)
        data = pinned(src.read(0x8a68e0-TABLE), '80189d519141e19e7f52f208ee2b8ba9f2bfda8bea3f6bd02d65792e91614e5a')
    ledger = slots(data)
    ref = rows(w1 / 'output/CrtRoots/table.tsv', 'e687e2809b9ac1431a5c442eb3d17b0fcbefd21796fbdfe64c26dba9e7c3d16f')
    check_order(ledger['C++'], [(int(x['slot_va'],16), int(x['target_va'],16)) for x in ref])
    return ledger


def check_order(actual, reference):
    require(actual == reference, 'slot order')


def check_body(a, ranges, size):
    require(any(lo <= a < hi for lo, hi in ranges), 'entry not owned')
    require(all(0x401000 <= lo < hi <= 0x8a37f7 for lo, hi in ranges), 'body outside text')
    require(sum(hi-lo for lo, hi in ranges) == size, 'body size')


def disjoint(intervals):
    end = 0
    for lo, hi, owner in intervals:
        require(lo >= end, 'overlap at ' + hex(owner))
        end = hi


def functions(path, digest):
    funcs, intervals = {}, []
    for x in rows(path, digest):
        a = int(x['entry_va'], 16)
        require(a not in funcs, 'duplicate owner')
        ranges = tuple((int(lo,16), int(hi,16)+1) for lo,hi in (item.split('-') for item in x['inclusive_ranges'].split(';')))
        check_body(a, ranges, int(x['body_byte_count']))
        funcs[a] = (ranges, x['thunk'], x['name'], x['name_source'])
        intervals.extend((lo, hi, a) for lo,hi in ranges)
    intervals.sort()
    disjoint(intervals)
    return funcs, intervals


def index(directory, digest):
    obj = json.loads(pinned((directory/'index.json').read_bytes(), digest))
    require(obj['sha256'] == IMAGE, 'image receipt')
    bands = rows(directory/(GZ+'.tsv'), obj['artifacts'][GZ+'.tsv'])
    return {int(r['band_va'],16): (int(r['file_offset']), int(r['compressed_bytes']), obj['bands'][r['band_va']],
                                   int(r['instructions']), int(r['decoded_bytes'])) for r in bands}


def band(src, spec):
    offset, length, digest, _, _ = spec
    src.seek(offset)
    return gzip.decompress(pinned(src.read(length), digest))


def window(raw, start, end):
    # Binary search sorted JSONL by VA; read only the requested instruction headers.
    low, high = 0, len(raw)
    while low < high:
        pos = raw.rfind(b'\n', low, (low+high)//2)+1
        pos = max(pos, low)
        if int(raw[pos+1:raw.index(b',', pos)]) < start:
            low = raw.index(b'\n', pos)+1
        else:
            high = pos
    while low < len(raw):
        comma = raw.index(b',', low)
        pc = int(raw[low+1:comma])
        if pc >= end:
            break
        length = int(raw[comma+1:raw.index(b',', comma+1)])
        require(1 <= length <= 15, 'instruction width')
        yield pc, length
        low = raw.index(b'\n', comma)+1


def tile(start, end, instructions):
    pc = start
    for a, n in instructions:
        require(a == pc, 'instruction gap or overlap')
        pc += n
    require(pc == end, 'straddling or missing final instruction')


def check_supplement(a, ranges, size):
    require(ranges == ((a,a+size),), 'supplement extent')


def compare_headers(dirs, queries, unresolved):
    indexes = [index(d/'indexed', pin[1]) for d,pin in zip(dirs, PINS.values())]
    by_band = defaultdict(list)
    for lo,hi in queries:
        for b in range(lo & ~65535, hi, 65536):
            by_band[b].append((lo,hi))
    old, new = defaultdict(list), defaultdict(list)
    with (dirs[0]/'indexed'/GZ).open('rb') as src3, (dirs[1]/'indexed'/GZ).open('rb') as src5:
        for b, ranges in sorted(by_band.items()):
            for src, ix, dest in zip((src3,src5), indexes, (old,new)):
                raw = band(src, ix[b])
                for lo,hi in ranges:
                    dest[lo].extend(window(raw,lo,hi))
                del raw
    # Compare per-band differences against all index rows, even for unrequested bands.
    require(indexes[0].keys()==indexes[1].keys(), 'band inventory')
    deltas = Counter()
    for sign, dest in ((-1,old),(1,new)):
        for lo,hi in queries:
            if hi-lo==1 and lo in unresolved:
                continue
            for pc,n in dest[lo]:
                b = pc & ~65535
                deltas[b,'insns'] += sign
                deltas[b,'bytes'] += sign*n
    for b, prior in indexes[0].items():
        current = indexes[1][b]
        require((current[3]-prior[3], current[4]-prior[4]) == (deltas[b,'insns'],deltas[b,'bytes']), 'band delta '+hex(b))
    return old, new, len(by_band)


def verify(repo):
    def wave(name):
        return repo/'runs'/('sho-'+name+'-913311e')
    w1 = wave('wave1')
    dirs = [wave(k)/'export' for k in PINS]
    ledger = tables(repo,w1)
    roots = {a:k for k,words in ledger.items() for _,a in words if a}
    require(len(roots)==1303, 'shared roots')
    manifest = json.loads(pinned((w1/'shared/initializers/manifest.json').read_bytes(), '97ca6734c56db85dbdae367e94be3cd085942d2e390ac78ffcd5eb162e34485c'))
    require(manifest['sha256']==IMAGE and sorted(int(r['va'],16) for r in manifest['functions']) == sorted(a for _,a in ledger['C++'] if a), 'W1 headers')
    groups = {int(x['root'],16):x for x in rows(w1/'output/CrtGroups/roots.tsv', '0a92b597d1ead8b5a9bbebc8b487156db35e0fa66435170cdb4ccebd37aa80d2')}
    seeds = {int(x['va'],16):x for x in rows(wave('wave2')/'derived/coverage/seeds.tsv','8a9cf16af0b4cf90f8099cfc6e174ede3cd4c9c02d031c752fa35143c4149b17')}
    spans = {a for a,r in seeds.items() if r['status']=='span_proven'}
    supplements = spans - roots.keys()
    require((len(spans),len(supplements))==(1850,686), 'span coverage')
    old,_ = functions(dirs[0]/'functions.tsv',PINS['wave3'][0])
    new,intervals = functions(dirs[1]/'functions.tsv',PINS['bringup'][0])
    require(len(old)==32173 and len(new)==34029 and all(new.get(a)==v for a,v in old.items()), 'prior owner mutation')
    require(groups.keys()=={a for a,k in roots.items() if k=='C++' and a not in old}, 'W1 group inventory')
    require(set(new)-old.keys()==(roots.keys()|supplements)-old.keys(), 'new entry set')
    evidence = rows(dirs[1]/'recovered.tsv','bf5527da307a2cef0a0f4bda51642c63e2cd487dc923fd7e8551b411a7b3553b')
    expected = [(a,'initializer','existing' if a in old else 'defined') for a in sorted(roots)]
    expected.extend((a,'supplement','defined') for a in sorted(supplements))
    require([(int(r['va'],16),r['kind'],r['disposition']) for r in evidence]==expected, 'recovery scope')
    missing = seeds.keys()-new.keys()
    require(len(missing)==17 and all(seeds[a]['status']=='extent_unproven' for a in missing), 'unknown missing seeds')
    scope = roots | dict.fromkeys(supplements,'supplement')
    queries = [(lo,hi) for a in scope for lo,hi in new[a][0]]
    queries.extend((a,a+1) for a in missing)
    before,after,bands = compare_headers(dirs,queries,missing)
    counts = defaultdict(Counter)
    split, w3_missing, size_changes = {}, defaultdict(list), []
    for a,k in sorted(scope.items()):
        ranges,thunk,*_ = new[a]
        require(thunk=='0' and any(lo==a for lo,_ in ranges), 'non-entry/thunk')
        if a in supplements:
            check_supplement(a,ranges,int(seeds[a]['w1_size']))
        counter = counts[k]
        counter['roots'] += 1
        counter['W3_entries'] += int(a in old)
        counter['W3_header'] += int(bool(before[a]) and before[a][0][0]==a)
        if not before[a] or before[a][0][0]!=a:
            w3_missing[k].append(hex(a))
        size = sum(hi-lo for lo,hi in ranges)
        if a in seeds and size!=int(seeds[a]['w1_size']):
            size_changes.append(hex(a))
        if len(ranges)>1:
            split[hex(a)] = [{'start':hex(lo),'end_exclusive':hex(hi),'instructions':len(after[lo])} for lo,hi in ranges]
        for lo,hi in ranges:
            tile(lo,hi,after[lo])
            require(set(before[lo])<=set(after[lo]), 'W3 header change')
            counter['W5_instructions'] += len(after[lo])
            counter['W3_instructions'] += len(before[lo])
            counter['W5_bytes'] += hi-lo
            counter['W3_bytes'] += sum(n for _,n in before[lo])
            counter['components'] += 1
        if a in groups:
            g = groups[a]
            require((a,int(g['end_exclusive'],16)) in ranges and len(after[a])==int(g['instructions']), 'W1 entry run '+hex(a))
            require(bool(int(g['w0_decoded'])) == (bool(before[a]) and before[a][0][0]==a), 'W1 decode vs W3')
            if len(ranges)>1:
                require(int(g['tail_target'],16)==ranges[0][0], 'W1 split tail')
    require(len(split)==5 and size_changes==['0x89a380'], 'unexpected W1 size deltas')
    require(counts['C++']['W3_header']==1286 and counts['C++']['W3_entries']==133 and not counts['C']['W3_header'], 'CRT baseline')
    unresolved = {}
    for a in sorted(missing):
        end = a + int(seeds[a]['w1_size'])
        i = max(0,bisect_left(intervals,(a,))-1)
        touching = []
        while i<len(intervals) and intervals[i][0]<end:
            lo,hi,owner = intervals[i]
            if hi>a:
                require(lo>a,'missing seed already owned')
                touching.append(hex(owner))
            i+=1
        unresolved[hex(a)] = {'hypothetical_end':hex(end),'owners_if_contiguous':touching,'W3_header':bool(before[a]),'W5_header':bool(after[a])}
    require(sum(bool(v['owners_if_contiguous']) for v in unresolved.values())==10,'unresolved overlap count')
    require(sum(x['W5_header'] for x in unresolved.values())==7,'unresolved header count')
    delta = {metric:sum(x['W5_'+metric]-x['W3_'+metric] for x in counts.values()) for metric in ('instructions','bytes')}
    return {'verified':True,'image_receipt':IMAGE,'bands_per_wave':bands,'W3_rows_preserved':len(old),'W5_entries':len(new),
            'per_band_index_net_increase_matched':delta,'unresolved_count':len(unresolved),
            'W5_components':len(intervals),'W5_overlaps':0,'W2_proven_spans':len(spans),'W1_group_entry_instructions':sum(int(g['instructions']) for g in groups.values()),
            'slots':{k:{'words':len(v),'nulls':sum(not a for _,a in v)} for k,v in ledger.items()},'scope':counts,'split':split,
            'W1_seed_size_deltas_in_recovered':size_changes,'W3_absent_CRT_headers':{k:w3_missing[k] for k in roots.values()},
            'unresolved':unresolved,'execution_authorized':False}


def negative():
    outcomes = {}
    def rejects(label,reason,fn,*args):
        try:
            fn(*args)
        except ValueError as exc:
            require(str(exc).startswith(reason), 'wrong rejection: '+label)
            outcomes[label] = str(exc)
        else:
            raise ValueError('accepted: '+label)
    rejects('swapped_slots','slot order',check_order,[(4,8),(8,9)],[(4,9),(8,8)])
    rejects('zero_early_stop','slot order',check_order,[],[(4,0),(8,9)])
    duplicate = bytearray(0x8a68e0-TABLE)
    struct.pack_into('<III',duplicate,0x8a68d4-TABLE,0,0x694ec8,0x694ec8)
    rejects('duplicate_target','null/duplicate',slots,duplicate)
    rejects('foreign_entry','entry not owned',check_body,0x401004,[(0x401000,0x401004)],4)
    rejects('double_claim','overlap',disjoint,[(1,5,1),(4,7,4)])
    rejects('hole','instruction gap',tile,10,15,[(10,2),(13,2)])
    rejects('cross_end','straddling',tile,10,15,[(10,6)])
    rejects('split_supplement','supplement extent',check_supplement,12,((12,14),(17,19)),4)
    rejects('tampered_band','digest mismatch',pinned,b'bad',sha256(b'good').hexdigest())
    return {'rejections':outcomes,'all_rejected':True}


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo',type=Path,default=Path.cwd())
    parser.add_argument('--negative',action='store_true')
    args = parser.parse_args()
    print(json.dumps(negative() if args.negative else verify(args.repo),indent=2,sort_keys=True))
