"""Read inert PE bytes and W22 static instruction/width records; no guest execution."""
from pathlib import Path
from hashlib import sha256, file_digest
from bisect import bisect_right
from struct import unpack_from
from functools import lru_cache
import csv,gzip,json,re

T=0x696cd6; SLOT=0x8a49d8; IMAGEBASE=0x400000
PINS={'pe':'9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd','functions.tsv':'42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226','indexed/sho.text.jsonl.gz':'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a','indexed/sho.text.jsonl.gz.widths':'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f','indexed/sho.text.jsonl.gz.tsv':'5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'}
W32=('0ebbd74db5b9326d58977b69ea75f5b1e0f713a5b8e874b1f10477d54951fb9e','4043bf3f03948a8d96c15e45e658a9b506e950857ff73c87f7182c445ee25bf1'); W34=('cbca3958a93c3f7e96fba2196b7460948bf6c2a884543ce404bb86ebc13538fc','0edcb231753d6911aa38c65f05d5da77ad9d7df4e95a661486d955f06ce4f190')
def digest(b):return sha256(b).hexdigest()
def hashfile(p):
    with p.open('rb') as f:return file_digest(f,'sha256').hexdigest()
def need(b,s):
    if not b:raise ValueError(s)
def table(p):
    with p.open(encoding='ascii',newline='') as f:return list(csv.DictReader(f,delimiter='\t'))
