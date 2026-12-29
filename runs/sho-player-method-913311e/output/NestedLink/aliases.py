"""Inert original-observation crosswalk for linkage. Numeric RVA collisions confer no authority."""
import struct
from physical import need,u32,i32,word
CELLS={0x994348:(0x43d3c9,0x4a1602),0x99434c:(0x43d3f9,0x4a1662),0x994350:(0x43d429,0x4a16c2),0x9956a8:(0x44fe40,0x5462c2),0x9956ac:(0x44fe6b,0x546372)}

def observe(raw,rows,edges,pre_roles,post_roles,seeds,w40):
    pe=u32(raw,60);s=pe+24;need(raw[:2]==b'MZ' and raw[pe:pe+6]==b'PE\0\0L\x01' and raw[s:s+2]==b'\x0b\x01','original image identity');base=u32(raw,s+28);need(base==0x400000,'original preferred base');sec=s+struct.unpack_from('<H',raw,pe+20)[0];sections=[]
    for i in range(struct.unpack_from('<H',raw,pe+6)[0]):
        q=sec+i*40;name=raw[q:q+8].rstrip(b'\0');a=base+u32(raw,q+12);size=min(u32(raw,q+8),u32(raw,q+16));f=u32(raw,q+20);need(f+size<=len(raw),'unbacked original span');sections.append((a,a+size,f,name))
    def pos(a,n,sec):
        choices=[f+a-lo for lo,hi,f,name in sections if name==sec and lo<=a<=hi-n];need(len(choices)==1,'non-unique original contact');return choices[0]
    def get(a,n,sec):p=pos(a,n,sec);return raw[p:p+n]
    contacts=[];domain={p for p in seeds};edgeset={r[:3] for r in edges if not any(r[3:])};historical={}
    for e in ('0x43d430','0x44ff10'):historical.update(w40[e]['exterior_words'])
    need(historical=={**{hex(p):hex(r) for p,(r,_) in CELLS.items()},'0x687338':'0x43d3e8'},'signed W40 fossil universe')
    for p,(v,who) in CELLS.items():
        va=base+v;slot=get(p,4,b'.rdata');need(slot==word(v) and get(who,5,b'.text')==b'\x68'+word(va),'original typed-word versus resolved witness mismatch');need(rows[who][1:]==(b'PUSH',b'native',0,b'') and rows[va]==(0,b'MOV',b'native',0,b'') and rows[va+12]==(0,b'CALL',b'stop',0x694b8e,b'call-unowned-resume'),'numeric alias pinned roles');need(pre_roles[va+12]==post_roles[va+12]==(b'stop',b'CALL',b'call-unowned-resume'),'changed resolved nonexecuting stop');contacts.append({'cell':hex(p),'file_offset':hex(pos(p,4,b'.rdata')),'bytes':slot.hex(),'stored_numeric':hex(v),'numeric_is_original_guest_label':v in domain,'resolved_va_distinct':hex(va),'typed_push':hex(who),'push_bytes':get(who,5,b'.text').hex(),'resolved_owner':None,'stopped_site':hex(va+12),'stop_reason':'call-unowned-resume','authorized':False})
    p=0x687338;b=get(p,5,b'.text');t=p+5+i32(b,1);need(b[0]==0xe8 and u32(b,0)==0x43d3e8 and t==0x68b710 and (p,t,p+5) in edgeset and pre_roles[p]==post_roles[p]==(b'call',t,p+5) and rows[p]==(0x686f30,b'CALL',b'call',t,b''),'suspect crossing direct CALL no longer bound');contacts.append({'cell':hex(p),'file_offset':hex(pos(p,5,b'.text')),'overlapping_le32':hex(u32(b,0)),'original_five_bytes':b.hex(),'listed_ordinary_triple':list(map(hex,(p,t,p+5))),'method_entry_authorized':False})
    # Compare both W40 wrappers, registrar and storage cells literally. No new runtime path.
    chains=[]
    for entry,r,cell in ((0x43d430,0x88f750,0x8a4ee8),(0x44ff10,0x890070,0x8a5018)):
        z=w40[hex(entry)];bs=get(entry,9,b'.text');need(bs.hex()==z['wrapper_bytes'] and bs[4]==0xe9 and entry+9+i32(bs,5)==int(z['destination'],16) and int(z['registered_by'],16)==r and int(z['slot'],16)==cell and get(r,5,b'.text')==b'\x68'+word(entry) and get(cell,4,b'.rdata')==word(r),'original registration chain mismatch');linked=[]
        for sp,bb in z['original_direct_call_bytes'].items():
            a=int(sp,16);raw5=get(a,5,b'.text');need(raw5.hex()==bb and raw5[0]==0xe8 and seeds[a][4]==a+5+i32(raw5,1) and seeds[a][5]==b'call-unowned-resume','old call/stop record differs from W40 observations');linked.append((sp,bb))
        chains.append({'registered':hex(entry),'registration':hex(r),'slot':hex(cell),'wrapper_bytes':bs.hex(),'ordinary_call_bytes':linked})
    return {'six_retained_cells':contacts,'two_registration_chains':chains,'loader_or_handler_authority':False}
