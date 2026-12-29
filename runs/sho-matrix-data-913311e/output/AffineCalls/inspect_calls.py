"""Read inert PE, named imports, owned W22 typed graphs and W30 stop rows only."""
from pathlib import Path
from struct import unpack_from
from bisect import bisect_right
from hashlib import sha256
import csv, gzip, json, sys

ROOT = Path('C:/Users/z/fun/Storm-Hawks-Skyrace')
EXPORT = ROOT / 'runs/sho-script-owners-913311e/export'
BASE = 0x400000
PROVIDERS = {0x696cfa: (0x8a49c0, 'D3DXMatrixTranslation'), 0x696d18: (0x8a49ac, 'D3DXMatrixScaling'), 0x696d0c: (0x8a49b4, 'D3DXMatrixTranspose')}

def digest(data): return sha256(data).hexdigest()

def table(file):
    with file.open(encoding='ascii', newline='') as s: return list(csv.DictReader(s, delimiter='\t'))

class Data:
    def __init__(self, root=ROOT, baseline=None):
        export=root/'runs/sho-script-owners-913311e/export'
        baseline=baseline or root/'runs/sho-aligned-storage-913311e/generated'
        self.export=export
        self.image = im = (root / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
        assert digest(im) == '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
        pe, = unpack_from('<I', im, 60); assert im[pe:pe+4] == b'PE\0\0'
        h = pe+24; assert unpack_from('<H', im, h)[0] == 0x10b and unpack_from('<I', im,h+28)[0] == BASE
        sections = []; sh = h+unpack_from('<H', im, pe+20)[0]
        for i in range(unpack_from('<H', im, pe+6)[0]):
            p=sh+i*40; va, size, ptr = unpack_from('<III', im,p+12)
            sections.append((im[p:p+8].rstrip(b'\0'), va, va+size, ptr));
        def off(rva): return next(p + rva-lo for _,lo,hi,p in sections if lo<=rva<hi)
        def name(rva):
            o=off(rva); return im[o:im.index(0,o)].decode('ascii')
        pos=off(unpack_from('<I', im,h+104)[0]); imports={}; self.import_evidence={}
        while any(im[pos:pos+20]):
            ilt,_,_,mod,iat=unpack_from('<IIIII', im,pos); pos+=20; mod=name(mod)
            i=0
            while (n:=unpack_from('<I',im,off((ilt or iat)+4*i))[0]):
                cell=BASE+iat+4*i
                imports[cell]=mod+'!'+('#'+str(n&65535) if n>>31 else name(n+2))
                if cell in {slot for slot,_ in PROVIDERS.values()}:
                    assert ilt and unpack_from('<I',im,off(iat+4*i))[0]==n and not n>>31
                    self.import_evidence[cell]=dict(descriptor=hex(BASE+pos-20),lookup_cell=hex(BASE+ilt+4*i),hint_name=hex(BASE+n),hint=unpack_from('<H',im,off(n))[0],name=imports[cell])
                i+=1
        self.imports=imports
        for target,(slot,symbol) in PROVIDERS.items():
            assert imports[slot]=='d3dx9_36.dll!'+symbol and list(imports.values()).count(imports[slot])==1
            assert im[off(target-BASE):off(target-BASE)+6]==b'\xff\x25'+slot.to_bytes(4,'little')
        self.owners={}; spans=[]
        for row in table(export/'functions.tsv'):
            own=int(row['entry_va'],16); self.owners[own]=row
            for item in row['inclusive_ranges'].split(';'):
                a,b=map(lambda x:int(x,16),item.split('-')); spans.append((a,b,own))
        self.spans=sorted(spans);self.starts=[lo for lo,_,_ in self.spans]
        _,vlo,vhi,raw=next(s for s in sections if s[0]==b'.text'); assert vlo==raw
        self.calls={}; found=im.find(b'\xe8',raw,raw+vhi-vlo)
        while found>=0:
            pc=BASE+found; t=pc+5+unpack_from('<i',im,found+1)[0]
            if t in PROVIDERS: self.calls[pc]=t
            found=im.find(b'\xe8',found+1,raw+vhi-vlo)
        f=export/'indexed/sho.text.jsonl.gz'; self.rows={}; self.lines={}; self.width={};self.bandsha={}
        bands={v&~65535 for v in (*self.calls,*PROVIDERS)}
        for lo,hi,own in self.spans:
            if own in self.requested_owners:bands.update(range(lo&~65535,(hi&~65535)+65536,65536))
        self.bandmaps={}
        with f.open('rb') as source, f.with_suffix('.gz.widths').open('rb') as widths:
            for idx in table(f.with_suffix('.gz.tsv')):
                band=int(idx['band_va'],16)
                if band not in bands: continue
                source.seek(int(idx['file_offset'])); packed=source.read(int(idx['compressed_bytes'])); self.bandsha[band]=digest(packed)
                widths.seek(int(idx['widths_offset'])); bw=widths.read(int(idx['widths_bytes'])); j=0
                for line in gzip.decompress(packed).splitlines(keepends=True):
                    pc=int(line[1:line.index(b',')]); n=line.count(b'["space",'); wid=bw[j:j+n];j+=n
                    owner=self.owner(pc)
                    if owner is not None and owner in self.requested_owners or pc in PROVIDERS or pc in self.calls:
                        self.rows[pc]=json.loads(line);self.lines[pc]=line;self.width[pc]=wid;self.bandmaps.setdefault(owner,[]).append(pc)
                assert j==len(bw)
        for own in self.requested_owners-{None}:
            assert sum(self.rows[p][1] for p in self.bandmaps[own])==int(self.owners[own]['body_byte_count'])
        self.not_rows=tuple((hex(v),hex(t)) for v,t in self.calls.items() if v not in self.rows or self.rows[v][2]!='CALL')
        self.calls={v:t for v,t in self.calls.items() if v in self.rows and self.rows[v][2]=='CALL'}
        self.stops={}
        with (baseline/'sites.tsv').open() as s:
            for line in s:
                pc=line.partition('\t')[0]
                if pc.startswith('0x') and int(pc,16) in self.rows:
                    self.stops[int(pc,16)]=line.rstrip('\r\n').split('\t')
    @property
    def requested_owners(self):
        if not hasattr(self,'_own'): self._own={self.owner(v) for v in self.calls}
        return self._own
    def owner(self,v):
        lo,hi,own=self.spans[bisect_right(self.starts,v)-1];return own if lo<=v<=hi else None
    def bytes(self,pc,n): return self.image[pc-BASE:pc-BASE+n]
    def window(self,pc,before,after):
        rg=self.bandmaps[self.owner(pc)]; i=rg.index(pc);return rg[max(0,i-before):i+after+1]
    def display(self,pc,before,after):
        for v in self.window(pc,before,after):
            _,sz,form,ops=self.rows[v];print(f'{v:x} {self.bytes(v,sz).hex():<20}{form:<9} {self.stops.get(v,[None]*6)[5]}')

if __name__=='__main__':
    d=Data();print('raw E8s outside typed CALL listing:',d.not_rows);print('imports',[(hex(p),d.imports[s]) for p,(s,_) in PROVIDERS.items()]);print('thunks',[(d.owners[p],d.rows[p]) for p in PROVIDERS]);
    for pc,t in d.calls.items():
        if d.owner(pc) is None:
            print(f'{pc:x} UNOWNED -> {t:x}');continue
        print(f'{pc:x} owner={d.owner(pc):x} -> {t:x} |',d.stops[pc]);
        if len(sys.argv)>1 and (sys.argv[1]=='all' or int(sys.argv[1],16)==pc): d.display(pc,int(sys.argv[2]),int(sys.argv[3]))
