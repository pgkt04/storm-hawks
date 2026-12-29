"""Independent data-only comparison of the signed W40 packets. No peer code imported."""
import json
import sys
from pathlib import Path
from struct import unpack_from,pack
R = Path(__file__).resolve().parent
sys.path.insert(0,str(R))
from names import require, pinned, IMAGE, W40, W40_OWNERS, B, digest

pairs = [('w40-one.json','b6631e5f433883d839af096e832b45cc4b7c6b2e0ac796a452339faaa643a6c9', 'primary.json','6cad37d591423f2ca69698eea532eec0b817b048c606aaf686873039d485e94f'),
         ('w40-empty.json','cb82e8dc90328ddd620ec9a027d5d8abed2ab67f2acbe2c7c9771cb35edebe51','primary-identity.json','e82fd8bd7f58d01fce6766ce15e588887f0e3a053aab0f6434118c2661e9b728')]

def field(r):
    pc,m,k,op,i,space,n = r
    return [pc,k,op,'in'+str(i) if i>=0 else 'out',space,n]

image = pinned(Path('Storm Hawks Sky Race/dev/game/sho.exe'),IMAGE)
result = []
for here,h,there,t in pairs:
    x = json.loads(pinned(R/here,h)); y = json.loads(pinned(R.parent/'TableIdentity'/there,t))
    require(x['picked']==y['approved_selected'] and x['pins']['selection']==y['inputs']['approved'] and x['pins']['sites']==y['inputs']['baseline_sites']==W40,'lineage')
    if not x['picked']:
        require(x['forecast_owners']==y['post']['owners_sha256']==W40_OWNERS and x['forecast_sites']==W40,'identity')
    else:
        require(y['post'] is None and x['post']=='absent','preflight')
    table,file,size,sha=x['reverse']['tableVA_offset_bytes_sha256']; pe=y['PE']
    require([table,table+size]==pe['table_half_open'] and [file,file+size]==pe['file_half_open'] and sha==pe['table_le32_sha256'],'table')
    va,off,d,n,pair=x['config']['va_offset_directoryLength_internalLength_externalOffset']
    require([va,va+d]==pe['reported_directory'] and [va+d,va+n]==pe['separate_file_interval'] and pair==pe['separate_file_offset'] and pe['loader_consumption']=='NOT ESTABLISHED','extension')
    require(digest(image[off:off+d])==pe['published_directory_sha256'] and digest(image[pair:pair+8])==pe['raw_pair_sha256'],'separate intervals')
    marks=set(); lost=[]; more=[]
    require(len(x['records'])==len(y['table_records'])==6870,'cardinality')
    for a,b in zip(x['records'],y['table_records']):
        i,slot,num,label,family,marker,tail,n,src,words,refs,stops = a
        require(a[:4]==b[:4] and words==b[5] and [field(r) for r in refs]==b[6],'fields '+str(i))
        require(b[7]==[r[0] for r in refs] and set(src)<=set(b[7]),'inbound '+str(i))
        if not src: lost.append(label)
        if sorted(src)!=sorted(b[7]): more.append([label,sorted(set(b[7])-set(src))])
        stop,shape,_,descriptor=b[8]
        require(len(shape.split(','))==n and shape.count('CALL')==len(stops),'row family')
        if family=='common':
            require(stop==tail+5 and b[4]=='MOV' and descriptor[:2]==[tail-5,marker],'common marker')
            _,count,sub=unpack_from('<III',image,marker-B)
            require(unpack_from('<I',image,marker-B)[0]==0x19930522 and descriptor[2:5]==[count,sub,digest(image[marker-B:marker-B+36])],'tag')
            marks.add(marker)
        else:
            require(stop==tail+1 and b[4]=='PUSH' and descriptor is None,'other marker')
    require(lost==[0x85d80b] and more==[[0x6955d5,[0x69557c]]] and len(marks)==6869,'retained exceptions')
    _,rva,length,raw = next(s for s in x['sections'] if s[0]=='.rdata')
    tag = pack('<I',0x19930522)
    require(len(marks)==image.count(tag,raw,raw+length) and all(rva<=v<rva+length-35 for v in marks),'independent tag census')
    absolute=[]; relative=[]
    for f,v,num,domain in x['storage_raw_offset_source_value_domain']:
        if domain=='absolute': absolute.append([num,f,v])
        else: relative.append([f,v,num])
    hypo=y['hypothetical_entire_storage_RVA_numerals_not_pointers']
    require(sorted(absolute)==sorted(r[:3] for r in y['table_raw_contacts']) and not y['table_typed_contacts'],'absolute storage')
    require(sorted(relative)==sorted(hypo['raw']) and sorted([r[-1],*field(r[:-1])] for r in x['storage_typed'])==sorted(hypo['typed']),'lower storage')
    widened=[[c-B,c-B+4,'lower-numeral',c,pc,k,op,'in'+str(i),num,n,'direct-label-not-storage'] for c,pc,m,k,op,i,space,n,num in x['lower_numeric_width_overlaps_branch_labels_not_data']]
    require(widened==y['focal_storage_width_comparison']['rows'],'width adverse')
    require(len(y['focus'])==len(x['focal'])==5,'five')
    for a,f in zip(x['focal'],y['focus']):
        require(a[:4]==[f['ordinal'],f['slot'],f['stored_number'],f['resolved_va']] and f['address_taken'] and not f['transfer_permission'],'protected role')
        require(a[8]==[f['installer_rows'][1][0]] and a[5]==f['descriptor_va'] and f['low_numeral_listed_start']==(a[2]==0x43d429),'producer')
    require(sorted([int(r['source_va'],16),int(r['file_offset'],16),int(r['value'],16),r['target_listed_start']=='True'] for r in y['original_pair_observations'])==[[a,b,c,e] for a,b,c,d,e in x['original_source_offset_number_word_listed']],'original observations')
    result.append(dict(here=h,there=t,records=len(x['records']),markers=len(marks),absolute=len(absolute),lower=len(relative),typed_lower=len(hypo['typed']),width=len(widened),missing_installer=lost,extra_typed=more,protected=5,permission=False))
print(json.dumps(result,indent=2))
