"""Pinned inert W42 inputs; never imports any code from the audited package."""
import argparse
import csv
import hashlib
import io
import json
import struct
from pathlib import Path

BASE = 0x400000
S = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
C = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
I = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
F = 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
FS = '8210bfd6149b25a54ee90cf6f958171418200c0b07d9ee45e8ebecf69d55ba10'
HEADER = b'pc\towner\tindex\tslot\tvector_reg\tindex_reg\tblock_reg\n'
GPR = ('EAX','ECX','EDX','EBX','ESP','EBP','ESI','EDI')

def need(ok, label):
    if not ok: raise ValueError(label)

def sha(raw): return hashlib.sha256(raw).hexdigest()

def pin(path, digest):
    raw=path.read_bytes(); need(sha(raw)==digest,'seal: '+str(path)); return raw

def table(raw): return csv.DictReader(io.StringIO(raw.decode('utf8')),delimiter='\t')

def hx(values): return [hex(x) for x in sorted(values)]

def vec(values): return ','.join(hx(values)) or '-'

def word(raw, va): return struct.unpack_from('<I',raw,va-BASE)[0]

class NoOutput:
    def __truediv__(self,name):return None

def jsonout(path,x):
    if path is not None:path.write_bytes((json.dumps(x,indent=2,sort_keys=True)+'\n').encode())

def tsv(path, head, rows):
    if path is None:return
    with path.open('w',newline='',encoding='utf8') as f:
        w=csv.writer(f,delimiter='\t',lineterminator='\n');w.writerow(head.split());w.writerows(rows)

def arguments():
    p=argparse.ArgumentParser(); p.add_argument('--root',type=Path,required=True); p.add_argument('--baseline',type=Path,required=True)
    for k in ('--baseline-sha','--baseline-catalog-sha','--baseline-index-sha','--approved-sha'):p.add_argument(k,required=True)
    p.add_argument('--approved',type=Path,required=True);p.add_argument('--out',type=Path);p.add_argument('--post',type=Path)
    p.add_argument('--inspection',action='store_true',help='diagnostic stress only; permit adverse contacts, never post')
    return p.parse_args()

class Evidence:
    def __init__(self,a):
        root=self.root=a.root.resolve(); base=self.base=a.baseline.resolve(); self.out=a.out.resolve() if a.out else NoOutput()
        if a.out:self.out.mkdir(parents=True,exist_ok=True)
        need((a.baseline_sha,a.baseline_catalog_sha,a.baseline_index_sha)==(S,C,I),'unknown W42 baseline')
        self.idx=json.loads(pin(base.parent/'INDEX.json',I)); self.cat=json.loads(pin(base/'generated.json',C)); self.pins=self.cat['files']; self.comp=self.cat['inputs']['compiler']
        need(self.idx['integrity']['generated/generated.json']==C and self.cat['inputs']['functions']==F and self.pins['sites.tsv']==S and self.cat['inputs']['client']==IMAGE and not self.idx['live_clearance'] and not self.idx['observed_gameplay'],'authority chain')
        self.image=pin(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE);self.functions=list(table(pin(base.parent/'export/functions.tsv',F)))
        self.historical=list(table(pin(base.parent/'output/TlsShape/operands.tsv',FS)))
        self.wire=pin(a.approved,a.approved_sha);lines=self.wire.splitlines(keepends=True);need(lines[:1]==[HEADER], 'approval header');self.rows={}
        for line in lines[1:]:
            nums=tuple(int(s,16) for s in line.split());need(len(nums)==7 and '\t'.join(map(hex,nums)).encode()+b'\n'==line and nums[0]>max(self.rows,default=0),'approval canonical sorted rows');self.rows[nums[0]]=nums
        self.sites=pin(base/'sites.tsv',S);self.program=pin(base/'program.cpp',self.pins['program.cpp']);self.switches=list(table(pin(base/'switches.tsv',self.pins['switches.tsv'])))
    def checked(self,key):
        name='checks/'+key+'.json'; return json.loads(pin(self.base.parent/name,self.idx['integrity'][name]))
    def compiled(self,p):return pin(self.root/p,self.comp[p])
    def frozen(self,name): return pin(self.base.parent/'source'/name,self.idx['source_snapshot'][name])
