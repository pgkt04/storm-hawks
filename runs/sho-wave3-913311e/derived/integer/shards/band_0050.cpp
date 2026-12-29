#include "machine.hpp"
namespace pcode::integer {
Transfer fn_500160(Machine& m,u32 pc){
switch(pc){
case 0x500160:goto L500160;
case 0x500168:goto L500168;
case 0x500175:goto L500175;
default: throw Fault{Stop::unknown_pc,pc};
}
L500160:
// guest 0x500160
{
Step s(m,0x500160,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x500161
{
Step s(m,0x500161,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x500163
{
Step s(m,0x500163,5);
return s.call(0x500160,0x500100,0x500168);
}
L500168:
// guest 0x500168
{
Step s(m,0x500168,5);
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
// guest 0x50016d
{
Step s(m,0x50016d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L500178;
}
// guest 0x50016f
{
Step s(m,0x50016f,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x500170
{
Step s(m,0x500170,5);
return s.call(0x500160,0x694fc6,0x500175);
}
L500175:
// guest 0x500175
{
Step s(m,0x500175,3);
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
L500178:
// guest 0x500178
{
Step s(m,0x500178,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x50017a
{
Step s(m,0x50017a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50017b
{
Step s(m,0x50017b,3);
return s.ret(4);
}
}
Transfer fn_500350(Machine& m,u32 pc){
switch(pc){
case 0x500350:goto L500350;
case 0x500360:goto L500360;
case 0x50038b:goto L50038b;
default: throw Fault{Stop::unknown_pc,pc};
}
L500350:
// guest 0x500350
{
Step s(m,0x500350,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x500351
{
Step s(m,0x500351,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x500353
{
Step s(m,0x500353,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x500356
{
Step s(m,0x500356,2);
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
// guest 0x500358
{
Step s(m,0x500358,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L500363;
}
// guest 0x50035a
{
Step s(m,0x50035a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50035b
{
Step s(m,0x50035b,5);
return s.call(0x500350,0x694fc6,0x500360);
}
L500360:
// guest 0x500360
{
Step s(m,0x500360,3);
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
L500363:
// guest 0x500363
{
Step s(m,0x500363,5);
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
// guest 0x500368
{
Step s(m,0x500368,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x50036f
{
Step s(m,0x50036f,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x500376
{
Step s(m,0x500376,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x50037d
{
Step s(m,0x50037d,6);
[[maybe_unused]] const Word t0=0x8a6d78u;
s.store(s.reg(24,4),4,t0);
s.retire();
}
// guest 0x500383
{
Step s(m,0x500383,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L50038e;
}
// guest 0x500385
{
Step s(m,0x500385,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x500386
{
Step s(m,0x500386,5);
return s.call(0x500350,0x694fc6,0x50038b);
}
L50038b:
// guest 0x50038b
{
Step s(m,0x50038b,3);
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
L50038e:
// guest 0x50038e
{
Step s(m,0x50038e,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x500390
{
Step s(m,0x500390,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x500391
{
Step s(m,0x500391,3);
return s.ret(4);
}
}
Transfer fn_5028f0(Machine& m,u32 pc){
switch(pc){
case 0x5028f0:goto L5028f0;
default: throw Fault{Stop::unknown_pc,pc};
}
L5028f0:
// guest 0x5028f0
{
Step s(m,0x5028f0,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(0,1,t1);
s.retire();
}
// guest 0x5028f4
{
Step s(m,0x5028f4,5);
s.store(0xa5a160u,1,s.reg(0,1));
s.retire();
}
// guest 0x5028f9
{
Step s(m,0x5028f9,1);
return s.ret(0);
}
}
Transfer fn_502900(Machine& m,u32 pc){
switch(pc){
case 0x502900:goto L502900;
default: throw Fault{Stop::unknown_pc,pc};
}
L502900:
// guest 0x502900
{
Step s(m,0x502900,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x502903
{
Step s(m,0x502903,2);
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
// guest 0x502905
{
Step s(m,0x502905,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L502908;
}
// guest 0x502907
{
Step s(m,0x502907,1);
return s.ret(0);
}
L502908:
// guest 0x502908
{
Step s(m,0x502908,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50290b
{
Step s(m,0x50290b,2);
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
// guest 0x50290d
{
Step s(m,0x50290d,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x502912
{
Step s(m,0x502912,2);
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
// guest 0x502914
{
Step s(m,0x502914,3);
[[maybe_unused]] const Word t0=bit_and(0x3u,0x1fu,32);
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
// guest 0x502917
{
Step s(m,0x502917,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x502919
{
Step s(m,0x502919,3);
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
// guest 0x50291c
{
Step s(m,0x50291c,2);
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
// guest 0x50291e
{
Step s(m,0x50291e,1);
return s.ret(0);
}
}
Transfer fn_502f20(Machine& m,u32 pc){
switch(pc){
case 0x502f20:goto L502f20;
case 0x502f47:goto L502f47;
default: throw Fault{Stop::unknown_pc,pc};
}
L502f20:
// guest 0x502f20
{
Step s(m,0x502f20,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x502f21
{
Step s(m,0x502f21,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x502f25
{
Step s(m,0x502f25,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x502f26
{
Step s(m,0x502f26,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x502f2a
{
Step s(m,0x502f2a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x502f2b
{
Step s(m,0x502f2b,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x502f2f
{
Step s(m,0x502f2f,5);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x502f34
{
Step s(m,0x502f34,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x502f38
{
Step s(m,0x502f38,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x502f39
{
Step s(m,0x502f39,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x502f3d
{
Step s(m,0x502f3d,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x502f3e
{
Step s(m,0x502f3e,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x502f3f
{
Step s(m,0x502f3f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x502f40
{
Step s(m,0x502f40,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x502f41
{
Step s(m,0x502f41,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x502f42
{
Step s(m,0x502f42,5);
return s.call(0x502f20,0x502d00,0x502f47);
}
L502f47:
// guest 0x502f47
{
Step s(m,0x502f47,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x502f4a
{
Step s(m,0x502f4a,3);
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
// guest 0x502f4d
{
Step s(m,0x502f4d,3);
[[maybe_unused]] const Word t0=bit_and(0x4u,0x1fu,32);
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
// guest 0x502f50
{
Step s(m,0x502f50,2);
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
// guest 0x502f52
{
Step s(m,0x502f52,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x502f53
{
Step s(m,0x502f53,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x502f54
{
Step s(m,0x502f54,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x502f55
{
Step s(m,0x502f55,3);
return s.ret(12);
}
}
Transfer fn_503220(Machine& m,u32 pc){
switch(pc){
case 0x503220:goto L503220;
case 0x50326e:goto L50326e;
case 0x5032ce:goto L5032ce;
case 0x5032e4:goto L5032e4;
case 0x5032f2:goto L5032f2;
case 0x503303:goto L503303;
case 0x503322:goto L503322;
case 0x503366:goto L503366;
case 0x503380:goto L503380;
case 0x503398:goto L503398;
case 0x5033ae:goto L5033ae;
case 0x5033b9:goto L5033b9;
case 0x5033cb:goto L5033cb;
default: throw Fault{Stop::unknown_pc,pc};
}
L503220:
// guest 0x503220
{
Step s(m,0x503220,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x503224
{
Step s(m,0x503224,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503225
{
Step s(m,0x503225,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503226
{
Step s(m,0x503226,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x503228
{
Step s(m,0x503228,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x50322a
{
Step s(m,0x50322a,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x50322e
{
Step s(m,0x50322e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x503231
{
Step s(m,0x503231,2);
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
// guest 0x503233
{
Step s(m,0x503233,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503234
{
Step s(m,0x503234,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50323a;
}
// guest 0x503236
{
Step s(m,0x503236,2);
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
// guest 0x503238
{
Step s(m,0x503238,2);
s.retire();
goto L503242;
}
L50323a:
// guest 0x50323a
{
Step s(m,0x50323a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x50323d
{
Step s(m,0x50323d,2);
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
// guest 0x50323f
{
Step s(m,0x50323f,3);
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
L503242:
// guest 0x503242
{
Step s(m,0x503242,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x503246
{
Step s(m,0x503246,2);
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
// guest 0x503248
{
Step s(m,0x503248,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L5033cf;
}
// guest 0x50324e
{
Step s(m,0x50324e,2);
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
// guest 0x503250
{
Step s(m,0x503250,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L503256;
}
// guest 0x503252
{
Step s(m,0x503252,2);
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
// guest 0x503254
{
Step s(m,0x503254,2);
s.retire();
goto L50325e;
}
L503256:
// guest 0x503256
{
Step s(m,0x503256,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x503259
{
Step s(m,0x503259,2);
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
// guest 0x50325b
{
Step s(m,0x50325b,3);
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
L50325e:
// guest 0x50325e
{
Step s(m,0x50325e,5);
s.put(8,4,0x3fffffffu);
s.retire();
}
// guest 0x503263
{
Step s(m,0x503263,2);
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
// guest 0x503265
{
Step s(m,0x503265,2);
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
// guest 0x503267
{
Step s(m,0x503267,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50326e;
}
// guest 0x503269
{
Step s(m,0x503269,5);
return s.call(0x503220,0x502920,0x50326e);
}
L50326e:
// guest 0x50326e
{
Step s(m,0x50326e,2);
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
// guest 0x503270
{
Step s(m,0x503270,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L503276;
}
// guest 0x503272
{
Step s(m,0x503272,2);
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
// guest 0x503274
{
Step s(m,0x503274,2);
s.retire();
goto L50327e;
}
L503276:
// guest 0x503276
{
Step s(m,0x503276,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x503279
{
Step s(m,0x503279,2);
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
// guest 0x50327b
{
Step s(m,0x50327b,3);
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
L50327e:
// guest 0x50327e
{
Step s(m,0x50327e,2);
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
// guest 0x503280
{
Step s(m,0x503280,2);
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
// guest 0x503282
{
Step s(m,0x503282,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503283
{
Step s(m,0x503283,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50333d;
}
// guest 0x503289
{
Step s(m,0x503289,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x50328b
{
Step s(m,0x50328b,2);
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
// guest 0x50328d
{
Step s(m,0x50328d,5);
s.put(8,4,0x3fffffffu);
s.retire();
}
// guest 0x503292
{
Step s(m,0x503292,2);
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
// guest 0x503294
{
Step s(m,0x503294,2);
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
// guest 0x503296
{
Step s(m,0x503296,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50329c;
}
// guest 0x503298
{
Step s(m,0x503298,2);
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
// guest 0x50329a
{
Step s(m,0x50329a,2);
s.retire();
goto L50329e;
}
L50329c:
// guest 0x50329c
{
Step s(m,0x50329c,2);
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
L50329e:
// guest 0x50329e
{
Step s(m,0x50329e,2);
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
// guest 0x5032a0
{
Step s(m,0x5032a0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L5032a6;
}
// guest 0x5032a2
{
Step s(m,0x5032a2,2);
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
// guest 0x5032a4
{
Step s(m,0x5032a4,2);
s.retire();
goto L5032ae;
}
L5032a6:
// guest 0x5032a6
{
Step s(m,0x5032a6,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5032a9
{
Step s(m,0x5032a9,2);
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
// guest 0x5032ab
{
Step s(m,0x5032ab,3);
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
L5032ae:
// guest 0x5032ae
{
Step s(m,0x5032ae,2);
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
// guest 0x5032b0
{
Step s(m,0x5032b0,2);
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
// guest 0x5032b2
{
Step s(m,0x5032b2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L5032c6;
}
// guest 0x5032b4
{
Step s(m,0x5032b4,2);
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
// guest 0x5032b6
{
Step s(m,0x5032b6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L5032bc;
}
// guest 0x5032b8
{
Step s(m,0x5032b8,2);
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
// guest 0x5032ba
{
Step s(m,0x5032ba,2);
s.retire();
goto L5032c4;
}
L5032bc:
// guest 0x5032bc
{
Step s(m,0x5032bc,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x5032bf
{
Step s(m,0x5032bf,2);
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
// guest 0x5032c1
{
Step s(m,0x5032c1,3);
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
L5032c4:
// guest 0x5032c4
{
Step s(m,0x5032c4,2);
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
L5032c6:
// guest 0x5032c6
{
Step s(m,0x5032c6,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5032c8
{
Step s(m,0x5032c8,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5032c9
{
Step s(m,0x5032c9,5);
return s.call(0x503220,0x7b2480,0x5032ce);
}
L5032ce:
// guest 0x5032ce
{
Step s(m,0x5032ce,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x5032d1
{
Step s(m,0x5032d1,3);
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
// guest 0x5032d4
{
Step s(m,0x5032d4,2);
s.put(20,4,s.reg(0,4));
s.retire();
}
// guest 0x5032d6
{
Step s(m,0x5032d6,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5032da
{
Step s(m,0x5032da,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5032db
{
Step s(m,0x5032db,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5032dc
{
Step s(m,0x5032dc,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5032dd
{
Step s(m,0x5032dd,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x5032df
{
Step s(m,0x5032df,5);
return s.call(0x503220,0x7b2800,0x5032e4);
}
L5032e4:
// guest 0x5032e4
{
Step s(m,0x5032e4,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x5032e8
{
Step s(m,0x5032e8,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5032e9
{
Step s(m,0x5032e9,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5032ea
{
Step s(m,0x5032ea,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5032eb
{
Step s(m,0x5032eb,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x5032ed
{
Step s(m,0x5032ed,5);
return s.call(0x503220,0x669e20,0x5032f2);
}
L5032f2:
// guest 0x5032f2
{
Step s(m,0x5032f2,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x5032f6
{
Step s(m,0x5032f6,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5032f7
{
Step s(m,0x5032f7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5032fa
{
Step s(m,0x5032fa,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5032fb
{
Step s(m,0x5032fb,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5032fc
{
Step s(m,0x5032fc,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x5032fe
{
Step s(m,0x5032fe,5);
return s.call(0x503220,0x7b2800,0x503303);
}
L503303:
// guest 0x503303
{
Step s(m,0x503303,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x503306
{
Step s(m,0x503306,2);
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
// guest 0x503308
{
Step s(m,0x503308,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50330e;
}
// guest 0x50330a
{
Step s(m,0x50330a,2);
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
// guest 0x50330c
{
Step s(m,0x50330c,2);
s.retire();
goto L503316;
}
L50330e:
// guest 0x50330e
{
Step s(m,0x50330e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x503311
{
Step s(m,0x503311,2);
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
// guest 0x503313
{
Step s(m,0x503313,3);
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
L503316:
// guest 0x503316
{
Step s(m,0x503316,2);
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
// guest 0x503318
{
Step s(m,0x503318,2);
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
// guest 0x50331a
{
Step s(m,0x50331a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L503325;
}
// guest 0x50331c
{
Step s(m,0x50331c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50331d
{
Step s(m,0x50331d,5);
return s.call(0x503220,0x694fc6,0x503322);
}
L503322:
// guest 0x503322
{
Step s(m,0x503322,3);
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
L503325:
// guest 0x503325
{
Step s(m,0x503325,4);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x503329
{
Step s(m,0x503329,4);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x50332d
{
Step s(m,0x50332d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x503330
{
Step s(m,0x503330,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x503331
{
Step s(m,0x503331,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x503332
{
Step s(m,0x503332,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x503335
{
Step s(m,0x503335,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x503338
{
Step s(m,0x503338,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x503339
{
Step s(m,0x503339,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x50333a
{
Step s(m,0x50333a,3);
return s.ret(12);
}
L50333d:
// guest 0x50333d
{
Step s(m,0x50333d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x503340
{
Step s(m,0x503340,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x503344
{
Step s(m,0x503344,2);
s.put(4,4,s.reg(20,4));
s.retire();
}
// guest 0x503346
{
Step s(m,0x503346,2);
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
// guest 0x503348
{
Step s(m,0x503348,3);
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
// guest 0x50334b
{
Step s(m,0x50334b,7);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=add(0x0u,t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x503352
{
Step s(m,0x503352,2);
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
// guest 0x503354
{
Step s(m,0x503354,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x503358
{
Step s(m,0x503358,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x50335a
{
Step s(m,0x50335a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L5033a2;
}
// guest 0x50335c
{
Step s(m,0x50335c,2);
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
// guest 0x50335e
{
Step s(m,0x50335e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50335f
{
Step s(m,0x50335f,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503360
{
Step s(m,0x503360,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503361
{
Step s(m,0x503361,5);
return s.call(0x503220,0x7b2800,0x503366);
}
L503366:
// guest 0x503366
{
Step s(m,0x503366,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x503369
{
Step s(m,0x503369,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x50336b
{
Step s(m,0x50336b,2);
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
// guest 0x50336d
{
Step s(m,0x50336d,3);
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
// guest 0x503370
{
Step s(m,0x503370,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x503374
{
Step s(m,0x503374,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503375
{
Step s(m,0x503375,2);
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
// guest 0x503377
{
Step s(m,0x503377,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503378
{
Step s(m,0x503378,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503379
{
Step s(m,0x503379,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x50337b
{
Step s(m,0x50337b,5);
return s.call(0x503220,0x669e20,0x503380);
}
L503380:
// guest 0x503380
{
Step s(m,0x503380,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x503384
{
Step s(m,0x503384,3);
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
// guest 0x503387
{
Step s(m,0x503387,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x50338a
{
Step s(m,0x50338a,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x50338e
{
Step s(m,0x50338e,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50338f
{
Step s(m,0x50338f,2);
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
// guest 0x503391
{
Step s(m,0x503391,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503392
{
Step s(m,0x503392,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503393
{
Step s(m,0x503393,5);
return s.call(0x503220,0x4b3770,0x503398);
}
L503398:
// guest 0x503398
{
Step s(m,0x503398,3);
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
// guest 0x50339b
{
Step s(m,0x50339b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x50339c
{
Step s(m,0x50339c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x50339d
{
Step s(m,0x50339d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50339e
{
Step s(m,0x50339e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x50339f
{
Step s(m,0x50339f,3);
return s.ret(12);
}
L5033a2:
// guest 0x5033a2
{
Step s(m,0x5033a2,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5033a3
{
Step s(m,0x5033a3,2);
s.put(12,4,s.reg(20,4));
s.retire();
}
// guest 0x5033a5
{
Step s(m,0x5033a5,2);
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
// guest 0x5033a7
{
Step s(m,0x5033a7,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5033a8
{
Step s(m,0x5033a8,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5033a9
{
Step s(m,0x5033a9,5);
return s.call(0x503220,0x7b2800,0x5033ae);
}
L5033ae:
// guest 0x5033ae
{
Step s(m,0x5033ae,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5033af
{
Step s(m,0x5033af,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5033b0
{
Step s(m,0x5033b0,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5033b1
{
Step s(m,0x5033b1,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x5033b4
{
Step s(m,0x5033b4,5);
return s.call(0x503220,0x50aaa0,0x5033b9);
}
L5033b9:
// guest 0x5033b9
{
Step s(m,0x5033b9,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x5033bd
{
Step s(m,0x5033bd,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x5033c1
{
Step s(m,0x5033c1,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5033c2
{
Step s(m,0x5033c2,2);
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
// guest 0x5033c4
{
Step s(m,0x5033c4,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5033c5
{
Step s(m,0x5033c5,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5033c6
{
Step s(m,0x5033c6,5);
return s.call(0x503220,0x4b3770,0x5033cb);
}
L5033cb:
// guest 0x5033cb
{
Step s(m,0x5033cb,3);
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
// guest 0x5033ce
{
Step s(m,0x5033ce,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
L5033cf:
// guest 0x5033cf
{
Step s(m,0x5033cf,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x5033d0
{
Step s(m,0x5033d0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x5033d1
{
Step s(m,0x5033d1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x5033d2
{
Step s(m,0x5033d2,3);
return s.ret(12);
}
}
Transfer fn_5033e0(Machine& m,u32 pc){
switch(pc){
case 0x5033e0:goto L5033e0;
case 0x50342e:goto L50342e;
case 0x50348e:goto L50348e;
case 0x5034a4:goto L5034a4;
case 0x5034b2:goto L5034b2;
case 0x5034c3:goto L5034c3;
case 0x5034e2:goto L5034e2;
case 0x503526:goto L503526;
case 0x503540:goto L503540;
case 0x503558:goto L503558;
case 0x50356e:goto L50356e;
case 0x503579:goto L503579;
case 0x50358b:goto L50358b;
default: throw Fault{Stop::unknown_pc,pc};
}
L5033e0:
// guest 0x5033e0
{
Step s(m,0x5033e0,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5033e4
{
Step s(m,0x5033e4,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5033e5
{
Step s(m,0x5033e5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5033e6
{
Step s(m,0x5033e6,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x5033e8
{
Step s(m,0x5033e8,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x5033ea
{
Step s(m,0x5033ea,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x5033ee
{
Step s(m,0x5033ee,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x5033f1
{
Step s(m,0x5033f1,2);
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
// guest 0x5033f3
{
Step s(m,0x5033f3,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5033f4
{
Step s(m,0x5033f4,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L5033fa;
}
// guest 0x5033f6
{
Step s(m,0x5033f6,2);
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
// guest 0x5033f8
{
Step s(m,0x5033f8,2);
s.retire();
goto L503402;
}
L5033fa:
// guest 0x5033fa
{
Step s(m,0x5033fa,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x5033fd
{
Step s(m,0x5033fd,2);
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
// guest 0x5033ff
{
Step s(m,0x5033ff,3);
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
L503402:
// guest 0x503402
{
Step s(m,0x503402,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x503406
{
Step s(m,0x503406,2);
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
// guest 0x503408
{
Step s(m,0x503408,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L50358f;
}
// guest 0x50340e
{
Step s(m,0x50340e,2);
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
// guest 0x503410
{
Step s(m,0x503410,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L503416;
}
// guest 0x503412
{
Step s(m,0x503412,2);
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
// guest 0x503414
{
Step s(m,0x503414,2);
s.retire();
goto L50341e;
}
L503416:
// guest 0x503416
{
Step s(m,0x503416,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x503419
{
Step s(m,0x503419,2);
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
// guest 0x50341b
{
Step s(m,0x50341b,3);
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
L50341e:
// guest 0x50341e
{
Step s(m,0x50341e,5);
s.put(8,4,0x3fffffffu);
s.retire();
}
// guest 0x503423
{
Step s(m,0x503423,2);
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
// guest 0x503425
{
Step s(m,0x503425,2);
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
// guest 0x503427
{
Step s(m,0x503427,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50342e;
}
// guest 0x503429
{
Step s(m,0x503429,5);
return s.call(0x5033e0,0x502980,0x50342e);
}
L50342e:
// guest 0x50342e
{
Step s(m,0x50342e,2);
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
// guest 0x503430
{
Step s(m,0x503430,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L503436;
}
// guest 0x503432
{
Step s(m,0x503432,2);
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
// guest 0x503434
{
Step s(m,0x503434,2);
s.retire();
goto L50343e;
}
L503436:
// guest 0x503436
{
Step s(m,0x503436,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x503439
{
Step s(m,0x503439,2);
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
// guest 0x50343b
{
Step s(m,0x50343b,3);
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
L50343e:
// guest 0x50343e
{
Step s(m,0x50343e,2);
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
// guest 0x503440
{
Step s(m,0x503440,2);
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
// guest 0x503442
{
Step s(m,0x503442,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503443
{
Step s(m,0x503443,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L5034fd;
}
// guest 0x503449
{
Step s(m,0x503449,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x50344b
{
Step s(m,0x50344b,2);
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
// guest 0x50344d
{
Step s(m,0x50344d,5);
s.put(8,4,0x3fffffffu);
s.retire();
}
// guest 0x503452
{
Step s(m,0x503452,2);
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
// guest 0x503454
{
Step s(m,0x503454,2);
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
// guest 0x503456
{
Step s(m,0x503456,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50345c;
}
// guest 0x503458
{
Step s(m,0x503458,2);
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
// guest 0x50345a
{
Step s(m,0x50345a,2);
s.retire();
goto L50345e;
}
L50345c:
// guest 0x50345c
{
Step s(m,0x50345c,2);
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
L50345e:
// guest 0x50345e
{
Step s(m,0x50345e,2);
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
// guest 0x503460
{
Step s(m,0x503460,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L503466;
}
// guest 0x503462
{
Step s(m,0x503462,2);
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
// guest 0x503464
{
Step s(m,0x503464,2);
s.retire();
goto L50346e;
}
L503466:
// guest 0x503466
{
Step s(m,0x503466,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x503469
{
Step s(m,0x503469,2);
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
// guest 0x50346b
{
Step s(m,0x50346b,3);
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
L50346e:
// guest 0x50346e
{
Step s(m,0x50346e,2);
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
// guest 0x503470
{
Step s(m,0x503470,2);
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
// guest 0x503472
{
Step s(m,0x503472,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L503486;
}
// guest 0x503474
{
Step s(m,0x503474,2);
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
// guest 0x503476
{
Step s(m,0x503476,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50347c;
}
// guest 0x503478
{
Step s(m,0x503478,2);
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
// guest 0x50347a
{
Step s(m,0x50347a,2);
s.retire();
goto L503484;
}
L50347c:
// guest 0x50347c
{
Step s(m,0x50347c,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x50347f
{
Step s(m,0x50347f,2);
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
// guest 0x503481
{
Step s(m,0x503481,3);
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
L503484:
// guest 0x503484
{
Step s(m,0x503484,2);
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
L503486:
// guest 0x503486
{
Step s(m,0x503486,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503488
{
Step s(m,0x503488,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503489
{
Step s(m,0x503489,5);
return s.call(0x5033e0,0x7b2480,0x50348e);
}
L50348e:
// guest 0x50348e
{
Step s(m,0x50348e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x503491
{
Step s(m,0x503491,3);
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
// guest 0x503494
{
Step s(m,0x503494,2);
s.put(20,4,s.reg(0,4));
s.retire();
}
// guest 0x503496
{
Step s(m,0x503496,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50349a
{
Step s(m,0x50349a,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50349b
{
Step s(m,0x50349b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50349c
{
Step s(m,0x50349c,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50349d
{
Step s(m,0x50349d,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x50349f
{
Step s(m,0x50349f,5);
return s.call(0x5033e0,0x7b2800,0x5034a4);
}
L5034a4:
// guest 0x5034a4
{
Step s(m,0x5034a4,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x5034a8
{
Step s(m,0x5034a8,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5034a9
{
Step s(m,0x5034a9,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5034aa
{
Step s(m,0x5034aa,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5034ab
{
Step s(m,0x5034ab,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x5034ad
{
Step s(m,0x5034ad,5);
return s.call(0x5033e0,0x669e20,0x5034b2);
}
L5034b2:
// guest 0x5034b2
{
Step s(m,0x5034b2,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x5034b6
{
Step s(m,0x5034b6,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5034b7
{
Step s(m,0x5034b7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5034ba
{
Step s(m,0x5034ba,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5034bb
{
Step s(m,0x5034bb,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5034bc
{
Step s(m,0x5034bc,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x5034be
{
Step s(m,0x5034be,5);
return s.call(0x5033e0,0x7b2800,0x5034c3);
}
L5034c3:
// guest 0x5034c3
{
Step s(m,0x5034c3,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5034c6
{
Step s(m,0x5034c6,2);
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
// guest 0x5034c8
{
Step s(m,0x5034c8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L5034ce;
}
// guest 0x5034ca
{
Step s(m,0x5034ca,2);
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
// guest 0x5034cc
{
Step s(m,0x5034cc,2);
s.retire();
goto L5034d6;
}
L5034ce:
// guest 0x5034ce
{
Step s(m,0x5034ce,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x5034d1
{
Step s(m,0x5034d1,2);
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
// guest 0x5034d3
{
Step s(m,0x5034d3,3);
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
L5034d6:
// guest 0x5034d6
{
Step s(m,0x5034d6,2);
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
// guest 0x5034d8
{
Step s(m,0x5034d8,2);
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
// guest 0x5034da
{
Step s(m,0x5034da,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L5034e5;
}
// guest 0x5034dc
{
Step s(m,0x5034dc,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5034dd
{
Step s(m,0x5034dd,5);
return s.call(0x5033e0,0x694fc6,0x5034e2);
}
L5034e2:
// guest 0x5034e2
{
Step s(m,0x5034e2,3);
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
L5034e5:
// guest 0x5034e5
{
Step s(m,0x5034e5,4);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x5034e9
{
Step s(m,0x5034e9,4);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x5034ed
{
Step s(m,0x5034ed,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x5034f0
{
Step s(m,0x5034f0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x5034f1
{
Step s(m,0x5034f1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x5034f2
{
Step s(m,0x5034f2,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x5034f5
{
Step s(m,0x5034f5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x5034f8
{
Step s(m,0x5034f8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x5034f9
{
Step s(m,0x5034f9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x5034fa
{
Step s(m,0x5034fa,3);
return s.ret(12);
}
L5034fd:
// guest 0x5034fd
{
Step s(m,0x5034fd,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x503500
{
Step s(m,0x503500,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x503504
{
Step s(m,0x503504,2);
s.put(4,4,s.reg(20,4));
s.retire();
}
// guest 0x503506
{
Step s(m,0x503506,2);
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
// guest 0x503508
{
Step s(m,0x503508,3);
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
// guest 0x50350b
{
Step s(m,0x50350b,7);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=add(0x0u,t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x503512
{
Step s(m,0x503512,2);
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
// guest 0x503514
{
Step s(m,0x503514,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x503518
{
Step s(m,0x503518,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x50351a
{
Step s(m,0x50351a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L503562;
}
// guest 0x50351c
{
Step s(m,0x50351c,2);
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
// guest 0x50351e
{
Step s(m,0x50351e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50351f
{
Step s(m,0x50351f,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503520
{
Step s(m,0x503520,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503521
{
Step s(m,0x503521,5);
return s.call(0x5033e0,0x7b2800,0x503526);
}
L503526:
// guest 0x503526
{
Step s(m,0x503526,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x503529
{
Step s(m,0x503529,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x50352b
{
Step s(m,0x50352b,2);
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
// guest 0x50352d
{
Step s(m,0x50352d,3);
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
// guest 0x503530
{
Step s(m,0x503530,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x503534
{
Step s(m,0x503534,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503535
{
Step s(m,0x503535,2);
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
// guest 0x503537
{
Step s(m,0x503537,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503538
{
Step s(m,0x503538,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503539
{
Step s(m,0x503539,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x50353b
{
Step s(m,0x50353b,5);
return s.call(0x5033e0,0x669e20,0x503540);
}
L503540:
// guest 0x503540
{
Step s(m,0x503540,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x503544
{
Step s(m,0x503544,3);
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
// guest 0x503547
{
Step s(m,0x503547,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x50354a
{
Step s(m,0x50354a,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x50354e
{
Step s(m,0x50354e,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50354f
{
Step s(m,0x50354f,2);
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
// guest 0x503551
{
Step s(m,0x503551,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503552
{
Step s(m,0x503552,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503553
{
Step s(m,0x503553,5);
return s.call(0x5033e0,0x4b3770,0x503558);
}
L503558:
// guest 0x503558
{
Step s(m,0x503558,3);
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
// guest 0x50355b
{
Step s(m,0x50355b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x50355c
{
Step s(m,0x50355c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x50355d
{
Step s(m,0x50355d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50355e
{
Step s(m,0x50355e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x50355f
{
Step s(m,0x50355f,3);
return s.ret(12);
}
L503562:
// guest 0x503562
{
Step s(m,0x503562,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503563
{
Step s(m,0x503563,2);
s.put(12,4,s.reg(20,4));
s.retire();
}
// guest 0x503565
{
Step s(m,0x503565,2);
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
// guest 0x503567
{
Step s(m,0x503567,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503568
{
Step s(m,0x503568,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503569
{
Step s(m,0x503569,5);
return s.call(0x5033e0,0x7b2800,0x50356e);
}
L50356e:
// guest 0x50356e
{
Step s(m,0x50356e,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50356f
{
Step s(m,0x50356f,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503570
{
Step s(m,0x503570,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503571
{
Step s(m,0x503571,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x503574
{
Step s(m,0x503574,5);
return s.call(0x5033e0,0x50aaa0,0x503579);
}
L503579:
// guest 0x503579
{
Step s(m,0x503579,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50357d
{
Step s(m,0x50357d,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x503581
{
Step s(m,0x503581,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503582
{
Step s(m,0x503582,2);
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
// guest 0x503584
{
Step s(m,0x503584,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503585
{
Step s(m,0x503585,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503586
{
Step s(m,0x503586,5);
return s.call(0x5033e0,0x4b3770,0x50358b);
}
L50358b:
// guest 0x50358b
{
Step s(m,0x50358b,3);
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
// guest 0x50358e
{
Step s(m,0x50358e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
L50358f:
// guest 0x50358f
{
Step s(m,0x50358f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x503590
{
Step s(m,0x503590,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x503591
{
Step s(m,0x503591,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x503592
{
Step s(m,0x503592,3);
return s.ret(12);
}
}
Transfer fn_5035a0(Machine& m,u32 pc){
switch(pc){
case 0x5035a0:goto L5035a0;
case 0x5035c3:goto L5035c3;
default: throw Fault{Stop::unknown_pc,pc};
}
L5035a0:
// guest 0x5035a0
{
Step s(m,0x5035a0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5035a1
{
Step s(m,0x5035a1,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x5035a5
{
Step s(m,0x5035a5,4);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(16,4),1,t0);
s.retire();
}
// guest 0x5035a9
{
Step s(m,0x5035a9,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x5035ac
{
Step s(m,0x5035ac,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5035ad
{
Step s(m,0x5035ad,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5035b1
{
Step s(m,0x5035b1,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5035b2
{
Step s(m,0x5035b2,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x5035b6
{
Step s(m,0x5035b6,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5035b7
{
Step s(m,0x5035b7,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x5035bb
{
Step s(m,0x5035bb,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5035bc
{
Step s(m,0x5035bc,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5035bd
{
Step s(m,0x5035bd,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5035be
{
Step s(m,0x5035be,5);
return s.call(0x5035a0,0x502c30,0x5035c3);
}
L5035c3:
// guest 0x5035c3
{
Step s(m,0x5035c3,3);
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
// guest 0x5035c6
{
Step s(m,0x5035c6,3);
return s.ret(12);
}
}
Transfer fn_5035d0(Machine& m,u32 pc){
switch(pc){
case 0x5035d0:goto L5035d0;
case 0x5035dd:goto L5035dd;
case 0x503604:goto L503604;
default: throw Fault{Stop::unknown_pc,pc};
}
L5035d0:
// guest 0x5035d0
{
Step s(m,0x5035d0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5035d1
{
Step s(m,0x5035d1,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5035d2
{
Step s(m,0x5035d2,6);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x194u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x5035d8
{
Step s(m,0x5035d8,5);
return s.call(0x5035d0,0x518ab0,0x5035dd);
}
L5035dd:
// guest 0x5035dd
{
Step s(m,0x5035dd,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x28u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x5035e0
{
Step s(m,0x5035e0,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x5035e3
{
Step s(m,0x5035e3,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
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
// guest 0x5035e5
{
Step s(m,0x5035e5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L503604;
}
L5035e7:
// guest 0x5035e7
{
Step s(m,0x5035e7,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x18u,32);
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
// guest 0x5035ea
{
Step s(m,0x5035ea,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L5035f6;
}
// guest 0x5035ec
{
Step s(m,0x5035ec,3);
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
// guest 0x5035ef
{
Step s(m,0x5035ef,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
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
// guest 0x5035f1
{
Step s(m,0x5035f1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L5035e7;
}
// guest 0x5035f3
{
Step s(m,0x5035f3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x5035f4
{
Step s(m,0x5035f4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x5035f5
{
Step s(m,0x5035f5,1);
return s.ret(0);
}
L5035f6:
// guest 0x5035f6
{
Step s(m,0x5035f6,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5035f7
{
Step s(m,0x5035f7,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x5035fb
{
Step s(m,0x5035fb,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5035fc
{
Step s(m,0x5035fc,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x24u,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x5035ff
{
Step s(m,0x5035ff,5);
return s.call(0x5035d0,0x5031d0,0x503604);
}
L503604:
// guest 0x503604
{
Step s(m,0x503604,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x503605
{
Step s(m,0x503605,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x503606
{
Step s(m,0x503606,1);
return s.ret(0);
}
}
Transfer fn_5038c0(Machine& m,u32 pc){
switch(pc){
case 0x5038c0:goto L5038c0;
case 0x503909:goto L503909;
default: throw Fault{Stop::unknown_pc,pc};
}
L5038c0:
// guest 0x5038c0
{
Step s(m,0x5038c0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5038c1
{
Step s(m,0x5038c1,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x5038c4
{
Step s(m,0x5038c4,2);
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
// guest 0x5038c6
{
Step s(m,0x5038c6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L5038cc;
}
// guest 0x5038c8
{
Step s(m,0x5038c8,2);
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
// guest 0x5038ca
{
Step s(m,0x5038ca,2);
s.retire();
goto L5038d4;
}
L5038cc:
// guest 0x5038cc
{
Step s(m,0x5038cc,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x5038cf
{
Step s(m,0x5038cf,2);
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
// guest 0x5038d1
{
Step s(m,0x5038d1,3);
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
L5038d4:
// guest 0x5038d4
{
Step s(m,0x5038d4,2);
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
// guest 0x5038d6
{
Step s(m,0x5038d6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L5038f9;
}
// guest 0x5038d8
{
Step s(m,0x5038d8,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5038db
{
Step s(m,0x5038db,2);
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
// guest 0x5038dd
{
Step s(m,0x5038dd,3);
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
// guest 0x5038e0
{
Step s(m,0x5038e0,2);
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
// guest 0x5038e2
{
Step s(m,0x5038e2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L5038f9;
}
// guest 0x5038e4
{
Step s(m,0x5038e4,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5038e7
{
Step s(m,0x5038e7,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x5038eb
{
Step s(m,0x5038eb,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x5038ed
{
Step s(m,0x5038ed,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x5038ef
{
Step s(m,0x5038ef,3);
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
// guest 0x5038f2
{
Step s(m,0x5038f2,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x5038f5
{
Step s(m,0x5038f5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x5038f6
{
Step s(m,0x5038f6,3);
return s.ret(4);
}
L5038f9:
// guest 0x5038f9
{
Step s(m,0x5038f9,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x5038fd
{
Step s(m,0x5038fd,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x503900
{
Step s(m,0x503900,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503901
{
Step s(m,0x503901,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503903
{
Step s(m,0x503903,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503904
{
Step s(m,0x503904,5);
return s.call(0x5038c0,0x5033e0,0x503909);
}
L503909:
// guest 0x503909
{
Step s(m,0x503909,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50390a
{
Step s(m,0x50390a,3);
return s.ret(4);
}
}
Transfer fn_503910(Machine& m,u32 pc){
switch(pc){
case 0x503910:goto L503910;
case 0x503960:goto L503960;
default: throw Fault{Stop::unknown_pc,pc};
}
L503910:
// guest 0x503910
{
Step s(m,0x503910,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503911
{
Step s(m,0x503911,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x503915
{
Step s(m,0x503915,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503916
{
Step s(m,0x503916,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503917
{
Step s(m,0x503917,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x503919
{
Step s(m,0x503919,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x50391c
{
Step s(m,0x50391c,2);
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
// guest 0x50391e
{
Step s(m,0x50391e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L503938;
}
// guest 0x503920
{
Step s(m,0x503920,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x503923
{
Step s(m,0x503923,2);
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
// guest 0x503925
{
Step s(m,0x503925,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x50392a
{
Step s(m,0x50392a,2);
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
// guest 0x50392c
{
Step s(m,0x50392c,3);
[[maybe_unused]] const Word t0=bit_and(0x3u,0x1fu,32);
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
// guest 0x50392f
{
Step s(m,0x50392f,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x503931
{
Step s(m,0x503931,3);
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
// guest 0x503934
{
Step s(m,0x503934,2);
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
// guest 0x503936
{
Step s(m,0x503936,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50393c;
}
L503938:
// guest 0x503938
{
Step s(m,0x503938,2);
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
// guest 0x50393a
{
Step s(m,0x50393a,2);
s.retire();
goto L503951;
}
L50393c:
// guest 0x50393c
{
Step s(m,0x50393c,2);
s.put(4,4,s.reg(12,4));
s.retire();
}
// guest 0x50393e
{
Step s(m,0x50393e,2);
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
// guest 0x503940
{
Step s(m,0x503940,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x503945
{
Step s(m,0x503945,2);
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
// guest 0x503947
{
Step s(m,0x503947,3);
[[maybe_unused]] const Word t0=bit_and(0x3u,0x1fu,32);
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
// guest 0x50394a
{
Step s(m,0x50394a,2);
s.put(24,4,s.reg(8,4));
s.retire();
}
// guest 0x50394c
{
Step s(m,0x50394c,3);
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
// guest 0x50394f
{
Step s(m,0x50394f,2);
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
L503951:
// guest 0x503951
{
Step s(m,0x503951,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x503955
{
Step s(m,0x503955,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503956
{
Step s(m,0x503956,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503958
{
Step s(m,0x503958,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503959
{
Step s(m,0x503959,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x50395b
{
Step s(m,0x50395b,5);
return s.call(0x503910,0x503610,0x503960);
}
L503960:
// guest 0x503960
{
Step s(m,0x503960,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x503964
{
Step s(m,0x503964,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x503967
{
Step s(m,0x503967,3);
[[maybe_unused]] const Word t0=bit_and(0x4u,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.put(8,4,shl(s.reg(8,4),t0,32));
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
[[maybe_unused]] const Word t14=sless(s.reg(8,4),0x0u,32);
[[maybe_unused]] const Word t15=bit_xor(s.flag(512),t14,8);
[[maybe_unused]] const Word t16=t13;
[[maybe_unused]] const Word t17=mul(t16,t15,8);
[[maybe_unused]] const Word t18=bool_negate(t13);
[[maybe_unused]] const Word t19=t18;
[[maybe_unused]] const Word t20=mul(t19,s.flag(523),8);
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
// guest 0x50396a
{
Step s(m,0x50396a,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(s.reg(8,4),t1,32));
s.set_flag(516,((s.reg(8,4)^t1^(s.reg(8,4)+t1))>>4)&1);
s.set_flag(523,scarry(s.reg(8,4),t1,32));
s.put(8,4,add(s.reg(8,4),t1,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x50396d
{
Step s(m,0x50396d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x50396e
{
Step s(m,0x50396e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50396f
{
Step s(m,0x50396f,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x503971
{
Step s(m,0x503971,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x503972
{
Step s(m,0x503972,3);
return s.ret(12);
}
}
Transfer fn_503980(Machine& m,u32 pc){
switch(pc){
case 0x503980:goto L503980;
case 0x5039d0:goto L5039d0;
default: throw Fault{Stop::unknown_pc,pc};
}
L503980:
// guest 0x503980
{
Step s(m,0x503980,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503981
{
Step s(m,0x503981,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x503985
{
Step s(m,0x503985,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503986
{
Step s(m,0x503986,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503987
{
Step s(m,0x503987,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x503989
{
Step s(m,0x503989,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x50398c
{
Step s(m,0x50398c,2);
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
// guest 0x50398e
{
Step s(m,0x50398e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L5039a8;
}
// guest 0x503990
{
Step s(m,0x503990,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x503993
{
Step s(m,0x503993,2);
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
// guest 0x503995
{
Step s(m,0x503995,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x50399a
{
Step s(m,0x50399a,2);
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
// guest 0x50399c
{
Step s(m,0x50399c,3);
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
// guest 0x50399f
{
Step s(m,0x50399f,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x5039a1
{
Step s(m,0x5039a1,3);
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
// guest 0x5039a4
{
Step s(m,0x5039a4,2);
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
// guest 0x5039a6
{
Step s(m,0x5039a6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L5039ac;
}
L5039a8:
// guest 0x5039a8
{
Step s(m,0x5039a8,2);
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
// guest 0x5039aa
{
Step s(m,0x5039aa,2);
s.retire();
goto L5039c1;
}
L5039ac:
// guest 0x5039ac
{
Step s(m,0x5039ac,2);
s.put(4,4,s.reg(12,4));
s.retire();
}
// guest 0x5039ae
{
Step s(m,0x5039ae,2);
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
// guest 0x5039b0
{
Step s(m,0x5039b0,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x5039b5
{
Step s(m,0x5039b5,2);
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
// guest 0x5039b7
{
Step s(m,0x5039b7,3);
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
// guest 0x5039ba
{
Step s(m,0x5039ba,2);
s.put(24,4,s.reg(8,4));
s.retire();
}
// guest 0x5039bc
{
Step s(m,0x5039bc,3);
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
// guest 0x5039bf
{
Step s(m,0x5039bf,2);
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
L5039c1:
// guest 0x5039c1
{
Step s(m,0x5039c1,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x5039c5
{
Step s(m,0x5039c5,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5039c6
{
Step s(m,0x5039c6,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5039c8
{
Step s(m,0x5039c8,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5039c9
{
Step s(m,0x5039c9,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x5039cb
{
Step s(m,0x5039cb,5);
return s.call(0x503980,0x4d4da0,0x5039d0);
}
L5039d0:
// guest 0x5039d0
{
Step s(m,0x5039d0,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5039d3
{
Step s(m,0x5039d3,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x5039d6
{
Step s(m,0x5039d6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x5039d7
{
Step s(m,0x5039d7,3);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x8u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x5039da
{
Step s(m,0x5039da,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5039de
{
Step s(m,0x5039de,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x5039df
{
Step s(m,0x5039df,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x5039e1
{
Step s(m,0x5039e1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x5039e2
{
Step s(m,0x5039e2,3);
return s.ret(12);
}
}
Transfer fn_503e20(Machine& m,u32 pc){
switch(pc){
case 0x503e20:goto L503e20;
case 0x503e84:goto L503e84;
case 0x503ea8:goto L503ea8;
default: throw Fault{Stop::unknown_pc,pc};
}
L503e20:
// guest 0x503e20
{
Step s(m,0x503e20,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503e21
{
Step s(m,0x503e21,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503e22
{
Step s(m,0x503e22,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x503e24
{
Step s(m,0x503e24,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503e25
{
Step s(m,0x503e25,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x503e28
{
Step s(m,0x503e28,2);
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
// guest 0x503e2a
{
Step s(m,0x503e2a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L503e30;
}
// guest 0x503e2c
{
Step s(m,0x503e2c,2);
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
// guest 0x503e2e
{
Step s(m,0x503e2e,2);
s.retire();
goto L503e46;
}
L503e30:
// guest 0x503e30
{
Step s(m,0x503e30,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x503e33
{
Step s(m,0x503e33,2);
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
// guest 0x503e35
{
Step s(m,0x503e35,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x503e3a
{
Step s(m,0x503e3a,2);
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
// guest 0x503e3c
{
Step s(m,0x503e3c,3);
[[maybe_unused]] const Word t0=bit_and(0x3u,0x1fu,32);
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
// guest 0x503e3f
{
Step s(m,0x503e3f,2);
s.put(4,4,s.reg(8,4));
s.retire();
}
// guest 0x503e41
{
Step s(m,0x503e41,3);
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
// guest 0x503e44
{
Step s(m,0x503e44,2);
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
L503e46:
// guest 0x503e46
{
Step s(m,0x503e46,2);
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
// guest 0x503e48
{
Step s(m,0x503e48,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L503e93;
}
// guest 0x503e4a
{
Step s(m,0x503e4a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x503e4d
{
Step s(m,0x503e4d,2);
s.set_flag(512,less(s.reg(8,4),s.reg(28,4),32));
s.set_flag(516,((s.reg(8,4)^s.reg(28,4)^(s.reg(8,4)-s.reg(28,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),s.reg(28,4),32));
s.put(8,4,sub(s.reg(8,4),s.reg(28,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x503e4f
{
Step s(m,0x503e4f,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x503e54
{
Step s(m,0x503e54,2);
[[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
[[maybe_unused]] const Word t1=sext(s.reg(8,4),32,64);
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
// guest 0x503e56
{
Step s(m,0x503e56,3);
[[maybe_unused]] const Word t0=bit_and(0x3u,0x1fu,32);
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
// guest 0x503e59
{
Step s(m,0x503e59,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x503e5b
{
Step s(m,0x503e5b,3);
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
// guest 0x503e5e
{
Step s(m,0x503e5e,2);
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
// guest 0x503e60
{
Step s(m,0x503e60,2);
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
// guest 0x503e62
{
Step s(m,0x503e62,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L503e93;
}
// guest 0x503e64
{
Step s(m,0x503e64,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x503e68
{
Step s(m,0x503e68,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x503e6c
{
Step s(m,0x503e6c,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x503e6f
{
Step s(m,0x503e6f,5);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x503e74
{
Step s(m,0x503e74,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x503e78
{
Step s(m,0x503e78,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503e79
{
Step s(m,0x503e79,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503e7a
{
Step s(m,0x503e7a,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503e7b
{
Step s(m,0x503e7b,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503e7c
{
Step s(m,0x503e7c,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503e7e
{
Step s(m,0x503e7e,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503e7f
{
Step s(m,0x503e7f,5);
return s.call(0x503e20,0x502d00,0x503e84);
}
L503e84:
// guest 0x503e84
{
Step s(m,0x503e84,3);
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
// guest 0x503e87
{
Step s(m,0x503e87,3);
s.set_flag(512,carry(s.reg(28,4),0x30u,32));
s.set_flag(516,((s.reg(28,4)^0x30u^(s.reg(28,4)+0x30u))>>4)&1);
s.set_flag(523,scarry(s.reg(28,4),0x30u,32));
s.put(28,4,add(s.reg(28,4),0x30u,32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x503e8a
{
Step s(m,0x503e8a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x503e8d
{
Step s(m,0x503e8d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x503e8e
{
Step s(m,0x503e8e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x503e8f
{
Step s(m,0x503e8f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x503e90
{
Step s(m,0x503e90,3);
return s.ret(4);
}
L503e93:
// guest 0x503e93
{
Step s(m,0x503e93,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x503e97
{
Step s(m,0x503e97,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x503e9a
{
Step s(m,0x503e9a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503e9b
{
Step s(m,0x503e9b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503e9c
{
Step s(m,0x503e9c,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x503ea0
{
Step s(m,0x503ea0,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503ea1
{
Step s(m,0x503ea1,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x503ea3
{
Step s(m,0x503ea3,5);
return s.call(0x503e20,0x503910,0x503ea8);
}
L503ea8:
// guest 0x503ea8
{
Step s(m,0x503ea8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x503ea9
{
Step s(m,0x503ea9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x503eaa
{
Step s(m,0x503eaa,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x503eab
{
Step s(m,0x503eab,3);
return s.ret(4);
}
}
Transfer fn_503eb0(Machine& m,u32 pc){
switch(pc){
case 0x503eb0:goto L503eb0;
case 0x503f14:goto L503f14;
case 0x503f38:goto L503f38;
default: throw Fault{Stop::unknown_pc,pc};
}
L503eb0:
// guest 0x503eb0
{
Step s(m,0x503eb0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503eb1
{
Step s(m,0x503eb1,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503eb2
{
Step s(m,0x503eb2,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x503eb4
{
Step s(m,0x503eb4,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503eb5
{
Step s(m,0x503eb5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x503eb8
{
Step s(m,0x503eb8,2);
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
// guest 0x503eba
{
Step s(m,0x503eba,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L503ec0;
}
// guest 0x503ebc
{
Step s(m,0x503ebc,2);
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
// guest 0x503ebe
{
Step s(m,0x503ebe,2);
s.retire();
goto L503ed6;
}
L503ec0:
// guest 0x503ec0
{
Step s(m,0x503ec0,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x503ec3
{
Step s(m,0x503ec3,2);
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
// guest 0x503ec5
{
Step s(m,0x503ec5,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x503eca
{
Step s(m,0x503eca,2);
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
// guest 0x503ecc
{
Step s(m,0x503ecc,3);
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
// guest 0x503ecf
{
Step s(m,0x503ecf,2);
s.put(4,4,s.reg(8,4));
s.retire();
}
// guest 0x503ed1
{
Step s(m,0x503ed1,3);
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
// guest 0x503ed4
{
Step s(m,0x503ed4,2);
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
L503ed6:
// guest 0x503ed6
{
Step s(m,0x503ed6,2);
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
// guest 0x503ed8
{
Step s(m,0x503ed8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L503f23;
}
// guest 0x503eda
{
Step s(m,0x503eda,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x503edd
{
Step s(m,0x503edd,2);
s.set_flag(512,less(s.reg(8,4),s.reg(28,4),32));
s.set_flag(516,((s.reg(8,4)^s.reg(28,4)^(s.reg(8,4)-s.reg(28,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),s.reg(28,4),32));
s.put(8,4,sub(s.reg(8,4),s.reg(28,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x503edf
{
Step s(m,0x503edf,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x503ee4
{
Step s(m,0x503ee4,2);
[[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
[[maybe_unused]] const Word t1=sext(s.reg(8,4),32,64);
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
// guest 0x503ee6
{
Step s(m,0x503ee6,3);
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
// guest 0x503ee9
{
Step s(m,0x503ee9,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x503eeb
{
Step s(m,0x503eeb,3);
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
// guest 0x503eee
{
Step s(m,0x503eee,2);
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
// guest 0x503ef0
{
Step s(m,0x503ef0,2);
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
// guest 0x503ef2
{
Step s(m,0x503ef2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L503f23;
}
// guest 0x503ef4
{
Step s(m,0x503ef4,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x503ef8
{
Step s(m,0x503ef8,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x503efc
{
Step s(m,0x503efc,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x503eff
{
Step s(m,0x503eff,5);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x503f04
{
Step s(m,0x503f04,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x503f08
{
Step s(m,0x503f08,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503f09
{
Step s(m,0x503f09,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503f0a
{
Step s(m,0x503f0a,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503f0b
{
Step s(m,0x503f0b,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503f0c
{
Step s(m,0x503f0c,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503f0e
{
Step s(m,0x503f0e,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503f0f
{
Step s(m,0x503f0f,5);
return s.call(0x503eb0,0x44d570,0x503f14);
}
L503f14:
// guest 0x503f14
{
Step s(m,0x503f14,3);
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
// guest 0x503f17
{
Step s(m,0x503f17,3);
s.set_flag(512,carry(s.reg(28,4),0x18u,32));
s.set_flag(516,((s.reg(28,4)^0x18u^(s.reg(28,4)+0x18u))>>4)&1);
s.set_flag(523,scarry(s.reg(28,4),0x18u,32));
s.put(28,4,add(s.reg(28,4),0x18u,32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x503f1a
{
Step s(m,0x503f1a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x503f1d
{
Step s(m,0x503f1d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x503f1e
{
Step s(m,0x503f1e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x503f1f
{
Step s(m,0x503f1f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x503f20
{
Step s(m,0x503f20,3);
return s.ret(4);
}
L503f23:
// guest 0x503f23
{
Step s(m,0x503f23,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x503f27
{
Step s(m,0x503f27,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x503f2a
{
Step s(m,0x503f2a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503f2b
{
Step s(m,0x503f2b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503f2c
{
Step s(m,0x503f2c,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x503f30
{
Step s(m,0x503f30,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x503f31
{
Step s(m,0x503f31,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x503f33
{
Step s(m,0x503f33,5);
return s.call(0x503eb0,0x503980,0x503f38);
}
L503f38:
// guest 0x503f38
{
Step s(m,0x503f38,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x503f39
{
Step s(m,0x503f39,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x503f3a
{
Step s(m,0x503f3a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x503f3b
{
Step s(m,0x503f3b,3);
return s.ret(4);
}
}
Transfer fn_504550(Machine& m,u32 pc){
switch(pc){
case 0x504550:goto L504550;
case 0x50455f:goto L50455f;
case 0x504578:goto L504578;
default: throw Fault{Stop::unknown_pc,pc};
}
L504550:
// guest 0x504550
{
Step s(m,0x504550,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x504551
{
Step s(m,0x504551,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x504552
{
Step s(m,0x504552,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x504554
{
Step s(m,0x504554,6);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x164u,32);
s.put(24,4,t0);
s.retire();
}
// guest 0x50455a
{
Step s(m,0x50455a,5);
return s.call(0x504550,0x518ab0,0x50455f);
}
L50455f:
// guest 0x50455f
{
Step s(m,0x50455f,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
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
// guest 0x504563
{
Step s(m,0x504563,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50456f;
}
// guest 0x504565
{
Step s(m,0x504565,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x504568
{
Step s(m,0x504568,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x50456b
{
Step s(m,0x50456b,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x34u,32);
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
L50456f:
// guest 0x50456f
{
Step s(m,0x50456f,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x504570
{
Step s(m,0x504570,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x24u,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x504573
{
Step s(m,0x504573,5);
return s.call(0x504550,0x503e20,0x504578);
}
L504578:
// guest 0x504578
{
Step s(m,0x504578,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x50457b
{
Step s(m,0x50457b,6);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x194u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x504581
{
Step s(m,0x504581,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x504582
{
Step s(m,0x504582,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x504583
{
Step s(m,0x504583,1);
return s.ret(0);
}
}
Transfer fn_5047c0(Machine& m,u32 pc){
switch(pc){
case 0x5047c0:goto L5047c0;
case 0x5047f8:goto L5047f8;
default: throw Fault{Stop::unknown_pc,pc};
}
L5047c0:
// guest 0x5047c0
{
Step s(m,0x5047c0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5047c1
{
Step s(m,0x5047c1,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x5047c3
{
Step s(m,0x5047c3,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5047c4
{
Step s(m,0x5047c4,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x5047c7
{
Step s(m,0x5047c7,2);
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
// guest 0x5047c9
{
Step s(m,0x5047c9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L5047cf;
}
// guest 0x5047cb
{
Step s(m,0x5047cb,2);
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
// guest 0x5047cd
{
Step s(m,0x5047cd,2);
s.retire();
goto L5047e5;
}
L5047cf:
// guest 0x5047cf
{
Step s(m,0x5047cf,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x5047d2
{
Step s(m,0x5047d2,2);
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
// guest 0x5047d4
{
Step s(m,0x5047d4,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x5047d9
{
Step s(m,0x5047d9,2);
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
// guest 0x5047db
{
Step s(m,0x5047db,3);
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
// guest 0x5047de
{
Step s(m,0x5047de,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x5047e0
{
Step s(m,0x5047e0,3);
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
// guest 0x5047e3
{
Step s(m,0x5047e3,2);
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
L5047e5:
// guest 0x5047e5
{
Step s(m,0x5047e5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x5047e8
{
Step s(m,0x5047e8,2);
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
// guest 0x5047ea
{
Step s(m,0x5047ea,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L504825;
}
// guest 0x5047ec
{
Step s(m,0x5047ec,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5047f0
{
Step s(m,0x5047f0,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5047f1
{
Step s(m,0x5047f1,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x5047f3
{
Step s(m,0x5047f3,5);
return s.call(0x5047c0,0x503eb0,0x5047f8);
}
L5047f8:
// guest 0x5047f8
{
Step s(m,0x5047f8,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5047fb
{
Step s(m,0x5047fb,2);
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
// guest 0x5047fd
{
Step s(m,0x5047fd,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L504807;
}
// guest 0x5047ff
{
Step s(m,0x5047ff,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x504800
{
Step s(m,0x504800,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x504803
{
Step s(m,0x504803,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x504804
{
Step s(m,0x504804,3);
return s.ret(4);
}
L504807:
// guest 0x504807
{
Step s(m,0x504807,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50480a
{
Step s(m,0x50480a,2);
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
// guest 0x50480c
{
Step s(m,0x50480c,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x504811
{
Step s(m,0x504811,2);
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
// guest 0x504813
{
Step s(m,0x504813,3);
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
// guest 0x504816
{
Step s(m,0x504816,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x504818
{
Step s(m,0x504818,3);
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
// guest 0x50481b
{
Step s(m,0x50481b,2);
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
// guest 0x50481d
{
Step s(m,0x50481d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x50481e
{
Step s(m,0x50481e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x504821
{
Step s(m,0x504821,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x504822
{
Step s(m,0x504822,3);
return s.ret(4);
}
L504825:
// guest 0x504825
{
Step s(m,0x504825,3);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x504828
{
Step s(m,0x504828,3);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x50482b
{
Step s(m,0x50482b,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50482f
{
Step s(m,0x50482f,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x504831
{
Step s(m,0x504831,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x504833
{
Step s(m,0x504833,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x504836
{
Step s(m,0x504836,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x504839
{
Step s(m,0x504839,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x50483c
{
Step s(m,0x50483c,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x50483f
{
Step s(m,0x50483f,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x504842
{
Step s(m,0x504842,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x504845
{
Step s(m,0x504845,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x504848
{
Step s(m,0x504848,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x50484b
{
Step s(m,0x50484b,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50484e
{
Step s(m,0x50484e,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x14u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x504851
{
Step s(m,0x504851,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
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
// guest 0x504855
{
Step s(m,0x504855,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x504856
{
Step s(m,0x504856,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x504857
{
Step s(m,0x504857,3);
return s.ret(4);
}
}
Transfer fn_506060(Machine& m,u32 pc){
switch(pc){
case 0x506060:goto L506060;
case 0x506071:goto L506071;
case 0x50607e:goto L50607e;
default: throw Fault{Stop::unknown_pc,pc};
}
L506060:
// guest 0x506060
{
Step s(m,0x506060,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x506061
{
Step s(m,0x506061,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x506063
{
Step s(m,0x506063,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x506066
{
Step s(m,0x506066,6);
[[maybe_unused]] const Word t0=0x8b779cu;
s.store(s.reg(24,4),4,t0);
s.retire();
}
// guest 0x50606c
{
Step s(m,0x50606c,5);
return s.call(0x506060,0x5aeed0,0x506071);
}
L506071:
// guest 0x506071
{
Step s(m,0x506071,5);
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
// guest 0x506076
{
Step s(m,0x506076,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L506081;
}
// guest 0x506078
{
Step s(m,0x506078,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x506079
{
Step s(m,0x506079,5);
return s.call(0x506060,0x694fc6,0x50607e);
}
L50607e:
// guest 0x50607e
{
Step s(m,0x50607e,3);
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
L506081:
// guest 0x506081
{
Step s(m,0x506081,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x506083
{
Step s(m,0x506083,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x506084
{
Step s(m,0x506084,3);
return s.ret(4);
}
}
Transfer fn_506690(Machine& m,u32 pc){
switch(pc){
case 0x506690:goto L506690;
case 0x5066bf:goto L5066bf;
default: throw Fault{Stop::unknown_pc,pc};
}
L506690:
// guest 0x506690
{
Step s(m,0x506690,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x506691
{
Step s(m,0x506691,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x506695
{
Step s(m,0x506695,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x506696
{
Step s(m,0x506696,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x506698
{
Step s(m,0x506698,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50669c
{
Step s(m,0x50669c,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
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
// guest 0x50669e
{
Step s(m,0x50669e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L5066c5;
}
// guest 0x5066a0
{
Step s(m,0x5066a0,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5066a3
{
Step s(m,0x5066a3,5);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x5066a8
{
Step s(m,0x5066a8,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x5066ac
{
Step s(m,0x5066ac,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5066ad
{
Step s(m,0x5066ad,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x5066b1
{
Step s(m,0x5066b1,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5066b2
{
Step s(m,0x5066b2,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x5066b6
{
Step s(m,0x5066b6,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5066b7
{
Step s(m,0x5066b7,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5066b8
{
Step s(m,0x5066b8,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5066b9
{
Step s(m,0x5066b9,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5066ba
{
Step s(m,0x5066ba,5);
return s.call(0x506690,0x4d34c0,0x5066bf);
}
L5066bf:
// guest 0x5066bf
{
Step s(m,0x5066bf,3);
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
// guest 0x5066c2
{
Step s(m,0x5066c2,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L5066c5:
// guest 0x5066c5
{
Step s(m,0x5066c5,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5066c9
{
Step s(m,0x5066c9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x5066ca
{
Step s(m,0x5066ca,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x5066cc
{
Step s(m,0x5066cc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x5066cd
{
Step s(m,0x5066cd,3);
return s.ret(12);
}
}
Transfer fn_5066d0(Machine& m,u32 pc){
switch(pc){
case 0x5066d0:goto L5066d0;
case 0x50672a:goto L50672a;
case 0x506762:goto L506762;
default: throw Fault{Stop::unknown_pc,pc};
}
L5066d0:
// guest 0x5066d0
{
Step s(m,0x5066d0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5066d1
{
Step s(m,0x5066d1,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x5066d4
{
Step s(m,0x5066d4,2);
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
// guest 0x5066d6
{
Step s(m,0x5066d6,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5066d7
{
Step s(m,0x5066d7,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L5066dd;
}
// guest 0x5066d9
{
Step s(m,0x5066d9,2);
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
// guest 0x5066db
{
Step s(m,0x5066db,2);
s.retire();
goto L5066f3;
}
L5066dd:
// guest 0x5066dd
{
Step s(m,0x5066dd,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x5066e0
{
Step s(m,0x5066e0,2);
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
// guest 0x5066e2
{
Step s(m,0x5066e2,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x5066e7
{
Step s(m,0x5066e7,2);
[[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
[[maybe_unused]] const Word t1=sext(s.reg(8,4),32,64);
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
// guest 0x5066e9
{
Step s(m,0x5066e9,3);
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
// guest 0x5066ec
{
Step s(m,0x5066ec,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x5066ee
{
Step s(m,0x5066ee,3);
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
// guest 0x5066f1
{
Step s(m,0x5066f1,2);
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
L5066f3:
// guest 0x5066f3
{
Step s(m,0x5066f3,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x5066f7
{
Step s(m,0x5066f7,2);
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
// guest 0x5066f9
{
Step s(m,0x5066f9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50672f;
}
// guest 0x5066fb
{
Step s(m,0x5066fb,2);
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
// guest 0x5066fd
{
Step s(m,0x5066fd,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L506703;
}
// guest 0x5066ff
{
Step s(m,0x5066ff,2);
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
// guest 0x506701
{
Step s(m,0x506701,2);
s.retire();
goto L506719;
}
L506703:
// guest 0x506703
{
Step s(m,0x506703,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x506706
{
Step s(m,0x506706,2);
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
// guest 0x506708
{
Step s(m,0x506708,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x50670d
{
Step s(m,0x50670d,2);
[[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
[[maybe_unused]] const Word t1=sext(s.reg(8,4),32,64);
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
// guest 0x50670f
{
Step s(m,0x50670f,3);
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
// guest 0x506712
{
Step s(m,0x506712,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x506714
{
Step s(m,0x506714,3);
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
// guest 0x506717
{
Step s(m,0x506717,2);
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
L506719:
// guest 0x506719
{
Step s(m,0x506719,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x50671c
{
Step s(m,0x50671c,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(24,4,t0);
s.retire();
}
// guest 0x506720
{
Step s(m,0x506720,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x506721
{
Step s(m,0x506721,2);
s.set_flag(512,less(s.reg(28,4),s.reg(0,4),32));
s.set_flag(516,((s.reg(28,4)^s.reg(0,4)^(s.reg(28,4)-s.reg(0,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),s.reg(0,4),32));
s.put(28,4,sub(s.reg(28,4),s.reg(0,4),32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x506723
{
Step s(m,0x506723,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x506724
{
Step s(m,0x506724,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x506725
{
Step s(m,0x506725,5);
return s.call(0x5066d0,0x4d4820,0x50672a);
}
L50672a:
// guest 0x50672a
{
Step s(m,0x50672a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x50672b
{
Step s(m,0x50672b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50672c
{
Step s(m,0x50672c,3);
return s.ret(28);
}
L50672f:
// guest 0x50672f
{
Step s(m,0x50672f,2);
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
// guest 0x506731
{
Step s(m,0x506731,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L506763;
}
// guest 0x506733
{
Step s(m,0x506733,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x506734
{
Step s(m,0x506734,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x506737
{
Step s(m,0x506737,2);
s.put(8,4,s.reg(12,4));
s.retire();
}
// guest 0x506739
{
Step s(m,0x506739,2);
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
// guest 0x50673b
{
Step s(m,0x50673b,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x506740
{
Step s(m,0x506740,2);
[[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
[[maybe_unused]] const Word t1=sext(s.reg(8,4),32,64);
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
// guest 0x506742
{
Step s(m,0x506742,3);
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
// guest 0x506745
{
Step s(m,0x506745,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x506747
{
Step s(m,0x506747,3);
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
// guest 0x50674a
{
Step s(m,0x50674a,2);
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
// guest 0x50674c
{
Step s(m,0x50674c,2);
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
// guest 0x50674e
{
Step s(m,0x50674e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L506762;
}
// guest 0x506750
{
Step s(m,0x506750,3);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x506753
{
Step s(m,0x506753,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x506754
{
Step s(m,0x506754,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x506757
{
Step s(m,0x506757,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x506758
{
Step s(m,0x506758,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x50675c
{
Step s(m,0x50675c,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50675d
{
Step s(m,0x50675d,5);
return s.call(0x5066d0,0x506690,0x506762);
}
L506762:
// guest 0x506762
{
Step s(m,0x506762,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
L506763:
// guest 0x506763
{
Step s(m,0x506763,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x506764
{
Step s(m,0x506764,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x506765
{
Step s(m,0x506765,3);
return s.ret(28);
}
}
Transfer fn_506770(Machine& m,u32 pc){
switch(pc){
case 0x506770:goto L506770;
case 0x5067d2:goto L5067d2;
default: throw Fault{Stop::unknown_pc,pc};
}
L506770:
// guest 0x506770
{
Step s(m,0x506770,3);
s.set_flag(512,less(s.reg(16,4),0x18u,32));
s.set_flag(516,((s.reg(16,4)^0x18u^(s.reg(16,4)-0x18u))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0x18u,32));
s.put(16,4,sub(s.reg(16,4),0x18u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x506773
{
Step s(m,0x506773,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x506774
{
Step s(m,0x506774,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x506776
{
Step s(m,0x506776,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x506779
{
Step s(m,0x506779,2);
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
// guest 0x50677b
{
Step s(m,0x50677b,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50677c
{
Step s(m,0x50677c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L506794;
}
// guest 0x50677e
{
Step s(m,0x50677e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x506781
{
Step s(m,0x506781,2);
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
// guest 0x506783
{
Step s(m,0x506783,5);
s.put(0,4,0x2aaaaaabu);
s.retire();
}
// guest 0x506788
{
Step s(m,0x506788,2);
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
// guest 0x50678a
{
Step s(m,0x50678a,3);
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
// guest 0x50678d
{
Step s(m,0x50678d,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x50678f
{
Step s(m,0x50678f,3);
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
// guest 0x506792
{
Step s(m,0x506792,2);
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
L506794:
// guest 0x506794
{
Step s(m,0x506794,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x506798
{
Step s(m,0x506798,2);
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
// guest 0x50679a
{
Step s(m,0x50679a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L5067d2;
}
// guest 0x50679c
{
Step s(m,0x50679c,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x5067a0
{
Step s(m,0x5067a0,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x5067a4
{
Step s(m,0x5067a4,3);
s.set_flag(512,less(s.reg(16,4),0x18u,32));
s.set_flag(516,((s.reg(16,4)^0x18u^(s.reg(16,4)-0x18u))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0x18u,32));
s.put(16,4,sub(s.reg(16,4),0x18u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x5067a7
{
Step s(m,0x5067a7,2);
s.put(0,4,s.reg(16,4));
s.retire();
}
// guest 0x5067a9
{
Step s(m,0x5067a9,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x5067ab
{
Step s(m,0x5067ab,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x5067af
{
Step s(m,0x5067af,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x5067b2
{
Step s(m,0x5067b2,4);
[[maybe_unused]] const Word t0=add(0x2cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x5067b6
{
Step s(m,0x5067b6,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x5067b9
{
Step s(m,0x5067b9,4);
[[maybe_unused]] const Word t0=add(0x30u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x5067bd
{
Step s(m,0x5067bd,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x5067c0
{
Step s(m,0x5067c0,4);
[[maybe_unused]] const Word t0=add(0x34u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x5067c4
{
Step s(m,0x5067c4,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x5067c7
{
Step s(m,0x5067c7,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5067c8
{
Step s(m,0x5067c8,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x5067ca
{
Step s(m,0x5067ca,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x14u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x5067cd
{
Step s(m,0x5067cd,5);
return s.call(0x506770,0x5066d0,0x5067d2);
}
L5067d2:
// guest 0x5067d2
{
Step s(m,0x5067d2,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x5067d5
{
Step s(m,0x5067d5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x5067d6
{
Step s(m,0x5067d6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x5067d7
{
Step s(m,0x5067d7,3);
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
// guest 0x5067da
{
Step s(m,0x5067da,3);
return s.ret(4);
}
}
Transfer fn_506920(Machine& m,u32 pc){
switch(pc){
case 0x506920:goto L506920;
case 0x506933:goto L506933;
case 0x506962:goto L506962;
case 0x50696f:goto L50696f;
default: throw Fault{Stop::unknown_pc,pc};
}
L506920:
// guest 0x506920
{
Step s(m,0x506920,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x506921
{
Step s(m,0x506921,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x506923
{
Step s(m,0x506923,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xfcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x506929
{
Step s(m,0x506929,2);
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
// guest 0x50692b
{
Step s(m,0x50692b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L506936;
}
// guest 0x50692d
{
Step s(m,0x50692d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50692e
{
Step s(m,0x50692e,5);
return s.call(0x506920,0x694fc6,0x506933);
}
L506933:
// guest 0x506933
{
Step s(m,0x506933,3);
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
L506936:
// guest 0x506936
{
Step s(m,0x506936,10);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xfcu,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x506940
{
Step s(m,0x506940,10);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x100u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x50694a
{
Step s(m,0x50694a,10);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x104u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x506954
{
Step s(m,0x506954,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x506957
{
Step s(m,0x506957,6);
[[maybe_unused]] const Word t0=0x8b779cu;
s.store(s.reg(24,4),4,t0);
s.retire();
}
// guest 0x50695d
{
Step s(m,0x50695d,5);
return s.call(0x506920,0x5aeed0,0x506962);
}
L506962:
// guest 0x506962
{
Step s(m,0x506962,5);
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
// guest 0x506967
{
Step s(m,0x506967,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L506972;
}
// guest 0x506969
{
Step s(m,0x506969,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50696a
{
Step s(m,0x50696a,5);
return s.call(0x506920,0x694fc6,0x50696f);
}
L50696f:
// guest 0x50696f
{
Step s(m,0x50696f,3);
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
L506972:
// guest 0x506972
{
Step s(m,0x506972,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x506974
{
Step s(m,0x506974,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x506975
{
Step s(m,0x506975,3);
return s.ret(4);
}
}
Transfer fn_506980(Machine& m,u32 pc){
switch(pc){
case 0x506980:goto L506980;
default: throw Fault{Stop::unknown_pc,pc};
}
L506980:
// guest 0x506980
{
Step s(m,0x506980,6);
[[maybe_unused]] const Word t0=0x8b77bcu;
s.store(s.reg(4,4),4,t0);
s.retire();
}
// guest 0x506986
{
Step s(m,0x506986,1);
return s.ret(0);
}
}
Transfer fn_506c10(Machine& m,u32 pc){
switch(pc){
case 0x506c10:goto L506c10;
case 0x506c20:goto L506c20;
case 0x506c4b:goto L506c4b;
default: throw Fault{Stop::unknown_pc,pc};
}
L506c10:
// guest 0x506c10
{
Step s(m,0x506c10,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x506c11
{
Step s(m,0x506c11,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x506c13
{
Step s(m,0x506c13,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x506c16
{
Step s(m,0x506c16,2);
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
// guest 0x506c18
{
Step s(m,0x506c18,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L506c23;
}
// guest 0x506c1a
{
Step s(m,0x506c1a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x506c1b
{
Step s(m,0x506c1b,5);
return s.call(0x506c10,0x694fc6,0x506c20);
}
L506c20:
// guest 0x506c20
{
Step s(m,0x506c20,3);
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
L506c23:
// guest 0x506c23
{
Step s(m,0x506c23,5);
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
// guest 0x506c28
{
Step s(m,0x506c28,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x506c2f
{
Step s(m,0x506c2f,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x506c36
{
Step s(m,0x506c36,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x506c3d
{
Step s(m,0x506c3d,6);
[[maybe_unused]] const Word t0=0x8b77bcu;
s.store(s.reg(24,4),4,t0);
s.retire();
}
// guest 0x506c43
{
Step s(m,0x506c43,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L506c4e;
}
// guest 0x506c45
{
Step s(m,0x506c45,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x506c46
{
Step s(m,0x506c46,5);
return s.call(0x506c10,0x694fc6,0x506c4b);
}
L506c4b:
// guest 0x506c4b
{
Step s(m,0x506c4b,3);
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
L506c4e:
// guest 0x506c4e
{
Step s(m,0x506c4e,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x506c50
{
Step s(m,0x506c50,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x506c51
{
Step s(m,0x506c51,3);
return s.ret(4);
}
}
Transfer fn_508490(Machine& m,u32 pc){
switch(pc){
case 0x508490:goto L508490;
case 0x5084b1:goto L5084b1;
case 0x508534:goto L508534;
default: throw Fault{Stop::unknown_pc,pc};
}
L508490:
// guest 0x508490
{
Step s(m,0x508490,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x508491
{
Step s(m,0x508491,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x508495
{
Step s(m,0x508495,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x508496
{
Step s(m,0x508496,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x50849a
{
Step s(m,0x50849a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50849b
{
Step s(m,0x50849b,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x50849d
{
Step s(m,0x50849d,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5084a0
{
Step s(m,0x5084a0,2);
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
// guest 0x5084a2
{
Step s(m,0x5084a2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L5084da;
}
// guest 0x5084a4
{
Step s(m,0x5084a4,2);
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
// guest 0x5084a6
{
Step s(m,0x5084a6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L5084da;
}
// guest 0x5084a8
{
Step s(m,0x5084a8,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5084ab
{
Step s(m,0x5084ab,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5084ac
{
Step s(m,0x5084ac,5);
return s.call(0x508490,0x6ccec0,0x5084b1);
}
L5084b1:
// guest 0x5084b1
{
Step s(m,0x5084b1,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5084b4
{
Step s(m,0x5084b4,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x5084b7
{
Step s(m,0x5084b7,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5084ba
{
Step s(m,0x5084ba,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x5084c1
{
Step s(m,0x5084c1,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x5084c3
{
Step s(m,0x5084c3,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5084c6
{
Step s(m,0x5084c6,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x5084c9
{
Step s(m,0x5084c9,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x5084cc
{
Step s(m,0x5084cc,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(8,4,t0);
s.retire();
}
// guest 0x5084ce
{
Step s(m,0x5084ce,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5084d2
{
Step s(m,0x5084d2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x5084d3
{
Step s(m,0x5084d3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x5084d4
{
Step s(m,0x5084d4,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x5084d6
{
Step s(m,0x5084d6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x5084d7
{
Step s(m,0x5084d7,3);
return s.ret(12);
}
L5084da:
// guest 0x5084da
{
Step s(m,0x5084da,2);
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
// guest 0x5084dc
{
Step s(m,0x5084dc,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L508538;
}
// guest 0x5084de
{
Step s(m,0x5084de,2);
s.put(28,4,s.reg(28,4));
s.retire();
}
L5084e0:
// guest 0x5084e0
{
Step s(m,0x5084e0,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x15u,32);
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
// guest 0x5084e4
{
Step s(m,0x5084e4,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x5084e6
{
Step s(m,0x5084e6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L508527;
}
// guest 0x5084e8
{
Step s(m,0x5084e8,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5084eb
{
Step s(m,0x5084eb,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x15u,32);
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
// guest 0x5084ef
{
Step s(m,0x5084ef,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50850c;
}
// guest 0x5084f1
{
Step s(m,0x5084f1,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x5084f3
{
Step s(m,0x5084f3,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x5084f5
{
Step s(m,0x5084f5,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x15u,32);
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
// guest 0x5084f9
{
Step s(m,0x5084f9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L508527;
}
// guest 0x5084fb
{
Step s(m,0x5084fb,2);
s.retire();
goto L508500;
}
L508500:
// guest 0x508500
{
Step s(m,0x508500,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x508502
{
Step s(m,0x508502,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x508504
{
Step s(m,0x508504,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x15u,32);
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
// guest 0x508508
{
Step s(m,0x508508,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L508500;
}
// guest 0x50850a
{
Step s(m,0x50850a,2);
s.retire();
goto L508527;
}
L50850c:
// guest 0x50850c
{
Step s(m,0x50850c,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50850f
{
Step s(m,0x50850f,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x15u,32);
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
// guest 0x508513
{
Step s(m,0x508513,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L508525;
}
L508515:
// guest 0x508515
{
Step s(m,0x508515,3);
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
// guest 0x508518
{
Step s(m,0x508518,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L508525;
}
// guest 0x50851a
{
Step s(m,0x50851a,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x50851c
{
Step s(m,0x50851c,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50851f
{
Step s(m,0x50851f,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x15u,32);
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
// guest 0x508523
{
Step s(m,0x508523,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L508515;
}
L508525:
// guest 0x508525
{
Step s(m,0x508525,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
L508527:
// guest 0x508527
{
Step s(m,0x508527,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x508528
{
Step s(m,0x508528,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x50852c
{
Step s(m,0x50852c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50852d
{
Step s(m,0x50852d,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x50852f
{
Step s(m,0x50852f,5);
return s.call(0x508490,0x5081f0,0x508534);
}
L508534:
// guest 0x508534
{
Step s(m,0x508534,2);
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
// guest 0x508536
{
Step s(m,0x508536,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L5084e0;
}
L508538:
// guest 0x508538
{
Step s(m,0x508538,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50853c
{
Step s(m,0x50853c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x50853d
{
Step s(m,0x50853d,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x50853f
{
Step s(m,0x50853f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x508540
{
Step s(m,0x508540,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x508541
{
Step s(m,0x508541,3);
return s.ret(12);
}
}
Transfer fn_509060(Machine& m,u32 pc){
switch(pc){
case 0x509060:goto L509060;
case 0x509068:goto L509068;
case 0x509075:goto L509075;
default: throw Fault{Stop::unknown_pc,pc};
}
L509060:
// guest 0x509060
{
Step s(m,0x509060,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x509061
{
Step s(m,0x509061,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x509063
{
Step s(m,0x509063,5);
return s.call(0x509060,0x508950,0x509068);
}
L509068:
// guest 0x509068
{
Step s(m,0x509068,5);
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
// guest 0x50906d
{
Step s(m,0x50906d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L509078;
}
// guest 0x50906f
{
Step s(m,0x50906f,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x509070
{
Step s(m,0x509070,5);
return s.call(0x509060,0x694fc6,0x509075);
}
L509075:
// guest 0x509075
{
Step s(m,0x509075,3);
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
L509078:
// guest 0x509078
{
Step s(m,0x509078,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x50907a
{
Step s(m,0x50907a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50907b
{
Step s(m,0x50907b,3);
return s.ret(4);
}
}
Transfer fn_509320(Machine& m,u32 pc){
switch(pc){
case 0x509320:goto L509320;
case 0x50936e:goto L50936e;
case 0x5093ce:goto L5093ce;
case 0x5093e4:goto L5093e4;
case 0x5093f2:goto L5093f2;
case 0x509403:goto L509403;
case 0x509422:goto L509422;
case 0x509466:goto L509466;
case 0x509480:goto L509480;
case 0x509498:goto L509498;
case 0x5094ae:goto L5094ae;
case 0x5094b9:goto L5094b9;
case 0x5094cb:goto L5094cb;
default: throw Fault{Stop::unknown_pc,pc};
}
L509320:
// guest 0x509320
{
Step s(m,0x509320,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x509324
{
Step s(m,0x509324,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x509325
{
Step s(m,0x509325,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x509326
{
Step s(m,0x509326,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x509328
{
Step s(m,0x509328,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x50932a
{
Step s(m,0x50932a,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x50932e
{
Step s(m,0x50932e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x509331
{
Step s(m,0x509331,2);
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
// guest 0x509333
{
Step s(m,0x509333,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x509334
{
Step s(m,0x509334,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50933a;
}
// guest 0x509336
{
Step s(m,0x509336,2);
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
// guest 0x509338
{
Step s(m,0x509338,2);
s.retire();
goto L509342;
}
L50933a:
// guest 0x50933a
{
Step s(m,0x50933a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x50933d
{
Step s(m,0x50933d,2);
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
// guest 0x50933f
{
Step s(m,0x50933f,3);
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
L509342:
// guest 0x509342
{
Step s(m,0x509342,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x509346
{
Step s(m,0x509346,2);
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
// guest 0x509348
{
Step s(m,0x509348,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L5094cf;
}
// guest 0x50934e
{
Step s(m,0x50934e,2);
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
// guest 0x509350
{
Step s(m,0x509350,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L509356;
}
// guest 0x509352
{
Step s(m,0x509352,2);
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
// guest 0x509354
{
Step s(m,0x509354,2);
s.retire();
goto L50935e;
}
L509356:
// guest 0x509356
{
Step s(m,0x509356,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x509359
{
Step s(m,0x509359,2);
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
// guest 0x50935b
{
Step s(m,0x50935b,3);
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
L50935e:
// guest 0x50935e
{
Step s(m,0x50935e,5);
s.put(8,4,0x3fffffffu);
s.retire();
}
// guest 0x509363
{
Step s(m,0x509363,2);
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
// guest 0x509365
{
Step s(m,0x509365,2);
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
// guest 0x509367
{
Step s(m,0x509367,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50936e;
}
// guest 0x509369
{
Step s(m,0x509369,5);
return s.call(0x509320,0x508050,0x50936e);
}
L50936e:
// guest 0x50936e
{
Step s(m,0x50936e,2);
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
// guest 0x509370
{
Step s(m,0x509370,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L509376;
}
// guest 0x509372
{
Step s(m,0x509372,2);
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
// guest 0x509374
{
Step s(m,0x509374,2);
s.retire();
goto L50937e;
}
L509376:
// guest 0x509376
{
Step s(m,0x509376,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x509379
{
Step s(m,0x509379,2);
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
// guest 0x50937b
{
Step s(m,0x50937b,3);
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
L50937e:
// guest 0x50937e
{
Step s(m,0x50937e,2);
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
// guest 0x509380
{
Step s(m,0x509380,2);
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
// guest 0x509382
{
Step s(m,0x509382,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x509383
{
Step s(m,0x509383,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50943d;
}
// guest 0x509389
{
Step s(m,0x509389,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x50938b
{
Step s(m,0x50938b,2);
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
// guest 0x50938d
{
Step s(m,0x50938d,5);
s.put(8,4,0x3fffffffu);
s.retire();
}
// guest 0x509392
{
Step s(m,0x509392,2);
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
// guest 0x509394
{
Step s(m,0x509394,2);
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
// guest 0x509396
{
Step s(m,0x509396,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50939c;
}
// guest 0x509398
{
Step s(m,0x509398,2);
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
// guest 0x50939a
{
Step s(m,0x50939a,2);
s.retire();
goto L50939e;
}
L50939c:
// guest 0x50939c
{
Step s(m,0x50939c,2);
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
L50939e:
// guest 0x50939e
{
Step s(m,0x50939e,2);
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
// guest 0x5093a0
{
Step s(m,0x5093a0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L5093a6;
}
// guest 0x5093a2
{
Step s(m,0x5093a2,2);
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
// guest 0x5093a4
{
Step s(m,0x5093a4,2);
s.retire();
goto L5093ae;
}
L5093a6:
// guest 0x5093a6
{
Step s(m,0x5093a6,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5093a9
{
Step s(m,0x5093a9,2);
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
// guest 0x5093ab
{
Step s(m,0x5093ab,3);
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
L5093ae:
// guest 0x5093ae
{
Step s(m,0x5093ae,2);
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
// guest 0x5093b0
{
Step s(m,0x5093b0,2);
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
// guest 0x5093b2
{
Step s(m,0x5093b2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L5093c6;
}
// guest 0x5093b4
{
Step s(m,0x5093b4,2);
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
// guest 0x5093b6
{
Step s(m,0x5093b6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L5093bc;
}
// guest 0x5093b8
{
Step s(m,0x5093b8,2);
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
// guest 0x5093ba
{
Step s(m,0x5093ba,2);
s.retire();
goto L5093c4;
}
L5093bc:
// guest 0x5093bc
{
Step s(m,0x5093bc,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x5093bf
{
Step s(m,0x5093bf,2);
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
// guest 0x5093c1
{
Step s(m,0x5093c1,3);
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
L5093c4:
// guest 0x5093c4
{
Step s(m,0x5093c4,2);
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
L5093c6:
// guest 0x5093c6
{
Step s(m,0x5093c6,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5093c8
{
Step s(m,0x5093c8,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5093c9
{
Step s(m,0x5093c9,5);
return s.call(0x509320,0x7b2480,0x5093ce);
}
L5093ce:
// guest 0x5093ce
{
Step s(m,0x5093ce,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x5093d1
{
Step s(m,0x5093d1,3);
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
// guest 0x5093d4
{
Step s(m,0x5093d4,2);
s.put(20,4,s.reg(0,4));
s.retire();
}
// guest 0x5093d6
{
Step s(m,0x5093d6,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5093da
{
Step s(m,0x5093da,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5093db
{
Step s(m,0x5093db,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5093dc
{
Step s(m,0x5093dc,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5093dd
{
Step s(m,0x5093dd,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x5093df
{
Step s(m,0x5093df,5);
return s.call(0x509320,0x7b2800,0x5093e4);
}
L5093e4:
// guest 0x5093e4
{
Step s(m,0x5093e4,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x5093e8
{
Step s(m,0x5093e8,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5093e9
{
Step s(m,0x5093e9,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5093ea
{
Step s(m,0x5093ea,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5093eb
{
Step s(m,0x5093eb,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x5093ed
{
Step s(m,0x5093ed,5);
return s.call(0x509320,0x669e20,0x5093f2);
}
L5093f2:
// guest 0x5093f2
{
Step s(m,0x5093f2,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x5093f6
{
Step s(m,0x5093f6,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5093f7
{
Step s(m,0x5093f7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x5093fa
{
Step s(m,0x5093fa,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5093fb
{
Step s(m,0x5093fb,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5093fc
{
Step s(m,0x5093fc,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x5093fe
{
Step s(m,0x5093fe,5);
return s.call(0x509320,0x7b2800,0x509403);
}
L509403:
// guest 0x509403
{
Step s(m,0x509403,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x509406
{
Step s(m,0x509406,2);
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
// guest 0x509408
{
Step s(m,0x509408,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50940e;
}
// guest 0x50940a
{
Step s(m,0x50940a,2);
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
// guest 0x50940c
{
Step s(m,0x50940c,2);
s.retire();
goto L509416;
}
L50940e:
// guest 0x50940e
{
Step s(m,0x50940e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x509411
{
Step s(m,0x509411,2);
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
// guest 0x509413
{
Step s(m,0x509413,3);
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
L509416:
// guest 0x509416
{
Step s(m,0x509416,2);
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
// guest 0x509418
{
Step s(m,0x509418,2);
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
// guest 0x50941a
{
Step s(m,0x50941a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L509425;
}
// guest 0x50941c
{
Step s(m,0x50941c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50941d
{
Step s(m,0x50941d,5);
return s.call(0x509320,0x694fc6,0x509422);
}
L509422:
// guest 0x509422
{
Step s(m,0x509422,3);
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
L509425:
// guest 0x509425
{
Step s(m,0x509425,4);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x509429
{
Step s(m,0x509429,4);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x50942d
{
Step s(m,0x50942d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x509430
{
Step s(m,0x509430,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x509431
{
Step s(m,0x509431,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x509432
{
Step s(m,0x509432,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x509435
{
Step s(m,0x509435,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x509438
{
Step s(m,0x509438,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x509439
{
Step s(m,0x509439,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x50943a
{
Step s(m,0x50943a,3);
return s.ret(12);
}
L50943d:
// guest 0x50943d
{
Step s(m,0x50943d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x509440
{
Step s(m,0x509440,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x509444
{
Step s(m,0x509444,2);
s.put(4,4,s.reg(20,4));
s.retire();
}
// guest 0x509446
{
Step s(m,0x509446,2);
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
// guest 0x509448
{
Step s(m,0x509448,3);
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
// guest 0x50944b
{
Step s(m,0x50944b,7);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=add(0x0u,t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x509452
{
Step s(m,0x509452,2);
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
// guest 0x509454
{
Step s(m,0x509454,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x509458
{
Step s(m,0x509458,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x50945a
{
Step s(m,0x50945a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L5094a2;
}
// guest 0x50945c
{
Step s(m,0x50945c,2);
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
// guest 0x50945e
{
Step s(m,0x50945e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50945f
{
Step s(m,0x50945f,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x509460
{
Step s(m,0x509460,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x509461
{
Step s(m,0x509461,5);
return s.call(0x509320,0x7b2800,0x509466);
}
L509466:
// guest 0x509466
{
Step s(m,0x509466,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x509469
{
Step s(m,0x509469,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x50946b
{
Step s(m,0x50946b,2);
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
// guest 0x50946d
{
Step s(m,0x50946d,3);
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
// guest 0x509470
{
Step s(m,0x509470,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x509474
{
Step s(m,0x509474,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x509475
{
Step s(m,0x509475,2);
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
// guest 0x509477
{
Step s(m,0x509477,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x509478
{
Step s(m,0x509478,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x509479
{
Step s(m,0x509479,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x50947b
{
Step s(m,0x50947b,5);
return s.call(0x509320,0x669e20,0x509480);
}
L509480:
// guest 0x509480
{
Step s(m,0x509480,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x509484
{
Step s(m,0x509484,3);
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
// guest 0x509487
{
Step s(m,0x509487,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x50948a
{
Step s(m,0x50948a,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x50948e
{
Step s(m,0x50948e,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50948f
{
Step s(m,0x50948f,2);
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
// guest 0x509491
{
Step s(m,0x509491,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x509492
{
Step s(m,0x509492,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x509493
{
Step s(m,0x509493,5);
return s.call(0x509320,0x4b3770,0x509498);
}
L509498:
// guest 0x509498
{
Step s(m,0x509498,3);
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
// guest 0x50949b
{
Step s(m,0x50949b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x50949c
{
Step s(m,0x50949c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x50949d
{
Step s(m,0x50949d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50949e
{
Step s(m,0x50949e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x50949f
{
Step s(m,0x50949f,3);
return s.ret(12);
}
L5094a2:
// guest 0x5094a2
{
Step s(m,0x5094a2,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5094a3
{
Step s(m,0x5094a3,2);
s.put(12,4,s.reg(20,4));
s.retire();
}
// guest 0x5094a5
{
Step s(m,0x5094a5,2);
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
// guest 0x5094a7
{
Step s(m,0x5094a7,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5094a8
{
Step s(m,0x5094a8,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5094a9
{
Step s(m,0x5094a9,5);
return s.call(0x509320,0x7b2800,0x5094ae);
}
L5094ae:
// guest 0x5094ae
{
Step s(m,0x5094ae,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5094af
{
Step s(m,0x5094af,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5094b0
{
Step s(m,0x5094b0,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5094b1
{
Step s(m,0x5094b1,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x5094b4
{
Step s(m,0x5094b4,5);
return s.call(0x509320,0x50aaa0,0x5094b9);
}
L5094b9:
// guest 0x5094b9
{
Step s(m,0x5094b9,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x5094bd
{
Step s(m,0x5094bd,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x5094c1
{
Step s(m,0x5094c1,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5094c2
{
Step s(m,0x5094c2,2);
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
// guest 0x5094c4
{
Step s(m,0x5094c4,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5094c5
{
Step s(m,0x5094c5,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x5094c6
{
Step s(m,0x5094c6,5);
return s.call(0x509320,0x4b3770,0x5094cb);
}
L5094cb:
// guest 0x5094cb
{
Step s(m,0x5094cb,3);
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
// guest 0x5094ce
{
Step s(m,0x5094ce,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
L5094cf:
// guest 0x5094cf
{
Step s(m,0x5094cf,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x5094d0
{
Step s(m,0x5094d0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x5094d1
{
Step s(m,0x5094d1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x5094d2
{
Step s(m,0x5094d2,3);
return s.ret(12);
}
}
Transfer fn_509840(Machine& m,u32 pc){
switch(pc){
case 0x509840:goto L509840;
case 0x509857:goto L509857;
case 0x509860:goto L509860;
default: throw Fault{Stop::unknown_pc,pc};
}
L509840:
// guest 0x509840
{
Step s(m,0x509840,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x509841
{
Step s(m,0x509841,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x509842
{
Step s(m,0x509842,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x509844
{
Step s(m,0x509844,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x509847
{
Step s(m,0x509847,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x509849
{
Step s(m,0x509849,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50984a
{
Step s(m,0x50984a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50984b
{
Step s(m,0x50984b,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x50984f
{
Step s(m,0x50984f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x509850
{
Step s(m,0x509850,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x509852
{
Step s(m,0x509852,5);
return s.call(0x509840,0x508490,0x509857);
}
L509857:
// guest 0x509857
{
Step s(m,0x509857,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50985a
{
Step s(m,0x50985a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50985b
{
Step s(m,0x50985b,5);
return s.call(0x509840,0x694fc6,0x509860);
}
L509860:
// guest 0x509860
{
Step s(m,0x509860,3);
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
// guest 0x509863
{
Step s(m,0x509863,2);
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
// guest 0x509865
{
Step s(m,0x509865,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x509868
{
Step s(m,0x509868,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x50986b
{
Step s(m,0x50986b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50986c
{
Step s(m,0x50986c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x50986d
{
Step s(m,0x50986d,1);
return s.ret(0);
}
}
Transfer fn_50a5e0(Machine& m,u32 pc){
switch(pc){
case 0x50a5e0:goto L50a5e0;
default: throw Fault{Stop::unknown_pc,pc};
}
L50a5e0:
// guest 0x50a5e0
{
Step s(m,0x50a5e0,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x50a5e3
{
Step s(m,0x50a5e3,2);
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
// guest 0x50a5e5
{
Step s(m,0x50a5e5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50a5ea;
}
// guest 0x50a5e7
{
Step s(m,0x50a5e7,2);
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
// guest 0x50a5e9
{
Step s(m,0x50a5e9,1);
return s.ret(0);
}
L50a5ea:
// guest 0x50a5ea
{
Step s(m,0x50a5ea,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50a5ed
{
Step s(m,0x50a5ed,2);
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
// guest 0x50a5ef
{
Step s(m,0x50a5ef,3);
[[maybe_unused]] const Word t0=bit_and(0x5u,0x1fu,32);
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
// guest 0x50a5f2
{
Step s(m,0x50a5f2,1);
return s.ret(0);
}
}
Transfer fn_50a600(Machine& m,u32 pc){
switch(pc){
case 0x50a600:goto L50a600;
default: throw Fault{Stop::unknown_pc,pc};
}
L50a600:
// guest 0x50a600
{
Step s(m,0x50a600,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x50a603
{
Step s(m,0x50a603,2);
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
// guest 0x50a605
{
Step s(m,0x50a605,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50a60a;
}
// guest 0x50a607
{
Step s(m,0x50a607,2);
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
// guest 0x50a609
{
Step s(m,0x50a609,1);
return s.ret(0);
}
L50a60a:
// guest 0x50a60a
{
Step s(m,0x50a60a,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50a60d
{
Step s(m,0x50a60d,2);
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
// guest 0x50a60f
{
Step s(m,0x50a60f,3);
[[maybe_unused]] const Word t0=bit_and(0x3u,0x1fu,32);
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
// guest 0x50a612
{
Step s(m,0x50a612,1);
return s.ret(0);
}
}
Transfer fn_50abf0(Machine& m,u32 pc){
switch(pc){
case 0x50abf0:goto L50abf0;
case 0x50ac17:goto L50ac17;
default: throw Fault{Stop::unknown_pc,pc};
}
L50abf0:
// guest 0x50abf0
{
Step s(m,0x50abf0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50abf1
{
Step s(m,0x50abf1,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x50abf5
{
Step s(m,0x50abf5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50abf6
{
Step s(m,0x50abf6,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x50abfa
{
Step s(m,0x50abfa,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50abfb
{
Step s(m,0x50abfb,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x50abff
{
Step s(m,0x50abff,5);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x50ac04
{
Step s(m,0x50ac04,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50ac08
{
Step s(m,0x50ac08,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50ac09
{
Step s(m,0x50ac09,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50ac0d
{
Step s(m,0x50ac0d,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50ac0e
{
Step s(m,0x50ac0e,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50ac0f
{
Step s(m,0x50ac0f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50ac10
{
Step s(m,0x50ac10,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50ac11
{
Step s(m,0x50ac11,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50ac12
{
Step s(m,0x50ac12,5);
return s.call(0x50abf0,0x61ce30,0x50ac17);
}
L50ac17:
// guest 0x50ac17
{
Step s(m,0x50ac17,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x50ac19
{
Step s(m,0x50ac19,3);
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
// guest 0x50ac1c
{
Step s(m,0x50ac1c,3);
[[maybe_unused]] const Word t0=bit_and(0x5u,0x1fu,32);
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
// guest 0x50ac1f
{
Step s(m,0x50ac1f,2);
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
// guest 0x50ac21
{
Step s(m,0x50ac21,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x50ac22
{
Step s(m,0x50ac22,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50ac23
{
Step s(m,0x50ac23,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x50ac24
{
Step s(m,0x50ac24,3);
return s.ret(12);
}
}
Transfer fn_50aff0(Machine& m,u32 pc){
switch(pc){
case 0x50aff0:goto L50aff0;
case 0x50b03e:goto L50b03e;
case 0x50b09e:goto L50b09e;
case 0x50b0b4:goto L50b0b4;
case 0x50b0c2:goto L50b0c2;
case 0x50b0d3:goto L50b0d3;
case 0x50b0f2:goto L50b0f2;
case 0x50b136:goto L50b136;
case 0x50b150:goto L50b150;
case 0x50b168:goto L50b168;
case 0x50b17e:goto L50b17e;
case 0x50b189:goto L50b189;
case 0x50b19b:goto L50b19b;
default: throw Fault{Stop::unknown_pc,pc};
}
L50aff0:
// guest 0x50aff0
{
Step s(m,0x50aff0,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50aff4
{
Step s(m,0x50aff4,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50aff5
{
Step s(m,0x50aff5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50aff6
{
Step s(m,0x50aff6,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x50aff8
{
Step s(m,0x50aff8,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x50affa
{
Step s(m,0x50affa,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x50affe
{
Step s(m,0x50affe,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50b001
{
Step s(m,0x50b001,2);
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
// guest 0x50b003
{
Step s(m,0x50b003,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b004
{
Step s(m,0x50b004,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50b00a;
}
// guest 0x50b006
{
Step s(m,0x50b006,2);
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
// guest 0x50b008
{
Step s(m,0x50b008,2);
s.retire();
goto L50b012;
}
L50b00a:
// guest 0x50b00a
{
Step s(m,0x50b00a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x50b00d
{
Step s(m,0x50b00d,2);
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
// guest 0x50b00f
{
Step s(m,0x50b00f,3);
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
L50b012:
// guest 0x50b012
{
Step s(m,0x50b012,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x50b016
{
Step s(m,0x50b016,2);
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
// guest 0x50b018
{
Step s(m,0x50b018,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L50b19f;
}
// guest 0x50b01e
{
Step s(m,0x50b01e,2);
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
// guest 0x50b020
{
Step s(m,0x50b020,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50b026;
}
// guest 0x50b022
{
Step s(m,0x50b022,2);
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
// guest 0x50b024
{
Step s(m,0x50b024,2);
s.retire();
goto L50b02e;
}
L50b026:
// guest 0x50b026
{
Step s(m,0x50b026,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50b029
{
Step s(m,0x50b029,2);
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
// guest 0x50b02b
{
Step s(m,0x50b02b,3);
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
L50b02e:
// guest 0x50b02e
{
Step s(m,0x50b02e,5);
s.put(8,4,0x3fffffffu);
s.retire();
}
// guest 0x50b033
{
Step s(m,0x50b033,2);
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
// guest 0x50b035
{
Step s(m,0x50b035,2);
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
// guest 0x50b037
{
Step s(m,0x50b037,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50b03e;
}
// guest 0x50b039
{
Step s(m,0x50b039,5);
return s.call(0x50aff0,0x50a680,0x50b03e);
}
L50b03e:
// guest 0x50b03e
{
Step s(m,0x50b03e,2);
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
// guest 0x50b040
{
Step s(m,0x50b040,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50b046;
}
// guest 0x50b042
{
Step s(m,0x50b042,2);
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
// guest 0x50b044
{
Step s(m,0x50b044,2);
s.retire();
goto L50b04e;
}
L50b046:
// guest 0x50b046
{
Step s(m,0x50b046,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50b049
{
Step s(m,0x50b049,2);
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
// guest 0x50b04b
{
Step s(m,0x50b04b,3);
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
L50b04e:
// guest 0x50b04e
{
Step s(m,0x50b04e,2);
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
// guest 0x50b050
{
Step s(m,0x50b050,2);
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
// guest 0x50b052
{
Step s(m,0x50b052,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b053
{
Step s(m,0x50b053,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50b10d;
}
// guest 0x50b059
{
Step s(m,0x50b059,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x50b05b
{
Step s(m,0x50b05b,2);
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
// guest 0x50b05d
{
Step s(m,0x50b05d,5);
s.put(8,4,0x3fffffffu);
s.retire();
}
// guest 0x50b062
{
Step s(m,0x50b062,2);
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
// guest 0x50b064
{
Step s(m,0x50b064,2);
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
// guest 0x50b066
{
Step s(m,0x50b066,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50b06c;
}
// guest 0x50b068
{
Step s(m,0x50b068,2);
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
// guest 0x50b06a
{
Step s(m,0x50b06a,2);
s.retire();
goto L50b06e;
}
L50b06c:
// guest 0x50b06c
{
Step s(m,0x50b06c,2);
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
L50b06e:
// guest 0x50b06e
{
Step s(m,0x50b06e,2);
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
// guest 0x50b070
{
Step s(m,0x50b070,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50b076;
}
// guest 0x50b072
{
Step s(m,0x50b072,2);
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
// guest 0x50b074
{
Step s(m,0x50b074,2);
s.retire();
goto L50b07e;
}
L50b076:
// guest 0x50b076
{
Step s(m,0x50b076,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50b079
{
Step s(m,0x50b079,2);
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
// guest 0x50b07b
{
Step s(m,0x50b07b,3);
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
L50b07e:
// guest 0x50b07e
{
Step s(m,0x50b07e,2);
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
// guest 0x50b080
{
Step s(m,0x50b080,2);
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
// guest 0x50b082
{
Step s(m,0x50b082,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50b096;
}
// guest 0x50b084
{
Step s(m,0x50b084,2);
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
// guest 0x50b086
{
Step s(m,0x50b086,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50b08c;
}
// guest 0x50b088
{
Step s(m,0x50b088,2);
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
// guest 0x50b08a
{
Step s(m,0x50b08a,2);
s.retire();
goto L50b094;
}
L50b08c:
// guest 0x50b08c
{
Step s(m,0x50b08c,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x50b08f
{
Step s(m,0x50b08f,2);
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
// guest 0x50b091
{
Step s(m,0x50b091,3);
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
L50b094:
// guest 0x50b094
{
Step s(m,0x50b094,2);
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
L50b096:
// guest 0x50b096
{
Step s(m,0x50b096,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b098
{
Step s(m,0x50b098,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b099
{
Step s(m,0x50b099,5);
return s.call(0x50aff0,0x7b2480,0x50b09e);
}
L50b09e:
// guest 0x50b09e
{
Step s(m,0x50b09e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50b0a1
{
Step s(m,0x50b0a1,3);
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
// guest 0x50b0a4
{
Step s(m,0x50b0a4,2);
s.put(20,4,s.reg(0,4));
s.retire();
}
// guest 0x50b0a6
{
Step s(m,0x50b0a6,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50b0aa
{
Step s(m,0x50b0aa,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b0ab
{
Step s(m,0x50b0ab,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b0ac
{
Step s(m,0x50b0ac,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b0ad
{
Step s(m,0x50b0ad,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x50b0af
{
Step s(m,0x50b0af,5);
return s.call(0x50aff0,0x7b2800,0x50b0b4);
}
L50b0b4:
// guest 0x50b0b4
{
Step s(m,0x50b0b4,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x50b0b8
{
Step s(m,0x50b0b8,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b0b9
{
Step s(m,0x50b0b9,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b0ba
{
Step s(m,0x50b0ba,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b0bb
{
Step s(m,0x50b0bb,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x50b0bd
{
Step s(m,0x50b0bd,5);
return s.call(0x50aff0,0x669e20,0x50b0c2);
}
L50b0c2:
// guest 0x50b0c2
{
Step s(m,0x50b0c2,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50b0c6
{
Step s(m,0x50b0c6,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b0c7
{
Step s(m,0x50b0c7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50b0ca
{
Step s(m,0x50b0ca,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b0cb
{
Step s(m,0x50b0cb,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b0cc
{
Step s(m,0x50b0cc,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x50b0ce
{
Step s(m,0x50b0ce,5);
return s.call(0x50aff0,0x7b2800,0x50b0d3);
}
L50b0d3:
// guest 0x50b0d3
{
Step s(m,0x50b0d3,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50b0d6
{
Step s(m,0x50b0d6,2);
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
// guest 0x50b0d8
{
Step s(m,0x50b0d8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50b0de;
}
// guest 0x50b0da
{
Step s(m,0x50b0da,2);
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
// guest 0x50b0dc
{
Step s(m,0x50b0dc,2);
s.retire();
goto L50b0e6;
}
L50b0de:
// guest 0x50b0de
{
Step s(m,0x50b0de,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50b0e1
{
Step s(m,0x50b0e1,2);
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
// guest 0x50b0e3
{
Step s(m,0x50b0e3,3);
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
L50b0e6:
// guest 0x50b0e6
{
Step s(m,0x50b0e6,2);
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
// guest 0x50b0e8
{
Step s(m,0x50b0e8,2);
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
// guest 0x50b0ea
{
Step s(m,0x50b0ea,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L50b0f5;
}
// guest 0x50b0ec
{
Step s(m,0x50b0ec,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b0ed
{
Step s(m,0x50b0ed,5);
return s.call(0x50aff0,0x694fc6,0x50b0f2);
}
L50b0f2:
// guest 0x50b0f2
{
Step s(m,0x50b0f2,3);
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
L50b0f5:
// guest 0x50b0f5
{
Step s(m,0x50b0f5,4);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x50b0f9
{
Step s(m,0x50b0f9,4);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x50b0fd
{
Step s(m,0x50b0fd,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(20,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x50b100
{
Step s(m,0x50b100,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x50b101
{
Step s(m,0x50b101,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x50b102
{
Step s(m,0x50b102,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x50b105
{
Step s(m,0x50b105,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x50b108
{
Step s(m,0x50b108,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50b109
{
Step s(m,0x50b109,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x50b10a
{
Step s(m,0x50b10a,3);
return s.ret(12);
}
L50b10d:
// guest 0x50b10d
{
Step s(m,0x50b10d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x50b110
{
Step s(m,0x50b110,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x50b114
{
Step s(m,0x50b114,2);
s.put(4,4,s.reg(20,4));
s.retire();
}
// guest 0x50b116
{
Step s(m,0x50b116,2);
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
// guest 0x50b118
{
Step s(m,0x50b118,3);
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
// guest 0x50b11b
{
Step s(m,0x50b11b,7);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=add(0x0u,t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x50b122
{
Step s(m,0x50b122,2);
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
// guest 0x50b124
{
Step s(m,0x50b124,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x50b128
{
Step s(m,0x50b128,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x50b12a
{
Step s(m,0x50b12a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50b172;
}
// guest 0x50b12c
{
Step s(m,0x50b12c,2);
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
// guest 0x50b12e
{
Step s(m,0x50b12e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b12f
{
Step s(m,0x50b12f,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b130
{
Step s(m,0x50b130,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b131
{
Step s(m,0x50b131,5);
return s.call(0x50aff0,0x7b2800,0x50b136);
}
L50b136:
// guest 0x50b136
{
Step s(m,0x50b136,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50b139
{
Step s(m,0x50b139,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x50b13b
{
Step s(m,0x50b13b,2);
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
// guest 0x50b13d
{
Step s(m,0x50b13d,3);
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
// guest 0x50b140
{
Step s(m,0x50b140,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x50b144
{
Step s(m,0x50b144,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b145
{
Step s(m,0x50b145,2);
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
// guest 0x50b147
{
Step s(m,0x50b147,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b148
{
Step s(m,0x50b148,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b149
{
Step s(m,0x50b149,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x50b14b
{
Step s(m,0x50b14b,5);
return s.call(0x50aff0,0x669e20,0x50b150);
}
L50b150:
// guest 0x50b150
{
Step s(m,0x50b150,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50b154
{
Step s(m,0x50b154,3);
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
// guest 0x50b157
{
Step s(m,0x50b157,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x50b15a
{
Step s(m,0x50b15a,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x50b15e
{
Step s(m,0x50b15e,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b15f
{
Step s(m,0x50b15f,2);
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
// guest 0x50b161
{
Step s(m,0x50b161,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b162
{
Step s(m,0x50b162,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b163
{
Step s(m,0x50b163,5);
return s.call(0x50aff0,0x4b3770,0x50b168);
}
L50b168:
// guest 0x50b168
{
Step s(m,0x50b168,3);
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
// guest 0x50b16b
{
Step s(m,0x50b16b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x50b16c
{
Step s(m,0x50b16c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x50b16d
{
Step s(m,0x50b16d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50b16e
{
Step s(m,0x50b16e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x50b16f
{
Step s(m,0x50b16f,3);
return s.ret(12);
}
L50b172:
// guest 0x50b172
{
Step s(m,0x50b172,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b173
{
Step s(m,0x50b173,2);
s.put(12,4,s.reg(20,4));
s.retire();
}
// guest 0x50b175
{
Step s(m,0x50b175,2);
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
// guest 0x50b177
{
Step s(m,0x50b177,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b178
{
Step s(m,0x50b178,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b179
{
Step s(m,0x50b179,5);
return s.call(0x50aff0,0x7b2800,0x50b17e);
}
L50b17e:
// guest 0x50b17e
{
Step s(m,0x50b17e,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b17f
{
Step s(m,0x50b17f,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b180
{
Step s(m,0x50b180,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b181
{
Step s(m,0x50b181,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x50b184
{
Step s(m,0x50b184,5);
return s.call(0x50aff0,0x50aaa0,0x50b189);
}
L50b189:
// guest 0x50b189
{
Step s(m,0x50b189,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50b18d
{
Step s(m,0x50b18d,4);
[[maybe_unused]] const Word t0=add(0x28u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x50b191
{
Step s(m,0x50b191,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b192
{
Step s(m,0x50b192,2);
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
// guest 0x50b194
{
Step s(m,0x50b194,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b195
{
Step s(m,0x50b195,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50b196
{
Step s(m,0x50b196,5);
return s.call(0x50aff0,0x4b3770,0x50b19b);
}
L50b19b:
// guest 0x50b19b
{
Step s(m,0x50b19b,3);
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
// guest 0x50b19e
{
Step s(m,0x50b19e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
L50b19f:
// guest 0x50b19f
{
Step s(m,0x50b19f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x50b1a0
{
Step s(m,0x50b1a0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50b1a1
{
Step s(m,0x50b1a1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x50b1a2
{
Step s(m,0x50b1a2,3);
return s.ret(12);
}
}
Transfer fn_50b1b0(Machine& m,u32 pc){
switch(pc){
case 0x50b1b0:goto L50b1b0;
default: throw Fault{Stop::unknown_pc,pc};
}
L50b1b0:
// guest 0x50b1b0
{
Step s(m,0x50b1b0,2);
s.put(0,4,s.reg(4,4));
s.retire();
}
// guest 0x50b1b2
{
Step s(m,0x50b1b2,2);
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
// guest 0x50b1b4
{
Step s(m,0x50b1b4,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x50b1b7
{
Step s(m,0x50b1b7,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x50b1ba
{
Step s(m,0x50b1ba,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x50b1bd
{
Step s(m,0x50b1bd,1);
return s.ret(0);
}
}
Transfer fn_50c030(Machine& m,u32 pc){
switch(pc){
case 0x50c030:goto L50c030;
case 0x50c063:goto L50c063;
default: throw Fault{Stop::unknown_pc,pc};
}
L50c030:
// guest 0x50c030
{
Step s(m,0x50c030,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c031
{
Step s(m,0x50c031,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c032
{
Step s(m,0x50c032,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x50c034
{
Step s(m,0x50c034,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50c037
{
Step s(m,0x50c037,2);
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
// guest 0x50c039
{
Step s(m,0x50c039,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50c03d
{
Step s(m,0x50c03d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L50c049;
}
// guest 0x50c03f
{
Step s(m,0x50c03f,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x50c042
{
Step s(m,0x50c042,2);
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
// guest 0x50c044
{
Step s(m,0x50c044,3);
[[maybe_unused]] const Word t0=bit_and(0x3u,0x1fu,32);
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
// guest 0x50c047
{
Step s(m,0x50c047,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50c04d;
}
L50c049:
// guest 0x50c049
{
Step s(m,0x50c049,2);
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
// guest 0x50c04b
{
Step s(m,0x50c04b,2);
s.retire();
goto L50c054;
}
L50c04d:
// guest 0x50c04d
{
Step s(m,0x50c04d,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x50c04f
{
Step s(m,0x50c04f,2);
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
// guest 0x50c051
{
Step s(m,0x50c051,3);
[[maybe_unused]] const Word t0=bit_and(0x3u,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.put(24,4,sar(s.reg(24,4),t0,32));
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
[[maybe_unused]] const Word t22=sless(s.reg(24,4),0x0u,32);
[[maybe_unused]] const Word t23=bool_negate(t21);
[[maybe_unused]] const Word t24=bit_and(t23,s.flag(519),8);
[[maybe_unused]] const Word t25=bit_and(t21,t22,8);
s.set_flag(519,bit_or(t24,t25,8));
[[maybe_unused]] const Word t27=equal(s.reg(24,4),0x0u,32);
[[maybe_unused]] const Word t28=bool_negate(t21);
[[maybe_unused]] const Word t29=bit_and(t28,s.flag(518),8);
[[maybe_unused]] const Word t30=bit_and(t21,t27,8);
s.set_flag(518,bit_or(t29,t30,8));
[[maybe_unused]] const Word t32=bit_and(s.reg(24,4),0xffu,32);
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
L50c054:
// guest 0x50c054
{
Step s(m,0x50c054,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50c058
{
Step s(m,0x50c058,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c059
{
Step s(m,0x50c059,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c05b
{
Step s(m,0x50c05b,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c05c
{
Step s(m,0x50c05c,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x50c05e
{
Step s(m,0x50c05e,5);
return s.call(0x50c030,0x50b1c0,0x50c063);
}
L50c063:
// guest 0x50c063
{
Step s(m,0x50c063,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50c066
{
Step s(m,0x50c066,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50c06a
{
Step s(m,0x50c06a,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x50c06d
{
Step s(m,0x50c06d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x50c06e
{
Step s(m,0x50c06e,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x50c070
{
Step s(m,0x50c070,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50c071
{
Step s(m,0x50c071,3);
return s.ret(12);
}
}
Transfer fn_50c080(Machine& m,u32 pc){
switch(pc){
case 0x50c080:goto L50c080;
case 0x50c0d0:goto L50c0d0;
default: throw Fault{Stop::unknown_pc,pc};
}
L50c080:
// guest 0x50c080
{
Step s(m,0x50c080,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c081
{
Step s(m,0x50c081,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x50c085
{
Step s(m,0x50c085,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c086
{
Step s(m,0x50c086,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c087
{
Step s(m,0x50c087,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x50c089
{
Step s(m,0x50c089,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x50c08c
{
Step s(m,0x50c08c,2);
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
// guest 0x50c08e
{
Step s(m,0x50c08e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L50c0a8;
}
// guest 0x50c090
{
Step s(m,0x50c090,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50c093
{
Step s(m,0x50c093,2);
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
// guest 0x50c095
{
Step s(m,0x50c095,5);
s.put(0,4,0x66666667u);
s.retire();
}
// guest 0x50c09a
{
Step s(m,0x50c09a,2);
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
// guest 0x50c09c
{
Step s(m,0x50c09c,3);
[[maybe_unused]] const Word t0=bit_and(0x3u,0x1fu,32);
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
// guest 0x50c09f
{
Step s(m,0x50c09f,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x50c0a1
{
Step s(m,0x50c0a1,3);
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
// guest 0x50c0a4
{
Step s(m,0x50c0a4,2);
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
// guest 0x50c0a6
{
Step s(m,0x50c0a6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50c0ac;
}
L50c0a8:
// guest 0x50c0a8
{
Step s(m,0x50c0a8,2);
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
// guest 0x50c0aa
{
Step s(m,0x50c0aa,2);
s.retire();
goto L50c0c1;
}
L50c0ac:
// guest 0x50c0ac
{
Step s(m,0x50c0ac,2);
s.put(4,4,s.reg(12,4));
s.retire();
}
// guest 0x50c0ae
{
Step s(m,0x50c0ae,2);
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
// guest 0x50c0b0
{
Step s(m,0x50c0b0,5);
s.put(0,4,0x66666667u);
s.retire();
}
// guest 0x50c0b5
{
Step s(m,0x50c0b5,2);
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
// guest 0x50c0b7
{
Step s(m,0x50c0b7,3);
[[maybe_unused]] const Word t0=bit_and(0x3u,0x1fu,32);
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
// guest 0x50c0ba
{
Step s(m,0x50c0ba,2);
s.put(24,4,s.reg(8,4));
s.retire();
}
// guest 0x50c0bc
{
Step s(m,0x50c0bc,3);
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
// guest 0x50c0bf
{
Step s(m,0x50c0bf,2);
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
L50c0c1:
// guest 0x50c0c1
{
Step s(m,0x50c0c1,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50c0c5
{
Step s(m,0x50c0c5,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c0c6
{
Step s(m,0x50c0c6,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c0c8
{
Step s(m,0x50c0c8,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c0c9
{
Step s(m,0x50c0c9,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x50c0cb
{
Step s(m,0x50c0cb,5);
return s.call(0x50c080,0x50b670,0x50c0d0);
}
L50c0d0:
// guest 0x50c0d0
{
Step s(m,0x50c0d0,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50c0d3
{
Step s(m,0x50c0d3,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(24,4),t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x50c0d6
{
Step s(m,0x50c0d6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x50c0d7
{
Step s(m,0x50c0d7,3);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x50c0da
{
Step s(m,0x50c0da,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50c0de
{
Step s(m,0x50c0de,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50c0df
{
Step s(m,0x50c0df,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x50c0e1
{
Step s(m,0x50c0e1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x50c0e2
{
Step s(m,0x50c0e2,3);
return s.ret(12);
}
}
Transfer fn_50c0f0(Machine& m,u32 pc){
switch(pc){
case 0x50c0f0:goto L50c0f0;
case 0x50c144:goto L50c144;
default: throw Fault{Stop::unknown_pc,pc};
}
L50c0f0:
// guest 0x50c0f0
{
Step s(m,0x50c0f0,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c0f1
{
Step s(m,0x50c0f1,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x50c0f5
{
Step s(m,0x50c0f5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c0f6
{
Step s(m,0x50c0f6,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c0f7
{
Step s(m,0x50c0f7,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x50c0f9
{
Step s(m,0x50c0f9,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x50c0fc
{
Step s(m,0x50c0fc,2);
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
// guest 0x50c0fe
{
Step s(m,0x50c0fe,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L50c11a;
}
// guest 0x50c100
{
Step s(m,0x50c100,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50c103
{
Step s(m,0x50c103,2);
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
// guest 0x50c105
{
Step s(m,0x50c105,5);
s.put(0,4,0x92492493u);
s.retire();
}
// guest 0x50c10a
{
Step s(m,0x50c10a,2);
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
// guest 0x50c10c
{
Step s(m,0x50c10c,2);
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
// guest 0x50c10e
{
Step s(m,0x50c10e,3);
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
// guest 0x50c111
{
Step s(m,0x50c111,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x50c113
{
Step s(m,0x50c113,3);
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
// guest 0x50c116
{
Step s(m,0x50c116,2);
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
// guest 0x50c118
{
Step s(m,0x50c118,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50c11e;
}
L50c11a:
// guest 0x50c11a
{
Step s(m,0x50c11a,2);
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
// guest 0x50c11c
{
Step s(m,0x50c11c,2);
s.retire();
goto L50c135;
}
L50c11e:
// guest 0x50c11e
{
Step s(m,0x50c11e,2);
s.put(4,4,s.reg(12,4));
s.retire();
}
// guest 0x50c120
{
Step s(m,0x50c120,2);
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
// guest 0x50c122
{
Step s(m,0x50c122,5);
s.put(0,4,0x92492493u);
s.retire();
}
// guest 0x50c127
{
Step s(m,0x50c127,2);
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
// guest 0x50c129
{
Step s(m,0x50c129,2);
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
// guest 0x50c12b
{
Step s(m,0x50c12b,3);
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
// guest 0x50c12e
{
Step s(m,0x50c12e,2);
s.put(24,4,s.reg(8,4));
s.retire();
}
// guest 0x50c130
{
Step s(m,0x50c130,3);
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
// guest 0x50c133
{
Step s(m,0x50c133,2);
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
L50c135:
// guest 0x50c135
{
Step s(m,0x50c135,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50c139
{
Step s(m,0x50c139,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c13a
{
Step s(m,0x50c13a,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c13c
{
Step s(m,0x50c13c,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c13d
{
Step s(m,0x50c13d,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x50c13f
{
Step s(m,0x50c13f,5);
return s.call(0x50c0f0,0x50b930,0x50c144);
}
L50c144:
// guest 0x50c144
{
Step s(m,0x50c144,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50c147
{
Step s(m,0x50c147,7);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=add(0x0u,t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x50c14e
{
Step s(m,0x50c14e,2);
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
// guest 0x50c150
{
Step s(m,0x50c150,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x50c151
{
Step s(m,0x50c151,3);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x50c154
{
Step s(m,0x50c154,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50c158
{
Step s(m,0x50c158,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50c159
{
Step s(m,0x50c159,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x50c15b
{
Step s(m,0x50c15b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x50c15c
{
Step s(m,0x50c15c,3);
return s.ret(12);
}
}
Transfer fn_50c160(Machine& m,u32 pc){
switch(pc){
case 0x50c160:goto L50c160;
case 0x50c1b4:goto L50c1b4;
default: throw Fault{Stop::unknown_pc,pc};
}
L50c160:
// guest 0x50c160
{
Step s(m,0x50c160,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c161
{
Step s(m,0x50c161,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x50c165
{
Step s(m,0x50c165,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c166
{
Step s(m,0x50c166,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c167
{
Step s(m,0x50c167,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x50c169
{
Step s(m,0x50c169,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x50c16c
{
Step s(m,0x50c16c,2);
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
// guest 0x50c16e
{
Step s(m,0x50c16e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L50c18a;
}
// guest 0x50c170
{
Step s(m,0x50c170,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50c173
{
Step s(m,0x50c173,2);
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
// guest 0x50c175
{
Step s(m,0x50c175,5);
s.put(0,4,0x92492493u);
s.retire();
}
// guest 0x50c17a
{
Step s(m,0x50c17a,2);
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
// guest 0x50c17c
{
Step s(m,0x50c17c,2);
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
// guest 0x50c17e
{
Step s(m,0x50c17e,3);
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
// guest 0x50c181
{
Step s(m,0x50c181,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x50c183
{
Step s(m,0x50c183,3);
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
// guest 0x50c186
{
Step s(m,0x50c186,2);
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
// guest 0x50c188
{
Step s(m,0x50c188,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50c18e;
}
L50c18a:
// guest 0x50c18a
{
Step s(m,0x50c18a,2);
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
// guest 0x50c18c
{
Step s(m,0x50c18c,2);
s.retire();
goto L50c1a5;
}
L50c18e:
// guest 0x50c18e
{
Step s(m,0x50c18e,2);
s.put(4,4,s.reg(12,4));
s.retire();
}
// guest 0x50c190
{
Step s(m,0x50c190,2);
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
// guest 0x50c192
{
Step s(m,0x50c192,5);
s.put(0,4,0x92492493u);
s.retire();
}
// guest 0x50c197
{
Step s(m,0x50c197,2);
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
// guest 0x50c199
{
Step s(m,0x50c199,2);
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
// guest 0x50c19b
{
Step s(m,0x50c19b,3);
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
// guest 0x50c19e
{
Step s(m,0x50c19e,2);
s.put(24,4,s.reg(8,4));
s.retire();
}
// guest 0x50c1a0
{
Step s(m,0x50c1a0,3);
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
// guest 0x50c1a3
{
Step s(m,0x50c1a3,2);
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
L50c1a5:
// guest 0x50c1a5
{
Step s(m,0x50c1a5,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50c1a9
{
Step s(m,0x50c1a9,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c1aa
{
Step s(m,0x50c1aa,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c1ac
{
Step s(m,0x50c1ac,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c1ad
{
Step s(m,0x50c1ad,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x50c1af
{
Step s(m,0x50c1af,5);
return s.call(0x50c160,0x50bc10,0x50c1b4);
}
L50c1b4:
// guest 0x50c1b4
{
Step s(m,0x50c1b4,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50c1b7
{
Step s(m,0x50c1b7,7);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=add(0x0u,t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x50c1be
{
Step s(m,0x50c1be,2);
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
// guest 0x50c1c0
{
Step s(m,0x50c1c0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x50c1c1
{
Step s(m,0x50c1c1,3);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x50c1c4
{
Step s(m,0x50c1c4,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50c1c8
{
Step s(m,0x50c1c8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50c1c9
{
Step s(m,0x50c1c9,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x50c1cb
{
Step s(m,0x50c1cb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x50c1cc
{
Step s(m,0x50c1cc,3);
return s.ret(12);
}
}
Transfer fn_50c910(Machine& m,u32 pc){
switch(pc){
case 0x50c910:goto L50c910;
case 0x50c974:goto L50c974;
case 0x50c998:goto L50c998;
default: throw Fault{Stop::unknown_pc,pc};
}
L50c910:
// guest 0x50c910
{
Step s(m,0x50c910,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c911
{
Step s(m,0x50c911,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c912
{
Step s(m,0x50c912,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x50c914
{
Step s(m,0x50c914,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c915
{
Step s(m,0x50c915,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x50c918
{
Step s(m,0x50c918,2);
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
// guest 0x50c91a
{
Step s(m,0x50c91a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50c920;
}
// guest 0x50c91c
{
Step s(m,0x50c91c,2);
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
// guest 0x50c91e
{
Step s(m,0x50c91e,2);
s.retire();
goto L50c936;
}
L50c920:
// guest 0x50c920
{
Step s(m,0x50c920,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50c923
{
Step s(m,0x50c923,2);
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
// guest 0x50c925
{
Step s(m,0x50c925,5);
s.put(0,4,0x66666667u);
s.retire();
}
// guest 0x50c92a
{
Step s(m,0x50c92a,2);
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
// guest 0x50c92c
{
Step s(m,0x50c92c,3);
[[maybe_unused]] const Word t0=bit_and(0x3u,0x1fu,32);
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
// guest 0x50c92f
{
Step s(m,0x50c92f,2);
s.put(4,4,s.reg(8,4));
s.retire();
}
// guest 0x50c931
{
Step s(m,0x50c931,3);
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
// guest 0x50c934
{
Step s(m,0x50c934,2);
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
L50c936:
// guest 0x50c936
{
Step s(m,0x50c936,2);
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
// guest 0x50c938
{
Step s(m,0x50c938,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L50c983;
}
// guest 0x50c93a
{
Step s(m,0x50c93a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x50c93d
{
Step s(m,0x50c93d,2);
s.set_flag(512,less(s.reg(8,4),s.reg(28,4),32));
s.set_flag(516,((s.reg(8,4)^s.reg(28,4)^(s.reg(8,4)-s.reg(28,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(8,4),s.reg(28,4),32));
s.put(8,4,sub(s.reg(8,4),s.reg(28,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x50c93f
{
Step s(m,0x50c93f,5);
s.put(0,4,0x66666667u);
s.retire();
}
// guest 0x50c944
{
Step s(m,0x50c944,2);
[[maybe_unused]] const Word t0=sext(s.reg(0,4),32,64);
[[maybe_unused]] const Word t1=sext(s.reg(8,4),32,64);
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
// guest 0x50c946
{
Step s(m,0x50c946,3);
[[maybe_unused]] const Word t0=bit_and(0x3u,0x1fu,32);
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
// guest 0x50c949
{
Step s(m,0x50c949,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x50c94b
{
Step s(m,0x50c94b,3);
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
// guest 0x50c94e
{
Step s(m,0x50c94e,2);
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
// guest 0x50c950
{
Step s(m,0x50c950,2);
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
// guest 0x50c952
{
Step s(m,0x50c952,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50c983;
}
// guest 0x50c954
{
Step s(m,0x50c954,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50c958
{
Step s(m,0x50c958,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x50c95c
{
Step s(m,0x50c95c,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x50c95f
{
Step s(m,0x50c95f,5);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x50c964
{
Step s(m,0x50c964,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50c968
{
Step s(m,0x50c968,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c969
{
Step s(m,0x50c969,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c96a
{
Step s(m,0x50c96a,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c96b
{
Step s(m,0x50c96b,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c96c
{
Step s(m,0x50c96c,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c96e
{
Step s(m,0x50c96e,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c96f
{
Step s(m,0x50c96f,5);
return s.call(0x50c910,0x4e8980,0x50c974);
}
L50c974:
// guest 0x50c974
{
Step s(m,0x50c974,3);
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
// guest 0x50c977
{
Step s(m,0x50c977,3);
s.set_flag(512,carry(s.reg(28,4),0x14u,32));
s.set_flag(516,((s.reg(28,4)^0x14u^(s.reg(28,4)+0x14u))>>4)&1);
s.set_flag(523,scarry(s.reg(28,4),0x14u,32));
s.put(28,4,add(s.reg(28,4),0x14u,32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x50c97a
{
Step s(m,0x50c97a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x50c97d
{
Step s(m,0x50c97d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x50c97e
{
Step s(m,0x50c97e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50c97f
{
Step s(m,0x50c97f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x50c980
{
Step s(m,0x50c980,3);
return s.ret(4);
}
L50c983:
// guest 0x50c983
{
Step s(m,0x50c983,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50c987
{
Step s(m,0x50c987,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50c98a
{
Step s(m,0x50c98a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c98b
{
Step s(m,0x50c98b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c98c
{
Step s(m,0x50c98c,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x50c990
{
Step s(m,0x50c990,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c991
{
Step s(m,0x50c991,2);
s.put(4,4,s.reg(24,4));
s.retire();
}
// guest 0x50c993
{
Step s(m,0x50c993,5);
return s.call(0x50c910,0x50c080,0x50c998);
}
L50c998:
// guest 0x50c998
{
Step s(m,0x50c998,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x50c999
{
Step s(m,0x50c999,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50c99a
{
Step s(m,0x50c99a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x50c99b
{
Step s(m,0x50c99b,3);
return s.ret(4);
}
}
Transfer fn_50c9a0(Machine& m,u32 pc){
switch(pc){
case 0x50c9a0:goto L50c9a0;
case 0x50ca09:goto L50ca09;
case 0x50ca2e:goto L50ca2e;
default: throw Fault{Stop::unknown_pc,pc};
}
L50c9a0:
// guest 0x50c9a0
{
Step s(m,0x50c9a0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c9a1
{
Step s(m,0x50c9a1,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c9a2
{
Step s(m,0x50c9a2,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c9a3
{
Step s(m,0x50c9a3,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c9a4
{
Step s(m,0x50c9a4,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x50c9a6
{
Step s(m,0x50c9a6,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x50c9a9
{
Step s(m,0x50c9a9,2);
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
// guest 0x50c9ab
{
Step s(m,0x50c9ab,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50c9b1;
}
// guest 0x50c9ad
{
Step s(m,0x50c9ad,2);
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
// guest 0x50c9af
{
Step s(m,0x50c9af,2);
s.retire();
goto L50c9c9;
}
L50c9b1:
// guest 0x50c9b1
{
Step s(m,0x50c9b1,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50c9b4
{
Step s(m,0x50c9b4,2);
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
// guest 0x50c9b6
{
Step s(m,0x50c9b6,5);
s.put(0,4,0x92492493u);
s.retire();
}
// guest 0x50c9bb
{
Step s(m,0x50c9bb,2);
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
// guest 0x50c9bd
{
Step s(m,0x50c9bd,2);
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
// guest 0x50c9bf
{
Step s(m,0x50c9bf,3);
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
// guest 0x50c9c2
{
Step s(m,0x50c9c2,2);
s.put(24,4,s.reg(8,4));
s.retire();
}
// guest 0x50c9c4
{
Step s(m,0x50c9c4,3);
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
// guest 0x50c9c7
{
Step s(m,0x50c9c7,2);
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
L50c9c9:
// guest 0x50c9c9
{
Step s(m,0x50c9c9,2);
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
// guest 0x50c9cb
{
Step s(m,0x50c9cb,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L50ca19;
}
// guest 0x50c9cd
{
Step s(m,0x50c9cd,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50c9d0
{
Step s(m,0x50c9d0,2);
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
// guest 0x50c9d2
{
Step s(m,0x50c9d2,5);
s.put(0,4,0x92492493u);
s.retire();
}
// guest 0x50c9d7
{
Step s(m,0x50c9d7,2);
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
// guest 0x50c9d9
{
Step s(m,0x50c9d9,2);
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
// guest 0x50c9db
{
Step s(m,0x50c9db,3);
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
// guest 0x50c9de
{
Step s(m,0x50c9de,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x50c9e0
{
Step s(m,0x50c9e0,3);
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
// guest 0x50c9e3
{
Step s(m,0x50c9e3,2);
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
// guest 0x50c9e5
{
Step s(m,0x50c9e5,2);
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
// guest 0x50c9e7
{
Step s(m,0x50c9e7,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50ca19;
}
// guest 0x50c9e9
{
Step s(m,0x50c9e9,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50c9ed
{
Step s(m,0x50c9ed,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x50c9f1
{
Step s(m,0x50c9f1,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x50c9f4
{
Step s(m,0x50c9f4,5);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x50c9f9
{
Step s(m,0x50c9f9,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50c9fd
{
Step s(m,0x50c9fd,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c9fe
{
Step s(m,0x50c9fe,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50c9ff
{
Step s(m,0x50c9ff,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50ca00
{
Step s(m,0x50ca00,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50ca01
{
Step s(m,0x50ca01,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50ca03
{
Step s(m,0x50ca03,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50ca04
{
Step s(m,0x50ca04,5);
return s.call(0x50c9a0,0x50ab00,0x50ca09);
}
L50ca09:
// guest 0x50ca09
{
Step s(m,0x50ca09,3);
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
// guest 0x50ca0c
{
Step s(m,0x50ca0c,3);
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
// guest 0x50ca0f
{
Step s(m,0x50ca0f,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x50ca12
{
Step s(m,0x50ca12,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x50ca13
{
Step s(m,0x50ca13,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50ca14
{
Step s(m,0x50ca14,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x50ca15
{
Step s(m,0x50ca15,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x50ca16
{
Step s(m,0x50ca16,3);
return s.ret(4);
}
L50ca19:
// guest 0x50ca19
{
Step s(m,0x50ca19,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50ca1d
{
Step s(m,0x50ca1d,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50ca20
{
Step s(m,0x50ca20,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50ca21
{
Step s(m,0x50ca21,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50ca22
{
Step s(m,0x50ca22,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x50ca26
{
Step s(m,0x50ca26,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50ca27
{
Step s(m,0x50ca27,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x50ca29
{
Step s(m,0x50ca29,5);
return s.call(0x50c9a0,0x50c0f0,0x50ca2e);
}
L50ca2e:
// guest 0x50ca2e
{
Step s(m,0x50ca2e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x50ca2f
{
Step s(m,0x50ca2f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50ca30
{
Step s(m,0x50ca30,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x50ca31
{
Step s(m,0x50ca31,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x50ca32
{
Step s(m,0x50ca32,3);
return s.ret(4);
}
}
Transfer fn_50ca40(Machine& m,u32 pc){
switch(pc){
case 0x50ca40:goto L50ca40;
case 0x50caa9:goto L50caa9;
case 0x50cace:goto L50cace;
default: throw Fault{Stop::unknown_pc,pc};
}
L50ca40:
// guest 0x50ca40
{
Step s(m,0x50ca40,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50ca41
{
Step s(m,0x50ca41,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50ca42
{
Step s(m,0x50ca42,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50ca43
{
Step s(m,0x50ca43,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50ca44
{
Step s(m,0x50ca44,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x50ca46
{
Step s(m,0x50ca46,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x50ca49
{
Step s(m,0x50ca49,2);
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
// guest 0x50ca4b
{
Step s(m,0x50ca4b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50ca51;
}
// guest 0x50ca4d
{
Step s(m,0x50ca4d,2);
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
// guest 0x50ca4f
{
Step s(m,0x50ca4f,2);
s.retire();
goto L50ca69;
}
L50ca51:
// guest 0x50ca51
{
Step s(m,0x50ca51,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50ca54
{
Step s(m,0x50ca54,2);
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
// guest 0x50ca56
{
Step s(m,0x50ca56,5);
s.put(0,4,0x92492493u);
s.retire();
}
// guest 0x50ca5b
{
Step s(m,0x50ca5b,2);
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
// guest 0x50ca5d
{
Step s(m,0x50ca5d,2);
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
// guest 0x50ca5f
{
Step s(m,0x50ca5f,3);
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
// guest 0x50ca62
{
Step s(m,0x50ca62,2);
s.put(24,4,s.reg(8,4));
s.retire();
}
// guest 0x50ca64
{
Step s(m,0x50ca64,3);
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
// guest 0x50ca67
{
Step s(m,0x50ca67,2);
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
L50ca69:
// guest 0x50ca69
{
Step s(m,0x50ca69,2);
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
// guest 0x50ca6b
{
Step s(m,0x50ca6b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L50cab9;
}
// guest 0x50ca6d
{
Step s(m,0x50ca6d,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50ca70
{
Step s(m,0x50ca70,2);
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
// guest 0x50ca72
{
Step s(m,0x50ca72,5);
s.put(0,4,0x92492493u);
s.retire();
}
// guest 0x50ca77
{
Step s(m,0x50ca77,2);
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
// guest 0x50ca79
{
Step s(m,0x50ca79,2);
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
// guest 0x50ca7b
{
Step s(m,0x50ca7b,3);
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
// guest 0x50ca7e
{
Step s(m,0x50ca7e,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x50ca80
{
Step s(m,0x50ca80,3);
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
// guest 0x50ca83
{
Step s(m,0x50ca83,2);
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
// guest 0x50ca85
{
Step s(m,0x50ca85,2);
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
// guest 0x50ca87
{
Step s(m,0x50ca87,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L50cab9;
}
// guest 0x50ca89
{
Step s(m,0x50ca89,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50ca8d
{
Step s(m,0x50ca8d,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x50ca91
{
Step s(m,0x50ca91,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x50ca94
{
Step s(m,0x50ca94,5);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x50ca99
{
Step s(m,0x50ca99,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50ca9d
{
Step s(m,0x50ca9d,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50ca9e
{
Step s(m,0x50ca9e,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50ca9f
{
Step s(m,0x50ca9f,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50caa0
{
Step s(m,0x50caa0,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50caa1
{
Step s(m,0x50caa1,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50caa3
{
Step s(m,0x50caa3,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50caa4
{
Step s(m,0x50caa4,5);
return s.call(0x50ca40,0x50ab00,0x50caa9);
}
L50caa9:
// guest 0x50caa9
{
Step s(m,0x50caa9,3);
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
// guest 0x50caac
{
Step s(m,0x50caac,3);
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
// guest 0x50caaf
{
Step s(m,0x50caaf,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x50cab2
{
Step s(m,0x50cab2,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x50cab3
{
Step s(m,0x50cab3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50cab4
{
Step s(m,0x50cab4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x50cab5
{
Step s(m,0x50cab5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x50cab6
{
Step s(m,0x50cab6,3);
return s.ret(4);
}
L50cab9:
// guest 0x50cab9
{
Step s(m,0x50cab9,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x50cabd
{
Step s(m,0x50cabd,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x50cac0
{
Step s(m,0x50cac0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50cac1
{
Step s(m,0x50cac1,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50cac2
{
Step s(m,0x50cac2,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x50cac6
{
Step s(m,0x50cac6,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x50cac7
{
Step s(m,0x50cac7,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x50cac9
{
Step s(m,0x50cac9,5);
return s.call(0x50ca40,0x50c160,0x50cace);
}
L50cace:
// guest 0x50cace
{
Step s(m,0x50cace,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x50cacf
{
Step s(m,0x50cacf,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x50cad0
{
Step s(m,0x50cad0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x50cad1
{
Step s(m,0x50cad1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x50cad2
{
Step s(m,0x50cad2,3);
return s.ret(4);
}
}
}
