"""Small synthetic tests for package, build and authority comparisons. No source file is executed."""
from pathlib import Path
import json
import sys
from tempfile import TemporaryDirectory

sys.path.insert(0, str(Path(__file__).resolve().parent))
import verify as v


def main():
    refused = []
    def deny(label, f, why):
        try:
            f()
        except ValueError as exc:
            if why not in str(exc):
                raise AssertionError(label+': wrong refusal: '+str(exc)) from exc
            refused.append(label)
        else:
            raise AssertionError('accepted '+label)

    def check(ok, desc):
        if not ok:
            raise AssertionError(desc)

    # A tiny package with a real namespace split; same-count swaps must not pass.
    p = {k:v.sha(k.encode()) for k in ('generated/unit.cpp','tools/lift/CMakeLists.txt','tests/lift/a.inc')}
    payload = {k:v.sha(k.encode()) for k in ('query.py','frontiers.json','mixed/review.cpp','switches.tsv')}
    m = dict(files=p, live_clearance=False, scope='Private compile inputs only; no client launch or redistribution.',
             space='fixture', snapshot_index_sha256=v.W45)
    c = dict(files=payload, schema=1, linked_index=v.W45, source_manifest=v.MANIFEST, scope='static-source-review',
             runtime_authority=False, observed_gameplay=False)
    def assembled(c=c, m=m):
        return v.assembly(c, v.sha(json.dumps(c,sort_keys=True).encode()), m, p, 'fixture')[1]
    base = assembled(); changed = dict(payload, **{'query.py':v.sha(b'reader'), 'remaps.tsv':v.sha(b'literal table')})
    post = assembled(dict(c,files=changed)); result = v.delta(base,post)
    check(result == {'added':[v.REM], 'removed':[], 'changed':sorted((v.CAT,v.TOOL)), 'identical':len(base)-2},
          'positive delta')
    def project(reader, ledger):
        return v.projection(c,base,v.sha(reader),v.sha(ledger))[0]
    approved=project(b'reader',b'literal table')
    proposed_catalog=dict(c,files=changed)
    proposed_pin=v.sha((json.dumps(proposed_catalog,sort_keys=True,indent=2)+'\n').encode('ascii'))
    _,published=v.assembly(proposed_catalog,proposed_pin,m,p,'fixture')
    v.aligned(published,approved)
    for label,q,t in [('rehashed substituted tool',b'wrong',b'literal table'),
                      ('rehashed changed table',b'reader',b'other ordered words')]:
        # Both altered projects still pass a mere filename/role delta.
        changes=project(q,t); v.delta(base,changes)
        deny(label,lambda:v.aligned(changes,approved),'independently projected')
    for label,key,value in [('compiler unit', 'generated/unit.cpp',v.sha(b'changed')), ('root manifest',v.SRC,v.sha(b'copy')),
                            ('held source','review/mixed/review.cpp',v.sha(b'held changed')),
                            ('switch permission','review/switches.tsv',v.sha(b'new arm')),
                            ('graph','review/frontiers.json',v.sha(b'new graph')), ('stale reader',v.TOOL,base[v.TOOL]),
                            ('stale catalog',v.CAT,base[v.CAT]), ('compiler recipe','tools/lift/CMakeLists.txt',v.sha(b'relinked')),
                            ('extra bytecode','review/cache.pyc',v.sha(b'cache'))]:
        deny(label,lambda: v.delta(base,{**post,key:value}), 'wrong package delta')
    for key in [v.REM,v.SRC,'tests/lift/a.inc']:
        deny('missing '+key,lambda: v.delta(base,{k:d for k,d in post.items() if k!=key}), 'wrong package delta')
    swap=dict(post); swap['other/'+v.SRC]=swap.pop(v.SRC)
    deny('same-size manifest relocation',lambda:v.delta(base,swap), 'wrong package delta')
    for label,k,val in [('authority granted','runtime_authority',True),('number in boolean gate','runtime_authority',0),
                        ('schema true for 1','schema',True),('new authority field','clearance',False),
                        ('observed gameplay','observed_gameplay',True),('wrong linked parent','linked_index',v.sha(b'other'))]:
        deny(label,lambda: assembled(dict(c,**{k:val})), 'catalog schema')
    deny('manifest clearance',lambda:assembled(m=dict(m,live_clearance=True)), 'compiler authority')
    deny('manifest omits test input',lambda:assembled(m=dict(m,files={k:d for k,d in p.items() if not k.endswith('.inc')})),
         'complete snapshot compile plan')
    deny('duplicate receipt member',lambda:v.parse(b'{"different":{"a":1,"a":2}}'), 'duplicate key')
    deny('parent-directory payload alias',lambda:assembled(dict(c,files={**payload,'../q':v.sha(b'bad')})), 'noncanonical')
    deny('case aliases',lambda:assembled(dict(c,files={**payload,'Query.py':v.sha(b'alias')})),'case aliases')

    # All fixture files are plain inert text in this worker's own output directory, then removed.
    with TemporaryDirectory(dir=Path(__file__).resolve().parent) as scratch:
        root=Path(scratch)
        def populate(content):
            pins={}
            for name,raw in content.items():
                path=root/name; path.parent.mkdir(parents=True,exist_ok=True); path.write_bytes(raw)
                pins[name]=v.sha(raw)
            return pins
        gkey='generated/sources.cmake'; ckey='tools/lift/CMakeLists.txt'; main='tools/lift/whole/main.cpp'
        other='generated/unit.cpp'; header='generated/item.hpp'
        gen_recipe=b'set(WHOLE_SOURCES\n  "${CMAKE_CURRENT_LIST_DIR}/unit.cpp"\n)\n'
        fix_recipe=b'''include("${CLIENT_SOURCE}/sources.cmake")
add_executable(skyrace-offline whole/main.cpp ${WHOLE_SOURCES})
target_link_libraries(skyrace-offline PRIVATE lift)
target_include_directories(skyrace-offline PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/whole" "${CLIENT_SOURCE}")
target_include_directories(lift INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
'''
        synthetic={gkey:gen_recipe,ckey:fix_recipe,main:b'#include "item.hpp"\n',other:b'#include "item.hpp"\n',
                   header:b'// inert header example\n'}
        pins=populate(synthetic)
        info=v.linked_sources(root,pins)
        check(info['client_tus']==sorted([main,other]) and info['client_headers']==[header] and info['quoted_include_edges']==2,
              'positive compile closure')
        sizes=v.physical(root,pins); check(sizes=={k:len(b) for k,b in synthetic.items()},'positive physical closure')
        (root/'generated/spare.tsv').write_bytes(b'shadow')
        deny('undeclared file',lambda:v.physical(root,pins),'wrong directory membership'); (root/'generated/spare.tsv').unlink()
        (root/'extra').mkdir(); deny('empty unlisted directory',lambda:v.physical(root,pins),'wrong directory membership'); (root/'extra').rmdir()
        mutated=populate({other:b'replaced by other bytes'}); deny('unlisted content edit',lambda:v.physical(root,pins),'wrong physical bytes')
        deny('wrong external pin',lambda:v.pinned(root,other,pins[other]), 'digest mismatch')
        deny('live query source differs',lambda:v.measured(root,other,pins[other]), 'pinned input mismatch')
        check(v.measured(root,other,mutated[other])==len(b'replaced by other bytes'), 'positive external pin')
        populate({other:synthetic[other]})
        cases=[('detached unit in recipe',ckey,fix_recipe.replace(b'whole/main.cpp',b'../../review/mixed/review.cpp'),
                'unrecognized private target source'),
               ('extra generated unit',gkey,gen_recipe.replace(b'/unit.cpp',b'/detached.cpp'),'client compilation set'),
               ('duplicate unit',gkey,gen_recipe.replace(b'\n)\n',b'\n  "${CMAKE_CURRENT_LIST_DIR}/unit.cpp"\n)\n'),'client compilation set'),
               ('unbound project header',main,b'#include "absent.hpp"\n','unbound'),
               ('fixture reader named by linked code',main,b'const char* x="review/remaps.tsv";','literal review input'),
               ('nonliteral include',main,b'#include UNKNOWN_HEADER\n','nonliteral include')]
        for label,key,new,reason in cases:
            pins2={**pins, **populate({key:new})}
            deny(label,lambda:v.linked_sources(root,pins2),reason)
            populate({key:synthetic[key]})

    # Label and length comparisons on toy fields only: no index lookup is performed.
    suff=('0x10','0x12','0x14','0x18'); rec={'0x18':dict(suffix=suff,roots={'0x6','0x1'},owners={'0x1'})}
    fields=dict(pc=suff[3],owner='0x1',cmp=suff[0],ja=suff[1],default='0x22',load=suff[2],source_reg='0x0',
                index_reg='0x4',limit='0x2',table='0x20',remap='0x28',targets='0x32,0x30',selectors='000100',roots='0x1,0x6')
    def render(fields):
        return ('\t'.join(v.TABLE_HEADER)+'\n'+'\t'.join(fields[k] for k in v.TABLE_HEADER)+'\n').encode('ascii')
    v.review_ledger(render(fields),rec)
    for label,key,value,reason in [('absent root','roots','0x1','root contact set'),('unsorted roots','roots','0x6,0x1','root contact set'),
                                   ('wrong instruction label','cmp','0x12','suffix/owner'),('different owner','owner','0x0','suffix/owner'),
                                   ('padded literal','table','0x020','noncanonical'),('truncated selector bytes','selectors','0001','serialization')]:
        deny(label,lambda:v.review_ledger(render(dict(fields,**{key:value})),rec),reason)
    print(json.dumps(dict(accepted=['package delta','positive literal closure','physical closure','external pin','typed cut-label receipt'],
                          refused=refused, refusals=len(refused)), indent=2))


if __name__=='__main__':
    main()
