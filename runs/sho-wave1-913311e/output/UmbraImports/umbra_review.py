"""Read PE32 tables and check narrow x86 byte witnesses; never load an image.
Usage: python -I -B umbra_review.py REPO OUTPUT_JSON
Addresses are preferred VAs, image-specific. The cached flat file is not a PE.
"""
import argparse
import csv
import hashlib
import json
from pathlib import Path
import re
import struct

REV = '913311e027f30ba27b887cb5a66569b8ffe7329d'
GAME = Path('Storm Hawks Sky Race/dev/game')
BASE = 0x10001000
UFLAT = '38f29dcdbe74036e008db1a97a307ff8137a62a55f36141e41c6898a87532884'
UPACK = '346de4fb3a50ca53c496a912c31593097c62da181d79f25fd7daa93a1ad73937'
SHO = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'

def sha(b):
    return hashlib.sha256(b).hexdigest()

def check(ok, message):
    if not ok:
        raise ValueError(message)

def zstr(data, n):
    return data[n:data.index(0, n, n+4096)].decode('ascii')

class PE:
    def __init__(self, data):
        self.b = data
        h = self.u32(60)
        check(data[:2] == b'MZ' and data[h:h+4] == b'PE\0\0', 'not a PE')
        self.o = h+24
        check(self.u16(self.o) == 0x10b, 'not PE32')
        self.base = self.u32(self.o+28)
        sh = self.o+self.u16(h+20)
        self.sections = [struct.unpack_from('<8s4I', data, sh+40*i) for i in range(self.u16(h+6))]

    def u16(self, n): return struct.unpack_from('<H', self.b, n)[0]
    def u32(self, n): return struct.unpack_from('<I', self.b, n)[0]
    def directory(self, i):
        return struct.unpack_from('<II', self.b, self.o+96+8*i) if i < self.u32(self.o+92) else (0, 0)
    def off(self, v):
        if 0 <= v < self.u32(self.o+60): return v
        return next(ro+v-r for _,_,r,rs,ro in self.sections if r <= v < r+rs)
    def va(self, off):
        if 0 <= off < self.u32(self.o+60): return self.base+off
        return next((self.base+r+off-ro for _,_,r,rs,ro in self.sections if ro <= off < ro+rs), None)
    def label(self, r): return zstr(self.b, self.off(r))
    def descriptors(self, delay=False):
        r,size = self.directory(13 if delay else 1)
        if not r: return []
        out = []; step = 32 if delay else 20
        for d in range(r, r+size-step+1, step):
            o = self.off(d); fields = struct.unpack_from('<8I' if delay else '<5I', self.b, o)
            if not any(fields): return out
            if delay:
                attr,name,_,iat,lookup,*_ = fields
                if not attr & 1:
                    name -= self.base; iat -= self.base
                    if lookup: lookup -= self.base
            else:
                lookup,_,_,name,iat = fields
            out.append(dict(dll=self.label(name), descriptor_rva=hex(d), iat_rva=hex(iat), lookup_rva=hex(lookup or iat)))
        raise ValueError('unterminated descriptor list')
    def imports(self, desc):
        lookup = int(desc['lookup_rva'],16); iat = int(desc['iat_rva'],16)
        for i in range(65536):
            word = self.u32(self.off(lookup+4*i))
            if not word: return
            yield self.base+iat+4*i, (f'#{word & 65535}' if word & 0x80000000 else self.label(word+2))
        raise ValueError('unterminated thunks')
    def exports(self):
        r,size = self.directory(0); e = self.off(r)
        first,nf,nn,ea,na,oa = struct.unpack_from('<6I', self.b, e+16)
        names = {}
        for i in range(nn):
            k = self.u16(self.off(oa+2*i)); names.setdefault(k,[]).append(self.label(self.u32(self.off(na+4*i))))
        out = []
        for k in range(nf):
            target = self.u32(self.off(ea+4*k))
            if target: out.append(dict(ordinal=first+k, names=names.get(k,[]), preferred_va=hex(self.base+target), forwarder=self.label(target) if r <= target < r+size else None))
        return out

