"""Invented metadata-only controls, no guest execution or expression evaluation."""
import argparse
from copy import deepcopy
from io import BytesIO
from pathlib import Path
import sys
from types import SimpleNamespace as NS

sys.path.insert(0, str(Path(__file__).resolve().parent))
import leaf_gate as g

failures = []


def rejects(label, fn, *args):
    try:
        fn(*args)
    except ValueError as exc:
        failures.append([label,str(exc)]); return
    raise AssertionError('unexpected acceptance: '+label)


A,B,P = 0x600000,0x600010,0x700000
cells = {A:(0x900000,0x900000,0x900008), B:(0x900004,0x900000,0x900008)}
roots = g.HEADER + b'0x600000\t0x600004\t0x900000\t0x900000\t0x900008\n0x600010\t0x600011\t0x900004\t0x900000\t0x900008\n'
rows = {A:(2,2,'JZ','branch',A+3,''), A+2:(1,1,'MOV','native',0,''),
        A+3:(1,3,'RET','ret',0,''), B:(1,3,'RET','ret',0,'')}
prior = ('00700000','prior','0','DEFAULT','1','00700000-00700000')
fresh = ('00600000','fresh','0','DEFAULT','4','00600000-00600003')
second = ('00600010','second','0','DEFAULT','1','00600010-00600010')


def fixture(owners):
    owner_a = A if A in owners else 0; owner_b = B if B in owners else 0
    blocks = [(A,A+4,owner_a),(B,B+1,owner_b),(P,P+1,P)]
    lines = g.w.SITE_HEADER.encode()
    for pc,(width,n,form,kind,t,reason) in (rows|{P:(1,3,'RET','ret',0,'')}).items():
        o = owner_a if pc<B else owner_b if pc==B else P
        lines += f'{pc:#x}\t{width}\t{n}\t{hex(o) if o else ""}\t{form}\t{kind}\t{hex(t) if t else ""}\t{reason}\n'.encode()
    funcs = {P:prior}|({A:fresh} if owner_a else {})|({B:second} if owner_b else {})
    counts = {P:(1,3,0)}|({A:(3,6,0)} if owner_a else {})|({B:(1,3,0)} if owner_b else {})
    program = NS(blocks=blocks,storage='storage',suffix='entry',edges={})
    ledger = NS(func=funcs,program=program,services={},counts=counts,operations=b'op\n',trailer=b'edges,entry',
                pins=dict.fromkeys((*g.w.FIXED,'sources.cmake','services.tsv'),'fixed'),sites=lines,
                stats=dict(functions=len(funcs),orphan_instructions=4-(3 if owner_a else 0)-(1 if owner_b else 0),blocks=3))
    def stream():
        src = BytesIO(ledger.sites); assert src.readline() == g.w.SITE_HEADER.encode(); return src
    ledger.lines = stream; ledger.load = lambda _: b'fixed'; ledger.pins['sites.tsv'] = g.sha(lines)
    ledger.function_bytes = ((g.w.FUNCTIONS+'\tinstructions\tops\tstops\n') + ''.join(
        '\t'.join((*row,*map(str,counts[pc])))+'\n' for pc,row in funcs.items())).encode()
    return ledger


