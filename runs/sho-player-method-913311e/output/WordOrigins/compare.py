"""Independent row-for-row comparison of two inert W41 proof receipts, never a substitute for either proof."""
from collections import Counter
import hashlib
import json
from pathlib import Path
import sys


def check(ok,msg):
    if not ok:raise ValueError(msg)

def report(path):
    b=path.read_bytes();return json.loads(b),hashlib.sha256(b).hexdigest()

def common(name):return not any(name.endswith('.'+s) for s in ('name','descriptor','cleanup'))

def compare(left,right):
    x,xsig=report(left);y,ysig=report(right);roles={'four-byte-relative-displacement':'complete rel32 field, not an RVA','opcode-and-first-three-displacement-bytes':'opcode + low three rel32 bytes','preserved-RVA-record-not-absolute-pointer':'RVA record witness; table identity requires separate verification','blocked-registration-array-slot':'retained registration slot','cross-DWORD-array-fields':'field[0] high half + field[1] ordinal low half','absolute-catch-label-not-image-relative':'separate named Catch_All VA address-taken, not registration+4','held-cancel-RVA-shape-across-aligned-data-words':'unaligned cross-field data, no named entry asserted; held','UTF16LE-version-resource-key-pair':'UTF16LE eI split'}
    expanded='aux.cleanup' in y['summary']['labels'];check(expanded or x['input_digests']['baseline_sites'].startswith('8e4cfc03'),'actual W40 comparison requires complete supplemental scope');inside=lambda name:expanded or common(name)
    a=[v for v in x['raw'] if inside(v['area'])];b=y['raw'];check(len(a)==len(b) and {v['source'] for v in a}==set(b),'raw domain mismatch')
    for v in a:
        j=b[v['source']];resolved=v['area'].startswith('resolved-handler.');tile=v['matched_listing_tile'];role=('supplemental MOV literal; descriptor virtual only' if v['role']=='MOV-immediate-data' else 'supplemental PUSH literal') if not common(v['area']) else ('separate retained address-taken PUSH' if resolved else 'named entry PUSH immediate') if v['role']=='PUSH-immediate-data' else roles[v['role']];domain='resolved-VA' if resolved else 'VA-shape' if v['interpretation']=='VA' else 'RVA-shape-only';check([v['bytes'],v['file_offset'],v['word'],v['section'],tile and tile['pc'],v['offset_in_matched_tile']==0,role,domain]==[j[k] for k in ('bytes','file_offset','numeral','section','destination_tile','listed_start','role','domain')],'raw coordinate/tile/role mismatch at '+v['source']);
        if 'envelope' in j:
            s=v['witness']['cover'];e=j['envelope'];check((s['pc'],s['pe_bytes'],s['target'],s['owner'],s['kind'],s['reason'])==tuple(e[k] for k in ('site','bytes','target','owner','kind','reason')),'containing transfer differs');
            if s['mnemonic']=='CALL':check(e['resume']==v['witness']['original_CallEdge'][2],'verified CallEdge return differs')
    aa=[];bb=[]
    for v in x['typed']:
        if not inside(v['area']):continue
        cont='continuation' if not expanded else 'stored-coordinate-only' if v.get('source_reason')=='not-near-direct-call' else 'stored-return-label';rr='aux-literal' if not common(v['area']) else 'separate-VA-not-RVA' if v['interpretation']=='RVA-shape' else 'retained-address-taken' if v['area'].startswith('resolved-handler.') else {'typed-return-label':cont,'typed-branch':'internal-edge','typed-cbranch':'internal-edge','pushed-literal-data':'entry-address-taken'}[v['role']];aa.append((v['source'],v['op_index'],v['operator'],v['mnemonic'],-1 if v['field']=='out' else int(v['field']),v['word'],v['width'],v['space'],rr))
    for p,rs in y['typed'].items():
        for v in rs:bb.append((p,v['op_index'],v['op'],v['mnemonic'],v['varnode'],v['value'],v['width'],v['space'],v['role']))
    check(Counter(aa)==Counter(bb),'typed value/role/occurrence differs');ra={v['source']:v for v in x['serialized_relative_patterns'] if any(inside(n) for n in v['area'])};rb={v['source']:v for v in y['relative']};check(len(rb)==len(y['relative']) and set(ra)==set(rb),'relative domain differs')
    for p,v in ra.items():
        j=rb[p];s=v['containers'][0];check(len(v['containers'])==1 and (j['container'],j['container_bytes'],j['mnemonic'],j['owner'],j['offset'],j['value'],j['bytes'])==(s['pc'],s['pe_bytes'],s['mnemonic'],s['owner'],int(p,16)-int(s['pc'],16),v['target'],v['bytes']),'relative record/coordinates differ '+p);
        if v['role']=='listed-relative-record':check(j['role']=='typed-internal-edge','unproved relative role')
        elif s['mnemonic']=='MOV':check(j['role']=='inside separate MOV literal' and j['field']==v['origin']['actual_ram'],'MOV address-role mismatch')
        else:check(j['role'] in ('inside rel32 field','inside internal branch field','inside branch field') and v['origin']['type']=='inside-rel32','relative field role mismatch')
    if expanded:check(y['summary']['projection_owners']==x['array_witness']['projection']['owners_sha256'],'whole owner projection differs')
    s=y['summary'];check(s['nonaddress_coincidences']=={'unique:0x4ff00':4074} and x['local_varnode_offset_numerals']['counter']==[['unique','0x4ff00',1,4074]],'local exclusions differ');check(s['changed']==len(x['changed_rows']) and s['projection_sites']==x['prospective_sites_sha256'] and s['computed_stops']==['0x44fe97','0x44feb1'] and not s['authority'] and s['cancel']=='HOLD' and s['player_proposed']==x['selected'],'role, proposal, or forecast disagrees');return {'checked':'OperandRole: OK','common_raw':len(a),'common_typed':len(aa),'common_relative':len(ra),'ordinary_CALL_687338':b['0x687338']['envelope'],'site_forecast':s['projection_sites'],'local_space_exclusions':s['nonaddress_coincidences'],'held':s['computed_stops'],'extra_WordOrigins_only':{'raw':len(x['raw'])-len(a),'typed':len(x['typed'])-len(aa),'relative':len(x['serialized_relative_patterns'])-len(ra),'domains':['cleanup','descriptor','member name']},'authority':False,'left':left.name,'left_sha256':xsig,'right':right.name,'right_sha256':ysig}

if __name__=='__main__':
    check(len(sys.argv)==3,'usage: compare.py WORDORIGINS_RECEIPT OPERANDROLE_RECEIPT');print(json.dumps(compare(Path(sys.argv[1]),Path(sys.argv[2])),indent=2,sort_keys=True))
