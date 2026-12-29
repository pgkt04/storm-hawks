"""Adverse controls using only invented site/edge labels and inert JSON/TSV."""
import csv
from io import StringIO
import importlib.util
import json
from pathlib import Path

# Only this validator's trusted sibling; never import the material under review.
spec = importlib.util.spec_from_file_location('rootgraphs_verifier', Path(__file__).with_name('verify.py'))
v = importlib.util.module_from_spec(spec)
spec.loader.exec_module(v)


def site(addr, owner, kind, *, form='X', target=None, size=1, targets=None, reason=''):
    row = dict(va=hex(addr), size=str(size), ops='1', owner=hex(owner) if owner is not None else '',
               mnemonic=form, kind=kind, target='' if target is None else hex(target), reason=reason)
    if targets is not None:
        row['targets'] = tuple(targets)
    return row


def lookup(*sites):
    return {int(r['va'], 16):r for r in sites}.get


def eq(left, right, key):
    if left != right:
        raise AssertionError(f'{key}: {left!r} != {right!r}')


def rejected(action, key):
    try:
        action()
    except (ValueError, KeyError):
        return
    raise AssertionError('accepted ' + key)


def run(root, *sites, policy=None, **limits):
    return v.frontier(lookup(*sites), policy or {}, root, **limits)


def brief(f):
    return [(s['cause'], s['path'], s['pending_resumes'], s['destination']) for s in f['first_stops']]


