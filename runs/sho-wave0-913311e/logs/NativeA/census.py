"""Read only the named revision's tracked Windows images. No image is loaded or invoked."""
from collections import Counter
from hashlib import sha1, sha256
from pathlib import Path, PurePosixPath
from math import log2
import struct, subprocess, json

W=Path(__file__).resolve().parents[2]
ROOT=W.parents[1]
REV='913311e027f30ba27b887cb5a66569b8ffe7329d'
DIRECTORIES=('EXPORT','IMPORT','RESOURCE','EXCEPTION','SECURITY_FILE_OFFSET','BASERELOC','DEBUG','ARCHITECTURE','GLOBALPTR','TLS','LOAD_CONFIG','BOUND_IMPORT','IAT','DELAY_IMPORT','CLR','RESERVED')
COFF_FLAGS={1:'RELOCS_STRIPPED',2:'EXECUTABLE_IMAGE',4:'LINE_NUMS_STRIPPED',8:'LOCAL_SYMS_STRIPPED',0x20:'LARGE_ADDRESS_AWARE',0x100:'32BIT_MACHINE',0x200:'DEBUG_STRIPPED',0x1000:'SYSTEM',0x2000:'DLL'}
DLL_FLAGS={0x20:'HIGH_ENTROPY_VA',0x40:'DYNAMIC_BASE',0x80:'FORCE_INTEGRITY',0x100:'NX_COMPAT',0x200:'NO_ISOLATION',0x400:'NO_SEH',0x800:'NO_BIND',0x1000:'APPCONTAINER',0x2000:'WDM_DRIVER',0x4000:'GUARD_CF',0x8000:'TERMINAL_SERVER_AWARE'}

def tracked_images():
    source=subprocess.check_output(['git','-C',str(ROOT),'ls-tree','-r','-z',REV]); rec=[]
    for row in source.split(b'\0'):
        if not row: continue
        meta,path=row.split(b'\t',1); path=path.decode('utf-8'); ms=meta.split()
        if PurePosixPath(path).suffix.lower() not in ('.dll','.exe','.pyd','.ocx','.sys','.scr','.cpl'): continue
        assert ms[1]==b'blob'
        rec.append((path,ms[2].decode()))
    assert len(rec)==20
    return rec

def image_bytes(path,blob):
    b=(ROOT/path).read_bytes(); assert sha1(b'blob '+str(len(b)).encode()+b'\0'+b).hexdigest()==blob, path
    return b

