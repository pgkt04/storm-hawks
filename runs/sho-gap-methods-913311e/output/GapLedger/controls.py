"""Synthetic only, static records and byte projections; no instruction execution."""
from pathlib import Path
from tempfile import TemporaryDirectory
import sys
import json

HERE = Path(__file__).resolve().parent
sys.path.insert(0,str(HERE))
from ledger import BASE, Row, need, sha, roster, select, postcheck, parse, shrink, blocks, merged_table, typed_witness


passed = []


def rejects(label, fn, *args):
    try:
        fn(*args)
    except ValueError:
        passed.append(label)
    else:
        raise AssertionError(label)


def test_roster():
    available = {17:[[17,20]],35:[[35,37],[40,43]],98:[[98,100]]}
    for mask in range(8):
        subset = {e:r for i,(e,r) in enumerate(available.items()) if mask & (1<<i)}
        need(select(roster(subset), available) == subset, 'subset')
    valid = roster(available)
    h,a,b,c = valid.splitlines(keepends=True)
    for label,raw in [('duplicate',h+a+a),('order',h+b+a),('held',h+b.replace(b'0x23',b'0x25')),
                      ('merged hole',h+b'0x23\t00000023-0000002a\n'),('missing part',h+b.split(b';')[0]+b'\n'),
                      ('wrong end',h+c.replace(b'63',b'64')),('extra zero',h+a.replace(b'0x',b'0x0')),
                      ('missing newline',valid[:-1]),('CRLF',valid.replace(b'\n',b'\r\n')),('empty',b'')]:
        rejects(label, select, raw, available)
    need(merged_table(b'id\tname\n0011\tA\n0062\tC\n',{35:b'0023\tB\n'}) == b'id\tname\n0011\tA\n0023\tB\n0062\tC\n', 'sort')
    rejects('existing owner',merged_table,b'header\n0011\tA\n',{17:b'0011\tB\n'})


def test_gaps():
    image = b'abcdefghijklmnop'
    def gap(a,b):
        return f'{a+BASE:#x}\t{b+BASE:#x}\t{b-a}\t{sha(image[a:b])}\n'.encode()
    old = b'header\n' + gap(1,9) + gap(11,15)
    def trial(pairs):
        return shrink(image,old,{BASE+1:[(a+BASE,b+BASE) for a,b in pairs]})
    need(trial([(1,3),(5,7),(7,8),(11,15)]) == (b'header\n'+gap(3,5)+gap(8,9),b'dei'), 'interior hole')
    rejects('cross old row',trial,[(8,12)])
    rejects('off text',trial,[(15,16)])
    rejects('overlap',trial,[(1,7),(4,6)])
    rejects('backward',trial,[(6,5)])
    rejects('wrong source',shrink,b'abcdefgGijklmnop',old,{})
    rows = [Row(9,pc,size,'record',[],'native') for pc,size in [(65534,3),(65537,1),(65538,1),(65544,2)]]
    need(list(blocks(rows))==[65534,65537,65544], 'straddling record split by start')
    unknown = Row(9,17,1,'record',[],'native')
    rejects('unbound literal', typed_witness, unknown, [], b'aAAAA',b'aBBBB',',0x41414141u')
    rejects('unrepresented literal', typed_witness, unknown, [], b'aAAAA',b'aBBBB',',0x55u')
    rejects('wrong prefix', typed_witness, unknown, [], b'aAAAA',b'bBBBB',',0x41414141u')


def test_post():
    rejects('ambiguous json',parse,b'{"files":{},"files":{}}')
    with TemporaryDirectory(dir=HERE.parents[1]/'logs/GapLedger') as tmp:
        post = Path(tmp)
        before = {'sites.tsv':b'old rows','program.cpp':b'old tables', 'services.tsv':b'preserve',
                  'bands/member.cpp':b'prior labels', 'program.json':b'{"stops":1}'}
        new = before | {'sites.tsv':b'old + new', 'program.cpp':b'old + ordered records', 'bands/member.cpp':b'old + classified'}
        files = lambda d:{k:sha(v) for k,v in d.items()}
        cat = {'inputs':{'functions':'before','listing':'preserve'},'files':files(before),'space':'same'}
        def check(values, **delta):
            for k,v in values.items():
                (post/k).parent.mkdir(exist_ok=True)
                (post/k).write_bytes(v)
            current = cat | {'inputs':{'functions':'after','listing':'preserve'}, 'files':files(values)} | delta
            (post/'generated.json').write_text(json.dumps(current), encoding='ascii')
            return postcheck(None,post,cat,files(new),{'stops':1},'after')
        need(check(new)['unchanged']==2,'positive post')
        for label,key,value in [('label injection','bands/member.cpp',b'unbound entry'),('old row rewrite','sites.tsv',b'old changed'),
                                ('edge mutation','program.cpp',b'retarget'),('service drift','services.tsv',b'grant'),
                                ('summary bool','program.json',b'{"stops":true}'),('new member','new.cpp',b'extra')]:
            rejects(label, check, new|{key:value})
        rejects('missing member',check,{k:v for k,v in new.items() if k!='services.tsv'})
        rejects('foreign profile',lambda:check(new,space='other'))
        rejects('stale listing',lambda:check(new,inputs={'functions':'after','listing':'wrong'}))
        rejects('post file differs from digest',lambda:check(new | {'program.cpp':b'wrong'},files=files(new)))


if __name__ == '__main__':
    test_roster()
    test_gaps()
    test_post()
    print(json.dumps({'ordered_subsets':8,'negative_count':len(passed),'rejected':passed},indent=2))
