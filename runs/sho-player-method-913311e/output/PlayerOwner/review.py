"""Crosswalk peer data only against local proof and frozen inputs. Run from repo root."""
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
import owner as o
import json
from collections import Counter

D=o.D;P=D.parent/'PlayerExtent';root=Path('.')
log=D.parent.parent/'logs/PlayerExtent/W40-projection.json'
o.signed(P/'receipt.json','809e7160a0f4a7dd7058921d7bd4d38e4c7d7b61b3117eaf3541c7c9f869fbd6')
peer=json.loads(log.read_bytes());one=json.loads((D/'projection.json').read_bytes())
need=o.need

def peer_rows(name):return o.rows(o.signed(P/name,peer['evidence_sha256'][name]))
def own(name):return o.rows((D/name).read_bytes())
def compare(a,b,ak,bk):
    aa=Counter(tuple(x[k] for k in ak.split()) for x in a);bb=Counter(tuple(x[k] for k in bk.split()) for x in b)
    need(aa==bb,(ak,(aa-bb).most_common(2),(bb-aa).most_common(2)))

need(peer['baseline_sites']==one['baseline'] and peer['baseline_owners']==o.W40 and not peer['runtime_authorized'] and not peer['post_checked'],'pre context')
need(peer['owner_sha256']==one['projected_sha256']['owners'] and peer['sites_sha256']==one['projected_sha256']['sites'] and peer['generated_functions_sha256']==one['projected_sha256']['functions'],'projection')
body=peer_rows('body.tsv');tiles=own('tiles.tsv')
for a,b in zip(body,tiles,strict=True):
    need(a['size']==str(len(bytes.fromhex(b['bytes']))) and set(a['local_successors'].split(','))==set(b['structural_successors'].split(',')),a['pc'])
compare(body,tiles,'entry pc mnemonic ops bytes selector_widths_hex producer_line_sha256 old_kind old_reason direct_target','entry pc mnemonic ops bytes widths producer_line_sha256 kind reason target')
compare(peer_rows('uses.tsv'),own('uses.tsv'),'entry export_line label_physical_line source_line script record_file_offset scope candidate_phases script_line load_offset member_offset call_offset origin spelling','extended_target_va export_line label_line source_line script record_file_offset qualified_scope candidate_phases line load_offset member_offset call_offset origin spelling')
family=peer_rows('family.tsv')
compare(family,own('origins.tsv'),'root slot target name_va module_va receiver cleanup','root slot entry member_ptr module_ptr record companion')
compare(peer_rows('collisions.tsv'),own('aliases.tsv'),'entry storage_va numeric_word containing_body_site offset_in_site containing_mnemonic','entry cell word containing_pc offset mnemonic')
calls=peer_rows('calls.tsv');regs=peer_rows('registration.tsv')
actual=[(e,*c) for name,z in one['observed'].items() for e in [z['entry']] for c in z['ordinary']]
need(Counter(actual)==Counter((r['entry'],r['pc'],r['t'],r['published_successor'],r['target_owner']) for r in calls),'triples')
pe=o.Image(o.signed(root/'Storm Hawks Sky Race/dev/game/sho.exe',o.IMAGE))
pcs={int(r['pc'],0) for r in regs+tiles}|{int(r['registrar_call'],0) for r in family}
proof=o.listing(root,pe,pcs|{0x65a6ac,0x65a6b0,0x65a6b7})
for r in regs:
    _,_,b,d,w=proof[int(r['pc'],0)];need([b.hex(),d,w.hex()]==[r['bytes'],r['producer_line_sha256'],r['selector_widths_hex']],'registration '+r['pc'])
for r in family:
    pc=int(r['registrar_call'],0);_,ops,b,d,w=proof[pc];o.direct(pc,ops,b,0x65a6a0);need(d==r['producer_line_sha256'] and pc==int(r['root'],0)+20,'registrar')
for r in peer_rows('descriptor.tsv'):
    a=int(r['address'],0);b=bytes.fromhex(r['bytes']);n=len(b) or int(r['literal_or_coordinate'],0)-a
    bit=pe.at(a,n,'.text' if a<0x8a4000 else '.rdata')
    digest=proof[a][3] if a in proof else o.sha(bit)
    need((not b or bit==b) and r['sha256']==digest,r['address'])
found=[]
for pc,(m,ops,b,d,w) in proof.items():
    for idx,(opcode,out,ins) in enumerate(ops):
        for i,(space,value,width) in enumerate(ins):
            if space in ('ram','const') and o.scoped(value):found.append((hex(pc),str(idx),opcode,'in'+str(i),space,hex(value),str(width)))
need(Counter(found)==Counter(tuple(r[k] for k in 'source ordinal operation field space observed width'.split()) for r in peer_rows('typed-contacts.tsv')),'typed fields')
G=root/'runs/sho-backward-methods-913311e/generated';cat=json.loads(o.signed(G/'generated.json',o.TRUSTED[o.W40][1]))
labels=o.rows(o.signed(root/'runs/sho-source-labels-913311e/labels.tsv','18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'))
# Every emitted case in both relevant bands which carries a W39 key or belongs to either frozen extent.
keys={r['target'] for r in labels}|{t['pc'] for t in tiles};loc={}
for key in ('bands/00430000.cpp','bands/00440000.cpp'):
    lines=o.signed(G/key,cat['files'][key]).decode().splitlines();scope=None
    for i,text in enumerate(lines,1):
        if text.startswith('Transfer '):scope=text.split()[1].split('(')[0]
        if text.startswith('case ') and text[5:-1] in keys:
            va=text[5:-1];addr=int(va,0);new=scope;shift=0
            if 0x43d3b0<=addr<0x440000:
                # +1 lower owner heading, +3 old arm close and +3 new named arm open.
                shift=1 if addr<o.PLAYER else 7
                if addr<o.PLAYER:new='part_0043d3b0'
                elif addr<=o.PLAYER+8:new='fn_0043d430'
            need(va not in loc,'unique case');loc[va]=(key,str(i),scope,str(i+shift),new)
remote=peer_rows('cases.tsv');targets={r['va']:tuple(r[k] for k in 'band baseline_line baseline_symbol projected_line projected_symbol'.split()) for r in remote}
need(len(remote)==len(targets) and targets==loc,('marker shift',len(loc),len(targets),list(loc.keys()-targets.keys())[:4]))
for state,name in [('base','labels_before'),('projection','labels_after')]:
    need(peer['labels'][state]['label-rows-entry']==one[name]['label_counts']['entry'],'labels')
need((P/'proposed.tsv').read_bytes()==(D/'proposed.tsv').read_bytes() and (P/'empty.tsv').read_bytes()==(D/'empty.tsv').read_bytes(),'packet')
print(json.dumps(dict(peer_sha256=o.sha(log.read_bytes()),peer_artifact_seals=peer['evidence_sha256'],tiles=len(tiles),cases=len(loc),family=len(family),calls=len(calls),typed_contacts=len(found),registration=len(regs),uses=len(own('uses.tsv')),collisions=len(own('aliases.tsv')),projection=one['projected_sha256'],runtime_authority=False),indent=2))
