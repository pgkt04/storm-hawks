"""Pinned SHO PE32 static CPython type/engine attribute index. Reads inputs as data only.
Usage: python -I -B type_index.py REPO OUTPUT_DIR (stdlib + Capstone x86).
All output addresses are preferred VAs except explicitly named file_offset fields.
"""
import argparse
import bisect
import csv
import hashlib
import json
import os
import re
import struct
import subprocess
from collections import Counter, defaultdict
from pathlib import Path

import capstone as cs

REV = '913311e027f30ba27b887cb5a66569b8ffe7329d'
SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
SLOTS = {int(h, 16): n for h,n in (r.split(':') for r in '''18:tp_dealloc 1c:tp_print 20:tp_getattr 24:tp_setattr 28:tp_compare 2c:tp_repr 3c:tp_hash 40:tp_call 44:tp_str 48:tp_getattro 4c:tp_setattro 5c:tp_traverse 60:tp_clear 64:tp_richcompare 6c:tp_iter 70:tp_iternext 88:tp_descr_get 8c:tp_descr_set 94:tp_init 98:tp_alloc 9c:tp_new a0:tp_free a4:tp_is_gc bc:tp_del'''.split())}
TABLES = {0x30: 'tp_as_number', 0x34: 'tp_as_sequence', 0x38: 'tp_as_mapping', 0x50: 'tp_as_buffer', 0x74: 'tp_methods', 0x78: 'tp_members', 0x7c: 'tp_getset'}
PROTOCOL = {0x30: ('nb_', 'add subtract multiply divide remainder divmod power negative positive absolute nonzero invert lshift rshift and xor or coerce int long float oct hex inplace_add inplace_subtract inplace_multiply inplace_divide inplace_remainder inplace_power inplace_lshift inplace_rshift inplace_and inplace_xor inplace_or floor_divide true_divide inplace_floor_divide inplace_true_divide index'), 0x34: ('sq_', 'length concat repeat item slice ass_item ass_slice contains inplace_concat inplace_repeat'), 0x38: ('mp_', 'length subscript ass_subscript'), 0x50: ('bf_', 'getreadbuffer getwritebuffer getsegcount getcharbuffer')}
FOCUS = re.compile(r'Entity|PyEntities|.*Filter|.*Cam.*|ProjectionAccess|DirectionCursor|.*Model.*|.*Vector.*|PyMatrix|MatrixProvider(?:Liaison)?|MatrixAnimation|MatrixProduct|PyAttachment|PyObjectPlus|Physics|PyColour|AutoAim|Targeting|PyTarget|PyFashion|Motor|ActionMatcher|ActionQueuer|Servo|PlayerMProv|EntityMProv|(?:Entity|Diff|Scan)DirProvider')
# New -> direct callees -> immediate vptr store. Checked separately from tp_base.
NEW_PATHS = {
 'PlayerMProv':(0x43b628,), 'EntityDirProvider':(0x494480,0x494010,0x494044), 'DiffDirProvider':(0x494090,0x493b60,0x493b9c), 'ScanDirProvider':(0x494190,0x493cc0,0x493cf3),
 'PyMatrix':(0x668b10,0x6570b0,0x6570d1), 'MatrixProduct':(0x664ec0,0x664f0d), 'MatrixAnimation':(0x67b860,0x67b0a0,0x67b0db),
 'Vector4Product':(0x665490,0x6654dd), 'Vector4TimeManipulator':(0x665660,0x6656b0), 'Vector4Animation':(0x67b370,0x67a4f0,0x67a52b), 'Vector4LFO':(0x65fd00,0x65fd62), 'Vector4MatrixAdaptor':(0x6659c0,0x665a0d), 'Vector4Swizzle':(0x665c20,0x665c6b), 'Vector4Combiner':(0x665df0,0x665e3d), 'Vector4Shader':(0x67a790,0x67a720,0x67a755),
}
# A distinct typed construction-site witness when tp_new is the rejection stub.
# First address must push this exact type. Intermediate direct callees precede
# store; base constructor vtables (where specified) are not final live vptrs.
TYPED_PATHS = {
 'EntityMProv': (0x4986de,0x498560,0x498597), 'PyModelNode': (0x52d09c,0x564c90,0x564cd8), 'Vector4Basic': (0x6652d9,0x6652e5), 'Vector4Register': (0x665fc9,0x665fd6), 'PyColour': (0x6a5a17,0x6a5a29),
 'Vector4Provider': (0x43e1ec,0x65afb0,0x65afc2), 'MatrixProvider': (0x561533,0x65ae20,0x65ae32),
}
IAT_CTOR = 'dword ptr [0x8a4334]'
IAT_DTOR = 'dword ptr [0x8a4338]'
LOOKUP = 0x55a070
NAME_HELPERS = {0x68b6a0: 'attribute_registry', 0x68b710: 'method_registry'}


def check(ok, msg):
    if not ok: raise ValueError(msg)


def hx(v): return '' if v is None or v == 0 else f'0x{v:08x}'


def zhex(v): return '' if v is None else hex(v)


def tsv(path, rows, fields=None):
    fields = fields or list(rows[0])
    with path.open('w', encoding='utf-8', newline='') as f:
        w = csv.DictWriter(f, fields, delimiter='\t', lineterminator='\n'); w.writeheader(); w.writerows(rows)


