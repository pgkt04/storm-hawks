"""Synthetic inert record controls. Pass an explicit writable scratch directory."""
import csv
import gzip
import importlib.util
import json
from pathlib import Path
import sys
import tempfile

spec = importlib.util.spec_from_file_location('flow_graph', Path(__file__).with_name('flow_graph.py'))
flow = importlib.util.module_from_spec(spec)
spec.loader.exec_module(flow)


def run(root):
    functions = root/'w0.tsv'
    functions.write_text('entry_va\tinclusive_ranges\n1000\t1000-1003;1008-100a\n')
    shared = root/'shared'
    (shared/'collection').mkdir(parents=True)
    (shared/'mcp-synthetic.json').write_text(json.dumps({'input':flow.IMAGE,'results':[{'address':'0x1004','target':'0x1004','body_size':2,'error':None},{'address':'0x1005','target':'0x1005','body_size':None,'error':'failed'}]}))
    (shared/'collection'/'manifest.json').write_text(json.dumps({'sha256':flow.IMAGE,'functions':[{'va':'0x1000','error':None,'file':'synthetic','sha256':'1'*64}]}))
    def op(name, space, offset, width=4):
        return [name,None,[[space,offset,width]] + ([['register',1,1]] if name=='CBRANCH' else [])]
    fixture = [
        [0x1000,2,'CALL',[op('CALL','ram',0x1004)]],
        [0x1002,2,'JNZ',[op('CBRANCH','ram',0x1001)]],
        [0x1004,2,'CALL',[op('CALLIND','ram',0x1008)]],
        [0x1006,1,'JMP',[op('BRANCHIND','const',0x1008)]],
        [0x1007,1,'JMP',[op('BRANCH','ram',0x2222)]],
        [0x1008,2,'LOCAL',[op('CBRANCH','const',2),op('BRANCH','const',0xff,1),op('BRANCH','const',1)]],
        [0x100a,1,'RET',[op('RETURN','register',0x1004)]],
        [0x1010,1,'LOCAL',[op('BRANCH','const',400)]],
        [0x1011,1,'CALL',[op('CALL','register',0x1000)]],
        [0x1012,1,'INT3',[op('CALLOTHER','const',1)]],
    ]
    gz = root/'rows.gz'
    with gzip.open(gz,'wt',encoding='utf-8') as f:
        for r in fixture:
            f.write(json.dumps(r)+'\n')
    out = root/'report'
    flow.analyze(gz, functions, shared, out)
    def read_rows(name):
        with (out/name).open(newline='',encoding='utf-8') as f:
            return list(csv.DictReader(f,delimiter='\t'))
    sites = {(int(r['site_va'],16),r['op_index']):r for r in read_rows('flow_sites.tsv')}
    def check(addr, index, **expect):
        row = sites[addr,str(index)]
        for k,v in expect.items():
            assert row[k] == v, (hex(addr), k, row[k], v)
    check(0x1000,0,target_backing='listed-start',target_w0='-',target_w1_exact='mcp-synthetic')
    check(0x1002,0,target_backing='listed-interior',target_w0='00001000',source_w1_exact='-',source_w0_owner_w1='pseudo:collection',false_successor='va:00001004',false_backing='listed-start')
    for va in (0x1004,0x1006,0x100a):
        check(va,0,target_class='computed-unknown',target_va='-',target_w0='-',target_w1_exact='-')
    check(0x1007,0,target_backing='not-listed',target_va='00002222')
    check(0x1008,0,target_class='local-op',local_index='2',target_va='-',false_successor='op:1')
    check(0x1008,1,target_class='local-op',local_index='0',target_va='-')
    check(0x1008,2,target_class='local-end',local_index='3',target_va='0000100a',target_backing='listed-start')
    check(0x1010,0,target_class='local-out-of-range',target_va='-')
    check(0x1011,0,target_class='unknown-address-form',target_va='-')
    check(0x1012,0,target_class='opaque',target_va='-')
    check(0x1012,'-',op='MNEMONIC_ONLY',target_class='opaque')
    gaps = read_rows('unowned.tsv')
    assert [list(r.values()) for r in gaps] == [['00001004','00001008','3','211'],['00001010','00001013','3','111']]
    assert sites[0x1002,'0']['target_w0_relation']=='same-body'
    assert sites[0x1000,'0']['target_w0_relation']=='unowned'
    summary = json.loads((out/'flow_summary.json').read_bytes())
    assert summary['w1_exact_address_count']==2
    assert summary['totals']['instructions_with_flow_ops']==9
    assert summary['totals']['w0_unowned_instruction_starts']==6
    assert summary['call_target_classes']=={'direct-ram/listed-start':1,'computed-unknown/-':1,'unknown-address-form/-':1}
    reject = root/'invalid'
    try:
        with flow.inventory(functions,shared,reject) as accept:
            accept(fixture[0]); accept(fixture[0])
    except ValueError as e:
        assert 'overlapping' in str(e)
    else:
        raise AssertionError('duplicate listing accepted')
    assert not list(reject.iterdir()), 'invalid rows published evidence'


if __name__=='__main__':
    with tempfile.TemporaryDirectory(dir=Path(sys.argv[1])) as tmp:
        run(Path(tmp))
    print('Synthetic controls passed: backing, ownership, W1 labels, local and indirect targets, alternate edges, opaque sites, duplicate rejection.')
