"""Old signed control table: least return proof and bounded structural reachability."""
from array import array
from collections import Counter, defaultdict, deque
import hashlib
import struct


class Scope:
    """Dense label numbers, 0 means no successor. Only non-linear arcs have a reverse list."""
    def __init__(self, low, high):
        self.low = low
        self.index = array('I',[0])*(high-low)
        self.address = array('I',[0])
        self.owner = array('I',[0])
        self.resume = array('I',[0])
        self.calls = set()
        self.ret = set()
        self.dest = {}
        self.back = defaultdict(list)
        self.stops = {}
        self.effects = {}
        self.blocked = set()
        self.init = self.second = None
        self.owner_edges = defaultdict(dict)
        self.tally = Counter()
        self.caller_counts = Counter()
        self.stopped_calls = Counter()
        self.old_contacts = defaultdict(list)

    def label(self, pc):
        return self.index[pc-self.low] if self.low <= pc < self.low+len(self.index) else 0

    def add(self, p, o, predecessor):
        ix = len(self.address)
        self.index[p-self.low] = ix
        self.address.append(p)
        self.owner.append(o)
        if predecessor:
            self.resume[-1] = ix
        self.resume.append(0)
        return ix

    def forks(self, i, targets):
        self.dest[i] = targets
        for t in targets:
            self.back[t].append(i)

    def solve(self, blocked=()):
        """Positive Boolean equations. Cycles without return witnesses stay false."""
        can = bytearray(len(self.address))
        q = deque(i for i in self.ret if i not in blocked)
        for i in q:
            can[i] = 1
        while q:
            child = q.popleft()
            # A linear predecessor always has the previous index, if admitted.
            for i in (child-1, *self.back.get(child,())):
                if not i or can[i] or i in blocked:
                    continue
                if i in self.calls:
                    if not can[self.resume[i]] or not can[self.dest[i][0]]:
                        continue
                elif self.resume[i]!=child and child not in self.dest.get(i,()):
                    continue
                can[i] = 1
                q.append(i)
        return can

    def walk(self, roots, can, loose=False, blocked=(), local=False):
        seen = set()
        work = [self.label(p) for p in roots]
        while work:
            i = work.pop()
            if not i or i in seen:
                continue
            seen.add(i)
            if i in blocked:
                continue
            targets = self.dest.get(i,())
            if not local:
                work.extend(targets)
            elif i not in self.calls:
                work.extend(t for t in targets if self.owner[t]==self.owner[i])
            if i in self.calls:
                if not loose and not can[targets[0]]:
                    continue
                if i == self.init and not local:
                    work.append(self.second)
            if self.resume[i]:
                work.append(self.resume[i])
        return {self.address[i] for i in seen}

    def owners(self, roots, roles):
        """Broader, not return-sensitive: which owners have any adjacency?"""
        first = {p:None for p in roots}
        q = deque(sorted(first))
        while q:
            o=q.popleft()
            for target,site in self.owner_edges.get(o,{}).items():
                if target not in first:
                    first[target]=(o,site)
                    q.append(target)
        routes={}
        for role,owners in roles.items():
            dest=next((o for o in first if o in owners),None)
            if dest is None:
                continue
            path=[]
            while first[dest] is not None:
                parent,site=first[dest]
                path.append([hex(parent),hex(site),hex(dest)])
                dest=parent
            routes[role]=[hex(dest),*reversed(path)]
        return first.keys(),routes