class Image:
    def __init__(self, x):
        self.x=x; pe=struct.unpack_from('<I',x,0x3c)[0]; machine,n=struct.unpack_from('<HH',x,pe+4); oh=pe+24
        check(x[pe:pe+4]==b'PE\0\0' and machine==0x14c and struct.unpack_from('<H',x,oh)[0]==0x10b, 'not pinned PE32')
        self.base=struct.unpack_from('<I',x,oh+28)[0]; start=oh+struct.unpack_from('<H',x,pe+20)[0]; self.sections={}
        for p in range(start,start+40*n,40):
            name=x[p:p+8].rstrip(b'\0').decode('ascii'); vs,rva,raw,ofs=struct.unpack_from('<IIII',x,p+8)
            self.sections[name]=(self.base+rva,vs,ofs,raw)
    def sec(self, a, size=1, raw=False):
        for name,(va,vs,_,rs) in self.sections.items():
            if va<=a and a+size<=va+(min(vs,rs) if raw else vs): return name
        return None
    def ofs(self,a,size=1):
        sec=self.sec(a,size,True); check(sec, f'unbacked VA {a:#x}/{size}'); va,_,o,_=self.sections[sec]; return a-va+o
    def u(self,a): return struct.unpack_from('<I',self.x,self.ofs(a,4))[0]
    def string(self,a,limit=180):
        if self.sec(a,1,True) not in ('.rdata','.data'): return None
        o=self.ofs(a); end=self.x.find(b'\0',o,o+limit+1)
        if end<=o or not self.sec(a,end+1-o,True): return None
        s=self.x[o:end]; return s.decode('ascii') if all(32<=c<=126 for c in s) else None
    def code(self,a): return self.sec(a,1,True)=='.text'


