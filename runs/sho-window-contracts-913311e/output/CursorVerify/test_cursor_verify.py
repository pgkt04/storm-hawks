"""Deterministic invented fixtures only. No real client input or instruction evaluation."""
import copy
import json
import struct
import sys
from pathlib import Path

# Isolated mode omits the script directory. Only import the adjacent trusted checker.
sys.path.insert(0,str(Path(__file__).resolve().parent))
from verify_cursor import Image, Refused, cursor, linked_prefix, owner_join, typed_call, typed_push


def put(b, at, fmt, *values):
    struct.pack_into('<'+fmt,b,at,*values)


BASE, RVA, FILE, ID, LANG = 0x500000, 0x4200, 0x800, 44, 42
CENTRY, GENTRY, CURSOR, GROUP = 320,336,400,512


def resource_fixture():
    b=bytearray(768)
    def directory(at, children):
        put(b,at,'IIHHHH',0,0,0,0,0,len(children))
        for i,(ident,sub,target) in enumerate(children):
            put(b,at+16+8*i,'II',ident,(0x80000000 if sub else 0)|target)
    directory(0,[(1,True,64),(12,True,128)])
    directory(64,[(9,True,192)])
    directory(128,[(ID,True,256)])
    directory(192,[(LANG,False,CENTRY)])
    directory(256,[(LANG,False,GENTRY)])
    put(b,CENTRY,'IIII',RVA+CURSOR,92,65001,0)
    put(b,GENTRY,'IIII',RVA+GROUP,20,65001,0)
    # Invented 9x5 monochrome cursor. Only zero padding follows the header.
    put(b,CURSOR,'HHIiiHHIIiiII',8,4,40,9,10,1,1,0,20,0,0,2,2)
    put(b,GROUP,'HHHHHHHIH',0,2,1,9,10,1,1,92,9)
    return b


def pe_fixture():
    b=bytearray(0x700);b[:2]=b'MZ';put(b,60,'I',0x80);b[0x80:0x84]=b'PE\0\0'
    put(b,0x84,'HH12xH',0x14c,2,224); opt=0x98
    put(b,opt,'H',0x10b);put(b,opt+28,'I',BASE);put(b,opt+56,'II',0x3000,0x200);put(b,opt+92,'I',16)
    put(b,opt+224,'8sIIII12xI',b'.rdata',0x100,0x1000,0x180,0x200,0x40000040)
    put(b,opt+264,'8sIIII12xI',b'.rsrc',0x240,0x2000,0x200,0x400,0x40000040)
    return b


