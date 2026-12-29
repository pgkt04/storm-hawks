"""Invented static byte/ledger fixtures for W33. No generated instruction is invoked."""
import importlib.util
import struct
import unittest
from pathlib import Path

path=Path(__file__).resolve().parents[1]/'tools/lift/check_narrow_link.py'
spec=importlib.util.spec_from_file_location('narrow_publication_check',path); link=importlib.util.module_from_spec(spec); spec.loader.exec_module(link)
old=link.sealed_reader(Path.cwd())


class ImageBytes:
    """A few labelled byte slices, never mapped executable."""
    def __init__(self): self.parts={}
    def data(self,at,size,section):
        for (start,tag),buf in self.parts.items():
            if tag==section and start<=at<=at+size<=start+len(buf): return bytes(buf[at-start:at-start+size])
        raise ValueError('out of fixture section')


def rel32(start,end): return struct.pack('<i',end-start)


def fixture():
    pc=0x810; r=link.View(pc,0x800,pc+6,link.SLOT,pc-4,0x24,pc+12,pc+17)
    home,end,table=0x1000,0x1200,0x2000; case,resume=home+0x80,home+0x80+21; default=home+0x180
    g=ImageBytes(); code=bytearray(512); g.parts[home,b'.text']=code
    prefix=bytes.fromhex('4883ec6848894c2458895424548b44245405')+struct.pack('<i',-0x800)+bytes.fromhex('89c148894c243083e8200f87')
    prefix+=rel32(home+len(prefix)+4,default)+bytes.fromhex('488b4c2430488d05'); prefix+=rel32(home+len(prefix)+4,table)+bytes.fromhex('48630c884801c8ffe0'); code[:len(prefix)]=prefix
    targets=[default]*33; targets[pc-0x800]=case; targets[r.resume-0x800]=resume; jt=bytearray().join(rel32(table,x) for x in targets); g.parts[table,b'.rdata']=jt
    ordinal=17; calltarget,push=0x1800,0x1900; load=bytes.fromhex('488b4c2458'); setup=load+b'\xba'+old.dword(pc)+b'\x41\xb8'+old.dword(ordinal); prefix=setup+b'\xe8'+rel32(case+len(setup)+5,calltarget); code[case-home:case-home+len(prefix)]=prefix
    push_setup=load+b'\xba'+old.dword(r.resume)+b'\x41\xb8'+old.dword(4); prefix=push_setup+b'\xe8'+rel32(resume+len(push_setup)+5,push); code[resume-home:resume-home+len(prefix)]=prefix
    return g,home,end,{old.CALL:calltarget,link.PUSH_EAX:push},r,(0x800,0x821,0x800,b'invented'),ordinal


