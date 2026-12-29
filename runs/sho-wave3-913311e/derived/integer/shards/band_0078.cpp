#include "machine.hpp"
namespace pcode::integer {
Transfer fn_7802d0(Machine& m,u32 pc){
switch(pc){
case 0x7802d0:goto L7802d0;
case 0x7802e5:goto L7802e5;
case 0x780324:goto L780324;
default: throw Fault{Stop::unknown_pc,pc};
}
L7802d0:
// guest 0x7802d0
{
Step s(m,0x7802d0,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7802d3
{
Step s(m,0x7802d3,4);
[[maybe_unused]] const Word t0=add(0x5u,s.reg(28,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(4,4,t2);
s.retire();
}
// guest 0x7802d7
{
Step s(m,0x7802d7,6);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(t0,0x2800u,32));
s.set_flag(516,((t0^0x2800u^(t0-0x2800u))>>4)&1);
s.set_flag(523,sborrow(t0,0x2800u,32));
[[maybe_unused]] const Word t3=sub(t0,0x2800u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7802dd
{
Step s(m,0x7802dd,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L7802f0;
}
// guest 0x7802df
{
Step s(m,0x7802df,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7802e0
{
Step s(m,0x7802e0,5);
return s.call(0x7802d0,0x780240,0x7802e5);
}
L7802e5:
// guest 0x7802e5
{
Step s(m,0x7802e5,3);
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
// guest 0x7802e8
{
Step s(m,0x7802e8,2);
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
// guest 0x7802ea
{
Step s(m,0x7802ea,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7802f0;
}
// guest 0x7802ec
{
Step s(m,0x7802ec,3);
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
// guest 0x7802ef
{
Step s(m,0x7802ef,1);
return s.ret(0);
}
L7802f0:
// guest 0x7802f0
{
Step s(m,0x7802f0,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x7802f2
{
Step s(m,0x7802f2,5);
s.put(8,4,0x1u);
s.retire();
}
// guest 0x7802f7
{
Step s(m,0x7802f7,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
L7802f8:
// guest 0x7802f8
{
Step s(m,0x7802f8,2);
s.put(0,1,s.reg(4,1));
s.retire();
}
// guest 0x7802fa
{
Step s(m,0x7802fa,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,1,bit_and(s.reg(0,1),0x7fu,8));
s.set_flag(519,sless(s.reg(0,1),0x0u,8));
s.set_flag(518,equal(s.reg(0,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7802fc
{
Step s(m,0x7802fc,3);
[[maybe_unused]] const Word t0=bit_and(0x7u,0x1fu,32);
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
// guest 0x7802ff
{
Step s(m,0x7802ff,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L780303;
}
// guest 0x780301
{
Step s(m,0x780301,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,1,bit_or(s.reg(0,1),0x80u,8));
s.set_flag(519,sless(s.reg(0,1),0x0u,8));
s.set_flag(518,equal(s.reg(0,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
L780303:
// guest 0x780303
{
Step s(m,0x780303,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x780306
{
Step s(m,0x780306,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(24,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(12,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.reg(0,1);
s.store(t2,1,t3);
s.retire();
}
// guest 0x78030a
{
Step s(m,0x78030a,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,s.reg(8,4),32));
s.set_flag(516,((t1^s.reg(8,4)^(t1+s.reg(8,4)))>>4)&1);
s.set_flag(523,scarry(t1,s.reg(8,4),32));
[[maybe_unused]] const Word t4=add(t1,s.reg(8,4),32);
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
// guest 0x78030d
{
Step s(m,0x78030d,2);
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
// guest 0x78030f
{
Step s(m,0x78030f,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x780312
{
Step s(m,0x780312,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7802f8;
}
// guest 0x780314
{
Step s(m,0x780314,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x780318
{
Step s(m,0x780318,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780319
{
Step s(m,0x780319,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78031a
{
Step s(m,0x78031a,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(0,4,t2);
s.retire();
}
// guest 0x78031e
{
Step s(m,0x78031e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78031f
{
Step s(m,0x78031f,5);
return s.call(0x7802d0,0x695030,0x780324);
}
L780324:
// guest 0x780324
{
Step s(m,0x780324,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,s.reg(28,4),32));
s.set_flag(516,((t1^s.reg(28,4)^(t1+s.reg(28,4)))>>4)&1);
s.set_flag(523,scarry(t1,s.reg(28,4),32));
[[maybe_unused]] const Word t4=add(t1,s.reg(28,4),32);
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
// guest 0x780327
{
Step s(m,0x780327,3);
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
// guest 0x78032a
{
Step s(m,0x78032a,2);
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
// guest 0x78032c
{
Step s(m,0x78032c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x78032d
{
Step s(m,0x78032d,1);
return s.ret(0);
}
}
Transfer fn_7803c0(Machine& m,u32 pc){
switch(pc){
case 0x7803c0:goto L7803c0;
case 0x7803f2:goto L7803f2;
case 0x780433:goto L780433;
default: throw Fault{Stop::unknown_pc,pc};
}
L7803c0:
// guest 0x7803c0
{
Step s(m,0x7803c0,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7803c1
{
Step s(m,0x7803c1,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x7803c5
{
Step s(m,0x7803c5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7803c6
{
Step s(m,0x7803c6,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x7803c8
{
Step s(m,0x7803c8,2);
s.put(0,4,s.reg(20,4));
s.retire();
}
// guest 0x7803ca
{
Step s(m,0x7803ca,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7803cb
{
Step s(m,0x7803cb,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1u,32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7803ce
{
Step s(m,0x7803ce,2);
s.put(28,4,s.reg(28,4));
s.retire();
}
L7803d0:
// guest 0x7803d0
{
Step s(m,0x7803d0,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x7803d2
{
Step s(m,0x7803d2,3);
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
// guest 0x7803d5
{
Step s(m,0x7803d5,2);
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
// guest 0x7803d7
{
Step s(m,0x7803d7,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7803d0;
}
// guest 0x7803d9
{
Step s(m,0x7803d9,2);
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
// guest 0x7803db
{
Step s(m,0x7803db,2);
s.put(28,4,s.reg(0,4));
s.retire();
}
// guest 0x7803dd
{
Step s(m,0x7803dd,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7803e0
{
Step s(m,0x7803e0,4);
[[maybe_unused]] const Word t0=add(0xbu,s.reg(28,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(4,4,t2);
s.retire();
}
// guest 0x7803e4
{
Step s(m,0x7803e4,6);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(t0,0x2800u,32));
s.set_flag(516,((t0^0x2800u^(t0-0x2800u))>>4)&1);
s.set_flag(523,sborrow(t0,0x2800u,32));
[[maybe_unused]] const Word t3=sub(t0,0x2800u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7803ea
{
Step s(m,0x7803ea,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L780400;
}
// guest 0x7803ec
{
Step s(m,0x7803ec,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7803ed
{
Step s(m,0x7803ed,5);
return s.call(0x7803c0,0x780240,0x7803f2);
}
L7803f2:
// guest 0x7803f2
{
Step s(m,0x7803f2,3);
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
// guest 0x7803f5
{
Step s(m,0x7803f5,2);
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
// guest 0x7803f7
{
Step s(m,0x7803f7,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L780400;
}
// guest 0x7803f9
{
Step s(m,0x7803f9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7803fa
{
Step s(m,0x7803fa,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7803fb
{
Step s(m,0x7803fb,3);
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
// guest 0x7803fe
{
Step s(m,0x7803fe,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7803ff
{
Step s(m,0x7803ff,1);
return s.ret(0);
}
L780400:
// guest 0x780400
{
Step s(m,0x780400,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x780403
{
Step s(m,0x780403,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x780407
{
Step s(m,0x780407,5);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(24,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(8,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=0x23u;
s.store(t2,1,t3);
s.retire();
}
// guest 0x78040c
{
Step s(m,0x78040c,4);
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
// guest 0x780410
{
Step s(m,0x780410,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
L780413:
// guest 0x780413
{
Step s(m,0x780413,2);
s.put(0,1,s.reg(4,1));
s.retire();
}
// guest 0x780415
{
Step s(m,0x780415,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,1,bit_and(s.reg(0,1),0x7fu,8));
s.set_flag(519,sless(s.reg(0,1),0x0u,8));
s.set_flag(518,equal(s.reg(0,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x780417
{
Step s(m,0x780417,3);
[[maybe_unused]] const Word t0=bit_and(0x7u,0x1fu,32);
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
// guest 0x78041a
{
Step s(m,0x78041a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L78041e;
}
// guest 0x78041c
{
Step s(m,0x78041c,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,1,bit_or(s.reg(0,1),0x80u,8));
s.set_flag(519,sless(s.reg(0,1),0x0u,8));
s.set_flag(518,equal(s.reg(0,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
L78041e:
// guest 0x78041e
{
Step s(m,0x78041e,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(8,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.reg(0,1);
s.store(t2,1,t3);
s.retire();
}
// guest 0x780422
{
Step s(m,0x780422,4);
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
// guest 0x780426
{
Step s(m,0x780426,2);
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
// guest 0x780428
{
Step s(m,0x780428,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x78042b
{
Step s(m,0x78042b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L780413;
}
// guest 0x78042d
{
Step s(m,0x78042d,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78042e
{
Step s(m,0x78042e,5);
return s.call(0x7803c0,0x7802d0,0x780433);
}
L780433:
// guest 0x780433
{
Step s(m,0x780433,3);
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
// guest 0x780436
{
Step s(m,0x780436,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x780437
{
Step s(m,0x780437,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x780438
{
Step s(m,0x780438,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x780439
{
Step s(m,0x780439,1);
return s.ret(0);
}
}
Transfer fn_780440(Machine& m,u32 pc){
switch(pc){
case 0x780440:goto L780440;
case 0x780472:goto L780472;
case 0x7804d8:goto L7804d8;
default: throw Fault{Stop::unknown_pc,pc};
}
L780440:
// guest 0x780440
{
Step s(m,0x780440,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780441
{
Step s(m,0x780441,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x780445
{
Step s(m,0x780445,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780446
{
Step s(m,0x780446,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x780448
{
Step s(m,0x780448,2);
s.put(0,4,s.reg(20,4));
s.retire();
}
// guest 0x78044a
{
Step s(m,0x78044a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78044b
{
Step s(m,0x78044b,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1u,32);
s.put(8,4,t0);
s.retire();
}
// guest 0x78044e
{
Step s(m,0x78044e,2);
s.put(28,4,s.reg(28,4));
s.retire();
}
L780450:
// guest 0x780450
{
Step s(m,0x780450,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
s.put(4,1,t0);
s.retire();
}
// guest 0x780452
{
Step s(m,0x780452,3);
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
// guest 0x780455
{
Step s(m,0x780455,2);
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
// guest 0x780457
{
Step s(m,0x780457,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L780450;
}
// guest 0x780459
{
Step s(m,0x780459,2);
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
// guest 0x78045b
{
Step s(m,0x78045b,2);
s.put(28,4,s.reg(0,4));
s.retire();
}
// guest 0x78045d
{
Step s(m,0x78045d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x780460
{
Step s(m,0x780460,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(28,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(4,4,t2);
s.retire();
}
// guest 0x780464
{
Step s(m,0x780464,6);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(t0,0x2800u,32));
s.set_flag(516,((t0^0x2800u^(t0-0x2800u))>>4)&1);
s.set_flag(523,sborrow(t0,0x2800u,32));
[[maybe_unused]] const Word t3=sub(t0,0x2800u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x78046a
{
Step s(m,0x78046a,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L780480;
}
// guest 0x78046c
{
Step s(m,0x78046c,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78046d
{
Step s(m,0x78046d,5);
return s.call(0x780440,0x780240,0x780472);
}
L780472:
// guest 0x780472
{
Step s(m,0x780472,3);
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
// guest 0x780475
{
Step s(m,0x780475,2);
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
// guest 0x780477
{
Step s(m,0x780477,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L780480;
}
// guest 0x780479
{
Step s(m,0x780479,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x78047a
{
Step s(m,0x78047a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x78047b
{
Step s(m,0x78047b,3);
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
// guest 0x78047e
{
Step s(m,0x78047e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x78047f
{
Step s(m,0x78047f,1);
return s.ret(0);
}
L780480:
// guest 0x780480
{
Step s(m,0x780480,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x780483
{
Step s(m,0x780483,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780484
{
Step s(m,0x780484,5);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(24,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(8,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=0x43u;
s.store(t2,1,t3);
s.retire();
}
// guest 0x780489
{
Step s(m,0x780489,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x78048d
{
Step s(m,0x78048d,5);
s.put(12,4,0x1u);
s.retire();
}
// guest 0x780492
{
Step s(m,0x780492,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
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
// guest 0x780495
{
Step s(m,0x780495,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
L780498:
// guest 0x780498
{
Step s(m,0x780498,2);
s.put(4,1,s.reg(8,1));
s.retire();
}
// guest 0x78049a
{
Step s(m,0x78049a,3);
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
// guest 0x78049d
{
Step s(m,0x78049d,3);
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
// guest 0x7804a0
{
Step s(m,0x7804a0,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7804a5;
}
// guest 0x7804a2
{
Step s(m,0x7804a2,3);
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
L7804a5:
// guest 0x7804a5
{
Step s(m,0x7804a5,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.reg(4,1);
s.store(t2,1,t3);
s.retire();
}
// guest 0x7804a9
{
Step s(m,0x7804a9,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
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
// guest 0x7804ac
{
Step s(m,0x7804ac,2);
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
// guest 0x7804ae
{
Step s(m,0x7804ae,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7804b1
{
Step s(m,0x7804b1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L780498;
}
// guest 0x7804b3
{
Step s(m,0x7804b3,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
L7804b7:
// guest 0x7804b7
{
Step s(m,0x7804b7,2);
s.put(4,1,s.reg(8,1));
s.retire();
}
// guest 0x7804b9
{
Step s(m,0x7804b9,3);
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
// guest 0x7804bc
{
Step s(m,0x7804bc,3);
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
// guest 0x7804bf
{
Step s(m,0x7804bf,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7804c4;
}
// guest 0x7804c1
{
Step s(m,0x7804c1,3);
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
L7804c4:
// guest 0x7804c4
{
Step s(m,0x7804c4,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.reg(4,1);
s.store(t2,1,t3);
s.retire();
}
// guest 0x7804c8
{
Step s(m,0x7804c8,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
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
// guest 0x7804cb
{
Step s(m,0x7804cb,2);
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
// guest 0x7804cd
{
Step s(m,0x7804cd,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7804d0
{
Step s(m,0x7804d0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7804b7;
}
// guest 0x7804d2
{
Step s(m,0x7804d2,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7804d3
{
Step s(m,0x7804d3,5);
return s.call(0x780440,0x7802d0,0x7804d8);
}
L7804d8:
// guest 0x7804d8
{
Step s(m,0x7804d8,3);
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
// guest 0x7804db
{
Step s(m,0x7804db,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x7804dc
{
Step s(m,0x7804dc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7804dd
{
Step s(m,0x7804dd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7804de
{
Step s(m,0x7804de,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x7804df
{
Step s(m,0x7804df,1);
return s.ret(0);
}
}
Transfer fn_7804e0(Machine& m,u32 pc){
switch(pc){
case 0x7804e0:goto L7804e0;
case 0x7804f3:goto L7804f3;
case 0x780511:goto L780511;
default: throw Fault{Stop::unknown_pc,pc};
}
L7804e0:
// guest 0x7804e0
{
Step s(m,0x7804e0,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7804e3
{
Step s(m,0x7804e3,3);
s.set_flag(512,carry(s.reg(0,4),0x10u,32));
s.set_flag(516,((s.reg(0,4)^0x10u^(s.reg(0,4)+0x10u))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0x10u,32));
s.put(0,4,add(s.reg(0,4),0x10u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7804e6
{
Step s(m,0x7804e6,5);
s.set_flag(512,less(s.reg(0,4),0x2800u,32));
s.set_flag(516,((s.reg(0,4)^0x2800u^(s.reg(0,4)-0x2800u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0x2800u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0x2800u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7804eb
{
Step s(m,0x7804eb,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L7804fe;
}
// guest 0x7804ed
{
Step s(m,0x7804ed,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7804ee
{
Step s(m,0x7804ee,5);
return s.call(0x7804e0,0x780240,0x7804f3);
}
L7804f3:
// guest 0x7804f3
{
Step s(m,0x7804f3,3);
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
// guest 0x7804f6
{
Step s(m,0x7804f6,2);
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
// guest 0x7804f8
{
Step s(m,0x7804f8,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7804fe;
}
// guest 0x7804fa
{
Step s(m,0x7804fa,3);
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
// guest 0x7804fd
{
Step s(m,0x7804fd,1);
return s.ret(0);
}
L7804fe:
// guest 0x7804fe
{
Step s(m,0x7804fe,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x780502
{
Step s(m,0x780502,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780503
{
Step s(m,0x780503,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780505
{
Step s(m,0x780505,5);
s.put(4,4,0x2u);
s.retire();
}
// guest 0x78050a
{
Step s(m,0x78050a,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x78050c
{
Step s(m,0x78050c,5);
return s.call(0x7804e0,0x77fb50,0x780511);
}
L780511:
// guest 0x780511
{
Step s(m,0x780511,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x780515
{
Step s(m,0x780515,3);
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
// guest 0x780518
{
Step s(m,0x780518,5);
s.put(28,4,0x1u);
s.retire();
}
// guest 0x78051d
{
Step s(m,0x78051d,3);
s.put(4,4,s.reg(4,4));
s.retire();
}
L780520:
// guest 0x780520
{
Step s(m,0x780520,2);
s.put(0,1,s.reg(8,1));
s.retire();
}
// guest 0x780522
{
Step s(m,0x780522,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,1,bit_and(s.reg(0,1),0x7fu,8));
s.set_flag(519,sless(s.reg(0,1),0x0u,8));
s.set_flag(518,equal(s.reg(0,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x780524
{
Step s(m,0x780524,3);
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
// guest 0x780527
{
Step s(m,0x780527,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L78052b;
}
// guest 0x780529
{
Step s(m,0x780529,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,1,bit_or(s.reg(0,1),0x80u,8));
s.set_flag(519,sless(s.reg(0,1),0x0u,8));
s.set_flag(518,equal(s.reg(0,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
L78052b:
// guest 0x78052b
{
Step s(m,0x78052b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x78052e
{
Step s(m,0x78052e,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(24,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(4,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.reg(0,1);
s.store(t2,1,t3);
s.retire();
}
// guest 0x780532
{
Step s(m,0x780532,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,s.reg(28,4),32));
s.set_flag(516,((t1^s.reg(28,4)^(t1+s.reg(28,4)))>>4)&1);
s.set_flag(523,scarry(t1,s.reg(28,4),32));
[[maybe_unused]] const Word t4=add(t1,s.reg(28,4),32);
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
// guest 0x780535
{
Step s(m,0x780535,2);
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
// guest 0x780537
{
Step s(m,0x780537,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x78053a
{
Step s(m,0x78053a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L780520;
}
// guest 0x78053c
{
Step s(m,0x78053c,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x2820u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,s.reg(8,4),32));
s.set_flag(516,((t2^s.reg(8,4)^(t2-s.reg(8,4)))>>4)&1);
s.set_flag(523,sborrow(t2,s.reg(8,4),32));
[[maybe_unused]] const Word t5=sub(t2,s.reg(8,4),32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x780542
{
Step s(m,0x780542,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L780561;
}
// guest 0x780544
{
Step s(m,0x780544,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
L780548:
// guest 0x780548
{
Step s(m,0x780548,2);
s.put(0,1,s.reg(8,1));
s.retire();
}
// guest 0x78054a
{
Step s(m,0x78054a,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,1,bit_and(s.reg(0,1),0x7fu,8));
s.set_flag(519,sless(s.reg(0,1),0x0u,8));
s.set_flag(518,equal(s.reg(0,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x78054c
{
Step s(m,0x78054c,3);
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
// guest 0x78054f
{
Step s(m,0x78054f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L780553;
}
// guest 0x780551
{
Step s(m,0x780551,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,1,bit_or(s.reg(0,1),0x80u,8));
s.set_flag(519,sless(s.reg(0,1),0x0u,8));
s.set_flag(518,equal(s.reg(0,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
L780553:
// guest 0x780553
{
Step s(m,0x780553,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(4,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.reg(0,1);
s.store(t2,1,t3);
s.retire();
}
// guest 0x780557
{
Step s(m,0x780557,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,s.reg(28,4),32));
s.set_flag(516,((t1^s.reg(28,4)^(t1+s.reg(28,4)))>>4)&1);
s.set_flag(523,scarry(t1,s.reg(28,4),32));
[[maybe_unused]] const Word t4=add(t1,s.reg(28,4),32);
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
// guest 0x78055a
{
Step s(m,0x78055a,2);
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
// guest 0x78055c
{
Step s(m,0x78055c,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x78055f
{
Step s(m,0x78055f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L780548;
}
L780561:
// guest 0x780561
{
Step s(m,0x780561,2);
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
// guest 0x780563
{
Step s(m,0x780563,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x780564
{
Step s(m,0x780564,1);
return s.ret(0);
}
}
Transfer fn_780570(Machine& m,u32 pc){
switch(pc){
case 0x780570:goto L780570;
case 0x780583:goto L780583;
case 0x7805a9:goto L7805a9;
default: throw Fault{Stop::unknown_pc,pc};
}
L780570:
// guest 0x780570
{
Step s(m,0x780570,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x780573
{
Step s(m,0x780573,3);
s.set_flag(512,carry(s.reg(0,4),0x6u,32));
s.set_flag(516,((s.reg(0,4)^0x6u^(s.reg(0,4)+0x6u))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0x6u,32));
s.put(0,4,add(s.reg(0,4),0x6u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x780576
{
Step s(m,0x780576,5);
s.set_flag(512,less(s.reg(0,4),0x2800u,32));
s.set_flag(516,((s.reg(0,4)^0x2800u^(s.reg(0,4)-0x2800u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0x2800u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0x2800u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x78057b
{
Step s(m,0x78057b,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L78058e;
}
// guest 0x78057d
{
Step s(m,0x78057d,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78057e
{
Step s(m,0x78057e,5);
return s.call(0x780570,0x780240,0x780583);
}
L780583:
// guest 0x780583
{
Step s(m,0x780583,3);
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
// guest 0x780586
{
Step s(m,0x780586,2);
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
// guest 0x780588
{
Step s(m,0x780588,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L78058e;
}
// guest 0x78058a
{
Step s(m,0x78058a,3);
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
// guest 0x78058d
{
Step s(m,0x78058d,1);
return s.ret(0);
}
L78058e:
// guest 0x78058e
{
Step s(m,0x78058e,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x2820u,32);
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
// guest 0x780595
{
Step s(m,0x780595,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7805ad;
}
// guest 0x780597
{
Step s(m,0x780597,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x78059b
{
Step s(m,0x78059b,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78059d
{
Step s(m,0x78059d,5);
s.put(4,4,0x2u);
s.retire();
}
// guest 0x7805a2
{
Step s(m,0x7805a2,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x7805a4
{
Step s(m,0x7805a4,5);
return s.call(0x780570,0x77fb50,0x7805a9);
}
L7805a9:
// guest 0x7805a9
{
Step s(m,0x7805a9,3);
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
// guest 0x7805ac
{
Step s(m,0x7805ac,1);
return s.ret(0);
}
L7805ad:
// guest 0x7805ad
{
Step s(m,0x7805ad,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7805b0
{
Step s(m,0x7805b0,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x7805b5
{
Step s(m,0x7805b5,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(24,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(4,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.reg(0,1);
s.store(t2,1,t3);
s.retire();
}
// guest 0x7805b9
{
Step s(m,0x7805b9,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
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
// guest 0x7805bc
{
Step s(m,0x7805bc,2);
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
// guest 0x7805be
{
Step s(m,0x7805be,1);
return s.ret(0);
}
}
Transfer fn_7805c0(Machine& m,u32 pc){
switch(pc){
case 0x7805c0:goto L7805c0;
case 0x7805d3:goto L7805d3;
case 0x7805f0:goto L7805f0;
default: throw Fault{Stop::unknown_pc,pc};
}
L7805c0:
// guest 0x7805c0
{
Step s(m,0x7805c0,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7805c3
{
Step s(m,0x7805c3,3);
s.set_flag(512,carry(s.reg(0,4),0x6u,32));
s.set_flag(516,((s.reg(0,4)^0x6u^(s.reg(0,4)+0x6u))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0x6u,32));
s.put(0,4,add(s.reg(0,4),0x6u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7805c6
{
Step s(m,0x7805c6,5);
s.set_flag(512,less(s.reg(0,4),0x2800u,32));
s.set_flag(516,((s.reg(0,4)^0x2800u^(s.reg(0,4)-0x2800u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0x2800u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0x2800u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7805cb
{
Step s(m,0x7805cb,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L7805de;
}
// guest 0x7805cd
{
Step s(m,0x7805cd,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7805ce
{
Step s(m,0x7805ce,5);
return s.call(0x7805c0,0x780240,0x7805d3);
}
L7805d3:
// guest 0x7805d3
{
Step s(m,0x7805d3,3);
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
// guest 0x7805d6
{
Step s(m,0x7805d6,2);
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
// guest 0x7805d8
{
Step s(m,0x7805d8,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L7805de;
}
// guest 0x7805da
{
Step s(m,0x7805da,3);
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
// guest 0x7805dd
{
Step s(m,0x7805dd,1);
return s.ret(0);
}
L7805de:
// guest 0x7805de
{
Step s(m,0x7805de,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7805e2
{
Step s(m,0x7805e2,2);
[[maybe_unused]] const Word t0=0x2u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7805e4
{
Step s(m,0x7805e4,5);
s.put(4,4,0x2u);
s.retire();
}
// guest 0x7805e9
{
Step s(m,0x7805e9,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x7805eb
{
Step s(m,0x7805eb,5);
return s.call(0x7805c0,0x77fb50,0x7805f0);
}
L7805f0:
// guest 0x7805f0
{
Step s(m,0x7805f0,3);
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
// guest 0x7805f3
{
Step s(m,0x7805f3,1);
return s.ret(0);
}
}
Transfer fn_780600(Machine& m,u32 pc){
switch(pc){
case 0x780600:goto L780600;
case 0x780613:goto L780613;
case 0x78062c:goto L78062c;
default: throw Fault{Stop::unknown_pc,pc};
}
L780600:
// guest 0x780600
{
Step s(m,0x780600,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x780603
{
Step s(m,0x780603,3);
s.set_flag(512,carry(s.reg(0,4),0xbu,32));
s.set_flag(516,((s.reg(0,4)^0xbu^(s.reg(0,4)+0xbu))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0xbu,32));
s.put(0,4,add(s.reg(0,4),0xbu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x780606
{
Step s(m,0x780606,5);
s.set_flag(512,less(s.reg(0,4),0x2800u,32));
s.set_flag(516,((s.reg(0,4)^0x2800u^(s.reg(0,4)-0x2800u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0x2800u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0x2800u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x78060b
{
Step s(m,0x78060b,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L78061a;
}
// guest 0x78060d
{
Step s(m,0x78060d,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78060e
{
Step s(m,0x78060e,5);
return s.call(0x780600,0x780240,0x780613);
}
L780613:
// guest 0x780613
{
Step s(m,0x780613,3);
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
// guest 0x780616
{
Step s(m,0x780616,2);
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
// guest 0x780618
{
Step s(m,0x780618,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L78065b;
}
L78061a:
// guest 0x78061a
{
Step s(m,0x78061a,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x78061e
{
Step s(m,0x78061e,2);
[[maybe_unused]] const Word t0=0x2u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780620
{
Step s(m,0x780620,5);
s.put(4,4,0x2u);
s.retire();
}
// guest 0x780625
{
Step s(m,0x780625,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x780627
{
Step s(m,0x780627,5);
return s.call(0x780600,0x77fb50,0x78062c);
}
L78062c:
// guest 0x78062c
{
Step s(m,0x78062c,3);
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
// guest 0x78062f
{
Step s(m,0x78062f,2);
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
// guest 0x780631
{
Step s(m,0x780631,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L780637;
}
// guest 0x780633
{
Step s(m,0x780633,3);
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
// guest 0x780636
{
Step s(m,0x780636,1);
return s.ret(0);
}
L780637:
// guest 0x780637
{
Step s(m,0x780637,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x78063b
{
Step s(m,0x78063b,5);
s.put(8,4,0x1u);
s.retire();
}
// guest 0x780640
{
Step s(m,0x780640,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
L780641:
// guest 0x780641
{
Step s(m,0x780641,2);
s.put(0,1,s.reg(4,1));
s.retire();
}
// guest 0x780643
{
Step s(m,0x780643,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,1,bit_and(s.reg(0,1),0x7fu,8));
s.set_flag(519,sless(s.reg(0,1),0x0u,8));
s.set_flag(518,equal(s.reg(0,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x780645
{
Step s(m,0x780645,3);
[[maybe_unused]] const Word t0=bit_and(0x7u,0x1fu,32);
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
// guest 0x780648
{
Step s(m,0x780648,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L78064c;
}
// guest 0x78064a
{
Step s(m,0x78064a,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,1,bit_or(s.reg(0,1),0x80u,8));
s.set_flag(519,sless(s.reg(0,1),0x0u,8));
s.set_flag(518,equal(s.reg(0,1),0x0u,8));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,1),0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
L78064c:
// guest 0x78064c
{
Step s(m,0x78064c,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x78064f
{
Step s(m,0x78064f,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(24,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(28,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.reg(0,1);
s.store(t2,1,t3);
s.retire();
}
// guest 0x780653
{
Step s(m,0x780653,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,s.reg(8,4),32));
s.set_flag(516,((t1^s.reg(8,4)^(t1+s.reg(8,4)))>>4)&1);
s.set_flag(523,scarry(t1,s.reg(8,4),32));
[[maybe_unused]] const Word t4=add(t1,s.reg(8,4),32);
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
// guest 0x780656
{
Step s(m,0x780656,2);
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
// guest 0x780658
{
Step s(m,0x780658,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L780641;
}
// guest 0x78065a
{
Step s(m,0x78065a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
L78065b:
// guest 0x78065b
{
Step s(m,0x78065b,2);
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
// guest 0x78065d
{
Step s(m,0x78065d,1);
return s.ret(0);
}
}
Transfer fn_780990(Machine& m,u32 pc){
switch(pc){
case 0x780990:goto L780990;
case 0x7809c0:goto L7809c0;
case 0x7809d3:goto L7809d3;
case 0x7809dc:goto L7809dc;
case 0x7809f0:goto L7809f0;
case 0x7809fa:goto L7809fa;
default: throw Fault{Stop::unknown_pc,pc};
}
L780990:
// guest 0x780990
{
Step s(m,0x780990,3);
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
// guest 0x780993
{
Step s(m,0x780993,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780994
{
Step s(m,0x780994,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x780998
{
Step s(m,0x780998,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780999
{
Step s(m,0x780999,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x78099d
{
Step s(m,0x78099d,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x7809a1
{
Step s(m,0x7809a1,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7809a2
{
Step s(m,0x7809a2,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x7809a6
{
Step s(m,0x7809a6,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7809a7
{
Step s(m,0x7809a7,2);
[[maybe_unused]] const Word t0=0x3u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7809a9
{
Step s(m,0x7809a9,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7809ab
{
Step s(m,0x7809ab,2);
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
// guest 0x7809ad
{
Step s(m,0x7809ad,5);
[[maybe_unused]] const Word t0=0x9826a0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7809b2
{
Step s(m,0x7809b2,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7809b3
{
Step s(m,0x7809b3,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7809b7
{
Step s(m,0x7809b7,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x7809bb
{
Step s(m,0x7809bb,5);
return s.call(0x780990,0x6e5ad0,0x7809c0);
}
L7809c0:
// guest 0x7809c0
{
Step s(m,0x7809c0,3);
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
// guest 0x7809c3
{
Step s(m,0x7809c3,2);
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
// guest 0x7809c5
{
Step s(m,0x7809c5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L780a02;
}
// guest 0x7809c7
{
Step s(m,0x7809c7,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7809c8
{
Step s(m,0x7809c8,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x7809cc
{
Step s(m,0x7809cc,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x7809ce
{
Step s(m,0x7809ce,5);
return s.call(0x780990,0x77fce0,0x7809d3);
}
L7809d3:
// guest 0x7809d3
{
Step s(m,0x7809d3,2);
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
// guest 0x7809d5
{
Step s(m,0x7809d5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7809fa;
}
// guest 0x7809d7
{
Step s(m,0x7809d7,5);
return s.call(0x780990,0x7808b0,0x7809dc);
}
L7809dc:
// guest 0x7809dc
{
Step s(m,0x7809dc,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7809e0
{
Step s(m,0x7809e0,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7809e4
{
Step s(m,0x7809e4,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7809e8
{
Step s(m,0x7809e8,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7809e9
{
Step s(m,0x7809e9,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7809ea
{
Step s(m,0x7809ea,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7809eb
{
Step s(m,0x7809eb,5);
return s.call(0x780990,0x707680,0x7809f0);
}
L7809f0:
// guest 0x7809f0
{
Step s(m,0x7809f0,3);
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
// guest 0x7809f3
{
Step s(m,0x7809f3,2);
s.put(28,4,s.reg(0,4));
s.retire();
}
// guest 0x7809f5
{
Step s(m,0x7809f5,5);
return s.call(0x780990,0x77fca0,0x7809fa);
}
L7809fa:
// guest 0x7809fa
{
Step s(m,0x7809fa,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7809fb
{
Step s(m,0x7809fb,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x7809fd
{
Step s(m,0x7809fd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x7809fe
{
Step s(m,0x7809fe,3);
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
// guest 0x780a01
{
Step s(m,0x780a01,1);
return s.ret(0);
}
L780a02:
// guest 0x780a02
{
Step s(m,0x780a02,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x780a04
{
Step s(m,0x780a04,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x780a05
{
Step s(m,0x780a05,3);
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
// guest 0x780a08
{
Step s(m,0x780a08,1);
return s.ret(0);
}
}
Transfer fn_780a10(Machine& m,u32 pc){
switch(pc){
case 0x780a10:goto L780a10;
case 0x780a43:goto L780a43;
case 0x780a59:goto L780a59;
case 0x780a83:goto L780a83;
case 0x780a9b:goto L780a9b;
case 0x780ab3:goto L780ab3;
case 0x780ac7:goto L780ac7;
case 0x780ad1:goto L780ad1;
default: throw Fault{Stop::unknown_pc,pc};
}
L780a10:
// guest 0x780a10
{
Step s(m,0x780a10,3);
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
// guest 0x780a13
{
Step s(m,0x780a13,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780a14
{
Step s(m,0x780a14,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780a15
{
Step s(m,0x780a15,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x780a19
{
Step s(m,0x780a19,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780a1a
{
Step s(m,0x780a1a,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x780a1e
{
Step s(m,0x780a1e,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x780a22
{
Step s(m,0x780a22,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780a23
{
Step s(m,0x780a23,5);
[[maybe_unused]] const Word t0=0xa1d1b8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780a28
{
Step s(m,0x780a28,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x780a2c
{
Step s(m,0x780a2c,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780a2d
{
Step s(m,0x780a2d,5);
[[maybe_unused]] const Word t0=0xa27458u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780a32
{
Step s(m,0x780a32,5);
[[maybe_unused]] const Word t0=0x9828e8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780a37
{
Step s(m,0x780a37,2);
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
// guest 0x780a39
{
Step s(m,0x780a39,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780a3a
{
Step s(m,0x780a3a,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x780a3e
{
Step s(m,0x780a3e,5);
return s.call(0x780a10,0x6e7c80,0x780a43);
}
L780a43:
// guest 0x780a43
{
Step s(m,0x780a43,3);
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
// guest 0x780a46
{
Step s(m,0x780a46,2);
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
// guest 0x780a48
{
Step s(m,0x780a48,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L780ad1;
}
// guest 0x780a4e
{
Step s(m,0x780a4e,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x780a52
{
Step s(m,0x780a52,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x780a54
{
Step s(m,0x780a54,5);
return s.call(0x780a10,0x77fce0,0x780a59);
}
L780a59:
// guest 0x780a59
{
Step s(m,0x780a59,2);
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
// guest 0x780a5b
{
Step s(m,0x780a5b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L780ad1;
}
// guest 0x780a5d
{
Step s(m,0x780a5d,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x780a61
{
Step s(m,0x780a61,2);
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
// guest 0x780a63
{
Step s(m,0x780a63,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L780aa6;
}
// guest 0x780a65
{
Step s(m,0x780a65,5);
s.set_flag(512,less(s.reg(0,4),0xa163b8u,32));
s.set_flag(516,((s.reg(0,4)^0xa163b8u^(s.reg(0,4)-0xa163b8u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa163b8u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa163b8u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x780a6a
{
Step s(m,0x780a6a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L780aa6;
}
// guest 0x780a6c
{
Step s(m,0x780a6c,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0xa1d1b8u,32));
s.set_flag(516,((t2^0xa1d1b8u^(t2-0xa1d1b8u))>>4)&1);
s.set_flag(523,sborrow(t2,0xa1d1b8u,32));
[[maybe_unused]] const Word t5=sub(t2,0xa1d1b8u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x780a73
{
Step s(m,0x780a73,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L780aae;
}
// guest 0x780a75
{
Step s(m,0x780a75,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x780a78
{
Step s(m,0x780a78,5);
[[maybe_unused]] const Word t0=0xa1d1b8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780a7d
{
Step s(m,0x780a7d,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780a7e
{
Step s(m,0x780a7e,5);
return s.call(0x780a10,0x6d5670,0x780a83);
}
L780a83:
// guest 0x780a83
{
Step s(m,0x780a83,3);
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
// guest 0x780a86
{
Step s(m,0x780a86,2);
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
// guest 0x780a88
{
Step s(m,0x780a88,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L780aae;
}
// guest 0x780a8a
{
Step s(m,0x780a8a,6);
s.put(8,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x780a90
{
Step s(m,0x780a90,5);
[[maybe_unused]] const Word t0=0x9828c4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780a95
{
Step s(m,0x780a95,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780a96
{
Step s(m,0x780a96,5);
return s.call(0x780a10,0x6e0f80,0x780a9b);
}
L780a9b:
// guest 0x780a9b
{
Step s(m,0x780a9b,3);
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
// guest 0x780a9e
{
Step s(m,0x780a9e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x780a9f
{
Step s(m,0x780a9f,2);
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
// guest 0x780aa1
{
Step s(m,0x780aa1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x780aa2
{
Step s(m,0x780aa2,3);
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
// guest 0x780aa5
{
Step s(m,0x780aa5,1);
return s.ret(0);
}
L780aa6:
// guest 0x780aa6
{
Step s(m,0x780aa6,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x780aaa
{
Step s(m,0x780aaa,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L780aae:
// guest 0x780aae
{
Step s(m,0x780aae,5);
return s.call(0x780a10,0x7808b0,0x780ab3);
}
L780ab3:
// guest 0x780ab3
{
Step s(m,0x780ab3,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x780ab7
{
Step s(m,0x780ab7,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x780abb
{
Step s(m,0x780abb,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x780abf
{
Step s(m,0x780abf,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780ac0
{
Step s(m,0x780ac0,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780ac1
{
Step s(m,0x780ac1,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x780ac2
{
Step s(m,0x780ac2,5);
return s.call(0x780a10,0x70bc90,0x780ac7);
}
L780ac7:
// guest 0x780ac7
{
Step s(m,0x780ac7,3);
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
// guest 0x780aca
{
Step s(m,0x780aca,2);
s.put(28,4,s.reg(0,4));
s.retire();
}
// guest 0x780acc
{
Step s(m,0x780acc,5);
return s.call(0x780a10,0x77fca0,0x780ad1);
}
L780ad1:
// guest 0x780ad1
{
Step s(m,0x780ad1,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x780ad3
{
Step s(m,0x780ad3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x780ad4
{
Step s(m,0x780ad4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x780ad5
{
Step s(m,0x780ad5,3);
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
// guest 0x780ad8
{
Step s(m,0x780ad8,1);
return s.ret(0);
}
}
Transfer fn_781040(Machine& m,u32 pc){
switch(pc){
case 0x781040:goto L781040;
case 0x781067:goto L781067;
case 0x78107d:goto L78107d;
default: throw Fault{Stop::unknown_pc,pc};
}
L781040:
// guest 0x781040
{
Step s(m,0x781040,3);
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
// guest 0x781043
{
Step s(m,0x781043,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x781047
{
Step s(m,0x781047,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x781048
{
Step s(m,0x781048,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x78104c
{
Step s(m,0x78104c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78104d
{
Step s(m,0x78104d,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x781051
{
Step s(m,0x781051,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x781052
{
Step s(m,0x781052,2);
[[maybe_unused]] const Word t0=0x2u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x781054
{
Step s(m,0x781054,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x781056
{
Step s(m,0x781056,5);
[[maybe_unused]] const Word t0=0x982a00u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78105b
{
Step s(m,0x78105b,2);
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
// guest 0x78105d
{
Step s(m,0x78105d,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78105e
{
Step s(m,0x78105e,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x781062
{
Step s(m,0x781062,5);
return s.call(0x781040,0x6e5ad0,0x781067);
}
L781067:
// guest 0x781067
{
Step s(m,0x781067,3);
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
// guest 0x78106a
{
Step s(m,0x78106a,2);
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
// guest 0x78106c
{
Step s(m,0x78106c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L781085;
}
// guest 0x78106e
{
Step s(m,0x78106e,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x781072
{
Step s(m,0x781072,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x781076
{
Step s(m,0x781076,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x781077
{
Step s(m,0x781077,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x781078
{
Step s(m,0x781078,5);
return s.call(0x781040,0x6fb450,0x78107d);
}
L78107d:
// guest 0x78107d
{
Step s(m,0x78107d,3);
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
// guest 0x781080
{
Step s(m,0x781080,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x781081
{
Step s(m,0x781081,3);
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
// guest 0x781084
{
Step s(m,0x781084,1);
return s.ret(0);
}
L781085:
// guest 0x781085
{
Step s(m,0x781085,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x781087
{
Step s(m,0x781087,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x781088
{
Step s(m,0x781088,3);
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
// guest 0x78108b
{
Step s(m,0x78108b,1);
return s.ret(0);
}
}
Transfer fn_781180(Machine& m,u32 pc){
switch(pc){
case 0x781180:goto L781180;
case 0x7811b1:goto L7811b1;
case 0x7811c8:goto L7811c8;
case 0x7811db:goto L7811db;
default: throw Fault{Stop::unknown_pc,pc};
}
L781180:
// guest 0x781180
{
Step s(m,0x781180,3);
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
// guest 0x781183
{
Step s(m,0x781183,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x781187
{
Step s(m,0x781187,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x781188
{
Step s(m,0x781188,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x78118c
{
Step s(m,0x78118c,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x781190
{
Step s(m,0x781190,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x781191
{
Step s(m,0x781191,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x781195
{
Step s(m,0x781195,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x781196
{
Step s(m,0x781196,5);
[[maybe_unused]] const Word t0=0x982ce4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78119b
{
Step s(m,0x78119b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78119c
{
Step s(m,0x78119c,8);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7811a4
{
Step s(m,0x7811a4,8);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x7811ac
{
Step s(m,0x7811ac,5);
return s.call(0x781180,0x6e7cb0,0x7811b1);
}
L7811b1:
// guest 0x7811b1
{
Step s(m,0x7811b1,3);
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
// guest 0x7811b4
{
Step s(m,0x7811b4,2);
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
// guest 0x7811b6
{
Step s(m,0x7811b6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7811bc;
}
// guest 0x7811b8
{
Step s(m,0x7811b8,3);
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
// guest 0x7811bb
{
Step s(m,0x7811bb,1);
return s.ret(0);
}
L7811bc:
// guest 0x7811bc
{
Step s(m,0x7811bc,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x7811bf
{
Step s(m,0x7811bf,2);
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
// guest 0x7811c1
{
Step s(m,0x7811c1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7811cb;
}
// guest 0x7811c3
{
Step s(m,0x7811c3,5);
return s.call(0x781180,0x717c60,0x7811c8);
}
L7811c8:
// guest 0x7811c8
{
Step s(m,0x7811c8,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(16,4),4,t0);
s.retire();
}
L7811cb:
// guest 0x7811cb
{
Step s(m,0x7811cb,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x7811cf
{
Step s(m,0x7811cf,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x7811d3
{
Step s(m,0x7811d3,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7811d4
{
Step s(m,0x7811d4,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7811d5
{
Step s(m,0x7811d5,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7811d6
{
Step s(m,0x7811d6,5);
return s.call(0x781180,0x74ed80,0x7811db);
}
L7811db:
// guest 0x7811db
{
Step s(m,0x7811db,3);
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
// guest 0x7811de
{
Step s(m,0x7811de,3);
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
// guest 0x7811e1
{
Step s(m,0x7811e1,1);
return s.ret(0);
}
}
Transfer fn_7811f0(Machine& m,u32 pc){
switch(pc){
case 0x7811f0:goto L7811f0;
case 0x781221:goto L781221;
case 0x781238:goto L781238;
case 0x78124b:goto L78124b;
default: throw Fault{Stop::unknown_pc,pc};
}
L7811f0:
// guest 0x7811f0
{
Step s(m,0x7811f0,3);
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
// guest 0x7811f3
{
Step s(m,0x7811f3,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x7811f7
{
Step s(m,0x7811f7,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7811f8
{
Step s(m,0x7811f8,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x7811fc
{
Step s(m,0x7811fc,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x781200
{
Step s(m,0x781200,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x781201
{
Step s(m,0x781201,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x781205
{
Step s(m,0x781205,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x781206
{
Step s(m,0x781206,5);
[[maybe_unused]] const Word t0=0x982cf0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78120b
{
Step s(m,0x78120b,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78120c
{
Step s(m,0x78120c,8);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x781214
{
Step s(m,0x781214,8);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x78121c
{
Step s(m,0x78121c,5);
return s.call(0x7811f0,0x6e7cb0,0x781221);
}
L781221:
// guest 0x781221
{
Step s(m,0x781221,3);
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
// guest 0x781224
{
Step s(m,0x781224,2);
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
// guest 0x781226
{
Step s(m,0x781226,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L78122c;
}
// guest 0x781228
{
Step s(m,0x781228,3);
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
// guest 0x78122b
{
Step s(m,0x78122b,1);
return s.ret(0);
}
L78122c:
// guest 0x78122c
{
Step s(m,0x78122c,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x78122f
{
Step s(m,0x78122f,2);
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
// guest 0x781231
{
Step s(m,0x781231,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L78123b;
}
// guest 0x781233
{
Step s(m,0x781233,5);
return s.call(0x7811f0,0x717c60,0x781238);
}
L781238:
// guest 0x781238
{
Step s(m,0x781238,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(16,4),4,t0);
s.retire();
}
L78123b:
// guest 0x78123b
{
Step s(m,0x78123b,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x78123f
{
Step s(m,0x78123f,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x781243
{
Step s(m,0x781243,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x781244
{
Step s(m,0x781244,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x781245
{
Step s(m,0x781245,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x781246
{
Step s(m,0x781246,5);
return s.call(0x7811f0,0x74ee90,0x78124b);
}
L78124b:
// guest 0x78124b
{
Step s(m,0x78124b,3);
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
// guest 0x78124e
{
Step s(m,0x78124e,3);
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
// guest 0x781251
{
Step s(m,0x781251,1);
return s.ret(0);
}
}
Transfer fn_7826e0(Machine& m,u32 pc){
switch(pc){
case 0x7826e0:goto L7826e0;
case 0x7826f0:goto L7826f0;
case 0x7826f9:goto L7826f9;
default: throw Fault{Stop::unknown_pc,pc};
}
L7826e0:
// guest 0x7826e0
{
Step s(m,0x7826e0,5);
s.put(0,4,s.load(0xa458e0u,4));
s.retire();
}
// guest 0x7826e5
{
Step s(m,0x7826e5,5);
[[maybe_unused]] const Word t0=0xa458d0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7826ea
{
Step s(m,0x7826ea,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7826eb
{
Step s(m,0x7826eb,5);
return s.call(0x7826e0,0x723860,0x7826f0);
}
L7826f0:
// guest 0x7826f0
{
Step s(m,0x7826f0,3);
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
// guest 0x7826f3
{
Step s(m,0x7826f3,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7826f4
{
Step s(m,0x7826f4,5);
return s.call(0x7826e0,0x6ddd30,0x7826f9);
}
L7826f9:
// guest 0x7826f9
{
Step s(m,0x7826f9,3);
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
// guest 0x7826fc
{
Step s(m,0x7826fc,2);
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
// guest 0x7826fe
{
Step s(m,0x7826fe,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L782701;
}
// guest 0x782700
{
Step s(m,0x782700,1);
return s.ret(0);
}
L782701:
// guest 0x782701
{
Step s(m,0x782701,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x782705
{
Step s(m,0x782705,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x782708
{
Step s(m,0x782708,1);
return s.ret(0);
}
}
Transfer fn_784700(Machine& m,u32 pc){
switch(pc){
case 0x784700:goto L784700;
case 0x78470c:goto L78470c;
default: throw Fault{Stop::unknown_pc,pc};
}
L784700:
// guest 0x784700
{
Step s(m,0x784700,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x784701
{
Step s(m,0x784701,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x784704
{
Step s(m,0x784704,2);
s.set_flag(512,less(s.reg(24,4),s.reg(12,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(12,4)^(s.reg(24,4)-s.reg(12,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),s.reg(12,4),32));
s.put(24,4,sub(s.reg(24,4),s.reg(12,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x784706
{
Step s(m,0x784706,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x784707
{
Step s(m,0x784707,5);
return s.call(0x784700,0x6dfd20,0x78470c);
}
L78470c:
// guest 0x78470c
{
Step s(m,0x78470c,3);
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
// guest 0x78470f
{
Step s(m,0x78470f,2);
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
// guest 0x784711
{
Step s(m,0x784711,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L784715;
}
// guest 0x784713
{
Step s(m,0x784713,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x784714
{
Step s(m,0x784714,1);
return s.ret(0);
}
L784715:
// guest 0x784715
{
Step s(m,0x784715,2);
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
// guest 0x784717
{
Step s(m,0x784717,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L784738;
}
// guest 0x784719
{
Step s(m,0x784719,7);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=add(0x0u,t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x784720
{
Step s(m,0x784720,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
s.put(8,4,t0);
s.retire();
}
// guest 0x784723
{
Step s(m,0x784723,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
L784724:
// guest 0x784724
{
Step s(m,0x784724,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x784727
{
Step s(m,0x784727,3);
[[maybe_unused]] const Word t0=mul(s.reg(20,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,4);
s.put(20,4,t2);
s.retire();
}
// guest 0x78472a
{
Step s(m,0x78472a,2);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.store(s.reg(8,4),4,t0);
s.retire();
}
// guest 0x78472c
{
Step s(m,0x78472c,3);
s.set_flag(512,carry(s.reg(4,4),0x4u,32));
s.set_flag(516,((s.reg(4,4)^0x4u^(s.reg(4,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(4,4),0x4u,32));
s.put(4,4,add(s.reg(4,4),0x4u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x78472f
{
Step s(m,0x78472f,3);
s.set_flag(512,carry(s.reg(8,4),0x4u,32));
s.set_flag(516,((s.reg(8,4)^0x4u^(s.reg(8,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(8,4),0x4u,32));
s.put(8,4,add(s.reg(8,4),0x4u,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x784732
{
Step s(m,0x784732,3);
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
// guest 0x784735
{
Step s(m,0x784735,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L784724;
}
// guest 0x784737
{
Step s(m,0x784737,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
L784738:
// guest 0x784738
{
Step s(m,0x784738,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x78473b
{
Step s(m,0x78473b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x78473c
{
Step s(m,0x78473c,1);
return s.ret(0);
}
}
Transfer fn_784740(Machine& m,u32 pc){
switch(pc){
case 0x784740:goto L784740;
case 0x784751:goto L784751;
default: throw Fault{Stop::unknown_pc,pc};
}
L784740:
// guest 0x784740
{
Step s(m,0x784740,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x784741
{
Step s(m,0x784741,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x784745
{
Step s(m,0x784745,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x784746
{
Step s(m,0x784746,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x784749
{
Step s(m,0x784749,2);
s.set_flag(512,less(s.reg(24,4),s.reg(12,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(12,4)^(s.reg(24,4)-s.reg(12,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),s.reg(12,4),32));
s.put(24,4,sub(s.reg(24,4),s.reg(12,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x78474b
{
Step s(m,0x78474b,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78474c
{
Step s(m,0x78474c,5);
return s.call(0x784740,0x6f2650,0x784751);
}
L784751:
// guest 0x784751
{
Step s(m,0x784751,3);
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
// guest 0x784754
{
Step s(m,0x784754,2);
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
// guest 0x784756
{
Step s(m,0x784756,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L78475b;
}
// guest 0x784758
{
Step s(m,0x784758,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x784759
{
Step s(m,0x784759,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x78475a
{
Step s(m,0x78475a,1);
return s.ret(0);
}
L78475b:
// guest 0x78475b
{
Step s(m,0x78475b,2);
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
// guest 0x78475d
{
Step s(m,0x78475d,2);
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
// guest 0x78475f
{
Step s(m,0x78475f,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L78478c;
}
// guest 0x784761
{
Step s(m,0x784761,7);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=add(0x0u,t0,32);
s.put(8,4,t1);
s.retire();
}
// guest 0x784768
{
Step s(m,0x784768,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x784769
{
Step s(m,0x784769,7);
s.put(16,4,s.reg(16,4));
s.retire();
}
L784770:
// guest 0x784770
{
Step s(m,0x784770,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x784773
{
Step s(m,0x784773,3);
[[maybe_unused]] const Word t0=mul(s.reg(12,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,4);
s.put(12,4,t2);
s.retire();
}
// guest 0x784776
{
Step s(m,0x784776,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x784779
{
Step s(m,0x784779,4);
[[maybe_unused]] const Word t0=mul(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(20,4),t0,32);
[[maybe_unused]] const Word t2=s.reg(12,4);
s.store(t1,4,t2);
s.retire();
}
// guest 0x78477d
{
Step s(m,0x78477d,3);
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
// guest 0x784780
{
Step s(m,0x784780,3);
s.set_flag(512,carry(s.reg(8,4),0x4u,32));
s.set_flag(516,((s.reg(8,4)^0x4u^(s.reg(8,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(8,4),0x4u,32));
s.put(8,4,add(s.reg(8,4),0x4u,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x784783
{
Step s(m,0x784783,2);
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
// guest 0x784785
{
Step s(m,0x784785,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L784770;
}
// guest 0x784787
{
Step s(m,0x784787,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x78478b
{
Step s(m,0x78478b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
L78478c:
// guest 0x78478c
{
Step s(m,0x78478c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x78478d
{
Step s(m,0x78478d,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x784790
{
Step s(m,0x784790,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x784791
{
Step s(m,0x784791,1);
return s.ret(0);
}
}
Transfer fn_785960(Machine& m,u32 pc){
switch(pc){
case 0x785960:goto L785960;
case 0x785976:goto L785976;
case 0x785a20:goto L785a20;
default: throw Fault{Stop::unknown_pc,pc};
}
L785960:
// guest 0x785960
{
Step s(m,0x785960,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x785961
{
Step s(m,0x785961,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x785962
{
Step s(m,0x785962,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x785966
{
Step s(m,0x785966,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x785967
{
Step s(m,0x785967,2);
s.put(28,4,s.reg(0,4));
s.retire();
}
// guest 0x785969
{
Step s(m,0x785969,3);
[[maybe_unused]] const Word t0=mul(s.reg(28,4),0x2u,32);
[[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x78596c
{
Step s(m,0x78596c,2);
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
// guest 0x78596e
{
Step s(m,0x78596e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78596f
{
Step s(m,0x78596f,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x785971
{
Step s(m,0x785971,5);
return s.call(0x785960,0x6ec9b0,0x785976);
}
L785976:
// guest 0x785976
{
Step s(m,0x785976,3);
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
// guest 0x785979
{
Step s(m,0x785979,2);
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
// guest 0x78597b
{
Step s(m,0x78597b,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x78597f
{
Step s(m,0x78597f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L785985;
}
// guest 0x785981
{
Step s(m,0x785981,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x785982
{
Step s(m,0x785982,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x785983
{
Step s(m,0x785983,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x785984
{
Step s(m,0x785984,1);
return s.ret(0);
}
L785985:
// guest 0x785985
{
Step s(m,0x785985,2);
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
// guest 0x785987
{
Step s(m,0x785987,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L785a27;
}
// guest 0x78598d
{
Step s(m,0x78598d,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x14u,32);
s.put(8,4,t0);
s.retire();
}
// guest 0x785990
{
Step s(m,0x785990,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
// guest 0x785992
{
Step s(m,0x785992,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L785a10;
}
// guest 0x785998
{
Step s(m,0x785998,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x785999
{
Step s(m,0x785999,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78599a
{
Step s(m,0x78599a,6);
s.put(24,4,s.load(0xa45da0u,4));
s.retire();
}
L7859a0:
// guest 0x7859a0
{
Step s(m,0x7859a0,4);
[[maybe_unused]] const Word t0=s.load(s.reg(20,4),2);
s.put(4,4,zext(t0,16,32));
s.retire();
}
// guest 0x7859a4
{
Step s(m,0x7859a4,3);
s.set_flag(512,less(s.reg(28,4),0x1u,32));
s.set_flag(516,((s.reg(28,4)^0x1u^(s.reg(28,4)-0x1u))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),0x1u,32));
s.put(28,4,sub(s.reg(28,4),0x1u,32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7859a7
{
Step s(m,0x7859a7,3);
s.set_flag(512,carry(s.reg(20,4),0x2u,32));
s.set_flag(516,((s.reg(20,4)^0x2u^(s.reg(20,4)+0x2u))>>4)&1);
s.set_flag(523,scarry(s.reg(20,4),0x2u,32));
s.put(20,4,add(s.reg(20,4),0x2u,32));
s.set_flag(519,sless(s.reg(20,4),0x0u,32));
s.set_flag(518,equal(s.reg(20,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(20,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x7859aa
{
Step s(m,0x7859aa,5);
[[maybe_unused]] const Word t0=s.reg(4,2);
s.set_flag(512,less(t0,0x100u,16));
s.set_flag(516,((t0^0x100u^(t0-0x100u))>>4)&1);
s.set_flag(523,sborrow(t0,0x100u,16));
[[maybe_unused]] const Word t3=sub(t0,0x100u,16);
s.set_flag(519,sless(t3,0x0u,16));
s.set_flag(518,equal(t3,0x0u,16));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,16);
[[maybe_unused]] const Word t7=popcount(t6,16);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7859af
{
Step s(m,0x7859af,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L7859bd;
}
// guest 0x7859b1
{
Step s(m,0x7859b1,4);
[[maybe_unused]] const Word t0=s.reg(4,2);
s.set_flag(512,less(t0,0x5cu,16));
s.set_flag(516,((t0^0x5cu^(t0-0x5cu))>>4)&1);
s.set_flag(523,sborrow(t0,0x5cu,16));
[[maybe_unused]] const Word t3=sub(t0,0x5cu,16);
s.set_flag(519,sless(t3,0x0u,16));
s.set_flag(518,equal(t3,0x0u,16));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,16);
[[maybe_unused]] const Word t7=popcount(t6,16);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7859b5
{
Step s(m,0x7859b5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L7859bd;
}
// guest 0x7859b7
{
Step s(m,0x7859b7,4);
[[maybe_unused]] const Word t0=s.reg(4,2);
s.set_flag(512,less(t0,0xau,16));
s.set_flag(516,((t0^0xau^(t0-0xau))>>4)&1);
s.set_flag(523,sborrow(t0,0xau,16));
[[maybe_unused]] const Word t3=sub(t0,0xau,16);
s.set_flag(519,sless(t3,0x0u,16));
s.set_flag(518,equal(t3,0x0u,16));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,16);
[[maybe_unused]] const Word t7=popcount(t6,16);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x7859bb
{
Step s(m,0x7859bb,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L785a05;
}
L7859bd:
// guest 0x7859bd
{
Step s(m,0x7859bd,3);
[[maybe_unused]] const Word t0=0x5cu;
s.store(s.reg(0,4),1,t0);
s.retire();
}
// guest 0x7859c0
{
Step s(m,0x7859c0,3);
s.put(4,4,zext(s.reg(4,2),16,32));
s.retire();
}
// guest 0x7859c3
{
Step s(m,0x7859c3,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=0x75u;
s.store(t0,1,t1);
s.retire();
}
// guest 0x7859c7
{
Step s(m,0x7859c7,3);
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
// guest 0x7859ca
{
Step s(m,0x7859ca,2);
s.put(12,4,s.reg(4,4));
s.retire();
}
// guest 0x7859cc
{
Step s(m,0x7859cc,3);
[[maybe_unused]] const Word t0=bit_and(0xcu,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.put(12,4,shr(s.reg(12,4),t0,32));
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
// guest 0x7859cf
{
Step s(m,0x7859cf,4);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(12,4,zext(t2,8,32));
s.retire();
}
// guest 0x7859d3
{
Step s(m,0x7859d3,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=s.reg(12,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7859d6
{
Step s(m,0x7859d6,3);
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
// guest 0x7859d9
{
Step s(m,0x7859d9,2);
s.put(12,4,s.reg(4,4));
s.retire();
}
// guest 0x7859db
{
Step s(m,0x7859db,3);
[[maybe_unused]] const Word t0=bit_and(0x8u,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.put(12,4,shr(s.reg(12,4),t0,32));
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
// guest 0x7859de
{
Step s(m,0x7859de,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(12,4,bit_and(s.reg(12,4),0xfu,32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7859e1
{
Step s(m,0x7859e1,4);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(12,4,zext(t2,8,32));
s.retire();
}
// guest 0x7859e5
{
Step s(m,0x7859e5,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1u,32);
[[maybe_unused]] const Word t1=s.reg(12,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x7859e8
{
Step s(m,0x7859e8,3);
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
// guest 0x7859eb
{
Step s(m,0x7859eb,2);
s.put(12,4,s.reg(4,4));
s.retire();
}
// guest 0x7859ed
{
Step s(m,0x7859ed,3);
[[maybe_unused]] const Word t0=bit_and(0x4u,0x1fu,32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.put(12,4,shr(s.reg(12,4),t0,32));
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
// guest 0x7859f0
{
Step s(m,0x7859f0,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(12,4,bit_and(s.reg(12,4),0xfu,32));
s.set_flag(519,sless(s.reg(12,4),0x0u,32));
s.set_flag(518,equal(s.reg(12,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(12,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x7859f3
{
Step s(m,0x7859f3,4);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(12,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(12,4,zext(t2,8,32));
s.retire();
}
// guest 0x7859f7
{
Step s(m,0x7859f7,3);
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
// guest 0x7859fa
{
Step s(m,0x7859fa,2);
[[maybe_unused]] const Word t0=s.reg(12,1);
s.store(s.reg(0,4),1,t0);
s.retire();
}
// guest 0x7859fc
{
Step s(m,0x7859fc,3);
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
// guest 0x7859ff
{
Step s(m,0x7859ff,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,4,bit_and(s.reg(4,4),0xfu,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x785a02
{
Step s(m,0x785a02,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
s.put(4,1,t2);
s.retire();
}
L785a05:
// guest 0x785a05
{
Step s(m,0x785a05,2);
[[maybe_unused]] const Word t0=s.reg(4,1);
s.store(s.reg(0,4),1,t0);
s.retire();
}
// guest 0x785a07
{
Step s(m,0x785a07,3);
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
// guest 0x785a0a
{
Step s(m,0x785a0a,2);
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
// guest 0x785a0c
{
Step s(m,0x785a0c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L7859a0;
}
// guest 0x785a0e
{
Step s(m,0x785a0e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x785a0f
{
Step s(m,0x785a0f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
L785a10:
// guest 0x785a10
{
Step s(m,0x785a10,3);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(0,4),1,t0);
s.retire();
}
// guest 0x785a13
{
Step s(m,0x785a13,2);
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
// guest 0x785a15
{
Step s(m,0x785a15,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x785a16
{
Step s(m,0x785a16,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x785a1a
{
Step s(m,0x785a1a,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x785a1b
{
Step s(m,0x785a1b,5);
return s.call(0x785960,0x6ec4f0,0x785a20);
}
L785a20:
// guest 0x785a20
{
Step s(m,0x785a20,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x785a24
{
Step s(m,0x785a24,3);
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
L785a27:
// guest 0x785a27
{
Step s(m,0x785a27,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x785a28
{
Step s(m,0x785a28,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x785a29
{
Step s(m,0x785a29,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x785a2a
{
Step s(m,0x785a2a,1);
return s.ret(0);
}
}
Transfer fn_785a30(Machine& m,u32 pc){
switch(pc){
case 0x785a30:goto L785a30;
case 0x785a51:goto L785a51;
default: throw Fault{Stop::unknown_pc,pc};
}
L785a30:
// guest 0x785a30
{
Step s(m,0x785a30,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x785a31
{
Step s(m,0x785a31,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x785a35
{
Step s(m,0x785a35,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x785a36
{
Step s(m,0x785a36,2);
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
// guest 0x785a38
{
Step s(m,0x785a38,2);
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
// guest 0x785a3a
{
Step s(m,0x785a3a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x785a3b
{
Step s(m,0x785a3b,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L785a62;
}
// guest 0x785a3d
{
Step s(m,0x785a3d,2);
s.put(28,4,s.reg(0,4));
s.retire();
}
// guest 0x785a3f
{
Step s(m,0x785a3f,3);
s.set_flag(512,carry(s.reg(28,4),0xcu,32));
s.set_flag(516,((s.reg(28,4)^0xcu^(s.reg(28,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(28,4),0xcu,32));
s.put(28,4,add(s.reg(28,4),0xcu,32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L785a42:
// guest 0x785a42
{
Step s(m,0x785a42,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x785a44
{
Step s(m,0x785a44,2);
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
// guest 0x785a46
{
Step s(m,0x785a46,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L785a68;
}
// guest 0x785a48
{
Step s(m,0x785a48,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x785a4a
{
Step s(m,0x785a4a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x785a4b
{
Step s(m,0x785a4b,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x785a4c
{
Step s(m,0x785a4c,5);
return s.call(0x785a30,0x78c550,0x785a51);
}
L785a51:
// guest 0x785a51
{
Step s(m,0x785a51,3);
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
// guest 0x785a54
{
Step s(m,0x785a54,2);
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
// guest 0x785a56
{
Step s(m,0x785a56,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L785a68;
}
// guest 0x785a58
{
Step s(m,0x785a58,3);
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
// guest 0x785a5b
{
Step s(m,0x785a5b,3);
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
// guest 0x785a5e
{
Step s(m,0x785a5e,2);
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
// guest 0x785a60
{
Step s(m,0x785a60,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L785a42;
}
L785a62:
// guest 0x785a62
{
Step s(m,0x785a62,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x785a63
{
Step s(m,0x785a63,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x785a64
{
Step s(m,0x785a64,2);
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
// guest 0x785a66
{
Step s(m,0x785a66,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x785a67
{
Step s(m,0x785a67,1);
return s.ret(0);
}
L785a68:
// guest 0x785a68
{
Step s(m,0x785a68,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x785a69
{
Step s(m,0x785a69,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x785a6a
{
Step s(m,0x785a6a,3);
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
// guest 0x785a6d
{
Step s(m,0x785a6d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x785a6e
{
Step s(m,0x785a6e,1);
return s.ret(0);
}
}
Transfer fn_786630(Machine& m,u32 pc){
switch(pc){
case 0x786630:goto L786630;
case 0x786658:goto L786658;
case 0x786664:goto L786664;
case 0x78668b:goto L78668b;
case 0x7866a5:goto L7866a5;
default: throw Fault{Stop::unknown_pc,pc};
}
L786630:
// guest 0x786630
{
Step s(m,0x786630,3);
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
// guest 0x786633
{
Step s(m,0x786633,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x786634
{
Step s(m,0x786634,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x786638
{
Step s(m,0x786638,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x78663c
{
Step s(m,0x78663c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78663d
{
Step s(m,0x78663d,5);
[[maybe_unused]] const Word t0=0x984060u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x786642
{
Step s(m,0x786642,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x786643
{
Step s(m,0x786643,8);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x78664b
{
Step s(m,0x78664b,8);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x786653
{
Step s(m,0x786653,5);
return s.call(0x786630,0x6e7c80,0x786658);
}
L786658:
// guest 0x786658
{
Step s(m,0x786658,3);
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
// guest 0x78665b
{
Step s(m,0x78665b,2);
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
// guest 0x78665d
{
Step s(m,0x78665d,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L786697;
}
// guest 0x78665f
{
Step s(m,0x78665f,5);
return s.call(0x786630,0x6e1160,0x786664);
}
L786664:
// guest 0x786664
{
Step s(m,0x786664,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x786668
{
Step s(m,0x786668,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x78666c
{
Step s(m,0x78666c,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78666d
{
Step s(m,0x78666d,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x786671
{
Step s(m,0x786671,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x786672
{
Step s(m,0x786672,5);
[[maybe_unused]] const Word t0=0xa45df8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x786677
{
Step s(m,0x786677,5);
[[maybe_unused]] const Word t0=0x984054u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78667c
{
Step s(m,0x78667c,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78667d
{
Step s(m,0x78667d,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78667e
{
Step s(m,0x78667e,8);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x786686
{
Step s(m,0x786686,5);
return s.call(0x786630,0x6e7b00,0x78668b);
}
L78668b:
// guest 0x78668b
{
Step s(m,0x78668b,3);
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
// guest 0x78668e
{
Step s(m,0x78668e,2);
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
// guest 0x786690
{
Step s(m,0x786690,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L786697;
}
// guest 0x786692
{
Step s(m,0x786692,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x786693
{
Step s(m,0x786693,3);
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
// guest 0x786696
{
Step s(m,0x786696,1);
return s.ret(0);
}
L786697:
// guest 0x786697
{
Step s(m,0x786697,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x78669b
{
Step s(m,0x78669b,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x78669f
{
Step s(m,0x78669f,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x7866a0
{
Step s(m,0x7866a0,5);
return s.call(0x786630,0x786420,0x7866a5);
}
L7866a5:
// guest 0x7866a5
{
Step s(m,0x7866a5,3);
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
// guest 0x7866a8
{
Step s(m,0x7866a8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x7866a9
{
Step s(m,0x7866a9,3);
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
// guest 0x7866ac
{
Step s(m,0x7866ac,1);
return s.ret(0);
}
}
Transfer fn_786c40(Machine& m,u32 pc){
switch(pc){
case 0x786c40:goto L786c40;
case 0x786c50:goto L786c50;
default: throw Fault{Stop::unknown_pc,pc};
}
L786c40:
// guest 0x786c40
{
Step s(m,0x786c40,5);
s.put(0,4,s.load(0xa6e8c0u,4));
s.retire();
}
// guest 0x786c45
{
Step s(m,0x786c45,5);
[[maybe_unused]] const Word t0=0x9840f0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x786c4a
{
Step s(m,0x786c4a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x786c4b
{
Step s(m,0x786c4b,5);
return s.call(0x786c40,0x6e0f80,0x786c50);
}
L786c50:
// guest 0x786c50
{
Step s(m,0x786c50,3);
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
// guest 0x786c53
{
Step s(m,0x786c53,3);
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
// guest 0x786c56
{
Step s(m,0x786c56,1);
return s.ret(0);
}
}
Transfer fn_788e90(Machine& m,u32 pc){
switch(pc){
case 0x788e90:goto L788e90;
case 0x788ed7:goto L788ed7;
case 0x788efe:goto L788efe;
case 0x788f1b:goto L788f1b;
default: throw Fault{Stop::unknown_pc,pc};
}
L788e90:
// guest 0x788e90
{
Step s(m,0x788e90,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x788e94
{
Step s(m,0x788e94,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x788e95
{
Step s(m,0x788e95,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x788e96
{
Step s(m,0x788e96,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x788e9a
{
Step s(m,0x788e9a,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x788e9d
{
Step s(m,0x788e9d,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x788ea0
{
Step s(m,0x788ea0,2);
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
// guest 0x788ea2
{
Step s(m,0x788ea2,8);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x788eaa
{
Step s(m,0x788eaa,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L788f0a;
}
// guest 0x788eac
{
Step s(m,0x788eac,2);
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
// guest 0x788eae
{
Step s(m,0x788eae,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L788f0a;
}
// guest 0x788eb0
{
Step s(m,0x788eb0,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x788eb3
{
Step s(m,0x788eb3,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x788eb4
{
Step s(m,0x788eb4,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x1u,32);
s.put(24,4,t0);
s.retire();
}
// guest 0x788eb7
{
Step s(m,0x788eb7,2);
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
// guest 0x788eb9
{
Step s(m,0x788eb9,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x788eba
{
Step s(m,0x788eba,4);
[[maybe_unused]] const Word t0=add(0xfffffffcu,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,4);
s.put(28,4,t3);
s.retire();
}
// guest 0x788ebe
{
Step s(m,0x788ebe,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L788ef3;
}
L788ec0:
// guest 0x788ec0
{
Step s(m,0x788ec0,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x788ec3
{
Step s(m,0x788ec3,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x788ec6
{
Step s(m,0x788ec6,4);
[[maybe_unused]] const Word t0=add(0xfffffffcu,s.reg(8,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,4);
s.put(4,4,t3);
s.retire();
}
// guest 0x788eca
{
Step s(m,0x788eca,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x788ecd
{
Step s(m,0x788ecd,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x788ecf
{
Step s(m,0x788ecf,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x788ed0
{
Step s(m,0x788ed0,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x788ed1
{
Step s(m,0x788ed1,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x788ed2
{
Step s(m,0x788ed2,5);
return s.call(0x788e90,0x704300,0x788ed7);
}
L788ed7:
// guest 0x788ed7
{
Step s(m,0x788ed7,3);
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
// guest 0x788eda
{
Step s(m,0x788eda,2);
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
// guest 0x788edc
{
Step s(m,0x788edc,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L788ee7;
}
// guest 0x788ede
{
Step s(m,0x788ede,3);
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
// guest 0x788ee1
{
Step s(m,0x788ee1,2);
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
// guest 0x788ee3
{
Step s(m,0x788ee3,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L788ec0;
}
// guest 0x788ee5
{
Step s(m,0x788ee5,2);
s.retire();
goto L788eef;
}
L788ee7:
// guest 0x788ee7
{
Step s(m,0x788ee7,8);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0xffffffffu;
s.store(t0,4,t1);
s.retire();
}
L788eef:
// guest 0x788eef
{
Step s(m,0x788eef,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
L788ef3:
// guest 0x788ef3
{
Step s(m,0x788ef3,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x788ef6
{
Step s(m,0x788ef6,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x788ef7
{
Step s(m,0x788ef7,2);
s.put(28,4,s.reg(4,4));
s.retire();
}
// guest 0x788ef9
{
Step s(m,0x788ef9,5);
return s.call(0x788e90,0x784650,0x788efe);
}
L788efe:
// guest 0x788efe
{
Step s(m,0x788efe,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x788f02
{
Step s(m,0x788f02,3);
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
// guest 0x788f05
{
Step s(m,0x788f05,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x788f06
{
Step s(m,0x788f06,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x788f07
{
Step s(m,0x788f07,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x788f08
{
Step s(m,0x788f08,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x788f09
{
Step s(m,0x788f09,1);
return s.ret(0);
}
L788f0a:
// guest 0x788f0a
{
Step s(m,0x788f0a,6);
s.put(4,4,s.load(0xa6e8c0u,4));
s.retire();
}
// guest 0x788f10
{
Step s(m,0x788f10,5);
[[maybe_unused]] const Word t0=0x983e68u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x788f15
{
Step s(m,0x788f15,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x788f16
{
Step s(m,0x788f16,5);
return s.call(0x788e90,0x6e0f80,0x788f1b);
}
L788f1b:
// guest 0x788f1b
{
Step s(m,0x788f1b,3);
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
// guest 0x788f1e
{
Step s(m,0x788f1e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x788f1f
{
Step s(m,0x788f1f,3);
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
// guest 0x788f22
{
Step s(m,0x788f22,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x788f23
{
Step s(m,0x788f23,1);
return s.ret(0);
}
}
Transfer fn_789c90(Machine& m,u32 pc){
switch(pc){
case 0x789c90:goto L789c90;
case 0x789cad:goto L789cad;
case 0x789cc2:goto L789cc2;
case 0x789cd7:goto L789cd7;
default: throw Fault{Stop::unknown_pc,pc};
}
L789c90:
// guest 0x789c90
{
Step s(m,0x789c90,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x789c91
{
Step s(m,0x789c91,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x789c93
{
Step s(m,0x789c93,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x789c96
{
Step s(m,0x789c96,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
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
// guest 0x789c9a
{
Step s(m,0x789c9a,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L789cb5;
}
// guest 0x789c9c
{
Step s(m,0x789c9c,6);
s.put(4,4,s.load(0xa6e8c0u,4));
s.retire();
}
// guest 0x789ca2
{
Step s(m,0x789ca2,5);
[[maybe_unused]] const Word t0=0x983e68u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x789ca7
{
Step s(m,0x789ca7,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x789ca8
{
Step s(m,0x789ca8,5);
return s.call(0x789c90,0x6e0f80,0x789cad);
}
L789cad:
// guest 0x789cad
{
Step s(m,0x789cad,3);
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
// guest 0x789cb0
{
Step s(m,0x789cb0,3);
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
// guest 0x789cb3
{
Step s(m,0x789cb3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x789cb4
{
Step s(m,0x789cb4,1);
return s.ret(0);
}
L789cb5:
// guest 0x789cb5
{
Step s(m,0x789cb5,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x789cb6
{
Step s(m,0x789cb6,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x789cb9
{
Step s(m,0x789cb9,3);
s.set_flag(512,less(s.reg(28,4),0x2u,32));
s.set_flag(516,((s.reg(28,4)^0x2u^(s.reg(28,4)-0x2u))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),0x2u,32));
s.put(28,4,sub(s.reg(28,4),0x2u,32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x789cbc
{
Step s(m,0x789cbc,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x789cbd
{
Step s(m,0x789cbd,5);
return s.call(0x789c90,0x784650,0x789cc2);
}
L789cc2:
// guest 0x789cc2
{
Step s(m,0x789cc2,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x789cc5
{
Step s(m,0x789cc5,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x789cc8
{
Step s(m,0x789cc8,3);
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
// guest 0x789ccb
{
Step s(m,0x789ccb,3);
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
// guest 0x789cce
{
Step s(m,0x789cce,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L789ce1;
}
// guest 0x789cd0
{
Step s(m,0x789cd0,2);
s.put(28,4,s.reg(0,4));
s.retire();
}
// guest 0x789cd2
{
Step s(m,0x789cd2,5);
return s.call(0x789c90,0x7846c0,0x789cd7);
}
L789cd7:
// guest 0x789cd7
{
Step s(m,0x789cd7,2);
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
// guest 0x789cd9
{
Step s(m,0x789cd9,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L789ce1;
}
// guest 0x789cdb
{
Step s(m,0x789cdb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x789cdc
{
Step s(m,0x789cdc,3);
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
// guest 0x789cdf
{
Step s(m,0x789cdf,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x789ce0
{
Step s(m,0x789ce0,1);
return s.ret(0);
}
L789ce1:
// guest 0x789ce1
{
Step s(m,0x789ce1,5);
s.put(4,4,0x1u);
s.retire();
}
// guest 0x789ce6
{
Step s(m,0x789ce6,6);
s.set_flag(512,carry(s.load(0xa163b8u,4),s.reg(4,4),32));
s.set_flag(516,((s.load(0xa163b8u,4)^s.reg(4,4)^(s.load(0xa163b8u,4)+s.reg(4,4)))>>4)&1);
s.set_flag(523,scarry(s.load(0xa163b8u,4),s.reg(4,4),32));
s.store(0xa163b8u,4,add(s.load(0xa163b8u,4),s.reg(4,4),32));
s.set_flag(519,sless(s.load(0xa163b8u,4),0x0u,32));
s.set_flag(518,equal(s.load(0xa163b8u,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.load(0xa163b8u,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x789cec
{
Step s(m,0x789cec,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x789cef
{
Step s(m,0x789cef,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x789cf2
{
Step s(m,0x789cf2,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x789cf5
{
Step s(m,0x789cf5,7);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(0,4),t0,32);
[[maybe_unused]] const Word t2=0xa163b8u;
s.store(t1,4,t2);
s.retire();
}
// guest 0x789cfc
{
Step s(m,0x789cfc,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x789cff
{
Step s(m,0x789cff,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,carry(t1,s.reg(4,4),32));
s.set_flag(516,((t1^s.reg(4,4)^(t1+s.reg(4,4)))>>4)&1);
s.set_flag(523,scarry(t1,s.reg(4,4),32));
[[maybe_unused]] const Word t4=add(t1,s.reg(4,4),32);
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
// guest 0x789d02
{
Step s(m,0x789d02,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x789d03
{
Step s(m,0x789d03,2);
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
// guest 0x789d05
{
Step s(m,0x789d05,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x789d06
{
Step s(m,0x789d06,1);
return s.ret(0);
}
}
Transfer fn_78d060(Machine& m,u32 pc){
switch(pc){
case 0x78d060:goto L78d060;
case 0x78d07c:goto L78d07c;
default: throw Fault{Stop::unknown_pc,pc};
}
L78d060:
// guest 0x78d060
{
Step s(m,0x78d060,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x78d064
{
Step s(m,0x78d064,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78d065
{
Step s(m,0x78d065,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x78d068
{
Step s(m,0x78d068,2);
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
// guest 0x78d06a
{
Step s(m,0x78d06a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L78d084;
}
// guest 0x78d06c
{
Step s(m,0x78d06c,5);
s.put(0,4,s.load(0xa17e2cu,4));
s.retire();
}
// guest 0x78d071
{
Step s(m,0x78d071,5);
[[maybe_unused]] const Word t0=0x8db028u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78d076
{
Step s(m,0x78d076,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78d077
{
Step s(m,0x78d077,5);
return s.call(0x78d060,0x6e0f80,0x78d07c);
}
L78d07c:
// guest 0x78d07c
{
Step s(m,0x78d07c,3);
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
// guest 0x78d07f
{
Step s(m,0x78d07f,3);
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
// guest 0x78d082
{
Step s(m,0x78d082,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x78d083
{
Step s(m,0x78d083,1);
return s.ret(0);
}
L78d084:
// guest 0x78d084
{
Step s(m,0x78d084,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x78d087
{
Step s(m,0x78d087,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78d088
{
Step s(m,0x78d088,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
s.put(28,4,t1);
s.retire();
}
// guest 0x78d08b
{
Step s(m,0x78d08b,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x78d08e
{
Step s(m,0x78d08e,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x78d090
{
Step s(m,0x78d090,2);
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
// guest 0x78d092
{
Step s(m,0x78d092,2);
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
// guest 0x78d094
{
Step s(m,0x78d094,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L78d0ab;
}
L78d096:
// guest 0x78d096
{
Step s(m,0x78d096,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),1);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0xau,8));
s.set_flag(516,((t1^0xau^(t1-0xau))>>4)&1);
s.set_flag(523,sborrow(t1,0xau,8));
[[maybe_unused]] const Word t4=sub(t1,0xau,8);
s.set_flag(519,sless(t4,0x0u,8));
s.set_flag(518,equal(t4,0x0u,8));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,8);
[[maybe_unused]] const Word t8=popcount(t7,8);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x78d099
{
Step s(m,0x78d099,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L78d0a4;
}
// guest 0x78d09b
{
Step s(m,0x78d09b,3);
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
// guest 0x78d09e
{
Step s(m,0x78d09e,2);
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
// guest 0x78d0a0
{
Step s(m,0x78d0a0,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L78d096;
}
// guest 0x78d0a2
{
Step s(m,0x78d0a2,2);
s.retire();
goto L78d0ab;
}
L78d0a4:
// guest 0x78d0a4
{
Step s(m,0x78d0a4,2);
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
// guest 0x78d0a6
{
Step s(m,0x78d0a6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L78d0ab;
}
// guest 0x78d0a8
{
Step s(m,0x78d0a8,3);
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
L78d0ab:
// guest 0x78d0ab
{
Step s(m,0x78d0ab,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x78d0af
{
Step s(m,0x78d0af,2);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.store(s.reg(4,4),4,t0);
s.retire();
}
// guest 0x78d0b1
{
Step s(m,0x78d0b1,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x78d0b4
{
Step s(m,0x78d0b4,2);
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
// guest 0x78d0b6
{
Step s(m,0x78d0b6,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.set_flag(512,less(s.reg(0,4),t1,32));
s.set_flag(516,((s.reg(0,4)^t1^(s.reg(0,4)-t1))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),t1,32));
s.put(0,4,sub(s.reg(0,4),t1,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x78d0b9
{
Step s(m,0x78d0b9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x78d0ba
{
Step s(m,0x78d0ba,2);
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
// guest 0x78d0bc
{
Step s(m,0x78d0bc,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x78d0bf
{
Step s(m,0x78d0bf,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x78d0c0
{
Step s(m,0x78d0c0,1);
return s.ret(0);
}
}
Transfer fn_78fb80(Machine& m,u32 pc){
switch(pc){
case 0x78fb80:goto L78fb80;
case 0x78fba5:goto L78fba5;
case 0x78fbdf:goto L78fbdf;
case 0x78fc34:goto L78fc34;
case 0x78fd25:goto L78fd25;
case 0x78fd36:goto L78fd36;
default: throw Fault{Stop::unknown_pc,pc};
}
L78fb80:
// guest 0x78fb80
{
Step s(m,0x78fb80,3);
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
// guest 0x78fb83
{
Step s(m,0x78fb83,5);
s.put(0,4,s.load(0xa18a34u,4));
s.retire();
}
// guest 0x78fb88
{
Step s(m,0x78fb88,2);
[[maybe_unused]] const Word t0=0x1u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78fb8a
{
Step s(m,0x78fb8a,5);
[[maybe_unused]] const Word t0=0x984f38u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78fb8f
{
Step s(m,0x78fb8f,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78fb90
{
Step s(m,0x78fb90,8);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x78fb98
{
Step s(m,0x78fb98,8);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x7fffffffu;
s.store(t0,4,t1);
s.retire();
}
// guest 0x78fba0
{
Step s(m,0x78fba0,5);
return s.call(0x78fb80,0x6e1970,0x78fba5);
}
L78fba5:
// guest 0x78fba5
{
Step s(m,0x78fba5,3);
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
// guest 0x78fba8
{
Step s(m,0x78fba8,2);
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
// guest 0x78fbaa
{
Step s(m,0x78fbaa,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L78fbb2;
}
L78fbac:
// guest 0x78fbac
{
Step s(m,0x78fbac,2);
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
// guest 0x78fbae
{
Step s(m,0x78fbae,3);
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
// guest 0x78fbb1
{
Step s(m,0x78fbb1,1);
return s.ret(0);
}
L78fbb2:
// guest 0x78fbb2
{
Step s(m,0x78fbb2,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x78fbb6
{
Step s(m,0x78fbb6,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78fbb7
{
Step s(m,0x78fbb7,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x78fbbb
{
Step s(m,0x78fbbb,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78fbbc
{
Step s(m,0x78fbbc,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x78fbc0
{
Step s(m,0x78fbc0,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78fbc1
{
Step s(m,0x78fbc1,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x78fbc5
{
Step s(m,0x78fbc5,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78fbc6
{
Step s(m,0x78fbc6,4);
[[maybe_unused]] const Word t0=add(0x34u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x78fbca
{
Step s(m,0x78fbca,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x78fbce
{
Step s(m,0x78fbce,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78fbcf
{
Step s(m,0x78fbcf,4);
[[maybe_unused]] const Word t0=add(0x24u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x78fbd3
{
Step s(m,0x78fbd3,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78fbd4
{
Step s(m,0x78fbd4,5);
[[maybe_unused]] const Word t0=0x984fd8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78fbd9
{
Step s(m,0x78fbd9,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78fbda
{
Step s(m,0x78fbda,5);
return s.call(0x78fb80,0x6e7cb0,0x78fbdf);
}
L78fbdf:
// guest 0x78fbdf
{
Step s(m,0x78fbdf,3);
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
// guest 0x78fbe2
{
Step s(m,0x78fbe2,2);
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
// guest 0x78fbe4
{
Step s(m,0x78fbe4,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L78fbac;
}
// guest 0x78fbe6
{
Step s(m,0x78fbe6,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x78fbea
{
Step s(m,0x78fbea,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x78fbee
{
Step s(m,0x78fbee,2);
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
// guest 0x78fbf0
{
Step s(m,0x78fbf0,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L78fbf8;
}
// guest 0x78fbf2
{
Step s(m,0x78fbf2,2);
s.put(0,4,s.reg(4,4));
s.retire();
}
// guest 0x78fbf4
{
Step s(m,0x78fbf4,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L78fbf8:
// guest 0x78fbf8
{
Step s(m,0x78fbf8,2);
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
// guest 0x78fbfa
{
Step s(m,0x78fbfa,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L78fc0a;
}
// guest 0x78fbfc
{
Step s(m,0x78fbfc,2);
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
// guest 0x78fbfe
{
Step s(m,0x78fbfe,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x78fc02
{
Step s(m,0x78fc02,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(519));
const bool taken=t0!=0;
s.retire();
if(taken) goto L78fc0a;
}
// guest 0x78fc04
{
Step s(m,0x78fc04,2);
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
// guest 0x78fc06
{
Step s(m,0x78fc06,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L78fc0a:
// guest 0x78fc0a
{
Step s(m,0x78fc0a,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78fc0b
{
Step s(m,0x78fc0b,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x78fc0f
{
Step s(m,0x78fc0f,2);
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
// guest 0x78fc11
{
Step s(m,0x78fc11,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L78fc21;
}
// guest 0x78fc13
{
Step s(m,0x78fc13,2);
s.set_flag(512,carry(s.reg(24,4),s.reg(4,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(4,4)^(s.reg(24,4)+s.reg(4,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),s.reg(4,4),32));
s.put(24,4,add(s.reg(24,4),s.reg(4,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x78fc15
{
Step s(m,0x78fc15,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x78fc19
{
Step s(m,0x78fc19,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(519));
const bool taken=t0!=0;
s.retire();
if(taken) goto L78fc21;
}
// guest 0x78fc1b
{
Step s(m,0x78fc1b,2);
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
// guest 0x78fc1d
{
Step s(m,0x78fc1d,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
L78fc21:
// guest 0x78fc21
{
Step s(m,0x78fc21,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78fc22
{
Step s(m,0x78fc22,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x78fc26
{
Step s(m,0x78fc26,2);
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
// guest 0x78fc28
{
Step s(m,0x78fc28,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L78fc3d;
}
// guest 0x78fc2a
{
Step s(m,0x78fc2a,2);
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
// guest 0x78fc2c
{
Step s(m,0x78fc2c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L78fc3d;
}
// guest 0x78fc2e
{
Step s(m,0x78fc2e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78fc2f
{
Step s(m,0x78fc2f,5);
return s.call(0x78fb80,0x7050a0,0x78fc34);
}
L78fc34:
// guest 0x78fc34
{
Step s(m,0x78fc34,3);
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
// guest 0x78fc37
{
Step s(m,0x78fc37,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x78fc38
{
Step s(m,0x78fc38,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x78fc39
{
Step s(m,0x78fc39,3);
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
// guest 0x78fc3c
{
Step s(m,0x78fc3c,1);
return s.ret(0);
}
L78fc3d:
// guest 0x78fc3d
{
Step s(m,0x78fc3d,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78fc3e
{
Step s(m,0x78fc3e,2);
s.set_flag(512,less(s.reg(0,4),s.reg(20,4),32));
s.set_flag(516,((s.reg(0,4)^s.reg(20,4)^(s.reg(0,4)-s.reg(20,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),s.reg(20,4),32));
s.put(0,4,sub(s.reg(0,4),s.reg(20,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x78fc40
{
Step s(m,0x78fc40,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78fc41
{
Step s(m,0x78fc41,2);
s.put(28,4,s.reg(0,4));
s.retire();
}
// guest 0x78fc43
{
Step s(m,0x78fc43,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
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
// guest 0x78fc45
{
Step s(m,0x78fc45,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L78fd1e;
}
// guest 0x78fc4b
{
Step s(m,0x78fc4b,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x78fc4f
{
Step s(m,0x78fc4f,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(0,1,t0);
s.retire();
}
// guest 0x78fc51
{
Step s(m,0x78fc51,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x78fc55
{
Step s(m,0x78fc55,4);
[[maybe_unused]] const Word t0=add(0x13u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,1);
s.store(t0,1,t1);
s.retire();
}
// guest 0x78fc59
{
Step s(m,0x78fc59,7);
s.put(16,4,s.reg(16,4));
s.retire();
}
L78fc60:
// guest 0x78fc60
{
Step s(m,0x78fc60,4);
[[maybe_unused]] const Word t0=add(0x13u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,1);
s.put(4,1,t1);
s.retire();
}
// guest 0x78fc64
{
Step s(m,0x78fc64,3);
[[maybe_unused]] const Word t0=mul(s.reg(8,4),0x1u,32);
[[maybe_unused]] const Word t1=add(s.reg(28,4),t0,32);
[[maybe_unused]] const Word t2=s.load(t1,1);
[[maybe_unused]] const Word t3=t2;
s.set_flag(512,less(t3,s.reg(4,1),8));
s.set_flag(516,((t3^s.reg(4,1)^(t3-s.reg(4,1)))>>4)&1);
s.set_flag(523,sborrow(t3,s.reg(4,1),8));
[[maybe_unused]] const Word t6=sub(t3,s.reg(4,1),8);
s.set_flag(519,sless(t6,0x0u,8));
s.set_flag(518,equal(t6,0x0u,8));
[[maybe_unused]] const Word t9=bit_and(t6,0xffu,8);
[[maybe_unused]] const Word t10=popcount(t9,8);
[[maybe_unused]] const Word t11=bit_and(t10,0x1u,8);
s.set_flag(514,equal(t11,0x0u,8));
s.retire();
}
// guest 0x78fc67
{
Step s(m,0x78fc67,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L78fd13;
}
// guest 0x78fc6d
{
Step s(m,0x78fc6d,3);
[[maybe_unused]] const Word t0=s.reg(20,4);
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
// guest 0x78fc70
{
Step s(m,0x78fc70,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L78fd30;
}
// guest 0x78fc76
{
Step s(m,0x78fc76,4);
[[maybe_unused]] const Word t0=add(0x1cu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x78fc7a
{
Step s(m,0x78fc7a,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0xffffffffu,32);
s.put(0,4,t0);
s.retire();
}
// guest 0x78fc7d
{
Step s(m,0x78fc7d,3);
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
// guest 0x78fc80
{
Step s(m,0x78fc80,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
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
// guest 0x78fc83
{
Step s(m,0x78fc83,4);
[[maybe_unused]] const Word t0=add(0x1u,s.reg(28,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(8,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(8,4,t2);
s.retire();
}
// guest 0x78fc87
{
Step s(m,0x78fc87,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L78fca4;
}
// guest 0x78fc89
{
Step s(m,0x78fc89,7);
s.put(16,4,s.reg(16,4));
s.retire();
}
L78fc90:
// guest 0x78fc90
{
Step s(m,0x78fc90,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
s.put(24,4,t0);
s.retire();
}
// guest 0x78fc92
{
Step s(m,0x78fc92,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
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
// guest 0x78fc94
{
Step s(m,0x78fc94,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L78fca8;
}
// guest 0x78fc96
{
Step s(m,0x78fc96,3);
s.set_flag(512,less(s.reg(0,4),0x4u,32));
s.set_flag(516,((s.reg(0,4)^0x4u^(s.reg(0,4)-0x4u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0x4u,32));
s.put(0,4,sub(s.reg(0,4),0x4u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x78fc99
{
Step s(m,0x78fc99,3);
s.set_flag(512,carry(s.reg(4,4),0x4u,32));
s.set_flag(516,((s.reg(4,4)^0x4u^(s.reg(4,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(4,4),0x4u,32));
s.put(4,4,add(s.reg(4,4),0x4u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x78fc9c
{
Step s(m,0x78fc9c,3);
s.set_flag(512,carry(s.reg(8,4),0x4u,32));
s.set_flag(516,((s.reg(8,4)^0x4u^(s.reg(8,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(8,4),0x4u,32));
s.put(8,4,add(s.reg(8,4),0x4u,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x78fc9f
{
Step s(m,0x78fc9f,3);
[[maybe_unused]] const Word t0=s.reg(0,4);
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
// guest 0x78fca2
{
Step s(m,0x78fca2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L78fc90;
}
L78fca4:
// guest 0x78fca4
{
Step s(m,0x78fca4,2);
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
// guest 0x78fca6
{
Step s(m,0x78fca6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L78fd05;
}
L78fca8:
// guest 0x78fca8
{
Step s(m,0x78fca8,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(24,4,zext(t0,8,32));
s.retire();
}
// guest 0x78fcab
{
Step s(m,0x78fcab,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(12,4,zext(t0,8,32));
s.retire();
}
// guest 0x78fcae
{
Step s(m,0x78fcae,2);
s.set_flag(512,less(s.reg(24,4),s.reg(12,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(12,4)^(s.reg(24,4)-s.reg(12,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),s.reg(12,4),32));
s.put(24,4,sub(s.reg(24,4),s.reg(12,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x78fcb0
{
Step s(m,0x78fcb0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L78fcf7;
}
// guest 0x78fcb2
{
Step s(m,0x78fcb2,3);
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
// guest 0x78fcb5
{
Step s(m,0x78fcb5,3);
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
// guest 0x78fcb8
{
Step s(m,0x78fcb8,3);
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
// guest 0x78fcbb
{
Step s(m,0x78fcbb,2);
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
// guest 0x78fcbd
{
Step s(m,0x78fcbd,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L78fd05;
}
// guest 0x78fcbf
{
Step s(m,0x78fcbf,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(24,4,zext(t0,8,32));
s.retire();
}
// guest 0x78fcc2
{
Step s(m,0x78fcc2,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(12,4,zext(t0,8,32));
s.retire();
}
// guest 0x78fcc5
{
Step s(m,0x78fcc5,2);
s.set_flag(512,less(s.reg(24,4),s.reg(12,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(12,4)^(s.reg(24,4)-s.reg(12,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),s.reg(12,4),32));
s.put(24,4,sub(s.reg(24,4),s.reg(12,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x78fcc7
{
Step s(m,0x78fcc7,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L78fcf7;
}
// guest 0x78fcc9
{
Step s(m,0x78fcc9,3);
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
// guest 0x78fccc
{
Step s(m,0x78fccc,3);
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
// guest 0x78fccf
{
Step s(m,0x78fccf,3);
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
// guest 0x78fcd2
{
Step s(m,0x78fcd2,2);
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
// guest 0x78fcd4
{
Step s(m,0x78fcd4,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L78fd05;
}
// guest 0x78fcd6
{
Step s(m,0x78fcd6,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(24,4,zext(t0,8,32));
s.retire();
}
// guest 0x78fcd9
{
Step s(m,0x78fcd9,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(12,4,zext(t0,8,32));
s.retire();
}
// guest 0x78fcdc
{
Step s(m,0x78fcdc,2);
s.set_flag(512,less(s.reg(24,4),s.reg(12,4),32));
s.set_flag(516,((s.reg(24,4)^s.reg(12,4)^(s.reg(24,4)-s.reg(12,4)))>>4)&1);
s.set_flag(523,sborrow(s.reg(24,4),s.reg(12,4),32));
s.put(24,4,sub(s.reg(24,4),s.reg(12,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x78fcde
{
Step s(m,0x78fcde,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L78fcf7;
}
// guest 0x78fce0
{
Step s(m,0x78fce0,3);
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
// guest 0x78fce3
{
Step s(m,0x78fce3,3);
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
// guest 0x78fce6
{
Step s(m,0x78fce6,3);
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
// guest 0x78fce9
{
Step s(m,0x78fce9,2);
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
// guest 0x78fceb
{
Step s(m,0x78fceb,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L78fd05;
}
// guest 0x78fced
{
Step s(m,0x78fced,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),1);
s.put(24,4,zext(t0,8,32));
s.retire();
}
// guest 0x78fcf0
{
Step s(m,0x78fcf0,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),1);
s.put(8,4,zext(t0,8,32));
s.retire();
}
// guest 0x78fcf3
{
Step s(m,0x78fcf3,2);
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
// guest 0x78fcf5
{
Step s(m,0x78fcf5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L78fd05;
}
L78fcf7:
// guest 0x78fcf7
{
Step s(m,0x78fcf7,2);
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
// guest 0x78fcf9
{
Step s(m,0x78fcf9,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x78fcfe
{
Step s(m,0x78fcfe,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
[[maybe_unused]] const Word t1=equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t2=bool_and(t0,t1);
const bool taken=t2!=0;
s.retire();
if(taken) goto L78fd07;
}
// guest 0x78fd00
{
Step s(m,0x78fd00,3);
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
// guest 0x78fd03
{
Step s(m,0x78fd03,2);
s.retire();
goto L78fd07;
}
L78fd05:
// guest 0x78fd05
{
Step s(m,0x78fd05,2);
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
L78fd07:
// guest 0x78fd07
{
Step s(m,0x78fd07,2);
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
// guest 0x78fd09
{
Step s(m,0x78fd09,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L78fd30;
}
// guest 0x78fd0b
{
Step s(m,0x78fd0b,4);
[[maybe_unused]] const Word t0=add(0x20u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x78fd0f
{
Step s(m,0x78fd0f,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
L78fd13:
// guest 0x78fd13
{
Step s(m,0x78fd13,3);
s.set_flag(512,less(s.reg(28,4),0x1u,32));
s.set_flag(516,((s.reg(28,4)^0x1u^(s.reg(28,4)-0x1u))>>4)&1);
s.set_flag(523,sborrow(s.reg(28,4),0x1u,32));
s.put(28,4,sub(s.reg(28,4),0x1u,32));
s.set_flag(519,sless(s.reg(28,4),0x0u,32));
s.set_flag(518,equal(s.reg(28,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(28,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x78fd16
{
Step s(m,0x78fd16,2);
[[maybe_unused]] const Word t0=s.reg(24,4);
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
// guest 0x78fd18
{
Step s(m,0x78fd18,6);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L78fc60;
}
L78fd1e:
// guest 0x78fd1e
{
Step s(m,0x78fd1e,2);
[[maybe_unused]] const Word t0=0xffffffffu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78fd20
{
Step s(m,0x78fd20,5);
return s.call(0x78fb80,0x7050a0,0x78fd25);
}
L78fd25:
// guest 0x78fd25
{
Step s(m,0x78fd25,3);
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
// guest 0x78fd28
{
Step s(m,0x78fd28,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x78fd29
{
Step s(m,0x78fd29,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x78fd2a
{
Step s(m,0x78fd2a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x78fd2b
{
Step s(m,0x78fd2b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x78fd2c
{
Step s(m,0x78fd2c,3);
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
// guest 0x78fd2f
{
Step s(m,0x78fd2f,1);
return s.ret(0);
}
L78fd30:
// guest 0x78fd30
{
Step s(m,0x78fd30,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x78fd31
{
Step s(m,0x78fd31,5);
return s.call(0x78fb80,0x7050a0,0x78fd36);
}
L78fd36:
// guest 0x78fd36
{
Step s(m,0x78fd36,3);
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
// guest 0x78fd39
{
Step s(m,0x78fd39,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x78fd3a
{
Step s(m,0x78fd3a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x78fd3b
{
Step s(m,0x78fd3b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x78fd3c
{
Step s(m,0x78fd3c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x78fd3d
{
Step s(m,0x78fd3d,3);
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
// guest 0x78fd40
{
Step s(m,0x78fd40,1);
return s.ret(0);
}
}
}
