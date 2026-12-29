"""Read tabular artifacts only. No imports or execution of partner code."""
import csv
import hashlib
import json
from pathlib import Path
import sys


def check(ok, tag):
    if not ok:
        raise ValueError(tag)


def table(root, name):
    with (root/name).open(encoding='ascii',newline='') as f:
        return list(csv.DictReader(f,delimiter='\t'))


def vals(row, fields):
    return tuple(row[k] for k in fields.split())


def compare(me, peer, baseline):
    full, other = me/'full',peer/'full'
    proposed = (me/'proposed.tsv').read_bytes()
    check(proposed==(peer/'proposed.tsv').read_bytes(), 'proposal')
    p = json.loads((other/'projection.json').read_bytes())
    check(hashlib.sha256(proposed).hexdigest()==p['approved_sha'],'selector digest')
    cold = json.loads((baseline/'generated.json').read_bytes())['files']
    written = table(full,'projection.tsv')
    check(written[0]['projected_sha256']==p['post_owners_sha'],'owner pin')
    edits = {r['path'].removeprefix('generated/'):r['projected_sha256'] for r in written[1:]}
    peerfiles = table(peer,'projected-files.tsv')
    check({r['file'] for r in peerfiles}=={n for n in cold if n.startswith('bands/')}|{'sites.tsv','functions.tsv','program.cpp','link_symbols.txt'}, 'peer hash coverage')
    for r in peerfiles:
        n = r['file']
        check(cold[n]==r['before_sha256'] and edits.get(n,cold[n])==r['projected_sha256'],n)
    basic = 'source line scope name role target witness'
    local = 'before owner_before symbol_before band_before line_before after owner_after symbol_after band_after line_after'
    remote = 'before_status before_owner before_symbol before_band before_line after_status after_owner after_symbol after_band after_line'
    labels = table(full,'labels.tsv')
    by_key = {}
    for a,b in zip(labels,table(other,'labels.tsv'),strict=True):
        check(vals(a,basic+' '+local)==vals(b,basic+' '+remote),'labels '+a['target'])
        if a['source']=='exports':
            by_key[vals(a,'line role target')] = vals(a,local)
    refs = table(full,'refs.tsv')
    for a,b in zip(refs,table(other,'refs.tsv'),strict=True):
        check(vals(a,'source_line export_line role target before after')==vals(b,'source_line export_line role target before_status after_status'),'role '+a['source_line'])
        key = vals(a,'export_line role target')
        check(vals(b,remote)==(by_key[key] if key[0] else ('',)*10), 'reference '+a['source_line'])
    scope = table(full,'scope.tsv')
    rowkeys = 'entry name registration slot destination ranges export_line'
    for a,b in zip(scope,table(other,'methods.tsv'),strict=True):
        check(vals(a,rowkeys+' w39_refs')==vals(b,rowkeys+' w39_references') and b['w39_aliases']=='1', 'method '+a['entry'])
        check(vals(b,remote)==by_key[a['export_line'],'method',a['entry']], 'method source '+a['entry'])
    cases = table(full,'cases.tsv')
    sites = table(full,'sites.tsv')
    for a,c,b in zip(sites,cases,table(peer,'all-cases.tsv'),strict=True):
        check(vals(a,'entry pc size ops form cold_kind projected_kind target cold_reason projected_owner')==
              vals(b,'entry pc size ops mnemonic before_kind after_kind target before_reason after_owner'), 'site '+a['pc'])
        check(not b['before_owner'] and b['after_reason']==('' if a['projected_kind']=='call' else a['cold_reason']), 'reason '+a['pc'])
        check(tuple(c.values())==tuple(b[k] for k in c), 'case '+a['pc'])
    parts = table(other,'parts.tsv')
    coords = {r['pc']:r for r in cases}
    check([r['start'] for r in table(full,'blocks.tsv')]==[r['pc'] for r in parts],'component boundaries')
    for r in parts:
        c = coords[r['pc']]
        fields = 'entry pc before_line before_symbol after_line after_symbol'
        check(vals(c,fields)==vals(r,fields) and c['band']==r['before_band']==r['after_band'], 'part '+r['pc'])
    holds = [r for r in sites if r['form']=='CALL']
    for a,b in zip(holds,table(other,'call_sites.tsv'),strict=True):
        check(vals(a,'entry pc target cold_reason')==vals(b,'registered_entry pc target before_stop'), 'call '+a['pc'])
        check(int(a['pc'],16)+int(a['size'])==int(b['lexical_resume'],16), 'resume '+a['pc'])
        check(b['after_kind_or_stop']==('ordinary-call' if a['projected_kind']=='call' else a['cold_reason']), 'disposition '+a['pc'])
    funcs = table(full,'added-functions.tsv')
    for a,b in zip(funcs,(r for r in table(other,'functions.tsv') if r['selection']=='selected'),strict=True):
        check(tuple(a.values())==tuple(b[k] for k in a),'new function '+a['entry_va'])
    return dict(selector=hashlib.sha256(proposed).hexdigest(),file_hashes=len(peerfiles),label_rows=len(labels),
                reference_roles=len(refs),sites=len(sites),methods=len(scope),new_functions=len(funcs),
                call_dispositions=len(holds),component_links=len(parts),new_calls=sum(r['projected_kind']=='call' for r in holds))


if __name__=='__main__':
    print(json.dumps(compare(*(Path(s) for s in sys.argv[1:])),sort_keys=True))