def main():
    spans = g.manifest(roots,cells)
    for title, changed in [('wrong tuple', roots.replace(b'0x900000\t0x900000',b'0x900004\t0x900000',1)),
                           ('missing LF',roots[:-1]), ('noncanonical',roots.replace(b'0x600004',b'0x0600004')),
                           ('overlap',roots.replace(b'0x600004',b'0x600011')), ('extra column',roots+b'\t\n')]:
        rejects(title,g.manifest,changed,cells)
    pe = NS(raw=b'X'+A.to_bytes(4,'little')+B.to_bytes(4,'little')+b'Z'+(A+2).to_bytes(4,'little')+A.to_bytes(4,'little'),
            sections={'.rdata':(0x900000,8,1)})
    assert g.word_hazards(pe,spans,cells,g.w.lookup(spans)) == {A:[(10,A+2),(14,A)]}
    missing = deepcopy(pe); missing.raw = b'\xff'*9 + pe.raw[9:]
    rejects('missing selected cell',g.word_hazards,missing,spans,cells,g.w.lookup(spans))
    assert not g.closed_leaf(A,A+4,rows)
    cases = [('internal call',A,(2,1,'CALL','call',B,''),'stopped-or-special-site'),
             ('external branch',A,(2,2,'JZ','branch',P,''),'outgoing-or-nonstart'),
             ('interior byte',A,(2,2,'JZ','branch',A+1,''),'outgoing-or-nonstart'),
             ('cycle',A,(2,2,'JZ','branch',A,''),'cyclic-graph'),
             ('dead suffix',A,(2,2,'JMP','branch',A+3,''),'unreachable-listing'),
             ('computed',A,(2,2,'JMP','branch',0,''),'computed-or-unknown-branch'),
             ('unclassified RET',A+3,(1,3,'RETF','ret',0,''),'ambiguous-return'),
             ('effect',A+2,(1,1,'MOV','service',0,''),'stopped-or-special-site'),
             ('stop',A+2,(1,1,'MOV','stop',0,'hold'),'stopped-or-special-site'),
             ('unsupported transfer',A+2,(1,1,'CALL','native',0,''),'unexpected-control-or-timing'),
             ('partial',A+3,(2,3,'RET','ret',0,''),'partial-instruction')]
    for label,pc,row,error in cases:
        assert error in g.closed_leaf(A,A+4,rows|{pc:row}), label
    assert 'gap-or-nonstart' in g.closed_leaf(A,A+4,{k:r for k,r in rows.items() if k!=A+2})

    old=fixture(set()); pos = 0
    for accepted in (set(),{A},{B},{A,B}):
        new = fixture(accepted)
        facts,changes,calls,counts = g.w.accepted_plan(old,new.func,spans,rows)
        assert calls == {}
        raw = b''.join(f'{pc:#x}\t{rows[pc][0]}\t{o:#x}\n'.encode() for pc,o in ((A,A),(A+2,A),(A+3,A),(B,B)) if o in accepted)
        assert facts['expected_owner_delta_sha256'] == g.sha(g.DELTA+raw)
        assert facts['added_entries'] == list(map(hex, sorted(accepted))) and facts['skipped_entries'] == list(map(hex,sorted(spans.keys()-accepted)))
        g.compare_candidate(old,new,changes,facts,counts); pos+=1

    new=fixture({A}); facts,changes,_,counts = g.w.accepted_plan(old,new.func,spans,rows)
    pins=dict(old='1'*64,new='2'*64,sites=old.pins['sites.tsv'],proposed=g.sha(roots),confidence='3'*64,baseline_functions='4'*64)
    receipt=dict(status='PASS_OWNER_METADATA_ONLY',authorization='none',sha256=pins,baseline_layout_sha256=g.LAYOUT,listed_sites=5,**facts)
    g.verify_receipt(receipt,facts,pins,5)
    for k,v in [('added_entries',[]),('skipped_entries',[]),('added_body_bytes',3),('added_bounds_exclusive',{}),('added_sites',False),
                ('expected_owner_delta_sha256',g.sha(g.DELTA)),('authorization','call'),('unexpected','grant'),('sha256',pins|{'sites':new.pins['sites.tsv']})]:
        rejects('receipt '+k,g.verify_receipt,receipt|{k:v},facts,pins,5)
    for label,needle,replacement in [('skip-owned',b'0x600010\t1\t3\t\t',b'0x600010\t1\t3\t0x600010\t'),
           ('lost owner',b'0x600003\t1\t3\t0x600000',b'0x600003\t1\t3\t'),('changed reason',b'\tMOV\tnative\t\t\n',b'\tMOV\tnative\t\tnew\n'),
           ('changed transfer',b'\tbranch\t0x600003',b'\tbranch\t0x700000'),('active callback',b'\tMOV\tnative',b'\tMOV\tinvoke'),
           ('outside width',b'0x700000\t1\t3',b'0x700000\t2\t3')]:
        bad=fixture({A}); assert needle in bad.sites; bad.sites=bad.sites.replace(needle,replacement)
        rejects(label,g.compare_candidate,old,bad,changes,facts,counts)
    for label,edit in [('service',lambda n:n.services.update({A:('synthetic','fixture!target')})),
                      ('call',lambda n:n.program.edges.update({A:(P,A+2,'')})),
                      ('frame',lambda n:n.program.edges.update({P:(A,B,',FrameAction::open,1,0x1,0x2')})),
                      ('entry',lambda n:setattr(n.program,'suffix','another')),
                      ('policy table',lambda n:setattr(n.program,'storage','another')),
                      ('trailer bytes',lambda n:setattr(n,'trailer',b'rewritten')),
                      ('unlisted bytes',lambda n:n.pins.update({'unlisted.bin':'changed'})),
                      ('operation symbols',lambda n:setattr(n,'operations',b'new')),
                      ('block prefix hole',lambda n:n.program.blocks.__setitem__(0,(A+1,A+4,A))),
                      ('spurious block split',lambda n:n.program.blocks.__setitem__(slice(0,1),[(A,A+2,A),(A+2,A+4,A)])),
                      ('trailing block padding',lambda n:n.program.blocks.__setitem__(0,(A,A+5,A))),
                      ('old totals',lambda n:n.counts.update({P:(1,4,0)})),
                      ('old row bytes',lambda n:setattr(n,'function_bytes',n.function_bytes.replace(b'prior\t0',b'prior\t00'))),
                      ('orphan count',lambda n:n.stats.update(orphan_instructions=4))]:
        bad=fixture({A}); edit(bad); rejects(label,g.compare_candidate,old,bad,changes,facts,counts)
    bad=fixture(set()); bad.sites=bad.sites.replace(b'\tMOV\tnative\t\t\n',b'\tMOV\tstop\t\tx\n'); bad.pins['sites.tsv']=g.sha(bad.sites)
    rejects('unpinned successor',g.compare_later,old,bad,old.pins['sites.tsv'],spans)
    rejects('successor drift in leaf',g.compare_later,old,bad,bad.pins['sites.tsv'],spans)
    g.compare_later(old,bad,bad.pins['sites.tsv'],{B:B+1})
    frame=fixture(set()); frame.program.edges={P:(A,B,',FrameAction::close,1,0x1,0x2')}
    rejects('successor frame injection',g.compare_later,old,frame,frame.pins['sites.tsv'],spans)
    # Additional origin records are literal labels; none is evaluated as a guest instruction.
    # Positive: the two typed origins of an explicitly internal branch and terminal are allowed.
    raw=b'\x74\x01\x90\xc3'; image=NS(raw=raw,sections={'.text':(A,len(raw),0)}); program=NS(owner=lambda _:P)
    compact=lambda data:(g.json.dumps(data,separators=(',',':')).encode()+b'\n')
    listing = [compact([A,2,'JZ',[['CBRANCH',None,[['ram',A+3,4],['register',518,1]]]]]),
               compact([A+2,1,'MOV',[['COPY',['register',0,4],[['register',4,4]]]]]),
               compact([A+3,1,'RET',[['LOAD',g.geom.IP,[g.geom.SPACE,g.geom.SP]],
                    ['INT_ADD',g.geom.SP,[g.geom.SP,['const',4,4]]],['RETURN',None,[g.geom.IP]]]])]
    site_rows={k:v for k,v in rows.items() if k!=B}; site_rows[A]=(2,1,'JZ','branch',A+3,'')
    typed,n = g.typed_records(listing,{A:A+4},site_rows,program,image,False); assert not typed and n == 3
    incoming=compact([P,1,'fixture',[['CBRANCH',None,[['ram',A+3,4],['const',1,1]]]]])
    dataref=compact([P+1,1,'fixture',[['COPY',['ram',A+2,4],[['const',A,4]]]]])
    typed,_=g.typed_records(listing+[incoming,dataref],{A:A+4},site_rows,program,image,False)
    assert typed == {A:{'typed-external-transfer','typed-address-operand'}}
    badrows=site_rows|{A+3:(1,1,'RET','ret',0,'')}
    rejects('truncated typed terminal',g.typed_records,listing,{A:A+4},badrows,program,image,False)
    print(f'PASS synthetic metadata: {pos} accepted subsets; {len(cases)+1} closed-graph negatives; {len(failures)} refused mutations; authorization none')