def tests():
    # Target label sorts before the fallthrough numerically; FIRST discovered is
    # governed by conditional arm order, not by label sorting or last predecessor.
    b = 0x20
    branches = [site(b,b,'branch',form='JNE',target=0x10),
                site(0x21,b,'branch',form='JMP',target=0x25),
                site(0x10,b,'branch',form='JMP',target=0x25),site(0x25,b,'stop',reason='literal')]
    f = run(b,*branches)
    eq(brief(f), [('emitted-stop',['0x20','0x21','0x25'],[],None)], 'equal-length predecessor tie')
    eq(f['states'],4,'seen including merge')
    eq(set(f['first_stops'][0]), set(v.FIELDS)|{'rank','steps','cause','pending_resumes','path','destination','checkpoint'}, 'raw, not enriched')
    yield 'first discovery, raw row, inclusive root-to-cut path'

    b = 0x10
    common = [site(b,b,'branch',form='JE',target=0x20),site(0x11,b,'call',target=0x30,size=5),
              site(0x20,b,'call',target=0x30,size=5),site(0x30,0x30,'ret'),site(0x16,b,'stop'),site(0x25,b,'stop')]
    tags = run(b,*common)
    eq(tags['states'],7,'node identity includes pending resumes')
    eq(brief(tags),[('emitted-stop',['0x10','0x11','0x30','0x16'],[],None),
                    ('emitted-stop',['0x10','0x20','0x30','0x25'],[],None)], 'matched call-site returns only')
    f = run(b,*common,site(0x30,0x30,'stop'))
    eq(brief(f),[('emitted-stop',['0x10','0x11','0x30'],['0x16'],None)], 'one first barrier per triple across tags')
    f = run(b,*common[:-1])
    eq(brief(f)[0],('unlisted-resume',['0x10','0x20','0x30'],['0x25'],'0x25'), 'unlisted saved resume cut at source')
    yield 'same VA/different tags; distinct returns; stop-key collapse; unlisted resume'

    b = 0x40
    f = run(b,site(b,b,'call',target=b,size=5),site(0x45,b,'stop'),max_states=2,max_depth=1)
    eq((f['states'],f['truncated'],f['cut_edges'],f['first_stops']), (2,True,{'depth':1},[]),'depth before state cutoff')
    f = run(b,site(b,b,'switch',targets=[0x45,0x45,0x46,0x46]),site(0x45,b,'ret'),site(0x46,b,'ret'),max_states=2)
    eq((f['states'],f['cut_edges'],f['first_stops']), (2,{'states':2},[]),'count rejected unseen edges; skip seen ones')
    f = run(b,site(b,b,'branch',form='LOOP',target=b),site(0x41,b,'ret'))
    eq((f['states'], f['truncated'], f['first_stops']), (2,False,[]), 'self loop does not consume bound; root ret is not an emitted stop')
    rejected(lambda: run(b,site(b,b,'ret'),max_depth=0), 'zero depth')
    rejected(lambda: run(b,site(b,b,'ret'),max_states=0), 'zero states')
    yield 'state/depth edge counts, priority and empty frontier, seen self loop'

    b = 0x80
    table = list(range(0x90,0x9b))
    f = run(b,site(b,b,'branch',form='JA',target=0xa0),site(0x81,b,'switch',targets=table[::-1]+[0x99]),
            site(0x82,b,'stop',reason='not a table arm'),site(0xa0,b,'stop',reason='default'),*[site(a,b,'stop') for a in table])
    eq([s['va'] for s in f['first_stops']], ['0xa0']+list(map(hex,table)), 'no eight-cut reduction or sequential switch edge')
    eq([s['steps'] for s in f['first_stops']],[1]+[2]*11,'default from earlier JA only')
    eq([s['rank'] for s in f['first_stops']],list(range(1,13)),'stable rank')
    f = run(b,site(b,b,'switch',targets=[0x776,0x444,0x776]))
    eq([s['destination'] for s in f['first_stops']],['0x776','0x444'],'same rank keys keep insertion order across destinations, collapse duplicate')
    yield 'all cuts, ordered rank vs slot order, separate default, no switch fallthrough'

    b = 0x120
    p = {b:{'id':'invented','if_presented':'unsupported'}}
    f = run(b,site(b,b,'stop'),policy=p)
    eq((f['states'],f['first_stops'][0]['cause'],f['first_stops'][0]['checkpoint'],f['first_stops'][0]['steps']),
       (1,'policy-unsupported','invented',0),'policy precedence with no traversal')
    p[b]['if_presented'] = 'reached'
    eq(run(b,site(b,b,'stop'),policy=p)['first_stops'][0]['cause'],'emitted-stop','reached still respects emitted cut')
    tsv = b'id\timage\tprimary_va\tif_presented\nother\tother\t120\tunsupported\nactual\tsho\t120\tgated\n'
    eq({a:r['id'] for a,r in v.policies(tsv).items()}, {b:'actual'}, 'sho only, other-image same address')
    rejected(lambda:v.policies(tsv+b'again\tsho\t120\treached\n'),'duplicate sho label')
    rejected(lambda:v.policies(tsv+b'other2\tother\t120\tbogus\n'),'unknown other-image policy')
    yield 'policy before emitted stop, positive disposition gives no clearance, image-qualified identity'

    for s, others, code in [
        (site(b,b,'native',form='RDTSC'), [], 'missing-cpu-feature'),
        (site(b,b,'initializer',target=0x2234), [], 'unknown-table'),
        (site(b,b,'call'), [], 'indirect-call'), (site(b,b,'branch'), [], 'indirect-branch'),
        (site(b,b,'branch',target=0x222), [], 'unknown-branch-form'),
        (site(b,b,'call',target=0x123), [site(0x123,b,'ret')], 'not-function-entry'),
        (site(b,b,'branch',target=0x124,form='JMP'), [site(0x124,0x123,'ret')], 'cross-owner-branch'),
        (site(b,b,'native'), [site(b+1,b+1,'ret')], 'cross-owner-fallthrough'),
        (site(b,b,'data'), [], 'unlisted-fallthrough'), (site(b,b,'call',target=b+2), [], 'unlisted-call')]:
        f = run(b,s,*others)
        eq([x['cause'] for x in f['first_stops']],[code],code)
    f = run(b,site(b,b,'branch',form='JMP',target=b+7),site(b+7,b+7,'ret'))
    eq((f['states'],f['first_stops']), (2,[]), 'JMP to exact other entry is a labeled edge, not a call')
    rejected(lambda: run(b,site(b,b+1,'stop')), 'interior nonentry root')
    yield 'branch, call, feature, unknown table, owner and unlisted barriers'

    # Literal policy PCs below are anchors only; all rows, targets and dynamic
    # context here are made-up receipt fixtures rather than program observations.
    b = 0x694d78
    f = run(b,site(b,b,'initializer',size=5,target=0x695734),site(0x694ec8,0x694ec8,'branch',form='JMP',target=0x694fa9),
            site(0x694fa9,0x694ec8,'ret'),site(b+5,b,'stop'),site(0x6958aa,0x6958aa,'stop'))
    eq(brief(f), [('emitted-stop',['0x694d78','0x694ec8','0x694fa9','0x694d7d'],[],None),
                  ('emitted-stop',['0x694d78','0x694ec8','0x694fa9','0x6958aa'],['0x694d7d'],None)], 'first callback alternative vs same-tag second callback')
    f = run(b,site(b,b,'initializer',size=4,target=0x695734))
    eq(brief(f),[('unknown-table',['0x694d78'],[],'0x695734')],'near-match table is not a grant')
    yield 'exact initializer labels and both separate first-callback continuations'

    exact = 0x42b3c5
    c1 = site(0x694e24,0x694ce9,'call',size=5,target=0x4014b0)
    c2 = site(0x401600,0x4014b0,'call',size=5,target=0x42b310)
    s = site(exact,0x42b310,'service')
    for stack, verdict in [((0x694e29,0x401605),True),((0x401605,),False),((0xd00,0x694e29,0x401605),False),
                            ((0x694e29,0x401606),False),((),False)]:
        eq(v.parent_ok(lookup(c1,c2),s,stack),verdict,'exact parent chain')
    for field, bad in [('target','0x222'),('owner','0x111'),('size','4'),('kind','branch')]:
        eq(v.parent_ok(lookup(c1,dict(c2,**{field:bad})),s,(0x694e29,0x401605)),False,'same call PC but altered '+field)
    suffix = site(0x7b2822,0x460,'invoke')
    chain = [site(0x6237e6,0x6236e0,'call',target=0x6234c0,size=5),site(0x623572,0x6234c0,'call',target=0x622070,size=5),site(0x62212f,0x622070,'call',target=0x460,size=5)]
    tags3 = (0x6237eb,0x623577,0x622134)
    eq(v.parent_ok(lookup(*chain),suffix,(0x555,*tags3)),True,'suffix allows unrelated prefix')
    eq(v.parent_ok(lookup(*chain),suffix,tags3[1:]),False,'short suffix')
    eq(brief(run(exact,site(exact,exact,'bind')))[0][0],'missing-parent','service entry has no caller')
    eq(brief(run(0x550,site(0x550,0x550,'call',target=exact),site(exact,exact,'bind')))[0][0],'wrong-parent','nonempty wrong caller')
    yield 'direct parent exact owner/target/kind/size, exact chain vs suffix, missing vs wrong'

    c1 = site(0x305,0x300,'call',size=5,target=0x400)
    c2 = site(0x446,0x400,'call',size=5,target=0x68b550)
    eq(v.paired(lookup(c1,c2),(0x30a,0x44b)),True,'paired call label geometry')
    eq(v.paired(lookup(c1,c2),(0x30a,0x44c)),False,'neighbor tag is not exact match')
    cp = 0x68b5d2
    eq(brief(run(cp,site(cp,cp,'service')))[0][0],'missing-parent','paired service insufficient tags')
    f = run(0x550,site(0x550,0x550,'call',target=0x600),site(0x600,0x600,'call',target=cp),site(cp,cp,'service'))
    eq(brief(f)[0][0],'wrong-parent','two unrelated tags do not satisfy paired caller')
    yield 'paired service: two matching ordinary-call labels required'

    def tsv(names, records):
        stream = StringIO(newline='')
        w = csv.writer(stream, delimiter='\t', lineterminator='\n'); w.writerow(names.split()); w.writerows(records)
        return stream.getvalue().encode('ascii')
    labels = [('0x10','slot'),('0x10','method'),('0x20','tp_new'),('0x30','getter'),('0x80','type')]
    targets = [('0x10','entry','0x10','11'),('0x20','unowned','','27'),('0x30','gap','',''),('0x80','data','','')]
    inputs = {'labels.tsv':tsv('target role',labels), 'targets.tsv':tsv('target status owner active',targets),
              'functions.tsv':tsv('entry_va',[['10']]), 'gaps.tsv':tsv('start end_exclusive',[['0x30','0x40']])}
    li = lookup(site(0x10,0x10,'ret'), site(0x20,None,'ret'))
    eq(v.eligibility(inputs,li),{0x10:'entry',0x20:'unowned',0x30:'gap',0x80:'data'},'unique literal VAs and type exclusion')
    for bad, why in [(targets+[targets[0]],'duplicate target'),(targets[:-1],'missing type address'),
                     ([targets[0],('0x20','entry','0x20','27'),*targets[2:]],'promoted unowned'),
                     ([targets[0],targets[1],('0x30','unowned','',''),targets[3]],'claimed detached body'),
                     ([targets[0],targets[1],('0x30','gap','','7'),targets[3]],'invented active gap')]:
        rejected(lambda:v.eligibility(dict(inputs,**{'targets.tsv':tsv('target status owner active',bad)}),li),why)
    yield 'eligibility reconstructed; aliases collapse only by VA, type and gap roots excluded'

    # Post equality must reject even technically parseable or Python-equal JSON.
    obj = {'schema':1,'runtime_authority':False,'roots':{'0x20':run(0x20,*branches)}}
    gold = v.canon(obj)
    v.compare(gold,gold)
    for changed,why in [(gold[:-1],'lost LF'),(gold+b'\n','extra LF'),(gold.replace(b':1,',b':true,'),'boolean vs integer'),
                        (gold.replace(b'"runtime_authority":false',b'"runtime_authority":0'),'truth-equivalent authority'),
                        (gold.replace(b'"0x21","0x25"',b'"0x10","0x25"'),'valid other equal-length path'),
                        (gold.replace(b'"steps":2',b'"steps":3'),'distance off by one'),(gold.replace(b'"ops":"1",',b''),'lost raw field'),
                        (gold.replace(b'"pending_resumes":[]',b'"pending_resumes":["0x26"]'),'invented pending resume'),
                        (gold.replace(b'"0x20":{',b'"0x30":{'),'extra/missing named root'),
                        (gold.replace(b'"literal"',b'"normalized"'),'reason rewrite')]:
        eq(changed!=gold,True,'fixture must change: '+why)
        rejected(lambda:v.compare(gold,changed),why)
    yield 'byte-exact whole-domain comparison, including tie path, tag, fields, booleans, final LF'

    base = dict(schema=1, linked_index='fiction', runtime_authority=False,
                files={'query.py':'reader1', 'targets.tsv':'target receipt'})
    post = dict(base, files={'query.py':'reader2', 'targets.tsv':'target receipt', 'frontiers.json':'new receipt'})
    v.catalog_change(base,post)
    for bad, why in [(dict(post, schema=True),'integer wire type'),(dict(post, runtime_authority=True),'authority grant'),
                     (dict(post, linked_index='different'),'link substitution'),(dict(post, extra=0),'extra metadata'),
                     (dict(post, files=dict(post['files'], **{'targets.tsv':'different'})),'target substitution'),
                     (dict(post, files=dict(post['files'], **{'extra.json':'more'})),'extra review payload'),
                     (dict(post, files=base['files']),'missing new receipt'),
                     (dict(post, files=dict(post['files'], **{'query.py':'reader1'})),'unchanged reader')]:
        rejected(lambda:v.catalog_change(base,bad),why)
    yield 'post catalog identity, authority, and exact allowed membership/digest changes'


if __name__ == '__main__':
    print(json.dumps({'passed':list(tests())},indent=2))