def linked_fixture():
    pe,home,end,sy,r,block,ordn=fixture()
    name=b'narrow_detail::view(whole::Client&, whole::Frame&, std::__1::span<whole::narrow_detail::Rule const, 18446744073709551615ull>)'
    sy.update({link.RULES:0x4200,link.CALLEE:0x3400,name:0x3500,old.BODY:0x3000,old.CALLEE:0x3600,old.RULES:0x4100,
               old.MOVE:0x3700,old.PRECISION:0x3800,b'blocks':0x4500,b'edges':0x4600,block[3]:home})
    body=bytearray(0x200); pe.parts[0x3000,b'.text']=body
    p=bytes.fromhex('4881ec000100004c8984249000000048898c2480000000488994247800000044898c2470000000')
    sel=bytes.fromhex('8b84247000000083c0f089c148894c243083e8010f87'); d=0x3000+len(p)+len(sel)+4
    sel+=rel32(d,0x31d0)+bytes.fromhex('488b4c2430488d05'); t=0x3000+len(p)+len(sel)+4
    sel+=rel32(t,0x4300)+bytes.fromhex('48630c884801c8ffe0'); body[:len(p+sel)]=p+sel
    for at,target in ((0x3100,0x3600),(0x3140,0x3400)):
        s=bytes.fromhex('488b8c2480000000488d942450000000e8')+rel32(at+21,target)+b'\xe9'+rel32(at+26,0x3190); body[at-0x3000:at-0x3000+26]=s
    pe.parts[0x4300,b'.rdata']=bytearray(rel32(0x4300,0x3100)+rel32(0x4300,0x3140)); pe.parts[0x4200,b'.rdata']=struct.pack('<II',r.pc,r.delta)
    h=0x3400; span_ctor=0x3900
    b=bytearray.fromhex('4883ec6848894c24604889542458488b4424604889442428488b4424584889442430488d4c2440488d15'); b+=rel32(h+len(b)+4,0x4200); b+=b'\xe8'+rel32(h+len(b)+5,span_ctor)
    b+=bytes.fromhex('488b4c2428488b5424304c8d442440e8'); b+=rel32(h+len(b)+4,0x3500)+bytes.fromhex('904883c468c3'); pe.parts[h,b'.text']=b
    ctor=bytearray.fromhex('4883ec1048894c240848891424488b442408488b0c2448890848c74008010000004883c410c3'); pe.parts[span_ctor,b'.text']=ctor
    funcs=[(home,end),(0x3000,0x3200),(h,h+len(b)),(0x3500,0x3580),(span_ctor,span_ctor+len(ctor))]; pd=b''.join(struct.pack('<III',a,z,0) for a,z in funcs)
    pe.dd=0; pe.raw=bytes(24)+struct.pack('<II',0x5000,len(pd)); pe.sections={b'.text':(home,0x4000,0,0)}; pe.parts[0x5000,b'.pdata']=pd
    lm=b''.join(f'{v:08x} 00000000 0 whole::'.encode()+k+b'\n' for k,v in sy.items())+b'00004200 00000008 4 CMakeFiles/skyrace-offline.dir/a.obj:(.rdata$_ZN5whole13narrow_detail5rulesE)\n'
    return pe,lm,{'mutex_create':ordn-1,'narrow_view':ordn},{r.pc:r},([block],[block[0]],[])


