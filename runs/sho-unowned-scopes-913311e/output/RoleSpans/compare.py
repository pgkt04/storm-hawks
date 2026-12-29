"""Compare independently produced TSVs as data. No peer Python is imported or run."""
import argparse
from collections import Counter
import csv
from hashlib import sha256
import json
from pathlib import Path
import struct

IMAGE='9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FIELDS='source line scope name role target witness'.split()

def need(ok,msg):
    if not ok: raise ValueError(msg)

def table(p):
    with p.open(encoding='ascii',newline='') as f:return list(csv.DictReader(f,delimiter='\t',quoting=csv.QUOTE_NONE))

def key(r,fields):return tuple(r[f] for f in fields)

def compare(a,b,label):
    if a!=b:raise ValueError(f'{label}: missing={list((a-b).items())[:3]}, extra={list((b-a).items())[:3]}')

def literal_witnesses(root,roles):
    data=(root/'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes();need(sha256(data).hexdigest()==IMAGE,'original image pin')
    h=struct.unpack_from('<I',data,60)[0];need(data[:2]==b'MZ' and data[h:h+4]==b'PE\0\0','header'); n=struct.unpack_from('<H',data,h+6)[0];size=struct.unpack_from('<H',data,h+20)[0];opt=h+24; need(struct.unpack_from('<H',data,opt)[0]==0x10b,'not PE32');base=struct.unpack_from('<I',data,opt+28)[0];sections=[]
    for i in range(n):
        vs,rva,raw_size,off=struct.unpack_from('<IIII',data,opt+size+i*40+8);sections.append((base+rva,base+rva+min(vs,raw_size),off))
    return checked_words(data,sections,roles)

def checked_words(data,sections,roles):
    result={}
    # The offset belongs to the W1 source-field category, not a decoded operand.
    shifts={('members','getter'):1,('members','setter'):1,('members','setter_diagnostic'):1,('exports','method'):1,('protocols','protocol'):0,('slots','slot'):0}
    for r in roles:
        field=(r['source'],r['role']);need(field in shifts,'unreviewed W1 witness field'); literal=int(r['witness'],16)+shifts[field]; candidates=[off+literal-a for a,b,off in sections if a<=literal and literal+4<=b];need(len(candidates)==1,'ambiguous/not-backed original witness');off,=candidates
        need(struct.unpack_from('<I',data,off)[0]==int(r['target'],16),'wrong original four-byte witness'); k=key(r,FIELDS);need(k not in result,'duplicate role tuple');result[k]=hex(literal)
    return result

def controls():
    # Tiny invented record bytes and backing intervals, not game or reconstructed code.
    raw=bytes.fromhex('ac6745230100dead674523010000'); spans=[(0x10,0x16,0),(0xa0,0xa8,6)]
    x=dict(zip(FIELDS,('members','7','A','B','setter_diagnostic','0x1234567','0x10'))); y=dict(zip(FIELDS,('slots','9','T','S','slot','0x1234567','0xa2')))
    need(checked_words(raw,spans,[x,y])=={key(x,FIELDS):'0x11',key(y,FIELDS):'0xa2'},'synthetic word placement');n=0
    for intervals,records in [(spans,[x|{'target':'0xabcdef'}]),(spans,[x|{'witness':'0x11'}]),(spans,[y|{'witness':'0xa6'}]),(spans,[y|{'witness':'0x80'}]),(spans+[(0x10,0x14,0)], [x|{'witness':'0xf'}]),(spans,[x,x]),(spans,[x|{'role':'method'}])]:
        try:checked_words(raw,intervals,records)
        except ValueError:n+=1;continue
        raise AssertionError('altered word/placement accepted')
    print(f'OK: {n} original-word source/placement controls rejected')

def main():
    p=argparse.ArgumentParser();p.add_argument('--root',type=Path,default=Path('.'));p.add_argument('--peer',type=Path);p.add_argument('--controls',action='store_true');a=p.parse_args();my=Path(__file__).resolve().parent; other=a.peer; result={}
    if a.controls:controls();return
    for f,h in json.loads((my/'evidence.json').read_text(encoding='ascii'))['file_sha256'].items(): need(sha256((my/f).read_bytes()).hexdigest()==h,'stale own projection '+f)
    role=table(my/'roles.tsv'); literals=literal_witnesses(a.root,role); classification={'anchor-only':'anchor','role-hold':'veto','outside-W22-role':'outside'}
    own_roles=Counter((*k,literals[k],classification[r['w22_role_evidence']]) for r in role for k in [key(r,FIELDS)])
    result['roles']=len(role);result['role_status']=dict(Counter(classification[r['w22_role_evidence']] for r in role));result['witness_delta']=dict(Counter(str(int(v,16)-int(k[-1],16)) for k,v in literals.items()))
    result['canonical_role_sha256']=sha256(''.join('\t'.join(row)+'\n' for row in sorted(own_roles.elements())).encode('ascii')).hexdigest()
    if other is None:
        print(json.dumps(result,sort_keys=True,indent=2));return
    own=(my/'orphans.tsv').read_bytes();need(own==(other/'orphans.tsv').read_bytes(),'orphans bytes differ');result['orphans_sha256']=sha256(own).hexdigest();result['orphans_bytes']=len(own)
    peer=table(other/'roles.tsv');compare(own_roles,Counter((*key(r,FIELDS),r['literal_va'],r['status']) for r in peer),'original role / alias / literal word / gate')
    cuts=table(my/'cuts.tsv');peer_cuts=table(other/'fragments.tsv');compare(Counter(key(r,'entry lo end_exclusive physical_lo physical_end_exclusive'.split()) for r in cuts),Counter(key(r,'entry lo hi start end'.split()) for r in peer_cuts),'fragment/physical cut');result['fragments']=len(cuts)
    old=table(my/'previous.tsv');theirs=table(other/'historical.tsv');compare(Counter(key(r,'entry ranges_veto proof_veto exposure_vetoes census_end'.split()) for r in old if r['census_end']),Counter(key(r,'entry ranges proof exposure envelope'.split()) for r in theirs),'W22 independent gates, original inventory envelope')
    compare(Counter((*key(r,FIELDS),r['w22_registration_owner'],r['w22_hold']) for r in role if r['w22_role_evidence']=='role-hold'),Counter((*key(r,FIELDS),r['prior_owner'],r['reason']) for r in table(other/'role-vetoes.tsv')),'individual W22 role veto and witness')
    groups={}
    for c in cuts:groups.setdefault(c['entry'],[]).append((int(c['lo'],16),int(c['end_exclusive'],16)))
    changes={}
    for r in old:
        if r['census_end']:
            k,e=int(r['entry'],16),int(r['census_end'],16); observed=groups[r['entry']]
            if observed!=[(k,e)]:changes[r['entry']]={'old_end':hex(e),'new_fragments':[[hex(a),hex(b)] for a,b in observed]}
    compare(Counter((k,d['old_end'],';'.join(f'{a:08x}-{b-1:08x}' for a,b in groups[k]),str(sum(b-a for a,b in groups[k])-(int(d['old_end'],16)-int(k,16)))) for k,d in changes.items()),Counter(key(r,'entry old_end inclusive_ranges delta_bytes'.split()) for r in table(other/'envelope-delta.tsv')),'original exposure differences')
    result['old_records']=len(theirs);result['outside_prior']=sorted(r['entry'] for r in old if not r['census_end']);result['changed_exposure_envelopes']=changes;result['peer_input_sha256']={f:sha256((other/f).read_bytes()).hexdigest() for f in ('orphans.tsv','roles.tsv','historical.tsv','fragments.tsv','role-vetoes.tsv','envelope-delta.tsv')};print(json.dumps(result,sort_keys=True,indent=2))
if __name__=='__main__':main()
