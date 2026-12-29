"""Invented descriptor comparisons only. No machine, guest operations, emulation, allocator, or grant."""
from dataclasses import dataclass, replace
import json


@dataclass(frozen=True)
class Receipt:
    issuer: str
    ram: str
    epoch: int
    producer: str
    retired: bool
    budget: int
    calls: int
    depth: int
    stack: int
    origin: int
    size: int


@dataclass(frozen=True)
class Frame:
    owner: str
    site: str
    target: str
    resume: str
    slot: int
    word: str
    ordinary: bool = True


@dataclass(frozen=True)
class Envelope:
    consumer: str
    issuer: str
    ram: str
    epoch: int
    budget: int
    calls: int
    depth: int
    stack: int
    stack_range: tuple
    argument: int
    receiver: int
    saved_receiver: int
    saved_base: int
    ancestor_base: int
    member: int
    zero: int
    result: int
    published: int
    family: str
    live_origin: int
    live_extent: int
    fields: tuple
    inner: Frame
    outer: Frame


@dataclass(frozen=True)
class Form:
    producer: str
    consumer: str
    count: int
    extent: int
    member_offset: int
    submember_offset: int
    publication_offset: int
    inner_slot: int
    outer_slot: int
    store_width: int
    address_limit: int
    image_range: tuple
    expected_fields: tuple
    # Each row is one inseparable declaration, never three independent sets.
    edges: tuple


def span(start,n,limit):
    return n>0 and 0<=start<limit and n<=limit-start


def disjoint(a,b):
    return a[1]<=b[0] or b[1]<=a[0]


def receipt_ok(form,r,e):
    return (r is not None and r.retired and (r.producer,e.consumer)==(form.producer,form.consumer) and
            (r.issuer,r.ram,r.epoch,r.calls,r.depth,r.stack,r.origin,r.size)==
            (e.issuer,e.ram,e.epoch,e.calls,e.depth,e.stack,e.result,e.live_extent) and
            e.budget>=0 and r.budget>=form.count and e.budget==r.budget-form.count)


def operands_ok(form,e):
    # Compare observed descriptors and complete half-open ranges. This is not a snapshot read,
    # decoded instruction, operation model, register convention, or a proposed runtime API.
    i,o=e.inner,e.outer
    if not (i.ordinary and o.ordinary and e.depth>=2 and i.word==i.resume and o.word==o.resume and
            i.slot==e.stack+form.inner_slot and o.slot==e.stack+form.outer_slot and
            (o.owner,o.site,o.target,o.resume,i.owner,i.site,i.target,i.resume,e.saved_base) in form.edges):return False
    lo,hi=e.stack_range; a,b=form.image_range; n=form.store_width
    if not (0<=lo<hi<=form.address_limit and 0<=a<b<=form.address_limit and
            lo<=e.stack-n and o.slot+n<=hi and e.stack%n==0 and disjoint(e.stack_range,form.image_range)):return False
    field=e.receiver+form.publication_offset
    if not (e.saved_base==e.ancestor_base and e.saved_base+form.member_offset==e.receiver==e.saved_receiver and
            e.member==e.receiver+form.submember_offset and e.zero==0 and
            a<=e.saved_base and field+n<=b and span(field,n,form.address_limit) and
            disjoint((e.stack,e.stack+n),(field,field+n))):return False
    return (e.argument==form.extent and e.result==e.published==e.live_origin and e.family=='scalar' and
            e.live_extent==form.extent and e.result>0 and span(e.result,e.live_extent,form.address_limit) and
            disjoint((e.result,e.result+e.live_extent),e.stack_range) and
            disjoint((e.result,e.result+e.live_extent),form.image_range) and e.fields==form.expected_fields)