def literal_hits(data, get_va):
    hits=[]
    for encoding,step,pattern in [('ascii',1,b'umbra'),('utf-16le',2,'umbra'.encode('utf-16le'))]:
        for m in re.finditer(pattern, data, re.I):
            left,right=m.span()
            # Include immediate identifier characters, not neighboring arbitrary data.
            def ident(p):
                return data[p:p+1] in set_of_chars and (step==1 or data[p+1:p+2]==b'\0')
            while left>=step and m.start()-left < 64*step and ident(left-step): left-=step
            while right+step<=len(data) and right-m.end()<64*step and ident(right): right+=step
            va=get_va(left)
            hits.append(dict(encoding=encoding, token=data[left:right].decode(encoding), token_offset=hex(left), token_va=None if va is None else hex(va), match_offset=hex(m.start())))
    return hits
set_of_chars={bytes([n]) for n in b'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_.$@?'}

def table(path):
    with path.open(encoding='ascii', newline='') as f: return list(csv.DictReader(f,delimiter='\t'))

# Manually instruction-bounded sites: module literal, handle import, resolver access,
# (symbol literal instruction, call through GetProcAddress or the loaded register).
GROUPS = [
    (0x10080815,0x1008081a,0x1008082a,[(0x10080824,0x1008082a)]),
    (0x100815f2,0x100815f7,0x10081612,[(0x1008160c,0x10081612)]),
    (0x10081669,0x1008166e,0x10081689,[(0x10081683,0x10081689)]),
    (0x1008175b,0x10081760,0x1008178e,[(0x10081786,0x10081794),(0x1008179c,0x100817a4)]),
    (0x10081a34,0x10081a39,0x10081a4f,[(0x10081a55,0x10081a5b),(0x10081a5d,0x10081a68),(0x10081a6a,0x10081a75),(0x10081a77,0x10081a82)]),
    (0x1008334c,0x10083351,0x10083361,[(0x1008335b,0x10083361)]),
    (0x10091e4d,0x10091e52,0x10091e62,[(0x10091e68,0x10091e6e),(0x10091e7e,0x10091e8b),(0x10091e93,0x10091ea0),(0x10091ecf,0x10091ed5),(0x10091ee7,0x10091eed)]),
    (0x10092def,0x10092df4,0x10092e24,[(0x10092e1e,0x10092e24)]),
    (0x10092f0c,0x10092f11,0x10092f21,[(0x10092f1b,0x10092f21)])]

def flat_review(repo):
    root=repo/'runs/inspection/umbra'; b=(root/'image.bin').read_bytes(); check(sha(b)==UFLAT,'unknown Umbra flat')
    secs=table(root/'sections.tsv'); textsec=next(r for r in secs if r['section']=='.text'); check(int(textsec['rva'],0)==0x1000,'flat convention')
    text=memoryview(b)[:int(textsec['virtual_size'],0)]; imports=table(root/'imports.tsv'); slots={int(r['iat_rva'],0)-0x1000:r['symbol'] for r in imports}; by_pc={}; refs=[]
    loaders={'LoadLibraryA','GetModuleHandleA','GetProcAddress','FreeLibrary'}
    for off,sym in slots.items():
        if sym not in loaders: continue
        matched=[]
        for m in re.finditer(re.escape(off.to_bytes(4,'big')),text):
            p=m.start()-2; prefix=b[p:p+2].hex(); pc=BASE+p
            matched.append(dict(va=hex(pc), preceding_two_bytes=prefix)); by_pc[pc]=(sym,prefix)
        le=(BASE+off).to_bytes(4,'little')
        refs.append(dict(symbol=sym, iat_va=hex(BASE+off), flat_offset=hex(off), slot_bytes=b[off:off+4].hex(), le_preferred_va_matches=len(list(re.finditer(re.escape(le),text))), be_offset_matches=matched))
    def literal(pc):
        o=pc-BASE; pref=next(p for p in (b'\x68',b'\xc7\x04\x24') if b.startswith(p,o)); off=int.from_bytes(b[o+len(pref):o+len(pref)+4],'big'); return dict(name=zstr(b,off), string_va=hex(BASE+off), argument_va=hex(pc))
    groups=[]
    for mp,handle,resolver,pairs in GROUPS:
        mod=literal(mp); sym,prefix=by_pc[handle]; check(prefix=='ff15' and sym in ('GetModuleHandleA','LoadLibraryA'),'handle instruction')
        res,form=by_pc[resolver]; check(res=='GetProcAddress','resolver slot')
        calls=[]
        for arg,call in pairs:
            if form=='ff15': check(call==resolver,'resolver call')
            else: check(b[call-BASE:call-BASE+2].hex()=={'8b1d':'ffd3','8b35':'ffd6'}[form],'register call')
            calls.append(dict(**literal(arg), resolver_call_va=hex(call)))
        groups.append(dict(module=mod, handle_api=sym, handle_call_va=hex(handle), resolver_access_va=hex(resolver), lookups=calls))
    return dict(flat_sha256=UFLAT, base=hex(BASE), sections=secs, import_module_names=sorted({r['module'] for r in imports}), import_slots=len(imports), slots=refs, lookup_groups=groups, unnamed_handle_calls=[{'va':'0x1008157a','argument':'0 (EBX); process image handle, .mixcrt section probe, not a module load'}])

