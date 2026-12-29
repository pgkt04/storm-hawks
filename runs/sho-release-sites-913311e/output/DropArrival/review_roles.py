"""Independent DropRole cross-check on emitted literals, PE cells and frozen tables.
This is a static graph. No guest values, imported game code, calls or returns are evaluated.
"""
from bisect import bisect_right
from collections import defaultdict, deque
from pathlib import Path
import argparse
import csv
import hashlib
import io
import json
import re
import struct
import sys

W25 = Path('runs/sho-allocation-sites-913311e')
W22 = Path('runs/sho-script-owners-913311e')
W18 = Path('runs/sho-lifetime-913311e')
BASE, LO, END = 0x400000,0x401000,0x8a37f7
INDEX = 'f685de12bcea06f61f4ac4a25112f11057b59accd98239a25b07878400e6758c'
DOC = {
    'PropertyRoots/anchors':'a5a858031c9d6aec792c4ca7301155bbee0a32cd989a092a4d4079dfb2cf54ab',
    'PropertyRoots/refusals':'d02880f1ed1b0b41c299580bf1f44baf320b71e28261e205e2228259a9e00610',
    'ProtocolRoots/anchors':'c5addbc1a9d203be31945a515024ea05300133de510dc6fce2f8a1f49de8afc9',
    'ProtocolRoots/refusals':'261617ac3702bc095b0d977c657a3ef3b66bd259e7e99ecb327af599fa1d186b',
}
# Frozen negative-role policy intervals. The independent test is their adjacency, not a new policy.
RANGES = {
    'vector':'6237d4:6237eb 623536:623577 622070:622134 7b2800:7b2831',
    'scale':'622116:622124 7b2480:7b24db',
    'period-tick-window':'694e1b:694e29 4014b0:40165a 401660:4016e3 42b310:42b3f2 42b68d:42b6a5 811b80:811bb7 42a250:42a2f4 42aff5:42aff8 42f31e:42f344 420510:420527',
    'path':'403420:40356b 403570:4038db 403f70:40418a 404190:4044e9 4044f0:4046c4 4046d0:40472a 404730:4048bd 404e00:404f3c',
    'seal-body':'623e00:624125', 'app-seal-source':'42f170:42f1a8 6233b0:623417 88f100:88f117',
    'ctor-pair':'68b550:68b5dc', 'prior-release':'403b06:403b24 605e10:605e8c 622351:62237d',
    'prior-release-gate':'604d60:604d84',
}


def need(ok, msg):
    if not ok: raise ValueError(msg)


def sha(data): return hashlib.sha256(data).hexdigest()


def pin(path, expected):
    data = path.read_bytes()
    need(sha(data)==expected,'pin mismatch: '+str(path))
    return data


def hx(x): return int(x,16)


def rows(data): return csv.DictReader(io.StringIO(data.decode('ascii')),delimiter='\t')


def contacts(data):
    shared = set()
    classes = {'ledger.resume':'ledger-resume','ledger.target':'ledger-target','dispatch.partition':'dispatch-start',
               'pe.le32-file-offset':'pe-absolute-offset','typed.own-store':'typed-own-return'}
    for r in rows(data):
        kind = r['kind']; label = classes.get(kind)
        if kind.startswith('raw.') or kind=='program.resume': label = kind
        if kind.startswith('typed.') and kind not in ('typed.resume','typed.own-store'):
            op,_,_,space,_ = r['evidence'].split(':'); label = f'typed-{op}-{space}'
        if label: shared.add((hx(r['pc']),hx(r['source_or_file_offset']),hx(r['destination']),label))
    return shared


