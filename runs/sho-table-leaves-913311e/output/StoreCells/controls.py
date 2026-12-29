"""Invented data-only adversarial controls for the W26 StoreCells predicates."""
from copy import deepcopy
from dataclasses import replace
from hashlib import sha256
from pathlib import Path
import runpy
import struct

S = runpy.run_path(str(Path(__file__).resolve().with_name('store_cells.py')))
Sec, Image, Site, Owners = (S[n] for n in ('Sec','Image','Site','Owners'))
full, shape, shape_pc, gate = (S[n] for n in ('full_run','store_shape','shape_pc','table_check'))
manifest, projection = (S[n] for n in ('proposed_bytes','proposal_projection'))


def check(cond, name):
    if not cond: raise ValueError('control failed: '+name)
    labels.append(name)


def refuses(name, fn, message):
    try: fn()
    except ValueError as e: check(message in str(e),name)
    else: raise ValueError('accepted negative: '+name)


def owner_row(e, last, thunk=False):
    return {'entry_va':hex(e),'inclusive_ranges':f'{e:x}-{last:x}','thunk':str(int(thunk)),'body_byte_count':str(last-e+1)}


labels=[]
# These addresses and section contents exist only in this fixture. No decoder is used.
B=0x900020; P=0x440020; Q=0x440040; E=0x440010; A=0x440080; D=0x4400a0; Z=B+12

def image(values, *, flags=0x40000040, left=0, right=0, end=0x900040):
    obj=Image.__new__(Image);buf=bytearray(0x200)
    obj.ro=Sec(0x900000,end,0,flags);obj.text=Sec(0x440000,0x4400c0,0x100,0x60000020)
    for i,v in enumerate([left,*values,right]): struct.pack_into('<I',buf,0x1c+4*i,v)
    buf[0x100:]=b'\x90'*0x100
    buf[0x180:0x187]=b'\xc7\x41\x04'+B.to_bytes(4,'little');buf[0x1a0:0x1a7]=b'\xc7\x47\x04'+B.to_bytes(4,'little')
    obj.raw=bytes(buf);obj.directories=[];obj.reserved=set();return obj


def graph(reg, *, d=4, b=B):
    h=['unique',0x100,4];t=['unique',0x110,4]
    return [['INT_ADD',h,[['register',reg*4,4],['const',d,4]]], ['COPY',t,[['const',b,4]]],['STORE',None,[['space','ram',0],h,t]]]


objs=image([P,Q,E]); w={B:P,B+4:Q,B+8:E}; old={P,Q}
facts={cell:{'entry':hex(v)} for cell,v in w.items()};g={A:graph(1),D:graph(7)}
own=Owners([owner_row(e,e+n-1) for e,n in [(P,4),(Q,3),(A,7),(D,7)]])
sites={pc:Site(n,count,owner,m,'native',b'',b'') for pc,n,count,owner,m in [(P,2,1,P,'NOP'),(Q,2,1,Q,'NOP'),(E,1,1,None,'NOP'),(A,7,3,A,'MOV'),(D,7,3,D,'MOV')]}
recs=[shape_pc(objs,own,sites,g,pc,B) for pc in (A,D)]; refs={B:{A,D}}; check(recs==[(A,A,'ecx',4,'c7410420009000'),(D,D,'edi',4,'c7470420009000')],'exact independent address and typed store joins')

def table(*,im=objs,rr=recs,ss=sites,ps=old,ff=facts,rs=refs,dr=None,oo=own):
    return gate(im,oo,ss,B,Z,ff,ps,2,rs,dr or {},rr)