def main():
    ap=argparse.ArgumentParser(description=__doc__); ap.add_argument('repo',type=Path); ap.add_argument('output_json',type=Path); a=ap.parse_args(); repo=a.repo
    files=sorted((p for p in (repo/'Storm Hawks Sky Race').rglob('*') if p.suffix.lower() in {'.dll','.exe'} and p.is_file()),key=lambda p:p.as_posix().lower())
    matrix=[]; edges={}; umbra=None; client=None
    for path in files:
        rel=path.relative_to(repo).as_posix(); image=PE(path.read_bytes()); desc=image.descriptors(); delay=image.descriptors(True); name=path.name.lower(); digest=sha(image.b)
        row=dict(path=rel, sha256=digest, descriptors=desc, delay_descriptors=delay)
        if path.parent==repo/GAME: edges[name]=[d['dll'].lower() for d in desc+delay]
        if path==repo/GAME/'umbra.dll':
            check(digest==UPACK,'unknown packed Umbra'); umbra=dict(sections=[s[0].rstrip(b'\0').decode() for s in image.sections], entry_preferred_va=hex(image.base+image.u32(image.o+16)), packed_imports=[dict(dll=d['dll'],iat_va=hex(i),symbol=s) for d in desc for i,s in image.imports(d)], exports=image.exports()); row['literal_scope']='self excluded'
        else:
            row['umbra_substring_hits']=literal_hits(image.b,image.va)
        if path==repo/GAME/'sho.exe':
            check(digest==SHO,'unknown sho'); text=next(s for s in image.sections if s[0].rstrip(b'\0')==b'.text'); _,vs,rva,_,ro=text; token=b'PenumbraSize\0'; toff=image.b.index(token); tva=image.va(toff); refs=[]
            for m in re.finditer(re.escape(b'\x68'+struct.pack('<I',tva)),memoryview(image.b)[ro:ro+vs]): refs.append(hex(image.base+rva+m.start()))
            imported={i:(d['dll'],s) for d in desc for i,s in image.imports(d)}; off=image.off(0x5b5b93-image.base); check(image.b[off:off+2]==b'\xff\x15','client anchor'); client=dict(token=token[:-1].decode(),file_offset=hex(toff),preferred_va=hex(tva),push_sites=refs,next_import_call_va='0x5b5b93',next_import=imported[image.u32(off+2)])
        matrix.append(row)
    check(umbra and client,'missing runtime image')
    froot=repo/'runs/inspection/fmodex'; fm=(froot/'image.bin').read_bytes(); fimports=table(froot/'imports.tsv'); fmods=sorted({r['module'] for r in fimports})
    cached=dict(path='runs/inspection/fmodex/image.bin',sha256=sha(fm),umbra_substring_hits=literal_hits(fm,lambda n:BASE+n),flat_import_modules=fmods)
    umbra.update(flat_review(repo)); edges['fmodex.dll'].extend(s.lower() for s in fmods); edges['umbra.dll'].extend(s.lower() for s in umbra['import_module_names']); local={name:sorted(set(ds)&edges.keys()) for name,ds in edges.items()}; reach=set(); todo=['sho.exe']
    while todo:
        n=todo.pop(); reach.add(n); todo.extend(set(local[n])-reach)
    result=dict(revision=REV, packaged_images=matrix, cached_fmod=cached, runtime_local_edges=local, runtime_static_closure=sorted(reach), client_token=client, umbra=umbra)
    a.output_json.write_text(json.dumps(result,indent=2,sort_keys=True)+'\n',encoding='utf-8')

if __name__=='__main__': main()