class Analysis:
    def __init__(self, repo):
        cache=repo/'runs/sho-wave0-913311e/output'; a=json.loads((cache/'NativeA_anchors.json').read_bytes()); self.image_path=a['image']; x=(repo/self.image_path).read_bytes()
        check(a['revision']==REV and a['sha256']==hashlib.sha256(x).hexdigest()==SHA,'image/revision mismatch'); self.img=img=Image(x)
        with (cache/'client-functions.tsv').open(encoding='utf-8') as f:
            self.ranges={int(r['entry_va'],16):tuple(tuple(int(p,16) for p in i.split('-')) for i in r['inclusive_ranges'].split(';')) for r in csv.DictReader(f,delimiter='\t')}
        self.flat=sorted((lo,hi,entry) for entry,rs in self.ranges.items() for lo,hi in rs); self.lo=[q[0] for q in self.flat]
        b=a['python_static_type_name_anchors']; meta=b['metatype_record_va']; records=b['records']; self.names={r['record_va']:r['name'] for r in records}; self.types={r['name']:r['record_va'] for r in records}; self.focus=sorted(n for n in self.types if FOCUS.fullmatch(n)); self.cs=cs.Cs(cs.CS_ARCH_X86,cs.CS_MODE_32); self.cache={}
        va,vs,o,raw=img.sections['.data']; triples=struct.pack('<III',1,meta,0); found=[]; excluded=[]
        for m in re.finditer(re.escape(triples),x[o:o+min(raw,vs)]):
            addr=va+m.start();
            if addr%4: continue
            (found if img.string(img.u(addr+12)) else excluded).append(addr)
        check(len(self.names)==len(self.types)==211 and set(found)==set(self.names) and excluded==[0xa51a10] and img.u(excluded[0]+12)==0, 'static census failed')
        for r in records:
            addr=r['record_va']; check(img.ofs(addr)==r['record_file_offset'] and img.u(addr+12)==r['tp_name_va'] and img.string(img.u(addr+12))==r['name'] and all(img.u(addr+i)==r[k] for i,k in [(16,'tp_basicsize'),(20,'tp_itemsize'),(84,'tp_flags')]),'anchor mismatch')
        check(img.u(meta+4)==meta and self.names[meta]=='type' and img.u(meta+16)==424,'metatype mismatch')
    def body(self,a):
        if a in self.cache:return self.cache[a]
        if not self.img.code(a):return []
        span=next((hi+1-a for lo,hi in self.ranges.get(a,[]) if lo==a),640)
        o=self.img.ofs(a); ins=[]
        for z in self.cs.disasm(self.img.x[o:o+min(span,8192)],a):
            if z.mnemonic=='int3':break
            ins.append((z.address,z.mnemonic,z.op_str))
        self.cache[a]=ins;return ins
    def containing(self,a):
        i=bisect.bisect_right(self.lo,a)-1
        if i>=0 and a<=self.flat[i][1]:return self.flat[i][2]
        return None
    def lineage(self,a):
        out=[]
        while (a:=self.img.u(a+0x80)):
            check(a in self.names and a not in out,'unresolved or cyclic base'); out.append(a)
        return out
    def virtual(self,name):
        v=self.types[name]; im=self.img; p=NEW_PATHS.get(name); alt=TYPED_PATHS.get(name)
        if p: start=im.u(v+0x9c); path=p; kind='tp_new_path'
        elif alt: start=alt[0]; path=alt[1:]; kind='typed_site_path'; check(self.body(start)[0][1:]==('push',hex(v)),name+' typed construction')
        else:return None
        evidence=[start]; cur=start
        for target in path[:-1]:
            choices=[z for z in self.body(cur) if z[1:] == ('call',hex(target))]; check(len(choices)==1,name+' ctor edge'); evidence.extend([choices[0][0],target]); cur=target
        stores=[z for z in self.body(cur) if z[0]==path[-1] and z[1]=='mov']; check(len(stores)==1,name+' vptr instruction')
        m=re.fullmatch(r'dword ptr \[\w+\], (0x[0-9a-f]+)',stores[0][2]); check(m,name+' vptr operand'); t=int(m[1],16);check(im.sec(t,12,True)=='.rdata' and all(im.code(im.u(t+i)) for i in (0,4,8)),name+' vtable');return kind,evidence+[path[-1]],t
    def slot_tables(self):
        im=self.img; types=[]; protocols=[]
        for a,n in sorted(self.names.items()):
            r={'type':n, 'focus':int(n in self.focus),'type_va':hx(a),'file_offset':hx(im.ofs(a)),'name_va':hx(im.u(a+12)),'basic_size':im.u(a+16),'item_size':im.u(a+20),'flags':hex(im.u(a+84)),'base_cell_va':hx(a+128),'base_va':hx(im.u(a+128)), 'base_chain':' > '.join(self.names[v] for v in self.lineage(a))}
            for off,label in sorted({**SLOTS,**TABLES}.items()):
                target=im.u(a+off); r[label]=hx(target)
                if target: check(im.code(target) if off in SLOTS else im.sec(target,4,True) in {'.data','.rdata'},f'{n}:{label} invalid {target:#x}')
            types.append(r)
            if n not in self.focus:continue
            for off,(prefix,fields) in PROTOCOL.items():
                tab=im.u(a+off)
                if not tab: continue
                for i,field in enumerate(fields.split()):
                    if field=='index' and not im.u(a+84)&(1<<17):continue
                    cell=tab+4*i; f=im.u(cell)
                    if not f: continue
                    check(im.code(f),f'{n}:{prefix}{field} invalid')
                    protocols.append({'type':n,'type_va':hx(a),'table_field':TABLES[off],'table_va':hx(tab),'slot':prefix+field,'cell_va':hx(cell),'file_offset':hx(im.ofs(cell)),'target_va':hx(f),'w0_entry':int(f in self.ranges)})
        return types,protocols
    def dispatch(self):
        im=self.img; rows=[]; maps=defaultdict(set)
        for name in self.focus:
            v=self.types[name]; vt=self.virtual(name)
            for offset in (0x48,0x4c):
                entry=im.u(v+offset); op='get' if offset==0x48 else 'set';ins=self.body(entry); call=next((z for z in ins if z[1] in ('call','jmp')), None); tgt=table=tslot=None; ev=[]; route='unresolved'; vkind=''
                delta=None
                if call:
                    if call[2].startswith('0x'):tgt=int(call[2],16);route='direct'
                    elif re.fullmatch(r'e\w{2}',call[2]):
                        # Resolve only the operand loaded into the first actual call register.
                        defs=[z for z in ins if z[0]<call[0] and z[1]=='mov' and z[2].startswith(call[2]+', ')]; m=re.fullmatch(r'\w+, dword ptr \[\w+ \+ (0x[0-9a-f]+|\d+)\]',defs[-1][2]) if defs else None
                        check(m,name+' virtual slot');delta=int(m[1],0);route='virtual_unresolved_vptr'
                        if vt:
                            vkind,ev,table=vt;tslot=table+delta;tgt=im.u(tslot);check(im.code(tgt),name+' virtual target');route='vtable'
                b=self.body(tgt) if tgt else []; extra=None
                if b and len(b)<=4 and b[-1][1]=='jmp' and b[-1][2].startswith('0x'):extra=int(b[-1][2],16);b=self.body(extra)
                h=next((i for i,z in enumerate(b) if z[1:]==('call',hex(LOOKUP))),None); mp=msite=lookup=sentinel=dispatch_load=dispatch_call=field=None
                if h is not None:
                    loads=[z for z in b[max(0,h-8):h] if z[1]=='mov' and z[2].startswith('ecx, 0x')];check(loads,name+' map load');msite=loads[-1][0];mp=int(loads[-1][2][5:],16);lookup=b[h][0];sent=next((i for i in range(h+1,min(h+35,len(b))) if b[i][1]=='cmp' and f'[{hex(mp+8)}]' in b[i][2]),None);check(im.sec(mp)=='.data' and sent is not None,name+' map sentinel');sentinel=b[sent][0]
                    for j in range(sent+1,min(sent+24,len(b))):
                        if b[j][1]=='call' and re.fullmatch(r'e\w{2}',b[j][2]):
                            reg=b[j][2];defs=[z for z in b[sent+1:j] if z[1]=='mov' and z[2].startswith(reg+', dword ptr [')]; fld=re.fullmatch(r'\w+, dword ptr \[\w+ \+ (0x[0-9a-f]+)\]',defs[-1][2]) if defs else None
                            if fld: dispatch_load=defs[-1][0];dispatch_call=b[j][0];field=int(fld[1],16)
                            break
                    maps[mp].add(name)
                rows.append({'type':name,'type_va':hx(v),'operation':op,'slot_cell_va':hx(v+offset),'wrapper_va':hx(entry),'first_transfer_va':hx(call[0] if call else None),'route':route,'vptr_witness_kind':vkind,'vptr_path':' > '.join(map(hx,ev)),'vtable_va':hx(table),'vtable_slot_offset':zhex(delta),'vtable_cell_va':hx(tslot),'target_va':hx(tgt),'tail_target_va':hx(extra),'map_va':hx(mp),'map_load_va':hx(msite),'lookup_call_va':hx(lookup),'sentinel_cmp_va':hx(sentinel),'node_field_load_va':hx(dispatch_load),'node_field_offset':zhex(field),'indirect_call_va':hx(dispatch_call)})
        return rows,maps

    def methods(self,dispatch,maps):
        im=self.img; va,sz,ofs,rs=im.sections['.text']; text=im.x[ofs:ofs+min(sz,rs)]
        rows=[]; excluded=Counter(); issues=[]; owned={}
        for mp,names in maps.items():
            explicit={n for n in names if all(n==t or self.types[n] in self.lineage(self.types[t]) for t in names)}
            owned[mp]=next(iter(explicit)) if len(explicit)==1 else ''
            # Lookup code distinguishes a pair of plain pointers vs. two
            # pointer+adjustment fields. Node link prefix occupies 8 bytes.
            modes=set()
            for r in dispatch:
                if r['map_va']!=hx(mp) or not r['node_field_offset']: continue
                field=int(r['node_field_offset'],16)
                if (r['operation'],field) in {('get',0x24),('set',0x28)}: modes.add((0x1c,4))
                elif (r['operation'],field) in {('get',0x28),('set',0x30)}: modes.add((0x20,8))
            check(len(modes)==1,f'ambiguous map pair layout {mp:#x}: {modes}'); get_off,separation=modes.pop()
            for m in re.finditer(re.escape(b'\xb9'+struct.pack('<I',mp)),text):
                site=va+m.start(); fn=self.containing(site)
                if fn is None:
                    # No W0 census coverage. Limit to a nearby explicit SEH
                    # prologue and require a contiguous aligned parse to site.
                    back=text.rfind(b'\x6a\xff\x68',max(0,m.start()-8192),m.start()); fn=va+back if back>=0 else None
                if fn is None:excluded['no_containing_function']+=1;continue
                ins=self.body(fn); ix=next((i for i,z in enumerate(ins) if z==(site,'mov','ecx, '+hex(mp))),None)
                if ix is None:excluded['no_map_instruction_from_bounded_entry']+=1;continue
                ic=next((j for j in range(ix+1,min(ix+5,len(ins))) if ins[j][1]=='call'),None)
                if ic is None or not ins[ic][2].startswith('0x') or int(ins[ic][2],16)==LOOKUP:excluded['noninsert_or_lookup']+=1;continue
                ctor=next((i for i in range(ix-1,max(ix-46,-1),-1) if ins[i][1:]==('call',IAT_CTOR)),None)
                if ctor is None:excluded['no_key_ctor_before_map']+=1;continue
                if any(z[1] in ('call','ret','jmp') for z in ins[ctor+1:ix]):excluded['intervening_transfer']+=1;continue
                pi=next((j for j in range(ctor-1,max(ctor-19,-1),-1) if ins[j][1]=='push'),None)
                if pi is None or not ins[pi][2].startswith('0x'):excluded['key_not_pushed_literal']+=1;continue
                nv=int(ins[pi][2],16); key=im.string(nv)
                if not key:excluded['nonstring_key']+=1;continue
                # Two address arguments precede insert; first is key + callback pair.
                pairrefs=[]
                local_addresses={}
                for j in range(ctor+1,ix):
                    _,op,arg=ins[j]; reg=arg.split(', ',1)[0]
                    q=re.fullmatch(r'(e\w{2}), \[esp \+ (0x[0-9a-f]+|\d+)\]',arg) if op=='lea' else None
                    if q:local_addresses[q[1]]=(j,int(q[2],0))
                    elif op=='push' and arg in local_addresses:pairrefs.append(local_addresses[arg])
                    elif reg in local_addresses:del local_addresses[reg]
                if len(pairrefs)!=2:
                    issues.append((hx(site),key,'pair_address_unresolved'));continue
                first,base=pairrefs[0]
                stores={}
                for j in range(ctor+1,first):
                    if ins[j][1]!='mov':continue
                    q=re.fullmatch(r'dword ptr \[esp \+ (0x[0-9a-f]+|\d+)\], (.+)',ins[j][2]);
                    if q: stores[int(q[1],0)]=(j,q[2])
                def source(j,operand):
                    # Last literal definition only. No propagation across a
                    # branch or volatile register clobber; not machine emulation.
                    for k in range(10):
                        if re.fullmatch(r'0x[0-9a-f]+|\d+',operand):return int(operand,0),ins[j][0]
                        mem=re.fullmatch(r'dword ptr \[esp \+ (0x[0-9a-f]+|\d+)\]',operand)
                        if mem:
                            offset=int(mem[1],0)
                            for p in range(j-1,max(-1,j-32),-1):
                                _,op,args=ins[p]
                                if op=='call' and args==IAT_CTOR:offset+=4
                                elif op=='push':offset-=4
                                elif op in ('call','ret','pop','int3') or op.startswith('j') or args.startswith('esp, '):return None,None
                                elif op=='mov' and re.match(r'dword ptr \[esp \+ (0x[0-9a-f]+|\d+)\], ',args):
                                    loc,val=args.split(', ',1)
                                    if int(loc[17:-1],0)==offset:operand=val;j=p;break
                            else:return None,None
                            continue
                        if not re.fullmatch(r'e(?:ax|bx|cx|dx|si|di|bp)',operand):return None,None
                        for p in range(j-1,-1,-1):
                            _,op,args=ins[p]
                            if op in ('ret','int3','jmp') or op.startswith('j') or (op=='call' and operand in ('eax','ecx','edx')): return None,None
                            if args.split(', ',1)[0]==operand and op not in ('push','cmp','test'):
                                if op=='xor' and args==operand+', '+operand:return 0,ins[p][0]
                                if op!='mov':return None,None
                                operand=args.split(', ',1)[1];j=p;break
                        else:return None,None
                    return None,None
                pair=[]
                for off in (get_off,get_off+separation):
                    at=stores.get(base+off); dest,origin=source(*at) if at else (None,None)
                    if dest and not im.code(dest):dest=origin=None
                    pair.append((dest,origin,ins[at[0]][0] if at else None))
                (getter,gsrc,gstore),(setter,ssrc,sstore)=pair
                biases=[]
                for off in (get_off+4,get_off+separation+4):
                    at=stores.get(base+off) if separation==8 else None
                    value,origin=source(*at) if at else (None,None)
                    biases.append((str(value-2**32 if value is not None and value>=2**31 else value) if value is not None else '',hx(origin)))
                nxt=ins[ic+1:ic+24]; reg='no_duplicate_name_witness'; sink=None
                for j in range(2,len(nxt)):
                    if nxt[j][1]=='call' and nxt[j][2] in map(hex,NAME_HELPERS):
                        if nxt[j-2][1:]==('push',hex(nv)) and nxt[j-1][1:]==('mov','ecx, '+hex(mp+0x28)):
                            reg=NAME_HELPERS[int(nxt[j][2],16)];sink=nxt[j][0]
                        break
                    if nxt[j][1:]==('call',IAT_CTOR) or nxt[j][1]=='ret':break
                md=native=maker=flags=None;native_name=''; readonly='not_established';error_va=None
                gb=self.body(getter) if getter else []
                for k in range(1,len(gb)):
                    if gb[k][1:]==('call','0x6f94a0') and gb[k-1][1]=='push' and gb[k-1][2].startswith('0x'):
                        a=int(gb[k-1][2],16)
                        if im.sec(a,16,True) in ('.data','.rdata'):
                            n=im.string(im.u(a));cb=im.u(a+4);fl=im.u(a+8)
                            if n and re.fullmatch(r'[a-zA-Z_]\w*',n) and im.code(cb) and fl in (1,3,4,8): md,native,maker,flags,native_name=a,cb,gb[k][0],fl,n
                        break
                    if gb[k][1]=='ret':break
                sb=self.body(setter) if setter else []
                for _,op,val in sb:
                    if op=='ret':break
                    if op=='push' and val.startswith('0x'):
                        ptr=int(val,16); msg=im.string(ptr)
                        if msg and 'read-only' in msg:readonly='read_only_diagnostic';error_va=ptr;break
                if not getter or not setter:issues.append((hx(site),key,'unresolved_callback_literal'))
                if reg=='method_registry' and not native:issues.append((hx(site),key,'unresolved_method_descriptor'))
                rows.append({'map_anchor':owned[mp], 'map_va':hx(mp),'name':key,'name_va':hx(nv),'key_push_va':hx(ins[pi][0]),'key_ctor_call_va':hx(ins[ctor][0]),'writer_va':hx(fn),'map_load_va':hx(site),'insert_call_va':hx(ins[ic][0]),'insert_target_va':hx(int(ins[ic][2],16)),'registry_class':reg,'name_helper_call_va':hx(sink),'pair_kind':'pointer_with_adjustment' if separation==8 else 'plain_pointer','get_this_adjustment':biases[0][0],'get_adjustment_source_va':biases[0][1],'set_this_adjustment':biases[1][0],'set_adjustment_source_va':biases[1][1],'getter_va':hx(getter),'getter_literal_va':hx(gsrc),'getter_pair_store_va':hx(gstore),'setter_va':hx(setter),'setter_literal_va':hx(ssrc),'setter_pair_store_va':hx(sstore),'setter_evidence':readonly,'diagnostic_va':hx(error_va),'method_creator_call_va':hx(maker),'methoddef_va':hx(md),'native_name':native_name,'method_flags':zhex(flags),'method_va':hx(native)})
        rows.sort(key=lambda r:(r['map_anchor'],r['map_va'],r['name'],r['map_load_va']))
        return rows,dict(sorted(excluded.items())),issues

    def ancestry(self,members,dispatch,maps):
        im=self.img; bymap={int(r['map_va'],16):r['map_anchor'] for r in members}; roots={}
        for slot in range(0x8a4a4c,0x8a68cd,4):
            root=im.u(slot)
            if not root:continue
            # The first MOV/ECX and direct CALL must be in this CRT-targeted stub.
            o=im.ofs(root)
            if im.x[o:o+1]!=b'\xb9' or im.x[o+5:o+6]!=b'\xe8':continue
            m=im.u(root+1)
            if m not in maps:continue
            fn=root+10+struct.unpack_from('<i',im.x,o+6)[0];check(im.code(fn) and m not in roots,'ambiguous map initializer'); roots[m]=(slot,root,fn)
        regs=[]
        for m in sorted(maps):
            owner=bymap.get(m,''); witnesses=roots.get(m); check(witnesses, f'missing map init: {m:#x}'); slot,root,ctor=witnesses; ins=self.body(ctor); cs=[z for z in ins if z[1]=='call']; init=next((p for p,_,op in cs if op=='0x68b550'),None);check(init,'missing metadata list constructor')
            parent=call=None
            for i in range(2,len(ins)):
                if ins[i][1:]!=('call','0x68a900'):continue
                a,b=ins[i-2:i];check(a[1]=='push' and b[1:]==('mov','ecx, '+hex(m+0x28)),'registry parent layout');parent=int(a[2],16)-0x28;call=ins[i][0]
            writers={int(r['writer_va'],16) for r in members if r['map_va']==hx(m)}
            writer_calls={int(op,16):p for p,_,op in cs if op.startswith('0x') and int(op,16) in writers};check(writers==writer_calls.keys(),f'missing writer call: {m:#x}')
            for r in members:
                if r['map_va']==hx(m):r['writer_call_va']=hx(writer_calls[int(r['writer_va'],16)])
            po=bymap.get(parent,''); chain=self.lineage(self.types[owner]) if owner else []; direct=self.names[chain[0]] if chain else '';agreement='explicit_immediate_base' if direct and po==direct else 'ancestor_not_immediate' if po and self.types[po] in chain else 'not_comparable'
            regs.append({'map_va':hx(m),'map_anchor':owner,'dispatch_consumers':';'.join(sorted(maps[m])),'crt_cell_va':hx(slot),'initializer_va':hx(root),'constructor_va':hx(ctor),'metadata_constructor_call_va':hx(init),'observed_writer_count':len(writers),'name_registry_va':hx(m+0x28),'parent_link_call_va':hx(call),'parent_name_registry_va':hx(parent+0x28 if parent else None),'parent_map_va':hx(parent),'parent_map_anchor':po,'anchor_tp_base':direct,'static_name_graph_comparison':agreement})
        check(self.body(0x68a900)[:4]==[(0x68a900,'mov','eax, dword ptr [esp + 4]'),(0x68a904,'cmp','eax, ecx'),(0x68a906,'je','0x68a90b'),(0x68a908,'mov','dword ptr [ecx + 0x28], eax')],'link body mismatch')
        return regs

    def adjacent_exports(self,dispatch):
        # Separate evidence channel: describe adjacency, not an inferred
        # dispatch route. Ignore unmatched stubs rather than guessing labels.
        im=self.img; out=[]
        for slot in range(0x8a4a50,0x8a68cd,4):
            root=im.u(slot); prev=im.u(slot-4)
            if not root or not prev:continue
            ao=im.ofs(prev)
            if im.x[ao:ao+1]!=b'\xb9' or im.x[ao+5:ao+6]!=b'\xe8':continue
            reg=im.u(prev+1); ro=im.ofs(root); raw=im.x[ro:ro+32]
            if raw[:1] not in (b'\x68',b'\xa1'):continue
            ins=self.body(root); index=next((i for i,z in enumerate(ins[:8]) if z[1:]==('call','0x65a720')),None)
            if index is None:continue
            before=ins[:index]; pushes=[z for z in before if z[1]=='push'];setreg=before[-1]
            if len(pushes)!=3 or setreg[1:]!=('mov','ecx, '+hex(reg+0x54)) or not pushes[0][2].startswith('0x') or not pushes[2][2].startswith('0x'):continue
            typ=int(pushes[0][2],16); name=self.names.get(typ)
            if name not in self.focus:continue
            if pushes[1][2].startswith('0x'):symbol=im.string(int(pushes[1][2],16))
            elif before[0][1:]==('mov',f'eax, dword ptr [{hex(typ+12)}]') and pushes[1][2]=='eax':symbol=name
            else:continue
            module=im.string(int(pushes[2][2],16));check(symbol and module,'missing exported name')
            ctor=prev+10+struct.unpack_from('<i',im.x,ao+6)[0]; cs=self.body(ctor);check(any(z[1:]==('call','0x68b550') for z in cs),'adjacent map lacks metadata constructor'); parent=None
            for i,z in enumerate(cs):
                if z[1:]==('call','0x68a900') and i>=2 and cs[i-1][1:]==('mov','ecx, '+hex(reg+0x28)) and cs[i-2][1]=='push':parent=int(cs[i-2][2],16)-0x28
            keyed=set()
            for _,op,val in cs:
                if op!='call' or not val.startswith('0x'):continue
                child=self.body(int(val,16))
                if not any(z[1:]==('mov','ecx, '+hex(reg)) for z in child):continue
                for i,z in enumerate(child):
                    if z[1]=='call' and z[2] in map(hex,NAME_HELPERS) and i>=2 and child[i-1][1:]==('mov','ecx, '+hex(reg+0x28)) and child[i-2][1]=='push':
                        key=im.string(int(child[i-2][2],16));check(key,'nonliteral list name');keyed.add(key)
            lookup={r['operation']:r['map_va'] for r in dispatch if r['type']==name}
            out.append({'type':name,'type_va':hx(typ),'module':module,'export':symbol,'registration_crt_va':hx(slot),'registration_initializer_va':hx(root),'registration_call_va':hx(ins[index][0]),'registrar_storage_va':hx(reg+0x54),'preceding_crt_va':hx(slot-4),'preceding_initializer_va':hx(prev),'preceding_map_va':hx(reg),'preceding_map_ctor_va':hx(ctor),'name_registry_parent_map_va':hx(parent),'name_list_keys':';'.join(sorted(keyed)),'first_get_map_va':lookup['get'],'first_set_map_va':lookup['set'],'get_map_same':int(hx(reg)==lookup['get']),'set_map_same':int(hx(reg)==lookup['set'])})
        return out

    def name_sink_control(self,members,maps):
        # Independent shape: no census entries, no key constructors, no
        # back-slicing. Check exact sites, name VAs and map IDs, not counts.
        im=self.img;va,vs,ofs,raw=im.sections['.text'];text=im.x[ofs:ofs+min(vs,raw)]
        expected={(int(r['name_helper_call_va'],16),int(r['name_va'],16),int(r['map_va'],16),r['registry_class']) for r in members if r['name_helper_call_va']}; seen=set()
        for m in re.finditer(rb'(?=\x68(.{4})\xb9(.{4})\xe8(.{4}))',text,re.DOTALL):
            key,reg=(struct.unpack('<I',m[i])[0] for i in (1,2));mp=reg-0x28
            if mp not in maps:continue
            call=va+m.start()+10;target=call+5+struct.unpack('<i',m[3])[0]
            if target in NAME_HELPERS:seen.add((call,key,mp,NAME_HELPERS[target]))
        check(seen==expected,'name helper site/key/map/kind mismatch')
        unlisted=[r for r in members if not r['name_helper_call_va']];check(Counter((int(r['map_va'],16),r['name']) for r in unlisted)==Counter((m,n) for m in maps for n in ('__members__','__methods__')),'unexpected unlisted key coverage')
        return len(seen)

    def normalized_slots(self):
        out=[]; im=self.img
        for v,name in sorted(self.names.items()):
            for off,slot in SLOTS.items():
                f=im.u(v+off)
                if not f:continue
                at=self.containing(f);out.append({'type':name,'type_va':hx(v),'slot':slot,'offset':hex(off),'cell_va':hx(v+off),'cell_file_offset':hx(im.ofs(v+off)),'target_va':hx(f),'target_file_offset':hx(im.ofs(f)),'w0_coverage':'entry' if f in self.ranges else 'within_body' if at else 'absent','w0_owner_entry_va':hx(at)})
        return out

    def avatar(self,repo,members):
        cache=repo/'runs/sho-wave0-913311e/output'; module='entities/client/Avatar.pyc'; av=next(r for r in csv.DictReader((cache/'source-selection.tsv').open(encoding='utf-8'),delimiter='\t') if r['pyc_relative_to_dev_res']==module); p=repo/'Storm Hawks Sky Race/dev/res'/module; blob=av['source_blob'];source=subprocess.run(['git','--no-replace-objects','-C',str(repo),'cat-file','blob',blob],check=True,stdout=subprocess.PIPE,env={**os.environ,'GIT_NO_LAZY_FETCH':'1'},timeout=15).stdout
        pyc=p.read_bytes();check(hashlib.sha256(pyc).hexdigest()==av['pyc_sha256'] and hashlib.sha256(source).hexdigest()==av['source_sha256'],'Avatar identities differ'); raw=source.decode('ascii').splitlines(); cls=lambda n,rex: bool(re.fullmatch(rex,raw[n-1].strip()));check(cls(16,r'class Avatar\(BigWorld\.Entity\):') and cls(371,r'class PlayerAvatar\(Avatar\):') and cls(20,r'self\.filter = BigWorld\.AvatarFilter\(\)'),'Avatar historical source shape')
        # Fixed Python 2.5 root header and bounded opcode framing only. Do not
        # deserialize the file or assert that source/bytecode names are equal.
        check(pyc[:4].hex()=='b3f20d0a' and pyc[8:9]==b'c' and pyc[25:26]==b's','unexpected root header');size=struct.unpack_from('<I',pyc,26)[0];check(size==223 and size<=len(pyc)-30,'unexpected root code extent');code=memoryview(pyc)[30:30+size];ins=[];k=0
        while k<size:
            op=code[k];ins.append((k,op,struct.unpack_from('<H',code,k+1)[0] if op>=90 else None));k+=3 if op>=90 else 1
        check(k==size,'root opcode framing'); shapes=[[x[1] for x in ins[i-7:i+2]] for i,x in enumerate(ins) if x[1]==89]; check(shapes==[[100,101,105,102,100,132,131,89,90],[90,100,101,102,100,132,131,89,90]],'unexpected class shapes');builds=[{'co_code_offset':hex(o),'file_offset':hex(o+30)} for o,op,_ in ins if op==89];
        # Minimal checked native/source joins. These records name call candidates,
        # never a proof of receiver identity at an actual historical invocation.
        joins=[]
        for line,fragment,t,n in [(20,'self.filter =','Entity','filter'),(95,'self.model.motors','PyModel','motors'),(108,'self.model.action(','PyModel','action'),(340,'self.model.addMotor(','PyModel','addMotor'),(350,'self.model.node(','PyModel','node'),(648,'self.position','Entity','position')]:
            check(fragment in raw[line-1],f'Avatar source witness {line}'); reg=next(r for r in members if r['map_anchor']==t and r['name']==n);joins.append({'source_line':line,'candidate_type':t,'name':n,'map_va':reg['map_va'],'getter_va':reg['getter_va'],'setter_va':reg['setter_va'],'method_va':reg['method_va']})
        return {'historical_source_revision':av['source_revision'],'historical_source_blob':blob,'source_sha256':av['source_sha256'],'pyc':p.relative_to(repo).as_posix(),'pyc_sha256':av['pyc_sha256'],'source_selection':av['static_comparison'],'bytecode_equivalence':av['bytecode_equivalence'],'historical_classes':[{'line':16,'class':'Avatar','base':'BigWorld.Entity','native_anchor_va':hx(self.types['Entity'])},{'line':371,'class':'PlayerAvatar','base':'Avatar','native_anchor_va':''}],'root_code_file_offset':'0x1e','root_code_bytes':size,'root_build_class_sites':builds,'native_property_or_method_candidates':joins,'limits':'Class names, bases and source-line joins are historical source evidence. The raw .pyc separately contains two BUILD_CLASS sequences; no .pyc name resolution, load, import or execution.'}

    def lifecycle(self,members):
        # Opposite direction to a PyMethodDef: the engine fetches a Python
        # attribute by name. Match key, separate context string, lookup result
        # passed to the call adapter, and validated call-slot path.
        im=self.img; owners={'enterWorld':0x499c10,'onEnterSpace':0x499c10,'leaveWorld':0x49c5c0,'onLeaveSpace':0x49c5c0,'onBecomePlayer':0x49c060,'onBecomeNonPlayer':0x49c0e0,'prerequisites':0x49ede0,'targetFocus':0x497ee0,'targetBlur':0x497f40,'targetModelChanged':0x499e40}; out=[]
        def ins_at(entry,site,op,args):check((site,op,args) in self.body(entry),f'callback witness {site:#x}')
        for entry,site,op,args in [(0x6df760,0x6df768,'mov','eax, dword ptr [eax + 0x20]'),(0x6df760,0x6df795,'call','0x6de330'),(0x6de330,0x6de3a8,'mov','eax, dword ptr [edi + 0x48]'),(0x6de330,0x6de3b1,'call','eax'),(0x41f300,0x41f317,'call','0x657140'),(0x657140,0x657181,'call','0x6df870'),(0x657140,0x65718f,'call','0x7036f0'),(0x7036f0,0x7036fc,'call','0x707680'),(0x707680,0x707726,'call','0x703710'),(0x703710,0x703717,'mov','eax, dword ptr [ecx + 0x40]'),(0x703710,0x70372a,'call','eax')]:ins_at(entry,site,op,args)
        for name,entry in owners.items():
            candidates=[]
            for lo,hi in self.ranges[entry]:
                o=im.ofs(lo,hi-lo+1)
                seq=[(z.address,z.mnemonic,z.op_str) for z in self.cs.disasm(im.x[o:o+hi-lo+1],lo)]
                pushes={i:(int(z[2],16),im.string(int(z[2],16))) for i,z in enumerate(seq) if z[1]=='push' and z[2].startswith('0x')}
                candidates.extend((seq,pushes,j) for j,(_,value) in pushes.items() if value==name)
            check(len(candidates)==1, 'lifecycle name literal: '+name)
            ins,consts,at=candidates[0]
            context=next(i for i,(_,s) in consts.items() if s in (f'Entity::{name}: ',f'Player::{name}: '))
            lookup=next(i for i in range(at+1,min(at+7,len(ins))) if ins[i][1:]==('call','0x6df760'))
            call=next(i for i in range(lookup+1,min(lookup+12,len(ins))) if ins[i][1]=='call')
            check(ins[call][2] in ('0x657140','0x41f300') and ins[call-1][1:]==('push','eax'),'callback arg provenance')
            matches=[r for r in members if r['setter_va']==hx(entry)];out.append({'script_attribute':name,'engine_context':consts[context][1].strip(),'native_owner_va':hx(entry),'name_push_va':hx(ins[at][0]),'name_va':hx(consts[at][0]),'diagnostic_push_va':hx(ins[context][0]),'lookup_call_va':hx(ins[lookup][0]),'lookup_target_va':hx(0x6df760),'invoke_call_va':hx(ins[call][0]),'invoke_target_va':hx(int(ins[call][2],16)),'shared_call_slot_cell_offset':'0x40','shared_indirect_call_va':hx(0x70372a),'also_registered_setter':';'.join(f"{r['map_anchor']}.{r['name']}" for r in matches)})
        return out

    def controls(self):
        im=self.img
        # Positive layout controls from different interpreter-owned records.
        out={}
        for name,offset,stride,kind in [('list',0x74,16,'method'),('complex',0x78,20,'member'),('object',0x7c,20,'getset')]:
            p=im.u(self.types[name]+offset); a=p; rows=[]
            while im.u(a):
                key=im.string(im.u(a));check(key,'control invalid key'); fields=[im.u(a+i) for i in (4,8,12)]
                if kind=='method':check(im.code(fields[0]),'control invalid method')
                if kind=='getset':check(all(not k or im.code(k) for k in fields[:2]),'control invalid getset')
                rows.append([key,*map(hex,fields)]);a+=stride;check(len(rows)<128,'unterminated control')
            out[name]={'table_va':hx(p),'stride':stride,'first':rows[0],'rows_before_null':len(rows)}
        check(out['object']['first'][0]=='__class__' and out['complex']['first'][0]=='real','member/getset control')
        check(self.names[0xa1c698]=='builtin_function_or_method' and (0x6f94b3,'mov','dword ptr [esi + 4], 0xa1c698') in self.body(0x6f94a0),'method creator result type')
        return out