check(table()=='','full fixture with two distinct known owners and same nonzero field')
check(full(image([P,Q,E],flags=0xc0000040),B,Z,w)=='incomplete-readonly-run','writable look-alike')
check(full(image([P,Q,E],flags=0x60000040),B,Z,w)=='incomplete-readonly-run','executable look-alike')
check(full(image([P,Q,E],end=Z+2),B,Z,w)=='incomplete-readonly-run','partial file-backed right delimiter')
check(full(image([P,Q,E],left=P),B,Z,w)=='text-valued-left-delimiter','installed suffix of larger aligned run')
check(full(image([P,Q,E],right=Q),B,Z,w)=='text-valued-right-delimiter','premature W13 cut even when next base is separately installed')
check(full(objs,B,Z,{B:P,B+8:E})=='run-cells-not-exact','missing full-run cell')
check(full(objs,B,Z,w|{B:E})=='run-cells-not-exact','wrong original word')
q=image([P,Q,E]);q.directories=[(B+2,B+3)];check(full(q,B,Z,w)=='reserved-table-range','partial reserved directory alias')
check(table(ps={P})=='fewer-than-two-original-peer-owners','duplicated peer cells cannot supply two owners')
check(table(ss=sites|{Q:replace(sites[Q],owner=P)})=='original-peer-not-exact-self-owner','neighbor interior cannot vote')
check(table(oo=Owners([owner_row(P,P+3),owner_row(Q,Q+2,True),owner_row(A,A+6),owner_row(D,D+6)]))=='original-peer-not-exact-self-owner','thunk cannot vote')
q=image([P,Q,E]);q.reserved={E};check(table(im=q)=='unqualified-word-in-full-run','reserved nonpeer word veto')
check(table(ss={k:v for k,v in sites.items() if k!=E})=='unqualified-word-in-full-run','unlisted neighbor veto')
check(table(dr={B+5:{0x910040}})=='independent-interior-address','data points one byte into a nonbase table cell')
check(table(rs=refs|{B+4:{A+1}})=='independent-interior-address','independent interior code literal')
check(table(rs={B:{A,D,A+3}})=='competing-code-reference-to-base','competing literal code use of base')
check(table(rr=[recs[0],(D,A,'edi',4,recs[1][-1])])=='incomplete-same-offset-distinct-owner-witness','different sites but same declaring owner')
check(table(rr=[recs[0],(D,D,'edi',8,recs[1][-1])])=='incomplete-same-offset-distinct-owner-witness','two owners but different field offsets')
check(S['string_word'](int.from_bytes(b'log\0','little')) and S['string_word'](int.from_bytes(b'x\0y\0','little')) and not S['string_word'](0x440010),'ASCII and UTF16 collision refusals')

textlike=0x440060; mix=image([P,Q,textlike]); mixed_facts=facts|{B+8:{'entry':hex(textlike)}}
check(table(im=mix,ss=sites|{textlike:sites[E]},ff=mixed_facts)=='string-shaped-nonpeer-word','ambiguous vacant UTF16-shaped word anywhere holds whole run')
new_oo=Owners([owner_row(e,e+n-1) for e,n in [(P,4),(Q,3),(A,7),(D,7),(textlike,1)]])
check(table(im=mix,ss=sites|{textlike:replace(sites[E],owner=textlike)},ff=mixed_facts,oo=new_oo)=='string-shaped-nonpeer-word','later self-owned cell cannot cure historical string ambiguity')
raw=objs.code(A,7); gg=g[A]; check(shape(raw,B,gg)==('ecx',4),'literal operand graph equality')
rev=deepcopy(gg);rev[0][2].reverse();check(shape(raw,B,rev)==('ecx',4),'literal INT_ADD operand ordering does not change the field')
for title,data in [('frame-base',b'\xc7\x45\x04'+raw[-4:]),('stack/SIB',b'\xc7\x44\x24\x04'+raw[-4:]),('absolute',b'\xc7\x05'+bytes(4)+raw[-4:]),('wrong C7 group',bytes([0xc7,0x49])+raw[2:]),('negative displacement',raw[:2]+b'\xfc'+raw[3:]),('unaligned displacement',raw[:2]+b'\x03'+raw[3:]),('not imm32 base',raw[:-4]+(B+4).to_bytes(4,'little'))]:
    check(shape(data,B,gg) is None,title)
