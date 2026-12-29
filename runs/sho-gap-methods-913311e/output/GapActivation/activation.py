"""Static W42 control review. Only signed inert evidence enters this verifier."""
import argparse
from array import array
from collections import Counter, defaultdict
import csv
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys

sys.path.insert(0,str(Path(__file__).resolve().parent))
from scope import prior

BASE = 0x400000
ENTRY = 0x694faa
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
GAPS = '2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87'
TRIAL = '91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a'
PACKETS = '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed'
SEEDS = '77b4dcdec2d24f6ce6af7f0ea3e14d5faf2c14579158f0778c26548f0bd2460f'
MEMBERS = 'c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397'
LABELS = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
SWITCHES = 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
PREDECESSORS = {
    'sho-player-method-913311e': (
        '237e1e27739d36c1288f166431385734750bfc8f334f0e14bbfbedad79cf4915',
        '3ce58333612445f60d97e7669cd93460340bbccbfcbd595a68393218dc2aa068',
        '6280b351087533c3bf25f81feefdc81b4d2fd01d1a1fb07799f3fa65c729d4cb',
        '662ed88b2f23a4bd029f3ca6bdf38c6ff73d803d1e8c41dbb8cec33de142f25c', 34248, 61410),
    'sho-backward-methods-913311e': (
        'b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d',
        '096d298668de0944f70db195a4cac88372b27d1c7bae4914fd059645b38e3b66',
        '83192b725c8da3ad34465d1c73b8f8bd74b31e4dbbd6be28651b13cd9639a356',
        'fba59732862d3031a26971d836b84007f9c4244b866570c7be7ac5946fcd8954', 34247, 61403),
}
HEADER = b'entry\tranges\n'
DIRECT = {'CALL', 'CBRANCH', 'BRANCH'}
CONTROL = DIRECT | {'CALLIND','BRANCHIND','RETURN','CALLOTHER'}
EFFECTS = {'service','data','bind','invoke','switch','initializer'}
SEED_CLASSES = ('activation','native-review','constructor','creator-owner','exit','script','denied',
                'handler','installer-owner','registration-owner','refused-creator','refused-thread-creator',
                'switch','typed-frame','service','data','bind','invoke','method-creator-owner','method-creator-call',
                'member-method-creator-reference','descriptor-helper','method-creator-helper','member-method-creator-helper',
                'installer','denied-target','all-evidence','checkpoint','registration','allocation','old-method',
                'method-witness','recent-method','metadata-helper','denied-creator','handler-owner','PE','callback',
                'window-procedure','dispatch-stop','activation-without-call','not-service','script-label','script-source','switch-cut')


def require(ok, why):
    if not ok:
        raise ValueError(why)


def sha(buf):
    return hashlib.sha256(buf).hexdigest()


def pinned(path, expected):
    raw = path.read_bytes()
    require(sha(raw) == expected, 'input seal: '+str(path))
    return raw


def tab(raw):
    return csv.DictReader(io.StringIO(raw.decode('utf8')), delimiter='\t')


def number(s):
    return int(s, 16)


def hx(seq):
    return list(map(hex, sorted(seq)))


def seal(seq):
    values = array('I', sorted(seq))
    require(values.itemsize == 4, 'word size')
    if sys.byteorder != 'little':
        values.byteswap()
    return {'count':len(values),'sha256_le32':sha(values)}


def word(pe, va):
    return struct.unpack_from('<I', pe, va-BASE)[0]


def subset(raw, eligible):
    lines = raw.splitlines(keepends=True)
    require(lines and lines[0] == HEADER, 'roster header')
    keys = {eligible[e]: e for e in eligible}
    chosen = []
    for line in lines[1:]:
        require(line in keys and (not chosen or keys[line] > chosen[-1]), 'not canonical eligible ordered subset')
        chosen.append(keys[line])
    return chosen


def edge_table(raw):
    section = raw.split(b'std::array<CallEdge,')
    require(len(section) == 2, 'edge table identity')
    size, data = section[1].split(b'> edges{{\n')
    edges = {}
    last = 0
    for row in data.split(b'}};\n')[0].splitlines():
        require(row[:1] == b'{' and row[-2:] == b'},', 'malformed edge')
        p,t,n,*extra = row[1:-2].decode('ascii').split(',')
        pc = number(p)
        require(pc>last and len(extra) in (0,4), 'repeated or reordered edge')
        edges[pc] = (number(t),number(n),tuple(extra))
        last = pc
    require(len(edges)==int(size), 'edge count')
    return edges


