#include "machine.hpp"
namespace pcode::integer {
Transfer fn_7700b0(Machine& m,u32 pc){
switch(pc){
case 0x7700b0:goto L7700b0;
case 0x7700dd:goto L7700dd;
case 0x77010f:goto L77010f;
case 0x77012a:goto L77012a;
case 0x770151:goto L770151;
case 0x770170:goto L770170;
case 0x770184:goto L770184;
case 0x7701a5:goto L7701a5;
case 0x7701c4:goto L7701c4;
case 0x7701f1:goto L7701f1;
case 0x77020e:goto L77020e;
default: throw Fault{Stop::unknown_pc,pc};
}
L7700b0:
// guest 0x7700b0
{
Step s(m,0x7700b0,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7700b1
{
Step s(m,0x7700b1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x7700b5
{
Step s(m,0x7700b5,4);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),2);
s.put(0,4,zext(t0,16,32));
s.retire();
}
// guest 0x7700b9
{
Step s(m,0x7700b9,4);
s.set_flag(512,less(s.reg(0,2),0x148u,16));
s.set_flag(516,((s.reg(0,2)^0x148u^(s.reg(0,2)-0x148u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,2),0x148u,16));
[[maybe_unused]] const Word t2=sub(s.reg(0,2),0x148u,16);
s.set_flag(519,sless(t2,0x0u,16));
s.set_flag(518,equal(t2,0x0u,16));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,16);
[[maybe_unused]] const Word t6=popcount(t5,16);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7700bd
{
Step s(m,0x7700bd,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7700be
{
Step s(m,0x7700be,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7700c1
{
Step s(m,0x7700c1,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7700e2;
}
// guest 0x7700c3
{
Step s(m,0x7700c3,6);
s.put(4,4,s.load(0xa6e628u,4));
s.retire();
}
// guest 0x7700c9
{
Step s(m,0x7700c9,3);
s.put(0,4,sext(s.reg(0,2),16,32));
s.retire();
}
// guest 0x7700cc
{
Step s(m,0x7700cc,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7700cd
{
Step s(m,0x7700cd,5);
[[maybe_unused]] const Word t0=0x148u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7700d2
{
Step s(m,0x7700d2,5);
[[maybe_unused]] const Word t0=0x980590u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7700d7
{
Step s(m,0x7700d7,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7700d8
{
Step s(m,0x7700d8,5);
return s.call(0x7700b0,0x6e15d0,0x7700dd);
}
L7700dd:
// guest 0x7700dd
{
Step s(m,0x7700dd,3);
s.set_flag(512,carry(s.reg(16,4),0x10u,32));
s.set_flag(516,((s.reg(16,4)^0x10u^(s.reg(16,4)+0x10u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x10u,32));
s.put(16,4,add(s.reg(16,4),0x10u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7700e0
{
Step s(m,0x7700e0,2);
s.retire();
goto L7700f1;
}
L7700e2:
// guest 0x7700e2
{
Step s(m,0x7700e2,3);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.set_flag(512,less(t0,0x4u,32));
s.set_flag(516,((t0^0x4u^(t0-0x4u))>>4)&1);
s.set_flag(523,sborrow(t0,0x4u,32));
[[maybe_unused]] const Word t3=sub(t0,0x4u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7700e5
{
Step s(m,0x7700e5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L770117;
}
// guest 0x7700e7
{
Step s(m,0x7700e7,3);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.set_flag(512,less(t0,0x6u,32));
s.set_flag(516,((t0^0x6u^(t0-0x6u))>>4)&1);
s.set_flag(523,sborrow(t0,0x6u,32));
[[maybe_unused]] const Word t3=sub(t0,0x6u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7700ea
{
Step s(m,0x7700ea,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L770117;
}
// guest 0x7700ec
{
Step s(m,0x7700ec,3);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.set_flag(512,less(t0,0x7u,32));
s.set_flag(516,((t0^0x7u^(t0-0x7u))>>4)&1);
s.set_flag(523,sborrow(t0,0x7u,32));
[[maybe_unused]] const Word t3=sub(t0,0x7u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7700ef
{
Step s(m,0x7700ef,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L770117;
}
L7700f1:
// guest 0x7700f1
{
Step s(m,0x7700f1,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(24,4,bit_xor(s.reg(24,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7700f3
{
Step s(m,0x7700f3,4);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x4u,32));
s.set_flag(516,((t2^0x4u^(t2-0x4u))>>4)&1);
s.set_flag(523,sborrow(t2,0x4u,32));
[[maybe_unused]] const Word t5=sub(t2,0x4u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x7700f7
{
Step s(m,0x7700f7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L770112;
}
// guest 0x7700f9
{
Step s(m,0x7700f9,6);
s.put(4,4,s.load(0xa6e628u,4));
s.retire();
}
// guest 0x7700ff
{
Step s(m,0x7700ff,5);
[[maybe_unused]] const Word t0=0x8d1474u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x770104
{
Step s(m,0x770104,5);
[[maybe_unused]] const Word t0=0x9805b0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x770109
{
Step s(m,0x770109,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77010a
{
Step s(m,0x77010a,5);
return s.call(0x7700b0,0x6e15d0,0x77010f);
}
L77010f:
// guest 0x77010f
{
Step s(m,0x77010f,3);
s.set_flag(512,carry(s.reg(16,4),0xcu,32));
s.set_flag(516,((s.reg(16,4)^0xcu^(s.reg(16,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0xcu,32));
s.put(16,4,add(s.reg(16,4),0xcu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L770112:
// guest 0x770112
{
Step s(m,0x770112,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x770114
{
Step s(m,0x770114,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x770115
{
Step s(m,0x770115,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x770116
{
Step s(m,0x770116,1);
return s.ret(0);
}
L770117:
// guest 0x770117
{
Step s(m,0x770117,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x77011a
{
Step s(m,0x77011a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77011b
{
Step s(m,0x77011b,5);
s.put(28,4,0x8d1474u);
s.retire();
}
// guest 0x770120
{
Step s(m,0x770120,5);
s.put(8,4,0x1u);
s.retire();
}
// guest 0x770125
{
Step s(m,0x770125,5);
return s.call(0x7700b0,0x76be20,0x77012a);
}
L77012a:
// guest 0x77012a
{
Step s(m,0x77012a,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77012c
{
Step s(m,0x77012c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L770154;
}
// guest 0x77012e
{
Step s(m,0x77012e,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x770131
{
Step s(m,0x770131,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,2);
s.put(4,4,zext(t1,16,32));
s.retire();
}
// guest 0x770135
{
Step s(m,0x770135,4);
[[maybe_unused]] const Word t0=s.reg(4,2);
s.set_flag(512,less(t0,0x1u,16));
s.set_flag(516,((t0^0x1u^(t0-0x1u))>>4)&1);
s.set_flag(523,sborrow(t0,0x1u,16));
[[maybe_unused]] const Word t3=sub(t0,0x1u,16);
s.set_flag(519,sless(t3,0x0u,16));
s.set_flag(518,equal(t3,0x0u,16));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,16);
[[maybe_unused]] const Word t7=popcount(t6,16);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x770139
{
Step s(m,0x770139,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L77015a;
}
// guest 0x77013b
{
Step s(m,0x77013b,5);
s.put(0,4,s.load(0xa6e628u,4));
s.retire();
}
// guest 0x770140
{
Step s(m,0x770140,3);
s.put(8,4,sext(s.reg(4,2),16,32));
s.retire();
}
// guest 0x770143
{
Step s(m,0x770143,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x770144
{
Step s(m,0x770144,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x770146
{
Step s(m,0x770146,5);
[[maybe_unused]] const Word t0=0x980590u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77014b
{
Step s(m,0x77014b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77014c
{
Step s(m,0x77014c,5);
return s.call(0x7700b0,0x6e15d0,0x770151);
}
L770151:
// guest 0x770151
{
Step s(m,0x770151,3);
s.set_flag(512,carry(s.reg(16,4),0x10u,32));
s.set_flag(516,((s.reg(16,4)^0x10u^(s.reg(16,4)+0x10u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x10u,32));
s.put(16,4,add(s.reg(16,4),0x10u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L770154:
// guest 0x770154
{
Step s(m,0x770154,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
L770156:
// guest 0x770156
{
Step s(m,0x770156,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x770157
{
Step s(m,0x770157,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x770158
{
Step s(m,0x770158,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x770159
{
Step s(m,0x770159,1);
return s.ret(0);
}
L77015a:
// guest 0x77015a
{
Step s(m,0x77015a,4);
[[maybe_unused]] const Word t0=add(0xfffffffau,s.reg(24,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x2u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(4,4,t2);
s.retire();
}
// guest 0x77015e
{
Step s(m,0x77015e,3);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x770161
{
Step s(m,0x770161,5);
s.put(28,4,0x8a6994u);
s.retire();
}
// guest 0x770166
{
Step s(m,0x770166,5);
s.put(8,4,0xbu);
s.retire();
}
// guest 0x77016b
{
Step s(m,0x77016b,5);
return s.call(0x7700b0,0x76be20,0x770170);
}
L770170:
// guest 0x770170
{
Step s(m,0x770170,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x770172
{
Step s(m,0x770172,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L770154;
}
// guest 0x770174
{
Step s(m,0x770174,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x770177
{
Step s(m,0x770177,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x77017a
{
Step s(m,0x77017a,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77017b
{
Step s(m,0x77017b,4);
[[maybe_unused]] const Word t0=add(0xffffffe8u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(8,4),0x8u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(12,4,t2);
s.retire();
}
// guest 0x77017f
{
Step s(m,0x77017f,5);
return s.call(0x7700b0,0x76bfb0,0x770184);
}
L770184:
// guest 0x770184
{
Step s(m,0x770184,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x770186
{
Step s(m,0x770186,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x770187
{
Step s(m,0x770187,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L770154;
}
// guest 0x770189
{
Step s(m,0x770189,3);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.set_flag(512,less(t0,0x7u,32));
s.set_flag(516,((t0^0x7u^(t0-0x7u))>>4)&1);
s.set_flag(523,sborrow(t0,0x7u,32));
[[maybe_unused]] const Word t3=sub(t0,0x7u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x77018c
{
Step s(m,0x77018c,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x770191
{
Step s(m,0x770191,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7701d3;
}
// guest 0x770193
{
Step s(m,0x770193,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x770196
{
Step s(m,0x770196,3);
s.set_flag(512,carry(s.reg(4,4),0x30u,32));
s.set_flag(516,((s.reg(4,4)^0x30u^(s.reg(4,4)+0x30u))>>4)&1);
s.set_flag(523,scarry(s.reg(4,4),0x30u,32));
s.put(4,4,add(s.reg(4,4),0x30u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x770199
{
Step s(m,0x770199,5);
s.put(28,4,0x8d1ef4u);
s.retire();
}
// guest 0x77019e
{
Step s(m,0x77019e,2);
s.put(8,4,s.reg(24,4));
s.retire();
}
// guest 0x7701a0
{
Step s(m,0x7701a0,5);
return s.call(0x7700b0,0x76be20,0x7701a5);
}
L7701a5:
// guest 0x7701a5
{
Step s(m,0x7701a5,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7701a7
{
Step s(m,0x7701a7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L770154;
}
// guest 0x7701a9
{
Step s(m,0x7701a9,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7701ac
{
Step s(m,0x7701ac,5);
[[maybe_unused]] const Word t0=0x8dbcf8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7701b1
{
Step s(m,0x7701b1,3);
s.set_flag(512,carry(s.reg(0,4),0x48u,32));
s.set_flag(516,((s.reg(0,4)^0x48u^(s.reg(0,4)+0x48u))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0x48u,32));
s.put(0,4,add(s.reg(0,4),0x48u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7701b4
{
Step s(m,0x7701b4,5);
[[maybe_unused]] const Word t0=0x76f1a0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7701b9
{
Step s(m,0x7701b9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7701ba
{
Step s(m,0x7701ba,5);
s.put(4,4,0x146u);
s.retire();
}
// guest 0x7701bf
{
Step s(m,0x7701bf,5);
return s.call(0x7700b0,0x76bea0,0x7701c4);
}
L7701c4:
// guest 0x7701c4
{
Step s(m,0x7701c4,3);
s.set_flag(512,carry(s.reg(16,4),0xcu,32));
s.set_flag(516,((s.reg(16,4)^0xcu^(s.reg(16,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0xcu,32));
s.put(16,4,add(s.reg(16,4),0xcu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7701c7
{
Step s(m,0x7701c7,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7701c9
{
Step s(m,0x7701c9,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L770154;
}
// guest 0x7701cb
{
Step s(m,0x7701cb,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7701ce
{
Step s(m,0x7701ce,3);
s.set_flag(512,carry(s.reg(4,4),0x60u,32));
s.set_flag(516,((s.reg(4,4)^0x60u^(s.reg(4,4)+0x60u))>>4)&1);
s.set_flag(523,scarry(s.reg(4,4),0x60u,32));
s.put(4,4,add(s.reg(4,4),0x60u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7701d1
{
Step s(m,0x7701d1,2);
s.retire();
goto L7701ff;
}
L7701d3:
// guest 0x7701d3
{
Step s(m,0x7701d3,3);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.set_flag(512,less(t0,0x6u,32));
s.set_flag(516,((t0^0x6u^(t0-0x6u))>>4)&1);
s.set_flag(523,sborrow(t0,0x6u,32));
[[maybe_unused]] const Word t3=sub(t0,0x6u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7701d6
{
Step s(m,0x7701d6,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L770156;
}
// guest 0x7701dc
{
Step s(m,0x7701dc,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7701df
{
Step s(m,0x7701df,3);
s.set_flag(512,carry(s.reg(4,4),0x30u,32));
s.set_flag(516,((s.reg(4,4)^0x30u^(s.reg(4,4)+0x30u))>>4)&1);
s.set_flag(523,scarry(s.reg(4,4),0x30u,32));
s.put(4,4,add(s.reg(4,4),0x30u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7701e2
{
Step s(m,0x7701e2,5);
s.put(28,4,0x8d1ef4u);
s.retire();
}
// guest 0x7701e7
{
Step s(m,0x7701e7,5);
s.put(8,4,0x7u);
s.retire();
}
// guest 0x7701ec
{
Step s(m,0x7701ec,5);
return s.call(0x7700b0,0x76be20,0x7701f1);
}
L7701f1:
// guest 0x7701f1
{
Step s(m,0x7701f1,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7701f3
{
Step s(m,0x7701f3,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L770154;
}
// guest 0x7701f9
{
Step s(m,0x7701f9,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7701fc
{
Step s(m,0x7701fc,3);
s.set_flag(512,carry(s.reg(4,4),0x48u,32));
s.set_flag(516,((s.reg(4,4)^0x48u^(s.reg(4,4)+0x48u))>>4)&1);
s.set_flag(523,scarry(s.reg(4,4),0x48u,32));
s.put(4,4,add(s.reg(4,4),0x48u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L7701ff:
// guest 0x7701ff
{
Step s(m,0x7701ff,5);
s.put(28,4,0x8b3b14u);
s.retire();
}
// guest 0x770204
{
Step s(m,0x770204,5);
s.put(8,4,0x8u);
s.retire();
}
// guest 0x770209
{
Step s(m,0x770209,5);
return s.call(0x7700b0,0x76be20,0x77020e);
}
L77020e:
// guest 0x77020e
{
Step s(m,0x77020e,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x770210
{
Step s(m,0x770210,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L770154;
}
// guest 0x770216
{
Step s(m,0x770216,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x770217
{
Step s(m,0x770217,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x770218
{
Step s(m,0x770218,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x77021d
{
Step s(m,0x77021d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x77021e
{
Step s(m,0x77021e,1);
return s.ret(0);
}
}
Transfer fn_770ae0(Machine& m,u32 pc){
switch(pc){
case 0x770ae0:goto L770ae0;
case 0x770b0e:goto L770b0e;
case 0x770b34:goto L770b34;
case 0x770b49:goto L770b49;
case 0x770b66:goto L770b66;
case 0x770b9d:goto L770b9d;
case 0x770bce:goto L770bce;
case 0x770bdf:goto L770bdf;
default: throw Fault{Stop::unknown_pc,pc};
}
L770ae0:
// guest 0x770ae0
{
Step s(m,0x770ae0,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x770ae1
{
Step s(m,0x770ae1,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x770ae2
{
Step s(m,0x770ae2,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x770ae6
{
Step s(m,0x770ae6,4);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),2);
s.put(0,4,zext(t0,16,32));
s.retire();
}
// guest 0x770aea
{
Step s(m,0x770aea,4);
s.set_flag(512,less(s.reg(0,2),0x10bu,16));
s.set_flag(516,((s.reg(0,2)^0x10bu^(s.reg(0,2)-0x10bu))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,2),0x10bu,16));
[[maybe_unused]] const Word t2=sub(s.reg(0,2),0x10bu,16);
s.set_flag(519,sless(t2,0x0u,16));
s.set_flag(518,equal(t2,0x0u,16));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,16);
[[maybe_unused]] const Word t6=popcount(t5,16);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x770aee
{
Step s(m,0x770aee,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x770af1
{
Step s(m,0x770af1,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x770af2
{
Step s(m,0x770af2,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L770b3b;
}
// guest 0x770af4
{
Step s(m,0x770af4,6);
s.put(4,4,s.load(0xa6e628u,4));
s.retire();
}
// guest 0x770afa
{
Step s(m,0x770afa,3);
s.put(0,4,sext(s.reg(0,2),16,32));
s.retire();
}
// guest 0x770afd
{
Step s(m,0x770afd,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x770afe
{
Step s(m,0x770afe,5);
[[maybe_unused]] const Word t0=0x10bu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x770b03
{
Step s(m,0x770b03,5);
[[maybe_unused]] const Word t0=0x980590u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x770b08
{
Step s(m,0x770b08,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x770b09
{
Step s(m,0x770b09,5);
return s.call(0x770ae0,0x6e15d0,0x770b0e);
}
L770b0e:
// guest 0x770b0e
{
Step s(m,0x770b0e,3);
s.set_flag(512,carry(s.reg(16,4),0x10u,32));
s.set_flag(516,((s.reg(16,4)^0x10u^(s.reg(16,4)+0x10u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x10u,32));
s.put(16,4,add(s.reg(16,4),0x10u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L770b11:
// guest 0x770b11
{
Step s(m,0x770b11,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
L770b13:
// guest 0x770b13
{
Step s(m,0x770b13,3);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.set_flag(512,less(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0-0x2u))>>4)&1);
s.set_flag(523,sborrow(t0,0x2u,32));
[[maybe_unused]] const Word t3=sub(t0,0x2u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x770b16
{
Step s(m,0x770b16,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L770b76;
}
// guest 0x770b18
{
Step s(m,0x770b18,4);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x2u,32));
s.set_flag(516,((t2^0x2u^(t2-0x2u))>>4)&1);
s.set_flag(523,sborrow(t2,0x2u,32));
[[maybe_unused]] const Word t5=sub(t2,0x2u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x770b1c
{
Step s(m,0x770b1c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L770b71;
}
// guest 0x770b1e
{
Step s(m,0x770b1e,6);
s.put(8,4,s.load(0xa6e628u,4));
s.retire();
}
// guest 0x770b24
{
Step s(m,0x770b24,5);
[[maybe_unused]] const Word t0=0x8dc2f0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x770b29
{
Step s(m,0x770b29,5);
[[maybe_unused]] const Word t0=0x9805b0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x770b2e
{
Step s(m,0x770b2e,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x770b2f
{
Step s(m,0x770b2f,5);
return s.call(0x770ae0,0x6e15d0,0x770b34);
}
L770b34:
// guest 0x770b34
{
Step s(m,0x770b34,3);
s.set_flag(512,carry(s.reg(16,4),0xcu,32));
s.set_flag(516,((s.reg(16,4)^0xcu^(s.reg(16,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0xcu,32));
s.put(16,4,add(s.reg(16,4),0xcu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x770b37
{
Step s(m,0x770b37,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x770b39
{
Step s(m,0x770b39,2);
s.retire();
goto L770b76;
}
L770b3b:
// guest 0x770b3b
{
Step s(m,0x770b3b,3);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.set_flag(512,less(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0-0x2u))>>4)&1);
s.set_flag(523,sborrow(t0,0x2u,32));
[[maybe_unused]] const Word t3=sub(t0,0x2u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x770b3e
{
Step s(m,0x770b3e,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L770b11;
}
// guest 0x770b40
{
Step s(m,0x770b40,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x770b43
{
Step s(m,0x770b43,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x770b44
{
Step s(m,0x770b44,5);
return s.call(0x770ae0,0x770a50,0x770b49);
}
L770b49:
// guest 0x770b49
{
Step s(m,0x770b49,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x770b4c
{
Step s(m,0x770b4c,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x770b4e
{
Step s(m,0x770b4e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L770b11;
}
// guest 0x770b50
{
Step s(m,0x770b50,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x770b53
{
Step s(m,0x770b53,3);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x770b56
{
Step s(m,0x770b56,4);
[[maybe_unused]] const Word t0=add(0xffffffe8u,s.reg(4,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(4,4,t2);
s.retire();
}
// guest 0x770b5a
{
Step s(m,0x770b5a,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(28,4,bit_xor(s.reg(28,4),s.reg(28,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x770b5c
{
Step s(m,0x770b5c,5);
s.put(8,4,0x4u);
s.retire();
}
// guest 0x770b61
{
Step s(m,0x770b61,5);
return s.call(0x770ae0,0x76be20,0x770b66);
}
L770b66:
// guest 0x770b66
{
Step s(m,0x770b66,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x770b68
{
Step s(m,0x770b68,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L770b11;
}
// guest 0x770b6a
{
Step s(m,0x770b6a,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x770b6f
{
Step s(m,0x770b6f,2);
s.retire();
goto L770b13;
}
L770b71:
// guest 0x770b71
{
Step s(m,0x770b71,5);
s.put(0,4,0x1u);
s.retire();
}
L770b76:
// guest 0x770b76
{
Step s(m,0x770b76,3);
s.set_flag(512,less(s.reg(12,4),0x1u,32));
s.set_flag(516,((s.reg(12,4)^0x1u^(s.reg(12,4)-0x1u))>>4)&1);
s.set_flag(523,sborrow(s.reg(12,4),0x1u,32));
s.put(12,4,sub(s.reg(12,4),0x1u,32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x770b79
{
Step s(m,0x770b79,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x770b7b
{
Step s(m,0x770b7b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L770bfc;
}
// guest 0x770b7d
{
Step s(m,0x770b7d,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(12,1),0x1u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x770b80
{
Step s(m,0x770b80,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L770b9d;
}
// guest 0x770b82
{
Step s(m,0x770b82,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x770b85
{
Step s(m,0x770b85,3);
s.set_flag(512,less(s.reg(12,4),0x1u,32));
s.set_flag(516,((s.reg(12,4)^0x1u^(s.reg(12,4)-0x1u))>>4)&1);
s.set_flag(523,sborrow(s.reg(12,4),0x1u,32));
s.put(12,4,sub(s.reg(12,4),0x1u,32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x770b88
{
Step s(m,0x770b88,3);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x770b8b
{
Step s(m,0x770b8b,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x770b8e
{
Step s(m,0x770b8e,5);
s.put(28,4,0x8a6be0u);
s.retire();
}
// guest 0x770b93
{
Step s(m,0x770b93,5);
s.put(8,4,0xdu);
s.retire();
}
// guest 0x770b98
{
Step s(m,0x770b98,5);
return s.call(0x770ae0,0x76be20,0x770b9d);
}
L770b9d:
// guest 0x770b9d
{
Step s(m,0x770b9d,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x770b9f
{
Step s(m,0x770b9f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L770bfc;
}
// guest 0x770ba1
{
Step s(m,0x770ba1,3);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.set_flag(512,less(t0,0x2u,32));
s.set_flag(516,((t0^0x2u^(t0-0x2u))>>4)&1);
s.set_flag(523,sborrow(t0,0x2u,32));
[[maybe_unused]] const Word t3=sub(t0,0x2u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x770ba4
{
Step s(m,0x770ba4,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L770bfc;
}
// guest 0x770ba6
{
Step s(m,0x770ba6,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x770ba7
{
Step s(m,0x770ba7,8);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x770baf
{
Step s(m,0x770baf,5);
s.put(24,4,0x18u);
s.retire();
}
L770bb4:
// guest 0x770bb4
{
Step s(m,0x770bb4,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,s.reg(12,4),32));
s.set_flag(516,((t2^s.reg(12,4)^(t2-s.reg(12,4)))>>4)&1);
s.set_flag(523,sborrow(t2,s.reg(12,4),32));
[[maybe_unused]] const Word t5=sub(t2,s.reg(12,4),32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x770bb8
{
Step s(m,0x770bb8,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L770bfb;
}
// guest 0x770bba
{
Step s(m,0x770bba,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x770bbd
{
Step s(m,0x770bbd,2);
s.set_flag(512,carry(s.reg(4,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(4,4)^s.reg(24,4)^(s.reg(4,4)+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(4,4),s.reg(24,4),32));
s.put(4,4,add(s.reg(4,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x770bbf
{
Step s(m,0x770bbf,5);
s.put(28,4,0x8a6be0u);
s.retire();
}
// guest 0x770bc4
{
Step s(m,0x770bc4,5);
s.put(8,4,0xdu);
s.retire();
}
// guest 0x770bc9
{
Step s(m,0x770bc9,5);
return s.call(0x770ae0,0x76be20,0x770bce);
}
L770bce:
// guest 0x770bce
{
Step s(m,0x770bce,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x770bd0
{
Step s(m,0x770bd0,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L770bed;
}
// guest 0x770bd2
{
Step s(m,0x770bd2,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x770bd5
{
Step s(m,0x770bd5,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(8,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(0,4,t2);
s.retire();
}
// guest 0x770bd9
{
Step s(m,0x770bd9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x770bda
{
Step s(m,0x770bda,5);
return s.call(0x770ae0,0x770a50,0x770bdf);
}
L770bdf:
// guest 0x770bdf
{
Step s(m,0x770bdf,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x770be2
{
Step s(m,0x770be2,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x770be4
{
Step s(m,0x770be4,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L770bed;
}
// guest 0x770be6
{
Step s(m,0x770be6,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x770beb
{
Step s(m,0x770beb,2);
s.retire();
goto L770bef;
}
L770bed:
// guest 0x770bed
{
Step s(m,0x770bed,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
L770bef:
// guest 0x770bef
{
Step s(m,0x770bef,5);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,0x2u,32));
s.set_flag(516,((t1^0x2u^(t1+0x2u))>>4)&1);
s.set_flag(523,scarry(t1,0x2u,32));
[[maybe_unused]] const Word t4=add(t1,0x2u,32);
s.store(t0,4,t4);
[[maybe_unused]] const Word t6=s.load(t0,4);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x770bf4
{
Step s(m,0x770bf4,3);
s.set_flag(512,carry(s.reg(24,4),0x30u,32));
s.set_flag(516,((s.reg(24,4)^0x30u^(s.reg(24,4)+0x30u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x30u,32));
s.put(24,4,add(s.reg(24,4),0x30u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x770bf7
{
Step s(m,0x770bf7,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x770bf9
{
Step s(m,0x770bf9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L770bb4;
}
L770bfb:
// guest 0x770bfb
{
Step s(m,0x770bfb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
L770bfc:
// guest 0x770bfc
{
Step s(m,0x770bfc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x770bfd
{
Step s(m,0x770bfd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x770bfe
{
Step s(m,0x770bfe,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x770bff
{
Step s(m,0x770bff,1);
return s.ret(0);
}
}
Transfer fn_772a80(Machine& m,u32 pc){
switch(pc){
case 0x772a80:goto L772a80;
case 0x772bab:goto L772bab;
case 0x772c38:goto L772c38;
case 0x772c5d:goto L772c5d;
case 0x772c8d:goto L772c8d;
case 0x772cb1:goto L772cb1;
default: throw Fault{Stop::unknown_pc,pc};
}
L772a80:
// guest 0x772a80
{
Step s(m,0x772a80,3);
s.set_flag(512,less(s.reg(16,4),0x1cu,32));
s.set_flag(516,((s.reg(16,4)^0x1cu^(s.reg(16,4)-0x1cu))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0x1cu,32));
s.put(16,4,sub(s.reg(16,4),0x1cu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x772a83
{
Step s(m,0x772a83,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x772a86
{
Step s(m,0x772a86,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x772a87
{
Step s(m,0x772a87,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x772a8b
{
Step s(m,0x772a8b,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x772a8c
{
Step s(m,0x772a8c,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(20,4,bit_xor(s.reg(20,4),s.reg(20,4),32));
s.set_flag(519,sless(s.reg(20,4),0x0u,32));
s.set_flag(518,equal(s.reg(20,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(20,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x772a8e
{
Step s(m,0x772a8e,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x772a90
{
Step s(m,0x772a90,4);
[[maybe_unused]] const Word t0=s.load(s.reg(12,4),2);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0x11u,16));
s.set_flag(516,((t1^0x11u^(t1-0x11u))>>4)&1);
s.set_flag(523,sborrow(t1,0x11u,16));
[[maybe_unused]] const Word t4=sub(t1,0x11u,16);
s.set_flag(519,sless(t4,0x0u,16));
s.set_flag(518,equal(t4,0x0u,16));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,16);
[[maybe_unused]] const Word t8=popcount(t7,16);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x772a94
{
Step s(m,0x772a94,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x772a95
{
Step s(m,0x772a95,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x772a98
{
Step s(m,0x772a98,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x772a9c
{
Step s(m,0x772a9c,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x772aa0
{
Step s(m,0x772aa0,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x772aa4
{
Step s(m,0x772aa4,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x772aa8
{
Step s(m,0x772aa8,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x772aac
{
Step s(m,0x772aac,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x772ab0
{
Step s(m,0x772ab0,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x772ab4
{
Step s(m,0x772ab4,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L772bea;
}
// guest 0x772aba
{
Step s(m,0x772aba,4);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,2);
s.put(4,4,zext(t1,16,32));
s.retire();
}
// guest 0x772abe
{
Step s(m,0x772abe,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x772ac2
{
Step s(m,0x772ac2,4);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x6u,32);
[[maybe_unused]] const Word t1=s.load(t0,2);
s.put(4,4,zext(t1,16,32));
s.retire();
}
// guest 0x772ac6
{
Step s(m,0x772ac6,4);
[[maybe_unused]] const Word t0=s.reg(4,2);
s.set_flag(512,less(t0,0x1u,16));
s.set_flag(516,((t0^0x1u^(t0-0x1u))>>4)&1);
s.set_flag(523,sborrow(t0,0x1u,16));
[[maybe_unused]] const Word t3=sub(t0,0x1u,16);
s.set_flag(519,sless(t3,0x0u,16));
s.set_flag(518,equal(t3,0x0u,16));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,16);
[[maybe_unused]] const Word t7=popcount(t6,16);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x772aca
{
Step s(m,0x772aca,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L772af1;
}
// guest 0x772acc
{
Step s(m,0x772acc,3);
s.put(8,4,zext(s.reg(4,2),16,32));
s.retire();
}
// guest 0x772acf
{
Step s(m,0x772acf,5);
s.put(4,4,0x1u);
s.retire();
}
// guest 0x772ad4
{
Step s(m,0x772ad4,2);
s.set_flag(512,less(s.reg(4,4),s.reg(8,4),32));
s.set_flag(516,((s.reg(4,4)^s.reg(8,4)^(s.reg(4,4)-s.reg(8,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),s.reg(8,4),32));
s.put(4,4,sub(s.reg(4,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x772ad6
{
Step s(m,0x772ad6,2);
s.put(8,4,s.reg(4,4));
s.retire();
}
// guest 0x772ad8
{
Step s(m,0x772ad8,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x772adc
{
Step s(m,0x772adc,2);
s.set_flag(512,carry(s.reg(4,4),s.reg(8,4),32));
s.set_flag(516,((s.reg(4,4)^s.reg(8,4)^(s.reg(4,4)+s.reg(8,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(4,4),s.reg(8,4),32));
s.put(4,4,add(s.reg(4,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x772ade
{
Step s(m,0x772ade,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.set_flag(512,less(s.reg(4,4),t0,32));
s.set_flag(516,((s.reg(4,4)^t0^(s.reg(4,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(4,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x772ae0
{
Step s(m,0x772ae0,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x772ae4
{
Step s(m,0x772ae4,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x772ae8
{
Step s(m,0x772ae8,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L772af1;
}
// guest 0x772aea
{
Step s(m,0x772aea,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1u,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x772aed
{
Step s(m,0x772aed,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L772af1:
// guest 0x772af1
{
Step s(m,0x772af1,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x772af5
{
Step s(m,0x772af5,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(4,1),0x1u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x772af8
{
Step s(m,0x772af8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L772b17;
}
// guest 0x772afa
{
Step s(m,0x772afa,4);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,2);
s.put(20,4,zext(t1,16,32));
s.retire();
}
// guest 0x772afe
{
Step s(m,0x772afe,4);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0xau,32);
[[maybe_unused]] const Word t1=s.load(t0,2);
s.put(4,4,zext(t1,16,32));
s.retire();
}
// guest 0x772b02
{
Step s(m,0x772b02,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x772b06
{
Step s(m,0x772b06,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0xeu,32);
s.put(20,4,t0);
s.retire();
}
// guest 0x772b09
{
Step s(m,0x772b09,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x772b0d
{
Step s(m,0x772b0d,4);
[[maybe_unused]] const Word t0=add(0xfffffffeu,s.reg(20,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(4,4),0x2u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(4,4,t2);
s.retire();
}
// guest 0x772b11
{
Step s(m,0x772b11,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x772b15
{
Step s(m,0x772b15,2);
s.retire();
goto L772b23;
}
L772b17:
// guest 0x772b17
{
Step s(m,0x772b17,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(4,1),0x4u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x772b1a
{
Step s(m,0x772b1a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L772b23;
}
// guest 0x772b1c
{
Step s(m,0x772b1c,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0xau,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x772b1f
{
Step s(m,0x772b1f,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L772b23:
// guest 0x772b23
{
Step s(m,0x772b23,4);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x2u,32);
[[maybe_unused]] const Word t1=s.load(t0,2);
s.put(4,4,zext(t1,16,32));
s.retire();
}
// guest 0x772b27
{
Step s(m,0x772b27,4);
[[maybe_unused]] const Word t0=add(0x2u,s.reg(12,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(4,4),0x2u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(4,4,t2);
s.retire();
}
// guest 0x772b2b
{
Step s(m,0x772b2b,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x772b2f
{
Step s(m,0x772b2f,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x772b33
{
Step s(m,0x772b33,3);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(t0,0x1u,32));
s.set_flag(516,((t0^0x1u^(t0-0x1u))>>4)&1);
s.set_flag(523,sborrow(t0,0x1u,32));
[[maybe_unused]] const Word t3=sub(t0,0x1u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x772b36
{
Step s(m,0x772b36,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L772be4;
}
// guest 0x772b3c
{
Step s(m,0x772b3c,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(12,4,bit_xor(s.reg(12,4),s.reg(12,4),32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x772b3e
{
Step s(m,0x772b3e,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.set_flag(512,less(s.reg(24,4),t0,32));
s.set_flag(516,((s.reg(24,4)^t0^(s.reg(24,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(24,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x772b40
{
Step s(m,0x772b40,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L772bcb;
}
// guest 0x772b46
{
Step s(m,0x772b46,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x772b48
{
Step s(m,0x772b48,2);
s.set_flag(512,less(s.reg(0,4),s.reg(4,4),32));
s.set_flag(516,((s.reg(0,4)^s.reg(4,4)^(s.reg(0,4)-s.reg(4,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),s.reg(4,4),32));
s.put(0,4,sub(s.reg(0,4),s.reg(4,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x772b4a
{
Step s(m,0x772b4a,3);
s.set_flag(512,carry(s.reg(0,4),0x1u,32));
s.set_flag(516,((s.reg(0,4)^0x1u^(s.reg(0,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0x1u,32));
s.put(0,4,add(s.reg(0,4),0x1u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x772b4d
{
Step s(m,0x772b4d,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L772b51:
// guest 0x772b51
{
Step s(m,0x772b51,4);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(0,2,zext(t0,8,16));
s.retire();
}
// guest 0x772b55
{
Step s(m,0x772b55,3);
s.put(4,4,zext(s.reg(0,2),16,32));
s.retire();
}
// guest 0x772b58
{
Step s(m,0x772b58,3);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x772b5b
{
Step s(m,0x772b5b,4);
[[maybe_unused]] const Word t0=mul(s.reg(20,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
[[maybe_unused]] const Word t3=t2;
s.set_flag(512,less(s.reg(4,2),t3,16));
s.set_flag(516,((s.reg(4,2)^t3^(s.reg(4,2)-t3))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,2),t3,16));
[[maybe_unused]] const Word t6=sub(s.reg(4,2),t3,16);
s.set_flag(519,sless(t6,0x0u,16));
s.set_flag(518,equal(t6,0x0u,16));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,16);
[[maybe_unused]] const Word t10=popcount(t9,16);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x772b5f
{
Step s(m,0x772b5f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L772b76;
}
L772b61:
// guest 0x772b61
{
Step s(m,0x772b61,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(12,4),s.reg(12,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x772b63
{
Step s(m,0x772b63,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L772bbf;
}
// guest 0x772b65
{
Step s(m,0x772b65,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x772b69
{
Step s(m,0x772b69,4);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(12,4,zext(t2,16,32));
s.retire();
}
// guest 0x772b6d
{
Step s(m,0x772b6d,3);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x772b70
{
Step s(m,0x772b70,4);
[[maybe_unused]] const Word t0=mul(s.reg(20,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
[[maybe_unused]] const Word t3=t2;
s.set_flag(512,less(s.reg(4,2),t3,16));
s.set_flag(516,((s.reg(4,2)^t3^(s.reg(4,2)-t3))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,2),t3,16));
[[maybe_unused]] const Word t6=sub(s.reg(4,2),t3,16);
s.set_flag(519,sless(t6,0x0u,16));
s.set_flag(518,equal(t6,0x0u,16));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,16);
[[maybe_unused]] const Word t10=popcount(t9,16);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x772b74
{
Step s(m,0x772b74,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L772b61;
}
L772b76:
// guest 0x772b76
{
Step s(m,0x772b76,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x772b7a
{
Step s(m,0x772b7a,3);
s.set_flag(512,carry(s.reg(12,4),0x1u,32));
s.set_flag(516,((s.reg(12,4)^0x1u^(s.reg(12,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.reg(12,4),0x1u,32));
s.put(12,4,add(s.reg(12,4),0x1u,32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x772b7d
{
Step s(m,0x772b7d,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(s.reg(12,4),t0,32));
s.set_flag(516,((s.reg(12,4)^t0^(s.reg(12,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(12,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(12,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x772b7f
{
Step s(m,0x772b7f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L772bbf;
}
// guest 0x772b81
{
Step s(m,0x772b81,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x772b85
{
Step s(m,0x772b85,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x772b88
{
Step s(m,0x772b88,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x772b8c
{
Step s(m,0x772b8c,2);
s.put(8,4,s.reg(4,4));
s.retire();
}
// guest 0x772b8e
{
Step s(m,0x772b8e,2);
s.set_flag(512,less(s.reg(8,4),s.reg(0,4),32));
s.set_flag(516,((s.reg(8,4)^s.reg(0,4)^(s.reg(8,4)-s.reg(0,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),s.reg(0,4),32));
s.put(8,4,sub(s.reg(8,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x772b90
{
Step s(m,0x772b90,5);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,1);
[[maybe_unused]] const Word t4=bit_and(t3,0x2u,8);
s.set_flag(519,sless(t4,0x0u,8));
s.set_flag(518,equal(t4,0x0u,8));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,8);
[[maybe_unused]] const Word t8=popcount(t7,8);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x772b95
{
Step s(m,0x772b95,4);
[[maybe_unused]] const Word t0=add(0x1u,s.reg(8,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(0,4,t2);
s.retire();
}
// guest 0x772b99
{
Step s(m,0x772b99,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(28,4),4,t0);
s.retire();
}
// guest 0x772b9b
{
Step s(m,0x772b9b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L772bd6;
}
// guest 0x772b9d
{
Step s(m,0x772b9d,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x772ba1
{
Step s(m,0x772ba1,3);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x772ba4
{
Step s(m,0x772ba4,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x772ba6
{
Step s(m,0x772ba6,5);
return s.call(0x772a80,0x771840,0x772bab);
}
L772bab:
// guest 0x772bab
{
Step s(m,0x772bab,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x772bad
{
Step s(m,0x772bad,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L772cbb;
}
// guest 0x772bb3
{
Step s(m,0x772bb3,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x772bb7
{
Step s(m,0x772bb7,4);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(12,4,zext(t2,16,32));
s.retire();
}
// guest 0x772bbb
{
Step s(m,0x772bbb,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
L772bbf:
// guest 0x772bbf
{
Step s(m,0x772bbf,5);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,0x1u,32));
s.set_flag(516,((t1^0x1u^(t1+0x1u))>>4)&1);
s.set_flag(523,scarry(t1,0x1u,32));
[[maybe_unused]] const Word t4=add(t1,0x1u,32);
s.store(t0,4,t4);
[[maybe_unused]] const Word t6=s.load(t0,4);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x772bc4
{
Step s(m,0x772bc4,3);
s.set_flag(512,carry(s.reg(24,4),0x1u,32));
s.set_flag(516,((s.reg(24,4)^0x1u^(s.reg(24,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x1u,32));
s.put(24,4,add(s.reg(24,4),0x1u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x772bc7
{
Step s(m,0x772bc7,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.set_flag(512,less(s.reg(24,4),t0,32));
s.set_flag(516,((s.reg(24,4)^t0^(s.reg(24,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(24,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x772bc9
{
Step s(m,0x772bc9,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L772b51;
}
L772bcb:
// guest 0x772bcb
{
Step s(m,0x772bcb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x772bcc
{
Step s(m,0x772bcc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x772bcd
{
Step s(m,0x772bcd,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x772bcf
{
Step s(m,0x772bcf,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x772bd0
{
Step s(m,0x772bd0,3);
s.set_flag(512,carry(s.reg(16,4),0x1cu,32));
s.set_flag(516,((s.reg(16,4)^0x1cu^(s.reg(16,4)+0x1cu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x1cu,32));
s.put(16,4,add(s.reg(16,4),0x1cu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x772bd3
{
Step s(m,0x772bd3,3);
return s.ret(4);
}
L772bd6:
// guest 0x772bd6
{
Step s(m,0x772bd6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x772bd7
{
Step s(m,0x772bd7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x772bd8
{
Step s(m,0x772bd8,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x772bdd
{
Step s(m,0x772bdd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x772bde
{
Step s(m,0x772bde,3);
s.set_flag(512,carry(s.reg(16,4),0x1cu,32));
s.set_flag(516,((s.reg(16,4)^0x1cu^(s.reg(16,4)+0x1cu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x1cu,32));
s.put(16,4,add(s.reg(16,4),0x1cu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x772be1
{
Step s(m,0x772be1,3);
return s.ret(4);
}
L772be4:
// guest 0x772be4
{
Step s(m,0x772be4,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x772be8
{
Step s(m,0x772be8,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(20,4,bit_xor(s.reg(20,4),s.reg(20,4),32));
s.set_flag(519,sless(s.reg(20,4),0x0u,32));
s.set_flag(518,equal(s.reg(20,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(20,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
L772bea:
// guest 0x772bea
{
Step s(m,0x772bea,4);
[[maybe_unused]] const Word t0=s.load(s.reg(12,4),2);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0x13u,16));
s.set_flag(516,((t1^0x13u^(t1-0x13u))>>4)&1);
s.set_flag(523,sborrow(t1,0x13u,16));
[[maybe_unused]] const Word t4=sub(t1,0x13u,16);
s.set_flag(519,sless(t4,0x0u,16));
s.set_flag(518,equal(t4,0x0u,16));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,16);
[[maybe_unused]] const Word t8=popcount(t7,16);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x772bee
{
Step s(m,0x772bee,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L772c42;
}
// guest 0x772bf0
{
Step s(m,0x772bf0,4);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x2u,32);
[[maybe_unused]] const Word t1=s.load(t0,2);
s.put(20,4,zext(t1,16,32));
s.retire();
}
L772bf4:
// guest 0x772bf4
{
Step s(m,0x772bf4,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.set_flag(512,less(s.reg(24,4),t0,32));
s.set_flag(516,((s.reg(24,4)^t0^(s.reg(24,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(24,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x772bf6
{
Step s(m,0x772bf6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L772bcb;
}
// guest 0x772bf8
{
Step s(m,0x772bf8,2);
s.retire();
goto L772c00;
}
L772c00:
// guest 0x772c00
{
Step s(m,0x772c00,4);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(4,2,zext(t0,8,16));
s.retire();
}
// guest 0x772c04
{
Step s(m,0x772c04,3);
[[maybe_unused]] const Word t0=s.reg(20,2);
s.set_flag(512,less(s.reg(4,2),t0,16));
s.set_flag(516,((s.reg(4,2)^t0^(s.reg(4,2)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,2),t0,16));
[[maybe_unused]] const Word t3=sub(s.reg(4,2),t0,16);
s.set_flag(519,sless(t3,0x0u,16));
s.set_flag(518,equal(t3,0x0u,16));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,16);
[[maybe_unused]] const Word t7=popcount(t6,16);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x772c07
{
Step s(m,0x772c07,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L772c1b;
}
// guest 0x772c09
{
Step s(m,0x772c09,3);
s.set_flag(512,carry(s.reg(24,4),0x1u,32));
s.set_flag(516,((s.reg(24,4)^0x1u^(s.reg(24,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x1u,32));
s.put(24,4,add(s.reg(24,4),0x1u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x772c0c
{
Step s(m,0x772c0c,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.set_flag(512,less(s.reg(24,4),t0,32));
s.set_flag(516,((s.reg(24,4)^t0^(s.reg(24,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(24,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x772c0e
{
Step s(m,0x772c0e,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L772c00;
}
// guest 0x772c10
{
Step s(m,0x772c10,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x772c11
{
Step s(m,0x772c11,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x772c12
{
Step s(m,0x772c12,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x772c14
{
Step s(m,0x772c14,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x772c15
{
Step s(m,0x772c15,3);
s.set_flag(512,carry(s.reg(16,4),0x1cu,32));
s.set_flag(516,((s.reg(16,4)^0x1cu^(s.reg(16,4)+0x1cu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x1cu,32));
s.put(16,4,add(s.reg(16,4),0x1cu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x772c18
{
Step s(m,0x772c18,3);
return s.ret(4);
}
L772c1b:
// guest 0x772c1b
{
Step s(m,0x772c1b,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.set_flag(512,less(s.reg(24,4),t0,32));
s.set_flag(516,((s.reg(24,4)^t0^(s.reg(24,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(24,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x772c1d
{
Step s(m,0x772c1d,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L772bcb;
}
// guest 0x772c1f
{
Step s(m,0x772c1f,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x772c22
{
Step s(m,0x772c22,3);
s.set_flag(512,carry(s.reg(24,4),0x1u,32));
s.set_flag(516,((s.reg(24,4)^0x1u^(s.reg(24,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x1u,32));
s.put(24,4,add(s.reg(24,4),0x1u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x772c25
{
Step s(m,0x772c25,5);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,1);
[[maybe_unused]] const Word t4=bit_and(t3,0x2u,8);
s.set_flag(519,sless(t4,0x0u,8));
s.set_flag(518,equal(t4,0x0u,8));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,8);
[[maybe_unused]] const Word t8=popcount(t7,8);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x772c2a
{
Step s(m,0x772c2a,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(28,4),4,t0);
s.retire();
}
// guest 0x772c2c
{
Step s(m,0x772c2c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L772bd6;
}
// guest 0x772c2e
{
Step s(m,0x772c2e,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x4u,32);
s.put(8,4,t0);
s.retire();
}
// guest 0x772c31
{
Step s(m,0x772c31,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x772c33
{
Step s(m,0x772c33,5);
return s.call(0x772a80,0x771840,0x772c38);
}
L772c38:
// guest 0x772c38
{
Step s(m,0x772c38,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x772c3a
{
Step s(m,0x772c3a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L772cbb;
}
// guest 0x772c3c
{
Step s(m,0x772c3c,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x772c40
{
Step s(m,0x772c40,2);
s.retire();
goto L772bf4;
}
L772c42:
// guest 0x772c42
{
Step s(m,0x772c42,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,s.reg(20,4),32));
s.set_flag(516,((t2^s.reg(20,4)^(t2-s.reg(20,4)))>>4)&1);
s.set_flag(523,sborrow(t2,s.reg(20,4),32));
[[maybe_unused]] const Word t5=sub(t2,s.reg(20,4),32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x772c46
{
Step s(m,0x772c46,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L772c9a;
}
L772c48:
// guest 0x772c48
{
Step s(m,0x772c48,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.set_flag(512,less(s.reg(24,4),t0,32));
s.set_flag(516,((s.reg(24,4)^t0^(s.reg(24,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(24,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x772c4a
{
Step s(m,0x772c4a,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L772bcb;
}
L772c50:
// guest 0x772c50
{
Step s(m,0x772c50,4);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
s.put(12,2,zext(t0,8,16));
s.retire();
}
// guest 0x772c54
{
Step s(m,0x772c54,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x772c58
{
Step s(m,0x772c58,5);
return s.call(0x772a80,0x7730f0,0x772c5d);
}
L772c5d:
// guest 0x772c5d
{
Step s(m,0x772c5d,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x772c5f
{
Step s(m,0x772c5f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L772c73;
}
// guest 0x772c61
{
Step s(m,0x772c61,3);
s.set_flag(512,carry(s.reg(24,4),0x1u,32));
s.set_flag(516,((s.reg(24,4)^0x1u^(s.reg(24,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x1u,32));
s.put(24,4,add(s.reg(24,4),0x1u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x772c64
{
Step s(m,0x772c64,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(24,4),t2,32));
s.set_flag(516,((s.reg(24,4)^t2^(s.reg(24,4)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t2,32));
[[maybe_unused]] const Word t5=sub(s.reg(24,4),t2,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x772c68
{
Step s(m,0x772c68,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L772c50;
}
// guest 0x772c6a
{
Step s(m,0x772c6a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x772c6b
{
Step s(m,0x772c6b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x772c6c
{
Step s(m,0x772c6c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x772c6d
{
Step s(m,0x772c6d,3);
s.set_flag(512,carry(s.reg(16,4),0x1cu,32));
s.set_flag(516,((s.reg(16,4)^0x1cu^(s.reg(16,4)+0x1cu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x1cu,32));
s.put(16,4,add(s.reg(16,4),0x1cu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x772c70
{
Step s(m,0x772c70,3);
return s.ret(4);
}
L772c73:
// guest 0x772c73
{
Step s(m,0x772c73,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(24,4),t2,32));
s.set_flag(516,((s.reg(24,4)^t2^(s.reg(24,4)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t2,32));
[[maybe_unused]] const Word t5=sub(s.reg(24,4),t2,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x772c77
{
Step s(m,0x772c77,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L772bcb;
}
// guest 0x772c7d
{
Step s(m,0x772c7d,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x772c81
{
Step s(m,0x772c81,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x772c83
{
Step s(m,0x772c83,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x772c86
{
Step s(m,0x772c86,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(28,4),4,t0);
s.retire();
}
// guest 0x772c88
{
Step s(m,0x772c88,5);
return s.call(0x772a80,0x771840,0x772c8d);
}
L772c8d:
// guest 0x772c8d
{
Step s(m,0x772c8d,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x772c8f
{
Step s(m,0x772c8f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L772cbb;
}
// guest 0x772c91
{
Step s(m,0x772c91,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x772c95
{
Step s(m,0x772c95,3);
s.set_flag(512,carry(s.reg(24,4),0x1u,32));
s.set_flag(516,((s.reg(24,4)^0x1u^(s.reg(24,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x1u,32));
s.put(24,4,add(s.reg(24,4),0x1u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x772c98
{
Step s(m,0x772c98,2);
s.retire();
goto L772c48;
}
L772c9a:
// guest 0x772c9a
{
Step s(m,0x772c9a,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(24,4),t2,32));
s.set_flag(516,((s.reg(24,4)^t2^(s.reg(24,4)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t2,32));
[[maybe_unused]] const Word t5=sub(s.reg(24,4),t2,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x772c9e
{
Step s(m,0x772c9e,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L772cbb;
}
L772ca0:
// guest 0x772ca0
{
Step s(m,0x772ca0,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(28,4),4,t0);
s.retire();
}
// guest 0x772ca2
{
Step s(m,0x772ca2,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x772ca5
{
Step s(m,0x772ca5,2);
s.put(8,4,s.reg(12,4));
s.retire();
}
// guest 0x772ca7
{
Step s(m,0x772ca7,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x772ca9
{
Step s(m,0x772ca9,3);
s.set_flag(512,carry(s.reg(24,4),0x1u,32));
s.set_flag(516,((s.reg(24,4)^0x1u^(s.reg(24,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x1u,32));
s.put(24,4,add(s.reg(24,4),0x1u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x772cac
{
Step s(m,0x772cac,5);
return s.call(0x772a80,0x771840,0x772cb1);
}
L772cb1:
// guest 0x772cb1
{
Step s(m,0x772cb1,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x772cb3
{
Step s(m,0x772cb3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L772cbb;
}
// guest 0x772cb5
{
Step s(m,0x772cb5,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(24,4),t2,32));
s.set_flag(516,((s.reg(24,4)^t2^(s.reg(24,4)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t2,32));
[[maybe_unused]] const Word t5=sub(s.reg(24,4),t2,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x772cb9
{
Step s(m,0x772cb9,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L772ca0;
}
L772cbb:
// guest 0x772cbb
{
Step s(m,0x772cbb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x772cbc
{
Step s(m,0x772cbc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x772cbd
{
Step s(m,0x772cbd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x772cbe
{
Step s(m,0x772cbe,3);
s.set_flag(512,carry(s.reg(16,4),0x1cu,32));
s.set_flag(516,((s.reg(16,4)^0x1cu^(s.reg(16,4)+0x1cu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x1cu,32));
s.put(16,4,add(s.reg(16,4),0x1cu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x772cc1
{
Step s(m,0x772cc1,3);
return s.ret(4);
}
}
Transfer fn_7746a0(Machine& m,u32 pc){
switch(pc){
case 0x7746a0:goto L7746a0;
case 0x7747c0:goto L7747c0;
case 0x77483a:goto L77483a;
case 0x774860:goto L774860;
case 0x774890:goto L774890;
case 0x7748b4:goto L7748b4;
default: throw Fault{Stop::unknown_pc,pc};
}
L7746a0:
// guest 0x7746a0
{
Step s(m,0x7746a0,3);
s.set_flag(512,less(s.reg(16,4),0x1cu,32));
s.set_flag(516,((s.reg(16,4)^0x1cu^(s.reg(16,4)-0x1cu))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0x1cu,32));
s.put(16,4,sub(s.reg(16,4),0x1cu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7746a3
{
Step s(m,0x7746a3,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7746a6
{
Step s(m,0x7746a6,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7746a7
{
Step s(m,0x7746a7,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x7746ab
{
Step s(m,0x7746ab,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7746ac
{
Step s(m,0x7746ac,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(20,4,bit_xor(s.reg(20,4),s.reg(20,4),32));
s.set_flag(519,sless(s.reg(20,4),0x0u,32));
s.set_flag(518,equal(s.reg(20,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(20,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7746ae
{
Step s(m,0x7746ae,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7746b0
{
Step s(m,0x7746b0,4);
[[maybe_unused]] const Word t0=s.load(s.reg(12,4),2);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0x11u,16));
s.set_flag(516,((t1^0x11u^(t1-0x11u))>>4)&1);
s.set_flag(523,sborrow(t1,0x11u,16));
[[maybe_unused]] const Word t4=sub(t1,0x11u,16);
s.set_flag(519,sless(t4,0x0u,16));
s.set_flag(518,equal(t4,0x0u,16));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,16);
[[maybe_unused]] const Word t8=popcount(t7,16);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x7746b4
{
Step s(m,0x7746b4,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7746b5
{
Step s(m,0x7746b5,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7746b8
{
Step s(m,0x7746b8,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7746bc
{
Step s(m,0x7746bc,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7746c0
{
Step s(m,0x7746c0,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7746c4
{
Step s(m,0x7746c4,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7746c8
{
Step s(m,0x7746c8,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7746cc
{
Step s(m,0x7746cc,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7746d0
{
Step s(m,0x7746d0,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7746d4
{
Step s(m,0x7746d4,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7747f8;
}
// guest 0x7746da
{
Step s(m,0x7746da,4);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,2);
s.put(4,4,zext(t1,16,32));
s.retire();
}
// guest 0x7746de
{
Step s(m,0x7746de,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7746e2
{
Step s(m,0x7746e2,4);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x6u,32);
[[maybe_unused]] const Word t1=s.load(t0,2);
s.put(4,4,zext(t1,16,32));
s.retire();
}
// guest 0x7746e6
{
Step s(m,0x7746e6,4);
[[maybe_unused]] const Word t0=s.reg(4,2);
s.set_flag(512,less(t0,0x1u,16));
s.set_flag(516,((t0^0x1u^(t0-0x1u))>>4)&1);
s.set_flag(523,sborrow(t0,0x1u,16));
[[maybe_unused]] const Word t3=sub(t0,0x1u,16);
s.set_flag(519,sless(t3,0x0u,16));
s.set_flag(518,equal(t3,0x0u,16));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,16);
[[maybe_unused]] const Word t7=popcount(t6,16);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7746ea
{
Step s(m,0x7746ea,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L774713;
}
// guest 0x7746ec
{
Step s(m,0x7746ec,3);
s.put(8,4,zext(s.reg(4,2),16,32));
s.retire();
}
// guest 0x7746ef
{
Step s(m,0x7746ef,2);
s.set_flag(512,carry(s.reg(8,4),s.reg(8,4),32));
s.set_flag(516,((s.reg(8,4)^s.reg(8,4)^(s.reg(8,4)+s.reg(8,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(8,4),s.reg(8,4),32));
s.put(8,4,add(s.reg(8,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7746f1
{
Step s(m,0x7746f1,5);
s.put(4,4,0x2u);
s.retire();
}
// guest 0x7746f6
{
Step s(m,0x7746f6,2);
s.set_flag(512,less(s.reg(4,4),s.reg(8,4),32));
s.set_flag(516,((s.reg(4,4)^s.reg(8,4)^(s.reg(4,4)-s.reg(8,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),s.reg(8,4),32));
s.put(4,4,sub(s.reg(4,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7746f8
{
Step s(m,0x7746f8,2);
s.put(8,4,s.reg(4,4));
s.retire();
}
// guest 0x7746fa
{
Step s(m,0x7746fa,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7746fe
{
Step s(m,0x7746fe,2);
s.set_flag(512,carry(s.reg(4,4),s.reg(8,4),32));
s.set_flag(516,((s.reg(4,4)^s.reg(8,4)^(s.reg(4,4)+s.reg(8,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(4,4),s.reg(8,4),32));
s.put(4,4,add(s.reg(4,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x774700
{
Step s(m,0x774700,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.set_flag(512,less(s.reg(4,4),t0,32));
s.set_flag(516,((s.reg(4,4)^t0^(s.reg(4,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(4,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x774702
{
Step s(m,0x774702,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x774706
{
Step s(m,0x774706,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x77470a
{
Step s(m,0x77470a,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L774713;
}
// guest 0x77470c
{
Step s(m,0x77470c,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x2u,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x77470f
{
Step s(m,0x77470f,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L774713:
// guest 0x774713
{
Step s(m,0x774713,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x774717
{
Step s(m,0x774717,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(4,1),0x1u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77471a
{
Step s(m,0x77471a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L774739;
}
// guest 0x77471c
{
Step s(m,0x77471c,4);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,2);
s.put(20,4,zext(t1,16,32));
s.retire();
}
// guest 0x774720
{
Step s(m,0x774720,4);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0xau,32);
[[maybe_unused]] const Word t1=s.load(t0,2);
s.put(4,4,zext(t1,16,32));
s.retire();
}
// guest 0x774724
{
Step s(m,0x774724,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x774728
{
Step s(m,0x774728,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0xeu,32);
s.put(20,4,t0);
s.retire();
}
// guest 0x77472b
{
Step s(m,0x77472b,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x77472f
{
Step s(m,0x77472f,4);
[[maybe_unused]] const Word t0=add(0xfffffffeu,s.reg(20,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(4,4),0x2u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(4,4,t2);
s.retire();
}
// guest 0x774733
{
Step s(m,0x774733,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x774737
{
Step s(m,0x774737,2);
s.retire();
goto L774745;
}
L774739:
// guest 0x774739
{
Step s(m,0x774739,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(4,1),0x4u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77473c
{
Step s(m,0x77473c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L774745;
}
// guest 0x77473e
{
Step s(m,0x77473e,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0xau,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x774741
{
Step s(m,0x774741,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L774745:
// guest 0x774745
{
Step s(m,0x774745,5);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x1u,32));
s.set_flag(516,((t2^0x1u^(t2-0x1u))>>4)&1);
s.set_flag(523,sborrow(t2,0x1u,32));
[[maybe_unused]] const Word t5=sub(t2,0x1u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x77474a
{
Step s(m,0x77474a,4);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x2u,32);
[[maybe_unused]] const Word t1=s.load(t0,2);
s.put(4,4,zext(t1,16,32));
s.retire();
}
// guest 0x77474e
{
Step s(m,0x77474e,4);
[[maybe_unused]] const Word t0=add(0x2u,s.reg(12,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(4,4),0x2u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(4,4,t2);
s.retire();
}
// guest 0x774752
{
Step s(m,0x774752,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x774756
{
Step s(m,0x774756,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L7747f4;
}
// guest 0x77475c
{
Step s(m,0x77475c,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(12,4,bit_xor(s.reg(12,4),s.reg(12,4),32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77475e
{
Step s(m,0x77475e,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.set_flag(512,less(s.reg(24,4),t0,32));
s.set_flag(516,((s.reg(24,4)^t0^(s.reg(24,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(24,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x774760
{
Step s(m,0x774760,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7747db;
}
L774762:
// guest 0x774762
{
Step s(m,0x774762,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),2);
s.put(4,4,zext(t0,16,32));
s.retire();
}
// guest 0x774765
{
Step s(m,0x774765,3);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x774768
{
Step s(m,0x774768,4);
[[maybe_unused]] const Word t0=mul(s.reg(20,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
[[maybe_unused]] const Word t3=t2;
s.set_flag(512,less(s.reg(4,2),t3,16));
s.set_flag(516,((s.reg(4,2)^t3^(s.reg(4,2)-t3))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,2),t3,16));
[[maybe_unused]] const Word t6=sub(s.reg(4,2),t3,16);
s.set_flag(519,sless(t6,0x0u,16));
s.set_flag(518,equal(t6,0x0u,16));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,16);
[[maybe_unused]] const Word t10=popcount(t9,16);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x77476c
{
Step s(m,0x77476c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L774785;
}
// guest 0x77476e
{
Step s(m,0x77476e,2);
s.put(28,4,s.reg(28,4));
s.retire();
}
L774770:
// guest 0x774770
{
Step s(m,0x774770,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(12,4),s.reg(12,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x774772
{
Step s(m,0x774772,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7747d4;
}
// guest 0x774774
{
Step s(m,0x774774,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x774778
{
Step s(m,0x774778,4);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(12,4,zext(t2,16,32));
s.retire();
}
// guest 0x77477c
{
Step s(m,0x77477c,3);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x77477f
{
Step s(m,0x77477f,4);
[[maybe_unused]] const Word t0=mul(s.reg(20,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
[[maybe_unused]] const Word t3=t2;
s.set_flag(512,less(s.reg(4,2),t3,16));
s.set_flag(516,((s.reg(4,2)^t3^(s.reg(4,2)-t3))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,2),t3,16));
[[maybe_unused]] const Word t6=sub(s.reg(4,2),t3,16);
s.set_flag(519,sless(t6,0x0u,16));
s.set_flag(518,equal(t6,0x0u,16));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,16);
[[maybe_unused]] const Word t10=popcount(t9,16);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x774783
{
Step s(m,0x774783,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L774770;
}
L774785:
// guest 0x774785
{
Step s(m,0x774785,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x774789
{
Step s(m,0x774789,3);
s.set_flag(512,carry(s.reg(12,4),0x1u,32));
s.set_flag(516,((s.reg(12,4)^0x1u^(s.reg(12,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.reg(12,4),0x1u,32));
s.put(12,4,add(s.reg(12,4),0x1u,32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77478c
{
Step s(m,0x77478c,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(s.reg(12,4),t0,32));
s.set_flag(516,((s.reg(12,4)^t0^(s.reg(12,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(12,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(12,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x77478e
{
Step s(m,0x77478e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7747d4;
}
// guest 0x774790
{
Step s(m,0x774790,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x774793
{
Step s(m,0x774793,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x774795
{
Step s(m,0x774795,2);
s.set_flag(512,less(s.reg(4,4),s.reg(8,4),32));
s.set_flag(516,((s.reg(4,4)^s.reg(8,4)^(s.reg(4,4)-s.reg(8,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),s.reg(8,4),32));
s.put(4,4,sub(s.reg(4,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x774797
{
Step s(m,0x774797,3);
s.set_flag(512,carry(s.reg(4,4),0x2u,32));
s.set_flag(516,((s.reg(4,4)^0x2u^(s.reg(4,4)+0x2u))>>4)&1);
s.set_flag(523,scarry(s.reg(4,4),0x2u,32));
s.put(4,4,add(s.reg(4,4),0x2u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77479a
{
Step s(m,0x77479a,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x77479d
{
Step s(m,0x77479d,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7747a1
{
Step s(m,0x7747a1,2);
s.put(8,4,s.reg(4,4));
s.retire();
}
// guest 0x7747a3
{
Step s(m,0x7747a3,2);
s.set_flag(512,less(s.reg(8,4),s.reg(0,4),32));
s.set_flag(516,((s.reg(8,4)^s.reg(0,4)^(s.reg(8,4)-s.reg(0,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),s.reg(0,4),32));
s.put(8,4,sub(s.reg(8,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7747a5
{
Step s(m,0x7747a5,5);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,1);
[[maybe_unused]] const Word t4=bit_and(t3,0x2u,8);
s.set_flag(519,sless(t4,0x0u,8));
s.set_flag(518,equal(t4,0x0u,8));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,8);
[[maybe_unused]] const Word t8=popcount(t7,8);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7747aa
{
Step s(m,0x7747aa,4);
[[maybe_unused]] const Word t0=add(0x2u,s.reg(24,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(8,4),0x2u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(0,4,t2);
s.retire();
}
// guest 0x7747ae
{
Step s(m,0x7747ae,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(28,4),4,t0);
s.retire();
}
// guest 0x7747b0
{
Step s(m,0x7747b0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7747e6;
}
// guest 0x7747b2
{
Step s(m,0x7747b2,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7747b6
{
Step s(m,0x7747b6,3);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x7747b9
{
Step s(m,0x7747b9,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x7747bb
{
Step s(m,0x7747bb,5);
return s.call(0x7746a0,0x773450,0x7747c0);
}
L7747c0:
// guest 0x7747c0
{
Step s(m,0x7747c0,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7747c2
{
Step s(m,0x7747c2,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7748be;
}
// guest 0x7747c8
{
Step s(m,0x7747c8,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7747cc
{
Step s(m,0x7747cc,4);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,2);
s.put(12,4,zext(t2,16,32));
s.retire();
}
// guest 0x7747d0
{
Step s(m,0x7747d0,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
L7747d4:
// guest 0x7747d4
{
Step s(m,0x7747d4,3);
s.set_flag(512,carry(s.reg(24,4),0x2u,32));
s.set_flag(516,((s.reg(24,4)^0x2u^(s.reg(24,4)+0x2u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x2u,32));
s.put(24,4,add(s.reg(24,4),0x2u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7747d7
{
Step s(m,0x7747d7,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.set_flag(512,less(s.reg(24,4),t0,32));
s.set_flag(516,((s.reg(24,4)^t0^(s.reg(24,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(24,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7747d9
{
Step s(m,0x7747d9,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L774762;
}
L7747db:
// guest 0x7747db
{
Step s(m,0x7747db,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7747dc
{
Step s(m,0x7747dc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7747dd
{
Step s(m,0x7747dd,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7747df
{
Step s(m,0x7747df,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7747e0
{
Step s(m,0x7747e0,3);
s.set_flag(512,carry(s.reg(16,4),0x1cu,32));
s.set_flag(516,((s.reg(16,4)^0x1cu^(s.reg(16,4)+0x1cu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x1cu,32));
s.put(16,4,add(s.reg(16,4),0x1cu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7747e3
{
Step s(m,0x7747e3,3);
return s.ret(4);
}
L7747e6:
// guest 0x7747e6
{
Step s(m,0x7747e6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7747e7
{
Step s(m,0x7747e7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7747e8
{
Step s(m,0x7747e8,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x7747ed
{
Step s(m,0x7747ed,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7747ee
{
Step s(m,0x7747ee,3);
s.set_flag(512,carry(s.reg(16,4),0x1cu,32));
s.set_flag(516,((s.reg(16,4)^0x1cu^(s.reg(16,4)+0x1cu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x1cu,32));
s.put(16,4,add(s.reg(16,4),0x1cu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7747f1
{
Step s(m,0x7747f1,3);
return s.ret(4);
}
L7747f4:
// guest 0x7747f4
{
Step s(m,0x7747f4,2);
s.put(12,4,s.reg(4,4));
s.retire();
}
// guest 0x7747f6
{
Step s(m,0x7747f6,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(20,4,bit_xor(s.reg(20,4),s.reg(20,4),32));
s.set_flag(519,sless(s.reg(20,4),0x0u,32));
s.set_flag(518,equal(s.reg(20,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(20,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
L7747f8:
// guest 0x7747f8
{
Step s(m,0x7747f8,4);
[[maybe_unused]] const Word t0=s.load(s.reg(12,4),2);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0x13u,16));
s.set_flag(516,((t1^0x13u^(t1-0x13u))>>4)&1);
s.set_flag(523,sborrow(t1,0x13u,16));
[[maybe_unused]] const Word t4=sub(t1,0x13u,16);
s.set_flag(519,sless(t4,0x0u,16));
s.set_flag(518,equal(t4,0x0u,16));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,16);
[[maybe_unused]] const Word t8=popcount(t7,16);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x7747fc
{
Step s(m,0x7747fc,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L774848;
}
// guest 0x7747fe
{
Step s(m,0x7747fe,4);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x2u,32);
[[maybe_unused]] const Word t1=s.load(t0,2);
s.put(20,4,zext(t1,16,32));
s.retire();
}
L774802:
// guest 0x774802
{
Step s(m,0x774802,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.set_flag(512,less(s.reg(24,4),t0,32));
s.set_flag(516,((s.reg(24,4)^t0^(s.reg(24,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(24,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x774804
{
Step s(m,0x774804,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7747db;
}
L774806:
// guest 0x774806
{
Step s(m,0x774806,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),2);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,s.reg(20,2),16));
s.set_flag(516,((t1^s.reg(20,2)^(t1-s.reg(20,2)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(20,2),16));
[[maybe_unused]] const Word t4=sub(t1,s.reg(20,2),16);
s.set_flag(519,sless(t4,0x0u,16));
s.set_flag(518,equal(t4,0x0u,16));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,16);
[[maybe_unused]] const Word t8=popcount(t7,16);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x774809
{
Step s(m,0x774809,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L77481d;
}
// guest 0x77480b
{
Step s(m,0x77480b,3);
s.set_flag(512,carry(s.reg(24,4),0x2u,32));
s.set_flag(516,((s.reg(24,4)^0x2u^(s.reg(24,4)+0x2u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x2u,32));
s.put(24,4,add(s.reg(24,4),0x2u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77480e
{
Step s(m,0x77480e,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.set_flag(512,less(s.reg(24,4),t0,32));
s.set_flag(516,((s.reg(24,4)^t0^(s.reg(24,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(24,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x774810
{
Step s(m,0x774810,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L774806;
}
// guest 0x774812
{
Step s(m,0x774812,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x774813
{
Step s(m,0x774813,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x774814
{
Step s(m,0x774814,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x774816
{
Step s(m,0x774816,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x774817
{
Step s(m,0x774817,3);
s.set_flag(512,carry(s.reg(16,4),0x1cu,32));
s.set_flag(516,((s.reg(16,4)^0x1cu^(s.reg(16,4)+0x1cu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x1cu,32));
s.put(16,4,add(s.reg(16,4),0x1cu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77481a
{
Step s(m,0x77481a,3);
return s.ret(4);
}
L77481d:
// guest 0x77481d
{
Step s(m,0x77481d,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.set_flag(512,less(s.reg(24,4),t0,32));
s.set_flag(516,((s.reg(24,4)^t0^(s.reg(24,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(24,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x77481f
{
Step s(m,0x77481f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7747db;
}
// guest 0x774821
{
Step s(m,0x774821,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x774824
{
Step s(m,0x774824,3);
s.set_flag(512,carry(s.reg(24,4),0x2u,32));
s.set_flag(516,((s.reg(24,4)^0x2u^(s.reg(24,4)+0x2u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x2u,32));
s.put(24,4,add(s.reg(24,4),0x2u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x774827
{
Step s(m,0x774827,5);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,1);
[[maybe_unused]] const Word t4=bit_and(t3,0x2u,8);
s.set_flag(519,sless(t4,0x0u,8));
s.set_flag(518,equal(t4,0x0u,8));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,8);
[[maybe_unused]] const Word t8=popcount(t7,8);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77482c
{
Step s(m,0x77482c,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(28,4),4,t0);
s.retire();
}
// guest 0x77482e
{
Step s(m,0x77482e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7747e6;
}
// guest 0x774830
{
Step s(m,0x774830,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x4u,32);
s.put(8,4,t0);
s.retire();
}
// guest 0x774833
{
Step s(m,0x774833,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x774835
{
Step s(m,0x774835,5);
return s.call(0x7746a0,0x773450,0x77483a);
}
L77483a:
// guest 0x77483a
{
Step s(m,0x77483a,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77483c
{
Step s(m,0x77483c,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7748be;
}
// guest 0x774842
{
Step s(m,0x774842,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x774846
{
Step s(m,0x774846,2);
s.retire();
goto L774802;
}
L774848:
// guest 0x774848
{
Step s(m,0x774848,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,s.reg(20,4),32));
s.set_flag(516,((t2^s.reg(20,4)^(t2-s.reg(20,4)))>>4)&1);
s.set_flag(523,sborrow(t2,s.reg(20,4),32));
[[maybe_unused]] const Word t5=sub(t2,s.reg(20,4),32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x77484c
{
Step s(m,0x77484c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L77489d;
}
// guest 0x77484e
{
Step s(m,0x77484e,2);
s.put(28,4,s.reg(28,4));
s.retire();
}
L774850:
// guest 0x774850
{
Step s(m,0x774850,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.set_flag(512,less(s.reg(24,4),t0,32));
s.set_flag(516,((s.reg(24,4)^t0^(s.reg(24,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(24,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x774852
{
Step s(m,0x774852,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7747db;
}
L774854:
// guest 0x774854
{
Step s(m,0x774854,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),2);
s.put(12,2,t0);
s.retire();
}
// guest 0x774857
{
Step s(m,0x774857,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x77485b
{
Step s(m,0x77485b,5);
return s.call(0x7746a0,0x7730f0,0x774860);
}
L774860:
// guest 0x774860
{
Step s(m,0x774860,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x774862
{
Step s(m,0x774862,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L774876;
}
// guest 0x774864
{
Step s(m,0x774864,3);
s.set_flag(512,carry(s.reg(24,4),0x2u,32));
s.set_flag(516,((s.reg(24,4)^0x2u^(s.reg(24,4)+0x2u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x2u,32));
s.put(24,4,add(s.reg(24,4),0x2u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x774867
{
Step s(m,0x774867,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(24,4),t2,32));
s.set_flag(516,((s.reg(24,4)^t2^(s.reg(24,4)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t2,32));
[[maybe_unused]] const Word t5=sub(s.reg(24,4),t2,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x77486b
{
Step s(m,0x77486b,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L774854;
}
// guest 0x77486d
{
Step s(m,0x77486d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x77486e
{
Step s(m,0x77486e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x77486f
{
Step s(m,0x77486f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x774870
{
Step s(m,0x774870,3);
s.set_flag(512,carry(s.reg(16,4),0x1cu,32));
s.set_flag(516,((s.reg(16,4)^0x1cu^(s.reg(16,4)+0x1cu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x1cu,32));
s.put(16,4,add(s.reg(16,4),0x1cu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x774873
{
Step s(m,0x774873,3);
return s.ret(4);
}
L774876:
// guest 0x774876
{
Step s(m,0x774876,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(24,4),t2,32));
s.set_flag(516,((s.reg(24,4)^t2^(s.reg(24,4)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t2,32));
[[maybe_unused]] const Word t5=sub(s.reg(24,4),t2,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x77487a
{
Step s(m,0x77487a,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7747db;
}
// guest 0x774880
{
Step s(m,0x774880,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x774884
{
Step s(m,0x774884,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x774886
{
Step s(m,0x774886,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x774889
{
Step s(m,0x774889,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(28,4),4,t0);
s.retire();
}
// guest 0x77488b
{
Step s(m,0x77488b,5);
return s.call(0x7746a0,0x773450,0x774890);
}
L774890:
// guest 0x774890
{
Step s(m,0x774890,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x774892
{
Step s(m,0x774892,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7748be;
}
// guest 0x774894
{
Step s(m,0x774894,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x774898
{
Step s(m,0x774898,3);
s.set_flag(512,carry(s.reg(24,4),0x2u,32));
s.set_flag(516,((s.reg(24,4)^0x2u^(s.reg(24,4)+0x2u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x2u,32));
s.put(24,4,add(s.reg(24,4),0x2u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77489b
{
Step s(m,0x77489b,2);
s.retire();
goto L774850;
}
L77489d:
// guest 0x77489d
{
Step s(m,0x77489d,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(24,4),t2,32));
s.set_flag(516,((s.reg(24,4)^t2^(s.reg(24,4)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t2,32));
[[maybe_unused]] const Word t5=sub(s.reg(24,4),t2,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x7748a1
{
Step s(m,0x7748a1,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L7748be;
}
L7748a3:
// guest 0x7748a3
{
Step s(m,0x7748a3,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(28,4),4,t0);
s.retire();
}
// guest 0x7748a5
{
Step s(m,0x7748a5,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7748a8
{
Step s(m,0x7748a8,2);
s.put(8,4,s.reg(12,4));
s.retire();
}
// guest 0x7748aa
{
Step s(m,0x7748aa,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x7748ac
{
Step s(m,0x7748ac,3);
s.set_flag(512,carry(s.reg(24,4),0x2u,32));
s.set_flag(516,((s.reg(24,4)^0x2u^(s.reg(24,4)+0x2u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x2u,32));
s.put(24,4,add(s.reg(24,4),0x2u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7748af
{
Step s(m,0x7748af,5);
return s.call(0x7746a0,0x773450,0x7748b4);
}
L7748b4:
// guest 0x7748b4
{
Step s(m,0x7748b4,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7748b6
{
Step s(m,0x7748b6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7748be;
}
// guest 0x7748b8
{
Step s(m,0x7748b8,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(24,4),t2,32));
s.set_flag(516,((s.reg(24,4)^t2^(s.reg(24,4)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t2,32));
[[maybe_unused]] const Word t5=sub(s.reg(24,4),t2,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x7748bc
{
Step s(m,0x7748bc,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7748a3;
}
L7748be:
// guest 0x7748be
{
Step s(m,0x7748be,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7748bf
{
Step s(m,0x7748bf,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7748c0
{
Step s(m,0x7748c0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7748c1
{
Step s(m,0x7748c1,3);
s.set_flag(512,carry(s.reg(16,4),0x1cu,32));
s.set_flag(516,((s.reg(16,4)^0x1cu^(s.reg(16,4)+0x1cu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x1cu,32));
s.put(16,4,add(s.reg(16,4),0x1cu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7748c4
{
Step s(m,0x7748c4,3);
return s.ret(4);
}
}
Transfer fn_774ab0(Machine& m,u32 pc){
switch(pc){
case 0x774ab0:goto L774ab0;
case 0x774ac6:goto L774ac6;
case 0x774ae0:goto L774ae0;
default: throw Fault{Stop::unknown_pc,pc};
}
L774ab0:
// guest 0x774ab0
{
Step s(m,0x774ab0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x774ab1
{
Step s(m,0x774ab1,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x774ab2
{
Step s(m,0x774ab2,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x774ab3
{
Step s(m,0x774ab3,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x774ab7
{
Step s(m,0x774ab7,5);
[[maybe_unused]] const Word t0=0x35cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x774abc
{
Step s(m,0x774abc,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x774abe
{
Step s(m,0x774abe,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x774abf
{
Step s(m,0x774abf,2);
s.put(12,4,s.reg(0,4));
s.retire();
}
// guest 0x774ac1
{
Step s(m,0x774ac1,5);
return s.call(0x774ab0,0x695020,0x774ac6);
}
L774ac6:
// guest 0x774ac6
{
Step s(m,0x774ac6,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_or(s.reg(0,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x774ac9
{
Step s(m,0x774ac9,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x24u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x774acc
{
Step s(m,0x774acc,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x20u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x774acf
{
Step s(m,0x774acf,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x774ad3
{
Step s(m,0x774ad3,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x774ad4
{
Step s(m,0x774ad4,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x774ad8
{
Step s(m,0x774ad8,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x774ad9
{
Step s(m,0x774ad9,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x774adb
{
Step s(m,0x774adb,5);
return s.call(0x774ab0,0x774990,0x774ae0);
}
L774ae0:
// guest 0x774ae0
{
Step s(m,0x774ae0,3);
s.set_flag(512,carry(s.reg(16,4),0x14u,32));
s.set_flag(516,((s.reg(16,4)^0x14u^(s.reg(16,4)+0x14u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x14u,32));
s.put(16,4,add(s.reg(16,4),0x14u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x774ae3
{
Step s(m,0x774ae3,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x774ae5
{
Step s(m,0x774ae5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L774aed;
}
// guest 0x774ae7
{
Step s(m,0x774ae7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x774ae8
{
Step s(m,0x774ae8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x774ae9
{
Step s(m,0x774ae9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x774aea
{
Step s(m,0x774aea,3);
return s.ret(8);
}
L774aed:
// guest 0x774aed
{
Step s(m,0x774aed,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(12,4),s.reg(12,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x774aef
{
Step s(m,0x774aef,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x774af3
{
Step s(m,0x774af3,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L774af9;
}
// guest 0x774af5
{
Step s(m,0x774af5,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(12,4,bit_xor(s.reg(12,4),s.reg(12,4),32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x774af7
{
Step s(m,0x774af7,2);
s.retire();
goto L774aff;
}
L774af9:
// guest 0x774af9
{
Step s(m,0x774af9,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(s.reg(12,4),t0,32));
s.set_flag(516,((s.reg(12,4)^t0^(s.reg(12,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(12,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(12,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x774afb
{
Step s(m,0x774afb,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L774aff;
}
// guest 0x774afd
{
Step s(m,0x774afd,2);
s.put(12,4,s.reg(4,4));
s.retire();
}
L774aff:
// guest 0x774aff
{
Step s(m,0x774aff,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(20,4),s.reg(20,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x774b01
{
Step s(m,0x774b01,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L774b07;
}
// guest 0x774b03
{
Step s(m,0x774b03,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(20,4,bit_xor(s.reg(20,4),s.reg(20,4),32));
s.set_flag(519,sless(s.reg(20,4),0x0u,32));
s.set_flag(518,equal(s.reg(20,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(20,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x774b05
{
Step s(m,0x774b05,2);
s.retire();
goto L774b0d;
}
L774b07:
// guest 0x774b07
{
Step s(m,0x774b07,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(s.reg(20,4),t0,32));
s.set_flag(516,((s.reg(20,4)^t0^(s.reg(20,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(20,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(20,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x774b09
{
Step s(m,0x774b09,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L774b0d;
}
// guest 0x774b0b
{
Step s(m,0x774b0b,2);
s.put(20,4,s.reg(4,4));
s.retire();
}
L774b0d:
// guest 0x774b0d
{
Step s(m,0x774b0d,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x774b11
{
Step s(m,0x774b11,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x774b14
{
Step s(m,0x774b14,2);
s.put(8,4,s.reg(4,4));
s.retire();
}
// guest 0x774b16
{
Step s(m,0x774b16,3);
[[maybe_unused]] const Word t0=sext(s.reg(4,4),32,64);
[[maybe_unused]] const Word t1=sext(s.reg(20,4),32,64);
[[maybe_unused]] const Word t2=mul(t0,t1,64);
s.put(4,4,subpiece(t2,0x0u,32));
[[maybe_unused]] const Word t4=subpiece(t2,0x4u,32);
[[maybe_unused]] const Word t5=sext(s.reg(4,4),32,64);
s.set_flag(512,not_equal(t5,t2,64));
s.set_flag(523,s.flag(512));
s.invalidate(514);
s.invalidate(516);
s.invalidate(518);
s.invalidate(519);
s.retire();
}
// guest 0x774b19
{
Step s(m,0x774b19,3);
[[maybe_unused]] const Word t0=sext(s.reg(8,4),32,64);
[[maybe_unused]] const Word t1=sext(s.reg(12,4),32,64);
[[maybe_unused]] const Word t2=mul(t0,t1,64);
s.put(8,4,subpiece(t2,0x0u,32));
[[maybe_unused]] const Word t4=subpiece(t2,0x4u,32);
[[maybe_unused]] const Word t5=sext(s.reg(8,4),32,64);
s.set_flag(512,not_equal(t5,t2,64));
s.set_flag(523,s.flag(512));
s.invalidate(514);
s.invalidate(516);
s.invalidate(518);
s.invalidate(519);
s.retire();
}
// guest 0x774b1c
{
Step s(m,0x774b1c,2);
s.set_flag(512,carry(s.reg(8,4),s.reg(0,4),32));
s.set_flag(516,((s.reg(8,4)^s.reg(0,4)^(s.reg(8,4)+s.reg(0,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(8,4),s.reg(0,4),32));
s.put(8,4,add(s.reg(8,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x774b1e
{
Step s(m,0x774b1e,2);
s.set_flag(512,carry(s.reg(4,4),s.reg(0,4),32));
s.set_flag(516,((s.reg(4,4)^s.reg(0,4)^(s.reg(4,4)+s.reg(0,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(4,4),s.reg(0,4),32));
s.put(4,4,add(s.reg(4,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x774b20
{
Step s(m,0x774b20,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x774b23
{
Step s(m,0x774b23,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x774b27
{
Step s(m,0x774b27,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x774b2a
{
Step s(m,0x774b2a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x774b2d
{
Step s(m,0x774b2d,3);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.set_flag(512,carry(t0,0x1u,32));
s.set_flag(516,((t0^0x1u^(t0+0x1u))>>4)&1);
s.set_flag(523,scarry(t0,0x1u,32));
[[maybe_unused]] const Word t3=add(t0,0x1u,32);
s.store(s.reg(28,4),4,t3);
[[maybe_unused]] const Word t5=s.load(s.reg(28,4),4);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x774b30
{
Step s(m,0x774b30,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x774b33
{
Step s(m,0x774b33,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x774b36
{
Step s(m,0x774b36,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x774b39
{
Step s(m,0x774b39,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x774b3c
{
Step s(m,0x774b3c,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,1),0x4u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x774b3e
{
Step s(m,0x774b3e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L774b52;
}
// guest 0x774b40
{
Step s(m,0x774b40,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x774b41
{
Step s(m,0x774b41,10);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x358u,32);
[[maybe_unused]] const Word t1=0x770ef0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x774b4b
{
Step s(m,0x774b4b,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x774b4d
{
Step s(m,0x774b4d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x774b4e
{
Step s(m,0x774b4e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x774b4f
{
Step s(m,0x774b4f,3);
return s.ret(8);
}
L774b52:
// guest 0x774b52
{
Step s(m,0x774b52,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,1),0x20u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x774b54
{
Step s(m,0x774b54,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L774b68;
}
// guest 0x774b56
{
Step s(m,0x774b56,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x774b57
{
Step s(m,0x774b57,10);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x358u,32);
[[maybe_unused]] const Word t1=0x770f10u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x774b61
{
Step s(m,0x774b61,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x774b63
{
Step s(m,0x774b63,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x774b64
{
Step s(m,0x774b64,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x774b65
{
Step s(m,0x774b65,3);
return s.ret(8);
}
L774b68:
// guest 0x774b68
{
Step s(m,0x774b68,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x774b69
{
Step s(m,0x774b69,10);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x358u,32);
[[maybe_unused]] const Word t1=0x770ed0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x774b73
{
Step s(m,0x774b73,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x774b75
{
Step s(m,0x774b75,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x774b76
{
Step s(m,0x774b76,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x774b77
{
Step s(m,0x774b77,3);
return s.ret(8);
}
}
Transfer fn_775580(Machine& m,u32 pc){
switch(pc){
case 0x775580:goto L775580;
case 0x7755c8:goto L7755c8;
case 0x7755fe:goto L7755fe;
case 0x775607:goto L775607;
case 0x775642:goto L775642;
case 0x77564f:goto L77564f;
case 0x775657:goto L775657;
case 0x775687:goto L775687;
case 0x775692:goto L775692;
case 0x77569c:goto L77569c;
default: throw Fault{Stop::unknown_pc,pc};
}
L775580:
// guest 0x775580
{
Step s(m,0x775580,3);
s.set_flag(512,less(s.reg(16,4),0x1cu,32));
s.set_flag(516,((s.reg(16,4)^0x1cu^(s.reg(16,4)-0x1cu))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0x1cu,32));
s.put(16,4,sub(s.reg(16,4),0x1cu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x775583
{
Step s(m,0x775583,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x775584
{
Step s(m,0x775584,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x775588
{
Step s(m,0x775588,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x775589
{
Step s(m,0x775589,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x77558d
{
Step s(m,0x77558d,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77558e
{
Step s(m,0x77558e,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x775592
{
Step s(m,0x775592,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x775593
{
Step s(m,0x775593,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x775597
{
Step s(m,0x775597,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x775598
{
Step s(m,0x775598,4);
[[maybe_unused]] const Word t0=add(0x38u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x77559c
{
Step s(m,0x77559c,5);
[[maybe_unused]] const Word t0=0xa1baf0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7755a1
{
Step s(m,0x7755a1,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x7755a5
{
Step s(m,0x7755a5,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7755a6
{
Step s(m,0x7755a6,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7755aa
{
Step s(m,0x7755aa,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7755ab
{
Step s(m,0x7755ab,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(28,4,bit_xor(s.reg(28,4),s.reg(28,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7755ad
{
Step s(m,0x7755ad,5);
[[maybe_unused]] const Word t0=0x980e14u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7755b2
{
Step s(m,0x7755b2,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7755b3
{
Step s(m,0x7755b3,4);
[[maybe_unused]] const Word t0=add(0x3cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7755b7
{
Step s(m,0x7755b7,4);
[[maybe_unused]] const Word t0=add(0x40u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7755bb
{
Step s(m,0x7755bb,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7755bf
{
Step s(m,0x7755bf,4);
[[maybe_unused]] const Word t0=add(0x30u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7755c3
{
Step s(m,0x7755c3,5);
return s.call(0x775580,0x6e7cb0,0x7755c8);
}
L7755c8:
// guest 0x7755c8
{
Step s(m,0x7755c8,3);
s.set_flag(512,carry(s.reg(16,4),0x24u,32));
s.set_flag(516,((s.reg(16,4)^0x24u^(s.reg(16,4)+0x24u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x24u,32));
s.put(16,4,add(s.reg(16,4),0x24u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7755cb
{
Step s(m,0x7755cb,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7755cd
{
Step s(m,0x7755cd,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7755d4;
}
// guest 0x7755cf
{
Step s(m,0x7755cf,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7755d0
{
Step s(m,0x7755d0,3);
s.set_flag(512,carry(s.reg(16,4),0x1cu,32));
s.set_flag(516,((s.reg(16,4)^0x1cu^(s.reg(16,4)+0x1cu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x1cu,32));
s.put(16,4,add(s.reg(16,4),0x1cu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7755d3
{
Step s(m,0x7755d3,1);
return s.ret(0);
}
L7755d4:
// guest 0x7755d4
{
Step s(m,0x7755d4,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7755d8
{
Step s(m,0x7755d8,6);
s.put(8,4,s.load(0xa3d4acu,4));
s.retire();
}
// guest 0x7755de
{
Step s(m,0x7755de,5);
s.put(0,4,s.load(0xa3d4a8u,4));
s.retire();
}
// guest 0x7755e3
{
Step s(m,0x7755e3,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7755e4
{
Step s(m,0x7755e4,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x7755e7
{
Step s(m,0x7755e7,3);
[[maybe_unused]] const Word t0=sext(s.reg(8,4),32,64);
[[maybe_unused]] const Word t1=sext(s.reg(20,4),32,64);
[[maybe_unused]] const Word t2=mul(t0,t1,64);
s.put(8,4,subpiece(t2,0x0u,32));
[[maybe_unused]] const Word t4=subpiece(t2,0x4u,32);
[[maybe_unused]] const Word t5=sext(s.reg(8,4),32,64);
s.set_flag(512,not_equal(t5,t2,64));
s.set_flag(523,s.flag(512));
s.invalidate(514);
s.invalidate(516);
s.invalidate(518);
s.invalidate(519);
s.retire();
}
// guest 0x7755ea
{
Step s(m,0x7755ea,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7755eb
{
Step s(m,0x7755eb,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7755ec
{
Step s(m,0x7755ec,4);
[[maybe_unused]] const Word t0=add(0x3u,s.reg(8,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(4,4,t2);
s.retire();
}
// guest 0x7755f0
{
Step s(m,0x7755f0,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,4,bit_and(s.reg(4,4),0xfffffffcu,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7755f3
{
Step s(m,0x7755f3,5);
[[maybe_unused]] const Word t0=0xa3d498u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7755f8
{
Step s(m,0x7755f8,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7755f9
{
Step s(m,0x7755f9,5);
return s.call(0x775580,0x723860,0x7755fe);
}
L7755fe:
// guest 0x7755fe
{
Step s(m,0x7755fe,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x775601
{
Step s(m,0x775601,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x775602
{
Step s(m,0x775602,5);
return s.call(0x775580,0x6ddd50,0x775607);
}
L775607:
// guest 0x775607
{
Step s(m,0x775607,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x775609
{
Step s(m,0x775609,3);
s.set_flag(512,carry(s.reg(16,4),0xcu,32));
s.set_flag(516,((s.reg(16,4)^0xcu^(s.reg(16,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0xcu,32));
s.put(16,4,add(s.reg(16,4),0xcu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77560c
{
Step s(m,0x77560c,2);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.set_flag(512,less(s.reg(24,4),t0,32));
s.set_flag(516,((s.reg(24,4)^t0^(s.reg(24,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(24,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x77560e
{
Step s(m,0x77560e,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L77569f;
}
// guest 0x775614
{
Step s(m,0x775614,2);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.set_flag(512,less(s.reg(20,4),t0,32));
s.set_flag(516,((s.reg(20,4)^t0^(s.reg(20,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(20,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(20,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x775616
{
Step s(m,0x775616,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x24u,32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x775619
{
Step s(m,0x775619,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L77568d;
}
// guest 0x77561b
{
Step s(m,0x77561b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x28u,32);
s.put(8,4,t0);
s.retire();
}
// guest 0x77561e
{
Step s(m,0x77561e,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x775622
{
Step s(m,0x775622,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
L775623:
// guest 0x775623
{
Step s(m,0x775623,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x775627
{
Step s(m,0x775627,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x77562a
{
Step s(m,0x77562a,3);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,4);
s.put(12,4,t2);
s.retire();
}
// guest 0x77562d
{
Step s(m,0x77562d,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x775630
{
Step s(m,0x775630,5);
s.set_flag(512,less(s.reg(0,4),0xa1e7e8u,32));
s.set_flag(516,((s.reg(0,4)^0xa1e7e8u^(s.reg(0,4)-0xa1e7e8u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa1e7e8u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa1e7e8u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x775635
{
Step s(m,0x775635,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L775651;
}
// guest 0x775637
{
Step s(m,0x775637,5);
[[maybe_unused]] const Word t0=0xa1e7e8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77563c
{
Step s(m,0x77563c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77563d
{
Step s(m,0x77563d,5);
return s.call(0x775580,0x6d5670,0x775642);
}
L775642:
// guest 0x775642
{
Step s(m,0x775642,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x775645
{
Step s(m,0x775645,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x775647
{
Step s(m,0x775647,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L775651;
}
// guest 0x775649
{
Step s(m,0x775649,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77564a
{
Step s(m,0x77564a,5);
return s.call(0x775580,0x710a90,0x77564f);
}
L77564f:
// guest 0x77564f
{
Step s(m,0x77564f,2);
s.retire();
goto L775657;
}
L775651:
// guest 0x775651
{
Step s(m,0x775651,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x775652
{
Step s(m,0x775652,5);
return s.call(0x775580,0x7051a0,0x775657);
}
L775657:
// guest 0x775657
{
Step s(m,0x775657,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x77565b
{
Step s(m,0x77565b,3);
s.put(4,4,zext(s.reg(0,2),16,32));
s.retire();
}
// guest 0x77565e
{
Step s(m,0x77565e,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x775661
{
Step s(m,0x775661,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(s.reg(4,4),t0,32));
s.set_flag(516,((s.reg(4,4)^t0^(s.reg(4,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(4,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x775663
{
Step s(m,0x775663,3);
[[maybe_unused]] const Word t0=s.reg(0,2);
s.store(s.reg(8,4),2,t0);
s.retire();
}
// guest 0x775666
{
Step s(m,0x775666,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L775676;
}
// guest 0x775668
{
Step s(m,0x775668,5);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,0x2u,32));
s.set_flag(516,((t1^0x2u^(t1+0x2u))>>4)&1);
s.set_flag(523,scarry(t1,0x2u,32));
[[maybe_unused]] const Word t4=add(t1,0x2u,32);
s.store(t0,4,t4);
[[maybe_unused]] const Word t6=s.load(t0,4);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x77566d
{
Step s(m,0x77566d,3);
s.set_flag(512,carry(s.reg(28,4),0x1u,32));
s.set_flag(516,((s.reg(28,4)^0x1u^(s.reg(28,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.reg(28,4),0x1u,32));
s.put(28,4,add(s.reg(28,4),0x1u,32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x775670
{
Step s(m,0x775670,2);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.set_flag(512,less(s.reg(28,4),t0,32));
s.set_flag(516,((s.reg(28,4)^t0^(s.reg(28,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(28,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x775672
{
Step s(m,0x775672,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L775623;
}
// guest 0x775674
{
Step s(m,0x775674,2);
s.retire();
goto L77568a;
}
L775676:
// guest 0x775676
{
Step s(m,0x775676,6);
s.put(8,4,s.load(0xa18598u,4));
s.retire();
}
// guest 0x77567c
{
Step s(m,0x77567c,5);
[[maybe_unused]] const Word t0=0x980de8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x775681
{
Step s(m,0x775681,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x775682
{
Step s(m,0x775682,5);
return s.call(0x775580,0x6e0f80,0x775687);
}
L775687:
// guest 0x775687
{
Step s(m,0x775687,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L77568a:
// guest 0x77568a
{
Step s(m,0x77568a,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(28,4,bit_xor(s.reg(28,4),s.reg(28,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77568c
{
Step s(m,0x77568c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
L77568d:
// guest 0x77568d
{
Step s(m,0x77568d,5);
return s.call(0x775580,0x6e0fc0,0x775692);
}
L775692:
// guest 0x775692
{
Step s(m,0x775692,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x775694
{
Step s(m,0x775694,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7756a8;
}
// guest 0x775696
{
Step s(m,0x775696,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x775697
{
Step s(m,0x775697,5);
return s.call(0x775580,0x7239c0,0x77569c);
}
L77569c:
// guest 0x77569c
{
Step s(m,0x77569c,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L77569f:
// guest 0x77569f
{
Step s(m,0x77569f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7756a0
{
Step s(m,0x7756a0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7756a1
{
Step s(m,0x7756a1,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7756a3
{
Step s(m,0x7756a3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7756a4
{
Step s(m,0x7756a4,3);
s.set_flag(512,carry(s.reg(16,4),0x1cu,32));
s.set_flag(516,((s.reg(16,4)^0x1cu^(s.reg(16,4)+0x1cu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x1cu,32));
s.put(16,4,add(s.reg(16,4),0x1cu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7756a7
{
Step s(m,0x7756a7,1);
return s.ret(0);
}
L7756a8:
// guest 0x7756a8
{
Step s(m,0x7756a8,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7756ac
{
Step s(m,0x7756ac,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,0x1u,32));
s.set_flag(516,((t0^0x1u^(t0+0x1u))>>4)&1);
s.set_flag(523,scarry(t0,0x1u,32));
[[maybe_unused]] const Word t3=add(t0,0x1u,32);
s.store(s.reg(0,4),4,t3);
[[maybe_unused]] const Word t5=s.load(s.reg(0,4),4);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x7756af
{
Step s(m,0x7756af,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7756b3
{
Step s(m,0x7756b3,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7756b6
{
Step s(m,0x7756b6,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7756ba
{
Step s(m,0x7756ba,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7756bd
{
Step s(m,0x7756bd,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7756c1
{
Step s(m,0x7756c1,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7756c4
{
Step s(m,0x7756c4,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7756c8
{
Step s(m,0x7756c8,2);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.set_flag(512,less(s.reg(0,4),t0,32));
s.set_flag(516,((s.reg(0,4)^t0^(s.reg(0,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(0,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7756ca
{
Step s(m,0x7756ca,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7756d3;
}
// guest 0x7756cc
{
Step s(m,0x7756cc,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,0x1u,32));
s.set_flag(516,((t0^0x1u^(t0+0x1u))>>4)&1);
s.set_flag(523,scarry(t0,0x1u,32));
[[maybe_unused]] const Word t3=add(t0,0x1u,32);
s.store(s.reg(0,4),4,t3);
[[maybe_unused]] const Word t5=s.load(s.reg(0,4),4);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x7756cf
{
Step s(m,0x7756cf,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
L7756d3:
// guest 0x7756d3
{
Step s(m,0x7756d3,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7756d6
{
Step s(m,0x7756d6,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7756da
{
Step s(m,0x7756da,2);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.set_flag(512,less(s.reg(0,4),t0,32));
s.set_flag(516,((s.reg(0,4)^t0^(s.reg(0,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(0,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7756dc
{
Step s(m,0x7756dc,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7756e5;
}
// guest 0x7756de
{
Step s(m,0x7756de,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,0x1u,32));
s.set_flag(516,((t0^0x1u^(t0+0x1u))>>4)&1);
s.set_flag(523,scarry(t0,0x1u,32));
[[maybe_unused]] const Word t3=add(t0,0x1u,32);
s.store(s.reg(0,4),4,t3);
[[maybe_unused]] const Word t5=s.load(s.reg(0,4),4);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x7756e1
{
Step s(m,0x7756e1,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
L7756e5:
// guest 0x7756e5
{
Step s(m,0x7756e5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7756e8
{
Step s(m,0x7756e8,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x20u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7756eb
{
Step s(m,0x7756eb,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x7756ed
{
Step s(m,0x7756ed,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7756ee
{
Step s(m,0x7756ee,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7756ef
{
Step s(m,0x7756ef,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7756f0
{
Step s(m,0x7756f0,3);
s.set_flag(512,carry(s.reg(16,4),0x1cu,32));
s.set_flag(516,((s.reg(16,4)^0x1cu^(s.reg(16,4)+0x1cu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x1cu,32));
s.put(16,4,add(s.reg(16,4),0x1cu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7756f3
{
Step s(m,0x7756f3,1);
return s.ret(0);
}
}
Transfer fn_775830(Machine& m,u32 pc){
switch(pc){
case 0x775830:goto L775830;
case 0x775836:goto L775836;
case 0x775864:goto L775864;
case 0x77587f:goto L77587f;
default: throw Fault{Stop::unknown_pc,pc};
}
L775830:
// guest 0x775830
{
Step s(m,0x775830,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x775831
{
Step s(m,0x775831,5);
return s.call(0x775830,0x775770,0x775836);
}
L775836:
// guest 0x775836
{
Step s(m,0x775836,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x775839
{
Step s(m,0x775839,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77583b
{
Step s(m,0x77583b,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L77586e;
}
// guest 0x77583d
{
Step s(m,0x77583d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x24u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(0,4),t2,32));
s.set_flag(516,((s.reg(0,4)^t2^(s.reg(0,4)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),t2,32));
[[maybe_unused]] const Word t5=sub(s.reg(0,4),t2,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x775840
{
Step s(m,0x775840,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L77586e;
}
// guest 0x775842
{
Step s(m,0x775842,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x775845
{
Step s(m,0x775845,6);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.set_flag(512,less(t0,0xa163b8u,32));
s.set_flag(516,((t0^0xa163b8u^(t0-0xa163b8u))>>4)&1);
s.set_flag(523,sborrow(t0,0xa163b8u,32));
[[maybe_unused]] const Word t3=sub(t0,0xa163b8u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x77584b
{
Step s(m,0x77584b,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x77584e
{
Step s(m,0x77584e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L775868;
}
// guest 0x775850
{
Step s(m,0x775850,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(24,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,4);
s.put(0,4,t3);
s.retire();
}
// guest 0x775854
{
Step s(m,0x775854,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x775856
{
Step s(m,0x775856,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L775868;
}
// guest 0x775858
{
Step s(m,0x775858,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(24,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,4);
s.put(4,4,t3);
s.retire();
}
// guest 0x77585c
{
Step s(m,0x77585c,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77585d
{
Step s(m,0x77585d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77585e
{
Step s(m,0x77585e,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77585f
{
Step s(m,0x77585f,5);
return s.call(0x775830,0x703210,0x775864);
}
L775864:
// guest 0x775864
{
Step s(m,0x775864,3);
s.set_flag(512,carry(s.reg(16,4),0xcu,32));
s.set_flag(516,((s.reg(16,4)^0xcu^(s.reg(16,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0xcu,32));
s.put(16,4,add(s.reg(16,4),0xcu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x775867
{
Step s(m,0x775867,1);
return s.ret(0);
}
L775868:
// guest 0x775868
{
Step s(m,0x775868,3);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.set_flag(512,carry(t0,0x1u,32));
s.set_flag(516,((t0^0x1u^(t0+0x1u))>>4)&1);
s.set_flag(523,scarry(t0,0x1u,32));
[[maybe_unused]] const Word t3=add(t0,0x1u,32);
s.store(s.reg(28,4),4,t3);
[[maybe_unused]] const Word t5=s.load(s.reg(28,4),4);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x77586b
{
Step s(m,0x77586b,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x77586d
{
Step s(m,0x77586d,1);
return s.ret(0);
}
L77586e:
// guest 0x77586e
{
Step s(m,0x77586e,6);
s.put(8,4,s.load(0xa17ca4u,4));
s.retire();
}
// guest 0x775874
{
Step s(m,0x775874,5);
[[maybe_unused]] const Word t0=0x980e20u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x775879
{
Step s(m,0x775879,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77587a
{
Step s(m,0x77587a,5);
return s.call(0x775830,0x6e0f80,0x77587f);
}
L77587f:
// guest 0x77587f
{
Step s(m,0x77587f,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x775882
{
Step s(m,0x775882,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x775884
{
Step s(m,0x775884,1);
return s.ret(0);
}
}
Transfer fn_776390(Machine& m,u32 pc){
switch(pc){
case 0x776390:goto L776390;
case 0x7763c0:goto L7763c0;
case 0x7763dd:goto L7763dd;
case 0x7763e6:goto L7763e6;
case 0x776411:goto L776411;
case 0x77641f:goto L77641f;
default: throw Fault{Stop::unknown_pc,pc};
}
L776390:
// guest 0x776390
{
Step s(m,0x776390,3);
s.set_flag(512,less(s.reg(16,4),0xcu,32));
s.set_flag(516,((s.reg(16,4)^0xcu^(s.reg(16,4)-0xcu))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0xcu,32));
s.put(16,4,sub(s.reg(16,4),0xcu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776393
{
Step s(m,0x776393,3);
s.put(0,4,s.reg(16,4));
s.retire();
}
// guest 0x776396
{
Step s(m,0x776396,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776397
{
Step s(m,0x776397,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x77639b
{
Step s(m,0x77639b,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x77639f
{
Step s(m,0x77639f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7763a0
{
Step s(m,0x7763a0,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7763a4
{
Step s(m,0x7763a4,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7763a5
{
Step s(m,0x7763a5,5);
[[maybe_unused]] const Word t0=0x980ebcu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7763aa
{
Step s(m,0x7763aa,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7763ab
{
Step s(m,0x7763ab,8);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7763b3
{
Step s(m,0x7763b3,8);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x7fffffffu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7763bb
{
Step s(m,0x7763bb,5);
return s.call(0x776390,0x6e7cb0,0x7763c0);
}
L7763c0:
// guest 0x7763c0
{
Step s(m,0x7763c0,3);
s.set_flag(512,carry(s.reg(16,4),0x14u,32));
s.set_flag(516,((s.reg(16,4)^0x14u^(s.reg(16,4)+0x14u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x14u,32));
s.put(16,4,add(s.reg(16,4),0x14u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7763c3
{
Step s(m,0x7763c3,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7763c5
{
Step s(m,0x7763c5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7763cb;
}
// guest 0x7763c7
{
Step s(m,0x7763c7,3);
s.set_flag(512,carry(s.reg(16,4),0xcu,32));
s.set_flag(516,((s.reg(16,4)^0xcu^(s.reg(16,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0xcu,32));
s.put(16,4,add(s.reg(16,4),0xcu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7763ca
{
Step s(m,0x7763ca,1);
return s.ret(0);
}
L7763cb:
// guest 0x7763cb
{
Step s(m,0x7763cb,6);
s.put(4,4,s.load(0xa3d708u,4));
s.retire();
}
// guest 0x7763d1
{
Step s(m,0x7763d1,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7763d2
{
Step s(m,0x7763d2,5);
[[maybe_unused]] const Word t0=0xa3d6f8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7763d7
{
Step s(m,0x7763d7,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7763d8
{
Step s(m,0x7763d8,5);
return s.call(0x776390,0x723860,0x7763dd);
}
L7763dd:
// guest 0x7763dd
{
Step s(m,0x7763dd,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7763e0
{
Step s(m,0x7763e0,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7763e1
{
Step s(m,0x7763e1,5);
return s.call(0x776390,0x6ddd30,0x7763e6);
}
L7763e6:
// guest 0x7763e6
{
Step s(m,0x7763e6,2);
s.put(12,4,s.reg(0,4));
s.retire();
}
// guest 0x7763e8
{
Step s(m,0x7763e8,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7763eb
{
Step s(m,0x7763eb,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(12,4),s.reg(12,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7763ed
{
Step s(m,0x7763ed,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7763f4;
}
// guest 0x7763ef
{
Step s(m,0x7763ef,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7763f0
{
Step s(m,0x7763f0,3);
s.set_flag(512,carry(s.reg(16,4),0xcu,32));
s.set_flag(516,((s.reg(16,4)^0xcu^(s.reg(16,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0xcu,32));
s.put(16,4,add(s.reg(16,4),0xcu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7763f3
{
Step s(m,0x7763f3,1);
return s.ret(0);
}
L7763f4:
// guest 0x7763f4
{
Step s(m,0x7763f4,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7763f8
{
Step s(m,0x7763f8,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7763fc
{
Step s(m,0x7763fc,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7763fd
{
Step s(m,0x7763fd,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x776401
{
Step s(m,0x776401,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776402
{
Step s(m,0x776402,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776403
{
Step s(m,0x776403,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x776407
{
Step s(m,0x776407,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776408
{
Step s(m,0x776408,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776409
{
Step s(m,0x776409,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0xcu,32);
s.put(24,4,t0);
s.retire();
}
// guest 0x77640c
{
Step s(m,0x77640c,5);
return s.call(0x776390,0x774ab0,0x776411);
}
L776411:
// guest 0x776411
{
Step s(m,0x776411,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x776413
{
Step s(m,0x776413,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x776417
{
Step s(m,0x776417,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L77642c;
}
// guest 0x776419
{
Step s(m,0x776419,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77641a
{
Step s(m,0x77641a,5);
return s.call(0x776390,0x7239c0,0x77641f);
}
L77641f:
// guest 0x77641f
{
Step s(m,0x77641f,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776422
{
Step s(m,0x776422,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x776423
{
Step s(m,0x776423,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x776424
{
Step s(m,0x776424,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x776425
{
Step s(m,0x776425,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x776427
{
Step s(m,0x776427,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x776428
{
Step s(m,0x776428,3);
s.set_flag(512,carry(s.reg(16,4),0xcu,32));
s.set_flag(516,((s.reg(16,4)^0xcu^(s.reg(16,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0xcu,32));
s.put(16,4,add(s.reg(16,4),0xcu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77642b
{
Step s(m,0x77642b,1);
return s.ret(0);
}
L77642c:
// guest 0x77642c
{
Step s(m,0x77642c,4);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
s.set_flag(512,carry(t0,0x1u,32));
s.set_flag(516,((t0^0x1u^(t0+0x1u))>>4)&1);
s.set_flag(523,scarry(t0,0x1u,32));
[[maybe_unused]] const Word t3=add(t0,0x1u,32);
s.store(s.reg(20,4),4,t3);
[[maybe_unused]] const Word t5=s.load(s.reg(20,4),4);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x776430
{
Step s(m,0x776430,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x776431
{
Step s(m,0x776431,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x776432
{
Step s(m,0x776432,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x776435
{
Step s(m,0x776435,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x776436
{
Step s(m,0x776436,2);
s.put(0,4,s.reg(12,4));
s.retire();
}
// guest 0x776438
{
Step s(m,0x776438,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x776439
{
Step s(m,0x776439,3);
s.set_flag(512,carry(s.reg(16,4),0xcu,32));
s.set_flag(516,((s.reg(16,4)^0xcu^(s.reg(16,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0xcu,32));
s.put(16,4,add(s.reg(16,4),0xcu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77643c
{
Step s(m,0x77643c,1);
return s.ret(0);
}
}
Transfer fn_776bc0(Machine& m,u32 pc){
switch(pc){
case 0x776bc0:goto L776bc0;
case 0x776bf2:goto L776bf2;
case 0x776c16:goto L776c16;
default: throw Fault{Stop::unknown_pc,pc};
}
L776bc0:
// guest 0x776bc0
{
Step s(m,0x776bc0,3);
s.set_flag(512,less(s.reg(16,4),0xcu,32));
s.set_flag(516,((s.reg(16,4)^0xcu^(s.reg(16,4)-0xcu))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0xcu,32));
s.put(16,4,sub(s.reg(16,4),0xcu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776bc3
{
Step s(m,0x776bc3,3);
s.put(0,4,s.reg(16,4));
s.retire();
}
// guest 0x776bc6
{
Step s(m,0x776bc6,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776bc7
{
Step s(m,0x776bc7,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x776bcb
{
Step s(m,0x776bcb,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x776bcf
{
Step s(m,0x776bcf,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776bd0
{
Step s(m,0x776bd0,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x776bd4
{
Step s(m,0x776bd4,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x776bd8
{
Step s(m,0x776bd8,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776bd9
{
Step s(m,0x776bd9,5);
[[maybe_unused]] const Word t0=0xa3cf14u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776bde
{
Step s(m,0x776bde,5);
[[maybe_unused]] const Word t0=0x980f04u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776be3
{
Step s(m,0x776be3,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776be4
{
Step s(m,0x776be4,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776be5
{
Step s(m,0x776be5,8);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x776bed
{
Step s(m,0x776bed,5);
return s.call(0x776bc0,0x6e7b90,0x776bf2);
}
L776bf2:
// guest 0x776bf2
{
Step s(m,0x776bf2,3);
s.set_flag(512,carry(s.reg(16,4),0x1cu,32));
s.set_flag(516,((s.reg(16,4)^0x1cu^(s.reg(16,4)+0x1cu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x1cu,32));
s.put(16,4,add(s.reg(16,4),0x1cu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776bf5
{
Step s(m,0x776bf5,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x776bf7
{
Step s(m,0x776bf7,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L776bfd;
}
// guest 0x776bf9
{
Step s(m,0x776bf9,3);
s.set_flag(512,carry(s.reg(16,4),0xcu,32));
s.set_flag(516,((s.reg(16,4)^0xcu^(s.reg(16,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0xcu,32));
s.put(16,4,add(s.reg(16,4),0xcu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776bfc
{
Step s(m,0x776bfc,1);
return s.ret(0);
}
L776bfd:
// guest 0x776bfd
{
Step s(m,0x776bfd,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x776c00
{
Step s(m,0x776c00,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x776c04
{
Step s(m,0x776c04,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x776c08
{
Step s(m,0x776c08,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776c0a
{
Step s(m,0x776c0a,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776c0b
{
Step s(m,0x776c0b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776c0c
{
Step s(m,0x776c0c,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x776c10
{
Step s(m,0x776c10,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776c11
{
Step s(m,0x776c11,5);
return s.call(0x776bc0,0x776730,0x776c16);
}
L776c16:
// guest 0x776c16
{
Step s(m,0x776c16,3);
s.set_flag(512,carry(s.reg(16,4),0x10u,32));
s.set_flag(516,((s.reg(16,4)^0x10u^(s.reg(16,4)+0x10u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x10u,32));
s.put(16,4,add(s.reg(16,4),0x10u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776c19
{
Step s(m,0x776c19,3);
s.set_flag(512,carry(s.reg(16,4),0xcu,32));
s.set_flag(516,((s.reg(16,4)^0xcu^(s.reg(16,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0xcu,32));
s.put(16,4,add(s.reg(16,4),0xcu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776c1c
{
Step s(m,0x776c1c,1);
return s.ret(0);
}
}
Transfer fn_776c20(Machine& m,u32 pc){
switch(pc){
case 0x776c20:goto L776c20;
case 0x776c52:goto L776c52;
case 0x776c76:goto L776c76;
default: throw Fault{Stop::unknown_pc,pc};
}
L776c20:
// guest 0x776c20
{
Step s(m,0x776c20,3);
s.set_flag(512,less(s.reg(16,4),0xcu,32));
s.set_flag(516,((s.reg(16,4)^0xcu^(s.reg(16,4)-0xcu))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0xcu,32));
s.put(16,4,sub(s.reg(16,4),0xcu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776c23
{
Step s(m,0x776c23,3);
s.put(0,4,s.reg(16,4));
s.retire();
}
// guest 0x776c26
{
Step s(m,0x776c26,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776c27
{
Step s(m,0x776c27,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x776c2b
{
Step s(m,0x776c2b,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x776c2f
{
Step s(m,0x776c2f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776c30
{
Step s(m,0x776c30,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x776c34
{
Step s(m,0x776c34,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x776c38
{
Step s(m,0x776c38,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776c39
{
Step s(m,0x776c39,5);
[[maybe_unused]] const Word t0=0xa3cf24u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776c3e
{
Step s(m,0x776c3e,5);
[[maybe_unused]] const Word t0=0x980f10u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776c43
{
Step s(m,0x776c43,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776c44
{
Step s(m,0x776c44,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776c45
{
Step s(m,0x776c45,8);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x776c4d
{
Step s(m,0x776c4d,5);
return s.call(0x776c20,0x6e7b90,0x776c52);
}
L776c52:
// guest 0x776c52
{
Step s(m,0x776c52,3);
s.set_flag(512,carry(s.reg(16,4),0x1cu,32));
s.set_flag(516,((s.reg(16,4)^0x1cu^(s.reg(16,4)+0x1cu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x1cu,32));
s.put(16,4,add(s.reg(16,4),0x1cu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776c55
{
Step s(m,0x776c55,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x776c57
{
Step s(m,0x776c57,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L776c5d;
}
// guest 0x776c59
{
Step s(m,0x776c59,3);
s.set_flag(512,carry(s.reg(16,4),0xcu,32));
s.set_flag(516,((s.reg(16,4)^0xcu^(s.reg(16,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0xcu,32));
s.put(16,4,add(s.reg(16,4),0xcu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776c5c
{
Step s(m,0x776c5c,1);
return s.ret(0);
}
L776c5d:
// guest 0x776c5d
{
Step s(m,0x776c5d,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x776c60
{
Step s(m,0x776c60,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x776c64
{
Step s(m,0x776c64,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x776c68
{
Step s(m,0x776c68,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776c6a
{
Step s(m,0x776c6a,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776c6b
{
Step s(m,0x776c6b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776c6c
{
Step s(m,0x776c6c,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x776c70
{
Step s(m,0x776c70,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776c71
{
Step s(m,0x776c71,5);
return s.call(0x776c20,0x776730,0x776c76);
}
L776c76:
// guest 0x776c76
{
Step s(m,0x776c76,3);
s.set_flag(512,carry(s.reg(16,4),0x10u,32));
s.set_flag(516,((s.reg(16,4)^0x10u^(s.reg(16,4)+0x10u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x10u,32));
s.put(16,4,add(s.reg(16,4),0x10u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776c79
{
Step s(m,0x776c79,3);
s.set_flag(512,carry(s.reg(16,4),0xcu,32));
s.set_flag(516,((s.reg(16,4)^0xcu^(s.reg(16,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0xcu,32));
s.put(16,4,add(s.reg(16,4),0xcu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776c7c
{
Step s(m,0x776c7c,1);
return s.ret(0);
}
}
Transfer fn_776c80(Machine& m,u32 pc){
switch(pc){
case 0x776c80:goto L776c80;
case 0x776c8e:goto L776c8e;
case 0x776c9c:goto L776c9c;
case 0x776cb1:goto L776cb1;
default: throw Fault{Stop::unknown_pc,pc};
}
L776c80:
// guest 0x776c80
{
Step s(m,0x776c80,6);
s.put(4,4,s.load(0xa6e634u,4));
s.retire();
}
// guest 0x776c86
{
Step s(m,0x776c86,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776c87
{
Step s(m,0x776c87,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776c88
{
Step s(m,0x776c88,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776c89
{
Step s(m,0x776c89,5);
return s.call(0x776c80,0x6fbcc0,0x776c8e);
}
L776c8e:
// guest 0x776c8e
{
Step s(m,0x776c8e,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x776c90
{
Step s(m,0x776c90,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776c93
{
Step s(m,0x776c93,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(24,4),s.reg(24,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x776c95
{
Step s(m,0x776c95,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L776cb8;
}
// guest 0x776c97
{
Step s(m,0x776c97,5);
return s.call(0x776c80,0x6e0fc0,0x776c9c);
}
L776c9c:
// guest 0x776c9c
{
Step s(m,0x776c9c,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x776c9e
{
Step s(m,0x776c9e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L776cb4;
}
// guest 0x776ca0
{
Step s(m,0x776ca0,6);
s.put(8,4,s.load(0xa6e630u,4));
s.retire();
}
// guest 0x776ca6
{
Step s(m,0x776ca6,5);
[[maybe_unused]] const Word t0=0x981070u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776cab
{
Step s(m,0x776cab,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776cac
{
Step s(m,0x776cac,5);
return s.call(0x776c80,0x6e15d0,0x776cb1);
}
L776cb1:
// guest 0x776cb1
{
Step s(m,0x776cb1,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L776cb4:
// guest 0x776cb4
{
Step s(m,0x776cb4,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x776cb6
{
Step s(m,0x776cb6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x776cb7
{
Step s(m,0x776cb7,1);
return s.ret(0);
}
L776cb8:
// guest 0x776cb8
{
Step s(m,0x776cb8,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.set_flag(512,carry(t0,0x1u,32));
s.set_flag(516,((t0^0x1u^(t0+0x1u))>>4)&1);
s.set_flag(523,scarry(t0,0x1u,32));
[[maybe_unused]] const Word t3=add(t0,0x1u,32);
s.store(s.reg(24,4),4,t3);
[[maybe_unused]] const Word t5=s.load(s.reg(24,4),4);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x776cbb
{
Step s(m,0x776cbb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x776cbc
{
Step s(m,0x776cbc,1);
return s.ret(0);
}
}
Transfer fn_776d40(Machine& m,u32 pc){
switch(pc){
case 0x776d40:goto L776d40;
case 0x776d53:goto L776d53;
default: throw Fault{Stop::unknown_pc,pc};
}
L776d40:
// guest 0x776d40
{
Step s(m,0x776d40,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x776d42
{
Step s(m,0x776d42,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L776d4d;
}
// guest 0x776d44
{
Step s(m,0x776d44,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x776d48
{
Step s(m,0x776d48,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(24,4),4,t0);
s.retire();
}
// guest 0x776d4a
{
Step s(m,0x776d4a,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x776d4c
{
Step s(m,0x776d4c,1);
return s.ret(0);
}
L776d4d:
// guest 0x776d4d
{
Step s(m,0x776d4d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776d4e
{
Step s(m,0x776d4e,5);
return s.call(0x776d40,0x6dea90,0x776d53);
}
L776d53:
// guest 0x776d53
{
Step s(m,0x776d53,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(24,4),4,t0);
s.retire();
}
// guest 0x776d55
{
Step s(m,0x776d55,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776d58
{
Step s(m,0x776d58,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x776d5a
{
Step s(m,0x776d5a,1);
return s.ret(0);
}
}
Transfer fn_776d60(Machine& m,u32 pc){
switch(pc){
case 0x776d60:goto L776d60;
case 0x776d79:goto L776d79;
case 0x776d96:goto L776d96;
case 0x776da3:goto L776da3;
default: throw Fault{Stop::unknown_pc,pc};
}
L776d60:
// guest 0x776d60
{
Step s(m,0x776d60,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(24,4),s.reg(24,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x776d62
{
Step s(m,0x776d62,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L776da6;
}
// guest 0x776d64
{
Step s(m,0x776d64,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x776d67
{
Step s(m,0x776d67,5);
s.set_flag(512,less(s.reg(0,4),0xa1e7e8u,32));
s.set_flag(516,((s.reg(0,4)^0xa1e7e8u^(s.reg(0,4)-0xa1e7e8u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa1e7e8u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa1e7e8u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776d6c
{
Step s(m,0x776d6c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L776d9d;
}
// guest 0x776d6e
{
Step s(m,0x776d6e,5);
[[maybe_unused]] const Word t0=0xa1e7e8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776d73
{
Step s(m,0x776d73,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776d74
{
Step s(m,0x776d74,5);
return s.call(0x776d60,0x6d5670,0x776d79);
}
L776d79:
// guest 0x776d79
{
Step s(m,0x776d79,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776d7c
{
Step s(m,0x776d7c,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x776d7e
{
Step s(m,0x776d7e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L776d9d;
}
// guest 0x776d80
{
Step s(m,0x776d80,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x776d84
{
Step s(m,0x776d84,6);
s.put(8,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x776d8a
{
Step s(m,0x776d8a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776d8b
{
Step s(m,0x776d8b,5);
[[maybe_unused]] const Word t0=0x981080u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776d90
{
Step s(m,0x776d90,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776d91
{
Step s(m,0x776d91,5);
return s.call(0x776d60,0x6e15d0,0x776d96);
}
L776d96:
// guest 0x776d96
{
Step s(m,0x776d96,3);
s.set_flag(512,carry(s.reg(16,4),0xcu,32));
s.set_flag(516,((s.reg(16,4)^0xcu^(s.reg(16,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0xcu,32));
s.put(16,4,add(s.reg(16,4),0xcu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776d99
{
Step s(m,0x776d99,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_or(s.reg(0,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x776d9c
{
Step s(m,0x776d9c,1);
return s.ret(0);
}
L776d9d:
// guest 0x776d9d
{
Step s(m,0x776d9d,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776d9e
{
Step s(m,0x776d9e,5);
return s.call(0x776d60,0x7051a0,0x776da3);
}
L776da3:
// guest 0x776da3
{
Step s(m,0x776da3,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L776da6:
// guest 0x776da6
{
Step s(m,0x776da6,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(28,4),4,t0);
s.retire();
}
// guest 0x776da8
{
Step s(m,0x776da8,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x776daa
{
Step s(m,0x776daa,1);
return s.ret(0);
}
}
Transfer fn_776db0(Machine& m,u32 pc){
switch(pc){
case 0x776db0:goto L776db0;
case 0x776dc2:goto L776dc2;
case 0x776dde:goto L776dde;
case 0x776deb:goto L776deb;
case 0x776e09:goto L776e09;
case 0x776e16:goto L776e16;
default: throw Fault{Stop::unknown_pc,pc};
}
L776db0:
// guest 0x776db0
{
Step s(m,0x776db0,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(24,4),s.reg(24,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x776db2
{
Step s(m,0x776db2,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L776e1f;
}
// guest 0x776db4
{
Step s(m,0x776db4,6);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.set_flag(512,less(t0,0xa163b8u,32));
s.set_flag(516,((t0^0xa163b8u^(t0-0xa163b8u))>>4)&1);
s.set_flag(523,sborrow(t0,0xa163b8u,32));
[[maybe_unused]] const Word t3=sub(t0,0xa163b8u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x776dba
{
Step s(m,0x776dba,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L776e24;
}
// guest 0x776dbc
{
Step s(m,0x776dbc,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776dbd
{
Step s(m,0x776dbd,5);
return s.call(0x776db0,0x6ecc00,0x776dc2);
}
L776dc2:
// guest 0x776dc2
{
Step s(m,0x776dc2,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776dc5
{
Step s(m,0x776dc5,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x776dc7
{
Step s(m,0x776dc7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L776e24;
}
// guest 0x776dc9
{
Step s(m,0x776dc9,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x776dcc
{
Step s(m,0x776dcc,5);
s.set_flag(512,less(s.reg(0,4),0xa1b450u,32));
s.set_flag(516,((s.reg(0,4)^0xa1b450u^(s.reg(0,4)-0xa1b450u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa1b450u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa1b450u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776dd1
{
Step s(m,0x776dd1,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L776de5;
}
// guest 0x776dd3
{
Step s(m,0x776dd3,5);
[[maybe_unused]] const Word t0=0xa1b450u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776dd8
{
Step s(m,0x776dd8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776dd9
{
Step s(m,0x776dd9,5);
return s.call(0x776db0,0x6d5670,0x776dde);
}
L776dde:
// guest 0x776dde
{
Step s(m,0x776dde,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776de1
{
Step s(m,0x776de1,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x776de3
{
Step s(m,0x776de3,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L776df3;
}
L776de5:
// guest 0x776de5
{
Step s(m,0x776de5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776de6
{
Step s(m,0x776de6,5);
return s.call(0x776db0,0x6ecc00,0x776deb);
}
L776deb:
// guest 0x776deb
{
Step s(m,0x776deb,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776dee
{
Step s(m,0x776dee,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(t0,0x1u,32));
s.set_flag(516,((t0^0x1u^(t0-0x1u))>>4)&1);
s.set_flag(523,sborrow(t0,0x1u,32));
[[maybe_unused]] const Word t3=sub(t0,0x1u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x776df1
{
Step s(m,0x776df1,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L776e10;
}
L776df3:
// guest 0x776df3
{
Step s(m,0x776df3,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x776df7
{
Step s(m,0x776df7,6);
s.put(8,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x776dfd
{
Step s(m,0x776dfd,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776dfe
{
Step s(m,0x776dfe,5);
[[maybe_unused]] const Word t0=0x981098u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776e03
{
Step s(m,0x776e03,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776e04
{
Step s(m,0x776e04,5);
return s.call(0x776db0,0x6e15d0,0x776e09);
}
L776e09:
// guest 0x776e09
{
Step s(m,0x776e09,3);
s.set_flag(512,carry(s.reg(16,4),0xcu,32));
s.set_flag(516,((s.reg(16,4)^0xcu^(s.reg(16,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0xcu,32));
s.put(16,4,add(s.reg(16,4),0xcu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L776e0c:
// guest 0x776e0c
{
Step s(m,0x776e0c,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_or(s.reg(0,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x776e0f
{
Step s(m,0x776e0f,1);
return s.ret(0);
}
L776e10:
// guest 0x776e10
{
Step s(m,0x776e10,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776e11
{
Step s(m,0x776e11,5);
return s.call(0x776db0,0x6ecc50,0x776e16);
}
L776e16:
// guest 0x776e16
{
Step s(m,0x776e16,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776e19
{
Step s(m,0x776e19,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x776e1b
{
Step s(m,0x776e1b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L776e0c;
}
// guest 0x776e1d
{
Step s(m,0x776e1d,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(0,1,t0);
s.retire();
}
L776e1f:
// guest 0x776e1f
{
Step s(m,0x776e1f,2);
[[maybe_unused]] const Word t0=s.reg(0,1);
s.store(s.reg(28,4),1,t0);
s.retire();
}
// guest 0x776e21
{
Step s(m,0x776e21,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x776e23
{
Step s(m,0x776e23,1);
return s.ret(0);
}
L776e24:
// guest 0x776e24
{
Step s(m,0x776e24,3);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(28,4),1,t0);
s.retire();
}
// guest 0x776e27
{
Step s(m,0x776e27,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x776e29
{
Step s(m,0x776e29,1);
return s.ret(0);
}
}
Transfer fn_776eb0(Machine& m,u32 pc){
switch(pc){
case 0x776eb0:goto L776eb0;
case 0x776edd:goto L776edd;
default: throw Fault{Stop::unknown_pc,pc};
}
L776eb0:
// guest 0x776eb0
{
Step s(m,0x776eb0,7);
[[maybe_unused]] const Word t0=s.load(0xa3d800u,4);
s.set_flag(512,less(t0,0x0u,32));
s.set_flag(516,((t0^0x0u^(t0-0x0u))>>4)&1);
s.set_flag(523,sborrow(t0,0x0u,32));
[[maybe_unused]] const Word t3=sub(t0,0x0u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x776eb7
{
Step s(m,0x776eb7,5);
s.put(0,4,0xa3d7fcu);
s.retire();
}
// guest 0x776ebc
{
Step s(m,0x776ebc,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L776ecd;
}
// guest 0x776ebe
{
Step s(m,0x776ebe,2);
s.put(28,4,s.reg(28,4));
s.retire();
}
L776ec0:
// guest 0x776ec0
{
Step s(m,0x776ec0,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,s.reg(4,4),32));
s.set_flag(516,((t1^s.reg(4,4)^(t1-s.reg(4,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(4,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(4,4),32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x776ec2
{
Step s(m,0x776ec2,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L776ee4;
}
// guest 0x776ec4
{
Step s(m,0x776ec4,3);
s.set_flag(512,carry(s.reg(0,4),0x8u,32));
s.set_flag(516,((s.reg(0,4)^0x8u^(s.reg(0,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0x8u,32));
s.put(0,4,add(s.reg(0,4),0x8u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776ec7
{
Step s(m,0x776ec7,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,32));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,32));
[[maybe_unused]] const Word t5=sub(t2,0x0u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x776ecb
{
Step s(m,0x776ecb,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L776ec0;
}
L776ecd:
// guest 0x776ecd
{
Step s(m,0x776ecd,5);
s.put(0,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x776ed2
{
Step s(m,0x776ed2,5);
[[maybe_unused]] const Word t0=0x9810d4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776ed7
{
Step s(m,0x776ed7,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x776ed8
{
Step s(m,0x776ed8,5);
return s.call(0x776eb0,0x6e15d0,0x776edd);
}
L776edd:
// guest 0x776edd
{
Step s(m,0x776edd,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x776ee0
{
Step s(m,0x776ee0,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_or(s.reg(0,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x776ee3
{
Step s(m,0x776ee3,1);
return s.ret(0);
}
L776ee4:
// guest 0x776ee4
{
Step s(m,0x776ee4,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x776ee6
{
Step s(m,0x776ee6,1);
return s.ret(0);
}
}
Transfer fn_777590(Machine& m,u32 pc){
switch(pc){
case 0x777590:goto L777590;
case 0x7775ab:goto L7775ab;
case 0x7775b7:goto L7775b7;
case 0x7775c8:goto L7775c8;
case 0x7775da:goto L7775da;
default: throw Fault{Stop::unknown_pc,pc};
}
L777590:
// guest 0x777590
{
Step s(m,0x777590,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x777593
{
Step s(m,0x777593,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x777595
{
Step s(m,0x777595,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7775bc;
}
// guest 0x777597
{
Step s(m,0x777597,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x77759a
{
Step s(m,0x77759a,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77759c
{
Step s(m,0x77759c,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1cu,32);
[[maybe_unused]] const Word t1=0x1000u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7775a3
{
Step s(m,0x7775a3,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7775ae;
}
// guest 0x7775a5
{
Step s(m,0x7775a5,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7775a6
{
Step s(m,0x7775a6,5);
return s.call(0x777590,0x6ded10,0x7775ab);
}
L7775ab:
// guest 0x7775ab
{
Step s(m,0x7775ab,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L7775ae:
// guest 0x7775ae
{
Step s(m,0x7775ae,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7775b1
{
Step s(m,0x7775b1,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7775b2
{
Step s(m,0x7775b2,5);
return s.call(0x777590,0x6decd0,0x7775b7);
}
L7775b7:
// guest 0x7775b7
{
Step s(m,0x7775b7,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7775ba
{
Step s(m,0x7775ba,2);
s.retire();
goto L7775dd;
}
L7775bc:
// guest 0x7775bc
{
Step s(m,0x7775bc,5);
s.set_flag(512,less(s.reg(0,4),0x3fffffffu,32));
s.set_flag(516,((s.reg(0,4)^0x3fffffffu^(s.reg(0,4)-0x3fffffffu))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0x3fffffffu,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0x3fffffffu,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7775c1
{
Step s(m,0x7775c1,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L7775cb;
}
L7775c3:
// guest 0x7775c3
{
Step s(m,0x7775c3,5);
return s.call(0x777590,0x6e1210,0x7775c8);
}
L7775c8:
// guest 0x7775c8
{
Step s(m,0x7775c8,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7775ca
{
Step s(m,0x7775ca,1);
return s.ret(0);
}
L7775cb:
// guest 0x7775cb
{
Step s(m,0x7775cb,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7775ce
{
Step s(m,0x7775ce,2);
s.set_flag(512,carry(s.reg(0,4),s.reg(0,4),32));
s.set_flag(516,((s.reg(0,4)^s.reg(0,4)^(s.reg(0,4)+s.reg(0,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),s.reg(0,4),32));
s.put(0,4,add(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7775d0
{
Step s(m,0x7775d0,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7775d1
{
Step s(m,0x7775d1,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7775d2
{
Step s(m,0x7775d2,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7775d5
{
Step s(m,0x7775d5,5);
return s.call(0x777590,0x6decf0,0x7775da);
}
L7775da:
// guest 0x7775da
{
Step s(m,0x7775da,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L7775dd:
// guest 0x7775dd
{
Step s(m,0x7775dd,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7775df
{
Step s(m,0x7775df,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7775e2
{
Step s(m,0x7775e2,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7775c3;
}
// guest 0x7775e4
{
Step s(m,0x7775e4,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x7775e9
{
Step s(m,0x7775e9,1);
return s.ret(0);
}
}
Transfer fn_7775f0(Machine& m,u32 pc){
switch(pc){
case 0x7775f0:goto L7775f0;
case 0x777611:goto L777611;
case 0x777623:goto L777623;
default: throw Fault{Stop::unknown_pc,pc};
}
L7775f0:
// guest 0x7775f0
{
Step s(m,0x7775f0,6);
s.put(4,4,s.load(0xa3d7f8u,4));
s.retire();
}
// guest 0x7775f6
{
Step s(m,0x7775f6,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7775f7
{
Step s(m,0x7775f7,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x7775f9
{
Step s(m,0x7775f9,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7775fc
{
Step s(m,0x7775fc,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(s.reg(0,4),t0,32));
s.set_flag(516,((s.reg(0,4)^t0^(s.reg(0,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(0,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7775fe
{
Step s(m,0x7775fe,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L777619;
}
// guest 0x777600
{
Step s(m,0x777600,5);
s.put(0,4,s.load(0xa6e630u,4));
s.retire();
}
// guest 0x777605
{
Step s(m,0x777605,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x777606
{
Step s(m,0x777606,5);
[[maybe_unused]] const Word t0=0x981154u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77760b
{
Step s(m,0x77760b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77760c
{
Step s(m,0x77760c,5);
return s.call(0x7775f0,0x6e15d0,0x777611);
}
L777611:
// guest 0x777611
{
Step s(m,0x777611,3);
s.set_flag(512,carry(s.reg(16,4),0xcu,32));
s.set_flag(516,((s.reg(16,4)^0xcu^(s.reg(16,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0xcu,32));
s.put(16,4,add(s.reg(16,4),0xcu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L777614:
// guest 0x777614
{
Step s(m,0x777614,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_or(s.reg(0,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x777617
{
Step s(m,0x777617,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x777618
{
Step s(m,0x777618,1);
return s.ret(0);
}
L777619:
// guest 0x777619
{
Step s(m,0x777619,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(0,4),t2,32));
s.set_flag(516,((s.reg(0,4)^t2^(s.reg(0,4)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),t2,32));
[[maybe_unused]] const Word t5=sub(s.reg(0,4),t2,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x77761c
{
Step s(m,0x77761c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L777627;
}
// guest 0x77761e
{
Step s(m,0x77761e,5);
return s.call(0x7775f0,0x777590,0x777623);
}
L777623:
// guest 0x777623
{
Step s(m,0x777623,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x777625
{
Step s(m,0x777625,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L777614;
}
L777627:
// guest 0x777627
{
Step s(m,0x777627,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x77762a
{
Step s(m,0x77762a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x77762d
{
Step s(m,0x77762d,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,1,t1);
s.retire();
}
// guest 0x777631
{
Step s(m,0x777631,3);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
[[maybe_unused]] const Word t2=s.reg(0,1);
s.store(t1,1,t2);
s.retire();
}
// guest 0x777634
{
Step s(m,0x777634,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,0x1u,32));
s.set_flag(516,((t1^0x1u^(t1+0x1u))>>4)&1);
s.set_flag(523,scarry(t1,0x1u,32));
[[maybe_unused]] const Word t4=add(t1,0x1u,32);
s.store(t0,4,t4);
[[maybe_unused]] const Word t6=s.load(t0,4);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x777638
{
Step s(m,0x777638,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77763a
{
Step s(m,0x77763a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x77763b
{
Step s(m,0x77763b,1);
return s.ret(0);
}
}
Transfer fn_777eb0(Machine& m,u32 pc){
switch(pc){
case 0x777eb0:goto L777eb0;
case 0x777ee4:goto L777ee4;
case 0x777ef0:goto L777ef0;
case 0x777f03:goto L777f03;
case 0x777f13:goto L777f13;
case 0x777f28:goto L777f28;
default: throw Fault{Stop::unknown_pc,pc};
}
L777eb0:
// guest 0x777eb0
{
Step s(m,0x777eb0,5);
s.set_flag(512,less(s.reg(0,4),0x7fff7fffu,32));
s.set_flag(516,((s.reg(0,4)^0x7fff7fffu^(s.reg(0,4)-0x7fff7fffu))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0x7fff7fffu,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0x7fff7fffu,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x777eb5
{
Step s(m,0x777eb5,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L777f23;
}
// guest 0x777eb7
{
Step s(m,0x777eb7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x777eba
{
Step s(m,0x777eba,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(s.reg(0,4),t0,32));
s.set_flag(516,((s.reg(0,4)^t0^(s.reg(0,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(0,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x777ebc
{
Step s(m,0x777ebc,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L777f1d;
}
// guest 0x777ebe
{
Step s(m,0x777ebe,1);
[[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
s.put(8,4,subpiece(t0,0x4u,32));
s.retire();
}
// guest 0x777ebf
{
Step s(m,0x777ebf,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(8,4,bit_and(s.reg(8,4),0x7fffu,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x777ec5
{
Step s(m,0x777ec5,2);
s.set_flag(512,carry(s.reg(0,4),s.reg(8,4),32));
s.set_flag(516,((s.reg(0,4)^s.reg(8,4)^(s.reg(0,4)+s.reg(8,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),s.reg(8,4),32));
s.put(0,4,add(s.reg(0,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x777ec7
{
Step s(m,0x777ec7,3);
[[maybe_unused]] const Word t0=bit_and(0xfu,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.put(0,4,sar(s.reg(0,4),t0,32));
[[maybe_unused]] const Word t3=equal(t0,0x0u,32);
[[maybe_unused]] const Word t4=sub(t0,0x1u,32);
[[maybe_unused]] const Word t5=sar(t1,t4,32);
[[maybe_unused]] const Word t6=bit_and(t5,0x1u,32);
[[maybe_unused]] const Word t7=not_equal(t6,0x0u,32);
[[maybe_unused]] const Word t8=t3;
[[maybe_unused]] const Word t9=mul(t8,s.flag(512),8);
[[maybe_unused]] const Word t10=bool_negate(t3);
[[maybe_unused]] const Word t11=t10;
[[maybe_unused]] const Word t12=mul(t11,t7,8);
s.set_flag(512,bit_or(t9,t12,8));
[[maybe_unused]] const Word t14=equal(t0,0x1u,32);
[[maybe_unused]] const Word t15=t14;
[[maybe_unused]] const Word t16=mul(t15,0x0u,8);
[[maybe_unused]] const Word t17=bool_negate(t14);
[[maybe_unused]] const Word t18=t17;
[[maybe_unused]] const Word t19=mul(t18,s.flag(523),8);
s.set_flag(523,bit_or(t16,t19,8));
[[maybe_unused]] const Word t21=not_equal(t0,0x0u,32);
[[maybe_unused]] const Word t22=sless(s.reg(0,4),0x0u,32);
[[maybe_unused]] const Word t23=bool_negate(t21);
[[maybe_unused]] const Word t24=bit_and(t23,s.flag(519),8);
[[maybe_unused]] const Word t25=bit_and(t21,t22,8);
s.set_flag(519,bit_or(t24,t25,8));
[[maybe_unused]] const Word t27=equal(s.reg(0,4),0x0u,32);
[[maybe_unused]] const Word t28=bool_negate(t21);
[[maybe_unused]] const Word t29=bit_and(t28,s.flag(518),8);
[[maybe_unused]] const Word t30=bit_and(t21,t27,8);
s.set_flag(518,bit_or(t29,t30,8));
[[maybe_unused]] const Word t32=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t33=popcount(t32,32);
[[maybe_unused]] const Word t34=bit_and(t33,0x1u,8);
[[maybe_unused]] const Word t35=equal(t34,0x0u,8);
[[maybe_unused]] const Word t36=bool_negate(t21);
[[maybe_unused]] const Word t37=bit_and(t36,s.flag(514),8);
[[maybe_unused]] const Word t38=bit_and(t21,t35,8);
s.set_flag(514,bit_or(t37,t38,8));
s.invalidate(512);
s.invalidate(516);
s.invalidate(523);
s.retire();
}
// guest 0x777eca
{
Step s(m,0x777eca,3);
s.set_flag(512,carry(s.reg(0,4),0x1u,32));
s.set_flag(516,((s.reg(0,4)^0x1u^(s.reg(0,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0x1u,32));
s.put(0,4,add(s.reg(0,4),0x1u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x777ecd
{
Step s(m,0x777ecd,3);
[[maybe_unused]] const Word t0=bit_and(0xfu,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.put(0,4,shl(s.reg(0,4),t0,32));
[[maybe_unused]] const Word t3=equal(t0,0x0u,32);
[[maybe_unused]] const Word t4=sub(t0,0x1u,32);
[[maybe_unused]] const Word t5=shl(t1,t4,32);
[[maybe_unused]] const Word t6=sless(t5,0x0u,32);
[[maybe_unused]] const Word t7=t3;
[[maybe_unused]] const Word t8=mul(t7,s.flag(512),8);
[[maybe_unused]] const Word t9=bool_negate(t3);
[[maybe_unused]] const Word t10=t9;
[[maybe_unused]] const Word t11=mul(t10,t6,8);
s.set_flag(512,bit_or(t8,t11,8));
[[maybe_unused]] const Word t13=equal(t0,0x1u,32);
[[maybe_unused]] const Word t14=sless(s.reg(0,4),0x0u,32);
[[maybe_unused]] const Word t15=bit_xor(s.flag(512),t14,8);
[[maybe_unused]] const Word t16=t13;
[[maybe_unused]] const Word t17=mul(t16,t15,8);
[[maybe_unused]] const Word t18=bool_negate(t13);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,s.flag(523),8);
s.set_flag(523,bit_or(t17,t20,8));
[[maybe_unused]] const Word t22=not_equal(t0,0x0u,32);
[[maybe_unused]] const Word t23=sless(s.reg(0,4),0x0u,32);
[[maybe_unused]] const Word t24=bool_negate(t22);
[[maybe_unused]] const Word t25=bit_and(t24,s.flag(519),8);
[[maybe_unused]] const Word t26=bit_and(t22,t23,8);
s.set_flag(519,bit_or(t25,t26,8));
[[maybe_unused]] const Word t28=equal(s.reg(0,4),0x0u,32);
[[maybe_unused]] const Word t29=bool_negate(t22);
[[maybe_unused]] const Word t30=bit_and(t29,s.flag(518),8);
[[maybe_unused]] const Word t31=bit_and(t22,t28,8);
s.set_flag(518,bit_or(t30,t31,8));
[[maybe_unused]] const Word t33=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t34=popcount(t33,32);
[[maybe_unused]] const Word t35=bit_and(t34,0x1u,8);
[[maybe_unused]] const Word t36=equal(t35,0x0u,8);
[[maybe_unused]] const Word t37=bool_negate(t22);
[[maybe_unused]] const Word t38=bit_and(t37,s.flag(514),8);
[[maybe_unused]] const Word t39=bit_and(t22,t36,8);
s.set_flag(514,bit_or(t38,t39,8));
s.invalidate(512);
s.invalidate(516);
s.invalidate(523);
s.retire();
}
// guest 0x777ed0
{
Step s(m,0x777ed0,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(4,4),s.reg(4,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x777ed2
{
Step s(m,0x777ed2,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x777ed5
{
Step s(m,0x777ed5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L777ef8;
}
// guest 0x777ed7
{
Step s(m,0x777ed7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x777eda
{
Step s(m,0x777eda,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x777edc
{
Step s(m,0x777edc,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L777ee7;
}
// guest 0x777ede
{
Step s(m,0x777ede,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x777edf
{
Step s(m,0x777edf,5);
return s.call(0x777eb0,0x6ded10,0x777ee4);
}
L777ee4:
// guest 0x777ee4
{
Step s(m,0x777ee4,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L777ee7:
// guest 0x777ee7
{
Step s(m,0x777ee7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x777eea
{
Step s(m,0x777eea,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x777eeb
{
Step s(m,0x777eeb,5);
return s.call(0x777eb0,0x6decd0,0x777ef0);
}
L777ef0:
// guest 0x777ef0
{
Step s(m,0x777ef0,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x777ef3
{
Step s(m,0x777ef3,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x777ef6
{
Step s(m,0x777ef6,2);
s.retire();
goto L777f17;
}
L777ef8:
// guest 0x777ef8
{
Step s(m,0x777ef8,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x777ef9
{
Step s(m,0x777ef9,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x777efc
{
Step s(m,0x777efc,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x777efd
{
Step s(m,0x777efd,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x777efe
{
Step s(m,0x777efe,5);
return s.call(0x777eb0,0x6decf0,0x777f03);
}
L777f03:
// guest 0x777f03
{
Step s(m,0x777f03,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x777f06
{
Step s(m,0x777f06,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x777f08
{
Step s(m,0x777f08,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x777f0b
{
Step s(m,0x777f0b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L777f16;
}
// guest 0x777f0d
{
Step s(m,0x777f0d,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x777f0e
{
Step s(m,0x777f0e,5);
return s.call(0x777eb0,0x6ded10,0x777f13);
}
L777f13:
// guest 0x777f13
{
Step s(m,0x777f13,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L777f16:
// guest 0x777f16
{
Step s(m,0x777f16,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
L777f17:
// guest 0x777f17
{
Step s(m,0x777f17,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,32));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,32));
[[maybe_unused]] const Word t5=sub(t2,0x0u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x777f1b
{
Step s(m,0x777f1b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L777f23;
}
L777f1d:
// guest 0x777f1d
{
Step s(m,0x777f1d,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x777f22
{
Step s(m,0x777f22,1);
return s.ret(0);
}
L777f23:
// guest 0x777f23
{
Step s(m,0x777f23,5);
return s.call(0x777eb0,0x6e1210,0x777f28);
}
L777f28:
// guest 0x777f28
{
Step s(m,0x777f28,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x777f2a
{
Step s(m,0x777f2a,1);
return s.ret(0);
}
}
Transfer fn_777f30(Machine& m,u32 pc){
switch(pc){
case 0x777f30:goto L777f30;
case 0x777f43:goto L777f43;
case 0x777f54:goto L777f54;
case 0x777f63:goto L777f63;
default: throw Fault{Stop::unknown_pc,pc};
}
L777f30:
// guest 0x777f30
{
Step s(m,0x777f30,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x777f31
{
Step s(m,0x777f31,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x777f35
{
Step s(m,0x777f35,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x777f36
{
Step s(m,0x777f36,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x777f38
{
Step s(m,0x777f38,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x777f39
{
Step s(m,0x777f39,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x777f3a
{
Step s(m,0x777f3a,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x777f3c
{
Step s(m,0x777f3c,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x777f3d
{
Step s(m,0x777f3d,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x777f3e
{
Step s(m,0x777f3e,5);
return s.call(0x777f30,0x777d30,0x777f43);
}
L777f43:
// guest 0x777f43
{
Step s(m,0x777f43,3);
s.set_flag(512,carry(s.reg(16,4),0x14u,32));
s.set_flag(516,((s.reg(16,4)^0x14u^(s.reg(16,4)+0x14u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x14u,32));
s.put(16,4,add(s.reg(16,4),0x14u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x777f46
{
Step s(m,0x777f46,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x777f48
{
Step s(m,0x777f48,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L777f4f;
}
L777f4a:
// guest 0x777f4a
{
Step s(m,0x777f4a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x777f4b
{
Step s(m,0x777f4b,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x777f4d
{
Step s(m,0x777f4d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x777f4e
{
Step s(m,0x777f4e,1);
return s.ret(0);
}
L777f4f:
// guest 0x777f4f
{
Step s(m,0x777f4f,5);
return s.call(0x777f30,0x777eb0,0x777f54);
}
L777f54:
// guest 0x777f54
{
Step s(m,0x777f54,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x777f56
{
Step s(m,0x777f56,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L777f4a;
}
// guest 0x777f58
{
Step s(m,0x777f58,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x777f5a
{
Step s(m,0x777f5a,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x777f5b
{
Step s(m,0x777f5b,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x777f5c
{
Step s(m,0x777f5c,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x777f5d
{
Step s(m,0x777f5d,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x777f5e
{
Step s(m,0x777f5e,5);
return s.call(0x777f30,0x777d30,0x777f63);
}
L777f63:
// guest 0x777f63
{
Step s(m,0x777f63,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x777f66
{
Step s(m,0x777f66,3);
s.set_flag(512,carry(s.reg(16,4),0x14u,32));
s.set_flag(516,((s.reg(16,4)^0x14u^(s.reg(16,4)+0x14u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x14u,32));
s.put(16,4,add(s.reg(16,4),0x14u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x777f69
{
Step s(m,0x777f69,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x777f6e
{
Step s(m,0x777f6e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,s.reg(0,4),32));
s.set_flag(516,((t1^s.reg(0,4)^(t1+s.reg(0,4)))>>4)&1);
s.set_flag(523,scarry(t1,s.reg(0,4),32));
[[maybe_unused]] const Word t4=add(t1,s.reg(0,4),32);
s.store(t0,4,t4);
[[maybe_unused]] const Word t6=s.load(t0,4);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x777f71
{
Step s(m,0x777f71,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x777f72
{
Step s(m,0x777f72,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x777f73
{
Step s(m,0x777f73,1);
return s.ret(0);
}
}
Transfer fn_7789d0(Machine& m,u32 pc){
switch(pc){
case 0x7789d0:goto L7789d0;
case 0x7789f6:goto L7789f6;
case 0x778a1e:goto L778a1e;
case 0x778aab:goto L778aab;
case 0x778ac0:goto L778ac0;
default: throw Fault{Stop::unknown_pc,pc};
}
L7789d0:
// guest 0x7789d0
{
Step s(m,0x7789d0,3);
s.set_flag(512,less(s.reg(16,4),0x10u,32));
s.set_flag(516,((s.reg(16,4)^0x10u^(s.reg(16,4)-0x10u))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0x10u,32));
s.put(16,4,sub(s.reg(16,4),0x10u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7789d3
{
Step s(m,0x7789d3,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7789d4
{
Step s(m,0x7789d4,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7789d8
{
Step s(m,0x7789d8,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0xffffffffu,32));
s.set_flag(516,((t2^0xffffffffu^(t2-0xffffffffu))>>4)&1);
s.set_flag(523,sborrow(t2,0xffffffffu,32));
[[maybe_unused]] const Word t5=sub(t2,0xffffffffu,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x7789dc
{
Step s(m,0x7789dc,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7789df
{
Step s(m,0x7789df,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7789e3
{
Step s(m,0x7789e3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L778a00;
}
// guest 0x7789e5
{
Step s(m,0x7789e5,6);
s.put(4,4,s.load(0xa17e2cu,4));
s.retire();
}
// guest 0x7789eb
{
Step s(m,0x7789eb,5);
[[maybe_unused]] const Word t0=0x9813c4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7789f0
{
Step s(m,0x7789f0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7789f1
{
Step s(m,0x7789f1,5);
return s.call(0x7789d0,0x6e0f80,0x7789f6);
}
L7789f6:
// guest 0x7789f6
{
Step s(m,0x7789f6,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L7789f9:
// guest 0x7789f9
{
Step s(m,0x7789f9,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7789fb
{
Step s(m,0x7789fb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7789fc
{
Step s(m,0x7789fc,3);
s.set_flag(512,carry(s.reg(16,4),0x10u,32));
s.set_flag(516,((s.reg(16,4)^0x10u^(s.reg(16,4)+0x10u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x10u,32));
s.put(16,4,add(s.reg(16,4),0x10u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7789ff
{
Step s(m,0x7789ff,1);
return s.ret(0);
}
L778a00:
// guest 0x778a00
{
Step s(m,0x778a00,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x778a04
{
Step s(m,0x778a04,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x778a05
{
Step s(m,0x778a05,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x778a09
{
Step s(m,0x778a09,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x778a0d
{
Step s(m,0x778a0d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x778a0e
{
Step s(m,0x778a0e,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x778a12
{
Step s(m,0x778a12,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x778a13
{
Step s(m,0x778a13,5);
[[maybe_unused]] const Word t0=0x9813e4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x778a18
{
Step s(m,0x778a18,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x778a19
{
Step s(m,0x778a19,5);
return s.call(0x7789d0,0x6e7cb0,0x778a1e);
}
L778a1e:
// guest 0x778a1e
{
Step s(m,0x778a1e,3);
s.set_flag(512,carry(s.reg(16,4),0x14u,32));
s.set_flag(516,((s.reg(16,4)^0x14u^(s.reg(16,4)+0x14u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x14u,32));
s.put(16,4,add(s.reg(16,4),0x14u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x778a21
{
Step s(m,0x778a21,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x778a23
{
Step s(m,0x778a23,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7789f9;
}
// guest 0x778a25
{
Step s(m,0x778a25,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x778a28
{
Step s(m,0x778a28,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x778a2b
{
Step s(m,0x778a2b,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x778a2f
{
Step s(m,0x778a2f,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x778a31
{
Step s(m,0x778a31,3);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x778a34
{
Step s(m,0x778a34,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x778a38
{
Step s(m,0x778a38,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x778a3c
{
Step s(m,0x778a3c,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L778a4a;
}
// guest 0x778a3e
{
Step s(m,0x778a3e,2);
s.set_flag(512,carry(s.reg(0,4),s.reg(4,4),32));
s.set_flag(516,((s.reg(0,4)^s.reg(4,4)^(s.reg(0,4)+s.reg(4,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),s.reg(4,4),32));
s.put(0,4,add(s.reg(0,4),s.reg(4,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x778a40
{
Step s(m,0x778a40,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x778a44
{
Step s(m,0x778a44,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(519));
const bool taken=t0!=0;
s.retire();
if(taken) goto L778a4a;
}
// guest 0x778a46
{
Step s(m,0x778a46,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x778a48
{
Step s(m,0x778a48,2);
s.retire();
goto L778a50;
}
L778a4a:
// guest 0x778a4a
{
Step s(m,0x778a4a,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(s.reg(0,4),t0,32));
s.set_flag(516,((s.reg(0,4)^t0^(s.reg(0,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(0,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x778a4c
{
Step s(m,0x778a4c,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L778a54;
}
// guest 0x778a4e
{
Step s(m,0x778a4e,2);
s.put(0,4,s.reg(4,4));
s.retire();
}
L778a50:
// guest 0x778a50
{
Step s(m,0x778a50,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L778a54:
// guest 0x778a54
{
Step s(m,0x778a54,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x778a55
{
Step s(m,0x778a55,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x778a56
{
Step s(m,0x778a56,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
s.put(20,4,t1);
s.retire();
}
// guest 0x778a59
{
Step s(m,0x778a59,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x778a5d
{
Step s(m,0x778a5d,3);
[[maybe_unused]] const Word t0=mul(s.reg(20,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x778a60
{
Step s(m,0x778a60,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.set_flag(512,less(s.reg(0,4),t0,32));
s.set_flag(516,((s.reg(0,4)^t0^(s.reg(0,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(0,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x778a62
{
Step s(m,0x778a62,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x778a63
{
Step s(m,0x778a63,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L778aa4;
}
// guest 0x778a65
{
Step s(m,0x778a65,2);
s.put(28,4,s.reg(20,4));
s.retire();
}
// guest 0x778a67
{
Step s(m,0x778a67,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(s.reg(28,4),t1,32));
s.set_flag(516,((s.reg(28,4)^t1^(s.reg(28,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),t1,32));
s.put(28,4,sub(s.reg(28,4),t1,32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x778a6b
{
Step s(m,0x778a6b,2);
s.put(8,4,s.reg(0,4));
s.retire();
}
// guest 0x778a6d
{
Step s(m,0x778a6d,3);
s.put(4,4,s.reg(4,4));
s.retire();
}
L778a70:
// guest 0x778a70
{
Step s(m,0x778a70,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x778a72
{
Step s(m,0x778a72,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(24,4),s.reg(24,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x778a74
{
Step s(m,0x778a74,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L778a91;
}
// guest 0x778a76
{
Step s(m,0x778a76,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x778a7a
{
Step s(m,0x778a7a,6);
s.put(12,4,s.reg(12,4));
s.retire();
}
L778a80:
// guest 0x778a80
{
Step s(m,0x778a80,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(12,1,t0);
s.retire();
}
// guest 0x778a82
{
Step s(m,0x778a82,3);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
[[maybe_unused]] const Word t3=t2;
s.set_flag(512,less(s.reg(12,1),t3,8));
s.set_flag(516,((s.reg(12,1)^t3^(s.reg(12,1)-t3))>>4)&1);
s.set_flag(523,sborrow(s.reg(12,1),t3,8));
[[maybe_unused]] const Word t6=sub(s.reg(12,1),t3,8);
s.set_flag(519,sless(t6,0x0u,8));
s.set_flag(518,equal(t6,0x0u,8));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,8);
[[maybe_unused]] const Word t10=popcount(t9,8);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x778a85
{
Step s(m,0x778a85,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L778a91;
}
// guest 0x778a87
{
Step s(m,0x778a87,3);
s.set_flag(512,carry(s.reg(0,4),0x1u,32));
s.set_flag(516,((s.reg(0,4)^0x1u^(s.reg(0,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0x1u,32));
s.put(0,4,add(s.reg(0,4),0x1u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x778a8a
{
Step s(m,0x778a8a,3);
s.set_flag(512,carry(s.reg(4,4),0x1u,32));
s.set_flag(516,((s.reg(4,4)^0x1u^(s.reg(4,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.reg(4,4),0x1u,32));
s.put(4,4,add(s.reg(4,4),0x1u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x778a8d
{
Step s(m,0x778a8d,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.set_flag(512,less(s.reg(0,4),t0,32));
s.set_flag(516,((s.reg(0,4)^t0^(s.reg(0,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(0,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x778a8f
{
Step s(m,0x778a8f,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L778a80;
}
L778a91:
// guest 0x778a91
{
Step s(m,0x778a91,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.set_flag(512,less(s.reg(0,4),t0,32));
s.set_flag(516,((s.reg(0,4)^t0^(s.reg(0,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(0,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x778a93
{
Step s(m,0x778a93,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L778ab6;
}
// guest 0x778a95
{
Step s(m,0x778a95,3);
s.set_flag(512,carry(s.reg(8,4),0x1u,32));
s.set_flag(516,((s.reg(8,4)^0x1u^(s.reg(8,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.reg(8,4),0x1u,32));
s.put(8,4,add(s.reg(8,4),0x1u,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x778a98
{
Step s(m,0x778a98,3);
s.set_flag(512,carry(s.reg(20,4),0x1u,32));
s.set_flag(516,((s.reg(20,4)^0x1u^(s.reg(20,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.reg(20,4),0x1u,32));
s.put(20,4,add(s.reg(20,4),0x1u,32));
s.set_flag(519,sless(s.reg(20,4),0x0u,32));
s.set_flag(518,equal(s.reg(20,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(20,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x778a9b
{
Step s(m,0x778a9b,3);
s.set_flag(512,carry(s.reg(28,4),0x1u,32));
s.set_flag(516,((s.reg(28,4)^0x1u^(s.reg(28,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.reg(28,4),0x1u,32));
s.put(28,4,add(s.reg(28,4),0x1u,32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x778a9e
{
Step s(m,0x778a9e,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(8,4),t2,32));
s.set_flag(516,((s.reg(8,4)^t2^(s.reg(8,4)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),t2,32));
[[maybe_unused]] const Word t5=sub(s.reg(8,4),t2,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x778aa2
{
Step s(m,0x778aa2,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L778a70;
}
L778aa4:
// guest 0x778aa4
{
Step s(m,0x778aa4,2);
[[maybe_unused]] const Word t0=0xffffffffu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x778aa6
{
Step s(m,0x778aa6,5);
return s.call(0x7789d0,0x7050a0,0x778aab);
}
L778aab:
// guest 0x778aab
{
Step s(m,0x778aab,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x778aae
{
Step s(m,0x778aae,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x778aaf
{
Step s(m,0x778aaf,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x778ab0
{
Step s(m,0x778ab0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x778ab1
{
Step s(m,0x778ab1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x778ab2
{
Step s(m,0x778ab2,3);
s.set_flag(512,carry(s.reg(16,4),0x10u,32));
s.set_flag(516,((s.reg(16,4)^0x10u^(s.reg(16,4)+0x10u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x10u,32));
s.put(16,4,add(s.reg(16,4),0x10u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x778ab5
{
Step s(m,0x778ab5,1);
return s.ret(0);
}
L778ab6:
// guest 0x778ab6
{
Step s(m,0x778ab6,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(s.reg(20,4),t1,32));
s.set_flag(516,((s.reg(20,4)^t1^(s.reg(20,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(20,4),t1,32));
s.put(20,4,sub(s.reg(20,4),t1,32));
s.set_flag(519,sless(s.reg(20,4),0x0u,32));
s.set_flag(518,equal(s.reg(20,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(20,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x778aba
{
Step s(m,0x778aba,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x778abb
{
Step s(m,0x778abb,5);
return s.call(0x7789d0,0x705120,0x778ac0);
}
L778ac0:
// guest 0x778ac0
{
Step s(m,0x778ac0,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x778ac3
{
Step s(m,0x778ac3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x778ac4
{
Step s(m,0x778ac4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x778ac5
{
Step s(m,0x778ac5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x778ac6
{
Step s(m,0x778ac6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x778ac7
{
Step s(m,0x778ac7,3);
s.set_flag(512,carry(s.reg(16,4),0x10u,32));
s.set_flag(516,((s.reg(16,4)^0x10u^(s.reg(16,4)+0x10u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x10u,32));
s.put(16,4,add(s.reg(16,4),0x10u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x778aca
{
Step s(m,0x778aca,1);
return s.ret(0);
}
}
Transfer fn_778ad0(Machine& m,u32 pc){
switch(pc){
case 0x778ad0:goto L778ad0;
case 0x778aeb:goto L778aeb;
default: throw Fault{Stop::unknown_pc,pc};
}
L778ad0:
// guest 0x778ad0
{
Step s(m,0x778ad0,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x778ad5
{
Step s(m,0x778ad5,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,s.reg(0,4),32));
s.set_flag(516,((t2^s.reg(0,4)^(t2-s.reg(0,4)))>>4)&1);
s.set_flag(523,sborrow(t2,s.reg(0,4),32));
[[maybe_unused]] const Word t5=sub(t2,s.reg(0,4),32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x778ad8
{
Step s(m,0x778ad8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L778af0;
}
// guest 0x778ada
{
Step s(m,0x778ada,6);
s.put(8,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x778ae0
{
Step s(m,0x778ae0,5);
[[maybe_unused]] const Word t0=0x9813f0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x778ae5
{
Step s(m,0x778ae5,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x778ae6
{
Step s(m,0x778ae6,5);
return s.call(0x778ad0,0x6e15d0,0x778aeb);
}
L778aeb:
// guest 0x778aeb
{
Step s(m,0x778aeb,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x778aee
{
Step s(m,0x778aee,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
L778af0:
// guest 0x778af0
{
Step s(m,0x778af0,1);
return s.ret(0);
}
}
Transfer fn_779240(Machine& m,u32 pc){
switch(pc){
case 0x779240:goto L779240;
case 0x77925b:goto L77925b;
case 0x779295:goto L779295;
case 0x7792b1:goto L7792b1;
default: throw Fault{Stop::unknown_pc,pc};
}
L779240:
// guest 0x779240
{
Step s(m,0x779240,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779241
{
Step s(m,0x779241,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x779245
{
Step s(m,0x779245,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0xffffffffu,32));
s.set_flag(516,((t2^0xffffffffu^(t2-0xffffffffu))>>4)&1);
s.set_flag(523,sborrow(t2,0xffffffffu,32));
[[maybe_unused]] const Word t5=sub(t2,0xffffffffu,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x779249
{
Step s(m,0x779249,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L779262;
}
// guest 0x77924b
{
Step s(m,0x77924b,5);
s.put(0,4,s.load(0xa17e2cu,4));
s.retire();
}
// guest 0x779250
{
Step s(m,0x779250,5);
[[maybe_unused]] const Word t0=0x9813c4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779255
{
Step s(m,0x779255,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779256
{
Step s(m,0x779256,5);
return s.call(0x779240,0x6e0f80,0x77925b);
}
L77925b:
// guest 0x77925b
{
Step s(m,0x77925b,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77925e
{
Step s(m,0x77925e,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779260
{
Step s(m,0x779260,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x779261
{
Step s(m,0x779261,1);
return s.ret(0);
}
L779262:
// guest 0x779262
{
Step s(m,0x779262,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x779266
{
Step s(m,0x779266,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(4,4),s.reg(4,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779268
{
Step s(m,0x779268,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L77926e;
}
// guest 0x77926a
{
Step s(m,0x77926a,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,4,bit_xor(s.reg(4,4),s.reg(4,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77926c
{
Step s(m,0x77926c,2);
s.retire();
goto L779277;
}
L77926e:
// guest 0x77926e
{
Step s(m,0x77926e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x779271
{
Step s(m,0x779271,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(s.reg(4,4),t0,32));
s.set_flag(516,((s.reg(4,4)^t0^(s.reg(4,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(4,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x779273
{
Step s(m,0x779273,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L779277;
}
// guest 0x779275
{
Step s(m,0x779275,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
L779277:
// guest 0x779277
{
Step s(m,0x779277,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x77927b
{
Step s(m,0x77927b,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77927d
{
Step s(m,0x77927d,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L779281;
}
// guest 0x77927f
{
Step s(m,0x77927f,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
L779281:
// guest 0x779281
{
Step s(m,0x779281,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(s.reg(0,4),t0,32));
s.set_flag(516,((s.reg(0,4)^t0^(s.reg(0,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(0,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x779283
{
Step s(m,0x779283,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L77929a;
}
// guest 0x779285
{
Step s(m,0x779285,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x779288
{
Step s(m,0x779288,2);
s.put(0,4,s.reg(4,4));
s.retire();
}
// guest 0x77928a
{
Step s(m,0x77928a,2);
s.set_flag(512,less(s.reg(0,4),s.reg(4,4),32));
s.set_flag(516,((s.reg(0,4)^s.reg(4,4)^(s.reg(0,4)-s.reg(4,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),s.reg(4,4),32));
s.put(0,4,sub(s.reg(0,4),s.reg(4,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77928c
{
Step s(m,0x77928c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77928d
{
Step s(m,0x77928d,2);
s.set_flag(512,carry(s.reg(8,4),s.reg(4,4),32));
s.set_flag(516,((s.reg(8,4)^s.reg(4,4)^(s.reg(8,4)+s.reg(4,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(8,4),s.reg(4,4),32));
s.put(8,4,add(s.reg(8,4),s.reg(4,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77928f
{
Step s(m,0x77928f,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779290
{
Step s(m,0x779290,5);
return s.call(0x779240,0x6ec9b0,0x779295);
}
L779295:
// guest 0x779295
{
Step s(m,0x779295,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x779298
{
Step s(m,0x779298,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x779299
{
Step s(m,0x779299,1);
return s.ret(0);
}
L77929a:
// guest 0x77929a
{
Step s(m,0x77929a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x77929d
{
Step s(m,0x77929d,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.set_flag(512,less(s.reg(0,4),t0,32));
s.set_flag(516,((s.reg(0,4)^t0^(s.reg(0,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(0,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x77929f
{
Step s(m,0x77929f,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7792a3;
}
// guest 0x7792a1
{
Step s(m,0x7792a1,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
L7792a3:
// guest 0x7792a3
{
Step s(m,0x7792a3,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7792a6
{
Step s(m,0x7792a6,2);
s.set_flag(512,less(s.reg(0,4),s.reg(4,4),32));
s.set_flag(516,((s.reg(0,4)^s.reg(4,4)^(s.reg(0,4)-s.reg(4,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),s.reg(4,4),32));
s.put(0,4,sub(s.reg(0,4),s.reg(4,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7792a8
{
Step s(m,0x7792a8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7792a9
{
Step s(m,0x7792a9,2);
s.set_flag(512,carry(s.reg(8,4),s.reg(4,4),32));
s.set_flag(516,((s.reg(8,4)^s.reg(4,4)^(s.reg(8,4)+s.reg(4,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(8,4),s.reg(4,4),32));
s.put(8,4,add(s.reg(8,4),s.reg(4,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7792ab
{
Step s(m,0x7792ab,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7792ac
{
Step s(m,0x7792ac,5);
return s.call(0x779240,0x6ec9b0,0x7792b1);
}
L7792b1:
// guest 0x7792b1
{
Step s(m,0x7792b1,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7792b4
{
Step s(m,0x7792b4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7792b5
{
Step s(m,0x7792b5,1);
return s.ret(0);
}
}
Transfer fn_779340(Machine& m,u32 pc){
switch(pc){
case 0x779340:goto L779340;
case 0x77935b:goto L77935b;
case 0x7793af:goto L7793af;
case 0x7793cf:goto L7793cf;
case 0x7793e7:goto L7793e7;
case 0x7793fa:goto L7793fa;
case 0x779411:goto L779411;
case 0x779433:goto L779433;
case 0x779444:goto L779444;
case 0x779451:goto L779451;
default: throw Fault{Stop::unknown_pc,pc};
}
L779340:
// guest 0x779340
{
Step s(m,0x779340,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779341
{
Step s(m,0x779341,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x779345
{
Step s(m,0x779345,4);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0xffffffffu,32));
s.set_flag(516,((t2^0xffffffffu^(t2-0xffffffffu))>>4)&1);
s.set_flag(523,sborrow(t2,0xffffffffu,32));
[[maybe_unused]] const Word t5=sub(t2,0xffffffffu,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x779349
{
Step s(m,0x779349,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L779363;
}
// guest 0x77934b
{
Step s(m,0x77934b,5);
s.put(0,4,s.load(0xa17e2cu,4));
s.retire();
}
// guest 0x779350
{
Step s(m,0x779350,5);
[[maybe_unused]] const Word t0=0x9813c4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779355
{
Step s(m,0x779355,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779356
{
Step s(m,0x779356,5);
return s.call(0x779340,0x6e0f80,0x77935b);
}
L77935b:
// guest 0x77935b
{
Step s(m,0x77935b,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77935e
{
Step s(m,0x77935e,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_or(s.reg(0,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779361
{
Step s(m,0x779361,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x779362
{
Step s(m,0x779362,1);
return s.ret(0);
}
L779363:
// guest 0x779363
{
Step s(m,0x779363,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779364
{
Step s(m,0x779364,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x779368
{
Step s(m,0x779368,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(28,4),s.reg(28,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77936a
{
Step s(m,0x77936a,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L779370;
}
// guest 0x77936c
{
Step s(m,0x77936c,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(28,4,bit_xor(s.reg(28,4),s.reg(28,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77936e
{
Step s(m,0x77936e,2);
s.retire();
goto L779379;
}
L779370:
// guest 0x779370
{
Step s(m,0x779370,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x779373
{
Step s(m,0x779373,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(s.reg(28,4),t0,32));
s.set_flag(516,((s.reg(28,4)^t0^(s.reg(28,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(28,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x779375
{
Step s(m,0x779375,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L779379;
}
// guest 0x779377
{
Step s(m,0x779377,2);
s.put(28,4,s.reg(0,4));
s.retire();
}
L779379:
// guest 0x779379
{
Step s(m,0x779379,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77937a
{
Step s(m,0x77937a,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x77937e
{
Step s(m,0x77937e,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(24,4),s.reg(24,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779380
{
Step s(m,0x779380,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L779384;
}
// guest 0x779382
{
Step s(m,0x779382,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(24,4,bit_xor(s.reg(24,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
L779384:
// guest 0x779384
{
Step s(m,0x779384,2);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.set_flag(512,less(s.reg(24,4),t0,32));
s.set_flag(516,((s.reg(24,4)^t0^(s.reg(24,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(24,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x779386
{
Step s(m,0x779386,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L77938c;
}
// guest 0x779388
{
Step s(m,0x779388,2);
s.put(24,4,s.reg(28,4));
s.retire();
}
// guest 0x77938a
{
Step s(m,0x77938a,2);
s.retire();
goto L779395;
}
L77938c:
// guest 0x77938c
{
Step s(m,0x77938c,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x77938f
{
Step s(m,0x77938f,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(s.reg(24,4),t0,32));
s.set_flag(516,((s.reg(24,4)^t0^(s.reg(24,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(24,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x779391
{
Step s(m,0x779391,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L779395;
}
// guest 0x779393
{
Step s(m,0x779393,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
L779395:
// guest 0x779395
{
Step s(m,0x779395,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779396
{
Step s(m,0x779396,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x77939a
{
Step s(m,0x77939a,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(12,4),s.reg(12,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77939c
{
Step s(m,0x77939c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7793ba;
}
// guest 0x77939e
{
Step s(m,0x77939e,6);
s.put(4,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x7793a4
{
Step s(m,0x7793a4,5);
[[maybe_unused]] const Word t0=0x9815f4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7793a9
{
Step s(m,0x7793a9,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7793aa
{
Step s(m,0x7793aa,5);
return s.call(0x779340,0x6e0f80,0x7793af);
}
L7793af:
// guest 0x7793af
{
Step s(m,0x7793af,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7793b2
{
Step s(m,0x7793b2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7793b3
{
Step s(m,0x7793b3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7793b4
{
Step s(m,0x7793b4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7793b5
{
Step s(m,0x7793b5,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_or(s.reg(0,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7793b8
{
Step s(m,0x7793b8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7793b9
{
Step s(m,0x7793b9,1);
return s.ret(0);
}
L7793ba:
// guest 0x7793ba
{
Step s(m,0x7793ba,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7793bd
{
Step s(m,0x7793bd,5);
s.set_flag(512,less(s.reg(0,4),0xa1b450u,32));
s.set_flag(516,((s.reg(0,4)^0xa1b450u^(s.reg(0,4)-0xa1b450u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa1b450u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa1b450u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7793c2
{
Step s(m,0x7793c2,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7793f2;
}
// guest 0x7793c4
{
Step s(m,0x7793c4,5);
[[maybe_unused]] const Word t0=0xa1b450u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7793c9
{
Step s(m,0x7793c9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7793ca
{
Step s(m,0x7793ca,5);
return s.call(0x779340,0x6d5670,0x7793cf);
}
L7793cf:
// guest 0x7793cf
{
Step s(m,0x7793cf,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7793d2
{
Step s(m,0x7793d2,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7793d4
{
Step s(m,0x7793d4,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7793f2;
}
// guest 0x7793d6
{
Step s(m,0x7793d6,6);
s.put(8,4,s.load(0xa17ca4u,4));
s.retire();
}
// guest 0x7793dc
{
Step s(m,0x7793dc,5);
[[maybe_unused]] const Word t0=0x9815ccu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7793e1
{
Step s(m,0x7793e1,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7793e2
{
Step s(m,0x7793e2,5);
return s.call(0x779340,0x6e0f80,0x7793e7);
}
L7793e7:
// guest 0x7793e7
{
Step s(m,0x7793e7,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7793ea
{
Step s(m,0x7793ea,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7793eb
{
Step s(m,0x7793eb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7793ec
{
Step s(m,0x7793ec,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7793ed
{
Step s(m,0x7793ed,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_or(s.reg(0,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7793f0
{
Step s(m,0x7793f0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7793f1
{
Step s(m,0x7793f1,1);
return s.ret(0);
}
L7793f2:
// guest 0x7793f2
{
Step s(m,0x7793f2,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7793f3
{
Step s(m,0x7793f3,2);
s.set_flag(512,less(s.reg(24,4),s.reg(28,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(28,4)^(s.reg(24,4)-s.reg(28,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),s.reg(28,4),32));
s.put(24,4,sub(s.reg(24,4),s.reg(28,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7793f5
{
Step s(m,0x7793f5,5);
return s.call(0x779340,0x6ecc00,0x7793fa);
}
L7793fa:
// guest 0x7793fa
{
Step s(m,0x7793fa,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7793fd
{
Step s(m,0x7793fd,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.set_flag(512,less(s.reg(0,4),t0,32));
s.set_flag(516,((s.reg(0,4)^t0^(s.reg(0,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(0,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7793ff
{
Step s(m,0x7793ff,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L77941c;
}
// guest 0x779401
{
Step s(m,0x779401,5);
s.put(0,4,s.load(0xa17ca4u,4));
s.retire();
}
// guest 0x779406
{
Step s(m,0x779406,5);
[[maybe_unused]] const Word t0=0x9815a8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77940b
{
Step s(m,0x77940b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77940c
{
Step s(m,0x77940c,5);
return s.call(0x779340,0x6e0f80,0x779411);
}
L779411:
// guest 0x779411
{
Step s(m,0x779411,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x779414
{
Step s(m,0x779414,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x779415
{
Step s(m,0x779415,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x779416
{
Step s(m,0x779416,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x779417
{
Step s(m,0x779417,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_or(s.reg(0,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77941a
{
Step s(m,0x77941a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x77941b
{
Step s(m,0x77941b,1);
return s.ret(0);
}
L77941c:
// guest 0x77941c
{
Step s(m,0x77941c,4);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x1u,32));
s.set_flag(516,((t2^0x1u^(t2-0x1u))>>4)&1);
s.set_flag(523,sborrow(t2,0x1u,32));
[[maybe_unused]] const Word t5=sub(t2,0x1u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x779420
{
Step s(m,0x779420,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L77943e;
}
// guest 0x779422
{
Step s(m,0x779422,6);
s.put(4,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x779428
{
Step s(m,0x779428,5);
[[maybe_unused]] const Word t0=0x9813f0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77942d
{
Step s(m,0x77942d,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77942e
{
Step s(m,0x77942e,5);
return s.call(0x779340,0x6e15d0,0x779433);
}
L779433:
// guest 0x779433
{
Step s(m,0x779433,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x779436
{
Step s(m,0x779436,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x779437
{
Step s(m,0x779437,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x779438
{
Step s(m,0x779438,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x779439
{
Step s(m,0x779439,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_or(s.reg(0,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77943c
{
Step s(m,0x77943c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x77943d
{
Step s(m,0x77943d,1);
return s.ret(0);
}
L77943e:
// guest 0x77943e
{
Step s(m,0x77943e,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77943f
{
Step s(m,0x77943f,5);
return s.call(0x779340,0x6ecc50,0x779444);
}
L779444:
// guest 0x779444
{
Step s(m,0x779444,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x779447
{
Step s(m,0x779447,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779448
{
Step s(m,0x779448,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779449
{
Step s(m,0x779449,2);
s.set_flag(512,carry(s.reg(8,4),s.reg(28,4),32));
s.set_flag(516,((s.reg(8,4)^s.reg(28,4)^(s.reg(8,4)+s.reg(28,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(8,4),s.reg(28,4),32));
s.put(8,4,add(s.reg(8,4),s.reg(28,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77944b
{
Step s(m,0x77944b,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77944c
{
Step s(m,0x77944c,5);
return s.call(0x779340,0x695030,0x779451);
}
L779451:
// guest 0x779451
{
Step s(m,0x779451,3);
s.set_flag(512,carry(s.reg(16,4),0x10u,32));
s.set_flag(516,((s.reg(16,4)^0x10u^(s.reg(16,4)+0x10u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x10u,32));
s.put(16,4,add(s.reg(16,4),0x10u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x779454
{
Step s(m,0x779454,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x779455
{
Step s(m,0x779455,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x779456
{
Step s(m,0x779456,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x779457
{
Step s(m,0x779457,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779459
{
Step s(m,0x779459,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x77945a
{
Step s(m,0x77945a,1);
return s.ret(0);
}
}
Transfer fn_779460(Machine& m,u32 pc){
switch(pc){
case 0x779460:goto L779460;
case 0x77947b:goto L77947b;
case 0x7794b3:goto L7794b3;
case 0x7794d2:goto L7794d2;
case 0x7794df:goto L7794df;
case 0x7794f8:goto L7794f8;
case 0x779509:goto L779509;
case 0x779513:goto L779513;
case 0x779534:goto L779534;
default: throw Fault{Stop::unknown_pc,pc};
}
L779460:
// guest 0x779460
{
Step s(m,0x779460,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779461
{
Step s(m,0x779461,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x779465
{
Step s(m,0x779465,4);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0xffffffffu,32));
s.set_flag(516,((t2^0xffffffffu^(t2-0xffffffffu))>>4)&1);
s.set_flag(523,sborrow(t2,0xffffffffu,32));
[[maybe_unused]] const Word t5=sub(t2,0xffffffffu,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x779469
{
Step s(m,0x779469,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L779483;
}
// guest 0x77946b
{
Step s(m,0x77946b,5);
s.put(0,4,s.load(0xa17e2cu,4));
s.retire();
}
// guest 0x779470
{
Step s(m,0x779470,5);
[[maybe_unused]] const Word t0=0x9813c4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779475
{
Step s(m,0x779475,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779476
{
Step s(m,0x779476,5);
return s.call(0x779460,0x6e0f80,0x77947b);
}
L77947b:
// guest 0x77947b
{
Step s(m,0x77947b,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77947e
{
Step s(m,0x77947e,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_or(s.reg(0,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779481
{
Step s(m,0x779481,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x779482
{
Step s(m,0x779482,1);
return s.ret(0);
}
L779483:
// guest 0x779483
{
Step s(m,0x779483,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779484
{
Step s(m,0x779484,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x779488
{
Step s(m,0x779488,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(12,4),s.reg(12,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77948a
{
Step s(m,0x77948a,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L779524;
}
// guest 0x779490
{
Step s(m,0x779490,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(12,4),t2,32));
s.set_flag(516,((s.reg(12,4)^t2^(s.reg(12,4)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(12,4),t2,32));
[[maybe_unused]] const Word t5=sub(s.reg(12,4),t2,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x779493
{
Step s(m,0x779493,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L779524;
}
// guest 0x779499
{
Step s(m,0x779499,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77949a
{
Step s(m,0x77949a,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x77949e
{
Step s(m,0x77949e,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(24,4),s.reg(24,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7794a0
{
Step s(m,0x7794a0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7794bd;
}
// guest 0x7794a2
{
Step s(m,0x7794a2,6);
s.put(4,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x7794a8
{
Step s(m,0x7794a8,5);
[[maybe_unused]] const Word t0=0x981650u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7794ad
{
Step s(m,0x7794ad,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7794ae
{
Step s(m,0x7794ae,5);
return s.call(0x779460,0x6e0f80,0x7794b3);
}
L7794b3:
// guest 0x7794b3
{
Step s(m,0x7794b3,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L7794b6:
// guest 0x7794b6
{
Step s(m,0x7794b6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7794b7
{
Step s(m,0x7794b7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7794b8
{
Step s(m,0x7794b8,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_or(s.reg(0,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7794bb
{
Step s(m,0x7794bb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7794bc
{
Step s(m,0x7794bc,1);
return s.ret(0);
}
L7794bd:
// guest 0x7794bd
{
Step s(m,0x7794bd,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7794c0
{
Step s(m,0x7794c0,5);
s.set_flag(512,less(s.reg(0,4),0xa1b450u,32));
s.set_flag(516,((s.reg(0,4)^0xa1b450u^(s.reg(0,4)-0xa1b450u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa1b450u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa1b450u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7794c5
{
Step s(m,0x7794c5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7794d9;
}
// guest 0x7794c7
{
Step s(m,0x7794c7,5);
[[maybe_unused]] const Word t0=0xa1b450u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7794cc
{
Step s(m,0x7794cc,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7794cd
{
Step s(m,0x7794cd,5);
return s.call(0x779460,0x6d5670,0x7794d2);
}
L7794d2:
// guest 0x7794d2
{
Step s(m,0x7794d2,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7794d5
{
Step s(m,0x7794d5,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7794d7
{
Step s(m,0x7794d7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7794e7;
}
L7794d9:
// guest 0x7794d9
{
Step s(m,0x7794d9,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7794da
{
Step s(m,0x7794da,5);
return s.call(0x779460,0x6ecc00,0x7794df);
}
L7794df:
// guest 0x7794df
{
Step s(m,0x7794df,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7794e2
{
Step s(m,0x7794e2,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(t0,0x1u,32));
s.set_flag(516,((t0^0x1u^(t0-0x1u))>>4)&1);
s.set_flag(523,sborrow(t0,0x1u,32));
[[maybe_unused]] const Word t3=sub(t0,0x1u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7794e5
{
Step s(m,0x7794e5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L779502;
}
L7794e7:
// guest 0x7794e7
{
Step s(m,0x7794e7,6);
s.put(8,4,s.load(0xa17ca4u,4));
s.retire();
}
// guest 0x7794ed
{
Step s(m,0x7794ed,5);
[[maybe_unused]] const Word t0=0x981620u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7794f2
{
Step s(m,0x7794f2,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7794f3
{
Step s(m,0x7794f3,5);
return s.call(0x779460,0x6e0f80,0x7794f8);
}
L7794f8:
// guest 0x7794f8
{
Step s(m,0x7794f8,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7794fb
{
Step s(m,0x7794fb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7794fc
{
Step s(m,0x7794fc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7794fd
{
Step s(m,0x7794fd,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_or(s.reg(0,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779500
{
Step s(m,0x779500,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x779501
{
Step s(m,0x779501,1);
return s.ret(0);
}
L779502:
// guest 0x779502
{
Step s(m,0x779502,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x779504
{
Step s(m,0x779504,5);
return s.call(0x779460,0x778ad0,0x779509);
}
L779509:
// guest 0x779509
{
Step s(m,0x779509,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77950b
{
Step s(m,0x77950b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7794b6;
}
// guest 0x77950d
{
Step s(m,0x77950d,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77950e
{
Step s(m,0x77950e,5);
return s.call(0x779460,0x6ecc50,0x779513);
}
L779513:
// guest 0x779513
{
Step s(m,0x779513,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x779516
{
Step s(m,0x779516,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(8,1,t0);
s.retire();
}
// guest 0x779518
{
Step s(m,0x779518,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77951b
{
Step s(m,0x77951b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x77951c
{
Step s(m,0x77951c,3);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
[[maybe_unused]] const Word t2=s.reg(8,1);
s.store(t1,1,t2);
s.retire();
}
// guest 0x77951f
{
Step s(m,0x77951f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x779520
{
Step s(m,0x779520,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779522
{
Step s(m,0x779522,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x779523
{
Step s(m,0x779523,1);
return s.ret(0);
}
L779524:
// guest 0x779524
{
Step s(m,0x779524,5);
s.put(0,4,s.load(0xa17ca4u,4));
s.retire();
}
// guest 0x779529
{
Step s(m,0x779529,5);
[[maybe_unused]] const Word t0=0x981544u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77952e
{
Step s(m,0x77952e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77952f
{
Step s(m,0x77952f,5);
return s.call(0x779460,0x6e0f80,0x779534);
}
L779534:
// guest 0x779534
{
Step s(m,0x779534,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x779537
{
Step s(m,0x779537,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x779538
{
Step s(m,0x779538,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_or(s.reg(0,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77953b
{
Step s(m,0x77953b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x77953c
{
Step s(m,0x77953c,1);
return s.ret(0);
}
}
Transfer fn_779540(Machine& m,u32 pc){
switch(pc){
case 0x779540:goto L779540;
case 0x779568:goto L779568;
case 0x779575:goto L779575;
case 0x779592:goto L779592;
case 0x7795aa:goto L7795aa;
default: throw Fault{Stop::unknown_pc,pc};
}
L779540:
// guest 0x779540
{
Step s(m,0x779540,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x779543
{
Step s(m,0x779543,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x779546
{
Step s(m,0x779546,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779548
{
Step s(m,0x779548,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L779599;
}
// guest 0x77954a
{
Step s(m,0x77954a,7);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x54u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
[[maybe_unused]] const Word t4=bit_and(t3,0x20000u,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779551
{
Step s(m,0x779551,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L779599;
}
// guest 0x779553
{
Step s(m,0x779553,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x98u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,32));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,32));
[[maybe_unused]] const Word t5=sub(t2,0x0u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x77955a
{
Step s(m,0x77955a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L779599;
}
// guest 0x77955c
{
Step s(m,0x77955c,5);
s.put(0,4,s.load(0xa18598u,4));
s.retire();
}
// guest 0x779561
{
Step s(m,0x779561,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779562
{
Step s(m,0x779562,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779563
{
Step s(m,0x779563,5);
return s.call(0x779540,0x702c30,0x779568);
}
L779568:
// guest 0x779568
{
Step s(m,0x779568,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77956b
{
Step s(m,0x77956b,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(t0,0xffffffffu,32));
s.set_flag(516,((t0^0xffffffffu^(t0-0xffffffffu))>>4)&1);
s.set_flag(523,sborrow(t0,0xffffffffu,32));
[[maybe_unused]] const Word t3=sub(t0,0xffffffffu,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x77956e
{
Step s(m,0x77956e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L77957d;
}
// guest 0x779570
{
Step s(m,0x779570,5);
return s.call(0x779540,0x6e0fc0,0x779575);
}
L779575:
// guest 0x779575
{
Step s(m,0x779575,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779577
{
Step s(m,0x779577,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L779581;
}
// guest 0x779579
{
Step s(m,0x779579,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_or(s.reg(0,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77957c
{
Step s(m,0x77957c,1);
return s.ret(0);
}
L77957d:
// guest 0x77957d
{
Step s(m,0x77957d,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77957f
{
Step s(m,0x77957f,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7795b0;
}
L779581:
// guest 0x779581
{
Step s(m,0x779581,6);
s.put(4,4,s.load(0xa18598u,4));
s.retire();
}
// guest 0x779587
{
Step s(m,0x779587,5);
[[maybe_unused]] const Word t0=0x9816a0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77958c
{
Step s(m,0x77958c,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77958d
{
Step s(m,0x77958d,5);
return s.call(0x779540,0x6e0f80,0x779592);
}
L779592:
// guest 0x779592
{
Step s(m,0x779592,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x779595
{
Step s(m,0x779595,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_or(s.reg(0,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779598
{
Step s(m,0x779598,1);
return s.ret(0);
}
L779599:
// guest 0x779599
{
Step s(m,0x779599,6);
s.put(8,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x77959f
{
Step s(m,0x77959f,5);
[[maybe_unused]] const Word t0=0x98167cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7795a4
{
Step s(m,0x7795a4,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7795a5
{
Step s(m,0x7795a5,5);
return s.call(0x779540,0x6e0f80,0x7795aa);
}
L7795aa:
// guest 0x7795aa
{
Step s(m,0x7795aa,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7795ad
{
Step s(m,0x7795ad,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_or(s.reg(0,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
L7795b0:
// guest 0x7795b0
{
Step s(m,0x7795b0,1);
return s.ret(0);
}
}
Transfer fn_779c90(Machine& m,u32 pc){
switch(pc){
case 0x779c90:goto L779c90;
case 0x779cc1:goto L779cc1;
case 0x779cd4:goto L779cd4;
case 0x779ce0:goto L779ce0;
default: throw Fault{Stop::unknown_pc,pc};
}
L779c90:
// guest 0x779c90
{
Step s(m,0x779c90,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779c91
{
Step s(m,0x779c91,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779c92
{
Step s(m,0x779c92,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x779c96
{
Step s(m,0x779c96,5);
s.put(12,4,0x1u);
s.retire();
}
// guest 0x779c9b
{
Step s(m,0x779c9b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,s.reg(12,4),32));
s.set_flag(516,((t1^s.reg(12,4)^(t1+s.reg(12,4)))>>4)&1);
s.set_flag(523,scarry(t1,s.reg(12,4),32));
[[maybe_unused]] const Word t4=add(t1,s.reg(12,4),32);
s.store(t0,4,t4);
[[maybe_unused]] const Word t6=s.load(t0,4);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x779c9e
{
Step s(m,0x779c9e,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x3du,32));
s.set_flag(516,((t2^0x3du^(t2-0x3du))>>4)&1);
s.set_flag(523,sborrow(t2,0x3du,32));
[[maybe_unused]] const Word t5=sub(t2,0x3du,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x779ca2
{
Step s(m,0x779ca2,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779ca3
{
Step s(m,0x779ca3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L779cff;
}
// guest 0x779ca5
{
Step s(m,0x779ca5,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x7fffff83u,32));
s.set_flag(516,((t2^0x7fffff83u^(t2-0x7fffff83u))>>4)&1);
s.set_flag(523,sborrow(t2,0x7fffff83u,32));
[[maybe_unused]] const Word t5=sub(t2,0x7fffff83u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x779cac
{
Step s(m,0x779cac,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x779caf
{
Step s(m,0x779caf,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L779cca;
}
// guest 0x779cb1
{
Step s(m,0x779cb1,5);
s.put(0,4,s.load(0xa18598u,4));
s.retire();
}
// guest 0x779cb6
{
Step s(m,0x779cb6,5);
[[maybe_unused]] const Word t0=0x981988u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779cbb
{
Step s(m,0x779cbb,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779cbc
{
Step s(m,0x779cbc,5);
return s.call(0x779c90,0x6e0f80,0x779cc1);
}
L779cc1:
// guest 0x779cc1
{
Step s(m,0x779cc1,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x779cc4
{
Step s(m,0x779cc4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x779cc5
{
Step s(m,0x779cc5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x779cc6
{
Step s(m,0x779cc6,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779cc8
{
Step s(m,0x779cc8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x779cc9
{
Step s(m,0x779cc9,1);
return s.ret(0);
}
L779cca:
// guest 0x779cca
{
Step s(m,0x779cca,5);
[[maybe_unused]] const Word t0=0x100u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779ccf
{
Step s(m,0x779ccf,5);
return s.call(0x779c90,0x6decd0,0x779cd4);
}
L779cd4:
// guest 0x779cd4
{
Step s(m,0x779cd4,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x779cd7
{
Step s(m,0x779cd7,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779cd9
{
Step s(m,0x779cd9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L779ce6;
}
// guest 0x779cdb
{
Step s(m,0x779cdb,5);
return s.call(0x779c90,0x6e1210,0x779ce0);
}
L779ce0:
// guest 0x779ce0
{
Step s(m,0x779ce0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x779ce1
{
Step s(m,0x779ce1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x779ce2
{
Step s(m,0x779ce2,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779ce4
{
Step s(m,0x779ce4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x779ce5
{
Step s(m,0x779ce5,1);
return s.ret(0);
}
L779ce6:
// guest 0x779ce6
{
Step s(m,0x779ce6,2);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x779ce8
{
Step s(m,0x779ce8,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x779cef
{
Step s(m,0x779cef,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x779cf2
{
Step s(m,0x779cf2,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x779cf5
{
Step s(m,0x779cf5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x779cf8
{
Step s(m,0x779cf8,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=0xffffffffu;
s.store(t0,4,t1);
s.retire();
}
L779cff:
// guest 0x779cff
{
Step s(m,0x779cff,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x779d03
{
Step s(m,0x779d03,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,s.reg(12,4),32));
s.set_flag(516,((t0^s.reg(12,4)^(t0+s.reg(12,4)))>>4)&1);
s.set_flag(523,scarry(t0,s.reg(12,4),32));
[[maybe_unused]] const Word t3=add(t0,s.reg(12,4),32);
s.store(s.reg(0,4),4,t3);
[[maybe_unused]] const Word t5=s.load(s.reg(0,4),4);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x779d05
{
Step s(m,0x779d05,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,s.reg(12,4),32));
s.set_flag(516,((t1^s.reg(12,4)^(t1+s.reg(12,4)))>>4)&1);
s.set_flag(523,scarry(t1,s.reg(12,4),32));
[[maybe_unused]] const Word t4=add(t1,s.reg(12,4),32);
s.store(t0,4,t4);
[[maybe_unused]] const Word t6=s.load(t0,4);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x779d08
{
Step s(m,0x779d08,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,s.reg(12,4),32));
s.set_flag(516,((t1^s.reg(12,4)^(t1+s.reg(12,4)))>>4)&1);
s.set_flag(523,scarry(t1,s.reg(12,4),32));
[[maybe_unused]] const Word t4=add(t1,s.reg(12,4),32);
s.store(t0,4,t4);
[[maybe_unused]] const Word t6=s.load(t0,4);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x779d0b
{
Step s(m,0x779d0b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x779d0e
{
Step s(m,0x779d0e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x779d11
{
Step s(m,0x779d11,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x779d12
{
Step s(m,0x779d12,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(8,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.reg(0,4);
s.store(t2,4,t3);
s.retire();
}
// guest 0x779d16
{
Step s(m,0x779d16,6);
s.set_flag(512,carry(s.load(0xa163b8u,4),s.reg(12,4),32));
s.set_flag(516,((s.load(0xa163b8u,4)^s.reg(12,4)^(s.load(0xa163b8u,4)+s.reg(12,4)))>>4)&1);
s.set_flag(523,scarry(s.load(0xa163b8u,4),s.reg(12,4),32));
s.store(0xa163b8u,4,add(s.load(0xa163b8u,4),s.reg(12,4),32));
s.set_flag(519,sless(s.load(0xa163b8u,4),0x0u,32));
s.set_flag(518,equal(s.load(0xa163b8u,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.load(0xa163b8u,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x779d1c
{
Step s(m,0x779d1c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x779d1d
{
Step s(m,0x779d1d,5);
s.put(0,4,0xa163b8u);
s.retire();
}
// guest 0x779d22
{
Step s(m,0x779d22,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x779d23
{
Step s(m,0x779d23,1);
return s.ret(0);
}
}
Transfer fn_779d30(Machine& m,u32 pc){
switch(pc){
case 0x779d30:goto L779d30;
case 0x779d5c:goto L779d5c;
case 0x779d6e:goto L779d6e;
case 0x779d7a:goto L779d7a;
default: throw Fault{Stop::unknown_pc,pc};
}
L779d30:
// guest 0x779d30
{
Step s(m,0x779d30,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779d31
{
Step s(m,0x779d31,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x779d35
{
Step s(m,0x779d35,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,0x1u,32));
s.set_flag(516,((t1^0x1u^(t1+0x1u))>>4)&1);
s.set_flag(523,scarry(t1,0x1u,32));
[[maybe_unused]] const Word t4=add(t1,0x1u,32);
s.store(t0,4,t4);
[[maybe_unused]] const Word t6=s.load(t0,4);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x779d39
{
Step s(m,0x779d39,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,32));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,32));
[[maybe_unused]] const Word t5=sub(t2,0x0u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x779d3d
{
Step s(m,0x779d3d,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779d3e
{
Step s(m,0x779d3e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L779d97;
}
// guest 0x779d40
{
Step s(m,0x779d40,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x7fffff83u,32));
s.set_flag(516,((t2^0x7fffff83u^(t2-0x7fffff83u))>>4)&1);
s.set_flag(523,sborrow(t2,0x7fffff83u,32));
[[maybe_unused]] const Word t5=sub(t2,0x7fffff83u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x779d47
{
Step s(m,0x779d47,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x779d4a
{
Step s(m,0x779d4a,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L779d64;
}
// guest 0x779d4c
{
Step s(m,0x779d4c,5);
s.put(0,4,s.load(0xa18598u,4));
s.retire();
}
// guest 0x779d51
{
Step s(m,0x779d51,5);
[[maybe_unused]] const Word t0=0x981988u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779d56
{
Step s(m,0x779d56,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779d57
{
Step s(m,0x779d57,5);
return s.call(0x779d30,0x6e0f80,0x779d5c);
}
L779d5c:
// guest 0x779d5c
{
Step s(m,0x779d5c,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x779d5f
{
Step s(m,0x779d5f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x779d60
{
Step s(m,0x779d60,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779d62
{
Step s(m,0x779d62,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x779d63
{
Step s(m,0x779d63,1);
return s.ret(0);
}
L779d64:
// guest 0x779d64
{
Step s(m,0x779d64,5);
[[maybe_unused]] const Word t0=0x100u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779d69
{
Step s(m,0x779d69,5);
return s.call(0x779d30,0x6decd0,0x779d6e);
}
L779d6e:
// guest 0x779d6e
{
Step s(m,0x779d6e,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x779d71
{
Step s(m,0x779d71,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779d73
{
Step s(m,0x779d73,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L779d7f;
}
// guest 0x779d75
{
Step s(m,0x779d75,5);
return s.call(0x779d30,0x6e1210,0x779d7a);
}
L779d7a:
// guest 0x779d7a
{
Step s(m,0x779d7a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x779d7b
{
Step s(m,0x779d7b,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779d7d
{
Step s(m,0x779d7d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x779d7e
{
Step s(m,0x779d7e,1);
return s.ret(0);
}
L779d7f:
// guest 0x779d7f
{
Step s(m,0x779d7f,6);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x779d85
{
Step s(m,0x779d85,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x779d88
{
Step s(m,0x779d88,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x779d8b
{
Step s(m,0x779d8b,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(4,4),4,t0);
s.retire();
}
// guest 0x779d8d
{
Step s(m,0x779d8d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x779d90
{
Step s(m,0x779d90,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=0x3eu;
s.store(t0,4,t1);
s.retire();
}
L779d97:
// guest 0x779d97
{
Step s(m,0x779d97,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x779d9b
{
Step s(m,0x779d9b,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,0x1u,32));
s.set_flag(516,((t0^0x1u^(t0+0x1u))>>4)&1);
s.set_flag(523,scarry(t0,0x1u,32));
[[maybe_unused]] const Word t3=add(t0,0x1u,32);
s.store(s.reg(0,4),4,t3);
[[maybe_unused]] const Word t5=s.load(s.reg(0,4),4);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x779d9e
{
Step s(m,0x779d9e,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,0xffffffffu,32));
s.set_flag(516,((t1^0xffffffffu^(t1+0xffffffffu))>>4)&1);
s.set_flag(523,scarry(t1,0xffffffffu,32));
[[maybe_unused]] const Word t4=add(t1,0xffffffffu,32);
s.store(t0,4,t4);
[[maybe_unused]] const Word t6=s.load(t0,4);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x779da2
{
Step s(m,0x779da2,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x779da5
{
Step s(m,0x779da5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x779da8
{
Step s(m,0x779da8,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,0x1u,32));
s.set_flag(516,((t1^0x1u^(t1+0x1u))>>4)&1);
s.set_flag(523,scarry(t1,0x1u,32));
[[maybe_unused]] const Word t4=add(t1,0x1u,32);
s.store(t0,4,t4);
[[maybe_unused]] const Word t6=s.load(t0,4);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x779dac
{
Step s(m,0x779dac,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(8,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.reg(0,4);
s.store(t2,4,t3);
s.retire();
}
// guest 0x779db0
{
Step s(m,0x779db0,7);
s.set_flag(512,carry(s.load(0xa163b8u,4),0x1u,32));
s.set_flag(516,((s.load(0xa163b8u,4)^0x1u^(s.load(0xa163b8u,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.load(0xa163b8u,4),0x1u,32));
s.store(0xa163b8u,4,add(s.load(0xa163b8u,4),0x1u,32));
s.set_flag(519,sless(s.load(0xa163b8u,4),0x0u,32));
s.set_flag(518,equal(s.load(0xa163b8u,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.load(0xa163b8u,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x779db7
{
Step s(m,0x779db7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x779db8
{
Step s(m,0x779db8,5);
s.put(0,4,0xa163b8u);
s.retire();
}
// guest 0x779dbd
{
Step s(m,0x779dbd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x779dbe
{
Step s(m,0x779dbe,1);
return s.ret(0);
}
}
Transfer fn_779dc0(Machine& m,u32 pc){
switch(pc){
case 0x779dc0:goto L779dc0;
case 0x779ddc:goto L779ddc;
case 0x779e23:goto L779e23;
default: throw Fault{Stop::unknown_pc,pc};
}
L779dc0:
// guest 0x779dc0
{
Step s(m,0x779dc0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779dc1
{
Step s(m,0x779dc1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x779dc5
{
Step s(m,0x779dc5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x779dc8
{
Step s(m,0x779dc8,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(8,4),s.reg(8,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779dca
{
Step s(m,0x779dca,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L779de3;
}
// guest 0x779dcc
{
Step s(m,0x779dcc,5);
s.put(0,4,s.load(0xa17ca4u,4));
s.retire();
}
// guest 0x779dd1
{
Step s(m,0x779dd1,5);
[[maybe_unused]] const Word t0=0x9819b4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779dd6
{
Step s(m,0x779dd6,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779dd7
{
Step s(m,0x779dd7,5);
return s.call(0x779dc0,0x6e0f80,0x779ddc);
}
L779ddc:
// guest 0x779ddc
{
Step s(m,0x779ddc,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x779ddf
{
Step s(m,0x779ddf,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779de1
{
Step s(m,0x779de1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x779de2
{
Step s(m,0x779de2,1);
return s.ret(0);
}
L779de3:
// guest 0x779de3
{
Step s(m,0x779de3,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x779de6
{
Step s(m,0x779de6,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x779de9
{
Step s(m,0x779de9,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779dea
{
Step s(m,0x779dea,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(4,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,4);
s.put(12,4,t3);
s.retire();
}
// guest 0x779dee
{
Step s(m,0x779dee,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,0x1u,32));
s.set_flag(516,((t1^0x1u^(t1+0x1u))>>4)&1);
s.set_flag(523,scarry(t1,0x1u,32));
[[maybe_unused]] const Word t4=add(t1,0x1u,32);
s.store(t0,4,t4);
[[maybe_unused]] const Word t6=s.load(t0,4);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x779df2
{
Step s(m,0x779df2,3);
s.set_flag(512,carry(s.reg(0,4),0xffffffffu,32));
s.set_flag(516,((s.reg(0,4)^0xffffffffu^(s.reg(0,4)+0xffffffffu))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0xffffffffu,32));
s.put(0,4,add(s.reg(0,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x779df5
{
Step s(m,0x779df5,3);
s.set_flag(512,carry(s.reg(8,4),0xffffffffu,32));
s.set_flag(516,((s.reg(8,4)^0xffffffffu^(s.reg(8,4)+0xffffffffu))>>4)&1);
s.set_flag(523,scarry(s.reg(8,4),0xffffffffu,32));
s.put(8,4,add(s.reg(8,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x779df8
{
Step s(m,0x779df8,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(t0,0xffffffffu,32));
s.set_flag(516,((t0^0xffffffffu^(t0-0xffffffffu))>>4)&1);
s.set_flag(523,sborrow(t0,0xffffffffu,32));
[[maybe_unused]] const Word t3=sub(t0,0xffffffffu,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x779dfb
{
Step s(m,0x779dfb,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x779dfe
{
Step s(m,0x779dfe,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x779e01
{
Step s(m,0x779e01,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L779e38;
}
// guest 0x779e03
{
Step s(m,0x779e03,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(8,4),s.reg(8,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779e05
{
Step s(m,0x779e05,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L779e1a;
}
// guest 0x779e07
{
Step s(m,0x779e07,2);
s.put(0,4,s.reg(12,4));
s.retire();
}
// guest 0x779e09
{
Step s(m,0x779e09,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x779e0a
{
Step s(m,0x779e0a,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=0x1fu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x779e11
{
Step s(m,0x779e11,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=0x1eu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x779e18
{
Step s(m,0x779e18,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x779e19
{
Step s(m,0x779e19,1);
return s.ret(0);
}
L779e1a:
// guest 0x779e1a
{
Step s(m,0x779e1a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779e1b
{
Step s(m,0x779e1b,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(28,4,t0);
s.retire();
}
// guest 0x779e1d
{
Step s(m,0x779e1d,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779e1e
{
Step s(m,0x779e1e,5);
return s.call(0x779dc0,0x6ded10,0x779e23);
}
L779e23:
// guest 0x779e23
{
Step s(m,0x779e23,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x779e2a
{
Step s(m,0x779e2a,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x779e2d
{
Step s(m,0x779e2d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x779e30
{
Step s(m,0x779e30,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=0x3du;
s.store(t0,4,t1);
s.retire();
}
// guest 0x779e37
{
Step s(m,0x779e37,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
L779e38:
// guest 0x779e38
{
Step s(m,0x779e38,2);
s.put(0,4,s.reg(12,4));
s.retire();
}
// guest 0x779e3a
{
Step s(m,0x779e3a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x779e3b
{
Step s(m,0x779e3b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x779e3c
{
Step s(m,0x779e3c,1);
return s.ret(0);
}
}
Transfer fn_779e40(Machine& m,u32 pc){
switch(pc){
case 0x779e40:goto L779e40;
case 0x779e5c:goto L779e5c;
case 0x779ea4:goto L779ea4;
default: throw Fault{Stop::unknown_pc,pc};
}
L779e40:
// guest 0x779e40
{
Step s(m,0x779e40,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779e41
{
Step s(m,0x779e41,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x779e45
{
Step s(m,0x779e45,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x779e48
{
Step s(m,0x779e48,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(8,4),s.reg(8,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779e4a
{
Step s(m,0x779e4a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L779e63;
}
// guest 0x779e4c
{
Step s(m,0x779e4c,5);
s.put(0,4,s.load(0xa17ca4u,4));
s.retire();
}
// guest 0x779e51
{
Step s(m,0x779e51,5);
[[maybe_unused]] const Word t0=0x9819b4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779e56
{
Step s(m,0x779e56,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779e57
{
Step s(m,0x779e57,5);
return s.call(0x779e40,0x6e0f80,0x779e5c);
}
L779e5c:
// guest 0x779e5c
{
Step s(m,0x779e5c,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x779e5f
{
Step s(m,0x779e5f,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779e61
{
Step s(m,0x779e61,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x779e62
{
Step s(m,0x779e62,1);
return s.ret(0);
}
L779e63:
// guest 0x779e63
{
Step s(m,0x779e63,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x779e66
{
Step s(m,0x779e66,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x779e69
{
Step s(m,0x779e69,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779e6a
{
Step s(m,0x779e6a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(4,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,4);
s.put(12,4,t3);
s.retire();
}
// guest 0x779e6e
{
Step s(m,0x779e6e,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,0x1u,32));
s.set_flag(516,((t1^0x1u^(t1+0x1u))>>4)&1);
s.set_flag(523,scarry(t1,0x1u,32));
[[maybe_unused]] const Word t4=add(t1,0x1u,32);
s.store(t0,4,t4);
[[maybe_unused]] const Word t6=s.load(t0,4);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x779e72
{
Step s(m,0x779e72,3);
s.set_flag(512,carry(s.reg(0,4),0x1u,32));
s.set_flag(516,((s.reg(0,4)^0x1u^(s.reg(0,4)+0x1u))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0x1u,32));
s.put(0,4,add(s.reg(0,4),0x1u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x779e75
{
Step s(m,0x779e75,3);
s.set_flag(512,carry(s.reg(8,4),0xffffffffu,32));
s.set_flag(516,((s.reg(8,4)^0xffffffffu^(s.reg(8,4)+0xffffffffu))>>4)&1);
s.set_flag(523,scarry(s.reg(8,4),0xffffffffu,32));
s.put(8,4,add(s.reg(8,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x779e78
{
Step s(m,0x779e78,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(t0,0x3eu,32));
s.set_flag(516,((t0^0x3eu^(t0-0x3eu))>>4)&1);
s.set_flag(523,sborrow(t0,0x3eu,32));
[[maybe_unused]] const Word t3=sub(t0,0x3eu,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x779e7b
{
Step s(m,0x779e7b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x779e7e
{
Step s(m,0x779e7e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x779e81
{
Step s(m,0x779e81,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L779eb8;
}
// guest 0x779e83
{
Step s(m,0x779e83,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(8,4),s.reg(8,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x779e85
{
Step s(m,0x779e85,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L779e9a;
}
// guest 0x779e87
{
Step s(m,0x779e87,2);
s.put(0,4,s.reg(12,4));
s.retire();
}
// guest 0x779e89
{
Step s(m,0x779e89,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x779e8a
{
Step s(m,0x779e8a,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=0x1fu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x779e91
{
Step s(m,0x779e91,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=0x1eu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x779e98
{
Step s(m,0x779e98,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x779e99
{
Step s(m,0x779e99,1);
return s.ret(0);
}
L779e9a:
// guest 0x779e9a
{
Step s(m,0x779e9a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779e9b
{
Step s(m,0x779e9b,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x779e9e
{
Step s(m,0x779e9e,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x779e9f
{
Step s(m,0x779e9f,5);
return s.call(0x779e40,0x6ded10,0x779ea4);
}
L779ea4:
// guest 0x779ea4
{
Step s(m,0x779ea4,6);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(28,4),4,t0);
s.retire();
}
// guest 0x779eaa
{
Step s(m,0x779eaa,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x779ead
{
Step s(m,0x779ead,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x779eb0
{
Step s(m,0x779eb0,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x779eb7
{
Step s(m,0x779eb7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
L779eb8:
// guest 0x779eb8
{
Step s(m,0x779eb8,2);
s.put(0,4,s.reg(12,4));
s.retire();
}
// guest 0x779eba
{
Step s(m,0x779eba,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x779ebb
{
Step s(m,0x779ebb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x779ebc
{
Step s(m,0x779ebc,1);
return s.ret(0);
}
}
Transfer fn_77b510(Machine& m,u32 pc){
switch(pc){
case 0x77b510:goto L77b510;
case 0x77b51b:goto L77b51b;
case 0x77b53a:goto L77b53a;
default: throw Fault{Stop::unknown_pc,pc};
}
L77b510:
// guest 0x77b510
{
Step s(m,0x77b510,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77b511
{
Step s(m,0x77b511,5);
[[maybe_unused]] const Word t0=0xa3fd50u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77b516
{
Step s(m,0x77b516,5);
return s.call(0x77b510,0x6fef30,0x77b51b);
}
L77b51b:
// guest 0x77b51b
{
Step s(m,0x77b51b,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x77b51d
{
Step s(m,0x77b51d,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77b51f
{
Step s(m,0x77b51f,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77b522
{
Step s(m,0x77b522,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(s.reg(24,4),t0,32));
s.set_flag(516,((s.reg(24,4)^t0^(s.reg(24,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(24,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x77b524
{
Step s(m,0x77b524,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L77b528;
}
// guest 0x77b526
{
Step s(m,0x77b526,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x77b527
{
Step s(m,0x77b527,1);
return s.ret(0);
}
L77b528:
// guest 0x77b528
{
Step s(m,0x77b528,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x77b52b
{
Step s(m,0x77b52b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x77b52e
{
Step s(m,0x77b52e,3);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.set_flag(512,carry(t0,0x1u,32));
s.set_flag(516,((t0^0x1u^(t0+0x1u))>>4)&1);
s.set_flag(523,scarry(t0,0x1u,32));
[[maybe_unused]] const Word t3=add(t0,0x1u,32);
s.store(s.reg(28,4),4,t3);
[[maybe_unused]] const Word t5=s.load(s.reg(28,4),4);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x77b531
{
Step s(m,0x77b531,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77b532
{
Step s(m,0x77b532,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x77b535
{
Step s(m,0x77b535,5);
return s.call(0x77b510,0x6fee30,0x77b53a);
}
L77b53a:
// guest 0x77b53a
{
Step s(m,0x77b53a,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77b53d
{
Step s(m,0x77b53d,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x77b53f
{
Step s(m,0x77b53f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x77b540
{
Step s(m,0x77b540,1);
return s.ret(0);
}
}
Transfer fn_77b730(Machine& m,u32 pc){
switch(pc){
case 0x77b730:goto L77b730;
case 0x77b73b:goto L77b73b;
case 0x77b769:goto L77b769;
default: throw Fault{Stop::unknown_pc,pc};
}
L77b730:
// guest 0x77b730
{
Step s(m,0x77b730,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77b731
{
Step s(m,0x77b731,5);
[[maybe_unused]] const Word t0=0xa3fe58u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77b736
{
Step s(m,0x77b736,5);
return s.call(0x77b730,0x6fef30,0x77b73b);
}
L77b73b:
// guest 0x77b73b
{
Step s(m,0x77b73b,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x77b73d
{
Step s(m,0x77b73d,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77b740
{
Step s(m,0x77b740,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(24,4),s.reg(24,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77b742
{
Step s(m,0x77b742,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L77b746;
}
// guest 0x77b744
{
Step s(m,0x77b744,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x77b745
{
Step s(m,0x77b745,1);
return s.ret(0);
}
L77b746:
// guest 0x77b746
{
Step s(m,0x77b746,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x77b74a
{
Step s(m,0x77b74a,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x77b74d
{
Step s(m,0x77b74d,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.set_flag(512,carry(t0,0x1u,32));
s.set_flag(516,((t0^0x1u^(t0+0x1u))>>4)&1);
s.set_flag(523,scarry(t0,0x1u,32));
[[maybe_unused]] const Word t3=add(t0,0x1u,32);
s.store(s.reg(4,4),4,t3);
[[maybe_unused]] const Word t5=s.load(s.reg(4,4),4);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x77b750
{
Step s(m,0x77b750,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x77b753
{
Step s(m,0x77b753,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x77b756
{
Step s(m,0x77b756,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x77b759
{
Step s(m,0x77b759,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77b75a
{
Step s(m,0x77b75a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x77b75d
{
Step s(m,0x77b75d,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x77b764
{
Step s(m,0x77b764,5);
return s.call(0x77b730,0x6fee30,0x77b769);
}
L77b769:
// guest 0x77b769
{
Step s(m,0x77b769,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77b76c
{
Step s(m,0x77b76c,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x77b76e
{
Step s(m,0x77b76e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x77b76f
{
Step s(m,0x77b76f,1);
return s.ret(0);
}
}
Transfer fn_77d5b0(Machine& m,u32 pc){
switch(pc){
case 0x77d5b0:goto L77d5b0;
case 0x77d5c2:goto L77d5c2;
case 0x77d5d4:goto L77d5d4;
default: throw Fault{Stop::unknown_pc,pc};
}
L77d5b0:
// guest 0x77d5b0
{
Step s(m,0x77d5b0,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77d5b1
{
Step s(m,0x77d5b1,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x77d5b4
{
Step s(m,0x77d5b4,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(12,4),s.reg(12,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77d5b6
{
Step s(m,0x77d5b6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L77d5f2;
}
// guest 0x77d5b8
{
Step s(m,0x77d5b8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77d5b9
{
Step s(m,0x77d5b9,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x77d5bc
{
Step s(m,0x77d5bc,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77d5bd
{
Step s(m,0x77d5bd,5);
return s.call(0x77d5b0,0x7aece0,0x77d5c2);
}
L77d5c2:
// guest 0x77d5c2
{
Step s(m,0x77d5c2,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77d5c5
{
Step s(m,0x77d5c5,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77d5c7
{
Step s(m,0x77d5c7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L77d5e3;
}
// guest 0x77d5c9
{
Step s(m,0x77d5c9,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77d5ca
{
Step s(m,0x77d5ca,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x77d5cc
{
Step s(m,0x77d5cc,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77d5cd
{
Step s(m,0x77d5cd,2);
s.put(0,4,s.reg(12,4));
s.retire();
}
// guest 0x77d5cf
{
Step s(m,0x77d5cf,5);
return s.call(0x77d5b0,0x77d440,0x77d5d4);
}
L77d5d4:
// guest 0x77d5d4
{
Step s(m,0x77d5d4,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x77d5d7
{
Step s(m,0x77d5d7,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77d5da
{
Step s(m,0x77d5da,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x77d5dd
{
Step s(m,0x77d5dd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x77d5de
{
Step s(m,0x77d5de,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x77d5e1
{
Step s(m,0x77d5e1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x77d5e2
{
Step s(m,0x77d5e2,1);
return s.ret(0);
}
L77d5e3:
// guest 0x77d5e3
{
Step s(m,0x77d5e3,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x77d5e6
{
Step s(m,0x77d5e6,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x77d5e9
{
Step s(m,0x77d5e9,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x77d5ec
{
Step s(m,0x77d5ec,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x77d5ef
{
Step s(m,0x77d5ef,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.store(t0,4,t1);
s.retire();
}
L77d5f2:
// guest 0x77d5f2
{
Step s(m,0x77d5f2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x77d5f3
{
Step s(m,0x77d5f3,1);
return s.ret(0);
}
}
Transfer fn_77d8f0(Machine& m,u32 pc){
switch(pc){
case 0x77d8f0:goto L77d8f0;
case 0x77d920:goto L77d920;
case 0x77d962:goto L77d962;
default: throw Fault{Stop::unknown_pc,pc};
}
L77d8f0:
// guest 0x77d8f0
{
Step s(m,0x77d8f0,3);
s.set_flag(512,less(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)-0x8u))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0x8u,32));
s.put(16,4,sub(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77d8f3
{
Step s(m,0x77d8f3,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x77d8f7
{
Step s(m,0x77d8f7,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_or(s.reg(0,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77d8fa
{
Step s(m,0x77d8fa,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77d8fd
{
Step s(m,0x77d8fd,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x77d901
{
Step s(m,0x77d901,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x77d905
{
Step s(m,0x77d905,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77d906
{
Step s(m,0x77d906,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x77d90a
{
Step s(m,0x77d90a,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x77d90e
{
Step s(m,0x77d90e,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77d90f
{
Step s(m,0x77d90f,5);
[[maybe_unused]] const Word t0=0xa41bd8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77d914
{
Step s(m,0x77d914,5);
[[maybe_unused]] const Word t0=0x982180u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77d919
{
Step s(m,0x77d919,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77d91a
{
Step s(m,0x77d91a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77d91b
{
Step s(m,0x77d91b,5);
return s.call(0x77d8f0,0x6e7b00,0x77d920);
}
L77d920:
// guest 0x77d920
{
Step s(m,0x77d920,3);
s.set_flag(512,carry(s.reg(16,4),0x18u,32));
s.set_flag(516,((s.reg(16,4)^0x18u^(s.reg(16,4)+0x18u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x18u,32));
s.put(16,4,add(s.reg(16,4),0x18u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77d923
{
Step s(m,0x77d923,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77d925
{
Step s(m,0x77d925,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L77d92b;
}
// guest 0x77d927
{
Step s(m,0x77d927,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77d92a
{
Step s(m,0x77d92a,1);
return s.ret(0);
}
L77d92b:
// guest 0x77d92b
{
Step s(m,0x77d92b,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x77d92e
{
Step s(m,0x77d92e,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77d930
{
Step s(m,0x77d930,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77d931
{
Step s(m,0x77d931,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x77d935
{
Step s(m,0x77d935,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L77d93d;
}
// guest 0x77d937
{
Step s(m,0x77d937,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
[[maybe_unused]] const Word t4=bit_and(t3,0xfffffffdu,32);
s.store(t0,4,t4);
[[maybe_unused]] const Word t6=s.load(t0,4);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77d93b
{
Step s(m,0x77d93b,2);
s.retire();
goto L77d943;
}
L77d93d:
// guest 0x77d93d
{
Step s(m,0x77d93d,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L77d943;
}
// guest 0x77d93f
{
Step s(m,0x77d93f,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
[[maybe_unused]] const Word t4=bit_or(t3,0x2u,32);
s.store(t0,4,t4);
[[maybe_unused]] const Word t6=s.load(t0,4);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.invalidate(516);
s.retire();
}
L77d943:
// guest 0x77d943
{
Step s(m,0x77d943,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x77d947
{
Step s(m,0x77d947,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77d949
{
Step s(m,0x77d949,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L77d951;
}
// guest 0x77d94b
{
Step s(m,0x77d94b,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
[[maybe_unused]] const Word t4=bit_and(t3,0xfffffffbu,32);
s.store(t0,4,t4);
[[maybe_unused]] const Word t6=s.load(t0,4);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77d94f
{
Step s(m,0x77d94f,2);
s.retire();
goto L77d957;
}
L77d951:
// guest 0x77d951
{
Step s(m,0x77d951,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L77d957;
}
// guest 0x77d953
{
Step s(m,0x77d953,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
[[maybe_unused]] const Word t4=bit_or(t3,0x4u,32);
s.store(t0,4,t4);
[[maybe_unused]] const Word t6=s.load(t0,4);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.invalidate(516);
s.retire();
}
L77d957:
// guest 0x77d957
{
Step s(m,0x77d957,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77d958
{
Step s(m,0x77d958,5);
[[maybe_unused]] const Word t0=0x77d600u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77d95d
{
Step s(m,0x77d95d,5);
return s.call(0x77d8f0,0x7074e0,0x77d962);
}
L77d962:
// guest 0x77d962
{
Step s(m,0x77d962,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x77d967
{
Step s(m,0x77d967,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
[[maybe_unused]] const Word t4=bit_or(t3,s.reg(0,4),32);
s.store(t0,4,t4);
[[maybe_unused]] const Word t6=s.load(t0,4);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77d96a
{
Step s(m,0x77d96a,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77d96d
{
Step s(m,0x77d96d,6);
s.set_flag(512,carry(s.load(0xa163b8u,4),s.reg(0,4),32));
s.set_flag(516,((s.load(0xa163b8u,4)^s.reg(0,4)^(s.load(0xa163b8u,4)+s.reg(0,4)))>>4)&1);
s.set_flag(523,scarry(s.load(0xa163b8u,4),s.reg(0,4),32));
s.store(0xa163b8u,4,add(s.load(0xa163b8u,4),s.reg(0,4),32));
s.set_flag(519,sless(s.load(0xa163b8u,4),0x0u,32));
s.set_flag(518,equal(s.load(0xa163b8u,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.load(0xa163b8u,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77d973
{
Step s(m,0x77d973,5);
s.put(0,4,0xa163b8u);
s.retire();
}
// guest 0x77d978
{
Step s(m,0x77d978,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x77d979
{
Step s(m,0x77d979,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77d97c
{
Step s(m,0x77d97c,1);
return s.ret(0);
}
}
Transfer fn_77e7b0(Machine& m,u32 pc){
switch(pc){
case 0x77e7b0:goto L77e7b0;
case 0x77e7f0:goto L77e7f0;
case 0x77e814:goto L77e814;
case 0x77e821:goto L77e821;
default: throw Fault{Stop::unknown_pc,pc};
}
L77e7b0:
// guest 0x77e7b0
{
Step s(m,0x77e7b0,3);
s.set_flag(512,less(s.reg(16,4),0x10u,32));
s.set_flag(516,((s.reg(16,4)^0x10u^(s.reg(16,4)-0x10u))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0x10u,32));
s.put(16,4,sub(s.reg(16,4),0x10u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77e7b3
{
Step s(m,0x77e7b3,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x77e7b7
{
Step s(m,0x77e7b7,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77e7b8
{
Step s(m,0x77e7b8,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x77e7bc
{
Step s(m,0x77e7bc,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77e7bd
{
Step s(m,0x77e7bd,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x77e7c1
{
Step s(m,0x77e7c1,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x77e7c5
{
Step s(m,0x77e7c5,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77e7c6
{
Step s(m,0x77e7c6,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x77e7ca
{
Step s(m,0x77e7ca,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x77e7ce
{
Step s(m,0x77e7ce,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77e7cf
{
Step s(m,0x77e7cf,5);
[[maybe_unused]] const Word t0=0xa439c8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77e7d4
{
Step s(m,0x77e7d4,5);
[[maybe_unused]] const Word t0=0x9822c8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77e7d9
{
Step s(m,0x77e7d9,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77e7da
{
Step s(m,0x77e7da,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77e7db
{
Step s(m,0x77e7db,8);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x77e7e3
{
Step s(m,0x77e7e3,8);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0xffffffffu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x77e7eb
{
Step s(m,0x77e7eb,5);
return s.call(0x77e7b0,0x6e7b00,0x77e7f0);
}
L77e7f0:
// guest 0x77e7f0
{
Step s(m,0x77e7f0,3);
s.set_flag(512,carry(s.reg(16,4),0x20u,32));
s.set_flag(516,((s.reg(16,4)^0x20u^(s.reg(16,4)+0x20u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x20u,32));
s.put(16,4,add(s.reg(16,4),0x20u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77e7f3
{
Step s(m,0x77e7f3,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77e7f5
{
Step s(m,0x77e7f5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L77e7fd;
}
L77e7f7:
// guest 0x77e7f7
{
Step s(m,0x77e7f7,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77e7f9
{
Step s(m,0x77e7f9,3);
s.set_flag(512,carry(s.reg(16,4),0x10u,32));
s.set_flag(516,((s.reg(16,4)^0x10u^(s.reg(16,4)+0x10u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x10u,32));
s.put(16,4,add(s.reg(16,4),0x10u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77e7fc
{
Step s(m,0x77e7fc,1);
return s.ret(0);
}
L77e7fd:
// guest 0x77e7fd
{
Step s(m,0x77e7fd,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x77e800
{
Step s(m,0x77e800,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x77e804
{
Step s(m,0x77e804,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x77e808
{
Step s(m,0x77e808,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77e809
{
Step s(m,0x77e809,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x77e80d
{
Step s(m,0x77e80d,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77e80e
{
Step s(m,0x77e80e,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77e80f
{
Step s(m,0x77e80f,5);
return s.call(0x77e7b0,0x77e710,0x77e814);
}
L77e814:
// guest 0x77e814
{
Step s(m,0x77e814,3);
s.set_flag(512,carry(s.reg(16,4),0xcu,32));
s.set_flag(516,((s.reg(16,4)^0xcu^(s.reg(16,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0xcu,32));
s.put(16,4,add(s.reg(16,4),0xcu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77e817
{
Step s(m,0x77e817,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77e819
{
Step s(m,0x77e819,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L77e7f7;
}
// guest 0x77e81b
{
Step s(m,0x77e81b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77e81c
{
Step s(m,0x77e81c,5);
return s.call(0x77e7b0,0x7050a0,0x77e821);
}
L77e821:
// guest 0x77e821
{
Step s(m,0x77e821,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77e824
{
Step s(m,0x77e824,3);
s.set_flag(512,carry(s.reg(16,4),0x10u,32));
s.set_flag(516,((s.reg(16,4)^0x10u^(s.reg(16,4)+0x10u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x10u,32));
s.put(16,4,add(s.reg(16,4),0x10u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77e827
{
Step s(m,0x77e827,1);
return s.ret(0);
}
}
Transfer fn_77e9c0(Machine& m,u32 pc){
switch(pc){
case 0x77e9c0:goto L77e9c0;
case 0x77ea00:goto L77ea00;
case 0x77ea24:goto L77ea24;
case 0x77ea31:goto L77ea31;
default: throw Fault{Stop::unknown_pc,pc};
}
L77e9c0:
// guest 0x77e9c0
{
Step s(m,0x77e9c0,3);
s.set_flag(512,less(s.reg(16,4),0x10u,32));
s.set_flag(516,((s.reg(16,4)^0x10u^(s.reg(16,4)-0x10u))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0x10u,32));
s.put(16,4,sub(s.reg(16,4),0x10u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77e9c3
{
Step s(m,0x77e9c3,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x77e9c7
{
Step s(m,0x77e9c7,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77e9c8
{
Step s(m,0x77e9c8,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x77e9cc
{
Step s(m,0x77e9cc,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77e9cd
{
Step s(m,0x77e9cd,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x77e9d1
{
Step s(m,0x77e9d1,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x77e9d5
{
Step s(m,0x77e9d5,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77e9d6
{
Step s(m,0x77e9d6,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x77e9da
{
Step s(m,0x77e9da,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x77e9de
{
Step s(m,0x77e9de,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77e9df
{
Step s(m,0x77e9df,5);
[[maybe_unused]] const Word t0=0xa43c78u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77e9e4
{
Step s(m,0x77e9e4,5);
[[maybe_unused]] const Word t0=0x9822f4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77e9e9
{
Step s(m,0x77e9e9,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77e9ea
{
Step s(m,0x77e9ea,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77e9eb
{
Step s(m,0x77e9eb,8);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x77e9f3
{
Step s(m,0x77e9f3,8);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0xffffffffu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x77e9fb
{
Step s(m,0x77e9fb,5);
return s.call(0x77e9c0,0x6e7b00,0x77ea00);
}
L77ea00:
// guest 0x77ea00
{
Step s(m,0x77ea00,3);
s.set_flag(512,carry(s.reg(16,4),0x20u,32));
s.set_flag(516,((s.reg(16,4)^0x20u^(s.reg(16,4)+0x20u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x20u,32));
s.put(16,4,add(s.reg(16,4),0x20u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77ea03
{
Step s(m,0x77ea03,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77ea05
{
Step s(m,0x77ea05,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L77ea0d;
}
L77ea07:
// guest 0x77ea07
{
Step s(m,0x77ea07,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77ea09
{
Step s(m,0x77ea09,3);
s.set_flag(512,carry(s.reg(16,4),0x10u,32));
s.set_flag(516,((s.reg(16,4)^0x10u^(s.reg(16,4)+0x10u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x10u,32));
s.put(16,4,add(s.reg(16,4),0x10u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77ea0c
{
Step s(m,0x77ea0c,1);
return s.ret(0);
}
L77ea0d:
// guest 0x77ea0d
{
Step s(m,0x77ea0d,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x77ea10
{
Step s(m,0x77ea10,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x77ea14
{
Step s(m,0x77ea14,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x77ea18
{
Step s(m,0x77ea18,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77ea19
{
Step s(m,0x77ea19,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x77ea1d
{
Step s(m,0x77ea1d,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77ea1e
{
Step s(m,0x77ea1e,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77ea1f
{
Step s(m,0x77ea1f,5);
return s.call(0x77e9c0,0x77e920,0x77ea24);
}
L77ea24:
// guest 0x77ea24
{
Step s(m,0x77ea24,3);
s.set_flag(512,carry(s.reg(16,4),0xcu,32));
s.set_flag(516,((s.reg(16,4)^0xcu^(s.reg(16,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0xcu,32));
s.put(16,4,add(s.reg(16,4),0xcu,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77ea27
{
Step s(m,0x77ea27,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,4),s.reg(0,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77ea29
{
Step s(m,0x77ea29,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L77ea07;
}
// guest 0x77ea2b
{
Step s(m,0x77ea2b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77ea2c
{
Step s(m,0x77ea2c,5);
return s.call(0x77e9c0,0x7050a0,0x77ea31);
}
L77ea31:
// guest 0x77ea31
{
Step s(m,0x77ea31,3);
s.set_flag(512,carry(s.reg(16,4),0x4u,32));
s.set_flag(516,((s.reg(16,4)^0x4u^(s.reg(16,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x4u,32));
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77ea34
{
Step s(m,0x77ea34,3);
s.set_flag(512,carry(s.reg(16,4),0x10u,32));
s.set_flag(516,((s.reg(16,4)^0x10u^(s.reg(16,4)+0x10u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x10u,32));
s.put(16,4,add(s.reg(16,4),0x10u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77ea37
{
Step s(m,0x77ea37,1);
return s.ret(0);
}
}
Transfer fn_77fb50(Machine& m,u32 pc){
switch(pc){
case 0x77fb50:goto L77fb50;
default: throw Fault{Stop::unknown_pc,pc};
}
L77fb50:
// guest 0x77fb50
{
Step s(m,0x77fb50,3);
s.set_flag(512,less(s.reg(16,4),0x20u,32));
s.set_flag(516,((s.reg(16,4)^0x20u^(s.reg(16,4)-0x20u))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0x20u,32));
s.put(16,4,sub(s.reg(16,4),0x20u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77fb53
{
Step s(m,0x77fb53,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77fb54
{
Step s(m,0x77fb54,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77fb55
{
Step s(m,0x77fb55,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77fb56
{
Step s(m,0x77fb56,5);
s.put(24,4,0x7u);
s.retire();
}
// guest 0x77fb5b
{
Step s(m,0x77fb5b,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x77fb5f
{
Step s(m,0x77fb5f,2);
s.set_flag(512,less(s.reg(24,4),s.reg(4,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(4,4)^(s.reg(24,4)-s.reg(4,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),s.reg(4,4),32));
s.put(24,4,sub(s.reg(24,4),s.reg(4,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77fb61
{
Step s(m,0x77fb61,5);
s.put(20,4,0x1u);
s.retire();
}
// guest 0x77fb66
{
Step s(m,0x77fb66,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77fb67
{
Step s(m,0x77fb67,2);
s.put(28,4,s.reg(8,4));
s.retire();
}
// guest 0x77fb69
{
Step s(m,0x77fb69,8);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0xffffffffu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x77fb71
{
Step s(m,0x77fb71,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x77fb75
{
Step s(m,0x77fb75,8);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x3u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x77fb7d
{
Step s(m,0x77fb7d,8);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0xfu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x77fb85
{
Step s(m,0x77fb85,8);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x1fu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x77fb8d
{
Step s(m,0x77fb8d,8);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x3fu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x77fb95
{
Step s(m,0x77fb95,8);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x7fu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x77fb9d
{
Step s(m,0x77fb9d,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,4);
s.put(12,4,t3);
s.retire();
}
// guest 0x77fba1
{
Step s(m,0x77fba1,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(12,4,bit_and(s.reg(12,4),s.reg(28,4),32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77fba3
{
Step s(m,0x77fba3,2);
s.put(8,1,s.reg(12,1));
s.retire();
}
// guest 0x77fba5
{
Step s(m,0x77fba5,2);
[[maybe_unused]] const Word t0=bit_and(s.reg(4,1),0x1fu,8);
[[maybe_unused]] const Word t1=s.reg(8,1);
s.put(8,1,shl(s.reg(8,1),t0,8));
[[maybe_unused]] const Word t3=equal(t0,0x0u,8);
[[maybe_unused]] const Word t4=sub(t0,0x1u,8);
[[maybe_unused]] const Word t5=shl(t1,t4,8);
[[maybe_unused]] const Word t6=sless(t5,0x0u,8);
[[maybe_unused]] const Word t7=t3;
[[maybe_unused]] const Word t8=mul(t7,s.flag(512),8);
[[maybe_unused]] const Word t9=bool_negate(t3);
[[maybe_unused]] const Word t10=t9;
[[maybe_unused]] const Word t11=mul(t10,t6,8);
s.set_flag(512,bit_or(t8,t11,8));
[[maybe_unused]] const Word t13=equal(t0,0x1u,8);
[[maybe_unused]] const Word t14=sless(s.reg(8,1),0x0u,8);
[[maybe_unused]] const Word t15=bit_xor(s.flag(512),t14,8);
[[maybe_unused]] const Word t16=t13;
[[maybe_unused]] const Word t17=mul(t16,t15,8);
[[maybe_unused]] const Word t18=bool_negate(t13);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,s.flag(523),8);
s.set_flag(523,bit_or(t17,t20,8));
[[maybe_unused]] const Word t22=not_equal(t0,0x0u,8);
[[maybe_unused]] const Word t23=sless(s.reg(8,1),0x0u,8);
[[maybe_unused]] const Word t24=bool_negate(t22);
[[maybe_unused]] const Word t25=bit_and(t24,s.flag(519),8);
[[maybe_unused]] const Word t26=bit_and(t22,t23,8);
s.set_flag(519,bit_or(t25,t26,8));
[[maybe_unused]] const Word t28=equal(s.reg(8,1),0x0u,8);
[[maybe_unused]] const Word t29=bool_negate(t22);
[[maybe_unused]] const Word t30=bit_and(t29,s.flag(518),8);
[[maybe_unused]] const Word t31=bit_and(t22,t28,8);
s.set_flag(518,bit_or(t30,t31,8));
[[maybe_unused]] const Word t33=bit_and(s.reg(8,1),0xffu,8);
[[maybe_unused]] const Word t34=popcount(t33,8);
[[maybe_unused]] const Word t35=bit_and(t34,0x1u,8);
[[maybe_unused]] const Word t36=equal(t35,0x0u,8);
[[maybe_unused]] const Word t37=bool_negate(t22);
[[maybe_unused]] const Word t38=bit_and(t37,s.flag(514),8);
[[maybe_unused]] const Word t39=bit_and(t22,t36,8);
s.set_flag(514,bit_or(t38,t39,8));
s.invalidate(512);
s.invalidate(516);
s.invalidate(523);
s.retire();
}
// guest 0x77fba7
{
Step s(m,0x77fba7,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x77fbaa
{
Step s(m,0x77fbaa,4);
[[maybe_unused]] const Word t0=add(0x34u,s.reg(16,4),32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,1);
s.put(8,1,bit_or(s.reg(8,1),t3,8));
s.set_flag(519,sless(s.reg(8,1),0x0u,8));
s.set_flag(518,equal(s.reg(8,1),0x0u,8));
[[maybe_unused]] const Word t7=bit_and(s.reg(8,1),0xffu,8);
[[maybe_unused]] const Word t8=popcount(t7,8);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77fbae
{
Step s(m,0x77fbae,2);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.set_flag(512,less(s.reg(12,4),t0,32));
s.set_flag(516,((s.reg(12,4)^t0^(s.reg(12,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(12,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(12,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x77fbb0
{
Step s(m,0x77fbb0,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L77fbea;
}
// guest 0x77fbb2
{
Step s(m,0x77fbb2,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(8,1,bit_or(s.reg(8,1),0x80u,8));
s.set_flag(519,sless(s.reg(8,1),0x0u,8));
s.set_flag(518,equal(s.reg(8,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77fbb5
{
Step s(m,0x77fbb5,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(4,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.reg(8,1);
s.store(t2,1,t3);
s.retire();
}
// guest 0x77fbb9
{
Step s(m,0x77fbb9,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,s.reg(20,4),32));
s.set_flag(516,((t1^s.reg(20,4)^(t1+s.reg(20,4)))>>4)&1);
s.set_flag(523,scarry(t1,s.reg(20,4),32));
[[maybe_unused]] const Word t4=add(t1,s.reg(20,4),32);
s.store(t0,4,t4);
[[maybe_unused]] const Word t6=s.load(t0,4);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x77fbbc
{
Step s(m,0x77fbbc,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x77fbbf
{
Step s(m,0x77fbbf,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x77fbc1
{
Step s(m,0x77fbc1,2);
[[maybe_unused]] const Word t0=bit_and(s.reg(4,1),0x1fu,8);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.put(28,4,sar(s.reg(28,4),t0,32));
[[maybe_unused]] const Word t3=equal(t0,0x0u,8);
[[maybe_unused]] const Word t4=sub(t0,0x1u,8);
[[maybe_unused]] const Word t5=sar(t1,t4,32);
[[maybe_unused]] const Word t6=bit_and(t5,0x1u,32);
[[maybe_unused]] const Word t7=not_equal(t6,0x0u,32);
[[maybe_unused]] const Word t8=t3;
[[maybe_unused]] const Word t9=mul(t8,s.flag(512),8);
[[maybe_unused]] const Word t10=bool_negate(t3);
[[maybe_unused]] const Word t11=t10;
[[maybe_unused]] const Word t12=mul(t11,t7,8);
s.set_flag(512,bit_or(t9,t12,8));
[[maybe_unused]] const Word t14=equal(t0,0x1u,8);
[[maybe_unused]] const Word t15=t14;
[[maybe_unused]] const Word t16=mul(t15,0x0u,8);
[[maybe_unused]] const Word t17=bool_negate(t14);
[[maybe_unused]] const Word t18=t17;
[[maybe_unused]] const Word t19=mul(t18,s.flag(523),8);
s.set_flag(523,bit_or(t16,t19,8));
[[maybe_unused]] const Word t21=not_equal(t0,0x0u,8);
[[maybe_unused]] const Word t22=sless(s.reg(28,4),0x0u,32);
[[maybe_unused]] const Word t23=bool_negate(t21);
[[maybe_unused]] const Word t24=bit_and(t23,s.flag(519),8);
[[maybe_unused]] const Word t25=bit_and(t21,t22,8);
s.set_flag(519,bit_or(t24,t25,8));
[[maybe_unused]] const Word t27=equal(s.reg(28,4),0x0u,32);
[[maybe_unused]] const Word t28=bool_negate(t21);
[[maybe_unused]] const Word t29=bit_and(t28,s.flag(518),8);
[[maybe_unused]] const Word t30=bit_and(t21,t27,8);
s.set_flag(518,bit_or(t29,t30,8));
[[maybe_unused]] const Word t32=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t33=popcount(t32,32);
[[maybe_unused]] const Word t34=bit_and(t33,0x1u,8);
[[maybe_unused]] const Word t35=equal(t34,0x0u,8);
[[maybe_unused]] const Word t36=bool_negate(t21);
[[maybe_unused]] const Word t37=bit_and(t36,s.flag(514),8);
[[maybe_unused]] const Word t38=bit_and(t21,t35,8);
s.set_flag(514,bit_or(t37,t38,8));
s.invalidate(512);
s.invalidate(516);
s.invalidate(523);
s.retire();
}
// guest 0x77fbc3
{
Step s(m,0x77fbc3,2);
s.put(8,4,s.reg(28,4));
s.retire();
}
L77fbc5:
// guest 0x77fbc5
{
Step s(m,0x77fbc5,2);
s.put(4,1,s.reg(8,1));
s.retire();
}
// guest 0x77fbc7
{
Step s(m,0x77fbc7,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,1,bit_and(s.reg(4,1),0x7fu,8));
s.set_flag(519,sless(s.reg(4,1),0x0u,8));
s.set_flag(518,equal(s.reg(4,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77fbca
{
Step s(m,0x77fbca,3);
[[maybe_unused]] const Word t0=bit_and(0x7u,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.put(8,4,sar(s.reg(8,4),t0,32));
[[maybe_unused]] const Word t3=equal(t0,0x0u,32);
[[maybe_unused]] const Word t4=sub(t0,0x1u,32);
[[maybe_unused]] const Word t5=sar(t1,t4,32);
[[maybe_unused]] const Word t6=bit_and(t5,0x1u,32);
[[maybe_unused]] const Word t7=not_equal(t6,0x0u,32);
[[maybe_unused]] const Word t8=t3;
[[maybe_unused]] const Word t9=mul(t8,s.flag(512),8);
[[maybe_unused]] const Word t10=bool_negate(t3);
[[maybe_unused]] const Word t11=t10;
[[maybe_unused]] const Word t12=mul(t11,t7,8);
s.set_flag(512,bit_or(t9,t12,8));
[[maybe_unused]] const Word t14=equal(t0,0x1u,32);
[[maybe_unused]] const Word t15=t14;
[[maybe_unused]] const Word t16=mul(t15,0x0u,8);
[[maybe_unused]] const Word t17=bool_negate(t14);
[[maybe_unused]] const Word t18=t17;
[[maybe_unused]] const Word t19=mul(t18,s.flag(523),8);
s.set_flag(523,bit_or(t16,t19,8));
[[maybe_unused]] const Word t21=not_equal(t0,0x0u,32);
[[maybe_unused]] const Word t22=sless(s.reg(8,4),0x0u,32);
[[maybe_unused]] const Word t23=bool_negate(t21);
[[maybe_unused]] const Word t24=bit_and(t23,s.flag(519),8);
[[maybe_unused]] const Word t25=bit_and(t21,t22,8);
s.set_flag(519,bit_or(t24,t25,8));
[[maybe_unused]] const Word t27=equal(s.reg(8,4),0x0u,32);
[[maybe_unused]] const Word t28=bool_negate(t21);
[[maybe_unused]] const Word t29=bit_and(t28,s.flag(518),8);
[[maybe_unused]] const Word t30=bit_and(t21,t27,8);
s.set_flag(518,bit_or(t29,t30,8));
[[maybe_unused]] const Word t32=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t33=popcount(t32,32);
[[maybe_unused]] const Word t34=bit_and(t33,0x1u,8);
[[maybe_unused]] const Word t35=equal(t34,0x0u,8);
[[maybe_unused]] const Word t36=bool_negate(t21);
[[maybe_unused]] const Word t37=bit_and(t36,s.flag(514),8);
[[maybe_unused]] const Word t38=bit_and(t21,t35,8);
s.set_flag(514,bit_or(t37,t38,8));
s.invalidate(512);
s.invalidate(516);
s.invalidate(523);
s.retire();
}
// guest 0x77fbcd
{
Step s(m,0x77fbcd,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L77fbd2;
}
// guest 0x77fbcf
{
Step s(m,0x77fbcf,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,1,bit_or(s.reg(4,1),0x80u,8));
s.set_flag(519,sless(s.reg(4,1),0x0u,8));
s.set_flag(518,equal(s.reg(4,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
L77fbd2:
// guest 0x77fbd2
{
Step s(m,0x77fbd2,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(12,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.reg(4,1);
s.store(t2,1,t3);
s.retire();
}
// guest 0x77fbd6
{
Step s(m,0x77fbd6,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,s.reg(20,4),32));
s.set_flag(516,((t1^s.reg(20,4)^(t1+s.reg(20,4)))>>4)&1);
s.set_flag(523,scarry(t1,s.reg(20,4),32));
[[maybe_unused]] const Word t4=add(t1,s.reg(20,4),32);
s.store(t0,4,t4);
[[maybe_unused]] const Word t6=s.load(t0,4);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x77fbd9
{
Step s(m,0x77fbd9,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(8,4),s.reg(8,4),32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77fbdb
{
Step s(m,0x77fbdb,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x77fbde
{
Step s(m,0x77fbde,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L77fbc5;
}
// guest 0x77fbe0
{
Step s(m,0x77fbe0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x77fbe1
{
Step s(m,0x77fbe1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x77fbe2
{
Step s(m,0x77fbe2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x77fbe3
{
Step s(m,0x77fbe3,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77fbe5
{
Step s(m,0x77fbe5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x77fbe6
{
Step s(m,0x77fbe6,3);
s.set_flag(512,carry(s.reg(16,4),0x20u,32));
s.set_flag(516,((s.reg(16,4)^0x20u^(s.reg(16,4)+0x20u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x20u,32));
s.put(16,4,add(s.reg(16,4),0x20u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77fbe9
{
Step s(m,0x77fbe9,1);
return s.ret(0);
}
L77fbea:
// guest 0x77fbea
{
Step s(m,0x77fbea,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x77fbeb
{
Step s(m,0x77fbeb,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(4,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.reg(8,1);
s.store(t2,1,t3);
s.retire();
}
// guest 0x77fbef
{
Step s(m,0x77fbef,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,s.reg(20,4),32));
s.set_flag(516,((t1^s.reg(20,4)^(t1+s.reg(20,4)))>>4)&1);
s.set_flag(523,scarry(t1,s.reg(20,4),32));
[[maybe_unused]] const Word t4=add(t1,s.reg(20,4),32);
s.store(t0,4,t4);
[[maybe_unused]] const Word t6=s.load(t0,4);
s.set_flag(519,sless(t6,0x0u,32));
s.set_flag(518,equal(t6,0x0u,32));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,32);
[[maybe_unused]] const Word t10=popcount(t9,32);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x77fbf2
{
Step s(m,0x77fbf2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x77fbf3
{
Step s(m,0x77fbf3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x77fbf4
{
Step s(m,0x77fbf4,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77fbf6
{
Step s(m,0x77fbf6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x77fbf7
{
Step s(m,0x77fbf7,3);
s.set_flag(512,carry(s.reg(16,4),0x20u,32));
s.set_flag(516,((s.reg(16,4)^0x20u^(s.reg(16,4)+0x20u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x20u,32));
s.put(16,4,add(s.reg(16,4),0x20u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77fbfa
{
Step s(m,0x77fbfa,1);
return s.ret(0);
}
}
Transfer fn_77fca0(Machine& m,u32 pc){
switch(pc){
case 0x77fca0:goto L77fca0;
case 0x77fcc5:goto L77fcc5;
case 0x77fccc:goto L77fccc;
case 0x77fcdb:goto L77fcdb;
default: throw Fault{Stop::unknown_pc,pc};
}
L77fca0:
// guest 0x77fca0
{
Step s(m,0x77fca0,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x2824u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,32));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,32));
[[maybe_unused]] const Word t5=sub(t2,0x0u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x77fca7
{
Step s(m,0x77fca7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L77fccf;
}
// guest 0x77fca9
{
Step s(m,0x77fca9,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x2818u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,32));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,32));
[[maybe_unused]] const Word t5=sub(t2,0x0u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x77fcb0
{
Step s(m,0x77fcb0,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77fcb2
{
Step s(m,0x77fcb2,10);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x2824u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x77fcbc
{
Step s(m,0x77fcbc,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77fcbe
{
Step s(m,0x77fcbe,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L77fcc7;
}
// guest 0x77fcc0
{
Step s(m,0x77fcc0,5);
return s.call(0x77fca0,0x707550,0x77fcc5);
}
L77fcc5:
// guest 0x77fcc5
{
Step s(m,0x77fcc5,2);
s.retire();
goto L77fccc;
}
L77fcc7:
// guest 0x77fcc7
{
Step s(m,0x77fcc7,5);
return s.call(0x77fca0,0x7074e0,0x77fccc);
}
L77fccc:
// guest 0x77fccc
{
Step s(m,0x77fccc,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L77fccf:
// guest 0x77fccf
{
Step s(m,0x77fccf,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,32));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,32));
[[maybe_unused]] const Word t5=sub(t2,0x0u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x77fcd3
{
Step s(m,0x77fcd3,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L77fcdc;
}
// guest 0x77fcd5
{
Step s(m,0x77fcd5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77fcd6
{
Step s(m,0x77fcd6,5);
return s.call(0x77fca0,0x780240,0x77fcdb);
}
L77fcdb:
// guest 0x77fcdb
{
Step s(m,0x77fcdb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
L77fcdc:
// guest 0x77fcdc
{
Step s(m,0x77fcdc,1);
return s.ret(0);
}
}
Transfer fn_77fce0(Machine& m,u32 pc){
switch(pc){
case 0x77fce0:goto L77fce0;
case 0x77fcf9:goto L77fcf9;
case 0x77fd19:goto L77fd19;
default: throw Fault{Stop::unknown_pc,pc};
}
L77fce0:
// guest 0x77fce0
{
Step s(m,0x77fce0,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2824u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,32));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,32));
[[maybe_unused]] const Word t5=sub(t2,0x0u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x77fce7
{
Step s(m,0x77fce7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L77fcff;
}
// guest 0x77fce9
{
Step s(m,0x77fce9,5);
s.put(0,4,s.load(0xa6e7e8u,4));
s.retire();
}
// guest 0x77fcee
{
Step s(m,0x77fcee,5);
[[maybe_unused]] const Word t0=0x982780u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77fcf3
{
Step s(m,0x77fcf3,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77fcf4
{
Step s(m,0x77fcf4,5);
return s.call(0x77fce0,0x6e0f80,0x77fcf9);
}
L77fcf9:
// guest 0x77fcf9
{
Step s(m,0x77fcf9,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77fcfc
{
Step s(m,0x77fcfc,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77fcfe
{
Step s(m,0x77fcfe,1);
return s.ret(0);
}
L77fcff:
// guest 0x77fcff
{
Step s(m,0x77fcff,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2814u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,32));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,32));
[[maybe_unused]] const Word t5=sub(t2,0x0u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x77fd06
{
Step s(m,0x77fd06,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L77fd1f;
}
// guest 0x77fd08
{
Step s(m,0x77fd08,6);
s.put(4,4,s.load(0xa6e7e8u,4));
s.retire();
}
// guest 0x77fd0e
{
Step s(m,0x77fd0e,5);
[[maybe_unused]] const Word t0=0x982768u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77fd13
{
Step s(m,0x77fd13,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x77fd14
{
Step s(m,0x77fd14,5);
return s.call(0x77fce0,0x6e0f80,0x77fd19);
}
L77fd19:
// guest 0x77fd19
{
Step s(m,0x77fd19,3);
s.set_flag(512,carry(s.reg(16,4),0x8u,32));
s.set_flag(516,((s.reg(16,4)^0x8u^(s.reg(16,4)+0x8u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x8u,32));
s.put(16,4,add(s.reg(16,4),0x8u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x77fd1c
{
Step s(m,0x77fd1c,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_xor(s.reg(0,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x77fd1e
{
Step s(m,0x77fd1e,1);
return s.ret(0);
}
L77fd1f:
// guest 0x77fd1f
{
Step s(m,0x77fd1f,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x77fd24
{
Step s(m,0x77fd24,1);
return s.ret(0);
}
}
}
