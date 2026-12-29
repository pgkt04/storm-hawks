"""Finite graph of signed labels. No instruction or expression evaluation."""
from array import array
from collections import defaultdict
import hashlib
import io
from physical import need

C=(0x694ec8,0x6958aa)
INIT=0x694d78


def digest(values):
    h=hashlib.sha256()
    for p in sorted(values):h.update(f'{p:#x}\n'.encode())
    return {'n':len(values),'sha256':h.hexdigest()}


class Labels:
    def __init__(self,raw,intervals,selected,blocks,switches):
        self.base=blocks[0][0]; length=blocks[-1][1]-self.base+1
        own=array('I',[0])*length;self.own=own
        self.seq=bytearray(length);self.prev=bytearray(length)
        self.goto={};self.call={};self.pred=defaultdict(list);self.returns=[]
        delta={pc:e for e in selected for a,z in intervals[e] for pc in range(a,z)}
        src=io.BytesIO(raw);src.readline();previous=None
        for row in src:
            address,size,ops,owner,op,k,t,reason=row[:-1].split(b'\t');pc=int(address,16);x=pc-self.base;o=int(owner,16) if owner else delta.get(pc,0); n=int(size)
            own[x]=o
            if previous:
                at,amount,issuer=previous
                if pc==at+amount and issuer==o:self.seq[at-self.base]=self.prev[x]=amount
                previous=None
            if not o:continue
            if pc in delta and reason==b'call-unowned-resume':k=b'call'
            if k in (b'call',b'initializer'):
                ordinary=int(t,16);deps=(ordinary,) if k==b'call' else C
                self.call[pc]=(deps,pc+n);previous=(pc,n,o)
            elif k==b'branch':
                self.goto[pc]=(int(t,16),)
                if op!=b'JMP':previous=(pc,n,o)
            elif k==b'switch':self.goto[pc]=switches[pc]
            elif k==b'ret':self.returns.append(pc)
            elif k in (b'native',b'data',b'service',b'bind',b'invoke'):previous=(pc,n,o)
            else:need(k==b'stop','unclassified graph label')
        for p,ds in list(self.goto.items()):
            o=own[p-self.base];admit=tuple(d for d in ds if self.base<=d<self.base+length and own[d-self.base] and (own[d-self.base]==o or own[d-self.base]==d))
            self.goto[p]=admit
            for d in admit:self.pred[d].append(p)
        for p,(deps,resume) in self.call.items():
            need(self.seq[p-self.base] and own[p-self.base]==own[resume-self.base] and all(own[d-self.base]==d for d in deps),'unowned call or continuation')
            for d in deps:self.pred[d].append(p)

    def may_return(self):
        base=self.base;yes=bytearray(len(self.own));stack=list(self.returns)
        # Every callee AND its continuation must return before a call label
        # can return. Branches are alternatives. Cycles need a real RET seed.
        while stack:
            p=stack.pop();i=p-base
            if yes[i]:continue
            yes[i]=1
            for s in self.pred.get(p,()):
                if s in self.call:
                    ds,resume=self.call[s]
                    if not yes[resume-base] or not all(yes[d-base] for d in ds):continue
                stack.append(s)
            n=self.prev[i]
            if n:
                s=p-n
                if s not in self.call or all(yes[d-base] for d in self.call[s][0]):stack.append(s)
        return yes

    def reachable(self,seeds,returns):
        seen=set();queue=list(seeds);base=self.base
        while queue:
            p=queue.pop()
            if p in seen:continue
            seen.add(p);i=p-base
            if p in self.call:
                ds,resume=self.call[p]
                for d in ds:
                    queue.append(d)
                    if returns is not None and not returns[d-base]:break
                else:queue.append(resume)
            else:
                queue.extend(self.goto.get(p,()))
                if self.seq[i]:queue.append(p+self.seq[i])
        return seen


def prove(raw,intervals,selected,blocks,switches,roots):
    body={p for e in selected for a,z in intervals[e] for p in range(a,z)}
    def view(selected):
        graph=Labels(raw,intervals,selected,blocks,switches);ret=graph.may_return();summary={}; matched_calls={}
        for key,group in roots.items():
            summary[key]={}
            for mode,gate in [('liberal',None),('return_gated',ret)]:
                seen=graph.reachable(group,gate);need(not seen&body,'prior root reaches candidate');summary[key][mode]=digest(seen)
        for e in sorted(selected):
            reachable=graph.reachable([e],ret);all_new={p for p in graph.call if any(a<=p<z for a,z in intervals[e])}; matched_calls[hex(e)]=[{'site':hex(p),'callee':hex(graph.call[p][0][0]),'resume':hex(graph.call[p][1]),'source_reached':p in reachable,'callee_has_return':all(bool(ret[d-graph.base]) for d in graph.call[p][0])} for p in sorted(all_new)]
        return ret,summary,matched_calls,graph.base
    old,starts,_,base=view(frozenset());new,ends,cs,_=view(selected) if selected else (old,starts,{},base)
    need(starts==ends,'previous root closure delta');gains=[p for p in body if new[p-base] and not old[p-base]]
    for p in gains:new[p-base]=0
    need(old==new,'changed may-return outside approved body')
    return {'old_may_return':sum(old),'projected_may_return':sum(old)+len(gains),'on_only_approved_labels':list(map(hex,sorted(gains))),'root_closures_unchanged':starts,'isolated_outgoing_calls':cs}