class Evidence:
    def __init__(self,root,base):
        self.root=root; self.base=base; exp=root/'runs/sho-script-owners-913311e/export';self.exp=exp
        self.img=b=(root/'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes();need(digest(b)==PINS['pe'],'PE identity')
        need(all(hashfile(exp/p)==v for p,v in PINS.items() if p!='pe'),'W22 evidence identity')
        pe=unpack_from('<I',b,60)[0];h=pe+24;sh=h+unpack_from('<H',b,pe+20)[0];need(b[pe:pe+4]==b'PE\0\0' and unpack_from('<H',b,h)[0]==267 and unpack_from('<I',b,h+28)[0]==IMAGEBASE,'PE32')
        sections={}
        for i in range(unpack_from('<H',b,pe+6)[0]):
            at=sh+i*40; va,n,o=unpack_from('<III',b,at+12);sections[b[at:at+8].rstrip(b'\0')]=(va,n,o)
        def raw(v):return next(o+v-va for va,n,o in sections.values() if va<=v<va+n)
        def z(v):at=raw(v);return b[at:b.index(0,at)].decode('ascii')
        va,n,o=sections[b'.text'];need(va==o,'text mapping');self.code=(o,o+n);self.calls=[]
        for m in re.finditer(b'\xe8',b[o:o+n-4]):
            src=o+m.start();pc=src+IMAGEBASE
            if pc+5+unpack_from('<i',b,src+1)[0]==T:self.calls.append(pc)
        d=raw(unpack_from('<I',b,h+104)[0]);cells=[]
        while any(b[d:d+20]):
            oft,_,_,mod,ft=unpack_from('<IIIII',b,d);dll=z(mod);j=0
            while (q:=unpack_from('<I',b,raw((oft or ft)+j))[0]):
                if dll=='d3dx9_36.dll' and not (q>>31) and z(q+2)=='D3DXVec3TransformNormal':
                    cells.append((ft+j+IMAGEBASE,d,oft+j+IMAGEBASE,q+IMAGEBASE));need(oft and unpack_from('<I',b,raw(ft+j))[0]==q,'IAT/INT')
                j+=4
            d+=20
        need(len(cells)==1 and cells[0][0]==SLOT,'named D3DX import');self.imports=cells[0]
        self.functions={int(r['entry_va'],16):r for r in table(exp/'functions.tsv')};self.ranges=sorted((int(a,16),int(b,16),v) for v,row in self.functions.items() for span in row['inclusive_ranges'].split(';') for a,b in [span.split('-')]);self.starts=[a for a,_,_ in self.ranges]
        f=exp/'indexed/sho.text.jsonl.gz';self.f=f;self.idx={int(r['band_va'],16):r for r in table(f.with_suffix('.gz.tsv'))};self.loaded={};self.bandsha={}
        wanted={self.owner(p) for p in self.calls}|{T};self.nearby={};self.byown={};self.width={};self.typed={};self.lines={}
        bands={band for lo,hi,own in self.ranges if own in wanted for band in range(lo&~65535,(hi&~65535)+65536,65536)}
        for band in bands:
            data,bw=self.band_data(band);j=0
            for line in data.splitlines(keepends=True):
                v=int(line[1:line.index(b',')]);c=line.count(b'["space",');w=bw[j:j+c];j+=c
                own=self.owner(v)
                if own in wanted or v in self.calls:
                    self.byown.setdefault(own,[]).append(v);self.typed[v]=json.loads(line);self.lines[v]=line;self.width[v]=w
            need(j==len(bw),'selector count')
        for seq in self.byown.values():seq.sort()
        self.unlisted=[p for p in self.calls if p not in self.typed or self.typed[p][2]!='CALL'];self.calls=sorted(set(self.calls)-set(self.unlisted));need(len(self.calls)==83,'CALL inventory')
        self.sites=(base/'sites.tsv').read_bytes();target={v for v in self.typed};self.label={}
        for line in self.sites.splitlines()[1:]:
            a,rest=line.split(b'\t',1);v=int(a,16)
            if v in target:self.label[v]=line.decode().split('\t')
        self.cat=json.loads((base/'generated.json').read_bytes())
    def owner(self,v):
        a,b,o=self.ranges[bisect_right(self.starts,v)-1];return o if a<=v<=b else None
    def bytes(self,v,n=None):return self.img[v-IMAGEBASE:v-IMAGEBASE+(self.typed[v][1] if n is None else n)]
    def band_data(self,band):
        r=self.idx[band];
        with self.f.open('rb') as f:f.seek(int(r['file_offset']));z=f.read(int(r['compressed_bytes']));self.bandsha[band]=digest(z)
        with self.f.with_suffix('.gz.widths').open('rb') as f:f.seek(int(r['widths_offset']));bw=f.read(int(r['widths_bytes']))
        return gzip.decompress(z),bw
    def window(self,pc,before=12,after=1):
        seq=self.byown[self.owner(pc)];i=seq.index(pc);return seq[max(0,i-before):i+after+1]
    @lru_cache(maxsize=5)
    def other_band(self,band):return self.band_data(band)[0]
    @lru_cache(maxsize=4)
    def side_band(self,band):
        data,w=self.band_data(band);j=0;result={}
        for line in data.splitlines():
            p=int(line[1:line.index(b',')]);n=line.count(b'["space",');result[p]=w[j:j+n];j+=n
        need(j==len(w),'external sidecar consumption');return result
    def selectors(self,p):return self.width[p] if p in self.width else self.side_band(p&~65535)[p]
    @lru_cache(maxsize=32768)
    def row(self,pc):
        if pc in self.typed:return self.typed[pc]
        b=self.other_band(pc&~65535);s=f'[{pc},'.encode();a=0 if b.startswith(s) else b.index(b'\n'+s)+1;return json.loads(b[a:b.index(b'\n',a)])
if __name__=='__main__':
    import sys,argparse
    p=argparse.ArgumentParser();p.add_argument('--root',type=Path,required=True);p.add_argument('--baseline',type=Path,required=True);p.add_argument('--pcs',nargs='*',type=lambda s:int(s,16));p.add_argument('--before',type=int,default=10);p.add_argument('--after',type=int,default=1);p.add_argument('--typed',action='store_true');args=p.parse_args();e=Evidence(args.root,args.baseline)
    print('unlisted',e.unlisted,'import',e.imports)
    for pc in args.pcs or e.calls:
        seq=e.window(pc,args.before,args.after)
        print(hex(pc),hex(e.owner(pc)), ' '.join(f'{v:x}:{e.bytes(v).hex()}' for v in seq))
        if args.typed:
            for v in seq:print(e.typed[v], e.width[v].hex())