def pe_roles(pe, edges, roles):
    opt = word(pe,BASE+60)+24
    require(struct.unpack_from('<I',pe,opt+28)[0]==BASE and BASE+struct.unpack_from('<I',pe,opt+16)[0]==ENTRY, 'image identity')
    sections = [struct.unpack_from('<8sIIII', pe,opt+224+40*j) for j in range(2)]
    (_,tv,text,ts,tf),(_,rv,read,rs,rf) = sections
    require(text==tf and read==rf and tf<rf, 'section projections')
    def directory(i):
        return struct.unpack_from('<II',pe,opt+96+8*i)
    tls,_ = directory(9)
    cfg,_ = directory(10)
    iat,sz = directory(12)
    require((iat,sz)==(0x4a4000,0xa48) and word(pe,word(pe,BASE+tls+12))==0, 'TLS/IAT')
    roles['iat'].update(range(BASE+iat, BASE+iat+sz))
    require(struct.unpack_from('<3I',pe,0x8a68d4-BASE)==(0,0x694ec8,0x6958aa),'C initializer cells')
    roles['activation'].update((ENTRY,0x694ec8,0x6958aa,0x4012b0,0x695734,0x694da1,0x694d78))
    roles['activation-without-call']=roles['activation']-{0x694d78}
    roles['PE'].add(ENTRY)
    roles['callback'].update((0x694ec8,0x6958aa))
    roles['window-procedure'].add(0x4012b0)
    roles['dispatch-stop'].add(0x694da1)
    roles['constructor'].update(word(pe,pc) for pc in range(0x8a4a48,0x8a68d0,4) if word(pe,pc))
    require(len(roles['constructor']) == 1301, 'C++ initializer roots')
    table, count = struct.unpack_from('<II',pe,cfg+64)
    safe = {rva+BASE for rva in struct.unpack_from('<%dI'%count,pe,table-BASE)}
    lo, hi = tf, tf+min(tv,ts)
    installers = {BASE+m.start():word(pe,BASE+m.start()+1) for m in re.compile(rb'\x68....\x64\xa1\0\0\0\0', re.S).finditer(pe,lo,hi)}
    require(len(safe)==len(installers)==6870 and set(installers.values())==safe, 'SEH/installer cross-check')
    roles['installer'].update(installers)
    roles['handler'].update(safe)
    scopes = {word(pe,BASE+m.start()+3) for m in re.compile(rb'\x6a\xfe\x68....\x68....\x64\xa1\0\0\0\0',re.S).finditer(pe,lo,hi)}
    for site,(target,resume,fields) in edges.items():
        if not fields:
            continue
        kind,amount,limit,pair = fields
        require(kind in ('FrameAction::open','FrameAction::close') and int(amount)>0 and edges[number(pair)][2][-1]==hex(site),'frame pair')
        roles['typed-frame'].update((site,target,resume,number(limit),number(pair)))
        if kind.endswith('open'):
            require(pe[site-BASE-5]==104,'scope pointer')
            scopes.add(word(pe,site-4))
    scope_labels = set()
    for scope in scopes:
        j = 0
        while True:
            parent,guard,body = struct.unpack_from('<III',pe,scope-BASE+16+12*j)
            if (parent != 0xfffffffe and parent>=j) or not BASE+lo<=body<BASE+hi or guard and not BASE+lo<=guard<BASE+hi:
                break
            scope_labels.add(body)
            if guard:
                scope_labels.add(guard)
            j += 1
        require(j, 'empty scope')
        roles['handler-metadata'].add(scope)
        roles['handler-metadata'].update(range(scope+16,scope+16+12*j,12))
    catches,unwind = set(),set()
    infos = 0
    for offset in range(rf,rf+min(rv,rs)-3,4):
        if not 0x19930520 <= word(pe,offset+BASE) <= 0x19930522:
            continue
        infos += 1
        count,unwind_map,tries,try_map = struct.unpack_from('<4I',pe,offset+4)
        roles['handler-metadata'].update((offset+BASE,unwind_map,try_map))
        unwind.update(word(pe,unwind_map+8*j+4) for j in range(count))
        for j in range(tries):
            nc,handlers = struct.unpack_from('<II',pe,try_map-BASE+20*j+12)
            roles['handler-metadata'].add(handlers)
            catches.update(word(pe,handlers+16*k+12) for k in range(nc))
    unwind.discard(0)
    roles['handler-metadata'].discard(0)
    roles['handler'].update(scope_labels,catches,unwind)
    require((len(scopes),len(scope_labels),infos,len(catches),len(unwind),len(roles['handler']))==(9,16,6869,1457,14773,23116), 'handler roles')
    return dict(safe=len(safe),installers=len(installers),scopes=hx(scopes),scope_targets=hx(scope_labels),func_info=infos,unwind=len(unwind),catches=len(catches))


