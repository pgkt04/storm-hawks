"""W38 offline evidence comparison: reads literal PE bytes and signed text records only."""
from pathlib import Path
from collections import Counter
import csv
import gzip
import hashlib
import json
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from census import run, need, tsv, sha, packed, B, EXE, F, G, IX, W, OUT

R=lambda offset,size=4:['register',offset,size]
M=lambda va,size=4:['ram',va,size]
U=lambda offset,size=4:['unique',offset,size]
SPACE=['space','ram',0]
APP={0x401751:(0x40175e,0x40176e),0x4017c1:(0x4017ce,0x4017de),0x401821:(0x40182d,0x40183d)}
DORMANT=0x8974b0
CTRL={'BRANCH','CBRANCH','BRANCHIND','CALL','CALLIND','RETURN'}

def has_reg(node,reg,width=4):
    return node is not None and node[0]=='register' and node[1]<reg+width and reg<node[1]+node[2]

def hexfields(t):return tuple(hex(i) if type(i) is int else i for i in t)
def sym_reg(r):return ('EAX','ECX','EDX','EBX','ESP','EBP','ESI','EDI')[r//4]

def consumer(ws,reg):
    nxt=ws[0][0][0]+ws[0][0][1]
    for idx,(row,width,raw,_) in enumerate(ws[1:],1):
        pc,n,mn,ops=row
        if pc!=nxt:return None,'nonadjacent rows'
        nxt=pc+n
        if any(op in CTRL for op,o,ins in ops):return None,'transfer precedes dereference'
        if ops and ops[0][0]=='LOAD' and ops[0][2]==[SPACE,R(reg)]:
            tmp=ops[0][1];bs=bytes.fromhex(raw)
            need(width==b'\x04' and tmp[0]=='unique' and tmp[2]==4 and n==len(bs)==2 and bs[1]>>6==0 and bs[1]&7==reg//4,'not exact 4-byte cell read')
            if mn=='MOV':
                dreg=((bs[1]>>3)&7)*4
                need(bs[0]==0x8b and ops==[['LOAD',tmp,[SPACE,R(reg)]],['COPY',R(dreg),[tmp]]],'different move after LOAD')
                for rr,ww,bb,_ in ws[idx+1:]:
                    a,sz,mm,oo=rr
                    if a!=nxt:return idx,'value read not contiguous'
                    nxt=a+sz
                    reads=[(op,out,ins) for op,out,ins in oo if any(has_reg(v,dreg) for v in ins)]
                    if reads:
                        if mm=='PUSH':
                            need(len(oo)==3 and oo[0][2]==[R(dreg)] and oo[-1]==['STORE',None,[SPACE,R(16),oo[0][1]]] and ww==b'\x08','not a full-size stack value')
                            return idx,f'{a:#x} PUSH {sym_reg(dreg)}:4 -> stack (selector 08)'
                        if mm=='MOV' and oo[0][0]=='COPY' and oo[0][1][0]=='ram':
                            need(oo[0][1][2]==4 and oo[0][2]==[R(dreg)],'partial direct store')
                            return idx,f'{a:#x} COPY {sym_reg(dreg)}:4 -> RAM[{oo[0][1][1]:#x}]:4'
                        return idx,f'{a:#x} {mm} reads {sym_reg(dreg)}:4'
                    if any(op in CTRL or has_reg(out,dreg) for op,out,ins in oo):break
                return idx,'no straight-line first value consumer'
            need(mn=='CMP' and bs[0]==0x3b and ops[1][0]=='COPY' and ops[1][2]==[tmp] and any(op=='INT_SUB' and ops[1][1] in ins for op,out,ins in ops) and any(op=='INT_EQUAL' and out==R(0x206,1) for op,out,ins in ops),'different compare after LOAD')
            for rr,ww,bb,_ in ws[idx+1:]:
                a,sz,mm,oo=rr
                if a!=nxt:break
                nxt=a+sz
                if any(R(0x206,1) in ins for op,out,ins in oo):return idx,f'{pc:#x} CMP value:4; {a:#x} {mm} reads ZF'
                if any(op in CTRL or out==R(0x206,1) for op,out,ins in oo):break
            return idx,f'{pc:#x} CMP value:4'
        if any(any(has_reg(v,reg) for v in ins) or has_reg(out,reg) for op,out,ins in ops):return None,'non-load first use/clobber'
    return None,'no same-owner successor'

def image_reader():
    d=EXE.read_bytes();pe=int.from_bytes(d[60:64],'little');op=pe+24
    need(struct.unpack_from('<II',d,op+96+8*11)==(0,0) and struct.unpack_from('<II',d,op+96+8*13)==(0,0),'unexpected bound/delay directory')
    ns=struct.unpack_from('<H',d,pe+6)[0];s0=op+struct.unpack_from('<H',d,pe+20)[0];base=struct.unpack_from('<I',d,op+28)[0]
    sec=[struct.unpack_from('<IIII',d,s0+i*40+8) for i in range(ns)]
    def raw(va,n):
        hit=[off+(va-base-rva) for v,rva,m,off in sec if base+rva<=va and va+n<=base+rva+min(v,m)]
        need(len(hit)==1,'ambiguous alias');return d[hit[0]:hit[0]+n]
    def refs(x):
        key=struct.pack('<I',x);res=[]
        for v,rva,m,off in sec:
            p=off
            while (p:=d.find(key,p,off+min(v,m)))>=0:
                res.append(base+rva+p-off);p+=1
        need(len(res)==d.count(key),'extra unbacked/overlapping raw refs');return sorted(res)
    return raw,refs

def corpus_rows():
    raw,refs=image_reader();root=0xa67b80;byte=0xa67b84
    indexed=(0x620094,0x6200b2,0x620102,0x620156,0x6201f0,0x62021a,0x620271,0x6202be)
    shell=[(DORMANT,DORMANT+14),(0x8974c0,0x8974cb),(0x8974f0,0x8978b6),(0x6201f7,0x620203),(0x620221,0x620231),(0x620278,0x620284),(0x6202c5,0x6202d1),*((pc,pc+7) for pc in indexed)]
    bands={lo&~65535 for lo,hi in shell}; selected={};widths=W.read_bytes()
    with IX.open(encoding='ascii') as idx,G.open('rb') as listing:
        for br in csv.DictReader(idx,delimiter='\t'):
            band=int(br['band_va'],0)
            if band not in bands:continue
            spans=[(lo,hi) for lo,hi in shell if lo&~65535==band];wi=int(br['widths_offset']);listing.seek(int(br['file_offset']));data=gzip.decompress(listing.read(int(br['compressed_bytes'])))
            for line in data.splitlines(keepends=True):
                ns=line.count(b'["space",');pc=int(line[1:line.index(b',')]);
                if any(lo<=pc<hi for lo,hi in spans):
                    row=json.loads(line);n=row[1];selected[pc]=row,widths[wi:wi+ns],raw(pc,n),sha(line)
                wi+=ns
    need(refs(DORMANT)==[0x8a5dac] and refs(0x8974c0)==[0x8a5db0] and refs(0x8974f0)==[0x8a5db8],'unexpected direct startup registration')
    table=0x8a4a48;need(raw(table+4*1241,16)==struct.pack('<4I',DORMANT,0x8974c0,0x8974d0,0x8974f0),'table 1241..1244')
    need(refs(root)==[0x8974b9,0x8974c1,0x8974f1] and refs(byte)==[0x6201f9,0x620223,0x62027a,0x6202c7,0x8974c6],'wrong direct alias census')
    for delta in (1,2,3):need(not refs(root+delta),'unexpected literal interior read')
    prefix={0x8974b0:('a14c438a00','', [['COPY',R(0),[M(0x8a434c)]]]),0x8974b5:('8b08','04',[['LOAD',U(94720),[SPACE,R(0)]],['COPY',R(4),[U(94720)]]]),0x8974b7:('890d807ba600','',[['COPY',M(root),[R(4)]]]),0x8974c0:('a0807ba600','',[['COPY',R(0,1),[M(root,1)]]]),0x8974c5:('a2847ba600','',[['COPY',M(byte,1),[R(0,1)]]]),0x8974f0:('a1807ba600','',[['COPY',R(0),[M(root)]]])}
    for p,(bs,sw,ops) in prefix.items():
        r,w,b,_=selected[p];need(r==[p,len(b),'MOV',ops] and b.hex()==bs and w.hex()==sw,'wrong startup flow')
    for p in (0x8974bd,0x8974ca,0x8978b5):
        row,w,b,_=selected[p];need(row==[p,1,'RET',[['LOAD',R(644),[SPACE,R(16)]],['INT_ADD',R(16),[R(16),['const',4,4]]],['RETURN',None,[R(644)]]]] and b==bytes([0xc3]) and w==b'\x08','wrong return')
    fanout=[]
    for a in range(0x8974f5,0x8978b5,5):
        r,w,b,h=selected[a];need(len(b)==5 and b[0]==0xa3 and w==b'','unexpected fanout row'); dest=int.from_bytes(b[1:],'little');need(r==[a,5,'MOV',[['COPY',M(dest),[R(0)]]]],'different fanout edge');fanout.append((hex(a),hex(dest),h))
    need(len(fanout)==len(set(d for _,d,_ in fanout))==192,'wrong fanout count')
    tsv('dword_observers.tsv',['copy_pc','destination','row_sha256'],fanout)
    base_word=0xa11698;need(refs(base_word)==[p+3 for p in indexed]+[0x8974f6],'wrong indexed alias literal census')
    for p in indexed:
        r,w,b,h=selected[p];op,addr,load=U(27904),U(28416),U(94208,1);idx=((b[2]>>3)&7)*4;dst=((b[1]>>3)&7)*4;mode='OR' if p==0x620156 else 'MOV'
        need(b[0]==(0x0a if mode=='OR' else 0x8a) and int.from_bytes(b[3:],'little')==base_word and w==b'\x04' and r[:3]==[p,7,mode] and r[3][:2]==[['INT_MULT',op,[R(idx),['const',4,4]]],['INT_ADD',addr,[['const',base_word,4],op]]] and ['LOAD',load,[SPACE,addr]] in r[3],'wrong scaled byte load')
        need((['INT_OR',R(dst,1),[R(dst,1),load]] if mode=='OR' else ['COPY',R(dst,1),[load]]) in r[3],'wrong scaled byte use')
    for p,off in ((0x6201f7,0),(0x620221,12),(0x620278,12),(0x6202c5,0)):
        r,w,b,h=selected[p];temp=U(403200,1);need(r[2]=='CMP' and r[3][0]==['COPY',temp,[M(byte,1)]] and ['INT_SUB',U(403712,1),[R(off,1),temp]] in r[3] and w==b'' and b[2:]==struct.pack('<I',byte),'not a byte observer')
    tsv('observations.tsv',['pc','raw','sidecar','typed_graph','row_sha256'],[(hex(a),b.hex(),w.hex(),packed(r[3]),h) for a,(r,w,b,h) in sorted(selected.items()) if not 0x8974f5<=a<0x8978b5]);return selected

def main():
    cs,owns,ws,bands=run(); labels=Counter(); detail=[];tent=[];den=[]; actual=Counter();obs=corpus_rows()
    sites={}
    wanted={0x694da1,0x8974da,*obs,*[owns[p][2] for p in APP]}
    wanted.update(r[0][0] for records in ws.values() for r in records)
    sought={hex(p).encode('ascii') for p in wanted}
    with B.open('rb') as f:
        head=next(f).decode().rstrip().split('\t')
        for line in f:
            a=line.split(b'\t',1)[0]
            if a in sought:sites[int(a,16)]=dict(zip(head,line.decode('ascii').rstrip('\r\n').split('\t')))
    newer=Path('runs/sho-thread-values-913311e/generated/sites.tsv'); newer_digest='8da3aedcff244e4652aa0db7315cbc64e37cea3c9d36fff0afbaeed1202d9d7f'
    with newer.open('rb') as f:
        need(hashlib.file_digest(f,'sha256').hexdigest()==newer_digest,'wrong W37 successor');f.seek(0)
        need(next(f).decode().rstrip().split('\t')==head,'wrong W37 schema');checked=set()
        for line in f:
            a=line.split(b'\t',1)[0]
            if a in sought:
                pc=int(a,16);need(pc not in checked and sites[pc]==dict(zip(head,line.decode('ascii').rstrip('\r\n').split('\t'))),'W37 selected consumer changed'); checked.add(pc)
        need(checked==set(sites)==wanted,'missing W36/W37 case')
    print('identical checked W36/W37 site rows:',len(checked))
    for p,(row,w,raw,h) in obs.items():
        s=sites[p];need(s['kind']==('ret' if row[2]=='RET' else ('branch' if row[2]=='JZ' else ('stop' if p==DORMANT else 'native'))),'observation baseline drift')
    need(sites[0x694da1]['reason']=='offline:crt.constructor_dispatch' and sites[0x8974da]['kind']=='stop' and sites[0x8974da]['reason'].startswith('import:MSVCP80.dll!??0?$basic_string@D'),'missing independent refusal')
    for pc,(slot,reg,bs) in sorted(cs.items()):
        own=owns[pc][2];recs=ws[pc];i,effect=consumer(recs,reg);row0,w0,raw0,rsha=recs[0];fields=hexfields((pc,own if own else '',pc+len(bs),slot,reg));first=moment=end=mn=wr=b=dh='';packet=rsha;detailinfo=[]
        if i is not None:
            r,w,b,dh=recs[i];first=hex(r[0]);end=hex(r[0]+r[1]);wr=w.hex();mn=r[2];moment='adjacent' if i==1 else f'skips-{i-1}'
            for rr,ww,rb,rh in recs[:i+1]:detailinfo.append(f'{rr[0]:#x}/{rb}/{ww.hex()}/{rh}')
            need(sites[r[0]]['owner']==hex(own) and sites[r[0]]['kind']=='native','consumer not retained')
            actual[(moment,mn)] += 1
        if pc in APP:
            p,c=APP[pc];before=owns[pc][2];need(pc==before+1 and sites[before]['kind']=='native' and sites[before]['mnemonic']=='PUSH' and i==1 and effect.startswith(f'{p:#x} PUSH ECX:4') and reg==0,'app entry/functional mismatch')
            packetrows=[rr for rr in recs if rr[0][0]<=c];entrycall=packetrows[-1];rr,ww,bb,hh=entrycall
            need(all(sites[z[0][0]]['kind']=='native' for z in packetrows[1:-1]) and rr[0]==c and sites[c]['kind']=='stop' and sites[c]['reason']=='import:MSVCP80.dll!?find_last_of@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEIPBDI@Z' and rr[2]=='CALL' and rr[3][0]==['COPY',U(388864),[M(0x8a4348)]] and rr[3][-1]==['CALLIND',None,[U(388864)]] and ww==b'\x08' and bb=='ff1548438a00','bad first app terminal')
            need(all(not any(any(has_reg(v,0) for v in ins) or has_reg(out,0) for op,out,ins in z[0][3]) for z in packetrows[2:]),'outstanding cell pointer used again before retained call')
            outcome='proposed-app';reason=f'entry; PUSH value, retained find_last_of stop {c:#x}'
        elif pc==DORMANT:
            need(i==1 and effect.startswith('0x8974b7 COPY ECX:4 -> RAM[0xa67b80]:4'),'dormant packet mismatch');outcome='proposed-dormant';reason='entry; direct dword value copy, byte/dword observers retained; EAX still holds virtual cell at RET; only with constructor gate sealed'
        else:
            outcome='hold'
            if not own:reason='unowned W22/W36'
            elif i is None:reason=effect
            elif own in [owns[p][2] for p in APP]:reason='after retained find_last_of stop in same owner'
            elif pc in (0x4deb96,0x4debc3):reason='post-CMP PUSH ECX preserves cell address on fallthrough; owner scope also unproved'
            else:reason='no proved first-effect owner-entry/role/escape capsule; data identity alone insufficient'
        if outcome.startswith('proposed'):tent.append(fields)
        else:den.append((*fields,reason))
        detail.append((*fields,raw0,rsha,first,mn,moment,b,wr,dh,effect,outcome,reason,';'.join(detailinfo)))
        labels[outcome]+=1
    tsv('typed_consumers.tsv',['pc','owner','resume','slot','reg','raw','producer_row_sha256','load_pc','load_form','distance','load_raw','load_sidecar','load_row_sha256','value_consumer','scope','reason','pc_raw_width_rowhash_to_load'],detail)
    cols=['pc','owner','resume','slot','reg'];tsv('proposed.tsv',cols,tent);tsv('held.tsv',cols+['reason'],den)
    print('candidate rows:',len(cs),'real owners:',len({s[2] for s in owns.values()}-{0}),'first same-owner uses:',dict(actual),'scope:',dict(labels));print('dword stores 192; base-scaled byte reads 8; direct byte comparisons 4; retained constructor dispatch and find_last_of controls')

if __name__=='__main__':main()
