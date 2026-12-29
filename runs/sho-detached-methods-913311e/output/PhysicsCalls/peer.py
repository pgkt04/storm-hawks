"""Static data comparison only. Run after anchors.py, from repository root."""
import csv
import hashlib
import json
from pathlib import Path

here = Path(__file__).resolve().parent
other = here.parent/'PhysicsTails'


def rows(base, name):
    with (base/(name+'.tsv')).open(encoding='ascii', newline='') as f:
        return list(csv.DictReader(f, delimiter='\t'))


def equal(got, expected):
    if got != expected:
        raise ValueError((got, expected))


def signed(path, digest):
    data = Path(path).read_bytes()
    equal(hashlib.sha256(data).hexdigest(), digest)
    return data.splitlines()


def named(r):
    return r['source_scope']+'.'+r['source_name']+':'+r['source_role']


equal((here/'seeds.tsv').read_bytes(), (other/'seeds.tsv').read_bytes())
packets = signed('runs/sho-gap-methods-913311e/trial/packets.jsonl', '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed')
labels = signed('runs/sho-source-labels-913311e/labels.tsv', '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27')
calls = rows(other, 'calls')
equal(len({r['origin_pc'] for r in calls}), 295)
equal(len(calls), 295)
for r in calls:
    text = packets[int(r['packet_line'])-1]
    equal(hashlib.sha256(text).hexdigest(), r['packet_line_sha256'])
    e,(p,n,m,ops),sel,h = json.loads(text)
    equal((hex(e),hex(p),str(n),m,h,sel,ops[-1]),(r['origin_entry'],r['origin_pc'],r['width'],'CALL',r['raw_hex'],r['selector'],['CALL',None,[['ram',int(r['destination'],16),4]]]))
    fields = labels[int(r['label_line'])-1].decode('ascii').split('\t')
    equal(fields[2:6],[r['source_scope'],r['source_name'],r['source_role'],r['origin_entry']])
for report,own in [('physics','calls'),('secondary','secondary')]:
    actual=rows(other,report)
    selection=[r for r in calls if (r['source_group']=='five' if report=='physics' else r['source_group']=='other90' and r['destination_state']=='W42-gap')]
    equal(actual,selection)
    expected=rows(here,own)
    equal(sorted((r['origin_entry'],named(r),r['packet_line'],r['origin_pc'],r['width'],r['raw_hex'],r['destination'],r['destination_state']) for r in actual),
          sorted((r['entry'],r['label'],r['packet_line'],r['pc'],r['size'],r['raw'],r['target'],'W42-gap' if r.get('status','gap')=='gap' else 'W42-site') for r in expected))
    print(report,len(actual))
ranked=rows(other,'ranked')
secondary=rows(here,'secondary')
equal(len(ranked),len({r['target'] for r in secondary}))
for i,r in enumerate(ranked,1):
    matched=[s for s in secondary if s['rank']==str(i)]
    equal((r['rank'],r['destination'],r['gap'],r['end'],r['distinct_source_entries'],r['e8_sites']),tuple(matched[0][k] for k in ('rank','target','gap','end','origins','sites')))
    equal((r['origin_entries'],r['origin_pcs']),(','.join(sorted({s['entry'] for s in matched})),','.join(s['pc'] for s in matched)))
expected=rows(here,'pushes')
equal([(r['origin_entry'],named(r),r['packet_line'],r['push_pc'],r['width'],r['raw_hex'],r['recorded_imm'],r['exact_name_literal']) for r in rows(other,'pushes')],
      [(r['entry'],r['label'],r['packet_line'],r['pc'],r['size'],r['raw'],r['imm'],r['exact_name']) for r in expected])
print('pushes',len(expected),'immediate',sum(bool(r['imm']) for r in expected),'exact',[(r['pc'],r['exact_name']) for r in expected if r['exact_name']])
print('MATCH: seeds,',len(calls),'typed destinations and W39 label rows,',len(ranked),'ranks')
