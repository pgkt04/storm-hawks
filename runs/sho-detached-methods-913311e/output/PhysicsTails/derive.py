"""Read signed, already-listed packet records. No decoder, guest evaluator or generator."""
import argparse
import csv
from bisect import bisect_right
from collections import Counter, defaultdict
from hashlib import sha256
import io
import json
from pathlib import Path
import struct
import sys

W39 = Path('runs/sho-source-labels-913311e')
W42 = Path('runs/sho-gap-methods-913311e')
W43 = Path('runs/sho-detached-methods-913311e')
PE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
PACKETS = '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed'
TRIAL = '91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a'
LABELS = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
ROSTER = 'd6d7953a5f91c9f5e80cc80616a5b0dfa9ac5d1840dadf8848bbe21d4d531a0a'
SITES = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
CATALOG = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
PUBLICATION = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
OWNERS = 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
SEEDS = '77b4dcdec2d24f6ce6af7f0ea3e14d5faf2c14579158f0778c26548f0bd2460f'
METHODS = {'teleport', 'seek', 'chase', 'stop', 'teleportSpace'}
SCOPE = (0x4314e8, 0x431810)


def need(ok, why):
    if not ok:
        raise ValueError(why)


def pinned(path, digest):
    data = path.read_bytes()
    need(sha256(data).hexdigest() == digest, 'digest: ' + str(path))
    return data