class Publications(unittest.TestCase):
    def test_approval_is_canonical(self):
        row=b'0x810\t0x800\t0x816\t0x8a4354\tnarrow_view\t0x80c\t0x24\t0x81c\t0x821\n'; h=link.HEADER
        self.assertEqual(link.selection(h),{}); self.assertEqual(link.selection(h+row)[0x810].delta,0x24)
        for bad in (row+row,row[:-1],row.replace(b'0x24',b'0x024'),row.replace(b'0x81c',b'0x81b'),row.replace(b'0x24',b'0x23'),row.replace(b'0x821',b'0x824'),row.replace(b'\n',b'\r\n')):
            with self.subTest(bad=bad), self.assertRaises(ValueError): link.selection(h+bad)

    def test_catalog_does_not_authorize_itself(self):
        def catalog(d): return {'inputs':{'compiler':d}}
        base=catalog({'inherited':'anchor'}); key=link.W33+'/approved.tsv'
        link.compiler_delta(base,base,'trusted',False)
        with self.assertRaises(ValueError): link.compiler_delta(base,catalog({'inherited':'anchor',key:'trusted'}),'trusted',False)
        for inputs in ({'inherited':'edited',key:'trusted'}, {'inherited':'anchor',key:'self'}, {key:'trusted'}, {'inherited':'anchor'}, {'inherited':'anchor',key:'trusted','injected':'extra'}):
            with self.subTest(inputs=inputs),self.assertRaises(ValueError): link.compiler_delta(base,catalog(inputs),'trusted',True)

    def test_digest_does_not_establish_a_lifetime(self):
        r=fixture()[4]; link.issued_floor({})
        with self.assertRaisesRegex(ValueError,'lifetime floor'): link.issued_floor({r.pc:r})
    def test_native_case_does_not_accept_a_dead_stop_or_changed_owner(self):
        c=link.Change(0x810,0x800,6,4,'','import:unit','narrow_view','unit'); block=(0x800,0x827,0x800,b'fn_00000800(whole::Client&, unsigned int)')
        body=b'\nTransfer fn_00000800([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\ncase 0x810:\n// guest 0x810 size=6 ops=4 kind=stop\nreturn stop(0x810,"CALL","import:unit"); // []\ncase 0x816:\n'
        _,new=link.source_edit(body,c,block); self.assertIn(b'local_call(m,0x810,Service::narrow_view);',new)
        for bad in (body.replace(b'fn_00000800',b'fn_00000810'),body.replace(b'case 0x816',b'case 0x817'),body+body,body.replace(b'switch(pc) {\n',b'switch(pc) {\n}\n')):
            with self.subTest(bad=bad),self.assertRaises(ValueError): link.source_edit(bad,c,block)

    def test_entry_address_alone_does_not_identify_an_owner(self):
        head=b'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges'; rec=b'00000800\tinvented\t0\tUNIT\t8\t00000800-00000803;00000810-00000813'
        oldmap=head+b'\n'+rec+b'\n'; generated=head+b'\tinstructions\tops\tstops\n'+rec+b'\t2\t4\t0\n'; self.assertEqual(link.owner_identity(oldmap,generated),1)
        for changed in (generated.replace(b'810-00000813',b'814-00000817'),generated.replace(b'invented',b'other'),generated+rec+b'\t2\t4\t0\n'):
            with self.subTest(changed=changed),self.assertRaises(ValueError): link.owner_identity(oldmap,changed)
    def test_service_ledger_preserves_labels_and_order(self):
        raw=link.SERVICES+b'0x810\told_one\tOLD!one\n0x850\told_two\tOLD!two\n'; prior=link.ledger(raw)
        c=link.Change(0x820,0x800,6,4,'','import:unit','narrow_view','unit'); after,data=link.projected_services(prior,[c]); self.assertEqual(list(after),[0x810,0x820,0x850]); self.assertEqual(list(link.ledger(data)),list(after)); self.assertEqual(after[0x850],('old_two','OLD!two'))
        with self.assertRaises(ValueError): link.projected_services(prior,[c,c])
        with self.assertRaises(ValueError): link.ledger(raw+raw[len(link.SERVICES):])

    def test_source_rules_are_exact(self):
        r=fixture()[4]; selected={r.pc:r}; prefix='#pragma once\n#include "pcode_runtime.hpp"\nnamespace whole::narrow_detail { using pcode::u32; struct Rule {u32 pc,delta;}; '
        definition='inline constexpr Rule rules[] = {{0x810u,0x24u},}; }'; link.source_rules(old,prefix+definition,selected)
        link.source_rules(old,prefix+'inline constexpr std::array<Rule, 0> rules{}; }',{})
        for bad in (definition.replace('0x24u','0x20u'),definition.replace('0x810u','0x811u'),definition.replace('},};','},{0x900u,0u}};'),definition.replace('rules[]','shadow[]')):
            with self.subTest(bad=bad),self.assertRaises(ValueError): link.source_rules(old,prefix+bad,selected)

    def test_linked_table_requires_real_extent_and_receiver(self):
        pe=ImageBytes(); at=0x1000; r=fixture()[4]; selected={r.pc:r}; pe.parts[at,b'.rdata']=bytearray(struct.pack('<II',r.pc,r.delta)+b'\0'*8)
        def contribution(size): return f'{at:08x} {size:08x} 4 CMakeFiles/skyrace-offline.dir/abc.obj:(.rdata$_ZN5whole13narrow_detail5rulesE)\n'.encode()
        link.rule_object(pe,contribution(8),at,selected)
        for raw,address in ((contribution(16),at),(contribution(0),at),(contribution(8),at+8),(contribution(8)+contribution(16),at)):
            with self.subTest(raw=raw,address=address),self.assertRaises(ValueError): link.rule_object(pe,raw,address,selected)
        pe.parts[at,b'.rdata'][4:8]=old.dword(r.delta+4)
        with self.assertRaises(ValueError): link.rule_object(pe,contribution(8),at,selected)
        pe.parts[at,b'.rdata'][:8]=bytes(8); link.rule_object(pe,contribution(1),at,{})
        with self.assertRaises(ValueError): link.rule_object(pe,contribution(8),at,{})

    def test_compiled_switch_slot_resume_and_push_are_bound(self):
        pe,home,end,sy,r,block,ordinal=fixture(); result=link.bound_calls(old,pe,home,end,sy,r,block,ordinal)
        self.assertEqual(result['delta'],hex(r.delta)); self.assertEqual(result['case_rva'],'0x1080')
        for index,at,value in [('code',0x80+12,ordinal+1),('code',0x80+21+6,r.resume+1),('code',0x80+21+12,8),('table',(r.pc-0x800)*4,0x1095-0x2000),('table',0,0x1085-0x2000),('table',(r.resume-0x800)*4,0x1096-0x2000)]:
            pe,home,end,sy,r,block,ordinal=fixture(); section=pe.parts[home,b'.text'] if index=='code' else pe.parts[0x2000,b'.rdata']; struct.pack_into('<i',section,at,value)
            with self.subTest(index=index,at=at),self.assertRaises(ValueError): link.bound_calls(old,pe,home,end,sy,r,block,ordinal)

    def test_complete_invented_linked_range_and_selector(self):
        pe,lm,enum,chosen,tables=linked_fixture(); result=link.linked_views(old,pe,lm,enum,chosen,tables,True)
        self.assertEqual((result['rules_rva'],result['common_finish_rva']),('0x4200','0x3190'))
        self.assertEqual(result['selected']['0x810']['resume_rva'],'0x1095')
        for mutate in ('short span','wrong frame','aliased selector','wrong range','decoy ref','no publication'):
            pe,lm,enum,chosen,tables=linked_fixture()
            if mutate=='short span': pe.parts[0x3900,b'.text'][29]=0
            if mutate=='wrong frame': pe.parts[0x3000,b'.text'][0x140+12]=0x58
            if mutate=='aliased selector': pe.parts[0x4300,b'.rdata'][:4]=rel32(0x4300,0x3140)
            if mutate=='wrong range':
                b=pe.parts[0x3400,b'.text']; i=b.index(b'\x4c\x8d\x44\x24')+4; b[i]=0x38
            if mutate=='decoy ref':
                b=pe.parts[0x3400,b'.text']; i=b.index(b'\x48\x8d\x15')+3; b[i]^=8
            with self.subTest(mutate=mutate),self.assertRaises(ValueError): link.linked_views(old,pe,lm,enum,chosen,tables,mutate!='no publication')

    def test_inherited_matrix_receivers_may_not_swap(self):
        pe,other=ImageBytes(),ImageBytes(); at=0x1200; name='matrix_translation'; c=link.Change(0x840,0x800,5,3,'0x1000','call-thunk',name,'unit'); enum={name:43}
        maplines=b'00001200 00000000 0 whole::matrix_detail::rules\n00001400 00000000 0 whole::mutex_guest::rules\n00001500 00000000 0 whole::blocks\n00001600 00000000 0 whole::edges\n00001200 00000010 4 CMakeFiles/skyrace-offline.dir/x.obj:(.rdata$_ZN5whole13matrix_detail5rulesE)\n'
        deltas={c.pc:(32,64)}; pe.parts[at,b'.rdata']=struct.pack('<4I',c.pc,43,32,64); other.parts[at,b'.rdata']=pe.parts[at,b'.rdata']; self.assertEqual(link.matrix_rules(old,pe,maplines,other,maplines,enum,[c],deltas),1)
        for changed in [(c.pc,43,64,32),(c.pc,44,32,64),(c.pc+1,43,32,64)]:
            other.parts[at,b'.rdata']=struct.pack('<4I',*changed)
            with self.subTest(changed=changed),self.assertRaises(ValueError): link.matrix_rules(old,pe,maplines,other,maplines,enum,[c],deltas)
        pe.parts[at,b'.rdata']=other.parts[at,b'.rdata']=struct.pack('<4I',c.pc,43,64,32)
        with self.assertRaises(ValueError): link.matrix_rules(old,pe,maplines,other,maplines,enum,[c],deltas)


if __name__=='__main__': unittest.main()