def load_roles(root, base, idx, cat, pe, roles):
    def check(name):
        rel='checks/'+name+'.json'
        return json.loads(pinned(base.parent/rel,idx['integrity'][rel]))
    def literals(key, data):
        roles[key].update(number(v) for v in re.findall(rb'(?<!\w)0[xX]([0-9a-fA-F]+)',data))
    for name,sig in idx['source_snapshot'].items():
        if name.startswith(('tools/lift/whole/','tools/lift/integer/')) and name.endswith(('.py','.hpp','.cpp')):
            literals('runtime-anchor',pinned(base.parent/'source'/name,sig))
    compiler = cat['inputs']['compiler']
    for name,sig in compiler.items():
        if not name.startswith('runs/sho-') or not name.endswith(('/proposed.tsv','/approved.tsv','/verified-owners.json','/grants.tsv','/sites.tsv','/operands.tsv')):
            continue
        raw=pinned(root/name,sig)
        literals('previous-authority',raw)
        if name.endswith('/proposed.tsv') and ('methods-' in name or 'player-method-' in name):
            roles['old-method'].update(number(r['entry']) for r in tab(raw))
            if 'backward-methods-' in name or 'player-method-' in name:
                roles['recent-method'].update(number(r['entry']) for r in tab(raw))
    roles['method-witness']=roles['old-method']
    roles['old-method']=roles['entry']&roles['method-witness']
    rel='runs/sho-script-owners-913311e/checks/preflight.json'
    script=json.loads(pinned(root/rel,compiler[rel]))
    roles['script'].update(map(number,script['records']))
    for row in script['summary']['clear_destination_closures'].values():
        roles['script'].update(map(number,row['owners']))
    roles['native-review'].update(number(r['entry']) for r in check('startup')['native_review'])
    roles['not-service'].update(map(number,check('service-bindings')['not_services']))
    ctor=check('constructors')
    require(ctor['authorized'] is False and ctor['sites_sha256']==cat['files']['sites.tsv'] and ctor['first_blocked_slot']['site']=='0x694bff','constructor gate')
    raw=(root/'tools/offline/checkpoints.tsv').read_bytes().replace(b'\r\n',b'\n')
    require(sha(raw)==POLICY==cat['inputs']['policy'],'checkpoint policy')
    denied={}
    for row in tab(raw):
        if row['image']!='sho':
            continue
        addrs={number(a) for a in row['additional_evidence_vas'].split() if a!='-'}
        roles['all-evidence'].update(addrs)
        if row['primary_va']!='-':
            roles['checkpoint'].add(number(row['primary_va']))
        if row['if_presented'] in ('gated','unsupported'):
            denied[number(row['primary_va'])]='offline:'+row['id']
            roles['checkpoint-evidence'].update(addrs)
    roles['method-creator-helper'].add(0x65a6a0)
    roles['member-method-creator-helper'].add(0x6f94a0)
    roles['descriptor-helper'].add(0x6e9610)
    roles['metadata-helper'].update((0x6e9610,0x65a6a0,0x6f94a0,0x694c8c))
    roles['descriptor-gap'].update((0x6564c0,0x6564d1))
    raw=pinned(root/'runs/sho-wave1-913311e/output/EngineTypes/members.tsv',MEMBERS)
    for row in tab(raw):
        if row['method_creator_call_va']:
            pc=number(row['method_creator_call_va'])
            require(pe[pc-BASE:pc-BASE+5]==b'\xe8'+struct.pack('<i',0x6f94a0-pc-5),'member creator evidence')
            roles['member-method-creator-reference'].add(pc)
    require((len(denied),len(roles['script']),len(roles['member-method-creator-reference']))==(39,42,118),'prior identity counts')
    return denied


def trial_data(root, pe):
    path=root/'runs/sho-gap-methods-913311e'
    index=json.loads(pinned(path/'trial/index.json',TRIAL))
    require(index['authorized'] is False and index['rollback_verified'] is True and (index['image'],index['gaps'],index['seeds'],index['packets'])==(IMAGE,GAPS,SEEDS,PACKETS),'trial identity')
    seeds={number(r['entry']):r for r in tab(pinned(path/'seeds.tsv',SEEDS))}
    rows=defaultdict(dict); owners={}; zones={}; reasons=defaultdict(set)
    labels=defaultdict(list)
    for r in tab(pinned(root/'runs/sho-source-labels-913311e/labels.tsv',LABELS)):
        if r['target'].startswith('0x') and number(r['target']) in seeds:
            labels[number(r['target'])].append([r[k] for k in ('scope','name','role','witness')])
    for e,r in seeds.items():
        record=index['bodies'][hex(e)]
        if not record['complete'] or not record['contained']:
            reasons[e].add('incomplete-or-outside')
        for a,b in record['ranges']:
            for p in range(a,b):
                require(p not in zones,'trial overlaps')
                zones[p]=e
        for cell in r['cells'].split(','):
            require(word(pe,number(cell))==e,'cell identity')
    for line in pinned(path/'trial/packets.jsonl',PACKETS).splitlines():
        e,(p,n,f,ops),w,x=json.loads(line)
        require(e in seeds and p not in owners and all(zones.get(q)==e for q in range(p,p+n)), 'packet identity')
        require(pe[p-BASE:p-BASE+n].hex()==x and len(w)==2*line.count(b'["space",'), 'packet bytes and selectors')
        owners[p]=e; rows[e][p]=(n,f,ops,w,bytes.fromhex(x))
    require(len(owners)==index['rows']==3789 and rows.keys()==seeds.keys()==labels.keys() and len(seeds)==125,'seed coverage')
    for e,body in rows.items():
        require(e in body,'missing entry')
        if not reasons[e]:
            require(sum(n for n,*_ in body.values())==sum(b-a for a,b in index['bodies'][hex(e)]['ranges']),'missing body bytes')
    return index['bodies'],rows,owners,zones,reasons,labels


