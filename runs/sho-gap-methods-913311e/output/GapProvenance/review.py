"""Reciprocal review using inert peer reports and independently pinned records."""
import csv
import hashlib
import json
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import provenance as p

ROOT = Path('.')
PEER = HERE.parent / 'GapDescriptors'
SITES = {
    'sho-backward-methods-913311e': 'b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d',
    'sho-player-method-913311e': '237e1e27739d36c1288f166431385734750bfc8f334f0e14bbfbedad79cf4915',
}


def read(name):
    with (PEER/(name+'.tsv')).open('r', encoding='ascii', newline='') as stream:
        return list(csv.DictReader(stream, delimiter='\t'))


def check_sites(expected):
    # Explicit stops remain evidence only, not valid emitted transfers.
    for run, pin in SITES.items():
        records = {k.encode(): v for k,v in expected.items()}
        digest = hashlib.sha256()
        with (ROOT/'runs'/run/'generated/sites.tsv').open('rb') as stream:
            for line in stream:
                digest.update(line)
                key = line.partition(b'\t')[0]
                if key not in records:
                    continue
                pc, size, _, owner, mnemonic, kind, target, reason = line.rstrip(b'\n').decode('ascii').split('\t')
                p.require((size,mnemonic,owner,kind,target,reason) == records.pop(key), f'{run} site {pc}')
        p.require(not records and digest.hexdigest() == pin, 'prior witnesses '+run)


