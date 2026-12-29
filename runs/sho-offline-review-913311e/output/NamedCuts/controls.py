"""Invented labelled graph receipts; no executable input, no candidate reads."""
import importlib.util
import json
from pathlib import Path

spec = importlib.util.spec_from_file_location('namedcuts', Path(__file__).with_name('verify.py'))
v = importlib.util.module_from_spec(spec)
spec.loader.exec_module(v)
passed = []


def test(name, condition):
    v.require(condition, name)
    passed.append(name)


def refuse(name, f, *args):
    try:
        f(*args)
    except ValueError:
        passed.append(name)
    else:
        raise AssertionError(name)


def row(pc, kind='stop', name='LABEL', target=None, owner=1, size=1):
    return dict(va=hex(pc), owner=hex(owner) if owner else '', size=str(size), ops='0', kind=kind,
                mnemonic=name, target='' if target is None else hex(target), reason='raw')


def graph(*records, bound=2000, depth=32, policy=None):
    get = {int(r['va'],16):r for r in records}.get
    return v.walk(int(records[0]['va'],16), get, policy or {}, bound, depth)


fork = row(1,'branch','JE',4)
join = graph(fork, row(2,'branch','JMP',5), row(4,'native'), row(5))
first = join['first_stops'][0]
test('fallthrough wins tied discovery', first['path'] == ['0x1','0x2','0x5'] and first['steps']==2 and join['states']==4)
callee = [fork, row(2,'call',target=8), row(3), row(4,'call',target=8), row(5), row(8,'branch','JA',10,8), row(9,'ret',owner=8), row(10,owner=8)]
report = graph(*callee)
a,b,c = report['first_stops']
test('distinct resumes, shared first refusal', report['states']==11 and a['pending_resumes']==['0x3'] and a['rank']==1 and b['path']==['0x1','0x2','0x8','0x9','0x3'] and c['path']==['0x1','0x4','0x8','0x9','0x5'])
test('zero-edge return', graph(row(1,'ret'))['first_stops']==[])
test('self pair collapsed', graph(row(1,'branch','JE',1),row(2))['states']==2)
test('depth precedes state limit', graph(row(1,'call',target=1),bound=2,depth=1)['cut_edges']=={'depth':1})
test('state limit per edge', graph(fork,row(2),row(4),bound=1)['cut_edges']=={'states':2})
refuse('zero states', v.walk, 1, {1:row(1)}.get, {}, 0, 1)
refuse('zero depth', v.walk, 1, {1:row(1)}.get, {}, 1, 0)
refuse('unowned root', graph, row(1,owner=None))
slots = [*range(20,10,-1), 19]
sw = graph(row(1,'branch','JA',5), dict(row(2,'switch'),targets=slots), row(3), row(5), *(row(x) for x in set(slots)))
test('JA default separate, no implicit sequential slot, no eight cap', [int(x['va'],16) for x in sw['first_stops']]==[5,*range(11,21)] and sw['states']==13)
missing = graph(dict(row(1,'switch'),targets=[8,7,8]))['first_stops']
test('stable same-site destination order', [r['destination'] for r in missing]==['0x8','0x7'])
test('same-site cause order', [x['cause'] for x in graph(fork)['first_stops']]==['unlisted-branch','unlisted-fallthrough'])
for disposition, expected in [('reached','emitted-stop'), ('unsupported','policy-unsupported'), ('gated','policy-gated')]:
    st = graph(row(1),policy={1:dict(if_presented=disposition,id='mark')})['first_stops'][0]
    test(disposition, st['cause']==expected and st['checkpoint']=='mark' and st['path']==['0x1'] and st['reason']=='raw')
for expected, labels in [
    ('not-function-entry',[row(1,'call',target=2),row(2)]),
    ('cross-owner-fallthrough',[row(1,'native'),row(2,owner=2)]),
    ('cross-owner-branch',[row(1,'branch','JMP',3),row(3,owner=2)]),
    ('unlisted-resume',[row(1,'call',target=3),row(3,'ret',owner=3)]),
    ('indirect-call',[row(1,'call')]), ('indirect-branch',[row(1,'branch')]),
    ('unknown-table',[row(1,'initializer',target=8)]), ('missing-cpu-feature',[row(1,'native','RDTSC')]),
    ('missing-parent',[row(0x4014fb,'service',owner=0x4014fb)]),
    ('wrong-parent',[row(1,'call',target=0x4014fb),row(0x4014fb,'service',owner=0x4014fb)])]:
    test(expected, graph(*labels)['first_stops'][0]['cause']==expected)
labels = [dict(target='0x1',role='method'),dict(target='0x1',role='getter'),dict(target='0x2',role='type')]
targets = [dict(target='0x1',status='entry',owner='0x1',active='8'),dict(target='0x2',status='data',owner='',active='')]
get = {1:row(1)}.get
fn = [dict(entry_va='1')]
test('aliases and type exclusion', v.eligible(labels,targets,get,fn,[])=={'0x1':'entry','0x2':'data'})
refuse('false type grant',v.eligible,labels,[targets[0],dict(targets[1],status='entry')],get,fn,[])
refuse('missing function',v.eligible,labels,targets,get,[],[])
refuse('duplicate address',v.eligible,labels,targets+targets,get,fn,[])
refuse('type collision',v.eligible,labels+[dict(target='0x1',role='type')],targets,get,fn,[])
raw = v.encode(report)
for key, altered in [('terminal LF',raw[:-1]),('boolean spelling',raw.replace(b'false',b'0')),('rank order',v.encode(dict(report,first_stops=[b,a,c]))),('lost stack',v.encode(dict(report,first_stops=[dict(a,pending_resumes=[]),b,c]))),('lost path',v.encode(dict(report,first_stops=[a,b,dict(c,path=[])])))]:
    refuse(key,v.compare,raw,altered)
print(json.dumps(dict(count=len(passed),passed=passed), indent=2))