class Baseline:
    def __init__(self, args, pe, zones):
        root,base=args.root,args.baseline
        s,c,i,f,n,m=PREDECESSORS[base.parent.name]
        require((s,c,i)==(args.baseline_sha,args.baseline_catalog_sha,args.baseline_index_sha),'unknown predecessor seals')
        idx=json.loads(pinned(base.parent/'INDEX.json',i))
        cat=json.loads(pinned(base/'generated.json',c))
        pins=cat['files']
        require(idx['integrity']['generated/generated.json']==c and (cat['inputs']['functions'],cat['inputs']['client'],pins['sites.tsv'],pins['gaps.tsv'],pins['switches.tsv'])==(f,IMAGE,s,GAPS,SWITCHES),'baseline chain')
        require(not idx['live_clearance'] and not idx['observed_gameplay'],'prior authority')
        roles=defaultdict(set)
        for row in tab(pinned(base.parent/'export/functions.tsv',f)):
            e=number(row['entry_va'])
            roles['entry'].add(e)
            if row['thunk']=='1':
                roles['thunk'].add(e)
        edges=edge_table(pinned(base/'program.cpp',pins['program.cpp']))
        require(len(roles['entry'])==n and len(edges)==m and sum(bool(v[2]) for v in edges.values())==16,'owner/edge count')
        eh=pe_roles(pe,edges,roles)
        policy=load_roles(root,base,idx,cat,pe,roles)
        tables={}
        for r in tab(pinned(base/'switches.tsv',SWITCHES)):
            p,o,cmp,ja,default,address=(number(r[k]) for k in ('pc','owner','cmp','ja','default','table'))
            vec=tuple(map(number,r['targets'].split(',')))
            require(vec==struct.unpack_from('<5I',pe,address-BASE),'switch vector')
            roles['switch-cut'].update((p,o,cmp,ja,default,*vec,*range(address,address+20)))
            tables[p]=(o,cmp,ja,default,vec)
        services={number(r['va']):r['service'] for r in tab(pinned(base/'services.tsv',pins['services.tsv']))}
        roles['creator'].update(p for p,name in services.items() if name in ('mutex_create','semaphore_create'))
        roles['allocation'].update(p for p,name in services.items() if name in ('allocate_new','c_allocate','allocate_array','aligned_allocate'))
        g=prior(base/'sites.tsv',s,pe,policy,roles,edges,tables,zones)
        for r in tab(pinned(root/'runs/sho-source-labels-913311e/labels.tsv',LABELS)):
            if r['target'].startswith('0x') and number(r['target']) not in zones:
                roles['script-label'].add(number(r['target']))
            if r['witness'].startswith('0x'):
                roles['script-source'].add(number(r['witness']))
        roles['denied-creator']=roles['refused-creator']|roles['refused-thread-creator']
        roles['any-stopped-callee']=set(g.stopped_calls)
        roles['stopped-only-callee']=roles['any-stopped-callee']-g.caller_counts.keys()
        require(len(services)==1969 and services.keys()==roles['service'] and len(tables)==2 and len(roles['typed-frame'])==36,'roles omitted')
        can=g.solve();clean=g.solve(g.effects)
        protected={g.label(p) for k in ('handler','installer','typed-frame','registration','exit','checkpoint','service','bind','invoke','data','initializer','switch-cut','metadata-helper','creator','constructor','timestamp') for p in roles[k]}
        protected.discard(0)
        guard=g.solve(protected)
        require(not can[g.label(0x694ec8)] and can[g.label(0x6958aa)],'C initializer return boundary')
        require((sum(can),sum(clean))==((796358,746726) if n==34247 else (796406,746774)),'preceding return proof')
        for p,(_,cmp,ja,default,vec) in tables.items():
            reached=g.walk([ja],can)
            require(len(reached)==26 and reached&g.stops.keys()=={default} and set(vec)<=reached,'switch reachability')
        old={}
        for role in SEED_CLASSES:
            old[role]={'seeds':seal(roles[role])}
            for mode,loose in (('matched',False),('loose',True)):
                labels=g.walk(roles[role],can,loose)
                hits=labels&zones.keys()
                old[role][mode]={**seal(labels),'hits':hx(hits)}
                for p in hits:
                    g.old_contacts[zones[p]].append([role,mode,hex(p)])
        require([old[k][v]['count'] for k in ('activation','constructor') for v in ('matched','loose')]==[1363,1398,55128,60539],'prior-root cardinalities')
        self.stats=dict(baseline=s,index=i,catalog=c,owners=f,handler_evidence=eh,edges=m,roles={k:len(v) for k,v in roles.items()},
                        kinds={k.decode():v for k,v in g.tally.items()},returnable=sum(can),clean_returnable=sum(clean),roots=old)
        self.stats['protected_returnable']=sum(guard)
        self.stats['old_edge_roles']={}
        for role in ('handler','handler-owner','installer','installer-owner','typed-frame','metadata-helper','denied','denied-target','constructor','registration-owner','method-creator-owner','service','bind','invoke'):
            values=roles[role]
            self.stats['old_edge_roles'][role]={'target':seal(p for p,(t,n,_) in edges.items() if t in values),
                                               'source':seal(edges.keys()&values),'own_resume':seal(p for p,(t,n,_) in edges.items() if n in values)}
        self.stats['prior_handler_calls']={hex(p):[hex(t),hex(resume)] for p,(t,resume,_) in edges.items() if t in roles['handler']}
        require(len(self.stats['prior_handler_calls'])==4,'prior handler inventory')
        self.services=services
        self.edges=edges
        self.pins=pins
        self.graph=g
        self.roles=roles
        self.modes={'matched':(can,False,()),'loose':(can,True,()),'first_effect':(clean,False,g.effects),'protected':(guard,False,protected)}
        self.hazards={}
        for k in ('handler','installer','typed-frame','denied','denied-target','checkpoint-evidence','service','data','initializer','invoke','bind','switch','creator','allocation','refused-creator','refused-thread-creator','registration','method-creator-owner','descriptor-helper','member-method-creator-helper'):
            self.hazards[k]={g.owner[g.label(v)] for v in roles[k] if g.owner[g.label(v)]}
        self.hazards['stopped-transfer']=g.blocked
        self.hazards['registration'].add(0x694c8c)


