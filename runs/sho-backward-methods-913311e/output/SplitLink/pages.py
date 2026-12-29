"""Prove prior non-text bytes and six passive registration slot words in the host initializer."""
import hashlib
import re
import struct
from physical import need, rel, u32


def verify(im,mp,gen,recipe,slots):
    name=rb'whole::image_detail::\(anonymous namespace\)::(records|page_[0-9a-f]+)';symbol=re.compile(rb'(?m)^([0-9a-f]+)\s+0+\s+\d+\s+'+name+rb'\r?$');sy={}
    for m in symbol.finditer(mp):need(sy.setdefault(m[2],int(m[1],16))==int(m[1],16),'ambiguous linked page name')
    def one(pattern):
        matches={int(v,16) for v in re.findall(pattern,mp,re.M)};need(len(matches)==1,'ambiguous page accessor/ctor');return matches.pop()
    pages=one(rb'^([0-9a-f]+)\s+0+\s+\d+\s+whole::image_detail::pages\(\)\r?$');n=recipe['pages'];suffix=f'<{n}ull>(whole::image_detail::Page const (&) [{n}ull])'.encode()
    ctor=one(rb'^([0-9a-f]+)\s+0+\s+\d+\s+std::__1::span<whole::image_detail::Page [^\r\n]*'+re.escape(suffix)+rb'\r?$');b=im.b;at=pages-im.shift;end=im.ends[pages]-im.shift;ptr=sy.pop(b'records');
    refs=[p for p in range(at,end-8) if b[p:p+3]==b'\x48\x8d\x15' and rel(b,p+3,im.shift)==ptr and b[p+7]==0xe8 and rel(b,p+8,im.shift)==ctor];need(len(refs)==1,'unbound page table')
    obj=re.findall(rb'(?m)^([0-9a-f]+)\s+([0-9a-f]+)\s+\d+\s+[^\r\n]*?/'+re.escape(gen.parent.name.encode())+rb'/generated/image_data\.cpp\.obj:\(\.rdata\)\r?$',mp.replace(b'\\',b'/'))
    need(len(obj)==1,'wrong image-data object');lo,size=(int(x,16) for x in obj[0]);need(lo<=ptr<=lo+size-24*n,'detached active page table');pos=im.at(ptr,24*n);spans=[(ptr,ptr+n*24)]
    seen=0;cells={}; covered=0; zero=bytes(4096); iat=int(recipe['iat']['va'],16);iat_end=iat+recipe['iat']['bytes']; actual={};prefix_hash=hashlib.sha256()
    for sec in recipe['sections']:
        start=int(sec['va'],16);total=sec['initialized_bytes'];h=hashlib.sha256()
        for off in range(0,sec['virtual_size'],4096):
            va,rights,host,count=struct.unpack_from('<IIQQ',b,pos+24*seen);seen+=1;used=max(0,min(4096,total-off));need(va==start+off and rights=={'read':1,'read_write':3}[sec['rights']] and count<=used,'wrong physical segment')
            prefix_hash.update(struct.pack('<III',va,rights,count));data=b''
            if count:
                rva=host-im.base;need(rva==sy.pop(f'page_{va:x}'.encode()) and lo<=rva<=lo+size-count-1,'wrong initializer member');idx=im.at(rva,count+1);data=memoryview(b)[idx:idx+count];need(not b[idx+count],'unterminated mapped prefix');spans.append((rva,rva+count+1))
            else:need(not host,'unexpected pointer for zero page')
            h.update(data);h.update(zero[:used-count]);a,z=max(va,iat),min(va+4096,iat_end)
            if a<z:need(rights==1 and z-va<=count and not any(data[a-va:z-va]),'active nonzero or writable guest IAT');covered+=z-a
            for slot,registration in slots.items():
                if va<=slot<va+4096:need(rights==1 and slot+4<=va+count and u32(data,slot-va)==registration,'inactive/writable registration slot');cells[hex(slot)]=hex(registration)
        need(h.hexdigest()==sec['initialized_sha256'],'changed installed page bytes in '+sec['name']);actual[sec['name']]=h.hexdigest()
    spans.sort();need(not sy and seen==n and covered==iat_end-iat and len(cells)==len(slots) and all(a[1]<=b[0] for a,b in zip(spans,spans[1:])),'page coverage or alias');return {'pages':seen,'prefixes':len(spans)-1,'guest_iat_zero_readonly':covered,'readonly_crt_words':cells,'sections':actual,'row_byte_counts':prefix_hash.hexdigest()}
