"""Static W50 operand and table receipt verifier. No game or project code imported."""
import argparse
import collections
import csv
import gzip
import hashlib
import io
import json
import struct
from pathlib import Path

H49='8ecde7830d5c7b319ad4a191b42809d14646f779f936ea81207f24bc3b601da2'
I45='219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
IMAGE='9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
LIST='fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
REG='f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489'
HEADER='pc owner cmp ja default load source_reg index_reg limit table remap targets selectors roots'.split()


def need(ok, why):
    if not ok:
        raise ValueError(why)


def digest(b):
    return hashlib.sha256(b).hexdigest()


def signed(path, h):
    b=path.read_bytes()
    need(digest(b)==h, str(path)+' digest')
    return b


def tab(b):
    return csv.DictReader(io.StringIO(b.decode('ascii')),delimiter='\t')


class Text:
    def __init__(self,b):
        self.image=b
        self.sections=[]
        u16=lambda p: struct.unpack_from('<H',b,p)[0]
        u32=lambda p: struct.unpack_from('<I',b,p)[0]
        pe=u32(60); opt=pe+24; sh=opt+u16(pe+20)
        need(b[:2]==b'MZ' and b[pe:pe+4]==b'PE\0\0' and u16(pe+4)==0x14c and u16(opt)==0x10b,'PE32 i386')
        for i in range(u16(pe+6)):
            p=sh+40*i
            vs,rva,rs,raw=struct.unpack_from('<IIII',b,p+8)
            self.sections.append((b[p:p+8].rstrip(b'\0'),u32(opt+28)+rva,min(vs,rs),raw))

    def offset(self,va,n):
        overlaps=[s for s in self.sections if max(s[1],va)<min(s[1]+s[2],va+n)]
        need(n>0 and len(overlaps)==1,'unique section span')
        name,start,size,raw=overlaps[0]
        need(name==b'.text' and start<=va and va+n<=start+size,'file-backed .text span')
        p=raw+va-start; need(p+n<=len(self.image),'short raw section'); return p

    def get(self,va,n):
        p=self.offset(va,n); return self.image[p:p+n]