DENIED_DESTINATIONS = frozenset(('activation','native-review','constructor','creator','creator-owner','exit','denied','denied-target','checkpoint','all-evidence','handler','handler-owner','installer','installer-owner','registration','registration-owner','refused-creator','refused-thread-creator','switch-cut','typed-frame','method-creator-owner','method-creator-call','member-method-creator-reference','metadata-helper','noreturn','iat','allocation','descriptor-gap','method-witness','handler-metadata')) | EFFECTS
BRANCH_BYTES = {'JZ':4,'JNZ':5,'JBE':6,'JA':7,'JNS':9,'JL':12,'JGE':13,'JLE':14,'JG':15}
NATIVE = set('PUSH MOV ADD POP LEA TEST XOR MOVSS CMP SUB FSTP FLD XORPS MULSS MOVAPS ADDSS AND SHL IMUL COMISS OR MOVZX FLDZ FST SETNZ SETZ'.split())


def forecast(pc, row, roles, blocked):
    # Compare only literal signed fields and complete transfer records, never values/effects.
    n,form,ops,widths,raw=row
    end=pc+n
    cs=[v for v in ops if v[0] in CONTROL]
    if not cs:
        require(form in NATIVE and ops,'unknown native packet family')
        return 'native',0,''
    require(cs[-1]==ops[-1], 'nonterminal control')
    if len(cs)>1:
        require(form=='MOVSD.REP' and raw==b'\xf3\xa5' and [x[0] for x in cs]==['CBRANCH','BRANCH'] and [x[2][0] for x in cs]==[['ram',end,4],['ram',pc,4]],'composite control')
        blocked.add('composite-control')
        return 'branch',pc,''
    op,out,ins=cs[0]
    require(out is None,'control output')
    if op=='RETURN':
        require(form=='RET' and raw==b'\xc3' and widths=='08' and ins==[['register',644,4]],'return record')
        return 'ret',0,''
    if op in ('CALLIND','BRANCHIND'):
        require(form==('CALL' if op=='CALLIND' else 'JMP') and raw[0]==255,'indirect form')
        blocked.add('indirect-control')
        return 'stop',0,'not-near-direct-call' if op=='CALLIND' else 'indirect-or-local-branch'
    require(op in DIRECT and ins[0][0]=='ram' and ins[0][2]==4,'untyped control')
    t=ins[0][1]
    if op=='CALL':
        require(form=='CALL' and widths=='08' and raw==b'\xe8'+struct.pack('<i',t-end) and ops==[
            ['INT_SUB',['register',16,4],[['register',16,4],['const',4,4]]],
            ['STORE',None,[['space','ram',0],['register',16,4],['const',end,4]]],
            ['CALL',None,[['ram',t,4]]]],'near call fields')
        if t not in roles['entry']:
            blocked.add('unresolved-callee')
            return 'stop',t,'call-unresolved-entry'
        if t in roles['thunk']:
            blocked.add('thunk-callee')
            return 'stop',t,'call-thunk'
        return 'call',t,''
    if op=='BRANCH':
        require(form=='JMP' and n in (2,5) and len(ins)==1,'unconditional branch record')
        head=b'\xeb' if n==2 else b'\xe9'
    else:
        require(form in BRANCH_BYTES and n in (2,6) and len(ins)==2,'conditional branch record')
        code=BRANCH_BYTES[form]
        head=bytes([0x70+code]) if n==2 else bytes([15,0x80+code])
    require(raw==head+int(t-end).to_bytes(n-len(head),'little',signed=True),'branch literal differs')
    return 'branch',t,''