def controls():
    # The toy uses 16-bit addresses, a seven-row interval, 3-byte sites and owners without real VAs.
    # Size and all offsets, addresses, values, row counts and identities are invented.
    bind=('R','r.call','W','r.after','W','w.call','C','w.after',0xa100)
    other=('R2','r2.call','W2','r2.after','W2','w2.call','C','w2.after',0xa500)
    fields=((0,2,0x7135),(3,1,7),(6,2,0x1122))
    f=Form('alpha','beta',7,19,12,5,9,10,24,2,1<<16,(0xa000,0xa800),fields,(bind,other))
    i=Frame('W','w.call','C','w.after',0x110a,'w.after'); o=Frame('R','r.call','W','r.after',0x1118,'r.after')
    r=Receipt('machine-A','ram-A',9,'alpha',True,85,33,3,0x1100,0xd100,19)
    e=Envelope('beta','machine-A','ram-A',9,78,33,3,0x1100,(0x1000,0x1800),19,0xa10c,0xa10c,0xa100,0xa100,0xa111,0,0xd100,0xd100,'scalar',0xd100,19,fields,i,o)
    if not (receipt_ok(f,r,e) and operands_ok(f,e)):raise ValueError('nominal invented inputs')
    rejected=[]
    def no(name,accepted):
        if accepted:raise ValueError('accepted '+name)
        rejected.append(name)
    no('missing-retired-receipt',receipt_ok(f,None,e))
    for k,v in {'issuer':'machine-B','ram':'ram-B','epoch':10,'producer':'other','retired':False,'budget':86,'calls':34,'depth':4,'stack':0x1120,'origin':0xd180,'size':18}.items():
        no('receipt-'+k,receipt_ok(f,replace(r,**{k:v}),e))
    no('credit-underflow',receipt_ok(f,replace(r,budget=2),replace(e,budget=-5)))
    no('shorter-structural-arm',receipt_ok(f,r,replace(e,budget=81)))
    no('wrong-consumer',receipt_ok(f,r,replace(e,consumer='gamma')))
    for k,v in {'depth':1,'stack':0x1102,'stack_range':(0xa000,0xa300),'argument':0x114,'receiver':0x1100,'saved_receiver':0xa100,'saved_base':0xa500,'ancestor_base':0xa500,'member':0xa112,'zero':1,'result':0xd102,'published':0,'family':'array','live_origin':0xd102,'live_extent':20,'fields':((0,2,0x7135),(3,2,7),(6,2,0x1122))}.items():
        no('operand-'+k,operands_ok(f,replace(e,**{k:v})))
    no('genuine-receipt-bad-publication',receipt_ok(f,r,replace(e,published=0xd120)) and operands_ok(f,replace(e,published=0xd120)))
    no('right-operands-stale-epoch',operands_ok(f,e) and receipt_ok(f,replace(r,epoch=8),e))
    no('unrelated-live-allocation-same-size',receipt_ok(f,r,replace(e,result=0xd200,published=0xd200,live_origin=0xd200)))
    no('wrapped-field',operands_ok(replace(f,publication_offset=1<<16),e))
    no('stack-domain-not-disjoint',operands_ok(replace(f,image_range=(0x1000,0xb000)),e))
    for what in ('inner','outer'):
        frame=getattr(e,what)
        for k,v in {'owner':'other','site':'other','target':'other','resume':'other','slot':frame.slot+2,'word':'other','ordinary':False}.items():
            no(what+'-'+k,operands_ok(f,replace(e,**{what:replace(frame,**{k:v})})))
    no('split-membership-mixes-live-frames',operands_ok(f,replace(e,outer=Frame('R2','r2.call','W2','r2.after',o.slot,'r2.after'))))
    no('cross-pairing-valid-data',operands_ok(f,replace(e,saved_base=0xa500,ancestor_base=0xa500,receiver=0xa50c,saved_receiver=0xa50c,member=0xa511)))
    for name,maybe in [('same',(100,104)),('one-byte-left',(97,101)),('one-byte-right',(103,107))]:
        no('overlap-'+name,disjoint((100,104),maybe))
    no('nonwrapping-store',span((1<<16)-1,2,1<<16))
    if not (disjoint((100,104),(104,108)) and disjoint((96,100),(100,104)) and span((1<<16)-2,2,1<<16)):
        raise ValueError('half-open boundary')
    return {'positive':'matching invented descriptors and touching extents; no heap, matching or activation performed on game state', 'negative_count':len(rejected),'negative':rejected}

if __name__=='__main__': print(json.dumps(controls(),sort_keys=True))