def compare():
    im = p.Image(p.pinned(ROOT, p.PE))
    seeds = {p.number(r['entry']): r for r in p.rows(ROOT, p.W42+'seeds.tsv')}
    origins, metadata, known = p.registrations(ROOT, im, seeds)
    bodies, body, reasons = p.geometry(ROOT, im, seeds)
    p.require(p.roster(bodies, reasons) == (PEER/'source-only.tsv').read_bytes(), 'source-only ceiling')
    hits = p.contacts(im, seeds, metadata, known, body, reasons)
    proposed = p.roster(bodies, reasons)
    p.require(proposed == (PEER/'proposed.tsv').read_bytes(), 'metadata ceiling')
    held = read('holds')
    normalize = {'unresolved_data_body_word': {'unresolved_noncode_word'},
                 'unresolved_metadata_word': {'unresolved_metadata_word'},
                 'incomplete_or_uncontained_do_not_clip': {'incomplete_or_outside','outside_seed_limit'}}
    p.require(len(held) == len(reasons) and {p.number(r['entry']): normalize[r['reason']] for r in held} == reasons, 'hold reasons')
    loc = p.unique(p.rows(ROOT, p.W39+'checks/locations38.tsv'), 'target')
    labels = dict(enumerate(p.rows(ROOT, p.W39+'labels.tsv'), 2))
    members = dict(enumerate(p.rows(ROOT, p.W1+'members.tsv'), 2))
    setter_maps = {(r['type'],r['map_va']) for r in p.rows(ROOT, p.W1+'dispatch.tsv') if r['operation']=='set' and r['map_va']}
    labels_by_key = {(r['source'],r['role'],r['line']):i for i,r in labels.items()}
    theirs = p.unique(read('origins'), 'cell_va')
    details = p.unique(read('method-details'), 'w1_line')
    witnesses = {}
    for r in origins:
        row = theirs.pop(r['cell'])
        for a,b in [('entry','entry'),('source','source'),('line','w1_line'),('scope','scope'),('name','name'),('role','role'),
                    ('type_va','type_va'),('type_name_va','type_name_va'),('witness','w39_witness'),('cell_file','cell_file_offset')]:
            p.require(r[a] == row[b], 'peer origin field '+a)
        w39 = labels_by_key[(r['source'],r['role'],r['line'])]
        p.require(int(row['w39_line']) == w39 and p.number(row['entry']).to_bytes(4,'little').hex() == row['cell_bytes'], 'peer W39 line / value')
        if r['role'] == 'method':
            m = members[int(r['line'])]
            d = details.pop(r['line'])
            for a,b in [('entry','entry'),('scope','scope'),('name','script_name'),('key_va','key_name_va'),('map_va','map'),
                        ('getter','getter'),('witness','descriptor'),('native_name','native_name'),('native_name_va','native_name_va'),('flags','flags')]:
                p.require(r[a] == d[b], 'peer descriptor field '+a)
            p.require(d['doc_word'] == '0x0' and p.number(d['getter_origin'])+1 == p.number(r['getter_literal']), 'getter literal')
            p.require(','.join(filter(None, [d['descriptor_field'],d['second_descriptor_field']])) == r['descriptor_literals'], 'getter sites')
            for role, prefix in [('getter','getter'),('setter_diagnostic','setter')]:
                label = labels[labels_by_key['members',role,r['line']]]
                p.require((label['scope'],label['name'],label['target'],label['witness']) ==
                          (r['scope'],r['name'],d[prefix],d[prefix+'_origin']), 'accessor role')
            p.require(p.number(d['diagnostic_va']) == p.number(m['diagnostic_va']) and int(d['has_own_set_selector']) == ((r['scope'],m['map_va']) in setter_maps), 'diagnostic dispatch')
            for field in r['descriptor_literals'].split(','):
                witnesses[hex(p.number(field)-1)] = ('5','PUSH','','native','','')
                witnesses[hex(p.number(field)+4)] = ('5','CALL','','stop','0x6f94a0','call-unowned-resume')
            root, table = hex(p.number(r['type_va'])+72), r['map_va']
        elif r['role'] == 'protocol':
            root, table = r['table_link'], r['table']
        else:
            root = table = ''
        p.require((root,table) == (row['type_field_va'],row['table_or_map_va']), 'peer table root')
    p.require(not theirs and not details, 'extra peer origins')
    getter_sites = read('getter-sites')
    p.require(len(getter_sites) == len(witnesses) and {r['site']:tuple(list(r.values())[1:]) for r in getter_sites} == witnesses, 'site discrepancy')
    check_sites(witnesses)
    diag = p.unique(read('diagnostics'), 'w39_line')
    absent = 0
    count = len(diag)
    for i, r in labels.items():
        if r['role'] != 'setter_diagnostic':
            continue
        d = diag.pop(str(i))
        m = members[int(r['line'])]
        historic = loc[r['target']]
        own = (m['map_anchor'],m['map_va']) in setter_maps
        absent += not own
        p.require(tuple(d.values()) == (str(i), r['line'],r['scope'],r['name'],r['witness'],r['target'],hex(p.number(m['diagnostic_va'])),
                                       'unowned', historic['owner'],historic['band'],historic['line'],str(int(own)),'diagnostic_only')
                  and historic['status']=='unowned' and m['setter_evidence']=='read_only_diagnostic', 'setter diagnosis')
        p.require(im.word(p.number(r['witness'])+1, '.text') == p.number(r['target']) and im.word(p.number(r['target'])+14, '.text') == p.number(d['diagnostic_va']), 'diagnostic literals')
    p.require(not diag, 'extra peer diagnostics')
    kind = {'w39_primary_descriptor':'getter_primary','same_getter_second_descriptor':'getter_secondary',
            'recorded_protocol_root':'type_table_link','unresolved_metadata_word':'unresolved_metadata_word',
            'unresolved_data_body_word':'unresolved_noncode_word'}
    seen = Counter()
    for c in read('contacts')+read('resource-contacts'):
        if c['decision'] == 'signed_registration_cell':
            seen[(c['entry'],c['source'])] += 1
        else:
            seen[(c['entry'],c.get('domain','body'),c['domain_start'],c['word'],c['source'],c['section'],kind[c['decision']])] += 1
    expected = Counter((r['entry'],r['cell']) for r in origins)
    expected.update((c['entry'],c['kind'],c['base'],c['value'],c['source_va'],c['section'],c['status']) for c in hits)
    p.require(seen == expected, 'peer contact coordinates')
    return dict(origins=len(origins), contacts=sum(expected.values()), owner_site_sources=list(SITES), prior_sites=len(witnesses),
                setter_diagnostics=count, missing_own_set=absent, held=len(held), proposed_sha=p.sha(proposed),
                peer_verifier=p.sha((PEER/'descriptor_check.py').read_bytes()))


if __name__=='__main__':
    print(json.dumps(compare(), sort_keys=True))
