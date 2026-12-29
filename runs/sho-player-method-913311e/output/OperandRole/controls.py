"""Independent adverse controls: invented data records, plus negative CLI packets only."""
import hashlib
import json
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0,str(HERE))
import assay
import supplement


rejected = {}

def refuse(name, fn, *args):
    try:
        fn(*args)
    except ValueError as error:
        rejected[name] = str(error)
        return
    raise AssertionError('accepted '+name)


# These are invented records. They are only compared for syntactic consistency.
label = {i:'invented.body' for i in range(30,50)}
label[50]='invented.pad'
label[99]='cell.99'
assay.need(assay.typed_role(label,30,41,'CBRANCH',False,0,'ram',4,2,{})=='internal-edge','local')
for name,source,target,op,out,k,space,w in (
        ('exterior',29,41,'CBRANCH',False,0,'ram',4),('pad',31,50,'BRANCH',False,0,'ram',4),
        ('cell',30,99,'COPY',False,0,'const',4),('altered width',30,41,'CBRANCH',False,0,'ram',2),
        ('written node',30,41,'CBRANCH',True,0,'ram',4),('non-address type',31,41,'BRANCH',False,0,'const',4),
        ('storage',30,41,'COPY',False,0,'ram',4),('incorrect stored coordinate',31,35,'STORE',False,2,'const',4),
        ('branch condition',30,41,'CBRANCH',False,1,'ram',4),('foreign installer',30,101,'COPY',False,0,'const',4)):
    refuse(name,assay.typed_role,label,source,target,op,out,k,space,w,2,{101:28})
for op,pos,n,dest,kind in [('COPY',0,4,39,'branch'),('CBRANCH',1,4,39,'branch'),('CBRANCH',0,2,39,'branch'),
                            ('CBRANCH',0,4,42,'branch'),('CBRANCH',0,4,39,'stop')]:
    refuse('lower boundary '+str((op,pos,n,dest,kind)),supplement.compare,24,op,pos,n,39,dest,kind)

# No real image or exported row is used as a mutation seed.
b = b'\x00\x11\x22\x33\x44\x55'
assay.need(list(assay.raw_hits(b,{0x44332211,0x55443322}))==[(1,0x44332211),(2,0x55443322)],'unaligned overlaps and final byte')
encoded = bytes.fromhex('e804000000')
records = [['INT_SUB',['register',16,4],[['register',16,4],['const',4,4]]],
           ['STORE',None,[['space','ram',0],['register',16,4],['const',25,4]]],
           ['CALL',None,[['ram',29,4]]]]
assay.listed_call(20,5,'CALL',records,encoded,29)
refuse('wrong target',assay.listed_call,20,5,'CALL',records,encoded,30)
refuse('missing high field byte',assay.listed_call,20,5,'CALL',records,encoded[:4],29)
refuse('extra op',assay.listed_call,20,5,'CALL',records+[records[-1]],encoded,29)
refuse('unknown indirect',assay.listed_call,20,5,'CALL',records[:2]+[['CALLIND',None,[['register',12,4]]]],encoded,29)
refuse('wrong address space',assay.listed_call,20,5,'CALL',records[:2]+[['CALL',None,[['const',29,4]]]],encoded,29)
refuse('duplicate rows',assay.selected,assay.HEADER+assay.PLAYER*2)
refuse('CRLF packet',assay.selected,assay.HEADER.replace(b'\n',b'\r\n'))
refuse('lower body as entry',assay.selected,assay.HEADER+assay.PLAYER.replace(b'0x43d430',b'0x43d3b0'))


def cli(packet,sha,baseline,index,catalog,sites,post):
    argv = sys.argv
    try:
        sys.argv = ['assay.py','--root','.','--approved',str(HERE/packet),'--approved-sha',sha,
                    '--baseline',baseline,'--baseline-index-sha',index,'--baseline-catalog-sha',catalog,
                    '--baseline-sha',sites,*post]
        assay.main()
    finally:
        sys.argv=argv


base40 = ['runs/sho-backward-methods-913311e/generated','83192b725c8da3ad34465d1c73b8f8bd74b31e4dbbd6be28651b13cd9639a356',
          '096d298668de0944f70db195a4cac88372b27d1c7bae4914fd059645b38e3b66','b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d']
base38 = ['runs/sho-string-sentinels-913311e/generated','808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5',
          '6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64','8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26']
proposed = '0fcb09d9e4391f1089fb7ca1eb1fc44c3bc9010a53339459607cb3b8d816cfd4'
empty = '050faa6412d5ed7b9978a64aef6a9aaa7f99b09903ff377addc6a7779ed309f2'
held = assay.HEADER+b'0x44ff10\tcancelCallback\t0x890070\t0x8a5018\t0x44fe20\t0044fe20-0044ff18\n'
post = ['--post',base40[0],'--owners','runs/sho-backward-methods-913311e/export/functions.tsv','--owners-sha',assay.W40]
refuse('held only',cli,'held.tsv',hashlib.sha256(held).hexdigest(),*base40,[])
assay.need(rejected['held only'].startswith('proposal must'),'held reject reason')
refuse('wrong proposal seal',cli,'proposed.tsv',empty,*base40,[])
refuse('W38 post',cli,'proposed.tsv',proposed,*base38,post)
refuse('selected as old post',cli,'proposed.tsv',proposed,*base40,post)
refuse('partial post',cli,'proposed.tsv',proposed,*base40,post[:2])
refuse('changed identity path',cli,'empty.tsv',empty,*base40,['--post',base38[0],*post[2:]])
print(json.dumps(dict(rejected=rejected,count=len(rejected),authority=False),sort_keys=True,indent=2))
