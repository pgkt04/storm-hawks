"""Crosswalk two W40 receipts as data, not sibling code. Run from the repository root."""
from collections import Counter
import hashlib
import json
import sys
from pathlib import Path

HOME = Path(__file__).resolve().parent
PEER = HOME.parent/'WordOrigins'
BASE = Path('runs/sho-backward-methods-913311e/generated')
SOURCES = {'opcode + low three rel32 bytes':'opcode-and-first-three-displacement-bytes',
           'complete rel32 field, not an RVA':'four-byte-relative-displacement',
           'separate named Catch_All VA address-taken, not registration+4':'absolute-catch-label-not-image-relative',
           'RVA record witness; table identity requires separate verification':'preserved-RVA-record-not-absolute-pointer',
           'separate retained address-taken PUSH':'PUSH-immediate-data',
           'named entry PUSH immediate':'PUSH-immediate-data',
           'retained registration slot':'blocked-registration-array-slot',
           'field[0] high half + field[1] ordinal low half':'cross-DWORD-array-fields',
           'unaligned cross-field data, no named entry asserted; held':'held-cancel-RVA-shape-across-aligned-data-words',
           'UTF16LE eI split':'UTF16LE-version-resource-key-pair',
           'supplemental PUSH literal':'PUSH-immediate-data',
           'supplemental MOV literal; descriptor virtual only':'MOV-immediate-data'}


def equal(x,y,name):
    if x!=y:
        raise ValueError((name,x,y))


def digest(b):
    return hashlib.sha256(b).hexdigest()


def compare(mine,theirs):
    a = (HOME/mine).read_bytes()
    b = (PEER/theirs).read_bytes()
    d,p = json.loads(a),json.loads(b)
    s = d['summary']
    equal(p['selected'],s['player_proposed'],'selection')
    equal(len(p['changed_rows']),s['changed'],'projection size')
    equal(p['prospective_sites_sha256'],s['projection_sites'],'sites')
    equal(s['projection_owners'].encode() in b,True,'owner hash')
    for k in ('approved','catalog','image','index','listing','sites'):
        equal(p['input_digests']['baseline_sites' if k=='sites' else k],s['seals'][k],k)
    equal(p['scans']['listing_rows'],s['rows'],'listing')
    equal(p['scans']['all_four_byte_offsets'],s['raw_windows'],'raw extent')
    equal(p['local_varnode_offset_numerals']['counter'],[['unique','0x4ff00',1,s['nonaddress_coincidences']['unique:0x4ff00']]],'nonaddress')
    equal(p['array_witness']['whole_export_RAM_width_counts'],s['ram_widths'],'RAM widths')
    equal(Counter(x['source'] for x in p['raw']),Counter(d['raw'].keys()),'raw starts')
    for x in p['raw']:
        src = x['source']
        y = d['raw'][src]
        tile = x['matched_listing_tile']
        equal((x['word'],x['bytes'],x['section'],x['file_offset'],x['role'],tile and tile['pc']),
              (y['numeral'],y['bytes'],y['section'],y['file_offset'],SOURCES[y['role']],y['destination_tile']),src)
        equal(x['interpretation']=='RVA-shape',y['domain']=='RVA-shape-only',src)
        equal(x['matched_address'],hex(int(y['numeral'],16)+(0x400000 if y['domain']=='RVA-shape-only' else 0)),src)
        w = x['witness']
        if 'resolved' in y:
            equal((w['stored'],w['separate_resolved_VA'],w['sole_PUSH']['pc'],w['address_taken_and_held'],w['requires_separate_full_table_identity']),
                  (y['numeral'],y['resolved'],y['installer'],True,True),src)
        if src=='0x687338':
            z=y['envelope']
            equal(w['original_CallEdge'],[z['site'],z['target'],z['resume']],src)
            equal((w['cover']['owner'],w['cover']['pe_bytes'],w['literal_equals_typed_address']),
                  (z['owner'],z['bytes'],False),src)
    expected = Counter()
    for src,hits in d['typed'].items():
        for r in hits:
            role = {'STORE':'typed-return-label','CBRANCH':'typed-cbranch','CALL':'typed-call','BRANCH':'typed-branch',
                    'COPY':'pushed-literal-data' if r['mnemonic']=='PUSH' else 'typed-literal-copy-0'}[r['op']]
            expected[(src,r['value'],r['mnemonic'],r['op'],r['op_index'],str(r['varnode']),r['space'],r['width'],role,r['role']=='separate-VA-not-RVA')] += 1
    got = Counter((r['source'],r['word'],r['mnemonic'],r['operator'],r['op_index'],r['field'],r['space'],r['width'],r['role'],r['interpretation']=='RVA-shape') for r in p['typed'])
    equal((expected-got,got-expected),(Counter(),Counter()),'typed records')
    held = [r for r in p['typed'] if r['source'] in s['computed_stops']]
    equal([(r['source'],r['word'],r['source_kind'],r['source_reason'],r['ordinary_baseline_call_record'],r['execution_authorized']) for r in held],
          [('0x44fe97','0x44fe99','stop','not-near-direct-call',False,False),('0x44feb1','0x44feb3','stop','not-near-direct-call',False,False)],'held coordinates')
    equal([(r['source'],r['bytes'],r['target'],r['containers'][0]['pc'],r['containers'][0]['pe_bytes'],r['role']=='listed-relative-record') for r in p['serialized_relative_patterns']],
          [(r['source'],r['bytes'],r['value'],r['container'],r['container_bytes'],r['role']=='typed-internal-edge') for r in d['relative']],'relative windows')
    equal([(r['source'],r['target']) for r in p['baseline_ledger_targets']],
          [(r['source'],r['value']) for r in d['relative'] if r['role']=='typed-internal-edge'],'ledger')
    cat = (BASE/'generated.json').read_bytes()
    equal(digest(cat),'096d298668de0944f70db195a4cac88372b27d1c7bae4914fd059645b38e3b66','W40 generated')
    code = (BASE/'program.cpp').read_bytes()
    equal(digest(code),json.loads(cat)['files']['program.cpp'],'program')
    equal(code.count(b'\n{0x687338,0x68b710,0x68733d},\n'),1,'original call')
    return dict(own=digest(a),peer=digest(b),selected=p['selected'],sites=s['projection_sites'],owners=s['projection_owners'],
                raw=len(d['raw']),typed=expected.total(),relative=len(d['relative']),unlicensed_coordinates=len(held),
                original_call=['0x687338','0x68b710','0x68733d'],W41_post=False)