for title,path,repl in [('wrong graph reg',(0,2,0),['register',0,4]),('wrong graph field',(0,2,1),['const',8,4]),('wrong copy width',(1,2,0),['const',B,2]),('non-RAM STORE',(2,2,0),['space','register',0]),('disconnected STORE',(2,2,2),['unique',0x114,4])]:
    t=deepcopy(gg);t[path[0]][path[1]][path[2]]=repl;check(shape(raw,B,t) is None,title)
t=deepcopy(gg);t[1][1]=['unique',0x102,4];t[-1][2][-1]=t[1][1];check(shape(raw,B,t) is None,'overlapping address/value temporary ranges')
check(shape_pc(objs,own,sites|{A:replace(sites[A],kind='stop')},g,A,B) is None,'stopped MOV is no installer')
check(shape_pc(objs,own,sites|{A:replace(sites[A],owner=D)},g,A,B) is None,'wrong owner label at installer')
check(shape_pc(objs,Owners([owner_row(A,A+4)]),sites,g,A,B) is None,'installer straddles end of owner')

raw=S['encode'](S['PHEADER'],[map(hex,(E,E+1,B+8,B,Z))]); rows=manifest(raw,sha256(raw).hexdigest());a={(E,B+8,B,Z)}
check(projection(rows,a) is None,'exact proposed projection')
check(manifest(raw.splitlines(keepends=True)[0],sha256(raw.splitlines(keepends=True)[0]).hexdigest())==[],'empty explicit projection')
refuses('mismatched manifest SHA',lambda:manifest(raw,'f'*64),'digest')
refuses('other in-run cell with same admissible entry',lambda:projection([(E,E+1,B+4,B,Z)],a),'not a qualified exact')
refuses('different W13 bound',lambda:projection([(E,E+1,B+8,B,Z+4)],a),'not a qualified exact')
for title,tf in [('CRLF',lambda x:x.replace(b'\n',b'\r\n')),('missing LF',lambda x:x[:-1]),('duplicate entry',lambda x:x+x.splitlines(keepends=True)[1]),('added sixth field',lambda x:x[:-1]+b'\textra\n'),('noncanonical VA',lambda x:x.replace(b'0x440010',b'0x0440010'))]:
    data=tf(raw); refuses(title,lambda:manifest(data,sha256(data).hexdigest()),'proposed')
maj=S['prior_majority']
check(maj([P,Q,E],{P,Q}),'original known majority by both cells and distinct values')
check(not maj([P,P,Q,E,A,D],{P,Q}),'tied cell vote is not a majority')
check(not maj([P,P,P,Q,E,A],{P,Q}),'cell majority cannot cure tied distinct-target vote')
check(not maj([P,Q,E,E,E],{P,Q}),'distinct target majority cannot cure minority of cells')
# Proposed body envelope checks labels/bytes only. The synthetic RET byte is data.
span=S['span_envelope']; im=image([P,Q,E]); raw=bytearray(im.raw);raw[im.text.off(E)+1]=0xc3;im.raw=bytes(raw)
ss={E:Site(1,1,None,'NOP','native',b'',b''),E+1:Site(1,1,None,'RET','ret',b'',b'')}; pr=[(E,E+2,B+8,B,Z)]; lines={E:b'',E+1:b''}
check(span(pr,ss,lines,im) is None,'fully listed vacant RET envelope')
refuses('truncated proposal body',lambda:span(pr,ss,{E:b''},im),'gap')
refuses('earlier RET',lambda:span(pr,ss|{E:replace(ss[E],kind='ret',m='RET')},lines,im),'terminal')
refuses('active CALL',lambda:span(pr,ss|{E:replace(ss[E],kind='call',m='CALL')},lines,im),'active transfer')
refuses('outgoing branch',lambda:span(pr,ss|{E:replace(ss[E],kind='branch',m='JMP',target=hex(Q).encode())},lines,im),'leaves span')
refuses('claimed RET without RET bytes',lambda:span(pr,ss,lines,objs),'exact near RET')
print(f'PASS {len(labels)} invented static evidence controls; no guest evaluation.')