def cross_model(digest):
    peer=g.authored('_map_delta_peer',Path(__file__).resolve().parents[1]/'MapDelta/verify_delta.py',digest)
    old=fixture(set()); spans=g.manifest(roots,cells)
    def table(header, lines):
        return header+b'\n'+b''.join(('\t'.join(row)+'\n').encode('ascii') for row in lines)
    source=table(peer.SOURCE, [('2-repeated-store',hex(a),*map(hex,v),'2',hex(P),hex(P),'2','0','') for a,v in cells.items()])
    oldmap=table(peer.FUNCTIONS,[prior]); gen=table(peer.GENERATED,[(*prior,'1','3','0')]); sites=old.sites.replace(b'0x700000\tRET\tret',b'0x700000\tMOV\tnative')
    layout=g.sha(g.DELTA+b'0x600000\t2\t\n0x600002\t1\t\n0x600003\t1\t\n0x600010\t1\t\n0x700000\t1\t0x700000\n')
    def compare(*,owners,proposed=roots,ledger=sites):
        raw=dict(old=oldmap,baseline_functions=gen,sites=ledger,confidence=source,proposed=proposed,new=owners)
        pins={k:g.sha(v) for k,v in raw.items()}
        return peer.verify(*(BytesIO(v) for v in raw.values()),pins=pins,layout_sha=layout),pins
    for accepted in (set(),{A},{B},{A,B}):
        candidate=fixture(accepted); owners=table(peer.FUNCTIONS,candidate.func.values())
        receipt,pins=compare(owners=owners)
        facts,*_=g.w.accepted_plan(old,candidate.func,spans,rows)
        g.verify_receipt(receipt,facts,pins,5,layout_pin=layout)
    candidate=fixture({A}); owners=table(peer.FUNCTIONS,candidate.func.values())
    receipt,pins=compare(owners=owners); facts,*_=g.w.accepted_plan(old,candidate.func,spans,rows)
    # Same invented inputs, deliberately violating whole-body geometry, identity and ownership.
    checks=[('wrong cell',dict(owners=owners,proposed=roots.replace(b'0x900004',b'0x900000')),'no exact W13'),
            ('bad accepted owner range',dict(owners=owners.replace(b'00600000-00600003',b'00600000-00600002')),'exact extent'),
            ('changed old name',dict(owners=owners.replace(b'\tprior\t',b'\tdrift\t')),'changed, reordered'),
            ('internal nonstart',dict(owners=owners,ledger=sites.replace(b'\tbranch\t0x600003',b'\tbranch\t0x600001')),'non-start target'),
            ('unsafe skipped CALL',dict(owners=owners,ledger=sites.replace(b'0x600010\t1\t3\t\tRET\tret',b'0x600010\t1\t3\t\tCALL\tcall')),'not a native'),
            ('incoming from skipped',dict(owners=owners,ledger=sites.replace(b'0x600010\t1\t3\t\tRET\tret\t\t',b'0x600010\t1\t3\t\tJMP\tbranch\t0x600002\t')),'exterior arrival')]
    for title,kwargs,message in checks:
        try:
            compare(**kwargs)
        except peer.Refused as exc:
            assert message in str(exc), (title,str(exc))
        else:
            raise AssertionError('MapDelta accepted: '+title)
    for title,k,v in [('unreviewed subset','skipped_entries',[]),('stale bytes','expected_owner_delta_sha256',g.sha(g.DELTA)),('wrong proposal','sha256',pins|{'proposed':'0'*64})]:
        try:
            g.verify_receipt(receipt|{k:v},facts,pins,5,layout_pin=layout)
        except ValueError as exc:
            assert k in str(exc), (title,exc)
        else:
            raise AssertionError('LeafSafety accepted a stale receipt: '+title)
    print(f'CHECK MapDelta OK: four accepted subsets, {len(checks)} peer refusals and three stale receipts; one-of-two delta {receipt["expected_owner_delta_sha256"]}')


if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--map-delta-sha256',help='also compare these fixtures with this pinned, authored sibling verifier')
    args=parser.parse_args(); main()
    if args.map_delta_sha256:
        cross_model(args.map_delta_sha256)
