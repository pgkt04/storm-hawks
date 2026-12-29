"""Synthetic structure-only controls. No external packet, source or PE reads."""
from pathlib import Path
import json
import sys
sys.path.insert(0, str(Path(__file__).resolve().parent))
import shape as s


rejected = []


def reject(name, fn, *args):
    try:
        fn(*args)
    except ValueError:
        rejected.append(name)
    else:
        raise AssertionError('accepted '+name)


def line(x):
    return s.canonical(x)+b'\n'


def checks():
    e = s.FIRST + 0xf00
    image = bytes(e-s.BASE) + b'WXYZ'
    space, reg, dot = ['space','ram',0], ['register',8,4], ['unique',120,4]
    load, store = ['LOAD',dot,[space,reg]], ['STORE',None,[space,reg,dot]]
    ops = [load, store]
    r1, r2 = [e,1,'ONE',ops], [e+3,1,'TWO',ops]
    packet = lambda r,h: [e,r,'0404',h]
    one, two = line(packet(r1,'57')), line(packet(r2,'5a'))
    limits = {e:e+4}
    group = s.records(one+two,limits,image)[e]
    s.need(group == [(r1,b'\x04\x04'),(r2,b'\x04\x04')], 'synthetic typed join')
    for title, data in [('reverse',two+one), ('intersection',one+one), ('CRLF',one.replace(b'\n', b'\r\n')),
                        ('wrong origin',line(packet(r1,'58'))), ('uppercase',line(packet(r2,'5A'))),
                        ('off-window',line(packet([e+4,1,'TWO',ops],''))), ('padded JSON',b' '+one),
                        ('bool size',line(packet([e,True,'ONE',ops],'57'))), ('bool owner',line([True,r1,'0404','57'])),
                        ('rogue packet field',line(packet(r1,'57')+[None]))]:
        reject(title,s.records,data,limits,image)
    for title,changed,side in [
        ('selector missing',ops,'04'), ('selector surplus',ops,'040404'), ('wrong sidecar width',ops,'0804'),
        ('zero width',ops,'0400'), ('selector whitespace',ops,'04 04'),
        ('invalid output',[['LOAD',space,[space,reg]]],'04'), ('STORE output',[['STORE',reg,[space,reg,dot]]],'04'),
        ('LOAD output absent',[['LOAD',None,[space,reg]]],'04'), ('wrong selector token',[['LOAD',dot,[['space','rom',0],reg]]],'04'),
        ('boolean offset',[['LOAD',dot,[['space','ram',False],reg]]],'04'), ('buried selector',[['COPY',reg,[space]]],''),
        ('extra ordinary operand',[['COPY',reg,[dot,dot]]],''), ('exchanged operands',[['LOAD',dot,[reg,space]]],'04'),
        ('selector as STORE value',[['STORE',None,[space,reg,space]]],'04'), ('zero varnode',[['COPY',dot,[['register',1,0]]]],''),
        ('unknown operation',[['EXTRA',reg,[dot]]],''), ('constant destination',[['COPY',['const',0,4],[dot]]],'')]:
        reject(title,s.typed,[e,1,'FAKE',changed],side)
    spans = [(e,e+1),(e+3,e+4)]
    body = dict(ranges=spans,complete=True,contained=True)
    clip = dict(body,complete=False,contained=False)
    s.need(s.geometry(e,e+4,body,group)==(spans,[]),'positive two islands')
    s.need(s.geometry(e,e+2,clip,group[:1])==(spans,spans[1:]),'positive external island')
    for title,limit,meta,g in [
        ('missing complete island',e+4,body,group[:1]), ('unexplained missing suffix',e+4,clip,group[:1]),
        ('fake hold',e+4,clip,group), ('integer flag',e+4,dict(body,complete=1),group),
        ('partial crossing',e+2,dict(clip,ranges=[(e,e+3)]),group[:1]),
        ('joined interior hole',e+4,dict(body,ranges=[(e,e+4)]),group),
        ('injected island',e+4,dict(body,ranges=spans[:1]),group), ('displaced entry',e+4,body,group[1:]),
        ('empty receipt',e+4,body,[]), ('unknown body field',e+4,dict(body,grant=True),group)]:
        reject(title,s.geometry,e,limit,meta,g)
    s.need(s.subtract([(e,e+5)],spans)==[(e+1,e+3),(e+4,e+5)],'preserve interior hole')
    reject('grant bridges gap',s.subtract,spans,[(e,e+4)])
    reject('grant overlap',s.subtract,[(e,e+6)],[(e,e+2),(e+1,e+4)])
    owners = f'header\n{e:08x}\tunit\t0\tTEST\t2\t{s.spelling(spans)}\n'.encode()
    s.need(s.catalog_intersection(owners,{e:spans},{})=={e},'exact grant')
    reject('held owner',s.catalog_intersection,owners,{e:spans},{e:spans[1:]})
    reject('partial grant',s.catalog_intersection,owners,{e:spans[:1]}, {})
    other = f'header\n{e-1:08x}\tother\t0\tTEST\t2\t{e-1:08x}-{e:08x}\n'.encode()
    reject('foreign straddle',s.catalog_intersection,other,{e:spans}, {})
    reject('duplicate manifest key',s.distinct,[('linked',True),('linked',False)])
    post_checks(e,ops)


