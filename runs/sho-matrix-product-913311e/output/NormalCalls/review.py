"""Read a peer's evidence as static JSON/TSV, never importing the peer verifier."""
import argparse,json,sys
from pathlib import Path
HERE=Path(__file__).resolve().parent;sys.path.insert(0,str(HERE))
from audit import *

def run():
    ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path,required=True);ap.add_argument('--baseline',type=Path,required=True);ap.add_argument('--out',type=Path);a=ap.parse_args();d=Evidence(a.root,a.baseline);need(digest(d.sites)==W34[0] and hashfile(a.baseline/'generated.json')==W34[1],'peer readback baseline')
    peer=HERE.parent/'NormalFrames';q=json.loads((peer/'w34.json').read_bytes());me=json.loads((HERE/'w34.json').read_bytes());need(all(q['summary'][k]==v for k,v in zip(('baseline','catalog'),W34)) and (peer/'proposed.tsv').read_bytes()==(HERE/'proposed.tsv').read_bytes() and q['summary']['proposed']==hashfile(peer/'proposed.tsv'),'different peer proposal or predecessor');need(q['gap']==list(map(hex,d.unlisted)) and {int(k,16) for k in q['calls']}==set(d.calls),'different typed inventory');binding=q['binding'];slot,desc,ilt,name=d.imports;need((int(binding['slot'],16),int(binding['descriptor'],16),int(binding['lookup'],16),int(binding['name'],16))==(slot,IMAGEBASE+desc,ilt,name),'different import');need(bytes.fromhex(q['thunk'][1])==d.bytes(T) and q['thunk'][4]==digest(d.lines[T]) and d.width[T].hex()==q['thunk'][3],'different thunk signature')
    rows=0;local=[];contacts=0;packets=set();selected=set(me['allowed']);checked_uses=0
    for key,v in q['calls'].items():
        p=int(key,16);own=d.owner(p);need(v['owner']==hex(own),'owner disagreement');seq=v['packet']
        for h,b,op,s,sha in seq:
            pc=int(h,16);need(d.owner(pc)==own and d.bytes(pc).hex()==b and d.row(pc)[2]==op and d.selectors(pc).hex()==s and digest(d.lines[pc])==sha,'peer row mismatch '+h);rows+=1;packets.add(pc)
        if 'offsets' not in v:continue
        f=setup(d,p);need(not f['hold'] and [int(x,16) for x in v['offsets']]==f['args'] and [int(x,16) for x in v['pushes']]==f['pushes'] and int(v['first'],16)==f['first'],'frame role disagreement');n=nominal(d,f);need(list(map(hex,[n['F_local_lower'],n['F_local_end']]))==v['local'],'local frame boundary disagreement');local.append(p)
        our=refs(d,f)['first_operand_contacts'];theirs={int(i):(int(x,16),op,int(delta,16),size) for i,(x,op,delta,size) in v['first_use']['contacts'].items()};need(our==theirs,'first operand contact mismatch '+key);checked_uses+=len(theirs)
        if p in selected:
            expected={tuple(z) for z in me['owner_word_holds'][str(p)]};actual={(int(x,16),int(y,16)) for x,y in v['owner_words']};need(expected==actual,'owner file contact mismatch '+key);contacts+=len(actual)
    need(len(local)==15,'all-local inventory');res=dict(rows_in_peer_packets=rows,distinct_typed_rows=len(packets),normal_calls=len(q['calls']),all_local_triples=len(local),first_operand_contacts=checked_uses,checked_owner_words=contacts,proposal=hashfile(peer/'proposed.tsv'),peer_verifier=hashfile(peer/'tests/lift/verify_normal_frames.py'),peer_receipt=hashfile(peer/'w34.json'),outcome='OK')
    if a.out:
        need(a.out.resolve()==HERE/'review.json','review output boundary');a.out.write_bytes((json.dumps(res,indent=2,sort_keys=True)+'\n').encode())
    print(json.dumps(res))
if __name__=='__main__':run()
