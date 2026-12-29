#include "machine.hpp"
namespace pcode::integer {
Transfer fn_401700(Machine& m,u32 pc){
switch(pc){
case 0x401700:goto L401700;
default: throw Fault{Stop::unknown_pc,pc};
}
L401700:
// guest 0x401700
{
Step s(m,0x401700,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x401702
{
Step s(m,0x401702,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x401705
{
Step s(m,0x401705,1);
return s.ret(0);
}
}
Transfer fn_401ec0(Machine& m,u32 pc){
switch(pc){
case 0x401ec0:goto L401ec0;
case 0x401eeb:goto L401eeb;
case 0x401ef2:goto L401ef2;
default: throw Fault{Stop::unknown_pc,pc};
}
L401ec0:
// guest 0x401ec0
{
Step s(m,0x401ec0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x401ec1
{
Step s(m,0x401ec1,2);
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
// guest 0x401ec3
{
Step s(m,0x401ec3,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x401ec4
{
Step s(m,0x401ec4,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x401ec8
{
Step s(m,0x401ec8,2);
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
// guest 0x401eca
{
Step s(m,0x401eca,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x401ecc
{
Step s(m,0x401ecc,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x401ecf
{
Step s(m,0x401ecf,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x401ed2
{
Step s(m,0x401ed2,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x401ed5
{
Step s(m,0x401ed5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L401ede;
}
// guest 0x401ed7
{
Step s(m,0x401ed7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x401ed8
{
Step s(m,0x401ed8,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,1,bit_xor(s.reg(0,1),s.reg(0,1),8));
s.set_flag(519,sless(s.reg(0,1),0x0u,8));
s.set_flag(518,equal(s.reg(0,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x401eda
{
Step s(m,0x401eda,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x401edb
{
Step s(m,0x401edb,3);
return s.ret(4);
}
L401ede:
// guest 0x401ede
{
Step s(m,0x401ede,6);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.set_flag(512,less(t0,0x9249249u,32));
s.set_flag(516,((t0^0x9249249u^(t0-0x9249249u))>>4)&1);
s.set_flag(523,sborrow(t0,0x9249249u,32));
[[maybe_unused]] const Word t3=sub(t0,0x9249249u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x401ee4
{
Step s(m,0x401ee4,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L401eeb;
}
// guest 0x401ee6
{
Step s(m,0x401ee6,5);
return s.call(0x401ec0,0x401a70,0x401eeb);
}
L401eeb:
// guest 0x401eeb
{
Step s(m,0x401eeb,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x401eec
{
Step s(m,0x401eec,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x401eed
{
Step s(m,0x401eed,5);
return s.call(0x401ec0,0x40dde0,0x401ef2);
}
L401ef2:
// guest 0x401ef2
{
Step s(m,0x401ef2,7);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=add(0x0u,t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x401ef9
{
Step s(m,0x401ef9,2);
s.set_flag(512,less(s.reg(4,4),s.reg(28,4),32));
s.set_flag(516,((s.reg(4,4)^s.reg(28,4)^(s.reg(4,4)-s.reg(28,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),s.reg(28,4),32));
s.put(4,4,sub(s.reg(4,4),s.reg(28,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x401efb
{
Step s(m,0x401efb,3);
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
// guest 0x401efe
{
Step s(m,0x401efe,3);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x401f01
{
Step s(m,0x401f01,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x401f04
{
Step s(m,0x401f04,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x401f07
{
Step s(m,0x401f07,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x401f08
{
Step s(m,0x401f08,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x401f0b
{
Step s(m,0x401f0b,2);
s.put(0,1,0x1u);
s.retire();
}
// guest 0x401f0d
{
Step s(m,0x401f0d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x401f0e
{
Step s(m,0x401f0e,3);
return s.ret(4);
}
}
Transfer fn_402230(Machine& m,u32 pc){
switch(pc){
case 0x402230:goto L402230;
default: throw Fault{Stop::unknown_pc,pc};
}
L402230:
// guest 0x402230
{
Step s(m,0x402230,3);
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
// guest 0x402233
{
Step s(m,0x402233,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x402237
{
Step s(m,0x402237,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x40223b
{
Step s(m,0x40223b,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40223c
{
Step s(m,0x40223c,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x402240
{
Step s(m,0x402240,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x402241
{
Step s(m,0x402241,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x402245
{
Step s(m,0x402245,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x402249
{
Step s(m,0x402249,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40224d
{
Step s(m,0x40224d,3);
s.put(4,4,s.reg(4,4));
s.retire();
}
L402250:
// guest 0x402250
{
Step s(m,0x402250,2);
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
// guest 0x402252
{
Step s(m,0x402252,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L402263;
}
// guest 0x402254
{
Step s(m,0x402254,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(8,1,t0);
s.retire();
}
// guest 0x402256
{
Step s(m,0x402256,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),1);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(s.reg(8,1),t1,8));
s.set_flag(516,((s.reg(8,1)^t1^(s.reg(8,1)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,1),t1,8));
[[maybe_unused]] const Word t4=sub(s.reg(8,1),t1,8);
s.set_flag(519,sless(t4,0x0u,8));
s.set_flag(518,equal(t4,0x0u,8));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,8);
[[maybe_unused]] const Word t8=popcount(t7,8);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x402258
{
Step s(m,0x402258,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40225e;
}
// guest 0x40225a
{
Step s(m,0x40225a,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(8,1,t0);
s.retire();
}
// guest 0x40225c
{
Step s(m,0x40225c,2);
[[maybe_unused]] const Word t0=s.reg(8,1);
s.store(s.reg(0,4),1,t0);
s.retire();
}
L40225e:
// guest 0x40225e
{
Step s(m,0x40225e,3);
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
// guest 0x402261
{
Step s(m,0x402261,2);
s.retire();
goto L402250;
}
L402263:
// guest 0x402263
{
Step s(m,0x402263,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x402264
{
Step s(m,0x402264,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x402265
{
Step s(m,0x402265,3);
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
// guest 0x402268
{
Step s(m,0x402268,1);
return s.ret(0);
}
}
Transfer fn_4028e0(Machine& m,u32 pc){
switch(pc){
case 0x4028e0:goto L4028e0;
case 0x4028fe:goto L4028fe;
default: throw Fault{Stop::unknown_pc,pc};
}
L4028e0:
// guest 0x4028e0
{
Step s(m,0x4028e0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4028e1
{
Step s(m,0x4028e1,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4028e3
{
Step s(m,0x4028e3,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4028e6
{
Step s(m,0x4028e6,2);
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
// guest 0x4028e8
{
Step s(m,0x4028e8,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4028e9
{
Step s(m,0x4028e9,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4028ed
{
Step s(m,0x4028ed,8);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x4028f5
{
Step s(m,0x4028f5,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(24,4),4,t0);
s.retire();
}
// guest 0x4028f7
{
Step s(m,0x4028f7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4028fe;
}
// guest 0x4028f9
{
Step s(m,0x4028f9,5);
return s.call(0x4028e0,0x401ad0,0x4028fe);
}
L4028fe:
// guest 0x4028fe
{
Step s(m,0x4028fe,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x402900
{
Step s(m,0x402900,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x402901
{
Step s(m,0x402901,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x402902
{
Step s(m,0x402902,3);
return s.ret(4);
}
}
Transfer fn_402e80(Machine& m,u32 pc){
switch(pc){
case 0x402e80:goto L402e80;
case 0x402ea3:goto L402ea3;
default: throw Fault{Stop::unknown_pc,pc};
}
L402e80:
// guest 0x402e80
{
Step s(m,0x402e80,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x402e81
{
Step s(m,0x402e81,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x402e85
{
Step s(m,0x402e85,4);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(16,4),1,t0);
s.retire();
}
// guest 0x402e89
{
Step s(m,0x402e89,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x402e8c
{
Step s(m,0x402e8c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x402e8d
{
Step s(m,0x402e8d,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x402e91
{
Step s(m,0x402e91,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x402e92
{
Step s(m,0x402e92,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x402e96
{
Step s(m,0x402e96,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x402e97
{
Step s(m,0x402e97,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x402e9b
{
Step s(m,0x402e9b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x402e9c
{
Step s(m,0x402e9c,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x402e9d
{
Step s(m,0x402e9d,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x402e9e
{
Step s(m,0x402e9e,5);
return s.call(0x402e80,0x402150,0x402ea3);
}
L402ea3:
// guest 0x402ea3
{
Step s(m,0x402ea3,3);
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
// guest 0x402ea6
{
Step s(m,0x402ea6,3);
return s.ret(12);
}
}
Transfer fn_4033b0(Machine& m,u32 pc){
switch(pc){
case 0x4033b0:goto L4033b0;
case 0x4033d7:goto L4033d7;
default: throw Fault{Stop::unknown_pc,pc};
}
L4033b0:
// guest 0x4033b0
{
Step s(m,0x4033b0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4033b1
{
Step s(m,0x4033b1,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4033b5
{
Step s(m,0x4033b5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4033b6
{
Step s(m,0x4033b6,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4033ba
{
Step s(m,0x4033ba,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4033bb
{
Step s(m,0x4033bb,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4033bf
{
Step s(m,0x4033bf,5);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x4033c4
{
Step s(m,0x4033c4,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4033c8
{
Step s(m,0x4033c8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4033c9
{
Step s(m,0x4033c9,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4033cd
{
Step s(m,0x4033cd,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4033ce
{
Step s(m,0x4033ce,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4033cf
{
Step s(m,0x4033cf,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4033d0
{
Step s(m,0x4033d0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4033d1
{
Step s(m,0x4033d1,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4033d2
{
Step s(m,0x4033d2,5);
return s.call(0x4033b0,0x402270,0x4033d7);
}
L4033d7:
// guest 0x4033d7
{
Step s(m,0x4033d7,3);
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
// guest 0x4033da
{
Step s(m,0x4033da,7);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=add(0x0u,t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x4033e1
{
Step s(m,0x4033e1,2);
s.set_flag(512,less(s.reg(4,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(4,4)^s.reg(24,4)^(s.reg(4,4)-s.reg(24,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),s.reg(24,4),32));
s.put(4,4,sub(s.reg(4,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4033e3
{
Step s(m,0x4033e3,3);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x4033e6
{
Step s(m,0x4033e6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4033e7
{
Step s(m,0x4033e7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4033e8
{
Step s(m,0x4033e8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4033e9
{
Step s(m,0x4033e9,3);
return s.ret(12);
}
}
Transfer fn_4038e0(Machine& m,u32 pc){
switch(pc){
case 0x4038e0:goto L4038e0;
case 0x4038f4:goto L4038f4;
default: throw Fault{Stop::unknown_pc,pc};
}
L4038e0:
// guest 0x4038e0
{
Step s(m,0x4038e0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4038e1
{
Step s(m,0x4038e1,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4038e2
{
Step s(m,0x4038e2,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x4038e6
{
Step s(m,0x4038e6,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4038e7
{
Step s(m,0x4038e7,8);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x4038ef
{
Step s(m,0x4038ef,5);
return s.call(0x4038e0,0x403420,0x4038f4);
}
L4038f4:
// guest 0x4038f4
{
Step s(m,0x4038f4,3);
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
// guest 0x4038f7
{
Step s(m,0x4038f7,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x4038f9
{
Step s(m,0x4038f9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4038fa
{
Step s(m,0x4038fa,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4038fb
{
Step s(m,0x4038fb,1);
return s.ret(0);
}
}
Transfer fn_403ca0(Machine& m,u32 pc){
switch(pc){
case 0x403ca0:goto L403ca0;
case 0x403cf4:goto L403cf4;
default: throw Fault{Stop::unknown_pc,pc};
}
L403ca0:
// guest 0x403ca0
{
Step s(m,0x403ca0,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x403ca1
{
Step s(m,0x403ca1,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x403ca5
{
Step s(m,0x403ca5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x403ca6
{
Step s(m,0x403ca6,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x403ca7
{
Step s(m,0x403ca7,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x403ca9
{
Step s(m,0x403ca9,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x403cac
{
Step s(m,0x403cac,2);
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
// guest 0x403cae
{
Step s(m,0x403cae,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L403cca;
}
// guest 0x403cb0
{
Step s(m,0x403cb0,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x403cb3
{
Step s(m,0x403cb3,2);
s.set_flag(512,less(s.reg(4,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(4,4)^s.reg(24,4)^(s.reg(4,4)-s.reg(24,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),s.reg(24,4),32));
s.put(4,4,sub(s.reg(4,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x403cb5
{
Step s(m,0x403cb5,5);
s.put(0,4,0x92492493u);
s.retire();
}
// guest 0x403cba
{
Step s(m,0x403cba,2);
[[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
[[maybe_unused]] const Word t1=sext(s.reg(4,4),32,64);
[[maybe_unused]] const Word t2=mul(t0,t1,64);
s.put(8,4,subpiece(t2,0x4u,32));
s.put(0,4,subpiece(t2,0x0u,32));
[[maybe_unused]] const Word t5=sext(s.reg(0,4),32,64);
s.set_flag(512,not_equal(t5,t2,64));
s.set_flag(523,s.flag(512));
s.invalidate(514);
s.invalidate(516);
s.invalidate(518);
s.invalidate(519);
s.retire();
}
// guest 0x403cbc
{
Step s(m,0x403cbc,2);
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
// guest 0x403cbe
{
Step s(m,0x403cbe,3);
[[maybe_unused]] const Word t0=bit_and(0x4u,0x1fu,32);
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
// guest 0x403cc1
{
Step s(m,0x403cc1,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x403cc3
{
Step s(m,0x403cc3,3);
[[maybe_unused]] const Word t0=bit_and(0x1fu,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.put(0,4,shr(s.reg(0,4),t0,32));
[[maybe_unused]] const Word t3=equal(t0,0x0u,32);
[[maybe_unused]] const Word t4=sub(t0,0x1u,32);
[[maybe_unused]] const Word t5=shr(t1,t4,32);
[[maybe_unused]] const Word t6=bit_and(t5,0x1u,32);
[[maybe_unused]] const Word t7=not_equal(t6,0x0u,32);
[[maybe_unused]] const Word t8=t3;
[[maybe_unused]] const Word t9=mul(t8,s.flag(512),8);
[[maybe_unused]] const Word t10=bool_negate(t3);
[[maybe_unused]] const Word t11=t10;
[[maybe_unused]] const Word t12=mul(t11,t7,8);
s.set_flag(512,bit_or(t9,t12,8));
[[maybe_unused]] const Word t14=equal(t0,0x1u,32);
[[maybe_unused]] const Word t15=sless(t1,0x0u,32);
[[maybe_unused]] const Word t16=t14;
[[maybe_unused]] const Word t17=mul(t16,0x0u,8);
[[maybe_unused]] const Word t18=bool_negate(t14);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,t15,8);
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
// guest 0x403cc6
{
Step s(m,0x403cc6,2);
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
// guest 0x403cc8
{
Step s(m,0x403cc8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L403cce;
}
L403cca:
// guest 0x403cca
{
Step s(m,0x403cca,2);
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
// guest 0x403ccc
{
Step s(m,0x403ccc,2);
s.retire();
goto L403ce5;
}
L403cce:
// guest 0x403cce
{
Step s(m,0x403cce,2);
s.put(4,4,s.reg(12,4));
s.retire();
}
// guest 0x403cd0
{
Step s(m,0x403cd0,2);
s.set_flag(512,less(s.reg(4,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(4,4)^s.reg(24,4)^(s.reg(4,4)-s.reg(24,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),s.reg(24,4),32));
s.put(4,4,sub(s.reg(4,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x403cd2
{
Step s(m,0x403cd2,5);
s.put(0,4,0x92492493u);
s.retire();
}
// guest 0x403cd7
{
Step s(m,0x403cd7,2);
[[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
[[maybe_unused]] const Word t1=sext(s.reg(4,4),32,64);
[[maybe_unused]] const Word t2=mul(t0,t1,64);
s.put(8,4,subpiece(t2,0x4u,32));
s.put(0,4,subpiece(t2,0x0u,32));
[[maybe_unused]] const Word t5=sext(s.reg(0,4),32,64);
s.set_flag(512,not_equal(t5,t2,64));
s.set_flag(523,s.flag(512));
s.invalidate(514);
s.invalidate(516);
s.invalidate(518);
s.invalidate(519);
s.retire();
}
// guest 0x403cd9
{
Step s(m,0x403cd9,2);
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
// guest 0x403cdb
{
Step s(m,0x403cdb,3);
[[maybe_unused]] const Word t0=bit_and(0x4u,0x1fu,32);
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
// guest 0x403cde
{
Step s(m,0x403cde,2);
s.put(24,4,s.reg(8,4));
s.retire();
}
// guest 0x403ce0
{
Step s(m,0x403ce0,3);
[[maybe_unused]] const Word t0=bit_and(0x1fu,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.put(24,4,shr(s.reg(24,4),t0,32));
[[maybe_unused]] const Word t3=equal(t0,0x0u,32);
[[maybe_unused]] const Word t4=sub(t0,0x1u,32);
[[maybe_unused]] const Word t5=shr(t1,t4,32);
[[maybe_unused]] const Word t6=bit_and(t5,0x1u,32);
[[maybe_unused]] const Word t7=not_equal(t6,0x0u,32);
[[maybe_unused]] const Word t8=t3;
[[maybe_unused]] const Word t9=mul(t8,s.flag(512),8);
[[maybe_unused]] const Word t10=bool_negate(t3);
[[maybe_unused]] const Word t11=t10;
[[maybe_unused]] const Word t12=mul(t11,t7,8);
s.set_flag(512,bit_or(t9,t12,8));
[[maybe_unused]] const Word t14=equal(t0,0x1u,32);
[[maybe_unused]] const Word t15=sless(t1,0x0u,32);
[[maybe_unused]] const Word t16=t14;
[[maybe_unused]] const Word t17=mul(t16,0x0u,8);
[[maybe_unused]] const Word t18=bool_negate(t14);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,t15,8);
s.set_flag(523,bit_or(t17,t20,8));
[[maybe_unused]] const Word t22=not_equal(t0,0x0u,32);
[[maybe_unused]] const Word t23=sless(s.reg(24,4),0x0u,32);
[[maybe_unused]] const Word t24=bool_negate(t22);
[[maybe_unused]] const Word t25=bit_and(t24,s.flag(519),8);
[[maybe_unused]] const Word t26=bit_and(t22,t23,8);
s.set_flag(519,bit_or(t25,t26,8));
[[maybe_unused]] const Word t28=equal(s.reg(24,4),0x0u,32);
[[maybe_unused]] const Word t29=bool_negate(t22);
[[maybe_unused]] const Word t30=bit_and(t29,s.flag(518),8);
[[maybe_unused]] const Word t31=bit_and(t22,t28,8);
s.set_flag(518,bit_or(t30,t31,8));
[[maybe_unused]] const Word t33=bit_and(s.reg(24,4),0xffu,32);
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
// guest 0x403ce3
{
Step s(m,0x403ce3,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(8,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(8,4)^(s.reg(24,4)+s.reg(8,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(8,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L403ce5:
// guest 0x403ce5
{
Step s(m,0x403ce5,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x403ce9
{
Step s(m,0x403ce9,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x403cea
{
Step s(m,0x403cea,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x403cec
{
Step s(m,0x403cec,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x403ced
{
Step s(m,0x403ced,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x403cef
{
Step s(m,0x403cef,5);
return s.call(0x403ca0,0x403950,0x403cf4);
}
L403cf4:
// guest 0x403cf4
{
Step s(m,0x403cf4,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x403cf7
{
Step s(m,0x403cf7,7);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=add(0x0u,t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x403cfe
{
Step s(m,0x403cfe,2);
s.set_flag(512,less(s.reg(8,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(8,4)^s.reg(24,4)^(s.reg(8,4)-s.reg(24,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),s.reg(24,4),32));
s.put(8,4,sub(s.reg(8,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x403d00
{
Step s(m,0x403d00,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x403d01
{
Step s(m,0x403d01,3);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x403d04
{
Step s(m,0x403d04,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x403d08
{
Step s(m,0x403d08,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x403d09
{
Step s(m,0x403d09,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x403d0b
{
Step s(m,0x403d0b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x403d0c
{
Step s(m,0x403d0c,3);
return s.ret(12);
}
}
Transfer fn_403ed0(Machine& m,u32 pc){
switch(pc){
case 0x403ed0:goto L403ed0;
case 0x403f39:goto L403f39;
case 0x403f5e:goto L403f5e;
default: throw Fault{Stop::unknown_pc,pc};
}
L403ed0:
// guest 0x403ed0
{
Step s(m,0x403ed0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x403ed1
{
Step s(m,0x403ed1,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x403ed2
{
Step s(m,0x403ed2,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x403ed3
{
Step s(m,0x403ed3,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x403ed4
{
Step s(m,0x403ed4,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x403ed6
{
Step s(m,0x403ed6,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x403ed9
{
Step s(m,0x403ed9,2);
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
// guest 0x403edb
{
Step s(m,0x403edb,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L403ee1;
}
// guest 0x403edd
{
Step s(m,0x403edd,2);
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
// guest 0x403edf
{
Step s(m,0x403edf,2);
s.retire();
goto L403ef9;
}
L403ee1:
// guest 0x403ee1
{
Step s(m,0x403ee1,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x403ee4
{
Step s(m,0x403ee4,2);
s.set_flag(512,less(s.reg(4,4),s.reg(12,4),32));
s.set_flag(516,((s.reg(4,4)^s.reg(12,4)^(s.reg(4,4)-s.reg(12,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),s.reg(12,4),32));
s.put(4,4,sub(s.reg(4,4),s.reg(12,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x403ee6
{
Step s(m,0x403ee6,5);
s.put(0,4,0x92492493u);
s.retire();
}
// guest 0x403eeb
{
Step s(m,0x403eeb,2);
[[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
[[maybe_unused]] const Word t1=sext(s.reg(4,4),32,64);
[[maybe_unused]] const Word t2=mul(t0,t1,64);
s.put(8,4,subpiece(t2,0x4u,32));
s.put(0,4,subpiece(t2,0x0u,32));
[[maybe_unused]] const Word t5=sext(s.reg(0,4),32,64);
s.set_flag(512,not_equal(t5,t2,64));
s.set_flag(523,s.flag(512));
s.invalidate(514);
s.invalidate(516);
s.invalidate(518);
s.invalidate(519);
s.retire();
}
// guest 0x403eed
{
Step s(m,0x403eed,2);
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
// guest 0x403eef
{
Step s(m,0x403eef,3);
[[maybe_unused]] const Word t0=bit_and(0x4u,0x1fu,32);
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
// guest 0x403ef2
{
Step s(m,0x403ef2,2);
s.put(24,4,s.reg(8,4));
s.retire();
}
// guest 0x403ef4
{
Step s(m,0x403ef4,3);
[[maybe_unused]] const Word t0=bit_and(0x1fu,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.put(24,4,shr(s.reg(24,4),t0,32));
[[maybe_unused]] const Word t3=equal(t0,0x0u,32);
[[maybe_unused]] const Word t4=sub(t0,0x1u,32);
[[maybe_unused]] const Word t5=shr(t1,t4,32);
[[maybe_unused]] const Word t6=bit_and(t5,0x1u,32);
[[maybe_unused]] const Word t7=not_equal(t6,0x0u,32);
[[maybe_unused]] const Word t8=t3;
[[maybe_unused]] const Word t9=mul(t8,s.flag(512),8);
[[maybe_unused]] const Word t10=bool_negate(t3);
[[maybe_unused]] const Word t11=t10;
[[maybe_unused]] const Word t12=mul(t11,t7,8);
s.set_flag(512,bit_or(t9,t12,8));
[[maybe_unused]] const Word t14=equal(t0,0x1u,32);
[[maybe_unused]] const Word t15=sless(t1,0x0u,32);
[[maybe_unused]] const Word t16=t14;
[[maybe_unused]] const Word t17=mul(t16,0x0u,8);
[[maybe_unused]] const Word t18=bool_negate(t14);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,t15,8);
s.set_flag(523,bit_or(t17,t20,8));
[[maybe_unused]] const Word t22=not_equal(t0,0x0u,32);
[[maybe_unused]] const Word t23=sless(s.reg(24,4),0x0u,32);
[[maybe_unused]] const Word t24=bool_negate(t22);
[[maybe_unused]] const Word t25=bit_and(t24,s.flag(519),8);
[[maybe_unused]] const Word t26=bit_and(t22,t23,8);
s.set_flag(519,bit_or(t25,t26,8));
[[maybe_unused]] const Word t28=equal(s.reg(24,4),0x0u,32);
[[maybe_unused]] const Word t29=bool_negate(t22);
[[maybe_unused]] const Word t30=bit_and(t29,s.flag(518),8);
[[maybe_unused]] const Word t31=bit_and(t22,t28,8);
s.set_flag(518,bit_or(t30,t31,8));
[[maybe_unused]] const Word t33=bit_and(s.reg(24,4),0xffu,32);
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
// guest 0x403ef7
{
Step s(m,0x403ef7,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(8,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(8,4)^(s.reg(24,4)+s.reg(8,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(8,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L403ef9:
// guest 0x403ef9
{
Step s(m,0x403ef9,2);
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
// guest 0x403efb
{
Step s(m,0x403efb,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L403f49;
}
// guest 0x403efd
{
Step s(m,0x403efd,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x403f00
{
Step s(m,0x403f00,2);
s.set_flag(512,less(s.reg(4,4),s.reg(12,4),32));
s.set_flag(516,((s.reg(4,4)^s.reg(12,4)^(s.reg(4,4)-s.reg(12,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),s.reg(12,4),32));
s.put(4,4,sub(s.reg(4,4),s.reg(12,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x403f02
{
Step s(m,0x403f02,5);
s.put(0,4,0x92492493u);
s.retire();
}
// guest 0x403f07
{
Step s(m,0x403f07,2);
[[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
[[maybe_unused]] const Word t1=sext(s.reg(4,4),32,64);
[[maybe_unused]] const Word t2=mul(t0,t1,64);
s.put(8,4,subpiece(t2,0x4u,32));
s.put(0,4,subpiece(t2,0x0u,32));
[[maybe_unused]] const Word t5=sext(s.reg(0,4),32,64);
s.set_flag(512,not_equal(t5,t2,64));
s.set_flag(523,s.flag(512));
s.invalidate(514);
s.invalidate(516);
s.invalidate(518);
s.invalidate(519);
s.retire();
}
// guest 0x403f09
{
Step s(m,0x403f09,2);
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
// guest 0x403f0b
{
Step s(m,0x403f0b,3);
[[maybe_unused]] const Word t0=bit_and(0x4u,0x1fu,32);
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
// guest 0x403f0e
{
Step s(m,0x403f0e,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x403f10
{
Step s(m,0x403f10,3);
[[maybe_unused]] const Word t0=bit_and(0x1fu,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.put(0,4,shr(s.reg(0,4),t0,32));
[[maybe_unused]] const Word t3=equal(t0,0x0u,32);
[[maybe_unused]] const Word t4=sub(t0,0x1u,32);
[[maybe_unused]] const Word t5=shr(t1,t4,32);
[[maybe_unused]] const Word t6=bit_and(t5,0x1u,32);
[[maybe_unused]] const Word t7=not_equal(t6,0x0u,32);
[[maybe_unused]] const Word t8=t3;
[[maybe_unused]] const Word t9=mul(t8,s.flag(512),8);
[[maybe_unused]] const Word t10=bool_negate(t3);
[[maybe_unused]] const Word t11=t10;
[[maybe_unused]] const Word t12=mul(t11,t7,8);
s.set_flag(512,bit_or(t9,t12,8));
[[maybe_unused]] const Word t14=equal(t0,0x1u,32);
[[maybe_unused]] const Word t15=sless(t1,0x0u,32);
[[maybe_unused]] const Word t16=t14;
[[maybe_unused]] const Word t17=mul(t16,0x0u,8);
[[maybe_unused]] const Word t18=bool_negate(t14);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,t15,8);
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
// guest 0x403f13
{
Step s(m,0x403f13,2);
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
// guest 0x403f15
{
Step s(m,0x403f15,2);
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
// guest 0x403f17
{
Step s(m,0x403f17,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L403f49;
}
// guest 0x403f19
{
Step s(m,0x403f19,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x403f1d
{
Step s(m,0x403f1d,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x403f21
{
Step s(m,0x403f21,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x403f24
{
Step s(m,0x403f24,5);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x403f29
{
Step s(m,0x403f29,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x403f2d
{
Step s(m,0x403f2d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x403f2e
{
Step s(m,0x403f2e,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x403f2f
{
Step s(m,0x403f2f,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x403f30
{
Step s(m,0x403f30,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x403f31
{
Step s(m,0x403f31,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x403f33
{
Step s(m,0x403f33,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x403f34
{
Step s(m,0x403f34,5);
return s.call(0x403ed0,0x402270,0x403f39);
}
L403f39:
// guest 0x403f39
{
Step s(m,0x403f39,3);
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
// guest 0x403f3c
{
Step s(m,0x403f3c,3);
s.set_flag(512,carry(s.reg(24,4),0x1cu,32));
s.set_flag(516,((s.reg(24,4)^0x1cu^(s.reg(24,4)+0x1cu))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x1cu,32));
s.put(24,4,add(s.reg(24,4),0x1cu,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x403f3f
{
Step s(m,0x403f3f,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x403f42
{
Step s(m,0x403f42,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x403f43
{
Step s(m,0x403f43,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x403f44
{
Step s(m,0x403f44,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x403f45
{
Step s(m,0x403f45,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x403f46
{
Step s(m,0x403f46,3);
return s.ret(4);
}
L403f49:
// guest 0x403f49
{
Step s(m,0x403f49,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x403f4d
{
Step s(m,0x403f4d,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x403f50
{
Step s(m,0x403f50,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x403f51
{
Step s(m,0x403f51,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x403f52
{
Step s(m,0x403f52,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x403f56
{
Step s(m,0x403f56,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x403f57
{
Step s(m,0x403f57,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x403f59
{
Step s(m,0x403f59,5);
return s.call(0x403ed0,0x403ca0,0x403f5e);
}
L403f5e:
// guest 0x403f5e
{
Step s(m,0x403f5e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x403f5f
{
Step s(m,0x403f5f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x403f60
{
Step s(m,0x403f60,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x403f61
{
Step s(m,0x403f61,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x403f62
{
Step s(m,0x403f62,3);
return s.ret(4);
}
}
Transfer fn_405890(Machine& m,u32 pc){
switch(pc){
case 0x405890:goto L405890;
default: throw Fault{Stop::unknown_pc,pc};
}
L405890:
// guest 0x405890
{
Step s(m,0x405890,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x405891
{
Step s(m,0x405891,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x405894
{
Step s(m,0x405894,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x405897
{
Step s(m,0x405897,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40589b
{
Step s(m,0x40589b,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40589c
{
Step s(m,0x40589c,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4058a0
{
Step s(m,0x4058a0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4058ba;
}
// guest 0x4058a2
{
Step s(m,0x4058a2,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4058a3
{
Step s(m,0x4058a3,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.put(24,4,t0);
s.retire();
}
L4058a5:
// guest 0x4058a5
{
Step s(m,0x4058a5,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,s.reg(24,4),32));
s.set_flag(516,((t2^s.reg(24,4)^(t2-s.reg(24,4)))>>4)&1);
s.set_flag(523,sborrow(t2,s.reg(24,4),32));
[[maybe_unused]] const Word t5=sub(t2,s.reg(24,4),32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x4058a8
{
Step s(m,0x4058a8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4058af;
}
// guest 0x4058aa
{
Step s(m,0x4058aa,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4058ad
{
Step s(m,0x4058ad,2);
s.retire();
goto L4058b3;
}
L4058af:
// guest 0x4058af
{
Step s(m,0x4058af,2);
s.put(8,4,s.reg(0,4));
s.retire();
}
// guest 0x4058b1
{
Step s(m,0x4058b1,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(0,4,t0);
s.retire();
}
L4058b3:
// guest 0x4058b3
{
Step s(m,0x4058b3,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x4058b7
{
Step s(m,0x4058b7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4058a5;
}
// guest 0x4058b9
{
Step s(m,0x4058b9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
L4058ba:
// guest 0x4058ba
{
Step s(m,0x4058ba,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4058bd
{
Step s(m,0x4058bd,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(s.reg(8,4),t0,32));
s.set_flag(516,((s.reg(8,4)^t0^(s.reg(8,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(8,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x4058bf
{
Step s(m,0x4058bf,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4058c3
{
Step s(m,0x4058c3,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4058dd;
}
// guest 0x4058c5
{
Step s(m,0x4058c5,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x4058c7
{
Step s(m,0x4058c7,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(s.reg(4,4),t2,32));
s.set_flag(516,((s.reg(4,4)^t2^(s.reg(4,4)-t2))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),t2,32));
[[maybe_unused]] const Word t5=sub(s.reg(4,4),t2,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x4058ca
{
Step s(m,0x4058ca,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L4058dd;
}
// guest 0x4058cc
{
Step s(m,0x4058cc,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x4058d0
{
Step s(m,0x4058d0,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x4058d2
{
Step s(m,0x4058d2,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4058d6
{
Step s(m,0x4058d6,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4058d8
{
Step s(m,0x4058d8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4058d9
{
Step s(m,0x4058d9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4058da
{
Step s(m,0x4058da,3);
return s.ret(8);
}
L4058dd:
// guest 0x4058dd
{
Step s(m,0x4058dd,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4058e1
{
Step s(m,0x4058e1,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x4058e5
{
Step s(m,0x4058e5,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x4058e7
{
Step s(m,0x4058e7,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4058eb
{
Step s(m,0x4058eb,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4058ed
{
Step s(m,0x4058ed,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4058ee
{
Step s(m,0x4058ee,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4058ef
{
Step s(m,0x4058ef,3);
return s.ret(8);
}
}
Transfer fn_406170(Machine& m,u32 pc){
switch(pc){
case 0x406170:goto L406170;
case 0x4061ce:goto L4061ce;
case 0x4061e6:goto L4061e6;
case 0x406205:goto L406205;
default: throw Fault{Stop::unknown_pc,pc};
}
L406170:
// guest 0x406170
{
Step s(m,0x406170,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406171
{
Step s(m,0x406171,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406172
{
Step s(m,0x406172,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x406176
{
Step s(m,0x406176,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406177
{
Step s(m,0x406177,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406178
{
Step s(m,0x406178,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x40617a
{
Step s(m,0x40617a,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x40617d
{
Step s(m,0x40617d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x406180
{
Step s(m,0x406180,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x406184
{
Step s(m,0x406184,2);
s.put(4,1,0x1u);
s.retire();
}
// guest 0x406186
{
Step s(m,0x406186,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x40618a
{
Step s(m,0x40618a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4061ad;
}
// guest 0x40618c
{
Step s(m,0x40618c,3);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x40618f
{
Step s(m,0x40618f,1);
s.retire();
}
L406190:
// guest 0x406190
{
Step s(m,0x406190,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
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
// guest 0x406193
{
Step s(m,0x406193,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x406195
{
Step s(m,0x406195,3);
s.put(4,1,s.flag(512));
s.retire();
}
// guest 0x406198
{
Step s(m,0x406198,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(4,1),s.reg(4,1),8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x40619a
{
Step s(m,0x40619a,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x40619e
{
Step s(m,0x40619e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4061a4;
}
// guest 0x4061a0
{
Step s(m,0x4061a0,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4061a2
{
Step s(m,0x4061a2,2);
s.retire();
goto L4061a7;
}
L4061a4:
// guest 0x4061a4
{
Step s(m,0x4061a4,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
L4061a7:
// guest 0x4061a7
{
Step s(m,0x4061a7,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x4061ab
{
Step s(m,0x4061ab,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L406190;
}
L4061ad:
// guest 0x4061ad
{
Step s(m,0x4061ad,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(4,1),s.reg(4,1),8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x4061af
{
Step s(m,0x4061af,2);
s.put(8,4,s.reg(24,4));
s.retire();
}
// guest 0x4061b1
{
Step s(m,0x4061b1,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4061b5
{
Step s(m,0x4061b5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4061ea;
}
// guest 0x4061b7
{
Step s(m,0x4061b7,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4061ba
{
Step s(m,0x4061ba,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(s.reg(24,4),t1,32));
s.set_flag(516,((s.reg(24,4)^t1^(s.reg(24,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t1,32));
[[maybe_unused]] const Word t4=sub(s.reg(24,4),t1,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x4061bc
{
Step s(m,0x4061bc,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x4061c0
{
Step s(m,0x4061c0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4061e1;
}
// guest 0x4061c2
{
Step s(m,0x4061c2,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4061c3
{
Step s(m,0x4061c3,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4061c4
{
Step s(m,0x4061c4,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4061c6
{
Step s(m,0x4061c6,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4061c7
{
Step s(m,0x4061c7,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x4061c9
{
Step s(m,0x4061c9,5);
return s.call(0x406170,0x405af0,0x4061ce);
}
L4061ce:
// guest 0x4061ce
{
Step s(m,0x4061ce,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x4061d0
{
Step s(m,0x4061d0,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4061d4
{
Step s(m,0x4061d4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4061d5
{
Step s(m,0x4061d5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4061d6
{
Step s(m,0x4061d6,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x4061da
{
Step s(m,0x4061da,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4061dc
{
Step s(m,0x4061dc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4061dd
{
Step s(m,0x4061dd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x4061de
{
Step s(m,0x4061de,3);
return s.ret(8);
}
L4061e1:
// guest 0x4061e1
{
Step s(m,0x4061e1,5);
return s.call(0x406170,0x5f58c0,0x4061e6);
}
L4061e6:
// guest 0x4061e6
{
Step s(m,0x4061e6,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
L4061ea:
// guest 0x4061ea
{
Step s(m,0x4061ea,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4061ed
{
Step s(m,0x4061ed,3);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(s.reg(0,4),t1,32));
s.set_flag(516,((s.reg(0,4)^t1^(s.reg(0,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),t1,32));
[[maybe_unused]] const Word t4=sub(s.reg(0,4),t1,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x4061f0
{
Step s(m,0x4061f0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L406218;
}
// guest 0x4061f2
{
Step s(m,0x4061f2,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4061f6
{
Step s(m,0x4061f6,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4061f7
{
Step s(m,0x4061f7,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4061f8
{
Step s(m,0x4061f8,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4061f9
{
Step s(m,0x4061f9,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x4061fd
{
Step s(m,0x4061fd,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4061fe
{
Step s(m,0x4061fe,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x406200
{
Step s(m,0x406200,5);
return s.call(0x406170,0x405af0,0x406205);
}
L406205:
// guest 0x406205
{
Step s(m,0x406205,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x406207
{
Step s(m,0x406207,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40620b
{
Step s(m,0x40620b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x40620c
{
Step s(m,0x40620c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x40620d
{
Step s(m,0x40620d,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x40620f
{
Step s(m,0x40620f,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x406213
{
Step s(m,0x406213,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x406214
{
Step s(m,0x406214,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x406215
{
Step s(m,0x406215,3);
return s.ret(8);
}
L406218:
// guest 0x406218
{
Step s(m,0x406218,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40621c
{
Step s(m,0x40621c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x40621d
{
Step s(m,0x40621d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x40621e
{
Step s(m,0x40621e,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x406222
{
Step s(m,0x406222,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x406224
{
Step s(m,0x406224,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x406225
{
Step s(m,0x406225,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x406226
{
Step s(m,0x406226,3);
return s.ret(8);
}
}
Transfer fn_406870(Machine& m,u32 pc){
switch(pc){
case 0x406870:goto L406870;
case 0x406891:goto L406891;
case 0x406914:goto L406914;
default: throw Fault{Stop::unknown_pc,pc};
}
L406870:
// guest 0x406870
{
Step s(m,0x406870,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406871
{
Step s(m,0x406871,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x406875
{
Step s(m,0x406875,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406876
{
Step s(m,0x406876,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x40687a
{
Step s(m,0x40687a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40687b
{
Step s(m,0x40687b,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x40687d
{
Step s(m,0x40687d,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x406880
{
Step s(m,0x406880,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(s.reg(24,4),t1,32));
s.set_flag(516,((s.reg(24,4)^t1^(s.reg(24,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t1,32));
[[maybe_unused]] const Word t4=sub(s.reg(24,4),t1,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x406882
{
Step s(m,0x406882,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4068ba;
}
// guest 0x406884
{
Step s(m,0x406884,2);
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
// guest 0x406886
{
Step s(m,0x406886,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4068ba;
}
// guest 0x406888
{
Step s(m,0x406888,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40688b
{
Step s(m,0x40688b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40688c
{
Step s(m,0x40688c,5);
return s.call(0x406870,0x629600,0x406891);
}
L406891:
// guest 0x406891
{
Step s(m,0x406891,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x406894
{
Step s(m,0x406894,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x406897
{
Step s(m,0x406897,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40689a
{
Step s(m,0x40689a,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x4068a1
{
Step s(m,0x4068a1,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4068a3
{
Step s(m,0x4068a3,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4068a6
{
Step s(m,0x4068a6,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4068a9
{
Step s(m,0x4068a9,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4068ac
{
Step s(m,0x4068ac,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x4068ae
{
Step s(m,0x4068ae,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4068b2
{
Step s(m,0x4068b2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4068b3
{
Step s(m,0x4068b3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4068b4
{
Step s(m,0x4068b4,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4068b6
{
Step s(m,0x4068b6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4068b7
{
Step s(m,0x4068b7,3);
return s.ret(12);
}
L4068ba:
// guest 0x4068ba
{
Step s(m,0x4068ba,2);
[[maybe_unused]] const Word t0=s.reg(12,4);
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
// guest 0x4068bc
{
Step s(m,0x4068bc,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L406918;
}
// guest 0x4068be
{
Step s(m,0x4068be,2);
s.put(28,4,s.reg(28,4));
s.retire();
}
L4068c0:
// guest 0x4068c0
{
Step s(m,0x4068c0,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x4068c4
{
Step s(m,0x4068c4,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4068c6
{
Step s(m,0x4068c6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L406907;
}
// guest 0x4068c8
{
Step s(m,0x4068c8,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4068cb
{
Step s(m,0x4068cb,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x4068cf
{
Step s(m,0x4068cf,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4068ec;
}
// guest 0x4068d1
{
Step s(m,0x4068d1,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x4068d3
{
Step s(m,0x4068d3,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4068d5
{
Step s(m,0x4068d5,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x4068d9
{
Step s(m,0x4068d9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L406907;
}
// guest 0x4068db
{
Step s(m,0x4068db,2);
s.retire();
goto L4068e0;
}
L4068e0:
// guest 0x4068e0
{
Step s(m,0x4068e0,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x4068e2
{
Step s(m,0x4068e2,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4068e4
{
Step s(m,0x4068e4,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x4068e8
{
Step s(m,0x4068e8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4068e0;
}
// guest 0x4068ea
{
Step s(m,0x4068ea,2);
s.retire();
goto L406907;
}
L4068ec:
// guest 0x4068ec
{
Step s(m,0x4068ec,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4068ef
{
Step s(m,0x4068ef,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x4068f3
{
Step s(m,0x4068f3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L406905;
}
L4068f5:
// guest 0x4068f5
{
Step s(m,0x4068f5,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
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
// guest 0x4068f8
{
Step s(m,0x4068f8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L406905;
}
// guest 0x4068fa
{
Step s(m,0x4068fa,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x4068fc
{
Step s(m,0x4068fc,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4068ff
{
Step s(m,0x4068ff,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x406903
{
Step s(m,0x406903,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4068f5;
}
L406905:
// guest 0x406905
{
Step s(m,0x406905,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
L406907:
// guest 0x406907
{
Step s(m,0x406907,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406908
{
Step s(m,0x406908,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x40690c
{
Step s(m,0x40690c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40690d
{
Step s(m,0x40690d,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x40690f
{
Step s(m,0x40690f,5);
return s.call(0x406870,0x405ea0,0x406914);
}
L406914:
// guest 0x406914
{
Step s(m,0x406914,2);
[[maybe_unused]] const Word t0=s.reg(12,4);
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
// guest 0x406916
{
Step s(m,0x406916,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4068c0;
}
L406918:
// guest 0x406918
{
Step s(m,0x406918,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40691c
{
Step s(m,0x40691c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x40691d
{
Step s(m,0x40691d,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x40691f
{
Step s(m,0x40691f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x406920
{
Step s(m,0x406920,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x406921
{
Step s(m,0x406921,3);
return s.ret(12);
}
}
Transfer fn_406930(Machine& m,u32 pc){
switch(pc){
case 0x406930:goto L406930;
case 0x406951:goto L406951;
case 0x4069d4:goto L4069d4;
default: throw Fault{Stop::unknown_pc,pc};
}
L406930:
// guest 0x406930
{
Step s(m,0x406930,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406931
{
Step s(m,0x406931,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x406935
{
Step s(m,0x406935,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406936
{
Step s(m,0x406936,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x40693a
{
Step s(m,0x40693a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40693b
{
Step s(m,0x40693b,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x40693d
{
Step s(m,0x40693d,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x406940
{
Step s(m,0x406940,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(s.reg(24,4),t1,32));
s.set_flag(516,((s.reg(24,4)^t1^(s.reg(24,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t1,32));
[[maybe_unused]] const Word t4=sub(s.reg(24,4),t1,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x406942
{
Step s(m,0x406942,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40697a;
}
// guest 0x406944
{
Step s(m,0x406944,2);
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
// guest 0x406946
{
Step s(m,0x406946,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40697a;
}
// guest 0x406948
{
Step s(m,0x406948,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40694b
{
Step s(m,0x40694b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40694c
{
Step s(m,0x40694c,5);
return s.call(0x406930,0x4064e0,0x406951);
}
L406951:
// guest 0x406951
{
Step s(m,0x406951,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x406954
{
Step s(m,0x406954,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x406957
{
Step s(m,0x406957,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40695a
{
Step s(m,0x40695a,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x406961
{
Step s(m,0x406961,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x406963
{
Step s(m,0x406963,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x406966
{
Step s(m,0x406966,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x406969
{
Step s(m,0x406969,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x40696c
{
Step s(m,0x40696c,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x40696e
{
Step s(m,0x40696e,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x406972
{
Step s(m,0x406972,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x406973
{
Step s(m,0x406973,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x406974
{
Step s(m,0x406974,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x406976
{
Step s(m,0x406976,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x406977
{
Step s(m,0x406977,3);
return s.ret(12);
}
L40697a:
// guest 0x40697a
{
Step s(m,0x40697a,2);
[[maybe_unused]] const Word t0=s.reg(12,4);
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
// guest 0x40697c
{
Step s(m,0x40697c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4069d8;
}
// guest 0x40697e
{
Step s(m,0x40697e,2);
s.put(28,4,s.reg(28,4));
s.retire();
}
L406980:
// guest 0x406980
{
Step s(m,0x406980,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x406984
{
Step s(m,0x406984,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x406986
{
Step s(m,0x406986,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4069c7;
}
// guest 0x406988
{
Step s(m,0x406988,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40698b
{
Step s(m,0x40698b,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40698f
{
Step s(m,0x40698f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4069ac;
}
// guest 0x406991
{
Step s(m,0x406991,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x406993
{
Step s(m,0x406993,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x406995
{
Step s(m,0x406995,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x406999
{
Step s(m,0x406999,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4069c7;
}
// guest 0x40699b
{
Step s(m,0x40699b,2);
s.retire();
goto L4069a0;
}
L4069a0:
// guest 0x4069a0
{
Step s(m,0x4069a0,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x4069a2
{
Step s(m,0x4069a2,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4069a4
{
Step s(m,0x4069a4,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x4069a8
{
Step s(m,0x4069a8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4069a0;
}
// guest 0x4069aa
{
Step s(m,0x4069aa,2);
s.retire();
goto L4069c7;
}
L4069ac:
// guest 0x4069ac
{
Step s(m,0x4069ac,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4069af
{
Step s(m,0x4069af,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x4069b3
{
Step s(m,0x4069b3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4069c5;
}
L4069b5:
// guest 0x4069b5
{
Step s(m,0x4069b5,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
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
// guest 0x4069b8
{
Step s(m,0x4069b8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4069c5;
}
// guest 0x4069ba
{
Step s(m,0x4069ba,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x4069bc
{
Step s(m,0x4069bc,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4069bf
{
Step s(m,0x4069bf,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x4069c3
{
Step s(m,0x4069c3,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4069b5;
}
L4069c5:
// guest 0x4069c5
{
Step s(m,0x4069c5,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
L4069c7:
// guest 0x4069c7
{
Step s(m,0x4069c7,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4069c8
{
Step s(m,0x4069c8,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x4069cc
{
Step s(m,0x4069cc,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4069cd
{
Step s(m,0x4069cd,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x4069cf
{
Step s(m,0x4069cf,5);
return s.call(0x406930,0x406230,0x4069d4);
}
L4069d4:
// guest 0x4069d4
{
Step s(m,0x4069d4,2);
[[maybe_unused]] const Word t0=s.reg(12,4);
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
// guest 0x4069d6
{
Step s(m,0x4069d6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L406980;
}
L4069d8:
// guest 0x4069d8
{
Step s(m,0x4069d8,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4069dc
{
Step s(m,0x4069dc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4069dd
{
Step s(m,0x4069dd,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4069df
{
Step s(m,0x4069df,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4069e0
{
Step s(m,0x4069e0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4069e1
{
Step s(m,0x4069e1,3);
return s.ret(12);
}
}
Transfer fn_406ad0(Machine& m,u32 pc){
switch(pc){
case 0x406ad0:goto L406ad0;
case 0x406ae7:goto L406ae7;
case 0x406af0:goto L406af0;
default: throw Fault{Stop::unknown_pc,pc};
}
L406ad0:
// guest 0x406ad0
{
Step s(m,0x406ad0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406ad1
{
Step s(m,0x406ad1,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406ad2
{
Step s(m,0x406ad2,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x406ad4
{
Step s(m,0x406ad4,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x406ad7
{
Step s(m,0x406ad7,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x406ad9
{
Step s(m,0x406ad9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406ada
{
Step s(m,0x406ada,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406adb
{
Step s(m,0x406adb,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x406adf
{
Step s(m,0x406adf,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406ae0
{
Step s(m,0x406ae0,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x406ae2
{
Step s(m,0x406ae2,5);
return s.call(0x406ad0,0x406870,0x406ae7);
}
L406ae7:
// guest 0x406ae7
{
Step s(m,0x406ae7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x406aea
{
Step s(m,0x406aea,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406aeb
{
Step s(m,0x406aeb,5);
return s.call(0x406ad0,0x694fc6,0x406af0);
}
L406af0:
// guest 0x406af0
{
Step s(m,0x406af0,3);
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
// guest 0x406af3
{
Step s(m,0x406af3,2);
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
// guest 0x406af5
{
Step s(m,0x406af5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x406af8
{
Step s(m,0x406af8,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x406afb
{
Step s(m,0x406afb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x406afc
{
Step s(m,0x406afc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x406afd
{
Step s(m,0x406afd,1);
return s.ret(0);
}
}
Transfer fn_406c70(Machine& m,u32 pc){
switch(pc){
case 0x406c70:goto L406c70;
case 0x406c78:goto L406c78;
case 0x406c85:goto L406c85;
default: throw Fault{Stop::unknown_pc,pc};
}
L406c70:
// guest 0x406c70
{
Step s(m,0x406c70,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406c71
{
Step s(m,0x406c71,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x406c73
{
Step s(m,0x406c73,5);
return s.call(0x406c70,0x406bc0,0x406c78);
}
L406c78:
// guest 0x406c78
{
Step s(m,0x406c78,5);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,1);
[[maybe_unused]] const Word t4=bit_and(t3,0x1u,8);
s.set_flag(519,sless(t4,0x0u,8));
s.set_flag(518,equal(t4,0x0u,8));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,8);
[[maybe_unused]] const Word t8=popcount(t7,8);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x406c7d
{
Step s(m,0x406c7d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L406c88;
}
// guest 0x406c7f
{
Step s(m,0x406c7f,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406c80
{
Step s(m,0x406c80,5);
return s.call(0x406c70,0x694fc6,0x406c85);
}
L406c85:
// guest 0x406c85
{
Step s(m,0x406c85,3);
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
L406c88:
// guest 0x406c88
{
Step s(m,0x406c88,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x406c8a
{
Step s(m,0x406c8a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x406c8b
{
Step s(m,0x406c8b,3);
return s.ret(4);
}
}
Transfer fn_406d20(Machine& m,u32 pc){
switch(pc){
case 0x406d20:goto L406d20;
case 0x406d39:goto L406d39;
case 0x406d40:goto L406d40;
default: throw Fault{Stop::unknown_pc,pc};
}
L406d20:
// guest 0x406d20
{
Step s(m,0x406d20,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406d21
{
Step s(m,0x406d21,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x406d25
{
Step s(m,0x406d25,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406d26
{
Step s(m,0x406d26,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x406d2a
{
Step s(m,0x406d2a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406d2b
{
Step s(m,0x406d2b,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406d2c
{
Step s(m,0x406d2c,8);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x406d34
{
Step s(m,0x406d34,5);
return s.call(0x406d20,0x406c90,0x406d39);
}
L406d39:
// guest 0x406d39
{
Step s(m,0x406d39,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x406d3b
{
Step s(m,0x406d3b,5);
return s.call(0x406d20,0x405ce0,0x406d40);
}
L406d40:
// guest 0x406d40
{
Step s(m,0x406d40,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x406d42
{
Step s(m,0x406d42,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x406d43
{
Step s(m,0x406d43,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x406d44
{
Step s(m,0x406d44,1);
return s.ret(0);
}
}
Transfer fn_406e00(Machine& m,u32 pc){
switch(pc){
case 0x406e00:goto L406e00;
case 0x406e0a:goto L406e0a;
case 0x406e11:goto L406e11;
default: throw Fault{Stop::unknown_pc,pc};
}
L406e00:
// guest 0x406e00
{
Step s(m,0x406e00,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x406e04
{
Step s(m,0x406e04,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406e05
{
Step s(m,0x406e05,5);
return s.call(0x406e00,0x406c90,0x406e0a);
}
L406e0a:
// guest 0x406e0a
{
Step s(m,0x406e0a,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x406e0c
{
Step s(m,0x406e0c,5);
return s.call(0x406e00,0x4067b0,0x406e11);
}
L406e11:
// guest 0x406e11
{
Step s(m,0x406e11,1);
return s.ret(0);
}
}
Transfer fn_406e50(Machine& m,u32 pc){
switch(pc){
case 0x406e50:goto L406e50;
default: throw Fault{Stop::unknown_pc,pc};
}
L406e50:
// guest 0x406e50
{
Step s(m,0x406e50,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x406e53
{
Step s(m,0x406e53,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x406e57
{
Step s(m,0x406e57,2);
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
// guest 0x406e59
{
Step s(m,0x406e59,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L406e71;
}
// guest 0x406e5b
{
Step s(m,0x406e5b,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x10u,32);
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
// guest 0x406e5e
{
Step s(m,0x406e5e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L406e71;
}
// guest 0x406e60
{
Step s(m,0x406e60,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(8,4,bit_xor(s.reg(8,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x406e62
{
Step s(m,0x406e62,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x406e65
{
Step s(m,0x406e65,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x406e68
{
Step s(m,0x406e68,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x20u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x406e6b
{
Step s(m,0x406e6b,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x24u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x406e6e
{
Step s(m,0x406e6e,3);
return s.ret(4);
}
L406e71:
// guest 0x406e71
{
Step s(m,0x406e71,2);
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
// guest 0x406e73
{
Step s(m,0x406e73,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x406e74
{
Step s(m,0x406e74,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L406e8b;
}
// guest 0x406e76
{
Step s(m,0x406e76,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x24u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x406e79
{
Step s(m,0x406e79,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x406e7c
{
Step s(m,0x406e7c,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(8,4,bit_xor(s.reg(8,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x406e7e
{
Step s(m,0x406e7e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x20u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x406e81
{
Step s(m,0x406e81,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x406e82
{
Step s(m,0x406e82,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x20u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x406e85
{
Step s(m,0x406e85,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x24u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x406e88
{
Step s(m,0x406e88,3);
return s.ret(4);
}
L406e8b:
// guest 0x406e8b
{
Step s(m,0x406e8b,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x406e8e
{
Step s(m,0x406e8e,2);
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
// guest 0x406e90
{
Step s(m,0x406e90,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L406ea7;
}
// guest 0x406e92
{
Step s(m,0x406e92,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x406e95
{
Step s(m,0x406e95,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x406e98
{
Step s(m,0x406e98,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(8,4,bit_xor(s.reg(8,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x406e9a
{
Step s(m,0x406e9a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x24u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x406e9d
{
Step s(m,0x406e9d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x406e9e
{
Step s(m,0x406e9e,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x20u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x406ea1
{
Step s(m,0x406ea1,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x24u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x406ea4
{
Step s(m,0x406ea4,3);
return s.ret(4);
}
L406ea7:
// guest 0x406ea7
{
Step s(m,0x406ea7,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x24u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x406eaa
{
Step s(m,0x406eaa,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x406ead
{
Step s(m,0x406ead,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x20u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x406eb0
{
Step s(m,0x406eb0,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x24u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x406eb3
{
Step s(m,0x406eb3,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x406eb6
{
Step s(m,0x406eb6,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x24u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x406eb9
{
Step s(m,0x406eb9,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(8,4,bit_xor(s.reg(8,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x406ebb
{
Step s(m,0x406ebb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x406ebc
{
Step s(m,0x406ebc,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x20u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x406ebf
{
Step s(m,0x406ebf,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x24u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x406ec2
{
Step s(m,0x406ec2,3);
return s.ret(4);
}
}
Transfer fn_406ed0(Machine& m,u32 pc){
switch(pc){
case 0x406ed0:goto L406ed0;
default: throw Fault{Stop::unknown_pc,pc};
}
L406ed0:
// guest 0x406ed0
{
Step s(m,0x406ed0,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x406ed4
{
Step s(m,0x406ed4,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x406ed6
{
Step s(m,0x406ed6,4);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x406eda
{
Step s(m,0x406eda,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L406eea;
}
// guest 0x406edc
{
Step s(m,0x406edc,4);
s.put(16,4,s.reg(16,4));
s.retire();
}
L406ee0:
// guest 0x406ee0
{
Step s(m,0x406ee0,2);
s.put(0,4,s.reg(4,4));
s.retire();
}
// guest 0x406ee2
{
Step s(m,0x406ee2,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x406ee4
{
Step s(m,0x406ee4,4);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x406ee8
{
Step s(m,0x406ee8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L406ee0;
}
L406eea:
// guest 0x406eea
{
Step s(m,0x406eea,1);
return s.ret(0);
}
}
Transfer fn_407670(Machine& m,u32 pc){
switch(pc){
case 0x407670:goto L407670;
case 0x407691:goto L407691;
case 0x407714:goto L407714;
default: throw Fault{Stop::unknown_pc,pc};
}
L407670:
// guest 0x407670
{
Step s(m,0x407670,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x407671
{
Step s(m,0x407671,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x407675
{
Step s(m,0x407675,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x407676
{
Step s(m,0x407676,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x40767a
{
Step s(m,0x40767a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40767b
{
Step s(m,0x40767b,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x40767d
{
Step s(m,0x40767d,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x407680
{
Step s(m,0x407680,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(s.reg(24,4),t1,32));
s.set_flag(516,((s.reg(24,4)^t1^(s.reg(24,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t1,32));
[[maybe_unused]] const Word t4=sub(s.reg(24,4),t1,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x407682
{
Step s(m,0x407682,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4076ba;
}
// guest 0x407684
{
Step s(m,0x407684,2);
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
// guest 0x407686
{
Step s(m,0x407686,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4076ba;
}
// guest 0x407688
{
Step s(m,0x407688,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40768b
{
Step s(m,0x40768b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40768c
{
Step s(m,0x40768c,5);
return s.call(0x407670,0x629600,0x407691);
}
L407691:
// guest 0x407691
{
Step s(m,0x407691,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x407694
{
Step s(m,0x407694,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x407697
{
Step s(m,0x407697,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40769a
{
Step s(m,0x40769a,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x4076a1
{
Step s(m,0x4076a1,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4076a3
{
Step s(m,0x4076a3,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4076a6
{
Step s(m,0x4076a6,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4076a9
{
Step s(m,0x4076a9,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4076ac
{
Step s(m,0x4076ac,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x4076ae
{
Step s(m,0x4076ae,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4076b2
{
Step s(m,0x4076b2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4076b3
{
Step s(m,0x4076b3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4076b4
{
Step s(m,0x4076b4,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x4076b6
{
Step s(m,0x4076b6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4076b7
{
Step s(m,0x4076b7,3);
return s.ret(12);
}
L4076ba:
// guest 0x4076ba
{
Step s(m,0x4076ba,2);
[[maybe_unused]] const Word t0=s.reg(12,4);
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
// guest 0x4076bc
{
Step s(m,0x4076bc,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L407718;
}
// guest 0x4076be
{
Step s(m,0x4076be,2);
s.put(28,4,s.reg(28,4));
s.retire();
}
L4076c0:
// guest 0x4076c0
{
Step s(m,0x4076c0,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x4076c4
{
Step s(m,0x4076c4,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4076c6
{
Step s(m,0x4076c6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L407707;
}
// guest 0x4076c8
{
Step s(m,0x4076c8,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4076cb
{
Step s(m,0x4076cb,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x4076cf
{
Step s(m,0x4076cf,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4076ec;
}
// guest 0x4076d1
{
Step s(m,0x4076d1,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x4076d3
{
Step s(m,0x4076d3,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4076d5
{
Step s(m,0x4076d5,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x4076d9
{
Step s(m,0x4076d9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L407707;
}
// guest 0x4076db
{
Step s(m,0x4076db,2);
s.retire();
goto L4076e0;
}
L4076e0:
// guest 0x4076e0
{
Step s(m,0x4076e0,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x4076e2
{
Step s(m,0x4076e2,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4076e4
{
Step s(m,0x4076e4,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x4076e8
{
Step s(m,0x4076e8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4076e0;
}
// guest 0x4076ea
{
Step s(m,0x4076ea,2);
s.retire();
goto L407707;
}
L4076ec:
// guest 0x4076ec
{
Step s(m,0x4076ec,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4076ef
{
Step s(m,0x4076ef,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x4076f3
{
Step s(m,0x4076f3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L407705;
}
L4076f5:
// guest 0x4076f5
{
Step s(m,0x4076f5,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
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
// guest 0x4076f8
{
Step s(m,0x4076f8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L407705;
}
// guest 0x4076fa
{
Step s(m,0x4076fa,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x4076fc
{
Step s(m,0x4076fc,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4076ff
{
Step s(m,0x4076ff,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x407703
{
Step s(m,0x407703,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4076f5;
}
L407705:
// guest 0x407705
{
Step s(m,0x407705,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
L407707:
// guest 0x407707
{
Step s(m,0x407707,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x407708
{
Step s(m,0x407708,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x40770c
{
Step s(m,0x40770c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40770d
{
Step s(m,0x40770d,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x40770f
{
Step s(m,0x40770f,5);
return s.call(0x407670,0x4070f0,0x407714);
}
L407714:
// guest 0x407714
{
Step s(m,0x407714,2);
[[maybe_unused]] const Word t0=s.reg(12,4);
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
// guest 0x407716
{
Step s(m,0x407716,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4076c0;
}
L407718:
// guest 0x407718
{
Step s(m,0x407718,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40771c
{
Step s(m,0x40771c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x40771d
{
Step s(m,0x40771d,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x40771f
{
Step s(m,0x40771f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x407720
{
Step s(m,0x407720,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x407721
{
Step s(m,0x407721,3);
return s.ret(12);
}
}
Transfer fn_407b90(Machine& m,u32 pc){
switch(pc){
case 0x407b90:goto L407b90;
case 0x407ba7:goto L407ba7;
case 0x407bb0:goto L407bb0;
default: throw Fault{Stop::unknown_pc,pc};
}
L407b90:
// guest 0x407b90
{
Step s(m,0x407b90,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x407b91
{
Step s(m,0x407b91,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x407b92
{
Step s(m,0x407b92,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x407b94
{
Step s(m,0x407b94,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x407b97
{
Step s(m,0x407b97,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x407b99
{
Step s(m,0x407b99,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x407b9a
{
Step s(m,0x407b9a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x407b9b
{
Step s(m,0x407b9b,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x407b9f
{
Step s(m,0x407b9f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x407ba0
{
Step s(m,0x407ba0,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x407ba2
{
Step s(m,0x407ba2,5);
return s.call(0x407b90,0x407670,0x407ba7);
}
L407ba7:
// guest 0x407ba7
{
Step s(m,0x407ba7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x407baa
{
Step s(m,0x407baa,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x407bab
{
Step s(m,0x407bab,5);
return s.call(0x407b90,0x694fc6,0x407bb0);
}
L407bb0:
// guest 0x407bb0
{
Step s(m,0x407bb0,3);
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
// guest 0x407bb3
{
Step s(m,0x407bb3,2);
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
// guest 0x407bb5
{
Step s(m,0x407bb5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x407bb8
{
Step s(m,0x407bb8,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x407bbb
{
Step s(m,0x407bbb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x407bbc
{
Step s(m,0x407bbc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x407bbd
{
Step s(m,0x407bbd,1);
return s.ret(0);
}
}
Transfer fn_407ec0(Machine& m,u32 pc){
switch(pc){
case 0x407ec0:goto L407ec0;
case 0x407ed2:goto L407ed2;
case 0x407ed8:goto L407ed8;
default: throw Fault{Stop::unknown_pc,pc};
}
L407ec0:
// guest 0x407ec0
{
Step s(m,0x407ec0,6);
s.put(4,4,s.load(0xa53f2cu,4));
s.retire();
}
// guest 0x407ec6
{
Step s(m,0x407ec6,2);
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
// guest 0x407ec8
{
Step s(m,0x407ec8,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x407ec9
{
Step s(m,0x407ec9,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x407ecb
{
Step s(m,0x407ecb,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L407edb;
}
// guest 0x407ecd
{
Step s(m,0x407ecd,5);
return s.call(0x407ec0,0x407bc0,0x407ed2);
}
L407ed2:
// guest 0x407ed2
{
Step s(m,0x407ed2,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x407ed3
{
Step s(m,0x407ed3,5);
return s.call(0x407ec0,0x694fc6,0x407ed8);
}
L407ed8:
// guest 0x407ed8
{
Step s(m,0x407ed8,3);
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
L407edb:
// guest 0x407edb
{
Step s(m,0x407edb,10);
s.store(0xa53f2cu,4,0x0u);
s.retire();
}
// guest 0x407ee5
{
Step s(m,0x407ee5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x407ee6
{
Step s(m,0x407ee6,1);
return s.ret(0);
}
}
Transfer fn_407fa0(Machine& m,u32 pc){
switch(pc){
case 0x407fa0:goto L407fa0;
case 0x407fa8:goto L407fa8;
case 0x407fb5:goto L407fb5;
default: throw Fault{Stop::unknown_pc,pc};
}
L407fa0:
// guest 0x407fa0
{
Step s(m,0x407fa0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x407fa1
{
Step s(m,0x407fa1,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x407fa3
{
Step s(m,0x407fa3,5);
return s.call(0x407fa0,0x40dee0,0x407fa8);
}
L407fa8:
// guest 0x407fa8
{
Step s(m,0x407fa8,5);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,1);
[[maybe_unused]] const Word t4=bit_and(t3,0x1u,8);
s.set_flag(519,sless(t4,0x0u,8));
s.set_flag(518,equal(t4,0x0u,8));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,8);
[[maybe_unused]] const Word t8=popcount(t7,8);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x407fad
{
Step s(m,0x407fad,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L407fb8;
}
// guest 0x407faf
{
Step s(m,0x407faf,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x407fb0
{
Step s(m,0x407fb0,5);
return s.call(0x407fa0,0x694fc6,0x407fb5);
}
L407fb5:
// guest 0x407fb5
{
Step s(m,0x407fb5,3);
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
L407fb8:
// guest 0x407fb8
{
Step s(m,0x407fb8,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x407fba
{
Step s(m,0x407fba,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x407fbb
{
Step s(m,0x407fbb,3);
return s.ret(4);
}
}
Transfer fn_4083d0(Machine& m,u32 pc){
switch(pc){
case 0x4083d0:goto L4083d0;
case 0x4083f3:goto L4083f3;
default: throw Fault{Stop::unknown_pc,pc};
}
L4083d0:
// guest 0x4083d0
{
Step s(m,0x4083d0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4083d1
{
Step s(m,0x4083d1,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4083d5
{
Step s(m,0x4083d5,4);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(16,4),1,t0);
s.retire();
}
// guest 0x4083d9
{
Step s(m,0x4083d9,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4083dc
{
Step s(m,0x4083dc,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4083dd
{
Step s(m,0x4083dd,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4083e1
{
Step s(m,0x4083e1,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4083e2
{
Step s(m,0x4083e2,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4083e6
{
Step s(m,0x4083e6,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4083e7
{
Step s(m,0x4083e7,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4083eb
{
Step s(m,0x4083eb,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4083ec
{
Step s(m,0x4083ec,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4083ed
{
Step s(m,0x4083ed,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4083ee
{
Step s(m,0x4083ee,5);
return s.call(0x4083d0,0x407fc0,0x4083f3);
}
L4083f3:
// guest 0x4083f3
{
Step s(m,0x4083f3,3);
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
// guest 0x4083f6
{
Step s(m,0x4083f6,3);
return s.ret(12);
}
}
Transfer fn_408400(Machine& m,u32 pc){
switch(pc){
case 0x408400:goto L408400;
default: throw Fault{Stop::unknown_pc,pc};
}
L408400:
// guest 0x408400
{
Step s(m,0x408400,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x408401
{
Step s(m,0x408401,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x408405
{
Step s(m,0x408405,7);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40840c
{
Step s(m,0x40840c,6);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x408412
{
Step s(m,0x408412,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x408413
{
Step s(m,0x408413,3);
return s.ret(12);
}
}
Transfer fn_4085a0(Machine& m,u32 pc){
switch(pc){
case 0x4085a0:goto L4085a0;
case 0x4085e5:goto L4085e5;
case 0x408623:goto L408623;
case 0x408632:goto L408632;
case 0x408697:goto L408697;
case 0x4086ae:goto L4086ae;
case 0x4086c1:goto L4086c1;
case 0x4086dd:goto L4086dd;
case 0x4086e6:goto L4086e6;
case 0x4086f0:goto L4086f0;
case 0x4086f8:goto L4086f8;
case 0x40870f:goto L40870f;
default: throw Fault{Stop::unknown_pc,pc};
}
L4085a0:
// guest 0x4085a0
{
Step s(m,0x4085a0,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4085a1
{
Step s(m,0x4085a1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x4085a5
{
Step s(m,0x4085a5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4085a6
{
Step s(m,0x4085a6,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x4085a8
{
Step s(m,0x4085a8,2);
[[maybe_unused]] const Word t0=s.reg(20,4);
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
// guest 0x4085aa
{
Step s(m,0x4085aa,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L408714;
}
// guest 0x4085b0
{
Step s(m,0x4085b0,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4085b3
{
Step s(m,0x4085b3,2);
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
// guest 0x4085b5
{
Step s(m,0x4085b5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4085d1;
}
// guest 0x4085b7
{
Step s(m,0x4085b7,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4085ba
{
Step s(m,0x4085ba,2);
s.set_flag(512,less(s.reg(4,4),s.reg(0,4),32));
s.set_flag(516,((s.reg(4,4)^s.reg(0,4)^(s.reg(4,4)-s.reg(0,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),s.reg(0,4),32));
s.put(4,4,sub(s.reg(4,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4085bc
{
Step s(m,0x4085bc,5);
s.put(0,4,0x92492493u);
s.retire();
}
// guest 0x4085c1
{
Step s(m,0x4085c1,2);
[[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
[[maybe_unused]] const Word t1=sext(s.reg(4,4),32,64);
[[maybe_unused]] const Word t2=mul(t0,t1,64);
s.put(8,4,subpiece(t2,0x4u,32));
s.put(0,4,subpiece(t2,0x0u,32));
[[maybe_unused]] const Word t5=sext(s.reg(0,4),32,64);
s.set_flag(512,not_equal(t5,t2,64));
s.set_flag(523,s.flag(512));
s.invalidate(514);
s.invalidate(516);
s.invalidate(518);
s.invalidate(519);
s.retire();
}
// guest 0x4085c3
{
Step s(m,0x4085c3,2);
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
// guest 0x4085c5
{
Step s(m,0x4085c5,3);
[[maybe_unused]] const Word t0=bit_and(0x4u,0x1fu,32);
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
// guest 0x4085c8
{
Step s(m,0x4085c8,2);
s.put(4,4,s.reg(8,4));
s.retire();
}
// guest 0x4085ca
{
Step s(m,0x4085ca,3);
[[maybe_unused]] const Word t0=bit_and(0x1fu,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.put(4,4,shr(s.reg(4,4),t0,32));
[[maybe_unused]] const Word t3=equal(t0,0x0u,32);
[[maybe_unused]] const Word t4=sub(t0,0x1u,32);
[[maybe_unused]] const Word t5=shr(t1,t4,32);
[[maybe_unused]] const Word t6=bit_and(t5,0x1u,32);
[[maybe_unused]] const Word t7=not_equal(t6,0x0u,32);
[[maybe_unused]] const Word t8=t3;
[[maybe_unused]] const Word t9=mul(t8,s.flag(512),8);
[[maybe_unused]] const Word t10=bool_negate(t3);
[[maybe_unused]] const Word t11=t10;
[[maybe_unused]] const Word t12=mul(t11,t7,8);
s.set_flag(512,bit_or(t9,t12,8));
[[maybe_unused]] const Word t14=equal(t0,0x1u,32);
[[maybe_unused]] const Word t15=sless(t1,0x0u,32);
[[maybe_unused]] const Word t16=t14;
[[maybe_unused]] const Word t17=mul(t16,0x0u,8);
[[maybe_unused]] const Word t18=bool_negate(t14);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,t15,8);
s.set_flag(523,bit_or(t17,t20,8));
[[maybe_unused]] const Word t22=not_equal(t0,0x0u,32);
[[maybe_unused]] const Word t23=sless(s.reg(4,4),0x0u,32);
[[maybe_unused]] const Word t24=bool_negate(t22);
[[maybe_unused]] const Word t25=bit_and(t24,s.flag(519),8);
[[maybe_unused]] const Word t26=bit_and(t22,t23,8);
s.set_flag(519,bit_or(t25,t26,8));
[[maybe_unused]] const Word t28=equal(s.reg(4,4),0x0u,32);
[[maybe_unused]] const Word t29=bool_negate(t22);
[[maybe_unused]] const Word t30=bit_and(t29,s.flag(518),8);
[[maybe_unused]] const Word t31=bit_and(t22,t28,8);
s.set_flag(518,bit_or(t30,t31,8));
[[maybe_unused]] const Word t33=bit_and(s.reg(4,4),0xffu,32);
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
// guest 0x4085cd
{
Step s(m,0x4085cd,2);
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
// guest 0x4085cf
{
Step s(m,0x4085cf,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4085ec;
}
L4085d1:
// guest 0x4085d1
{
Step s(m,0x4085d1,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4085d4
{
Step s(m,0x4085d4,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4085d7
{
Step s(m,0x4085d7,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4085d8
{
Step s(m,0x4085d8,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4085d9
{
Step s(m,0x4085d9,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x4085dd
{
Step s(m,0x4085dd,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4085de
{
Step s(m,0x4085de,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4085e0
{
Step s(m,0x4085e0,5);
return s.call(0x4085a0,0x408450,0x4085e5);
}
L4085e5:
// guest 0x4085e5
{
Step s(m,0x4085e5,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x4085e7
{
Step s(m,0x4085e7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4085e8
{
Step s(m,0x4085e8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4085e9
{
Step s(m,0x4085e9,3);
return s.ret(4);
}
L4085ec:
// guest 0x4085ec
{
Step s(m,0x4085ec,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4085ed
{
Step s(m,0x4085ed,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4085ee
{
Step s(m,0x4085ee,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x4085f1
{
Step s(m,0x4085f1,2);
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
// guest 0x4085f3
{
Step s(m,0x4085f3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L4085f9;
}
// guest 0x4085f5
{
Step s(m,0x4085f5,2);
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
// guest 0x4085f7
{
Step s(m,0x4085f7,2);
s.retire();
goto L408611;
}
L4085f9:
// guest 0x4085f9
{
Step s(m,0x4085f9,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x4085fc
{
Step s(m,0x4085fc,2);
s.set_flag(512,less(s.reg(12,4),s.reg(28,4),32));
s.set_flag(516,((s.reg(12,4)^s.reg(28,4)^(s.reg(12,4)-s.reg(28,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(12,4),s.reg(28,4),32));
s.put(12,4,sub(s.reg(12,4),s.reg(28,4),32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x4085fe
{
Step s(m,0x4085fe,5);
s.put(0,4,0x92492493u);
s.retire();
}
// guest 0x408603
{
Step s(m,0x408603,2);
[[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
[[maybe_unused]] const Word t1=sext(s.reg(12,4),32,64);
[[maybe_unused]] const Word t2=mul(t0,t1,64);
s.put(8,4,subpiece(t2,0x4u,32));
s.put(0,4,subpiece(t2,0x0u,32));
[[maybe_unused]] const Word t5=sext(s.reg(0,4),32,64);
s.set_flag(512,not_equal(t5,t2,64));
s.set_flag(523,s.flag(512));
s.invalidate(514);
s.invalidate(516);
s.invalidate(518);
s.invalidate(519);
s.retire();
}
// guest 0x408605
{
Step s(m,0x408605,2);
s.set_flag(512,carry(s.reg(8,4),s.reg(12,4),32));
s.set_flag(516,((s.reg(8,4)^s.reg(12,4)^(s.reg(8,4)+s.reg(12,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(8,4),s.reg(12,4),32));
s.put(8,4,add(s.reg(8,4),s.reg(12,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x408607
{
Step s(m,0x408607,3);
[[maybe_unused]] const Word t0=bit_and(0x4u,0x1fu,32);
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
// guest 0x40860a
{
Step s(m,0x40860a,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x40860c
{
Step s(m,0x40860c,3);
[[maybe_unused]] const Word t0=bit_and(0x1fu,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.put(0,4,shr(s.reg(0,4),t0,32));
[[maybe_unused]] const Word t3=equal(t0,0x0u,32);
[[maybe_unused]] const Word t4=sub(t0,0x1u,32);
[[maybe_unused]] const Word t5=shr(t1,t4,32);
[[maybe_unused]] const Word t6=bit_and(t5,0x1u,32);
[[maybe_unused]] const Word t7=not_equal(t6,0x0u,32);
[[maybe_unused]] const Word t8=t3;
[[maybe_unused]] const Word t9=mul(t8,s.flag(512),8);
[[maybe_unused]] const Word t10=bool_negate(t3);
[[maybe_unused]] const Word t11=t10;
[[maybe_unused]] const Word t12=mul(t11,t7,8);
s.set_flag(512,bit_or(t9,t12,8));
[[maybe_unused]] const Word t14=equal(t0,0x1u,32);
[[maybe_unused]] const Word t15=sless(t1,0x0u,32);
[[maybe_unused]] const Word t16=t14;
[[maybe_unused]] const Word t17=mul(t16,0x0u,8);
[[maybe_unused]] const Word t18=bool_negate(t14);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,t15,8);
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
// guest 0x40860f
{
Step s(m,0x40860f,2);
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
L408611:
// guest 0x408611
{
Step s(m,0x408611,2);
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
// guest 0x408613
{
Step s(m,0x408613,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L40866c;
}
// guest 0x408615
{
Step s(m,0x408615,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x408618
{
Step s(m,0x408618,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x408619
{
Step s(m,0x408619,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40861a
{
Step s(m,0x40861a,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40861d
{
Step s(m,0x40861d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40861e
{
Step s(m,0x40861e,5);
return s.call(0x4085a0,0x409170,0x408623);
}
L408623:
// guest 0x408623
{
Step s(m,0x408623,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x408626
{
Step s(m,0x408626,3);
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
// guest 0x408629
{
Step s(m,0x408629,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40862a
{
Step s(m,0x40862a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40862b
{
Step s(m,0x40862b,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x40862d
{
Step s(m,0x40862d,5);
return s.call(0x4085a0,0x4033f0,0x408632);
}
L408632:
// guest 0x408632
{
Step s(m,0x408632,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x408635
{
Step s(m,0x408635,2);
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
// guest 0x408637
{
Step s(m,0x408637,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L408651;
}
// guest 0x408639
{
Step s(m,0x408639,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x40863c
{
Step s(m,0x40863c,2);
s.set_flag(512,less(s.reg(4,4),s.reg(0,4),32));
s.set_flag(516,((s.reg(4,4)^s.reg(0,4)^(s.reg(4,4)-s.reg(0,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),s.reg(0,4),32));
s.put(4,4,sub(s.reg(4,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x40863e
{
Step s(m,0x40863e,5);
s.put(0,4,0x92492493u);
s.retire();
}
// guest 0x408643
{
Step s(m,0x408643,2);
[[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
[[maybe_unused]] const Word t1=sext(s.reg(4,4),32,64);
[[maybe_unused]] const Word t2=mul(t0,t1,64);
s.put(8,4,subpiece(t2,0x4u,32));
s.put(0,4,subpiece(t2,0x0u,32));
[[maybe_unused]] const Word t5=sext(s.reg(0,4),32,64);
s.set_flag(512,not_equal(t5,t2,64));
s.set_flag(523,s.flag(512));
s.invalidate(514);
s.invalidate(516);
s.invalidate(518);
s.invalidate(519);
s.retire();
}
// guest 0x408645
{
Step s(m,0x408645,2);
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
// guest 0x408647
{
Step s(m,0x408647,3);
[[maybe_unused]] const Word t0=bit_and(0x4u,0x1fu,32);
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
// guest 0x40864a
{
Step s(m,0x40864a,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x40864c
{
Step s(m,0x40864c,3);
[[maybe_unused]] const Word t0=bit_and(0x1fu,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.put(0,4,shr(s.reg(0,4),t0,32));
[[maybe_unused]] const Word t3=equal(t0,0x0u,32);
[[maybe_unused]] const Word t4=sub(t0,0x1u,32);
[[maybe_unused]] const Word t5=shr(t1,t4,32);
[[maybe_unused]] const Word t6=bit_and(t5,0x1u,32);
[[maybe_unused]] const Word t7=not_equal(t6,0x0u,32);
[[maybe_unused]] const Word t8=t3;
[[maybe_unused]] const Word t9=mul(t8,s.flag(512),8);
[[maybe_unused]] const Word t10=bool_negate(t3);
[[maybe_unused]] const Word t11=t10;
[[maybe_unused]] const Word t12=mul(t11,t7,8);
s.set_flag(512,bit_or(t9,t12,8));
[[maybe_unused]] const Word t14=equal(t0,0x1u,32);
[[maybe_unused]] const Word t15=sless(t1,0x0u,32);
[[maybe_unused]] const Word t16=t14;
[[maybe_unused]] const Word t17=mul(t16,0x0u,8);
[[maybe_unused]] const Word t18=bool_negate(t14);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,t15,8);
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
// guest 0x40864f
{
Step s(m,0x40864f,2);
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
L408651:
// guest 0x408651
{
Step s(m,0x408651,7);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=add(0x0u,t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x408658
{
Step s(m,0x408658,2);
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
// guest 0x40865a
{
Step s(m,0x40865a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40865d
{
Step s(m,0x40865d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x40865e
{
Step s(m,0x40865e,3);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x408661
{
Step s(m,0x408661,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x408662
{
Step s(m,0x408662,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x408665
{
Step s(m,0x408665,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x408667
{
Step s(m,0x408667,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x408668
{
Step s(m,0x408668,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x408669
{
Step s(m,0x408669,3);
return s.ret(4);
}
L40866c:
// guest 0x40866c
{
Step s(m,0x40866c,2);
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
// guest 0x40866e
{
Step s(m,0x40866e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L408674;
}
// guest 0x408670
{
Step s(m,0x408670,2);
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
// guest 0x408672
{
Step s(m,0x408672,2);
s.retire();
goto L40868c;
}
L408674:
// guest 0x408674
{
Step s(m,0x408674,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x408677
{
Step s(m,0x408677,2);
s.set_flag(512,less(s.reg(12,4),s.reg(28,4),32));
s.set_flag(516,((s.reg(12,4)^s.reg(28,4)^(s.reg(12,4)-s.reg(28,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(12,4),s.reg(28,4),32));
s.put(12,4,sub(s.reg(12,4),s.reg(28,4),32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x408679
{
Step s(m,0x408679,5);
s.put(0,4,0x92492493u);
s.retire();
}
// guest 0x40867e
{
Step s(m,0x40867e,2);
[[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
[[maybe_unused]] const Word t1=sext(s.reg(12,4),32,64);
[[maybe_unused]] const Word t2=mul(t0,t1,64);
s.put(8,4,subpiece(t2,0x4u,32));
s.put(0,4,subpiece(t2,0x0u,32));
[[maybe_unused]] const Word t5=sext(s.reg(0,4),32,64);
s.set_flag(512,not_equal(t5,t2,64));
s.set_flag(523,s.flag(512));
s.invalidate(514);
s.invalidate(516);
s.invalidate(518);
s.invalidate(519);
s.retire();
}
// guest 0x408680
{
Step s(m,0x408680,2);
s.set_flag(512,carry(s.reg(8,4),s.reg(12,4),32));
s.set_flag(516,((s.reg(8,4)^s.reg(12,4)^(s.reg(8,4)+s.reg(12,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(8,4),s.reg(12,4),32));
s.put(8,4,add(s.reg(8,4),s.reg(12,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x408682
{
Step s(m,0x408682,3);
[[maybe_unused]] const Word t0=bit_and(0x4u,0x1fu,32);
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
// guest 0x408685
{
Step s(m,0x408685,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x408687
{
Step s(m,0x408687,3);
[[maybe_unused]] const Word t0=bit_and(0x1fu,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.put(0,4,shr(s.reg(0,4),t0,32));
[[maybe_unused]] const Word t3=equal(t0,0x0u,32);
[[maybe_unused]] const Word t4=sub(t0,0x1u,32);
[[maybe_unused]] const Word t5=shr(t1,t4,32);
[[maybe_unused]] const Word t6=bit_and(t5,0x1u,32);
[[maybe_unused]] const Word t7=not_equal(t6,0x0u,32);
[[maybe_unused]] const Word t8=t3;
[[maybe_unused]] const Word t9=mul(t8,s.flag(512),8);
[[maybe_unused]] const Word t10=bool_negate(t3);
[[maybe_unused]] const Word t11=t10;
[[maybe_unused]] const Word t12=mul(t11,t7,8);
s.set_flag(512,bit_or(t9,t12,8));
[[maybe_unused]] const Word t14=equal(t0,0x1u,32);
[[maybe_unused]] const Word t15=sless(t1,0x0u,32);
[[maybe_unused]] const Word t16=t14;
[[maybe_unused]] const Word t17=mul(t16,0x0u,8);
[[maybe_unused]] const Word t18=bool_negate(t14);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,t15,8);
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
// guest 0x40868a
{
Step s(m,0x40868a,2);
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
L40868c:
// guest 0x40868c
{
Step s(m,0x40868c,2);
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
// guest 0x40868e
{
Step s(m,0x40868e,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L4086cd;
}
// guest 0x408690
{
Step s(m,0x408690,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x408692
{
Step s(m,0x408692,5);
return s.call(0x4085a0,0x40d930,0x408697);
}
L408697:
// guest 0x408697
{
Step s(m,0x408697,7);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=add(0x0u,t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x40869e
{
Step s(m,0x40869e,2);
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
// guest 0x4086a0
{
Step s(m,0x4086a0,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4086a3
{
Step s(m,0x4086a3,3);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(12,4,t1);
s.retire();
}
// guest 0x4086a6
{
Step s(m,0x4086a6,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4086a7
{
Step s(m,0x4086a7,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4086a8
{
Step s(m,0x4086a8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4086a9
{
Step s(m,0x4086a9,5);
return s.call(0x4085a0,0x409170,0x4086ae);
}
L4086ae:
// guest 0x4086ae
{
Step s(m,0x4086ae,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4086b1
{
Step s(m,0x4086b1,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4086b4
{
Step s(m,0x4086b4,3);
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
// guest 0x4086b7
{
Step s(m,0x4086b7,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4086b8
{
Step s(m,0x4086b8,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4086b9
{
Step s(m,0x4086b9,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4086ba
{
Step s(m,0x4086ba,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4086bc
{
Step s(m,0x4086bc,5);
return s.call(0x4085a0,0x4083d0,0x4086c1);
}
L4086c1:
// guest 0x4086c1
{
Step s(m,0x4086c1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x4086c2
{
Step s(m,0x4086c2,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x4086c5
{
Step s(m,0x4086c5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x4086c6
{
Step s(m,0x4086c6,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x4086c8
{
Step s(m,0x4086c8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x4086c9
{
Step s(m,0x4086c9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x4086ca
{
Step s(m,0x4086ca,3);
return s.ret(4);
}
L4086cd:
// guest 0x4086cd
{
Step s(m,0x4086cd,2);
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
// guest 0x4086cf
{
Step s(m,0x4086cf,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L4086e9;
}
// guest 0x4086d1
{
Step s(m,0x4086d1,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4086d4
{
Step s(m,0x4086d4,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4086d5
{
Step s(m,0x4086d5,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4086d6
{
Step s(m,0x4086d6,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4086d8
{
Step s(m,0x4086d8,5);
return s.call(0x4085a0,0x4033f0,0x4086dd);
}
L4086dd:
// guest 0x4086dd
{
Step s(m,0x4086dd,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4086e0
{
Step s(m,0x4086e0,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4086e1
{
Step s(m,0x4086e1,5);
return s.call(0x4085a0,0x694fc6,0x4086e6);
}
L4086e6:
// guest 0x4086e6
{
Step s(m,0x4086e6,3);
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
L4086e9:
// guest 0x4086e9
{
Step s(m,0x4086e9,2);
s.put(4,4,s.reg(20,4));
s.retire();
}
// guest 0x4086eb
{
Step s(m,0x4086eb,5);
return s.call(0x4085a0,0x40d930,0x4086f0);
}
L4086f0:
// guest 0x4086f0
{
Step s(m,0x4086f0,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4086f1
{
Step s(m,0x4086f1,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x4086f3
{
Step s(m,0x4086f3,5);
return s.call(0x4085a0,0x401ec0,0x4086f8);
}
L4086f8:
// guest 0x4086f8
{
Step s(m,0x4086f8,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(0,1),s.reg(0,1),8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x4086fa
{
Step s(m,0x4086fa,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L408712;
}
// guest 0x4086fc
{
Step s(m,0x4086fc,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4086ff
{
Step s(m,0x4086ff,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x408702
{
Step s(m,0x408702,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x408705
{
Step s(m,0x408705,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x408706
{
Step s(m,0x408706,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x408707
{
Step s(m,0x408707,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x408708
{
Step s(m,0x408708,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x40870a
{
Step s(m,0x40870a,5);
return s.call(0x4085a0,0x4083d0,0x40870f);
}
L40870f:
// guest 0x40870f
{
Step s(m,0x40870f,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L408712:
// guest 0x408712
{
Step s(m,0x408712,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x408713
{
Step s(m,0x408713,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
L408714:
// guest 0x408714
{
Step s(m,0x408714,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x408716
{
Step s(m,0x408716,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x408717
{
Step s(m,0x408717,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x408718
{
Step s(m,0x408718,3);
return s.ret(4);
}
}
Transfer fn_408830(Machine& m,u32 pc){
switch(pc){
case 0x408830:goto L408830;
case 0x408838:goto L408838;
case 0x408845:goto L408845;
default: throw Fault{Stop::unknown_pc,pc};
}
L408830:
// guest 0x408830
{
Step s(m,0x408830,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x408831
{
Step s(m,0x408831,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x408833
{
Step s(m,0x408833,5);
return s.call(0x408830,0x4084c0,0x408838);
}
L408838:
// guest 0x408838
{
Step s(m,0x408838,5);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,1);
[[maybe_unused]] const Word t4=bit_and(t3,0x1u,8);
s.set_flag(519,sless(t4,0x0u,8));
s.set_flag(518,equal(t4,0x0u,8));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,8);
[[maybe_unused]] const Word t8=popcount(t7,8);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x40883d
{
Step s(m,0x40883d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L408848;
}
// guest 0x40883f
{
Step s(m,0x40883f,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x408840
{
Step s(m,0x408840,5);
return s.call(0x408830,0x694fc6,0x408845);
}
L408845:
// guest 0x408845
{
Step s(m,0x408845,3);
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
L408848:
// guest 0x408848
{
Step s(m,0x408848,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x40884a
{
Step s(m,0x40884a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x40884b
{
Step s(m,0x40884b,3);
return s.ret(4);
}
}
Transfer fn_409020(Machine& m,u32 pc){
switch(pc){
case 0x409020:goto L409020;
default: throw Fault{Stop::unknown_pc,pc};
}
L409020:
// guest 0x409020
{
Step s(m,0x409020,6);
[[maybe_unused]] const Word t0=0x8a705cu;
s.store(s.reg(4,4),4,t0);
s.retire();
}
// guest 0x409026
{
Step s(m,0x409026,1);
return s.ret(0);
}
}
Transfer fn_4095b0(Machine& m,u32 pc){
switch(pc){
case 0x4095b0:goto L4095b0;
case 0x4095d3:goto L4095d3;
default: throw Fault{Stop::unknown_pc,pc};
}
L4095b0:
// guest 0x4095b0
{
Step s(m,0x4095b0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4095b1
{
Step s(m,0x4095b1,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4095b5
{
Step s(m,0x4095b5,4);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(16,4),1,t0);
s.retire();
}
// guest 0x4095b9
{
Step s(m,0x4095b9,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4095bc
{
Step s(m,0x4095bc,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4095bd
{
Step s(m,0x4095bd,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4095c1
{
Step s(m,0x4095c1,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4095c2
{
Step s(m,0x4095c2,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4095c6
{
Step s(m,0x4095c6,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4095c7
{
Step s(m,0x4095c7,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4095cb
{
Step s(m,0x4095cb,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4095cc
{
Step s(m,0x4095cc,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4095cd
{
Step s(m,0x4095cd,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4095ce
{
Step s(m,0x4095ce,5);
return s.call(0x4095b0,0x4091a0,0x4095d3);
}
L4095d3:
// guest 0x4095d3
{
Step s(m,0x4095d3,3);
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
// guest 0x4095d6
{
Step s(m,0x4095d6,3);
return s.ret(12);
}
}
Transfer fn_4095e0(Machine& m,u32 pc){
switch(pc){
case 0x4095e0:goto L4095e0;
case 0x409603:goto L409603;
default: throw Fault{Stop::unknown_pc,pc};
}
L4095e0:
// guest 0x4095e0
{
Step s(m,0x4095e0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4095e1
{
Step s(m,0x4095e1,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4095e5
{
Step s(m,0x4095e5,4);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(16,4),1,t0);
s.retire();
}
// guest 0x4095e9
{
Step s(m,0x4095e9,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x4095ec
{
Step s(m,0x4095ec,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4095ed
{
Step s(m,0x4095ed,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x4095f1
{
Step s(m,0x4095f1,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4095f2
{
Step s(m,0x4095f2,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x4095f6
{
Step s(m,0x4095f6,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4095f7
{
Step s(m,0x4095f7,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x4095fb
{
Step s(m,0x4095fb,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4095fc
{
Step s(m,0x4095fc,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4095fd
{
Step s(m,0x4095fd,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x4095fe
{
Step s(m,0x4095fe,5);
return s.call(0x4095e0,0x409240,0x409603);
}
L409603:
// guest 0x409603
{
Step s(m,0x409603,3);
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
// guest 0x409606
{
Step s(m,0x409606,3);
return s.ret(12);
}
}
Transfer fn_409ac0(Machine& m,u32 pc){
switch(pc){
case 0x409ac0:goto L409ac0;
case 0x409b0e:goto L409b0e;
case 0x409b6e:goto L409b6e;
case 0x409b84:goto L409b84;
case 0x409b92:goto L409b92;
case 0x409ba3:goto L409ba3;
case 0x409bc2:goto L409bc2;
case 0x409c06:goto L409c06;
case 0x409c20:goto L409c20;
case 0x409c38:goto L409c38;
case 0x409c4e:goto L409c4e;
case 0x409c59:goto L409c59;
case 0x409c6b:goto L409c6b;
default: throw Fault{Stop::unknown_pc,pc};
}
L409ac0:
// guest 0x409ac0
{
Step s(m,0x409ac0,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x409ac4
{
Step s(m,0x409ac4,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409ac5
{
Step s(m,0x409ac5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409ac6
{
Step s(m,0x409ac6,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x409ac8
{
Step s(m,0x409ac8,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x409aca
{
Step s(m,0x409aca,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x409ace
{
Step s(m,0x409ace,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x409ad1
{
Step s(m,0x409ad1,2);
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
// guest 0x409ad3
{
Step s(m,0x409ad3,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409ad4
{
Step s(m,0x409ad4,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L409ada;
}
// guest 0x409ad6
{
Step s(m,0x409ad6,2);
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
// guest 0x409ad8
{
Step s(m,0x409ad8,2);
s.retire();
goto L409ae2;
}
L409ada:
// guest 0x409ada
{
Step s(m,0x409ada,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x409add
{
Step s(m,0x409add,2);
s.set_flag(512,less(s.reg(28,4),s.reg(4,4),32));
s.set_flag(516,((s.reg(28,4)^s.reg(4,4)^(s.reg(28,4)-s.reg(4,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),s.reg(4,4),32));
s.put(28,4,sub(s.reg(28,4),s.reg(4,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x409adf
{
Step s(m,0x409adf,3);
[[maybe_unused]] const Word t0=bit_and(0x2u,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.put(28,4,sar(s.reg(28,4),t0,32));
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
L409ae2:
// guest 0x409ae2
{
Step s(m,0x409ae2,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x409ae6
{
Step s(m,0x409ae6,2);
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
// guest 0x409ae8
{
Step s(m,0x409ae8,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L409c6f;
}
// guest 0x409aee
{
Step s(m,0x409aee,2);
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
// guest 0x409af0
{
Step s(m,0x409af0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L409af6;
}
// guest 0x409af2
{
Step s(m,0x409af2,2);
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
// guest 0x409af4
{
Step s(m,0x409af4,2);
s.retire();
goto L409afe;
}
L409af6:
// guest 0x409af6
{
Step s(m,0x409af6,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x409af9
{
Step s(m,0x409af9,2);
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
// guest 0x409afb
{
Step s(m,0x409afb,3);
[[maybe_unused]] const Word t0=bit_and(0x2u,0x1fu,32);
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
L409afe:
// guest 0x409afe
{
Step s(m,0x409afe,5);
s.put(8,4,0x3fffffffu);
s.retire();
}
// guest 0x409b03
{
Step s(m,0x409b03,2);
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
// guest 0x409b05
{
Step s(m,0x409b05,2);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.set_flag(512,less(s.reg(8,4),t0,32));
s.set_flag(516,((s.reg(8,4)^t0^(s.reg(8,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(8,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x409b07
{
Step s(m,0x409b07,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L409b0e;
}
// guest 0x409b09
{
Step s(m,0x409b09,5);
return s.call(0x409ac0,0x4090b0,0x409b0e);
}
L409b0e:
// guest 0x409b0e
{
Step s(m,0x409b0e,2);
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
// guest 0x409b10
{
Step s(m,0x409b10,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L409b16;
}
// guest 0x409b12
{
Step s(m,0x409b12,2);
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
// guest 0x409b14
{
Step s(m,0x409b14,2);
s.retire();
goto L409b1e;
}
L409b16:
// guest 0x409b16
{
Step s(m,0x409b16,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x409b19
{
Step s(m,0x409b19,2);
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
// guest 0x409b1b
{
Step s(m,0x409b1b,3);
[[maybe_unused]] const Word t0=bit_and(0x2u,0x1fu,32);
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
L409b1e:
// guest 0x409b1e
{
Step s(m,0x409b1e,2);
s.set_flag(512,carry(s.reg(0,4),s.reg(12,4),32));
s.set_flag(516,((s.reg(0,4)^s.reg(12,4)^(s.reg(0,4)+s.reg(12,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),s.reg(12,4),32));
s.put(0,4,add(s.reg(0,4),s.reg(12,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x409b20
{
Step s(m,0x409b20,2);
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
// guest 0x409b22
{
Step s(m,0x409b22,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409b23
{
Step s(m,0x409b23,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L409bdd;
}
// guest 0x409b29
{
Step s(m,0x409b29,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x409b2b
{
Step s(m,0x409b2b,2);
[[maybe_unused]] const Word t0=bit_and(s.reg(0,4),0x1u,32);
s.set_flag(512,not_equal(t0,0x0u,32));
s.set_flag(523,sless(s.reg(0,4),0x0u,32));
s.put(0,4,shr(s.reg(0,4),0x1u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t6=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.invalidate(512);
s.invalidate(516);
s.invalidate(523);
s.retire();
}
// guest 0x409b2d
{
Step s(m,0x409b2d,5);
s.put(8,4,0x3fffffffu);
s.retire();
}
// guest 0x409b32
{
Step s(m,0x409b32,2);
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
// guest 0x409b34
{
Step s(m,0x409b34,2);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.set_flag(512,less(s.reg(8,4),t0,32));
s.set_flag(516,((s.reg(8,4)^t0^(s.reg(8,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(8,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x409b36
{
Step s(m,0x409b36,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L409b3c;
}
// guest 0x409b38
{
Step s(m,0x409b38,2);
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
// guest 0x409b3a
{
Step s(m,0x409b3a,2);
s.retire();
goto L409b3e;
}
L409b3c:
// guest 0x409b3c
{
Step s(m,0x409b3c,2);
s.set_flag(512,carry(s.reg(28,4),s.reg(0,4),32));
s.set_flag(516,((s.reg(28,4)^s.reg(0,4)^(s.reg(28,4)+s.reg(0,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(28,4),s.reg(0,4),32));
s.put(28,4,add(s.reg(28,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L409b3e:
// guest 0x409b3e
{
Step s(m,0x409b3e,2);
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
// guest 0x409b40
{
Step s(m,0x409b40,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L409b46;
}
// guest 0x409b42
{
Step s(m,0x409b42,2);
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
// guest 0x409b44
{
Step s(m,0x409b44,2);
s.retire();
goto L409b4e;
}
L409b46:
// guest 0x409b46
{
Step s(m,0x409b46,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x409b49
{
Step s(m,0x409b49,2);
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
// guest 0x409b4b
{
Step s(m,0x409b4b,3);
[[maybe_unused]] const Word t0=bit_and(0x2u,0x1fu,32);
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
L409b4e:
// guest 0x409b4e
{
Step s(m,0x409b4e,2);
s.set_flag(512,carry(s.reg(0,4),s.reg(12,4),32));
s.set_flag(516,((s.reg(0,4)^s.reg(12,4)^(s.reg(0,4)+s.reg(12,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),s.reg(12,4),32));
s.put(0,4,add(s.reg(0,4),s.reg(12,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x409b50
{
Step s(m,0x409b50,2);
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
// guest 0x409b52
{
Step s(m,0x409b52,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L409b66;
}
// guest 0x409b54
{
Step s(m,0x409b54,2);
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
// guest 0x409b56
{
Step s(m,0x409b56,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L409b5c;
}
// guest 0x409b58
{
Step s(m,0x409b58,2);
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
// guest 0x409b5a
{
Step s(m,0x409b5a,2);
s.retire();
goto L409b64;
}
L409b5c:
// guest 0x409b5c
{
Step s(m,0x409b5c,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x409b5f
{
Step s(m,0x409b5f,2);
s.set_flag(512,less(s.reg(28,4),s.reg(4,4),32));
s.set_flag(516,((s.reg(28,4)^s.reg(4,4)^(s.reg(28,4)-s.reg(4,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),s.reg(4,4),32));
s.put(28,4,sub(s.reg(28,4),s.reg(4,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x409b61
{
Step s(m,0x409b61,3);
[[maybe_unused]] const Word t0=bit_and(0x2u,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.put(28,4,sar(s.reg(28,4),t0,32));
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
L409b64:
// guest 0x409b64
{
Step s(m,0x409b64,2);
s.set_flag(512,carry(s.reg(28,4),s.reg(12,4),32));
s.set_flag(516,((s.reg(28,4)^s.reg(12,4)^(s.reg(28,4)+s.reg(12,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(28,4),s.reg(12,4),32));
s.put(28,4,add(s.reg(28,4),s.reg(12,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L409b66:
// guest 0x409b66
{
Step s(m,0x409b66,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409b68
{
Step s(m,0x409b68,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409b69
{
Step s(m,0x409b69,5);
return s.call(0x409ac0,0x7b2480,0x409b6e);
}
L409b6e:
// guest 0x409b6e
{
Step s(m,0x409b6e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x409b71
{
Step s(m,0x409b71,3);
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
// guest 0x409b74
{
Step s(m,0x409b74,2);
s.put(20,4,s.reg(0,4));
s.retire();
}
// guest 0x409b76
{
Step s(m,0x409b76,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x409b7a
{
Step s(m,0x409b7a,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409b7b
{
Step s(m,0x409b7b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409b7c
{
Step s(m,0x409b7c,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409b7d
{
Step s(m,0x409b7d,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x409b7f
{
Step s(m,0x409b7f,5);
return s.call(0x409ac0,0x7b2800,0x409b84);
}
L409b84:
// guest 0x409b84
{
Step s(m,0x409b84,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x409b88
{
Step s(m,0x409b88,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409b89
{
Step s(m,0x409b89,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409b8a
{
Step s(m,0x409b8a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409b8b
{
Step s(m,0x409b8b,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x409b8d
{
Step s(m,0x409b8d,5);
return s.call(0x409ac0,0x669e20,0x409b92);
}
L409b92:
// guest 0x409b92
{
Step s(m,0x409b92,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x409b96
{
Step s(m,0x409b96,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409b97
{
Step s(m,0x409b97,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x409b9a
{
Step s(m,0x409b9a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409b9b
{
Step s(m,0x409b9b,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409b9c
{
Step s(m,0x409b9c,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x409b9e
{
Step s(m,0x409b9e,5);
return s.call(0x409ac0,0x7b2800,0x409ba3);
}
L409ba3:
// guest 0x409ba3
{
Step s(m,0x409ba3,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x409ba6
{
Step s(m,0x409ba6,2);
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
// guest 0x409ba8
{
Step s(m,0x409ba8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L409bae;
}
// guest 0x409baa
{
Step s(m,0x409baa,2);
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
// guest 0x409bac
{
Step s(m,0x409bac,2);
s.retire();
goto L409bb6;
}
L409bae:
// guest 0x409bae
{
Step s(m,0x409bae,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x409bb1
{
Step s(m,0x409bb1,2);
s.set_flag(512,less(s.reg(4,4),s.reg(0,4),32));
s.set_flag(516,((s.reg(4,4)^s.reg(0,4)^(s.reg(4,4)-s.reg(0,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),s.reg(0,4),32));
s.put(4,4,sub(s.reg(4,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x409bb3
{
Step s(m,0x409bb3,3);
[[maybe_unused]] const Word t0=bit_and(0x2u,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.put(4,4,sar(s.reg(4,4),t0,32));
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
[[maybe_unused]] const Word t22=sless(s.reg(4,4),0x0u,32);
[[maybe_unused]] const Word t23=bool_negate(t21);
[[maybe_unused]] const Word t24=bit_and(t23,s.flag(519),8);
[[maybe_unused]] const Word t25=bit_and(t21,t22,8);
s.set_flag(519,bit_or(t24,t25,8));
[[maybe_unused]] const Word t27=equal(s.reg(4,4),0x0u,32);
[[maybe_unused]] const Word t28=bool_negate(t21);
[[maybe_unused]] const Word t29=bit_and(t28,s.flag(518),8);
[[maybe_unused]] const Word t30=bit_and(t21,t27,8);
s.set_flag(518,bit_or(t29,t30,8));
[[maybe_unused]] const Word t32=bit_and(s.reg(4,4),0xffu,32);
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
L409bb6:
// guest 0x409bb6
{
Step s(m,0x409bb6,2);
s.set_flag(512,carry(s.reg(12,4),s.reg(4,4),32));
s.set_flag(516,((s.reg(12,4)^s.reg(4,4)^(s.reg(12,4)+s.reg(4,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(12,4),s.reg(4,4),32));
s.put(12,4,add(s.reg(12,4),s.reg(4,4),32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x409bb8
{
Step s(m,0x409bb8,2);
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
// guest 0x409bba
{
Step s(m,0x409bba,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L409bc5;
}
// guest 0x409bbc
{
Step s(m,0x409bbc,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409bbd
{
Step s(m,0x409bbd,5);
return s.call(0x409ac0,0x694fc6,0x409bc2);
}
L409bc2:
// guest 0x409bc2
{
Step s(m,0x409bc2,3);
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
L409bc5:
// guest 0x409bc5
{
Step s(m,0x409bc5,4);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x409bc9
{
Step s(m,0x409bc9,4);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x409bcd
{
Step s(m,0x409bcd,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x409bd0
{
Step s(m,0x409bd0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x409bd1
{
Step s(m,0x409bd1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x409bd2
{
Step s(m,0x409bd2,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x409bd5
{
Step s(m,0x409bd5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x409bd8
{
Step s(m,0x409bd8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x409bd9
{
Step s(m,0x409bd9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x409bda
{
Step s(m,0x409bda,3);
return s.ret(12);
}
L409bdd:
// guest 0x409bdd
{
Step s(m,0x409bdd,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x409be0
{
Step s(m,0x409be0,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x409be4
{
Step s(m,0x409be4,2);
s.put(4,4,s.reg(20,4));
s.retire();
}
// guest 0x409be6
{
Step s(m,0x409be6,2);
s.set_flag(512,less(s.reg(4,4),s.reg(28,4),32));
s.set_flag(516,((s.reg(4,4)^s.reg(28,4)^(s.reg(4,4)-s.reg(28,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),s.reg(28,4),32));
s.put(4,4,sub(s.reg(4,4),s.reg(28,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x409be8
{
Step s(m,0x409be8,3);
[[maybe_unused]] const Word t0=bit_and(0x2u,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.put(4,4,sar(s.reg(4,4),t0,32));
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
[[maybe_unused]] const Word t22=sless(s.reg(4,4),0x0u,32);
[[maybe_unused]] const Word t23=bool_negate(t21);
[[maybe_unused]] const Word t24=bit_and(t23,s.flag(519),8);
[[maybe_unused]] const Word t25=bit_and(t21,t22,8);
s.set_flag(519,bit_or(t24,t25,8));
[[maybe_unused]] const Word t27=equal(s.reg(4,4),0x0u,32);
[[maybe_unused]] const Word t28=bool_negate(t21);
[[maybe_unused]] const Word t29=bit_and(t28,s.flag(518),8);
[[maybe_unused]] const Word t30=bit_and(t21,t27,8);
s.set_flag(518,bit_or(t29,t30,8));
[[maybe_unused]] const Word t32=bit_and(s.reg(4,4),0xffu,32);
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
// guest 0x409beb
{
Step s(m,0x409beb,7);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=add(0x0u,t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x409bf2
{
Step s(m,0x409bf2,2);
[[maybe_unused]] const Word t0=s.reg(12,4);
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
// guest 0x409bf4
{
Step s(m,0x409bf4,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x409bf8
{
Step s(m,0x409bf8,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x409bfa
{
Step s(m,0x409bfa,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L409c42;
}
// guest 0x409bfc
{
Step s(m,0x409bfc,2);
s.set_flag(512,carry(s.reg(0,4),s.reg(28,4),32));
s.set_flag(516,((s.reg(0,4)^s.reg(28,4)^(s.reg(0,4)+s.reg(28,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),s.reg(28,4),32));
s.put(0,4,add(s.reg(0,4),s.reg(28,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x409bfe
{
Step s(m,0x409bfe,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409bff
{
Step s(m,0x409bff,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409c00
{
Step s(m,0x409c00,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409c01
{
Step s(m,0x409c01,5);
return s.call(0x409ac0,0x7b2800,0x409c06);
}
L409c06:
// guest 0x409c06
{
Step s(m,0x409c06,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x409c09
{
Step s(m,0x409c09,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x409c0b
{
Step s(m,0x409c0b,2);
s.set_flag(512,less(s.reg(4,4),s.reg(28,4),32));
s.set_flag(516,((s.reg(4,4)^s.reg(28,4)^(s.reg(4,4)-s.reg(28,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),s.reg(28,4),32));
s.put(4,4,sub(s.reg(4,4),s.reg(28,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x409c0d
{
Step s(m,0x409c0d,3);
[[maybe_unused]] const Word t0=bit_and(0x2u,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.put(4,4,sar(s.reg(4,4),t0,32));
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
[[maybe_unused]] const Word t22=sless(s.reg(4,4),0x0u,32);
[[maybe_unused]] const Word t23=bool_negate(t21);
[[maybe_unused]] const Word t24=bit_and(t23,s.flag(519),8);
[[maybe_unused]] const Word t25=bit_and(t21,t22,8);
s.set_flag(519,bit_or(t24,t25,8));
[[maybe_unused]] const Word t27=equal(s.reg(4,4),0x0u,32);
[[maybe_unused]] const Word t28=bool_negate(t21);
[[maybe_unused]] const Word t29=bit_and(t28,s.flag(518),8);
[[maybe_unused]] const Word t30=bit_and(t21,t27,8);
s.set_flag(518,bit_or(t29,t30,8));
[[maybe_unused]] const Word t32=bit_and(s.reg(4,4),0xffu,32);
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
// guest 0x409c10
{
Step s(m,0x409c10,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x409c14
{
Step s(m,0x409c14,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409c15
{
Step s(m,0x409c15,2);
s.set_flag(512,less(s.reg(12,4),s.reg(4,4),32));
s.set_flag(516,((s.reg(12,4)^s.reg(4,4)^(s.reg(12,4)-s.reg(4,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(12,4),s.reg(4,4),32));
s.put(12,4,sub(s.reg(12,4),s.reg(4,4),32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x409c17
{
Step s(m,0x409c17,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409c18
{
Step s(m,0x409c18,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409c19
{
Step s(m,0x409c19,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x409c1b
{
Step s(m,0x409c1b,5);
return s.call(0x409ac0,0x669e20,0x409c20);
}
L409c20:
// guest 0x409c20
{
Step s(m,0x409c20,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x409c24
{
Step s(m,0x409c24,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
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
// guest 0x409c27
{
Step s(m,0x409c27,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x409c2a
{
Step s(m,0x409c2a,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x409c2e
{
Step s(m,0x409c2e,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409c2f
{
Step s(m,0x409c2f,2);
s.set_flag(512,less(s.reg(24,4),s.reg(0,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(0,4)^(s.reg(24,4)-s.reg(0,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),s.reg(0,4),32));
s.put(24,4,sub(s.reg(24,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x409c31
{
Step s(m,0x409c31,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409c32
{
Step s(m,0x409c32,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409c33
{
Step s(m,0x409c33,5);
return s.call(0x409ac0,0x4b3770,0x409c38);
}
L409c38:
// guest 0x409c38
{
Step s(m,0x409c38,3);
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
// guest 0x409c3b
{
Step s(m,0x409c3b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x409c3c
{
Step s(m,0x409c3c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x409c3d
{
Step s(m,0x409c3d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x409c3e
{
Step s(m,0x409c3e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x409c3f
{
Step s(m,0x409c3f,3);
return s.ret(12);
}
L409c42:
// guest 0x409c42
{
Step s(m,0x409c42,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409c43
{
Step s(m,0x409c43,2);
s.put(12,4,s.reg(20,4));
s.retire();
}
// guest 0x409c45
{
Step s(m,0x409c45,2);
s.set_flag(512,less(s.reg(12,4),s.reg(0,4),32));
s.set_flag(516,((s.reg(12,4)^s.reg(0,4)^(s.reg(12,4)-s.reg(0,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(12,4),s.reg(0,4),32));
s.put(12,4,sub(s.reg(12,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x409c47
{
Step s(m,0x409c47,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409c48
{
Step s(m,0x409c48,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409c49
{
Step s(m,0x409c49,5);
return s.call(0x409ac0,0x7b2800,0x409c4e);
}
L409c4e:
// guest 0x409c4e
{
Step s(m,0x409c4e,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409c4f
{
Step s(m,0x409c4f,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409c50
{
Step s(m,0x409c50,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409c51
{
Step s(m,0x409c51,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x409c54
{
Step s(m,0x409c54,5);
return s.call(0x409ac0,0x50aaa0,0x409c59);
}
L409c59:
// guest 0x409c59
{
Step s(m,0x409c59,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x409c5d
{
Step s(m,0x409c5d,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x409c61
{
Step s(m,0x409c61,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409c62
{
Step s(m,0x409c62,2);
s.set_flag(512,carry(s.reg(4,4),s.reg(28,4),32));
s.set_flag(516,((s.reg(4,4)^s.reg(28,4)^(s.reg(4,4)+s.reg(28,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(4,4),s.reg(28,4),32));
s.put(4,4,add(s.reg(4,4),s.reg(28,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x409c64
{
Step s(m,0x409c64,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409c65
{
Step s(m,0x409c65,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409c66
{
Step s(m,0x409c66,5);
return s.call(0x409ac0,0x4b3770,0x409c6b);
}
L409c6b:
// guest 0x409c6b
{
Step s(m,0x409c6b,3);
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
// guest 0x409c6e
{
Step s(m,0x409c6e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
L409c6f:
// guest 0x409c6f
{
Step s(m,0x409c6f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x409c70
{
Step s(m,0x409c70,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x409c71
{
Step s(m,0x409c71,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x409c72
{
Step s(m,0x409c72,3);
return s.ret(12);
}
}
Transfer fn_409cc0(Machine& m,u32 pc){
switch(pc){
case 0x409cc0:goto L409cc0;
case 0x409cc8:goto L409cc8;
case 0x409cd5:goto L409cd5;
default: throw Fault{Stop::unknown_pc,pc};
}
L409cc0:
// guest 0x409cc0
{
Step s(m,0x409cc0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409cc1
{
Step s(m,0x409cc1,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x409cc3
{
Step s(m,0x409cc3,5);
return s.call(0x409cc0,0x409a40,0x409cc8);
}
L409cc8:
// guest 0x409cc8
{
Step s(m,0x409cc8,5);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,1);
[[maybe_unused]] const Word t4=bit_and(t3,0x1u,8);
s.set_flag(519,sless(t4,0x0u,8));
s.set_flag(518,equal(t4,0x0u,8));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,8);
[[maybe_unused]] const Word t8=popcount(t7,8);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x409ccd
{
Step s(m,0x409ccd,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L409cd8;
}
// guest 0x409ccf
{
Step s(m,0x409ccf,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409cd0
{
Step s(m,0x409cd0,5);
return s.call(0x409cc0,0x694fc6,0x409cd5);
}
L409cd5:
// guest 0x409cd5
{
Step s(m,0x409cd5,3);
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
L409cd8:
// guest 0x409cd8
{
Step s(m,0x409cd8,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x409cda
{
Step s(m,0x409cda,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x409cdb
{
Step s(m,0x409cdb,3);
return s.ret(4);
}
}
Transfer fn_409ea0(Machine& m,u32 pc){
switch(pc){
case 0x409ea0:goto L409ea0;
case 0x409ee9:goto L409ee9;
default: throw Fault{Stop::unknown_pc,pc};
}
L409ea0:
// guest 0x409ea0
{
Step s(m,0x409ea0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409ea1
{
Step s(m,0x409ea1,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x409ea4
{
Step s(m,0x409ea4,2);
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
// guest 0x409ea6
{
Step s(m,0x409ea6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L409eac;
}
// guest 0x409ea8
{
Step s(m,0x409ea8,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(8,4,bit_xor(s.reg(8,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x409eaa
{
Step s(m,0x409eaa,2);
s.retire();
goto L409eb4;
}
L409eac:
// guest 0x409eac
{
Step s(m,0x409eac,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x409eaf
{
Step s(m,0x409eaf,2);
s.set_flag(512,less(s.reg(8,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(8,4)^s.reg(24,4)^(s.reg(8,4)-s.reg(24,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),s.reg(24,4),32));
s.put(8,4,sub(s.reg(8,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x409eb1
{
Step s(m,0x409eb1,3);
[[maybe_unused]] const Word t0=bit_and(0x2u,0x1fu,32);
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
L409eb4:
// guest 0x409eb4
{
Step s(m,0x409eb4,2);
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
// guest 0x409eb6
{
Step s(m,0x409eb6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L409ed9;
}
// guest 0x409eb8
{
Step s(m,0x409eb8,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x409ebb
{
Step s(m,0x409ebb,2);
s.set_flag(512,less(s.reg(0,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(0,4)^s.reg(24,4)^(s.reg(0,4)-s.reg(24,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),s.reg(24,4),32));
s.put(0,4,sub(s.reg(0,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x409ebd
{
Step s(m,0x409ebd,3);
[[maybe_unused]] const Word t0=bit_and(0x2u,0x1fu,32);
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
// guest 0x409ec0
{
Step s(m,0x409ec0,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(s.reg(8,4),t0,32));
s.set_flag(516,((s.reg(8,4)^t0^(s.reg(8,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(8,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x409ec2
{
Step s(m,0x409ec2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L409ed9;
}
// guest 0x409ec4
{
Step s(m,0x409ec4,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x409ec7
{
Step s(m,0x409ec7,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x409ecb
{
Step s(m,0x409ecb,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x409ecd
{
Step s(m,0x409ecd,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x409ecf
{
Step s(m,0x409ecf,3);
s.set_flag(512,carry(s.reg(0,4),0x4u,32));
s.set_flag(516,((s.reg(0,4)^0x4u^(s.reg(0,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0x4u,32));
s.put(0,4,add(s.reg(0,4),0x4u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x409ed2
{
Step s(m,0x409ed2,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x409ed5
{
Step s(m,0x409ed5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x409ed6
{
Step s(m,0x409ed6,3);
return s.ret(4);
}
L409ed9:
// guest 0x409ed9
{
Step s(m,0x409ed9,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x409edd
{
Step s(m,0x409edd,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x409ee0
{
Step s(m,0x409ee0,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409ee1
{
Step s(m,0x409ee1,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409ee3
{
Step s(m,0x409ee3,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409ee4
{
Step s(m,0x409ee4,5);
return s.call(0x409ea0,0x409ac0,0x409ee9);
}
L409ee9:
// guest 0x409ee9
{
Step s(m,0x409ee9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x409eea
{
Step s(m,0x409eea,3);
return s.ret(4);
}
}
Transfer fn_409f70(Machine& m,u32 pc){
switch(pc){
case 0x409f70:goto L409f70;
case 0x409f97:goto L409f97;
case 0x409fae:goto L409fae;
default: throw Fault{Stop::unknown_pc,pc};
}
L409f70:
// guest 0x409f70
{
Step s(m,0x409f70,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409f71
{
Step s(m,0x409f71,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x409f73
{
Step s(m,0x409f73,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x409f76
{
Step s(m,0x409f76,2);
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
// guest 0x409f78
{
Step s(m,0x409f78,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x409f7b
{
Step s(m,0x409f7b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L409f8d;
}
// guest 0x409f7d
{
Step s(m,0x409f7d,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x409f80
{
Step s(m,0x409f80,2);
s.set_flag(512,less(s.reg(0,4),s.reg(8,4),32));
s.set_flag(516,((s.reg(0,4)^s.reg(8,4)^(s.reg(0,4)-s.reg(8,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),s.reg(8,4),32));
s.put(0,4,sub(s.reg(0,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x409f82
{
Step s(m,0x409f82,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x409f86
{
Step s(m,0x409f86,3);
[[maybe_unused]] const Word t0=bit_and(0x2u,0x1fu,32);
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
// guest 0x409f89
{
Step s(m,0x409f89,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.set_flag(512,less(s.reg(8,4),t0,32));
s.set_flag(516,((s.reg(8,4)^t0^(s.reg(8,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(8,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x409f8b
{
Step s(m,0x409f8b,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L409f9b;
}
L409f8d:
// guest 0x409f8d
{
Step s(m,0x409f8d,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x409f91
{
Step s(m,0x409f91,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409f92
{
Step s(m,0x409f92,5);
return s.call(0x409f70,0x409ea0,0x409f97);
}
L409f97:
// guest 0x409f97
{
Step s(m,0x409f97,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x409f98
{
Step s(m,0x409f98,3);
return s.ret(8);
}
L409f9b:
// guest 0x409f9b
{
Step s(m,0x409f9b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x409f9e
{
Step s(m,0x409f9e,3);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x409fa1
{
Step s(m,0x409fa1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x409fa5
{
Step s(m,0x409fa5,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409fa6
{
Step s(m,0x409fa6,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409fa8
{
Step s(m,0x409fa8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x409fa9
{
Step s(m,0x409fa9,5);
return s.call(0x409f70,0x409ac0,0x409fae);
}
L409fae:
// guest 0x409fae
{
Step s(m,0x409fae,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x409faf
{
Step s(m,0x409faf,3);
return s.ret(8);
}
}
Transfer fn_40a360(Machine& m,u32 pc){
switch(pc){
case 0x40a360:goto L40a360;
case 0x40a3a8:goto L40a3a8;
case 0x40a3c9:goto L40a3c9;
default: throw Fault{Stop::unknown_pc,pc};
}
L40a360:
// guest 0x40a360
{
Step s(m,0x40a360,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40a361
{
Step s(m,0x40a361,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40a362
{
Step s(m,0x40a362,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x40a364
{
Step s(m,0x40a364,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x40a367
{
Step s(m,0x40a367,2);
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
// guest 0x40a369
{
Step s(m,0x40a369,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40a36f;
}
// guest 0x40a36b
{
Step s(m,0x40a36b,2);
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
// guest 0x40a36d
{
Step s(m,0x40a36d,2);
s.retire();
goto L40a377;
}
L40a36f:
// guest 0x40a36f
{
Step s(m,0x40a36f,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x40a372
{
Step s(m,0x40a372,2);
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
// guest 0x40a374
{
Step s(m,0x40a374,3);
[[maybe_unused]] const Word t0=bit_and(0x2u,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.put(4,4,sar(s.reg(4,4),t0,32));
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
[[maybe_unused]] const Word t22=sless(s.reg(4,4),0x0u,32);
[[maybe_unused]] const Word t23=bool_negate(t21);
[[maybe_unused]] const Word t24=bit_and(t23,s.flag(519),8);
[[maybe_unused]] const Word t25=bit_and(t21,t22,8);
s.set_flag(519,bit_or(t24,t25,8));
[[maybe_unused]] const Word t27=equal(s.reg(4,4),0x0u,32);
[[maybe_unused]] const Word t28=bool_negate(t21);
[[maybe_unused]] const Word t29=bit_and(t28,s.flag(518),8);
[[maybe_unused]] const Word t30=bit_and(t21,t27,8);
s.set_flag(518,bit_or(t29,t30,8));
[[maybe_unused]] const Word t32=bit_and(s.reg(4,4),0xffu,32);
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
L40a377:
// guest 0x40a377
{
Step s(m,0x40a377,2);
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
// guest 0x40a379
{
Step s(m,0x40a379,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40a3b7;
}
// guest 0x40a37b
{
Step s(m,0x40a37b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40a37e
{
Step s(m,0x40a37e,2);
s.set_flag(512,less(s.reg(0,4),s.reg(8,4),32));
s.set_flag(516,((s.reg(0,4)^s.reg(8,4)^(s.reg(0,4)-s.reg(8,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),s.reg(8,4),32));
s.put(0,4,sub(s.reg(0,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x40a380
{
Step s(m,0x40a380,3);
[[maybe_unused]] const Word t0=bit_and(0x2u,0x1fu,32);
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
// guest 0x40a383
{
Step s(m,0x40a383,2);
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
// guest 0x40a385
{
Step s(m,0x40a385,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40a3b7;
}
// guest 0x40a387
{
Step s(m,0x40a387,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x40a38b
{
Step s(m,0x40a38b,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x40a38f
{
Step s(m,0x40a38f,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40a390
{
Step s(m,0x40a390,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x40a393
{
Step s(m,0x40a393,5);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x40a398
{
Step s(m,0x40a398,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40a39c
{
Step s(m,0x40a39c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40a39d
{
Step s(m,0x40a39d,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40a39e
{
Step s(m,0x40a39e,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40a39f
{
Step s(m,0x40a39f,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40a3a0
{
Step s(m,0x40a3a0,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40a3a2
{
Step s(m,0x40a3a2,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40a3a3
{
Step s(m,0x40a3a3,5);
return s.call(0x40a360,0x4c5ca0,0x40a3a8);
}
L40a3a8:
// guest 0x40a3a8
{
Step s(m,0x40a3a8,3);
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
// guest 0x40a3ab
{
Step s(m,0x40a3ab,3);
s.set_flag(512,carry(s.reg(28,4),0x4u,32));
s.set_flag(516,((s.reg(28,4)^0x4u^(s.reg(28,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(28,4),0x4u,32));
s.put(28,4,add(s.reg(28,4),0x4u,32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x40a3ae
{
Step s(m,0x40a3ae,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40a3b1
{
Step s(m,0x40a3b1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x40a3b2
{
Step s(m,0x40a3b2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x40a3b3
{
Step s(m,0x40a3b3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x40a3b4
{
Step s(m,0x40a3b4,3);
return s.ret(4);
}
L40a3b7:
// guest 0x40a3b7
{
Step s(m,0x40a3b7,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x40a3bb
{
Step s(m,0x40a3bb,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40a3be
{
Step s(m,0x40a3be,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40a3bf
{
Step s(m,0x40a3bf,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40a3c1
{
Step s(m,0x40a3c1,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40a3c2
{
Step s(m,0x40a3c2,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x40a3c4
{
Step s(m,0x40a3c4,5);
return s.call(0x40a360,0x40a0a0,0x40a3c9);
}
L40a3c9:
// guest 0x40a3c9
{
Step s(m,0x40a3c9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x40a3ca
{
Step s(m,0x40a3ca,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x40a3cb
{
Step s(m,0x40a3cb,3);
return s.ret(4);
}
}
Transfer fn_40a5b0(Machine& m,u32 pc){
switch(pc){
case 0x40a5b0:goto L40a5b0;
default: throw Fault{Stop::unknown_pc,pc};
}
L40a5b0:
// guest 0x40a5b0
{
Step s(m,0x40a5b0,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40a5b4
{
Step s(m,0x40a5b4,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x40a5b7
{
Step s(m,0x40a5b7,4);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40a5bb
{
Step s(m,0x40a5bb,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40a5cb;
}
// guest 0x40a5bd
{
Step s(m,0x40a5bd,3);
s.put(4,4,s.reg(4,4));
s.retire();
}
L40a5c0:
// guest 0x40a5c0
{
Step s(m,0x40a5c0,2);
s.put(0,4,s.reg(4,4));
s.retire();
}
// guest 0x40a5c2
{
Step s(m,0x40a5c2,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x40a5c5
{
Step s(m,0x40a5c5,4);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40a5c9
{
Step s(m,0x40a5c9,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40a5c0;
}
L40a5cb:
// guest 0x40a5cb
{
Step s(m,0x40a5cb,1);
return s.ret(0);
}
}
Transfer fn_40a5d0(Machine& m,u32 pc){
switch(pc){
case 0x40a5d0:goto L40a5d0;
default: throw Fault{Stop::unknown_pc,pc};
}
L40a5d0:
// guest 0x40a5d0
{
Step s(m,0x40a5d0,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40a5d4
{
Step s(m,0x40a5d4,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x40a5d6
{
Step s(m,0x40a5d6,4);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40a5da
{
Step s(m,0x40a5da,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40a5ea;
}
// guest 0x40a5dc
{
Step s(m,0x40a5dc,4);
s.put(16,4,s.reg(16,4));
s.retire();
}
L40a5e0:
// guest 0x40a5e0
{
Step s(m,0x40a5e0,2);
s.put(0,4,s.reg(4,4));
s.retire();
}
// guest 0x40a5e2
{
Step s(m,0x40a5e2,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x40a5e4
{
Step s(m,0x40a5e4,4);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40a5e8
{
Step s(m,0x40a5e8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40a5e0;
}
L40a5ea:
// guest 0x40a5ea
{
Step s(m,0x40a5ea,1);
return s.ret(0);
}
}
Transfer fn_40a5f0(Machine& m,u32 pc){
switch(pc){
case 0x40a5f0:goto L40a5f0;
default: throw Fault{Stop::unknown_pc,pc};
}
L40a5f0:
// guest 0x40a5f0
{
Step s(m,0x40a5f0,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x40a5f2
{
Step s(m,0x40a5f2,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40a5f6
{
Step s(m,0x40a5f6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40a5fe;
}
// guest 0x40a5f8
{
Step s(m,0x40a5f8,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40a5fb
{
Step s(m,0x40a5fb,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(4,4),4,t0);
s.retire();
}
// guest 0x40a5fd
{
Step s(m,0x40a5fd,1);
return s.ret(0);
}
L40a5fe:
// guest 0x40a5fe
{
Step s(m,0x40a5fe,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x40a600
{
Step s(m,0x40a600,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40a604
{
Step s(m,0x40a604,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40a61e;
}
// guest 0x40a606
{
Step s(m,0x40a606,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40a609
{
Step s(m,0x40a609,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40a60d
{
Step s(m,0x40a60d,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40a61b;
}
// guest 0x40a60f
{
Step s(m,0x40a60f,1);
s.retire();
}
L40a610:
// guest 0x40a610
{
Step s(m,0x40a610,2);
s.put(8,4,s.reg(0,4));
s.retire();
}
// guest 0x40a612
{
Step s(m,0x40a612,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40a615
{
Step s(m,0x40a615,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40a619
{
Step s(m,0x40a619,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40a610;
}
L40a61b:
// guest 0x40a61b
{
Step s(m,0x40a61b,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(4,4),4,t0);
s.retire();
}
// guest 0x40a61d
{
Step s(m,0x40a61d,1);
return s.ret(0);
}
L40a61e:
// guest 0x40a61e
{
Step s(m,0x40a61e,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40a621
{
Step s(m,0x40a621,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40a625
{
Step s(m,0x40a625,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40a638;
}
L40a627:
// guest 0x40a627
{
Step s(m,0x40a627,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x40a629
{
Step s(m,0x40a629,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(s.reg(8,4),t1,32));
s.set_flag(516,((s.reg(8,4)^t1^(s.reg(8,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),t1,32));
[[maybe_unused]] const Word t4=sub(s.reg(8,4),t1,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x40a62b
{
Step s(m,0x40a62b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40a638;
}
// guest 0x40a62d
{
Step s(m,0x40a62d,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(4,4),4,t0);
s.retire();
}
// guest 0x40a62f
{
Step s(m,0x40a62f,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40a632
{
Step s(m,0x40a632,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40a636
{
Step s(m,0x40a636,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40a627;
}
L40a638:
// guest 0x40a638
{
Step s(m,0x40a638,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x40a63a
{
Step s(m,0x40a63a,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40a63e
{
Step s(m,0x40a63e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40a642;
}
// guest 0x40a640
{
Step s(m,0x40a640,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(4,4),4,t0);
s.retire();
}
L40a642:
// guest 0x40a642
{
Step s(m,0x40a642,1);
return s.ret(0);
}
}
Transfer fn_40a650(Machine& m,u32 pc){
switch(pc){
case 0x40a650:goto L40a650;
default: throw Fault{Stop::unknown_pc,pc};
}
L40a650:
// guest 0x40a650
{
Step s(m,0x40a650,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x40a652
{
Step s(m,0x40a652,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40a656
{
Step s(m,0x40a656,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40a69a;
}
// guest 0x40a658
{
Step s(m,0x40a658,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x40a65b
{
Step s(m,0x40a65b,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40a65f
{
Step s(m,0x40a65f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40a67d;
}
// guest 0x40a661
{
Step s(m,0x40a661,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x40a663
{
Step s(m,0x40a663,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40a667
{
Step s(m,0x40a667,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40a67a;
}
// guest 0x40a669
{
Step s(m,0x40a669,7);
s.put(16,4,s.reg(16,4));
s.retire();
}
L40a670:
// guest 0x40a670
{
Step s(m,0x40a670,2);
s.put(8,4,s.reg(0,4));
s.retire();
}
// guest 0x40a672
{
Step s(m,0x40a672,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x40a674
{
Step s(m,0x40a674,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40a678
{
Step s(m,0x40a678,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40a670;
}
L40a67a:
// guest 0x40a67a
{
Step s(m,0x40a67a,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(4,4),4,t0);
s.retire();
}
// guest 0x40a67c
{
Step s(m,0x40a67c,1);
return s.ret(0);
}
L40a67d:
// guest 0x40a67d
{
Step s(m,0x40a67d,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40a680
{
Step s(m,0x40a680,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40a684
{
Step s(m,0x40a684,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40a698;
}
L40a686:
// guest 0x40a686
{
Step s(m,0x40a686,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x40a688
{
Step s(m,0x40a688,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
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
// guest 0x40a68b
{
Step s(m,0x40a68b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40a698;
}
// guest 0x40a68d
{
Step s(m,0x40a68d,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(4,4),4,t0);
s.retire();
}
// guest 0x40a68f
{
Step s(m,0x40a68f,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40a692
{
Step s(m,0x40a692,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40a696
{
Step s(m,0x40a696,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40a686;
}
L40a698:
// guest 0x40a698
{
Step s(m,0x40a698,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(4,4),4,t0);
s.retire();
}
L40a69a:
// guest 0x40a69a
{
Step s(m,0x40a69a,1);
return s.ret(0);
}
}
Transfer fn_40a6f0(Machine& m,u32 pc){
switch(pc){
case 0x40a6f0:goto L40a6f0;
default: throw Fault{Stop::unknown_pc,pc};
}
L40a6f0:
// guest 0x40a6f0
{
Step s(m,0x40a6f0,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x40a6f4
{
Step s(m,0x40a6f4,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40a6f7
{
Step s(m,0x40a6f7,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40a6f8
{
Step s(m,0x40a6f8,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(24,4,t0);
s.retire();
}
// guest 0x40a6fa
{
Step s(m,0x40a6fa,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40a6fd
{
Step s(m,0x40a6fd,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(24,4,t0);
s.retire();
}
// guest 0x40a6ff
{
Step s(m,0x40a6ff,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40a703
{
Step s(m,0x40a703,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40a708;
}
// guest 0x40a705
{
Step s(m,0x40a705,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
L40a708:
// guest 0x40a708
{
Step s(m,0x40a708,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x40a70b
{
Step s(m,0x40a70b,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40a70e
{
Step s(m,0x40a70e,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x40a711
{
Step s(m,0x40a711,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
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
// guest 0x40a714
{
Step s(m,0x40a714,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x40a715
{
Step s(m,0x40a715,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40a722;
}
// guest 0x40a717
{
Step s(m,0x40a717,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40a71a
{
Step s(m,0x40a71a,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x40a71c
{
Step s(m,0x40a71c,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40a71f
{
Step s(m,0x40a71f,3);
return s.ret(4);
}
L40a722:
// guest 0x40a722
{
Step s(m,0x40a722,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x40a725
{
Step s(m,0x40a725,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(s.reg(8,4),t1,32));
s.set_flag(516,((s.reg(8,4)^t1^(s.reg(8,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),t1,32));
[[maybe_unused]] const Word t4=sub(s.reg(8,4),t1,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x40a727
{
Step s(m,0x40a727,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40a733;
}
// guest 0x40a729
{
Step s(m,0x40a729,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(4,4),4,t0);
s.retire();
}
// guest 0x40a72b
{
Step s(m,0x40a72b,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x40a72d
{
Step s(m,0x40a72d,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40a730
{
Step s(m,0x40a730,3);
return s.ret(4);
}
L40a733:
// guest 0x40a733
{
Step s(m,0x40a733,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40a736
{
Step s(m,0x40a736,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x40a738
{
Step s(m,0x40a738,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40a73b
{
Step s(m,0x40a73b,3);
return s.ret(4);
}
}
Transfer fn_40a740(Machine& m,u32 pc){
switch(pc){
case 0x40a740:goto L40a740;
default: throw Fault{Stop::unknown_pc,pc};
}
L40a740:
// guest 0x40a740
{
Step s(m,0x40a740,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x40a744
{
Step s(m,0x40a744,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x40a746
{
Step s(m,0x40a746,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40a747
{
Step s(m,0x40a747,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x40a74a
{
Step s(m,0x40a74a,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(8,4),4,t0);
s.retire();
}
// guest 0x40a74c
{
Step s(m,0x40a74c,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x40a74f
{
Step s(m,0x40a74f,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40a753
{
Step s(m,0x40a753,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40a758;
}
// guest 0x40a755
{
Step s(m,0x40a755,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
L40a758:
// guest 0x40a758
{
Step s(m,0x40a758,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x40a75b
{
Step s(m,0x40a75b,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40a75e
{
Step s(m,0x40a75e,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x40a761
{
Step s(m,0x40a761,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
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
// guest 0x40a764
{
Step s(m,0x40a764,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x40a765
{
Step s(m,0x40a765,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40a773;
}
// guest 0x40a767
{
Step s(m,0x40a767,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40a76a
{
Step s(m,0x40a76a,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40a76d
{
Step s(m,0x40a76d,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40a770
{
Step s(m,0x40a770,3);
return s.ret(4);
}
L40a773:
// guest 0x40a773
{
Step s(m,0x40a773,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x40a776
{
Step s(m,0x40a776,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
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
// guest 0x40a779
{
Step s(m,0x40a779,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40a787;
}
// guest 0x40a77b
{
Step s(m,0x40a77b,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40a77e
{
Step s(m,0x40a77e,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40a781
{
Step s(m,0x40a781,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40a784
{
Step s(m,0x40a784,3);
return s.ret(4);
}
L40a787:
// guest 0x40a787
{
Step s(m,0x40a787,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(4,4),4,t0);
s.retire();
}
// guest 0x40a789
{
Step s(m,0x40a789,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40a78c
{
Step s(m,0x40a78c,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40a78f
{
Step s(m,0x40a78f,3);
return s.ret(4);
}
}
Transfer fn_40a850(Machine& m,u32 pc){
switch(pc){
case 0x40a850:goto L40a850;
case 0x40a857:goto L40a857;
default: throw Fault{Stop::unknown_pc,pc};
}
L40a850:
// guest 0x40a850
{
Step s(m,0x40a850,2);
[[maybe_unused]] const Word t0=0x3cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40a852
{
Step s(m,0x40a852,5);
return s.call(0x40a850,0x694fd8,0x40a857);
}
L40a857:
// guest 0x40a857
{
Step s(m,0x40a857,3);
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
// guest 0x40a85a
{
Step s(m,0x40a85a,2);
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
// guest 0x40a85c
{
Step s(m,0x40a85c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40a864;
}
// guest 0x40a85e
{
Step s(m,0x40a85e,6);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(0,4),4,t0);
s.retire();
}
L40a864:
// guest 0x40a864
{
Step s(m,0x40a864,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x40a867
{
Step s(m,0x40a867,2);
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
// guest 0x40a869
{
Step s(m,0x40a869,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40a871;
}
// guest 0x40a86b
{
Step s(m,0x40a86b,6);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(4,4),4,t0);
s.retire();
}
L40a871:
// guest 0x40a871
{
Step s(m,0x40a871,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x40a874
{
Step s(m,0x40a874,2);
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
// guest 0x40a876
{
Step s(m,0x40a876,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40a87e;
}
// guest 0x40a878
{
Step s(m,0x40a878,6);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(4,4),4,t0);
s.retire();
}
L40a87e:
// guest 0x40a87e
{
Step s(m,0x40a87e,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x38u,32);
[[maybe_unused]] const Word t1=0x1u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x40a882
{
Step s(m,0x40a882,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x39u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x40a886
{
Step s(m,0x40a886,1);
return s.ret(0);
}
}
Transfer fn_40bbc0(Machine& m,u32 pc){
switch(pc){
case 0x40bbc0:goto L40bbc0;
case 0x40bbe1:goto L40bbe1;
case 0x40bc64:goto L40bc64;
default: throw Fault{Stop::unknown_pc,pc};
}
L40bbc0:
// guest 0x40bbc0
{
Step s(m,0x40bbc0,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40bbc1
{
Step s(m,0x40bbc1,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x40bbc5
{
Step s(m,0x40bbc5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40bbc6
{
Step s(m,0x40bbc6,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x40bbca
{
Step s(m,0x40bbca,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40bbcb
{
Step s(m,0x40bbcb,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x40bbcd
{
Step s(m,0x40bbcd,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40bbd0
{
Step s(m,0x40bbd0,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(s.reg(24,4),t1,32));
s.set_flag(516,((s.reg(24,4)^t1^(s.reg(24,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t1,32));
[[maybe_unused]] const Word t4=sub(s.reg(24,4),t1,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x40bbd2
{
Step s(m,0x40bbd2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40bc0a;
}
// guest 0x40bbd4
{
Step s(m,0x40bbd4,2);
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
// guest 0x40bbd6
{
Step s(m,0x40bbd6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40bc0a;
}
// guest 0x40bbd8
{
Step s(m,0x40bbd8,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40bbdb
{
Step s(m,0x40bbdb,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40bbdc
{
Step s(m,0x40bbdc,5);
return s.call(0x40bbc0,0x629600,0x40bbe1);
}
L40bbe1:
// guest 0x40bbe1
{
Step s(m,0x40bbe1,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40bbe4
{
Step s(m,0x40bbe4,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40bbe7
{
Step s(m,0x40bbe7,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40bbea
{
Step s(m,0x40bbea,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x40bbf1
{
Step s(m,0x40bbf1,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x40bbf3
{
Step s(m,0x40bbf3,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40bbf6
{
Step s(m,0x40bbf6,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40bbf9
{
Step s(m,0x40bbf9,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x40bbfc
{
Step s(m,0x40bbfc,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x40bbfe
{
Step s(m,0x40bbfe,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40bc02
{
Step s(m,0x40bc02,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x40bc03
{
Step s(m,0x40bc03,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x40bc04
{
Step s(m,0x40bc04,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x40bc06
{
Step s(m,0x40bc06,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x40bc07
{
Step s(m,0x40bc07,3);
return s.ret(12);
}
L40bc0a:
// guest 0x40bc0a
{
Step s(m,0x40bc0a,2);
[[maybe_unused]] const Word t0=s.reg(12,4);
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
// guest 0x40bc0c
{
Step s(m,0x40bc0c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40bc68;
}
// guest 0x40bc0e
{
Step s(m,0x40bc0e,2);
s.put(28,4,s.reg(28,4));
s.retire();
}
L40bc10:
// guest 0x40bc10
{
Step s(m,0x40bc10,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40bc14
{
Step s(m,0x40bc14,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x40bc16
{
Step s(m,0x40bc16,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40bc57;
}
// guest 0x40bc18
{
Step s(m,0x40bc18,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40bc1b
{
Step s(m,0x40bc1b,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40bc1f
{
Step s(m,0x40bc1f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40bc3c;
}
// guest 0x40bc21
{
Step s(m,0x40bc21,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x40bc23
{
Step s(m,0x40bc23,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x40bc25
{
Step s(m,0x40bc25,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40bc29
{
Step s(m,0x40bc29,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40bc57;
}
// guest 0x40bc2b
{
Step s(m,0x40bc2b,2);
s.retire();
goto L40bc30;
}
L40bc30:
// guest 0x40bc30
{
Step s(m,0x40bc30,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x40bc32
{
Step s(m,0x40bc32,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x40bc34
{
Step s(m,0x40bc34,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40bc38
{
Step s(m,0x40bc38,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40bc30;
}
// guest 0x40bc3a
{
Step s(m,0x40bc3a,2);
s.retire();
goto L40bc57;
}
L40bc3c:
// guest 0x40bc3c
{
Step s(m,0x40bc3c,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40bc3f
{
Step s(m,0x40bc3f,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40bc43
{
Step s(m,0x40bc43,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40bc55;
}
L40bc45:
// guest 0x40bc45
{
Step s(m,0x40bc45,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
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
// guest 0x40bc48
{
Step s(m,0x40bc48,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40bc55;
}
// guest 0x40bc4a
{
Step s(m,0x40bc4a,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x40bc4c
{
Step s(m,0x40bc4c,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40bc4f
{
Step s(m,0x40bc4f,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2du,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40bc53
{
Step s(m,0x40bc53,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40bc45;
}
L40bc55:
// guest 0x40bc55
{
Step s(m,0x40bc55,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
L40bc57:
// guest 0x40bc57
{
Step s(m,0x40bc57,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40bc58
{
Step s(m,0x40bc58,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x40bc5c
{
Step s(m,0x40bc5c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40bc5d
{
Step s(m,0x40bc5d,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x40bc5f
{
Step s(m,0x40bc5f,5);
return s.call(0x40bbc0,0x40ad80,0x40bc64);
}
L40bc64:
// guest 0x40bc64
{
Step s(m,0x40bc64,2);
[[maybe_unused]] const Word t0=s.reg(12,4);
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
// guest 0x40bc66
{
Step s(m,0x40bc66,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40bc10;
}
L40bc68:
// guest 0x40bc68
{
Step s(m,0x40bc68,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40bc6c
{
Step s(m,0x40bc6c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x40bc6d
{
Step s(m,0x40bc6d,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x40bc6f
{
Step s(m,0x40bc6f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x40bc70
{
Step s(m,0x40bc70,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x40bc71
{
Step s(m,0x40bc71,3);
return s.ret(12);
}
}
Transfer fn_40c060(Machine& m,u32 pc){
switch(pc){
case 0x40c060:goto L40c060;
case 0x40c077:goto L40c077;
case 0x40c080:goto L40c080;
default: throw Fault{Stop::unknown_pc,pc};
}
L40c060:
// guest 0x40c060
{
Step s(m,0x40c060,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40c061
{
Step s(m,0x40c061,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40c062
{
Step s(m,0x40c062,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x40c064
{
Step s(m,0x40c064,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40c067
{
Step s(m,0x40c067,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x40c069
{
Step s(m,0x40c069,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40c06a
{
Step s(m,0x40c06a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40c06b
{
Step s(m,0x40c06b,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x40c06f
{
Step s(m,0x40c06f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40c070
{
Step s(m,0x40c070,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x40c072
{
Step s(m,0x40c072,5);
return s.call(0x40c060,0x40bbc0,0x40c077);
}
L40c077:
// guest 0x40c077
{
Step s(m,0x40c077,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x40c07a
{
Step s(m,0x40c07a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40c07b
{
Step s(m,0x40c07b,5);
return s.call(0x40c060,0x694fc6,0x40c080);
}
L40c080:
// guest 0x40c080
{
Step s(m,0x40c080,3);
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
// guest 0x40c083
{
Step s(m,0x40c083,2);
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
// guest 0x40c085
{
Step s(m,0x40c085,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40c088
{
Step s(m,0x40c088,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40c08b
{
Step s(m,0x40c08b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x40c08c
{
Step s(m,0x40c08c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x40c08d
{
Step s(m,0x40c08d,1);
return s.ret(0);
}
}
Transfer fn_40c9a0(Machine& m,u32 pc){
switch(pc){
case 0x40c9a0:goto L40c9a0;
case 0x40c9c1:goto L40c9c1;
case 0x40ca44:goto L40ca44;
default: throw Fault{Stop::unknown_pc,pc};
}
L40c9a0:
// guest 0x40c9a0
{
Step s(m,0x40c9a0,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40c9a1
{
Step s(m,0x40c9a1,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x40c9a5
{
Step s(m,0x40c9a5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40c9a6
{
Step s(m,0x40c9a6,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x40c9aa
{
Step s(m,0x40c9aa,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40c9ab
{
Step s(m,0x40c9ab,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x40c9ad
{
Step s(m,0x40c9ad,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40c9b0
{
Step s(m,0x40c9b0,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(s.reg(24,4),t1,32));
s.set_flag(516,((s.reg(24,4)^t1^(s.reg(24,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),t1,32));
[[maybe_unused]] const Word t4=sub(s.reg(24,4),t1,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x40c9b2
{
Step s(m,0x40c9b2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40c9ea;
}
// guest 0x40c9b4
{
Step s(m,0x40c9b4,2);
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
// guest 0x40c9b6
{
Step s(m,0x40c9b6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40c9ea;
}
// guest 0x40c9b8
{
Step s(m,0x40c9b8,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40c9bb
{
Step s(m,0x40c9bb,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40c9bc
{
Step s(m,0x40c9bc,5);
return s.call(0x40c9a0,0x40c630,0x40c9c1);
}
L40c9c1:
// guest 0x40c9c1
{
Step s(m,0x40c9c1,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40c9c4
{
Step s(m,0x40c9c4,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40c9c7
{
Step s(m,0x40c9c7,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40c9ca
{
Step s(m,0x40c9ca,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x40c9d1
{
Step s(m,0x40c9d1,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x40c9d3
{
Step s(m,0x40c9d3,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40c9d6
{
Step s(m,0x40c9d6,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40c9d9
{
Step s(m,0x40c9d9,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x40c9dc
{
Step s(m,0x40c9dc,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x40c9de
{
Step s(m,0x40c9de,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40c9e2
{
Step s(m,0x40c9e2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x40c9e3
{
Step s(m,0x40c9e3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x40c9e4
{
Step s(m,0x40c9e4,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x40c9e6
{
Step s(m,0x40c9e6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x40c9e7
{
Step s(m,0x40c9e7,3);
return s.ret(12);
}
L40c9ea:
// guest 0x40c9ea
{
Step s(m,0x40c9ea,2);
[[maybe_unused]] const Word t0=s.reg(12,4);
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
// guest 0x40c9ec
{
Step s(m,0x40c9ec,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40ca48;
}
// guest 0x40c9ee
{
Step s(m,0x40c9ee,2);
s.put(28,4,s.reg(28,4));
s.retire();
}
L40c9f0:
// guest 0x40c9f0
{
Step s(m,0x40c9f0,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40c9f4
{
Step s(m,0x40c9f4,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x40c9f6
{
Step s(m,0x40c9f6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40ca37;
}
// guest 0x40c9f8
{
Step s(m,0x40c9f8,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40c9fb
{
Step s(m,0x40c9fb,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40c9ff
{
Step s(m,0x40c9ff,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40ca1c;
}
// guest 0x40ca01
{
Step s(m,0x40ca01,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x40ca03
{
Step s(m,0x40ca03,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x40ca05
{
Step s(m,0x40ca05,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40ca09
{
Step s(m,0x40ca09,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40ca37;
}
// guest 0x40ca0b
{
Step s(m,0x40ca0b,2);
s.retire();
goto L40ca10;
}
L40ca10:
// guest 0x40ca10
{
Step s(m,0x40ca10,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x40ca12
{
Step s(m,0x40ca12,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x40ca14
{
Step s(m,0x40ca14,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40ca18
{
Step s(m,0x40ca18,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40ca10;
}
// guest 0x40ca1a
{
Step s(m,0x40ca1a,2);
s.retire();
goto L40ca37;
}
L40ca1c:
// guest 0x40ca1c
{
Step s(m,0x40ca1c,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40ca1f
{
Step s(m,0x40ca1f,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40ca23
{
Step s(m,0x40ca23,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40ca35;
}
L40ca25:
// guest 0x40ca25
{
Step s(m,0x40ca25,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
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
// guest 0x40ca28
{
Step s(m,0x40ca28,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40ca35;
}
// guest 0x40ca2a
{
Step s(m,0x40ca2a,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x40ca2c
{
Step s(m,0x40ca2c,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40ca2f
{
Step s(m,0x40ca2f,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x39u,32);
[[maybe_unused]] const Word t1=s.load(t0,1);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x0u,8));
s.set_flag(516,((t2^0x0u^(t2-0x0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x0u,8));
[[maybe_unused]] const Word t5=sub(t2,0x0u,8);
s.set_flag(519,sless(t5,0x0u,8));
s.set_flag(518,equal(t5,0x0u,8));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,8);
[[maybe_unused]] const Word t9=popcount(t8,8);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40ca33
{
Step s(m,0x40ca33,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40ca25;
}
L40ca35:
// guest 0x40ca35
{
Step s(m,0x40ca35,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
L40ca37:
// guest 0x40ca37
{
Step s(m,0x40ca37,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40ca38
{
Step s(m,0x40ca38,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x40ca3c
{
Step s(m,0x40ca3c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40ca3d
{
Step s(m,0x40ca3d,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x40ca3f
{
Step s(m,0x40ca3f,5);
return s.call(0x40c9a0,0x40c320,0x40ca44);
}
L40ca44:
// guest 0x40ca44
{
Step s(m,0x40ca44,2);
[[maybe_unused]] const Word t0=s.reg(12,4);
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
// guest 0x40ca46
{
Step s(m,0x40ca46,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40c9f0;
}
L40ca48:
// guest 0x40ca48
{
Step s(m,0x40ca48,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40ca4c
{
Step s(m,0x40ca4c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x40ca4d
{
Step s(m,0x40ca4d,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x40ca4f
{
Step s(m,0x40ca4f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x40ca50
{
Step s(m,0x40ca50,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x40ca51
{
Step s(m,0x40ca51,3);
return s.ret(12);
}
}
Transfer fn_40d4f0(Machine& m,u32 pc){
switch(pc){
case 0x40d4f0:goto L40d4f0;
case 0x40d507:goto L40d507;
case 0x40d510:goto L40d510;
default: throw Fault{Stop::unknown_pc,pc};
}
L40d4f0:
// guest 0x40d4f0
{
Step s(m,0x40d4f0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40d4f1
{
Step s(m,0x40d4f1,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40d4f2
{
Step s(m,0x40d4f2,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x40d4f4
{
Step s(m,0x40d4f4,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40d4f7
{
Step s(m,0x40d4f7,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x40d4f9
{
Step s(m,0x40d4f9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40d4fa
{
Step s(m,0x40d4fa,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40d4fb
{
Step s(m,0x40d4fb,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x40d4ff
{
Step s(m,0x40d4ff,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40d500
{
Step s(m,0x40d500,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x40d502
{
Step s(m,0x40d502,5);
return s.call(0x40d4f0,0x40c9a0,0x40d507);
}
L40d507:
// guest 0x40d507
{
Step s(m,0x40d507,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x40d50a
{
Step s(m,0x40d50a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40d50b
{
Step s(m,0x40d50b,5);
return s.call(0x40d4f0,0x694fc6,0x40d510);
}
L40d510:
// guest 0x40d510
{
Step s(m,0x40d510,3);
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
// guest 0x40d513
{
Step s(m,0x40d513,2);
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
// guest 0x40d515
{
Step s(m,0x40d515,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40d518
{
Step s(m,0x40d518,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40d51b
{
Step s(m,0x40d51b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x40d51c
{
Step s(m,0x40d51c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x40d51d
{
Step s(m,0x40d51d,1);
return s.ret(0);
}
}
Transfer fn_40d720(Machine& m,u32 pc){
switch(pc){
case 0x40d720:goto L40d720;
case 0x40d728:goto L40d728;
case 0x40d735:goto L40d735;
default: throw Fault{Stop::unknown_pc,pc};
}
L40d720:
// guest 0x40d720
{
Step s(m,0x40d720,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40d721
{
Step s(m,0x40d721,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x40d723
{
Step s(m,0x40d723,5);
return s.call(0x40d720,0x40d520,0x40d728);
}
L40d728:
// guest 0x40d728
{
Step s(m,0x40d728,5);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,1);
[[maybe_unused]] const Word t4=bit_and(t3,0x1u,8);
s.set_flag(519,sless(t4,0x0u,8));
s.set_flag(518,equal(t4,0x0u,8));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,8);
[[maybe_unused]] const Word t8=popcount(t7,8);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x40d72d
{
Step s(m,0x40d72d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40d738;
}
// guest 0x40d72f
{
Step s(m,0x40d72f,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40d730
{
Step s(m,0x40d730,5);
return s.call(0x40d720,0x694fc6,0x40d735);
}
L40d735:
// guest 0x40d735
{
Step s(m,0x40d735,3);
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
L40d738:
// guest 0x40d738
{
Step s(m,0x40d738,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x40d73a
{
Step s(m,0x40d73a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x40d73b
{
Step s(m,0x40d73b,3);
return s.ret(4);
}
}
Transfer fn_40d910(Machine& m,u32 pc){
switch(pc){
case 0x40d910:goto L40d910;
default: throw Fault{Stop::unknown_pc,pc};
}
L40d910:
// guest 0x40d910
{
Step s(m,0x40d910,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x40d913
{
Step s(m,0x40d913,2);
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
// guest 0x40d915
{
Step s(m,0x40d915,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40d91a;
}
// guest 0x40d917
{
Step s(m,0x40d917,2);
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
// guest 0x40d919
{
Step s(m,0x40d919,1);
return s.ret(0);
}
L40d91a:
// guest 0x40d91a
{
Step s(m,0x40d91a,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40d91d
{
Step s(m,0x40d91d,2);
s.set_flag(512,less(s.reg(0,4),s.reg(8,4),32));
s.set_flag(516,((s.reg(0,4)^s.reg(8,4)^(s.reg(0,4)-s.reg(8,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),s.reg(8,4),32));
s.put(0,4,sub(s.reg(0,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x40d91f
{
Step s(m,0x40d91f,3);
[[maybe_unused]] const Word t0=bit_and(0x2u,0x1fu,32);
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
// guest 0x40d922
{
Step s(m,0x40d922,1);
return s.ret(0);
}
}
Transfer fn_40d930(Machine& m,u32 pc){
switch(pc){
case 0x40d930:goto L40d930;
default: throw Fault{Stop::unknown_pc,pc};
}
L40d930:
// guest 0x40d930
{
Step s(m,0x40d930,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40d933
{
Step s(m,0x40d933,2);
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
// guest 0x40d935
{
Step s(m,0x40d935,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40d938;
}
// guest 0x40d937
{
Step s(m,0x40d937,1);
return s.ret(0);
}
L40d938:
// guest 0x40d938
{
Step s(m,0x40d938,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x40d93b
{
Step s(m,0x40d93b,2);
s.set_flag(512,less(s.reg(4,4),s.reg(0,4),32));
s.set_flag(516,((s.reg(4,4)^s.reg(0,4)^(s.reg(4,4)-s.reg(0,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),s.reg(0,4),32));
s.put(4,4,sub(s.reg(4,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x40d93d
{
Step s(m,0x40d93d,5);
s.put(0,4,0x92492493u);
s.retire();
}
// guest 0x40d942
{
Step s(m,0x40d942,2);
[[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
[[maybe_unused]] const Word t1=sext(s.reg(4,4),32,64);
[[maybe_unused]] const Word t2=mul(t0,t1,64);
s.put(8,4,subpiece(t2,0x4u,32));
s.put(0,4,subpiece(t2,0x0u,32));
[[maybe_unused]] const Word t5=sext(s.reg(0,4),32,64);
s.set_flag(512,not_equal(t5,t2,64));
s.set_flag(523,s.flag(512));
s.invalidate(514);
s.invalidate(516);
s.invalidate(518);
s.invalidate(519);
s.retire();
}
// guest 0x40d944
{
Step s(m,0x40d944,2);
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
// guest 0x40d946
{
Step s(m,0x40d946,3);
[[maybe_unused]] const Word t0=bit_and(0x4u,0x1fu,32);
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
// guest 0x40d949
{
Step s(m,0x40d949,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x40d94b
{
Step s(m,0x40d94b,3);
[[maybe_unused]] const Word t0=bit_and(0x1fu,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.put(0,4,shr(s.reg(0,4),t0,32));
[[maybe_unused]] const Word t3=equal(t0,0x0u,32);
[[maybe_unused]] const Word t4=sub(t0,0x1u,32);
[[maybe_unused]] const Word t5=shr(t1,t4,32);
[[maybe_unused]] const Word t6=bit_and(t5,0x1u,32);
[[maybe_unused]] const Word t7=not_equal(t6,0x0u,32);
[[maybe_unused]] const Word t8=t3;
[[maybe_unused]] const Word t9=mul(t8,s.flag(512),8);
[[maybe_unused]] const Word t10=bool_negate(t3);
[[maybe_unused]] const Word t11=t10;
[[maybe_unused]] const Word t12=mul(t11,t7,8);
s.set_flag(512,bit_or(t9,t12,8));
[[maybe_unused]] const Word t14=equal(t0,0x1u,32);
[[maybe_unused]] const Word t15=sless(t1,0x0u,32);
[[maybe_unused]] const Word t16=t14;
[[maybe_unused]] const Word t17=mul(t16,0x0u,8);
[[maybe_unused]] const Word t18=bool_negate(t14);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,t15,8);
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
// guest 0x40d94e
{
Step s(m,0x40d94e,2);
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
// guest 0x40d950
{
Step s(m,0x40d950,1);
return s.ret(0);
}
}
Transfer fn_40d960(Machine& m,u32 pc){
switch(pc){
case 0x40d960:goto L40d960;
default: throw Fault{Stop::unknown_pc,pc};
}
L40d960:
// guest 0x40d960
{
Step s(m,0x40d960,2);
s.put(0,4,s.reg(4,4));
s.retire();
}
// guest 0x40d962
{
Step s(m,0x40d962,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x40d966
{
Step s(m,0x40d966,2);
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
// guest 0x40d968
{
Step s(m,0x40d968,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40d9b0;
}
// guest 0x40d96a
{
Step s(m,0x40d96a,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40d96b
{
Step s(m,0x40d96b,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L40d999;
}
// guest 0x40d96d
{
Step s(m,0x40d96d,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x40d970
{
Step s(m,0x40d970,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x40d972
{
Step s(m,0x40d972,2);
s.set_flag(512,not_equal(s.reg(24,4),0x0u,32));
s.set_flag(516,((0x0u^s.reg(24,4)^(0x0u-s.reg(24,4)))>>4)&1);
s.set_flag(523,sborrow(0x0u,s.reg(24,4),32));
s.put(24,4,negate(s.reg(24,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x40d974
{
Step s(m,0x40d974,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.set_flag(512,less(s.reg(8,4),t0,32));
s.set_flag(516,((s.reg(8,4)^t0^(s.reg(8,4)-t0))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),t0,32));
[[maybe_unused]] const Word t3=sub(s.reg(8,4),t0,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x40d976
{
Step s(m,0x40d976,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40d999;
}
// guest 0x40d978
{
Step s(m,0x40d978,2);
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
// guest 0x40d97a
{
Step s(m,0x40d97a,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(8,4,bit_or(s.reg(8,4),0xffffffffu,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x40d97d
{
Step s(m,0x40d97d,2);
s.set_flag(512,less(s.reg(8,4),s.reg(4,4),32));
s.set_flag(516,((s.reg(8,4)^s.reg(4,4)^(s.reg(8,4)-s.reg(4,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),s.reg(4,4),32));
s.put(8,4,sub(s.reg(8,4),s.reg(4,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x40d97f
{
Step s(m,0x40d97f,3);
[[maybe_unused]] const Word t0=bit_and(0x5u,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.put(8,4,shr(s.reg(8,4),t0,32));
[[maybe_unused]] const Word t3=equal(t0,0x0u,32);
[[maybe_unused]] const Word t4=sub(t0,0x1u,32);
[[maybe_unused]] const Word t5=shr(t1,t4,32);
[[maybe_unused]] const Word t6=bit_and(t5,0x1u,32);
[[maybe_unused]] const Word t7=not_equal(t6,0x0u,32);
[[maybe_unused]] const Word t8=t3;
[[maybe_unused]] const Word t9=mul(t8,s.flag(512),8);
[[maybe_unused]] const Word t10=bool_negate(t3);
[[maybe_unused]] const Word t11=t10;
[[maybe_unused]] const Word t12=mul(t11,t7,8);
s.set_flag(512,bit_or(t9,t12,8));
[[maybe_unused]] const Word t14=equal(t0,0x1u,32);
[[maybe_unused]] const Word t15=sless(t1,0x0u,32);
[[maybe_unused]] const Word t16=t14;
[[maybe_unused]] const Word t17=mul(t16,0x0u,8);
[[maybe_unused]] const Word t18=bool_negate(t14);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,t15,8);
s.set_flag(523,bit_or(t17,t20,8));
[[maybe_unused]] const Word t22=not_equal(t0,0x0u,32);
[[maybe_unused]] const Word t23=sless(s.reg(8,4),0x0u,32);
[[maybe_unused]] const Word t24=bool_negate(t22);
[[maybe_unused]] const Word t25=bit_and(t24,s.flag(519),8);
[[maybe_unused]] const Word t26=bit_and(t22,t23,8);
s.set_flag(519,bit_or(t25,t26,8));
[[maybe_unused]] const Word t28=equal(s.reg(8,4),0x0u,32);
[[maybe_unused]] const Word t29=bool_negate(t22);
[[maybe_unused]] const Word t30=bit_and(t29,s.flag(518),8);
[[maybe_unused]] const Word t31=bit_and(t22,t28,8);
s.set_flag(518,bit_or(t30,t31,8));
[[maybe_unused]] const Word t33=bit_and(s.reg(8,4),0xffu,32);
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
// guest 0x40d982
{
Step s(m,0x40d982,2);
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
// guest 0x40d984
{
Step s(m,0x40d984,2);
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
// guest 0x40d986
{
Step s(m,0x40d986,5);
s.put(24,4,0xfffffffcu);
s.retire();
}
// guest 0x40d98b
{
Step s(m,0x40d98b,2);
s.set_flag(512,less(s.reg(24,4),s.reg(8,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(8,4)^(s.reg(24,4)-s.reg(8,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),s.reg(8,4),32));
s.put(24,4,sub(s.reg(24,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x40d98d
{
Step s(m,0x40d98d,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,s.reg(24,4),32));
s.set_flag(516,((t0^s.reg(24,4)^(t0+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(t0,s.reg(24,4),32));
[[maybe_unused]] const Word t3=add(t0,s.reg(24,4),32);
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
// guest 0x40d98f
{
Step s(m,0x40d98f,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,4,bit_and(s.reg(4,4),0x1fu,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x40d992
{
Step s(m,0x40d992,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40d995
{
Step s(m,0x40d995,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x40d996
{
Step s(m,0x40d996,3);
return s.ret(4);
}
L40d999:
// guest 0x40d999
{
Step s(m,0x40d999,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x40d99c
{
Step s(m,0x40d99c,2);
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
// guest 0x40d99e
{
Step s(m,0x40d99e,2);
s.put(8,4,s.reg(4,4));
s.retire();
}
// guest 0x40d9a0
{
Step s(m,0x40d9a0,3);
[[maybe_unused]] const Word t0=bit_and(0x5u,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.put(8,4,shr(s.reg(8,4),t0,32));
[[maybe_unused]] const Word t3=equal(t0,0x0u,32);
[[maybe_unused]] const Word t4=sub(t0,0x1u,32);
[[maybe_unused]] const Word t5=shr(t1,t4,32);
[[maybe_unused]] const Word t6=bit_and(t5,0x1u,32);
[[maybe_unused]] const Word t7=not_equal(t6,0x0u,32);
[[maybe_unused]] const Word t8=t3;
[[maybe_unused]] const Word t9=mul(t8,s.flag(512),8);
[[maybe_unused]] const Word t10=bool_negate(t3);
[[maybe_unused]] const Word t11=t10;
[[maybe_unused]] const Word t12=mul(t11,t7,8);
s.set_flag(512,bit_or(t9,t12,8));
[[maybe_unused]] const Word t14=equal(t0,0x1u,32);
[[maybe_unused]] const Word t15=sless(t1,0x0u,32);
[[maybe_unused]] const Word t16=t14;
[[maybe_unused]] const Word t17=mul(t16,0x0u,8);
[[maybe_unused]] const Word t18=bool_negate(t14);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,t15,8);
s.set_flag(523,bit_or(t17,t20,8));
[[maybe_unused]] const Word t22=not_equal(t0,0x0u,32);
[[maybe_unused]] const Word t23=sless(s.reg(8,4),0x0u,32);
[[maybe_unused]] const Word t24=bool_negate(t22);
[[maybe_unused]] const Word t25=bit_and(t24,s.flag(519),8);
[[maybe_unused]] const Word t26=bit_and(t22,t23,8);
s.set_flag(519,bit_or(t25,t26,8));
[[maybe_unused]] const Word t28=equal(s.reg(8,4),0x0u,32);
[[maybe_unused]] const Word t29=bool_negate(t22);
[[maybe_unused]] const Word t30=bit_and(t29,s.flag(518),8);
[[maybe_unused]] const Word t31=bit_and(t22,t28,8);
s.set_flag(518,bit_or(t30,t31,8));
[[maybe_unused]] const Word t33=bit_and(s.reg(8,4),0xffu,32);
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
// guest 0x40d9a3
{
Step s(m,0x40d9a3,2);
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
// guest 0x40d9a5
{
Step s(m,0x40d9a5,2);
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
// guest 0x40d9a7
{
Step s(m,0x40d9a7,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.set_flag(512,carry(t0,s.reg(8,4),32));
s.set_flag(516,((t0^s.reg(8,4)^(t0+s.reg(8,4)))>>4)&1);
s.set_flag(523,scarry(t0,s.reg(8,4),32));
[[maybe_unused]] const Word t3=add(t0,s.reg(8,4),32);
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
// guest 0x40d9a9
{
Step s(m,0x40d9a9,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,4,bit_and(s.reg(4,4),0x1fu,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x40d9ac
{
Step s(m,0x40d9ac,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40d9af
{
Step s(m,0x40d9af,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
L40d9b0:
// guest 0x40d9b0
{
Step s(m,0x40d9b0,3);
return s.ret(4);
}
}
Transfer fn_40de50(Machine& m,u32 pc){
switch(pc){
case 0x40de50:goto L40de50;
default: throw Fault{Stop::unknown_pc,pc};
}
L40de50:
// guest 0x40de50
{
Step s(m,0x40de50,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40de54
{
Step s(m,0x40de54,6);
s.put(4,4,s.load(0xa53fccu,4));
s.retire();
}
// guest 0x40de5a
{
Step s(m,0x40de5a,6);
s.put(8,4,s.load(0xa53fd0u,4));
s.retire();
}
// guest 0x40de60
{
Step s(m,0x40de60,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x40de62
{
Step s(m,0x40de62,6);
s.put(4,4,s.load(0xa53fd4u,4));
s.retire();
}
// guest 0x40de68
{
Step s(m,0x40de68,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40de6b
{
Step s(m,0x40de6b,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40de6e
{
Step s(m,0x40de6e,1);
return s.ret(0);
}
}
Transfer fn_40de70(Machine& m,u32 pc){
switch(pc){
case 0x40de70:goto L40de70;
default: throw Fault{Stop::unknown_pc,pc};
}
L40de70:
// guest 0x40de70
{
Step s(m,0x40de70,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40de74
{
Step s(m,0x40de74,6);
s.put(4,4,s.load(0xa53fd8u,4));
s.retire();
}
// guest 0x40de7a
{
Step s(m,0x40de7a,6);
s.put(8,4,s.load(0xa53fdcu,4));
s.retire();
}
// guest 0x40de80
{
Step s(m,0x40de80,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x40de82
{
Step s(m,0x40de82,6);
s.put(4,4,s.load(0xa53fe0u,4));
s.retire();
}
// guest 0x40de88
{
Step s(m,0x40de88,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40de8b
{
Step s(m,0x40de8b,6);
s.put(8,4,s.load(0xa53fe4u,4));
s.retire();
}
// guest 0x40de91
{
Step s(m,0x40de91,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40de94
{
Step s(m,0x40de94,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40de97
{
Step s(m,0x40de97,1);
return s.ret(0);
}
}
Transfer fn_40dec0(Machine& m,u32 pc){
switch(pc){
case 0x40dec0:goto L40dec0;
default: throw Fault{Stop::unknown_pc,pc};
}
L40dec0:
// guest 0x40dec0
{
Step s(m,0x40dec0,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x40dec3
{
Step s(m,0x40dec3,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40dec7
{
Step s(m,0x40dec7,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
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
// guest 0x40deca
{
Step s(m,0x40deca,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40ded7;
}
// guest 0x40decc
{
Step s(m,0x40decc,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x40dece
{
Step s(m,0x40dece,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(s.reg(4,4),t1,32));
s.set_flag(516,((s.reg(4,4)^t1^(s.reg(4,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),t1,32));
[[maybe_unused]] const Word t4=sub(s.reg(4,4),t1,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x40ded0
{
Step s(m,0x40ded0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40ded7;
}
// guest 0x40ded2
{
Step s(m,0x40ded2,2);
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
// guest 0x40ded4
{
Step s(m,0x40ded4,3);
return s.ret(4);
}
L40ded7:
// guest 0x40ded7
{
Step s(m,0x40ded7,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x40dedc
{
Step s(m,0x40dedc,3);
return s.ret(4);
}
}
Transfer fn_40dff0(Machine& m,u32 pc){
switch(pc){
case 0x40dff0:goto L40dff0;
case 0x40e00e:goto L40e00e;
default: throw Fault{Stop::unknown_pc,pc};
}
L40dff0:
// guest 0x40dff0
{
Step s(m,0x40dff0,3);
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
// guest 0x40dff3
{
Step s(m,0x40dff3,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x40dff5
{
Step s(m,0x40dff5,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x40dff8
{
Step s(m,0x40dff8,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x40dffc
{
Step s(m,0x40dffc,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40e000
{
Step s(m,0x40e000,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40e001
{
Step s(m,0x40e001,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x40e005
{
Step s(m,0x40e005,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40e009
{
Step s(m,0x40e009,5);
return s.call(0x40dff0,0x40d960,0x40e00e);
}
L40e00e:
// guest 0x40e00e
{
Step s(m,0x40e00e,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40e012
{
Step s(m,0x40e012,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x40e015
{
Step s(m,0x40e015,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x40e019
{
Step s(m,0x40e019,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x40e01b
{
Step s(m,0x40e01b,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40e01e
{
Step s(m,0x40e01e,3);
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
// guest 0x40e021
{
Step s(m,0x40e021,3);
return s.ret(8);
}
}
Transfer fn_40e060(Machine& m,u32 pc){
switch(pc){
case 0x40e060:goto L40e060;
case 0x40e08f:goto L40e08f;
default: throw Fault{Stop::unknown_pc,pc};
}
L40e060:
// guest 0x40e060
{
Step s(m,0x40e060,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40e061
{
Step s(m,0x40e061,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x40e065
{
Step s(m,0x40e065,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x40e069
{
Step s(m,0x40e069,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40e06a
{
Step s(m,0x40e06a,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x40e06e
{
Step s(m,0x40e06e,5);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x40e073
{
Step s(m,0x40e073,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40e077
{
Step s(m,0x40e077,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40e078
{
Step s(m,0x40e078,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40e07c
{
Step s(m,0x40e07c,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40e07d
{
Step s(m,0x40e07d,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x40e081
{
Step s(m,0x40e081,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40e082
{
Step s(m,0x40e082,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x40e086
{
Step s(m,0x40e086,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40e087
{
Step s(m,0x40e087,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40e088
{
Step s(m,0x40e088,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40e089
{
Step s(m,0x40e089,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40e08a
{
Step s(m,0x40e08a,5);
return s.call(0x40e060,0x40dfb0,0x40e08f);
}
L40e08f:
// guest 0x40e08f
{
Step s(m,0x40e08f,3);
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
// guest 0x40e092
{
Step s(m,0x40e092,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x40e094
{
Step s(m,0x40e094,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x40e095
{
Step s(m,0x40e095,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x40e096
{
Step s(m,0x40e096,1);
return s.ret(0);
}
}
Transfer fn_40e0a0(Machine& m,u32 pc){
switch(pc){
case 0x40e0a0:goto L40e0a0;
default: throw Fault{Stop::unknown_pc,pc};
}
L40e0a0:
// guest 0x40e0a0
{
Step s(m,0x40e0a0,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x40e0a4
{
Step s(m,0x40e0a4,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x40e0a8
{
Step s(m,0x40e0a8,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40e0ac
{
Step s(m,0x40e0ac,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40e0ad
{
Step s(m,0x40e0ad,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40e0ae
{
Step s(m,0x40e0ae,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x40e0b2
{
Step s(m,0x40e0b2,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40e0b3
{
Step s(m,0x40e0b3,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
L40e0b7:
// guest 0x40e0b7
{
Step s(m,0x40e0b7,2);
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
// guest 0x40e0b9
{
Step s(m,0x40e0b9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40e0bf;
}
// guest 0x40e0bb
{
Step s(m,0x40e0bb,2);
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
// guest 0x40e0bd
{
Step s(m,0x40e0bd,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40e0e4;
}
L40e0bf:
// guest 0x40e0bf
{
Step s(m,0x40e0bf,5);
s.put(12,4,0x1u);
s.retire();
}
// guest 0x40e0c4
{
Step s(m,0x40e0c4,2);
[[maybe_unused]] const Word t0=bit_and(s.reg(4,1),0x1fu,8);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.put(12,4,shl(s.reg(12,4),t0,32));
[[maybe_unused]] const Word t3=equal(t0,0x0u,8);
[[maybe_unused]] const Word t4=sub(t0,0x1u,8);
[[maybe_unused]] const Word t5=shl(t1,t4,32);
[[maybe_unused]] const Word t6=sless(t5,0x0u,32);
[[maybe_unused]] const Word t7=t3;
[[maybe_unused]] const Word t8=mul(t7,s.flag(512),8);
[[maybe_unused]] const Word t9=bool_negate(t3);
[[maybe_unused]] const Word t10=t9;
[[maybe_unused]] const Word t11=mul(t10,t6,8);
s.set_flag(512,bit_or(t8,t11,8));
[[maybe_unused]] const Word t13=equal(t0,0x1u,8);
[[maybe_unused]] const Word t14=sless(s.reg(12,4),0x0u,32);
[[maybe_unused]] const Word t15=bit_xor(s.flag(512),t14,8);
[[maybe_unused]] const Word t16=t13;
[[maybe_unused]] const Word t17=mul(t16,t15,8);
[[maybe_unused]] const Word t18=bool_negate(t13);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,s.flag(523),8);
s.set_flag(523,bit_or(t17,t20,8));
[[maybe_unused]] const Word t22=not_equal(t0,0x0u,8);
[[maybe_unused]] const Word t23=sless(s.reg(12,4),0x0u,32);
[[maybe_unused]] const Word t24=bool_negate(t22);
[[maybe_unused]] const Word t25=bit_and(t24,s.flag(519),8);
[[maybe_unused]] const Word t26=bit_and(t22,t23,8);
s.set_flag(519,bit_or(t25,t26,8));
[[maybe_unused]] const Word t28=equal(s.reg(12,4),0x0u,32);
[[maybe_unused]] const Word t29=bool_negate(t22);
[[maybe_unused]] const Word t30=bit_and(t29,s.flag(518),8);
[[maybe_unused]] const Word t31=bit_and(t22,t28,8);
s.set_flag(518,bit_or(t30,t31,8));
[[maybe_unused]] const Word t33=bit_and(s.reg(12,4),0xffu,32);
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
// guest 0x40e0c6
{
Step s(m,0x40e0c6,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0x0u,8));
s.set_flag(516,((t1^0x0u^(t1-0x0u))>>4)&1);
s.set_flag(523,sborrow(t1,0x0u,8));
[[maybe_unused]] const Word t4=sub(t1,0x0u,8);
s.set_flag(519,sless(t4,0x0u,8));
s.set_flag(518,equal(t4,0x0u,8));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,8);
[[maybe_unused]] const Word t8=popcount(t7,8);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x40e0c9
{
Step s(m,0x40e0c9,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40e0cf;
}
// guest 0x40e0cb
{
Step s(m,0x40e0cb,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=s.load(s.reg(0,4),4);
[[maybe_unused]] const Word t3=bit_or(t2,s.reg(12,4),32);
s.store(s.reg(0,4),4,t3);
[[maybe_unused]] const Word t5=s.load(s.reg(0,4),4);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x40e0cd
{
Step s(m,0x40e0cd,2);
s.retire();
goto L40e0d3;
}
L40e0cf:
// guest 0x40e0cf
{
Step s(m,0x40e0cf,2);
s.put(12,4,invert(s.reg(12,4),32));
s.retire();
}
// guest 0x40e0d1
{
Step s(m,0x40e0d1,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=s.load(s.reg(0,4),4);
[[maybe_unused]] const Word t3=bit_and(t2,s.reg(12,4),32);
s.store(s.reg(0,4),4,t3);
[[maybe_unused]] const Word t5=s.load(s.reg(0,4),4);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.invalidate(516);
s.retire();
}
L40e0d3:
// guest 0x40e0d3
{
Step s(m,0x40e0d3,3);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(t0,0x1fu,32));
s.set_flag(516,((t0^0x1fu^(t0-0x1fu))>>4)&1);
s.set_flag(523,sborrow(t0,0x1fu,32));
[[maybe_unused]] const Word t3=sub(t0,0x1fu,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x40e0d6
{
Step s(m,0x40e0d6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40e0dd;
}
// guest 0x40e0d8
{
Step s(m,0x40e0d8,3);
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
// guest 0x40e0db
{
Step s(m,0x40e0db,2);
s.retire();
goto L40e0b7;
}
L40e0dd:
// guest 0x40e0dd
{
Step s(m,0x40e0dd,2);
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
// guest 0x40e0df
{
Step s(m,0x40e0df,3);
s.set_flag(512,carry(s.reg(0,4),0x4u,32));
s.set_flag(516,((s.reg(0,4)^0x4u^(s.reg(0,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0x4u,32));
s.put(0,4,add(s.reg(0,4),0x4u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x40e0e2
{
Step s(m,0x40e0e2,2);
s.retire();
goto L40e0b7;
}
L40e0e4:
// guest 0x40e0e4
{
Step s(m,0x40e0e4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x40e0e5
{
Step s(m,0x40e0e5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x40e0e6
{
Step s(m,0x40e0e6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x40e0e7
{
Step s(m,0x40e0e7,1);
return s.ret(0);
}
}
Transfer fn_40e2e0(Machine& m,u32 pc){
switch(pc){
case 0x40e2e0:goto L40e2e0;
default: throw Fault{Stop::unknown_pc,pc};
}
L40e2e0:
// guest 0x40e2e0
{
Step s(m,0x40e2e0,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x40e2e4
{
Step s(m,0x40e2e4,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40e2e8
{
Step s(m,0x40e2e8,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40e2e9
{
Step s(m,0x40e2e9,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x40e2ed
{
Step s(m,0x40e2ed,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40e2ee
{
Step s(m,0x40e2ee,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40e2ef
{
Step s(m,0x40e2ef,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x40e2f3
{
Step s(m,0x40e2f3,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x40e2f4
{
Step s(m,0x40e2f4,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
L40e2f8:
// guest 0x40e2f8
{
Step s(m,0x40e2f8,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,s.reg(28,4),32));
s.set_flag(516,((t2^s.reg(28,4)^(t2-s.reg(28,4)))>>4)&1);
s.set_flag(523,sborrow(t2,s.reg(28,4),32));
[[maybe_unused]] const Word t5=sub(t2,s.reg(28,4),32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x40e2fc
{
Step s(m,0x40e2fc,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L40e302;
}
// guest 0x40e2fe
{
Step s(m,0x40e2fe,2);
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
// guest 0x40e300
{
Step s(m,0x40e300,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40e346;
}
L40e302:
// guest 0x40e302
{
Step s(m,0x40e302,2);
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
// guest 0x40e304
{
Step s(m,0x40e304,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40e30b;
}
// guest 0x40e306
{
Step s(m,0x40e306,3);
s.set_flag(512,less(s.reg(0,4),0x1u,32));
s.set_flag(516,((s.reg(0,4)^0x1u^(s.reg(0,4)-0x1u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0x1u,32));
s.put(0,4,sub(s.reg(0,4),0x1u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x40e309
{
Step s(m,0x40e309,2);
s.retire();
goto L40e313;
}
L40e30b:
// guest 0x40e30b
{
Step s(m,0x40e30b,3);
s.set_flag(512,less(s.reg(28,4),0x4u,32));
s.set_flag(516,((s.reg(28,4)^0x4u^(s.reg(28,4)-0x4u))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),0x4u,32));
s.put(28,4,sub(s.reg(28,4),0x4u,32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x40e30e
{
Step s(m,0x40e30e,5);
s.put(0,4,0x1fu);
s.retire();
}
L40e313:
// guest 0x40e313
{
Step s(m,0x40e313,2);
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
// guest 0x40e315
{
Step s(m,0x40e315,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40e31c;
}
// guest 0x40e317
{
Step s(m,0x40e317,3);
s.set_flag(512,less(s.reg(24,4),0x1u,32));
s.set_flag(516,((s.reg(24,4)^0x1u^(s.reg(24,4)-0x1u))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),0x1u,32));
s.put(24,4,sub(s.reg(24,4),0x1u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x40e31a
{
Step s(m,0x40e31a,2);
s.retire();
goto L40e324;
}
L40e31c:
// guest 0x40e31c
{
Step s(m,0x40e31c,3);
s.set_flag(512,less(s.reg(8,4),0x4u,32));
s.set_flag(516,((s.reg(8,4)^0x4u^(s.reg(8,4)-0x4u))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),0x4u,32));
s.put(8,4,sub(s.reg(8,4),0x4u,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x40e31f
{
Step s(m,0x40e31f,5);
s.put(24,4,0x1fu);
s.retire();
}
L40e324:
// guest 0x40e324
{
Step s(m,0x40e324,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x40e326
{
Step s(m,0x40e326,5);
s.put(20,4,0x1u);
s.retire();
}
// guest 0x40e32b
{
Step s(m,0x40e32b,2);
[[maybe_unused]] const Word t0=bit_and(s.reg(4,1),0x1fu,8);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.put(20,4,shl(s.reg(20,4),t0,32));
[[maybe_unused]] const Word t3=equal(t0,0x0u,8);
[[maybe_unused]] const Word t4=sub(t0,0x1u,8);
[[maybe_unused]] const Word t5=shl(t1,t4,32);
[[maybe_unused]] const Word t6=sless(t5,0x0u,32);
[[maybe_unused]] const Word t7=t3;
[[maybe_unused]] const Word t8=mul(t7,s.flag(512),8);
[[maybe_unused]] const Word t9=bool_negate(t3);
[[maybe_unused]] const Word t10=t9;
[[maybe_unused]] const Word t11=mul(t10,t6,8);
s.set_flag(512,bit_or(t8,t11,8));
[[maybe_unused]] const Word t13=equal(t0,0x1u,8);
[[maybe_unused]] const Word t14=sless(s.reg(20,4),0x0u,32);
[[maybe_unused]] const Word t15=bit_xor(s.flag(512),t14,8);
[[maybe_unused]] const Word t16=t13;
[[maybe_unused]] const Word t17=mul(t16,t15,8);
[[maybe_unused]] const Word t18=bool_negate(t13);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,s.flag(523),8);
s.set_flag(523,bit_or(t17,t20,8));
[[maybe_unused]] const Word t22=not_equal(t0,0x0u,8);
[[maybe_unused]] const Word t23=sless(s.reg(20,4),0x0u,32);
[[maybe_unused]] const Word t24=bool_negate(t22);
[[maybe_unused]] const Word t25=bit_and(t24,s.flag(519),8);
[[maybe_unused]] const Word t26=bit_and(t22,t23,8);
s.set_flag(519,bit_or(t25,t26,8));
[[maybe_unused]] const Word t28=equal(s.reg(20,4),0x0u,32);
[[maybe_unused]] const Word t29=bool_negate(t22);
[[maybe_unused]] const Word t30=bit_and(t29,s.flag(518),8);
[[maybe_unused]] const Word t31=bit_and(t22,t28,8);
s.set_flag(518,bit_or(t30,t31,8));
[[maybe_unused]] const Word t33=bit_and(s.reg(20,4),0xffu,32);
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
// guest 0x40e32d
{
Step s(m,0x40e32d,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x40e32f
{
Step s(m,0x40e32f,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=s.load(s.reg(28,4),4);
[[maybe_unused]] const Word t3=bit_and(t2,s.reg(20,4),32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x40e331
{
Step s(m,0x40e331,5);
s.put(20,4,0x1u);
s.retire();
}
// guest 0x40e336
{
Step s(m,0x40e336,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L40e33e;
}
// guest 0x40e338
{
Step s(m,0x40e338,2);
[[maybe_unused]] const Word t0=bit_and(s.reg(4,1),0x1fu,8);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.put(20,4,shl(s.reg(20,4),t0,32));
[[maybe_unused]] const Word t3=equal(t0,0x0u,8);
[[maybe_unused]] const Word t4=sub(t0,0x1u,8);
[[maybe_unused]] const Word t5=shl(t1,t4,32);
[[maybe_unused]] const Word t6=sless(t5,0x0u,32);
[[maybe_unused]] const Word t7=t3;
[[maybe_unused]] const Word t8=mul(t7,s.flag(512),8);
[[maybe_unused]] const Word t9=bool_negate(t3);
[[maybe_unused]] const Word t10=t9;
[[maybe_unused]] const Word t11=mul(t10,t6,8);
s.set_flag(512,bit_or(t8,t11,8));
[[maybe_unused]] const Word t13=equal(t0,0x1u,8);
[[maybe_unused]] const Word t14=sless(s.reg(20,4),0x0u,32);
[[maybe_unused]] const Word t15=bit_xor(s.flag(512),t14,8);
[[maybe_unused]] const Word t16=t13;
[[maybe_unused]] const Word t17=mul(t16,t15,8);
[[maybe_unused]] const Word t18=bool_negate(t13);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,s.flag(523),8);
s.set_flag(523,bit_or(t17,t20,8));
[[maybe_unused]] const Word t22=not_equal(t0,0x0u,8);
[[maybe_unused]] const Word t23=sless(s.reg(20,4),0x0u,32);
[[maybe_unused]] const Word t24=bool_negate(t22);
[[maybe_unused]] const Word t25=bit_and(t24,s.flag(519),8);
[[maybe_unused]] const Word t26=bit_and(t22,t23,8);
s.set_flag(519,bit_or(t25,t26,8));
[[maybe_unused]] const Word t28=equal(s.reg(20,4),0x0u,32);
[[maybe_unused]] const Word t29=bool_negate(t22);
[[maybe_unused]] const Word t30=bit_and(t29,s.flag(518),8);
[[maybe_unused]] const Word t31=bit_and(t22,t28,8);
s.set_flag(518,bit_or(t30,t31,8));
[[maybe_unused]] const Word t33=bit_and(s.reg(20,4),0xffu,32);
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
// guest 0x40e33a
{
Step s(m,0x40e33a,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=s.load(s.reg(8,4),4);
[[maybe_unused]] const Word t3=bit_or(t2,s.reg(20,4),32);
s.store(s.reg(8,4),4,t3);
[[maybe_unused]] const Word t5=s.load(s.reg(8,4),4);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x40e33c
{
Step s(m,0x40e33c,2);
s.retire();
goto L40e2f8;
}
L40e33e:
// guest 0x40e33e
{
Step s(m,0x40e33e,2);
[[maybe_unused]] const Word t0=bit_and(s.reg(4,1),0x1fu,8);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.put(20,4,shl(s.reg(20,4),t0,32));
[[maybe_unused]] const Word t3=equal(t0,0x0u,8);
[[maybe_unused]] const Word t4=sub(t0,0x1u,8);
[[maybe_unused]] const Word t5=shl(t1,t4,32);
[[maybe_unused]] const Word t6=sless(t5,0x0u,32);
[[maybe_unused]] const Word t7=t3;
[[maybe_unused]] const Word t8=mul(t7,s.flag(512),8);
[[maybe_unused]] const Word t9=bool_negate(t3);
[[maybe_unused]] const Word t10=t9;
[[maybe_unused]] const Word t11=mul(t10,t6,8);
s.set_flag(512,bit_or(t8,t11,8));
[[maybe_unused]] const Word t13=equal(t0,0x1u,8);
[[maybe_unused]] const Word t14=sless(s.reg(20,4),0x0u,32);
[[maybe_unused]] const Word t15=bit_xor(s.flag(512),t14,8);
[[maybe_unused]] const Word t16=t13;
[[maybe_unused]] const Word t17=mul(t16,t15,8);
[[maybe_unused]] const Word t18=bool_negate(t13);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,s.flag(523),8);
s.set_flag(523,bit_or(t17,t20,8));
[[maybe_unused]] const Word t22=not_equal(t0,0x0u,8);
[[maybe_unused]] const Word t23=sless(s.reg(20,4),0x0u,32);
[[maybe_unused]] const Word t24=bool_negate(t22);
[[maybe_unused]] const Word t25=bit_and(t24,s.flag(519),8);
[[maybe_unused]] const Word t26=bit_and(t22,t23,8);
s.set_flag(519,bit_or(t25,t26,8));
[[maybe_unused]] const Word t28=equal(s.reg(20,4),0x0u,32);
[[maybe_unused]] const Word t29=bool_negate(t22);
[[maybe_unused]] const Word t30=bit_and(t29,s.flag(518),8);
[[maybe_unused]] const Word t31=bit_and(t22,t28,8);
s.set_flag(518,bit_or(t30,t31,8));
[[maybe_unused]] const Word t33=bit_and(s.reg(20,4),0xffu,32);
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
// guest 0x40e340
{
Step s(m,0x40e340,2);
s.put(20,4,invert(s.reg(20,4),32));
s.retire();
}
// guest 0x40e342
{
Step s(m,0x40e342,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=s.load(s.reg(8,4),4);
[[maybe_unused]] const Word t3=bit_and(t2,s.reg(20,4),32);
s.store(s.reg(8,4),4,t3);
[[maybe_unused]] const Word t5=s.load(s.reg(8,4),4);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x40e344
{
Step s(m,0x40e344,2);
s.retire();
goto L40e2f8;
}
L40e346:
// guest 0x40e346
{
Step s(m,0x40e346,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x40e34a
{
Step s(m,0x40e34a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x40e34b
{
Step s(m,0x40e34b,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x40e34e
{
Step s(m,0x40e34e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x40e34f
{
Step s(m,0x40e34f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x40e350
{
Step s(m,0x40e350,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x40e352
{
Step s(m,0x40e352,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x40e353
{
Step s(m,0x40e353,1);
return s.ret(0);
}
}
Transfer fn_40e360(Machine& m,u32 pc){
switch(pc){
case 0x40e360:goto L40e360;
default: throw Fault{Stop::unknown_pc,pc};
}
L40e360:
// guest 0x40e360
{
Step s(m,0x40e360,2);
s.put(0,4,s.reg(4,4));
s.retire();
}
// guest 0x40e362
{
Step s(m,0x40e362,6);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x40e368
{
Step s(m,0x40e368,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x40e36f
{
Step s(m,0x40e36f,1);
return s.ret(0);
}
}
}
