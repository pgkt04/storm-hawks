"""Pinned inert image and W22/W34 listing access. No generated or target code imports."""
from bisect import bisect_right
from collections import defaultdict
from functools import lru_cache
from hashlib import sha256
from pathlib import Path
from struct import unpack_from
import csv, gzip, json, re

HERE = Path(__file__).resolve().parent
ROOT = Path.cwd()
BASE = 0x400000
MAT, NORMAL = 0x696cac, 0x696cd6
TARGET = {MAT: (0x8a495c, 'D3DXMatrixMultiply', 'matrix_product'),
          NORMAL: (0x8a49d8, 'D3DXVec3TransformNormal', 'normal_product')}
HEADER = b'pc\towner\tresume\ttarget\tslot\tservice\tout_delta\tleft_delta\tright_delta\n'
PINS = {'functions.tsv':'42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
        'indexed/sho.text.jsonl.gz':'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
        'indexed/sho.text.jsonl.gz.tsv':'5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
        'indexed/sho.text.jsonl.gz.widths':'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'}
W34 = ('cbca3958a93c3f7e96fba2196b7460948bf6c2a884543ce404bb86ebc13538fc','0edcb231753d6911aa38c65f05d5da77ad9d7df4e95a661486d955f06ce4f190')
W32 = ('0ebbd74db5b9326d58977b69ea75f5b1e0f713a5b8e874b1f10477d54951fb9e','4043bf3f03948a8d96c15e45e658a9b506e950857ff73c87f7182c445ee25bf1')
SWITCH = 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'

def digest(b):return sha256(b).hexdigest()

def read_table(p):
    with p.open('r', encoding='ascii', newline='') as f:return list(csv.DictReader(f,delimiter='\t'))

def canonical(p, owner, t, delta):
    slot, _, service = TARGET[t]
    return ('\t'.join(hex(v) if isinstance(v,int) else v for v in (p, owner, p+5, t, slot, service,*delta))+'\n').encode('ascii')

