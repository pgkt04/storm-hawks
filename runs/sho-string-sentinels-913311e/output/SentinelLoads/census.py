"""Read-only W38 evidence. No disassembly or execution. Run from the repository root."""
from pathlib import Path
from collections import Counter, defaultdict
import csv
import gzip
import hashlib
import json
import struct
import sys

OUT = Path(__file__).resolve().parent
ROOT = Path.cwd()
E = ROOT / 'runs/sho-script-owners-913311e/export'
I = E / 'indexed'
B = ROOT / 'runs/sho-sync-roots-913311e/generated/sites.tsv'
EXE = ROOT / 'Storm Hawks Sky Race/dev/game/sho.exe'
F = E / 'functions.tsv'
G = I / 'sho.text.jsonl.gz'
IX = I / 'sho.text.jsonl.gz.tsv'
W = I / 'sho.text.jsonl.gz.widths'
REG = I / 'sho.text.jsonl.gz.registers.tsv'
PINS = {EXE:'9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd', F:'42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',B:'b938f55a8e543c2971b1b073c5537a696abc7610b454974d62eb0742d5becdca', G:'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',IX:'5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',W:'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',REG:'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489'}

def need(test, msg):
    if not test:
        raise ValueError(msg)

def sha(blob):return hashlib.sha256(blob).hexdigest()
def packed(x): return json.dumps(x, separators=(',',':'))
def tsv(path, columns, rows):
    with (OUT/path).open('w',encoding='ascii',newline='') as f:
        c=csv.writer(f,delimiter='\t',lineterminator='\n'); c.writerow(columns);c.writerows(rows)