def literal(rows,text,aliases):
    cmp,ja,load,jmp=rows
    need(all(x[0]+x[1]==y[0] for x,y in zip(rows,rows[1:])), 'noncontiguous suffix')
    a,b,c,d=[text.get(x[0],x[1]) for x in rows]
    if len(a)==3 and a[0]==0x83 and a[1]&0xf8==0xf8:
        src=4*(a[1]&7); limit=int.from_bytes(a[2:],'little',signed=True); copied=True
    else:
        need(len(a)==5 and a[0]==0x3d,'CMP form'); src=0; limit=int.from_bytes(a[1:],'little',signed=True); copied=False
    need(limit>0,'positive limit')
    need((len(b)==2 and b[0]==0x77) or (len(b)==6 and b[:2]==b'\x0f\x87'),'JA form')
    need(len(c)==7 and c[:2]==b'\x0f\xb6' and c[2]&0xc0==0x80 and (c[2]&7)!=4 and (c[2]&7)*4==src,'MOVZX base')
    idx=((c[2]>>3)&7)*4; remap=int.from_bytes(c[3:],'little'); table=int.from_bytes(d[3:],'little')
    need(len(d)==7 and d[:2]==b'\xff\x24' and d[2]&0xc7==0x85 and idx!=16 and ((d[2]>>3)&7)*4==idx,'JMP SIB')
    names='EAX ECX EDX EBX ESP EBP ESI EDI'.split()
    need(all(aliases[off,4]==names[off//4] for off in (src,idx)), 'register aliases')
    R=lambda n,w=4:['register',n,w]
    U=lambda n,w=4:['unique',n,w]
    K=lambda n,w=4:['const',n,w]
    O=lambda name,out,*inputs:[name,out,list(inputs)]
    mem=['space','ram',0]; x=U(400128) if copied else R(src); diff=U(400640 if copied else 396800)
    expected=([O('COPY',x,R(src))] if copied else [])+[
        O('INT_LESS',R(512,1),x,K(limit)), O('INT_SBORROW',R(523,1),x,K(limit)),O('INT_SUB',diff,x,K(limit)),
        O('INT_SLESS',R(519,1),diff,K(0)),O('INT_EQUAL',R(518,1),diff,K(0)),O('INT_AND',U(301056),diff,K(255)),
        O('POPCOUNT',U(301312,1),U(301056)),O('INT_AND',U(301568,1),U(301312,1),K(1,1)),O('INT_EQUAL',R(514,1),U(301568,1),K(0,1))]
    need(cmp[3]==expected,'CMP operand sequence')
    default=ja[3][-1][2][0][1]
    need(ja[3]==[O('BOOL_OR',U(98048,1),R(512,1),R(518,1)),O('BOOL_NEGATE',U(98560,1),U(98048,1)),O('CBRANCH',None,['ram',default,4],U(98560,1))], 'JA operand sequence')
    need(int.from_bytes(b[1 if len(b)==2 else 2:],'little',signed=True)==default-load[0],'JA relocation field')
    need(load[3]==[O('INT_ADD',U(26624),R(src),K(remap)),O('LOAD',U(94208,1),mem,U(26624)),O('INT_ZEXT',R(idx),U(94208,1))],'MOVZX operand sequence')
    need(jmp[3]==[O('INT_MULT',U(27904),R(idx),K(4)),O('INT_ADD',U(28416),K(table),U(27904)),O('LOAD',U(94720),mem,U(28416)),O('BRANCHIND',None,U(94720))],'JMP operand sequence')
    return default,src,idx,limit,table,remap


def tiles(text,gaps,table,remap,limit):
    need(0<remap-table and (remap-table)%4==0,'address-word interval')
    end=remap+limit+1
    cover=[(a,b,h) for a,b,h in gaps if a<=table and end<=b]
    need(len(cover)==1,'unique unlisted witness')
    a,b,h=cover[0]; need(digest(text.get(a,b-a))==h,'whole gap literal digest')
    words=','.join(hex(v[0]) for v in struct.iter_unpack('<I',text.get(table,remap-table)))
    return words,text.get(remap,limit+1).hex()


def derive(root,base,cat,snap):
    j=json.loads(signed(snap/'INDEX.json',I45)); src=root/j['export']/'indexed'
    text=Text(signed(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE))
    catalog=json.loads(cat); need(catalog['linked_index']==I45 and j['input_sha256']==IMAGE,'snapshot identity')
    get=lambda name:signed(base/'review'/name,catalog['files'][name])
    gaps=[(int(r['start'],16),int(r['end_exclusive'],16),r['sha256']) for r in tab(get('gaps.tsv'))]
    front=json.loads(get('frontiers.json')); need(front['linked_index']==I45,'frontier identity')
    paths=collections.defaultdict(list); total=0
    for root_va,detail in front['roots'].items():
        for s in detail['first_stops']:
            total+=1
            tail=tuple(int(v,16) for v in s['path'][-4:]); need(tail[-1]==int(s['va'],16),'terminal address')
            if len(tail)==4: paths[tail].append((int(root_va,16),s))
    keys={v for p in paths for v in p}; rows={}; listing=src/'sho.text.jsonl.gz'
    index=json.loads(signed(src/'index.json','f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db'))
    need(index['ram_id']==417 and index['language']=='x86:LE:32:default','indexed space identity')
    widths=signed(src/'sho.text.jsonl.gz.widths',index['artifacts']['sho.text.jsonl.gz.widths']); cursor=0; width_fields={}
    with listing.open('rb') as f:
        need(hashlib.file_digest(f,'sha256').hexdigest()==LIST,'listing digest'); f.seek(0)
        with gzip.GzipFile(fileobj=f) as z:
            for line in z:
                v=int(line[1:line.index(b',')]); n=line.count(b'["space",')
                if v in keys:
                    need(v not in rows,'duplicate instruction'); rows[v]=json.loads(line)
                    width_fields[v]=(cursor,widths[cursor:cursor+n])
                cursor+=n
    need(cursor==len(widths),'raw width sidecar alignment')
    aliases={(int(r['offset'],16),int(r['bytes'])):r['name'] for r in tab(signed(src/'sho.text.jsonl.gz.registers.tsv',REG))}
    output=[]; counts=[]
    for p,refs in sorted(paths.items(),key=lambda item:item[0][-1]):
        records=[rows[v] for v in p]
        if [r[2] for r in records]!=['CMP','JA','MOVZX','JMP']: continue
        owners={int(s['owner'],16) for _,s in refs}; roots=sorted({r for r,_ in refs})
        need(len(owners)==1 and len(roots)==len(refs) and all(s['mnemonic']=='JMP' and s['kind']=='stop' and s['reason']=='indirect-or-local-branch' and s['cause']=='emitted-stop' for _,s in refs),'explicit cut')
        need([width_fields[v][1] for v in p]==[b'',b'',b'\x04',b'\x04'],'literal RAM selector widths')
        need(all(aliases[off,1]==name for off,name in [(512,'CF'),(514,'PF'),(518,'ZF'),(519,'SF'),(523,'OF')]),'flag alias widths')
        default,src_reg,idx,limit,table,remap=literal(records,text,aliases); targets,selectors=tiles(text,gaps,table,remap,limit)
        fields=[p[-1],owners.pop(),p[0],p[1],default,p[2],src_reg,idx,limit,table,remap]
        output.append('\t'.join([*map(hex,fields),targets,selectors,','.join(map(hex,roots))])); counts.append(len(refs))
        print(f'{p[-1]:#x}: refs={len(refs)} roots={len(roots)} cmp/ja/load/jmp bytes='+','.join(text.get(v,n).hex() for v,n,*_ in records)+f' raw table/remap={text.offset(table,4):#x}/{text.offset(remap,limit+1):#x}')
    need(total==7357 and counts==[84,4,317,1],'named receipt census')
    return ('\t'.join(HEADER)+'\n'+'\n'.join(output)+'\n').encode('ascii')


def postcheck(basecat,post,post_sha,expected):
    cat=json.loads(signed(post/'review/catalog.json',post_sha)); old=json.loads(basecat)
    changed={k for k in old['files'] if cat['files'].get(k)!=old['files'][k]}
    need(set(cat['files'])==set(old['files'])|{'remaps.tsv'} and changed=={'query.py'},'review delta')
    need({k:v for k,v in cat.items() if k!='files'}=={k:v for k,v in old.items() if k!='files'},'review metadata')
    for name in ('frontiers.json','gaps.tsv','query.py'):
        signed(post/'review'/name,cat['files'][name])
    need(signed(post/'review/remaps.tsv',cat['files']['remaps.tsv'])==expected,'exact remaps.tsv bytes')


def main():
    p=argparse.ArgumentParser(); p.add_argument('--root',type=Path,required=True); p.add_argument('--baseline',type=Path,required=True); p.add_argument('--baseline-sha',required=True); p.add_argument('--snapshot',type=Path,required=True); p.add_argument('--snapshot-sha',required=True); p.add_argument('--post',type=Path); p.add_argument('--post-sha'); p.add_argument('--emit',type=Path); a=p.parse_args()
    need(a.baseline_sha==H49 and a.snapshot_sha==I45 and bool(a.post)==bool(a.post_sha),'anchor arguments'); base=a.root/a.baseline
    cat=signed(base/'review/catalog.json',H49); expected=derive(a.root,base,cat,a.root/a.snapshot)
    if a.post: postcheck(cat,a.root/a.post,a.post_sha,expected)
    if a.emit: a.emit.write_bytes(expected)
    print('OK',digest(expected))

if __name__=='__main__': main()
