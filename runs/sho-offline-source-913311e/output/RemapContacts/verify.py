"""Read-only W50 evidence and CLI JSON oracle. No query module or client imports."""
import argparse
from collections import Counter, defaultdict
import csv
import gzip
import hashlib
import io
import json
from pathlib import Path
import struct

H49 = '8ecde7830d5c7b319ad4a191b42809d14646f779f936ea81207f24bc3b601da2'
H50 = '382afc76b53d38a94123154d26bb0b9f456c97423236d80ae2dd58f3963ceca5'
I45 = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
LIST_MAP = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
FIELDS = 'pc owner cmp ja default load source_reg index_reg limit table remap targets selectors roots'.split()
SITES = ('cmp', 'ja', 'load', 'pc')
NAMES = ['CMP', 'JA', 'MOVZX', 'JMP']
USE_FIELDS = 'script qualified_scope line record_file_offset spelling member_offset call_offset candidate_phases'.split()


def require(ok, detail):
    if not ok:
        raise ValueError(detail)


def digest(raw):
    return hashlib.sha256(raw).hexdigest()


def read(base, name, pin):
    file = base / name
    require(file.resolve(strict=True) == file and file.is_relative_to(base), 'non-local input: '+name)
    data = file.read_bytes()
    require(digest(data) == pin, 'pin mismatch: '+name)
    return data


def tsv(raw):
    return csv.DictReader(io.StringIO(raw.decode('utf-8')), delimiter='\t')


def key(va):
    return int(va, 16)


def sites_in_paths(paths, fetch):
    wanted = defaultdict(set)
    for group in paths.values():
        for stop in group['first_stops']:
            for va in stop['path']:
                wanted[key(va) >> 16].add(va.encode('ascii'))
    records = {}
    for band, labels in wanted.items():
        raw = io.BytesIO(fetch(f'bands/{band:04x}0000.tsv'))
        header = raw.readline().decode().strip().split('\t')
        for line in raw:
            if line[:line.index(b'\t')] in labels:
                row = dict(zip(header, line.rstrip(b'\n').decode('ascii').split('\t'), strict=True))
                require(row['va'] not in records, 'duplicate label')
                records[row['va']] = row
    require(len(records) == sum(map(len, wanted.values())), 'path without active label')
    return records


def relation(paths, sites):
    # A path is a signed list of labels, not a trace or an instruction stream to run.
    counts = Counter()
    suffixes = Counter()
    pairs = defaultdict(dict)
    tails = {}
    for root, group in paths.items():
        seen = set()
        for rank, z in enumerate(group['first_stops'], 1):
            pc, path = z['va'], z['path']
            require(pc not in seen and z['rank'] == rank and path[0] == root and path[-1] == pc
                    and z['steps'] == len(path)-1, 'bad cut coordinates')
            seen.add(pc)
            counts['cuts'] += 1
            require(all(z[k] == sites[pc][k] for k in ('size','ops','owner','mnemonic','kind','target')),
                    'cut is not signed active case')
            if z['mnemonic'] != 'JMP':
                continue
            counts['jump_cuts'] += 1
            tail = tuple(path[-4:])
            suffixes[tail] += 1
            cases = [sites[a] for a in tail]
            if [r['mnemonic'] for r in cases] != NAMES:
                continue
            require(z['cause'] == 'emitted-stop' and z['reason'] == sites[pc]['reason'] == 'indirect-or-local-branch'
                    and not z['target'] and z['destination'] is None and z['checkpoint'] is None,
                    'remap must remain an explicit stop')
            require([r['kind'] for r in cases] == ['native','branch','native','stop']
                    and z['owner'] and all(r['owner'] == z['owner'] for r in cases)
                    and all(key(a['va'])+int(a['size']) == key(b['va']) for a,b in zip(cases,cases[1:])),
                    'not one adjacent owner sequence')
            require(tails.setdefault(pc, tail) == tail, 'inconsistent suffix')
            pairs[pc][root] = dict(rank=rank, steps=z['steps'], truncated=group['truncated'])
    require(all(tail == tails[tail[-1]] and count == len(pairs[tail[-1]])
                for tail,count in suffixes.items() if tail[-1] in pairs),
            'alternate suffix for a remap cut')
    counts['jump_suffixes'] = len(suffixes)
    counts['roots'] = len(paths)
    counts['path_labels'] = len(sites)
    counts['pairs'] = sum(map(len,pairs.values()))
    counts['related_roots'] = len(set().union(*pairs.values()))
    return pairs, tails, counts