def prior(src, digest, pe, policy, roles, edges, tables, zones):
    g=Scope(0x400000,0x8a4000)
    def need(ok, label):
        if not ok:
            raise ValueError(label)
    def hit(p,kind,addr):
        g.old_contacts[zones[addr]].append([hex(p),kind,hex(addr)])
    linear={b'native',b'call',b'initializer',b'service',b'bind',b'invoke',b'data'}
    extra={b'initializer',b'switch',b'service',b'bind',b'invoke',b'data'}
    jumps=[]; ends={}; exits=0
    last=old=0; fall=False; push=None
    with src.open('rb') as f:
        need(hashlib.file_digest(f,'sha256').hexdigest()==digest,'sites pin')
        f.seek(0);next(f)
        for line in f:
            va,n,_,owner,m,k,target,why=line[:-1].split(b'\t')
            p=int(va,16); o=int(owner,16) if owner else 0; t=int(target,16) if target else 0; end=p+int(n)
            overlap=last==p and old==o
            i=g.add(p,o,fall and overlap and o)
            if not overlap:
                push=None
            if m==b'PUSH':
                push=(p,struct.unpack_from('<I',pe,p-0x400000+1)[0]) if int(n)==5 and pe[p-0x400000]==104 else None
            if k==b'call' and t==0x694c8c:
                need(push,'exit literal')
                roles['exit'].add(push[1]);roles['registration'].update((p,push[0]));roles['registration-owner'].add(o);exits+=1
            if m not in (b'PUSH',b'MOV',b'MOVSS'):
                push=None
            if k==b'call' and t==0x65a6a0:
                roles['method-creator-call'].add(p);roles['method-creator-owner'].add(o)
            if p in zones or end-1 in zones:
                for a in range(p,end):
                    if a in zones:
                        hit(p,'overlap',a);break
            if t in zones:
                hit(p,'target:'+k.decode()+(':'+why.decode() if why else ''),t)
            fall=k in linear or (k==b'branch' and m!=b'JMP')
            if end in zones and (fall or m==b'CALL'):
                hit(p,'resume' if m==b'CALL' else 'fallthrough',end)
            g.tally[k]+=1
            if k==b'stop':
                g.stops[p]=why.decode()
                if m==b'CALL' and t:
                    g.stopped_calls[t]+=1
                    if why.startswith(b'import-noreturn:'):
                        roles['noreturn'].add(t)
                if why.startswith((b'import:',b'import-value:')):
                    sym=why.rsplit(b'!',1)[-1]
                    if sym in (b'CreateMutexA',b'CreateSemaphoreA'):
                        roles['refused-creator'].add(p)
                    if sym in (b'_beginthreadex',b'CreateThread'):
                        roles['refused-thread-creator'].add(p)
                if o and (m==b'CALL' or m.startswith(b'J')):
                    g.blocked.add(o)
            if p in policy:
                need(k==b'stop' and why.decode()==policy[p],'missing policy stop')
                roles['denied'].add(p)
                if t:
                    roles['denied-target'].add(t)
            if k in extra:
                g.effects[i]=k.decode()
                roles[k.decode()].add(p)
            if o:
                if k==b'ret':
                    g.ret.add(i)
                elif k in (b'call',b'initializer'):
                    need(edges[p][:2]==(t,end),'edge projection')
                    roles['resume'].add(end);g.calls.add(i);ends[i]=end
                    g.caller_counts[t]+=1
                    if k==b'initializer':
                        g.init=i
                        need(p==0x694d78,'C initializer')
                    jumps.append((i,t,True))
                elif k==b'branch':
                    jumps.append((i,t,m==b'JMP'))
                elif k not in linear and k not in (b'stop',b'switch'):
                    raise ValueError('unknown old kind')
            elif k==b'call' or k==b'initializer':
                raise ValueError('unowned call')
            if m==b'RDTSC':roles['timestamp'].add(p)
            last,old=end,o
    need(len(g.calls)==len(edges) and len(g.address)==1422698 and exits==1084,'site totals')
    need(roles['denied']==policy.keys() and len(roles['denied-target'])==26,'gated callees')
    g.second=g.label(0x6958aa)
    for i,t,external in jumps:
        o=g.owner[i];d=g.label(t)
        if i in g.calls:
            need(g.owner[d]==t and g.address[g.resume[i]]==ends[i],'missing target or own caller resume')
        if d and (o==g.owner[d] or (external and g.owner[d]==t)):
            if o!=g.owner[d]:
                g.owner_edges[o].setdefault(g.owner[d],g.address[i])
            g.forks(i,(g.label(0x694ec8) if i==g.init else d,))
    for pc,(owner,cmp,ja,default,vec) in tables.items():
        i=g.label(pc);targets=tuple(map(g.label,vec)); ix=g.label(ja)
        need(g.resume[g.label(cmp)]==ix and g.resume[ix]==i and g.dest[ix]==(g.label(default),) and g.stops[default]=='indirect-or-local-branch','switch/default')
        need(not g.resume[i] and all(g.owner[t]==owner for t in (i,*targets)),'switch island')
        for dest in vec:
            if dest in zones:
                hit(pc,'switch',dest)
        g.forks(i,targets)
    for kind in ('installer','creator','handler'):
        roles[kind+'-owner'].update(g.owner[g.label(p)] for p in roles[kind] if g.owner[g.label(p)])
    need(len(roles['installer-owner'])==6866 and len(roles['method-creator-call'])==136 and len(roles['creator'])==21,'creator/installer totals')
    need(g.stops[0x694da1]=='offline:crt.constructor_dispatch','C++ constructor dispatch changed')
    return g