class Emitted:
    def __init__(self, gen, files, image, roles):
        program = pin(gen/'program.cpp',files['program.cpp'])
        blocks = re.findall(rb'^\{(0x\w+),(0x\w+),(0x\w+),&\w+\},$',program,re.M)
        spans = [tuple(map(hx,b)) for b in blocks]; starts = [s[0] for s in spans]
        need(len(spans)==45790 and starts==sorted(starts),'block order')
        def owner(p):
            i = bisect_right(starts,p)-1
            return spans[i][2] if i>=0 and p<spans[i][1] else 0
        self.owner = owner
        self.step = bytearray(END+16); self.back = bytearray(END+16)
        self.jumps = {}; self.rev = defaultdict(list); self.owner_arcs = defaultdict(set); self.scopes = set()
        for p,t,mode,ret in re.findall(rb'^\{(0x\w+),(0x\w+),0x\w+,FrameAction::(open|close),\d+,(0x\w+),0x\w+\},$',program,re.M):
            roles['typed-frame'].add(hx(p)); roles['frame-target'].add(hx(t)); roles['typed-frame-return'].add(hx(ret))
            if mode==b'open': self.scopes.add(struct.unpack_from('<I',image,hx(p)-BASE-4)[0])
        pattern = re.compile(rb'^case (0x\w+):\n// guest \1 size=(\d+) ops=\d+ kind=(\w+)\n([^\n]*)',re.M)
        count = 0; literal = None; prev_end = 0; prev_owner = 0
        for f in sorted(name for name in files if name.startswith('bands/')):
            data = pin(gen/f,files[f])
            for m in pattern.finditer(data):
                p = hx(m[1]); size = int(m[2]); z = p+size; mode = m[3]; own = owner(p); count += 1
                if not own: continue
                if prev_end!=p or own!=prev_owner: literal = None
                prev_end = z; prev_owner = own
                s = m.start(4); e = m.end(4)
                if mode in (b'service',b'bind',b'invoke',b'data',b'initializer'): roles[mode.decode()].add(p)
                if mode in (b'ret',b'stop'):
                    literal = None; continue
                sequential = True
                if mode in (b'branch',b'call',b'initializer'):
                    args = m[4].split(b',',4)
                    if mode==b'branch':
                        t = hx(args[1]); sequential = b'op_JMP_' not in m[4]
                    else:
                        t = hx(args[3])
                        if t==0x694c8c:
                            need(literal is not None,'unlinked registration')
                            roles['registration'].add(p); roles['exit-root'].add(literal)
                    self.jumps[p] = t; self.rev[t].append(p); self.owner_arcs[own].add(owner(t))
                if sequential and owner(z)==own: self.step[p] = size; self.back[z] = size
                if size==5 and image[p-BASE]==104 and data.startswith(b'op_PUSH_',s,e):
                    literal = struct.unpack_from('<I',image,p-BASE+1)[0]
                elif not data.startswith((b'op_MOV_',b'op_MOVSS_'),s,e): literal = None
        need(count==1422697 and len(roles['registration'])==1084 and len(roles['exit-root'])==1080,'emitted census')

    def traverse(self, seeds, reverse, extra):
        # Unit graph edges only. The extra relation is an explicit adjacency overlay,
        # not permission or a prediction of whether the caller can continue.
        distance = dict.fromkeys(seeds,1); queue = deque(sorted(seeds))
        while queue:
            p = queue.popleft()
            if not LO<=p<END: continue
            if reverse:
                n = 5 if p-5 in extra else self.back[p]; q = p-n; targets = self.rev.get(p,())
            else:
                n = 5 if p in extra else self.step[p]; q = p+n
                t = self.jumps.get(p); targets = (t,) if t else ()
            if n and q not in distance: distance[q] = distance[p]+1; queue.append(q)
            for q in targets:
                if q not in distance: distance[q] = distance[p]+1; queue.append(q)
        return distance


