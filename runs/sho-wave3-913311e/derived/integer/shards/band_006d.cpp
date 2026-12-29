#include "machine.hpp"
namespace pcode::integer {
Transfer fn_6d0130(Machine& m,u32 pc){
switch(pc){
case 0x6d0130:goto L6d0130;
case 0x6d0138:goto L6d0138;
case 0x6d0145:goto L6d0145;
default: throw Fault{Stop::unknown_pc,pc};
}
L6d0130:
// guest 0x6d0130
{
Step s(m,0x6d0130,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d0131
{
Step s(m,0x6d0131,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x6d0133
{
Step s(m,0x6d0133,5);
return s.call(0x6d0130,0x6d0050,0x6d0138);
}
L6d0138:
// guest 0x6d0138
{
Step s(m,0x6d0138,5);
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
// guest 0x6d013d
{
Step s(m,0x6d013d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d0148;
}
// guest 0x6d013f
{
Step s(m,0x6d013f,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d0140
{
Step s(m,0x6d0140,5);
return s.call(0x6d0130,0x694fc6,0x6d0145);
}
L6d0145:
// guest 0x6d0145
{
Step s(m,0x6d0145,3);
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
L6d0148:
// guest 0x6d0148
{
Step s(m,0x6d0148,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6d014a
{
Step s(m,0x6d014a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d014b
{
Step s(m,0x6d014b,3);
return s.ret(4);
}
}
Transfer fn_6d0480(Machine& m,u32 pc){
switch(pc){
case 0x6d0480:goto L6d0480;
default: throw Fault{Stop::unknown_pc,pc};
}
L6d0480:
// guest 0x6d0480
{
Step s(m,0x6d0480,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d0481
{
Step s(m,0x6d0481,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d0484
{
Step s(m,0x6d0484,2);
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
// guest 0x6d0486
{
Step s(m,0x6d0486,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d048a
{
Step s(m,0x6d048a,7);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d0491
{
Step s(m,0x6d0491,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(0,4),4,t0);
s.retire();
}
// guest 0x6d0493
{
Step s(m,0x6d0493,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d0499;
}
// guest 0x6d0495
{
Step s(m,0x6d0495,4);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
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
L6d0499:
// guest 0x6d0499
{
Step s(m,0x6d0499,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
// guest 0x6d049a
{
Step s(m,0x6d049a,3);
return s.ret(4);
}
}
Transfer fn_6d1700(Machine& m,u32 pc){
switch(pc){
case 0x6d1700:goto L6d1700;
case 0x6d173e:goto L6d173e;
case 0x6d1764:goto L6d1764;
default: throw Fault{Stop::unknown_pc,pc};
}
L6d1700:
// guest 0x6d1700
{
Step s(m,0x6d1700,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d1703
{
Step s(m,0x6d1703,2);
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
// guest 0x6d1705
{
Step s(m,0x6d1705,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d170b;
}
// guest 0x6d1707
{
Step s(m,0x6d1707,2);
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
// guest 0x6d1709
{
Step s(m,0x6d1709,2);
s.retire();
goto L6d1713;
}
L6d170b:
// guest 0x6d170b
{
Step s(m,0x6d170b,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d170e
{
Step s(m,0x6d170e,2);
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
// guest 0x6d1710
{
Step s(m,0x6d1710,3);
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
L6d1713:
// guest 0x6d1713
{
Step s(m,0x6d1713,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d1714
{
Step s(m,0x6d1714,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d1718
{
Step s(m,0x6d1718,2);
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
// guest 0x6d171a
{
Step s(m,0x6d171a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d171b
{
Step s(m,0x6d171b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d1743;
}
// guest 0x6d171d
{
Step s(m,0x6d171d,2);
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
// guest 0x6d171f
{
Step s(m,0x6d171f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d1725;
}
// guest 0x6d1721
{
Step s(m,0x6d1721,2);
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
// guest 0x6d1723
{
Step s(m,0x6d1723,2);
s.retire();
goto L6d172d;
}
L6d1725:
// guest 0x6d1725
{
Step s(m,0x6d1725,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d1728
{
Step s(m,0x6d1728,2);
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
// guest 0x6d172a
{
Step s(m,0x6d172a,3);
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
L6d172d:
// guest 0x6d172d
{
Step s(m,0x6d172d,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d1730
{
Step s(m,0x6d1730,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(28,4,t0);
s.retire();
}
// guest 0x6d1734
{
Step s(m,0x6d1734,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d1735
{
Step s(m,0x6d1735,2);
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
// guest 0x6d1737
{
Step s(m,0x6d1737,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d1738
{
Step s(m,0x6d1738,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d1739
{
Step s(m,0x6d1739,5);
return s.call(0x6d1700,0x6d12c0,0x6d173e);
}
L6d173e:
// guest 0x6d173e
{
Step s(m,0x6d173e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6d173f
{
Step s(m,0x6d173f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d1740
{
Step s(m,0x6d1740,3);
return s.ret(8);
}
L6d1743:
// guest 0x6d1743
{
Step s(m,0x6d1743,2);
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
// guest 0x6d1745
{
Step s(m,0x6d1745,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d1764;
}
// guest 0x6d1747
{
Step s(m,0x6d1747,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6d174a
{
Step s(m,0x6d174a,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x6d174c
{
Step s(m,0x6d174c,2);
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
// guest 0x6d174e
{
Step s(m,0x6d174e,3);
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
// guest 0x6d1751
{
Step s(m,0x6d1751,2);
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
// guest 0x6d1753
{
Step s(m,0x6d1753,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d1764;
}
// guest 0x6d1755
{
Step s(m,0x6d1755,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d1758
{
Step s(m,0x6d1758,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d1759
{
Step s(m,0x6d1759,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d175a
{
Step s(m,0x6d175a,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6d175e
{
Step s(m,0x6d175e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d175f
{
Step s(m,0x6d175f,5);
return s.call(0x6d1700,0x80b670,0x6d1764);
}
L6d1764:
// guest 0x6d1764
{
Step s(m,0x6d1764,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6d1765
{
Step s(m,0x6d1765,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d1766
{
Step s(m,0x6d1766,3);
return s.ret(8);
}
}
Transfer fn_6d3cd0(Machine& m,u32 pc){
switch(pc){
case 0x6d3cd0:goto L6d3cd0;
case 0x6d3d0e:goto L6d3d0e;
case 0x6d3d34:goto L6d3d34;
default: throw Fault{Stop::unknown_pc,pc};
}
L6d3cd0:
// guest 0x6d3cd0
{
Step s(m,0x6d3cd0,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d3cd3
{
Step s(m,0x6d3cd3,2);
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
// guest 0x6d3cd5
{
Step s(m,0x6d3cd5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d3cdb;
}
// guest 0x6d3cd7
{
Step s(m,0x6d3cd7,2);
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
// guest 0x6d3cd9
{
Step s(m,0x6d3cd9,2);
s.retire();
goto L6d3ce3;
}
L6d3cdb:
// guest 0x6d3cdb
{
Step s(m,0x6d3cdb,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d3cde
{
Step s(m,0x6d3cde,2);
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
// guest 0x6d3ce0
{
Step s(m,0x6d3ce0,3);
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
L6d3ce3:
// guest 0x6d3ce3
{
Step s(m,0x6d3ce3,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d3ce4
{
Step s(m,0x6d3ce4,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d3ce8
{
Step s(m,0x6d3ce8,2);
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
// guest 0x6d3cea
{
Step s(m,0x6d3cea,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d3ceb
{
Step s(m,0x6d3ceb,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d3d13;
}
// guest 0x6d3ced
{
Step s(m,0x6d3ced,2);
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
// guest 0x6d3cef
{
Step s(m,0x6d3cef,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d3cf5;
}
// guest 0x6d3cf1
{
Step s(m,0x6d3cf1,2);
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
// guest 0x6d3cf3
{
Step s(m,0x6d3cf3,2);
s.retire();
goto L6d3cfd;
}
L6d3cf5:
// guest 0x6d3cf5
{
Step s(m,0x6d3cf5,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d3cf8
{
Step s(m,0x6d3cf8,2);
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
// guest 0x6d3cfa
{
Step s(m,0x6d3cfa,3);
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
L6d3cfd:
// guest 0x6d3cfd
{
Step s(m,0x6d3cfd,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d3d00
{
Step s(m,0x6d3d00,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(28,4,t0);
s.retire();
}
// guest 0x6d3d04
{
Step s(m,0x6d3d04,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d3d05
{
Step s(m,0x6d3d05,2);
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
// guest 0x6d3d07
{
Step s(m,0x6d3d07,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d3d08
{
Step s(m,0x6d3d08,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d3d09
{
Step s(m,0x6d3d09,5);
return s.call(0x6d3cd0,0x6d3890,0x6d3d0e);
}
L6d3d0e:
// guest 0x6d3d0e
{
Step s(m,0x6d3d0e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6d3d0f
{
Step s(m,0x6d3d0f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d3d10
{
Step s(m,0x6d3d10,3);
return s.ret(8);
}
L6d3d13:
// guest 0x6d3d13
{
Step s(m,0x6d3d13,2);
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
// guest 0x6d3d15
{
Step s(m,0x6d3d15,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d3d34;
}
// guest 0x6d3d17
{
Step s(m,0x6d3d17,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6d3d1a
{
Step s(m,0x6d3d1a,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x6d3d1c
{
Step s(m,0x6d3d1c,2);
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
// guest 0x6d3d1e
{
Step s(m,0x6d3d1e,3);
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
// guest 0x6d3d21
{
Step s(m,0x6d3d21,2);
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
// guest 0x6d3d23
{
Step s(m,0x6d3d23,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d3d34;
}
// guest 0x6d3d25
{
Step s(m,0x6d3d25,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d3d28
{
Step s(m,0x6d3d28,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d3d29
{
Step s(m,0x6d3d29,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d3d2a
{
Step s(m,0x6d3d2a,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6d3d2e
{
Step s(m,0x6d3d2e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d3d2f
{
Step s(m,0x6d3d2f,5);
return s.call(0x6d3cd0,0x80b670,0x6d3d34);
}
L6d3d34:
// guest 0x6d3d34
{
Step s(m,0x6d3d34,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6d3d35
{
Step s(m,0x6d3d35,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d3d36
{
Step s(m,0x6d3d36,3);
return s.ret(8);
}
}
Transfer fn_6d44a0(Machine& m,u32 pc){
switch(pc){
case 0x6d44a0:goto L6d44a0;
case 0x6d44b2:goto L6d44b2;
default: throw Fault{Stop::unknown_pc,pc};
}
L6d44a0:
// guest 0x6d44a0
{
Step s(m,0x6d44a0,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d44a4
{
Step s(m,0x6d44a4,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d44a5
{
Step s(m,0x6d44a5,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x6d44a7
{
Step s(m,0x6d44a7,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d44a9
{
Step s(m,0x6d44a9,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d44aa
{
Step s(m,0x6d44aa,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6d44ad
{
Step s(m,0x6d44ad,5);
return s.call(0x6d44a0,0x68a970,0x6d44b2);
}
L6d44b2:
// guest 0x6d44b2
{
Step s(m,0x6d44b2,6);
[[maybe_unused]] const Word t0=0x8cfd0cu;
s.store(s.reg(24,4),4,t0);
s.retire();
}
// guest 0x6d44b8
{
Step s(m,0x6d44b8,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6d44ba
{
Step s(m,0x6d44ba,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d44bb
{
Step s(m,0x6d44bb,3);
return s.ret(4);
}
}
Transfer fn_6d4550(Machine& m,u32 pc){
switch(pc){
case 0x6d4550:goto L6d4550;
case 0x6d4561:goto L6d4561;
case 0x6d456e:goto L6d456e;
default: throw Fault{Stop::unknown_pc,pc};
}
L6d4550:
// guest 0x6d4550
{
Step s(m,0x6d4550,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d4551
{
Step s(m,0x6d4551,2);
s.put(24,4,s.reg(4,4));
s.retire();
}
// guest 0x6d4553
{
Step s(m,0x6d4553,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6d4556
{
Step s(m,0x6d4556,6);
[[maybe_unused]] const Word t0=0x8cfd0cu;
s.store(s.reg(24,4),4,t0);
s.retire();
}
// guest 0x6d455c
{
Step s(m,0x6d455c,5);
return s.call(0x6d4550,0x520c80,0x6d4561);
}
L6d4561:
// guest 0x6d4561
{
Step s(m,0x6d4561,5);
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
// guest 0x6d4566
{
Step s(m,0x6d4566,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d4571;
}
// guest 0x6d4568
{
Step s(m,0x6d4568,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d4569
{
Step s(m,0x6d4569,5);
return s.call(0x6d4550,0x694fc6,0x6d456e);
}
L6d456e:
// guest 0x6d456e
{
Step s(m,0x6d456e,3);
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
L6d4571:
// guest 0x6d4571
{
Step s(m,0x6d4571,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6d4573
{
Step s(m,0x6d4573,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d4574
{
Step s(m,0x6d4574,3);
return s.ret(4);
}
}
Transfer fn_6d4a40(Machine& m,u32 pc){
switch(pc){
case 0x6d4a40:goto L6d4a40;
case 0x6d4a7e:goto L6d4a7e;
case 0x6d4aa4:goto L6d4aa4;
default: throw Fault{Stop::unknown_pc,pc};
}
L6d4a40:
// guest 0x6d4a40
{
Step s(m,0x6d4a40,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d4a43
{
Step s(m,0x6d4a43,2);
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
// guest 0x6d4a45
{
Step s(m,0x6d4a45,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d4a4b;
}
// guest 0x6d4a47
{
Step s(m,0x6d4a47,2);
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
// guest 0x6d4a49
{
Step s(m,0x6d4a49,2);
s.retire();
goto L6d4a53;
}
L6d4a4b:
// guest 0x6d4a4b
{
Step s(m,0x6d4a4b,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d4a4e
{
Step s(m,0x6d4a4e,2);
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
// guest 0x6d4a50
{
Step s(m,0x6d4a50,3);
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
L6d4a53:
// guest 0x6d4a53
{
Step s(m,0x6d4a53,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d4a54
{
Step s(m,0x6d4a54,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d4a58
{
Step s(m,0x6d4a58,2);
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
// guest 0x6d4a5a
{
Step s(m,0x6d4a5a,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d4a5b
{
Step s(m,0x6d4a5b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d4a83;
}
// guest 0x6d4a5d
{
Step s(m,0x6d4a5d,2);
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
// guest 0x6d4a5f
{
Step s(m,0x6d4a5f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d4a65;
}
// guest 0x6d4a61
{
Step s(m,0x6d4a61,2);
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
// guest 0x6d4a63
{
Step s(m,0x6d4a63,2);
s.retire();
goto L6d4a6d;
}
L6d4a65:
// guest 0x6d4a65
{
Step s(m,0x6d4a65,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d4a68
{
Step s(m,0x6d4a68,2);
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
// guest 0x6d4a6a
{
Step s(m,0x6d4a6a,3);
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
L6d4a6d:
// guest 0x6d4a6d
{
Step s(m,0x6d4a6d,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d4a70
{
Step s(m,0x6d4a70,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
s.put(28,4,t0);
s.retire();
}
// guest 0x6d4a74
{
Step s(m,0x6d4a74,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d4a75
{
Step s(m,0x6d4a75,2);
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
// guest 0x6d4a77
{
Step s(m,0x6d4a77,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d4a78
{
Step s(m,0x6d4a78,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d4a79
{
Step s(m,0x6d4a79,5);
return s.call(0x6d4a40,0x6d47f0,0x6d4a7e);
}
L6d4a7e:
// guest 0x6d4a7e
{
Step s(m,0x6d4a7e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6d4a7f
{
Step s(m,0x6d4a7f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d4a80
{
Step s(m,0x6d4a80,3);
return s.ret(8);
}
L6d4a83:
// guest 0x6d4a83
{
Step s(m,0x6d4a83,2);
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
// guest 0x6d4a85
{
Step s(m,0x6d4a85,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d4aa4;
}
// guest 0x6d4a87
{
Step s(m,0x6d4a87,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6d4a8a
{
Step s(m,0x6d4a8a,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x6d4a8c
{
Step s(m,0x6d4a8c,2);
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
// guest 0x6d4a8e
{
Step s(m,0x6d4a8e,3);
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
// guest 0x6d4a91
{
Step s(m,0x6d4a91,2);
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
// guest 0x6d4a93
{
Step s(m,0x6d4a93,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(512));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d4aa4;
}
// guest 0x6d4a95
{
Step s(m,0x6d4a95,3);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(8,4),t0,32);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d4a98
{
Step s(m,0x6d4a98,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d4a99
{
Step s(m,0x6d4a99,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d4a9a
{
Step s(m,0x6d4a9a,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6d4a9e
{
Step s(m,0x6d4a9e,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d4a9f
{
Step s(m,0x6d4a9f,5);
return s.call(0x6d4a40,0x80b670,0x6d4aa4);
}
L6d4aa4:
// guest 0x6d4aa4
{
Step s(m,0x6d4aa4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6d4aa5
{
Step s(m,0x6d4aa5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d4aa6
{
Step s(m,0x6d4aa6,3);
return s.ret(8);
}
}
Transfer fn_6d5670(Machine& m,u32 pc){
switch(pc){
case 0x6d5670:goto L6d5670;
default: throw Fault{Stop::unknown_pc,pc};
}
L6d5670:
// guest 0x6d5670
{
Step s(m,0x6d5670,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d5674
{
Step s(m,0x6d5674,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
[[maybe_unused]] const Word t4=bit_and(t3,0x100u,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d567b
{
Step s(m,0x6d567b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d5696;
}
// guest 0x6d567d
{
Step s(m,0x6d567d,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d5681
{
Step s(m,0x6d5681,2);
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
// guest 0x6d5683
{
Step s(m,0x6d5683,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d5690;
}
// guest 0x6d5685
{
Step s(m,0x6d5685,6);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(t0,0xa15498u,32));
s.set_flag(516,((t0^0xa15498u^(t0-0xa15498u))>>4)&1);
s.set_flag(523,sborrow(t0,0xa15498u,32));
[[maybe_unused]] const Word t3=sub(t0,0xa15498u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x6d568b
{
Step s(m,0x6d568b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d5690;
}
// guest 0x6d568d
{
Step s(m,0x6d568d,2);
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
// guest 0x6d568f
{
Step s(m,0x6d568f,1);
return s.ret(0);
}
L6d5690:
// guest 0x6d5690
{
Step s(m,0x6d5690,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x6d5695
{
Step s(m,0x6d5695,1);
return s.ret(0);
}
L6d5696:
// guest 0x6d5696
{
Step s(m,0x6d5696,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xacu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d569c
{
Step s(m,0x6d569c,2);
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
// guest 0x6d569e
{
Step s(m,0x6d569e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d56ca;
}
// guest 0x6d56a0
{
Step s(m,0x6d56a0,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d56a3
{
Step s(m,0x6d56a3,2);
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
// guest 0x6d56a5
{
Step s(m,0x6d56a5,2);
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
// guest 0x6d56a7
{
Step s(m,0x6d56a7,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d56a8
{
Step s(m,0x6d56a8,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6d56bf;
}
// guest 0x6d56aa
{
Step s(m,0x6d56aa,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d56ae
{
Step s(m,0x6d56ae,3);
s.set_flag(512,carry(s.reg(4,4),0xcu,32));
s.set_flag(516,((s.reg(4,4)^0xcu^(s.reg(4,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(4,4),0xcu,32));
s.put(4,4,add(s.reg(4,4),0xcu,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L6d56b1:
// guest 0x6d56b1
{
Step s(m,0x6d56b1,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,s.reg(24,4),32));
s.set_flag(516,((t1^s.reg(24,4)^(t1-s.reg(24,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(24,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(24,4),32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x6d56b3
{
Step s(m,0x6d56b3,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d56c3;
}
// guest 0x6d56b5
{
Step s(m,0x6d56b5,3);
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
// guest 0x6d56b8
{
Step s(m,0x6d56b8,3);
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
// guest 0x6d56bb
{
Step s(m,0x6d56bb,2);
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
// guest 0x6d56bd
{
Step s(m,0x6d56bd,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d56b1;
}
L6d56bf:
// guest 0x6d56bf
{
Step s(m,0x6d56bf,2);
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
// guest 0x6d56c1
{
Step s(m,0x6d56c1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d56c2
{
Step s(m,0x6d56c2,1);
return s.ret(0);
}
L6d56c3:
// guest 0x6d56c3
{
Step s(m,0x6d56c3,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x6d56c8
{
Step s(m,0x6d56c8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d56c9
{
Step s(m,0x6d56c9,1);
return s.ret(0);
}
L6d56ca:
// guest 0x6d56ca
{
Step s(m,0x6d56ca,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d56ce
{
Step s(m,0x6d56ce,2);
s.put(28,4,s.reg(28,4));
s.retire();
}
L6d56d0:
// guest 0x6d56d0
{
Step s(m,0x6d56d0,2);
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
// guest 0x6d56d2
{
Step s(m,0x6d56d2,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d5690;
}
// guest 0x6d56d4
{
Step s(m,0x6d56d4,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x80u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d56da
{
Step s(m,0x6d56da,2);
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
// guest 0x6d56dc
{
Step s(m,0x6d56dc,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d56d0;
}
// guest 0x6d56de
{
Step s(m,0x6d56de,6);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(t0,0xa15498u,32));
s.set_flag(516,((t0^0xa15498u^(t0-0xa15498u))>>4)&1);
s.set_flag(523,sborrow(t0,0xa15498u,32));
[[maybe_unused]] const Word t3=sub(t0,0xa15498u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x6d56e4
{
Step s(m,0x6d56e4,3);
s.put(0,1,s.flag(518));
s.retire();
}
// guest 0x6d56e7
{
Step s(m,0x6d56e7,1);
return s.ret(0);
}
}
Transfer fn_6d56f0(Machine& m,u32 pc){
switch(pc){
case 0x6d56f0:goto L6d56f0;
case 0x6d5701:goto L6d5701;
case 0x6d5717:goto L6d5717;
case 0x6d5739:goto L6d5739;
default: throw Fault{Stop::unknown_pc,pc};
}
L6d56f0:
// guest 0x6d56f0
{
Step s(m,0x6d56f0,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d56f1
{
Step s(m,0x6d56f1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x6d56f5
{
Step s(m,0x6d56f5,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d56f6
{
Step s(m,0x6d56f6,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d56fa
{
Step s(m,0x6d56fa,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d56fb
{
Step s(m,0x6d56fb,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d56fc
{
Step s(m,0x6d56fc,5);
return s.call(0x6d56f0,0x704fe0,0x6d5701);
}
L6d5701:
// guest 0x6d5701
{
Step s(m,0x6d5701,3);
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
// guest 0x6d5704
{
Step s(m,0x6d5704,2);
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
// guest 0x6d5706
{
Step s(m,0x6d5706,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d570e;
}
L6d5708:
// guest 0x6d5708
{
Step s(m,0x6d5708,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d5709
{
Step s(m,0x6d5709,3);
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
// guest 0x6d570c
{
Step s(m,0x6d570c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6d570d
{
Step s(m,0x6d570d,1);
return s.ret(0);
}
L6d570e:
// guest 0x6d570e
{
Step s(m,0x6d570e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d571e;
}
// guest 0x6d5710
{
Step s(m,0x6d5710,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d5711
{
Step s(m,0x6d5711,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d5712
{
Step s(m,0x6d5712,5);
return s.call(0x6d56f0,0x6f2a10,0x6d5717);
}
L6d5717:
// guest 0x6d5717
{
Step s(m,0x6d5717,3);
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
// guest 0x6d571a
{
Step s(m,0x6d571a,2);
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
// guest 0x6d571c
{
Step s(m,0x6d571c,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d5708;
}
L6d571e:
// guest 0x6d571e
{
Step s(m,0x6d571e,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d5721
{
Step s(m,0x6d5721,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d5722
{
Step s(m,0x6d5722,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x6d5725
{
Step s(m,0x6d5725,2);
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
// guest 0x6d5727
{
Step s(m,0x6d5727,2);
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
// guest 0x6d5729
{
Step s(m,0x6d5729,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d572a
{
Step s(m,0x6d572a,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6d574a;
}
// guest 0x6d572c
{
Step s(m,0x6d572c,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
s.put(28,4,t0);
s.retire();
}
// guest 0x6d572f
{
Step s(m,0x6d572f,1);
s.retire();
}
L6d5730:
// guest 0x6d5730
{
Step s(m,0x6d5730,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x6d5732
{
Step s(m,0x6d5732,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d5733
{
Step s(m,0x6d5733,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d5734
{
Step s(m,0x6d5734,5);
return s.call(0x6d56f0,0x6d56f0,0x6d5739);
}
L6d5739:
// guest 0x6d5739
{
Step s(m,0x6d5739,3);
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
// guest 0x6d573c
{
Step s(m,0x6d573c,2);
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
// guest 0x6d573e
{
Step s(m,0x6d573e,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d5751;
}
// guest 0x6d5740
{
Step s(m,0x6d5740,3);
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
// guest 0x6d5743
{
Step s(m,0x6d5743,3);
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
// guest 0x6d5746
{
Step s(m,0x6d5746,2);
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
// guest 0x6d5748
{
Step s(m,0x6d5748,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d5730;
}
L6d574a:
// guest 0x6d574a
{
Step s(m,0x6d574a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6d574b
{
Step s(m,0x6d574b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6d574c
{
Step s(m,0x6d574c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d574d
{
Step s(m,0x6d574d,2);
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
// guest 0x6d574f
{
Step s(m,0x6d574f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6d5750
{
Step s(m,0x6d5750,1);
return s.ret(0);
}
L6d5751:
// guest 0x6d5751
{
Step s(m,0x6d5751,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6d5752
{
Step s(m,0x6d5752,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6d5753
{
Step s(m,0x6d5753,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d5754
{
Step s(m,0x6d5754,3);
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
// guest 0x6d5757
{
Step s(m,0x6d5757,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6d5758
{
Step s(m,0x6d5758,1);
return s.ret(0);
}
}
Transfer fn_6d5db0(Machine& m,u32 pc){
switch(pc){
case 0x6d5db0:goto L6d5db0;
default: throw Fault{Stop::unknown_pc,pc};
}
L6d5db0:
// guest 0x6d5db0
{
Step s(m,0x6d5db0,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d5db3
{
Step s(m,0x6d5db3,2);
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
// guest 0x6d5db5
{
Step s(m,0x6d5db5,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d5db8
{
Step s(m,0x6d5db8,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d5db9
{
Step s(m,0x6d5db9,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6d5dbc
{
Step s(m,0x6d5dbc,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d5e12;
}
// guest 0x6d5dbe
{
Step s(m,0x6d5dbe,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,s.reg(4,4),32));
s.set_flag(516,((t2^s.reg(4,4)^(t2-s.reg(4,4)))>>4)&1);
s.set_flag(523,sborrow(t2,s.reg(4,4),32));
[[maybe_unused]] const Word t5=sub(t2,s.reg(4,4),32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x6d5dc1
{
Step s(m,0x6d5dc1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d5e12;
}
// guest 0x6d5dc3
{
Step s(m,0x6d5dc3,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x68u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d5dc6
{
Step s(m,0x6d5dc6,2);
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
// guest 0x6d5dc8
{
Step s(m,0x6d5dc8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d5de3;
}
// guest 0x6d5dca
{
Step s(m,0x6d5dca,4);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x68u,32);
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
// guest 0x6d5dce
{
Step s(m,0x6d5dce,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d5de3;
}
// guest 0x6d5dd0
{
Step s(m,0x6d5dd0,3);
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
// guest 0x6d5dd3
{
Step s(m,0x6d5dd3,2);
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
// guest 0x6d5dd5
{
Step s(m,0x6d5dd5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d5de3;
}
// guest 0x6d5dd7
{
Step s(m,0x6d5dd7,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
[[maybe_unused]] const Word t4=bit_and(t3,0x200u,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d5dde
{
Step s(m,0x6d5dde,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d5de3;
}
// guest 0x6d5de0
{
Step s(m,0x6d5de0,3);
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
L6d5de3:
// guest 0x6d5de3
{
Step s(m,0x6d5de3,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x90u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d5de9
{
Step s(m,0x6d5de9,2);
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
// guest 0x6d5deb
{
Step s(m,0x6d5deb,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d5e09;
}
// guest 0x6d5ded
{
Step s(m,0x6d5ded,7);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x90u,32);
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
// guest 0x6d5df4
{
Step s(m,0x6d5df4,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d5e09;
}
// guest 0x6d5df6
{
Step s(m,0x6d5df6,3);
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
// guest 0x6d5df9
{
Step s(m,0x6d5df9,2);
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
// guest 0x6d5dfb
{
Step s(m,0x6d5dfb,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d5e09;
}
// guest 0x6d5dfd
{
Step s(m,0x6d5dfd,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
[[maybe_unused]] const Word t4=bit_and(t3,0x200u,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d5e04
{
Step s(m,0x6d5e04,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d5e09;
}
// guest 0x6d5e06
{
Step s(m,0x6d5e06,3);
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
L6d5e09:
// guest 0x6d5e09
{
Step s(m,0x6d5e09,2);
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
// guest 0x6d5e0b
{
Step s(m,0x6d5e0b,2);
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
// guest 0x6d5e0d
{
Step s(m,0x6d5e0d,3);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
s.put(0,1,t0);
s.retire();
}
// guest 0x6d5e10
{
Step s(m,0x6d5e10,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6d5e11
{
Step s(m,0x6d5e11,1);
return s.ret(0);
}
L6d5e12:
// guest 0x6d5e12
{
Step s(m,0x6d5e12,2);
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
// guest 0x6d5e14
{
Step s(m,0x6d5e14,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d5e1f;
}
// guest 0x6d5e16
{
Step s(m,0x6d5e16,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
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
// guest 0x6d5e19
{
Step s(m,0x6d5e19,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d5e1f;
}
// guest 0x6d5e1b
{
Step s(m,0x6d5e1b,2);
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
// guest 0x6d5e1d
{
Step s(m,0x6d5e1d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6d5e1e
{
Step s(m,0x6d5e1e,1);
return s.ret(0);
}
L6d5e1f:
// guest 0x6d5e1f
{
Step s(m,0x6d5e1f,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x6d5e24
{
Step s(m,0x6d5e24,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6d5e25
{
Step s(m,0x6d5e25,1);
return s.ret(0);
}
}
Transfer fn_6d5e30(Machine& m,u32 pc){
switch(pc){
case 0x6d5e30:goto L6d5e30;
case 0x6d5e46:goto L6d5e46;
case 0x6d5e59:goto L6d5e59;
default: throw Fault{Stop::unknown_pc,pc};
}
L6d5e30:
// guest 0x6d5e30
{
Step s(m,0x6d5e30,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d5e31
{
Step s(m,0x6d5e31,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d5e32
{
Step s(m,0x6d5e32,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6d5e36
{
Step s(m,0x6d5e36,6);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x80u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d5e3c
{
Step s(m,0x6d5e3c,2);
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
// guest 0x6d5e3e
{
Step s(m,0x6d5e3e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d5e4d;
}
// guest 0x6d5e40
{
Step s(m,0x6d5e40,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d5e41
{
Step s(m,0x6d5e41,5);
return s.call(0x6d5e30,0x6d5e30,0x6d5e46);
}
L6d5e46:
// guest 0x6d5e46
{
Step s(m,0x6d5e46,3);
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
// guest 0x6d5e49
{
Step s(m,0x6d5e49,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x6d5e4b
{
Step s(m,0x6d5e4b,2);
s.retire();
goto L6d5e52;
}
L6d5e4d:
// guest 0x6d5e4d
{
Step s(m,0x6d5e4d,5);
s.put(24,4,0xa15498u);
s.retire();
}
L6d5e52:
// guest 0x6d5e52
{
Step s(m,0x6d5e52,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x6d5e54
{
Step s(m,0x6d5e54,5);
return s.call(0x6d5e30,0x6d5db0,0x6d5e59);
}
L6d5e59:
// guest 0x6d5e59
{
Step s(m,0x6d5e59,2);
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
// guest 0x6d5e5b
{
Step s(m,0x6d5e5b,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x6d5e5d
{
Step s(m,0x6d5e5d,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d5e61;
}
// guest 0x6d5e5f
{
Step s(m,0x6d5e5f,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
L6d5e61:
// guest 0x6d5e61
{
Step s(m,0x6d5e61,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6d5e62
{
Step s(m,0x6d5e62,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d5e63
{
Step s(m,0x6d5e63,1);
return s.ret(0);
}
}
Transfer fn_6d6060(Machine& m,u32 pc){
switch(pc){
case 0x6d6060:goto L6d6060;
case 0x6d60a0:goto L6d60a0;
default: throw Fault{Stop::unknown_pc,pc};
}
L6d6060:
// guest 0x6d6060
{
Step s(m,0x6d6060,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d6064
{
Step s(m,0x6d6064,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xacu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d606a
{
Step s(m,0x6d606a,2);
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
// guest 0x6d606c
{
Step s(m,0x6d606c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d606f;
}
// guest 0x6d606e
{
Step s(m,0x6d606e,1);
return s.ret(0);
}
L6d606f:
// guest 0x6d606f
{
Step s(m,0x6d606f,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d6070
{
Step s(m,0x6d6070,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x6d6073
{
Step s(m,0x6d6073,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d6074
{
Step s(m,0x6d6074,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d6075
{
Step s(m,0x6d6075,2);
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
// guest 0x6d6077
{
Step s(m,0x6d6077,2);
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
// guest 0x6d6079
{
Step s(m,0x6d6079,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d607a
{
Step s(m,0x6d607a,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6d60b1;
}
// guest 0x6d607c
{
Step s(m,0x6d607c,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x6d6080
{
Step s(m,0x6d6080,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
s.put(28,4,t0);
s.retire();
}
L6d6083:
// guest 0x6d6083
{
Step s(m,0x6d6083,2);
[[maybe_unused]] const Word t0=s.load(s.reg(28,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x6d6085
{
Step s(m,0x6d6085,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0xa1e968u,32));
s.set_flag(516,((t2^0xa1e968u^(t2-0xa1e968u))>>4)&1);
s.set_flag(523,sborrow(t2,0xa1e968u,32));
[[maybe_unused]] const Word t5=sub(t2,0xa1e968u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x6d608c
{
Step s(m,0x6d608c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d6093;
}
// guest 0x6d608e
{
Step s(m,0x6d608e,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d6091
{
Step s(m,0x6d6091,2);
s.retire();
goto L6d6099;
}
L6d6093:
// guest 0x6d6093
{
Step s(m,0x6d6093,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x84u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
L6d6099:
// guest 0x6d6099
{
Step s(m,0x6d6099,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d609a
{
Step s(m,0x6d609a,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d609b
{
Step s(m,0x6d609b,5);
return s.call(0x6d6060,0x6fbcc0,0x6d60a0);
}
L6d60a0:
// guest 0x6d60a0
{
Step s(m,0x6d60a0,3);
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
// guest 0x6d60a3
{
Step s(m,0x6d60a3,2);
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
// guest 0x6d60a5
{
Step s(m,0x6d60a5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d60b3;
}
// guest 0x6d60a7
{
Step s(m,0x6d60a7,3);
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
// guest 0x6d60aa
{
Step s(m,0x6d60aa,3);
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
// guest 0x6d60ad
{
Step s(m,0x6d60ad,2);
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
// guest 0x6d60af
{
Step s(m,0x6d60af,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d6083;
}
L6d60b1:
// guest 0x6d60b1
{
Step s(m,0x6d60b1,2);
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
L6d60b3:
// guest 0x6d60b3
{
Step s(m,0x6d60b3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6d60b4
{
Step s(m,0x6d60b4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d60b5
{
Step s(m,0x6d60b5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6d60b6
{
Step s(m,0x6d60b6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6d60b7
{
Step s(m,0x6d60b7,1);
return s.ret(0);
}
}
Transfer fn_6d6440(Machine& m,u32 pc){
switch(pc){
case 0x6d6440:goto L6d6440;
default: throw Fault{Stop::unknown_pc,pc};
}
L6d6440:
// guest 0x6d6440
{
Step s(m,0x6d6440,2);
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
// guest 0x6d6442
{
Step s(m,0x6d6442,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d6483;
}
// guest 0x6d6444
{
Step s(m,0x6d6444,2);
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
// guest 0x6d6446
{
Step s(m,0x6d6446,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d6480;
}
// guest 0x6d6448
{
Step s(m,0x6d6448,2);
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
// guest 0x6d644a
{
Step s(m,0x6d644a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d6480;
}
// guest 0x6d644c
{
Step s(m,0x6d644c,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d644f
{
Step s(m,0x6d644f,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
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
// guest 0x6d6452
{
Step s(m,0x6d6452,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d6480;
}
// guest 0x6d6454
{
Step s(m,0x6d6454,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d6457
{
Step s(m,0x6d6457,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x14u,32);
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
// guest 0x6d645a
{
Step s(m,0x6d645a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d6480;
}
// guest 0x6d645c
{
Step s(m,0x6d645c,6);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x90u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d6462
{
Step s(m,0x6d6462,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x90u,32);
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
// guest 0x6d6468
{
Step s(m,0x6d6468,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d6480;
}
// guest 0x6d646a
{
Step s(m,0x6d646a,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x68u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d646d
{
Step s(m,0x6d646d,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x68u,32);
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
// guest 0x6d6470
{
Step s(m,0x6d6470,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d6480;
}
// guest 0x6d6472
{
Step s(m,0x6d6472,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x54u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d6475
{
Step s(m,0x6d6475,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
s.put(4,4,bit_xor(s.reg(4,4),t3,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d6478
{
Step s(m,0x6d6478,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(4,4),0x4000u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d647e
{
Step s(m,0x6d647e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d6483;
}
L6d6480:
// guest 0x6d6480
{
Step s(m,0x6d6480,2);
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
// guest 0x6d6482
{
Step s(m,0x6d6482,1);
return s.ret(0);
}
L6d6483:
// guest 0x6d6483
{
Step s(m,0x6d6483,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x6d6488
{
Step s(m,0x6d6488,1);
return s.ret(0);
}
}
Transfer fn_6d6490(Machine& m,u32 pc){
switch(pc){
case 0x6d6490:goto L6d6490;
case 0x6d64a8:goto L6d64a8;
case 0x6d64b5:goto L6d64b5;
default: throw Fault{Stop::unknown_pc,pc};
}
L6d6490:
// guest 0x6d6490
{
Step s(m,0x6d6490,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d6491
{
Step s(m,0x6d6491,6);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x80u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d6497
{
Step s(m,0x6d6497,6);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x80u,32);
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
// guest 0x6d649d
{
Step s(m,0x6d649d,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d64ed;
}
// guest 0x6d649f
{
Step s(m,0x6d649f,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6d64a1
{
Step s(m,0x6d64a1,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x6d64a3
{
Step s(m,0x6d64a3,5);
return s.call(0x6d6490,0x6d6440,0x6d64a8);
}
L6d64a8:
// guest 0x6d64a8
{
Step s(m,0x6d64a8,2);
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
// guest 0x6d64aa
{
Step s(m,0x6d64aa,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d64c0;
}
// guest 0x6d64ac
{
Step s(m,0x6d64ac,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6d64ae
{
Step s(m,0x6d64ae,2);
s.put(4,4,s.reg(12,4));
s.retire();
}
// guest 0x6d64b0
{
Step s(m,0x6d64b0,5);
return s.call(0x6d6490,0x6d6440,0x6d64b5);
}
L6d64b5:
// guest 0x6d64b5
{
Step s(m,0x6d64b5,2);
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
// guest 0x6d64b7
{
Step s(m,0x6d64b7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d64c0;
}
L6d64b9:
// guest 0x6d64b9
{
Step s(m,0x6d64b9,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x6d64be
{
Step s(m,0x6d64be,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d64bf
{
Step s(m,0x6d64bf,1);
return s.ret(0);
}
L6d64c0:
// guest 0x6d64c0
{
Step s(m,0x6d64c0,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d64c3
{
Step s(m,0x6d64c3,6);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x90u,32);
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
// guest 0x6d64c9
{
Step s(m,0x6d64c9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d64d6;
}
// guest 0x6d64cb
{
Step s(m,0x6d64cb,6);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x90u,32);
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
// guest 0x6d64d1
{
Step s(m,0x6d64d1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d64d6;
}
// guest 0x6d64d3
{
Step s(m,0x6d64d3,3);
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
L6d64d6:
// guest 0x6d64d6
{
Step s(m,0x6d64d6,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x68u,32);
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
// guest 0x6d64d9
{
Step s(m,0x6d64d9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d64e3;
}
// guest 0x6d64db
{
Step s(m,0x6d64db,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x68u,32);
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
// guest 0x6d64de
{
Step s(m,0x6d64de,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d64e3;
}
// guest 0x6d64e0
{
Step s(m,0x6d64e0,3);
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
L6d64e3:
// guest 0x6d64e3
{
Step s(m,0x6d64e3,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x10u,32);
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
// guest 0x6d64e6
{
Step s(m,0x6d64e6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d64ed;
}
// guest 0x6d64e8
{
Step s(m,0x6d64e8,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x10u,32);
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
// guest 0x6d64eb
{
Step s(m,0x6d64eb,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d64b9;
}
L6d64ed:
// guest 0x6d64ed
{
Step s(m,0x6d64ed,2);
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
// guest 0x6d64ef
{
Step s(m,0x6d64ef,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d64f0
{
Step s(m,0x6d64f0,1);
return s.ret(0);
}
}
Transfer fn_6d6500(Machine& m,u32 pc){
switch(pc){
case 0x6d6500:goto L6d6500;
case 0x6d65cf:goto L6d65cf;
case 0x6d65f0:goto L6d65f0;
case 0x6d6620:goto L6d6620;
default: throw Fault{Stop::unknown_pc,pc};
}
L6d6500:
// guest 0x6d6500
{
Step s(m,0x6d6500,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d6503
{
Step s(m,0x6d6503,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d6504
{
Step s(m,0x6d6504,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x6d6508
{
Step s(m,0x6d6508,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x18u,32);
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
// guest 0x6d650b
{
Step s(m,0x6d650b,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d6602;
}
// guest 0x6d6511
{
Step s(m,0x6d6511,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xa0u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d6517
{
Step s(m,0x6d6517,6);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0xa0u,32);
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
// guest 0x6d651d
{
Step s(m,0x6d651d,6);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d6602;
}
// guest 0x6d6523
{
Step s(m,0x6d6523,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d6524
{
Step s(m,0x6d6524,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d6525
{
Step s(m,0x6d6525,2);
s.put(28,4,s.reg(24,4));
s.retire();
}
// guest 0x6d6527
{
Step s(m,0x6d6527,2);
s.put(12,4,s.reg(20,4));
s.retire();
}
// guest 0x6d6529
{
Step s(m,0x6d6529,7);
s.put(16,4,s.reg(16,4));
s.retire();
}
L6d6530:
// guest 0x6d6530
{
Step s(m,0x6d6530,6);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x80u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d6536
{
Step s(m,0x6d6536,2);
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
// guest 0x6d6538
{
Step s(m,0x6d6538,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d6572;
}
// guest 0x6d653a
{
Step s(m,0x6d653a,2);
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
// guest 0x6d653c
{
Step s(m,0x6d653c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d6576;
}
// guest 0x6d653e
{
Step s(m,0x6d653e,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d6541
{
Step s(m,0x6d6541,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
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
// guest 0x6d6544
{
Step s(m,0x6d6544,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d6576;
}
// guest 0x6d6546
{
Step s(m,0x6d6546,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d6549
{
Step s(m,0x6d6549,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x14u,32);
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
// guest 0x6d654c
{
Step s(m,0x6d654c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d6576;
}
// guest 0x6d654e
{
Step s(m,0x6d654e,6);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x90u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d6554
{
Step s(m,0x6d6554,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x90u,32);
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
// guest 0x6d655a
{
Step s(m,0x6d655a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d6576;
}
// guest 0x6d655c
{
Step s(m,0x6d655c,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x68u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d655f
{
Step s(m,0x6d655f,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x68u,32);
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
// guest 0x6d6562
{
Step s(m,0x6d6562,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d6576;
}
// guest 0x6d6564
{
Step s(m,0x6d6564,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d6567
{
Step s(m,0x6d6567,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x54u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
s.put(8,4,bit_xor(s.reg(8,4),t3,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d656a
{
Step s(m,0x6d656a,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(8,4),0x4000u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d6570
{
Step s(m,0x6d6570,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d6576;
}
L6d6572:
// guest 0x6d6572
{
Step s(m,0x6d6572,2);
s.put(28,4,s.reg(0,4));
s.retire();
}
// guest 0x6d6574
{
Step s(m,0x6d6574,2);
s.retire();
goto L6d6530;
}
L6d6576:
// guest 0x6d6576
{
Step s(m,0x6d6576,6);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x80u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d657c
{
Step s(m,0x6d657c,2);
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
// guest 0x6d657e
{
Step s(m,0x6d657e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d65b8;
}
// guest 0x6d6580
{
Step s(m,0x6d6580,2);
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
// guest 0x6d6582
{
Step s(m,0x6d6582,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d65bc;
}
// guest 0x6d6584
{
Step s(m,0x6d6584,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d6587
{
Step s(m,0x6d6587,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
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
// guest 0x6d658a
{
Step s(m,0x6d658a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d65bc;
}
// guest 0x6d658c
{
Step s(m,0x6d658c,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d658f
{
Step s(m,0x6d658f,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x14u,32);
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
// guest 0x6d6592
{
Step s(m,0x6d6592,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d65bc;
}
// guest 0x6d6594
{
Step s(m,0x6d6594,6);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x90u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d659a
{
Step s(m,0x6d659a,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x90u,32);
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
// guest 0x6d65a0
{
Step s(m,0x6d65a0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d65bc;
}
// guest 0x6d65a2
{
Step s(m,0x6d65a2,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x68u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d65a5
{
Step s(m,0x6d65a5,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x68u,32);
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
// guest 0x6d65a8
{
Step s(m,0x6d65a8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d65bc;
}
// guest 0x6d65aa
{
Step s(m,0x6d65aa,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d65ad
{
Step s(m,0x6d65ad,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x54u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
s.put(4,4,bit_xor(s.reg(4,4),t3,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d65b0
{
Step s(m,0x6d65b0,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(4,4),0x4000u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d65b6
{
Step s(m,0x6d65b6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d65bc;
}
L6d65b8:
// guest 0x6d65b8
{
Step s(m,0x6d65b8,2);
s.put(12,4,s.reg(0,4));
s.retire();
}
// guest 0x6d65ba
{
Step s(m,0x6d65ba,2);
s.retire();
goto L6d6576;
}
L6d65bc:
// guest 0x6d65bc
{
Step s(m,0x6d65bc,2);
[[maybe_unused]] const Word t0=s.reg(12,4);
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
// guest 0x6d65be
{
Step s(m,0x6d65be,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d65f9;
}
// guest 0x6d65c0
{
Step s(m,0x6d65c0,6);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x80u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d65c6
{
Step s(m,0x6d65c6,2);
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
// guest 0x6d65c8
{
Step s(m,0x6d65c8,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d65d3;
}
// guest 0x6d65ca
{
Step s(m,0x6d65ca,5);
return s.call(0x6d6500,0x6d6490,0x6d65cf);
}
L6d65cf:
// guest 0x6d65cf
{
Step s(m,0x6d65cf,2);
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
// guest 0x6d65d1
{
Step s(m,0x6d65d1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d65f9;
}
L6d65d3:
// guest 0x6d65d3
{
Step s(m,0x6d65d3,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d65d6
{
Step s(m,0x6d65d6,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d65d9
{
Step s(m,0x6d65d9,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d65dd
{
Step s(m,0x6d65dd,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d65de
{
Step s(m,0x6d65de,5);
s.put(0,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x6d65e3
{
Step s(m,0x6d65e3,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d65e4
{
Step s(m,0x6d65e4,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d65e5
{
Step s(m,0x6d65e5,5);
[[maybe_unused]] const Word t0=0x8d0f8cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d65ea
{
Step s(m,0x6d65ea,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d65eb
{
Step s(m,0x6d65eb,5);
return s.call(0x6d6500,0x6e15d0,0x6d65f0);
}
L6d65f0:
// guest 0x6d65f0
{
Step s(m,0x6d65f0,3);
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
// guest 0x6d65f3
{
Step s(m,0x6d65f3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6d65f4
{
Step s(m,0x6d65f4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6d65f5
{
Step s(m,0x6d65f5,2);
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
// guest 0x6d65f7
{
Step s(m,0x6d65f7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6d65f8
{
Step s(m,0x6d65f8,1);
return s.ret(0);
}
L6d65f9:
// guest 0x6d65f9
{
Step s(m,0x6d65f9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6d65fa
{
Step s(m,0x6d65fa,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6d65fb
{
Step s(m,0x6d65fb,5);
s.put(0,4,0x1u);
s.retire();
}
// guest 0x6d6600
{
Step s(m,0x6d6600,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6d6601
{
Step s(m,0x6d6601,1);
return s.ret(0);
}
L6d6602:
// guest 0x6d6602
{
Step s(m,0x6d6602,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d6605
{
Step s(m,0x6d6605,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d6608
{
Step s(m,0x6d6608,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d660c
{
Step s(m,0x6d660c,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d660d
{
Step s(m,0x6d660d,6);
s.put(4,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x6d6613
{
Step s(m,0x6d6613,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d6614
{
Step s(m,0x6d6614,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d6615
{
Step s(m,0x6d6615,5);
[[maybe_unused]] const Word t0=0x8d0f58u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d661a
{
Step s(m,0x6d661a,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d661b
{
Step s(m,0x6d661b,5);
return s.call(0x6d6500,0x6e15d0,0x6d6620);
}
L6d6620:
// guest 0x6d6620
{
Step s(m,0x6d6620,3);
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
// guest 0x6d6623
{
Step s(m,0x6d6623,2);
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
// guest 0x6d6625
{
Step s(m,0x6d6625,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6d6626
{
Step s(m,0x6d6626,1);
return s.ret(0);
}
}
Transfer fn_6d6700(Machine& m,u32 pc){
switch(pc){
case 0x6d6700:goto L6d6700;
case 0x6d6713:goto L6d6713;
case 0x6d6726:goto L6d6726;
default: throw Fault{Stop::unknown_pc,pc};
}
L6d6700:
// guest 0x6d6700
{
Step s(m,0x6d6700,5);
s.put(0,4,s.load(0xa6c464u,4));
s.retire();
}
// guest 0x6d6705
{
Step s(m,0x6d6705,2);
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
// guest 0x6d6707
{
Step s(m,0x6d6707,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d6720;
}
// guest 0x6d6709
{
Step s(m,0x6d6709,5);
[[maybe_unused]] const Word t0=0x8d104cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d670e
{
Step s(m,0x6d670e,5);
return s.call(0x6d6700,0x6f1a70,0x6d6713);
}
L6d6713:
// guest 0x6d6713
{
Step s(m,0x6d6713,3);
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
// guest 0x6d6716
{
Step s(m,0x6d6716,2);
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
// guest 0x6d6718
{
Step s(m,0x6d6718,5);
s.store(0xa6c464u,4,s.reg(0,4));
s.retire();
}
// guest 0x6d671d
{
Step s(m,0x6d671d,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d6720;
}
// guest 0x6d671f
{
Step s(m,0x6d671f,1);
return s.ret(0);
}
L6d6720:
// guest 0x6d6720
{
Step s(m,0x6d6720,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d6721
{
Step s(m,0x6d6721,5);
return s.call(0x6d6700,0x6f9120,0x6d6726);
}
L6d6726:
// guest 0x6d6726
{
Step s(m,0x6d6726,3);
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
// guest 0x6d6729
{
Step s(m,0x6d6729,1);
return s.ret(0);
}
}
Transfer fn_6d7080(Machine& m,u32 pc){
switch(pc){
case 0x6d7080:goto L6d7080;
default: throw Fault{Stop::unknown_pc,pc};
}
L6d7080:
// guest 0x6d7080
{
Step s(m,0x6d7080,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x50u,32);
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
// guest 0x6d7084
{
Step s(m,0x6d7084,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d7085
{
Step s(m,0x6d7085,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d709f;
}
// guest 0x6d7087
{
Step s(m,0x6d7087,4);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x50u,32);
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
// guest 0x6d708b
{
Step s(m,0x6d708b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d709f;
}
// guest 0x6d708d
{
Step s(m,0x6d708d,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
[[maybe_unused]] const Word t4=bit_and(t3,0xfffffffeu,32);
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
// guest 0x6d7091
{
Step s(m,0x6d7091,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x54u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7094
{
Step s(m,0x6d7094,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7097
{
Step s(m,0x6d7097,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(24,4,bit_and(s.reg(24,4),0x1u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d709a
{
Step s(m,0x6d709a,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(24,4,bit_or(s.reg(24,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d709c
{
Step s(m,0x6d709c,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
L6d709f:
// guest 0x6d709f
{
Step s(m,0x6d709f,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d70a0
{
Step s(m,0x6d70a0,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x6d70a3
{
Step s(m,0x6d70a3,2);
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
// guest 0x6d70a5
{
Step s(m,0x6d70a5,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d70a6
{
Step s(m,0x6d70a6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d70bf;
}
// guest 0x6d70a8
{
Step s(m,0x6d70a8,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x34u,32);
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
// guest 0x6d70ab
{
Step s(m,0x6d70ab,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d70bf;
}
// guest 0x6d70ad
{
Step s(m,0x6d70ad,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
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
// guest 0x6d70b1
{
Step s(m,0x6d70b1,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x54u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d70b4
{
Step s(m,0x6d70b4,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d70b7
{
Step s(m,0x6d70b7,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(24,4,bit_and(s.reg(24,4),0x2u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d70ba
{
Step s(m,0x6d70ba,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(24,4,bit_or(s.reg(24,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d70bc
{
Step s(m,0x6d70bc,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
L6d70bf:
// guest 0x6d70bf
{
Step s(m,0x6d70bf,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d70c2
{
Step s(m,0x6d70c2,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x54u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d70c5
{
Step s(m,0x6d70c5,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(8,4,bit_xor(s.reg(8,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d70c7
{
Step s(m,0x6d70c7,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(8,1),0x8u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d70ca
{
Step s(m,0x6d70ca,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d70fc;
}
// guest 0x6d70cc
{
Step s(m,0x6d70cc,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6d70cf
{
Step s(m,0x6d70cf,2);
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
// guest 0x6d70d1
{
Step s(m,0x6d70d1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d70d8;
}
// guest 0x6d70d3
{
Step s(m,0x6d70d3,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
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
// guest 0x6d70d6
{
Step s(m,0x6d70d6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d70e1;
}
L6d70d8:
// guest 0x6d70d8
{
Step s(m,0x6d70d8,2);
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
// guest 0x6d70da
{
Step s(m,0x6d70da,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d70fc;
}
// guest 0x6d70dc
{
Step s(m,0x6d70dc,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x34u,32);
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
// guest 0x6d70df
{
Step s(m,0x6d70df,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d70fc;
}
L6d70e1:
// guest 0x6d70e1
{
Step s(m,0x6d70e1,2);
s.put(8,4,s.reg(24,4));
s.retire();
}
// guest 0x6d70e3
{
Step s(m,0x6d70e3,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(8,4,bit_and(s.reg(8,4),0xfffffff7u,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d70e6
{
Step s(m,0x6d70e6,2);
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
// guest 0x6d70e8
{
Step s(m,0x6d70e8,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6d70eb
{
Step s(m,0x6d70eb,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d70fc;
}
// guest 0x6d70ed
{
Step s(m,0x6d70ed,2);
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
// guest 0x6d70ef
{
Step s(m,0x6d70ef,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d70fc;
}
// guest 0x6d70f1
{
Step s(m,0x6d70f1,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x54u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d70f4
{
Step s(m,0x6d70f4,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(24,4,bit_and(s.reg(24,4),0x8u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d70f7
{
Step s(m,0x6d70f7,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(24,4,bit_or(s.reg(24,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d70f9
{
Step s(m,0x6d70f9,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
L6d70fc:
// guest 0x6d70fc
{
Step s(m,0x6d70fc,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x30u,32);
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
// guest 0x6d7100
{
Step s(m,0x6d7100,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d711a;
}
// guest 0x6d7102
{
Step s(m,0x6d7102,4);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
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
// guest 0x6d7106
{
Step s(m,0x6d7106,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d711a;
}
// guest 0x6d7108
{
Step s(m,0x6d7108,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
[[maybe_unused]] const Word t4=bit_and(t3,0xffffffefu,32);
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
// guest 0x6d710c
{
Step s(m,0x6d710c,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x54u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d710f
{
Step s(m,0x6d710f,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7112
{
Step s(m,0x6d7112,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(24,4,bit_and(s.reg(24,4),0x10u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d7115
{
Step s(m,0x6d7115,2);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(24,4,bit_or(s.reg(24,4),s.reg(8,4),32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d7117
{
Step s(m,0x6d7117,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
L6d711a:
// guest 0x6d711a
{
Step s(m,0x6d711a,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d711d
{
Step s(m,0x6d711d,2);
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
// guest 0x6d711f
{
Step s(m,0x6d711f,2);
s.put(28,4,s.reg(8,4));
s.retire();
}
// guest 0x6d7121
{
Step s(m,0x6d7121,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7126;
}
// guest 0x6d7123
{
Step s(m,0x6d7123,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
L6d7126:
// guest 0x6d7126
{
Step s(m,0x6d7126,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7129
{
Step s(m,0x6d7129,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(8,4),0x4000u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d712f
{
Step s(m,0x6d712f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7160;
}
// guest 0x6d7131
{
Step s(m,0x6d7131,7);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x54u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
[[maybe_unused]] const Word t4=bit_and(t3,0x4000u,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d7138
{
Step s(m,0x6d7138,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7160;
}
// guest 0x6d713a
{
Step s(m,0x6d713a,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(8,1),0x20u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d713d
{
Step s(m,0x6d713d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7160;
}
// guest 0x6d713f
{
Step s(m,0x6d713f,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x5cu,32);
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
// guest 0x6d7143
{
Step s(m,0x6d7143,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7160;
}
// guest 0x6d7145
{
Step s(m,0x6d7145,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x60u,32);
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
// guest 0x6d7149
{
Step s(m,0x6d7149,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7160;
}
// guest 0x6d714b
{
Step s(m,0x6d714b,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(8,4,bit_or(s.reg(8,4),0x4000u,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d7151
{
Step s(m,0x6d7151,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6d7154
{
Step s(m,0x6d7154,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x5cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7157
{
Step s(m,0x6d7157,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x5cu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6d715a
{
Step s(m,0x6d715a,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x60u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d715d
{
Step s(m,0x6d715d,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x60u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
L6d7160:
// guest 0x6d7160
{
Step s(m,0x6d7160,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7163
{
Step s(m,0x6d7163,2);
s.put(8,4,s.reg(24,4));
s.retire();
}
// guest 0x6d7165
{
Step s(m,0x6d7165,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x54u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
s.put(8,4,bit_and(s.reg(8,4),t3,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d7168
{
Step s(m,0x6d7168,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(8,4),0x100u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d716e
{
Step s(m,0x6d716e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7195;
}
// guest 0x6d7170
{
Step s(m,0x6d7170,6);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(t0,0xa15498u,32));
s.set_flag(516,((t0^0xa15498u^(t0-0xa15498u))>>4)&1);
s.set_flag(523,sborrow(t0,0xa15498u,32));
[[maybe_unused]] const Word t3=sub(t0,0xa15498u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x6d7176
{
Step s(m,0x6d7176,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7180;
}
// guest 0x6d7178
{
Step s(m,0x6d7178,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(24,4),0x200u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d717e
{
Step s(m,0x6d717e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7195;
}
L6d7180:
// guest 0x6d7180
{
Step s(m,0x6d7180,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x9cu,32);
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
// guest 0x6d7187
{
Step s(m,0x6d7187,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7195;
}
// guest 0x6d7189
{
Step s(m,0x6d7189,6);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x9cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d718f
{
Step s(m,0x6d718f,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x9cu,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
L6d7195:
// guest 0x6d7195
{
Step s(m,0x6d7195,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x14u,32);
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
// guest 0x6d7199
{
Step s(m,0x6d7199,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(28,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6d719c
{
Step s(m,0x6d719c,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6d719d
{
Step s(m,0x6d719d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6d719e
{
Step s(m,0x6d719e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d71a6;
}
// guest 0x6d71a0
{
Step s(m,0x6d71a0,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d71a3
{
Step s(m,0x6d71a3,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x14u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
L6d71a6:
// guest 0x6d71a6
{
Step s(m,0x6d71a6,2);
s.put(8,4,s.reg(24,4));
s.retire();
}
// guest 0x6d71a8
{
Step s(m,0x6d71a8,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x54u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
s.put(8,4,bit_and(s.reg(8,4),t3,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d71ab
{
Step s(m,0x6d71ab,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(8,1),0x40u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d71ae
{
Step s(m,0x6d71ae,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d71bc;
}
// guest 0x6d71b0
{
Step s(m,0x6d71b0,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x68u,32);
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
// guest 0x6d71b4
{
Step s(m,0x6d71b4,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d71bc;
}
// guest 0x6d71b6
{
Step s(m,0x6d71b6,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x68u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d71b9
{
Step s(m,0x6d71b9,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x68u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
L6d71bc:
// guest 0x6d71bc
{
Step s(m,0x6d71bc,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x54u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
s.put(24,4,bit_and(s.reg(24,4),t3,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d71bf
{
Step s(m,0x6d71bf,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(24,4),0x100u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d71c5
{
Step s(m,0x6d71c5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d71c6
{
Step s(m,0x6d71c6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d71dd;
}
// guest 0x6d71c8
{
Step s(m,0x6d71c8,7);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x90u,32);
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
// guest 0x6d71cf
{
Step s(m,0x6d71cf,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d71dd;
}
// guest 0x6d71d1
{
Step s(m,0x6d71d1,6);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x90u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d71d7
{
Step s(m,0x6d71d7,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x90u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d71dd:
// guest 0x6d71dd
{
Step s(m,0x6d71dd,1);
return s.ret(0);
}
}
Transfer fn_6d71e0(Machine& m,u32 pc){
switch(pc){
case 0x6d71e0:goto L6d71e0;
default: throw Fault{Stop::unknown_pc,pc};
}
L6d71e0:
// guest 0x6d71e0
{
Step s(m,0x6d71e0,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d71e1
{
Step s(m,0x6d71e1,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d71e2
{
Step s(m,0x6d71e2,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(20,4,t1);
s.retire();
}
// guest 0x6d71e6
{
Step s(m,0x6d71e6,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d71e7
{
Step s(m,0x6d71e7,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d71ea
{
Step s(m,0x6d71ea,2);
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
// guest 0x6d71ec
{
Step s(m,0x6d71ec,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7796;
}
// guest 0x6d71f2
{
Step s(m,0x6d71f2,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d71f5
{
Step s(m,0x6d71f5,2);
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
// guest 0x6d71f7
{
Step s(m,0x6d71f7,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7796;
}
// guest 0x6d71fd
{
Step s(m,0x6d71fd,6);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x80u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7203
{
Step s(m,0x6d7203,4);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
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
// guest 0x6d7207
{
Step s(m,0x6d7207,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d720b;
}
// guest 0x6d7209
{
Step s(m,0x6d7209,2);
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
L6d720b:
// guest 0x6d720b
{
Step s(m,0x6d720b,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0x0u,32));
s.set_flag(516,((t1^0x0u^(t1-0x0u))>>4)&1);
s.set_flag(523,sborrow(t1,0x0u,32));
[[maybe_unused]] const Word t4=sub(t1,0x0u,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x6d720e
{
Step s(m,0x6d720e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7223;
}
// guest 0x6d7210
{
Step s(m,0x6d7210,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x6d7212
{
Step s(m,0x6d7212,2);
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
// guest 0x6d7214
{
Step s(m,0x6d7214,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7223;
}
// guest 0x6d7216
{
Step s(m,0x6d7216,2);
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
// guest 0x6d7218
{
Step s(m,0x6d7218,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7221;
}
// guest 0x6d721a
{
Step s(m,0x6d721a,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x6d721d
{
Step s(m,0x6d721d,2);
[[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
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
// guest 0x6d721f
{
Step s(m,0x6d721f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7223;
}
L6d7221:
// guest 0x6d7221
{
Step s(m,0x6d7221,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(24,4),4,t0);
s.retire();
}
L6d7223:
// guest 0x6d7223
{
Step s(m,0x6d7223,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7226
{
Step s(m,0x6d7226,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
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
// guest 0x6d722a
{
Step s(m,0x6d722a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7245;
}
// guest 0x6d722c
{
Step s(m,0x6d722c,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d722f
{
Step s(m,0x6d722f,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7232
{
Step s(m,0x6d7232,2);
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
// guest 0x6d7234
{
Step s(m,0x6d7234,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7245;
}
// guest 0x6d7236
{
Step s(m,0x6d7236,2);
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
// guest 0x6d7238
{
Step s(m,0x6d7238,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7242;
}
// guest 0x6d723a
{
Step s(m,0x6d723a,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d723d
{
Step s(m,0x6d723d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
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
// guest 0x6d7240
{
Step s(m,0x6d7240,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7245;
}
L6d7242:
// guest 0x6d7242
{
Step s(m,0x6d7242,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7245:
// guest 0x6d7245
{
Step s(m,0x6d7245,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7248
{
Step s(m,0x6d7248,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x8u,32);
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
// guest 0x6d724c
{
Step s(m,0x6d724c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7267;
}
// guest 0x6d724e
{
Step s(m,0x6d724e,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7251
{
Step s(m,0x6d7251,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7254
{
Step s(m,0x6d7254,2);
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
// guest 0x6d7256
{
Step s(m,0x6d7256,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7267;
}
// guest 0x6d7258
{
Step s(m,0x6d7258,2);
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
// guest 0x6d725a
{
Step s(m,0x6d725a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7264;
}
// guest 0x6d725c
{
Step s(m,0x6d725c,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d725f
{
Step s(m,0x6d725f,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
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
// guest 0x6d7262
{
Step s(m,0x6d7262,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7267;
}
L6d7264:
// guest 0x6d7264
{
Step s(m,0x6d7264,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7267:
// guest 0x6d7267
{
Step s(m,0x6d7267,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d726a
{
Step s(m,0x6d726a,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0xcu,32);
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
// guest 0x6d726e
{
Step s(m,0x6d726e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7289;
}
// guest 0x6d7270
{
Step s(m,0x6d7270,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7273
{
Step s(m,0x6d7273,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7276
{
Step s(m,0x6d7276,2);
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
// guest 0x6d7278
{
Step s(m,0x6d7278,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7289;
}
// guest 0x6d727a
{
Step s(m,0x6d727a,2);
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
// guest 0x6d727c
{
Step s(m,0x6d727c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7286;
}
// guest 0x6d727e
{
Step s(m,0x6d727e,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7281
{
Step s(m,0x6d7281,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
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
// guest 0x6d7284
{
Step s(m,0x6d7284,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7289;
}
L6d7286:
// guest 0x6d7286
{
Step s(m,0x6d7286,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7289:
// guest 0x6d7289
{
Step s(m,0x6d7289,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d728c
{
Step s(m,0x6d728c,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x10u,32);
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
// guest 0x6d7290
{
Step s(m,0x6d7290,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d72ab;
}
// guest 0x6d7292
{
Step s(m,0x6d7292,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7295
{
Step s(m,0x6d7295,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7298
{
Step s(m,0x6d7298,2);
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
// guest 0x6d729a
{
Step s(m,0x6d729a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d72ab;
}
// guest 0x6d729c
{
Step s(m,0x6d729c,2);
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
// guest 0x6d729e
{
Step s(m,0x6d729e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d72a8;
}
// guest 0x6d72a0
{
Step s(m,0x6d72a0,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d72a3
{
Step s(m,0x6d72a3,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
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
// guest 0x6d72a6
{
Step s(m,0x6d72a6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d72ab;
}
L6d72a8:
// guest 0x6d72a8
{
Step s(m,0x6d72a8,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d72ab:
// guest 0x6d72ab
{
Step s(m,0x6d72ab,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d72ae
{
Step s(m,0x6d72ae,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x14u,32);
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
// guest 0x6d72b2
{
Step s(m,0x6d72b2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d72cd;
}
// guest 0x6d72b4
{
Step s(m,0x6d72b4,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d72b7
{
Step s(m,0x6d72b7,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d72ba
{
Step s(m,0x6d72ba,2);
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
// guest 0x6d72bc
{
Step s(m,0x6d72bc,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d72cd;
}
// guest 0x6d72be
{
Step s(m,0x6d72be,2);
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
// guest 0x6d72c0
{
Step s(m,0x6d72c0,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d72ca;
}
// guest 0x6d72c2
{
Step s(m,0x6d72c2,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d72c5
{
Step s(m,0x6d72c5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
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
// guest 0x6d72c8
{
Step s(m,0x6d72c8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d72cd;
}
L6d72ca:
// guest 0x6d72ca
{
Step s(m,0x6d72ca,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x14u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d72cd:
// guest 0x6d72cd
{
Step s(m,0x6d72cd,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d72d0
{
Step s(m,0x6d72d0,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x18u,32);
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
// guest 0x6d72d4
{
Step s(m,0x6d72d4,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d72ef;
}
// guest 0x6d72d6
{
Step s(m,0x6d72d6,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d72d9
{
Step s(m,0x6d72d9,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d72dc
{
Step s(m,0x6d72dc,2);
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
// guest 0x6d72de
{
Step s(m,0x6d72de,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d72ef;
}
// guest 0x6d72e0
{
Step s(m,0x6d72e0,2);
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
// guest 0x6d72e2
{
Step s(m,0x6d72e2,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d72ec;
}
// guest 0x6d72e4
{
Step s(m,0x6d72e4,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d72e7
{
Step s(m,0x6d72e7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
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
// guest 0x6d72ea
{
Step s(m,0x6d72ea,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d72ef;
}
L6d72ec:
// guest 0x6d72ec
{
Step s(m,0x6d72ec,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x18u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d72ef:
// guest 0x6d72ef
{
Step s(m,0x6d72ef,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d72f2
{
Step s(m,0x6d72f2,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x1cu,32);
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
// guest 0x6d72f6
{
Step s(m,0x6d72f6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7311;
}
// guest 0x6d72f8
{
Step s(m,0x6d72f8,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d72fb
{
Step s(m,0x6d72fb,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d72fe
{
Step s(m,0x6d72fe,2);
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
// guest 0x6d7300
{
Step s(m,0x6d7300,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7311;
}
// guest 0x6d7302
{
Step s(m,0x6d7302,2);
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
// guest 0x6d7304
{
Step s(m,0x6d7304,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d730e;
}
// guest 0x6d7306
{
Step s(m,0x6d7306,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7309
{
Step s(m,0x6d7309,3);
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
// guest 0x6d730c
{
Step s(m,0x6d730c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7311;
}
L6d730e:
// guest 0x6d730e
{
Step s(m,0x6d730e,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7311:
// guest 0x6d7311
{
Step s(m,0x6d7311,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7314
{
Step s(m,0x6d7314,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x20u,32);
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
// guest 0x6d7318
{
Step s(m,0x6d7318,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7333;
}
// guest 0x6d731a
{
Step s(m,0x6d731a,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d731d
{
Step s(m,0x6d731d,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7320
{
Step s(m,0x6d7320,2);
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
// guest 0x6d7322
{
Step s(m,0x6d7322,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7333;
}
// guest 0x6d7324
{
Step s(m,0x6d7324,2);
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
// guest 0x6d7326
{
Step s(m,0x6d7326,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7330;
}
// guest 0x6d7328
{
Step s(m,0x6d7328,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d732b
{
Step s(m,0x6d732b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x20u,32);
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
// guest 0x6d732e
{
Step s(m,0x6d732e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7333;
}
L6d7330:
// guest 0x6d7330
{
Step s(m,0x6d7330,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x20u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7333:
// guest 0x6d7333
{
Step s(m,0x6d7333,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7336
{
Step s(m,0x6d7336,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x24u,32);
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
// guest 0x6d733a
{
Step s(m,0x6d733a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7355;
}
// guest 0x6d733c
{
Step s(m,0x6d733c,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d733f
{
Step s(m,0x6d733f,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x24u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7342
{
Step s(m,0x6d7342,2);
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
// guest 0x6d7344
{
Step s(m,0x6d7344,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7355;
}
// guest 0x6d7346
{
Step s(m,0x6d7346,2);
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
// guest 0x6d7348
{
Step s(m,0x6d7348,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7352;
}
// guest 0x6d734a
{
Step s(m,0x6d734a,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d734d
{
Step s(m,0x6d734d,3);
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
// guest 0x6d7350
{
Step s(m,0x6d7350,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7355;
}
L6d7352:
// guest 0x6d7352
{
Step s(m,0x6d7352,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x24u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7355:
// guest 0x6d7355
{
Step s(m,0x6d7355,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7358
{
Step s(m,0x6d7358,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x28u,32);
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
// guest 0x6d735c
{
Step s(m,0x6d735c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7377;
}
// guest 0x6d735e
{
Step s(m,0x6d735e,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7361
{
Step s(m,0x6d7361,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x28u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7364
{
Step s(m,0x6d7364,2);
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
// guest 0x6d7366
{
Step s(m,0x6d7366,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7377;
}
// guest 0x6d7368
{
Step s(m,0x6d7368,2);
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
// guest 0x6d736a
{
Step s(m,0x6d736a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7374;
}
// guest 0x6d736c
{
Step s(m,0x6d736c,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d736f
{
Step s(m,0x6d736f,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x28u,32);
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
// guest 0x6d7372
{
Step s(m,0x6d7372,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7377;
}
L6d7374:
// guest 0x6d7374
{
Step s(m,0x6d7374,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x28u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7377:
// guest 0x6d7377
{
Step s(m,0x6d7377,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d737a
{
Step s(m,0x6d737a,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x2cu,32);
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
// guest 0x6d737e
{
Step s(m,0x6d737e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7399;
}
// guest 0x6d7380
{
Step s(m,0x6d7380,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7383
{
Step s(m,0x6d7383,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x2cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7386
{
Step s(m,0x6d7386,2);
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
// guest 0x6d7388
{
Step s(m,0x6d7388,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7399;
}
// guest 0x6d738a
{
Step s(m,0x6d738a,2);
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
// guest 0x6d738c
{
Step s(m,0x6d738c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7396;
}
// guest 0x6d738e
{
Step s(m,0x6d738e,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7391
{
Step s(m,0x6d7391,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x2cu,32);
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
// guest 0x6d7394
{
Step s(m,0x6d7394,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7399;
}
L6d7396:
// guest 0x6d7396
{
Step s(m,0x6d7396,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x2cu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7399:
// guest 0x6d7399
{
Step s(m,0x6d7399,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d739c
{
Step s(m,0x6d739c,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x30u,32);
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
// guest 0x6d73a0
{
Step s(m,0x6d73a0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d73bb;
}
// guest 0x6d73a2
{
Step s(m,0x6d73a2,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d73a5
{
Step s(m,0x6d73a5,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d73a8
{
Step s(m,0x6d73a8,2);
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
// guest 0x6d73aa
{
Step s(m,0x6d73aa,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d73bb;
}
// guest 0x6d73ac
{
Step s(m,0x6d73ac,2);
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
// guest 0x6d73ae
{
Step s(m,0x6d73ae,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d73b8;
}
// guest 0x6d73b0
{
Step s(m,0x6d73b0,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d73b3
{
Step s(m,0x6d73b3,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x30u,32);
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
// guest 0x6d73b6
{
Step s(m,0x6d73b6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d73bb;
}
L6d73b8:
// guest 0x6d73b8
{
Step s(m,0x6d73b8,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x30u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d73bb:
// guest 0x6d73bb
{
Step s(m,0x6d73bb,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d73be
{
Step s(m,0x6d73be,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x34u,32);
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
// guest 0x6d73c2
{
Step s(m,0x6d73c2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d73dd;
}
// guest 0x6d73c4
{
Step s(m,0x6d73c4,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d73c7
{
Step s(m,0x6d73c7,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d73ca
{
Step s(m,0x6d73ca,2);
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
// guest 0x6d73cc
{
Step s(m,0x6d73cc,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d73dd;
}
// guest 0x6d73ce
{
Step s(m,0x6d73ce,2);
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
// guest 0x6d73d0
{
Step s(m,0x6d73d0,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d73da;
}
// guest 0x6d73d2
{
Step s(m,0x6d73d2,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d73d5
{
Step s(m,0x6d73d5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x34u,32);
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
// guest 0x6d73d8
{
Step s(m,0x6d73d8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d73dd;
}
L6d73da:
// guest 0x6d73da
{
Step s(m,0x6d73da,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x34u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d73dd:
// guest 0x6d73dd
{
Step s(m,0x6d73dd,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d73e0
{
Step s(m,0x6d73e0,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x38u,32);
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
// guest 0x6d73e4
{
Step s(m,0x6d73e4,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d73ff;
}
// guest 0x6d73e6
{
Step s(m,0x6d73e6,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d73e9
{
Step s(m,0x6d73e9,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x38u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d73ec
{
Step s(m,0x6d73ec,2);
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
// guest 0x6d73ee
{
Step s(m,0x6d73ee,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d73ff;
}
// guest 0x6d73f0
{
Step s(m,0x6d73f0,2);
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
// guest 0x6d73f2
{
Step s(m,0x6d73f2,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d73fc;
}
// guest 0x6d73f4
{
Step s(m,0x6d73f4,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d73f7
{
Step s(m,0x6d73f7,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x38u,32);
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
// guest 0x6d73fa
{
Step s(m,0x6d73fa,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d73ff;
}
L6d73fc:
// guest 0x6d73fc
{
Step s(m,0x6d73fc,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x38u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d73ff:
// guest 0x6d73ff
{
Step s(m,0x6d73ff,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7402
{
Step s(m,0x6d7402,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x3cu,32);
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
// guest 0x6d7406
{
Step s(m,0x6d7406,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7421;
}
// guest 0x6d7408
{
Step s(m,0x6d7408,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d740b
{
Step s(m,0x6d740b,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x3cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d740e
{
Step s(m,0x6d740e,2);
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
// guest 0x6d7410
{
Step s(m,0x6d7410,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7421;
}
// guest 0x6d7412
{
Step s(m,0x6d7412,2);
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
// guest 0x6d7414
{
Step s(m,0x6d7414,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d741e;
}
// guest 0x6d7416
{
Step s(m,0x6d7416,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7419
{
Step s(m,0x6d7419,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x3cu,32);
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
// guest 0x6d741c
{
Step s(m,0x6d741c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7421;
}
L6d741e:
// guest 0x6d741e
{
Step s(m,0x6d741e,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x3cu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7421:
// guest 0x6d7421
{
Step s(m,0x6d7421,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7424
{
Step s(m,0x6d7424,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x40u,32);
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
// guest 0x6d7428
{
Step s(m,0x6d7428,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7443;
}
// guest 0x6d742a
{
Step s(m,0x6d742a,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d742d
{
Step s(m,0x6d742d,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x40u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7430
{
Step s(m,0x6d7430,2);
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
// guest 0x6d7432
{
Step s(m,0x6d7432,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7443;
}
// guest 0x6d7434
{
Step s(m,0x6d7434,2);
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
// guest 0x6d7436
{
Step s(m,0x6d7436,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7440;
}
// guest 0x6d7438
{
Step s(m,0x6d7438,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d743b
{
Step s(m,0x6d743b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x40u,32);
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
// guest 0x6d743e
{
Step s(m,0x6d743e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7443;
}
L6d7440:
// guest 0x6d7440
{
Step s(m,0x6d7440,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x40u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7443:
// guest 0x6d7443
{
Step s(m,0x6d7443,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7446
{
Step s(m,0x6d7446,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x44u,32);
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
// guest 0x6d744a
{
Step s(m,0x6d744a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7465;
}
// guest 0x6d744c
{
Step s(m,0x6d744c,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d744f
{
Step s(m,0x6d744f,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x44u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7452
{
Step s(m,0x6d7452,2);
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
// guest 0x6d7454
{
Step s(m,0x6d7454,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7465;
}
// guest 0x6d7456
{
Step s(m,0x6d7456,2);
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
// guest 0x6d7458
{
Step s(m,0x6d7458,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7462;
}
// guest 0x6d745a
{
Step s(m,0x6d745a,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d745d
{
Step s(m,0x6d745d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x44u,32);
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
// guest 0x6d7460
{
Step s(m,0x6d7460,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7465;
}
L6d7462:
// guest 0x6d7462
{
Step s(m,0x6d7462,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x44u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7465:
// guest 0x6d7465
{
Step s(m,0x6d7465,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7468
{
Step s(m,0x6d7468,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x48u,32);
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
// guest 0x6d746c
{
Step s(m,0x6d746c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7487;
}
// guest 0x6d746e
{
Step s(m,0x6d746e,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7471
{
Step s(m,0x6d7471,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x48u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7474
{
Step s(m,0x6d7474,2);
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
// guest 0x6d7476
{
Step s(m,0x6d7476,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7487;
}
// guest 0x6d7478
{
Step s(m,0x6d7478,2);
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
// guest 0x6d747a
{
Step s(m,0x6d747a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7484;
}
// guest 0x6d747c
{
Step s(m,0x6d747c,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d747f
{
Step s(m,0x6d747f,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x48u,32);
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
// guest 0x6d7482
{
Step s(m,0x6d7482,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7487;
}
L6d7484:
// guest 0x6d7484
{
Step s(m,0x6d7484,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x48u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7487:
// guest 0x6d7487
{
Step s(m,0x6d7487,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d748a
{
Step s(m,0x6d748a,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4cu,32);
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
// guest 0x6d748e
{
Step s(m,0x6d748e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d74a9;
}
// guest 0x6d7490
{
Step s(m,0x6d7490,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7493
{
Step s(m,0x6d7493,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7496
{
Step s(m,0x6d7496,2);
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
// guest 0x6d7498
{
Step s(m,0x6d7498,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d74a9;
}
// guest 0x6d749a
{
Step s(m,0x6d749a,2);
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
// guest 0x6d749c
{
Step s(m,0x6d749c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d74a6;
}
// guest 0x6d749e
{
Step s(m,0x6d749e,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d74a1
{
Step s(m,0x6d74a1,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4cu,32);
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
// guest 0x6d74a4
{
Step s(m,0x6d74a4,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d74a9;
}
L6d74a6:
// guest 0x6d74a6
{
Step s(m,0x6d74a6,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4cu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d74a9:
// guest 0x6d74a9
{
Step s(m,0x6d74a9,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d74ac
{
Step s(m,0x6d74ac,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x50u,32);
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
// guest 0x6d74b0
{
Step s(m,0x6d74b0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d74cb;
}
// guest 0x6d74b2
{
Step s(m,0x6d74b2,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d74b5
{
Step s(m,0x6d74b5,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x50u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d74b8
{
Step s(m,0x6d74b8,2);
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
// guest 0x6d74ba
{
Step s(m,0x6d74ba,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d74cb;
}
// guest 0x6d74bc
{
Step s(m,0x6d74bc,2);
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
// guest 0x6d74be
{
Step s(m,0x6d74be,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d74c8;
}
// guest 0x6d74c0
{
Step s(m,0x6d74c0,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d74c3
{
Step s(m,0x6d74c3,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x50u,32);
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
// guest 0x6d74c6
{
Step s(m,0x6d74c6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d74cb;
}
L6d74c8:
// guest 0x6d74c8
{
Step s(m,0x6d74c8,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x50u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d74cb:
// guest 0x6d74cb
{
Step s(m,0x6d74cb,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d74ce
{
Step s(m,0x6d74ce,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x54u,32);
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
// guest 0x6d74d2
{
Step s(m,0x6d74d2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d74ed;
}
// guest 0x6d74d4
{
Step s(m,0x6d74d4,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d74d7
{
Step s(m,0x6d74d7,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d74da
{
Step s(m,0x6d74da,2);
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
// guest 0x6d74dc
{
Step s(m,0x6d74dc,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d74ed;
}
// guest 0x6d74de
{
Step s(m,0x6d74de,2);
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
// guest 0x6d74e0
{
Step s(m,0x6d74e0,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d74ea;
}
// guest 0x6d74e2
{
Step s(m,0x6d74e2,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d74e5
{
Step s(m,0x6d74e5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x54u,32);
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
// guest 0x6d74e8
{
Step s(m,0x6d74e8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d74ed;
}
L6d74ea:
// guest 0x6d74ea
{
Step s(m,0x6d74ea,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x54u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d74ed:
// guest 0x6d74ed
{
Step s(m,0x6d74ed,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d74f0
{
Step s(m,0x6d74f0,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x58u,32);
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
// guest 0x6d74f4
{
Step s(m,0x6d74f4,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d750f;
}
// guest 0x6d74f6
{
Step s(m,0x6d74f6,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d74f9
{
Step s(m,0x6d74f9,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x58u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d74fc
{
Step s(m,0x6d74fc,2);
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
// guest 0x6d74fe
{
Step s(m,0x6d74fe,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d750f;
}
// guest 0x6d7500
{
Step s(m,0x6d7500,2);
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
// guest 0x6d7502
{
Step s(m,0x6d7502,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d750c;
}
// guest 0x6d7504
{
Step s(m,0x6d7504,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7507
{
Step s(m,0x6d7507,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x58u,32);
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
// guest 0x6d750a
{
Step s(m,0x6d750a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d750f;
}
L6d750c:
// guest 0x6d750c
{
Step s(m,0x6d750c,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x58u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d750f:
// guest 0x6d750f
{
Step s(m,0x6d750f,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7512
{
Step s(m,0x6d7512,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x5cu,32);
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
// guest 0x6d7516
{
Step s(m,0x6d7516,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7531;
}
// guest 0x6d7518
{
Step s(m,0x6d7518,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d751b
{
Step s(m,0x6d751b,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x5cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d751e
{
Step s(m,0x6d751e,2);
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
// guest 0x6d7520
{
Step s(m,0x6d7520,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7531;
}
// guest 0x6d7522
{
Step s(m,0x6d7522,2);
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
// guest 0x6d7524
{
Step s(m,0x6d7524,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d752e;
}
// guest 0x6d7526
{
Step s(m,0x6d7526,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7529
{
Step s(m,0x6d7529,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x5cu,32);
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
// guest 0x6d752c
{
Step s(m,0x6d752c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7531;
}
L6d752e:
// guest 0x6d752e
{
Step s(m,0x6d752e,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x5cu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7531:
// guest 0x6d7531
{
Step s(m,0x6d7531,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7534
{
Step s(m,0x6d7534,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x60u,32);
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
// guest 0x6d7538
{
Step s(m,0x6d7538,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7553;
}
// guest 0x6d753a
{
Step s(m,0x6d753a,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d753d
{
Step s(m,0x6d753d,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x60u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7540
{
Step s(m,0x6d7540,2);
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
// guest 0x6d7542
{
Step s(m,0x6d7542,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7553;
}
// guest 0x6d7544
{
Step s(m,0x6d7544,2);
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
// guest 0x6d7546
{
Step s(m,0x6d7546,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7550;
}
// guest 0x6d7548
{
Step s(m,0x6d7548,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d754b
{
Step s(m,0x6d754b,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x60u,32);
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
// guest 0x6d754e
{
Step s(m,0x6d754e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7553;
}
L6d7550:
// guest 0x6d7550
{
Step s(m,0x6d7550,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x60u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7553:
// guest 0x6d7553
{
Step s(m,0x6d7553,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7556
{
Step s(m,0x6d7556,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x64u,32);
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
// guest 0x6d755a
{
Step s(m,0x6d755a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7575;
}
// guest 0x6d755c
{
Step s(m,0x6d755c,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d755f
{
Step s(m,0x6d755f,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x64u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7562
{
Step s(m,0x6d7562,2);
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
// guest 0x6d7564
{
Step s(m,0x6d7564,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7575;
}
// guest 0x6d7566
{
Step s(m,0x6d7566,2);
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
// guest 0x6d7568
{
Step s(m,0x6d7568,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7572;
}
// guest 0x6d756a
{
Step s(m,0x6d756a,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d756d
{
Step s(m,0x6d756d,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x64u,32);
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
// guest 0x6d7570
{
Step s(m,0x6d7570,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7575;
}
L6d7572:
// guest 0x6d7572
{
Step s(m,0x6d7572,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x64u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7575:
// guest 0x6d7575
{
Step s(m,0x6d7575,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7578
{
Step s(m,0x6d7578,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x68u,32);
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
// guest 0x6d757c
{
Step s(m,0x6d757c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7597;
}
// guest 0x6d757e
{
Step s(m,0x6d757e,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7581
{
Step s(m,0x6d7581,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x68u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7584
{
Step s(m,0x6d7584,2);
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
// guest 0x6d7586
{
Step s(m,0x6d7586,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7597;
}
// guest 0x6d7588
{
Step s(m,0x6d7588,2);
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
// guest 0x6d758a
{
Step s(m,0x6d758a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7594;
}
// guest 0x6d758c
{
Step s(m,0x6d758c,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d758f
{
Step s(m,0x6d758f,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x68u,32);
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
// guest 0x6d7592
{
Step s(m,0x6d7592,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7597;
}
L6d7594:
// guest 0x6d7594
{
Step s(m,0x6d7594,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x68u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7597:
// guest 0x6d7597
{
Step s(m,0x6d7597,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d759a
{
Step s(m,0x6d759a,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x6cu,32);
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
// guest 0x6d759e
{
Step s(m,0x6d759e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d75b9;
}
// guest 0x6d75a0
{
Step s(m,0x6d75a0,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d75a3
{
Step s(m,0x6d75a3,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x6cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d75a6
{
Step s(m,0x6d75a6,2);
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
// guest 0x6d75a8
{
Step s(m,0x6d75a8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d75b9;
}
// guest 0x6d75aa
{
Step s(m,0x6d75aa,2);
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
// guest 0x6d75ac
{
Step s(m,0x6d75ac,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d75b6;
}
// guest 0x6d75ae
{
Step s(m,0x6d75ae,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d75b1
{
Step s(m,0x6d75b1,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x6cu,32);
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
// guest 0x6d75b4
{
Step s(m,0x6d75b4,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d75b9;
}
L6d75b6:
// guest 0x6d75b6
{
Step s(m,0x6d75b6,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x6cu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d75b9:
// guest 0x6d75b9
{
Step s(m,0x6d75b9,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d75bc
{
Step s(m,0x6d75bc,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x70u,32);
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
// guest 0x6d75c0
{
Step s(m,0x6d75c0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d75db;
}
// guest 0x6d75c2
{
Step s(m,0x6d75c2,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d75c5
{
Step s(m,0x6d75c5,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x70u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d75c8
{
Step s(m,0x6d75c8,2);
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
// guest 0x6d75ca
{
Step s(m,0x6d75ca,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d75db;
}
// guest 0x6d75cc
{
Step s(m,0x6d75cc,2);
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
// guest 0x6d75ce
{
Step s(m,0x6d75ce,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d75d8;
}
// guest 0x6d75d0
{
Step s(m,0x6d75d0,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d75d3
{
Step s(m,0x6d75d3,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x70u,32);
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
// guest 0x6d75d6
{
Step s(m,0x6d75d6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d75db;
}
L6d75d8:
// guest 0x6d75d8
{
Step s(m,0x6d75d8,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x70u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d75db:
// guest 0x6d75db
{
Step s(m,0x6d75db,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d75de
{
Step s(m,0x6d75de,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x74u,32);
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
// guest 0x6d75e2
{
Step s(m,0x6d75e2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d75fd;
}
// guest 0x6d75e4
{
Step s(m,0x6d75e4,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d75e7
{
Step s(m,0x6d75e7,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x74u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d75ea
{
Step s(m,0x6d75ea,2);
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
// guest 0x6d75ec
{
Step s(m,0x6d75ec,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d75fd;
}
// guest 0x6d75ee
{
Step s(m,0x6d75ee,2);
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
// guest 0x6d75f0
{
Step s(m,0x6d75f0,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d75fa;
}
// guest 0x6d75f2
{
Step s(m,0x6d75f2,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d75f5
{
Step s(m,0x6d75f5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x74u,32);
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
// guest 0x6d75f8
{
Step s(m,0x6d75f8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d75fd;
}
L6d75fa:
// guest 0x6d75fa
{
Step s(m,0x6d75fa,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x74u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d75fd:
// guest 0x6d75fd
{
Step s(m,0x6d75fd,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7600
{
Step s(m,0x6d7600,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x78u,32);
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
// guest 0x6d7604
{
Step s(m,0x6d7604,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d761f;
}
// guest 0x6d7606
{
Step s(m,0x6d7606,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7609
{
Step s(m,0x6d7609,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x78u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d760c
{
Step s(m,0x6d760c,2);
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
// guest 0x6d760e
{
Step s(m,0x6d760e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d761f;
}
// guest 0x6d7610
{
Step s(m,0x6d7610,2);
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
// guest 0x6d7612
{
Step s(m,0x6d7612,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d761c;
}
// guest 0x6d7614
{
Step s(m,0x6d7614,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7617
{
Step s(m,0x6d7617,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x78u,32);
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
// guest 0x6d761a
{
Step s(m,0x6d761a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d761f;
}
L6d761c:
// guest 0x6d761c
{
Step s(m,0x6d761c,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x78u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d761f:
// guest 0x6d761f
{
Step s(m,0x6d761f,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7622
{
Step s(m,0x6d7622,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x7cu,32);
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
// guest 0x6d7626
{
Step s(m,0x6d7626,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7641;
}
// guest 0x6d7628
{
Step s(m,0x6d7628,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d762b
{
Step s(m,0x6d762b,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x7cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d762e
{
Step s(m,0x6d762e,2);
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
// guest 0x6d7630
{
Step s(m,0x6d7630,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7641;
}
// guest 0x6d7632
{
Step s(m,0x6d7632,2);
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
// guest 0x6d7634
{
Step s(m,0x6d7634,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d763e;
}
// guest 0x6d7636
{
Step s(m,0x6d7636,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7639
{
Step s(m,0x6d7639,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x7cu,32);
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
// guest 0x6d763c
{
Step s(m,0x6d763c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7641;
}
L6d763e:
// guest 0x6d763e
{
Step s(m,0x6d763e,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x7cu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7641:
// guest 0x6d7641
{
Step s(m,0x6d7641,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7644
{
Step s(m,0x6d7644,7);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x80u,32);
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
// guest 0x6d764b
{
Step s(m,0x6d764b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d766f;
}
// guest 0x6d764d
{
Step s(m,0x6d764d,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7650
{
Step s(m,0x6d7650,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x80u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7656
{
Step s(m,0x6d7656,2);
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
// guest 0x6d7658
{
Step s(m,0x6d7658,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d766f;
}
// guest 0x6d765a
{
Step s(m,0x6d765a,2);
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
// guest 0x6d765c
{
Step s(m,0x6d765c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7669;
}
// guest 0x6d765e
{
Step s(m,0x6d765e,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7661
{
Step s(m,0x6d7661,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x80u,32);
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
// guest 0x6d7667
{
Step s(m,0x6d7667,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d766f;
}
L6d7669:
// guest 0x6d7669
{
Step s(m,0x6d7669,6);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x80u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d766f:
// guest 0x6d766f
{
Step s(m,0x6d766f,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7672
{
Step s(m,0x6d7672,7);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x84u,32);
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
// guest 0x6d7679
{
Step s(m,0x6d7679,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d769d;
}
// guest 0x6d767b
{
Step s(m,0x6d767b,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d767e
{
Step s(m,0x6d767e,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x84u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7684
{
Step s(m,0x6d7684,2);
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
// guest 0x6d7686
{
Step s(m,0x6d7686,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d769d;
}
// guest 0x6d7688
{
Step s(m,0x6d7688,2);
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
// guest 0x6d768a
{
Step s(m,0x6d768a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7697;
}
// guest 0x6d768c
{
Step s(m,0x6d768c,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d768f
{
Step s(m,0x6d768f,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x84u,32);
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
// guest 0x6d7695
{
Step s(m,0x6d7695,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d769d;
}
L6d7697:
// guest 0x6d7697
{
Step s(m,0x6d7697,6);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x84u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d769d:
// guest 0x6d769d
{
Step s(m,0x6d769d,4);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x54u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,1);
[[maybe_unused]] const Word t4=bit_and(t3,0x10u,8);
s.set_flag(519,sless(t4,0x0u,8));
s.set_flag(518,equal(t4,0x0u,8));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,8);
[[maybe_unused]] const Word t8=popcount(t7,8);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d76a1
{
Step s(m,0x6d76a1,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d775f;
}
// guest 0x6d76a7
{
Step s(m,0x6d76a7,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d76aa
{
Step s(m,0x6d76aa,7);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x8cu,32);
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
// guest 0x6d76b1
{
Step s(m,0x6d76b1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d76d5;
}
// guest 0x6d76b3
{
Step s(m,0x6d76b3,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d76b6
{
Step s(m,0x6d76b6,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d76bc
{
Step s(m,0x6d76bc,2);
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
// guest 0x6d76be
{
Step s(m,0x6d76be,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d76d5;
}
// guest 0x6d76c0
{
Step s(m,0x6d76c0,2);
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
// guest 0x6d76c2
{
Step s(m,0x6d76c2,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d76cf;
}
// guest 0x6d76c4
{
Step s(m,0x6d76c4,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d76c7
{
Step s(m,0x6d76c7,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8cu,32);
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
// guest 0x6d76cd
{
Step s(m,0x6d76cd,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d76d5;
}
L6d76cf:
// guest 0x6d76cf
{
Step s(m,0x6d76cf,6);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x8cu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d76d5:
// guest 0x6d76d5
{
Step s(m,0x6d76d5,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d76d8
{
Step s(m,0x6d76d8,7);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x88u,32);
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
// guest 0x6d76df
{
Step s(m,0x6d76df,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7703;
}
// guest 0x6d76e1
{
Step s(m,0x6d76e1,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d76e4
{
Step s(m,0x6d76e4,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x88u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d76ea
{
Step s(m,0x6d76ea,2);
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
// guest 0x6d76ec
{
Step s(m,0x6d76ec,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7703;
}
// guest 0x6d76ee
{
Step s(m,0x6d76ee,2);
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
// guest 0x6d76f0
{
Step s(m,0x6d76f0,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d76fd;
}
// guest 0x6d76f2
{
Step s(m,0x6d76f2,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d76f5
{
Step s(m,0x6d76f5,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x88u,32);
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
// guest 0x6d76fb
{
Step s(m,0x6d76fb,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7703;
}
L6d76fd:
// guest 0x6d76fd
{
Step s(m,0x6d76fd,6);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x88u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7703:
// guest 0x6d7703
{
Step s(m,0x6d7703,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7706
{
Step s(m,0x6d7706,7);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x94u,32);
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
// guest 0x6d770d
{
Step s(m,0x6d770d,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7731;
}
// guest 0x6d770f
{
Step s(m,0x6d770f,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7712
{
Step s(m,0x6d7712,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x94u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7718
{
Step s(m,0x6d7718,2);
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
// guest 0x6d771a
{
Step s(m,0x6d771a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7731;
}
// guest 0x6d771c
{
Step s(m,0x6d771c,2);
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
// guest 0x6d771e
{
Step s(m,0x6d771e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d772b;
}
// guest 0x6d7720
{
Step s(m,0x6d7720,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7723
{
Step s(m,0x6d7723,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x94u,32);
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
// guest 0x6d7729
{
Step s(m,0x6d7729,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7731;
}
L6d772b:
// guest 0x6d772b
{
Step s(m,0x6d772b,6);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x94u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7731:
// guest 0x6d7731
{
Step s(m,0x6d7731,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7734
{
Step s(m,0x6d7734,7);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x90u,32);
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
// guest 0x6d773b
{
Step s(m,0x6d773b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d775f;
}
// guest 0x6d773d
{
Step s(m,0x6d773d,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7740
{
Step s(m,0x6d7740,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x90u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7746
{
Step s(m,0x6d7746,2);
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
// guest 0x6d7748
{
Step s(m,0x6d7748,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d775f;
}
// guest 0x6d774a
{
Step s(m,0x6d774a,2);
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
// guest 0x6d774c
{
Step s(m,0x6d774c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7759;
}
// guest 0x6d774e
{
Step s(m,0x6d774e,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7751
{
Step s(m,0x6d7751,6);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x90u,32);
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
// guest 0x6d7757
{
Step s(m,0x6d7757,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d775f;
}
L6d7759:
// guest 0x6d7759
{
Step s(m,0x6d7759,6);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x90u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d775f:
// guest 0x6d775f
{
Step s(m,0x6d775f,7);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x54u,32);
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
// guest 0x6d7766
{
Step s(m,0x6d7766,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7796;
}
// guest 0x6d7768
{
Step s(m,0x6d7768,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d776b
{
Step s(m,0x6d776b,7);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x98u,32);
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
// guest 0x6d7772
{
Step s(m,0x6d7772,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7796;
}
// guest 0x6d7774
{
Step s(m,0x6d7774,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7777
{
Step s(m,0x6d7777,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x98u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d777d
{
Step s(m,0x6d777d,2);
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
// guest 0x6d777f
{
Step s(m,0x6d777f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7796;
}
// guest 0x6d7781
{
Step s(m,0x6d7781,2);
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
// guest 0x6d7783
{
Step s(m,0x6d7783,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7790;
}
// guest 0x6d7785
{
Step s(m,0x6d7785,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7788
{
Step s(m,0x6d7788,6);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x98u,32);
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
// guest 0x6d778e
{
Step s(m,0x6d778e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7796;
}
L6d7790:
// guest 0x6d7790
{
Step s(m,0x6d7790,6);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x98u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7796:
// guest 0x6d7796
{
Step s(m,0x6d7796,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7799
{
Step s(m,0x6d7799,2);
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
// guest 0x6d779b
{
Step s(m,0x6d779b,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7906;
}
// guest 0x6d77a1
{
Step s(m,0x6d77a1,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d77a4
{
Step s(m,0x6d77a4,2);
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
// guest 0x6d77a6
{
Step s(m,0x6d77a6,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7906;
}
// guest 0x6d77ac
{
Step s(m,0x6d77ac,6);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x80u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d77b2
{
Step s(m,0x6d77b2,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x34u,32);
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
// guest 0x6d77b6
{
Step s(m,0x6d77b6,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d77ba;
}
// guest 0x6d77b8
{
Step s(m,0x6d77b8,2);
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
L6d77ba:
// guest 0x6d77ba
{
Step s(m,0x6d77ba,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0x0u,32));
s.set_flag(516,((t1^0x0u^(t1-0x0u))>>4)&1);
s.set_flag(523,sborrow(t1,0x0u,32));
[[maybe_unused]] const Word t4=sub(t1,0x0u,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x6d77bd
{
Step s(m,0x6d77bd,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d77d4;
}
// guest 0x6d77bf
{
Step s(m,0x6d77bf,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x6d77c1
{
Step s(m,0x6d77c1,2);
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
// guest 0x6d77c3
{
Step s(m,0x6d77c3,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d77d4;
}
// guest 0x6d77c5
{
Step s(m,0x6d77c5,2);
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
// guest 0x6d77c7
{
Step s(m,0x6d77c7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d77d0;
}
// guest 0x6d77c9
{
Step s(m,0x6d77c9,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x6d77cc
{
Step s(m,0x6d77cc,2);
[[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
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
// guest 0x6d77ce
{
Step s(m,0x6d77ce,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d77d4;
}
L6d77d0:
// guest 0x6d77d0
{
Step s(m,0x6d77d0,2);
s.put(8,4,s.reg(4,4));
s.retire();
}
// guest 0x6d77d2
{
Step s(m,0x6d77d2,2);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.store(s.reg(24,4),4,t0);
s.retire();
}
L6d77d4:
// guest 0x6d77d4
{
Step s(m,0x6d77d4,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d77d7
{
Step s(m,0x6d77d7,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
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
// guest 0x6d77db
{
Step s(m,0x6d77db,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d77f6;
}
// guest 0x6d77dd
{
Step s(m,0x6d77dd,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d77e0
{
Step s(m,0x6d77e0,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d77e3
{
Step s(m,0x6d77e3,2);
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
// guest 0x6d77e5
{
Step s(m,0x6d77e5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d77f6;
}
// guest 0x6d77e7
{
Step s(m,0x6d77e7,2);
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
// guest 0x6d77e9
{
Step s(m,0x6d77e9,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d77f3;
}
// guest 0x6d77eb
{
Step s(m,0x6d77eb,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d77ee
{
Step s(m,0x6d77ee,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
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
// guest 0x6d77f1
{
Step s(m,0x6d77f1,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d77f6;
}
L6d77f3:
// guest 0x6d77f3
{
Step s(m,0x6d77f3,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d77f6:
// guest 0x6d77f6
{
Step s(m,0x6d77f6,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d77f9
{
Step s(m,0x6d77f9,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x8u,32);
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
// guest 0x6d77fd
{
Step s(m,0x6d77fd,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7818;
}
// guest 0x6d77ff
{
Step s(m,0x6d77ff,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7802
{
Step s(m,0x6d7802,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7805
{
Step s(m,0x6d7805,2);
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
// guest 0x6d7807
{
Step s(m,0x6d7807,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7818;
}
// guest 0x6d7809
{
Step s(m,0x6d7809,2);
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
// guest 0x6d780b
{
Step s(m,0x6d780b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7815;
}
// guest 0x6d780d
{
Step s(m,0x6d780d,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7810
{
Step s(m,0x6d7810,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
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
// guest 0x6d7813
{
Step s(m,0x6d7813,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7818;
}
L6d7815:
// guest 0x6d7815
{
Step s(m,0x6d7815,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d7818:
// guest 0x6d7818
{
Step s(m,0x6d7818,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d781b
{
Step s(m,0x6d781b,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0xcu,32);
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
// guest 0x6d781f
{
Step s(m,0x6d781f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d783a;
}
// guest 0x6d7821
{
Step s(m,0x6d7821,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7824
{
Step s(m,0x6d7824,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7827
{
Step s(m,0x6d7827,2);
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
// guest 0x6d7829
{
Step s(m,0x6d7829,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d783a;
}
// guest 0x6d782b
{
Step s(m,0x6d782b,2);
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
// guest 0x6d782d
{
Step s(m,0x6d782d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7837;
}
// guest 0x6d782f
{
Step s(m,0x6d782f,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7832
{
Step s(m,0x6d7832,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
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
// guest 0x6d7835
{
Step s(m,0x6d7835,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d783a;
}
L6d7837:
// guest 0x6d7837
{
Step s(m,0x6d7837,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d783a:
// guest 0x6d783a
{
Step s(m,0x6d783a,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d783d
{
Step s(m,0x6d783d,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x10u,32);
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
// guest 0x6d7841
{
Step s(m,0x6d7841,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d785c;
}
// guest 0x6d7843
{
Step s(m,0x6d7843,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7846
{
Step s(m,0x6d7846,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7849
{
Step s(m,0x6d7849,2);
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
// guest 0x6d784b
{
Step s(m,0x6d784b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d785c;
}
// guest 0x6d784d
{
Step s(m,0x6d784d,2);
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
// guest 0x6d784f
{
Step s(m,0x6d784f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7859;
}
// guest 0x6d7851
{
Step s(m,0x6d7851,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7854
{
Step s(m,0x6d7854,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x10u,32);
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
// guest 0x6d7857
{
Step s(m,0x6d7857,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d785c;
}
L6d7859:
// guest 0x6d7859
{
Step s(m,0x6d7859,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d785c:
// guest 0x6d785c
{
Step s(m,0x6d785c,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d785f
{
Step s(m,0x6d785f,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x14u,32);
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
// guest 0x6d7863
{
Step s(m,0x6d7863,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d787e;
}
// guest 0x6d7865
{
Step s(m,0x6d7865,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7868
{
Step s(m,0x6d7868,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d786b
{
Step s(m,0x6d786b,2);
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
// guest 0x6d786d
{
Step s(m,0x6d786d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d787e;
}
// guest 0x6d786f
{
Step s(m,0x6d786f,2);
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
// guest 0x6d7871
{
Step s(m,0x6d7871,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d787b;
}
// guest 0x6d7873
{
Step s(m,0x6d7873,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7876
{
Step s(m,0x6d7876,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x14u,32);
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
// guest 0x6d7879
{
Step s(m,0x6d7879,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d787e;
}
L6d787b:
// guest 0x6d787b
{
Step s(m,0x6d787b,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x14u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d787e:
// guest 0x6d787e
{
Step s(m,0x6d787e,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7881
{
Step s(m,0x6d7881,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x18u,32);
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
// guest 0x6d7885
{
Step s(m,0x6d7885,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d78a0;
}
// guest 0x6d7887
{
Step s(m,0x6d7887,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d788a
{
Step s(m,0x6d788a,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d788d
{
Step s(m,0x6d788d,2);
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
// guest 0x6d788f
{
Step s(m,0x6d788f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d78a0;
}
// guest 0x6d7891
{
Step s(m,0x6d7891,2);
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
// guest 0x6d7893
{
Step s(m,0x6d7893,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d789d;
}
// guest 0x6d7895
{
Step s(m,0x6d7895,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7898
{
Step s(m,0x6d7898,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x18u,32);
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
// guest 0x6d789b
{
Step s(m,0x6d789b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d78a0;
}
L6d789d:
// guest 0x6d789d
{
Step s(m,0x6d789d,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x18u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d78a0:
// guest 0x6d78a0
{
Step s(m,0x6d78a0,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d78a3
{
Step s(m,0x6d78a3,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x1cu,32);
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
// guest 0x6d78a7
{
Step s(m,0x6d78a7,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d78c2;
}
// guest 0x6d78a9
{
Step s(m,0x6d78a9,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d78ac
{
Step s(m,0x6d78ac,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d78af
{
Step s(m,0x6d78af,2);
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
// guest 0x6d78b1
{
Step s(m,0x6d78b1,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d78c2;
}
// guest 0x6d78b3
{
Step s(m,0x6d78b3,2);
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
// guest 0x6d78b5
{
Step s(m,0x6d78b5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d78bf;
}
// guest 0x6d78b7
{
Step s(m,0x6d78b7,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d78ba
{
Step s(m,0x6d78ba,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x1cu,32);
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
// guest 0x6d78bd
{
Step s(m,0x6d78bd,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d78c2;
}
L6d78bf:
// guest 0x6d78bf
{
Step s(m,0x6d78bf,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d78c2:
// guest 0x6d78c2
{
Step s(m,0x6d78c2,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d78c5
{
Step s(m,0x6d78c5,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x20u,32);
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
// guest 0x6d78c9
{
Step s(m,0x6d78c9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d78e4;
}
// guest 0x6d78cb
{
Step s(m,0x6d78cb,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d78ce
{
Step s(m,0x6d78ce,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d78d1
{
Step s(m,0x6d78d1,2);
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
// guest 0x6d78d3
{
Step s(m,0x6d78d3,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d78e4;
}
// guest 0x6d78d5
{
Step s(m,0x6d78d5,2);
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
// guest 0x6d78d7
{
Step s(m,0x6d78d7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d78e1;
}
// guest 0x6d78d9
{
Step s(m,0x6d78d9,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d78dc
{
Step s(m,0x6d78dc,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x20u,32);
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
// guest 0x6d78df
{
Step s(m,0x6d78df,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d78e4;
}
L6d78e1:
// guest 0x6d78e1
{
Step s(m,0x6d78e1,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x20u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d78e4:
// guest 0x6d78e4
{
Step s(m,0x6d78e4,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d78e7
{
Step s(m,0x6d78e7,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x24u,32);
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
// guest 0x6d78eb
{
Step s(m,0x6d78eb,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7906;
}
// guest 0x6d78ed
{
Step s(m,0x6d78ed,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d78f0
{
Step s(m,0x6d78f0,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x24u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d78f3
{
Step s(m,0x6d78f3,2);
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
// guest 0x6d78f5
{
Step s(m,0x6d78f5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7906;
}
// guest 0x6d78f7
{
Step s(m,0x6d78f7,2);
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
// guest 0x6d78f9
{
Step s(m,0x6d78f9,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7903;
}
// guest 0x6d78fb
{
Step s(m,0x6d78fb,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d78fe
{
Step s(m,0x6d78fe,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x24u,32);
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
// guest 0x6d7901
{
Step s(m,0x6d7901,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7906;
}
L6d7903:
// guest 0x6d7903
{
Step s(m,0x6d7903,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x24u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d7906:
// guest 0x6d7906
{
Step s(m,0x6d7906,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x38u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7909
{
Step s(m,0x6d7909,2);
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
// guest 0x6d790b
{
Step s(m,0x6d790b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d797e;
}
// guest 0x6d790d
{
Step s(m,0x6d790d,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x38u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7910
{
Step s(m,0x6d7910,2);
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
// guest 0x6d7912
{
Step s(m,0x6d7912,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d797e;
}
// guest 0x6d7914
{
Step s(m,0x6d7914,6);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x80u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d791a
{
Step s(m,0x6d791a,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x38u,32);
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
// guest 0x6d791e
{
Step s(m,0x6d791e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7922;
}
// guest 0x6d7920
{
Step s(m,0x6d7920,2);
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
L6d7922:
// guest 0x6d7922
{
Step s(m,0x6d7922,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0x0u,32));
s.set_flag(516,((t1^0x0u^(t1-0x0u))>>4)&1);
s.set_flag(523,sborrow(t1,0x0u,32));
[[maybe_unused]] const Word t4=sub(t1,0x0u,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x6d7925
{
Step s(m,0x6d7925,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d793a;
}
// guest 0x6d7927
{
Step s(m,0x6d7927,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x6d7929
{
Step s(m,0x6d7929,2);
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
// guest 0x6d792b
{
Step s(m,0x6d792b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d793a;
}
// guest 0x6d792d
{
Step s(m,0x6d792d,2);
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
// guest 0x6d792f
{
Step s(m,0x6d792f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7938;
}
// guest 0x6d7931
{
Step s(m,0x6d7931,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x38u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x6d7934
{
Step s(m,0x6d7934,2);
[[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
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
// guest 0x6d7936
{
Step s(m,0x6d7936,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d793a;
}
L6d7938:
// guest 0x6d7938
{
Step s(m,0x6d7938,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(24,4),4,t0);
s.retire();
}
L6d793a:
// guest 0x6d793a
{
Step s(m,0x6d793a,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x38u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d793d
{
Step s(m,0x6d793d,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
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
// guest 0x6d7941
{
Step s(m,0x6d7941,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d795c;
}
// guest 0x6d7943
{
Step s(m,0x6d7943,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x38u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7946
{
Step s(m,0x6d7946,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7949
{
Step s(m,0x6d7949,2);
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
// guest 0x6d794b
{
Step s(m,0x6d794b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d795c;
}
// guest 0x6d794d
{
Step s(m,0x6d794d,2);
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
// guest 0x6d794f
{
Step s(m,0x6d794f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7959;
}
// guest 0x6d7951
{
Step s(m,0x6d7951,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x38u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7954
{
Step s(m,0x6d7954,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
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
// guest 0x6d7957
{
Step s(m,0x6d7957,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d795c;
}
L6d7959:
// guest 0x6d7959
{
Step s(m,0x6d7959,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d795c:
// guest 0x6d795c
{
Step s(m,0x6d795c,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x38u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d795f
{
Step s(m,0x6d795f,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x8u,32);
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
// guest 0x6d7963
{
Step s(m,0x6d7963,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d797e;
}
// guest 0x6d7965
{
Step s(m,0x6d7965,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x38u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7968
{
Step s(m,0x6d7968,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d796b
{
Step s(m,0x6d796b,2);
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
// guest 0x6d796d
{
Step s(m,0x6d796d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d797e;
}
// guest 0x6d796f
{
Step s(m,0x6d796f,2);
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
// guest 0x6d7971
{
Step s(m,0x6d7971,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d797b;
}
// guest 0x6d7973
{
Step s(m,0x6d7973,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x38u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7976
{
Step s(m,0x6d7976,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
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
// guest 0x6d7979
{
Step s(m,0x6d7979,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d797e;
}
L6d797b:
// guest 0x6d797b
{
Step s(m,0x6d797b,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d797e:
// guest 0x6d797e
{
Step s(m,0x6d797e,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x50u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7981
{
Step s(m,0x6d7981,2);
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
// guest 0x6d7983
{
Step s(m,0x6d7983,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7a20;
}
// guest 0x6d7989
{
Step s(m,0x6d7989,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x50u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d798c
{
Step s(m,0x6d798c,2);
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
// guest 0x6d798e
{
Step s(m,0x6d798e,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7a20;
}
// guest 0x6d7994
{
Step s(m,0x6d7994,6);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x80u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d799a
{
Step s(m,0x6d799a,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x50u,32);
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
// guest 0x6d799e
{
Step s(m,0x6d799e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d79a2;
}
// guest 0x6d79a0
{
Step s(m,0x6d79a0,2);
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
L6d79a2:
// guest 0x6d79a2
{
Step s(m,0x6d79a2,3);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0x0u,32));
s.set_flag(516,((t1^0x0u^(t1-0x0u))>>4)&1);
s.set_flag(523,sborrow(t1,0x0u,32));
[[maybe_unused]] const Word t4=sub(t1,0x0u,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x6d79a5
{
Step s(m,0x6d79a5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d79ba;
}
// guest 0x6d79a7
{
Step s(m,0x6d79a7,2);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
s.put(4,4,t0);
s.retire();
}
// guest 0x6d79a9
{
Step s(m,0x6d79a9,2);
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
// guest 0x6d79ab
{
Step s(m,0x6d79ab,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d79ba;
}
// guest 0x6d79ad
{
Step s(m,0x6d79ad,2);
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
// guest 0x6d79af
{
Step s(m,0x6d79af,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d79b8;
}
// guest 0x6d79b1
{
Step s(m,0x6d79b1,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x50u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(12,4,t1);
s.retire();
}
// guest 0x6d79b4
{
Step s(m,0x6d79b4,2);
[[maybe_unused]] const Word t0=s.load(s.reg(12,4),4);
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
// guest 0x6d79b6
{
Step s(m,0x6d79b6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d79ba;
}
L6d79b8:
// guest 0x6d79b8
{
Step s(m,0x6d79b8,2);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.store(s.reg(24,4),4,t0);
s.retire();
}
L6d79ba:
// guest 0x6d79ba
{
Step s(m,0x6d79ba,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x50u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d79bd
{
Step s(m,0x6d79bd,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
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
// guest 0x6d79c1
{
Step s(m,0x6d79c1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d79dc;
}
// guest 0x6d79c3
{
Step s(m,0x6d79c3,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x50u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d79c6
{
Step s(m,0x6d79c6,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d79c9
{
Step s(m,0x6d79c9,2);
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
// guest 0x6d79cb
{
Step s(m,0x6d79cb,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d79dc;
}
// guest 0x6d79cd
{
Step s(m,0x6d79cd,2);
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
// guest 0x6d79cf
{
Step s(m,0x6d79cf,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d79d9;
}
// guest 0x6d79d1
{
Step s(m,0x6d79d1,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x50u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d79d4
{
Step s(m,0x6d79d4,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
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
// guest 0x6d79d7
{
Step s(m,0x6d79d7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d79dc;
}
L6d79d9:
// guest 0x6d79d9
{
Step s(m,0x6d79d9,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d79dc:
// guest 0x6d79dc
{
Step s(m,0x6d79dc,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x50u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d79df
{
Step s(m,0x6d79df,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x8u,32);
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
// guest 0x6d79e3
{
Step s(m,0x6d79e3,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d79fe;
}
// guest 0x6d79e5
{
Step s(m,0x6d79e5,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x50u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d79e8
{
Step s(m,0x6d79e8,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d79eb
{
Step s(m,0x6d79eb,2);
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
// guest 0x6d79ed
{
Step s(m,0x6d79ed,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d79fe;
}
// guest 0x6d79ef
{
Step s(m,0x6d79ef,2);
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
// guest 0x6d79f1
{
Step s(m,0x6d79f1,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d79fb;
}
// guest 0x6d79f3
{
Step s(m,0x6d79f3,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x50u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d79f6
{
Step s(m,0x6d79f6,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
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
// guest 0x6d79f9
{
Step s(m,0x6d79f9,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d79fe;
}
L6d79fb:
// guest 0x6d79fb
{
Step s(m,0x6d79fb,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d79fe:
// guest 0x6d79fe
{
Step s(m,0x6d79fe,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x50u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7a01
{
Step s(m,0x6d7a01,4);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0xcu,32);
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
// guest 0x6d7a05
{
Step s(m,0x6d7a05,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7a20;
}
// guest 0x6d7a07
{
Step s(m,0x6d7a07,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x50u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7a0a
{
Step s(m,0x6d7a0a,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7a0d
{
Step s(m,0x6d7a0d,2);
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
// guest 0x6d7a0f
{
Step s(m,0x6d7a0f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7a20;
}
// guest 0x6d7a11
{
Step s(m,0x6d7a11,2);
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
// guest 0x6d7a13
{
Step s(m,0x6d7a13,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7a1d;
}
// guest 0x6d7a15
{
Step s(m,0x6d7a15,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x50u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7a18
{
Step s(m,0x6d7a18,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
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
// guest 0x6d7a1b
{
Step s(m,0x6d7a1b,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7a20;
}
L6d7a1d:
// guest 0x6d7a1d
{
Step s(m,0x6d7a1d,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d7a20:
// guest 0x6d7a20
{
Step s(m,0x6d7a20,4);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x18u,32);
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
// guest 0x6d7a24
{
Step s(m,0x6d7a24,6);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x80u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7a2a
{
Step s(m,0x6d7a2a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7a3f;
}
// guest 0x6d7a2c
{
Step s(m,0x6d7a2c,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x18u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7a2f
{
Step s(m,0x6d7a2f,2);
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
// guest 0x6d7a31
{
Step s(m,0x6d7a31,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7a3f;
}
// guest 0x6d7a33
{
Step s(m,0x6d7a33,2);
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
// guest 0x6d7a35
{
Step s(m,0x6d7a35,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7a3c;
}
// guest 0x6d7a37
{
Step s(m,0x6d7a37,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x18u,32);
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
// guest 0x6d7a3a
{
Step s(m,0x6d7a3a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7a3f;
}
L6d7a3c:
// guest 0x6d7a3c
{
Step s(m,0x6d7a3c,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x18u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7a3f:
// guest 0x6d7a3f
{
Step s(m,0x6d7a3f,4);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x1cu,32);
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
// guest 0x6d7a43
{
Step s(m,0x6d7a43,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7a58;
}
// guest 0x6d7a45
{
Step s(m,0x6d7a45,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7a48
{
Step s(m,0x6d7a48,2);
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
// guest 0x6d7a4a
{
Step s(m,0x6d7a4a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7a58;
}
// guest 0x6d7a4c
{
Step s(m,0x6d7a4c,2);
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
// guest 0x6d7a4e
{
Step s(m,0x6d7a4e,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7a55;
}
// guest 0x6d7a50
{
Step s(m,0x6d7a50,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x1cu,32);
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
// guest 0x6d7a53
{
Step s(m,0x6d7a53,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7a58;
}
L6d7a55:
// guest 0x6d7a55
{
Step s(m,0x6d7a55,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x1cu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7a58:
// guest 0x6d7a58
{
Step s(m,0x6d7a58,4);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x20u,32);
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
// guest 0x6d7a5c
{
Step s(m,0x6d7a5c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7a70;
}
// guest 0x6d7a5e
{
Step s(m,0x6d7a5e,4);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x48u,32);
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
// guest 0x6d7a62
{
Step s(m,0x6d7a62,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7a70;
}
// guest 0x6d7a64
{
Step s(m,0x6d7a64,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x20u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7a67
{
Step s(m,0x6d7a67,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x20u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6d7a6a
{
Step s(m,0x6d7a6a,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x48u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7a6d
{
Step s(m,0x6d7a6d,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x48u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7a70:
// guest 0x6d7a70
{
Step s(m,0x6d7a70,4);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x24u,32);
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
// guest 0x6d7a74
{
Step s(m,0x6d7a74,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7a88;
}
// guest 0x6d7a76
{
Step s(m,0x6d7a76,4);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4cu,32);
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
// guest 0x6d7a7a
{
Step s(m,0x6d7a7a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7a88;
}
// guest 0x6d7a7c
{
Step s(m,0x6d7a7c,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x24u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7a7f
{
Step s(m,0x6d7a7f,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x24u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6d7a82
{
Step s(m,0x6d7a82,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x4cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7a85
{
Step s(m,0x6d7a85,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4cu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7a88:
// guest 0x6d7a88
{
Step s(m,0x6d7a88,4);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x2cu,32);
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
// guest 0x6d7a8c
{
Step s(m,0x6d7a8c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7aa1;
}
// guest 0x6d7a8e
{
Step s(m,0x6d7a8e,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x2cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7a91
{
Step s(m,0x6d7a91,2);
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
// guest 0x6d7a93
{
Step s(m,0x6d7a93,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7aa1;
}
// guest 0x6d7a95
{
Step s(m,0x6d7a95,2);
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
// guest 0x6d7a97
{
Step s(m,0x6d7a97,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7a9e;
}
// guest 0x6d7a99
{
Step s(m,0x6d7a99,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x2cu,32);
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
// guest 0x6d7a9c
{
Step s(m,0x6d7a9c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7aa1;
}
L6d7a9e:
// guest 0x6d7a9e
{
Step s(m,0x6d7a9e,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x2cu,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7aa1:
// guest 0x6d7aa1
{
Step s(m,0x6d7aa1,4);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x40u,32);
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
// guest 0x6d7aa5
{
Step s(m,0x6d7aa5,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7aba;
}
// guest 0x6d7aa7
{
Step s(m,0x6d7aa7,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x40u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7aaa
{
Step s(m,0x6d7aaa,2);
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
// guest 0x6d7aac
{
Step s(m,0x6d7aac,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7aba;
}
// guest 0x6d7aae
{
Step s(m,0x6d7aae,2);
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
// guest 0x6d7ab0
{
Step s(m,0x6d7ab0,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7ab7;
}
// guest 0x6d7ab2
{
Step s(m,0x6d7ab2,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x40u,32);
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
// guest 0x6d7ab5
{
Step s(m,0x6d7ab5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7aba;
}
L6d7ab7:
// guest 0x6d7ab7
{
Step s(m,0x6d7ab7,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x40u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7aba:
// guest 0x6d7aba
{
Step s(m,0x6d7aba,4);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x44u,32);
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
// guest 0x6d7abe
{
Step s(m,0x6d7abe,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7ad3;
}
// guest 0x6d7ac0
{
Step s(m,0x6d7ac0,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x44u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7ac3
{
Step s(m,0x6d7ac3,2);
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
// guest 0x6d7ac5
{
Step s(m,0x6d7ac5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7ad3;
}
// guest 0x6d7ac7
{
Step s(m,0x6d7ac7,2);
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
// guest 0x6d7ac9
{
Step s(m,0x6d7ac9,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7ad0;
}
// guest 0x6d7acb
{
Step s(m,0x6d7acb,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x44u,32);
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
// guest 0x6d7ace
{
Step s(m,0x6d7ace,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7ad3;
}
L6d7ad0:
// guest 0x6d7ad0
{
Step s(m,0x6d7ad0,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x44u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6d7ad3:
// guest 0x6d7ad3
{
Step s(m,0x6d7ad3,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x54u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7ad6
{
Step s(m,0x6d7ad6,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x6d7ad8
{
Step s(m,0x6d7ad8,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x54u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
s.put(4,4,bit_and(s.reg(4,4),t3,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d7adb
{
Step s(m,0x6d7adb,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(4,1),0x20u,8);
s.set_flag(519,sless(t2,0x0u,8));
s.set_flag(518,equal(t2,0x0u,8));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,8);
[[maybe_unused]] const Word t6=popcount(t5,8);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d7ade
{
Step s(m,0x6d7ade,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7b06;
}
// guest 0x6d7ae0
{
Step s(m,0x6d7ae0,4);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x28u,32);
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
// guest 0x6d7ae4
{
Step s(m,0x6d7ae4,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7b1f;
}
// guest 0x6d7ae6
{
Step s(m,0x6d7ae6,4);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x64u,32);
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
// guest 0x6d7aea
{
Step s(m,0x6d7aea,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7b1f;
}
// guest 0x6d7aec
{
Step s(m,0x6d7aec,4);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x3cu,32);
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
// guest 0x6d7af0
{
Step s(m,0x6d7af0,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7b1f;
}
// guest 0x6d7af2
{
Step s(m,0x6d7af2,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x28u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7af5
{
Step s(m,0x6d7af5,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x28u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6d7af8
{
Step s(m,0x6d7af8,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x64u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7afb
{
Step s(m,0x6d7afb,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x64u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6d7afe
{
Step s(m,0x6d7afe,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x3cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7b01
{
Step s(m,0x6d7b01,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x3cu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6d7b04
{
Step s(m,0x6d7b04,2);
s.retire();
goto L6d7b1f;
}
L6d7b06:
// guest 0x6d7b06
{
Step s(m,0x6d7b06,4);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x28u,32);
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
// guest 0x6d7b0a
{
Step s(m,0x6d7b0a,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7b1f;
}
// guest 0x6d7b0c
{
Step s(m,0x6d7b0c,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x28u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7b0f
{
Step s(m,0x6d7b0f,2);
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
// guest 0x6d7b11
{
Step s(m,0x6d7b11,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7b1f;
}
// guest 0x6d7b13
{
Step s(m,0x6d7b13,2);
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
// guest 0x6d7b15
{
Step s(m,0x6d7b15,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7b1c;
}
// guest 0x6d7b17
{
Step s(m,0x6d7b17,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x28u,32);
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
// guest 0x6d7b1a
{
Step s(m,0x6d7b1a,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7b1f;
}
L6d7b1c:
// guest 0x6d7b1c
{
Step s(m,0x6d7b1c,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x28u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d7b1f:
// guest 0x6d7b1f
{
Step s(m,0x6d7b1f,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x6d7b21
{
Step s(m,0x6d7b21,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x54u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
s.put(4,4,bit_and(s.reg(4,4),t3,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d7b24
{
Step s(m,0x6d7b24,2);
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
// guest 0x6d7b26
{
Step s(m,0x6d7b26,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(519));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7b5a;
}
// guest 0x6d7b28
{
Step s(m,0x6d7b28,4);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x6cu,32);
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
// guest 0x6d7b2c
{
Step s(m,0x6d7b2c,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7b41;
}
// guest 0x6d7b2e
{
Step s(m,0x6d7b2e,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x6cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7b31
{
Step s(m,0x6d7b31,2);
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
// guest 0x6d7b33
{
Step s(m,0x6d7b33,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7b41;
}
// guest 0x6d7b35
{
Step s(m,0x6d7b35,2);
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
// guest 0x6d7b37
{
Step s(m,0x6d7b37,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7b3e;
}
// guest 0x6d7b39
{
Step s(m,0x6d7b39,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x6cu,32);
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
// guest 0x6d7b3c
{
Step s(m,0x6d7b3c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7b41;
}
L6d7b3e:
// guest 0x6d7b3e
{
Step s(m,0x6d7b3e,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x6cu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d7b41:
// guest 0x6d7b41
{
Step s(m,0x6d7b41,4);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x70u,32);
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
// guest 0x6d7b45
{
Step s(m,0x6d7b45,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7b5a;
}
// guest 0x6d7b47
{
Step s(m,0x6d7b47,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x70u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7b4a
{
Step s(m,0x6d7b4a,2);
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
// guest 0x6d7b4c
{
Step s(m,0x6d7b4c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7b5a;
}
// guest 0x6d7b4e
{
Step s(m,0x6d7b4e,2);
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
// guest 0x6d7b50
{
Step s(m,0x6d7b50,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7b57;
}
// guest 0x6d7b52
{
Step s(m,0x6d7b52,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x70u,32);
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
// guest 0x6d7b55
{
Step s(m,0x6d7b55,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7b5a;
}
L6d7b57:
// guest 0x6d7b57
{
Step s(m,0x6d7b57,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x70u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d7b5a:
// guest 0x6d7b5a
{
Step s(m,0x6d7b5a,2);
s.put(4,4,s.reg(0,4));
s.retire();
}
// guest 0x6d7b5c
{
Step s(m,0x6d7b5c,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x54u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
s.put(4,4,bit_and(s.reg(4,4),t3,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t7=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d7b5f
{
Step s(m,0x6d7b5f,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t2=bit_and(s.reg(4,4),0x100u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d7b65
{
Step s(m,0x6d7b65,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7ca7;
}
// guest 0x6d7b6b
{
Step s(m,0x6d7b6b,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x88u,32);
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
// guest 0x6d7b72
{
Step s(m,0x6d7b72,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7b90;
}
// guest 0x6d7b74
{
Step s(m,0x6d7b74,6);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x88u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7b7a
{
Step s(m,0x6d7b7a,2);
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
// guest 0x6d7b7c
{
Step s(m,0x6d7b7c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7b90;
}
// guest 0x6d7b7e
{
Step s(m,0x6d7b7e,2);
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
// guest 0x6d7b80
{
Step s(m,0x6d7b80,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7b8a;
}
// guest 0x6d7b82
{
Step s(m,0x6d7b82,6);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x88u,32);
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
// guest 0x6d7b88
{
Step s(m,0x6d7b88,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7b90;
}
L6d7b8a:
// guest 0x6d7b8a
{
Step s(m,0x6d7b8a,6);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x88u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d7b90:
// guest 0x6d7b90
{
Step s(m,0x6d7b90,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8cu,32);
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
// guest 0x6d7b97
{
Step s(m,0x6d7b97,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7bb5;
}
// guest 0x6d7b99
{
Step s(m,0x6d7b99,6);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x8cu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7b9f
{
Step s(m,0x6d7b9f,2);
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
// guest 0x6d7ba1
{
Step s(m,0x6d7ba1,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7bb5;
}
// guest 0x6d7ba3
{
Step s(m,0x6d7ba3,2);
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
// guest 0x6d7ba5
{
Step s(m,0x6d7ba5,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7baf;
}
// guest 0x6d7ba7
{
Step s(m,0x6d7ba7,6);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x8cu,32);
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
// guest 0x6d7bad
{
Step s(m,0x6d7bad,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7bb5;
}
L6d7baf:
// guest 0x6d7baf
{
Step s(m,0x6d7baf,6);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8cu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d7bb5:
// guest 0x6d7bb5
{
Step s(m,0x6d7bb5,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x90u,32);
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
// guest 0x6d7bbc
{
Step s(m,0x6d7bbc,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7bda;
}
// guest 0x6d7bbe
{
Step s(m,0x6d7bbe,6);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x90u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7bc4
{
Step s(m,0x6d7bc4,2);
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
// guest 0x6d7bc6
{
Step s(m,0x6d7bc6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7bda;
}
// guest 0x6d7bc8
{
Step s(m,0x6d7bc8,2);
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
// guest 0x6d7bca
{
Step s(m,0x6d7bca,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7bd4;
}
// guest 0x6d7bcc
{
Step s(m,0x6d7bcc,6);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x90u,32);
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
// guest 0x6d7bd2
{
Step s(m,0x6d7bd2,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7bda;
}
L6d7bd4:
// guest 0x6d7bd4
{
Step s(m,0x6d7bd4,6);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x90u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d7bda:
// guest 0x6d7bda
{
Step s(m,0x6d7bda,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x94u,32);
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
// guest 0x6d7be1
{
Step s(m,0x6d7be1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7bff;
}
// guest 0x6d7be3
{
Step s(m,0x6d7be3,6);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x94u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7be9
{
Step s(m,0x6d7be9,2);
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
// guest 0x6d7beb
{
Step s(m,0x6d7beb,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7bff;
}
// guest 0x6d7bed
{
Step s(m,0x6d7bed,2);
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
// guest 0x6d7bef
{
Step s(m,0x6d7bef,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7bf9;
}
// guest 0x6d7bf1
{
Step s(m,0x6d7bf1,6);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x94u,32);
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
// guest 0x6d7bf7
{
Step s(m,0x6d7bf7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7bff;
}
L6d7bf9:
// guest 0x6d7bf9
{
Step s(m,0x6d7bf9,6);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x94u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d7bff:
// guest 0x6d7bff
{
Step s(m,0x6d7bff,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x98u,32);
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
// guest 0x6d7c06
{
Step s(m,0x6d7c06,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7c24;
}
// guest 0x6d7c08
{
Step s(m,0x6d7c08,6);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x98u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7c0e
{
Step s(m,0x6d7c0e,2);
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
// guest 0x6d7c10
{
Step s(m,0x6d7c10,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7c24;
}
// guest 0x6d7c12
{
Step s(m,0x6d7c12,2);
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
// guest 0x6d7c14
{
Step s(m,0x6d7c14,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7c1e;
}
// guest 0x6d7c16
{
Step s(m,0x6d7c16,6);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x98u,32);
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
// guest 0x6d7c1c
{
Step s(m,0x6d7c1c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7c24;
}
L6d7c1e:
// guest 0x6d7c1e
{
Step s(m,0x6d7c1e,6);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x98u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d7c24:
// guest 0x6d7c24
{
Step s(m,0x6d7c24,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xa4u,32);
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
// guest 0x6d7c2b
{
Step s(m,0x6d7c2b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7c49;
}
// guest 0x6d7c2d
{
Step s(m,0x6d7c2d,6);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0xa4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7c33
{
Step s(m,0x6d7c33,2);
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
// guest 0x6d7c35
{
Step s(m,0x6d7c35,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7c49;
}
// guest 0x6d7c37
{
Step s(m,0x6d7c37,2);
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
// guest 0x6d7c39
{
Step s(m,0x6d7c39,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7c43;
}
// guest 0x6d7c3b
{
Step s(m,0x6d7c3b,6);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0xa4u,32);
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
// guest 0x6d7c41
{
Step s(m,0x6d7c41,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7c49;
}
L6d7c43:
// guest 0x6d7c43
{
Step s(m,0x6d7c43,6);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xa4u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
L6d7c49:
// guest 0x6d7c49
{
Step s(m,0x6d7c49,3);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0x54u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7c4c
{
Step s(m,0x6d7c4c,5);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(0,4,bit_and(s.reg(0,4),0x4000u,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d7c51
{
Step s(m,0x6d7c51,6);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(4,4,bit_and(s.reg(4,4),0x4000u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6d7c57
{
Step s(m,0x6d7c57,2);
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
// guest 0x6d7c59
{
Step s(m,0x6d7c59,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7c84;
}
// guest 0x6d7c5b
{
Step s(m,0x6d7c5b,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xa0u,32);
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
// guest 0x6d7c62
{
Step s(m,0x6d7c62,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7ca7;
}
// guest 0x6d7c64
{
Step s(m,0x6d7c64,6);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0xa0u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7c6a
{
Step s(m,0x6d7c6a,2);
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
// guest 0x6d7c6c
{
Step s(m,0x6d7c6c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7ca7;
}
// guest 0x6d7c6e
{
Step s(m,0x6d7c6e,2);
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
// guest 0x6d7c70
{
Step s(m,0x6d7c70,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7c7a;
}
// guest 0x6d7c72
{
Step s(m,0x6d7c72,6);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0xa0u,32);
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
// guest 0x6d7c78
{
Step s(m,0x6d7c78,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7ca7;
}
L6d7c7a:
// guest 0x6d7c7a
{
Step s(m,0x6d7c7a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7c7b
{
Step s(m,0x6d7c7b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6d7c7c
{
Step s(m,0x6d7c7c,6);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xa0u,32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6d7c82
{
Step s(m,0x6d7c82,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6d7c83
{
Step s(m,0x6d7c83,1);
return s.ret(0);
}
L6d7c84:
// guest 0x6d7c84
{
Step s(m,0x6d7c84,2);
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
// guest 0x6d7c86
{
Step s(m,0x6d7c86,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7ca7;
}
// guest 0x6d7c88
{
Step s(m,0x6d7c88,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xa0u,32);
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
// guest 0x6d7c8f
{
Step s(m,0x6d7c8f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7ca7;
}
// guest 0x6d7c91
{
Step s(m,0x6d7c91,10);
[[maybe_unused]] const Word t0=add(s.reg(20,4),0xa0u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
[[maybe_unused]] const Word t2=t1;
s.set_flag(512,less(t2,0x7239c0u,32));
s.set_flag(516,((t2^0x7239c0u^(t2-0x7239c0u))>>4)&1);
s.set_flag(523,sborrow(t2,0x7239c0u,32));
[[maybe_unused]] const Word t5=sub(t2,0x7239c0u,32);
s.set_flag(519,sless(t5,0x0u,32));
s.set_flag(518,equal(t5,0x0u,32));
[[maybe_unused]] const Word t8=bit_and(t5,0xffu,32);
[[maybe_unused]] const Word t9=popcount(t8,32);
[[maybe_unused]] const Word t10=bit_and(t9,0x1u,8);
s.set_flag(514,equal(t10,0x0u,8));
s.retire();
}
// guest 0x6d7c9b
{
Step s(m,0x6d7c9b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7ca7;
}
// guest 0x6d7c9d
{
Step s(m,0x6d7c9d,10);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0xa0u,32);
[[maybe_unused]] const Word t1=0x6fefd0u;
s.store(t0,4,t1);
s.retire();
}
L6d7ca7:
// guest 0x6d7ca7
{
Step s(m,0x6d7ca7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d7ca8
{
Step s(m,0x6d7ca8,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6d7ca9
{
Step s(m,0x6d7ca9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6d7caa
{
Step s(m,0x6d7caa,1);
return s.ret(0);
}
}
Transfer fn_6d7d50(Machine& m,u32 pc){
switch(pc){
case 0x6d7d50:goto L6d7d50;
case 0x6d7d8a:goto L6d7d8a;
default: throw Fault{Stop::unknown_pc,pc};
}
L6d7d50:
// guest 0x6d7d50
{
Step s(m,0x6d7d50,6);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xb4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d7d56
{
Step s(m,0x6d7d56,2);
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
// guest 0x6d7d58
{
Step s(m,0x6d7d58,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7d8e;
}
// guest 0x6d7d5a
{
Step s(m,0x6d7d5a,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d7d5d
{
Step s(m,0x6d7d5d,3);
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
// guest 0x6d7d60
{
Step s(m,0x6d7d60,2);
const bool taken=s.flag(519)!=0;
s.retire();
if(taken) goto L6d7d8e;
}
// guest 0x6d7d62
{
Step s(m,0x6d7d62,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7d65
{
Step s(m,0x6d7d65,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d7d68
{
Step s(m,0x6d7d68,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d7d69
{
Step s(m,0x6d7d69,7);
s.put(16,4,s.reg(16,4));
s.retire();
}
L6d7d70:
// guest 0x6d7d70
{
Step s(m,0x6d7d70,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(28,4,t0);
s.retire();
}
// guest 0x6d7d72
{
Step s(m,0x6d7d72,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x8u,32);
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
// guest 0x6d7d75
{
Step s(m,0x6d7d75,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d7d83;
}
// guest 0x6d7d77
{
Step s(m,0x6d7d77,3);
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
// guest 0x6d7d7a
{
Step s(m,0x6d7d7a,3);
s.set_flag(512,less(s.reg(4,4),0x4u,32));
s.set_flag(516,((s.reg(4,4)^0x4u^(s.reg(4,4)-0x4u))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),0x4u,32));
s.put(4,4,sub(s.reg(4,4),0x4u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6d7d7d
{
Step s(m,0x6d7d7d,2);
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
// guest 0x6d7d7f
{
Step s(m,0x6d7d7f,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d7d70;
}
// guest 0x6d7d81
{
Step s(m,0x6d7d81,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6d7d82
{
Step s(m,0x6d7d82,1);
return s.ret(0);
}
L6d7d83:
// guest 0x6d7d83
{
Step s(m,0x6d7d83,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d7d84
{
Step s(m,0x6d7d84,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d7d85
{
Step s(m,0x6d7d85,5);
return s.call(0x6d7d50,0x703390,0x6d7d8a);
}
L6d7d8a:
// guest 0x6d7d8a
{
Step s(m,0x6d7d8a,3);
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
// guest 0x6d7d8d
{
Step s(m,0x6d7d8d,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
L6d7d8e:
// guest 0x6d7d8e
{
Step s(m,0x6d7d8e,1);
return s.ret(0);
}
}
Transfer fn_6d90e0(Machine& m,u32 pc){
switch(pc){
case 0x6d90e0:goto L6d90e0;
default: throw Fault{Stop::unknown_pc,pc};
}
L6d90e0:
// guest 0x6d90e0
{
Step s(m,0x6d90e0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d90e1
{
Step s(m,0x6d90e1,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x6d90e3
{
Step s(m,0x6d90e3,6);
[[maybe_unused]] const Word t0=s.load(0xa6c38cu,4);
s.set_flag(512,less(t0,s.reg(24,4),32));
s.set_flag(516,((t0^s.reg(24,4)^(t0-s.reg(24,4)))>>4)&1);
s.set_flag(523,sborrow(t0,s.reg(24,4),32));
[[maybe_unused]] const Word t3=sub(t0,s.reg(24,4),32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x6d90e9
{
Step s(m,0x6d90e9,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d911e;
}
// guest 0x6d90eb
{
Step s(m,0x6d90eb,6);
s.put(4,4,s.load(0xa155a8u,4));
s.retire();
}
// guest 0x6d90f1
{
Step s(m,0x6d90f1,2);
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
// guest 0x6d90f3
{
Step s(m,0x6d90f3,6);
s.store(0xa6c38cu,4,s.reg(24,4));
s.retire();
}
// guest 0x6d90f9
{
Step s(m,0x6d90f9,5);
s.put(8,4,0xa6c354u);
s.retire();
}
// guest 0x6d90fe
{
Step s(m,0x6d90fe,5);
s.put(0,4,0xa15590u);
s.retire();
}
// guest 0x6d9103
{
Step s(m,0x6d9103,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d9118;
}
L6d9105:
// guest 0x6d9105
{
Step s(m,0x6d9105,2);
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
// guest 0x6d9107
{
Step s(m,0x6d9107,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d910e;
}
// guest 0x6d9109
{
Step s(m,0x6d9109,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(8,4),4,t0);
s.retire();
}
// guest 0x6d910b
{
Step s(m,0x6d910b,3);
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
L6d910e:
// guest 0x6d910e
{
Step s(m,0x6d910e,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d9111
{
Step s(m,0x6d9111,3);
s.set_flag(512,carry(s.reg(0,4),0x1cu,32));
s.set_flag(516,((s.reg(0,4)^0x1cu^(s.reg(0,4)+0x1cu))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0x1cu,32));
s.put(0,4,add(s.reg(0,4),0x1cu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6d9114
{
Step s(m,0x6d9114,2);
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
// guest 0x6d9116
{
Step s(m,0x6d9116,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d9105;
}
L6d9118:
// guest 0x6d9118
{
Step s(m,0x6d9118,6);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(8,4),4,t0);
s.retire();
}
L6d911e:
// guest 0x6d911e
{
Step s(m,0x6d911e,6);
s.put(4,4,s.load(0xa6c354u,4));
s.retire();
}
// guest 0x6d9124
{
Step s(m,0x6d9124,2);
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
// guest 0x6d9126
{
Step s(m,0x6d9126,2);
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
// guest 0x6d9128
{
Step s(m,0x6d9128,5);
s.put(24,4,0xa6c354u);
s.retire();
}
// guest 0x6d912d
{
Step s(m,0x6d912d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d918f;
}
// guest 0x6d912f
{
Step s(m,0x6d912f,1);
s.retire();
}
L6d9130:
// guest 0x6d9130
{
Step s(m,0x6d9130,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d9133
{
Step s(m,0x6d9133,6);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(t0,0x168u,32));
s.set_flag(516,((t0^0x168u^(t0-0x168u))>>4)&1);
s.set_flag(523,sborrow(t0,0x168u,32));
[[maybe_unused]] const Word t3=sub(t0,0x168u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x6d9139
{
Step s(m,0x6d9139,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L6d9146;
}
// guest 0x6d913b
{
Step s(m,0x6d913b,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x34u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d913e
{
Step s(m,0x6d913e,6);
s.set_flag(512,less(s.reg(4,4),0x168u,32));
s.set_flag(516,((s.reg(4,4)^0x168u^(s.reg(4,4)-0x168u))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),0x168u,32));
s.put(4,4,sub(s.reg(4,4),0x168u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6d9144
{
Step s(m,0x6d9144,2);
s.retire();
goto L6d916e;
}
L6d9146:
// guest 0x6d9146
{
Step s(m,0x6d9146,6);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(t0,0x15cu,32));
s.set_flag(516,((t0^0x15cu^(t0-0x15cu))>>4)&1);
s.set_flag(523,sborrow(t0,0x15cu,32));
[[maybe_unused]] const Word t3=sub(t0,0x15cu,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x6d914c
{
Step s(m,0x6d914c,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L6d9159;
}
// guest 0x6d914e
{
Step s(m,0x6d914e,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x38u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d9151
{
Step s(m,0x6d9151,6);
s.set_flag(512,less(s.reg(4,4),0x15cu,32));
s.set_flag(516,((s.reg(4,4)^0x15cu^(s.reg(4,4)-0x15cu))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),0x15cu,32));
s.put(4,4,sub(s.reg(4,4),0x15cu,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6d9157
{
Step s(m,0x6d9157,2);
s.retire();
goto L6d916e;
}
L6d9159:
// guest 0x6d9159
{
Step s(m,0x6d9159,6);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.set_flag(512,less(t0,0xc0u,32));
s.set_flag(516,((t0^0xc0u^(t0-0xc0u))>>4)&1);
s.set_flag(523,sborrow(t0,0xc0u,32));
[[maybe_unused]] const Word t3=sub(t0,0xc0u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x6d915f
{
Step s(m,0x6d915f,2);
const bool taken=s.flag(512)!=0;
s.retire();
if(taken) goto L6d916c;
}
// guest 0x6d9161
{
Step s(m,0x6d9161,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x30u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d9164
{
Step s(m,0x6d9164,6);
s.set_flag(512,less(s.reg(4,4),0xc0u,32));
s.set_flag(516,((s.reg(4,4)^0xc0u^(s.reg(4,4)-0xc0u))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),0xc0u,32));
s.put(4,4,sub(s.reg(4,4),0xc0u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6d916a
{
Step s(m,0x6d916a,2);
s.retire();
goto L6d916e;
}
L6d916c:
// guest 0x6d916c
{
Step s(m,0x6d916c,2);
s.put(8,4,s.reg(28,4));
s.retire();
}
L6d916e:
// guest 0x6d916e
{
Step s(m,0x6d916e,2);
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
// guest 0x6d9170
{
Step s(m,0x6d9170,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d9181;
}
// guest 0x6d9172
{
Step s(m,0x6d9172,2);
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
// guest 0x6d9174
{
Step s(m,0x6d9174,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d9181;
}
// guest 0x6d9176
{
Step s(m,0x6d9176,3);
[[maybe_unused]] const Word t0=s.load(s.reg(8,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0x0u,32));
s.set_flag(516,((t1^0x0u^(t1-0x0u))>>4)&1);
s.set_flag(523,sborrow(t1,0x0u,32));
[[maybe_unused]] const Word t4=sub(t1,0x0u,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x6d9179
{
Step s(m,0x6d9179,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d9181;
}
// guest 0x6d917b
{
Step s(m,0x6d917b,2);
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
// guest 0x6d917d
{
Step s(m,0x6d917d,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d918d;
}
// guest 0x6d917f
{
Step s(m,0x6d917f,2);
s.put(0,4,s.reg(8,4));
s.retire();
}
L6d9181:
// guest 0x6d9181
{
Step s(m,0x6d9181,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d9184
{
Step s(m,0x6d9184,3);
s.set_flag(512,carry(s.reg(24,4),0x4u,32));
s.set_flag(516,((s.reg(24,4)^0x4u^(s.reg(24,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x4u,32));
s.put(24,4,add(s.reg(24,4),0x4u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6d9187
{
Step s(m,0x6d9187,2);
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
// guest 0x6d9189
{
Step s(m,0x6d9189,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d9130;
}
// guest 0x6d918b
{
Step s(m,0x6d918b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d918c
{
Step s(m,0x6d918c,1);
return s.ret(0);
}
L6d918d:
// guest 0x6d918d
{
Step s(m,0x6d918d,2);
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
L6d918f:
// guest 0x6d918f
{
Step s(m,0x6d918f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d9190
{
Step s(m,0x6d9190,1);
return s.ret(0);
}
}
Transfer fn_6d9320(Machine& m,u32 pc){
switch(pc){
case 0x6d9320:goto L6d9320;
case 0x6d9336:goto L6d9336;
default: throw Fault{Stop::unknown_pc,pc};
}
L6d9320:
// guest 0x6d9320
{
Step s(m,0x6d9320,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d9321
{
Step s(m,0x6d9321,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6d9325
{
Step s(m,0x6d9325,2);
[[maybe_unused]] const Word t0=s.load(s.reg(24,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x6d9327
{
Step s(m,0x6d9327,2);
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
// guest 0x6d9329
{
Step s(m,0x6d9329,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d9344;
}
// guest 0x6d932b
{
Step s(m,0x6d932b,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d932c
{
Step s(m,0x6d932c,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
L6d9330:
// guest 0x6d9330
{
Step s(m,0x6d9330,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d9331
{
Step s(m,0x6d9331,5);
return s.call(0x6d9320,0x6d91a0,0x6d9336);
}
L6d9336:
// guest 0x6d9336
{
Step s(m,0x6d9336,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d9339
{
Step s(m,0x6d9339,3);
s.set_flag(512,carry(s.reg(24,4),0x4u,32));
s.set_flag(516,((s.reg(24,4)^0x4u^(s.reg(24,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x4u,32));
s.put(24,4,add(s.reg(24,4),0x4u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6d933c
{
Step s(m,0x6d933c,3);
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
// guest 0x6d933f
{
Step s(m,0x6d933f,2);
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
// guest 0x6d9341
{
Step s(m,0x6d9341,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d9330;
}
// guest 0x6d9343
{
Step s(m,0x6d9343,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
L6d9344:
// guest 0x6d9344
{
Step s(m,0x6d9344,2);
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
// guest 0x6d9346
{
Step s(m,0x6d9346,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d9347
{
Step s(m,0x6d9347,1);
return s.ret(0);
}
}
Transfer fn_6d9980(Machine& m,u32 pc){
switch(pc){
case 0x6d9980:goto L6d9980;
case 0x6d999d:goto L6d999d;
case 0x6d99ca:goto L6d99ca;
case 0x6d99f2:goto L6d99f2;
default: throw Fault{Stop::unknown_pc,pc};
}
L6d9980:
// guest 0x6d9980
{
Step s(m,0x6d9980,3);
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
// guest 0x6d9983
{
Step s(m,0x6d9983,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d9987
{
Step s(m,0x6d9987,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d9988
{
Step s(m,0x6d9988,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d9989
{
Step s(m,0x6d9989,5);
[[maybe_unused]] const Word t0=0x8cfd24u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d998e
{
Step s(m,0x6d998e,8);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=0x0u;
s.store(t0,4,t1);
s.retire();
}
// guest 0x6d9996
{
Step s(m,0x6d9996,2);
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
// guest 0x6d9998
{
Step s(m,0x6d9998,5);
return s.call(0x6d9980,0x6e5c00,0x6d999d);
}
L6d999d:
// guest 0x6d999d
{
Step s(m,0x6d999d,3);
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
// guest 0x6d99a0
{
Step s(m,0x6d99a0,2);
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
// guest 0x6d99a2
{
Step s(m,0x6d99a2,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d99ac;
}
L6d99a4:
// guest 0x6d99a4
{
Step s(m,0x6d99a4,3);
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
// guest 0x6d99a7
{
Step s(m,0x6d99a7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d99a8
{
Step s(m,0x6d99a8,3);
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
// guest 0x6d99ab
{
Step s(m,0x6d99ab,1);
return s.ret(0);
}
L6d99ac:
// guest 0x6d99ac
{
Step s(m,0x6d99ac,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d99b0
{
Step s(m,0x6d99b0,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(4,4,t0);
s.retire();
}
// guest 0x6d99b4
{
Step s(m,0x6d99b4,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d99b5
{
Step s(m,0x6d99b5,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6d99b9
{
Step s(m,0x6d99b9,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d99ba
{
Step s(m,0x6d99ba,5);
[[maybe_unused]] const Word t0=0xa15380u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d99bf
{
Step s(m,0x6d99bf,5);
[[maybe_unused]] const Word t0=0x8d13b4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d99c4
{
Step s(m,0x6d99c4,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d99c5
{
Step s(m,0x6d99c5,5);
return s.call(0x6d9980,0x6e7c80,0x6d99ca);
}
L6d99ca:
// guest 0x6d99ca
{
Step s(m,0x6d99ca,3);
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
// guest 0x6d99cd
{
Step s(m,0x6d99cd,2);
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
// guest 0x6d99cf
{
Step s(m,0x6d99cf,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d99a4;
}
// guest 0x6d99d1
{
Step s(m,0x6d99d1,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d99d2
{
Step s(m,0x6d99d2,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6d99d6
{
Step s(m,0x6d99d6,6);
[[maybe_unused]] const Word t0=s.reg(28,4);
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
// guest 0x6d99dc
{
Step s(m,0x6d99dc,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d99e4;
}
// guest 0x6d99de
{
Step s(m,0x6d99de,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6d99e2
{
Step s(m,0x6d99e2,2);
s.retire();
goto L6d9a0b;
}
L6d99e4:
// guest 0x6d99e4
{
Step s(m,0x6d99e4,2);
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
// guest 0x6d99e6
{
Step s(m,0x6d99e6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6d9a0b;
}
// guest 0x6d99e8
{
Step s(m,0x6d99e8,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d99ec
{
Step s(m,0x6d99ec,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6d99ed
{
Step s(m,0x6d99ed,5);
return s.call(0x6d9980,0x6d9800,0x6d99f2);
}
L6d99f2:
// guest 0x6d99f2
{
Step s(m,0x6d99f2,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x6d99f4
{
Step s(m,0x6d99f4,3);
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
// guest 0x6d99f7
{
Step s(m,0x6d99f7,2);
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
// guest 0x6d99f9
{
Step s(m,0x6d99f9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6d9a04;
}
// guest 0x6d99fb
{
Step s(m,0x6d99fb,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6d99fc
{
Step s(m,0x6d99fc,3);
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
// guest 0x6d99ff
{
Step s(m,0x6d99ff,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d9a00
{
Step s(m,0x6d9a00,3);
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
// guest 0x6d9a03
{
Step s(m,0x6d9a03,1);
return s.ret(0);
}
L6d9a04:
// guest 0x6d9a04
{
Step s(m,0x6d9a04,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d9a08
{
Step s(m,0x6d9a08,3);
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
L6d9a0b:
// guest 0x6d9a0b
{
Step s(m,0x6d9a0b,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d9a0f
{
Step s(m,0x6d9a0f,3);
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
// guest 0x6d9a12
{
Step s(m,0x6d9a12,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6d9a16
{
Step s(m,0x6d9a16,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6d9a1a
{
Step s(m,0x6d9a1a,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6d9a1e
{
Step s(m,0x6d9a1e,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x10u,32);
[[maybe_unused]] const Word t1=s.reg(24,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6d9a21
{
Step s(m,0x6d9a21,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6d9a22
{
Step s(m,0x6d9a22,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.reg(8,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6d9a25
{
Step s(m,0x6d9a25,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6d9a28
{
Step s(m,0x6d9a28,2);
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
// guest 0x6d9a2a
{
Step s(m,0x6d9a2a,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6d9a2b
{
Step s(m,0x6d9a2b,3);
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
// guest 0x6d9a2e
{
Step s(m,0x6d9a2e,1);
return s.ret(0);
}
}
Transfer fn_6dcb10(Machine& m,u32 pc){
switch(pc){
case 0x6dcb10:goto L6dcb10;
case 0x6dcb18:goto L6dcb18;
case 0x6dcb96:goto L6dcb96;
case 0x6dcbb4:goto L6dcbb4;
default: throw Fault{Stop::unknown_pc,pc};
}
L6dcb10:
// guest 0x6dcb10
{
Step s(m,0x6dcb10,3);
s.set_flag(512,less(s.reg(16,4),0x28u,32));
s.set_flag(516,((s.reg(16,4)^0x28u^(s.reg(16,4)-0x28u))>>4)&1);
s.set_flag(523,sborrow(s.reg(16,4),0x28u,32));
s.put(16,4,sub(s.reg(16,4),0x28u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6dcb13
{
Step s(m,0x6dcb13,5);
return s.call(0x6dcb10,0x6d9370,0x6dcb18);
}
L6dcb18:
// guest 0x6dcb18
{
Step s(m,0x6dcb18,7);
[[maybe_unused]] const Word t0=s.load(0xa15590u,4);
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
// guest 0x6dcb1f
{
Step s(m,0x6dcb1f,3);
s.put(4,4,s.reg(16,4));
s.retire();
}
// guest 0x6dcb22
{
Step s(m,0x6dcb22,5);
s.put(0,4,0xa15590u);
s.retire();
}
// guest 0x6dcb27
{
Step s(m,0x6dcb27,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6dcb42;
}
// guest 0x6dcb29
{
Step s(m,0x6dcb29,7);
s.put(16,4,s.reg(16,4));
s.retire();
}
L6dcb30:
// guest 0x6dcb30
{
Step s(m,0x6dcb30,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x18u,32);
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
// guest 0x6dcb33
{
Step s(m,0x6dcb33,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dcb3a;
}
// guest 0x6dcb35
{
Step s(m,0x6dcb35,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(4,4),4,t0);
s.retire();
}
// guest 0x6dcb37
{
Step s(m,0x6dcb37,3);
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
L6dcb3a:
// guest 0x6dcb3a
{
Step s(m,0x6dcb3a,3);
s.set_flag(512,carry(s.reg(0,4),0x1cu,32));
s.set_flag(516,((s.reg(0,4)^0x1cu^(s.reg(0,4)+0x1cu))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0x1cu,32));
s.put(0,4,add(s.reg(0,4),0x1cu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6dcb3d
{
Step s(m,0x6dcb3d,3);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0x0u,32));
s.set_flag(516,((t1^0x0u^(t1-0x0u))>>4)&1);
s.set_flag(523,sborrow(t1,0x0u,32));
[[maybe_unused]] const Word t4=sub(t1,0x0u,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x6dcb40
{
Step s(m,0x6dcb40,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dcb30;
}
L6dcb42:
// guest 0x6dcb42
{
Step s(m,0x6dcb42,6);
[[maybe_unused]] const Word t0=0x0u;
s.store(s.reg(4,4),4,t0);
s.retire();
}
// guest 0x6dcb48
{
Step s(m,0x6dcb48,4);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0x0u,32));
s.set_flag(516,((t1^0x0u^(t1-0x0u))>>4)&1);
s.set_flag(523,sborrow(t1,0x0u,32));
[[maybe_unused]] const Word t4=sub(t1,0x0u,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x6dcb4c
{
Step s(m,0x6dcb4c,3);
s.put(4,4,s.reg(16,4));
s.retire();
}
// guest 0x6dcb4f
{
Step s(m,0x6dcb4f,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6dcb80;
}
L6dcb51:
// guest 0x6dcb51
{
Step s(m,0x6dcb51,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x6dcb53
{
Step s(m,0x6dcb53,5);
s.set_flag(512,less(s.reg(0,4),0xa15590u,32));
s.set_flag(516,((s.reg(0,4)^0xa15590u^(s.reg(0,4)-0xa15590u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa15590u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa15590u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6dcb58
{
Step s(m,0x6dcb58,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6dcb5b
{
Step s(m,0x6dcb5b,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dcb6f;
}
// guest 0x6dcb5d
{
Step s(m,0x6dcb5d,3);
s.put(4,4,s.reg(4,4));
s.retire();
}
L6dcb60:
// guest 0x6dcb60
{
Step s(m,0x6dcb60,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xffffffe8u,32);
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
// guest 0x6dcb63
{
Step s(m,0x6dcb63,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dcb6f;
}
// guest 0x6dcb65
{
Step s(m,0x6dcb65,3);
s.set_flag(512,less(s.reg(0,4),0x1cu,32));
s.set_flag(516,((s.reg(0,4)^0x1cu^(s.reg(0,4)-0x1cu))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0x1cu,32));
s.put(0,4,sub(s.reg(0,4),0x1cu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6dcb68
{
Step s(m,0x6dcb68,5);
s.set_flag(512,less(s.reg(0,4),0xa15590u,32));
s.set_flag(516,((s.reg(0,4)^0xa15590u^(s.reg(0,4)-0xa15590u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa15590u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa15590u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6dcb6d
{
Step s(m,0x6dcb6d,2);
[[maybe_unused]] const Word t0=bool_or(s.flag(512),s.flag(518));
[[maybe_unused]] const Word t1=bool_negate(t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6dcb60;
}
L6dcb6f:
// guest 0x6dcb6f
{
Step s(m,0x6dcb6f,2);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.store(s.reg(4,4),4,t0);
s.retire();
}
// guest 0x6dcb71
{
Step s(m,0x6dcb71,3);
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
// guest 0x6dcb74
{
Step s(m,0x6dcb74,3);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,0x0u,32));
s.set_flag(516,((t1^0x0u^(t1-0x0u))>>4)&1);
s.set_flag(523,sborrow(t1,0x0u,32));
[[maybe_unused]] const Word t4=sub(t1,0x0u,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x6dcb77
{
Step s(m,0x6dcb77,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dcb51;
}
// guest 0x6dcb79
{
Step s(m,0x6dcb79,3);
[[maybe_unused]] const Word t0=s.load(s.reg(16,4),4);
s.put(0,4,t0);
s.retire();
}
// guest 0x6dcb7c
{
Step s(m,0x6dcb7c,2);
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
// guest 0x6dcb7e
{
Step s(m,0x6dcb7e,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dcb86;
}
L6dcb80:
// guest 0x6dcb80
{
Step s(m,0x6dcb80,2);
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
// guest 0x6dcb82
{
Step s(m,0x6dcb82,3);
s.set_flag(512,carry(s.reg(16,4),0x28u,32));
s.set_flag(516,((s.reg(16,4)^0x28u^(s.reg(16,4)+0x28u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x28u,32));
s.put(16,4,add(s.reg(16,4),0x28u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6dcb85
{
Step s(m,0x6dcb85,1);
return s.ret(0);
}
L6dcb86:
// guest 0x6dcb86
{
Step s(m,0x6dcb86,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dcb87
{
Step s(m,0x6dcb87,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(24,4,t0);
s.retire();
}
// guest 0x6dcb8b
{
Step s(m,0x6dcb8b,2);
s.retire();
goto L6dcb90;
}
L6dcb90:
// guest 0x6dcb90
{
Step s(m,0x6dcb90,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dcb91
{
Step s(m,0x6dcb91,5);
return s.call(0x6dcb10,0x6d91a0,0x6dcb96);
}
L6dcb96:
// guest 0x6dcb96
{
Step s(m,0x6dcb96,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6dcb99
{
Step s(m,0x6dcb99,3);
s.set_flag(512,carry(s.reg(24,4),0x4u,32));
s.set_flag(516,((s.reg(24,4)^0x4u^(s.reg(24,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x4u,32));
s.put(24,4,add(s.reg(24,4),0x4u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6dcb9c
{
Step s(m,0x6dcb9c,3);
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
// guest 0x6dcb9f
{
Step s(m,0x6dcb9f,2);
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
// guest 0x6dcba1
{
Step s(m,0x6dcba1,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dcb90;
}
// guest 0x6dcba3
{
Step s(m,0x6dcba3,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
s.put(0,4,t0);
s.retire();
}
// guest 0x6dcba7
{
Step s(m,0x6dcba7,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dcba8
{
Step s(m,0x6dcba8,5);
[[maybe_unused]] const Word t0=0x6d9320u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dcbad
{
Step s(m,0x6dcbad,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dcbae
{
Step s(m,0x6dcbae,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dcbaf
{
Step s(m,0x6dcbaf,5);
return s.call(0x6dcb10,0x6d93f0,0x6dcbb4);
}
L6dcbb4:
// guest 0x6dcbb4
{
Step s(m,0x6dcbb4,3);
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
// guest 0x6dcbb7
{
Step s(m,0x6dcbb7,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6dcbb8
{
Step s(m,0x6dcbb8,3);
s.set_flag(512,carry(s.reg(16,4),0x28u,32));
s.set_flag(516,((s.reg(16,4)^0x28u^(s.reg(16,4)+0x28u))>>4)&1);
s.set_flag(523,scarry(s.reg(16,4),0x28u,32));
s.put(16,4,add(s.reg(16,4),0x28u,32));
s.set_flag(519,sless(s.reg(16,4),0x0u,32));
s.set_flag(518,equal(s.reg(16,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(16,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6dcbbb
{
Step s(m,0x6dcbbb,1);
return s.ret(0);
}
}
Transfer fn_6dcca0(Machine& m,u32 pc){
switch(pc){
case 0x6dcca0:goto L6dcca0;
case 0x6dcce7:goto L6dcce7;
case 0x6dcd01:goto L6dcd01;
case 0x6dcd1c:goto L6dcd1c;
case 0x6dcd2f:goto L6dcd2f;
case 0x6dcd40:goto L6dcd40;
case 0x6dcd4e:goto L6dcd4e;
case 0x6dcd8e:goto L6dcd8e;
case 0x6dcdab:goto L6dcdab;
case 0x6dcdc9:goto L6dcdc9;
default: throw Fault{Stop::unknown_pc,pc};
}
L6dcca0:
// guest 0x6dcca0
{
Step s(m,0x6dcca0,3);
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
// guest 0x6dcca3
{
Step s(m,0x6dcca3,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6dcca6
{
Step s(m,0x6dcca6,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dcca7
{
Step s(m,0x6dcca7,1);
[[maybe_unused]] const Word t0=s.reg(20,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dcca8
{
Step s(m,0x6dcca8,2);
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
// guest 0x6dccaa
{
Step s(m,0x6dccaa,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dccab
{
Step s(m,0x6dccab,2);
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
// guest 0x6dccad
{
Step s(m,0x6dccad,2);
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
// guest 0x6dccaf
{
Step s(m,0x6dccaf,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dccb0
{
Step s(m,0x6dccb0,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6dccb4
{
Step s(m,0x6dccb4,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(12,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6dccb8
{
Step s(m,0x6dccb8,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6dcd7d;
}
// guest 0x6dccbe
{
Step s(m,0x6dccbe,3);
s.set_flag(512,carry(s.reg(0,4),0xcu,32));
s.set_flag(516,((s.reg(0,4)^0xcu^(s.reg(0,4)+0xcu))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),0xcu,32));
s.put(0,4,add(s.reg(0,4),0xcu,32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6dccc1
{
Step s(m,0x6dccc1,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
L6dccc5:
// guest 0x6dccc5
{
Step s(m,0x6dccc5,2);
[[maybe_unused]] const Word t0=s.load(s.reg(0,4),4);
s.put(28,4,t0);
s.retire();
}
// guest 0x6dccc7
{
Step s(m,0x6dccc7,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6dccca
{
Step s(m,0x6dccca,5);
s.set_flag(512,less(s.reg(0,4),0xa1e968u,32));
s.set_flag(516,((s.reg(0,4)^0xa1e968u^(s.reg(0,4)-0xa1e968u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa1e968u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa1e968u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6dcccf
{
Step s(m,0x6dcccf,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6dcd59;
}
// guest 0x6dccd5
{
Step s(m,0x6dccd5,5);
s.set_flag(512,less(s.reg(0,4),0xa15380u,32));
s.set_flag(516,((s.reg(0,4)^0xa15380u^(s.reg(0,4)-0xa15380u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa15380u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa15380u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6dccda
{
Step s(m,0x6dccda,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6dccf2;
}
// guest 0x6dccdc
{
Step s(m,0x6dccdc,5);
[[maybe_unused]] const Word t0=0xa15380u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dcce1
{
Step s(m,0x6dcce1,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dcce2
{
Step s(m,0x6dcce2,5);
return s.call(0x6dcca0,0x6d5670,0x6dcce7);
}
L6dcce7:
// guest 0x6dcce7
{
Step s(m,0x6dcce7,3);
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
// guest 0x6dccea
{
Step s(m,0x6dccea,2);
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
// guest 0x6dccec
{
Step s(m,0x6dccec,6);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6dcd9b;
}
L6dccf2:
// guest 0x6dccf2
{
Step s(m,0x6dccf2,7);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x84u,32);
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
// guest 0x6dccf9
{
Step s(m,0x6dccf9,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dcd0c;
}
// guest 0x6dccfb
{
Step s(m,0x6dccfb,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dccfc
{
Step s(m,0x6dccfc,5);
return s.call(0x6dcca0,0x6da5c0,0x6dcd01);
}
L6dcd01:
// guest 0x6dcd01
{
Step s(m,0x6dcd01,3);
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
// guest 0x6dcd04
{
Step s(m,0x6dcd04,2);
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
// guest 0x6dcd06
{
Step s(m,0x6dcd06,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dcdae;
}
L6dcd0c:
// guest 0x6dcd0c
{
Step s(m,0x6dcd0c,6);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x80u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6dcd12
{
Step s(m,0x6dcd12,2);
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
// guest 0x6dcd14
{
Step s(m,0x6dcd14,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6dcd23;
}
// guest 0x6dcd16
{
Step s(m,0x6dcd16,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dcd17
{
Step s(m,0x6dcd17,5);
return s.call(0x6dcca0,0x6d5e30,0x6dcd1c);
}
L6dcd1c:
// guest 0x6dcd1c
{
Step s(m,0x6dcd1c,3);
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
// guest 0x6dcd1f
{
Step s(m,0x6dcd1f,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x6dcd21
{
Step s(m,0x6dcd21,2);
s.retire();
goto L6dcd28;
}
L6dcd23:
// guest 0x6dcd23
{
Step s(m,0x6dcd23,5);
s.put(24,4,0xa15498u);
s.retire();
}
L6dcd28:
// guest 0x6dcd28
{
Step s(m,0x6dcd28,2);
s.put(0,4,s.reg(28,4));
s.retire();
}
// guest 0x6dcd2a
{
Step s(m,0x6dcd2a,5);
return s.call(0x6dcca0,0x6d5db0,0x6dcd2f);
}
L6dcd2f:
// guest 0x6dcd2f
{
Step s(m,0x6dcd2f,2);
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
// guest 0x6dcd31
{
Step s(m,0x6dcd31,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6dcd35;
}
// guest 0x6dcd33
{
Step s(m,0x6dcd33,2);
s.put(24,4,s.reg(28,4));
s.retire();
}
L6dcd35:
// guest 0x6dcd35
{
Step s(m,0x6dcd35,2);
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
// guest 0x6dcd37
{
Step s(m,0x6dcd37,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6dcd55;
}
// guest 0x6dcd39
{
Step s(m,0x6dcd39,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dcd3a
{
Step s(m,0x6dcd3a,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dcd3b
{
Step s(m,0x6dcd3b,5);
return s.call(0x6dcca0,0x6d5670,0x6dcd40);
}
L6dcd40:
// guest 0x6dcd40
{
Step s(m,0x6dcd40,3);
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
// guest 0x6dcd43
{
Step s(m,0x6dcd43,2);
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
// guest 0x6dcd45
{
Step s(m,0x6dcd45,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dcd59;
}
// guest 0x6dcd47
{
Step s(m,0x6dcd47,1);
[[maybe_unused]] const Word t0=s.reg(12,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dcd48
{
Step s(m,0x6dcd48,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dcd49
{
Step s(m,0x6dcd49,5);
return s.call(0x6dcca0,0x6d5670,0x6dcd4e);
}
L6dcd4e:
// guest 0x6dcd4e
{
Step s(m,0x6dcd4e,3);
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
// guest 0x6dcd51
{
Step s(m,0x6dcd51,2);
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
// guest 0x6dcd53
{
Step s(m,0x6dcd53,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6dcdb8;
}
L6dcd55:
// guest 0x6dcd55
{
Step s(m,0x6dcd55,2);
s.put(20,4,s.reg(28,4));
s.retire();
}
// guest 0x6dcd57
{
Step s(m,0x6dcd57,2);
s.put(12,4,s.reg(24,4));
s.retire();
}
L6dcd59:
// guest 0x6dcd59
{
Step s(m,0x6dcd59,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6dcd5d
{
Step s(m,0x6dcd5d,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6dcd61
{
Step s(m,0x6dcd61,3);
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
// guest 0x6dcd64
{
Step s(m,0x6dcd64,3);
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
// guest 0x6dcd67
{
Step s(m,0x6dcd67,4);
[[maybe_unused]] const Word t0=add(0x18u,s.reg(16,4),32);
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
// guest 0x6dcd6b
{
Step s(m,0x6dcd6b,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6dcd6f
{
Step s(m,0x6dcd6f,4);
[[maybe_unused]] const Word t0=add(0x14u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.reg(0,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6dcd73
{
Step s(m,0x6dcd73,6);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dccc5;
}
// guest 0x6dcd79
{
Step s(m,0x6dcd79,2);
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
// guest 0x6dcd7b
{
Step s(m,0x6dcd7b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dcd91;
}
L6dcd7d:
// guest 0x6dcd7d
{
Step s(m,0x6dcd7d,6);
s.put(8,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x6dcd83
{
Step s(m,0x6dcd83,5);
[[maybe_unused]] const Word t0=0x8d1730u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dcd88
{
Step s(m,0x6dcd88,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dcd89
{
Step s(m,0x6dcd89,5);
return s.call(0x6dcca0,0x6e0f80,0x6dcd8e);
}
L6dcd8e:
// guest 0x6dcd8e
{
Step s(m,0x6dcd8e,3);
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
L6dcd91:
// guest 0x6dcd91
{
Step s(m,0x6dcd91,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6dcd92
{
Step s(m,0x6dcd92,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6dcd93
{
Step s(m,0x6dcd93,2);
s.put(0,4,s.reg(20,4));
s.retire();
}
// guest 0x6dcd95
{
Step s(m,0x6dcd95,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6dcd96
{
Step s(m,0x6dcd96,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6dcd97
{
Step s(m,0x6dcd97,3);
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
// guest 0x6dcd9a
{
Step s(m,0x6dcd9a,1);
return s.ret(0);
}
L6dcd9b:
// guest 0x6dcd9b
{
Step s(m,0x6dcd9b,5);
s.put(0,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x6dcda0
{
Step s(m,0x6dcda0,5);
[[maybe_unused]] const Word t0=0x8d171cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dcda5
{
Step s(m,0x6dcda5,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dcda6
{
Step s(m,0x6dcda6,5);
return s.call(0x6dcca0,0x6e0f80,0x6dcdab);
}
L6dcdab:
// guest 0x6dcdab
{
Step s(m,0x6dcdab,3);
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
L6dcdae:
// guest 0x6dcdae
{
Step s(m,0x6dcdae,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6dcdaf
{
Step s(m,0x6dcdaf,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6dcdb0
{
Step s(m,0x6dcdb0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6dcdb1
{
Step s(m,0x6dcdb1,2);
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
// guest 0x6dcdb3
{
Step s(m,0x6dcdb3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6dcdb4
{
Step s(m,0x6dcdb4,3);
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
// guest 0x6dcdb7
{
Step s(m,0x6dcdb7,1);
return s.ret(0);
}
L6dcdb8:
// guest 0x6dcdb8
{
Step s(m,0x6dcdb8,6);
s.put(4,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x6dcdbe
{
Step s(m,0x6dcdbe,5);
[[maybe_unused]] const Word t0=0x8d16ecu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dcdc3
{
Step s(m,0x6dcdc3,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dcdc4
{
Step s(m,0x6dcdc4,5);
return s.call(0x6dcca0,0x6e0f80,0x6dcdc9);
}
L6dcdc9:
// guest 0x6dcdc9
{
Step s(m,0x6dcdc9,3);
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
// guest 0x6dcdcc
{
Step s(m,0x6dcdcc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6dcdcd
{
Step s(m,0x6dcdcd,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6dcdce
{
Step s(m,0x6dcdce,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(20,4,t1);
s.retire();
}
// guest 0x6dcdcf
{
Step s(m,0x6dcdcf,2);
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
// guest 0x6dcdd1
{
Step s(m,0x6dcdd1,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(12,4,t1);
s.retire();
}
// guest 0x6dcdd2
{
Step s(m,0x6dcdd2,3);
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
// guest 0x6dcdd5
{
Step s(m,0x6dcdd5,1);
return s.ret(0);
}
}
Transfer fn_6de2d0(Machine& m,u32 pc){
switch(pc){
case 0x6de2d0:goto L6de2d0;
default: throw Fault{Stop::unknown_pc,pc};
}
L6de2d0:
// guest 0x6de2d0
{
Step s(m,0x6de2d0,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6de2d4
{
Step s(m,0x6de2d4,1);
return s.ret(0);
}
}
Transfer fn_6de5b0(Machine& m,u32 pc){
switch(pc){
case 0x6de5b0:goto L6de5b0;
default: throw Fault{Stop::unknown_pc,pc};
}
L6de5b0:
// guest 0x6de5b0
{
Step s(m,0x6de5b0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6de5b1
{
Step s(m,0x6de5b1,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6de5b5
{
Step s(m,0x6de5b5,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6de5b8
{
Step s(m,0x6de5b8,7);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x54u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,4);
[[maybe_unused]] const Word t4=bit_and(t3,0x100u,32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6de5bf
{
Step s(m,0x6de5bf,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6de5c5;
}
L6de5c1:
// guest 0x6de5c1
{
Step s(m,0x6de5c1,2);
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
// guest 0x6de5c3
{
Step s(m,0x6de5c3,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6de5c4
{
Step s(m,0x6de5c4,1);
return s.ret(0);
}
L6de5c5:
// guest 0x6de5c5
{
Step s(m,0x6de5c5,6);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x90u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6de5cb
{
Step s(m,0x6de5cb,2);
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
// guest 0x6de5cd
{
Step s(m,0x6de5cd,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6de5c1;
}
// guest 0x6de5cf
{
Step s(m,0x6de5cf,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6de5ee;
}
// guest 0x6de5d1
{
Step s(m,0x6de5d1,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6de5d4
{
Step s(m,0x6de5d4,2);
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
// guest 0x6de5d6
{
Step s(m,0x6de5d6,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6de5da;
}
// guest 0x6de5d8
{
Step s(m,0x6de5d8,2);
s.set_flag(512,not_equal(s.reg(4,4),0x0u,32));
s.set_flag(516,((0x0u^s.reg(4,4)^(0x0u-s.reg(4,4)))>>4)&1);
s.set_flag(523,sborrow(0x0u,s.reg(4,4),32));
s.put(4,4,negate(s.reg(4,4),32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
L6de5da:
// guest 0x6de5da
{
Step s(m,0x6de5da,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6de5db
{
Step s(m,0x6de5db,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x14u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6de5de
{
Step s(m,0x6de5de,3);
[[maybe_unused]] const Word t0=sext(s.reg(28,4),32,64);
[[maybe_unused]] const Word t1=sext(s.reg(4,4),32,64);
[[maybe_unused]] const Word t2=mul(t0,t1,64);
s.put(28,4,subpiece(t2,0x0u,32));
[[maybe_unused]] const Word t4=subpiece(t2,0x4u,32);
[[maybe_unused]] const Word t5=sext(s.reg(28,4),32,64);
s.set_flag(512,not_equal(t5,t2,64));
s.set_flag(523,s.flag(512));
s.invalidate(514);
s.invalidate(516);
s.invalidate(518);
s.invalidate(519);
s.retire();
}
// guest 0x6de5e1
{
Step s(m,0x6de5e1,3);
[[maybe_unused]] const Word t0=add(s.reg(8,4),0x10u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6de5e4
{
Step s(m,0x6de5e4,4);
[[maybe_unused]] const Word t0=add(0x3u,s.reg(28,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(4,4),0x1u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
s.put(8,4,t2);
s.retire();
}
// guest 0x6de5e8
{
Step s(m,0x6de5e8,3);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
s.put(8,4,bit_and(s.reg(8,4),0xfffffffcu,32));
s.set_flag(519,sless(s.reg(8,4),0x0u,32));
s.set_flag(518,equal(s.reg(8,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(8,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6de5eb
{
Step s(m,0x6de5eb,2);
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
// guest 0x6de5ed
{
Step s(m,0x6de5ed,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
L6de5ee:
// guest 0x6de5ee
{
Step s(m,0x6de5ee,2);
s.set_flag(512,carry(s.reg(0,4),s.reg(24,4),32));
s.set_flag(516,((s.reg(0,4)^s.reg(24,4)^(s.reg(0,4)+s.reg(24,4)))>>4)&1);
s.set_flag(523,scarry(s.reg(0,4),s.reg(24,4),32));
s.put(0,4,add(s.reg(0,4),s.reg(24,4),32));
s.set_flag(519,sless(s.reg(0,4),0x0u,32));
s.set_flag(518,equal(s.reg(0,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(0,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6de5f0
{
Step s(m,0x6de5f0,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6de5f1
{
Step s(m,0x6de5f1,1);
return s.ret(0);
}
}
Transfer fn_6deb00(Machine& m,u32 pc){
switch(pc){
case 0x6deb00:goto L6deb00;
case 0x6deb0a:goto L6deb0a;
default: throw Fault{Stop::unknown_pc,pc};
}
L6deb00:
// guest 0x6deb00
{
Step s(m,0x6deb00,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6deb04
{
Step s(m,0x6deb04,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6deb05
{
Step s(m,0x6deb05,5);
return s.call(0x6deb00,0x6dea90,0x6deb0a);
}
L6deb0a:
// guest 0x6deb0a
{
Step s(m,0x6deb0a,3);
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
// guest 0x6deb0d
{
Step s(m,0x6deb0d,2);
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
// guest 0x6deb0f
{
Step s(m,0x6deb0f,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6deb1a;
}
// guest 0x6deb11
{
Step s(m,0x6deb11,2);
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
// guest 0x6deb13
{
Step s(m,0x6deb13,2);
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
// guest 0x6deb15
{
Step s(m,0x6deb15,3);
s.put(4,1,s.flag(518));
s.retire();
}
// guest 0x6deb18
{
Step s(m,0x6deb18,2);
s.put(0,4,s.reg(4,4));
s.retire();
}
L6deb1a:
// guest 0x6deb1a
{
Step s(m,0x6deb1a,1);
return s.ret(0);
}
}
Transfer fn_6deb90(Machine& m,u32 pc){
switch(pc){
case 0x6deb90:goto L6deb90;
case 0x6deb9f:goto L6deb9f;
case 0x6debb7:goto L6debb7;
default: throw Fault{Stop::unknown_pc,pc};
}
L6deb90:
// guest 0x6deb90
{
Step s(m,0x6deb90,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6deb94
{
Step s(m,0x6deb94,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6deb98
{
Step s(m,0x6deb98,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6deb99
{
Step s(m,0x6deb99,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6deb9a
{
Step s(m,0x6deb9a,5);
return s.call(0x6deb90,0x6deb20,0x6deb9f);
}
L6deb9f:
// guest 0x6deb9f
{
Step s(m,0x6deb9f,3);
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
// guest 0x6deba2
{
Step s(m,0x6deba2,2);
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
// guest 0x6deba4
{
Step s(m,0x6deba4,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6debbd;
}
// guest 0x6deba6
{
Step s(m,0x6deba6,6);
s.put(8,4,s.load(0xa16b7cu,4));
s.retire();
}
// guest 0x6debac
{
Step s(m,0x6debac,5);
[[maybe_unused]] const Word t0=0x8d1c8cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6debb1
{
Step s(m,0x6debb1,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6debb2
{
Step s(m,0x6debb2,5);
return s.call(0x6deb90,0x6e0f80,0x6debb7);
}
L6debb7:
// guest 0x6debb7
{
Step s(m,0x6debb7,3);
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
// guest 0x6debba
{
Step s(m,0x6debba,3);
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
L6debbd:
// guest 0x6debbd
{
Step s(m,0x6debbd,1);
return s.ret(0);
}
}
Transfer fn_6debf0(Machine& m,u32 pc){
switch(pc){
case 0x6debf0:goto L6debf0;
case 0x6debfa:goto L6debfa;
case 0x6dec0b:goto L6dec0b;
case 0x6dec18:goto L6dec18;
case 0x6dec29:goto L6dec29;
case 0x6dec36:goto L6dec36;
case 0x6dec47:goto L6dec47;
case 0x6dec54:goto L6dec54;
case 0x6dec65:goto L6dec65;
case 0x6dec72:goto L6dec72;
case 0x6dec83:goto L6dec83;
case 0x6dec90:goto L6dec90;
case 0x6deca1:goto L6deca1;
case 0x6decae:goto L6decae;
case 0x6decbf:goto L6decbf;
default: throw Fault{Stop::unknown_pc,pc};
}
L6debf0:
// guest 0x6debf0
{
Step s(m,0x6debf0,5);
[[maybe_unused]] const Word t0=0xa15380u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6debf5
{
Step s(m,0x6debf5,5);
return s.call(0x6debf0,0x6da5c0,0x6debfa);
}
L6debfa:
// guest 0x6debfa
{
Step s(m,0x6debfa,3);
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
// guest 0x6debfd
{
Step s(m,0x6debfd,2);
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
// guest 0x6debff
{
Step s(m,0x6debff,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dec0e;
}
// guest 0x6dec01
{
Step s(m,0x6dec01,5);
[[maybe_unused]] const Word t0=0x8d1d70u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dec06
{
Step s(m,0x6dec06,5);
return s.call(0x6debf0,0x6e86f0,0x6dec0b);
}
L6dec0b:
// guest 0x6dec0b
{
Step s(m,0x6dec0b,3);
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
L6dec0e:
// guest 0x6dec0e
{
Step s(m,0x6dec0e,5);
[[maybe_unused]] const Word t0=0xa1c758u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dec13
{
Step s(m,0x6dec13,5);
return s.call(0x6debf0,0x6da5c0,0x6dec18);
}
L6dec18:
// guest 0x6dec18
{
Step s(m,0x6dec18,3);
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
// guest 0x6dec1b
{
Step s(m,0x6dec1b,2);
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
// guest 0x6dec1d
{
Step s(m,0x6dec1d,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dec2c;
}
// guest 0x6dec1f
{
Step s(m,0x6dec1f,5);
[[maybe_unused]] const Word t0=0x8d1d54u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dec24
{
Step s(m,0x6dec24,5);
return s.call(0x6debf0,0x6e86f0,0x6dec29);
}
L6dec29:
// guest 0x6dec29
{
Step s(m,0x6dec29,3);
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
L6dec2c:
// guest 0x6dec2c
{
Step s(m,0x6dec2c,5);
[[maybe_unused]] const Word t0=0xa19118u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dec31
{
Step s(m,0x6dec31,5);
return s.call(0x6debf0,0x6da5c0,0x6dec36);
}
L6dec36:
// guest 0x6dec36
{
Step s(m,0x6dec36,3);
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
// guest 0x6dec39
{
Step s(m,0x6dec39,2);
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
// guest 0x6dec3b
{
Step s(m,0x6dec3b,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dec4a;
}
// guest 0x6dec3d
{
Step s(m,0x6dec3d,5);
[[maybe_unused]] const Word t0=0x8d1d3cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dec42
{
Step s(m,0x6dec42,5);
return s.call(0x6debf0,0x6e86f0,0x6dec47);
}
L6dec47:
// guest 0x6dec47
{
Step s(m,0x6dec47,3);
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
L6dec4a:
// guest 0x6dec4a
{
Step s(m,0x6dec4a,5);
[[maybe_unused]] const Word t0=0xa1b450u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dec4f
{
Step s(m,0x6dec4f,5);
return s.call(0x6debf0,0x6da5c0,0x6dec54);
}
L6dec54:
// guest 0x6dec54
{
Step s(m,0x6dec54,3);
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
// guest 0x6dec57
{
Step s(m,0x6dec57,2);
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
// guest 0x6dec59
{
Step s(m,0x6dec59,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dec68;
}
// guest 0x6dec5b
{
Step s(m,0x6dec5b,5);
[[maybe_unused]] const Word t0=0x8d1d24u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dec60
{
Step s(m,0x6dec60,5);
return s.call(0x6debf0,0x6e86f0,0x6dec65);
}
L6dec65:
// guest 0x6dec65
{
Step s(m,0x6dec65,3);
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
L6dec68:
// guest 0x6dec68
{
Step s(m,0x6dec68,5);
[[maybe_unused]] const Word t0=0xa1baf0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dec6d
{
Step s(m,0x6dec6d,5);
return s.call(0x6debf0,0x6da5c0,0x6dec72);
}
L6dec72:
// guest 0x6dec72
{
Step s(m,0x6dec72,3);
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
// guest 0x6dec75
{
Step s(m,0x6dec75,2);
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
// guest 0x6dec77
{
Step s(m,0x6dec77,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dec86;
}
// guest 0x6dec79
{
Step s(m,0x6dec79,5);
[[maybe_unused]] const Word t0=0x8d1d0cu;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dec7e
{
Step s(m,0x6dec7e,5);
return s.call(0x6debf0,0x6e86f0,0x6dec83);
}
L6dec83:
// guest 0x6dec83
{
Step s(m,0x6dec83,3);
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
L6dec86:
// guest 0x6dec86
{
Step s(m,0x6dec86,5);
[[maybe_unused]] const Word t0=0xa162f8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dec8b
{
Step s(m,0x6dec8b,5);
return s.call(0x6debf0,0x6da5c0,0x6dec90);
}
L6dec90:
// guest 0x6dec90
{
Step s(m,0x6dec90,3);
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
// guest 0x6dec93
{
Step s(m,0x6dec93,2);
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
// guest 0x6dec95
{
Step s(m,0x6dec95,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6deca4;
}
// guest 0x6dec97
{
Step s(m,0x6dec97,5);
[[maybe_unused]] const Word t0=0x8d1cf0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dec9c
{
Step s(m,0x6dec9c,5);
return s.call(0x6debf0,0x6e86f0,0x6deca1);
}
L6deca1:
// guest 0x6deca1
{
Step s(m,0x6deca1,3);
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
L6deca4:
// guest 0x6deca4
{
Step s(m,0x6deca4,5);
[[maybe_unused]] const Word t0=0xa163c0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6deca9
{
Step s(m,0x6deca9,5);
return s.call(0x6debf0,0x6da5c0,0x6decae);
}
L6decae:
// guest 0x6decae
{
Step s(m,0x6decae,3);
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
// guest 0x6decb1
{
Step s(m,0x6decb1,2);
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
// guest 0x6decb3
{
Step s(m,0x6decb3,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6decc0;
}
// guest 0x6decb5
{
Step s(m,0x6decb5,5);
[[maybe_unused]] const Word t0=0x8d1cc8u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6decba
{
Step s(m,0x6decba,5);
return s.call(0x6debf0,0x6e86f0,0x6decbf);
}
L6decbf:
// guest 0x6decbf
{
Step s(m,0x6decbf,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(4,4,t1);
s.retire();
}
L6decc0:
// guest 0x6decc0
{
Step s(m,0x6decc0,1);
return s.ret(0);
}
}
Transfer fn_6dedc0(Machine& m,u32 pc){
switch(pc){
case 0x6dedc0:goto L6dedc0;
case 0x6dedc5:goto L6dedc5;
case 0x6dedd5:goto L6dedd5;
case 0x6dedf3:goto L6dedf3;
case 0x6dee2d:goto L6dee2d;
default: throw Fault{Stop::unknown_pc,pc};
}
L6dedc0:
// guest 0x6dedc0
{
Step s(m,0x6dedc0,5);
return s.call(0x6dedc0,0x7158c0,0x6dedc5);
}
L6dedc5:
// guest 0x6dedc5
{
Step s(m,0x6dedc5,2);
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
// guest 0x6dedc7
{
Step s(m,0x6dedc7,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6dee31;
}
// guest 0x6dedc9
{
Step s(m,0x6dedc9,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dedca
{
Step s(m,0x6dedca,5);
[[maybe_unused]] const Word t0=0x8d1d88u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dedcf
{
Step s(m,0x6dedcf,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dedd0
{
Step s(m,0x6dedd0,5);
return s.call(0x6dedc0,0x6fd8b0,0x6dedd5);
}
L6dedd5:
// guest 0x6dedd5
{
Step s(m,0x6dedd5,2);
s.put(24,4,s.reg(0,4));
s.retire();
}
// guest 0x6dedd7
{
Step s(m,0x6dedd7,3);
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
// guest 0x6dedda
{
Step s(m,0x6dedda,2);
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
// guest 0x6deddc
{
Step s(m,0x6deddc,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6dee30;
}
// guest 0x6dedde
{
Step s(m,0x6dedde,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6dede1
{
Step s(m,0x6dede1,5);
s.set_flag(512,less(s.reg(0,4),0xa1baf0u,32));
s.set_flag(516,((s.reg(0,4)^0xa1baf0u^(s.reg(0,4)-0xa1baf0u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa1baf0u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa1baf0u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6dede6
{
Step s(m,0x6dede6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6dedfa;
}
// guest 0x6dede8
{
Step s(m,0x6dede8,5);
[[maybe_unused]] const Word t0=0xa1baf0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6deded
{
Step s(m,0x6deded,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dedee
{
Step s(m,0x6dedee,5);
return s.call(0x6dedc0,0x6d5670,0x6dedf3);
}
L6dedf3:
// guest 0x6dedf3
{
Step s(m,0x6dedf3,3);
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
// guest 0x6dedf6
{
Step s(m,0x6dedf6,2);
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
// guest 0x6dedf8
{
Step s(m,0x6dedf8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6dee30;
}
L6dedfa:
// guest 0x6dedfa
{
Step s(m,0x6dedfa,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6dedfd
{
Step s(m,0x6dedfd,3);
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
// guest 0x6dee00
{
Step s(m,0x6dee00,2);
const bool taken=s.flag(519)!=0;
s.retire();
if(taken) goto L6dee30;
}
// guest 0x6dee02
{
Step s(m,0x6dee02,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0xcu,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6dee05
{
Step s(m,0x6dee05,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6dee09
{
Step s(m,0x6dee09,3);
[[maybe_unused]] const Word t0=mul(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t1=add(s.reg(4,4),t0,32);
s.put(4,4,t1);
s.retire();
}
// guest 0x6dee0c
{
Step s(m,0x6dee0c,4);
s.put(16,4,s.reg(16,4));
s.retire();
}
L6dee10:
// guest 0x6dee10
{
Step s(m,0x6dee10,2);
[[maybe_unused]] const Word t0=s.load(s.reg(4,4),4);
[[maybe_unused]] const Word t1=t0;
s.set_flag(512,less(t1,s.reg(8,4),32));
s.set_flag(516,((t1^s.reg(8,4)^(t1-s.reg(8,4)))>>4)&1);
s.set_flag(523,sborrow(t1,s.reg(8,4),32));
[[maybe_unused]] const Word t4=sub(t1,s.reg(8,4),32);
s.set_flag(519,sless(t4,0x0u,32));
s.set_flag(518,equal(t4,0x0u,32));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,32);
[[maybe_unused]] const Word t8=popcount(t7,32);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.retire();
}
// guest 0x6dee12
{
Step s(m,0x6dee12,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6dee20;
}
// guest 0x6dee14
{
Step s(m,0x6dee14,3);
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
// guest 0x6dee17
{
Step s(m,0x6dee17,3);
s.set_flag(512,less(s.reg(4,4),0x4u,32));
s.set_flag(516,((s.reg(4,4)^0x4u^(s.reg(4,4)-0x4u))>>4)&1);
s.set_flag(523,sborrow(s.reg(4,4),0x4u,32));
s.put(4,4,sub(s.reg(4,4),0x4u,32));
s.set_flag(519,sless(s.reg(4,4),0x0u,32));
s.set_flag(518,equal(s.reg(4,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(4,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6dee1a
{
Step s(m,0x6dee1a,2);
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
// guest 0x6dee1c
{
Step s(m,0x6dee1c,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dee10;
}
// guest 0x6dee1e
{
Step s(m,0x6dee1e,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6dee1f
{
Step s(m,0x6dee1f,1);
return s.ret(0);
}
L6dee20:
// guest 0x6dee20
{
Step s(m,0x6dee20,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dee22
{
Step s(m,0x6dee22,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x1u,32);
s.put(8,4,t0);
s.retire();
}
// guest 0x6dee25
{
Step s(m,0x6dee25,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dee26
{
Step s(m,0x6dee26,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dee27
{
Step s(m,0x6dee27,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dee28
{
Step s(m,0x6dee28,5);
return s.call(0x6dedc0,0x6f34b0,0x6dee2d);
}
L6dee2d:
// guest 0x6dee2d
{
Step s(m,0x6dee2d,3);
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
L6dee30:
// guest 0x6dee30
{
Step s(m,0x6dee30,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
L6dee31:
// guest 0x6dee31
{
Step s(m,0x6dee31,1);
return s.ret(0);
}
}
Transfer fn_6dee40(Machine& m,u32 pc){
switch(pc){
case 0x6dee40:goto L6dee40;
default: throw Fault{Stop::unknown_pc,pc};
}
L6dee40:
// guest 0x6dee40
{
Step s(m,0x6dee40,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6dee44
{
Step s(m,0x6dee44,6);
s.put(4,4,s.load(0xa6c4c8u,4));
s.retire();
}
// guest 0x6dee4a
{
Step s(m,0x6dee4a,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xfffffff4u,32);
[[maybe_unused]] const Word t1=s.reg(4,4);
s.store(t0,4,t1);
s.retire();
}
// guest 0x6dee4d
{
Step s(m,0x6dee4d,5);
s.store(0xa6c4c8u,4,s.reg(0,4));
s.retire();
}
// guest 0x6dee52
{
Step s(m,0x6dee52,1);
return s.ret(0);
}
}
Transfer fn_6defc0(Machine& m,u32 pc){
switch(pc){
case 0x6defc0:goto L6defc0;
case 0x6defd6:goto L6defd6;
default: throw Fault{Stop::unknown_pc,pc};
}
L6defc0:
// guest 0x6defc0
{
Step s(m,0x6defc0,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6defc4
{
Step s(m,0x6defc4,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6defc8
{
Step s(m,0x6defc8,4);
[[maybe_unused]] const Word t0=add(0x4u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(8,4,t1);
s.retire();
}
// guest 0x6defcc
{
Step s(m,0x6defcc,2);
[[maybe_unused]] const Word t0=0x0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6defce
{
Step s(m,0x6defce,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6defcf
{
Step s(m,0x6defcf,1);
[[maybe_unused]] const Word t0=s.reg(4,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6defd0
{
Step s(m,0x6defd0,1);
[[maybe_unused]] const Word t0=s.reg(8,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6defd1
{
Step s(m,0x6defd1,5);
return s.call(0x6defc0,0x6deea0,0x6defd6);
}
L6defd6:
// guest 0x6defd6
{
Step s(m,0x6defd6,3);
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
// guest 0x6defd9
{
Step s(m,0x6defd9,1);
return s.ret(0);
}
}
Transfer fn_6df1c0(Machine& m,u32 pc){
switch(pc){
case 0x6df1c0:goto L6df1c0;
case 0x6df201:goto L6df201;
default: throw Fault{Stop::unknown_pc,pc};
}
L6df1c0:
// guest 0x6df1c0
{
Step s(m,0x6df1c0,3);
[[maybe_unused]] const Word t0=add(s.reg(28,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6df1c3
{
Step s(m,0x6df1c3,2);
s.put(4,1,0x20u);
s.retire();
}
// guest 0x6df1c5
{
Step s(m,0x6df1c5,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,1);
[[maybe_unused]] const Word t4=bit_and(t3,s.reg(4,1),8);
s.set_flag(519,sless(t4,0x0u,8));
s.set_flag(518,equal(t4,0x0u,8));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,8);
[[maybe_unused]] const Word t8=popcount(t7,8);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6df1c8
{
Step s(m,0x6df1c8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6df1d0;
}
// guest 0x6df1ca
{
Step s(m,0x6df1ca,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x64u,32);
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
// guest 0x6df1ce
{
Step s(m,0x6df1ce,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6df1e4;
}
L6df1d0:
// guest 0x6df1d0
{
Step s(m,0x6df1d0,3);
[[maybe_unused]] const Word t0=add(s.reg(12,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6df1d3
{
Step s(m,0x6df1d3,3);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x54u,32);
s.set_flag(512,0x0u);
s.set_flag(523,0x0u);
[[maybe_unused]] const Word t3=s.load(t0,1);
[[maybe_unused]] const Word t4=bit_and(t3,s.reg(4,1),8);
s.set_flag(519,sless(t4,0x0u,8));
s.set_flag(518,equal(t4,0x0u,8));
[[maybe_unused]] const Word t7=bit_and(t4,0xffu,8);
[[maybe_unused]] const Word t8=popcount(t7,8);
[[maybe_unused]] const Word t9=bit_and(t8,0x1u,8);
s.set_flag(514,equal(t9,0x0u,8));
s.invalidate(516);
s.retire();
}
// guest 0x6df1d6
{
Step s(m,0x6df1d6,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6df1de;
}
// guest 0x6df1d8
{
Step s(m,0x6df1d8,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0x64u,32);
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
// guest 0x6df1dc
{
Step s(m,0x6df1dc,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6df1e4;
}
L6df1de:
// guest 0x6df1de
{
Step s(m,0x6df1de,5);
s.put(0,4,0x2u);
s.retire();
}
// guest 0x6df1e3
{
Step s(m,0x6df1e3,1);
return s.ret(0);
}
L6df1e4:
// guest 0x6df1e4
{
Step s(m,0x6df1e4,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6df1e5
{
Step s(m,0x6df1e5,2);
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
// guest 0x6df1e7
{
Step s(m,0x6df1e7,2);
s.retire();
goto L6df1f0;
}
L6df1f0:
// guest 0x6df1f0
{
Step s(m,0x6df1f0,7);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=add(0xa162e0u,t0,32);
[[maybe_unused]] const Word t2=s.load(t1,4);
s.put(0,4,t2);
s.retire();
}
// guest 0x6df1f7
{
Step s(m,0x6df1f7,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6df1f8
{
Step s(m,0x6df1f8,2);
s.put(0,4,s.reg(12,4));
s.retire();
}
// guest 0x6df1fa
{
Step s(m,0x6df1fa,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x6df1fc
{
Step s(m,0x6df1fc,5);
return s.call(0x6df1c0,0x6df140,0x6df201);
}
L6df201:
// guest 0x6df201
{
Step s(m,0x6df201,3);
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
// guest 0x6df204
{
Step s(m,0x6df204,3);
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
// guest 0x6df207
{
Step s(m,0x6df207,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6df226;
}
// guest 0x6df209
{
Step s(m,0x6df209,3);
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
// guest 0x6df20c
{
Step s(m,0x6df20c,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6df21d;
}
// guest 0x6df20e
{
Step s(m,0x6df20e,3);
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
// guest 0x6df211
{
Step s(m,0x6df211,3);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.set_flag(512,less(t0,0x3u,32));
s.set_flag(516,((t0^0x3u^(t0-0x3u))>>4)&1);
s.set_flag(523,sborrow(t0,0x3u,32));
[[maybe_unused]] const Word t3=sub(t0,0x3u,32);
s.set_flag(519,sless(t3,0x0u,32));
s.set_flag(518,equal(t3,0x0u,32));
[[maybe_unused]] const Word t6=bit_and(t3,0xffu,32);
[[maybe_unused]] const Word t7=popcount(t6,32);
[[maybe_unused]] const Word t8=bit_and(t7,0x1u,8);
s.set_flag(514,equal(t8,0x0u,8));
s.retire();
}
// guest 0x6df214
{
Step s(m,0x6df214,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6df1f0;
}
// guest 0x6df216
{
Step s(m,0x6df216,5);
s.put(0,4,0x2u);
s.retire();
}
// guest 0x6df21b
{
Step s(m,0x6df21b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6df21c
{
Step s(m,0x6df21c,1);
return s.ret(0);
}
L6df21d:
// guest 0x6df21d
{
Step s(m,0x6df21d,7);
[[maybe_unused]] const Word t0=mul(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=add(0xa162e4u,t0,32);
[[maybe_unused]] const Word t2=s.load(t1,4);
s.put(0,4,t2);
s.retire();
}
// guest 0x6df224
{
Step s(m,0x6df224,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6df225
{
Step s(m,0x6df225,1);
return s.ret(0);
}
L6df226:
// guest 0x6df226
{
Step s(m,0x6df226,5);
s.put(0,4,0xfffffffeu);
s.retire();
}
// guest 0x6df22b
{
Step s(m,0x6df22b,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6df22c
{
Step s(m,0x6df22c,1);
return s.ret(0);
}
}
Transfer fn_6df3d0(Machine& m,u32 pc){
switch(pc){
case 0x6df3d0:goto L6df3d0;
case 0x6df416:goto L6df416;
case 0x6df426:goto L6df426;
case 0x6df449:goto L6df449;
default: throw Fault{Stop::unknown_pc,pc};
}
L6df3d0:
// guest 0x6df3d0
{
Step s(m,0x6df3d0,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6df3d1
{
Step s(m,0x6df3d1,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6df3d2
{
Step s(m,0x6df3d2,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6df3d6
{
Step s(m,0x6df3d6,2);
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
// guest 0x6df3d8
{
Step s(m,0x6df3d8,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6df43a;
}
// guest 0x6df3da
{
Step s(m,0x6df3da,4);
[[maybe_unused]] const Word t0=add(0x10u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6df3de
{
Step s(m,0x6df3de,2);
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
// guest 0x6df3e0
{
Step s(m,0x6df3e0,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6df43a;
}
// guest 0x6df3e2
{
Step s(m,0x6df3e2,2);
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
// guest 0x6df3e4
{
Step s(m,0x6df3e4,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6df3eb;
}
// guest 0x6df3e6
{
Step s(m,0x6df3e6,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6df3e7
{
Step s(m,0x6df3e7,2);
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
// guest 0x6df3e9
{
Step s(m,0x6df3e9,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6df3ea
{
Step s(m,0x6df3ea,1);
return s.ret(0);
}
L6df3eb:
// guest 0x6df3eb
{
Step s(m,0x6df3eb,5);
s.put(0,4,s.load(0xa6d67cu,4));
s.retire();
}
// guest 0x6df3f0
{
Step s(m,0x6df3f0,4);
[[maybe_unused]] const Word t0=add(s.reg(0,4),0xcu,32);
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
// guest 0x6df3f4
{
Step s(m,0x6df3f4,5);
s.put(0,4,s.load(0xa1e8acu,4));
s.retire();
}
// guest 0x6df3f9
{
Step s(m,0x6df3f9,6);
s.put(4,4,s.load(0xa6d67cu,4));
s.retire();
}
// guest 0x6df3ff
{
Step s(m,0x6df3ff,3);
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
// guest 0x6df402
{
Step s(m,0x6df402,5);
s.store(0xa1e8acu,4,s.reg(0,4));
s.retire();
}
// guest 0x6df407
{
Step s(m,0x6df407,3);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0xcu,32);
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
// guest 0x6df40a
{
Step s(m,0x6df40a,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6df41d;
}
// guest 0x6df40c
{
Step s(m,0x6df40c,5);
[[maybe_unused]] const Word t0=0x8d1de4u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6df411
{
Step s(m,0x6df411,5);
return s.call(0x6df3d0,0x706dc0,0x6df416);
}
L6df416:
// guest 0x6df416
{
Step s(m,0x6df416,3);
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
// guest 0x6df419
{
Step s(m,0x6df419,2);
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
// guest 0x6df41b
{
Step s(m,0x6df41b,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6df44c;
}
L6df41d:
// guest 0x6df41d
{
Step s(m,0x6df41d,2);
s.put(0,4,s.reg(24,4));
s.retire();
}
// guest 0x6df41f
{
Step s(m,0x6df41f,2);
s.put(4,4,s.reg(28,4));
s.retire();
}
// guest 0x6df421
{
Step s(m,0x6df421,5);
return s.call(0x6df3d0,0x6df370,0x6df426);
}
L6df426:
// guest 0x6df426
{
Step s(m,0x6df426,6);
s.put(4,4,s.load(0xa6d67cu,4));
s.retire();
}
// guest 0x6df42c
{
Step s(m,0x6df42c,4);
[[maybe_unused]] const Word t0=add(s.reg(4,4),0xcu,32);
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
// guest 0x6df430
{
Step s(m,0x6df430,2);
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
// guest 0x6df432
{
Step s(m,0x6df432,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6df44f;
}
// guest 0x6df434
{
Step s(m,0x6df434,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6df435
{
Step s(m,0x6df435,3);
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
// guest 0x6df438
{
Step s(m,0x6df438,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6df439
{
Step s(m,0x6df439,1);
return s.ret(0);
}
L6df43a:
// guest 0x6df43a
{
Step s(m,0x6df43a,5);
[[maybe_unused]] const Word t0=0x33du;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6df43f
{
Step s(m,0x6df43f,5);
[[maybe_unused]] const Word t0=0x8d1dd0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6df444
{
Step s(m,0x6df444,5);
return s.call(0x6df3d0,0x6e1dc0,0x6df449);
}
L6df449:
// guest 0x6df449
{
Step s(m,0x6df449,3);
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
L6df44c:
// guest 0x6df44c
{
Step s(m,0x6df44c,3);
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
L6df44f:
// guest 0x6df44f
{
Step s(m,0x6df44f,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6df450
{
Step s(m,0x6df450,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6df451
{
Step s(m,0x6df451,1);
return s.ret(0);
}
}
Transfer fn_6dfe20(Machine& m,u32 pc){
switch(pc){
case 0x6dfe20:goto L6dfe20;
case 0x6dfe3a:goto L6dfe3a;
case 0x6dfe4d:goto L6dfe4d;
default: throw Fault{Stop::unknown_pc,pc};
}
L6dfe20:
// guest 0x6dfe20
{
Step s(m,0x6dfe20,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dfe21
{
Step s(m,0x6dfe21,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6dfe25
{
Step s(m,0x6dfe25,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6dfe28
{
Step s(m,0x6dfe28,5);
s.set_flag(512,less(s.reg(0,4),0xa16588u,32));
s.set_flag(516,((s.reg(0,4)^0xa16588u^(s.reg(0,4)-0xa16588u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa16588u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa16588u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6dfe2d
{
Step s(m,0x6dfe2d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6dfe55;
}
// guest 0x6dfe2f
{
Step s(m,0x6dfe2f,5);
[[maybe_unused]] const Word t0=0xa16588u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dfe34
{
Step s(m,0x6dfe34,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dfe35
{
Step s(m,0x6dfe35,5);
return s.call(0x6dfe20,0x6d5670,0x6dfe3a);
}
L6dfe3a:
// guest 0x6dfe3a
{
Step s(m,0x6dfe3a,3);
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
// guest 0x6dfe3d
{
Step s(m,0x6dfe3d,2);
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
// guest 0x6dfe3f
{
Step s(m,0x6dfe3f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dfe55;
}
// guest 0x6dfe41
{
Step s(m,0x6dfe41,2);
[[maybe_unused]] const Word t0=0x59u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dfe43
{
Step s(m,0x6dfe43,5);
[[maybe_unused]] const Word t0=0x8d1e94u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dfe48
{
Step s(m,0x6dfe48,5);
return s.call(0x6dfe20,0x6e1dc0,0x6dfe4d);
}
L6dfe4d:
// guest 0x6dfe4d
{
Step s(m,0x6dfe4d,3);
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
// guest 0x6dfe50
{
Step s(m,0x6dfe50,3);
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
// guest 0x6dfe53
{
Step s(m,0x6dfe53,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6dfe54
{
Step s(m,0x6dfe54,1);
return s.ret(0);
}
L6dfe55:
// guest 0x6dfe55
{
Step s(m,0x6dfe55,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6dfe58
{
Step s(m,0x6dfe58,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6dfe59
{
Step s(m,0x6dfe59,1);
return s.ret(0);
}
}
Transfer fn_6dfe60(Machine& m,u32 pc){
switch(pc){
case 0x6dfe60:goto L6dfe60;
case 0x6dfe7a:goto L6dfe7a;
case 0x6dfe8d:goto L6dfe8d;
case 0x6dfeb7:goto L6dfeb7;
default: throw Fault{Stop::unknown_pc,pc};
}
L6dfe60:
// guest 0x6dfe60
{
Step s(m,0x6dfe60,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dfe61
{
Step s(m,0x6dfe61,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(24,4,t1);
s.retire();
}
// guest 0x6dfe65
{
Step s(m,0x6dfe65,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6dfe68
{
Step s(m,0x6dfe68,5);
s.set_flag(512,less(s.reg(0,4),0xa16588u,32));
s.set_flag(516,((s.reg(0,4)^0xa16588u^(s.reg(0,4)-0xa16588u))>>4)&1);
s.set_flag(523,sborrow(s.reg(0,4),0xa16588u,32));
[[maybe_unused]] const Word t2=sub(s.reg(0,4),0xa16588u,32);
s.set_flag(519,sless(t2,0x0u,32));
s.set_flag(518,equal(t2,0x0u,32));
[[maybe_unused]] const Word t5=bit_and(t2,0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6dfe6d
{
Step s(m,0x6dfe6d,2);
const bool taken=s.flag(518)!=0;
s.retire();
if(taken) goto L6dfe94;
}
// guest 0x6dfe6f
{
Step s(m,0x6dfe6f,5);
[[maybe_unused]] const Word t0=0xa16588u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dfe74
{
Step s(m,0x6dfe74,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dfe75
{
Step s(m,0x6dfe75,5);
return s.call(0x6dfe60,0x6d5670,0x6dfe7a);
}
L6dfe7a:
// guest 0x6dfe7a
{
Step s(m,0x6dfe7a,3);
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
// guest 0x6dfe7d
{
Step s(m,0x6dfe7d,2);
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
// guest 0x6dfe7f
{
Step s(m,0x6dfe7f,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dfe94;
}
// guest 0x6dfe81
{
Step s(m,0x6dfe81,2);
[[maybe_unused]] const Word t0=0x64u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dfe83
{
Step s(m,0x6dfe83,5);
[[maybe_unused]] const Word t0=0x8d1e94u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dfe88
{
Step s(m,0x6dfe88,5);
return s.call(0x6dfe60,0x6e1dc0,0x6dfe8d);
}
L6dfe8d:
// guest 0x6dfe8d
{
Step s(m,0x6dfe8d,3);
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
// guest 0x6dfe90
{
Step s(m,0x6dfe90,2);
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
// guest 0x6dfe92
{
Step s(m,0x6dfe92,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6dfe93
{
Step s(m,0x6dfe93,1);
return s.ret(0);
}
L6dfe94:
// guest 0x6dfe94
{
Step s(m,0x6dfe94,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(0,4,t1);
s.retire();
}
// guest 0x6dfe98
{
Step s(m,0x6dfe98,2);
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
// guest 0x6dfe9a
{
Step s(m,0x6dfe9a,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dfea7;
}
// guest 0x6dfe9c
{
Step s(m,0x6dfe9c,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x8u,32);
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
// guest 0x6dfe9f
{
Step s(m,0x6dfe9f,2);
[[maybe_unused]] const Word t0=equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dfea7;
}
// guest 0x6dfea1
{
Step s(m,0x6dfea1,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(24,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(0,4),0x4u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.load(t2,4);
s.put(0,4,t3);
s.retire();
}
// guest 0x6dfea5
{
Step s(m,0x6dfea5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6dfea6
{
Step s(m,0x6dfea6,1);
return s.ret(0);
}
L6dfea7:
// guest 0x6dfea7
{
Step s(m,0x6dfea7,5);
s.put(0,4,s.load(0xa17ca4u,4));
s.retire();
}
// guest 0x6dfeac
{
Step s(m,0x6dfeac,5);
[[maybe_unused]] const Word t0=0x8d1eb0u;
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dfeb1
{
Step s(m,0x6dfeb1,1);
[[maybe_unused]] const Word t0=s.reg(0,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dfeb2
{
Step s(m,0x6dfeb2,5);
return s.call(0x6dfe60,0x6e0f80,0x6dfeb7);
}
L6dfeb7:
// guest 0x6dfeb7
{
Step s(m,0x6dfeb7,3);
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
// guest 0x6dfeba
{
Step s(m,0x6dfeba,2);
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
// guest 0x6dfebc
{
Step s(m,0x6dfebc,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
// guest 0x6dfebd
{
Step s(m,0x6dfebd,1);
return s.ret(0);
}
}
Transfer fn_6dff80(Machine& m,u32 pc){
switch(pc){
case 0x6dff80:goto L6dff80;
case 0x6dff8b:goto L6dff8b;
default: throw Fault{Stop::unknown_pc,pc};
}
L6dff80:
// guest 0x6dff80
{
Step s(m,0x6dff80,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dff81
{
Step s(m,0x6dff81,4);
[[maybe_unused]] const Word t0=add(0x8u,s.reg(16,4),32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(28,4,t1);
s.retire();
}
// guest 0x6dff85
{
Step s(m,0x6dff85,1);
[[maybe_unused]] const Word t0=s.reg(28,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dff86
{
Step s(m,0x6dff86,5);
return s.call(0x6dff80,0x6dfd20,0x6dff8b);
}
L6dff8b:
// guest 0x6dff8b
{
Step s(m,0x6dff8b,3);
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
// guest 0x6dff8e
{
Step s(m,0x6dff8e,2);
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
// guest 0x6dff90
{
Step s(m,0x6dff90,2);
[[maybe_unused]] const Word t0=bool_negate(s.flag(518));
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dff94;
}
// guest 0x6dff92
{
Step s(m,0x6dff92,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6dff93
{
Step s(m,0x6dff93,1);
return s.ret(0);
}
L6dff94:
// guest 0x6dff94
{
Step s(m,0x6dff94,2);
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
// guest 0x6dff96
{
Step s(m,0x6dff96,2);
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
// guest 0x6dff98
{
Step s(m,0x6dff98,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
[[maybe_unused]] const Word t1=bool_or(s.flag(518),t0);
const bool taken=t1!=0;
s.retire();
if(taken) goto L6dffb5;
}
// guest 0x6dff9a
{
Step s(m,0x6dff9a,1);
[[maybe_unused]] const Word t0=s.reg(24,4);
s.put(16,4,sub(s.reg(16,4),0x4u,32));
s.store(s.reg(16,4),4,t0);
s.retire();
}
// guest 0x6dff9b
{
Step s(m,0x6dff9b,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(16,4),32);
s.put(24,4,t0);
s.retire();
}
// guest 0x6dff9f
{
Step s(m,0x6dff9f,1);
s.retire();
}
L6dffa0:
// guest 0x6dffa0
{
Step s(m,0x6dffa0,3);
[[maybe_unused]] const Word t0=add(s.reg(24,4),0x4u,32);
[[maybe_unused]] const Word t1=s.load(t0,4);
s.put(4,4,t1);
s.retire();
}
// guest 0x6dffa3
{
Step s(m,0x6dffa3,3);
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
// guest 0x6dffa6
{
Step s(m,0x6dffa6,3);
s.set_flag(512,carry(s.reg(24,4),0x4u,32));
s.set_flag(516,((s.reg(24,4)^0x4u^(s.reg(24,4)+0x4u))>>4)&1);
s.set_flag(523,scarry(s.reg(24,4),0x4u,32));
s.put(24,4,add(s.reg(24,4),0x4u,32));
s.set_flag(519,sless(s.reg(24,4),0x0u,32));
s.set_flag(518,equal(s.reg(24,4),0x0u,32));
[[maybe_unused]] const Word t5=bit_and(s.reg(24,4),0xffu,32);
[[maybe_unused]] const Word t6=popcount(t5,32);
[[maybe_unused]] const Word t7=bit_and(t6,0x1u,8);
s.set_flag(514,equal(t7,0x0u,8));
s.retire();
}
// guest 0x6dffa9
{
Step s(m,0x6dffa9,4);
[[maybe_unused]] const Word t0=add(0xcu,s.reg(0,4),32);
[[maybe_unused]] const Word t1=mul(s.reg(8,4),0x4u,32);
[[maybe_unused]] const Word t2=add(t0,t1,32);
[[maybe_unused]] const Word t3=s.reg(4,4);
s.store(t2,4,t3);
s.retire();
}
// guest 0x6dffad
{
Step s(m,0x6dffad,3);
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
// guest 0x6dffb0
{
Step s(m,0x6dffb0,2);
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
// guest 0x6dffb2
{
Step s(m,0x6dffb2,2);
[[maybe_unused]] const Word t0=not_equal(s.flag(523),s.flag(519),8);
const bool taken=t0!=0;
s.retire();
if(taken) goto L6dffa0;
}
// guest 0x6dffb4
{
Step s(m,0x6dffb4,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(24,4,t1);
s.retire();
}
L6dffb5:
// guest 0x6dffb5
{
Step s(m,0x6dffb5,1);
[[maybe_unused]] const Word t0=0x0u;
[[maybe_unused]] const Word t1=s.load(s.reg(16,4),4);
s.put(16,4,add(s.reg(16,4),0x4u,32));
s.put(28,4,t1);
s.retire();
}
// guest 0x6dffb6
{
Step s(m,0x6dffb6,1);
return s.ret(0);
}
}
}