def main():
    ap=argparse.ArgumentParser(description=__doc__); ap.add_argument('repo',type=Path);ap.add_argument('output',type=Path);args=ap.parse_args();a=Analysis(args.repo); out=args.output;out.mkdir(parents=True,exist_ok=True)
    types,protocol=a.slot_tables();dispatch,maps=a.dispatch();members,skips,issues=a.methods(dispatch,maps);controls=a.controls();im=a.img
    # Address and role controls; distinct from exact function entry metadata.
    def row(owner,key):return next(r for r in members if r['map_anchor']==owner and r['name']==key)
    rid=row('Entity','id'); check((rid['getter_va'],rid['setter_va'],rid['setter_evidence'])==(hx(0x497a70),hx(0x497a80),'read_only_diagnostic'),'Entity.id control')
    cb=row('AvatarFilter','callback');check((cb['methoddef_va'],cb['method_va'],cb['native_name'])==(hx(0xa0ef9c),hx(0x4a95d0),'py_callback'),'method descriptor control')
    check(a.names[im.u(a.types['AvatarDropFilter']+128)]=='AvatarFilter' and a.names[im.u(a.types['AvatarFilter']+128)]=='Filter','base chain control')
    check(all(im.u(a.types['AvatarDropFilter']+i)==im.u(a.types['AvatarFilter']+i) for i in (72,76)) and im.u(a.types['AvatarDropFilter']+156)!=im.u(a.types['AvatarFilter']+156),'shared wrapper control')
    check(not ({'Avatar','PlayerAvatar'}&set(a.types)) and 'AvatarFilter' in a.types,'script name negative control')
    stats={'revision':REV,'image':a.image_path,'sha256':SHA,'address_convention':'PE preferred VA except file_offset','type_objects':len(types),'excluded_null_tp_name_va':hx(0xa51a10),'focus_types':a.focus,'explicit_nonnull_base_edges':sum(bool(r['base_va']) for r in types),'nonnull_direct_function_slots':sum(bool(r[n]) for r in types for n in SLOTS.values()),'focused_protocol_entries':len(protocol),'focus_nonnull_method_member_getset_tables':{n:[r['type'] for r in types if r['focus'] and r[n]] for n in ('tp_methods','tp_members','tp_getset')},'dispatcher_rows':len(dispatch),'dispatcher_rows_with_validated_map':sum(bool(r['map_va']) for r in dispatch),'maps_with_dispatch_evidence':len(maps),'registered_pairs':len(members),'pairs_with_both_literal_callbacks':sum(bool(r['getter_va'] and r['setter_va']) for r in members),'paired_methoddescs':sum(bool(r['method_va']) for r in members),'read_only_diagnostic_rows':sum(bool(r['diagnostic_va']) for r in members),'registry_class_counts':dict(Counter(r['registry_class'] for r in members)),'raw_map_xref_exclusions':skips,'partial_rows_or_unresolved_candidates':issues,'layout_controls':controls,'checks':['Reproduced 211 names from independent aligned PE scan and matched W0 records/name VAs/size/flags/offsets. Rejected unnamed header.','Every nonzero direct type callback and focused protocol callback points to file-backed .text. All nonzero base fields end in named, acyclic anchor chains.','Separate CPython method/member/getset tables have coherent strides and null-name terminators.','Entity.id getter/setter, AvatarFilter.callback method descriptor, AvatarDropFilter base chain/shared slots/distinct new; no native Avatar or PlayerAvatar record.']}
    registries=a.ancestry(members,dispatch,maps)
    all_slots=a.normalized_slots()
    avatar=a.avatar(args.repo,members)
    neighbors=a.adjacent_exports(dispatch)
    lifecycle=a.lifecycle(members)
    named_sink_count=a.name_sink_control(members,maps)
    check(im.u(a.types['generator']+0xbc)==0x74fdd0,'tp_del tail layout control')
    stats.update({
        'normalized_slot_w0_coverage':dict(Counter(r['w0_coverage'] for r in all_slots)),
        'unique_direct_target_w0_coverage':dict(Counter(s for s,_ in sorted({(r['w0_coverage'],r['target_va']) for r in all_slots}))),
        'registry_base_comparisons':dict(Counter(r['static_name_graph_comparison'] for r in registries)),
        'method_descriptors_unique':len({r['methoddef_va'] for r in members if r['methoddef_va']}),
        'method_targets_unique':len({r['method_va'] for r in members if r['method_va']}),
        'named_lifecycle_sites':len(lifecycle), 'focus_adjacent_type_exports':len(neighbors),
        'independent_name_helper_sites_matched':named_sink_count,
        'pair_layouts':dict(Counter(r['pair_kind'] for r in members)),
        'explicit_zero_receiver_bias_pairs':sum(r['get_this_adjustment']=='0' and r['set_this_adjustment']=='0' for r in members),
    })
    for filename,rows in [('types',types),('slots',all_slots),('protocols',protocol),('dispatch',dispatch),('members',members),('registry-parents',registries),('type-export-neighbors',neighbors),('lifecycle',lifecycle)]:
        tsv(out/(filename+'.tsv'),rows)
    for filename,doc in [('avatar-bridge',avatar),('checks',stats)]:
        (out/(filename+'.json')).write_text(json.dumps(doc,indent=2)+'\n',encoding='utf-8')
    print(f'{len(types)} records; {len(a.focus)} focus; {len(maps)} maps; {len(members)} registration pairs; {stats["paired_methoddescs"]} method descriptors; {len(lifecycle)} named lifecycle calls; {len(issues)} partial candidates.')


if __name__=='__main__': main()