class Data:
    def __init__(self,root=ROOT,base=None,pins=W34):
        assert __debug__ and pins in (W32,W34)
        self.root=root; self.base=base or root/'runs/sho-switch-data-913311e/generated'
        self.export=root/'runs/sho-script-owners-913311e/export'
        self.image=(root/'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
        assert digest(self.image)==IMAGE
        self.imports={};self.contacts={};self.raw={};self.inspect_pe()
        for name,pin in PINS.items():assert digest((self.export/name).read_bytes())==pin
        self.func={int(r['entry_va'],16):r for r in read_table(self.export/'functions.tsv')}
        self.ranges=sorted((*map(lambda v:int(v,16),pair.split('-')),o) for o,r in self.func.items() for pair in r['inclusive_ranges'].split(';'))
        self.starts=[x[0] for x in self.ranges]
        assert all(a[1]<b[0] for a,b in zip(self.ranges,self.ranges[1:]))
        self.gz=self.export/'indexed/sho.text.jsonl.gz'
        self.index={int(r['band_va'],16):{k:int(v) for k,v in r.items() if k!='band_va'} for r in read_table(self.gz.with_suffix('.gz.tsv'))}
        self.widths=self.gz.with_suffix('.gz.widths').read_bytes();self.bands={}
        self.ledger=(self.base/'sites.tsv').read_bytes();catalog=(self.base/'generated.json').read_bytes()
        assert (digest(self.ledger),digest(catalog))==pins
        self.sections={}; offset=0
        for b in self.index:
            x=self.ledger.find(f'\n{hex(b)[:4]}'.encode(),offset)
            assert x>=0;self.sections[b]=x+1;offset=x+1
        self.switch={}
        if pins==W34:
            f=self.base/'switches.tsv'; assert digest(f.read_bytes())==SWITCH
            self.switch={int(r['pc'],16):tuple(int(x,16) for x in r['targets'].split(',')) for r in read_table(f)}
        self.program=(self.base/'program.cpp').read_bytes()
        self.edges={};self.rev=defaultdict(list)
        for m in re.finditer(rb'^\{(0x\w+),(0x\w+),(0x\w+)(?:,FrameAction::[^}]*)?\},$',self.program,re.M):
            pc,t,r=(int(x,16) for x in m.groups());self.edges[pc]=(t,r);self.rev[t].append((pc,r))
        self.calls={p:t for p,t in self.raw.items() if self.site(p) and self.site(p)[4]=='CALL'}
    def inspect_pe(self):
        b=self.image
        def u(offset):return unpack_from('<I',b,offset)[0]
        nt=u(60);op=nt+24;assert b[nt:nt+4]==b'PE\0\0' and u(op+28)==BASE
        sec=op+unpack_from('<H',b,nt+20)[0]
        sections=[(b[s:s+8].rstrip(b'\0'),u(s+12),u(s+16),u(s+20)) for s in range(sec,sec+40*unpack_from('<H',b,nt+6)[0],40)]
        def off(rva):return next(raw+rva-start for _,start,n,raw in sections if start<=rva<start+n)
        def string(rva):
            a=off(rva);return b[a:b.index(0,a)].decode('ascii')
        desc=u(op+104)
        while u(off(desc)+12):
            pos=off(desc);ilt=u(pos);iat=u(pos+16);lib=string(u(pos+12));i=0
            while (v:=u(off((ilt or iat)+i))):
                slot=BASE+iat+i; name=lib+'!'+('#'+str(v&0xffff) if v>>31 else string(v+2));self.imports[slot]=name
                if slot in {x[0] for x in TARGET.values()}:
                    assert ilt and v==u(off(iat+i)) and not v>>31
                    self.contacts[hex(slot)]=[hex(BASE+desc),hex(BASE+ilt+i),hex(BASE+v),name]
                i+=4
            desc+=20
        for t,(s,n,_) in TARGET.items():
            assert self.imports[s]=='d3dx9_36.dll!'+n and list(self.imports.values()).count(self.imports[s])==1
            assert self.bytes(t,6)==b'\xff\x25'+s.to_bytes(4,'little')
        _,text,n,raw=next(x for x in sections if x[0]==b'.text');assert text==raw
        self.text=(BASE+text,BASE+text+n)
        for m in re.finditer(b'\xe8',memoryview(b)[raw:raw+n-4]):
            p=BASE+text+m.start();t=p+5+unpack_from('<i',b,p-BASE+1)[0]
            if t in TARGET:self.raw[p]=t
    def owner(self,p):
        a,b,o=self.ranges[bisect_right(self.starts,p)-1];return o if a<=p<=b else 0
    def bytes(self,p,n):return self.image[p-BASE:p-BASE+n]
    @lru_cache(maxsize=8)
    def band(self,b):
        r=self.index[b]
        with self.gz.open('rb') as s:s.seek(r['file_offset']);packed=s.read(r['compressed_bytes'])
        self.bands[b]=digest(packed)
        data=gzip.decompress(packed); lines={};w=r['widths_offset']
        for line in data.splitlines(keepends=True):
            p=int(line[1:line.index(b',')]);n=line.count(b'["space",');lines[p]=(line,self.widths[w:w+n]);w+=n
        assert w==r['widths_offset']+r['widths_bytes'] and len(lines)==r['instructions']
        return lines
    @lru_cache(maxsize=65536)
    def row(self,p):
        line,w=self.band(p&~65535)[p];v,n,form,ops=json.loads(line);assert v==p
        return n,form,ops,w
    @lru_cache(maxsize=65536)
    def site(self,p):
        b=p&~65535;lo=self.sections[b];hi=self.sections.get(b+65536,len(self.ledger))
        i=self.ledger.find(f'\n{p:#x}\t'.encode(),lo-1,hi)+1
        if not i:return None
        a,n,c,o,op,k,t,why=self.ledger[i:self.ledger.index(b'\n',i)].decode('ascii').split('\t')
        return int(a,16),int(n),int(c),int(o,16) if o else 0,op,k,int(t,16) if t else 0,why
    def around(self,p,before=8,after=8):
        b=p&~65535;start=self.sections[b];off=self.ledger.index(f'\n{p:#x}\t'.encode(),start-1)
        low=high=off
        for _ in range(before):low=self.ledger.rindex(b'\n',0,low)
        for _ in range(1+after):high=self.ledger.index(b'\n',high+1)
        return [int(l.partition(b'\t')[0],16) for l in self.ledger[low+1:high].splitlines()]
    def show(self,p,before,after,graph=False):
        for q in self.around(p,before,after):
            _,n,c,o,op,k,t,why=self.site(q)
            print(f'{q:x} {o:06x} {self.bytes(q,n).hex():20} {op:10} {k:10} {hex(t) if t else ""} {why}')
            if graph:print(self.row(q)[2:])

if __name__=='__main__':
    import sys
    d=Data();print(d.contacts,'raw',len(d.raw),'listed',len(d.calls),'other',[(hex(p),hex(t)) for p,t in d.raw.items() if p not in d.calls])
    if len(sys.argv)>1:
        for p in sys.argv[1].split(','):d.show(int(p,16),int(sys.argv[2]),int(sys.argv[3]),len(sys.argv)>4)
    else:
        for p,t in d.calls.items():
            if t!=MAT:continue
            print(f'{p:x} {d.owner(p):06x}', ' '.join(d.bytes(q,d.site(q)[1]).hex() if q!=p else '|' for q in d.around(p,7,4)))