def exceptional(image,scopes):
    nt = struct.unpack_from('<I',image,60)[0]; opt = nt+24
    start = opt+struct.unpack_from('<H',image,nt+20)[0]; sections = {}
    for i in range(struct.unpack_from('<H',image,nt+6)[0]):
        name,vs,rva,sz,off = struct.unpack_from('<8sIIII',image,start+40*i)
        sections[name.rstrip(b'\0')] = (BASE+rva,min(sz,vs),off)
    def words(va,n=1):
        for base,size,off in sections.values():
            if base<=va and va+4*n<=base+size: return struct.unpack_from(f'<{n}I',image,off+va-base)
        raise ValueError('unmapped handler data')
    config = BASE+struct.unpack_from('<I',image,opt+176)[0]
    table,n = words(config+64,2); safe = {BASE+r for r in words(table,n)}
    targets = set(safe); a,size,offset = sections[b'.rdata']
    for i,tag in enumerate(words(a,size//4)):
        if tag not in (0x19930520,0x19930521,0x19930522): continue
        count,unwind,ntry,tries = words(a+4*i+4,4)
        for j in range(count): targets.add(words(unwind+8*j+4)[0])
        for j in range(ntry):
            ncatch,handlers = words(tries+20*j+12,2)
            for k in range(ncatch): targets.add(words(handlers+16*k+12)[0])
    for m in re.compile(rb'\x68(.{4})\x64\xa1\x00\x00\x00\x00',re.S).finditer(image,LO-BASE,END-BASE):
        need(struct.unpack('<I',m[1])[0] in safe,'FS metadata disagreement')
        if image[m.start()-7:m.start()-4]==b'\x6a\xfe\x68': scopes.add(struct.unpack_from('<I',image,m.start()-4)[0])
    for table in scopes:
        i = 0
        while True:
            level,a,b = words(table+16+12*i,3)
            if (level!=0xfffffffe and level>=i) or (a and not LO<=a<END) or not LO<=b<END: break
            targets.update([a,b]); i += 1
    targets.discard(0); need(len(targets)==23116 and len(scopes)==9,'incomplete EH records')
    return targets


def derive(root):
    b = root/W25; g = b/'generated'; o = root/W22; h = root/W18
    index = json.loads(pin(b/'INDEX.json',INDEX)); integrity = index['integrity']
    mf = json.loads(pin(g/'generated.json',integrity['generated/generated.json'])); files = mf['files']
    image = pin(root/'Storm Hawks Sky Race/dev/game/sho.exe',mf['inputs']['client'])
    roles = defaultdict(set); graph = Emitted(g,files,image,roles)
    roles['handler'] = exceptional(image,graph.scopes)
    roles['entry'] = {BASE+struct.unpack_from('<I',image,struct.unpack_from('<I',image,60)[0]+40)[0]}
    roles['window-callback'] = {0x4012b0}; roles['c-callback'] = set(struct.unpack_from('<II',image,0x8a68d8-BASE))
    roles['registration-helper'] = {0x694c8c,0x694bed}; roles['c-init-helper'] = {0x695734}
    roles['named-boundary'] = {hx(x) for x in '62216d 65a235 62310a 5a744b 621368 6a3f21 6a3f34 68aa7c 604d7e 50aac3 895424 5df29f 897a23 623f00 420518 42f327 694da1 6a3f3f 5a73e3 5a743e 62214e 6221b1 6221f9 622204'.split()}
    startup = json.loads(pin(b/'checks/startup.json',integrity['checks/startup.json']))
    roles['native-review'] = {hx(x['entry']) for x in startup['native_review'] if x['review_only']}
    for r in rows(pin(b/'checks/constructors.tsv','edb83d815bf4efc87eb76cc0a75d89235817769f695157d1542bf7da72518ebe')):
        t = struct.unpack_from('<I',image,hx(r['slot_va'])-BASE)[0]
        need(t==hx(r['root']),'constructor slot'); roles['initializer-root'].add(t)
    for r in rows(pin(g/'services.tsv',files['services.tsv'])):
        p = hx(r['va'])
        if r['service'] in ('period_begin','period_end','time_get','load_cursor','register_class','move_secure') or p in (0x7b2495,0x68b59c,0x68b5d2): roles['guard-service'].add(p)
    for path,digest in index['source_snapshot'].items():
        if not path.startswith('tools/lift/whole/') or not path.endswith(('.hpp','.cpp')): continue
        code = re.sub(rb'//[^\n]*|/\*.*?\*/',b' ',pin(b/'source'/path,digest),flags=re.S)
        if path.endswith('/ctor_sources.hpp'):
            for wrapper,root_pc in re.findall(rb'\{(0x\w+), (0x\w+), 0x\w+\}',code):
                w,t = hx(wrapper),hx(root_pc)
                need(t in roles['initializer-root'] and graph.jumps[t+5]==w and graph.jumps[w+70]==0x68b550,'protected source ancestry')
                roles['ctor-pair-source'].update((w,t))
        for x in re.findall(rb'\b0[xX]([A-Fa-f0-9]{1,8})[uUlL]*\b',code):
            p = hx(x)
            if graph.owner(p): roles['frozen-guard-literal'].add(p)
    policy = (root/'tools/offline/checkpoints.tsv').read_bytes().replace(b'\r\n',b'\n')
    need(sha(policy)==mf['inputs']['policy'],'policy pin')
    sites = pin(g/'sites.tsv',files['sites.tsv'])
    for r in rows(policy):
        if r['image']!='sho' or r['if_presented'] not in ('unsupported','gated'): continue
        p = hx(r['primary_va']); roles['policy'].add(p)
        roles['policy-evidence'].update(hx(x) for x in r['additional_evidence_vas'].split() if x!='-')
        i = sites.index(b'\n'+hex(p).encode()+b'\t')+1; row = sites[i:sites.index(b'\n',i)].split(b'\t')
        need(row[5]==b'stop','gate role changed')
        if row[6]: roles['denied-target'].add(hx(row[6]))
    for name,digest in DOC.items():
        for r in rows(pin(o/'output'/(name+'.tsv'),digest)):
            roles['script-documented'].add(hx(r['entry'])); v = hx(r['witness'])
            if LO<=v<END: roles['script-source'].update((v,hx(r['owner'])))
    roles['script-accepted'] = {hx(r['entry']) for r in rows(pin(o/'proposed.tsv','7661256bc2bdfaa731b28d04382c5febfb74b61d5c96310f01e250d2afddf2d0'))}
    pending = list(roles['script-accepted'])
    while pending:
        p = pending.pop()
        if p in roles['script-closure']: continue
        roles['script-closure'].add(p); pending.extend(graph.owner_arcs[p])
    for role,words in RANGES.items():
        for word in words.split(): roles[role].update(range(*map(hx,word.split(':'))))
    w = {hx(r['pc']):r for r in rows(pin(h/'output/NewWitness/witness.tsv','c6bee8e965997148c54956f0a576eae8b8a46bfbbd325df1338dccf74b150a1b'))}
    for pc in (0x401212,0x41f14f,0x62317e,0x811b82):
        start = hx(w[pc]['window_start']); end = start+len(bytes.fromhex(w[pc]['bytes']))
        if pc==0x811b82: start = 0x811b80; end = start+len(bytes.fromhex(''.join(w[pc]['bytes'].split()[1:])))
        roles['legacy-allocation'].update(range(start,end))
    for role,path,digest in [('prior-allocation',h/'approved.tsv',mf['inputs']['compiler'][str(W18/'approved.tsv').replace('\\','/')]),
                             ('prior-allocation',b/'approved.tsv',mf['inputs']['compiler'][str(W25/'approved.tsv').replace('\\','/')]),
                             ('prior-veto',b/'verifiers/AllocationRefs/holds.tsv','e2428326068808677e22e89569b4d76d4142ed02a02e330cf68d8df8186d5115')]:
        for r in rows(pin(path,digest)):
            if r['service'].startswith('release_'): continue
            p = hx(r['pc']); end = {0x68b5d2:0x68b5dc,0x62350f:0x62351d}.get(p) or hx(w[p]['end_exclusive'])
            roles[role].update(range(hx(r['push']),end))
    return graph,roles


def review(args):
    peer = args.peer
    receipt = json.loads(pin(peer/'receipt.json',args.peer_sha))
    wins = {hx(r['pc']):range(hx(r['source']),hx(r['end_exclusive'])) for r in rows(pin(args.windows,receipt['windows_sha256']))}
    their_contacts = {(hx(r['pc']),hx(r['source']),hx(r['destination']),r['kind']) for r in rows(pin(peer/'contacts.tsv',receipt['contacts_sha256']))}
    shared = contacts(pin(args.contacts,args.contacts_sha)); need(shared==their_contacts,'shared evidence differs')
    paths = {(hx(r['pc']),r['direction'],r['role'],r['stage']):r for r in rows(pin(peer/'paths.tsv',receipt['paths_sha256']))}
    negative = {hx(r['pc']):set(r['reason'].split(';')) for r in rows(pin(peer/'holds.tsv',receipt['holds_sha256']))}
    graph,roles = derive(args.root); profiles = []; decisions = defaultdict(set); expected_paths = set(); checked = 0
    for name,group in receipt['roles'].items():
        for key,expected in group.items():
            if not key.startswith(('from_','to_')): continue
            direction,mode = key.split('_',1); reverse = direction=='to'; overlay = wins if mode=='all-resumes' else ()
            seeds = roles[name]; need(len(seeds)==group['addresses'],f'{name}: seed count {len(seeds)} vs {group["addresses"]}')
            dist = graph.traverse(seeds,reverse,overlay)
            hits = {p for p in wins if p+(5 if reverse else 0) in dist}
            need([len(dist),len(hits)]==expected,f'{name}.{key}: got {len(dist)} nodes, {len(hits)} hits vs {expected}')
            if not reverse:
                extra = {p for p,span in wins.items() if p not in hits and any(v in dist for v in span)}
                need(not extra and group['interior_only_'+mode]==0,f'{name}.{key}: interior-only guard contact')
            profiles.append((name,key,len(seeds),len(dist),';'.join(map(hex,sorted(hits)))))
            for p in hits:
                reason = f'{direction}:{name}:{mode}'; decisions[p].add(reason)
                k = (p,direction,name,mode); expected_paths.add(k); witness = paths[k]
                q = p+5 if reverse else p
                need(int(witness['nodes'])==dist[q] and hx(witness['first' if reverse else 'last'])==q and hx(witness['last' if reverse else 'first']) in seeds,'path endpoint or distance')
                for edge in witness['crossings_or_overlay'].split(';'):
                    if not edge: continue
                    src,dst = map(hx,edge.split('>'))
                    need(graph.jumps.get(src)==dst or src in overlay and src+5==dst,'unknown witness edge')
                    need(dist[src]-dist[dst]==(1 if reverse else -1),'edge not on distance frontier'); checked += 1
    need(expected_paths==paths.keys(),'extra path')
    need(decisions==negative,'non-graph or differing peer decisions')
    result = dict(authorization='none',index_sha256=INDEX,windows_sha256=receipt['windows_sha256'],peer_sha256=args.peer_sha,shared_contacts=len(shared),profiles=len(profiles),path_count=len(expected_paths),crossings=checked,held=list(map(hex,sorted(decisions))))
    args.out.mkdir(parents=True,exist_ok=True)
    table = 'role\tprofile\tseeds\tnodes\tpcs\n'+''.join('\t'.join(map(str,row))+'\n' for row in sorted(profiles))
    (args.out/'role_profiles.tsv').write_bytes(table.encode()); result['profiles_sha256'] = sha(table.encode())
    (args.out/'peer.json').write_bytes((json.dumps(result,sort_keys=True,indent=2)+'\n').encode()); print(json.dumps(result,sort_keys=True))


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root',type=Path,default=Path('.'))
    for name in ('windows','peer','contacts','out'): parser.add_argument('--'+name,type=Path,required=True)
    for name in ('peer-sha','contacts-sha'): parser.add_argument('--'+name,required=True)
    try: review(parser.parse_args())
    except (ValueError,KeyError,IndexError,struct.error,OSError) as exc: sys.exit('REFUSED: '+str(exc))
