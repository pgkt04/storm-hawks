#include "machine.hpp"
namespace pcode::integer {
Transfer fn_8a0040(Machine& m,u32 pc){
switch(pc){
case 0x8a0040:goto L8a0040;
case 0x8a004f:goto L8a004f;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a0040:
// guest 0x8a0040
{
Step s(m,0x8a0040,5);
s.put(0,4,s.load(0xa5c244u,4));
s.retire();
}
// guest 0x8a0045
{
Step s(m,0x8a0045,2);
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
// guest 0x8a0047
{
Step s(m,0x8a0047,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a0052;
}
// guest 0x8a0049
{
Step s(m,0x8a0049,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a004a
{
Step s(m,0x8a004a,5);
return s.call(0x8a0040,0x694fc6,0x8a004f);
}
L8a004f:
// guest 0x8a004f
{
Step s(m,0x8a004f,3);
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
L8a0052:
// guest 0x8a0052
{
Step s(m,0x8a0052,10);
s.store(0xa5c244u,4,0x0u);
s.retire();
}
// guest 0x8a005c
{
Step s(m,0x8a005c,10);
s.store(0xa5c248u,4,0x0u);
s.retire();
}
// guest 0x8a0066
{
Step s(m,0x8a0066,10);
s.store(0xa5c24cu,4,0x0u);
s.retire();
}
// guest 0x8a0070
{
Step s(m,0x8a0070,1);
return s.ret(0);
}
}
Transfer fn_8a00a0(Machine& m,u32 pc){
switch(pc){
case 0x8a00a0:goto L8a00a0;
case 0x8a00b2:goto L8a00b2;
case 0x8a00d1:goto L8a00d1;
case 0x8a00dc:goto L8a00dc;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a00a0:
// guest 0x8a00a0
{
Step s(m,0x8a00a0,5);
s.put(0,4,s.load(0xa5c278u,4));
s.retire();
}
// guest 0x8a00a5
{
Step s(m,0x8a00a5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a00a6
{
Step s(m,0x8a00a6,2);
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
// guest 0x8a00a8
{
Step s(m,0x8a00a8,2);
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
// guest 0x8a00aa
{
Step s(m,0x8a00aa,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a00b5;
}
// guest 0x8a00ac
{
Step s(m,0x8a00ac,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a00ad
{
Step s(m,0x8a00ad,5);
return s.call(0x8a00a0,0x694fc6,0x8a00b2);
}
L8a00b2:
// guest 0x8a00b2
{
Step s(m,0x8a00b2,3);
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
L8a00b5:
// guest 0x8a00b5
{
Step s(m,0x8a00b5,5);
s.put(4,4,0xa5c268u);
s.retire();
}
// guest 0x8a00ba
{
Step s(m,0x8a00ba,6);
s.store(0xa5c278u,4,s.reg(24,4));
s.retire();
}
// guest 0x8a00c0
{
Step s(m,0x8a00c0,6);
s.store(0xa5c27cu,4,s.reg(24,4));
s.retire();
}
// guest 0x8a00c6
{
Step s(m,0x8a00c6,6);
s.store(0xa5c280u,4,s.reg(24,4));
s.retire();
}
// guest 0x8a00cc
{
Step s(m,0x8a00cc,5);
return s.call(0x8a00a0,0x59c340,0x8a00d1);
}
L8a00d1:
// guest 0x8a00d1
{
Step s(m,0x8a00d1,5);
s.put(0,4,s.load(0xa5c26cu,4));
s.retire();
}
// guest 0x8a00d6
{
Step s(m,0x8a00d6,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a00d7
{
Step s(m,0x8a00d7,5);
return s.call(0x8a00a0,0x694fc6,0x8a00dc);
}
L8a00dc:
// guest 0x8a00dc
{
Step s(m,0x8a00dc,3);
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
// guest 0x8a00df
{
Step s(m,0x8a00df,6);
s.store(0xa5c26cu,4,s.reg(24,4));
s.retire();
}
// guest 0x8a00e5
{
Step s(m,0x8a00e5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x8a00e6
{
Step s(m,0x8a00e6,1);
return s.ret(0);
}
}
Transfer fn_8a0110(Machine& m,u32 pc){
switch(pc){
case 0x8a0110:goto L8a0110;
case 0x8a0129:goto L8a0129;
case 0x8a0135:goto L8a0135;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a0110:
// guest 0x8a0110
{
Step s(m,0x8a0110,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0111
{
Step s(m,0x8a0111,5);
s.put(0,4,s.load(0xa5c2c8u,4));
s.retire();
}
// guest 0x8a0116
{
Step s(m,0x8a0116,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a0118
{
Step s(m,0x8a0118,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0119
{
Step s(m,0x8a0119,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a011a
{
Step s(m,0x8a011a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a011e
{
Step s(m,0x8a011e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a011f
{
Step s(m,0x8a011f,5);
s.put(4,4,0xa5c2c4u);
s.retire();
}
// guest 0x8a0124
{
Step s(m,0x8a0124,5);
return s.call(0x8a0110,0x59f030,0x8a0129);
}
L8a0129:
// guest 0x8a0129
{
Step s(m,0x8a0129,6);
s.put(4,4,s.load(0xa5c2c8u,4));
s.retire();
}
// guest 0x8a012f
{
Step s(m,0x8a012f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0130
{
Step s(m,0x8a0130,5);
return s.call(0x8a0110,0x694fc6,0x8a0135);
}
L8a0135:
// guest 0x8a0135
{
Step s(m,0x8a0135,2);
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
// guest 0x8a0137
{
Step s(m,0x8a0137,5);
s.store(0xa5c2c8u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a013c
{
Step s(m,0x8a013c,5);
s.store(0xa5c2ccu,4,s.reg(0,4));
s.retire();
}
// guest 0x8a0141
{
Step s(m,0x8a0141,3);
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
// guest 0x8a0144
{
Step s(m,0x8a0144,1);
return s.ret(0);
}
}
Transfer fn_8a0240(Machine& m,u32 pc){
switch(pc){
case 0x8a0240:goto L8a0240;
case 0x8a0259:goto L8a0259;
case 0x8a0265:goto L8a0265;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a0240:
// guest 0x8a0240
{
Step s(m,0x8a0240,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0241
{
Step s(m,0x8a0241,5);
s.put(0,4,s.load(0xa62c5cu,4));
s.retire();
}
// guest 0x8a0246
{
Step s(m,0x8a0246,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a0248
{
Step s(m,0x8a0248,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0249
{
Step s(m,0x8a0249,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a024a
{
Step s(m,0x8a024a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a024e
{
Step s(m,0x8a024e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a024f
{
Step s(m,0x8a024f,5);
s.put(4,4,0xa62c58u);
s.retire();
}
// guest 0x8a0254
{
Step s(m,0x8a0254,5);
return s.call(0x8a0240,0x5b2900,0x8a0259);
}
L8a0259:
// guest 0x8a0259
{
Step s(m,0x8a0259,6);
s.put(4,4,s.load(0xa62c5cu,4));
s.retire();
}
// guest 0x8a025f
{
Step s(m,0x8a025f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0260
{
Step s(m,0x8a0260,5);
return s.call(0x8a0240,0x694fc6,0x8a0265);
}
L8a0265:
// guest 0x8a0265
{
Step s(m,0x8a0265,2);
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
// guest 0x8a0267
{
Step s(m,0x8a0267,5);
s.store(0xa62c5cu,4,s.reg(0,4));
s.retire();
}
// guest 0x8a026c
{
Step s(m,0x8a026c,5);
s.store(0xa62c60u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a0271
{
Step s(m,0x8a0271,3);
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
// guest 0x8a0274
{
Step s(m,0x8a0274,1);
return s.ret(0);
}
}
Transfer fn_8a0710(Machine& m,u32 pc){
switch(pc){
case 0x8a0710:goto L8a0710;
case 0x8a0729:goto L8a0729;
case 0x8a0735:goto L8a0735;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a0710:
// guest 0x8a0710
{
Step s(m,0x8a0710,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0711
{
Step s(m,0x8a0711,5);
s.put(0,4,s.load(0xa63264u,4));
s.retire();
}
// guest 0x8a0716
{
Step s(m,0x8a0716,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a0718
{
Step s(m,0x8a0718,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0719
{
Step s(m,0x8a0719,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a071a
{
Step s(m,0x8a071a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a071e
{
Step s(m,0x8a071e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a071f
{
Step s(m,0x8a071f,5);
s.put(4,4,0xa63260u);
s.retire();
}
// guest 0x8a0724
{
Step s(m,0x8a0724,5);
return s.call(0x8a0710,0x5bd480,0x8a0729);
}
L8a0729:
// guest 0x8a0729
{
Step s(m,0x8a0729,6);
s.put(4,4,s.load(0xa63264u,4));
s.retire();
}
// guest 0x8a072f
{
Step s(m,0x8a072f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0730
{
Step s(m,0x8a0730,5);
return s.call(0x8a0710,0x694fc6,0x8a0735);
}
L8a0735:
// guest 0x8a0735
{
Step s(m,0x8a0735,2);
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
// guest 0x8a0737
{
Step s(m,0x8a0737,5);
s.store(0xa63264u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a073c
{
Step s(m,0x8a073c,5);
s.store(0xa63268u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a0741
{
Step s(m,0x8a0741,3);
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
// guest 0x8a0744
{
Step s(m,0x8a0744,1);
return s.ret(0);
}
}
Transfer fn_8a09c0(Machine& m,u32 pc){
switch(pc){
case 0x8a09c0:goto L8a09c0;
case 0x8a09cf:goto L8a09cf;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a09c0:
// guest 0x8a09c0
{
Step s(m,0x8a09c0,5);
s.put(0,4,s.load(0xa66498u,4));
s.retire();
}
// guest 0x8a09c5
{
Step s(m,0x8a09c5,2);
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
// guest 0x8a09c7
{
Step s(m,0x8a09c7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a09d2;
}
// guest 0x8a09c9
{
Step s(m,0x8a09c9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a09ca
{
Step s(m,0x8a09ca,5);
return s.call(0x8a09c0,0x694fc6,0x8a09cf);
}
L8a09cf:
// guest 0x8a09cf
{
Step s(m,0x8a09cf,3);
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
L8a09d2:
// guest 0x8a09d2
{
Step s(m,0x8a09d2,10);
s.store(0xa66498u,4,0x0u);
s.retire();
}
// guest 0x8a09dc
{
Step s(m,0x8a09dc,10);
s.store(0xa6649cu,4,0x0u);
s.retire();
}
// guest 0x8a09e6
{
Step s(m,0x8a09e6,10);
s.store(0xa664a0u,4,0x0u);
s.retire();
}
// guest 0x8a09f0
{
Step s(m,0x8a09f0,1);
return s.ret(0);
}
}
Transfer fn_8a0a00(Machine& m,u32 pc){
switch(pc){
case 0x8a0a00:goto L8a0a00;
case 0x8a0a0f:goto L8a0a0f;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a0a00:
// guest 0x8a0a00
{
Step s(m,0x8a0a00,5);
s.put(0,4,s.load(0xa664a8u,4));
s.retire();
}
// guest 0x8a0a05
{
Step s(m,0x8a0a05,2);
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
// guest 0x8a0a07
{
Step s(m,0x8a0a07,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a0a12;
}
// guest 0x8a0a09
{
Step s(m,0x8a0a09,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0a0a
{
Step s(m,0x8a0a0a,5);
return s.call(0x8a0a00,0x694fc6,0x8a0a0f);
}
L8a0a0f:
// guest 0x8a0a0f
{
Step s(m,0x8a0a0f,3);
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
L8a0a12:
// guest 0x8a0a12
{
Step s(m,0x8a0a12,10);
s.store(0xa664a8u,4,0x0u);
s.retire();
}
// guest 0x8a0a1c
{
Step s(m,0x8a0a1c,10);
s.store(0xa664acu,4,0x0u);
s.retire();
}
// guest 0x8a0a26
{
Step s(m,0x8a0a26,10);
s.store(0xa664b0u,4,0x0u);
s.retire();
}
// guest 0x8a0a30
{
Step s(m,0x8a0a30,1);
return s.ret(0);
}
}
Transfer fn_8a0a80(Machine& m,u32 pc){
switch(pc){
case 0x8a0a80:goto L8a0a80;
case 0x8a0a8f:goto L8a0a8f;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a0a80:
// guest 0x8a0a80
{
Step s(m,0x8a0a80,5);
s.put(0,4,s.load(0xa664b8u,4));
s.retire();
}
// guest 0x8a0a85
{
Step s(m,0x8a0a85,2);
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
// guest 0x8a0a87
{
Step s(m,0x8a0a87,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a0a92;
}
// guest 0x8a0a89
{
Step s(m,0x8a0a89,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0a8a
{
Step s(m,0x8a0a8a,5);
return s.call(0x8a0a80,0x694fc6,0x8a0a8f);
}
L8a0a8f:
// guest 0x8a0a8f
{
Step s(m,0x8a0a8f,3);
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
L8a0a92:
// guest 0x8a0a92
{
Step s(m,0x8a0a92,10);
s.store(0xa664b8u,4,0x0u);
s.retire();
}
// guest 0x8a0a9c
{
Step s(m,0x8a0a9c,10);
s.store(0xa664bcu,4,0x0u);
s.retire();
}
// guest 0x8a0aa6
{
Step s(m,0x8a0aa6,10);
s.store(0xa664c0u,4,0x0u);
s.retire();
}
// guest 0x8a0ab0
{
Step s(m,0x8a0ab0,1);
return s.ret(0);
}
}
Transfer fn_8a0b00(Machine& m,u32 pc){
switch(pc){
case 0x8a0b00:goto L8a0b00;
case 0x8a0b19:goto L8a0b19;
case 0x8a0b25:goto L8a0b25;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a0b00:
// guest 0x8a0b00
{
Step s(m,0x8a0b00,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0b01
{
Step s(m,0x8a0b01,5);
s.put(0,4,s.load(0xa6648cu,4));
s.retire();
}
// guest 0x8a0b06
{
Step s(m,0x8a0b06,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a0b08
{
Step s(m,0x8a0b08,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0b09
{
Step s(m,0x8a0b09,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0b0a
{
Step s(m,0x8a0b0a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a0b0e
{
Step s(m,0x8a0b0e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0b0f
{
Step s(m,0x8a0b0f,5);
s.put(4,4,0xa66488u);
s.retire();
}
// guest 0x8a0b14
{
Step s(m,0x8a0b14,5);
return s.call(0x8a0b00,0x5d0b70,0x8a0b19);
}
L8a0b19:
// guest 0x8a0b19
{
Step s(m,0x8a0b19,6);
s.put(4,4,s.load(0xa6648cu,4));
s.retire();
}
// guest 0x8a0b1f
{
Step s(m,0x8a0b1f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0b20
{
Step s(m,0x8a0b20,5);
return s.call(0x8a0b00,0x694fc6,0x8a0b25);
}
L8a0b25:
// guest 0x8a0b25
{
Step s(m,0x8a0b25,2);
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
// guest 0x8a0b27
{
Step s(m,0x8a0b27,5);
s.store(0xa6648cu,4,s.reg(0,4));
s.retire();
}
// guest 0x8a0b2c
{
Step s(m,0x8a0b2c,5);
s.store(0xa66490u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a0b31
{
Step s(m,0x8a0b31,3);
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
// guest 0x8a0b34
{
Step s(m,0x8a0b34,1);
return s.ret(0);
}
}
Transfer fn_8a0b40(Machine& m,u32 pc){
switch(pc){
case 0x8a0b40:goto L8a0b40;
case 0x8a0b60:goto L8a0b60;
case 0x8a0b6b:goto L8a0b6b;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a0b40:
// guest 0x8a0b40
{
Step s(m,0x8a0b40,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0b41
{
Step s(m,0x8a0b41,5);
s.put(0,4,s.load(0xa664ccu,4));
s.retire();
}
// guest 0x8a0b46
{
Step s(m,0x8a0b46,2);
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
// guest 0x8a0b48
{
Step s(m,0x8a0b48,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a0b6e;
}
// guest 0x8a0b4a
{
Step s(m,0x8a0b4a,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a0b4d
{
Step s(m,0x8a0b4d,6);
s.put(8,4,s.load(0xa664d0u,4));
s.retire();
}
// guest 0x8a0b53
{
Step s(m,0x8a0b53,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0b54
{
Step s(m,0x8a0b54,5);
[[maybe_unused]] const Word t0=0xa664c8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0b59
{
Step s(m,0x8a0b59,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0b5a
{
Step s(m,0x8a0b5a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0b5b
{
Step s(m,0x8a0b5b,5);
return s.call(0x8a0b40,0x5d1c80,0x8a0b60);
}
L8a0b60:
// guest 0x8a0b60
{
Step s(m,0x8a0b60,5);
s.put(0,4,s.load(0xa664ccu,4));
s.retire();
}
// guest 0x8a0b65
{
Step s(m,0x8a0b65,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0b66
{
Step s(m,0x8a0b66,5);
return s.call(0x8a0b40,0x694fc6,0x8a0b6b);
}
L8a0b6b:
// guest 0x8a0b6b
{
Step s(m,0x8a0b6b,3);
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
L8a0b6e:
// guest 0x8a0b6e
{
Step s(m,0x8a0b6e,10);
s.store(0xa664ccu,4,0x0u);
s.retire();
}
// guest 0x8a0b78
{
Step s(m,0x8a0b78,10);
s.store(0xa664d0u,4,0x0u);
s.retire();
}
// guest 0x8a0b82
{
Step s(m,0x8a0b82,10);
s.store(0xa664d4u,4,0x0u);
s.retire();
}
// guest 0x8a0b8c
{
Step s(m,0x8a0b8c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x8a0b8d
{
Step s(m,0x8a0b8d,1);
return s.ret(0);
}
}
Transfer fn_8a0c10(Machine& m,u32 pc){
switch(pc){
case 0x8a0c10:goto L8a0c10;
case 0x8a0c30:goto L8a0c30;
case 0x8a0c3b:goto L8a0c3b;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a0c10:
// guest 0x8a0c10
{
Step s(m,0x8a0c10,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0c11
{
Step s(m,0x8a0c11,5);
s.put(0,4,s.load(0xa66594u,4));
s.retire();
}
// guest 0x8a0c16
{
Step s(m,0x8a0c16,2);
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
// guest 0x8a0c18
{
Step s(m,0x8a0c18,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a0c3e;
}
// guest 0x8a0c1a
{
Step s(m,0x8a0c1a,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a0c1d
{
Step s(m,0x8a0c1d,6);
s.put(8,4,s.load(0xa66598u,4));
s.retire();
}
// guest 0x8a0c23
{
Step s(m,0x8a0c23,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0c24
{
Step s(m,0x8a0c24,5);
[[maybe_unused]] const Word t0=0xa66590u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0c29
{
Step s(m,0x8a0c29,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0c2a
{
Step s(m,0x8a0c2a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0c2b
{
Step s(m,0x8a0c2b,5);
return s.call(0x8a0c10,0x5cbee0,0x8a0c30);
}
L8a0c30:
// guest 0x8a0c30
{
Step s(m,0x8a0c30,5);
s.put(0,4,s.load(0xa66594u,4));
s.retire();
}
// guest 0x8a0c35
{
Step s(m,0x8a0c35,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0c36
{
Step s(m,0x8a0c36,5);
return s.call(0x8a0c10,0x694fc6,0x8a0c3b);
}
L8a0c3b:
// guest 0x8a0c3b
{
Step s(m,0x8a0c3b,3);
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
L8a0c3e:
// guest 0x8a0c3e
{
Step s(m,0x8a0c3e,10);
s.store(0xa66594u,4,0x0u);
s.retire();
}
// guest 0x8a0c48
{
Step s(m,0x8a0c48,10);
s.store(0xa66598u,4,0x0u);
s.retire();
}
// guest 0x8a0c52
{
Step s(m,0x8a0c52,10);
s.store(0xa6659cu,4,0x0u);
s.retire();
}
// guest 0x8a0c5c
{
Step s(m,0x8a0c5c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x8a0c5d
{
Step s(m,0x8a0c5d,1);
return s.ret(0);
}
}
Transfer fn_8a0c60(Machine& m,u32 pc){
switch(pc){
case 0x8a0c60:goto L8a0c60;
case 0x8a0c80:goto L8a0c80;
case 0x8a0c8b:goto L8a0c8b;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a0c60:
// guest 0x8a0c60
{
Step s(m,0x8a0c60,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0c61
{
Step s(m,0x8a0c61,5);
s.put(0,4,s.load(0xa665a4u,4));
s.retire();
}
// guest 0x8a0c66
{
Step s(m,0x8a0c66,2);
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
// guest 0x8a0c68
{
Step s(m,0x8a0c68,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a0c8e;
}
// guest 0x8a0c6a
{
Step s(m,0x8a0c6a,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a0c6d
{
Step s(m,0x8a0c6d,6);
s.put(8,4,s.load(0xa665a8u,4));
s.retire();
}
// guest 0x8a0c73
{
Step s(m,0x8a0c73,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0c74
{
Step s(m,0x8a0c74,5);
[[maybe_unused]] const Word t0=0xa665a0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0c79
{
Step s(m,0x8a0c79,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0c7a
{
Step s(m,0x8a0c7a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0c7b
{
Step s(m,0x8a0c7b,5);
return s.call(0x8a0c60,0x409c80,0x8a0c80);
}
L8a0c80:
// guest 0x8a0c80
{
Step s(m,0x8a0c80,5);
s.put(0,4,s.load(0xa665a4u,4));
s.retire();
}
// guest 0x8a0c85
{
Step s(m,0x8a0c85,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0c86
{
Step s(m,0x8a0c86,5);
return s.call(0x8a0c60,0x694fc6,0x8a0c8b);
}
L8a0c8b:
// guest 0x8a0c8b
{
Step s(m,0x8a0c8b,3);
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
L8a0c8e:
// guest 0x8a0c8e
{
Step s(m,0x8a0c8e,10);
s.store(0xa665a4u,4,0x0u);
s.retire();
}
// guest 0x8a0c98
{
Step s(m,0x8a0c98,10);
s.store(0xa665a8u,4,0x0u);
s.retire();
}
// guest 0x8a0ca2
{
Step s(m,0x8a0ca2,10);
s.store(0xa665acu,4,0x0u);
s.retire();
}
// guest 0x8a0cac
{
Step s(m,0x8a0cac,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x8a0cad
{
Step s(m,0x8a0cad,1);
return s.ret(0);
}
}
Transfer fn_8a0cb0(Machine& m,u32 pc){
switch(pc){
case 0x8a0cb0:goto L8a0cb0;
case 0x8a0cc9:goto L8a0cc9;
case 0x8a0cd5:goto L8a0cd5;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a0cb0:
// guest 0x8a0cb0
{
Step s(m,0x8a0cb0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0cb1
{
Step s(m,0x8a0cb1,5);
s.put(0,4,s.load(0xa665b4u,4));
s.retire();
}
// guest 0x8a0cb6
{
Step s(m,0x8a0cb6,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a0cb8
{
Step s(m,0x8a0cb8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0cb9
{
Step s(m,0x8a0cb9,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0cba
{
Step s(m,0x8a0cba,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a0cbe
{
Step s(m,0x8a0cbe,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0cbf
{
Step s(m,0x8a0cbf,5);
s.put(4,4,0xa665b0u);
s.retire();
}
// guest 0x8a0cc4
{
Step s(m,0x8a0cc4,5);
return s.call(0x8a0cb0,0x41de60,0x8a0cc9);
}
L8a0cc9:
// guest 0x8a0cc9
{
Step s(m,0x8a0cc9,6);
s.put(4,4,s.load(0xa665b4u,4));
s.retire();
}
// guest 0x8a0ccf
{
Step s(m,0x8a0ccf,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0cd0
{
Step s(m,0x8a0cd0,5);
return s.call(0x8a0cb0,0x694fc6,0x8a0cd5);
}
L8a0cd5:
// guest 0x8a0cd5
{
Step s(m,0x8a0cd5,2);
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
// guest 0x8a0cd7
{
Step s(m,0x8a0cd7,5);
s.store(0xa665b4u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a0cdc
{
Step s(m,0x8a0cdc,5);
s.store(0xa665b8u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a0ce1
{
Step s(m,0x8a0ce1,3);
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
// guest 0x8a0ce4
{
Step s(m,0x8a0ce4,1);
return s.ret(0);
}
}
Transfer fn_8a0dd0(Machine& m,u32 pc){
switch(pc){
case 0x8a0dd0:goto L8a0dd0;
case 0x8a0ddf:goto L8a0ddf;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a0dd0:
// guest 0x8a0dd0
{
Step s(m,0x8a0dd0,5);
s.put(0,4,s.load(0xa66600u,4));
s.retire();
}
// guest 0x8a0dd5
{
Step s(m,0x8a0dd5,2);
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
// guest 0x8a0dd7
{
Step s(m,0x8a0dd7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a0de2;
}
// guest 0x8a0dd9
{
Step s(m,0x8a0dd9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0dda
{
Step s(m,0x8a0dda,5);
return s.call(0x8a0dd0,0x694fc6,0x8a0ddf);
}
L8a0ddf:
// guest 0x8a0ddf
{
Step s(m,0x8a0ddf,3);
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
L8a0de2:
// guest 0x8a0de2
{
Step s(m,0x8a0de2,10);
s.store(0xa66600u,4,0x0u);
s.retire();
}
// guest 0x8a0dec
{
Step s(m,0x8a0dec,10);
s.store(0xa66604u,4,0x0u);
s.retire();
}
// guest 0x8a0df6
{
Step s(m,0x8a0df6,10);
s.store(0xa66608u,4,0x0u);
s.retire();
}
// guest 0x8a0e00
{
Step s(m,0x8a0e00,1);
return s.ret(0);
}
}
Transfer fn_8a0e10(Machine& m,u32 pc){
switch(pc){
case 0x8a0e10:goto L8a0e10;
case 0x8a0e22:goto L8a0e22;
case 0x8a0e41:goto L8a0e41;
case 0x8a0e4c:goto L8a0e4c;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a0e10:
// guest 0x8a0e10
{
Step s(m,0x8a0e10,5);
s.put(0,4,s.load(0xa66624u,4));
s.retire();
}
// guest 0x8a0e15
{
Step s(m,0x8a0e15,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0e16
{
Step s(m,0x8a0e16,2);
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
// guest 0x8a0e18
{
Step s(m,0x8a0e18,2);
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
// guest 0x8a0e1a
{
Step s(m,0x8a0e1a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a0e25;
}
// guest 0x8a0e1c
{
Step s(m,0x8a0e1c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0e1d
{
Step s(m,0x8a0e1d,5);
return s.call(0x8a0e10,0x694fc6,0x8a0e22);
}
L8a0e22:
// guest 0x8a0e22
{
Step s(m,0x8a0e22,3);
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
L8a0e25:
// guest 0x8a0e25
{
Step s(m,0x8a0e25,5);
s.put(4,4,0xa66614u);
s.retire();
}
// guest 0x8a0e2a
{
Step s(m,0x8a0e2a,6);
s.store(0xa66624u,4,s.reg(24,4));
s.retire();
}
// guest 0x8a0e30
{
Step s(m,0x8a0e30,6);
s.store(0xa66628u,4,s.reg(24,4));
s.retire();
}
// guest 0x8a0e36
{
Step s(m,0x8a0e36,6);
s.store(0xa6662cu,4,s.reg(24,4));
s.retire();
}
// guest 0x8a0e3c
{
Step s(m,0x8a0e3c,5);
return s.call(0x8a0e10,0x5e19a0,0x8a0e41);
}
L8a0e41:
// guest 0x8a0e41
{
Step s(m,0x8a0e41,5);
s.put(0,4,s.load(0xa66618u,4));
s.retire();
}
// guest 0x8a0e46
{
Step s(m,0x8a0e46,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0e47
{
Step s(m,0x8a0e47,5);
return s.call(0x8a0e10,0x694fc6,0x8a0e4c);
}
L8a0e4c:
// guest 0x8a0e4c
{
Step s(m,0x8a0e4c,3);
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
// guest 0x8a0e4f
{
Step s(m,0x8a0e4f,6);
s.store(0xa66618u,4,s.reg(24,4));
s.retire();
}
// guest 0x8a0e55
{
Step s(m,0x8a0e55,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x8a0e56
{
Step s(m,0x8a0e56,1);
return s.ret(0);
}
}
Transfer fn_8a0ed0(Machine& m,u32 pc){
switch(pc){
case 0x8a0ed0:goto L8a0ed0;
case 0x8a0ee2:goto L8a0ee2;
case 0x8a0f01:goto L8a0f01;
case 0x8a0f0c:goto L8a0f0c;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a0ed0:
// guest 0x8a0ed0
{
Step s(m,0x8a0ed0,5);
s.put(0,4,s.load(0xa66948u,4));
s.retire();
}
// guest 0x8a0ed5
{
Step s(m,0x8a0ed5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0ed6
{
Step s(m,0x8a0ed6,2);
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
// guest 0x8a0ed8
{
Step s(m,0x8a0ed8,2);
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
// guest 0x8a0eda
{
Step s(m,0x8a0eda,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a0ee5;
}
// guest 0x8a0edc
{
Step s(m,0x8a0edc,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0edd
{
Step s(m,0x8a0edd,5);
return s.call(0x8a0ed0,0x694fc6,0x8a0ee2);
}
L8a0ee2:
// guest 0x8a0ee2
{
Step s(m,0x8a0ee2,3);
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
L8a0ee5:
// guest 0x8a0ee5
{
Step s(m,0x8a0ee5,5);
s.put(4,4,0xa66938u);
s.retire();
}
// guest 0x8a0eea
{
Step s(m,0x8a0eea,6);
s.store(0xa66948u,4,s.reg(24,4));
s.retire();
}
// guest 0x8a0ef0
{
Step s(m,0x8a0ef0,6);
s.store(0xa6694cu,4,s.reg(24,4));
s.retire();
}
// guest 0x8a0ef6
{
Step s(m,0x8a0ef6,6);
s.store(0xa66950u,4,s.reg(24,4));
s.retire();
}
// guest 0x8a0efc
{
Step s(m,0x8a0efc,5);
return s.call(0x8a0ed0,0x7dd450,0x8a0f01);
}
L8a0f01:
// guest 0x8a0f01
{
Step s(m,0x8a0f01,5);
s.put(0,4,s.load(0xa6693cu,4));
s.retire();
}
// guest 0x8a0f06
{
Step s(m,0x8a0f06,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0f07
{
Step s(m,0x8a0f07,5);
return s.call(0x8a0ed0,0x694fc6,0x8a0f0c);
}
L8a0f0c:
// guest 0x8a0f0c
{
Step s(m,0x8a0f0c,3);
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
// guest 0x8a0f0f
{
Step s(m,0x8a0f0f,6);
s.store(0xa6693cu,4,s.reg(24,4));
s.retire();
}
// guest 0x8a0f15
{
Step s(m,0x8a0f15,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x8a0f16
{
Step s(m,0x8a0f16,1);
return s.ret(0);
}
}
Transfer fn_8a0f90(Machine& m,u32 pc){
switch(pc){
case 0x8a0f90:goto L8a0f90;
case 0x8a0fa9:goto L8a0fa9;
case 0x8a0fb5:goto L8a0fb5;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a0f90:
// guest 0x8a0f90
{
Step s(m,0x8a0f90,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0f91
{
Step s(m,0x8a0f91,5);
s.put(0,4,s.load(0xa66eb4u,4));
s.retire();
}
// guest 0x8a0f96
{
Step s(m,0x8a0f96,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a0f98
{
Step s(m,0x8a0f98,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0f99
{
Step s(m,0x8a0f99,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0f9a
{
Step s(m,0x8a0f9a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a0f9e
{
Step s(m,0x8a0f9e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0f9f
{
Step s(m,0x8a0f9f,5);
s.put(4,4,0xa66eb0u);
s.retire();
}
// guest 0x8a0fa4
{
Step s(m,0x8a0fa4,5);
return s.call(0x8a0f90,0x5f7e30,0x8a0fa9);
}
L8a0fa9:
// guest 0x8a0fa9
{
Step s(m,0x8a0fa9,6);
s.put(4,4,s.load(0xa66eb4u,4));
s.retire();
}
// guest 0x8a0faf
{
Step s(m,0x8a0faf,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a0fb0
{
Step s(m,0x8a0fb0,5);
return s.call(0x8a0f90,0x694fc6,0x8a0fb5);
}
L8a0fb5:
// guest 0x8a0fb5
{
Step s(m,0x8a0fb5,2);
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
// guest 0x8a0fb7
{
Step s(m,0x8a0fb7,5);
s.store(0xa66eb4u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a0fbc
{
Step s(m,0x8a0fbc,5);
s.store(0xa66eb8u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a0fc1
{
Step s(m,0x8a0fc1,3);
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
// guest 0x8a0fc4
{
Step s(m,0x8a0fc4,1);
return s.ret(0);
}
}
Transfer fn_8a12e0(Machine& m,u32 pc){
switch(pc){
case 0x8a12e0:goto L8a12e0;
case 0x8a12f2:goto L8a12f2;
case 0x8a1311:goto L8a1311;
case 0x8a131c:goto L8a131c;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a12e0:
// guest 0x8a12e0
{
Step s(m,0x8a12e0,5);
s.put(0,4,s.load(0xa66ef4u,4));
s.retire();
}
// guest 0x8a12e5
{
Step s(m,0x8a12e5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a12e6
{
Step s(m,0x8a12e6,2);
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
// guest 0x8a12e8
{
Step s(m,0x8a12e8,2);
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
// guest 0x8a12ea
{
Step s(m,0x8a12ea,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a12f5;
}
// guest 0x8a12ec
{
Step s(m,0x8a12ec,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a12ed
{
Step s(m,0x8a12ed,5);
return s.call(0x8a12e0,0x694fc6,0x8a12f2);
}
L8a12f2:
// guest 0x8a12f2
{
Step s(m,0x8a12f2,3);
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
L8a12f5:
// guest 0x8a12f5
{
Step s(m,0x8a12f5,5);
s.put(4,4,0xa66ee4u);
s.retire();
}
// guest 0x8a12fa
{
Step s(m,0x8a12fa,6);
s.store(0xa66ef4u,4,s.reg(24,4));
s.retire();
}
// guest 0x8a1300
{
Step s(m,0x8a1300,6);
s.store(0xa66ef8u,4,s.reg(24,4));
s.retire();
}
// guest 0x8a1306
{
Step s(m,0x8a1306,6);
s.store(0xa66efcu,4,s.reg(24,4));
s.retire();
}
// guest 0x8a130c
{
Step s(m,0x8a130c,5);
return s.call(0x8a12e0,0x7dd450,0x8a1311);
}
L8a1311:
// guest 0x8a1311
{
Step s(m,0x8a1311,5);
s.put(0,4,s.load(0xa66ee8u,4));
s.retire();
}
// guest 0x8a1316
{
Step s(m,0x8a1316,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1317
{
Step s(m,0x8a1317,5);
return s.call(0x8a12e0,0x694fc6,0x8a131c);
}
L8a131c:
// guest 0x8a131c
{
Step s(m,0x8a131c,3);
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
// guest 0x8a131f
{
Step s(m,0x8a131f,6);
s.store(0xa66ee8u,4,s.reg(24,4));
s.retire();
}
// guest 0x8a1325
{
Step s(m,0x8a1325,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x8a1326
{
Step s(m,0x8a1326,1);
return s.ret(0);
}
}
Transfer fn_8a13a0(Machine& m,u32 pc){
switch(pc){
case 0x8a13a0:goto L8a13a0;
case 0x8a13b9:goto L8a13b9;
case 0x8a13c5:goto L8a13c5;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a13a0:
// guest 0x8a13a0
{
Step s(m,0x8a13a0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a13a1
{
Step s(m,0x8a13a1,5);
s.put(0,4,s.load(0xa67610u,4));
s.retire();
}
// guest 0x8a13a6
{
Step s(m,0x8a13a6,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a13a8
{
Step s(m,0x8a13a8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a13a9
{
Step s(m,0x8a13a9,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a13aa
{
Step s(m,0x8a13aa,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a13ae
{
Step s(m,0x8a13ae,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a13af
{
Step s(m,0x8a13af,5);
s.put(4,4,0xa6760cu);
s.retire();
}
// guest 0x8a13b4
{
Step s(m,0x8a13b4,5);
return s.call(0x8a13a0,0x60e770,0x8a13b9);
}
L8a13b9:
// guest 0x8a13b9
{
Step s(m,0x8a13b9,6);
s.put(4,4,s.load(0xa67610u,4));
s.retire();
}
// guest 0x8a13bf
{
Step s(m,0x8a13bf,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a13c0
{
Step s(m,0x8a13c0,5);
return s.call(0x8a13a0,0x694fc6,0x8a13c5);
}
L8a13c5:
// guest 0x8a13c5
{
Step s(m,0x8a13c5,2);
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
// guest 0x8a13c7
{
Step s(m,0x8a13c7,5);
s.store(0xa67610u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a13cc
{
Step s(m,0x8a13cc,5);
s.store(0xa67614u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a13d1
{
Step s(m,0x8a13d1,3);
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
// guest 0x8a13d4
{
Step s(m,0x8a13d4,1);
return s.ret(0);
}
}
Transfer fn_8a13e0(Machine& m,u32 pc){
switch(pc){
case 0x8a13e0:goto L8a13e0;
case 0x8a13ef:goto L8a13ef;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a13e0:
// guest 0x8a13e0
{
Step s(m,0x8a13e0,5);
s.put(0,4,s.load(0xa6761cu,4));
s.retire();
}
// guest 0x8a13e5
{
Step s(m,0x8a13e5,2);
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
// guest 0x8a13e7
{
Step s(m,0x8a13e7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a13f2;
}
// guest 0x8a13e9
{
Step s(m,0x8a13e9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a13ea
{
Step s(m,0x8a13ea,5);
return s.call(0x8a13e0,0x694fc6,0x8a13ef);
}
L8a13ef:
// guest 0x8a13ef
{
Step s(m,0x8a13ef,3);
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
L8a13f2:
// guest 0x8a13f2
{
Step s(m,0x8a13f2,10);
s.store(0xa6761cu,4,0x0u);
s.retire();
}
// guest 0x8a13fc
{
Step s(m,0x8a13fc,10);
s.store(0xa67620u,4,0x0u);
s.retire();
}
// guest 0x8a1406
{
Step s(m,0x8a1406,10);
s.store(0xa67624u,4,0x0u);
s.retire();
}
// guest 0x8a1410
{
Step s(m,0x8a1410,1);
return s.ret(0);
}
}
Transfer fn_8a1550(Machine& m,u32 pc){
switch(pc){
case 0x8a1550:goto L8a1550;
case 0x8a1570:goto L8a1570;
case 0x8a157b:goto L8a157b;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a1550:
// guest 0x8a1550
{
Step s(m,0x8a1550,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1551
{
Step s(m,0x8a1551,5);
s.put(0,4,s.load(0xa67640u,4));
s.retire();
}
// guest 0x8a1556
{
Step s(m,0x8a1556,2);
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
// guest 0x8a1558
{
Step s(m,0x8a1558,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a157e;
}
// guest 0x8a155a
{
Step s(m,0x8a155a,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a155d
{
Step s(m,0x8a155d,6);
s.put(8,4,s.load(0xa67644u,4));
s.retire();
}
// guest 0x8a1563
{
Step s(m,0x8a1563,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1564
{
Step s(m,0x8a1564,5);
[[maybe_unused]] const Word t0=0xa6763cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1569
{
Step s(m,0x8a1569,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a156a
{
Step s(m,0x8a156a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a156b
{
Step s(m,0x8a156b,5);
return s.call(0x8a1550,0x6150f0,0x8a1570);
}
L8a1570:
// guest 0x8a1570
{
Step s(m,0x8a1570,5);
s.put(0,4,s.load(0xa67640u,4));
s.retire();
}
// guest 0x8a1575
{
Step s(m,0x8a1575,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1576
{
Step s(m,0x8a1576,5);
return s.call(0x8a1550,0x694fc6,0x8a157b);
}
L8a157b:
// guest 0x8a157b
{
Step s(m,0x8a157b,3);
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
L8a157e:
// guest 0x8a157e
{
Step s(m,0x8a157e,10);
s.store(0xa67640u,4,0x0u);
s.retire();
}
// guest 0x8a1588
{
Step s(m,0x8a1588,10);
s.store(0xa67644u,4,0x0u);
s.retire();
}
// guest 0x8a1592
{
Step s(m,0x8a1592,10);
s.store(0xa67648u,4,0x0u);
s.retire();
}
// guest 0x8a159c
{
Step s(m,0x8a159c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x8a159d
{
Step s(m,0x8a159d,1);
return s.ret(0);
}
}
Transfer fn_8a15a0(Machine& m,u32 pc){
switch(pc){
case 0x8a15a0:goto L8a15a0;
case 0x8a15b9:goto L8a15b9;
case 0x8a15c5:goto L8a15c5;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a15a0:
// guest 0x8a15a0
{
Step s(m,0x8a15a0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a15a1
{
Step s(m,0x8a15a1,5);
s.put(0,4,s.load(0xa67b10u,4));
s.retire();
}
// guest 0x8a15a6
{
Step s(m,0x8a15a6,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a15a8
{
Step s(m,0x8a15a8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a15a9
{
Step s(m,0x8a15a9,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a15aa
{
Step s(m,0x8a15aa,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a15ae
{
Step s(m,0x8a15ae,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a15af
{
Step s(m,0x8a15af,5);
s.put(4,4,0xa67b0cu);
s.retire();
}
// guest 0x8a15b4
{
Step s(m,0x8a15b4,5);
return s.call(0x8a15a0,0x61b320,0x8a15b9);
}
L8a15b9:
// guest 0x8a15b9
{
Step s(m,0x8a15b9,6);
s.put(4,4,s.load(0xa67b10u,4));
s.retire();
}
// guest 0x8a15bf
{
Step s(m,0x8a15bf,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a15c0
{
Step s(m,0x8a15c0,5);
return s.call(0x8a15a0,0x694fc6,0x8a15c5);
}
L8a15c5:
// guest 0x8a15c5
{
Step s(m,0x8a15c5,2);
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
// guest 0x8a15c7
{
Step s(m,0x8a15c7,5);
s.store(0xa67b10u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a15cc
{
Step s(m,0x8a15cc,5);
s.store(0xa67b14u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a15d1
{
Step s(m,0x8a15d1,3);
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
// guest 0x8a15d4
{
Step s(m,0x8a15d4,1);
return s.ret(0);
}
}
Transfer fn_8a15f0(Machine& m,u32 pc){
switch(pc){
case 0x8a15f0:goto L8a15f0;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a15f0:
// guest 0x8a15f0
{
Step s(m,0x8a15f0,10);
s.store(0xa11684u,4,0x8c63b0u);
s.retire();
}
// guest 0x8a15fa
{
Step s(m,0x8a15fa,1);
return s.ret(0);
}
}
Transfer fn_8a1640(Machine& m,u32 pc){
switch(pc){
case 0x8a1640:goto L8a1640;
case 0x8a164f:goto L8a164f;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a1640:
// guest 0x8a1640
{
Step s(m,0x8a1640,5);
s.put(0,4,s.load(0xa67becu,4));
s.retire();
}
// guest 0x8a1645
{
Step s(m,0x8a1645,2);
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
// guest 0x8a1647
{
Step s(m,0x8a1647,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a1652;
}
// guest 0x8a1649
{
Step s(m,0x8a1649,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a164a
{
Step s(m,0x8a164a,5);
return s.call(0x8a1640,0x694fc6,0x8a164f);
}
L8a164f:
// guest 0x8a164f
{
Step s(m,0x8a164f,3);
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
L8a1652:
// guest 0x8a1652
{
Step s(m,0x8a1652,10);
s.store(0xa67becu,4,0x0u);
s.retire();
}
// guest 0x8a165c
{
Step s(m,0x8a165c,10);
s.store(0xa67bf0u,4,0x0u);
s.retire();
}
// guest 0x8a1666
{
Step s(m,0x8a1666,10);
s.store(0xa67bf4u,4,0x0u);
s.retire();
}
// guest 0x8a1670
{
Step s(m,0x8a1670,1);
return s.ret(0);
}
}
Transfer fn_8a16d0(Machine& m,u32 pc){
switch(pc){
case 0x8a16d0:goto L8a16d0;
case 0x8a16e6:goto L8a16e6;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a16d0:
// guest 0x8a16d0
{
Step s(m,0x8a16d0,5);
[[maybe_unused]] const Word t0=0x4055b0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a16d5
{
Step s(m,0x8a16d5,5);
[[maybe_unused]] const Word t0=0x10fu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a16da
{
Step s(m,0x8a16da,2);
[[maybe_unused]] const Word t0=0x8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a16dc
{
Step s(m,0x8a16dc,5);
[[maybe_unused]] const Word t0=0xa68920u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a16e1
{
Step s(m,0x8a16e1,5);
return s.call(0x8a16d0,0x695149,0x8a16e6);
}
L8a16e6:
// guest 0x8a16e6
{
Step s(m,0x8a16e6,1);
return s.ret(0);
}
}
Transfer fn_8a1700(Machine& m,u32 pc){
switch(pc){
case 0x8a1700:goto L8a1700;
case 0x8a1719:goto L8a1719;
case 0x8a1725:goto L8a1725;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a1700:
// guest 0x8a1700
{
Step s(m,0x8a1700,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1701
{
Step s(m,0x8a1701,5);
s.put(0,4,s.load(0xa691d8u,4));
s.retire();
}
// guest 0x8a1706
{
Step s(m,0x8a1706,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a1708
{
Step s(m,0x8a1708,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1709
{
Step s(m,0x8a1709,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a170a
{
Step s(m,0x8a170a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a170e
{
Step s(m,0x8a170e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a170f
{
Step s(m,0x8a170f,5);
s.put(4,4,0xa691d4u);
s.retire();
}
// guest 0x8a1714
{
Step s(m,0x8a1714,5);
return s.call(0x8a1700,0x62da40,0x8a1719);
}
L8a1719:
// guest 0x8a1719
{
Step s(m,0x8a1719,6);
s.put(4,4,s.load(0xa691d8u,4));
s.retire();
}
// guest 0x8a171f
{
Step s(m,0x8a171f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1720
{
Step s(m,0x8a1720,5);
return s.call(0x8a1700,0x694fc6,0x8a1725);
}
L8a1725:
// guest 0x8a1725
{
Step s(m,0x8a1725,2);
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
// guest 0x8a1727
{
Step s(m,0x8a1727,5);
s.store(0xa691d8u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a172c
{
Step s(m,0x8a172c,5);
s.store(0xa691dcu,4,s.reg(0,4));
s.retire();
}
// guest 0x8a1731
{
Step s(m,0x8a1731,3);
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
// guest 0x8a1734
{
Step s(m,0x8a1734,1);
return s.ret(0);
}
}
Transfer fn_8a19f0(Machine& m,u32 pc){
switch(pc){
case 0x8a19f0:goto L8a19f0;
case 0x8a19ff:goto L8a19ff;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a19f0:
// guest 0x8a19f0
{
Step s(m,0x8a19f0,5);
s.put(0,4,s.load(0xa69a24u,4));
s.retire();
}
// guest 0x8a19f5
{
Step s(m,0x8a19f5,2);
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
// guest 0x8a19f7
{
Step s(m,0x8a19f7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a1a02;
}
// guest 0x8a19f9
{
Step s(m,0x8a19f9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a19fa
{
Step s(m,0x8a19fa,5);
return s.call(0x8a19f0,0x694fc6,0x8a19ff);
}
L8a19ff:
// guest 0x8a19ff
{
Step s(m,0x8a19ff,3);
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
L8a1a02:
// guest 0x8a1a02
{
Step s(m,0x8a1a02,10);
s.store(0xa69a24u,4,0x0u);
s.retire();
}
// guest 0x8a1a0c
{
Step s(m,0x8a1a0c,10);
s.store(0xa69a28u,4,0x0u);
s.retire();
}
// guest 0x8a1a16
{
Step s(m,0x8a1a16,10);
s.store(0xa69a2cu,4,0x0u);
s.retire();
}
// guest 0x8a1a20
{
Step s(m,0x8a1a20,1);
return s.ret(0);
}
}
Transfer fn_8a1a30(Machine& m,u32 pc){
switch(pc){
case 0x8a1a30:goto L8a1a30;
case 0x8a1a42:goto L8a1a42;
case 0x8a1a61:goto L8a1a61;
case 0x8a1a6c:goto L8a1a6c;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a1a30:
// guest 0x8a1a30
{
Step s(m,0x8a1a30,5);
s.put(0,4,s.load(0xa69a0cu,4));
s.retire();
}
// guest 0x8a1a35
{
Step s(m,0x8a1a35,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1a36
{
Step s(m,0x8a1a36,2);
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
// guest 0x8a1a38
{
Step s(m,0x8a1a38,2);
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
// guest 0x8a1a3a
{
Step s(m,0x8a1a3a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a1a45;
}
// guest 0x8a1a3c
{
Step s(m,0x8a1a3c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1a3d
{
Step s(m,0x8a1a3d,5);
return s.call(0x8a1a30,0x694fc6,0x8a1a42);
}
L8a1a42:
// guest 0x8a1a42
{
Step s(m,0x8a1a42,3);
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
L8a1a45:
// guest 0x8a1a45
{
Step s(m,0x8a1a45,5);
s.put(4,4,0xa699fcu);
s.retire();
}
// guest 0x8a1a4a
{
Step s(m,0x8a1a4a,6);
s.store(0xa69a0cu,4,s.reg(24,4));
s.retire();
}
// guest 0x8a1a50
{
Step s(m,0x8a1a50,6);
s.store(0xa69a10u,4,s.reg(24,4));
s.retire();
}
// guest 0x8a1a56
{
Step s(m,0x8a1a56,6);
s.store(0xa69a14u,4,s.reg(24,4));
s.retire();
}
// guest 0x8a1a5c
{
Step s(m,0x8a1a5c,5);
return s.call(0x8a1a30,0x7dd450,0x8a1a61);
}
L8a1a61:
// guest 0x8a1a61
{
Step s(m,0x8a1a61,5);
s.put(0,4,s.load(0xa69a00u,4));
s.retire();
}
// guest 0x8a1a66
{
Step s(m,0x8a1a66,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1a67
{
Step s(m,0x8a1a67,5);
return s.call(0x8a1a30,0x694fc6,0x8a1a6c);
}
L8a1a6c:
// guest 0x8a1a6c
{
Step s(m,0x8a1a6c,3);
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
// guest 0x8a1a6f
{
Step s(m,0x8a1a6f,6);
s.store(0xa69a00u,4,s.reg(24,4));
s.retire();
}
// guest 0x8a1a75
{
Step s(m,0x8a1a75,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x8a1a76
{
Step s(m,0x8a1a76,1);
return s.ret(0);
}
}
Transfer fn_8a1b80(Machine& m,u32 pc){
switch(pc){
case 0x8a1b80:goto L8a1b80;
case 0x8a1b93:goto L8a1b93;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a1b80:
// guest 0x8a1b80
{
Step s(m,0x8a1b80,5);
[[maybe_unused]] const Word t0=0x43b810u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1b85
{
Step s(m,0x8a1b85,2);
[[maybe_unused]] const Word t0=0x3fu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1b87
{
Step s(m,0x8a1b87,2);
[[maybe_unused]] const Word t0=0x4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1b89
{
Step s(m,0x8a1b89,5);
[[maybe_unused]] const Word t0=0xa6a150u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1b8e
{
Step s(m,0x8a1b8e,5);
return s.call(0x8a1b80,0x695149,0x8a1b93);
}
L8a1b93:
// guest 0x8a1b93
{
Step s(m,0x8a1b93,1);
return s.ret(0);
}
}
Transfer fn_8a1ba0(Machine& m,u32 pc){
switch(pc){
case 0x8a1ba0:goto L8a1ba0;
case 0x8a1bb9:goto L8a1bb9;
case 0x8a1bc5:goto L8a1bc5;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a1ba0:
// guest 0x8a1ba0
{
Step s(m,0x8a1ba0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1ba1
{
Step s(m,0x8a1ba1,5);
s.put(0,4,s.load(0xa69ba8u,4));
s.retire();
}
// guest 0x8a1ba6
{
Step s(m,0x8a1ba6,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a1ba8
{
Step s(m,0x8a1ba8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1ba9
{
Step s(m,0x8a1ba9,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1baa
{
Step s(m,0x8a1baa,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a1bae
{
Step s(m,0x8a1bae,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1baf
{
Step s(m,0x8a1baf,5);
s.put(4,4,0xa69ba4u);
s.retire();
}
// guest 0x8a1bb4
{
Step s(m,0x8a1bb4,5);
return s.call(0x8a1ba0,0x6693f0,0x8a1bb9);
}
L8a1bb9:
// guest 0x8a1bb9
{
Step s(m,0x8a1bb9,6);
s.put(4,4,s.load(0xa69ba8u,4));
s.retire();
}
// guest 0x8a1bbf
{
Step s(m,0x8a1bbf,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1bc0
{
Step s(m,0x8a1bc0,5);
return s.call(0x8a1ba0,0x694fc6,0x8a1bc5);
}
L8a1bc5:
// guest 0x8a1bc5
{
Step s(m,0x8a1bc5,2);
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
// guest 0x8a1bc7
{
Step s(m,0x8a1bc7,5);
s.store(0xa69ba8u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a1bcc
{
Step s(m,0x8a1bcc,5);
s.store(0xa69bacu,4,s.reg(0,4));
s.retire();
}
// guest 0x8a1bd1
{
Step s(m,0x8a1bd1,3);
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
// guest 0x8a1bd4
{
Step s(m,0x8a1bd4,1);
return s.ret(0);
}
}
Transfer fn_8a1be0(Machine& m,u32 pc){
switch(pc){
case 0x8a1be0:goto L8a1be0;
case 0x8a1bf9:goto L8a1bf9;
case 0x8a1c05:goto L8a1c05;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a1be0:
// guest 0x8a1be0
{
Step s(m,0x8a1be0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1be1
{
Step s(m,0x8a1be1,5);
s.put(0,4,s.load(0xa69c18u,4));
s.retire();
}
// guest 0x8a1be6
{
Step s(m,0x8a1be6,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a1be8
{
Step s(m,0x8a1be8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1be9
{
Step s(m,0x8a1be9,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1bea
{
Step s(m,0x8a1bea,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a1bee
{
Step s(m,0x8a1bee,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1bef
{
Step s(m,0x8a1bef,5);
s.put(4,4,0xa69c14u);
s.retire();
}
// guest 0x8a1bf4
{
Step s(m,0x8a1bf4,5);
return s.call(0x8a1be0,0x6694b0,0x8a1bf9);
}
L8a1bf9:
// guest 0x8a1bf9
{
Step s(m,0x8a1bf9,6);
s.put(4,4,s.load(0xa69c18u,4));
s.retire();
}
// guest 0x8a1bff
{
Step s(m,0x8a1bff,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1c00
{
Step s(m,0x8a1c00,5);
return s.call(0x8a1be0,0x694fc6,0x8a1c05);
}
L8a1c05:
// guest 0x8a1c05
{
Step s(m,0x8a1c05,2);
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
// guest 0x8a1c07
{
Step s(m,0x8a1c07,5);
s.store(0xa69c18u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a1c0c
{
Step s(m,0x8a1c0c,5);
s.store(0xa69c1cu,4,s.reg(0,4));
s.retire();
}
// guest 0x8a1c11
{
Step s(m,0x8a1c11,3);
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
// guest 0x8a1c14
{
Step s(m,0x8a1c14,1);
return s.ret(0);
}
}
Transfer fn_8a1c20(Machine& m,u32 pc){
switch(pc){
case 0x8a1c20:goto L8a1c20;
case 0x8a1c39:goto L8a1c39;
case 0x8a1c45:goto L8a1c45;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a1c20:
// guest 0x8a1c20
{
Step s(m,0x8a1c20,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1c21
{
Step s(m,0x8a1c21,5);
s.put(0,4,s.load(0xa69c78u,4));
s.retire();
}
// guest 0x8a1c26
{
Step s(m,0x8a1c26,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a1c28
{
Step s(m,0x8a1c28,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1c29
{
Step s(m,0x8a1c29,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1c2a
{
Step s(m,0x8a1c2a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a1c2e
{
Step s(m,0x8a1c2e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1c2f
{
Step s(m,0x8a1c2f,5);
s.put(4,4,0xa69c74u);
s.retire();
}
// guest 0x8a1c34
{
Step s(m,0x8a1c34,5);
return s.call(0x8a1c20,0x669570,0x8a1c39);
}
L8a1c39:
// guest 0x8a1c39
{
Step s(m,0x8a1c39,6);
s.put(4,4,s.load(0xa69c78u,4));
s.retire();
}
// guest 0x8a1c3f
{
Step s(m,0x8a1c3f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a1c40
{
Step s(m,0x8a1c40,5);
return s.call(0x8a1c20,0x694fc6,0x8a1c45);
}
L8a1c45:
// guest 0x8a1c45
{
Step s(m,0x8a1c45,2);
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
// guest 0x8a1c47
{
Step s(m,0x8a1c47,5);
s.store(0xa69c78u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a1c4c
{
Step s(m,0x8a1c4c,5);
s.store(0xa69c7cu,4,s.reg(0,4));
s.retire();
}
// guest 0x8a1c51
{
Step s(m,0x8a1c51,3);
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
// guest 0x8a1c54
{
Step s(m,0x8a1c54,1);
return s.ret(0);
}
}
Transfer fn_8a2010(Machine& m,u32 pc){
switch(pc){
case 0x8a2010:goto L8a2010;
case 0x8a2029:goto L8a2029;
case 0x8a2035:goto L8a2035;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a2010:
// guest 0x8a2010
{
Step s(m,0x8a2010,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2011
{
Step s(m,0x8a2011,5);
s.put(0,4,s.load(0xa6b068u,4));
s.retire();
}
// guest 0x8a2016
{
Step s(m,0x8a2016,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a2018
{
Step s(m,0x8a2018,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2019
{
Step s(m,0x8a2019,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a201a
{
Step s(m,0x8a201a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a201e
{
Step s(m,0x8a201e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a201f
{
Step s(m,0x8a201f,5);
s.put(4,4,0xa6b064u);
s.retire();
}
// guest 0x8a2024
{
Step s(m,0x8a2024,5);
return s.call(0x8a2010,0x6918b0,0x8a2029);
}
L8a2029:
// guest 0x8a2029
{
Step s(m,0x8a2029,6);
s.put(4,4,s.load(0xa6b068u,4));
s.retire();
}
// guest 0x8a202f
{
Step s(m,0x8a202f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2030
{
Step s(m,0x8a2030,5);
return s.call(0x8a2010,0x694fc6,0x8a2035);
}
L8a2035:
// guest 0x8a2035
{
Step s(m,0x8a2035,2);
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
// guest 0x8a2037
{
Step s(m,0x8a2037,5);
s.store(0xa6b068u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a203c
{
Step s(m,0x8a203c,5);
s.store(0xa6b06cu,4,s.reg(0,4));
s.retire();
}
// guest 0x8a2041
{
Step s(m,0x8a2041,3);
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
// guest 0x8a2044
{
Step s(m,0x8a2044,1);
return s.ret(0);
}
}
Transfer fn_8a2070(Machine& m,u32 pc){
switch(pc){
case 0x8a2070:goto L8a2070;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a2070:
// guest 0x8a2070
{
Step s(m,0x8a2070,10);
s.store(0xa141c0u,4,0x8bdf18u);
s.retire();
}
// guest 0x8a207a
{
Step s(m,0x8a207a,1);
return s.ret(0);
}
}
Transfer fn_8a20c0(Machine& m,u32 pc){
switch(pc){
case 0x8a20c0:goto L8a20c0;
case 0x8a20cf:goto L8a20cf;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a20c0:
// guest 0x8a20c0
{
Step s(m,0x8a20c0,5);
s.put(0,4,s.load(0xa6b450u,4));
s.retire();
}
// guest 0x8a20c5
{
Step s(m,0x8a20c5,2);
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
// guest 0x8a20c7
{
Step s(m,0x8a20c7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a20d2;
}
// guest 0x8a20c9
{
Step s(m,0x8a20c9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a20ca
{
Step s(m,0x8a20ca,5);
return s.call(0x8a20c0,0x694fc6,0x8a20cf);
}
L8a20cf:
// guest 0x8a20cf
{
Step s(m,0x8a20cf,3);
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
L8a20d2:
// guest 0x8a20d2
{
Step s(m,0x8a20d2,10);
s.store(0xa6b450u,4,0x0u);
s.retire();
}
// guest 0x8a20dc
{
Step s(m,0x8a20dc,10);
s.store(0xa6b454u,4,0x0u);
s.retire();
}
// guest 0x8a20e6
{
Step s(m,0x8a20e6,10);
s.store(0xa6b458u,4,0x0u);
s.retire();
}
// guest 0x8a20f0
{
Step s(m,0x8a20f0,1);
return s.ret(0);
}
}
Transfer fn_8a2310(Machine& m,u32 pc){
switch(pc){
case 0x8a2310:goto L8a2310;
case 0x8a231f:goto L8a231f;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a2310:
// guest 0x8a2310
{
Step s(m,0x8a2310,5);
s.put(0,4,s.load(0xa6b874u,4));
s.retire();
}
// guest 0x8a2315
{
Step s(m,0x8a2315,2);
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
// guest 0x8a2317
{
Step s(m,0x8a2317,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a2322;
}
// guest 0x8a2319
{
Step s(m,0x8a2319,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a231a
{
Step s(m,0x8a231a,5);
return s.call(0x8a2310,0x694fc6,0x8a231f);
}
L8a231f:
// guest 0x8a231f
{
Step s(m,0x8a231f,3);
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
L8a2322:
// guest 0x8a2322
{
Step s(m,0x8a2322,10);
s.store(0xa6b874u,4,0x0u);
s.retire();
}
// guest 0x8a232c
{
Step s(m,0x8a232c,10);
s.store(0xa6b878u,4,0x0u);
s.retire();
}
// guest 0x8a2336
{
Step s(m,0x8a2336,10);
s.store(0xa6b87cu,4,0x0u);
s.retire();
}
// guest 0x8a2340
{
Step s(m,0x8a2340,1);
return s.ret(0);
}
}
Transfer fn_8a24d0(Machine& m,u32 pc){
switch(pc){
case 0x8a24d0:goto L8a24d0;
case 0x8a24e9:goto L8a24e9;
case 0x8a24f5:goto L8a24f5;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a24d0:
// guest 0x8a24d0
{
Step s(m,0x8a24d0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a24d1
{
Step s(m,0x8a24d1,5);
s.put(0,4,s.load(0xa6b888u,4));
s.retire();
}
// guest 0x8a24d6
{
Step s(m,0x8a24d6,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a24d8
{
Step s(m,0x8a24d8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a24d9
{
Step s(m,0x8a24d9,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a24da
{
Step s(m,0x8a24da,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a24de
{
Step s(m,0x8a24de,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a24df
{
Step s(m,0x8a24df,5);
s.put(4,4,0xa6b884u);
s.retire();
}
// guest 0x8a24e4
{
Step s(m,0x8a24e4,5);
return s.call(0x8a24d0,0x6a86d0,0x8a24e9);
}
L8a24e9:
// guest 0x8a24e9
{
Step s(m,0x8a24e9,6);
s.put(4,4,s.load(0xa6b888u,4));
s.retire();
}
// guest 0x8a24ef
{
Step s(m,0x8a24ef,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a24f0
{
Step s(m,0x8a24f0,5);
return s.call(0x8a24d0,0x694fc6,0x8a24f5);
}
L8a24f5:
// guest 0x8a24f5
{
Step s(m,0x8a24f5,2);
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
// guest 0x8a24f7
{
Step s(m,0x8a24f7,5);
s.store(0xa6b888u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a24fc
{
Step s(m,0x8a24fc,5);
s.store(0xa6b88cu,4,s.reg(0,4));
s.retire();
}
// guest 0x8a2501
{
Step s(m,0x8a2501,3);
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
// guest 0x8a2504
{
Step s(m,0x8a2504,1);
return s.ret(0);
}
}
Transfer fn_8a2510(Machine& m,u32 pc){
switch(pc){
case 0x8a2510:goto L8a2510;
case 0x8a2529:goto L8a2529;
case 0x8a2535:goto L8a2535;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a2510:
// guest 0x8a2510
{
Step s(m,0x8a2510,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2511
{
Step s(m,0x8a2511,5);
s.put(0,4,s.load(0xa6b8f8u,4));
s.retire();
}
// guest 0x8a2516
{
Step s(m,0x8a2516,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a2518
{
Step s(m,0x8a2518,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2519
{
Step s(m,0x8a2519,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a251a
{
Step s(m,0x8a251a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a251e
{
Step s(m,0x8a251e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a251f
{
Step s(m,0x8a251f,5);
s.put(4,4,0xa6b8f4u);
s.retire();
}
// guest 0x8a2524
{
Step s(m,0x8a2524,5);
return s.call(0x8a2510,0x6a8790,0x8a2529);
}
L8a2529:
// guest 0x8a2529
{
Step s(m,0x8a2529,6);
s.put(4,4,s.load(0xa6b8f8u,4));
s.retire();
}
// guest 0x8a252f
{
Step s(m,0x8a252f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2530
{
Step s(m,0x8a2530,5);
return s.call(0x8a2510,0x694fc6,0x8a2535);
}
L8a2535:
// guest 0x8a2535
{
Step s(m,0x8a2535,2);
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
// guest 0x8a2537
{
Step s(m,0x8a2537,5);
s.store(0xa6b8f8u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a253c
{
Step s(m,0x8a253c,5);
s.store(0xa6b8fcu,4,s.reg(0,4));
s.retire();
}
// guest 0x8a2541
{
Step s(m,0x8a2541,3);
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
// guest 0x8a2544
{
Step s(m,0x8a2544,1);
return s.ret(0);
}
}
Transfer fn_8a2550(Machine& m,u32 pc){
switch(pc){
case 0x8a2550:goto L8a2550;
case 0x8a2569:goto L8a2569;
case 0x8a2575:goto L8a2575;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a2550:
// guest 0x8a2550
{
Step s(m,0x8a2550,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2551
{
Step s(m,0x8a2551,5);
s.put(0,4,s.load(0xa6b9c8u,4));
s.retire();
}
// guest 0x8a2556
{
Step s(m,0x8a2556,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a2558
{
Step s(m,0x8a2558,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2559
{
Step s(m,0x8a2559,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a255a
{
Step s(m,0x8a255a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a255e
{
Step s(m,0x8a255e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a255f
{
Step s(m,0x8a255f,5);
s.put(4,4,0xa6b9c4u);
s.retire();
}
// guest 0x8a2564
{
Step s(m,0x8a2564,5);
return s.call(0x8a2550,0x6a84f0,0x8a2569);
}
L8a2569:
// guest 0x8a2569
{
Step s(m,0x8a2569,6);
s.put(4,4,s.load(0xa6b9c8u,4));
s.retire();
}
// guest 0x8a256f
{
Step s(m,0x8a256f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2570
{
Step s(m,0x8a2570,5);
return s.call(0x8a2550,0x694fc6,0x8a2575);
}
L8a2575:
// guest 0x8a2575
{
Step s(m,0x8a2575,2);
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
// guest 0x8a2577
{
Step s(m,0x8a2577,5);
s.store(0xa6b9c8u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a257c
{
Step s(m,0x8a257c,5);
s.store(0xa6b9ccu,4,s.reg(0,4));
s.retire();
}
// guest 0x8a2581
{
Step s(m,0x8a2581,3);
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
// guest 0x8a2584
{
Step s(m,0x8a2584,1);
return s.ret(0);
}
}
Transfer fn_8a2590(Machine& m,u32 pc){
switch(pc){
case 0x8a2590:goto L8a2590;
case 0x8a25a9:goto L8a25a9;
case 0x8a25b5:goto L8a25b5;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a2590:
// guest 0x8a2590
{
Step s(m,0x8a2590,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2591
{
Step s(m,0x8a2591,5);
s.put(0,4,s.load(0xa6b9f4u,4));
s.retire();
}
// guest 0x8a2596
{
Step s(m,0x8a2596,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a2598
{
Step s(m,0x8a2598,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2599
{
Step s(m,0x8a2599,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a259a
{
Step s(m,0x8a259a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a259e
{
Step s(m,0x8a259e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a259f
{
Step s(m,0x8a259f,5);
s.put(4,4,0xa6b9f0u);
s.retire();
}
// guest 0x8a25a4
{
Step s(m,0x8a25a4,5);
return s.call(0x8a2590,0x6a85b0,0x8a25a9);
}
L8a25a9:
// guest 0x8a25a9
{
Step s(m,0x8a25a9,6);
s.put(4,4,s.load(0xa6b9f4u,4));
s.retire();
}
// guest 0x8a25af
{
Step s(m,0x8a25af,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a25b0
{
Step s(m,0x8a25b0,5);
return s.call(0x8a2590,0x694fc6,0x8a25b5);
}
L8a25b5:
// guest 0x8a25b5
{
Step s(m,0x8a25b5,2);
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
// guest 0x8a25b7
{
Step s(m,0x8a25b7,5);
s.store(0xa6b9f4u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a25bc
{
Step s(m,0x8a25bc,5);
s.store(0xa6b9f8u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a25c1
{
Step s(m,0x8a25c1,3);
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
// guest 0x8a25c4
{
Step s(m,0x8a25c4,1);
return s.ret(0);
}
}
Transfer fn_8a2870(Machine& m,u32 pc){
switch(pc){
case 0x8a2870:goto L8a2870;
case 0x8a2889:goto L8a2889;
case 0x8a2895:goto L8a2895;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a2870:
// guest 0x8a2870
{
Step s(m,0x8a2870,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2871
{
Step s(m,0x8a2871,5);
s.put(0,4,s.load(0xa6c0c8u,4));
s.retire();
}
// guest 0x8a2876
{
Step s(m,0x8a2876,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a2878
{
Step s(m,0x8a2878,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2879
{
Step s(m,0x8a2879,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a287a
{
Step s(m,0x8a287a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a287e
{
Step s(m,0x8a287e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a287f
{
Step s(m,0x8a287f,5);
s.put(4,4,0xa6c0c4u);
s.retire();
}
// guest 0x8a2884
{
Step s(m,0x8a2884,5);
return s.call(0x8a2870,0x6ca900,0x8a2889);
}
L8a2889:
// guest 0x8a2889
{
Step s(m,0x8a2889,6);
s.put(4,4,s.load(0xa6c0c8u,4));
s.retire();
}
// guest 0x8a288f
{
Step s(m,0x8a288f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2890
{
Step s(m,0x8a2890,5);
return s.call(0x8a2870,0x694fc6,0x8a2895);
}
L8a2895:
// guest 0x8a2895
{
Step s(m,0x8a2895,2);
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
// guest 0x8a2897
{
Step s(m,0x8a2897,5);
s.store(0xa6c0c8u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a289c
{
Step s(m,0x8a289c,5);
s.store(0xa6c0ccu,4,s.reg(0,4));
s.retire();
}
// guest 0x8a28a1
{
Step s(m,0x8a28a1,3);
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
// guest 0x8a28a4
{
Step s(m,0x8a28a4,1);
return s.ret(0);
}
}
Transfer fn_8a2940(Machine& m,u32 pc){
switch(pc){
case 0x8a2940:goto L8a2940;
case 0x8a2959:goto L8a2959;
case 0x8a2965:goto L8a2965;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a2940:
// guest 0x8a2940
{
Step s(m,0x8a2940,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2941
{
Step s(m,0x8a2941,5);
s.put(0,4,s.load(0xa6c180u,4));
s.retire();
}
// guest 0x8a2946
{
Step s(m,0x8a2946,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a2948
{
Step s(m,0x8a2948,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2949
{
Step s(m,0x8a2949,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a294a
{
Step s(m,0x8a294a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a294e
{
Step s(m,0x8a294e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a294f
{
Step s(m,0x8a294f,5);
s.put(4,4,0xa6c17cu);
s.retire();
}
// guest 0x8a2954
{
Step s(m,0x8a2954,5);
return s.call(0x8a2940,0x6cd860,0x8a2959);
}
L8a2959:
// guest 0x8a2959
{
Step s(m,0x8a2959,6);
s.put(4,4,s.load(0xa6c180u,4));
s.retire();
}
// guest 0x8a295f
{
Step s(m,0x8a295f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2960
{
Step s(m,0x8a2960,5);
return s.call(0x8a2940,0x694fc6,0x8a2965);
}
L8a2965:
// guest 0x8a2965
{
Step s(m,0x8a2965,2);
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
// guest 0x8a2967
{
Step s(m,0x8a2967,5);
s.store(0xa6c180u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a296c
{
Step s(m,0x8a296c,5);
s.store(0xa6c184u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a2971
{
Step s(m,0x8a2971,3);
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
// guest 0x8a2974
{
Step s(m,0x8a2974,1);
return s.ret(0);
}
}
Transfer fn_8a2b00(Machine& m,u32 pc){
switch(pc){
case 0x8a2b00:goto L8a2b00;
case 0x8a2b19:goto L8a2b19;
case 0x8a2b25:goto L8a2b25;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a2b00:
// guest 0x8a2b00
{
Step s(m,0x8a2b00,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2b01
{
Step s(m,0x8a2b01,5);
s.put(0,4,s.load(0xa6ecb8u,4));
s.retire();
}
// guest 0x8a2b06
{
Step s(m,0x8a2b06,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a2b08
{
Step s(m,0x8a2b08,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2b09
{
Step s(m,0x8a2b09,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2b0a
{
Step s(m,0x8a2b0a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a2b0e
{
Step s(m,0x8a2b0e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2b0f
{
Step s(m,0x8a2b0f,5);
s.put(4,4,0xa6ecb4u);
s.retire();
}
// guest 0x8a2b14
{
Step s(m,0x8a2b14,5);
return s.call(0x8a2b00,0x7c0030,0x8a2b19);
}
L8a2b19:
// guest 0x8a2b19
{
Step s(m,0x8a2b19,6);
s.put(4,4,s.load(0xa6ecb8u,4));
s.retire();
}
// guest 0x8a2b1f
{
Step s(m,0x8a2b1f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2b20
{
Step s(m,0x8a2b20,5);
return s.call(0x8a2b00,0x694fc6,0x8a2b25);
}
L8a2b25:
// guest 0x8a2b25
{
Step s(m,0x8a2b25,2);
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
// guest 0x8a2b27
{
Step s(m,0x8a2b27,5);
s.store(0xa6ecb8u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a2b2c
{
Step s(m,0x8a2b2c,5);
s.store(0xa6ecbcu,4,s.reg(0,4));
s.retire();
}
// guest 0x8a2b31
{
Step s(m,0x8a2b31,3);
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
// guest 0x8a2b34
{
Step s(m,0x8a2b34,1);
return s.ret(0);
}
}
Transfer fn_8a2e80(Machine& m,u32 pc){
switch(pc){
case 0x8a2e80:goto L8a2e80;
case 0x8a2e99:goto L8a2e99;
case 0x8a2ea5:goto L8a2ea5;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a2e80:
// guest 0x8a2e80
{
Step s(m,0x8a2e80,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2e81
{
Step s(m,0x8a2e81,5);
s.put(0,4,s.load(0xa6fd98u,4));
s.retire();
}
// guest 0x8a2e86
{
Step s(m,0x8a2e86,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a2e88
{
Step s(m,0x8a2e88,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2e89
{
Step s(m,0x8a2e89,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2e8a
{
Step s(m,0x8a2e8a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a2e8e
{
Step s(m,0x8a2e8e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2e8f
{
Step s(m,0x8a2e8f,5);
s.put(4,4,0xa6fd94u);
s.retire();
}
// guest 0x8a2e94
{
Step s(m,0x8a2e94,5);
return s.call(0x8a2e80,0x7e74a0,0x8a2e99);
}
L8a2e99:
// guest 0x8a2e99
{
Step s(m,0x8a2e99,6);
s.put(4,4,s.load(0xa6fd98u,4));
s.retire();
}
// guest 0x8a2e9f
{
Step s(m,0x8a2e9f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a2ea0
{
Step s(m,0x8a2ea0,5);
return s.call(0x8a2e80,0x694fc6,0x8a2ea5);
}
L8a2ea5:
// guest 0x8a2ea5
{
Step s(m,0x8a2ea5,2);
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
// guest 0x8a2ea7
{
Step s(m,0x8a2ea7,5);
s.store(0xa6fd98u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a2eac
{
Step s(m,0x8a2eac,5);
s.store(0xa6fd9cu,4,s.reg(0,4));
s.retire();
}
// guest 0x8a2eb1
{
Step s(m,0x8a2eb1,3);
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
// guest 0x8a2eb4
{
Step s(m,0x8a2eb4,1);
return s.ret(0);
}
}
Transfer fn_8a3100(Machine& m,u32 pc){
switch(pc){
case 0x8a3100:goto L8a3100;
case 0x8a3119:goto L8a3119;
case 0x8a3125:goto L8a3125;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a3100:
// guest 0x8a3100
{
Step s(m,0x8a3100,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a3101
{
Step s(m,0x8a3101,5);
s.put(0,4,s.load(0xa70298u,4));
s.retire();
}
// guest 0x8a3106
{
Step s(m,0x8a3106,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a3108
{
Step s(m,0x8a3108,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a3109
{
Step s(m,0x8a3109,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a310a
{
Step s(m,0x8a310a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a310e
{
Step s(m,0x8a310e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a310f
{
Step s(m,0x8a310f,5);
s.put(4,4,0xa70294u);
s.retire();
}
// guest 0x8a3114
{
Step s(m,0x8a3114,5);
return s.call(0x8a3100,0x7f5450,0x8a3119);
}
L8a3119:
// guest 0x8a3119
{
Step s(m,0x8a3119,6);
s.put(4,4,s.load(0xa70298u,4));
s.retire();
}
// guest 0x8a311f
{
Step s(m,0x8a311f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a3120
{
Step s(m,0x8a3120,5);
return s.call(0x8a3100,0x694fc6,0x8a3125);
}
L8a3125:
// guest 0x8a3125
{
Step s(m,0x8a3125,2);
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
// guest 0x8a3127
{
Step s(m,0x8a3127,5);
s.store(0xa70298u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a312c
{
Step s(m,0x8a312c,5);
s.store(0xa7029cu,4,s.reg(0,4));
s.retire();
}
// guest 0x8a3131
{
Step s(m,0x8a3131,3);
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
// guest 0x8a3134
{
Step s(m,0x8a3134,1);
return s.ret(0);
}
}
Transfer fn_8a3140(Machine& m,u32 pc){
switch(pc){
case 0x8a3140:goto L8a3140;
case 0x8a3159:goto L8a3159;
case 0x8a3165:goto L8a3165;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a3140:
// guest 0x8a3140
{
Step s(m,0x8a3140,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a3141
{
Step s(m,0x8a3141,5);
s.put(0,4,s.load(0xa702c4u,4));
s.retire();
}
// guest 0x8a3146
{
Step s(m,0x8a3146,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a3148
{
Step s(m,0x8a3148,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a3149
{
Step s(m,0x8a3149,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a314a
{
Step s(m,0x8a314a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x8a314e
{
Step s(m,0x8a314e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a314f
{
Step s(m,0x8a314f,5);
s.put(4,4,0xa702c0u);
s.retire();
}
// guest 0x8a3154
{
Step s(m,0x8a3154,5);
return s.call(0x8a3140,0x7f5510,0x8a3159);
}
L8a3159:
// guest 0x8a3159
{
Step s(m,0x8a3159,6);
s.put(4,4,s.load(0xa702c4u,4));
s.retire();
}
// guest 0x8a315f
{
Step s(m,0x8a315f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a3160
{
Step s(m,0x8a3160,5);
return s.call(0x8a3140,0x694fc6,0x8a3165);
}
L8a3165:
// guest 0x8a3165
{
Step s(m,0x8a3165,2);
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
// guest 0x8a3167
{
Step s(m,0x8a3167,5);
s.store(0xa702c4u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a316c
{
Step s(m,0x8a316c,5);
s.store(0xa702c8u,4,s.reg(0,4));
s.retire();
}
// guest 0x8a3171
{
Step s(m,0x8a3171,3);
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
// guest 0x8a3174
{
Step s(m,0x8a3174,1);
return s.ret(0);
}
}
Transfer fn_8a3480(Machine& m,u32 pc){
switch(pc){
case 0x8a3480:goto L8a3480;
case 0x8a348f:goto L8a348f;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a3480:
// guest 0x8a3480
{
Step s(m,0x8a3480,5);
s.put(0,4,s.load(0xa70c30u,4));
s.retire();
}
// guest 0x8a3485
{
Step s(m,0x8a3485,2);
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
// guest 0x8a3487
{
Step s(m,0x8a3487,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a3492;
}
// guest 0x8a3489
{
Step s(m,0x8a3489,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a348a
{
Step s(m,0x8a348a,5);
return s.call(0x8a3480,0x694fc6,0x8a348f);
}
L8a348f:
// guest 0x8a348f
{
Step s(m,0x8a348f,3);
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
L8a3492:
// guest 0x8a3492
{
Step s(m,0x8a3492,10);
s.store(0xa70c30u,4,0x0u);
s.retire();
}
// guest 0x8a349c
{
Step s(m,0x8a349c,10);
s.store(0xa70c34u,4,0x0u);
s.retire();
}
// guest 0x8a34a6
{
Step s(m,0x8a34a6,10);
s.store(0xa70c38u,4,0x0u);
s.retire();
}
// guest 0x8a34b0
{
Step s(m,0x8a34b0,1);
return s.ret(0);
}
}
Transfer fn_8a34c0(Machine& m,u32 pc){
switch(pc){
case 0x8a34c0:goto L8a34c0;
case 0x8a34d3:goto L8a34d3;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a34c0:
// guest 0x8a34c0
{
Step s(m,0x8a34c0,5);
[[maybe_unused]] const Word t0=0x6a5db0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a34c5
{
Step s(m,0x8a34c5,2);
[[maybe_unused]] const Word t0=0xfu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a34c7
{
Step s(m,0x8a34c7,2);
[[maybe_unused]] const Word t0=0x14u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a34c9
{
Step s(m,0x8a34c9,5);
[[maybe_unused]] const Word t0=0xa70b00u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a34ce
{
Step s(m,0x8a34ce,5);
return s.call(0x8a34c0,0x695149,0x8a34d3);
}
L8a34d3:
// guest 0x8a34d3
{
Step s(m,0x8a34d3,1);
return s.ret(0);
}
}
Transfer fn_8a35f0(Machine& m,u32 pc){
switch(pc){
case 0x8a35f0:goto L8a35f0;
case 0x8a35ff:goto L8a35ff;
case 0x8a3634:goto L8a3634;
case 0x8a363b:goto L8a363b;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a35f0:
// guest 0x8a35f0
{
Step s(m,0x8a35f0,5);
s.put(0,4,s.load(0xa74730u,4));
s.retire();
}
// guest 0x8a35f5
{
Step s(m,0x8a35f5,2);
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
// guest 0x8a35f7
{
Step s(m,0x8a35f7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a3602;
}
// guest 0x8a35f9
{
Step s(m,0x8a35f9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a35fa
{
Step s(m,0x8a35fa,5);
return s.call(0x8a35f0,0x694fc6,0x8a35ff);
}
L8a35ff:
// guest 0x8a35ff
{
Step s(m,0x8a35ff,3);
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
L8a3602:
// guest 0x8a3602
{
Step s(m,0x8a3602,5);
[[maybe_unused]] const Word t0=0xa74724u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a3607
{
Step s(m,0x8a3607,10);
s.store(0xa74730u,4,0x0u);
s.retire();
}
// guest 0x8a3611
{
Step s(m,0x8a3611,10);
s.store(0xa74734u,4,0x0u);
s.retire();
}
// guest 0x8a361b
{
Step s(m,0x8a361b,10);
s.store(0xa74738u,4,0x0u);
s.retire();
}
// guest 0x8a3625
{
Step s(m,0x8a3625,10);
s.store(0xa74724u,4,0x8a8674u);
s.retire();
}
// guest 0x8a362f
{
Step s(m,0x8a362f,5);
return s.call(0x8a35f0,0x81ddf0,0x8a3634);
}
L8a3634:
// guest 0x8a3634
{
Step s(m,0x8a3634,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x8a3636
{
Step s(m,0x8a3636,5);
return s.call(0x8a35f0,0x81dbd0,0x8a363b);
}
L8a363b:
// guest 0x8a363b
{
Step s(m,0x8a363b,1);
return s.ret(0);
}
}
Transfer fn_8a3720(Machine& m,u32 pc){
switch(pc){
case 0x8a3720:goto L8a3720;
case 0x8a372f:goto L8a372f;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a3720:
// guest 0x8a3720
{
Step s(m,0x8a3720,5);
s.put(0,4,s.load(0xa74a98u,4));
s.retire();
}
// guest 0x8a3725
{
Step s(m,0x8a3725,2);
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
// guest 0x8a3727
{
Step s(m,0x8a3727,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a3732;
}
// guest 0x8a3729
{
Step s(m,0x8a3729,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a372a
{
Step s(m,0x8a372a,5);
return s.call(0x8a3720,0x694fc6,0x8a372f);
}
L8a372f:
// guest 0x8a372f
{
Step s(m,0x8a372f,3);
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
L8a3732:
// guest 0x8a3732
{
Step s(m,0x8a3732,10);
s.store(0xa74a98u,4,0x0u);
s.retire();
}
// guest 0x8a373c
{
Step s(m,0x8a373c,10);
s.store(0xa74a9cu,4,0x0u);
s.retire();
}
// guest 0x8a3746
{
Step s(m,0x8a3746,10);
s.store(0xa74aa0u,4,0x0u);
s.retire();
}
// guest 0x8a3750
{
Step s(m,0x8a3750,1);
return s.ret(0);
}
}
Transfer fn_8a3760(Machine& m,u32 pc){
switch(pc){
case 0x8a3760:goto L8a3760;
case 0x8a3780:goto L8a3780;
case 0x8a378b:goto L8a378b;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a3760:
// guest 0x8a3760
{
Step s(m,0x8a3760,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a3761
{
Step s(m,0x8a3761,5);
s.put(0,4,s.load(0xa74aacu,4));
s.retire();
}
// guest 0x8a3766
{
Step s(m,0x8a3766,2);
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
// guest 0x8a3768
{
Step s(m,0x8a3768,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a378e;
}
// guest 0x8a376a
{
Step s(m,0x8a376a,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x8a376d
{
Step s(m,0x8a376d,6);
s.put(8,4,s.load(0xa74ab0u,4));
s.retire();
}
// guest 0x8a3773
{
Step s(m,0x8a3773,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a3774
{
Step s(m,0x8a3774,5);
[[maybe_unused]] const Word t0=0xa74aa8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a3779
{
Step s(m,0x8a3779,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a377a
{
Step s(m,0x8a377a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a377b
{
Step s(m,0x8a377b,5);
return s.call(0x8a3760,0x828550,0x8a3780);
}
L8a3780:
// guest 0x8a3780
{
Step s(m,0x8a3780,5);
s.put(0,4,s.load(0xa74aacu,4));
s.retire();
}
// guest 0x8a3785
{
Step s(m,0x8a3785,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a3786
{
Step s(m,0x8a3786,5);
return s.call(0x8a3760,0x694fc6,0x8a378b);
}
L8a378b:
// guest 0x8a378b
{
Step s(m,0x8a378b,3);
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
L8a378e:
// guest 0x8a378e
{
Step s(m,0x8a378e,10);
s.store(0xa74aacu,4,0x0u);
s.retire();
}
// guest 0x8a3798
{
Step s(m,0x8a3798,10);
s.store(0xa74ab0u,4,0x0u);
s.retire();
}
// guest 0x8a37a2
{
Step s(m,0x8a37a2,10);
s.store(0xa74ab4u,4,0x0u);
s.retire();
}
// guest 0x8a37ac
{
Step s(m,0x8a37ac,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x8a37ad
{
Step s(m,0x8a37ad,1);
return s.ret(0);
}
}
Transfer fn_8a37b0(Machine& m,u32 pc){
switch(pc){
case 0x8a37b0:goto L8a37b0;
case 0x8a37c2:goto L8a37c2;
case 0x8a37e1:goto L8a37e1;
case 0x8a37ec:goto L8a37ec;
default: throw Fault{Stop::unknown_pc,pc};
}
L8a37b0:
// guest 0x8a37b0
{
Step s(m,0x8a37b0,5);
s.put(0,4,s.load(0xa74accu,4));
s.retire();
}
// guest 0x8a37b5
{
Step s(m,0x8a37b5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a37b6
{
Step s(m,0x8a37b6,2);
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
// guest 0x8a37b8
{
Step s(m,0x8a37b8,2);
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
// guest 0x8a37ba
{
Step s(m,0x8a37ba,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L8a37c5;
}
// guest 0x8a37bc
{
Step s(m,0x8a37bc,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a37bd
{
Step s(m,0x8a37bd,5);
return s.call(0x8a37b0,0x694fc6,0x8a37c2);
}
L8a37c2:
// guest 0x8a37c2
{
Step s(m,0x8a37c2,3);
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
L8a37c5:
// guest 0x8a37c5
{
Step s(m,0x8a37c5,5);
s.put(4,4,0xa74abcu);
s.retire();
}
// guest 0x8a37ca
{
Step s(m,0x8a37ca,6);
s.store(0xa74accu,4,s.reg(24,4));
s.retire();
}
// guest 0x8a37d0
{
Step s(m,0x8a37d0,6);
s.store(0xa74ad0u,4,s.reg(24,4));
s.retire();
}
// guest 0x8a37d6
{
Step s(m,0x8a37d6,6);
s.store(0xa74ad4u,4,s.reg(24,4));
s.retire();
}
// guest 0x8a37dc
{
Step s(m,0x8a37dc,5);
return s.call(0x8a37b0,0x7dd450,0x8a37e1);
}
L8a37e1:
// guest 0x8a37e1
{
Step s(m,0x8a37e1,5);
s.put(0,4,s.load(0xa74ac0u,4));
s.retire();
}
// guest 0x8a37e6
{
Step s(m,0x8a37e6,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x8a37e7
{
Step s(m,0x8a37e7,5);
return s.call(0x8a37b0,0x694fc6,0x8a37ec);
}
L8a37ec:
// guest 0x8a37ec
{
Step s(m,0x8a37ec,3);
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
// guest 0x8a37ef
{
Step s(m,0x8a37ef,6);
s.store(0xa74ac0u,4,s.reg(24,4));
s.retire();
}
// guest 0x8a37f5
{
Step s(m,0x8a37f5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x8a37f6
{
Step s(m,0x8a37f6,1);
return s.ret(0);
}
}
}