def checks(pc, row, role, veto):
    n,form,ops,widths,raw=row
    for op,out,ins in ops:
        if ['register',0x110,4] in ins:
            veto.add('thread-field')
        for space,value,size in [*ins,*([out] if out else [])]:
            if space not in ('const','ram'):
                continue
            if value in role['handler-metadata']:
                veto.add('handler-metadata')
            if value in role['iat'] or value+size-1 in role['iat']:
                veto.add('iat-contact')
            if not 0x401000<=value<0x8a4000 or (op in DIRECT and space=='ram'):
                continue
            if form=='CALL' and op=='STORE' and [space,value,size]==['const',pc+n,4] and ins[-1]==['const',pc+n,4]:
                continue
            if form in ('FLD','FST','FSTP','FLDZ') and [op,out,ins]==['COPY',['register',4268,4],[['const',pc,4]]]:
                continue
            veto.add('unresolved-text-literal')


def local_review(entry, body, index, zones, reasons, base):
    roles=base.roles; g=base.graph
    veto=reasons[entry]
    area={p for a,b in index['ranges'] for p in range(a,b)}
    protected={k:hx(area&vals) for k,vals in roles.items() if area&vals}
    if protected:
        veto.add('reserved-body-role')
    if entry in g.old_contacts:
        veto.add('old-contact')
    sites={};edges={};nexts={};rets=set();withdrawn={};dests={};structural={}
    for p,row in body.items():
        n,f,ops,w,x=row; end=p+n
        checks(p,row,roles,veto)
        kind,t,why=forecast(p,row,roles,veto)
        continuation=f not in ('JMP','RET')
        if continuation and end not in body:
            veto.add('unowned-continuation')
        if f.startswith('J') and t and t not in body:
            veto.add('cross-owner-branch')
            if not (f=='JMP' and t in roles['entry'] and t not in roles['thunk'] and t not in roles['denied']):
                kind,why='stop','out-of-body-branch'
        if t and (f=='CALL' or t not in body):
            hits={k for k,v in roles.items() if t in v}
            if hits & DENIED_DESTINATIONS:
                veto.update('target:'+k for k in hits&DENIED_DESTINATIONS)
            if t in zones:
                veto.add('candidate-target')
            if kind=='call':
                require(g.owner[g.label(t)]==t,'callee identity')
                if t in g.stops or (g.stopped_calls[t] and not g.caller_counts[t]):
                    veto.add('stopped-only-callee')
            dests[hex(p)]=dict(target=hex(t),roles=sorted(hits),old_calls=g.caller_counts[t],old_stops=g.stopped_calls[t],kind=kind)
        if kind=='call':
            edges[p]=(t,end,())
        if kind=='ret':
            rets.add(p)
        if kind=='stop':
            withdrawn[p]=why
        sites[p]=f'{p:#x}\t{n}\t{len(ops)}\t{entry:#x}\t{f}\t{kind}\t{hex(t) if t else ""}\t{why}\n'.encode('ascii')
        structural[p]=([end] if continuation and end in body else [])+([t] if kind=='branch' and t in body else [])
        nexts[p]=[] if kind=='stop' or f=='MOVSD.REP' else structural[p]
    if not rets:
        veto.add('no-return-label')
    if closure(entry,structural)!=body.keys():
        veto.add('unreached-label')
    models={}
    for mode,(can,loose,cut) in base.modes.items():
        local={p:([] if p in edges and not loose and not can[g.label(edges[p][0])] else targets) for p,targets in nexts.items()}
        reachable=closure(entry,local)
        calls=reachable & edges.keys()
        roots={edges[p][0] for p in calls}
        roots.update(number(dests[hex(p)]['target']) for p in reachable if hex(p) in dests and dests[hex(p)]['kind']=='branch')
        external=g.walk(roots,can,loose,cut)
        if external&zones.keys():
            veto.add('old-reentry')
        stops={p:g.stops[p] for p in external & g.stops.keys()}
        for p in reachable & withdrawn.keys():
            stops[p]=withdrawn[p]
        if cut:
            for key in EFFECTS:
                stops.update({p:base.services.get(p,key) for p in external&roles[key]})
            if mode=='protected':
                for p in external:
                    if g.label(p) in cut:
                        stops.setdefault(p,'protected')
        contacts={k:hx(v&external) for k,v in roles.items() if k not in ('entry','resume','runtime-anchor','previous-authority','not-service') and v&external}
        can_exit=set(rets)
        while True:
            added={p for p,ts in local.items() if any(t in can_exit for t in ts)}-can_exit
            if not added:break
            can_exit.update(added)
        models[mode]=dict(local=hx(reachable),calls=hx(calls),resumes=hx(edges[p][1] for p in calls if local[p]),returns=hx(rets&reachable),
                          returnable=hx(can_exit),labels=seal(reachable|external),external=seal(external),roles=contacts,
                          terminals={hex(k):stops[k] for k in sorted(stops)},cuts=hx(p for p in reachable if not local[p]))
    record=dict(hold=sorted(veto),roles=protected,prior_incoming=g.old_contacts.get(entry,[]),bytes=sum(r[0] for r in body.values()),rows=len(body),
                external=dests,ordinary={hex(pc):[hex(t),hex(n)] for pc,(t,n,_) in edges.items()},withdrawn={hex(p):v for p,v in withdrawn.items()},models=models)
    return record,sites,edges


