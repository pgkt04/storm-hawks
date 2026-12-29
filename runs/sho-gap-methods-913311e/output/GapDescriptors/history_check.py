"""Read only selected historical listing records, by signed compressed member. No evaluation."""
import argparse
from bisect import bisect_left
from collections import defaultdict
import gzip
from hashlib import sha256
from io import BytesIO
import json
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
import descriptor_check as d

W41='runs/sho-player-method-913311e/'
W41_INDEX='6280b351087533c3bf25f81feefdc81b4d2fd01d1a1fb07799f3fa65c729d4cb'
PIN={
 d.W40:('096d298668de0944f70db195a4cac88372b27d1c7bae4914fd059645b38e3b66','fba59732862d3031a26971d836b84007f9c4244b866570c7be7ac5946fcd8954',d.PINS[d.W40+'generated/sites.tsv']),
 W41:('3ce58333612445f60d97e7669cd93460340bbccbfcbd595a68393218dc2aa068','662ed88b2f23a4bd029f3ca6bdf38c6ff73d803d1e8c41dbb8cec33de142f25c','237e1e27739d36c1288f166431385734750bfc8f334f0e14bbfbedad79cf4915'),
}

def seal(p,digest):
    data=p.read_bytes(); d.need(sha256(data).hexdigest()==digest,'pin: '+str(p));return data


def prior_sites(root, stage, check, absent):
    result={};dig=sha256(); keys={hex(q).encode():q for q in check|absent}
    with (root/(stage+'generated/sites.tsv')).open('rb') as fp:
        for raw in fp:
            dig.update(raw); pc=keys.get(raw.partition(b'\t')[0]);
            if pc is None:continue
            d.need(pc in check and pc not in result, 'claimed gap has case or duplicate prior case');result[pc]=raw
    d.need(dig.hexdigest()==PIN[stage][2] and result.keys()==check, 'old sites projection')
    return result


def field_match(row, size, mnemonic, value, space):
    pc,length,mn,ops=row;d.need((length,mn)==(size,mnemonic),f'prior physical record {pc:#x}')
    tag='CALL' if space=='ram' else 'COPY'; node=[space,value,4]
    matches=[i for i,(name,out,ins) in enumerate(ops) if name==tag and ins==[node] and ((out is None) if tag=='CALL' else (out is not None and out[0] in ('register','unique') and out[2]==4))]
    d.need(len(matches)==1,f'prior classified selector absent/repeated at {pc:#x}');return matches[0]


def check_index(root, stage, digest):
    ix=json.loads(seal(root/(stage+'INDEX.json'),digest));catalog,_,sites=PIN[stage]
    d.need(ix['input_sha256']==d.PINS[d.IMAGE] and ix['export']==stage+'export' and ix['integrity']['generated/generated.json']==catalog and ix['integrity']['generated/sites.tsv']==sites, 'predecessor INDEX binding')
    print(f'{stage}INDEX.json\t{digest}')