class PE:
    def __init__(self,b):
        self.b=b; e=self.u32(0x3c); assert b[:2]==b'MZ' and b[e:e+4]==b'PE\0\0'
        self.pe=e; self.machine,self.n,self.stamp,self.symoff,self.nsym,self.optsize,self.flags=self.unpack('<HHIIIHH',e+4)
        o=self.o=e+24; self.magic=self.u16(o); assert self.magic==0x10b and self.optsize>=96
        self.base=self.u32(o+28); self.hdrsz=self.u32(o+60); self.entry=self.u32(o+16)
        n=self.u32(o+92); assert n<=16 and 96+n*8<=self.optsize
        self.dd=[self.unpack('<II',o+96+8*i) for i in range(n)]+[(0,0)]*(16-n)
        self.s=[]
        for i in range(self.n):
            t=o+self.optsize+40*i; name=b[t:t+8].split(b'\0')[0].decode('ascii'); vs,va,rs,ra=self.unpack('<IIII',t+8); ch=self.u32(t+36)
            assert rs==0 or ra+rs<=len(b)
            self.s.append({'name':name,'rva':va,'virtual_size':vs,'raw_offset':ra,'raw_size':rs,'characteristics':ch,'permissions':''.join(c if ch&v else '-' for c,v in [('R',0x40000000),('W',0x80000000),('X',0x20000000)])})
    def unpack(self,f,o): return struct.unpack_from(f,self.b,o)
    def u32(self,o): return self.unpack('<I',o)[0]
    def u16(self,o): return self.unpack('<H',o)[0]
    def section(self,rva):
        for s in self.s:
            d=rva-s['rva']
            if 0<=d<max(s['virtual_size'],s['raw_size']): return s
        return None
    def off(self,rva,k=1):
        assert k>0
        if 0<=rva and rva+k<=self.hdrsz: return rva
        s=self.section(rva)
        if s and rva-s['rva']+k<=s['raw_size']: return rva-s['rva']+s['raw_offset']
        raise ValueError(('unmapped',hex(rva),k))
    def text(self,rva):
        off=self.off(rva); end=self.b.index(b'\0',off,min(len(self.b),off+16384)); self.off(rva,end-off+1)
        return self.b[off:end].decode('ascii')
    def at(self,rva): return self.u32(self.off(rva,4))
    def thunks(self,rva):
        if not rva: return None,[]
        count=0; ordinal=0; loaders=set()
        while count < 100000:
            val=self.at(rva+4*count)
            if not val: break
            if val&0x80000000: ordinal+=1
            else:
                name=self.text(val+2)
                if name in {'LoadLibraryA','LoadLibraryW','LoadLibraryExA','LoadLibraryExW','GetProcAddress','LdrLoadDll','LdrGetProcedureAddress'}: loaders.add(name)
            count+=1
        assert count<100000
        return {'by_name':count-ordinal,'by_ordinal':ordinal},sorted(loaders)
    def imports(self):
        edges=[]
        for idx,kind,step in [(1,'import',20),(13,'delay_import',32)]:
            start,size=self.dd[idx]
            if not start: continue
            for i in range(65536):
                r=start+i*step; a=self.unpack('<'+'I'*(step//4),self.off(r,step))
                if not any(a): break
                if idx==1:
                    name=a[3]; lookup=a[0] or a[4]; iat=a[4]; stamp=a[1]
                    if not a[0] and stamp: lookup=0 # bound IAT may no longer hold IMAGE_IMPORT_BY_NAME pointers
                else:
                    conv=lambda x: x-self.base if x and not a[0]&1 else x
                    name=conv(a[1]); lookup=conv(a[4]); iat=conv(a[3]); stamp=a[7]
                counts,loaders=self.thunks(lookup); edge={'kind':kind,'descriptor_rva':r,'dll':self.text(name),'iat_rva':iat,'lookup_rva':lookup or None,'thunk_counts':counts,'imported_loader_apis':loaders}; edges.append(edge)
            else: raise ValueError('unterminated descriptors')
        return edges
    def exports(self):
        rva,size=self.dd[0]; fwd={}
        if not rva: return {'named_entries':0,'nonzero_eat_entries':0,'forwarders_by_dll':fwd}
        t=self.off(rva,40); n,names,eat=self.unpack('<III',t+20); assert n<100000 and names<100000
        count=0
        for i in range(n):
            a=self.at(eat+i*4)
            if a: count+=1
            if rva<=a<rva+size:
                name,_,sym=self.text(a).rpartition('.'); assert name and sym
                fwd[name]=fwd.get(name,0)+1
        return {'named_entries':names,'nonzero_eat_entries':count,'forwarders_by_dll':fwd}
    def info(self):
        o=self.o; raw_end=max([self.hdrsz]+[s['raw_offset']+s['raw_size'] for s in self.s]); assert raw_end<=len(self.b)
        sections=[]
        for s in self.s:
            n=s['raw_size']; hist=Counter(memoryview(self.b)[s['raw_offset']:s['raw_offset']+n]); e=-sum((k/n)*log2(k/n) for k in hist.values()) if n else None
            sections.append(dict(s,raw_shannon_bits_per_byte=round(e,4) if n else None))
        upx_sections=[s['name'] for s in sections if s['name'].upper().startswith('UPX')]; upx=self.b.find(b'UPX!'); eps=self.section(self.entry); epname=eps['name'] if eps else None
        return {'pe_header_offset':self.pe,'machine':self.machine,'machine_name':{0x14c:'I386'}.get(self.machine),'optional_header_magic':self.magic,'format':'PE32','type':'dll' if self.flags&0x2000 else 'exe','coff_timestamp_raw':self.stamp,'coff_characteristics':self.flags,'coff_flags':[n for b,n in COFF_FLAGS.items() if self.flags&b],'coff_symbol_count':self.nsym,'coff_symbol_pointer':self.symoff,'image_base':self.base,'entry_rva':self.entry,'entry_va':self.base+self.entry,'entry_section':epname,'image_size':self.u32(o+56),'header_size':self.hdrsz,'section_alignment':self.u32(o+32),'file_alignment':self.u32(o+36),'linker_version':list(self.b[o+2:o+4]),'subsystem':self.u16(o+68),'subsystem_name':{2:'WINDOWS_GUI',3:'WINDOWS_CUI'}.get(self.u16(o+68)),'dll_characteristics':self.u16(o+70),'dll_flags':[n for b,n in DLL_FLAGS.items() if self.u16(o+70)&b],'nonempty_directories':{DIRECTORIES[i]:{'rva' if i!=4 else 'file_offset':a,'size':s} for i,(a,s) in enumerate(self.dd) if a or s},'sections':sections,'packing_evidence':{'UPX_named_sections':upx_sections,'UPX_bang_first_file_offset':upx if upx>=0 else None,'zero_raw_nonempty_virtual_sections':[s['name'] for s in sections if s['raw_size']==0 and s['virtual_size']],'write_execute_sections':[s['name'] for s in sections if s['permissions'][1:]=='WX'],'raw_entropy_ge_7p5_sections':[s['name'] for s in sections if s['raw_shannon_bits_per_byte'] is not None and s['raw_shannon_bits_per_byte']>=7.5],'bytes_after_section_data':len(self.b)-raw_end,'after_section_file_offset':raw_end if len(self.b)>raw_end else None,'assessment':'UPX-style on-disk layout; no unpacking attempted' if upx_sections and upx>=0 else 'No positive UPX layout+marker match; packing not ruled out'}}

def main():
    rec=tracked_images(); shipped={}
    for path,_ in rec: shipped.setdefault(PurePosixPath(path).name.lower(),[]).append(path)
    images=[]
    for path,blob in rec:
        b=image_bytes(path,blob); p=PE(b); info=p.info(); edges=p.imports()
        for edge in edges: edge['shipped_filename_matches']=shipped.get(edge['dll'].lower(),[])
        info.update({'path':path,'git_blob':blob,'file_bytes':len(b),'sha256':sha256(b).hexdigest(),'direct_edges':edges,'export_profile':p.exports()}); images.append(info)
        print(path.rsplit('/',1)[-1],info['machine_name'],info['entry_rva'],len(edges),','.join(e['dll'] for e in edges),info['packing_evidence']['UPX_named_sections'],info['packing_evidence']['bytes_after_section_data'],flush=True)
    out={'schema_version':1,'revision':REV,'scope':'20 tracked exe/dll files selected by case-insensitive Windows-image extension; working bytes checked against each revision blob. This is not a scan for embedded images.','method':'Little-endian PE32 headers + raw-backed RVA translation. IMPORT and DELAY_IMPORT descriptors, counted lookup thunks; export table scanned for forwarder RVAs. No DLL loading, unpacking, execution, or recursive dependency resolution. Numeric file offsets/RVAs/VAs are unsigned decimal; VA = preferred image base + RVA.','edge_semantics':'One direct edge per descriptor, spelling preserved. Case-insensitive basename matches against this inventory are candidates, not loader resolution; an empty list means not one of these 20, not missing from Windows. Bound-IAT-only descriptors, if any, have null thunk_counts. Dynamic loads, embedded code, scripts and dependencies hidden by packers are outside these tables. COFF timestamps are uninterpreted. After-section data may include certificates or symbol tables: not a packing verdict.','image_count':len(images),'edge_descriptors':sum(len(x['direct_edges']) for x in images),'shipped_match_descriptors':sum(bool(e['shipped_filename_matches']) for x in images for e in x['direct_edges']),'images':images}
    (W/'output/NativeA_inventory.json').write_text(json.dumps(out,indent=2)+'\n',encoding='utf-8')
if __name__=='__main__': main()