def literals(directory, pin, sites, tails):
    # Compare literal field positions only. No evaluation of listing operations.
    name = 'sho.text.jsonl.gz'
    raw = read(directory, name, pin)
    index = read(directory, name+'.tsv', LIST_MAP)
    wanted = {key(a) for tail in tails.values() for a in tail}
    bands = {a >> 16 for a in wanted}
    result = {}
    for row in tsv(index):
        if key(row['band_va']) >> 16 not in bands:
            continue
        off = int(row['file_offset'])
        for line in gzip.decompress(raw[off:off+int(row['compressed_bytes'])]).splitlines():
            if int(line[1:line.index(b',')]) not in wanted:
                continue
            va, size, name_, fields = json.loads(line)
            label = hex(va)
            r = sites[label]
            require(label not in result and (str(size), name_, str(len(fields))) == (r['size'],r['mnemonic'],r['ops']),
                    'listing/label mismatch')
            result[label] = fields
    require(len(result) == len(wanted), 'missing original literal')
    return result


def word_fields(tail, sites, listing):
    cmp_, ja, load, pc = tail
    c, j, m, p = [listing[a] for a in tail]
    src, remap = m[0][2]
    idx = m[2][1]
    bound = c[-9][2][1]
    table = p[1][2][0]
    require(src[0] == idx[0] == 'register' and src[2] == idx[2] == 4 and src == c[0][2][0]
            and all(v == ['const',v[1],4] and v[1] > 0 for v in (bound,table,remap))
            and c[-9][0] == 'INT_LESS' and j[-1][0] == 'CBRANCH'
            and j[-1][2][0] == ['ram',key(sites[ja]['target']),4]
            and [a[0] for a in m] == ['INT_ADD','LOAD','INT_ZEXT'] and m[1][1][2] == 1
            and [a[0] for a in p] == ['INT_MULT','INT_ADD','LOAD','BRANCHIND']
            and p[0][2] == [idx,['const',4,4]] and p[2][1][2] == 4, 'incorrect literal layout')
    return dict(pc=pc, owner=sites[pc]['owner'], cmp=cmp_, ja=ja, default=sites[ja]['target'], load=load,
                source_reg=hex(src[1]), index_reg=hex(idx[1]), limit=hex(bound[1]), table=hex(table[1]), remap=hex(remap[1]))


def attach_words(rows, gaps, blob):
    offset = 0
    for g in tsv(gaps):
        start, end = key(g['start']), key(g['end_exclusive'])
        length = int(g['bytes'])
        require(end-start == length and length > 0, 'invalid gap size')
        for row in rows:
            t = key(row['table'])
            if not start <= t < end:
                continue
            m = key(row['remap'])
            last = m + key(row['limit']) + 1
            require('targets' not in row and t < m and not (m-t)%4 and last <= end, 'not a single literal extent')
            data = blob[offset:offset+length]
            require(digest(data) == g['sha256'], 'wrong gap bytes')
            row['targets'] = ','.join(hex(v) for v, in struct.iter_unpack('<I',data[t-start:m-start]))
            row['selectors'] = data[m-start:last-start].hex()
        offset += length
    require(offset == len(blob) and all('targets' in row for row in rows), 'incomplete literal evidence')


def encode(rows):
    lines = ['\t'.join(FIELDS)] + ['\t'.join(r[k] for k in FIELDS) for r in rows]
    return ('\n'.join(lines)+'\n').encode('ascii')


def script_links(labels, refs, uses, root_pcs):
    exports = defaultdict(list)
    for label in labels:
        if label['source'] == 'exports':
            exports[label['line']].append(label)
    records = []
    unique = set()
    for n,(ref,u) in enumerate(zip(refs,uses,strict=True),2):
        ident = (u['script'],u['record_file_offset'],u['member_offset'])
        require(ref['source_line'] == str(n) and ident not in unique, 'incorrect source ordinal or duplicate coordinates')
        unique.add(ident)
        ex = ref['export_line']
        matches = exports.get(ex,[])
        expect = [(u['extended_kind'],u['extended_target_va'])] if ex else []
        if u['tp_new']:
            expect.append(('tp_new',u['tp_new']))
        require((bool(ex) == bool(u['extended_target_va'])) and (ex or u['extended_kind'] == 'unknown')
                and sorted((l['role'],l['target']) for l in matches) == sorted(expect)
                and all((l['scope'],l['name'],l['witness']) == (u['module'],u['member'],u['registration_va']) for l in matches),
                'inexact export join')
        targets = [l['target'] for l in matches]
        pcs = sorted({pc for t in targets for pc in root_pcs.get(t,())}, key=key)
        records.append(dict(source_line=n,export_line=ex,targets=targets,pcs=pcs,**u))
    return records