def post_checks(e,ops):
    # Two adjacent synthetic scopes and independent coordinate text. Recompute
    # file digests after mutations: structural rejects cannot rely on stale hashes.
    selected, source = [], ['#include "repe_cmpsb.hpp"']
    sites = s.HEADER.decode()
    locations = 'entry\tend\tpc\tline\n'
    for pc in [e,e+1]:
        selected.append((pc, pc+1, [pc,1,'CALL',ops]))
        source += [f'Transfer orphan_{pc:08x}([[maybe_unused]] Client& m,u32 pc) {{','switch(pc) {',f'case {pc:#x}:']
        locations += f'{pc:#x}\t{pc+1:#x}\t{pc:#x}\t{len(source)}\n'
        source += [f'// guest {pc:#x} size=1 ops=2 kind=stop',
                   f'return stop({pc:#x},"CALL","synthetic"); // '+s.canonical(ops).decode(),'}','}']
        sites += f'{pc:#x}\t1\t2\t\tCALL\tstop\t\tsynthetic\n'
    review = '\n'.join(source)+'\n'
    def check(code=review, table=sites, loc=locations, **edits):
        files = {'review.cpp':code.encode(), 'sites.tsv':table.encode(), 'locations.tsv':loc.encode()}
        manifest = dict(files={k:s.digest(v) for k,v in files.items()}, schema=1, scope='detached-source-only',
                        linked=False, runtime_authority=False, predecessor_index=s.INDEX, roster=s.ROSTER,
                        trial=s.PACKETS, owners=s.OWNERS, entries=2, rows=2, kinds={'stop':2}, stops={'synthetic':2}, kernels=0)
        manifest.update(edits)
        return s.post(selected,files,line(manifest))
    s.need(check()['blocks']==2,'positive adjacent scopes')
    for title,old,new in [('wrong marker','ops=2','ops=1'), ('extra case','switch(pc) {','switch(pc) {\ncase 0x13:'),
                          ('missing boundary','Transfer orphan_', 'Transfer fn_'), ('altered operands','"ram"','"other"'),
                          ('lost stop reason','"synthetic"','"none"'), ('extra hidden case','case ', 'case 2: case '),
                          ('added switch','switch(pc) {','switch(pc) {\nswitch(pc) {')]:
        reject(title,check,review.replace(old,new,1))
    for title,old,new in [('owner leak','\t\tCALL','\t0x10\tCALL'), ('fabricated target','stop\t\t','stop\t0x123\t'),
                          ('call permission','stop\t\tsynthetic','call\t\t'), ('wrong op count','\t2\t','\t3\t'),
                          ('empty reason','synthetic','')]:
        reject(title,check,review,sites.replace(old,new,1))
    for title,value in [('marker instead of case',locations.replace('\t4\n','\t5\n')), ('noncanonical line',locations.replace('\t4\n','\t04\n')),
                        ('missing coordinate',locations[:locations.rfind('\n',0,-1)+1]), ('wrong exclusive end',locations.replace(hex(e+1),hex(e+2),1)),
                        ('CRLF coordinates',locations.replace('\n','\r\n'))]:
        reject(title,check,review,sites,value)
    for key,value in [('linked',True), ('runtime_authority',0), ('schema',True), ('entries',1), ('kernels',1), ('grant',True)]:
        reject('manifest '+key,lambda:check(**{key:value}))


if __name__ == '__main__':
    checks()
    print(json.dumps(dict(negative_controls=len(rejected), rejected=rejected), indent=2))