def closure(e, links):
    seen=set();todo=[e]
    while todo:
        p=todo.pop()
        if p in seen:continue
        require(p in links,'missing control endpoint')
        seen.add(p);todo.extend(links[p])
    return seen


def site_projection(base, path, additions):
    actual=hashlib.sha256(); target=hashlib.sha256()
    seq=iter(sorted(additions)); candidate=next(seq,None)
    with path.open('rb') as f:
        header=next(f); actual.update(header);target.update(header)
        for line in f:
            actual.update(line)
            if candidate is not None:
                p=number(line[:line.index(b'\t')])
                while candidate is not None and candidate<=p:
                    require(candidate!=p,'candidate replaces existing row')
                    target.update(additions[candidate])
                    candidate=next(seq,None)
            target.update(line)
    require(candidate is None and actual.hexdigest()==base.pins['sites.tsv'],'site stream changed')
    return target.hexdigest()


def post_check(args, base, selected, options, expected, edges):
    owners=pinned(args.owners,args.owners_sha)
    previous=pinned(args.baseline.parent/'export/functions.tsv',base.stats['owners'])
    lines=owners.splitlines(keepends=True)
    require(lines[0]==previous[:previous.index(b'\n')+1],'post owner header')
    last=0; added=[]; old=hashlib.sha256(lines[0])
    for line in lines[1:]:
        e,name,thunk,origin,n,intervals=line.decode('ascii').rstrip('\n').split('\t')
        p=number(e)
        require(last<p,'post owner order')
        last=p
        if p not in options:
            old.update(line);continue
        require(name and origin and thunk=='0' and line.endswith(b'\n') and options[p]==f'{p:#x}\t{intervals}\n'.encode('ascii'),'changed new owner')
        require(int(n)==sum(number(z)-number(a)+1 for a,z in (r.split('-') for r in intervals.split(';'))),'owner extent')
        added.append(p)
    require(old.hexdigest()==base.stats['owners'] and added==selected,'post owner projection')
    catalog=json.loads((args.post/'generated.json').read_bytes())
    pins=catalog['files']
    require(catalog['inputs']['functions']==args.owners_sha and catalog['inputs']['client']==IMAGE and pins['sites.tsv']==expected,'post bindings')
    with (args.post/'sites.tsv').open('rb') as f:
        require(hashlib.file_digest(f,'sha256').hexdigest()==expected,'post changed old sites or mismatched new rows')
    for sidecar in ('services.tsv','switches.tsv'):
        require(pins[sidecar]==base.pins[sidecar],'sidecar catalog')
        pinned(args.post/sidecar,pins[sidecar])
    result=edge_table(pinned(args.post/'program.cpp',pins['program.cpp']))
    require(result==base.edges|edges,'post edge, frame or continuation changed')


def prior_callers(base, eligible, calls):
    graph=base.graph
    destinations={t for e in eligible for t,n,_ in calls[e].values()}
    old=defaultdict(list)
    for p,(t,n,_) in base.edges.items():
        if t in destinations:
            old[t].append(p)
    out={}
    for t in sorted(destinations):
        record={'ordinary_call_sites':seal(old[t])}
        for mode,(can,loose,cut) in base.modes.items():
            witness=None
            for p in old[t]:
                owner=graph.owner[graph.label(p)]
                if p in graph.walk([owner],can,loose,cut,local=True) and graph.label(p) not in cut:
                    cone=graph.walk([t],can,loose,cut)
                    parent=graph.walk([owner],can,loose,cut)
                    require(cone<=parent,'qualified caller cone mismatch')
                    witness=dict(owner=hex(owner),site=hex(p),target=hex(t),cone=seal(cone),parent=seal(parent))
                    break
            record[mode]=witness
        out[hex(t)]=record
    return out


def project(args, base, selected, possible, entries, forecasts, calls):
    additions={p:line for e in selected for p,line in forecasts[e].items()}
    triples={p:v for e in selected for p,v in calls[e].items()}
    require(not triples.keys()&base.edges.keys() and all(fields==() for t,resume,fields in triples.values()),'edge collision or action')
    kinds=Counter(line.split(b'\t')[5].decode() for line in additions.values())
    require(set(kinds)<=set(('native','call','branch','ret')) and kinds['call']==len(triples),'unknown selected effect')
    digest=site_projection(base,args.baseline/'sites.tsv',additions)
    if args.post:
        post_check(args,base,selected,possible,digest,triples)
    result=dict(entries=len(selected),labels=hx(selected),bytes=sum(entries[hex(e)]['bytes'] for e in selected),rows=len(additions),
                added_kinds=kinds,added_edges={hex(k):[hex(t),hex(n)] for k,(t,n,_) in triples.items()},edges=len(base.edges)+len(triples),
                sites_sha256=digest,sites=len(base.graph.address)-1+len(additions),post_checked=bool(args.post),effects_added=0,old_rows_changed=0)
    result['without_prior_ordinary_callers']={hex(pc):hex(t) for pc,(t,n,_) in triples.items() if not base.graph.caller_counts[t]}
    result['prior_ordinary_caller_only']=hx(e for e in selected if all(base.graph.caller_counts[t] for t,n,_ in calls[e].values()))
    for mode in base.modes:
        result[mode]={k:sum(len(entries[hex(e)]['models'][mode][k]) for e in selected) for k in ('calls','returns','resumes','returnable','local')}
        result[mode]['entry_return_proof']=hx(e for e in selected if hex(e) in entries[hex(e)]['models'][mode]['returnable'])
    return result