def project(rows, frontiers, cases):
    active = {c['va'] for c in cases if c['domain'] == 'active'}
    return [r for r in rows if any(r[k] in active for k in SITES) or frontiers.intersection(r['roots'].split(','))]


def cli_controls(rows, labels, scripts, roots):
    controls = []
    for r in rows:
        for k in SITES:
            controls.append((['--va',r[k]], [r[k]], []))
        for k in ('default','owner'):
            controls.append((['--va',r[k]], [r[k]], []))
        controls.append((['--body',r['owner']], [r['owner']], []))
        controls.append((['--va',r['owner'],'--expand'], [r['owner']], []))
    for opt,values in (('--name',('BigWorld.createEntity','BigWorld.player','BigWorld.disconnect','generator.tp_iternext',
                                 'BigWorld.FullScreenApsectRatio','Math.Vector3')), ('--scope',('EnterOfflineWorld','fini','start'))):
        for val in values:
            if opt == '--scope':
                selected = [u for u in scripts if u['qualified_scope']==val]
                exports = {u['export_line'] for u in selected}
                roles = [l for l in labels if l['source']=='exports' and l['line'] in exports]
            else:
                roles = [l for l in labels if l['scope']+'.'+l['name']==val]
                exports = {l['line'] for l in roles if l['source']=='exports'}
                selected = [u for u in scripts if u['export_line'] in exports or
                            (not u['export_line'] and u['module']+'.'+u['member']==val)]
            require(roles or selected,'missing representative')
            for flag in ([],['--frontier']):
                controls.append(([opt,val,'--uses',*flag], sorted({l['target'] for l in roles},key=key), selected))
    probes = []
    for argv,addresses,uses in controls:
        frontier = set(addresses).intersection(roots) if '--frontier' in argv else set()
        active = ([r[k] for r in rows if r['owner'] in addresses for k in SITES]
                  if '--body' in argv or '--expand' in argv else addresses)
        found = project(rows, frontier, [dict(domain='active',va=a) for a in active])
        expected = dict(scope='static source only',linked_index=I45,runtime_authority=False,observed_gameplay=False,
                        references=len(uses),unresolved=[])
        if '--uses' in argv:
            expected['uses'] = []
            for u in uses:
                item = {k:u[k] for k in ('source_line','export_line',*USE_FIELDS)}
                expected['uses' if u['export_line'] else 'unresolved'].append(item)
        if found:
            expected['remaps'] = found
        probes.append(dict(argv=argv, expected=expected, frontier_keys=sorted(frontier,key=key)))
    return probes


def check_answer(probe, actual):
    expected = probe['expected']
    for k,v in expected.items():
        require(k in actual and json.dumps(v,sort_keys=True) == json.dumps(actual[k],sort_keys=True), 'wrong CLI '+k)
    require(('remaps' in actual) == ('remaps' in expected), 'unexpected remaps field')
    require(sorted(actual.get('frontiers',{}),key=key) == probe['frontier_keys'], 'different selected roots')