def run():
    for p,h in PINS.items():
        with p.open('rb') as f: need(hashlib.file_digest(f,'sha256').hexdigest()==h, f'bad pin: {p.name}')
    d=EXE.read_bytes()
    H=lambda p:struct.unpack_from('<H',d,p)[0]
    U=lambda p:struct.unpack_from('<I',d,p)[0]
    pe=U(60); opt=pe+24; sect=opt+H(pe+20)
    need(d[:2]==b'MZ' and d[pe:pe+4]==b'PE\0\0' and H(pe+4)==0x14c and H(opt)==0x10b,'not PE32 i386')
    base=U(opt+28); sec=[]
    for i in range(H(pe+6)):
        h=sect+i*40; name=d[h:h+8].split(b'\0')[0].decode('ascii');sec.append((name,U(h+12),U(h+20),U(h+16),U(h+8),U(h+36)))
    def interval(r,n):
        hits=[(s,off+(r-lo)) for s,lo,off,raw,virt,flag in sec if lo<=r and r+n<=lo+min(virt,raw)]
        need(len(hits)==1,'nonunique/unbacked range');return hits[0]
    def off(r,n=1): return interval(r,n)[1]
    def cstr(r):
        f=off(r); end=d.index(0,f,f+512);off(r,end-f+1);return d[f:end].decode('ascii')
    slot_names={0x8a434c:'?npos@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@2IB',0x8a4258:'?npos@?$basic_string@_WU?$char_traits@_W@std@@V?$allocator@_W@2@@std@@2IB'}
    find_last='?find_last_of@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEIPBDI@Z'
    ctor='??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z'
    names={**slot_names,0x8a4348:find_last,0x8a4334:ctor}; matched={};imports=[];slots=[]
    imp,isz=struct.unpack_from('<II',d,opt+104);iaddr,ilen=struct.unpack_from('<II',d,opt+96+12*8);need(iaddr and ilen,'missing IAT directory')
    for delta in range(0,isz,20):
        desc=struct.unpack_from('<5I',d,off(imp+delta,20)); ilt,stamp,chain,provider,iat=desc
        if desc==(0,)*5: break
        library=cstr(provider)
        need(iat,'missing first thunk');n=0
        while True:
            item=U(off((ilt or iat)+4*n,4)); fi=U(off(iat+4*n,4)); va=base+iat+4*n
            if not item:
                need(fi==0,'unterminated normal IAT');break
            if not item & 0x80000000:
                name=cstr(item+2)
                if va in names or name in names.values():
                    need(va not in matched and library=='MSVCP80.dll' and names.get(va)==name and ilt and fi==item and iaddr<=va-base<=iaddr+ilen-4,'wrong provider, alias, spelling or bound normal import')
                    matched[va]=name
                    if va in slot_names:
                        imports.append([hex(va),library,name,hex(imp+delta),hex(ilt),hex(iat),str(n),hex(ilt+4*n),hex(item),hex(fi),str(H(off(item,2))),interval(iat+4*n,4)[0]])
                        slots.append(va)
            n+=1
        if library=='MSVCP80.dll':need(n==161,'wrong MSVCP80 descriptor cardinality')
    need(matched==names and set(slots)==set(slot_names) and len(slots)==2,'normal named import census')
    (text,)= [s for s in sec if s[0]=='.text']; _,rv,raw,n,virt,flags=text
    forms={b'\xa1':0,b'\x8b\x0d':4,b'\x8b\x15':8}
    candidates={}; occ=Counter(); raw_else=[]
    for slot in slots:
        key=struct.pack('<I',slot);p=raw
        while (p:=d.find(key,p,raw+min(n,virt)))>=0:
            occ[slot]+=1
            fs=[(p-len(op),reg,op+key) for op,reg in forms.items() if d[p-len(op):p]==op]
            if len(fs)==1:
                f,reg,bs=fs[0]; va=base+rv+(f-raw); candidates[va]=(slot,reg,bs)
            else:raw_else.append((base+rv+p-raw,slot))
            p+=1
    ranges=[]
    with F.open(encoding='ascii',newline='') as fp:
        for r in csv.DictReader(fp,delimiter='\t'):
            owner=int(r['entry_va'],16)
            for rr in r['inclusive_ranges'].split(';'):
                lo,hi=(int(v,16) for v in rr.split('-'));ranges.append((lo,hi,owner,r['name'],r['thunk']))
    owners={}
    for va,(_,__,bs) in candidates.items():
        hits=[r for r in ranges if r[0]<=va<=r[1] or va<=r[0]<va+len(bs)]
        if not hits:
            owners[va]=(va,va+len(bs)-1,0,'UNOWNED','0')
        else:
            need(len(hits)==1 and hits[0][0]<=va<=va+len(bs)-1<=hits[0][1] and hits[0][4]=='0','ambiguous/truncated owner');owners[va]=hits[0]
    baseline={}
    with B.open('rb') as fp:
        head=next(fp).decode('ascii').rstrip().split('\t')
        for ln in fp:
            if b'import-value:MSVCP80.dll!?npos@' in ln:
                r=dict(zip(head,ln.decode('ascii').rstrip('\r\n').split('\t')));pc=int(r['va'],0);baseline[pc]=r
    need(set(baseline)==set(candidates),'raw vs baseline discrepancy')
    windows={};bandinfo={};widths=W.read_bytes()
    with IX.open(encoding='ascii',newline='') as index, G.open('rb') as stream:
        for b in csv.DictReader(index,delimiter='\t'):
            band=int(b['band_va'],0);wanted=sorted(v for v in candidates if v>>16==band>>16)
            if not wanted:continue
            stream.seek(int(b['file_offset'])); comp=stream.read(int(b['compressed_bytes'])); bandinfo[band]=sha(comp);data=gzip.decompress(comp);last=0;wi=int(b['widths_offset'])
            for pc in wanted:
                tag=f'[{pc},'.encode('ascii');at=0 if data.startswith(tag) else data.index(b'\n'+tag)+1; wi+=data.count(b'["space",',last,at);last=at
                end=at;wstart=wi;records=[]
                for i in range(80):
                    if end>=len(data):break
                    e=data.index(b'\n',end)+1; line=data[end:e]; row=json.loads(line);a,sz,mn,ops=row
                    if not (owners[pc][0]<=a and a+sz-1<=owners[pc][1]):break
                    ns=line.count(b'["space",');sw=widths[wstart:wstart+ns];wstart+=ns
                    records.append((row,sw,d[off(a-base,sz):off(a-base,sz)+sz].hex(),sha(line)))
                    end=e
                windows[pc]=records
    tsv('imports.tsv',['slot','provider','decorated_name','desc_rva','ilt_base_rva','iat_base_rva','index','ilt_cell_rva','ilt_raw','iat_raw','hint','iat_section'], sorted(imports))
    for pc,(slot,reg,bs) in candidates.items():
        (row,width,raw,rowsha)=windows[pc][0];r=baseline[pc];owner=owners[pc][2];need(width==b'' and row==[pc,len(bs),'MOV',[['COPY',['register',reg,4],[['ram',slot,4]]]]] and bs.hex()==raw and r['reason']=='import-value:MSVCP80.dll!'+slot_names[slot] and r['owner']==(hex(owner) if owner else '') and r['kind']=='stop' and r['target']=='' and r['ops']=='1' and r['mnemonic']=='MOV' and r['size']==str(len(bs)),'noncanonical evidence')
    print('base',hex(base),'import dir',hex(imp),hex(isz),'IAT dir',hex(iaddr),hex(ilen),'text',text,'rows',len(candidates),'known owners',len({r[2] for r in owners.values()}-{0}),'unowned',sum(r[2]==0 for r in owners.values()),'occurrences',{hex(k):v for k,v in occ.items()},'nonforms',raw_else)
    return candidates,owners,windows,bandinfo

if __name__=='__main__':
    cs,owns,ws,bands=run()
    for pc in sorted(cs):
        sl,reg,bs=cs[pc];rr=['+'.join([hex(a[0]),a[2],raw,w.hex(),','.join(f'{op}:{dst[0][0]+str(dst[1])+"/"+str(dst[2]) if dst else "-"}' for op,dst,ins in a[3])]) for a,w,raw,_ in ws[pc][1:5]]
        print(hex(pc),hex(owns[pc][2]),hex(sl),reg,' '.join(rr))