def width_compare():
    a = (HOME/'widths.json').read_bytes()
    b = (PEER/'overlaps.json').read_bytes()
    own,peer = json.loads(a),json.loads(b)
    equal(own['sizes'],peer['RAM_width_counts'],'complete RAM width distribution')
    equal(own['memory_input_spaces'],peer['LOAD_STORE_pointer_space_counts'],'all LOAD/STORE pointer spaces')
    equal(own['explicit_literal_storage_overlaps'],len(peer['literal_LOAD_STORE_overlaps']),'literal overlap')
    equal([(r['site'],r['target'],r['mnemonic'],r['operator'],r['op_index'],r['input'],r['width'],r['numeric_overlap'][0])
           for r in own['lower_only_crossing']],
          [(r['source'],r['numeral'],r['mnemonic'],r['op'],r['op_index'],r['input_or_minus1_for_output'],r['size'],r['boundary_numeral'])
           for r in peer['overlaps']],'RAM width-only field crossings')
    matched = compare('identity.json','identity.json')
    observed = json.loads((PEER/'identity.json').read_bytes())['post']
    equal((observed['verified'],observed['actual_W41_post'],observed['authority'],observed['owners_sha256'],observed['projected_site_sha256']),
          (True,False,False,matched['owners'],matched['sites']),'unchanged W40 identity')
    return dict(own=digest(a),peer=digest(b),crossings=len(peer['overlaps']),identity=matched)


if __name__=='__main__':
    evidence = width_compare() if sys.argv[1:]==['--widths'] else [
        compare('primary.json','w40-proposed.json'),compare('identity.json','w40-empty.json')]
    print(json.dumps(evidence,indent=2))
