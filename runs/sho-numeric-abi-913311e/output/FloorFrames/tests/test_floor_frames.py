"""Invented static records only: no program operation or floating-point computation."""
from copy import deepcopy
from dataclasses import replace
from pathlib import Path
import sys
import unittest

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools/lift'))
import check_floor_frames as check


A = 0x510100
ESP = ['register',16,4]
RAM = ['space','ram',0]
Q = ['unique',43520,8]
BAD = check.Refused


def fake(pc,form,raw,nops,**kw):
    return check.Site(pc,len(raw),nops,kw.get('owner',A),form,kw.get('kind','native'),kw.get('target',0),kw.get('reason',''))


def qstore(pc):
    return [pc,3,'FSTP',[
        ['COPY',['register',4268,4],[['const',pc,4]]],
        ['FLOAT2FLOAT',Q,[['register',4352,10]]],
        ['STORE',None,[RAM,ESP,Q]],
        *(['COPY',['register',4352+16*i,10],[['register',4368+16*i,10]]] for i in range(7))]]


def fake_call(pc,ceil):
    if ceil:
        raw=b'\xff\x15'+check.CEIL.to_bytes(4,'little')
        reason,target='import:MSVCR80.dll!ceil',0
    else:
        raw=b'\xe8'+(check.THUNK-pc-5).to_bytes(4,'little',signed=True)
        reason,target='call-thunk',check.THUNK
    ptr=['unique',388864,4]
    ops=[['INT_SUB',ESP,[ESP,['const',4,4]]],['STORE',None,[RAM,ESP,['const',pc+len(raw),4]]]]
    if ceil:
        ops.insert(0,['COPY',ptr,[['ram',check.CEIL,4]]]);ops.append(['CALLIND',None,[ptr]])
    else:
        ops.append(['CALL',None,[['ram',check.THUNK,4]]])
    return fake(pc,'CALL',raw,len(ops),kind='stop',target=target,reason=reason),raw,[pc,len(raw),'CALL',ops]


