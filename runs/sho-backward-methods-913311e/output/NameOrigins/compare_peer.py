"""Compare EntryName evidence as data to verified NameOrigins rows; never imports peer code."""
import argparse
import csv
import gzip
import hashlib
import io
import json
from pathlib import Path
import struct


def need(ok, msg):
    if not ok: raise ValueError(msg)


def checked(path,digest):
    b=path.read_bytes();need(hashlib.sha256(b).hexdigest()==digest,'seal mismatch '+str(path));return b


def tsv(b):return list(csv.DictReader(io.StringIO(b.decode('ascii')),delimiter='\t'))
def h(x):return int(x,16)


def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--root',type=Path,required=True);ap.add_argument('--mine',type=Path,required=True);ap.add_argument('--peer',type=Path,required=True);ap.add_argument('--peer-sha',required=True);a=ap.parse_args()
    load=lambda n:tsv((a.mine/n).read_bytes());me={r['entry']:r for r in load('registrations.tsv')};geo={r['entry']:r for r in load('geometry.tsv')};al=load('aliases.tsv');md=load('metadata-ingress.tsv');s=load('script.tsv');alt=load('init-census.tsv');pr=(a.mine/'proposed.tsv').read_bytes();need(pr==(a.peer/'proposed.tsv').read_bytes(),'canonical proposal differs');ok={r['entry'] for r in tsv(pr)};p=json.loads(checked(a.peer/'evidence.json',a.peer_sha))
    e22=a.root/'runs/sho-script-owners-913311e/export';repair=json.loads(checked(e22/'repair.json','994e8b02d9edd0d809dff16eacdde0218b1c7a52251a51bc8663ad0605de34b9'))
    need(p['authorization']=='none' and set(p['methods'])==set(me) and p['historical_holds']==repair['method_review']['held'],'scope or hold mismatch');need(p['crt_cells']==(0x8a68d0-0x8a4a48)//4 and p['method_calls']==int(next(r['count'] for r in alt if r['role']=='registered-method-E8')),'method family or CRT count')
    pe=checked(a.root/'Storm Hawks Sky Race/dev/game/sho.exe','9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd');need(p['raw_windows']==len(pe)-3,'whole file raw words')
    body={}
    for e,r in geo.items():
        for part in r['inclusive_ranges'].split(';'):
            lo,hi=map(h,part.split('-'));body.update((va,e) for va in range(lo,hi+1))
    ptrrow=tsv(checked(e22/'indexed/sho.text.jsonl.gz.registers.tsv','f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489'));fip=[['register',h(r['offset']),int(r['bytes'])] for r in ptrrow if r['name']=='FPUInstructionPointer'];need(len(fip)==1,'ambiguous register')
    table=tsv(checked(e22/'indexed/sho.text.jsonl.gz.tsv','5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'));ind={e:[] for e in me};selfpc={e:[] for e in me};bands={x&~65535 for x in body};counts={e:0 for e in me}
    with (e22/'indexed/sho.text.jsonl.gz').open('rb') as f:
        need(hashlib.file_digest(f,'sha256').hexdigest()==repair['instruction_sha256'],'listing hash')
        for part in table:
            if h(part['band_va']) not in bands:continue
            f.seek(int(part['file_offset']));b=gzip.decompress(f.read(int(part['compressed_bytes'])))
            for line in io.BytesIO(b):
                va=int(line[1:line.index(b',')]);e=body.get(va)
                if e is None:continue
                counts[e]+=1;_,width,mn,ops=json.loads(line)
                if any(op[0]=='CALLIND' for op in ops):ind[e].append(hex(va))
                if any(op[1]==fip[0] for op in ops):
                    need(ops[0]==['COPY',fip[0],[['const',va,4]]] and mn in ('FLD','FSTP') and width==3,'non-self FIP value');selfpc[e].append(hex(va))
    for e,r in me.items():
        x=p['methods'][e];g=geo[e];reg,cu,obj=map(h,(r['registration'],r['cleanup'],r['zero_fill_record']));expected='\t'.join((e,r['name'],r['registration'],r['slot'],g['destination'],g['inclusive_ranges']));need(x['row']==expected and x['status']==('metadata-ceiling' if e in ok else 'hold'),'entry tuple or hold '+e)
        for k,v in [('cleanup',r['cleanup']),('constructor_class',r['w38_constructor_class']),('constructor_cut',r['first_blocked_site']),('entry_literal',hex(reg+1)),('export_line',int(r['w1_line'])),('slot_index',int(r['slot_index'])),('module',r['module_ptr']),('name',r['member_ptr']),('name_literal',hex(reg+6)),('object',r['zero_fill_record']),('object_literals',[hex(reg+16),hex(cu+1)]),('root_bytes',r['root_bytes']),('cleanup_literal',hex(reg+26)),('root_literal',r['slot']),('sites',counts[e]),('definition_fields',[hex(obj+i) for i in (4,8,12,16)]),('fip_metadata',selfpc[e]),('indirect_stops',ind[e])]:need(x[k]==v,'disagreement '+e+' '+k)
        need(x['sites']==int(g['starts']),'listed body count'); bounds=g['fences_inclusive'].split(';');need(x['fence_inclusive_exclusive']==[hex(h(bounds[0].split('-')[0])),hex(h(bounds[-1].split('-')[1])+1)],'outer fences')
        erows=[t for t in s if t['entry']==e];need(x['script']=={'direct_lines':[int(t['sites_line']) for t in erows if t['origin']=='W0'],'dynamic_lines':[int(t['sites_line']) for t in erows if t['origin']=='dynamic_import']},'script physical row disagreement')
        col=[(t['file_offset'],t['value'],t['target_listed_start']=='True') for t in al if t['entry']==e and t['classification']!='registration.target'];need(col==[(z['file'],z['value'],z['listed_start']) for z in x['body_aliases']],'raw word or offcut status')
        for z in x['body_aliases']:
            if 'rva_array_index' not in z:continue
            file=h(z['file']);val=struct.unpack_from('<I',pe,file)[0]; src=0x400000+file;need(val==h(z['value']) and src==0x993040+4*z['rva_array_index'] and val+0x400000==h(z['rva_plus_image_base']),'alternate raw number position');need(z['aligned_rdata_run']==['0x993044','0x999b98',(0x999b98-0x993044)//4],'raw maximal word run')
        mc=[(t['file_offset'],t['literal_value'],int(t['offset_within_metadata']) in (0,5,10,15,20,25,30,35,36)) for t in md if t['entry']==e and t['metadata_role']=='registration' and t['classification']!='base'];need(mc==[(z['file'],z['value'],z['listed_start']) for z in x['root_aliases']],'secondary registration collision')
    print(json.dumps({'peer_evidence_sha256':a.peer_sha,'proposal_sha256':hashlib.sha256(pr).hexdigest(),'six_complete_registrations':len(me),'full_script_rows':len(s),'typed_body_starts':sum(counts.values()),'raw_method_hits':len(al),'other_method_words':sum(len(x['body_aliases']) for x in p['methods'].values()),'secondary_registration_collisions':sum(len(x['root_aliases']) for x in p['methods'].values()),'status':'exact agreement; no admission'},sort_keys=True))

if __name__=='__main__':main()
