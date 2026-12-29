"""Invented field controls plus deliberately invalid CLI combinations (no guest code)."""
import json,sys
from pathlib import Path
R=Path(__file__).resolve().parent
sys.path.insert(0,str(R))
import names as n

rejected = {}
def deny(key,fn,*args,expected):
    try:
        fn(*args)
    except ValueError as error:
        n.require(str(error).startswith(expected),f'unexpected rejection: {key}: {error}')
        rejected[key]=str(error)
    else:
        raise AssertionError(key)

# Invented arbitrary storage and row coordinates; no real byte sequence mutations.
sections=[('.rdata',120,16,4)]
sample=b'----LABELKEY########'
n.require(n.unique_run(sample,b'LABELKEY',sections)==(4,120),'independent literal run')
for key,data,tag,reason in [('duplicate',sample*2,b'LABELKEY','missing or duplicate'),('wrong-order',sample,b'KEYLABEL','missing or duplicate'),('misaligned',sample,b'ABELK','table bounds')]:
    deny(key,n.unique_run,data,tag,sections,expected=reason)
for key,addr,size,domain in [('end-cross',129,8,sections),('zero-length',120,0,sections),('start-cross',119,2,sections),('second-mapping',123,1,sections*2),('tail-overread',184,8,[('.rdata',120,64,4)])]:
    deny(key,n.backed,domain,addr,size,expected='backing')
n.require(n.backed([('.rdata',120,72,4)],184,8)==68,'independent backing')
for key,op,j,space,w,v in [('memory-field','COPY',0,'ram',4,40),('data-address','LOAD',1,'ram',4,40),('not-target','CBRANCH',1,'ram',4,40),('wrong-space','CBRANCH',0,'const',4,40),('noncrossing','CBRANCH',0,'ram',4,38),('direct-edge','CBRANCH',0,'ram',4,42)]:
    n.require(not n.is_label_overlap([7,'TAG',0,op,j,space,w,v],42),key)
    rejected[key]='not an overlapping direct label'
n.require(n.is_label_overlap([7,'TAG',0,'CBRANCH',0,'ram',4,40],42),'target-only width')
for key,data in [('held',n.HEADER+b'0x44ff10\tcancelCallback\t0x890070\t0x8a5018\t0x44fe20\t0044fe20-0044ff18\n'),('duplicate-selection',n.HEADER+n.PLAYER*2),('wrong-destination',n.HEADER+n.PLAYER.replace(b'0x43d3b0',b'0x43d430')),('CRLF',n.HEADER.replace(b'\n',b'\r\n')),('cut-range',n.HEADER+n.PLAYER.replace(b'0043d3b0',b'0043d430'))]:
    deny(key,n.selected,data,expected='noncanonical selection')
args=['names.py','--root','.', '--baseline','runs/sho-backward-methods-913311e/generated','--baseline-sha',n.W40,'--baseline-index-sha',n.SEALS[n.W40][0],'--baseline-catalog-sha',n.SEALS[n.W40][1],'--approved',str(R/'one.tsv'),'--approved-sha','0fcb09d9e4391f1089fb7ca1eb1fc44c3bc9010a53339459607cb3b8d816cfd4']
post=['--post','runs/sho-backward-methods-913311e/generated','--owners','runs/sho-backward-methods-913311e/export/functions.tsv','--owners-sha',n.W40_OWNERS]
for key,argv,reason in [('active-as-identity',args+post,'wrong post path'),('partial-post',args+post[:2],'incomplete'),('bad-manifest-digest',args[:-1]+['0'*64],'pin:'),('mixed-index',[n.SEALS[n.W38][0] if x==n.SEALS[n.W40][0] else x for x in args],'baseline seal tuple'),('wrong-predecessor',[{n.W40:n.W38,**dict(zip(n.SEALS[n.W40],n.SEALS[n.W38]))}.get(x,x) for x in args]+post,'incomplete')]:
    sys.argv=argv
    deny(key,n.main,expected=reason)
print(json.dumps({'author':'RvaNames','rejections':rejected,'count':len(rejected),'authority':'none'},indent=2))