def verify(args):
    root = args.root.resolve(strict=True)
    base = (root/args.baseline).resolve(strict=True)
    snap = (root/args.snapshot).resolve(strict=True)
    require((args.baseline_sha,args.snapshot_sha) == (H49,I45), 'wrong baseline/snapshot authority')
    require(bool(args.post) == bool(args.post_sha), 'post and post-sha must be paired')
    index = json.loads(read(snap,'INDEX.json',I45))
    generated = json.loads(read(snap,'generated/generated.json',index['integrity']['generated/generated.json']))
    catalog = json.loads(read(base,'review/catalog.json',H49))
    manifest = json.loads(read(base,'source-manifest.json',catalog['source_manifest']))
    require(catalog['linked_index']==manifest['snapshot_index_sha256']==I45 and manifest['live_clearance'] is False,
            'bad source lineage')
    post = None
    if args.post:
        require(args.post_sha == H50, 'wrong final catalog authority')
        post = (root/args.post).resolve(strict=True)
        after = json.loads(read(post,'review/catalog.json',args.post_sha))
        require(after['files'].keys()==catalog['files'].keys()|{'remaps.tsv'} and
                after['files']['query.py']!=catalog['files']['query.py'], 'unexpected overlay')
        unchanged = dict(after['files'])
        del unchanged['remaps.tsv']
        unchanged['query.py'] = catalog['files']['query.py']
        require(dict(after,files=unchanged)==catalog,'unapproved catalog delta')
        read(post,'source-manifest.json',catalog['source_manifest'])
        read(post,'review/query.py',after['files']['query.py'])
    def fetch(name):
        pin = catalog['files'][name]
        if post:
            read(post,'review/'+name,pin)
        return read(base,'review/'+name,pin)
    report = json.loads(fetch('frontiers.json'))
    paths = report['roots']
    require(report['linked_index']==I45 and report['runtime_authority'] is False and report['observed_gameplay'] is False,
            'frontier authority changed')
    labels = list(tsv(fetch('labels.tsv')))
    targets = list(tsv(fetch('targets.tsv')))
    require({l['target'] for l in labels}=={t['target'] for t in targets} and
            paths.keys()=={t['target'] for t in targets if t['status']=='entry'},'incorrect named root set')
    sites = sites_in_paths(paths,fetch)
    pairs,tails,counts = relation(paths,sites)
    listing = literals(root/index['export']/'indexed',generated['inputs']['listing'],sites,tails)
    rows = []
    root_pcs = defaultdict(list)
    for pc in sorted(pairs,key=key):
        r = word_fields(tails[pc],sites,listing)
        r['roots'] = ','.join(sorted(pairs[pc],key=key))
        for entry in pairs[pc]:
            root_pcs[entry].append(pc)
        rows.append(r)
    def generated_data(name):
        return read(snap,'generated/'+name,generated['files'][name])
    attach_words(rows,generated_data('gaps.tsv'),generated_data('unlisted.bin'))
    raw = encode(rows)
    if post:
        require(read(post,'review/remaps.tsv',after['files']['remaps.tsv']) == raw,'incorrect literal or cut relation')
    linked = [l for l in labels if l['target'] in root_pcs]
    scripts = script_links(labels,tsv(fetch('refs.tsv')),tsv(fetch('uses.tsv')),root_pcs)
    probes = cli_controls(rows,labels,scripts,paths)
    counts.update(labels=len(linked),scripts=len(scripts),linked_scripts=sum(bool(u['pcs']) for u in scripts),
                  script_pairs=sum(len(u['pcs']) for u in scripts), probes=len(probes))
    by_pc = {pc:dict(roots=len(group),labels=sum(l['target'] in group for l in linked),
                     scripts=sum(pc in u['pcs'] for u in scripts)) for pc,group in pairs.items()}
    summary = dict(counts=dict(counts), by_pc=by_pc, remaps_sha256=digest(raw),remaps_bytes=len(raw),
                   runtime_authority=False,observed_gameplay=False,baseline=H49,snapshot=I45,post=args.post_sha)
    if args.answers:
        packets = json.loads(args.answers.read_bytes())
        require([packet['argv'] for packet in packets]==[p['argv'] for p in probes], 'unexpected CLI probes')
        for probe,packet in zip(probes,packets,strict=True):
            check_answer(probe,packet['result'])
        summary['observed_cli_answers'] = len(packets)
    if args.evidence:
        data = dict(summary=summary,rows=rows,cut_ordinals=pairs,labels=linked,scripts=scripts,probes=probes)
        args.evidence.write_bytes((json.dumps(data,indent=2)+'\n').encode('ascii'))
    return summary


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__)
    for name in ('root','baseline','snapshot','post','evidence','answers'):
        ap.add_argument('--'+name,type=Path,required=name in ('root','baseline','snapshot'))
    for name in ('baseline','snapshot','post'):
        ap.add_argument('--'+name+'-sha',required=name!='post')
    print(json.dumps(verify(ap.parse_args()),sort_keys=True))
