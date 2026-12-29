"""Compile non-executing metadata and bounded x86 evidence from the pinned images."""
import sys, re, struct, hashlib, xml.etree.ElementTree as ET
from collections import defaultdict, Counter
from pathlib import Path
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
sys.path.insert(0,str(Path(__file__).resolve().parent))
from census import PE, image_bytes, tracked_images, W, REV
import json

records=tracked_images(); path,blob=next((x,h) for x,h in records if x.endswith('/sho.exe')); b=image_bytes(path,blob); p=PE(b)
secs={s['name']:s for s in p.s}; data=secs['.data']; rdata=secs['.rdata']; text=secs['.text']
def va(sec,off): return p.base+sec['rva']+off-sec['raw_offset']
def insec(v,n,s): return s['rva']+p.base<=v and v+n<=s['rva']+p.base+min(s['raw_size'],s['virtual_size'])
def a(v): return p.at(v-p.base)
def cstr(v): return p.text(v-p.base)
def iter_dw(s):
    o=s['raw_offset']; raw=memoryview(b)[o:o+s['raw_size']]; return struct.iter_unpack('<I',raw[:len(raw)//4*4])

# Identify the TypeDescriptor header and its common type_info vfptr, then require
# a linked class hierarchy and actual read-only pointer before counting a vftable.
tds=[]; tds_by_va={}
for m in re.compile(rb'\.\?A[UV][\x21-\x7e]{1,4095}?@@\0').finditer(b,data['raw_offset'],data['raw_offset']+data['raw_size']):
    off=m.start()-8; v=va(data,off); ft,sp=struct.unpack_from('<II',b,off)
    if off%4 or sp or not insec(ft-4,8,rdata) or not insec(a(ft),1,text): continue
    col=a(ft-4)
    if not insec(col,20,rdata) or a(col)!=0 or not insec(a(col+12),9,data) or cstr(a(col+12)+8)!='.?AVtype_info@@': continue
    row={'name':m.group()[:-1].decode(),'descriptor_va':v,'descriptor_file_offset':off,'type_info_vfptr':ft,'aligned_rdata_descriptor_ref_vas':[],'witnessed_complete_object_locators':[]}; tds.append(row); tds_by_va[v]=row
refs=defaultdict(list)
for j,(d,) in enumerate(iter_dw(rdata)):
    v=rdata['rva']+p.base+j*4
    if insec(d,1,rdata) or d in tds_by_va: refs[d].append(v)
for d,row in tds_by_va.items():
    row['aligned_rdata_descriptor_ref_vas']=refs[d]
    for tv in refs[d]:
        loc=tv-12
        if not insec(loc,20,rdata) or a(loc)!=0 or not insec(a(loc+16),16,rdata): continue
        ch=a(loc+16); count=a(ch+8); ba=a(ch+12)
        if a(ch)!=0 or a(ch+4)&~7 or not 0<count<=2048 or not insec(ba,4*count,rdata): continue
        if not insec(a(ba),24,rdata) or a(a(ba))!=d: continue
        vfts=[r+4 for r in refs[loc] if insec(r+4,4,rdata) and insec(a(r+4),1,text)]
        if vfts: row['witnessed_complete_object_locators'].append({'locator_va':loc,'hierarchy_va':ch,'base_array_va':ba,'base_descriptor_count':count,'vfptr_candidates_va':vfts})

# Find a self-typed Python 2 object metatype from its own field values, not a
# free-floating string match. Group records by their ob_type pointer in .data.
data_words=[i for i, in iter_dw(data)]; db=data['rva']+p.base; self_types=[]
for j in range(len(data_words)-40):
    refcount,t,obs,n=data_words[j:j+4]
    if t==db+j*4 and refcount==1 and obs==0 and insec(n,5,rdata) and cstr(n)=='type': self_types.append(t)
assert len(self_types)==1
metatype=self_types[0]; typed=[]; excluded=[]
for j in range(1,len(data_words)-40):
    if data_words[j]!=metatype or data_words[j-1]!=1 or data_words[j+1]!=0: continue
    v=db+(j-1)*4; n=data_words[j+2]; off=data['raw_offset']+(j-1)*4
    if not (insec(n,1,rdata) or insec(n,1,data)):
        excluded.append({'record_va':v,'tp_name_pointer':n,'reason':'tp_name not in raw-backed .rdata/.data'}); continue
    name=cstr(n)
    if not re.fullmatch('[ -~]{1,180}',name):
        excluded.append({'record_va':v,'tp_name_pointer':n,'reason':'tp_name outside printable 1..180-byte rule'}); continue
    typed.append({'name':name,'record_va':v,'record_file_offset':off,'tp_name_va':n,'tp_basicsize':a(v+16),'tp_itemsize':a(v+20),'tp_flags':a(v+84)})

# Record only RT_MANIFEST assembly identities, never whole resource payloads.
manifest=[]
for name,g in records:
    q=PE(image_bytes(name,g)); root,size=q.dd[2]
    if not root: continue
    def entries(pos):
        assert 0<=pos and pos+16<=size
        o=q.off(root+pos,16); nc,ni=q.unpack('<HH',o+12); assert pos+16+8*(nc+ni)<=size
        return [q.unpack('<II',q.off(root+pos+16+8*i,8)) for i in range(nc+ni)]
    for typ,sub in entries(0):
        if typ!=24: continue
        assert sub>>31
        for rid,sub2 in entries(sub&0x7fffffff):
            assert sub2>>31 and not rid>>31
            for lang,leaf in entries(sub2&0x7fffffff):
                assert not leaf>>31 and leaf+16<=size and not lang>>31
                r,s,_,_=q.unpack('<IIII',q.off(root+leaf,16)); assert s<=65536; o=q.off(r,s); raw=q.b[o:o+s].rstrip(b'\0'); assert b'<!doctype' not in raw.lower() and b'<!entity' not in raw.lower(); doc=ET.fromstring(raw)
                deps=[{k:v for k,v in node.attrib.items() if k in ('name','type','processorArchitecture','version')} for node in doc.findall('.//{*}dependentAssembly/{*}assemblyIdentity')]
                manifest.append({'image':name,'resource_id':rid,'language_id':lang,'rva':r,'file_offset':o,'byte_size':s,'declared_dependent_assemblies':deps})

# No emulation. Hash fixed windows, decode in 32-bit mode, and recompute rel32
# target independently of the decoder. No listing or original bytes exported.
md=Cs(CS_ARCH_X86,CS_MODE_32)
def span(v,n):
    o=p.off(v-p.base,n); s=b[o:o+n]; i=list(md.disasm(s,v)); assert sum(x.size for x in i)==n
    return {'start_va':v,'start_rva':v-p.base,'file_offset':o,'size_bytes':n,'sha256':hashlib.sha256(s).hexdigest(),'instruction_count':len(i),'mnemonic_counts':dict(Counter(x.mnemonic for x in i))}
def edge(v):
    o=p.off(v-p.base,5); assert b[o]==0xe8; return v+5+struct.unpack_from('<i',b,o+1)[0]
leaf=0x6027a0; rela=[]
for m in re.compile(b'\xe8').finditer(b,text['raw_offset'],text['raw_offset']+min(text['raw_size'],text['virtual_size'])-4):
    v=va(text,m.start()); o=m.start();
    if v+5+struct.unpack_from('<i',b,o+1)[0]==leaf: rela.append(v)
assert rela==[0x6634d9] and edge(0x5a61dc)==0x41f660
vt=next(x for x in typed if x['name']=='Vector4Combiner'); newf=a(vt['record_va']+0x9c); assert edge(0x665e91)==0x665df0 and newf==0x665e80
ctor=list(md.disasm(b[p.off(0x665df0-p.base):p.off(0x665df0-p.base)+0x70],0x665df0)); imm_writes={i.address:i.op_str for i in ctor if i.mnemonic=='mov' and '[esi' in i.op_str}; assert imm_writes[0x665e3d]=='dword ptr [esi], 0x8cb780'
pilot={'scope':'Cross-check of RuntimeG. All addresses preferred-image VAs; evidence is static only. No calling convention, live execution, reachability, x87 equality, or source-level name for the leaf asserted.','primary_leaf':span(leaf,35),'primary_summary':'ECX and pointer at [ESP+4] address 4 m32 float inputs each. Four FLD+FMUL pairs at +12,+8,+4,+0; three FADDP; ST(0) live at RET 4. No explicit data-memory store in this leaf; x87 state, EAX, ESP and control flow are not unchanged.','all_raw_e8_rel32_text_candidates_to_leaf':rela,'named_caller_context':{'type_name':vt['name'],'type_record_va':vt['record_va'],'name_va':vt['tp_name_va'],'type_slot_0x9c_va':newf,'source_call_va':0x665e91,'source_call_target_va':edge(0x665e91),'vfptr_store_va':0x665e3d,'stored_vtable_va':0x8cb780,'slot_plus_0x10_va':0x8cb790,'slot_value':a(0x8cb790),'constructor_default_selector':2,'ctor_initial_operand_pointers':'both zero at object +0x10/+0x14','jump_table_va':0x6635b0,'selector_checked':4,'target_of_selected_entry':a(0x6635c0),'case_window':span(0x6634d2,31),'stores_after_return':'FST m32 at ESI+0,+4,+8; FSTP m32 at ESI+12.'},'alternate_leaf':span(0x41f660,0x41f69c-0x41f660),'alternate_direct_call_va':0x5a61dc,'alternate_summary':'Five x87 m32 FLD/FSTP copies to object offsets +0xc4 through +0xd4, one byte to +0xd8, RET 4. 21 bytes of explicit destination stores; not a general raw-bit memcpy for arbitrary x87 inputs.'}
out={'schema_version':1,'revision':REV,'image':path,'git_blob':blob,'sha256':hashlib.sha256(b).hexdigest(),'addresses':'Unsigned decimal. VA = preferred base + RVA. File offsets map by the section table (not in general equal to RVA).','msvc_class_name_anchors':{'method':'Find NUL-terminated .?A[VU] + 1..4095 printable non-space bytes ending @@ in raw .data. Require dword alignment, preceding (vfptr,0) TypeDescriptor header, first vfptr slot points into .text; vfptr[-1] is a signature-0 Complete Object Locator pointing to a .?AVtype_info@@ descriptor. Distinct names are not all application classes or functions.','count':len(tds),'unique_names':len(set(x['name'] for x in tds)),'locator_rule':'For aligned rdata absolute descriptor ref, require COL signature zero, pClassDescriptor -> signature zero, <=7 flags, 1..2048 base descriptors, root base type == subject; require .rdata pointer to COL immediately preceding a .text pointer. Counts only structurally witnessed candidates, not every possible vftable.','names_with_witnessed_locator':sum(bool(x['witnessed_complete_object_locators']) for x in tds),'records':tds},'python_static_type_name_anchors':{'method':'Scan aligned .data dwords for (ob_refcnt=1, ob_type=self VA, ob_size=0) with pointer at +12 to ASCII type in .rdata. Use the sole such metatype VA, then scan for (1, metatype, 0, tp_name pointer); require NUL-terminated 1..180 printable ASCII bytes in .rdata/.data, preserving punctuation and spaces. No runtime import or type initialization.','metatype_record_va':metatype,'count':len(typed),'unique_names':len(set(x['name'] for x in typed)),'excluded_header_candidates':excluded,'limitations':'Static CPython-2-layout candidates, not proof of registration, complete inheritance, original source, ownership, version, or runtime reachability. Does not count deferred/null/heap-created records or alternate metatypes. Domain/engine bindings and builtins coexist. Cannot be summed with C++ descriptors into a class census.','records':typed},'additional_manifest_dependencies':{'scope':'All 20 inventory images. Three-level PE resource traversal restricted to numeric RT_MANIFEST (24); listed leaves are embedded and file-backed. Listed dependent assemblies are declarations, not observed loader resolution. No external manifests/configs evaluated.','resources':manifest},'runtimeg_static_crosscheck':pilot}
(W/'output/NativeA_anchors.json').write_text(json.dumps(out,indent=2)+'\n',encoding='utf-8'); print('TDs, structurally linked, named python types',len(tds),out['msvc_class_name_anchors']['names_with_witnessed_locator'],len(typed)); print([(x['name'],[hex(y['locator_va']) for y in x['witnessed_complete_object_locators']]) for x in tds if x['witnessed_complete_object_locators']]); print('windows',pilot['primary_leaf'],pilot['alternate_leaf']); print('metatype/exclusions',hex(metatype),excluded)
