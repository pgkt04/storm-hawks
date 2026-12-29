"""Invented data only. Exercise RouteTree's gates without a project publication."""
import importlib.util
import json
from pathlib import Path

# Import our sibling verifier, not any file from a package under examination.
module = importlib.util.spec_from_file_location('routetree_local', Path(__file__).with_name('verify_tree.py'))
v = importlib.util.module_from_spec(module)
module.loader.exec_module(v)


def controls():
    rejected = {}
    def reject(name, reason, fn, *args):
        try:
            fn(*args)
        except ValueError as e:
            if reason not in str(e):
                raise AssertionError((name,'wrong refusal',str(e))) from e
            rejected[name]=str(e)
        else:
            raise AssertionError((name,'not refused'))

    # Invented source bytes; direct SHA receipts exercise real delta checks.
    h = lambda t:v.sha(t.encode('ascii'))
    old={v.CAT:h('old index'),v.QUERY:h('old reader'),'generated/program.cpp':h('original labels'),'review/services.tsv':h('existing service labels'),'tools/lift/CMakeLists.txt':h('fixed cmake')}
    new={**old,v.CAT:h('new index'),v.QUERY:h('new reader'),v.NEW:h('new review')}
    assert v.delta(old,new)==3
    reject('additional-source-file','only review/',v.delta,old,{**new,'review/active.cpp':h('unexpected build source')})
    reject('retarget-physical-labels','wrong changed paths',v.delta,old,{**new,'generated/program.cpp':h('substituted labels')})
    reject('same-count-renamed-service','only review/',v.delta,old,{k.replace('services.tsv','service.tsv'):d for k,d in new.items()})
    reject('drop-service','W48 path removed',v.delta,old,{k:d for k,d in new.items() if k!='review/services.tsv'})
    reject('old-query-reused','wrong changed paths',v.delta,old,{**new,v.QUERY:old[v.QUERY]})
    reject('review-source-added-to-cmake','wrong changed paths',v.delta,old,{**new,'tools/lift/CMakeLists.txt':h('different cmake')})
    a={'runtime_authority':False,'files':{'query.py':h('A'),'targets.tsv':h('held')}}
    b={**a,'files':{**a['files'],'query.py':h('B'),'frontiers.json':h('f')}}
    v.catalog_delta(a,b)
    reject('catalog-false-integer','changed catalog envelope',v.catalog_delta,a,{**b,'runtime_authority':0})
    reject('re-pinned-targets','wrong catalog payload delta',v.catalog_delta,a,{**b,'files':{**b['files'],'targets.tsv':h('rewritten')}})
    reject('rogue-catalog-domain','wrong catalog payload delta',v.catalog_delta,a,{**b,'files':{**b['files'],'bands/frontier.tsv':h('new band')}})
    reject('duplicate-json-meta','duplicate JSON key',v.obj,b'{"scope":"s","scope":"t"}')
    roots={'0x20'}
    stop={'path':['0x20','0x21'],'va':'0x21','rank':1,'steps':1}
    model=dict(states=2,max_states=2000,max_depth=32,truncated=False,cut_edges={},first_stops=[stop])
    def doc(**updates):
        return dict(dict(schema=1,scope='named-static-frontiers',linked_index=v.I45,runtime_authority=False,observed_gameplay=False,roots={'0x20':model}),**updates)
    def check(doc):
        return v.frontier_bytes(v.canonical(doc),roots)
    assert check(doc())==1
    reject('unowned-promoted','exact independently derived',check,doc(roots={'0x20':model,'0x70':model}))
    reject('old-root-substituted','exact independently derived',check,doc(roots={'0x30':model}))
    reject('gameplay-claim','wrong frontier scope',check,doc(observed_gameplay=True))
    reject('numeric-authority-claim','wrong frontier scope',check,doc(runtime_authority=0))
    reject('additional-active-domain','wrong frontier scope',check,doc(active=['0x20']))
    reject('noncanonical-frontier','not canonical',v.frontier_bytes,v.canonical(doc())+b'\n',roots)
    reject('hidden-cutoff','truncation mismatch',check,doc(roots={'0x20':{**model,'cut_edges':{'states':1}}}))
    reject('spelled-path-alias','invalid ranked path envelope',check,doc(roots={'0x20':{**model,'first_stops':[{**stop,'path':['0x020','0x21']}]}}))
    reject('rank-zero','invalid ranked path envelope',check,doc(roots={'0x20':{**model,'first_stops':[{**stop,'rank':0}]}}))
    reject('wrong-depth-limit','report bounds',check,doc(roots={'0x20':{**model,'max_depth':33}}))
    native=['whole/'+s+'.cpp' for s in ['one','two','three','four','five','six']]
    gen='set(WHOLE_SOURCES\n  "${CMAKE_CURRENT_LIST_DIR}/unit.cpp"\n)'
    cm='include("${CLIENT_SOURCE}/sources.cmake")\nadd_executable(skyrace-offline '+' '.join(native)+' ${WHOLE_SOURCES})\n'
    src={'tools/lift/'+n:h(n) for n in native} | {'generated/unit.cpp':h('cpp')}
    assert len(v.cmake_closure(src,gen,cm))==7
    reject('relative-review-source','nonliteral generated input',v.cmake_closure,src,gen.replace('unit.cpp','../review/unit.cpp'),cm)
    reject('additional-target-source-rule','extra offline target source rule',v.cmake_closure,src,gen,cm+'target_sources(skyrace-offline PRIVATE ../review/unit.cpp)\n')
    reject('repeated-generated-unit','generated build source closure differs',v.cmake_closure,src,gen.replace('\n)', '\n "${CMAKE_CURRENT_LIST_DIR}/unit.cpp"\n)'),cm)
    reject('unbound-generated-variable','unbound generated input',v.cmake_closure,src,gen,cm.replace('${WHOLE_SOURCES}','${FRONTIERS}'))
    v.reader_domains(b"DOMAINS=('active','methods','helpers','mixed')\n")
    reject('frontier-used-as-physical-domain','physical source domain',v.reader_domains,b"DOMAINS=('active','methods','helpers','mixed','frontier')\n")
    return {'invented_positive_controls':5,'invented_adverse_controls':len(rejected),'refusals':rejected}


if __name__=='__main__':
    print(json.dumps(controls(),sort_keys=True,indent=2))
