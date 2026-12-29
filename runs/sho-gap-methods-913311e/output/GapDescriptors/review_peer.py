"""Compare peer's data records (never its executable) to fresh independent PE derivation."""
import argparse
from collections import Counter
from hashlib import sha256
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
import descriptor_check as d


def run(root,peer):
    eligible,f=d.derive(root);im=d.Image(d.signed(root,d.IMAGE));raw={name:(peer/name).read_bytes() for name in ('proposed.tsv','origins.tsv','contacts.tsv','held.tsv')}; d.verify_subset(raw['proposed.tsv'],sha256(f['proposed.tsv']).hexdigest(),eligible);d.need(raw['proposed.tsv']==f['proposed.tsv'],'complete roster differs')
    origin=d.records(f['origins.tsv']);methods={int(r['w1_line']):r for r in d.records(f['method-details.tsv'])};dispatch=d.records(d.signed(root,d.W1+'dispatch.tsv'));w1={src:d.records(d.signed(root,d.W1+src+'.tsv')) for src in ('members','slots','protocols')};peers={}
    for row in d.records(raw['origins.tsv']):
        key=row['source'],int(row['line']);d.need(key not in peers,'peer duplicated physical line');peers[key]=row
    for r in origin:
        src=r['source'];n=int(r['w1_line']);p=peers.pop((src,n));t=d.h(r['entry']);o=w1[src][n-2]
        expected={k:r[k] for k in ('entry','scope','name','role','type_va','type_name_va')}
        expected.update(cell=r['cell_va'],cell_file=r['cell_file_offset'],target_file=hex(im.offset(t,1,d.TEXT)),witness=r['w39_witness'])
        if src=='members':
            m=methods[n];selector,=[q for q in dispatch if q['type']==r['scope'] and q['operation']=='get'];consumers=sorted({q['type'] for q in dispatch if q['map_va'] and d.h(q['map_va'])==d.h(m['map'])})
            expected.update(key_va=m['key_name_va'],native_name=m['native_name'],native_name_va=m['native_name_va'],flags=m['flags'],map_va=m['map'],map_consumers=';'.join(consumers),get_route=selector['route'],wrapper=hex(d.h(selector['wrapper_va'])),wrapper_map_literal=hex(d.h(selector['map_load_va'])+1),key_literal=hex(d.h(o['key_push_va'])+1),getter_literal=hex(d.h(m['getter_origin'])+1),writer_map_literal=hex(d.h(o['map_load_va'])+1),registry_key_literal=hex(d.h(o['name_helper_call_va'])-9),getter=m['getter'],descriptor_literals=','.join(x for x in (m['descriptor_field'],m['second_descriptor_field']) if x))
            for address,word in ((expected['key_literal'],expected['key_va']),(expected['getter_literal'],expected['getter']),(expected['wrapper_map_literal'],expected['map_va']),(expected['writer_map_literal'],expected['map_va']),(expected['registry_key_literal'],expected['key_va'])):
                im.exact(d.h(address),d.ptr(d.h(word)),d.TEXT)
        else:
            table=r['table_or_map_va'] or r['type_va'];expected.update(table_field=o.get('table_field',''),table_link=r['type_field_va'],table=table,field_offset=hex(d.h(r['cell_va'])-d.h(table)))
        for k,v in p.items():
            if k not in ('source','line'):d.need(v==expected.get(k,''),f'peer differs: {src}:{n} field {k}')
    d.need(not peers,'peer extra origin')
    # Every file offset, section, mapped VA, target, role and alias multiplicity.
    status={'getter_primary':'w39_primary_descriptor','getter_secondary':'same_getter_second_descriptor','type_table_link':'recorded_protocol_root','unresolved_metadata_word':'unresolved_metadata_word','unresolved_noncode_word':'unresolved_data_body_word'}
    def tuple_(row):
        rtype=row.get('domain','body'); e=d.h(row['entry']); base=d.h(row['domain_start']) if rtype=='metadata' else e;va=d.h(row['source']);word=d.h(row['word']);section=row['section'];pos=im.offset(va,4,(section,));return e,rtype,base,word-base,word,pos,section,va,row['decision']
    mine=Counter(tuple_(r) for name in ('contacts.tsv','resource-contacts.tsv') for r in d.records(f[name]) if r['decision']!='signed_registration_cell');theirs=Counter()
    for r in d.records(raw['contacts.tsv']):
        tup=(d.h(r['entry']),r['kind'],d.h(r['base']),d.h(r['delta']),d.h(r['value']),d.h(r['source_file']),r['section'],d.h(r['source_va']),status[r['status']]);theirs[tup]+=1
    d.need(mine==theirs,'peer alias/contact role/detail or multiplicity differs')
    holds={r['entry']:r['reason']for r in d.records(f['holds.tsv'])};peer_holds=d.records(raw['held.tsv']);d.need(len(peer_holds)==len(holds),'peer hold count');translate={'incomplete_or_uncontained_do_not_clip':{'incomplete_or_outside','outside_seed_limit'},'unresolved_data_body_word':{'unresolved_noncode_word'},'unresolved_metadata_word':{'unresolved_metadata_word'}}
    for r in peer_holds:d.need(set(r['reasons'].split(';'))==set.union(*(translate[q] for q in holds.pop(r['entry']).split(';'))),'peer hold category')
    d.need(not holds,'peer omitted hold')
    print('CHECK GapProvenance: OK');print(f'{len(origin)} full W1/W39 origin records, {sum(mine.values())} nonregistration contact records, {len(peer_holds)} holds; {len(eligible)} identical ordered eligible ranges.')
    for n,b in raw.items():print(n,sha256(b).hexdigest())


if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('--root',type=Path,required=True);parser.add_argument('--peer',type=Path,required=True);a=parser.parse_args();run(a.root,a.peer)
