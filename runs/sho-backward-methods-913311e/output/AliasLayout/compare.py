"""Compare independent data artifacts, never import or execute the partner's producer."""
import argparse
from collections import Counter, defaultdict
from pathlib import Path
import json
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
import layout as L


def readrows(path):return L.dicts(path.read_bytes())

def project(rows,fields):return [tuple(r[s] for s in fields.split()) for r in rows]

def equal_rows(left,lf,right,rf):
    a=project(left,lf);b=project(right,rf)
    L.need(len(a)==len(b),f'{lf}: count {len(a)} != {len(b)}')
    for i,(ra,rb) in enumerate(zip(a,b),2):L.need(ra==rb,f'{lf}:{i}: {ra} != {rb}')

def check(root,ours,peer):
    f=ours/'full'; al=lambda k:readrows(f/(k+'.tsv')); bp=lambda k:readrows(peer/(k+'.tsv')); result=L.unambiguous_json((f/'projection.json').read_bytes()); selected={int(t,16) for t in result['selected']}; sites=readrows(ours/'all-cases.tsv'); labels=al('labels');refs=al('refs');methods=al('methods');hashes=readrows(ours/'projected-files.tsv')
    cols=' '.join(L.AH);before='before_status before_owner before_band before_line before_symbol';after=before.replace('before','after')
    L.compare((ours/'proposed.tsv').read_bytes(),(peer/'proposed.tsv').read_bytes(),'private proposals')
    scope=bp('scope');equal_rows(methods,cols+' export_line w39_references',scope,cols+' export_line w39_refs')
    L.need({int(s['entry'],16) for s in scope if s['selected']=='1'}==selected,'scope membership')
    w1=readrows(root/'runs/sho-wave1-913311e/output/BindingIndex/bindings_ext.tsv'); L.need(all(r['w1_direct']==w1[int(r['export_line'])-2]['direct_script_sites'] for r in scope),'W1 direct counts')
    equal_rows([r for r in al('functions') if r['selection']=='selected'],' '.join(L.GH),bp('added-functions'),' '.join(L.GH))
    equal_rows(sites,'entry pc size ops mnemonic before_kind target before_reason after_owner after_kind',bp('sites'),'entry pc size ops form cold_kind target cold_reason projected_owner projected_kind')
    equal_rows(sites,'entry pc band before_line before_symbol after_line after_symbol',bp('cases'),'entry pc band before_line before_symbol after_line after_symbol')
    outgoing=[r for r in al('call_sites') if r['after_kind_or_stop']=='ordinary-call'];equal_rows(outgoing,'registered_entry pc target lexical_resume',bp('edges'),'owner pc target resume')
    equal_rows(labels,' '.join(L.LH)+' '+before+' '+after,bp('labels'),' '.join(L.LH)+' before owner_before band_before line_before symbol_before after owner_after band_after line_after symbol_after')
    equal_rows(refs,'source_line export_line role target before_status after_status',bp('refs'),'source_line export_line role target before after')
    loc={int(r['target'],16):r for r in labels}
    for stage,name in [('before','cold-locations'),('after','locations')]:
        equal_rows([loc[k] for k in sorted(loc)],f'target {stage}_status {stage}_owner {stage}_band {stage}_line',bp(name),'target status owner band line')
    # Compare all selected and explicitly unselected geometric blocks, including the contiguous wrapper split.
    segments=defaultdict(list)
    for row in sites:
        e=int(row['entry'],16);pc=int(row['pc'],16);size=int(row['size']);bs=segments[e]
        if not bs or bs[-1][1]!=pc or pc==e:bs.append([pc,pc+size,row['before_symbol']])
        else:bs[-1][1]+=size
    possible=[(cold,hex(a),hex(z),hex(e),L.sym(a,e),str(int(e in selected))) for e,bs in segments.items() for a,z,cold in bs]
    L.compare(possible,project(bp('blocks'),'cold_symbol start end_exclusive owner projected_symbol selected'),'all possible vs selected blocks')
    # Exhaust all aligned and unaligned offsets independently; only scoped target values are retained.
    pe=L.pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe',L.PE);sections=L.pe_sections(pe);view=memoryview(pe);windows={a:e for e,d in L.PAIRS.items() for a in range(d,e+9)}; words=defaultdict(list)
    for alignment in range(4):
        width=(len(view)-alignment)//4*4
        for j,(v,) in enumerate(struct.iter_unpack('<I',view[alignment:alignment+width])):
            if v in windows:words[windows[v]].append((alignment+j*4,v))
    witness={}
    for r in methods:
        e=int(r['entry'],16);a=int(r['registration'],16)+1;fpos=[off+a-lo for lo,hi,size,off in sections.values() if lo<=a<=min(hi,lo+size)-4]; L.need(len(fpos)==1,'ambiguous root section');witness[e]=fpos[0]
    wordrows=[(hex(e),hex(off),hex(t),'registration' if off==witness[e] and t==e else 'veto') for e in L.PAIRS for off,t in sorted(words[e])];L.compare(wordrows,project(bp('raw-words'),'entry file_offset target classification'),'all overlapping word collisions')
    changes={('generated/'+r['file']):(r['before_sha256'],r['projected_sha256']) for r in hashes if r['before_sha256']!=r['projected_sha256']}
    changes['export/functions.tsv']=(L.F,result['post_owners_sha']);g=root/'runs/sho-string-sentinels-913311e/generated';cat=L.unambiguous_json(L.pinned(g/'generated.json',L.C)); prog=L.unambiguous_json(L.pinned(g/'program.json',cat['files']['program.json']));prog['functions']=result['functions'];prog['orphan_instructions']=result['orphan_sites'];prog['blocks']=result['blocks'];prog['kinds']['stop']=result['stops'];prog['kinds']['call']+=len(outgoing);prog['stops']['call-unowned-resume']-=len(outgoing);prog['functions_with_stops']+=sum(int(r['stops'])>0 for r in al('functions') if r['selection']=='selected')
    psha=L.digest((json.dumps(prog,indent=2)+'\n').encode());changes['generated/program.json']=(cat['files']['program.json'],psha);L.compare({r['path']:(r['cold_sha256'],r['projected_sha256']) for r in bp('projection')},changes,'all changed source/catalog bytes')
    return dict(private_proposal_sha=result['approved_sha'],scoped_cases=len(sites),functions=len(selected),active_edges_added=len(outgoing),eligible_and_held_blocks=len(possible),all_overlapping_words=len(wordrows),unaccounted_words=sum(x[3]=='veto' for x in wordrows),changed_files=len(changes),projected_program_json_sha=psha,distinct_locations=len(loc),label_rows=len(labels),source_rows=len({r['source_line'] for r in refs}),role_join_rows=len(refs),preserved_unresolved=[r['source_line'] for r in refs if not r['export_line']])

if __name__=='__main__':
    argv=argparse.ArgumentParser(description=__doc__,allow_abbrev=False);argv.add_argument('--root',type=Path,required=True);argv.add_argument('--ours',type=Path,required=True);argv.add_argument('--peer',type=Path,required=True);a=argv.parse_args()
    try:print(json.dumps(check(a.root,a.ours,a.peer),sort_keys=True,indent=2))
    except (ValueError,OSError,KeyError,IndexError) as err:sys.exit('DIFFERENT: '+str(err))
