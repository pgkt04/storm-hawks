"""Join AlignEntry's independently PE-derived records to AlignGuard's W28 ledger-first receipts."""
import argparse
import csv
import hashlib
import io
import json
from pathlib import Path


def need(ok,why):
    if not ok:raise ValueError(why)


def sha(buf):return hashlib.sha256(buf).hexdigest()


def cross_summary(own,source):
    raw=(own/'receipt.json').read_bytes();a=json.loads(raw);b=json.loads(source);pool=sha((own/'proposed.tsv').read_bytes());holds=sha((own/'continuation_holds.tsv').read_bytes())
    need(a['baseline_sites']==b['baseline_sites'] and a['baseline_catalog']==b['baseline_catalog'] and pool==b['proposal_sha']==b['peer']['matched_proposal'] and b['peer']['receipt_sha']==sha(raw),'peer summary not over this exact immutable baseline and local receipt')
    counts={}
    for r in a['holds'].values():counts[r['reason']]=counts.get(r['reason'],0)+1
    need(b['holds']=={'import-value':counts['import value, not invocation'],'no-adjacent-literal-pair':counts['not an immediate 32-bit stack PUSH'],'not-immediate-add-esp-8':counts['not immediate ADD ESP,8 at return PC'],'unlisted-gap':len(a['extra_ff15'])},'physical refusal counts')
    roles={'ebp':0,'ebx':0,'esp':0,'self':0};bytes_total=0;tiles=0
    for w in a['collars'].values():
        use=w['items'][-1]['bytes'];roles['ebp' if use.startswith('8945') else 'esp' if use.startswith('894424') else 'self' if use=='85c0' else 'ebx']+=1
        bytes_total+=int(w['end'],16)-int(w['items'][0]['pc'],16);tiles+=len(w['items'])
    need(roles==b['consumers'] and bytes_total-len(a['collars'])==b['interior_bytes'] and tiles==b['instructions']==b['peer']['matched_tiles'],'role/extent/tile mismatch')
    def hazard(offset):
        if offset in range(4,8):return 'ecx'
        if offset in range(8,12):return 'edx'
        if offset in range(0x1200,0x1210):return 'xmm0'
        raise ValueError(f'unreviewed peer operand {offset:#x}')
    ours={(pc,hazard(z[2]),c['pc']) for pc,cc in a['continuations'].items() for c in cc['unsafe_input'] for z in c['syntax']};theirs={(p,n,v) for p,listings in b['suffix_holds'].items() for n,v in listings}
    need(holds==b['continuation_holds_sha'] and ours==theirs and len(a['raw_only_relative_patterns_inside_listed_instructions'])==b['relative_noise'],'continuation observations differ')
    return dict(summary_sha=sha(source),own_receipt_sha=sha(raw),physical_holds=b['peer']['matched_physical_holds'],tiles=tiles,bytes=bytes_total,local_proposal_sha=pool,continuation_holds_sha=holds,exact_hazards=len(ours),scope='independent published projections and hazard operands')


def review(own,peer):
    local=(own/'proposed.tsv').read_bytes();theirs=(peer/'proposed.tsv').read_bytes();need(local==theirs,'proposal tuples differ')
    mine=(own/'receipt.json').read_bytes();other=(peer/'receipt.json').read_bytes();a=json.loads(mine);b=json.loads(other)
    need(a['baseline_sites']==b['summary']['baseline_sites'] and a['baseline_catalog']==b['summary']['baseline_catalog'] and a['collars'].keys()==b['windows'].keys(),'different baseline/windows')
    def by_pc(d):return {r['pc']: r for r in csv.DictReader(io.StringIO((d/'holds.tsv').read_text(encoding='ascii')),delimiter='\t')}
    x,y=by_pc(own),by_pc(peer);need(x.keys()==y.keys() and all(r['owner']==y[k]['owner'] for k,r in x.items()),'physical holds differ')
    tiles=0;bytecount=0
    for pc,w in a['collars'].items():
        other_window=b['windows'][pc];need(other_window['end']==w['end'] and other_window['first']==w['items'][0]['pc'],'collar endpoints differ')
        need(len(w['items'])==len(other_window['tiles'])==5,'not a five-instruction collar')
        for item in w['items']:
            v=item['pc'];size=len(bytes.fromhex(item['bytes']));ir=[int(v,16),size,item['mnemonic'],item['graph']];whole=json.dumps(ir,separators=(',',':')).encode('ascii');want=[size,item['mnemonic'],len(item['graph']),item['bytes'],item['width_selectors'],sha(whole)]
            need(other_window['tiles'][v]==want,f'raw/IR/selector/record identity {v}')
            bytecount+=size;tiles+=1
    our_src={item[1] for item in a['raw_only_relative_patterns_inside_listed_instructions']};their_src={item[0] for item in b['relative_noise']};need(our_src==their_src,'relative byte-coincidence origins')
    hold=(own/'continuation_holds.tsv').read_bytes();need(hold==(peer/'continuation_holds.tsv').read_bytes(),'continuation veto tuples differ')
    # Join each first stale register input, not only the excluded PC. Compare
    # endpoints, not branch feasibility or a presumed return value.
    p_edges={(k,v) for k,reads in b['summary']['suffix_holds'].items() for _,v in reads}
    a_edges={(k,x['pc']) for k,row in a['continuations'].items() for x in row['unsafe_input']}
    need(p_edges==a_edges,'first stale-input witnesses differ')
    root=a['initializer']['w28_constructor_entry'];peer_root=b['constructor']
    need(a['initializer']['traversal_assumed'] is False and root['root']==peer_root['owner'] and root['first_site']==peer_root['site'] and root['slot_va']==peer_root['slot'] and int(root['slot_index'])==peer_root['index'],'constructor identity')
    return dict(own_receipt=sha(mine),peer_receipt=sha(other),peer_analyzer=sha((peer/'entry.py').read_bytes()),matched_fields=9,matched_tuples=len(a['collars']),matched_tiles=tiles,matched_bytes=bytecount,matched_holds=len(x),matched_noise_sources=len(our_src),matched_clobber_witnesses=len(a_edges),proposal_sha=sha(local),continuation_holds_sha=sha(hold),root=root['root'],slot=root['slot_va'])


if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__);group=ap.add_mutually_exclusive_group(required=True);group.add_argument('--peer',type=Path);group.add_argument('--summary',type=Path);a=ap.parse_args()
    try:print(json.dumps(cross_summary(Path(__file__).parent,a.summary.read_bytes()) if a.summary else review(Path(__file__).parent,a.peer),sort_keys=True))
    except (ValueError,KeyError,OSError) as e:raise SystemExit('refused: '+str(e))