class FloorFrames(unittest.TestCase):
    def test_argument_must_be_full_m64real_converted_from_st0_at_esp(self):
        pc=A+9; raw=bytes.fromhex('dd1c24'); s=fake(pc,'FSTP',raw,10)
        typed=qstore(pc)
        check.match(s,raw,typed,b'\x04')
        for wrong in ('d91c24','dd1c20','dd5c2404','dd1424'):
            with self.subTest(wrong=wrong), self.assertRaises(BAD):
                check.match(s,bytes.fromhex(wrong),typed,b'\x04')
        for i,node in ((0,['COPY',['register',4268,4],[['const',pc+1,4]]]),
                       (1,['FLOAT2FLOAT',Q,[['register',4368,10]]]),
                       (2,['STORE',None,[RAM,['register',0,4],Q]]),
                       (2,['STORE',None,[RAM,ESP,['unique',43520,4]]]),
                       (-1,['COPY',['register',4448,10],[['register',4352,10]]])):
            damaged=deepcopy(typed);damaged[3][i]=node
            with self.subTest(node=node), self.assertRaises(BAD):check.match(s,raw,damaged,b'\x04')
        for w in (b'',b'\x08',b'\x04\x04'):
            with self.subTest(w=w), self.assertRaises(BAD):check.match(s,raw,typed,w)
        partial=deepcopy(typed);partial[3].pop()
        with self.assertRaises(BAD):check.match(replace(s,ops=9),raw,partial,b'\x04')

    def test_e8_and_ff15_bind_both_control_and_own_pushed_resume(self):
        for ceil in (False,True):
            site,raw,typed=fake_call(A+12,ceil)
            check.match(site,raw,typed,b'\x08')
            altered=raw[:-1]+bytes([raw[-1]^1]); pc=site.pc
            with self.assertRaises(BAD):check.match(site,altered,typed,b'\x08')
            with self.assertRaises(BAD):check.match(site,raw,typed,b'\x04')
            with self.assertRaises(BAD):check.match(replace(site,target=site.target^1),raw,typed,b'\x08')
            for pos,replacement in ((-2,['STORE',None,[RAM,ESP,['const',pc+site.size+1,4]]]),
                                    (-2,['STORE',None,[RAM,ESP,['const',pc+site.size,8]]]),
                                    (-1,['CALLIND',None,[['ram',check.FLOOR,4]]])):
                changed=deepcopy(typed);changed[3][pos]=replacement
                with self.subTest(ceil=ceil,pos=pos,replacement=replacement),self.assertRaises(BAD):
                    check.match(site,raw,changed,b'\x08')
            extra=deepcopy(typed);extra[3].append(['COPY',['register',0,4],[['const',0,4]]])
            with self.assertRaises(BAD):check.match(replace(site,ops=site.ops+1),raw,extra,b'\x08')
        jump=bytes.fromhex('ff25')+check.FLOOR.to_bytes(4,'little')
        rec=[check.THUNK,6,'JMP',[['BRANCHIND',None,[['ram',check.FLOOR,4]]]]]
        thunk=fake(check.THUNK,'JMP',jump,1,kind='stop')
        check.match(thunk,jump,rec,b'')
        with self.assertRaises(BAD):check.match(thunk,jump[:-4]+check.CEIL.to_bytes(4,'little'),rec,b'')

    def test_st0_first_use_and_clean_nonvolatile_address(self):
        # FMUL ST(0),real32 [EDI+34h]. The graph may neither read ST(1)
        # instead nor omit the input conversion even though the mnemonic agrees.
        pc=A+0x30; raw=bytes.fromhex('d84f34'); t=['unique',26112,4]; m=['unique',43264,4]; f=['unique',726272,10]; st=['register',4352,10]
        typed=[pc,3,'FMUL',[
            ['INT_ADD',t,[['register',28,4],['const',0x34,4]]],
            ['COPY',['register',4268,4],[['const',pc,4]]],['LOAD',m,[RAM,t]],
            ['FLOAT2FLOAT',f,[m]],['FLOAT_MULT',st,[st,f]]]]
        site=fake(pc,'FMUL',raw,5)
        check.match(site,raw,typed,b'\x04')
        for raw2 in ('d84b34','d84734','d86734','d84f35','dc4f34','d80e'):
            with self.subTest(raw=raw2),self.assertRaises(BAD):check.match(site,bytes.fromhex(raw2),typed,b'\x04')
        wrong=deepcopy(typed);wrong[3][-1][2][0][1]=4368
        with self.assertRaises(BAD):check.match(site,raw,wrong,b'\x04')
        with self.assertRaises(BAD):check.graph(pc,bytes.fromhex('d84c2404'),'FMUL')
        # No live-through reads: imported CALL may destroy all XMM state.
        for raw2,name in (('0f57ea','XORPS'),('f30f11462c','MOVSS'),('f30f10402c','MOVSS')):
            with self.subTest(raw=raw2),self.assertRaises(BAD):check.graph(pc,bytes.fromhex(raw2),name)

    def test_no_dropped_partial_or_unowned_frame_operations(self):
        reserve=bytes.fromhex('83ec08'); producer=bytes.fromhex('dd1c24'); consume=bytes.fromhex('d84f34'); clean=bytes.fromhex('83c408')
        site,c,_=fake_call(A+6,False)
        triples=[(A,'SUB',reserve,9),(A+3,'FSTP',producer,10),
                 (site.end,'FMUL',consume,5),(site.end+3,'ADD',clean,9)]
        raw={pc:b for pc,_,b,_ in triples}; raw[site.pc]=c
        rows=sorted([site,*(fake(pc,m,b,n) for pc,m,b,n in triples)],key=lambda r:r.pc)
        self.assertEqual([r.pc for r in check.extent(rows,site,lambda r:raw[r.pc])],
                         [A,A+3,A+6,A+11,A+14])
        for i,field,value in ((0,'kind','branch'),(1,'owner',0),(1,'kind','stop'),(1,'size',2),
                              (3,'form','FLD'),(3,'kind','service'),(4,'reason','offline:gate')):
            changed=rows[:];changed[i]=replace(changed[i],**{field:value})
            with self.subTest(i=i,field=field),self.assertRaises(BAD):check.extent(changed,site,lambda r:raw[r.pc])
        for loc,alt in ((A,b'\x83\xec\x04'),(A+3,b'\xdd\x5c\x24\x04'),(site.end+3,b'\x83\xc4\x10')):
            with self.subTest(loc=loc),self.assertRaises(BAD):check.extent(rows,site,lambda r:alt if r.pc==loc else raw[r.pc])

    def test_reachability_never_invents_a_return_or_crosses_a_stop(self):
        dst=A+8; je=b'\x74\x06'
        first=fake(A,'JZ',je,1,kind='branch',target=dst)
        last=fake(dst,'SUB',b'\x83\xec\x08',9)
        raw=lambda r:je if r.pc==A else b''
        self.assertEqual(check.owner_path(A,dst,[first,last],raw),(A,dst))
        for start in (replace(first,kind='call'),replace(first,kind='service'),
                      replace(first,kind='stop'),replace(first,target=dst+1),replace(first,owner=A+1)):
            with self.subTest(start=start),self.assertRaises(BAD):check.owner_path(A,dst,[start,last],raw)
        self.assertEqual(check.static_rel(A,b'\x0f\x85\xf9\xff\xff\xff'),A-1)
        self.assertEqual(check.static_rel(A,b'\x66\xe9\xfc\xff'),A&65535)
        self.assertIsNone(check.static_rel(A,b'\xff\xe0'))
        self.assertFalse(check.contained([(A,A+4,A),(A+4,A+9,A)],A,A+8,A))
        self.assertFalse(check.contained([(A,A+9,A),(A+6,A+7,A+6)],A,A+8,A))

    def test_only_the_own_return_store_or_own_fip_can_name_an_interior(self):
        c,_,row=fake_call(A+8,False)
        self.assertFalse(check.foreign_operand(c.pc,row,c.end,c.pc))
        self.assertTrue(check.foreign_operand(c.pc,row,c.end,c.pc+1))
        changed=deepcopy(row);changed[3].insert(0,['COPY',['register',0,4],[['const',c.end,4]]])
        self.assertTrue(check.foreign_operand(c.pc,changed,c.end,c.pc))
        fip=qstore(A+2)
        self.assertFalse(check.foreign_operand(A+2,fip,A+2,c.pc))
        self.assertTrue(check.foreign_operand(A+3,fip,A+2,c.pc))
        branch=[A+0x80,5,'JMP',[['BRANCH',None,[['ram',A+4,4]]]]]
        self.assertTrue(check.foreign_operand(A+0x80,branch,A+4,c.pc))

    def test_successor_roles_cannot_hide_changed_owner_or_control(self):
        old=b'0x512311\t2\t3\t0x512300\tFADD\tstop\t\tinstruction:FADD'.split(b'\t')
        new=old.copy(); new[5]=b'native';new[7]=b''
        check.unchanged_controls(old,new)
        for ix,val in ((1,b'3'),(2,b'4'),(3,b'0x512000'),(4,b'FSUB'),(5,b'branch'),(6,b'0xdead'),(7,b'x')):
            bad=new.copy();bad[ix]=val
            with self.subTest(ix=ix),self.assertRaises(BAD):check.unchanged_controls(old,bad)
        for op in (b'JMP',b'CALL',b'RET'):
            a,b=old.copy(),new.copy();a[4]=b[4]=op
            with self.subTest(op=op),self.assertRaises(BAD):check.unchanged_controls(a,b)
        a,b=old.copy(),new.copy();a[4]=b[4]=b'CALL';b[5]=b'service'
        a[7]=b'import:TEST.dll!synthetic_provider'
        check.unchanged_controls(a,b)
        for reason in (b'offline:crt.constructor_dispatch',b'call-offline-boundary',b'not-near-direct-call',
                       b'call-unowned-resume',b'indirect-or-local-branch'):
            a[7]=reason
            with self.subTest(reason=reason),self.assertRaises(BAD):check.unchanged_controls(a,b)

    def test_extra_stop_cannot_hide_after_an_exact_generated_operation(self):
        row=fake(A,'SUB',b'\x83\xec\x08',9)
        marker=b'// guest 0x510100 size=3 ops=9 kind=native'
        statement=b'op_SUB_0000000000000001(m,0x510100,0x8u);'
        prefix=b'\ncase 0x510100:\n'+marker+b'\n'+statement+b'\n'
        next_case=b'case 0x510103:\n'
        self.assertEqual(check.case_record(prefix+next_case,row),(marker,statement))
        for changed in (prefix+b'return stop(0x510103,"test","unexpected");\n'+next_case,
                        prefix+b'case 0x510104:\n',prefix+next_case+prefix+next_case):
            with self.subTest(changed=changed),self.assertRaises(BAD):check.case_record(changed,row)

    def test_selection_rejects_relabelling_split_fields_and_duplicate_pc(self):
        rounding=('0x510108','0x510100','0x51010d','0x69521e','0x8a45f8','floor_value')
        other=('0x510220','0x510200','0x510226','','0x8a4284','limits_max')
        known={int(rounding[0],16):rounding};foreign={int(other[0],16):other}
        pack=lambda rows:check.tsv(check.CANDIDATE,rows)
        self.assertEqual(check.selection(pack([rounding,other]),known,foreign),1)
        self.assertEqual(check.selection(pack([other]),known,foreign),0)
        for data in (pack([rounding,rounding]),pack([other,rounding]),pack([rounding])[:-1],
                     pack([rounding]).replace(b'\n',b'\r\n'),pack([rounding]).replace(b'0x510100',b'0x0510100'),
                     pack([rounding[:2]+('0x51010e',)+rounding[3:]]),
                     pack([other[:1]+('0x510100',)+other[2:]]),pack([rounding[:3]+other[3:]]),
                     pack([rounding[:-1]+('ceil_value',)])):
            with self.subTest(data=data),self.assertRaises(BAD):check.selection(data,known,foreign)


if __name__=='__main__':
    unittest.main()