def table(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


def tsv(header, rows):
    return '\t'.join(header.split()) + '\n' + ''.join('\t'.join(map(str, r))+'\n' for r in rows)


def spans(text):
    out = []
    for word in text.split(';'):
        a, b = (int(x, 16) for x in word.split('-'))
        need(a <= b and (not out or out[-1][1] <= a), 'unordered range')
        out.append((a, b+1))
    return out


class Section:
    def __init__(self, data, name):
        self.data = data
        pe, = struct.unpack_from('<I', data, 60)
        need(data[:2] == b'MZ' and data[pe:pe+4] == b'PE\0\0', 'physical header')
        machine, n = struct.unpack_from('<HH', data, pe+4)
        opt_size, = struct.unpack_from('<H', data, pe+20)
        magic, = struct.unpack_from('<H', data, pe+24)
        base, = struct.unpack_from('<I', data, pe+52)
        need((machine, magic) == (0x14c, 0x10b), 'i386 PE32')
        matches = []
        for i in range(n):
            h = pe+24+opt_size+40*i
            if data[h:h+8].rstrip(b'\0') == name:
                virtual, rva, raw_size, raw_at = struct.unpack_from('<IIII', data, h+8)
                need(raw_at+raw_size <= len(data), 'raw section extent')
                matches.append((base+rva, min(raw_size, virtual), raw_at))
        need(len(matches)==1, 'unique physical section')
        self.base, self.size, self.raw_at = matches[0]

    def covers(self, va, size):
        return self.base <= va and va+size <= self.base+self.size

    def at(self, va, size):
        need(self.covers(va, size), 'section bounds '+hex(va))
        start = self.raw_at + va - self.base
        return self.data[start:start+size]


def call_target(pc, size, mn, ops, selector, raw, physical):
    # Compare original bytes to the encoding implied by the *existing* typed literal.
    # Never discover or reconstruct an instruction boundary or read destination bytes.
    if mn != 'CALL' or not raw.startswith(b'\xe8'):
        return None
    need(size==len(raw)==5 and raw==physical and selector=='08', 'E8 width/selector/original')
    calls = [op for op in ops if op[0] in ('CALL','CALLIND')]
    need(len(calls)==1 and calls[0] is ops[-1], 'terminal single literal CALL')
    name, out, inp = calls[0]
    need(name=='CALL' and out is None and len(inp)==1 and len(inp[0])==3, 'direct literal operand')
    space, target, width = inp[0]
    need(space=='ram' and type(target) is int and 0<=target<2**32 and width==4, 'CALL RAM width')
    need(raw==b'\xe8'+struct.pack('<I', (target-(pc+5)) & 0xffffffff), 'original E8 vs recorded RAM target')
    return target


def immediate(size, ops, raw):
    if raw[:1] not in (b'\x68',b'\x6a'):
        return None
    n = 4 if raw[0]==0x68 else 1
    op, dst, inp = ops[0]
    need(n+1==size==len(raw) and op=='COPY' and dst[0]=='unique' and dst[2]==4 and len(inp)==1,
         'immediate PUSH shape')
    space, value, width = inp[0]
    need(space=='const' and type(value) is int and 0<=value<2**32 and width==4, 'PUSH literal type')
    if n==1:
        need(value<=127 or value>=0xffffff80, 'PUSH signed byte literal')
    need(raw[1:]==value.to_bytes(4,'little')[:n], 'PUSH physical literal')
    return value


def seed_table(groups, scope):
    a, b = scope
    keys = sorted(t for t in groups if a<=t<b)
    def rows():
        for t, lim in zip(keys, keys[1:]+[b]):
            cells = sorted(groups[t])
            need(cells and len(cells)==len(set(cells)), 'duplicate origin PC')
            yield hex(t), hex(lim), hex(a), hex(b), ','.join(map(hex,cells))
    return tsv('entry limit gap end cells', rows())


def controls():
    # Every address, range, instruction and marker below is invented. No guest execution.
    pc, dest = 0x180, 0x120
    raw = b'\xe8\x9b\xff\xff\xff'
    node = ['CALL', None, [['ram',dest,4]]]
    def record(p=pc, size=5, mn='CALL', op=node, s='08', r=raw, orig=raw):
        return call_target(p,size,mn,[op],s,r,orig)
    def rejects(fn):
        try: fn()
        except ValueError: return
        raise ValueError('negative control accepted')
    need(record()==dest,'backward synthetic')
    need(record(0x100,r=b'\xe8\x1b\x00\x00\x00',orig=b'\xe8\x1b\x00\x00\x00')==dest,'forward synthetic')
    need(record(mn='PUSH') is None and record(r=b'\xff\xd0') is None,'non-E8 exclusion')
    rejects(lambda: record(p=pc+1)); rejects(lambda: record(size=4)); rejects(lambda: record(orig=raw[:-1]))
    rejects(lambda: record(op=['COPY',None,[['ram',dest,4]]]))
    rejects(lambda: record(op=['CALL',None,[['const',dest,4]]]))
    rejects(lambda: record(op=['CALL',None,[['ram',dest,8]]]))
    rejects(lambda: record(op=['CALLIND',None,[['register',0,4]]]))
    rejects(lambda: record(s='04'))
    good=[['COPY',['unique',0,4],[['const',0xfffffffe,4]]]]
    need(immediate(2,good,b'\x6a\xfe')==0xfffffffe,'literal signed byte')
    rejects(lambda: immediate(2,good,b'\x6a\xff'))
    need(immediate(1,good,b'\x51') is None,'register push not immediate')
    txt=seed_table({0x120:[0x160,0x155],0x130:[0x161],0x140:[0x162],0x111:[0x163]},(0x120,0x140))
    need(txt=='entry\tlimit\tgap\tend\tcells\n0x120\t0x130\t0x120\t0x140\t0x155,0x160\n0x130\t0x140\t0x120\t0x140\t0x161\n','half-open scope, sort, clip')
    rejects(lambda: seed_table({0x123:[0x164,0x164]},(0x120,0x140)))
    return {'synthetic_controls':'pass','guest_execution':False}


def main(a):
    root = a.root.resolve()
    base = (root/a.baseline).resolve()
    roster_path = (root/a.roster).resolve()
    need(base==(root/W42/'generated').resolve() and roster_path==(root/W43/'inspection.tsv').resolve(), 'canonical evidence paths')
    need((a.baseline_sha,a.baseline_catalog_sha,a.roster_sha)==(SITES,CATALOG,ROSTER), 'wrong named baseline or roster pin')
    cat=json.loads(pinned(base/'generated.json',CATALOG))
    need(cat['inputs']['client']==IMAGE and cat['inputs']['functions']==OWNERS and cat['files']['sites.tsv']==SITES,'catalog identity')
    if a.component_only:
        need(a.post is None,'detached verification requires published index')
    else:
        need(a.baseline_index_sha==PUBLICATION,'wrong named W42 publication pin')
        index=json.loads(pinned(base.parent/'INDEX.json',PUBLICATION))
        need(index['input_sha256']==IMAGE and index['live_clearance'] is False,'publication identity')
        need(index['integrity']['generated/generated.json']==CATALOG and index['integrity']['generated/sites.tsv']==SITES,'index/catalog chain')
    data=pinned(root/PE,IMAGE); text=Section(data,b'.text'); rdata=Section(data,b'.rdata')
    roster={int(d['entry'],16):spans(d['ranges']) for d in table(pinned(roster_path,ROSTER))}
    trial=json.loads(pinned(base.parent/'trial/index.json',TRIAL)); source=pinned(base.parent/'trial/packets.jsonl',PACKETS)
    need(trial['authorized'] is False and trial['rollback_verified'] is True and (trial['image'],trial['packets'],trial['seeds'])==(IMAGE,PACKETS,SEEDS),'trial identity')
    seeds={int(d['entry'],16) for d in table(pinned(base.parent/'seeds.tsv',SEEDS))}
    for e, spans_ in roster.items():
        body=trial['bodies'][hex(e)]
        need(body['complete'] is True and body['contained'] is True and [list(s) for s in spans_]==body['ranges'] and e in seeds,'signed source ranges')
    labels=defaultdict(list); methods={}
    for i,d in enumerate(table(pinned(root/W39/'labels.tsv',LABELS)),2):
        e=int(d['target'],16)
        if e not in roster: continue
        labels[e].append((d['scope'],d['name'],d['role'],i))
        if d['role']=='method' and d['scope']=='Physics' and d['name'] in METHODS:
            need(d['name'] not in methods,'nonunique method'); methods[d['name']]=e
    need(set(methods)==METHODS and set(labels)==set(roster) and all(len(v)==1 for v in labels.values()),'source role/alias expectation')
    primary=set(methods.values()); need(len(primary)==5 and len(roster)==95,'scope size')
    gaps=[]; gap_hash={}
    for d in table(pinned(base/'gaps.tsv',cat['files']['gaps.tsv'])):
        lo,hi=(int(d[k],16) for k in ('start','end_exclusive'))
        need(lo<hi and (not gaps or gaps[-1][1]<=lo) and hi-lo==int(d['bytes']), 'gap geometry')
        gaps.append((lo,hi)); gap_hash[lo,hi]=d['sha256']
    starts=[g[0] for g in gaps]
    def gap_at(t):
        i=bisect_right(starts,t)-1
        return gaps[i] if i>=0 and t<gaps[i][1] else None
    rows=[]; pushes=[]; indirect=Counter(); source_rows=Counter(); packet_pcs=set()
    for nth,line in enumerate(source.splitlines(),1):
        e,(p,n,m,ops),sel,raw_hex=json.loads(line)
        packet_pcs.add(p)
        if e not in roster: continue
        source_rows[e]+=1
        need(any(lo<=p and p+n<=hi for lo,hi in roster[e]),'packet outside selected span')
        if not (m=='CALL' or (e in primary and m=='PUSH')): continue
        raw=bytes.fromhex(raw_hex); original=text.at(p,n)
        need(n==len(raw) and raw==original,'packet vs physical origin')
        if m=='CALL':
            t=call_target(p,n,m,ops,sel,raw,original)
            if t is None:
                indirect[e]+=1; continue
            rows.append((e,p,t,n,raw_hex,sel,nth,sha256(line).hexdigest()))
        else:
            role_scope,name,role,lno=labels[e][0]
            v=immediate(n,ops,raw); needle=name.encode('ascii')+b'\0'
            tag=name if v is not None and rdata.covers(v,len(needle)) and rdata.at(v,len(needle))==needle else ''
            pushes.append((e,p,n,raw_hex,nth,role_scope,name,role,'' if v is None else hex(v),tag))
    need(set(source_rows)==set(roster) and sum(source_rows.values())==3318 and len(packet_pcs)==trial['rows'],'complete packet-row identity')
    targets={r[2] for r in rows}; wanted={hex(t).encode('ascii') for t in targets}
    active={}; digest=sha256()
    with (base/'sites.tsv').open('rb') as f:
        for line in f:
            digest.update(line)
            if line.partition(b'\t')[0] in wanted:
                v,n,k,owner,m,kind,_,_=line.rstrip(b'\r\n').decode('ascii').split('\t'); v=int(v,16)
                need(v not in active,'duplicate destination site'); active[v]=(owner,kind)
    need(digest.hexdigest()==SITES,'active sites digest')
    gap_targets=targets-set(active)
    need(gap_targets=={t for t in targets if gap_at(t)},'all contacts partition into W42 sites and gaps')
    owner_ranges=[]; owner_entries=set()
    for d in table(pinned(base.parent/'export/functions.tsv',OWNERS)):
        owner_entries.add(int(d['entry_va'],16)); owner_ranges.extend(spans(d['inclusive_ranges']))
    need(not (gap_targets & owner_entries),'gapped exported entry')
    gkeys=sorted(gap_targets)
    for lo,hi in owner_ranges:
        j=bisect_right(gkeys,hi-1)-1
        need(j<0 or gkeys[j]<lo,'gapped inside exported owner interval')
    for g in {gap_at(t) for t in gap_targets}:
        lo,hi=g; need(sha256(text.at(lo,hi-lo)).hexdigest()==gap_hash[g],'physical gap identity')
    trial_spans=[(lo,hi) for d in trial['bodies'].values() for lo,hi in d['ranges']]
    need(not any(any(lo<=t<hi for lo,hi in trial_spans) for t in gap_targets) and not gap_targets & (packet_pcs | seeds),'gap target unexpectedly already covered by W42 trial')
    groups=defaultdict(list); sec=defaultdict(list); calls=[]; selected=[]
    for e,p,t,n,raw,sel,nth,lhash in rows:
        g=gap_at(t); scope,name,role,lno=labels[e][0]
        row=('five' if e in primary else 'other90',hex(e),scope,name,role,lno,hex(p),n,raw,sel,nth,lhash,hex(t),
             'W42-gap' if g else 'W42-site',hex(g[0]) if g else '',hex(g[1]) if g else '',active.get(t,('',''))[0])
        calls.append(row)
        if g:
            if e in primary:
                need(g==SCOPE,'extra primary gap'); groups[t].append(p)
            else:
                sec[t].append((e,p)); selected.append(row)
    need(set(groups)=={0x4314f0,0x431530,0x4316d0} and not set(groups)&set(sec),'primary target discontinuity')
    header='source_group origin_entry source_scope source_name source_role label_line origin_pc width raw_hex selector packet_line packet_line_sha256 destination destination_state gap end active_site_owner'
    ranked=[]
    for rank,(t,contacts) in enumerate(sorted(sec.items(),key=lambda q:(-len({e for e,p in q[1]}),-len(q[1]),q[0])),1):
        origin=sorted({e for e,p in contacts}); gap,end=gap_at(t)
        ranked.append((rank,hex(t),hex(gap),hex(end),len(origin),len(contacts),','.join(map(hex,origin)),','.join(hex(p) for e,p in sorted(contacts)),
                       'no-W42-site;no-W42-owner-range;no-W42-trial-packet-or-range;no-W42-seed;outside-W43-roster;no-destination-body-or-authority'))
    out={
        'seeds':seed_table(groups,SCOPE),
        'calls':tsv(header,calls),
        'physics':tsv(header,[r for r in calls if r[0]=='five']),
        'secondary':tsv(header,selected),
        'ranked':tsv('rank destination gap end distinct_source_entries e8_sites origin_entries origin_pcs blockers',ranked),
        'pushes':tsv('origin_entry push_pc width raw_hex packet_line source_scope source_name source_role recorded_imm exact_name_literal',
                     [(hex(e),hex(p),n,raw,no,sc,na,ro,v,tag) for e,p,n,raw,no,sc,na,ro,v,tag in pushes]),
    }
    summary={'pins':{'image':IMAGE,'sites':SITES,'catalog':CATALOG,'publication_index':a.baseline_index_sha,'functions':OWNERS,
                     'trial_index':TRIAL,'packets':PACKETS,'roster':ROSTER,'W39_labels':LABELS,'W42_seeds':SEEDS,'W42_gaps':cat['files']['gaps.tsv']},
             'signed_rows_95':sum(source_rows.values()),'signed_rows_five':sum(source_rows[e] for e in primary),'direct_E8_95':len(rows),
             'direct_E8_five':sum(r[0] in primary for r in rows),'direct_E8_other90':sum(r[0] not in primary for r in rows),
             'non_E8_CALLs_other90':sum(indirect[e] for e in roster.keys()-primary),'non_E8_CALLs_five':sum(indirect[e] for e in primary),
             'distinct_destinations':len(targets),'W42_site_destinations':len(active),'W42_gap_destinations':len(gap_targets),
             'secondary_E8_anchors':len(selected),'secondary_distinct':len(sec),'secondary_distinct_sources':len({e for v in sec.values() for e,p in v}),
             'primary_E8_anchors':sum(map(len,groups.values())),'primary_distinct':len(groups),'five_pushes':len(pushes),
             'five_immediate_pushes':sum(bool(x[-2]) for x in pushes),'five_exact_source_name_literal_pushes':sum(bool(x[-1]) for x in pushes),
             'sources_by_role':dict(sorted(Counter(lab[0][2] for lab in labels.values()).items())),
             'report_sha256':{k:sha256(v.encode('ascii')).hexdigest() for k,v in out.items()},'authorized':False,'destination_disassembly':False}
    summary['publication_index_checked']=not a.component_only
    if a.post is not None:
        post=(root/a.post).resolve(); need(post==(root/W43/'sources').resolve(),'canonical post path')
        manifest=json.loads((post/'manifest.json').read_bytes())
        need(manifest['scope']=='detached-source-only' and manifest['runtime_authority'] is False and manifest['linked'] is False,'post authority')
        need((manifest['predecessor_index'],manifest['roster'],manifest['trial'],manifest['owners'])==(a.baseline_index_sha,ROSTER,PACKETS,OWNERS),'post provenance')
        files=manifest['files']; need(set(files)=={'sites.tsv','locations.tsv','review.cpp'},'post artifacts')
        emitted={int(d['va'],16):d for d in table(pinned(post/'sites.tsv',files['sites.tsv']))}
        loc={int(d['pc'],16):d for d in table(pinned(post/'locations.tsv',files['locations.tsv']))}
        src=pinned(post/'review.cpp',files['review.cpp']).splitlines(); reasons=Counter()
        for e,p,t,n,raw,sel,nth,lhash in rows:
            d=emitted[p]; l=loc[p]; case=src[int(l['line'])-1].strip()
            need(d['owner']=='' and d['mnemonic']=='CALL' and d['kind']=='stop' and int(d['size'])==n and d['reason'] and int(l['entry'],16)==e,'detached CALL stop/location')
            need(case==('case '+hex(p)+':').encode('ascii'),'wrong detached case line '+hex(p)); reasons[d['reason']]+=1
        need(not gap_targets & set(loc),'nested destinations received source locations')
        summary['post']={'direct_E8_stops':sum(reasons.values()),'reasons':dict(sorted(reasons.items())),
                         'nested_target_locations':0,'inspection_only':True}
    out['summary']=json.dumps(summary,indent=2,sort_keys=True)+'\n'
    if a.save_dir is not None:
        names={'summary': 'post.json' if a.post else ('component-only.json' if a.component_only else 'summary.json')}
        for key,val in out.items():
            path=a.save_dir/names.get(key,key+'.tsv'); blob=val.encode('ascii')
            if path.exists(): need(path.read_bytes()==blob,'existing receipt differs: '+str(path))
            else:
                with path.open('xb') as f: f.write(blob)
    sys.stdout.buffer.write(out[a.report].encode('ascii'))


if __name__=='__main__':
    if sys.argv[1:]==['--self-test']:
        print(json.dumps(controls(),sort_keys=True))
    else:
        p=argparse.ArgumentParser(allow_abbrev=False)
        for k in ('root','baseline','roster'): p.add_argument('--'+k,type=Path,required=True)
        for k in ('baseline-sha','baseline-catalog-sha','roster-sha'): p.add_argument('--'+k,required=True)
        seal=p.add_mutually_exclusive_group(required=True)
        seal.add_argument('--baseline-index-sha')
        seal.add_argument('--component-only',action='store_true',help='Check pinned components only; no claim of publication.')
        p.add_argument('--post',type=Path)
        p.add_argument('--save-dir',type=Path,help='Save all read-only evidence receipts here; existing files must equal rederived bytes.')
        p.add_argument('--report',choices=('summary','seeds','calls','secondary','physics','pushes','ranked'),default='summary')
        try: main(p.parse_args())
        except (ValueError,KeyError,OSError,struct.error) as exc: sys.exit('reject: '+str(exc))