def check(root,emit,w41_index_sha):
    d.need(w41_index_sha==W41_INDEX,'W41 publication pin differs')
    check_index(root,d.W40,'83192b725c8da3ad34465d1c73b8f8bd74b31e4dbbd6be28651b13cd9639a356')
    check_index(root,W41,w41_index_sha)
    labs=d.records(d.signed(root,d.W39+'labels.tsv'));seed={d.h(r['entry']) for r in d.records(d.signed(root,d.W42+'seeds.tsv'))}; members=d.records(d.signed(root,d.W1+'members.tsv')); im=d.Image(d.signed(root,d.IMAGE)); sites=defaultdict(list);diagnostics=defaultdict(list)
    for L in labs:
        if L['role']=='setter_diagnostic': diagnostics[d.h(L['target'])].append(int(L['line']))
        if L['source']!='members' or L['role']!='method' or d.h(L['target']) not in seed:continue
        n=int(L['line']);s=members[n-2];ent=d.h(s['method_va']);desc=d.h(s['methoddef_va']);g=d.h(s['getter_va']);creator=d.h(s['method_creator_call_va']);map_=d.h(s['map_va']);key=d.h(s['name_va']);helper=d.h(s['name_helper_call_va']);set_=d.h(s['setter_va'])
        def add(pos,role,mn,space,val): sites[pos].append((ent,n,role,mn,space,val))
        for pos,role,mn,val in ((d.h(s['key_push_va']),'registry_key','PUSH',key),(d.h(s['map_load_va']),'primary_map','MOV',map_), (helper-10,'repeated_key','PUSH',key),(helper-5,'list_field','MOV',map_+40),(d.h(s['getter_literal_va']),'getter_origin','MOV',g),(d.h(s['setter_literal_va']),'setter_diagnostic_origin','MOV',set_),(set_+13,'readonly_message','PUSH',d.h(s['diagnostic_va'])),(creator-5,'primary_descriptor','PUSH',desc)):
            add(pos,role,mn,'const',val)
        add(creator,'helper_reference','CALL','ram',0x6f94a0)
        if s['pair_kind']=='pointer_with_adjustment':
            add(g+28,'second_descriptor','PUSH','const',desc);add(g+33,'second_helper_reference','CALL','ram',0x6f94a0)
    # Owning W40/W41 generated catalogs must agree on every indexed listing artifact.
    catalog=[];recorded_sites=[]; srcroot='export/indexed/'; indexname='index.json';zipname='sho.text.jsonl.gz'; artifacts=None
    for stage,(catalog_pin,owners_pin,sites_pin) in PIN.items():
        cat=json.loads(seal(root/(stage+'generated/generated.json'),catalog_pin));compiler=cat['inputs']['compiler'];d.need(cat['inputs']['client']==d.PINS[d.IMAGE],'catalog image')
        owner_file=stage+'export/functions.tsv'; owners={int(r['entry_va'],16)for r in d.records(seal(root/owner_file,owners_pin))};d.need(not owners.intersection(seed|diagnostics.keys()),'new or historical diagnostic mistaken for owner')
        d.need(cat['files']['gaps.tsv']==d.PINS[d.W40+'generated/gaps.tsv'],'catalog gap change');seal(root/(stage+'generated/gaps.tsv'),cat['files']['gaps.tsv'])
        sections=json.loads(seal(root/(stage+srcroot+indexname),compiler[stage+srcroot+indexname]));d.need(sections['sha256']==d.PINS[d.IMAGE] and sections['artifacts'][zipname]=='fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a','index origin')
        bindings=sections['artifacts'];d.need(cat['inputs']['functions']==owners_pin and cat['inputs']['listing']==bindings[zipname] and all(compiler[stage+srcroot+key]==bindings[key] for key in (zipname+'.tsv',zipname+'.widths')), 'source index and predecessor manifest differ')
        if artifacts is None:artifacts=bindings
        else:d.need(artifacts==bindings,'W41 altered original listing')
        catalog.append((stage.strip('/').split('/')[-1],catalog_pin,owners_pin,sites_pin,compiler[stage+srcroot+indexname],cat['files']['gaps.tsv']));recorded_sites.append(prior_sites(root,stage,sites.keys()|diagnostics.keys(),seed))
    d.need(recorded_sites[0]==recorded_sites[1], 'W41 changed source/diagnostic old site records')
    p=root/(d.W40+srcroot); offsets=d.records(seal(p/(zipname+'.tsv'),artifacts[zipname+'.tsv']).replace(b'\r\n', b'\n'));bands={d.h(r['band_va']):r for r in offsets}; encoded=[];carriers=[]
    # Every initialized literal word into a selected physical descriptor/cell, not just the base.
    # This second observation describes existing code carriers only, not a new permission.
    domains={}
    for L in labs:
        if d.h(L['target']) not in seed:continue
        h=d.h(L['witness']); domains[h]=(h,h+(16 if L['role']=='method' else 4),d.h(L['target']))
    expected_meta={(p+1,val) for p,rows in sites.items() for ent,n,role,mn,sp,val in rows if role in ('primary_descriptor','second_descriptor')}
    extra=sorted((at,val,owner) for owner,base,val,at,sect in d.contacts(im,d.Spans(domains.values()),d.TEXT) if (at,val) not in expected_meta)
    starts=sorted(set(sites)|{at for at,val,owner in extra});wanted={pc>>16<<16 for pc in starts};found=set();carrier_bytes=defaultdict(set)
    with (p/zipname).open('rb') as fp:
        for band in sorted(wanted):
            r=bands[band];fp.seek(int(r['file_offset'])); b=fp.read(int(r['compressed_bytes'])); d.need(sha256(b).hexdigest()==sections['bands'][r['band_va']],'original compressed member')
            with gzip.GzipFile(fileobj=BytesIO(b)) as gz:
                for line in gz:
                    pc=int(line[1:line.index(b',')]); pos=bisect_left(starts,pc-3)
                    if pos==len(starts) or starts[pos]>pc+14: continue
                    row=json.loads(line);sz=row[1]
                    if pc in sites:
                        needsite=recorded_sites[0][pc].decode('ascii').rstrip('\n').split('\t')
                        for entry,n,role,mn,space,val in sites[pc]:
                            i=field_match(row,5,mn,val,space)
                            field=im.read(pc+1,4,d.TEXT); target_raw=d.ptr(val) if space=='const' else (val-(pc+5)).to_bytes(4,'little',signed=True)
                            d.need(field==target_raw,'historical source raw mismatch')
                            encoded.append((hex(entry),n,hex(pc),role,mn,space,hex(val),i,field.hex(),needsite[3],needsite[5],needsite[7]));found.add(pc)
                    for at,val,owner in extra:
                        if at+4<=pc or pc+sz<=at:continue
                        lo=max(pc,at);hi=min(pc+sz,at+4);carrier_bytes[at].update(range(lo,hi));raw=im.read(lo,hi-lo,d.TEXT);nval=any(node[0] in ('const','ram') and node[1:]==[val,4] for _,out,ins in row[3] for node in ins)
                        carriers.append((hex(owner),hex(at),hex(val),hex(pc),sz,row[2],hex(lo),hex(hi),raw.hex(),int(nval),'unresolved_keep_hold'))
    d.need(found==sites.keys() and all(carrier_bytes[a]==set(range(a,a+4)) for a,v,t in extra), 'missing historical picker/carrier')
    diag=[]
    for pc,orig in sorted(diagnostics.items()):
        fields=recorded_sites[0][pc].decode('ascii').rstrip('\n').split('\t');d.need(fields[3]=='','diagnostic acquired owner');diag.append((hex(pc),','.join(map(str,orig)),fields[1],fields[2],fields[4],fields[5],fields[6],fields[7],'unchanged_W40_W41'))
    files={
      'typed-origins.tsv':d.make_tsv('entry w1_line prior_site role mnemonic selector_space selector_value op_index raw_field w40_w41_owner historical_kind historical_reason',sorted(encoded,key=lambda r:(d.h(r[0]),r[1],d.h(r[2])))),
      'metadata-carriers.tsv':d.make_tsv('entry source word carrier_pc carrier_size mnemonic overlap_lo overlap_end_exclusive overlap_raw matching_typed_value role',sorted(carriers,key=lambda r:(d.h(r[0]),d.h(r[3])))),
      'retained-setters.tsv':d.make_tsv('target w1_lines size ops mnemonic historical_kind historical_target historical_reason evidence',diag),
      'predecessors.tsv':d.make_tsv('predecessor catalog_sha owners_sha sites_sha listing_index_sha gaps_sha',catalog)}
    for name,raw in files.items():
        print(name,raw.count(b'\n')-1,sha256(raw).hexdigest(),sep='\t')
        if emit:
            file=emit/name
            if file.exists(): d.need(file.read_bytes()==raw,'refuse replacement')
            else:
                with file.open('xb') as fp: fp.write(raw)


if __name__=='__main__':
    ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path,required=True);ap.add_argument('--emit',type=Path);ap.add_argument('--w41-index-sha',default=W41_INDEX,help='W41 publication SHA from the board');a=ap.parse_args();check(a.root,a.emit,a.w41_index_sha)