def run(args):
    require((args.approved is None)==(args.approved_sha is None),'incomplete roster')
    require((args.post is None)==(args.owners is None)==(args.owners_sha is None),'incomplete post arguments')
    require(args.approved is not None or (args.out and not args.post),'preflight requires either signed selection or output directory')
    pe=pinned(args.root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE)
    meta,rows,owners,zones,reasons,labels=trial_data(args.root,pe)
    base=Baseline(args,pe,zones)
    entries={};possible={};forecasts={};calls={};targets=set();counts=Counter(); held=Counter()
    for e,body in sorted(rows.items()):
        record,sites,edges=local_review(e,body,meta[hex(e)],zones,reasons,base)
        entries[hex(e)]=record
        record['labels']=labels[e]
        ranges=';'.join(f'{a:08x}-{z-1:08x}' for a,z in meta[hex(e)]['ranges'])
        record['ranges']=ranges
        forecasts[e]=sites;calls[e]=edges
        targets.update(t for t,n,_ in edges.values())
        counts.update(line.split(b'\t')[7].strip().decode() or line.split(b'\t')[5].decode() for line in sites.values())
        if not record['hold']:
            possible[e]=f'{e:#x}\t{ranges}\n'.encode('ascii')
        else:
            held.update(record['hold'])
    evidence={}
    for t in sorted(targets):
        owners_t,routes=base.graph.owners([t],base.hazards)
        evidence[hex(t)]={**seal(owners_t),'routes':routes}
        can,loose,cut=base.modes['first_effect']
        reached=base.graph.walk([t],can,loose,cut)
        terminals=defaultdict(set)
        for p in reached:
            i=base.graph.label(p)
            if p in base.graph.stops:
                terminals['stop:'+base.graph.stops[p]].add(p)
            if i in cut:
                terminals['effect:'+base.services.get(p,cut[i])].add(p)
        evidence[hex(t)]['first_effect']={**seal(reached),'matched_returnable':bool(base.modes['matched'][0][base.graph.label(t)]),
                                          'terminals':{k:seal(v) for k,v in terminals.items()}}
    base.stats['prior_callers']=prior_callers(base,possible,calls)
    output=HEADER+b''.join(possible.values())
    raw=pinned(args.approved,args.approved_sha) if args.approved else output
    chosen=subset(raw,possible)
    forecast=project(args,base,chosen,possible,entries,forecasts,calls)
    summary=dict(authorization=False,scope='negative structural screen only; no dispatch or script authority',trial=TRIAL,packets=PACKETS,seeds=SEEDS,
                 eligible=len(possible),proposal_sha256=sha(output),holds=held,trial_status=counts,selected_sha256=sha(raw),
                 predecessor=base.stats,projection=forecast)
    if args.out:
        d=args.out
        (d/'proposed.tsv').write_bytes(output)
        (d/'held.tsv').write_text('entry\treasons\n'+''.join(f'{e:#x}\t{";".join(rec["hold"])}\n' for e,rec in ((number(k),v) for k,v in entries.items()) if rec['hold']),encoding='ascii',newline='\n')
        with (d/'rows.tsv').open('wb') as out:
            out.write(b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n')
            for e in sorted(forecasts):
                out.writelines(forecasts[e].values())
        for file,record in (('baseline',base.stats),('bodies',entries),('adjacency',evidence),('summary',summary)):
            (d/(file+'.json')).write_text(json.dumps(record,sort_keys=True,separators=(',',':'))+'\n',encoding='ascii',newline='\n')
    return summary


def main():
    ap=argparse.ArgumentParser(allow_abbrev=False)
    for key in ('root','baseline','approved','post','owners','out'):
        ap.add_argument('--'+key,type=Path,required=key in ('root','baseline'))
    for key in ('baseline-sha','baseline-catalog-sha','baseline-index-sha','approved-sha','owners-sha'):
        ap.add_argument('--'+key,required=key.startswith('baseline'))
    report=run(ap.parse_args())
    print(json.dumps(report,sort_keys=True,indent=2))


if __name__=='__main__':
    try:
        main()
    except (ValueError,KeyError,IndexError,OSError,struct.error,TypeError) as err:
        print('REFUSED:',err,file=sys.stderr)
        sys.exit(2)