def main():
    rejected=[]
    def reject(name,fn):
        try: fn()
        except Refused: rejected.append(name)
        else: raise AssertionError('invalid fixture accepted: '+name)
    def parse(b,ident=ID):return cursor(b,RVA,FILE,BASE,ident)
    b=resource_fixture();r=parse(b)
    assert r['geometry']['height']==5 and r['parts']['xor']['size']==20
    assert int(r['parts']['xor']['va'],0)==BASE+RVA+CURSOR+52
    assert int(r['parts']['and']['end_va'],0)==BASE+RVA+CURSOR+92
    assert r['group']['path']==(12,ID,LANG) and r['cursor']['path']==(1,9,LANG)
    reject('wrong-group-id',lambda:parse(b,ID+1))
    reject('wrapped-PE32-resource-VA',lambda:cursor(b,0xfffffe00,FILE,BASE,ID))
    # A distinct group/entry/payload can nevertheless reference the same child.
    shared=bytearray(b);put(shared,128+14,'H',2);put(shared,128+24,'II',ID+1,0x80000120)
    put(shared,288+14,'H',1);put(shared,288+16,'II',LANG,352)
    put(shared,352,'IIII',RVA+544,20,65001,0);shared[544:564]=b[GROUP:GROUP+20]
    reject('same-child-other-group',lambda:parse(shared))
    def patch(name,off,fmt,value):
        v=bytearray(b);put(v,off,fmt,value);reject(name,lambda:parse(v))
    for case in [
        ('named-directory',12,'H',1),('excess-directory-count',14,'H',4097),
        ('directory-duplicate-keys',24,'I',1),('directory-early-leaf',20,'I',64),
        ('directory-too-deep',276,'I',0x80000000|GENTRY),('unaligned-directory',20,'I',0x80000041),
        ('directory-cycle',20,'I',0x80000000),('directory-alias',28,'I',0x80000040),
        ('leaf-aliases-entry',CENTRY,'I',RVA+CENTRY),('leaf-aliases-other-payload',CENTRY,'I',RVA+GROUP-5),
        ('leaf-before-directory',CENTRY,'I',RVA-1),('leaf-end-escape',CENTRY,'I',RVA+677),
        ('empty-leaf',CENTRY+4,'I',0),('reserved-data-entry',GENTRY+12,'I',1),
        ('truncated-raw-group',GENTRY+4,'I',18),('group-count',GROUP+4,'H',2),
        ('group-type',GROUP+2,'H',1),('group-reserved',GROUP,'H',1),
        ('wrong-language',272,'I',LANG+1),('child-not-selected',GROUP+18,'H',8),
        ('group-length-not-child-length',GROUP+14,'I',90),('width-disagreement',GROUP+6,'H',8),
        ('combined-height-disagreement',GROUP+8,'H',5),('planecount-disagreement',GROUP+10,'H',2),
        ('invalid-hotspot-x',CURSOR,'H',9),('invalid-hotspot-y',CURSOR+2,'H',5),
        ('non-info-header',CURSOR+4,'I',108),('compressed-dib',CURSOR+20,'I',1),
        ('invalid-xor-length',CURSOR+24,'I',40),('palette-overflow',CURSOR+36,'I',3),
        ('palette-importance',CURSOR+40,'I',3),('negative-width',CURSOR+8,'i',-9)]:
        patch(*case)
    for name,off_group,off_dib,fmt,value in [('odd-combined-height',8,12,'i',9),('invalid-planes',10,16,'H',2),
                                                ('outside-profile-depth',12,18,'H',8),('overlarge-dimension',6,8,'i',1025)]:
        v=bytearray(b);put(v,GROUP+off_group,'H',value);put(v,CURSOR+off_dib,fmt,value)
        reject(name,lambda:parse(v))
    for name,size in [('short-and-plane',91),('extra-payload',93)]:
        v=bytearray(b);put(v,CENTRY+4,'I',size);put(v,GROUP+14,'I',size);reject(name,lambda:parse(v))
    for name,langdir,new_entry,old,off,size in [('ambiguous-group-language',256,352,GROUP,544,20),
                                                  ('ambiguous-child-language',192,368,CURSOR,608,92)]:
        v=bytearray(b);put(v,langdir+14,'H',2);put(v,langdir+24,'II',LANG+1,new_entry)
        put(v,new_entry,'IIII',RVA+off,size,65001,0);v[off:off+size]=b[old:old+size]
        reject(name,lambda:parse(v))
    # Accept an implicit default two-entry palette and optional BI_RGB image size 0.
    v=bytearray(b);put(v,CURSOR+36,'I',0);put(v,CURSOR+24,'I',0)
    assert parse(v)['parts']==r['parts']
    p=pe_fixture();pe=Image(p,True);assert len(pe.at(0x21fc,4,b'.rsrc')[1])==4
    reject('raw-alignment-tail',lambda:pe.at(0x10ff,2))
    reject('virtual-zero-tail',lambda:pe.at(0x21ff,2))
    reject('outside-section',lambda:pe.at(0x1800,1))
    reject('wrong-named-section',lambda:pe.at(0x2000,8,b'.rdata'))
    for name,at,value in [('physical-alias',0x98+264+20,0x300),('virtual-alias',0x98+264+12,0x1080),
                          ('raw-header-alias',0x98+264+20,0x1f0),('raw-file-escape',0x98+264+20,0x680)]:
        v=bytearray(p);put(v,at,'I',value);reject(name,lambda:Image(v,True))
    pre=b'abc\x00\x00';lit=b'abc\x00';bind=0x123450
    linked_prefix(pre,lit,1,bind,bind)
    for name,init,encoded,rights,ptr in [('linked-writeable',pre,lit,3,bind),('linked-symbol-mismatch',pre,lit,1,bind+1),
                                          ('linked-wrong-prefix',pre,b'aBc\x00',1,bind),('linked-nonzero-tail',b'abc\x01',lit,1,bind),
                                          ('linked-overrun',pre,b'abcdef\x00',1,bind),('linked-literal-terminator',pre,b'abcZ',1,bind),
                                          ('linked-empty-prefix',pre,b'\x00',1,bind)]:
        reject(name,lambda:linked_prefix(init,encoded,rights,ptr,bind))
    # Invented selector and call metadata. Structural comparisons only.
    pc=0x12340;slot=0x58104;t=['unique',80,4];sp=['register',16,4];ram=['space','ram',0]
    ops=[['COPY',t,[['ram',slot,4]]],['INT_SUB',sp,[sp,['const',4,4]]],
         ['STORE',None,[ram,sp,['const',pc+6,4]]],['CALLIND',None,[t]]]
    typed_call(ops,[8],pc,slot,6,True)
    id_push=[['COPY',t,[['const',44,4]]],ops[1],['STORE',None,[ram,sp,t]]]
    typed_push(id_push,[8],['const',44,4])
    reject('swapped-instance-and-name-arguments',lambda:typed_push(id_push,[8],['register',12,4]))
    reject('wrong-integer-resource-operand',lambda:typed_push(id_push,[8],['const',45,4]))
    reject('non-DWORD-argument',lambda:typed_push(id_push,[8],['const',44,2]))
    reject('push-selector-width',lambda:typed_push(id_push,[4],['const',44,4]))
    owner=0x12200;instruction=[pc,6,'CALL',ops]
    site={'va':hex(pc),'size':'6','ops':'4','mnemonic':'CALL','owner':hex(owner)}
    owner_join(pc,owner,[owner],instruction,site)
    reject('owner-overlap',lambda:owner_join(pc,owner,[owner,owner+4],instruction,site))
    reject('W18-wrong-owner',lambda:owner_join(pc,owner,[owner],instruction,{**site,'owner':hex(owner+4)}))
    reject('W18-moved-instruction',lambda:owner_join(pc,owner,[owner],instruction,{**site,'va':hex(pc+1)}))
    reject('W18-length-mismatch',lambda:owner_join(pc,owner,[owner],instruction,{**site,'size':'5'}))
    reject('near-call-encoding-length',lambda:typed_call(ops,[8],pc,slot,5,True))
    reject('missing-selector',lambda:typed_call(ops,[],pc,slot,6,True))
    reject('wrong-selector-width',lambda:typed_call(ops,[4],pc,slot,6,True))
    reject('extra-selector',lambda:typed_call(ops,[8,8],pc,slot,6,True))
    for name,i,op in [('different-iat-slot',0,['COPY',t,[['ram',slot+4,4]]]),
                       ('narrow-target',0,['COPY',t,[['ram',slot,2]]]),('return-is-not-continuation',2,['STORE',None,[ram,sp,['const',pc+5,4]]]),
                       ('wrong-stack-width',1,['INT_SUB',sp,[sp,['const',8,4]]]),('wrong-stack-address',2,['STORE',None,[ram,['register',20,4],['const',pc+6,4]]]),
                       ('different-return-width',2,['STORE',None,[ram,sp,['const',pc+6,2]]]),
                       ('indirect-use-redefined',3,['CALLIND',None,[['unique',84,4]]]),('call-via-unchecked-register',3,['CALLIND',None,[['register',0,4]]])]:
        v=copy.deepcopy(ops);v[i]=op;reject(name,lambda:typed_call(v,[8],pc,slot,6,True))
    print(json.dumps({'scope':'original synthetic fixtures; metadata comparisons only','rejected':len(rejected),'controls':rejected}, indent=2))


if __name__=='__main__':
    main()
